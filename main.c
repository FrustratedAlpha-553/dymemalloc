
#include "heap.h"


typedef struct Node Node;

struct Node {
    char x;
    Node *left;
    Node *right;
};

Node *generate_tree(size_t level_cur, size_t level_max)
{
    if (level_cur < level_max) {
        Node *root = heap_alloc(sizeof(*root));
        assert((char) level_cur - 'a' <= 'z');
        root->x = level_cur + 'a';
        root->left = generate_tree(level_cur + 1, level_max);
        root->right = generate_tree(level_cur + 1, level_max);
        return root;
    } else {
        return NULL;
    }
}

int main(void)
{
  sb = (const uintptr_t*)__builtin_frame_address(0);
  
  for(size_t i = 0 ; i < 10 ; i++)
    heap_alloc(i);
  
  Node *root = generate_tree(0, 3);
  gc();
  printf("\n---------------------------------------------------------------\n");
  list_dump(alloced_list, "ALLOCED");
  list_dump(freed_list, "FREED");
  printf("---------------------------------------------------------------\n");
  (void) root;
  root = NULL;
  
  gc();

  list_dump(alloced_list, "ALLOCED");
  list_dump(freed_list, "FREED");
  printf("---------------------------------------------------------------\n");

  return 0;
}


