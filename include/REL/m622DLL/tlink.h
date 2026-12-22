/* tlink.h -- TLinkItem<T> and TLinkList<T>: typed views of CLinkNode and its list. */
#ifndef M622DLL_TLINK_H
#define M622DLL_TLINK_H

#include "REL/m622DLL/link.h"

template <class T> class TLinkList;

template <class T>
class TLinkItem : public CLinkNode {
public:
    TLinkItem() {}
    void insertBack(TLinkList<T> *l) { CLinkNode::insertBack((CLinkList *)l); }
    T *next() { return static_cast<T *>(m_next); }
};

template <class T>
class TLinkList : public CLinkNode {
public:
    typedef void (*ExecFunc)(T *item);

    T *begin() { return static_cast<T *>(CLinkNode::next()); }
    T *last() { return static_cast<T *>(CLinkNode::prev()); }
    CLinkNode *end() { return this; }

    static void exec(TLinkList *list, ExecFunc func);
    static void exec(T *item, CLinkNode *end, ExecFunc func);
};

template <class T>
void TLinkList<T>::exec(TLinkList *list, ExecFunc func)
{
    exec(list->begin(), list->end(), func);
}

template <class T>
void TLinkList<T>::exec(T *item, CLinkNode *end, ExecFunc func)
{
    while (item != end) {
        func(item);
        item = item->next();
    }
}

#endif
