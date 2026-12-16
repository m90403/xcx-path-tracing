// C ABI around the Apache-2.0 SPIRV-Tools linker. Compiled with the same C++
// runtime as the game; no compiler process is launched during rendering.
#include <spirv-tools/linker.hpp>
#include <spirv-tools/optimizer.hpp>
#include <cstdlib>
#include <cstring>
#include <cstdio>
#include <exception>
#include <chrono>
#ifdef _WIN32
#define API extern "C" __declspec(dllexport)
#else
#define API extern "C" __attribute__((visibility("default")))
#endif

API void xcx_rt_link_free(void *p) { std::free(p); }
static uint32_t *link_modules(const uint32_t *const *input,const size_t *length,size_t module_count,
                         size_t *word_count,char *error,size_t error_size) {
    const bool profile=std::getenv("XCX_RT_LINK_PROFILE")!=nullptr;
    const auto started=std::chrono::steady_clock::now();
    auto phase=[&](const char *name,size_t words) {
        if(profile){std::fprintf(stderr,"RTLINK phase=%s modules=%zu words=%zu elapsed_ms=%.3f\n",name,module_count,words,
            std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-started).count());std::fflush(stderr);}
    };
    if (!word_count || !input || !length || module_count<2) return nullptr;
    const uint32_t *kernel=input[0];size_t kernel_words=length[0];
    if (!kernel) return nullptr;
    *word_count=0;if (error && error_size) error[0]=0;
    auto consumer=[&](spv_message_level_t,const char *,const spv_position_t &position,const char *message) {
        if (error && error_size) std::snprintf(error,error_size,"word %zu: %s",position.index,message?message:"");
    };
    try {
        spvtools::Context context(SPV_ENV_VULKAN_1_3);context.SetMessageConsumer(consumer);
        if (kernel_words<5) return nullptr;
        std::vector<uint32_t> compute(kernel,kernel+5),modes;
        std::vector<std::vector<uint32_t>> libraries(module_count-1);
        uint32_t entry=0;
        for (size_t i=5;i<kernel_words;) {
            size_t n=kernel[i]>>16;if (!n || n>kernel_words-i) return nullptr;
            if ((kernel[i]&65535)==15 && n>=4) entry=kernel[i+2];
            i+=n;
        }
        if (!entry) return nullptr;
        auto modern_buffers=[&](std::vector<uint32_t>& module) {
            // Legacy translator SSBOs use Uniform + BufferBlock. BufferBlock
            // is removed after SPIR-V 1.3; preserve the descriptor and layout
            // while moving only these roots to StorageBuffer. Uniform scalar
            // pointer types may be shared with true UBOs, so let SPIRV-Tools
            // propagate/clone the derived access-chain types per root.
            std::vector<uint8_t> buffer(module[3],0),pointer(module[3],0);
            std::vector<uint32_t> element(module[3],0);
            bool legacy=false;
            for (size_t i=5;i<module.size();i+=module[i]>>16) {
                const uint32_t *p=module.data()+i;uint32_t op=p[0]&65535,n=p[0]>>16;
                if (op==71 && n==3 && p[2]==3 && p[1]<buffer.size()) { buffer[p[1]]=1;legacy=true; }
                if ((op==28 || op==29) && n>=3 && p[1]<element.size()) element[p[1]]=p[2];
            }
            if (!legacy) return true;
            for (size_t i=5;i<module.size();i+=module[i]>>16) {
                uint32_t *p=module.data()+i;uint32_t op=p[0]&65535,n=p[0]>>16;
                if (op==32 && n==4 && p[1]<pointer.size() && p[2]==2) {
                    uint32_t type=p[3];size_t steps=0;
                    while (type<element.size() && element[type] && steps++<element.size()) type=element[type];
                    if (type<buffer.size() && buffer[type]) { p[2]=12;pointer[p[1]]=1; }
                }
                if (op==71 && n==3 && p[2]==3) p[2]=2;
            }
            for (size_t i=5;i<module.size();i+=module[i]>>16) {
                uint32_t *p=module.data()+i;
                if ((p[0]&65535)==59 && (p[0]>>16)>=4 && p[1]<pointer.size() && pointer[p[1]]) p[3]=12;
            }
            spvtools::Optimizer repair(SPV_ENV_VULKAN_1_3);repair.SetMessageConsumer(consumer);
            repair.RegisterPass(spvtools::CreateFixStorageClassPass());
            spvtools::OptimizerOptions repair_options;repair_options.set_run_validator(false);
            std::vector<uint32_t> normalized;
            // Validation is deferred only across this deliberate type repair.
            // The complete linked module is still validated before/after opt.
            if (!repair.Run(module.data(),module.size(),&normalized,repair_options)) return false;
            module.swap(normalized);return true;
        };
        auto prepare=[&](const uint32_t *source,size_t count,std::vector<uint32_t>& target) {
            if (!source || count<5) return false;
            target.assign(source,source+5);
            for (size_t i=5;i<count;) {
                size_t n=source[i]>>16;if (!n || n>count-i) return false;
                if ((source[i]&65535)==16 && n==4 && source[i+2]>=4459 && source[i+2]<=4463) {
                    bool duplicate=false;
                    for (size_t j=0;j<modes.size();j+=4)
                        if (modes[j+2]==source[i+2] && modes[j+3]==source[i+3]) duplicate=true;
                    if (!duplicate) modes.insert(modes.end(),{source[i],entry,source[i+2],source[i+3]});
                } else target.insert(target.end(),source+i,source+i+n);
                i+=n;
            }
            return modern_buffers(target);
        };
        for (size_t i=1;i<module_count;i++) if (!prepare(input[i],length[i],libraries[i-1])) return nullptr;
        phase("prepared",0);
        bool transferred=false;
        for (size_t i=5;i<kernel_words;) {
            size_t n=kernel[i]>>16;uint32_t op=kernel[i]&65535;
            // Insert after the entry-point/execution-mode section, before debug
            // names, annotations and declarations. Capabilities remain native.
            if (!transferred && op!=17 && op!=10 && op!=11 && op!=14 && op!=15 && op!=16 && op!=331) {
                compute.insert(compute.end(),modes.begin(),modes.end());transferred=true;
            }
            compute.insert(compute.end(),kernel+i,kernel+i+n);i+=n;
        }
        std::vector<const uint32_t*> modules{compute.data()};std::vector<size_t> lengths{compute.size()};
        for (auto &library:libraries) { modules.push_back(library.data());lengths.push_back(library.size()); }
        std::vector<uint32_t> linked,optimized;
        // Native translator modules can be SPIR-V 1.3 while our Vulkan 1.3
        // traversal kernel uses 1.6. Let the linker upgrade and recompute the
        // entry interface; merely overwriting the binary header is insufficient.
        spvtools::LinkerOptions options;options.SetUseHighestVersion(true);
        if (spvtools::Link(context,modules.data(),lengths.data(),modules.size(),&linked,options)!=SPV_SUCCESS) return nullptr;
        phase("linked",linked.size());
        spvtools::SpirvTools validator(SPV_ENV_VULKAN_1_3);validator.SetMessageConsumer(consumer);
        if (!validator.Validate(linked)) return nullptr;
        phase("validated",linked.size());
        // A bank is hundreds of already translated programs behind one switch. The performance passes inline
        // all of them into one function (measured: 37 s of a 73 s bank of 488 programs, and the driver then
        // compiles that one function for as long again). XCX_RT_LINK_FAST=0 restores them; otherwise the validated, linked
        // module is handed on as it is.
        const char *fast=std::getenv("XCX_RT_LINK_FAST");
        if (module_count>3 && !(fast && fast[0]=='0')) {
            auto plain=static_cast<uint32_t*>(std::malloc(linked.size()*sizeof(uint32_t)));
            if (!plain) return nullptr;
            std::memcpy(plain,linked.data(),linked.size()*sizeof(uint32_t));*word_count=linked.size();return plain;
        }
        spvtools::Optimizer optimizer(SPV_ENV_VULKAN_1_3);optimizer.SetMessageConsumer(consumer);
        optimizer.RegisterPerformancePasses();
        if (!optimizer.Run(linked.data(),linked.size(),&optimized) || !validator.Validate(optimized)) return nullptr;
        phase("optimized",optimized.size());
        auto out=static_cast<uint32_t*>(std::malloc(optimized.size()*sizeof(uint32_t)));
        if (!out) return nullptr;
        std::memcpy(out,optimized.data(),optimized.size()*sizeof(uint32_t));*word_count=optimized.size();return out;
    } catch (const std::exception &e) {
        if (error && error_size) std::snprintf(error,error_size,"link exception: %s",e.what());
    } catch (...) {
        if (error && error_size) std::snprintf(error,error_size,"unknown link exception");
    }
    return nullptr;
}

API uint32_t *xcx_rt_link(const uint32_t *kernel,size_t kernel_words,const uint32_t *material,size_t material_words,
    size_t *count,char *error,size_t error_size) {
    const uint32_t *input[]={kernel,material};size_t lengths[]={kernel_words,material_words};
    return link_modules(input,lengths,2,count,error,error_size);
}
API uint32_t *xcx_rt_link_pair(const uint32_t *kernel,size_t kernel_words,const uint32_t *material,size_t material_words,
    const uint32_t *vertex,size_t vertex_words,size_t *count,char *error,size_t error_size) {
    const uint32_t *input[]={kernel,material,vertex};size_t lengths[]={kernel_words,material_words,vertex_words};
    return link_modules(input,lengths,3,count,error,error_size);
}

#include "bank.hpp"
