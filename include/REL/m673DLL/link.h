/* link.h -- CLinkNode and CLinkList (linknode.cpp): intrusive circular doubly linked lists; a list is its own
 * sentinel. */
#ifndef M673DLL_LINK_H
#define M673DLL_LINK_H

#include "REL/m673DLL/game.h"

class CLinkList;

class CLinkNode {
public:
    CLinkNode();
    ~CLinkNode();
    void unlink();
    void insertFront(CLinkList *l);
    void insertBack(CLinkList *l);
    /* `this` is a list: moves all of its nodes to the tail of dst */
    void copyLink(CLinkList *dst);

    CLinkNode *next() { return m_next; }
    CLinkNode *prev() { return m_prev; }
    bool isEmpty() { return m_next == this && m_next == m_prev; }

    CLinkNode *m_next; /* 0x0 */
    CLinkNode *m_prev; /* 0x4 */
};

/* the empty base every list item derives from */
class CLinkItem : public CLinkNode {
public:
    CLinkItem() {}
};

/* true when a sorts before b */
typedef bool (*CLinkCompareFunc)(CLinkNode *a, CLinkNode *b);

class CLinkList : public CLinkNode {
public:
    CLinkNode *begin() { return m_next; }
    CLinkNode *last() { return m_prev; }
    template <class T> T *begin() { return static_cast<T *>(begin()); }
    template <class T> T *last() { return static_cast<T *>(last()); }
    CLinkNode *end() { return this; }
    void sortList(CLinkCompareFunc cmp);
};

#endif
