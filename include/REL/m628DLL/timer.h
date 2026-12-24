/* timer.h -- CTimer (timer.cpp): owns an MGTIMER. Size 4. */
#ifndef M628DLL_TIMER_H
#define M628DLL_TIMER_H

#include "REL/m628DLL/game.h"

class CTimer {
public:
    CTimer(int type);
    ~CTimer();
    void setParam(int maxTime, int endTime, int recordTime);
    int getValue();
    void setPos(float x, float y);
    void getPos(float *x, float *y);
    void setModeOn(int type);
    void setModeOff();
    void stopTimer();
    void recordDispOn();
    void resetTimer();
    bool checkDone();
    void setRecord(int recordTime);
    void setBackColor(u8 r, u8 g, u8 b);

    MGTIMER *m_tm; /* 0x0 */
};

#endif
