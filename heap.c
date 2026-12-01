
#include "heap.h"


uintptr_t heap_emulator[HEAP_CAPACITY_WORDS] = {0};
const uintptr_t *sb = 0;

Block_t *freed_list = NULL; 
Block_t *alloced_list = NULL;

static size_t list_count = 0;

static inline size_t meta_words(void)
{
    return ALIGN_UP(sizeof(Block_t)) / sizeof(uintptr_t);
}

void list_insert(Block_t **list, uintptr_t *address, size_t size)
{
  assert(list_count < HEAP_CAPACITY_BLOCKS);
  assert(address >= heap_emulator);
  assert(address < heap_emulator + HEAP_CAPACITY_WORDS);
  
  Block_t *block = (Block_t *)address;
  size_t meta = meta_words();

  block->marked = 0;
  block->begin = (uintptr_t *)((uint8_t *)block + meta * sizeof(uintptr_t));
  block->size = size;
  block->next = NULL;
  
  if (*list == NULL) {
    *list = block;
    return;
  }
  Block_t *prev = NULL;
  Block_t **curr = list;
  while (*curr && (uintptr_t)(*curr) < (uintptr_t)block) {
    prev = *curr;
    curr = &(*curr)->next;
  }
  block->next = *curr;
  if (prev)
    prev->next = block;
  else
    *list = block;
  list_count += 1;
}

void list_remove(Block_t **list, Block_t *target)
{
  if (!list || !*list || !target)
    return;
  if (*list == target) {
    *list = target->next;
    target->next = NULL;
    return;
  }
  Block_t *prev = *list;
  while (prev->next && prev->next != target)
    prev = prev->next;
  if (prev->next == target) {
    prev->next = target->next;
    target->next = NULL;
  }
  list_count -= 1;
}

void list_dump(Block_t *list, const char *name)
{
  printf("%s BLOCKS:\n", name);
  if (!list) {
    printf("Nothin is here instead you and nihil(EMPTY-LIST)\n\n");
    return;
  }
  size_t index = 0;
  while (list) {
    printf(
	   "[%zu]\n"
	   " begin:(%p)\t"
	   " end:(%p)\t"
	   " size:(%zu)\n",
	  
	   index,
	   (void *)list->begin,
	   (void *)(list->begin + list->size),
	   list->size
	   );
    list = list->next;
    index += 1;
  }
  printf("\n");
}

void list_coalesce(Block_t **bl)
{
  assert(*bl);
  if (!(*bl)->next)
    return;
  
  const size_t meta = meta_words();
  Block_t **tmp = bl;
  
  while ((*tmp)->next) {
    if ((Block_t *)((*tmp)->begin + (*tmp)->size) == (*tmp)->next) {
      (*tmp)->size += (*tmp)->next->size + meta;
      list_remove(&freed_list, (*tmp)->next);
      continue;
    }    
    tmp = &(*tmp)->next;
  }
}

void *list_find(void *addr)
{
  if (!addr)
    return NULL;
  
  assert((uintptr_t *)addr >= heap_emulator);
  assert((uintptr_t *)addr < heap_emulator + HEAP_CAPACITY_WORDS);
  
  Block_t *tmp = alloced_list;
  while (tmp && (void *)tmp->begin != addr)
    tmp = tmp->next;
  if (!tmp) {
    assert(0 && "Invalid pointer passed to list_find");
    return NULL;
  }
  return (void *) tmp;
}

void heap_free(void *addr)
{
  Block_t *tmp = (Block_t *) list_find(addr);
  assert(tmp != NULL && "Invalid pointer passed to heap_free");
  
  list_remove(&alloced_list, tmp);
  list_insert(&freed_list, (uintptr_t *)tmp, tmp->size);
  list_coalesce(&freed_list);
}

void *heap_alloc(size_t size_bytes)
{

  size_t size_words = (size_bytes + sizeof(uintptr_t) - 1) / sizeof(uintptr_t);
  size_t meta = meta_words();
  
  if (!freed_list) 
    list_insert(&freed_list,heap_emulator,HEAP_CAPACITY_WORDS - meta);
  
  Block_t *tmp = freed_list;
  while (tmp) {
    if (tmp->size >= size_words) {
      size_t oldsize = tmp->size;
      list_remove(&freed_list, tmp);
      size_t remain = oldsize - size_words;
      
      if (remain > meta) {
	uintptr_t *remain_addr = (uintptr_t *)((uint8_t *)tmp->begin + size_words * sizeof(uintptr_t));
	list_insert(&freed_list,remain_addr,remain - meta);
      }
      tmp->size = size_words;
      tmp->next = NULL;
    
      list_insert(&alloced_list,(uintptr_t *) tmp, tmp->size);
      
      return tmp->begin;
    } 
    tmp = tmp->next;
  }
  errno = ENOMEM;
  return NULL;
}

void *heap_realloc(void *addr,size_t size)
{
  Block_t *tmp = (Block_t *) list_find(addr);
  assert(tmp != NULL && "Invalid pointer passed to heap_realloc");
  
  size_t oldsize = tmp->size * sizeof(uintptr_t);
  void *realloced  = heap_alloc(size); 
  assert(realloced != NULL);

  memcpy(realloced, tmp->begin, size < oldsize ? size : oldsize);
  heap_free(tmp->begin);
  
  return realloced; 
}

static void mark_region(const uintptr_t *start, const uintptr_t *end)
{
  for (; start < end; start++) {
    const uintptr_t *ptr = (uintptr_t *) *start;
    for (Block_t *iter = alloced_list ; iter != NULL ; iter = iter->next){
      if (iter->begin <= ptr && ptr < iter->begin + iter->size){
	if(!iter->marked){
	  iter->marked = 1;
	  mark_region(iter->begin, iter->begin + iter->size);
	}
      }
    }
  }
}

static void sweep()
{
  Block_t **obj = &alloced_list;
  while (*obj) {
    if (!(*obj)->marked) {
      heap_free((*obj)->begin);
      continue;
    }
    (*obj)->marked = 0;
    obj = &(*obj)->next;
  }
}

void gc()
{
  const uintptr_t *sp = (const uintptr_t *)__builtin_frame_address(0);
  assert(sp < sb + 1);
  
  mark_region(sp, sb + 1);
  sweep();
}
