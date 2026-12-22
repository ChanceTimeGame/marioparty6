/* heap.cpp -- creates the heap behind operator new. The assert sits on line 41. */
#include "REL/m604DLL/new.h"
#include "REL/m604DLL/assert.h"

static const char rcsid[] = "$Id: heap.cpp,v 1.4 2004/08/12 01:32:17 saf Exp $";

/* the size of the heap, in objectsetup.cpp */
extern const int g_heapsize;

CFreeList *g_memman;

/* the word a new heap is filled with */
static int s_fill[1] = { 0 };

template <class T>
inline void fill(T *first, T *last, const T &value)
{
    for (; first != last; ++first) {
        *first = value;
    }
}
















void *allocHeap(int size)
{
    void *buf = HuMemDirectMallocNum(HEAP_MODEL, size, HU_MEMNUM_OVL);
    assert(buf != NULL);
    fill((int *)buf, (int *)buf + size / 4, s_fill[0]);
    return buf;
}

void createHeap()
{
    if (!g_memman) {
        int size = g_heapsize;
        void *buf = allocHeap(size);
        g_memman = CFreeList::create(buf, size);
    }
}
