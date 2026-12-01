
#include "../heap.h"

typedef struct Hash_t Hash_t;

struct Hash_t {
  char *key;
  void *val;
  Hash_t *next;
};

typedef struct Hash_Table Hash_Table;

struct Hash_Table {
  Hash_t **buckets;
  size_t capacity;
  size_t count;
};

uint64_t hash(const char *key)
{
  uint64_t hash_code = 1984;
  int c;
  while((c = *key++))
    hash_code = ((hash_code << 5) + hash_code) + c;
  return hash_code;
}

#define HASH_TABLE_CAP 32

Hash_Table *hash_table_create()
{
  Hash_Table *ht = (Hash_Table *)heap_alloc(sizeof(Hash_Table));
  ht->capacity = HASH_TABLE_CAP;
  ht->count = 0;

  ht->buckets = heap_alloc(HASH_TABLE_CAP * sizeof(Hash_t *));
  assert(ht->buckets != NULL);

  memset(ht->buckets, 0, HASH_TABLE_CAP * sizeof(Hash_t *));  
  return ht;
}

Hash_t *hash_node_create(const char *key,void *val)
{
  Hash_t *node = (Hash_t *) heap_alloc(sizeof(Hash_t));
  assert(key != NULL);

  size_t len = strlen(key);
  node->key = heap_alloc(len);
  memcpy(node->key,key,len);
    
  node->val = val;
  node->next = NULL;
  
  return node;
}

void *hash_find(Hash_Table *T,const char *key)
{
  uint64_t hash_code = hash(key);
  size_t idx = (size_t) hash_code % HASH_TABLE_CAP;
  
  Hash_t *curr = T->buckets[idx];
  while(curr){
    if(!strcmp(curr->key, key))
      return curr->val;
    curr = curr->next;
  }
  return NULL;
}

void hash_table_insert(Hash_Table *T,const char *key,void *val)
{
  uint64_t hash_code = hash(key);
  size_t idx = (size_t) hash_code % HASH_TABLE_CAP;
  
  Hash_t *curr = T->buckets[idx];
  while(curr){
    if(!strcmp(curr->key, key)){
      curr->val = val;
      return;
    }
    curr = curr->next;
  }

  Hash_t *node = hash_node_create(key,val);
  node->next = T->buckets[idx];
  T->buckets[idx] = node;
  T->count += 1;
}

void hash_table_remove(Hash_Table *T,const char *key)
{
  uint64_t hash_code = hash(key);
  size_t idx = (size_t) hash_code % HASH_TABLE_CAP;

  Hash_t *prev = NULL;
  Hash_t *curr = T->buckets[idx];
  while(curr){
    if(!strcmp(curr->key,key)){
      if(prev) prev->next = curr->next;
      else T->buckets[idx] = curr->next;
      heap_free(curr->key);
      heap_free(curr);
      T->count -= 1;
      return;
    }
    prev = curr;
    curr = curr->next;
  }
  
}

int main(void)
{
  
  sb = (const uintptr_t*)__builtin_frame_address(0);

  Hash_Table *T = hash_table_create();


  hash_table_insert(T, "Fuck","Islam");
  hash_table_insert(T, "Fuck", "Muslim");
  hash_table_insert(T, "Fuck", "Religion");

  
  printf("\n---------------------------------------------------------------\n");
  list_dump(alloced_list, "ALLOCED");
  list_dump(freed_list, "FREED");
  printf("---------------------------------------------------------------\n");
  
  T = NULL;
  gc();
  list_dump(alloced_list, "ALLOCED");
  list_dump(freed_list, "FREED");
  printf("---------------------------------------------------------------\n");
  return 0;
}
