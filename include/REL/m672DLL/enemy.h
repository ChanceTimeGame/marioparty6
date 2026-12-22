/* enemy.h -- m672::CEnemy (enemy.cpp): the one who watches the players and pulls the lever. The names are guesses. Size
 * 0x64. */
#ifndef M672DLL_ENEMY_H
#define M672DLL_ENEMY_H

#include "REL/m672DLL/event_hm.h"
#include "REL/m672DLL/game_object.h"
#include "REL/m672DLL/model_motion.h"
#include "REL/m672DLL/singleton.h"

namespace m672 {

class CEnemy : public CGameObj, public CModelMotion, public CSingleton<CEnemy> {
public:
    typedef void (CEnemy::*ProcFunc)();

    CEnemy(unsigned int dataNum, const Vec *pos, float rotY);
    virtual ~CEnemy();
    virtual void on_update();
    void setMotion(unsigned int motion, bool loopF); /* unless it is the last one set */
    void procIdle();
    void procUnk1();
    void procUnk2();
    void procLever();
    void procResult();
    void onIntro(const CEvent *event);
    void onStart(const CEvent *event);
    void onGo(const CEvent *event);
    void onOut(const CEvent *event); /* a player is out */
    void onEnd(const CEvent *event);
    void onResult(const CEvent *event);

private:
    void setProc(ProcFunc proc) { m_proc = proc; }

    Vec m_pos;             /* 0x24 */
    Vec m_unk30;           /* 0x30 never set */
    unsigned int m_motion; /* 0x3C */
    unsigned int m_wait;   /* 0x40 frames until the lever shakes the field */
    bool m_leverF;         /* 0x44 */
    HU3D_LLIGHTID m_light; /* 0x46 */
    CEventHM m_event;      /* 0x48 of channel 0 */
    CEventHM m_fieldEvent; /* 0x50 of channel 1 */
    ProcFunc m_proc;       /* 0x58 */
};

} // namespace m672

#endif
