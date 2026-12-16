// Small blocks of the runtime's own code, without the system heap: the drawing thread makes and frees tens of
// thousands a frame, and the heap was 12 % of its time. Forced into every runtime file (tools/build_game.py), so
// malloc, calloc, realloc and free below mean these. A block is known by its address: one that came from the system
// heap (strdup, a library, a large size) goes back to it. XCX_POOL=0: the system heap for everything.
#ifndef XCX_POOL_ALLOC_H
#define XCX_POOL_ALLOC_H
#include <stddef.h>
#include <stdlib.h>
#include <malloc.h>
#include <string.h>
#ifdef __cplusplus
#include <cstdlib>
extern "C" {
#endif
void *pool_malloc(size_t n);
void *pool_calloc(size_t count, size_t size);
void *pool_realloc(void *p, size_t n);
void pool_free(void *p);
#ifdef __cplusplus
}
#endif
#if !defined(XCX_POOL_SOURCE) && !defined(__cplusplus)
#define malloc pool_malloc
#define calloc pool_calloc
#define realloc pool_realloc
#define free pool_free
#endif
#endif
