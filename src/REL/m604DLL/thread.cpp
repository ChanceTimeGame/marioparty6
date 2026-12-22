/* thread.cpp -- CThread: an OSThread that owns its stack. The checks sit on lines 88, 102 and 133. */
#include "REL/m604DLL/thread.h"
#include "REL/m604DLL/assert.h"
#include "REL/m604DLL/new.h"

static const char rcsid[] = "$Id: thread.cpp,v 1.6 2004/02/17 09:22:00 hanamasu Exp $";

#define STACK_MAGIC 0xDEADBABE
#define STACK_GUARD_WORDS 8

/* fills the stacks and reports their use; never set in retail */
static bool s_debug;

CThread::CThread(CThreadFunc func, void *arg, u32 stackSize, s32 priority, u16 attr)
{
    u32 words = stackSize / sizeof(u32);
    u32 *stack = new u32[words];
    m_stack = stack;
    createThread(func, arg, stack, words, priority, attr);
}

/* the caller keeps the stack */
CThread::CThread(CThreadFunc func, void *arg, u32 *stack, u32 stackSize, s32 priority, u16 attr)
{
    m_stack = NULL;
    u32 words = stackSize / sizeof(u32);
    createThread(func, arg, stack, words, priority, attr);
}

























































void CThread::createThread(CThreadFunc func, void *arg, u32 *stack, u32 words, s32 priority, u16 attr)
{
    assert(priority >= OS_PRIORITY_MIN && priority <= OS_PRIORITY_MAX);
    initStack(stack, words);
    checkStackOverflow(stack, 0);
    bool created = ::OSCreateThread(&m_thread, func, arg, stack + words, words * sizeof(u32), priority, attr);
    if (!created) {









        OSHalt("OSCreateThread() failed.");
    }
}

CThread::~CThread()
{
    if (!::OSIsThreadTerminated(&m_thread)) {
        ::OSCancelThread(&m_thread);
    }
    if (s_debug) {
        u32 total = (u32)m_thread.stackBase - (u32)m_thread.stackEnd;
        u32 remain = getStackRemain();
        printf("delete CThread@%p\nstack remain/total = 0x%08x/0x%08x (%f%%)\n", this, remain, total,
            100.0 * remain / total);
    }
    delete[] m_stack;
}

/* bytes of the stack that still hold the fill pattern; halts when the guard words are gone */
u32 CThread::getStackRemain()
{
    u32 *end = m_thread.stackEnd;
    if (checkStackOverflow(end, 1)) {








        OSHalt("stack overflow\n");
    }
    u32 *p = end;
    u32 *base = (u32 *)m_thread.stackBase;
    for (; p < base; p++) {
        if (*p != STACK_MAGIC) {
            break;
        }
    }
    return (u32)p - (u32)end;
}

/* mode 0 writes the guard words, mode 1 returns 1 when one of them has changed */
int CThread::checkStackOverflow(u32 *p, int mode)
{
    u32 *end = p + STACK_GUARD_WORDS;
    switch (mode) {
        case 0:
            while (p != end) {
                *p++ = STACK_MAGIC;
            }
            break;
        case 1:
            while (p != end) {
                if (*p++ != STACK_MAGIC) {
                    return 1;
                }
            }
            break;
    }
    return 0;
}

void CThread::initStack(u32 *p, u32 words)
{
    if (s_debug) {
        u32 *end = p + words;
        while (p != end) {
            *p++ = STACK_MAGIC;
        }
    }
}
