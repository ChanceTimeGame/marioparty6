/* dossun.h -- m653::CDossun (dossun.cpp): the giant dossun at the end of the field: it shakes, hops and lands hard
 * enough to shake the camera. Size 0x4C */
#ifndef M653DLL_DOSSUN_H
#define M653DLL_DOSSUN_H

#include "REL/m653DLL/game_object.h"
#include "REL/m653DLL/lerp.h"
#include "REL/m653DLL/model.h"

namespace m653 {

class CDossun : public CGameObj, public CModel {
public:
    typedef void (CDossun::*ProcFunc)();

    CDossun();
    void procNone();
    virtual ~CDossun();
    void update();
    void start(); /* waits, then shakes */
    void procWait();
    void procShake();
    void procLeanWait(); /* the next two are not used */
    void procLeanBack();
    void jump();
    void procJump();
    void updateModel();
    void land();
    virtual void on_update();

private:
    void setProc(ProcFunc proc) { m_proc = proc; }
    int getTimer() const { return m_timer; }
    void setTimer(int timer) { m_timer = timer; }

    ProcFunc m_proc;    /* 0x14 */
    s16 m_light_id;     /* 0x20 */
    Vec m_pos;          /* 0x24 */
    float m_velY;       /* 0x30 */
    CLerp<float> m_rot; /* 0x34 degrees */
    int m_timer;        /* 0x48 */
};

} // namespace m653

#endif
