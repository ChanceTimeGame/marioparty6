/* a_set.h -- ASet<T>: the one live list of T, reached through sm_ptr. The asserts sit on lines 21 (constructor)
 * and 46 (instance): keep both bodies on their lines. */



#ifndef M604DLL_A_SET_H
#define M604DLL_A_SET_H

#include "REL/m604DLL/assert.h"
#include "REL/m604DLL/tlink.h"

template <class T>
class ASet : public TLinkList<T> {
public:




    ASet()
    {
        assert(sm_ptr == NULL);
        sm_ptr = this;
    }
    ~ASet()
    {
        clear();
    }
















    static ASet *instance()
    {
        assert(sm_ptr != 0);
        return sm_ptr;
    }

    /* deletes every element, last first */
    void clear()
    {
        while (!this->isEmpty()) {
            delete this->last();
        }
    }

    /* calls (p->*f)() for every element */
    void exec(void (T::*f)())
    {
        T *p = this->begin();
        CLinkNode *e = this->end();
        for (; p != e; p = p->next()) {
            (p->*f)();
        }
    }

    static ASet *sm_ptr;
};

template <class T>
ASet<T> *ASet<T>::sm_ptr;

#endif
