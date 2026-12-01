
#ifndef _HEAP_
#define _HEAP_

#include <stdio.h>
#include <stdint.h>
#include <assert.h>
#include <string.h>
#include <errno.h>

#define HEAP_CAPACITY_BYTES 0x9c400

#define UNIMPLEMENTED \
    do { \
        fprintf(stderr, "%s:%d: %s is not implemented yet\n", \
                __FILE__, __LINE__, __func__); \
        abort(); \
    } while(0)

static_assert(HEAP_CAPACITY_BYTES % sizeof(uintptr_t) == 0,
              "The heap capacity is not divisible by "
              "the size of the pointer.");

#define HEAP_CAPACITY_WORDS (HEAP_CAPACITY_BYTES / sizeof(uintptr_t))

#define ALIGN_UP(x) (((x) + (sizeof(uintptr_t) - 1)) & ~(sizeof(uintptr_t) - 1))

typedef struct Block_t Block_t;

struct Block_t {
  size_t size;
  uint8_t marked;
  uintptr_t *begin;
  Block_t *next;
};

#define HEAP_CAPACITY_BLOCKS 0x400

extern uintptr_t heap_emulator[HEAP_CAPACITY_WORDS];
extern const uintptr_t *sb;

extern Block_t *freed_list;
extern Block_t *alloced_list;

void list_insert(Block_t **,uintptr_t *,size_t);
void list_remove(Block_t **,Block_t *);
void list_coalesce(Block_t **);
void list_dump(Block_t *,const char *);
void *list_find(void *);

void *heap_alloc(size_t);
void *heap_realloc(void *,size_t);
void heap_free(void *);

void gc(void);

#endif
