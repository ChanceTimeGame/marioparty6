/* divide.cpp -- CFreeList: cutting a block, and creating the heap. Not free.cpp: retail's CFreeList::alloc calls
 * split, which -inline auto would inline if both were in one file. The name is ours. */
#include "REL/m654DLL/new.h"

/* cuts size bytes off the front of a free block and marks them used; the rest goes back to the free list */
void *CFreeList::split(Block *block, int size)
{
    if (!block) {
        return 0;
    }
    int rest = block->size - size;
    if (rest < (int)sizeof(Block)) {
        block->size = -block->size;
        return block + 1;
    }
    Block *remain = (Block *)((u8 *)block + size);
    remain->next = block->next;
    remain->prev = block;
    block->next->prev = remain;
    block->next = remain;
    block->size = -size;
    remain->size = rest;
    remain->freeNext = m_free;
    m_free = remain;
    m_freeNum++;
    return block + 1;
}

/* puts the list object at the start of its own memory */
CFreeList *CFreeList::create(void *buf, int size)
{
    CFreeList *list = (CFreeList *)buf;
    size -= sizeof(CFreeList);
    list->init(list + 1, size);
    return list;
}
