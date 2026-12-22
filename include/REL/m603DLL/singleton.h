/* singleton.h -- CSingleton<T>: an empty base that registers the one live T.
 * `self` is a weak static: the linker keeps the copy of the first file that names it. */
#ifndef M603DLL_SINGLETON_H
#define M603DLL_SINGLETON_H

#include "REL/m603DLL/assert.h"





template <class T>
class CSingleton {
public:
    static T *self;




















    static T *getInstance()
    {
        assert(self != 0);
        return self;
    }







    CSingleton()
    {
        assert(self == 0);
        self = static_cast<T *>(this);
    }

    ~CSingleton()
    {
        self = 0;
    }

    static T *getInstancePtr() { return self; }
};

template <class T>
T *CSingleton<T>::self;

#endif
