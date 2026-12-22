/* new.cpp -- the global operator new and delete, on the heap of heap.cpp. The asserts sit on lines 32 and 38. */
#include "REL/m655DLL/new.h"
#include "REL/m655DLL/assert.h"

static const char rcsid[] = "$Id: new.cpp,v 1.4 2004/08/12 01:32:17 saf Exp $";



















static inline void *alloc(size_t size)
{
    if (!g_memman) {
        createHeap();
    }
    void *ptr = g_memman->alloc(size);

    assert(ptr != NULL);
    return ptr;
}

static inline void release(void *p)
{
    assert(g_memman != NULL);
    g_memman->free(p);
}

void *operator new(size_t size) { return alloc(size); }

void *operator new[](size_t size) { return alloc(size); }

void operator delete(void *p) { release(p); }

void operator delete[](void *p) { release(p); }
