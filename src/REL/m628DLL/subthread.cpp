/* subthread.cpp -- CSubThread: a coroutine on an OSThread. The asserts sit on lines 77 and 80. */
#include "REL/m628DLL/subthread.h"
#include "REL/m628DLL/assert.h"

static const char rcsid[] = "$Id: subthread.cpp,v 1.6 2004/02/17 09:22:00 hanamasu Exp $";

s32 CSubThread::GetStartPriority()
{
    return ::OSGetThreadPriority(::OSGetCurrentThread());
}

CSubThread::CSubThread(u32 stackSize) : m_th(ThreadMain, this, stackSize, GetStartPriority(), 1)
{
}

/* m_th's destructor ends the thread */
CSubThread::~CSubThread()
{
}

bool CSubThread::isTerminated()
{
    return ::OSIsThreadTerminated(m_th);
}

/* runs the thread until it calls sleepThread or returns */
int CSubThread::wakeupThread(int param)
{
    if (::OSIsThreadTerminated(m_th)) {
        return m_param;
    }
    m_param = param;
    ::OSResumeThread(m_th);
    ::OSWaitSemaphore(m_sem);
    m_th.getStackRemain();
    ::OSCheckActiveThreads();
    return m_param;
}

/* called on the thread itself: hands param to the waker and waits for the next wakeupThread */
int CSubThread::sleepThread(int param)
{


































    assert(::OSGetCurrentThread() == m_th);


    assert(!::OSIsThreadTerminated(m_th));
    m_param = param;
    ::OSSignalSemaphore(m_sem);
    ::OSSuspendThread(m_th);
    return m_param;
}

void *CSubThread::ThreadMain(void *arg)
{
    CSubThread *self = (CSubThread *)arg;
    self->thread_exec(self->m_param);
    ::OSSignalSemaphore(self->m_sem);
    return 0;
}
