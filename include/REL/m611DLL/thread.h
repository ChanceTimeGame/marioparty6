/* thread.h -- CThread (thread.cpp): an OSThread with its stack. Size 0x31C. */
#ifndef M611DLL_THREAD_H
#define M611DLL_THREAD_H

#include "REL/m611DLL/game.h"

typedef void *(*CThreadFunc)(void *arg);

class CThread {
public:
    CThread(CThreadFunc func, void *arg, u32 stackSize, s32 priority, u16 attr);
    CThread(CThreadFunc func, void *arg, u32 *stack, u32 stackSize, s32 priority, u16 attr);
    void createThread(CThreadFunc func, void *arg, u32 *stack, u32 words, s32 priority, u16 attr);
    ~CThread();
    u32 getStackRemain();
    static int checkStackOverflow(u32 *p, int mode);
    static void initStack(u32 *p, u32 words);
    operator OSThread *() { return &m_thread; }

    OSThread m_thread; /* 0x000 */
    u32 *m_stack;      /* 0x318 NULL when the caller supplied it */
};

#endif
