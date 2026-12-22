#include "REL/m624DLL/handle.h"
#include "REL/m624DLL/assert.h"
#include "REL/m624DLL/new.h"

static const char rcsid[] = "$Id: handle.cpp,v 1.6 2004/02/17 09:22:00 hanamasu Exp $";

CHandleMan::CHandleMan(unsigned int n)
{
    u32 i;

#line 67
    assert(n <= MAXCOUNT);
    m_count = n;
    m_nodes = new Node[n + 1];
    m_used = &m_nodes[n];
    m_used->next = m_used;
    m_used->prev = m_used;
    for (i = 1; i < n; i++) {
        m_nodes[i].next = m_nodes + i + 1;
        m_nodes[i].prev = m_nodes + i - 1;
        m_nodes[i].ptr = 0;
        m_nodes[i].id.bits.index = i;
        m_nodes[i].id.bits.serial = 0;
    }
    m_nodes[1].prev = &m_nodes[0];
    m_nodes[n - 1].next = &m_nodes[0];
    m_nodes[0].next = &m_nodes[1];
    m_nodes[0].prev = m_nodes + n - 1;
}

CHandleMan::~CHandleMan()
{
    delete[] m_nodes;
}

int CHandleMan::insertHandle(void *ptr)
{
    Node *node = m_nodes->next;

    if (node == m_nodes) {
        return 0;
    }
    node->next->prev = node->prev;
    node->prev->next = node->next;
    node->next = m_used->next;
    node->prev = m_used;
    m_used->next->prev = node;
    m_used->next = node;
    node->ptr = ptr;
    node->id.bits.serial++;
    return node->id.handle;
}

void *CHandleMan::removeHandle(int handle)
{
    Handle id;
    Node *node;
    void *ptr;

    id.handle = handle;
    if ((u32)handle == 0) {
        return 0;
    }
    if (id.bits.index >= m_count) {
        return 0;
    }
    node = &m_nodes[id.bits.index];
    if (node->id.handle != (u32)handle) {
        return 0;
    }
    ptr = node->ptr;
    node->ptr = 0;
    node->next->prev = node->prev;
    node->prev->next = node->next;
    node->next = m_nodes;
    node->prev = m_nodes->prev;
    m_nodes->prev->next = node;
    m_nodes->prev = node;
    return ptr;
}

void *CHandleMan::getHandlePtr(int handle)
{
    Handle id;
    Node *node;

    id.handle = handle;
    if ((u32)handle == 0) {
        return 0;
    }
    if (id.bits.index >= m_count) {
        return 0;
    }
    node = &m_nodes[id.bits.index];
    if (node->id.handle != (u32)handle) {
        return 0;
    }
    return node->ptr;
}

/* walks from `this`, not from a sentinel: it would not end. Not used. */
int CHandleMan::getHandleNum()
{
    int count = 0;
    Node *node = ((Node *)this)->next;

    while (node != (Node *)this) {
        node = node->next;
        count++;
    }
    return count;
}

int CHandleMan::getEndHandleNum()
{
    Node *node;
    int count;
    Node *end = m_used;

    count = 0;
    node = end->next;
    while (node != end) {
        node = node->next;
        count++;
    }
    return count;
}

int CHandleMan::getBeginHandleNum()
{
    Node *node;
    int count;
    Node *end = m_nodes;

    count = 0;
    node = end->next;
    while (node != end) {
        node = node->next;
        count++;
    }
    return count;
}
