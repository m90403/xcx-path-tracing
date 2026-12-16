// Included by menu.cpp. The graphics page, mini monitor and preset store share
// the normal ImGui, cfg and perfmon lifetimes. No input polling of our own.
#include "pt_preset.h"
static bool pt_page,pt_focus;
static int pt_group,pt_naming=-1;
static char pt_note[128];
static const ImVec4 pt_cyan(0.33f,0.88f,0.98f,1);
static const char *pt_presets[]={"Standard Recomp","Path Tracing Performance","Path Tracing Balanced","Path Tracing Quality","Custom"};
static const char *pt_groups[]={"Lighting","Materials","Shadows","Sampling","Compare"};
static const char *pt_modes[]={"Standard Recomp","Hybrid path tracing","Full replacement"};
static const char *pt_views[]={"Final image","Original lighting","Traced direct","Indirect light","Reflections","Emission + spill","Spill only"};
static const char *pt_keys[]={"XCX_PT_SLOT1","XCX_PT_SLOT2","XCX_PT_SLOT3","XCX_PT_SLOT4","XCX_PT_SLOT5","XCX_PT_SLOT6"};
static const char *pt_sample_names[]={"Rotate paths","1 per type","2 per type","4 per type"};
static const char *pt_rates[]={"Half + far quarter","Half pixels","All pixels","Half + far sixth","Half + far eighth"};
static const char *pt_sun[]={"1 ray / hard","2 rays","4 rays","8 rays"};

static void pt_put(const char *key,int value) {
    char text[24];snprintf(text,sizeof text,"%d",value);
    if (strcmp(cfg_value(key),text)) cfg_set(key,text);
}
static PtOptions pt_read() {
    PtOptions options={};
#define PT_GET(key,lo,hi,p,b,q) options.key=ImClamp(cfg_int("XCX_PT_" #key),lo,hi);
    PT_FIELDS(PT_GET)
#undef PT_GET
    return options;
}
static void pt_apply(const PtOptions &options,int preset) {
    pt_edit(1);
#define PT_SET(key,lo,hi,p,b,q) pt_put("XCX_PT_" #key,options.key);
    PT_FIELDS(PT_SET)
#undef PT_SET
    pt_put("XCX_PT_PRESET",preset);
    pt_edit(0);
    opt_save_soon();
}
static void pt_select(int preset) {
    PtOptions options=pt_read();
    if (preset==0) options.ENABLE=0;
    if (preset==4) options.ENABLE=1;
    if (preset>=1 && preset<=3) {
#define PT_DEFAULT(key,lo,hi,p,b,q) options.key=preset==1?p:preset==2?b:q;
        PT_FIELDS(PT_DEFAULT)
#undef PT_DEFAULT
    }
    pt_apply(options,preset);pt_note[0]=0;
}

static bool pt_slot(int slot,PtOptions &out,const char **name) {
    return pt_decode_preset(cfg_value(pt_keys[slot]),&out,name)!=0;
}
static void pt_store(int slot,const char *name) {
    PtOptions options=pt_read();
    char value[384];
    if (!pt_encode_preset(value,sizeof value,&options,name,slot)) {
        snprintf(pt_note,sizeof pt_note,"Preset too long. Slot %d unchanged.",slot+1);
        return;
    }
    cfg_set(pt_keys[slot],value);
    snprintf(pt_note,sizeof pt_note,cfg_save()?"Saved to slot %d":"Slot %d could not be written",slot+1);
    rt_log("pt menu: %s",pt_note);
}
static void pt_load(int slot) {
    PtOptions loaded;const char *name;
    if (!pt_slot(slot,loaded,&name)) return;
    pt_apply(loaded,loaded.ENABLE?4:0);
    snprintf(pt_note,sizeof pt_note,"Loaded %s",name);
    rt_log("pt menu: loaded slot %d",slot+1);
}
static void pt_finish_name() {
    if (pt_naming<0) return;
    char name[100];
    int answer=menu_text_poll(name,sizeof name);
    if (answer>0) pt_store(pt_naming,name);
    if (answer) {pt_naming=-1;pt_focus=true;}
}
static void pt_library() {
    if (ImGui::Button("Save preset...")) ImGui::OpenPopup("Save to slot");
    ImGui::SameLine();
    if (ImGui::Button("Load preset...")) ImGui::OpenPopup("Load slot");
    ImGui::SameLine();
    if (ImGui::Button("Reset defaults")) {pt_select(1);snprintf(pt_note,sizeof pt_note,"Defaults restored. Saved slots kept.");}
    for (int mode=0;mode<2;mode++) {
        if (!ImGui::BeginPopup(mode?"Load slot":"Save to slot")) continue;
        for (int i=0;i<6;i++) {
            PtOptions data;const char *name=nullptr;bool valid=pt_slot(i,data,&name);
            char label[160];snprintf(label,sizeof label,"%d    %s%s###slot%d",i+1,!mode && valid?"Replace  ":"",valid?name:"Empty",i);
            if (ImGui::Selectable(label,false,mode && !valid?ImGuiSelectableFlags_Disabled:0)) {
                if (mode) pt_load(i);
                else {
                    char suggested[100];snprintf(suggested,sizeof suggested,"Preset %d",i+1);
                    pt_naming=i;
                    menu_text_begin("Name this path tracing preset",valid?name:suggested,24,1,0,0);
                }
            }
        }
        ImGui::EndPopup();
    }
}

static void pt_draw(uint32_t w,uint32_t h,float scale) {
    bool popup=ImGui::IsPopupOpen(nullptr,ImGuiPopupFlags_AnyPopupId);
    bool active=ImGui::IsAnyItemActive();
    const float pad=14*scale;
    float width=ImMin(w-2*pad,654*scale);
    ImGui::SetNextWindowPos(ImVec2(w-pad,pad),ImGuiCond_Always,ImVec2(1,0));
    ImGui::SetNextWindowSize(ImVec2(width,ImMin(h-2*pad,1052*scale)),ImGuiCond_Always);
    ImGui::SetNextWindowBgAlpha(0.95f);
    ImGui::Begin("##path-settings",nullptr,ImGuiWindowFlags_NoDecoration|ImGuiWindowFlags_NoMove|ImGuiWindowFlags_NoSavedSettings);
    ImGui::TextColored(pt_cyan,"GRAPHICS    /    PATH TRACING");
    ImGui::SameLine();
    ImGui::TextDisabled("   Live preview");
    int preset=ImClamp(cfg_int("XCX_PT_PRESET"),0,4);
    if (pt_focus) { ImGui::SetKeyboardFocusHere();pt_focus=false; }
    ImGui::SetNextItemWidth(-1);
    if (ImGui::Combo("##Preset",&preset,pt_presets,5)) pt_select(preset);
    if (ImGui::IsItemHovered() || ImGui::IsItemFocused()) {
        if (preset==3) snprintf(pt_note,sizeof pt_note,"Quality traces all path types. Very high GPU cost.");
    }
    pt_library();
    constexpr int groups=IM_ARRAYSIZE(pt_groups);
    if (!popup) {
        int step=ImGui::IsKeyPressed(ImGuiKey_GamepadR1)||ImGui::IsKeyPressed(ImGuiKey_E)?1:
                 ImGui::IsKeyPressed(ImGuiKey_GamepadL1)||ImGui::IsKeyPressed(ImGuiKey_Q)?-1:0;
        pt_group=(pt_group+step+groups)%groups;
    }
    ImGui::Spacing();
    float cell=(ImGui::GetContentRegionAvail().x-(groups-1)*ImGui::GetStyle().ItemSpacing.x)/groups;
    ImGui::PushStyleVar(ImGuiStyleVar_FramePadding,ImVec2(4*scale,ImGui::GetStyle().FramePadding.y));
    for (int i=0;i<groups;i++) {
        if (i) ImGui::SameLine();
        if (i==pt_group) ImGui::PushStyleColor(ImGuiCol_Button,ImVec4(.04f,.41f,.51f,1));
        bool pick=ImGui::Button(pt_groups[i],ImVec2(cell,0));
        if (i==pt_group) ImGui::PopStyleColor();
        if (pick) pt_group=i;
    }
    ImGui::PopStyleVar();
    PtOptions opt=pt_read();
    const char *tip=nullptr;
    ImGui::Separator();
    bool dirty=false;
    auto row=[&](const char *title,int &value,int lo,int hi,const char *fmt,const char **labels,const char *help) {
        ImGui::PushID(title);
        ImGui::AlignTextToFramePadding();ImGui::TextUnformatted(title);
        bool hovered=ImGui::IsItemHovered(ImGuiHoveredFlags_AllowWhenDisabled);
        ImGui::SameLine(ImGui::GetWindowWidth()*.465f);ImGui::SetNextItemWidth(-1);
        if (labels) dirty|=ImGui::Combo("##choice",&value,labels,hi+1);
        else if (fmt) dirty|=ImGui::SliderInt("##value",&value,lo,hi,fmt,ImGuiSliderFlags_AlwaysClamp);
        else {bool flag=value!=0;if (ImGui::Checkbox("##toggle",&flag)) {value=flag;dirty=true;}}
        if (hovered || ImGui::IsItemHovered(ImGuiHoveredFlags_AllowWhenDisabled)||ImGui::IsItemFocused()||ImGui::IsItemActive()) tip=help;
        ImGui::PopID();
    };
    // Keep the renderer and diagnostic selectors visible when a page scrolls.
    int mode=opt.ENABLE?opt.MODE+1:0;
    row("Lighting model",mode,0,IM_ARRAYSIZE(pt_modes)-1,nullptr,pt_modes,
        "Standard stops tracing. Hybrid adjusts the game's lighting. Full rebuilds deferred surface light. Both traced modes cost more.");
    if (mode!=(opt.ENABLE?opt.MODE+1:0)) {
        opt.ENABLE=mode!=0;
        if (mode) opt.MODE=mode-1;
        opt.VIEW=0;
    }
    ImGui::BeginDisabled(!opt.ENABLE);
    int view=opt.ENABLE?opt.VIEW:0;
    row("Lighting view",view,0,IM_ARRAYSIZE(pt_views)-1,nullptr,pt_views,
        "Original pauses tracing. Other views show individual light contributions on deferred surfaces. Most ray work stays active.");
    if (opt.ENABLE) opt.VIEW=view;
    ImGui::EndDisabled();
    ImGui::Separator();
    float footer=ImGui::GetFrameHeightWithSpacing()*2+ImGui::GetTextLineHeightWithSpacing()*3+pad;
    ImGui::PushID(pt_group);
    ImGui::BeginChild("##pt-rows",ImVec2(0,ImMax(50.f,ImGui::GetContentRegionAvail().y-footer)),ImGuiChildFlags_NavFlattened);
    int was_enabled=opt.ENABLE;
    row("Path tracing",opt.ENABLE,0,1,nullptr,nullptr,"Each launch starts in Full replacement with material reflections off. Off uses Standard Recomp. On resumes the selected model.");
    if (was_enabled!=opt.ENABLE) opt.VIEW=0;
    ImGui::BeginDisabled(!opt.ENABLE || opt.VIEW==1);
    if (pt_group==0) {
        ImGui::BeginDisabled(!opt.MODE || opt.VIEW!=0);
        row("SDR highlights",opt.ROLLOFF,0,1,nullptr,nullptr,"Compress bright highlights before white clipping in Full replacement. Keeps shadow exposure. No effect on HDR10. Minimal cost.");
        ImGui::EndDisabled();
        ImGui::BeginDisabled(!opt.MODE);
        int night=ImClamp(cfg_int("XCX_PT_NIGHT"),0,150);
        int previousNight=night;
        row("Night highlights",night,0,150,"%d %%",nullptr,"Full only, 19:00 to 05:00 in game. Soft highlights on glossy surfaces without sunlight. Both reflection controls must be off. Zero restores the old look. Saved separately.");
        if (night!=previousNight) pt_put("XCX_PT_NIGHT",night);
        row("Sun intensity",opt.KEY,0,200,"%d %%",nullptr,"Full only. Scales direct, reflected and bounced sunlight. Sky, emitters and lamps stay separate. No extra rays.");
        ImGui::EndDisabled();
        row("Global illumination",opt.GI,0,100,"%d %%",nullptr,opt.MODE?
            "Controls traced diffuse bounce in full replacement. No extra rays.":
            "How much traced diffuse lighting replaces the game's lighting. Same tracing cost.");
        row("Indirect light",opt.INDIRECT,0,400,"%d %%",nullptr,"Scales diffuse bounce. Full replacement keeps light spill separate. Needs GI. No extra rays.");
        row("Ambient fill",opt.AMBIENT,0,200,"%d %%",nullptr,"Restores the game's diffuse fill from its combined ambient and local light buffer. May duplicate nearby light. No extra rays.");
        row("Emitter brightness",opt.EMIT,0,800,"%d %%",nullptr,"Brightens glowing panels and their bloom. Try 350% on a Skell. Light spill has its own control. Separate particle effects keep their brightness.");
        row("Light spill",opt.SPILL,0,800,"%d %%",nullptr,"Tints nearby surfaces from visible panels and sampled lights. Use Spill only to see the effect. Zero skips panel rays.");
        ImGui::BeginDisabled(opt.MODE!=0);
        row("Sun / shade contrast",opt.GRADE,0,150,"%d %%",nullptr,"Hybrid only. Warm sunlight and cooler shadows. Zero removes the V334 colour treatment. No extra rays.");
        ImGui::EndDisabled();
        static const char *depths[]={"1   Surface","2   + sky bounce"};
        int depth=opt.DEPTH-1;
        row("Max bounce depth",depth,0,1,nullptr,depths,"A second ray from a material hit samples the sky. Opaque blockers stop it. Higher GPU cost.");
        opt.DEPTH=depth+1;
    } else if (pt_group==1) {
        static const char *waterModes[]={"Off","Natural","Strong"};
        row("Water reflections",opt.WATER,0,2,nullptr,waterModes,"Natural uses the original V340 angle response. Strong shows nearby reflections more clearly. Both need visible geometry and cost GPU time over water.");
        row("Reflection intensity",opt.REFLECT,0,500,opt.REFLECT?"%d %%":"Off (%d %%)",nullptr,
            "0% stops surface rays. Water is separate. Rotate paths spends them on bounce and emission. Raise this slider or load a saved preset with reflections to enable.");
        row("Roughness",opt.ROUGH,25,200,"%d %%",nullptr,"Lower values sharpen reflection rays. Higher values spread them. Similar cost.");
        row("Metal response",opt.METAL,0,300,"%d %%",nullptr,"Reflection strength on high-specular materials such as armour. Skin is excluded. Low cost.");
        row("Reflection reach",opt.RANGE,0,3000,"%d m",nullptr,"Maximum reflected ray length. Zero is unlimited. Short rays can miss distant objects and return sky.");
        static const char *cutout[]={"Fast outlines","Exact sharp hits"};
        static const char *miss[]={"Captured sky","Game probe"};
        row("Reflection misses",opt.PROBE,0,1,nullptr,miss,"Where a reflection finds no surface, use the current sky or the older game's environment texture. Similar cost.");
        row("Reflection quality",opt.CUTOUT,0,1,nullptr,cutout,"Exact mode tests cutout edges in sharp reflections instead of the majority opacity. Costs more near foliage.");
    } else if (pt_group==2) {
        row("Sun shadow quality",opt.SUN,0,3,nullptr,pt_sun,"Rays across the sun disc. More rays smooth edges and cost more. One ray or zero softness gives hard shadows.");
        row("Softness  (0.01 deg)",opt.SOFT,0,300,"%d",nullptr,"Apparent sun radius in hundredths of a degree. Requires two or more sun rays for soft edges. Wider shadows can cost more.");
        row("Shadow distance",opt.DIST,10,10000,"%d m",nullptr,"Beyond this range Hybrid keeps original shadows and Full assumes sunlight. Shorter can save work. Default 10000 m.");
        static const char *contact[]={"Off","1 ray","3 rays","7 rays"};
        row("Contact shadows",opt.CONTACT,0,3,nullptr,contact,"Short, close-range occlusion rays in sunlight. Helps ground feet and small details. Costs more per ray.");
    } else if (pt_group==3) {
        row("Bounce samples",opt.SAMPLES,0,3,nullptr,pt_sample_names,"Rotate one ray per sampled pixel. Per-type traces all paths on all pixels. Very heavy. Four per type can drop below 5 FPS.");
        int rate=opt.SAMPLES?2:opt.RATE;
        ImGui::BeginDisabled(opt.SAMPLES!=0);
        row("Ray pixel coverage",rate,0,4,nullptr,pt_rates,"Rotating mode only. Change the share of pixels traced each frame, independently of DLSS. All pixels costs most.");
        if (!opt.SAMPLES) opt.RATE=rate;
        ImGui::BeginDisabled(rate==1 || rate==2);
        row("Far rate after",opt.FAR_START,1,500,"%d m",nullptr,"Far coverage begins here. Sixth and eighth reuse lighting longer and can add noise during motion. Geometry and DLSS resolution stay unchanged.");
        ImGui::EndDisabled();ImGui::EndDisabled();
        static const char *frames[]={"8 frames","24 frames","48 frames","63 frames"};
        row("Temporal history",opt.HISTORY,0,3,nullptr,frames,"Longer diffuse history reduces noise but reacts more slowly. Little change in GPU cost.");
        static const char *filter[]={"Off","4 neighbours","28 neighbours"};
        row("Diffuse denoiser",opt.FILTER,0,2,nullptr,filter,"Spatial filter on bounced light. More neighbours smooth noise at higher cost. Off keeps temporal accumulation.");
        row("Ray Reconstruction",opt.RR,0,1,nullptr,nullptr,"Uses NVIDIA RR on supported DLSS scenes. First use can hitch. Monitor reports actual status. DLSS scale changes require restart.");
    } else {
        if (!opt.MODE) ImGui::TextDisabled("Select Full replacement to adjust these controls.");
        ImGui::BeginDisabled(!opt.MODE);
        row("Traced local lights",opt.LOCAL,0,200,"%d %%",nullptr,"Point and spot lights with traced visibility. Leaves glowing materials separate. No extra rays.");
        static const char *stale[]={"Sky light","Last sky mean","Black"};
        row("Missing sky",opt.SKY,0,2,nullptr,stale,"When sky data is stale, rays can use the scene's sky light colour, the last captured mean or black. Covered paths stay occluded.");
        row("Original fill",opt.AMBIENT,0,200,"%d %%",nullptr,"Same as Ambient fill on Lighting. Restores the original ambient and local light buffer. May double-count local lights. No extra rays.");
        row("Original shadows",opt.SHADOW,0,100,"%d %%",nullptr,"Mix the original sun mask back into direct sunlight. Contact rays remain separate. Same ray cost. No effect at night.");
        row("Original AO",opt.AO,0,100,"%d %%",nullptr,"Restore the game's ambient occlusion on top of traced shading. Can darken creases twice. Low cost.");
        row("Original reflections",opt.CUBE,0,100,"%d %%",nullptr,"Restore the original environment texture on reflective surfaces. Separate from ray misses. Low cost.");
        row("Original image mix",opt.NATIVE,0,100,"%d %%",nullptr,"Blend toward the game's lit surface with the current shadow mask. Rays still run. Use Standard Recomp for the unmodified renderer.");
        ImGui::EndDisabled();
    }
    ImGui::EndDisabled();
    if (dirty) {pt_apply(opt,opt.ENABLE?4:0);pt_note[0]=0;}
    ImGui::EndChild();
    ImGui::PopID();
    ImGui::Separator();
    ImGui::PushTextWrapPos(0);
    ImGui::TextColored(pt_cyan,"%s",!cfg_last_save_ok()?"Could not save settings. Check write access.":tip?tip:*pt_note?pt_note:
        "L / R or Q / E switches pages. A selects a control. Adjust with left / right. Changes save automatically.");
    ImGui::PopTextWrapPos();
    ImGui::SetCursorPosY(ImGui::GetWindowHeight()-2*ImGui::GetFrameHeightWithSpacing()-pad);
    bool monitor=!strcmp(cfg_value("XCX_PERF_OVERLAY"),"path");
    if (ImGui::Checkbox("Performance overlay",&monitor)) {cfg_set("XCX_PERF_OVERLAY",monitor?"path":"off");opt_save_soon();}
    ImGui::TextDisabled("Live here   /   Restart for DLSS scale");
    ImGui::SameLine();
    if (ImGui::Button("Back") || (!active && !popup && (ImGui::IsKeyPressed(ImGuiKey_Escape,false)||
        ImGui::IsKeyPressed(ImGuiKey_GamepadFaceRight,false)))) {pt_page=false;opt_focus_key("##ptpage");}
    ImGui::End();
}
static void pt_monitor(float scale) {
    PerfStats s;perfmon_snapshot(&s);
    unsigned out[2],scene[2];res_sizes(out,scene);
    unsigned status=pt_status();
    unsigned q=status>>4;
    const char *mode=q==5?"DLAA":q==2?"Quality":q==1?"Balanced":q==0?"Performance":"Ultra Perf";
    PtOptions v=pt_read();
    char util[24]="--",gpu[24]="--",mem[40]="--";
    if (s.gpu_pct>=0) snprintf(util,sizeof util,"%.0f%%",s.gpu_pct);
    if (s.gpu_ms>=0) snprintf(gpu,sizeof gpu,"%.2f ms",s.gpu_ms);
    if (s.vram_used_mb>=0) snprintf(mem,sizeof mem,"%.2f / %.1f GiB",s.vram_used_mb/1024,s.vram_total_mb/1024);
    ImGui::SetNextWindowPos(ImVec2(14*scale,14*scale),ImGuiCond_Always);
    ImGui::SetNextWindowBgAlpha(.82f);
    ImGui::Begin("##pt-meter",nullptr,ImGuiWindowFlags_NoInputs|ImGuiWindowFlags_NoDecoration|ImGuiWindowFlags_NoSavedSettings|
        ImGuiWindowFlags_AlwaysAutoResize|ImGuiWindowFlags_NoFocusOnAppearing);
    ImGui::TextColored(pt_cyan,"%.1f base FPS    %.2f ms",s.fps,s.frame_ms_avg);
    if (vk_sl_enabled()) {
        if (!vk_sl_available()) ImGui::TextUnformatted("DLSS FG unavailable");
        else if (vk_sl_multiplier() == 2)
            ImGui::TextColored(pt_cyan,"%.1f presented FPS    DLSS FG 2x",vk_sl_presented_fps());
        else ImGui::TextUnformatted("DLSS FG standby");
    }
    ImGui::Text("GPU  %s    %s",util,gpu);
    ImGui::Text("VRAM  %s",mem);
    ImGui::Text("%ux%u  >  %ux%u",scene[0],scene[1],out[0],out[1]);
    ImGui::Text("DLSS %s   RR %s",status&3?mode:"off",(status&3)==2?"on":v.RR && v.ENABLE && v.VIEW!=1?"inactive":"off");
    if (v.ENABLE && v.VIEW==1) ImGui::TextUnformatted("Original lighting");
    else if (status&4) {
        ImGui::TextUnformatted(pt_presets[ImClamp(cfg_int("XCX_PT_PRESET"),0,4)]);
        ImGui::TextUnformatted(pt_modes[v.MODE+1]);
        if (v.VIEW) ImGui::TextColored(pt_cyan,"%s",pt_views[v.VIEW]);
        ImGui::Text("%s   Depth %d",pt_sample_names[v.SAMPLES],v.DEPTH);
        ImGui::Text("%s   Sun %d",pt_rates[(status&8)?v.RATE:2],v.SOFT?1<<v.SUN:1);
    } else ImGui::TextUnformatted(v.ENABLE?"PT inactive":"Standard Recomp");
    ImGui::End();
}
