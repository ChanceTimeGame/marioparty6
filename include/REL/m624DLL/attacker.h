/* attacker.h -- m624::CAttacker (attacker.cpp): the big enemy at the end of the course: it shakes, hops and lands hard
 * enough to rock the stage. Size 0x50 */
#ifndef M624DLL_ATTACKER_H
#define M624DLL_ATTACKER_H

#include "REL/m624DLL/lerp.h"
#include "REL/m624DLL/model.h"
#include "REL/m624DLL/model_obj.h"

namespace m624 {

class CAttacker : public CModelObj {
public:
    typedef void (CAttacker::*ProcFunc)();

    CAttacker();
    void procNone();
    virtual ~CAttacker();
    virtual void on_update();
    virtual void on_start(); /* waits 2 to 10 seconds, then shakes */
    void procWait();
    void procShake();
    void procLean();     /* the next three are not used */
    void procLeanWait();
    void procLeanBack();
    void makeLeanMtx(Mtx mtx, const Vec &pivot);
    void updateLean();
    void jump();
    void procJump();
    void updateModel();

    void setProc(ProcFunc proc) { m_proc = proc; }
    int getTimer() const { return m_timer; }
    void setTimer(int timer) { m_timer = timer; }

    ProcFunc m_proc;       /* 0x14 */
    CModel m_model;        /* 0x20 */
    s16 m_light_id;        /* 0x22 */
    Vec m_pos;             /* 0x24 */
    float m_velY;          /* 0x30 */
    CLerp<float> m_rot;    /* 0x34 degrees */
    int m_timer;           /* 0x48 */
    int m_side;            /* 0x4C not used */
};

} // namespace m624

#endif
