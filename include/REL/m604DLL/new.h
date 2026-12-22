/* new.h -- the global allocator (new.cpp) and the heap behind it: one 400 KB block of the overlay heap
 * (g_heapsize, objectsetup.cpp), created by the first allocation (heap.cpp), managed by CFreeList (free.cpp). */
#ifndef M604DLL_NEW_H
#define M604DLL_NEW_H

#include "REL/m604DLL/game.h"

void *operator new(size_t size);
void *operator new[](size_t size);
void operator delete(void *p);
void operator delete[](void *p);

/* A boundary-tag heap. Block sizes include the 0x20-byte header; a used block has a negative size. */
class CFreeList {
public:
    struct Block {
        Block *next;     /* 0x00 address order, circular */
        Block *prev;     /* 0x04 */
        Block *freeNext; /* 0x08 */
        int size;        /* 0x0C */
        u32 pad[4];      /* 0x10 */
    };
    union BlockPtr {
        Block *ptr;
        u32 addr;
    };

    void *split(Block *block, int size);
    static CFreeList *create(void *buf, int size);
    void free(void *p);
    void removeFree(Block *block);
    void init(void *buf, int size);
    void *alloc(int size);
    Block *findFree(int size);

    Block *m_free;  /* 0x00 */
    Block *m_first; /* 0x04 */
    int m_freeNum;  /* 0x08 */
};

extern CFreeList *g_memman;
void createHeap();

#endif
