/* tlink.h -- TLinkItem<T> and TLinkList<T>: typed views of CLinkNode and its list. */
#ifndef M624DLL_TLINK_H
#define M624DLL_TLINK_H

#include "REL/m624DLL/link.h"

template <class T> class TLinkList;

template <class T>
class TLinkItem : public CLinkNode {
public:
    TLinkItem() {}
    void insertBack(TLinkList<T> *l) { CLinkNode::insertBack((CLinkList *)l); }
    T *next() { return static_cast<T *>(m_next); }
};

/* a free function template: its instances come out in reverse order, as in belt.cpp */
template <class T>
void ExecLink(T *item, CLinkNode *end, void (*func)(T *))
{
    while (item != end) {
        func(item);
        item = item->next();
    }
}

template <class T>
class TLinkList : public CLinkNode {
public:
    typedef void (*ExecFunc)(T *item);

    T *begin() { return static_cast<T *>(CLinkNode::next()); }
    T *last() { return static_cast<T *>(CLinkNode::prev()); }
    CLinkNode *end() { return this; }

    static void exec(TLinkList *list, ExecFunc func);
    /* for a func that may delete its item */
    static void execSafe(TLinkList *list, ExecFunc func);
};

template <class T>
void TLinkList<T>::exec(TLinkList *list, ExecFunc func)
{
    ExecLink(list->begin(), list->end(), func);
}

/* for a func that may delete its item: moves the items to a local list, then back one at a time */
template <class T>
void TLinkList<T>::execSafe(TLinkList *list, ExecFunc func)
{
    if (!list->isEmpty()) {
        TLinkList tmp;
        list->copyLink((CLinkList *)&tmp);
        while (!tmp.isEmpty()) {
            T *item = tmp.begin();
            item->unlink();
            item->insertBack(list);
            func(item);
        }
    }
}

#endif
