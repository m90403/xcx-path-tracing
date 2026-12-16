#include "vk_rt_material.h"
#include "nvn_hmap.h"
#include "cfg.h"
#include "host.h"
#include "rt_material_fog.h"
#include "platform/platform.h"
#include <stdlib.h>
#include <string.h>
typedef struct MaterialJob {
    struct MaterialJob *next,*all_next,*bank_next; // bank_next: the banks alone (M.banks), searched for every captured draw
    uint8_t key[65];uint32_t *words,*vertex_words;uint64_t word_count,vertex_count;
    VkRtMaterialBinding *bindings;uint32_t binding_count;
    uint8_t vertex_input[32];
    uint8_t fragment_input[32];
    GfxShaderRes *vertex_uniforms;uint32_t vertex_uniform_count;
    GfxShaderRes *unlit_resources[2][2];uint32_t unlit_count[2][2]; // fragment/vertex, UBO/texture
    VkRtMaterial *pipeline;int state,cutout,vertex,pair,source_only;uint32_t reason;
    VkRtMaterial **bank_members;uint32_t bank_count;
    int merge; // a bank job that joins the ready banks into one; it runs on its own thread
    uint64_t queued_ms; // when a bank job was made
    uint8_t fragment_iid[32],vertex_iid[32],request_kind,paired,restored;
} MaterialJob;
// Sizes of colour banks, in programs: see queue_small_bank_join (BANK_YOUNG) and bank_request (BANK_LINK).
#define BANK_YOUNG 64
#define BANK_LINK 64
#define BANK_FULL 512 // a bank of this size is not joined again: see queue_bank_join
static struct {
    PlatMutex lock;PlatCond wake;PlatThread *worker,*bank_worker,*merge_worker,*helpers[8];VkCtx *context;nvn_hmap entries;
    MaterialJob *head,*tail,*all,*banks;int stop;
    int restore_pending; // 1 while programs of the remembered banks are still being compiled
    struct BankRecord *remembered;uint64_t remembered_count; // the bank file of the last launch, until its banks are asked for
} M;
static VkRtMaterial *cache_request(const GfxShader *shader,int *state,uint32_t *reason,int vertex,const GfxShader *paired_vertex);
const char *vk_pipeline_cache_file(void);
// The bank is one compute shader of every member program, and the driver compiles it for about 85 ms a
// member (measured: 42 s for 492) unless its pipeline cache holds the identical shader. Which programs are
// members depends on what the camera met first, so every launch made a different bank and compiled it again.
// The member list of the largest ready bank of each kind is kept beside the pipeline cache; the next launch
// compiles those programs first and asks for the same bank, which the driver's cache then answers.
// A colour bank is immutable and the set of banks grows by addition (prepare_unified_colour in vk_rt_native.c
// dispatches every ready bank that holds a program of the frame), so the file lists every ready bank that no
// other ready bank contains, each as one group; the next launch compiles those programs first and asks for the
// same banks, which the linked-module cache and the driver's cache then answer.
// RTBANK01 (one bank a kind) is read as group 0.
typedef struct { uint8_t kind,paired,bank_kind,pad,fragment[32],vertex[32]; } BankMember;
typedef struct BankRecord { uint8_t kind,paired,bank_kind,view;uint32_t group;uint8_t fragment[32],vertex[32]; } BankRecord;
static int bank_file(char *path,size_t size) {
    const char *cache=vk_pipeline_cache_file();
    return cache && *cache && (size_t)snprintf(path,size,"%s.rt-bank-members",cache)<size;
}
static BankRecord *read_bank_file(const char *path,uint64_t *count) {
    uint64_t size=0;uint8_t *file=plat_file_read(path,&size);BankRecord *records=NULL;*count=0;
    if (file && size>=8+sizeof(BankRecord) && !memcmp(file,"RTBANK02",8) && !((size-8)%sizeof(BankRecord))) {
        *count=(size-8)/sizeof(BankRecord);records=malloc((size_t)*count*sizeof *records);
        if (records) memcpy(records,file+8,(size_t)*count*sizeof *records);
    } else if (file && size>=8+sizeof(BankMember) && !memcmp(file,"RTBANK01",8) && !((size-8)%sizeof(BankMember))) {
        const BankMember *old=(const BankMember*)(file+8);*count=(size-8)/sizeof(BankMember);
        records=calloc((size_t)*count,sizeof *records);
        if (records) for (uint64_t i=0;i<*count;i++) {
            records[i].kind=old[i].kind;records[i].paired=old[i].paired;records[i].bank_kind=old[i].bank_kind;records[i].view=old[i].pad;
            memcpy(records[i].fragment,old[i].fragment,32);memcpy(records[i].vertex,old[i].vertex,32);
        }
    }
    free(file);if (!records) *count=0;
    return records;
}
static int compare_records(const void *a,const void *b) { return memcmp(a,b,sizeof(BankRecord)); }
// The number of different programs the records of one bank kind name, whatever their groups.
static uint64_t distinct_records(const BankRecord *records,uint64_t count,int kind) {
    BankRecord *copy=count?malloc((size_t)count*sizeof *copy):NULL;uint64_t n=0,distinct=0;
    if (!copy) return 0;
    for (uint64_t i=0;i<count;i++) if (records[i].bank_kind==kind) { copy[n]=records[i];copy[n++].group=0; }
    qsort(copy,(size_t)n,sizeof *copy,compare_records);
    for (uint64_t i=0;i<n;i++) if (!i || memcmp(copy+i,copy+i-1,sizeof *copy)) distinct++;
    free(copy);return distinct;
}
// Colour banks add up from launch to launch. The file's groups were kept only whole, while they named more programs
// than this launch's, so once the file named 1,734 programs no later bank was ever remembered and each launch
// compiled the same new programs again. Now a group leaves the file only when another group holds all of it.
typedef struct { BankRecord *records;uint32_t count;int kept,drop; } BankGroup;
static int group_subset(const BankGroup *a,const BankGroup *b) {
    if (a->records->bank_kind!=b->records->bank_kind || a->count>b->count) return 0;
    for (uint32_t i=0;i<a->count;i++) {
        BankRecord wanted=a->records[i];wanted.group=b->records->group;
        if (!bsearch(&wanted,b->records,b->count,sizeof wanted,compare_records)) return 0;
    }
    return 1;
}
static int compare_grouped(const void *a,const void *b) {
    const BankRecord *x=a,*y=b;if (x->group!=y->group) return x->group<y->group?-1:1;
    return memcmp(x,y,sizeof *x);
}
#define SMALL_GROUPS_KEPT 8
// records: this launch's groups (below first_kept) and the file's. Returns the number left, groups numbered anew.
static uint64_t merge_groups(BankRecord *records,uint64_t count,uint32_t first_kept) {
    if (!count) return 0;
    qsort(records,(size_t)count,sizeof *records,compare_grouped);
    uint32_t n=0;for (uint64_t i=0;i<count;i++) if (!i || records[i].group!=records[i-1].group) n++;
    BankGroup *groups=calloc(n,sizeof *groups);if (!groups) return count;
    n=0;for (uint64_t i=0;i<count;i++) {
        if (!i || records[i].group!=records[i-1].group) groups[n++]=(BankGroup){.records=records+i,.kept=records[i].group>=first_kept};
        groups[n-1].count++;
    }
    for (uint32_t i=0;i<n;i++) for (uint32_t j=0;j<n && !groups[i].drop;j++)
        if (i!=j && !groups[j].drop && group_subset(groups+i,groups+j)) groups[i].drop=1;
    uint32_t small=0,number=0;uint64_t used=0;
    for (uint32_t i=0;i<n;i++) {
        if (groups[i].count<=2*BANK_YOUNG && !groups[i].drop && groups[i].kept && ++small>SMALL_GROUPS_KEPT) groups[i].drop=1;
        if (groups[i].drop) continue;
        memmove(records+used,groups[i].records,(size_t)groups[i].count*sizeof *records);
        for (uint32_t j=0;j<groups[i].count;j++) records[used+j].group=number;
        used+=groups[i].count;number++;
    }
    free(groups);return used;
}
// 1 when every member of a is a member of b (both sorted by address).
static int bank_subset(const MaterialJob *a,const MaterialJob *b) {
    if (a->bank_count>b->bank_count) return 0;
    uint32_t i=0,j=0;
    while (i<a->bank_count && j<b->bank_count) {
        if (a->bank_members[i]==b->bank_members[j]) { i++;j++; }
        else if ((uintptr_t)a->bank_members[i]<(uintptr_t)b->bank_members[j]) return 0;
        else j++;
    }
    return i==a->bank_count;
}
static int bank_job_kind(const MaterialJob *job) { return job->bank_count?vk_rt_material_bank_kind(job->bank_members[0]):-1; }
// A ready bank that no other ready bank of its kind contains (of two equal banks, the one met first). Under M.lock.
static int bank_needed(const MaterialJob *job) {
    if (!job->bank_count || job->state!=1 || !job->pipeline) return 0;
    for (const MaterialJob *other=M.banks;other;other=other->bank_next)
        if (other!=job && other->bank_count && other->state==1 && other->pipeline && bank_job_kind(other)==bank_job_kind(job) &&
            bank_subset(job,other) && (other->bank_count>job->bank_count || other<job)) return 0;
    return 1;
}
// A small ready bank that a new bank may take with it: not one that a bank being linked right now already takes.
// Without that test every program that came up during a link queued the same members again (seen: 123 programs linked
// for 15 s, some twenty times in a row, to add one program each time). Under M.lock.
static int bank_foldable(const MaterialJob *job,int kind) {
    if (bank_job_kind(job)!=kind || job->bank_count>BANK_YOUNG || !bank_needed(job)) return 0;
    for (const MaterialJob *other=M.banks;other;other=other->bank_next)
        if (other!=job && other->bank_count && other->state==0 && !other->merge && bank_job_kind(other)==kind && bank_subset(job,other)) return 0;
    return 1;
}
static void remember_banks(void) {
    char path[4096];if (!bank_file(path,sizeof path)) return;
    plat_mutex_lock(&M.lock);
    uint64_t started=plat_now_ms(),total=0,used=0;uint32_t group=0;
    for (MaterialJob *job=M.banks;job;job=job->bank_next) if (bank_needed(job)) total+=job->bank_count;
    BankRecord *members=total?calloc((size_t)total,sizeof *members):NULL;
    // The render thread also needs M.lock. Index each published program and
    // its existing views once, instead of scanning every job for every slot.
    // Preserve the first owner in M.all and the original bank/member order.
    nvn_hmap owners;nvn_hm_init(&owners,sizeof(VkRtMaterial *));
    if (members) for (MaterialJob *job=M.all;job;job=job->all_next) if (!job->bank_count && job->pipeline) {
        VkRtMaterial *views[]={job->pipeline,vk_rt_material_existing_colour_view(job->pipeline),vk_rt_material_traversal(job->pipeline)};
        for (unsigned i=0;i<3;i++) if (views[i] && !nvn_hm_get(&owners,&views[i])) nvn_hm_put(&owners,&views[i],job);
    }
    if (members) for (MaterialJob *bank=M.banks;bank;bank=bank->bank_next) if (bank_needed(bank)) {
        int kind=bank_job_kind(bank);if (kind<0 || kind>=3) continue;
        for (uint32_t i=0;i<bank->bank_count;i++) {
            VkRtMaterial *program=bank->bank_members[i];
            MaterialJob *job=nvn_hm_get(&owners,&program);if (!job) continue;
            BankRecord *m=members+used++;m->kind=job->request_kind;m->paired=job->paired;m->bank_kind=(uint8_t)kind;
            m->view=job->pipeline==program?0:vk_rt_material_traversal(job->pipeline)==program?2:1;
            m->group=group;memcpy(m->fragment,job->fragment_iid,32);memcpy(m->vertex,job->vertex_iid,32);
        }
        group++;
    }
    uint64_t held_ms=plat_now_ms()-started;
    plat_mutex_unlock(&M.lock);
    free(owners.keys);free(owners.vals);
    // A launch's first ready bank is whatever small set finished first, and a launch that ends before its
    // other banks are ready would leave that small list behind: the next launch then compiled different,
    // uncached banks (seen: 620 members shrunk to 2, then every launch compiled for a minute with most
    // materials missing). The traversal kind keeps the file's groups while they name more programs than this
    // launch's; the colour kinds add theirs to the file's (merge_groups).
    uint64_t kept_count=0;BankRecord *kept=members && used?read_bank_file(path,&kept_count):NULL;
    if (kept) {
        BankRecord *merged=malloc((size_t)(used+kept_count)*sizeof *merged);
        if (merged) {
            uint64_t n=0;int keep[3];
            for (int kind=0;kind<3;kind++) keep[kind]=kind!=2 || distinct_records(kept,kept_count,kind)>distinct_records(members,used,kind);
            for (uint64_t i=0;i<used;i++) if (members[i].bank_kind!=2 || !keep[2]) merged[n++]=members[i];
            for (uint64_t i=0;i<kept_count;i++) if (kept[i].bank_kind<3 && keep[kept[i].bank_kind]) { merged[n]=kept[i];merged[n++].group+=group; }
            n=merge_groups(merged,n,group);
            free(members);members=merged;used=n;
        }
        free(kept);
    }
    if (members && used) {
        size_t bytes=8+(size_t)used*sizeof *members;uint8_t *file=malloc(bytes);
        if (file) {
            memcpy(file,"RTBANK02",8);memcpy(file+8,members,(size_t)used*sizeof *members);
            if (!plat_file_write_atomic(path,file,bytes)) rt_log("rt unified material bank: cannot write %s",path);
            else rt_log("rt unified material bank: %llu members of %u banks remembered for the next launch (snapshot %llu ms)",(unsigned long long)used,group,(unsigned long long)held_ms);
            free(file);
        }
    }
    free(members);
}
static int compare_programs(const void *a,const void *b) {
    uintptr_t x=(uintptr_t)*(VkRtMaterial *const*)a,y=(uintptr_t)*(VkRtMaterial *const*)b;return x<y?-1:x>y;
}
static VkRtMaterial *bank_request(VkRtMaterial *const *programs,uint32_t count,int *state,int exact);
// Material worker, before its first job: queue the remembered members' programs.
static void restore_programs(void) {
    const char *option=getenv("XCX_RT_REMEMBER_BANK");if (option && !strcmp(option,"0")) return;
    char path[4096];if (!bank_file(path,sizeof path)) return;
    uint64_t count=0,queued=0;BankRecord *members=read_bank_file(path,&count);
    if (!members) return;
    for (uint64_t i=0;i<count;i++) {
        BankRecord *m=members+i;int owned[2]={0,0};
        const GfxShader *fragment=gfx_shader_load_private(m->fragment,owned),*vertex=m->paired?gfx_shader_load_private(m->vertex,owned+1):NULL;
        int found=0;
        if (fragment && (!m->paired || vertex)) {
            cache_request(fragment,NULL,NULL,m->kind,vertex);
            const uint8_t *a=gfx_shader_key(fragment),*b=vertex?gfx_shader_key(vertex):NULL;
            if (a && (!vertex || b) && m->bank_kind<3) {
                // The record now carries the cache key of its program (the file carried the shader names).
                memcpy(m->fragment,a,32);memset(m->vertex,0,32);if (b) memcpy(m->vertex,b,32);
                uint8_t key[65];memcpy(key,m->fragment,32);memcpy(key+32,m->vertex,32);key[64]=m->kind;
                plat_mutex_lock(&M.lock);MaterialJob *job=nvn_hm_get(&M.entries,key);
                if (job) { job->restored=1;queued++;found=1; }
                plat_mutex_unlock(&M.lock);
            }
        }
        if (!found) m->bank_kind=255;
        if (owned[0]) gfx_shader_release_private(fragment);
        if (owned[1]) gfx_shader_release_private(vertex);
    }
    plat_mutex_lock(&M.lock);M.restore_pending=queued!=0;
    if (queued) { M.remembered=members;M.remembered_count=count;members=NULL; }
    plat_mutex_unlock(&M.lock);free(members);
    rt_log("rt unified material bank: %llu of %llu remembered members queued",(unsigned long long)queued,(unsigned long long)count);
}
// Material worker, after each job: once every remembered program is compiled, ask for their banks.
static void restore_banks(void) {
    plat_mutex_lock(&M.lock);
    if (!M.restore_pending || !M.remembered) { plat_mutex_unlock(&M.lock);return; } // the list is taken once, by one thread
    for (MaterialJob *job=M.all;job;job=job->all_next) if (job->restored && !job->state) { plat_mutex_unlock(&M.lock);return; }
    BankRecord *records=M.remembered;uint64_t count=M.remembered_count;M.remembered=NULL;M.remembered_count=0;
    // One list a remembered bank: the programs of its records that compiled.
    VkRtMaterial **members=count?malloc((size_t)count*sizeof *members):NULL;
    uint32_t *sizes=count?calloc((size_t)count,4):NULL;uint32_t lists=0;uint64_t used=0;
    if (members && sizes) for (uint64_t first=0;first<count;first++) {
        if (records[first].bank_kind>=3) continue;
        int kind=records[first].bank_kind;uint32_t group=records[first].group;uint64_t start=used;
        for (uint64_t i=first;i<count;i++) if (records[i].bank_kind==kind && records[i].group==group) {
            uint8_t key[65];memcpy(key,records[i].fragment,32);memcpy(key+32,records[i].vertex,32);key[64]=records[i].kind;
            MaterialJob *job=nvn_hm_get(&M.entries,key);records[i].bank_kind=255;
            if (!job || job->state!=1 || !job->pipeline) continue;
            VkRtMaterial *member=records[i].view==2?vk_rt_material_traversal(job->pipeline):records[i].view?vk_rt_material_colour_pair_view(job->pipeline):job->pipeline;
            if (member && vk_rt_material_bank_compatible(member) && vk_rt_material_bank_kind(member)==kind) members[used++]=member;
        }
        if (used>start) sizes[lists++]=(uint32_t)(used-start);
    }
    plat_mutex_unlock(&M.lock);
    uint64_t at=0;
    uint64_t *starts=lists?malloc((size_t)lists*sizeof *starts):NULL;
    for (uint32_t i=0;starts && i<lists;i++) {
        qsort(members+at,sizes[i],sizeof *members,compare_programs);
        uint32_t n=0;
        for (uint32_t j=0;j<sizes[i];j++) if (!n || members[at+n-1]!=members[at+j]) members[at+n++]=members[at+j];
        starts[i]=at;at+=sizes[i];sizes[i]=n;
    }
    // A large remembered colour bank is one long link whenever its stored module does not answer (another output
    // size selects other programs, the module was displaced, one member no longer compiles): 854 programs were
    // two minutes on the bank thread, and every material in view waited behind it. So of each colour kind only
    // the largest list is asked for whole, on the thread of the joins, where a stored module answers at once and
    // a link delays nothing; what the camera meets gets small banks of its own meanwhile (bank_request). The
    // other lists of the kind name mostly the same programs: what they add is asked for as ordinary new programs.
    VkRtMaterial **rest=at?malloc((size_t)at*sizeof *rest):NULL;uint32_t rest_count[3]={0,0,0};uint64_t rest_at[3]={0,0,0};
    // Submit traversal before waking a worker for any colour links. The frame can
    // use multiple colour banks, but needs the traversal bank for a unified pass.
    // Only the colour kinds use rest, so keep those two in ascending order.
    const char *only=getenv("XCX_RT_RESTORE_LARGEST");int every=!(only && !strcmp(only,"1"));
    for (int pass=0;starts && pass<3;pass++) {
        int kind=pass==0?2:pass-1;
        uint32_t largest=UINT32_MAX;
        for (uint32_t i=0;i<lists;i++) if (vk_rt_material_bank_kind(members[starts[i]])==kind && (largest==UINT32_MAX || sizes[i]>sizes[largest])) largest=i;
        if (largest==UINT32_MAX) continue;
        uint64_t used_rest=kind?rest_at[kind-1]+rest_count[kind-1]:0;rest_at[kind]=used_rest;
        for (uint32_t i=0;i<lists;i++) if (vk_rt_material_bank_kind(members[starts[i]])==kind) {
            int state;
            // Every remembered bank is asked for as it was, so that its stored module answers (large ones have
            // places of their own there); regrouped, their programs were a new link at every launch.
            if (kind==2 || i==largest || every) {
                int whole=kind!=2 && sizes[i]>2*BANK_YOUNG?2:1;
                bank_request(members+starts[i],sizes[i],&state,whole);
                rt_log("rt unified material bank: asked for a remembered bank of %u programs, kind %d%s",sizes[i],kind,whole==2?", on the join thread":"");
            } else if (rest) for (uint32_t j=0;j<sizes[i];j++)
                if (!bsearch(&members[starts[i]+j],members+starts[largest],sizes[largest],sizeof *members,compare_programs)) rest[rest_at[kind]+rest_count[kind]++]=members[starts[i]+j];
        }
    }
    // New programs wait for a bank of their own from here on.
    plat_mutex_lock(&M.lock);M.restore_pending=0;plat_mutex_unlock(&M.lock);
    for (int kind=0;rest && kind<2;kind++) if (rest_count[kind]) {
        qsort(rest+rest_at[kind],rest_count[kind],sizeof *rest,compare_programs);
        uint32_t n=0;
        for (uint32_t j=0;j<rest_count[kind];j++) if (!n || rest[rest_at[kind]+n-1]!=rest[rest_at[kind]+j]) rest[rest_at[kind]+n++]=rest[rest_at[kind]+j];
        int state;bank_request(rest+rest_at[kind],n,&state,0);
    }
    free(rest);free(starts);
    free(members);free(sizes);free(records);
}
static void clear_entries(void) { free(M.entries.keys);free(M.entries.vals);memset(&M.entries,0,sizeof M.entries); }
static void free_unlit_resources(MaterialJob *job) {
    for (unsigned stage=0;stage<2;stage++) for (unsigned kind=0;kind<2;kind++) {
        free(job->unlit_resources[stage][kind]);job->unlit_resources[stage][kind]=NULL;
    }
}
static RtMaterialAllowedResource *unlit_bindings(const MaterialJob *job,unsigned stage,size_t *used) {
    uint8_t identity[32];size_t count=0;*used=0;
    const RtMaterialAllowedResource *native=gfx_shader_native_identity_from_input(stage?job->vertex_input:job->fragment_input,identity)?
        rt_material_unlit_resources(identity,&count):NULL;
    if (!native || count>SIZE_MAX/sizeof *native) return NULL;
    RtMaterialAllowedResource *out=calloc(count?count:1,sizeof *out);if (!out) return NULL;
    for (size_t i=0;i<count;i++) {
        unsigned kind=native[i].kind;if (kind>1) continue;
        for (uint32_t j=0;j<job->unlit_count[stage][kind];j++) {
            const GfxShaderRes *r=job->unlit_resources[stage][kind]+j;
            if (r->set || r->slot<0 || (uint32_t)r->slot!=native[i].slot || (kind && (r->separate || r->count>1))) continue;
            out[*used]=native[i];out[(*used)++].slot=r->binding;break;
        }
    }
    return out;
}
// Removes the first queued job of one sort: a single program (0), a bank link (1) or a link that joins the
// ready banks into one (2). Called under M.lock.
static int job_sort(const MaterialJob *job) { return job->bank_count?job->merge?2:1:0; }
static MaterialJob *take_job(int banks) {
    MaterialJob *previous=NULL,*job=M.head;
    while (job && job_sort(job)!=banks) { previous=job;job=job->next; }
    if (!job) return NULL;
    // Before the first usable traversal bank, a cached 71-program traversal
    // link can otherwise wait behind several much slower 64-program colour
    // links. Once traversal is ready, return to the usual shortest job first.
    if (banks) {
        int startup=banks==1;
        if (startup) for (MaterialJob *bank=M.banks;bank;bank=bank->bank_next)
            if (bank->state==1 && bank->pipeline && bank_job_kind(bank)==2) { startup=0;break; }
        for (MaterialJob *before=job,*other=job->next;other;before=other,other=other->next) {
            if (job_sort(other)!=banks) continue;
            int current=startup && bank_job_kind(job)==2;
            int candidate=startup && bank_job_kind(other)==2;
            if (candidate>current || (candidate==current && other->bank_count<job->bank_count)) {
                job=other;previous=before;
            }
        }
    }
    if (previous) previous->next=job->next;else M.head=job->next;
    if (M.tail==job) M.tail=previous;
    job->next=NULL;return job;
}
// Every ready colour bank that holds a program of the frame is one more dispatch of every ray pass, so once
// several banks stand beside each other they are joined into one. The join is the long link (a minute and
// more for six hundred programs); it runs on its own thread and nothing waits for it: the banks it joins
// stay in use until it is ready, and a new program's small bank is linked beside it. Called under M.lock.
// Each bank is one more dispatch of every ray pass (measured: about 1 fps a bank; 15 banks of one or two programs,
// as new programs trickle in while the player walks on, were 20 fps instead of 33). So there are two sorts:
// small banks, which a new bank of new programs takes with it (a link of at most twice BANK_YOUNG programs, seconds),
// and the large ones, which only the background join replaces. The join starts once the banks beside the largest
// hold more than BANK_YOUNG programs.
#define BANKS_BEFORE_JOIN 6
// Several small banks stand beside each other without a new program to take them along (the banks a launch
// restores, or two that were linked one after the other): one bank of their members replaces them. Under M.lock.
static void queue_small_bank_join(int kind) {
    uint32_t small=0;uint64_t total=0;
    for (MaterialJob *job=M.banks;job;job=job->bank_next) if (bank_job_kind(job)==kind) {
        if (!job->merge && job->state==0) return; // a bank that is queued or being linked takes them or comes back here
        if (job->bank_count<=BANK_YOUNG && bank_needed(job)) { small++;total+=job->bank_count; }
    }
    if (small<2 || M.stop) return;
    VkRtMaterial **members=malloc((size_t)total*sizeof *members);if (!members) return;
    uint64_t n=0;uint32_t unique=0;
    for (MaterialJob *job=M.banks;job;job=job->bank_next) if (bank_job_kind(job)==kind && job->bank_count<=BANK_YOUNG && bank_needed(job)) {
        memcpy(members+n,job->bank_members,(size_t)job->bank_count*sizeof *members);n+=job->bank_count;
    }
    qsort(members,(size_t)n,sizeof *members,compare_programs);
    for (uint64_t i=0;i<n;i++) if (!unique || members[unique-1]!=members[i]) members[unique++]=members[i];
    MaterialJob *job=calloc(1,sizeof *job);
    if (!job) { free(members);return; }
    job->bank_members=members;job->bank_count=unique;
    job->all_next=M.all;M.all=job;job->bank_next=M.banks;M.banks=job;
    if (M.tail) M.tail->next=job;else M.head=job;
    M.tail=job;
    rt_log("rt unified material bank: %u small banks become one of %u programs",small,unique);
    plat_cond_broadcast(&M.wake);
}
// A bank of BANK_FULL programs stays as it is: joining it once more cost five and a half minutes of compiling for
// the sake of 122 new programs, longer than many sessions, and the next new programs asked for the same again.
static void queue_bank_join(int kind) {
    uint32_t needed=0,largest=0;uint64_t total=0;
    for (MaterialJob *job=M.banks;job;job=job->bank_next) if (bank_job_kind(job)==kind) {
        if (job->merge && job->state==0) return;
        if (job->bank_count<BANK_FULL && bank_needed(job)) { needed++;total+=job->bank_count;if (job->bank_count>largest) largest=job->bank_count; }
    }
    if (needed<2 || (needed<BANKS_BEFORE_JOIN && total-largest<=2*BANK_YOUNG) || M.stop) return;
    VkRtMaterial **members=malloc((size_t)total*sizeof *members);if (!members) return;
    uint64_t n=0;uint32_t unique=0;
    for (MaterialJob *job=M.banks;job;job=job->bank_next) if (bank_job_kind(job)==kind && job->bank_count<BANK_FULL && bank_needed(job)) {
        memcpy(members+n,job->bank_members,(size_t)job->bank_count*sizeof *members);n+=job->bank_count;
    }
    qsort(members,(size_t)n,sizeof *members,compare_programs);
    for (uint64_t i=0;i<n;i++) if (!unique || members[unique-1]!=members[i]) members[unique++]=members[i];
    MaterialJob *job=unique<=32760?calloc(1,sizeof *job):NULL;
    if (!job) { free(members);return; }
    job->bank_members=members;job->bank_count=unique;job->merge=1;
    job->all_next=M.all;M.all=job;job->bank_next=M.banks;M.banks=job;
    if (M.tail) M.tail->next=job;else M.head=job;
    M.tail=job;
    rt_log("rt unified material bank: joining %u banks into one of %u programs in the background",needed,unique);
    plat_cond_broadcast(&M.wake);
}
// A bank is one long link (measured: 32 s for 240 programs, 73 s for 480). On the one worker it stood in front of
// the single programs, and every program compiled after it asked for the next bank: geometry kept no ray material
// for minutes. Banks have their own thread; a new bank also keeps every member of the largest ready bank of its
// kind, so returning to a place seen before needs no further link.
static void bank_worker(void *joins) {
    int sort=joins?2:1;plat_thread_priority(PLAT_PRIO_BELOW_NORMAL);
    for (;;) {
        plat_mutex_lock(&M.lock);
        MaterialJob *job=NULL;
        while (!M.stop && !(job=take_job(sort))) plat_cond_wait(&M.wake,&M.lock);
        if (M.stop) { plat_mutex_unlock(&M.lock);return; }
        // A traversal bank is the one program of a ray pass, so it keeps every member of the largest ready one.
        // Colour banks stand beside each other instead (prepare_unified_colour): theirs is the long link.
        MaterialJob *largest=NULL;
        if (bank_job_kind(job)==2) for (MaterialJob *other=M.banks;other;other=other->bank_next)
            if (other!=job && other->bank_count && other->state==1 && other->pipeline &&
                vk_rt_material_bank_kind(other->bank_members[0])==vk_rt_material_bank_kind(job->bank_members[0]) &&
                (!largest || other->bank_count>largest->bank_count)) largest=other;
        if (largest && (uint64_t)largest->bank_count+job->bank_count<=32760) {
            VkRtMaterial **merged=malloc(((size_t)largest->bank_count+job->bank_count)*sizeof *merged);
            if (merged) {
                uint32_t i=0,j=0,n=0;
                while (i<largest->bank_count || j<job->bank_count) {
                    VkRtMaterial *next;
                    if (j==job->bank_count || (i<largest->bank_count && (uintptr_t)largest->bank_members[i]<(uintptr_t)job->bank_members[j])) next=largest->bank_members[i++];
                    else next=job->bank_members[j++];
                    if (!n || merged[n-1]!=next) merged[n++]=next;
                }
                free(job->bank_members);job->bank_members=merged;job->bank_count=n;
            }
        }
        plat_mutex_unlock(&M.lock);
        uint32_t reason=RT_MATERIAL_SHADER_MEMORY;uint64_t started=plat_now_ms();
        rt_log("rt unified material bank: compiling %u native programs on worker kind=%s",job->bank_count,vk_rt_material_bank_kind(job->bank_members[0])==2?"traversal":"colour");
        VkRtMaterial *pipeline=vk_rt_material_bank_create(M.context,job->bank_members,job->bank_count,&reason);
        rt_log("rt unified material bank: programs=%u state=%s reason=%u kind=%s compile_ms=%llu",job->bank_count,pipeline?"ready":"exact-legacy",reason,vk_rt_material_bank_kind(job->bank_members[0])==2?"traversal":"colour",(unsigned long long)(plat_now_ms()-started));
        plat_mutex_lock(&M.lock);job->pipeline=pipeline;job->reason=reason;job->state=pipeline?1:-1;
        if (pipeline && bank_job_kind(job)!=2) { queue_small_bank_join(bank_job_kind(job));queue_bank_join(bank_job_kind(job)); }
        plat_mutex_unlock(&M.lock);
        if (pipeline) remember_banks();
    }
}
// One program of the queue: patch, create, prepare. Called without M.lock; everything it touches belongs to the
// job, and pipeline creation takes the shared lock of vk_pipeline_external_compute.
static int run_job(MaterialJob *job) {
    uint32_t reason=RT_MATERIAL_SHADER_MEMORY;
    int intrinsic_forward=0;uint32_t shadow_input=0,local_input=0,surface_output=0,view_input=0;
    if (job->pair && job->vertex_uniforms) {
        uint8_t identity[32];size_t count=0;
        const RtMaterialFogRange *native=gfx_shader_native_identity_from_input(job->vertex_input,identity)?
            rt_material_fog_ranges(identity,&count):NULL;
        RtMaterialFogRange *ranges=count<=SIZE_MAX/sizeof *ranges?calloc(count?count:1,sizeof *ranges):NULL;
        size_t used=0;
        if (ranges && native) for (size_t i=0;i<count;i++) for (uint32_t j=0;j<job->vertex_uniform_count;j++) {
            const GfxShaderRes *ubo=job->vertex_uniforms+j;
            if (!ubo->set && ubo->slot>=0 && (uint32_t)ubo->slot==native[i].slot) {
                ranges[used]=native[i];ranges[used++].slot=ubo->binding;break;
            }
        }
        uint32_t fog=rt_vertex_fog_locations(job->vertex_words,(size_t)job->vertex_count,ranges,used);
        size_t words=0;uint32_t *patched=rt_material_remove_primary_fog(job->words,(size_t)job->word_count,fog,&words);
        if (patched) { free(job->words);job->words=patched;job->word_count=words; }
        free(ranges);
    }
    if (job->pair) {
        size_t nf=0,nv=0;RtMaterialAllowedResource *f=unlit_bindings(job,0,&nf),*v=unlit_bindings(job,1,&nv);
        if (f && v) intrinsic_forward=rt_material_proves_unlit(job->vertex_words,(size_t)job->vertex_count,v,nv,
            job->words,(size_t)job->word_count,f,nf);
        free(f);free(v);
        uint8_t identity[32];size_t nr=0;
        const RtMaterialAllowedResource *native=gfx_shader_native_identity_from_input(job->fragment_input,identity)?
            rt_material_unlit_resources(identity,&nr):NULL;
        uint32_t binding=0,found=0;
        for (size_t i=0;native && i<nr;i++) if (native[i].kind==2)
            for (uint32_t j=0;j<job->unlit_count[0][1];j++) {
                const GfxShaderRes *r=job->unlit_resources[0][1]+j;
                if (!r->set && r->slot>=0 && (uint32_t)r->slot==native[i].slot && !r->separate && r->count<=1) {
                    binding=r->binding;found++;
                }
            }
        if (found==1) {
            size_t words=0;uint32_t location=0;
            uint32_t *patched=rt_material_secondary_shadow(job->words,(size_t)job->word_count,binding,&location,&words);
            if (patched) { free(job->words);job->words=patched;job->word_count=words;shadow_input=location+1; }
        }
        RtMaterialFogRange semantic[3]={{0}};uint32_t matches[3]={0};
        for (size_t i=0;native && i<nr;i++) if (native[i].kind>=3 && native[i].kind<=5) {
            unsigned kind=native[i].kind==3?1:0,index=native[i].kind-3;
            for (uint32_t j=0;j<job->unlit_count[0][kind];j++) {
                const GfxShaderRes *r=job->unlit_resources[0][kind]+j;
                if (!r->set && r->slot>=0 && (uint32_t)r->slot==native[i].slot &&
                    (!kind || (!r->separate && r->count<=1))) {
                    semantic[index]=(RtMaterialFogRange){r->binding,native[i].begin,native[i].end};matches[index]++;
                }
            }
        }
        native=gfx_shader_native_identity_from_input(job->vertex_input,identity)?rt_material_unlit_resources(identity,&nr):NULL;
        RtMaterialFogRange projection={0};found=0;
        for (size_t i=0;native && i<nr;i++) if (native[i].kind==6)
            for (uint32_t j=0;j<job->unlit_count[1][0];j++) {
                const GfxShaderRes *r=job->unlit_resources[1][0]+j;
                if (!r->set && r->slot>=0 && (uint32_t)r->slot==native[i].slot) {
                    projection=(RtMaterialFogRange){r->binding,native[i].begin,native[i].end};found++;
                }
            }
        uint32_t positions=found==1?rt_vertex_view_locations(job->vertex_words,(size_t)job->vertex_count,&projection):0;
        if (matches[0]==1 && matches[1]==1 && matches[2]<=1) {
            size_t words=0;uint32_t input=0,output=0;
            uint32_t *patched=rt_material_secondary_local_with_view(job->words,(size_t)job->word_count,
                semantic[0].slot,semantic+1,matches[2]?semantic+2:NULL,positions,&input,&output,&words);
            if (patched) {
                free(job->words);job->words=patched;job->word_count=words;local_input=input+1;surface_output=output+1;
            }
        }
        if (positions) {
            uint32_t input=0;
            size_t words=0;uint32_t *patched=rt_material_secondary_view(job->words,(size_t)job->word_count,positions,&input,&words);
            if (patched) { free(job->words);job->words=patched;job->word_count=words;view_input=input+1; }
        }
        if (matches[2]==1 && surface_output) {
            size_t words=0;uint32_t input=0;
            uint32_t *patched=rt_material_secondary_anisotropy(job->words,(size_t)job->word_count,semantic+2,
                surface_output,view_input,&input,&words);
            if (patched) { free(job->words);job->words=patched;job->word_count=words;view_input=input; }
        }
    }
    VkRtMaterial *pipeline=job->source_only?
        vk_rt_material_pair_source_create(M.context,job->words,job->word_count,job->vertex_words,job->vertex_count,
            job->bindings,job->binding_count,&reason):job->vertex==2?
        vk_rt_preparation_create(M.context,job->words,job->word_count,job->bindings,job->binding_count,&reason):job->pair?
        vk_rt_material_pair_create(M.context,job->words,job->word_count,job->vertex_words,job->vertex_count,
            job->bindings,job->binding_count,&reason):job->vertex?
        vk_rt_vertex_create(M.context,job->words,job->word_count,job->bindings,job->binding_count,&reason):
        vk_rt_material_create(M.context,job->words,job->word_count,job->bindings,job->binding_count,&reason);
    if (pipeline && job->cutout && !job->pair && !vk_rt_material_prepare_traversal(pipeline,job->words,job->word_count,&reason)) {
        vk_rt_material_destroy(pipeline);pipeline=NULL;
    }
    if (pipeline) vk_rt_material_set_intrinsic_forward(pipeline,intrinsic_forward);
    if (pipeline) vk_rt_material_set_shadow_input(pipeline,shadow_input);
    if (pipeline) vk_rt_material_set_local_interface(pipeline,local_input,surface_output);
    if (pipeline) vk_rt_material_set_view_input(pipeline,view_input);
    if (pipeline && !job->source_only) vk_rt_material_prepare_programs(pipeline);
    free(job->vertex_words);job->vertex_words=NULL;free(job->words);job->words=NULL;free(job->bindings);job->bindings=NULL;
    free(job->vertex_uniforms);job->vertex_uniforms=NULL;
    free_unlit_resources(job);
    plat_mutex_lock(&M.lock);job->pipeline=pipeline;job->reason=reason;job->state=pipeline?1:-1;plat_mutex_unlock(&M.lock);
    return pipeline!=NULL;
}
// More hands for the program queue. A new build, or a changed traversal shader, leaves every remembered program to
// compile again (about 1900): on the one worker that was minutes, and until the last one is ready no remembered
// bank is asked for (restore_banks) and the frame runs on its per-program fallback. XCX_RT_MATERIAL_THREADS
// sets the number of helpers (default: a third of the processors, at most 8; 0: the one worker as before).
static void material_helper(void *unused) {
    (void)unused;plat_thread_priority(PLAT_PRIO_BELOW_NORMAL);
    for (;;) {
        plat_mutex_lock(&M.lock);
        MaterialJob *job=NULL;
        while (!M.stop && !(job=take_job(0))) plat_cond_wait(&M.wake,&M.lock);
        plat_mutex_unlock(&M.lock);
        if (!job) return;
        run_job(job);restore_banks();
    }
}
static void material_worker(void *unused) {
    (void)unused;plat_thread_priority(PLAT_PRIO_BELOW_NORMAL);
    // Reuse the renderer's recorded/prepared shader list. Only already translated
    // native G-buffer programs qualify; no translator or game access is needed.
    GfxWarmEnt *warm=NULL;size_t warm_count=cfg_bool("XCX_RT_MATERIAL_PREWARM")?gfx_shader_warm_list(&warm):0,warm_at=0;
    unsigned prepared=0,failed=0;
    restore_programs();
    for (;;) {
        plat_mutex_lock(&M.lock);
        MaterialJob *job=NULL;
        while (!M.stop && !(job=take_job(0)) && warm_at==warm_count) plat_cond_wait(&M.wake,&M.lock);
        if (M.stop) { plat_mutex_unlock(&M.lock);free(warm);return; }
        if (!job) {
            // Draw-time requests take priority at every pipeline boundary.
            GfxWarmEnt entry=warm[warm_at++];plat_mutex_unlock(&M.lock);
            if (entry.stage==GFX_STAGE_FS || entry.stage==GFX_STAGE_VS) {
                int owned=0;const GfxShader *shader=gfx_shader_load_private(entry.iid,&owned);
                if (shader && entry.stage==GFX_STAGE_VS) vk_rt_vertex_cache_request(shader,NULL,NULL);
                else if (shader && (gfx_shader_outputs(shader,NULL)&0x1e)==0x1e) vk_rt_material_cache_request(shader,NULL,NULL);
                if (owned) gfx_shader_release_private(shader);
            }
            if (warm_at==warm_count) {
                free(warm);warm=NULL;
                rt_log("rt materials: scanned %zu cached shader variants off the render thread; %u pipelines ready, %u unsupported/failed so far",
                    warm_count,prepared,failed);
            }
            continue;
        }
        plat_mutex_unlock(&M.lock);
        if (run_job(job)) prepared++;else failed++;
        restore_banks();
    }
}
int vk_rt_material_cache_init(VkCtx *context) {
    if (M.worker) return M.context==context;
    if (!context || !context->has_rt_material_derivatives) return 0;
    M.context=context;M.stop=0;nvn_hm_init(&M.entries,65);
    M.worker=plat_thread_new(material_worker,NULL,"RT native materials");
    if (!M.worker) { clear_entries();M.context=NULL;return 0; }
    M.bank_worker=plat_thread_new(bank_worker,NULL,"RT material banks");
    { const char *v=getenv("XCX_RT_MATERIAL_THREADS");int n=v?atoi(v):(int)plat_cpu_count()/3;if (n>8) n=8;if (n<0) n=0;
      for (int i=0;i<n && i<8;i++) M.helpers[i]=plat_thread_new(material_helper,NULL,"RT native materials helper");
      rt_log("rt materials: %d helper threads beside the program worker",n); }
    if (!M.bank_worker) rt_log("rt materials: no bank thread; shader banks are not built");
    M.merge_worker=plat_thread_new(bank_worker,&M,"RT material bank joins");
    return 1;
}
static VkDescriptorType descriptor_type(int kind,const GfxShaderRes *r) {
    int buffer=(r->type&255)==2;
    if (kind==GFX_RES_UBO) return VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;
    if (kind==GFX_RES_SSBO) return VK_DESCRIPTOR_TYPE_STORAGE_BUFFER;
    if (kind==GFX_RES_TEX) return buffer?VK_DESCRIPTOR_TYPE_UNIFORM_TEXEL_BUFFER:
        r->separate?VK_DESCRIPTOR_TYPE_SAMPLED_IMAGE:VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
    return buffer?VK_DESCRIPTOR_TYPE_STORAGE_TEXEL_BUFFER:VK_DESCRIPTOR_TYPE_STORAGE_IMAGE;
}
static VkRtMaterial *cache_request(const GfxShader *shader,int *state,uint32_t *reason,int vertex,const GfxShader *paired_vertex) {
    if (state) *state=-1;if (reason) *reason=RT_MATERIAL_SHADER_INVALID;
    // context is established before starting the worker; its first prewarm may
    // execute before plat_thread_new has returned the worker handle to init.
    if (!M.context || !shader || gfx_shader_stage(shader)!=((vertex && vertex!=3)?GFX_STAGE_VS:GFX_STAGE_FS)) return NULL;
    uint8_t key[65]={0};key[64]=(uint8_t)vertex;const uint8_t *shader_key=gfx_shader_key(shader);if (!shader_key) return NULL;
    memcpy(key,shader_key,32);
    if (paired_vertex) {
        if ((vertex && vertex!=3) || gfx_shader_stage(paired_vertex)!=GFX_STAGE_VS || !gfx_shader_key(paired_vertex)) return NULL;
        memcpy(key+32,gfx_shader_key(paired_vertex),32);
    }
    plat_mutex_lock(&M.lock);MaterialJob *job=nvn_hm_get(&M.entries,key);
    if (!job) {
        job=calloc(1,sizeof *job);
        if (job) {
            job->source_only=vertex==3;job->vertex=vertex==3?0:vertex;job->pair=paired_vertex!=NULL;job->cutout=!vertex && gfx_shader_discards(shader);
            job->request_kind=(uint8_t)vertex;job->paired=paired_vertex!=NULL;
            if (gfx_shader_input_id(shader)) memcpy(job->fragment_iid,gfx_shader_input_id(shader),32);
            if (paired_vertex && gfx_shader_input_id(paired_vertex)) memcpy(job->vertex_iid,gfx_shader_input_id(paired_vertex),32);
            memcpy(job->key,key,sizeof key);const uint32_t *words=gfx_shader_spirv(shader,&job->word_count);
            const uint32_t *vertex_words=paired_vertex?gfx_shader_spirv(paired_vertex,&job->vertex_count):NULL;
            uint64_t count=paired_vertex?2:1;
            const GfxShader *stages[]={shader,paired_vertex};
            for (unsigned stage=0;stage<2;stage++) if (stages[stage])
                for (int kind=0;kind<GFX_RES_KINDS;kind++) { const GfxShaderRes *r;count+=(uint32_t)gfx_shader_resources(stages[stage],kind,&r); }
            if (words && job->word_count<=SIZE_MAX/4 && count<=UINT32_MAX && count<=SIZE_MAX/sizeof *job->bindings &&
                (!paired_vertex || (vertex_words && job->vertex_count<=SIZE_MAX/4))) {
                job->words=malloc((size_t)job->word_count*4);job->bindings=calloc((size_t)count,sizeof *job->bindings);
                if (paired_vertex) job->vertex_words=malloc((size_t)job->vertex_count*4);
            }
            if (job->words && job->bindings && (!paired_vertex || job->vertex_words)) {
                memcpy(job->words,words,(size_t)job->word_count*4);
                if (paired_vertex) memcpy(job->vertex_words,vertex_words,(size_t)job->vertex_count*4);
                if (paired_vertex) {
                    memcpy(job->vertex_input,gfx_shader_input_id(paired_vertex),32);
                    memcpy(job->fragment_input,gfx_shader_input_id(shader),32);
                    for (unsigned stage=0;stage<2;stage++) for (unsigned kind=0;kind<2;kind++) {
                        const GfxShaderRes *r=NULL;int count=gfx_shader_resources(stages[stage],kind?GFX_RES_TEX:GFX_RES_UBO,&r);
                        if (count>0 && (size_t)count<=SIZE_MAX/sizeof *r) {
                            job->unlit_resources[stage][kind]=malloc((size_t)count*sizeof *r);
                            if (job->unlit_resources[stage][kind]) {
                                memcpy(job->unlit_resources[stage][kind],r,(size_t)count*sizeof *r);
                                job->unlit_count[stage][kind]=(uint32_t)count;
                            }
                        }
                    }
                    const GfxShaderRes *uniforms=NULL;int n=gfx_shader_resources(paired_vertex,GFX_RES_UBO,&uniforms);
                    if (n>0 && (size_t)n<=SIZE_MAX/sizeof *uniforms) {
                        job->vertex_uniforms=malloc((size_t)n*sizeof *uniforms);
                        if (job->vertex_uniforms) { memcpy(job->vertex_uniforms,uniforms,(size_t)n*sizeof *uniforms);job->vertex_uniform_count=(uint32_t)n; }
                    }
                }
                uint32_t at=0;
                for (unsigned stage=0;stage<2;stage++) if (stages[stage]) {
                    uint32_t set=stage?3:0;
                    job->bindings[at++]=(VkRtMaterialBinding){set,{0,VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1,VK_SHADER_STAGE_COMPUTE_BIT,NULL}};
                    for (int kind=0;kind<GFX_RES_KINDS;kind++) {
                        const GfxShaderRes *r;int n=gfx_shader_resources(stages[stage],kind,&r);
                        for (int i=0;i<n;i++) job->bindings[at++]=(VkRtMaterialBinding){r[i].set+set,
                            {r[i].binding,descriptor_type(kind,r+i),r[i].count?r[i].count:1,VK_SHADER_STAGE_COMPUTE_BIT,NULL}};
                    }
                }
                job->binding_count=at;
                // Source-only pairs belong to geometry whose independent VS/FS
                // evaluators are already ready. Preparing their metadata removes
                // legacy commands; it does not compile another Vulkan pipeline.
                if(job->source_only){job->next=M.head;M.head=job;if(!M.tail)M.tail=job;}
                else {if (M.tail) M.tail->next=job;else M.head=job;M.tail=job;}
                plat_cond_broadcast(&M.wake);
            } else {
                free(job->vertex_words);free(job->words);free(job->bindings);job->vertex_words=NULL;job->words=NULL;job->bindings=NULL;
                job->state=-1;job->reason=RT_MATERIAL_SHADER_MEMORY;
            }
            job->all_next=M.all;M.all=job;nvn_hm_put(&M.entries,key,job);
        }
    }
    VkRtMaterial *pipeline=job?job->pipeline:NULL;
    if (state) *state=job?job->state:-1;if (reason) *reason=job?job->reason:RT_MATERIAL_SHADER_MEMORY;
    plat_mutex_unlock(&M.lock);return pipeline;
}
VkRtMaterial *vk_rt_material_cache_request(const GfxShader *shader,int *state,uint32_t *reason) {
    return cache_request(shader,state,reason,0,NULL);
}
VkRtMaterial *vk_rt_vertex_cache_request(const GfxShader *shader,int *state,uint32_t *reason) {
    return cache_request(shader,state,reason,1,NULL);
}
VkRtMaterial *vk_rt_preparation_cache_request(const GfxShader *shader,int *state,uint32_t *reason) {
    return cache_request(shader,state,reason,2,NULL);
}
VkRtMaterial *vk_rt_material_pair_cache_request(const GfxShader *fragment,const GfxShader *vertex,int *state,uint32_t *reason) {
    if (!vertex) { if (state) *state=-1;return NULL; }
    return cache_request(fragment,state,reason,0,vertex);
}
VkRtMaterial *vk_rt_material_pair_source_cache_request(const GfxShader *fragment,const GfxShader *vertex,int *state,uint32_t *reason) {
    if(!vertex){if(state)*state=-1;return NULL;}
    return cache_request(fragment,state,reason,3,vertex);
}
// Native colour banks replace a whole separate vertex command stream. Let
// already queued cheap source-only metadata finish, then publish that bank
// before unrelated standalone pipelines. Never move a running job.
static void prioritize_native_bank(MaterialJob *job) {
    int native=0;
    for(uint32_t i=0;i<job->bank_count;i++)native|=vk_rt_material_has_native_vertex(job->bank_members[i]);
    if(!native)return;
    MaterialJob **slot=&M.head,*previous=NULL;
    while(*slot && *slot!=job){previous=*slot;slot=&(*slot)->next;}
    if(!*slot)return;
    *slot=job->next;if(M.tail==job)M.tail=previous;
    slot=&M.head;
    while(*slot && (*slot)->source_only)slot=&(*slot)->next;
    job->next=*slot;*slot=job;if(!job->next)M.tail=job;
}
static int compare_program_key(const void *key,const void *member) {
    uintptr_t x=(uintptr_t)key,y=(uintptr_t)*(VkRtMaterial *const*)member;return x<y?-1:x>y;
}
VkRtMaterial *vk_rt_material_bank_request(VkRtMaterial *const *programs,uint32_t count,int *state) {
    return bank_request(programs,count,state,0);
}
// exact: a remembered bank, asked for with exactly its members so that the caches of the last launch answer.
static VkRtMaterial *bank_request(VkRtMaterial *const *programs,uint32_t count,int *state,int exact) {
    if(state)*state=-1;
    if(!M.worker || !programs || !count || count>32760)return NULL;
    for(uint32_t i=0;i<count;i++)if(!vk_rt_material_bank_compatible(programs[i]))return NULL;
    plat_mutex_lock(&M.lock);
    MaterialJob *job=NULL,*pending=NULL,*failed=NULL;int truncated=0;
    // A camera-dependent subset can use an existing bank without recompiling
    // it. Only the per-frame resource map selects active members. Prefer ready
    // banks over queued work; failed banks apply only to the identical cohort.
    for(MaterialJob *candidate=M.banks;candidate;candidate=candidate->bank_next) {
        if(candidate->bank_count<count)continue;
        uint32_t i=0,j=0;
        while(i<count && j<candidate->bank_count) {
            uintptr_t wanted=(uintptr_t)programs[i],present=(uintptr_t)candidate->bank_members[j++];
            if(wanted==present)i++;else if(wanted<present)break;
        }
        if(i!=count)continue;
        if(candidate->state==1 && (!job || candidate->bank_count<job->bank_count))job=candidate;
        else if(candidate->state==0 && (!pending || candidate->bank_count<pending->bank_count))pending=candidate;
        else if(candidate->state<0 && candidate->bank_count==count)failed=candidate;
    }
    if(!job)job=pending?pending:failed;
    // While the remembered members are still being compiled, a bank of what the camera has met so far would
    // only keep the bank thread from the remembered one.
    if(!job && M.restore_pending && !exact) { plat_mutex_unlock(&M.lock);return NULL; }
    // A colour bank is asked for with the programs no bank holds yet: the ones a ready, queued or running bank
    // of the kind holds are left out, so a new place costs a link of its new programs alone.
    VkRtMaterial **fresh=NULL;int kind=vk_rt_material_bank_kind(programs[0]);
    if(!job && !exact && kind!=2 && !M.stop && (fresh=malloc((size_t)count*sizeof *fresh))) {
        uint32_t n=0;
        for(uint32_t i=0;i<count;i++) {
            int held=0;
            for(MaterialJob *bank=M.banks;bank && !held;bank=bank->bank_next)
                // A join in the background (state 0, merge) holds nothing yet: its link is minutes, and a program
                // in view is not left without a ray material for it. Its first seconds are the exception, in
                // which a stored module answers.
                held=bank->bank_count && (bank->state==1 || (bank->state==0 && (!bank->merge || plat_now_ms()-bank->queued_ms<3000))) && bank_job_kind(bank)==kind &&
                    bsearch(programs[i],bank->bank_members,bank->bank_count,sizeof *bank->bank_members,compare_program_key)!=NULL;
            if(!held)fresh[n++]=programs[i];
        }
        int refused=0;
        for(MaterialJob *bank=M.banks;bank && n && !refused;bank=bank->bank_next)
            refused=bank->state<0 && bank->bank_count==n && !memcmp(bank->bank_members,fresh,(size_t)n*sizeof *fresh);
        if(!n || refused) { free(fresh);if(state)*state=n?-1:0;plat_mutex_unlock(&M.lock);return NULL; }
        // One link is bounded (BANK_LINK programs, some seconds): the rest is asked for again by the next
        // frame and follows as the next bank, so the first materials of a new place are there after one short
        // link instead of after the link of everything the place holds.
        truncated=n>BANK_LINK;if(truncated)n=BANK_LINK;
        programs=fresh;count=n;
    }
    if(!job && !M.stop && !exact) {
        // Coalesce requests only while they are still on the worker queue.
        // A running/ready bank is immutable. Camera discovery can add programs
        // without queuing a succession of nearly identical large compilations.
        for(MaterialJob *queued=M.head;queued;queued=queued->next) {
            if(!queued->bank_count || queued->merge || vk_rt_material_bank_kind(queued->bank_members[0])!=vk_rt_material_bank_kind(programs[0]))continue;
            uint32_t capacity=queued->bank_count+count;
            VkRtMaterial **merged=malloc((size_t)capacity*sizeof *merged);if(!merged)break;
            uint32_t i=0,j=0,n=0;
            while(i<queued->bank_count || j<count) {
                VkRtMaterial *next;
                if(j==count || (i<queued->bank_count && (uintptr_t)queued->bank_members[i]<(uintptr_t)programs[j]))next=queued->bank_members[i++];
                else next=programs[j++];
                if(!n || merged[n-1]!=next)merged[n++]=next;
            }
            if(n<=BANK_LINK) {free(queued->bank_members);queued->bank_members=merged;queued->bank_count=n;job=queued;break;}
            free(merged);
        }
    }
    if(!job && !M.stop && !exact && kind!=2 && !truncated) {
        // The new bank takes the members of the ready small banks with it, which it thereby replaces.
        uint64_t total=count;
        for(MaterialJob *bank=M.banks;bank;bank=bank->bank_next)
            if(bank_foldable(bank,kind))total+=bank->bank_count;
        VkRtMaterial **joined=total>count?malloc((size_t)total*sizeof *joined):NULL;
        if(joined) {
            uint64_t n=count;uint32_t unique=0;memcpy(joined,programs,(size_t)count*sizeof *joined);
            for(MaterialJob *bank=M.banks;bank;bank=bank->bank_next)
                if(bank_foldable(bank,kind)) {
                    memcpy(joined+n,bank->bank_members,(size_t)bank->bank_count*sizeof *joined);n+=bank->bank_count;
                }
            qsort(joined,(size_t)n,sizeof *joined,compare_programs);
            for(uint64_t i=0;i<n;i++)if(!unique || joined[unique-1]!=joined[i])joined[unique++]=joined[i];
            free(fresh);fresh=joined;programs=joined;count=unique;
        }
    }
    if(!job && !M.stop) {
        job=calloc(1,sizeof *job);
        if(job) {
            job->bank_members=malloc((size_t)count*sizeof *programs);
            if(!job->bank_members){free(job);job=NULL;}
            else {
                memcpy(job->bank_members,programs,(size_t)count*sizeof *programs);job->bank_count=count;
                job->merge=exact==2;job->queued_ms=plat_now_ms();
                job->all_next=M.all;M.all=job;job->bank_next=M.banks;M.banks=job;
                // Publish the first usable bank promptly. Once a ready bank
                // exists, finish queued source discoveries before relinking its
                // growing replacement. Otherwise each newly compiled program
                // schedules another large link ahead of the native pairs that
                // would eliminate separate vertex execution. Queued replacement
                // requests coalesce above; ready banks remain usable meanwhile.
                int ready_bank=0;
                for(MaterialJob *previous=M.banks;previous;previous=previous->bank_next)
                    if(previous->bank_count && previous->state==1 && previous->pipeline &&
                        vk_rt_material_bank_kind(previous->bank_members[0])==vk_rt_material_bank_kind(programs[0])){ready_bank=1;break;}
                if(ready_bank){if(M.tail)M.tail->next=job;else M.head=job;M.tail=job;}
                else {job->next=M.head;M.head=job;if(!M.tail)M.tail=job;}
                rt_log("rt unified material bank: queued %u native programs %s discovery backlog",count,ready_bank?"after":"ahead of");
                plat_cond_broadcast(&M.wake);
            }
        }
    }
    if(job && job->state==0)prioritize_native_bank(job);
    VkRtMaterial *result=job?job->pipeline:NULL;if(state)*state=job?job->state:-1;
    plat_mutex_unlock(&M.lock);free(fresh);return result;
}
VkRtMaterial *vk_rt_material_bank_available(VkRtMaterial *const *programs,uint32_t count) {
    if(!M.worker || !programs || !count)return NULL;
    plat_mutex_lock(&M.lock);
    VkRtMaterial *result=NULL;uint32_t best=0;
    for(MaterialJob *job=M.banks;job;job=job->bank_next) {
        if(job->state!=1 || !job->pipeline || !job->bank_count ||
            vk_rt_material_bank_kind(job->bank_members[0])!=vk_rt_material_bank_kind(programs[0]))continue;
        // The resident loop asks about one recipe at a time. The first match
        // is optimal and retains the tie order of the sorted intersection.
        if (count==1) {
            if (vk_rt_material_bank_index(job->pipeline,programs[0])==UINT32_MAX) continue;
            result=job->pipeline;break;
        }
        uint32_t i=0,j=0,matched=0;
        while(i<count && j<job->bank_count) {
            uintptr_t wanted=(uintptr_t)programs[i],present=(uintptr_t)job->bank_members[j];
            if(wanted==present){matched++;i++;j++;}
            else if(wanted<present)i++;else j++;
        }
        if(matched>best){best=matched;result=job->pipeline;}
    }
    plat_mutex_unlock(&M.lock);return result;
}
void vk_rt_material_cache_shutdown(void) {
    if (!M.worker) return;
    plat_mutex_lock(&M.lock);M.stop=1;plat_cond_broadcast(&M.wake);plat_mutex_unlock(&M.lock);
    plat_thread_join(M.worker);M.worker=NULL;
    for (int i=0;i<8;i++) if (M.helpers[i]) { plat_thread_join(M.helpers[i]);M.helpers[i]=NULL; }
    if (M.bank_worker) { plat_thread_join(M.bank_worker);M.bank_worker=NULL; }
    if (M.merge_worker) { plat_thread_join(M.merge_worker);M.merge_worker=NULL; }
    while (M.all) {
        MaterialJob *job=M.all;M.all=job->all_next;free(job->vertex_words);free(job->words);free(job->bindings);free(job->vertex_uniforms);
        free_unlit_resources(job);free(job->bank_members);
        vk_rt_material_destroy(job->pipeline);free(job);
    }
    vk_rt_material_program_banks_shutdown();
    clear_entries();M.head=M.tail=NULL;M.banks=NULL;M.context=NULL;
}
