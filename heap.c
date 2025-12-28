#include "heap.h"

/* Defined in linker script */
extern uint8_t _end;

#define HEAP_START ((void *)&_end)
#define ALIGNMENT 16
#define ALIGN(n) (((n) + (ALIGNMENT - 1)) & ~(ALIGNMENT - 1))

struct heap_block {
  struct heap_block *next;
  size_t size; /* Size of the data block, not including header */
  uint8_t is_free;
};

static struct heap_block *head = NULL;

void heap_init(void) {
  head = (struct heap_block *)HEAP_START;
  head->next = NULL;
  head->size =
      0; /* Initial block is just a placeholder or could be the whole memory */
  head->is_free = 0;

  /*
     Actually, a better simple approach for 'growing' heap:
     We treat the area after _end as uninitialized.
     The first block will start at HEAP_START.
     However, since we don't know the RAM size limit easily without
     querying DTB or assuming, we will just assume we have plenty space
     and allocate linearly for new blocks if no free block is found.
  */
  head = NULL;
}

void *kmalloc(size_t size) {
  size = ALIGN(size);
  struct heap_block *curr = head;
  struct heap_block *prev = NULL;

  /* First fit */
  while (curr) {
    if (curr->is_free && curr->size >= size) {
      curr->is_free = 0;
      return (void *)(curr + 1);
    }
    prev = curr;
    curr = curr->next;
  }

  /* No free block found, allocate new one at the end */
  struct heap_block *new_block;
  if (prev) {
    /* Start after the previous block's data */
    new_block = (struct heap_block *)((uint8_t *)(prev + 1) + prev->size);
  } else {
    /* First block */
    new_block = (struct heap_block *)HEAP_START;
  }

  new_block->next = NULL;
  new_block->size = size;
  new_block->is_free = 0;

  if (prev) {
    prev->next = new_block;
  } else {
    head = new_block;
  }

  return (void *)(new_block + 1);
}

void kfree(void *ptr) {
  if (!ptr)
    return;

  struct heap_block *block = (struct heap_block *)ptr - 1;
  block->is_free = 1;

  /* Optional: Coalesce with next block if free */
  if (block->next && block->next->is_free) {
    block->size += sizeof(struct heap_block) + block->next->size;
    block->next = block->next->next;
  }
}
