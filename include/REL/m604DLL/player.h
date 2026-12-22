/* player.h -- m604::CPlayer and its day and night versions. */
#ifndef M604DLL_PLAYER_H
#define M604DLL_PLAYER_H

#include "REL/m604DLL/game.h"
#include "REL/m604DLL/a_set.h"

namespace m604 {

class CPlayer : public TLinkItem<CPlayer> {
public:
    typedef void (CPlayer::*ProcFunc)();

    CPlayer(int no);
    void procPlay() {}
    void procIntro() {}
    void setProc(ProcFunc proc) { m_proc = proc; }
    int getNo() { return m_no; }
    int getCharNo() { return m_charNo; }
    int getScore() { return m_score; }
    bool isIdle() { return m_turn <= 0; }
    bool isClimb() { return (0.0f == m_unk60) ? false : true; }

    ProcFunc m_proc; /* 0x08 */
    int m_no;        /* 0x14 */
    Vec m_pos;       /* 0x18 */
    int m_row;       /* 0x24 */
    int m_state;     /* 0x28 */
    int m_turn;      /* 0x2C */
    int m_unk30[6];
    int m_charNo;    /* 0x48 */
    int m_unk4C[5];
    float m_unk60;   /* 0x60 */
    int m_unk64[4];

    virtual void update() {}               /* 0x08 */
    virtual ~CPlayer();                    /* 0x0C */
    virtual void setResult(bool win) {}    /* 0x10 */
    virtual void finish() {}               /* 0x14 */
    virtual void startIntro();                   /* 0x18 */
    virtual void startPlay();                  /* 0x1C */

    int m_unk78[5];
    int m_score;     /* 0x8C */
    int m_unk90[13];
};

inline void CPlayer::startPlay()
{
    setProc(&CPlayer::procPlay);
}

inline void CPlayer::startIntro()
{
    setProc(&CPlayer::procIntro);
}

/* the day version (a race) */
class CPlayerDay : public CPlayer {
public:
    typedef void (CPlayerDay::*DayProcFunc)();

    CPlayerDay(int no);
    virtual void update();
    virtual ~CPlayerDay();
    virtual void setResult(bool win);
    virtual void finish();
    virtual void startIntro();
    virtual void startPlay();
    void setDayProc(DayProcFunc proc) { m_dayProc = proc; }
    void procStart(); /* fn_1_104DC */
    void procIntro(); /* fn_1_FF5C */

    DayProcFunc m_dayProc; /* 0xC4 */
    int m_unkD0[3];
};

/* the night version (points) */
class CPlayerNight : public CPlayer {
public:
    typedef void (CPlayerNight::*NightProcFunc)();

    CPlayerNight(int no);
    virtual void update();
    virtual ~CPlayerNight();
    virtual void setResult(bool win);
    virtual void finish();
    virtual void startIntro();
    virtual void startPlay();
    void setNightProc(NightProcFunc proc) { m_nightProc = proc; }
    void procStart(); /* fn_1_12BCC */
    void procIntro(); /* fn_1_128EC */

    NightProcFunc m_nightProc; /* 0xC4 */
    int m_unkD0[2];
};

inline void CPlayerDay::startPlay()
{
    setDayProc(&CPlayerDay::procStart);
}

inline void CPlayerDay::startIntro()
{
    setDayProc(&CPlayerDay::procIntro);
}

inline void CPlayerNight::startPlay()
{
    setNightProc(&CPlayerNight::procStart);
}

inline void CPlayerNight::startIntro()
{
    setNightProc(&CPlayerNight::procIntro);
}

} // namespace m604

#endif
