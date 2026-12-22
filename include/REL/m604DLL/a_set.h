/* a_set.h -- ASet<T>: the one live list of T, reached through sm_ptr. Its two asserts are on lines 21 and 46 in
 * retail: keep both bodies on their lines. */
#ifndef M604DLL_A_SET_H
#define M604DLL_A_SET_H

#include "REL/m604DLL/assert.h"
#include "REL/m604DLL/tlink.h"

template <class T>
class ASet : public TLinkList<T> {
public:






    /* line 21 */
    ASet()
    {
        assert(sm_ptr == NULL);
        sm_ptr = this;
    }

    ~ASet()
    {
        clear();
    }











    /* line 46 */



    static ASet *instance()
    {
        assert(sm_ptr != 0);
        return sm_ptr;
    }

    void clear()
    {
        while (!this->isEmpty()) {
            delete this->last();
        }
    }

    /* (p->*func)() for every item; the next one is read after the call */
    void exec(void (T::*func)())
    {
        T *p = this->begin();
        CLinkNode *end = this->end();
        while (p != end) {
            (p->*func)();
            p = p->next();
        }
    }

    static ASet *sm_ptr;
};

template <class T>
ASet<T> *ASet<T>::sm_ptr;

#endif
