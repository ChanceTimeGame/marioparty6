/* timer.cpp -- CTimer: an MGTIMER owned by a C++ object. The asserts sit on lines 36, 38 and 79. */
#include "REL/m673DLL/timer.h"
#include "REL/m673DLL/assert.h"

static const char rcsid[] = "$Id: timer.cpp,v 1.14.2.2 2004/05/17 02:46:28 shohyama Exp $";

















CTimer::CTimer(int type)
{
    switch (type) {
        case 0:
            m_tm = MgTimerCreate(MGTIMER_TYPE_NORMAL);
            break;
        case 1:
            m_tm = MgTimerCreate(MGTIMER_TYPE_RECORD);
            break;
        case 2: m_tm = MgTimerCreate(MGTIMER_TYPE_SCORE); break;
        default:


            assert(false);
    }
    assert(m_tm != NULL);
}

CTimer::~CTimer()
{
    MgTimerKill(m_tm);
}

void CTimer::setParam(int maxTime, int endTime, int recordTime)
{
    MgTimerParamSet(m_tm, maxTime, endTime, recordTime);
}

int CTimer::getValue() { return MgTimerValueGet(m_tm); }

void CTimer::setPos(float x, float y) { MgTimerPosSet(m_tm, x, y); }

void CTimer::getPos(float *x, float *y) { MgTimerPosGet(m_tm, x, y); }








void CTimer::setModeOn(int type)
{
    switch (type) {
        case 0:
            MgTimerModeOnSet(m_tm, MGTIMER_OFFTYPE_NORMAL);
            break;
        case 1:
            MgTimerModeOnSet(m_tm, MGTIMER_OFFTYPE_FADEOUT);
            break;
        case 2:
            MgTimerModeOnSet(m_tm, MGTIMER_OFFTYPE_FLASH);
            break;
        default:


            assert(false);
    }
}

void CTimer::setModeOff()
{
    MgTimerModeOffSet(m_tm);
}

/* freezes the countdown */
void CTimer::stopTimer()
{
    if (!m_tm->stopF) {
        m_tm->stopF = TRUE;
        m_tm->mode = MGTIMER_MODE_ON;
    }
}

void CTimer::recordDispOn()
{
    MgTimerRecordDispOn(m_tm);
}

void CTimer::resetTimer()
{
    MgTimerKill(m_tm);
    m_tm = MgTimerCreate(MGTIMER_TYPE_NORMAL);
}

bool CTimer::checkDone()
{
    return MgTimerDoneCheck(m_tm);
}

void CTimer::setRecord(int recordTime)
{
    if (!_CheckFlag(FLAG_MG_PRACTICE)) {
        MgTimerRecordSet(m_tm, recordTime);
    }
}

void CTimer::setBackColor(u8 r, u8 g, u8 b)
{
    MgTimerBackColorSet(m_tm, r, g, b);
}
