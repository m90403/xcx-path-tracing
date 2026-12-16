// Sampling profiler for one thread (diagnostic, XCX_RT_PROFILE=<output file>).
//
// The render thread's time is spread over many entry points whose own timers each see a part. This takes the
// thread's call stack about a thousand times a second and writes every stack as a line of addresses, with the
// loaded modules' ranges in front, so tools/rt_profile_report.py can name the functions from the linker map.
// rt_profile_thread() is called by the thread that wants to be sampled; the first caller is the one sampled.
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
void rt_profile_thread(void);
#ifdef _WIN32
#include <windows.h>
#include <psapi.h>
#define DEPTH 28
#define SAMPLES 400000
typedef struct { uint32_t ms, count; uint64_t pc[DEPTH]; } Sample;
static Sample *samples;
static volatile LONG sample_count;
static HANDLE target;
static const char *path;
static ULONGLONG started;
static void write_out(void) {
    FILE *f = fopen(path, "w");
    if (!f) return;
    HMODULE modules[512]; DWORD bytes = 0;
    if (EnumProcessModules(GetCurrentProcess(), modules, sizeof modules, &bytes))
        for (DWORD i = 0; i < bytes / sizeof *modules && i < 512; i++) {
            MODULEINFO info; char name[MAX_PATH];
            if (GetModuleInformation(GetCurrentProcess(), modules[i], &info, sizeof info) &&
                GetModuleBaseNameA(GetCurrentProcess(), modules[i], name, sizeof name))
                fprintf(f, "module %llx %lx %s\n", (unsigned long long)(uintptr_t)info.lpBaseOfDll, (unsigned long)info.SizeOfImage, name);
        }
    LONG n = sample_count;
    for (LONG i = 0; i < n; i++) {
        fprintf(f, "s %u", samples[i].ms);
        for (uint32_t k = 0; k < samples[i].count; k++) fprintf(f, " %llx", (unsigned long long)samples[i].pc[k]);
        fputc('\n', f);
    }
    fclose(f);
}
static DWORD WINAPI sampler(LPVOID unused) {
    (void)unused;
    timeBeginPeriod(1);
    ULONGLONG written = GetTickCount64();
    for (;;) {
        Sleep(1);
        if (sample_count >= SAMPLES) break;
        if (SuspendThread(target) == (DWORD)-1) break;
        CONTEXT context; memset(&context, 0, sizeof context); context.ContextFlags = CONTEXT_FULL;
        Sample *s = samples + sample_count;
        s->ms = (uint32_t)(GetTickCount64() - started); s->count = 0;
        if (GetThreadContext(target, &context)) {
            // The unwind tables of every module are read without the loader lock: a walk that meets code without
            // one (a leaf, a driver's generated code) ends there.
            while (s->count < DEPTH && context.Rip) {
                s->pc[s->count++] = context.Rip;
                DWORD64 base = 0; PRUNTIME_FUNCTION function = RtlLookupFunctionEntry(context.Rip, &base, NULL);
                if (!function) {
                    // A leaf: the return address is on top of the stack.
                    if (s->count > 1 || IsBadReadPtr((void *)context.Rsp, 8)) break;
                    context.Rip = *(DWORD64 *)context.Rsp; context.Rsp += 8; continue;
                }
                void *handler_data; DWORD64 frame;
                RtlVirtualUnwind(0, base, context.Rip, function, &context, &handler_data, &frame, NULL);
            }
        }
        ResumeThread(target);
        if (s->count) InterlockedIncrement(&sample_count);
        if (GetTickCount64() - written > 20000) { written = GetTickCount64(); write_out(); }
    }
    write_out();
    return 0;
}
void rt_profile_thread(void) {
    static int state;
    if (state) return;
    state = 1;
    path = getenv("XCX_RT_PROFILE");
    if (!path || !*path) return;
    samples = malloc(sizeof *samples * SAMPLES);
    if (!samples || !DuplicateHandle(GetCurrentProcess(), GetCurrentThread(), GetCurrentProcess(), &target, 0, FALSE, DUPLICATE_SAME_ACCESS)) return;
    started = GetTickCount64();
    atexit(write_out);
    CloseHandle(CreateThread(NULL, 0, sampler, NULL, 0, NULL));
}
#else
void rt_profile_thread(void) {}
#endif
