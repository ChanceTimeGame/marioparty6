/* subthread.h -- CSubThread (subthread.cpp): a coroutine. wakeupThread(v) runs the thread until it calls
 * sleepThread(v2) or returns; each side gets the other's value through m_param. Size 0x338. */
#ifndef M624DLL_SUBTHREAD_H
#define M624DLL_SUBTHREAD_H

#include "REL/m624DLL/thread.h"

class CSemaphore {
public:
    CSemaphore() { OSInitSemaphore(&m_sem, 0); }
    operator OSSemaphore *() { return &m_sem; }

    OSSemaphore m_sem;
};

class CSubThread {
public:
    virtual ~CSubThread();               /* 0x08 */
    virtual void thread_exec(int param) = 0; /* 0x0C */

    static s32 GetStartPriority();
    CSubThread(u32 stackSize);
    bool isTerminated();
    int wakeupThread(int param);
    int sleepThread(int param);
    static void *ThreadMain(void *arg);

    CThread m_th;     /* 0x008 */
    CSemaphore m_sem; /* 0x328 */
    int m_param;      /* 0x334 */
};

#endif
