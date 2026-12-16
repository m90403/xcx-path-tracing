// Original experiment code. Exact native program banks for the SPIRV-Tools
// linker; no game-derived shader instructions are embedded in this file.
#include <map>
#include <set>
#include <string>
#include <stdexcept>
#include <initializer_list>

namespace bank {
using Words=std::vector<uint32_t>;
using Modes=std::set<std::pair<uint32_t,uint32_t>>;
static void emit(Words &w,uint32_t op,std::initializer_list<uint32_t> args) {
    w.push_back(uint32_t(args.size()+1)<<16|op);w.insert(w.end(),args);
}
static size_t size(const uint32_t *w,size_t words,size_t i) {
    size_t n=w[i]>>16;
    if (!n || n>words-i) throw std::runtime_error("Invalid bank SPIR-V instruction");
    return n;
}
static std::string string(const uint32_t *p,size_t words) {
    const char *s=reinterpret_cast<const char*>(p);
    const char *end=static_cast<const char*>(std::memchr(s,0,words*4));
    if (!end) throw std::runtime_error("Unterminated bank symbol");
    return std::string(s,end);
}
static void symbol(Words &w,uint32_t id,const std::string &name,bool imported) {
    size_t n=(name.size()+4)/4,at=w.size();
    w.resize(at+n+4,0);w[at]=uint32_t(n+4)<<16|71;w[at+1]=id;w[at+2]=41;
    std::memcpy(w.data()+at+3,name.c_str(),name.size()+1);w.back()=imported;
}
static Words native(const uint32_t *w,size_t words,uint32_t index,bool vertex,
                    std::set<std::string> &canonical,Modes &modes) {
    if (!w || words<5 || w[0]!=0x07230203) throw std::runtime_error("Invalid native bank module");
    Words out(w,w+5);bool found=false;
    const std::string function=vertex?"rt_evaluate_vertex":"rt_evaluate";
    const std::set<std::string> shared={"rt_group","rt_local","rt_inputs","rt_outputs",
        "rt_resource_index","rt_vertex_inputs","rt_vertex_outputs"};
    for (size_t i=5;i<words;) {
        size_t n=size(w,words,i);uint32_t op=w[i]&65535;
        if (op==16 && n==4 && w[i+2]>=4459 && w[i+2]<=4463) modes.emplace(w[i+2],w[i+3]);
        if (op==71 && n>=5 && w[i+2]==41) {
            std::string name=string(w+i+3,n-4);
            if (w[i+n-1]==0) {
                if (name==function) { symbol(out,w[i+1],name+"_"+std::to_string(index),false);found=true;i+=n;continue; }
                if (!shared.count(name)) throw std::runtime_error("Unexpected native bank export: "+name);
                bool imported=canonical.count(name)!=0;canonical.insert(name);
                symbol(out,w[i+1],name,imported);i+=n;continue;
            }
        }
        out.insert(out.end(),w+i,w+i+n);i+=n;
    }
    if (!found) throw std::runtime_error("Missing native bank function");
    return out;
}
static Words dispatcher(uint32_t count,bool vertex) {
    if (!count || count>32760) throw std::runtime_error("Native bank exceeds SPIR-V switch encoding");
    uint32_t start=7+count,value=start+1,end=start+2,labels=start+3,calls=labels+count;
    Words w={0x07230203,0x00010600,0,calls+count,0};
    for (uint32_t cap:{1u,5u,5347u}) emit(w,17,{cap});
    emit(w,14,{5348,1});std::string function=vertex?"rt_evaluate_vertex":"rt_evaluate";
    symbol(w,5,"rt_program",vertex);symbol(w,6,function,false);
    for (uint32_t i=0;i<count;i++)symbol(w,7+i,function+"_"+std::to_string(i),true);
    emit(w,19,{1});emit(w,21,{2,32,0});emit(w,32,{3,6,2});emit(w,33,{4,1});emit(w,59,{3,5,6});
    for (uint32_t i=0;i<count;i++){emit(w,54,{1,7+i,0,4});emit(w,56,{});}
    emit(w,54,{1,6,0,4});emit(w,248,{start});emit(w,61,{2,value,5});emit(w,247,{end,0});
    w.insert(w.end(),{(3+count*2)<<16|251,value,end});
    for (uint32_t i=0;i<count;i++)w.insert(w.end(),{i,labels+i});
    for (uint32_t i=0;i<count;i++){emit(w,248,{labels+i});emit(w,57,{1,calls+i,7+i});emit(w,249,{end});}
    emit(w,248,{end});emit(w,253,{});emit(w,56,{});return w;
}
static Words empty_vertex(uint32_t index) {
    Words w={0x07230203,0x00010600,0,5,0};
    for (uint32_t cap:{1u,5u,5347u})emit(w,17,{cap});emit(w,14,{5348,1});
    symbol(w,3,"rt_evaluate_vertex_"+std::to_string(index),false);
    emit(w,19,{1});emit(w,33,{2,1});emit(w,54,{1,3,0,2});emit(w,248,{4});emit(w,253,{});emit(w,56,{});return w;
}
static Words preparation(const uint32_t *w,size_t words,const uint32_t *masks,uint32_t count) {
    if (!w || words<5 || !masks || !count || count>32760 || !w[3] || w[3]>UINT32_MAX-count*4-16)
        throw std::runtime_error("Invalid native bank preparation input");
    uint32_t gather=0,program=0,uint_type=0,void_type=0,count_id=0,next=w[3];
    for (size_t i=5;i<words;) {
        size_t n=size(w,words,i);uint32_t op=w[i]&65535;
        if (op==5 && n>=3) {
            std::string name=string(w+i+2,n-2);
            if (name.rfind("rt_bank_gather(",0)==0) gather=w[i+1];
            if (name=="rt_program") program=w[i+1];
        }
        if (op==21 && n==4 && w[i+2]==32 && w[i+3]==0) uint_type=w[i+1];
        if (op==19 && n==2) void_type=w[i+1];
        if (op==71 && n==4 && w[i+2]==1 && w[i+3]==1480800259) count_id=w[i+1];
        i+=n;
    }
    if (!gather || !program || !uint_type || !void_type || !count_id)
        throw std::runtime_error("Kernel lacks native bank preparation interface");
    struct Group {uint32_t constant,label;std::vector<uint32_t> programs;};
    std::map<uint32_t,Group> groups;Words constants;
    for (uint32_t i=0;i<count;i++)groups[masks[i]].programs.push_back(i);
    for (auto &item:groups) {
        item.second.constant=next++;item.second.label=next++;
        emit(constants,43,{uint_type,item.second.constant,item.first});
    }
    Words out(w,w+5);bool declared=false,in_gather=false,replaced=false,count_replaced=false;
    for (size_t i=5;i<words;) {
        size_t n=size(w,words,i);uint32_t op=w[i]&65535;
        if (op==71 && n==4 && w[i+1]==count_id && w[i+2]==1) {i+=n;continue;}
        if (op==50 && n==4 && w[i+2]==count_id) {
            emit(out,43,{w[i+1],count_id,count});count_replaced=true;i+=n;continue;
        }
        if (op==54) {
            if (!declared){out.insert(out.end(),constants.begin(),constants.end());declared=true;}
            in_gather=n==5 && w[i+2]==gather;
        }
        if (in_gather && op==57) {
            if (replaced || n<5 || w[i+1]!=void_type) throw std::runtime_error("Unexpected bank preparation function body");
            uint32_t selector=next++,merge=next++,mask_pointer=w[i+n-1];
            emit(out,61,{uint_type,selector,program});emit(out,247,{merge,0});
            out.insert(out.end(),{(3+count*2)<<16|251,selector,merge});
            for (const auto &item:groups)for (uint32_t p:item.second.programs)out.insert(out.end(),{p,item.second.label});
            for (const auto &item:groups) {
                emit(out,248,{item.second.label});emit(out,62,{mask_pointer,item.second.constant});
                size_t at=out.size();out.insert(out.end(),w+i,w+i+n);out[at+2]=next++;
                emit(out,249,{merge});
            }
            emit(out,248,{merge});replaced=true;i+=n;continue;
        }
        // The shipped wrapper contains exactly one void call and return. Fail
        // explicitly if later kernel edits invalidate the specialization shape.
        if (in_gather && replaced && op!=253 && op!=56)
            throw std::runtime_error("Bank preparation call has an unexpected consumer");
        out.insert(out.end(),w+i,w+i+n);if (op==56)in_gather=false;i+=n;
    }
    if (!replaced || !count_replaced)throw std::runtime_error("Bank preparation was not specialized");
    out[3]=next;return out;
}
} // namespace bank

// Input libraries have already received native shader/descriptor translation.
// No compiler process, resource writes, or render-thread work is performed here.
API uint32_t *xcx_rt_link_bank(const uint32_t *kernel,size_t kernel_words,
    const uint32_t *const *fragments,const size_t *fragment_words,
    const uint32_t *const *vertices,const size_t *vertex_words,
    const uint32_t *input_masks,uint32_t programs,size_t *count,char *error,size_t error_size) {
    if (count)*count=0;if(error && error_size)error[0]=0;
    try {
        if (!count || !fragments || !fragment_words || !input_masks || !programs || programs>32760 || (vertices && !vertex_words))
            throw std::runtime_error("Invalid bank module list");
        std::vector<bank::Words> storage;
        storage.push_back(bank::preparation(kernel,kernel_words,input_masks,programs));
        storage.push_back(bank::dispatcher(programs,false));
        std::set<std::string> canonical;bank::Modes controls;
        for (unsigned stage=0;stage<(vertices?2u:1u);stage++)for(uint32_t i=0;i<programs;i++) {
            // Captured-varying programs never call a native vertex function;
            // their geometry.vertex_source is zero. Keep their selector valid
            // without substituting a different program's vertex arithmetic.
            if(stage && !vertices[i] && !vertex_words[i]){storage.push_back(bank::empty_vertex(i));continue;}
            bank::Modes modes;
            storage.push_back(bank::native(stage?vertices[i]:fragments[i],stage?vertex_words[i]:fragment_words[i],i,stage!=0,canonical,modes));
            if (!stage && !i)controls=modes;
            if (modes!=controls)throw std::runtime_error("Native floating-point controls differ; separate compatible banks required");
        }
        if(vertices)storage.push_back(bank::dispatcher(programs,true));
        std::vector<const uint32_t*> modules;std::vector<size_t> lengths;
        for (auto &s:storage){modules.push_back(s.data());lengths.push_back(s.size());}
        return link_modules(modules.data(),lengths.data(),modules.size(),count,error,error_size);
    } catch (const std::exception &e) {
        if(error && error_size)std::snprintf(error,error_size,"bank link: %s",e.what());
    } catch (...) {
        if(error && error_size)std::snprintf(error,error_size,"unknown bank link exception");
    }
    return nullptr;
}
