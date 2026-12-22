/* free.cpp -- CFreeList: the first-fit heap behind operator new. The assert sits on line 22.
 * m_freeNum counts insertions and merges only: findFree takes a block out without counting it. */
#include "REL/m622DLL/new.h"
#include "REL/m622DLL/assert.h"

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

static inline CFreeList::Block *getBlock(void *p)
{
    CFreeList::Block *block = (CFreeList::Block *)p - 1;
    assert(block->size <= 0 || !"bad ptr");
    return block;
}

void CFreeList::free(void *p)
{
    if (p) {
        Block *block = getBlock(p);
        int size = block->size;
        block->size = -size;
        block->freeNext = m_free;
        m_free = block;

        Block *next = block->next;
        if (next->size > 0 && next > block && next->prev == block) {
            block->size += next->size;
            block->next = next->next;
            next->next->prev = block;
            removeFree(next);
        }
        Block *prev = block->prev;
        if (prev->size > 0 && prev < block && prev->next == block) {
            prev->size += block->size;
            prev->next = block->next;
            prev->next->prev = prev;
            removeFree(block);
        }
    }
}

void CFreeList::removeFree(Block *block)
{
    m_freeNum--;
    Block **p = &m_free;
    while (*p != block) {
        Block *cur = *p;
        p = &cur->freeNext;
    }
    *p = block->freeNext;
}

void CFreeList::init(void *buf, int size)
{
    Block *block;
    (u32 &)block = ((u32 &)buf + 0x1F) & ~0x1F;
    size = (size - ((u32 &)block - (u32 &)buf)) & ~0x1F;
    m_free = block;
    m_freeNum = 1;
    m_first = block;
    block->next = block;
    block->prev = block;
    block->size = size;
    block->freeNext = 0;
}

static inline int getBlockSize(int size)
{
    size = ((size + 0x1F) & ~0x1F) + sizeof(CFreeList::Block);
    return size;
}

void *CFreeList::alloc(int size)
{
    size = getBlockSize(size);
    return split(findFree(size), size);
}

/* takes the first free block that is large enough out of the free list */
CFreeList::Block *CFreeList::findFree(int size)
{
    Block **p = &m_free;
    while (*p) {
        Block *block = *p;
        int rest = block->size - size;
        if (rest >= 0) {
            *p = block->freeNext;
            return block;
        }
        p = &block->freeNext;
    }
    return 0;
}
