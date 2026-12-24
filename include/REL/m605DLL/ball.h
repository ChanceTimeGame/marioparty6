/* ball.h -- m605::CBall (ball.cpp): the rock that rolls after the players. The names are guesses. */
#ifndef M605DLL_BALL_H
#define M605DLL_BALL_H

#include "REL/m605DLL/ctrl_point.h"
#include "REL/m605DLL/effect.h"
#include "REL/m605DLL/event.h"
#include "REL/m605DLL/game_object.h"
#include "REL/m605DLL/model.h"
#include "REL/m605DLL/sphere.h"
#include <memory>

namespace m605 {

/* Size 0xD0 */
class CBall : public CEventListener, public CGameObj {
public:
    typedef void (CBall::*ProcFunc)();
    CBall();
    virtual ~CBall() {}
    virtual void on_event(const CEvent *event);
    virtual void on_update();
    bool isHit(const CSphere &sphere);
    bool push(CSphere *sphere); /* moves the sphere out of the ball; true when it touched it */

private:
    void procDrop();
    void procStart();
    void procRoll();
    void procFall();
    void updateRot();
    void updateMatrix();
    void updateSphere();
    void setProc(ProcFunc proc) { m_proc = proc; }
    float getRadius() { return m_point.w; }
    float getBottom() { return m_point.y - m_point.w; }

    CModel m_model;                  /* 0x14 */
    Quaternion m_rot;                /* 0x18 */
    float m_swing;                   /* 0x28 the phase of its swing to the left and to the right */
    CCtrlPoint m_point;              /* 0x2C the centre and the radius */
    Vec m_prevPos;                   /* 0x48 */
    CSphere m_left;                  /* 0x54 */
    CSphere m_right;                 /* 0x64 */
    CCtrlPoint m_front;              /* 0x74 the course before the ball, for the camera */
    CCtrlPoint m_view;               /* 0x90 what the camera sees before and after the ball rolls */
    std::auto_ptr<CBallDust> m_dust; /* 0xAC */
    Vec m_vel;                       /* 0xB0 */
    ProcFunc m_proc;                 /* 0xBC */
    bool m_groundF;                  /* 0xC8 */
    bool m_endF;                     /* 0xC9 */
    float m_gravity;                 /* 0xCC */
};

} // namespace m605

#endif
