/* heap.cpp -- creates the heap behind operator new. The assert sits on line 41. */
#include "REL/m622DLL/new.h"
#include "REL/m622DLL/assert.h"

static const char rcsid[] = "$Id: heap.cpp,v 1.4 2004/08/12 01:32:17 saf Exp $";

/* the size of the heap, in objectsetup.cpp */
extern const int g_heapsize;

CFreeList *g_memman;

/* the word a new heap is filled with */
static int s_fill = 0;
























static int *allocHeap(int size)
{
    int *buf = (int *)HuMemDirectMallocNum(HEAP_MODEL, size, HU_MEMNUM_OVL);
    assert(buf != NULL);
    int *p = buf;
    while (p != buf + size / 4) {
        *p++ = s_fill;
    }
    return buf;
}

void createHeap()
{
    if (!g_memman) {
        int size = g_heapsize;
        g_memman = CFreeList::create(allocHeap(size), size);
    }
}
