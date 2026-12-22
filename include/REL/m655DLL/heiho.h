/* heiho.h -- the Shy Guys (heiho.cpp). */
#ifndef M655DLL_HEIHO_H
#define M655DLL_HEIHO_H

#include "REL/m655DLL/ctrl_point.h"
#include "REL/m655DLL/event_hm.h"
#include "REL/m655DLL/game_object.h"
#include "REL/m655DLL/model_motion.h"

namespace m655 {

/* one of the three that hold the ropes. Size 0x64 */
class CHeiho : public CGameObj, public CModelMotion {
public:
    typedef void (CHeiho::*ProcFunc)();

    static void Create();

    CHeiho(int no);
    virtual ~CHeiho();
    void onRelease(const CEvent *event);
    void onEnd(const CEvent *event);
    void onPush(const CEvent *event);
    void onHide(const CEvent *event);
    virtual void on_update();
    void procHold();
    void procRelease();
    void procReleaseEnd();
    void procPush();
    void holdRope();

private:
    void setProc(ProcFunc proc) { m_proc = proc; }

    CEventHM m_event;   /* 0x24 of channel 0 */
    CEventHM m_noEvent; /* 0x2C of its own channel */
    ProcFunc m_proc;    /* 0x34 */
    u8 m_holdF : 1;     /* 0x40 */
    u8 m_endF : 1;
    int m_no;           /* 0x44 */
    CCtrlPoint m_point; /* 0x48 */
};

/* the one that lifts a player to the goal when none has reached it. Size 0x98 */
class CHeihoHelp : public CGameObj, public CModelMotion {
public:
    typedef void (CHeihoHelp::*ProcFunc)();

    CHeihoHelp();
    virtual ~CHeihoHelp();
    virtual void on_update();
    void procRise();
    void procWait();
    void procLeave();
    void hangPlayer();
    void updateSe();

private:
    void setProc(ProcFunc proc) { m_proc = proc; }
    void setCount(int count) { m_count = count; }
    bool countDown() { return m_count > 0 && --m_count == 0; }

    ProcFunc m_proc;       /* 0x24 */
    int m_target_id;       /* 0x30 the player */
    Vec m_pos;             /* 0x34 */
    Vec m_start;           /* 0x40 */
    Vec m_goal;            /* 0x4C */
    int m_count;           /* 0x58 frames */
    CCtrlPoint m_point;    /* 0x5C */
    CCtrlPoint m_camPoint; /* 0x78 */
    int m_seNo;            /* 0x94 -1 when there is none */
};

} // namespace m655

#endif
