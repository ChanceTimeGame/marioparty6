/* free.cpp -- CFreeList: the first-fit heap behind operator new. The assert sits on line 22. m_freeNum counts
 * insertions and merges only: findFree takes a block out without counting it. */
#include "REL/m672DLL/new.h"
#include "REL/m672DLL/assert.h"

static inline CFreeList::Block *getBlock(void *p) { return (CFreeList::Block *)p - 1; }

void CFreeList::free(void *p)
{
    if (p) {
        Block *block = getBlock(p);
        if (block->size > 0) {









            assert(!"bad ptr");
        }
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
    BlockPtr start, block;

    start.ptr = (Block *)buf;
    block.addr = (start.addr + 0x1F) & ~0x1F;
    size -= block.addr - start.addr;
    size &= ~0x1F;
    m_free = block.ptr;
    m_freeNum = 1;
    m_first = block.ptr;
    block.ptr->next = block.ptr;
    block.ptr->prev = block.ptr;
    block.ptr->size = size;
    block.ptr->freeNext = 0;
}

static inline int getBlockSize(int size)
{
    return ((size + 0x1F) & ~0x1F) + sizeof(CFreeList::Block);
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
