#define XCX_POOL_SOURCE
#include "pool_alloc.h"
// The build forces the header into this file too, before the line above could keep the names: these are the system's.
#undef malloc
#undef calloc
#undef realloc
#undef free
#include <stdint.h>
#ifdef _WIN32
#include <windows.h>
#else
#include <sys/mman.h>
#endif

// One reserved range, handed out in 64 KiB chunks of one block size each and never given back. A thread keeps the
// blocks it frees in two stacks a size; a full stack goes to the shared list of that size, from which a thread that
// has none left takes everything at once (an exchange, so no ABA). That way blocks made by the drawing thread and
// freed by the completion thread come back.
#define RANGE (UINT64_C(8) << 30)
#define CHUNK_SHIFT 16
#define CHUNK ((size_t)1 << CHUNK_SHIFT)
#define MAX_SMALL 8192u
enum { CLASSES = 16 + 5 * 4 };   // 16..256 by 16, then four steps a doubling up to 8192
typedef struct Block { struct Block *next, *batch; } Block;   // batch: the next full stack, in a stack's first block
typedef struct { Block *head, *full, *spare; unsigned char *cur, *end; unsigned n; } Local;
static _Thread_local Local local[CLASSES];
static Block *shared[CLASSES];
static unsigned char *base, class_of[RANGE >> CHUNK_SHIFT];
static uint64_t used;   // chunks handed out
static int state;       // 0 not set up, 1 being set up, 2 on, 3 off

static unsigned class_index(size_t n) {
    if (n <= 256) return n ? (unsigned)((n + 15) >> 4) - 1 : 0;
    unsigned top = 63u - (unsigned)__builtin_clzll(n - 1);   // 256 < n: top >= 8
    return 16 + (top - 8) * 4 + (unsigned)((n - 1) >> (top - 2) & 3);
}
static size_t class_size(unsigned c) {
    if (c < 16) return ((size_t)c + 1) << 4;
    unsigned top = 8 + (c - 16) / 4;
    return ((size_t)1 << top) + ((size_t)(c - 16) % 4 + 1) * ((size_t)1 << (top - 2));
}
static unsigned stack_limit(unsigned c) {
    size_t n = CHUNK / class_size(c);
    return n > 256 ? 256 : (unsigned)n;
}
static int ready(void) {
    int s = __atomic_load_n(&state, __ATOMIC_ACQUIRE);
    if (s >= 2) return s == 2;
    int none = 0;
    if (__atomic_compare_exchange_n(&state, &none, 1, 0, __ATOMIC_ACQ_REL, __ATOMIC_ACQUIRE)) {
        const char *o = getenv("XCX_POOL");
        void *p = NULL;
        if (!o || strcmp(o, "0")) {
#ifdef _WIN32
            p = VirtualAlloc(NULL, RANGE, MEM_RESERVE | MEM_TOP_DOWN, PAGE_NOACCESS);
#else
            p = mmap(NULL, RANGE, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_NORESERVE, -1, 0);
            if (p == MAP_FAILED) p = NULL;
#endif
        }
        __atomic_store_n(&base, p, __ATOMIC_RELEASE);
        __atomic_store_n(&state, p ? 2 : 3, __ATOMIC_RELEASE);
    }
    while ((s = __atomic_load_n(&state, __ATOMIC_ACQUIRE)) < 2) __builtin_ia32_pause();
    return s == 2;
}
static int owns(const void *p) {
    const unsigned char *b = __atomic_load_n(&base, __ATOMIC_ACQUIRE);
    return b && (uintptr_t)p - (uintptr_t)b < RANGE;
}
static __attribute__((noinline)) void *refill(Local *l, unsigned c) {
    if (l->full) { l->head = l->full; l->full = NULL; l->n = stack_limit(c); }
    else {
        if (!l->spare) l->spare = __atomic_exchange_n(&shared[c], NULL, __ATOMIC_ACQ_REL);
        if (l->spare) { l->head = l->spare; l->spare = l->head->batch; l->n = stack_limit(c); }
        else {
            size_t size = class_size(c);
            if ((size_t)(l->end - l->cur) < size) {
                if (!ready()) return NULL;
                uint64_t k = __atomic_fetch_add(&used, 1, __ATOMIC_RELAXED);
                if (k >= RANGE >> CHUNK_SHIFT) { __atomic_fetch_sub(&used, 1, __ATOMIC_RELAXED); return NULL; }
                unsigned char *p = base + (k << CHUNK_SHIFT);
#ifdef _WIN32
                if (!VirtualAlloc(p, CHUNK, MEM_COMMIT, PAGE_READWRITE)) return NULL;
#endif
                class_of[k] = (unsigned char)c;
                l->cur = p; l->end = p + CHUNK;
            }
            void *p = l->cur; l->cur += size; return p;
        }
    }
    Block *b = l->head; l->head = b->next; l->n--; return b;
}
void *pool_malloc(size_t n) {
    if (n <= MAX_SMALL) {
        unsigned c = class_index(n); Local *l = local + c; Block *b = l->head;
        if (b) { l->head = b->next; l->n--; return b; }
        void *p = refill(l, c);
        if (p) return p;
    }
    return malloc(n);
}
void *pool_calloc(size_t count, size_t size) {
    size_t n;
    if (__builtin_mul_overflow(count, size, &n)) return NULL;
    if (n > MAX_SMALL) return calloc(count, size);
    void *p = pool_malloc(n);
    if (p) memset(p, 0, n);
    return p;
}
void pool_free(void *p) {
    if (!owns(p)) { free(p); return; }
    unsigned c = class_of[(size_t)((unsigned char *)p - base) >> CHUNK_SHIFT]; Local *l = local + c; Block *b = p;
    if (l->n == stack_limit(c)) {
        if (l->full) {
            Block *first = l->full, *old = __atomic_load_n(&shared[c], __ATOMIC_RELAXED);
            do first->batch = old;
            while (!__atomic_compare_exchange_n(&shared[c], &old, first, 1, __ATOMIC_RELEASE, __ATOMIC_RELAXED));
        }
        l->full = l->head; l->head = NULL; l->n = 0;
    }
    b->next = l->head; l->head = b; l->n++;
}
void *pool_realloc(void *p, size_t n) {
    if (!p) return pool_malloc(n);
    if (!owns(p)) return realloc(p, n);
    if (!n) { pool_free(p); return NULL; }
    size_t have = class_size(class_of[(size_t)((unsigned char *)p - base) >> CHUNK_SHIFT]);
    if (n <= have && n > have / 4) return p;
    void *q = pool_malloc(n);
    if (!q) return NULL;
    memcpy(q, p, n < have ? n : have);
    pool_free(p); return q;
}
