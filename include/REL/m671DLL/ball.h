/* ball.h -- m671::CBall (ball.cpp): an iron ball. Size 0xC0 */
#ifndef M671DLL_BALL_H
#define M671DLL_BALL_H

#include "REL/m671DLL/effect.h"
#include "REL/m671DLL/event_hm.h"
#include "REL/m671DLL/game_object.h"
#include "REL/m671DLL/hit_obj.h"
#include "REL/m671DLL/model.h"
#include <memory>

namespace m671 {

class CBall : public CGameObj, public CModel {
public:
    typedef void (CBall::*ProcFunc)();

    CBall(unsigned int dataNum, int no);
    virtual ~CBall();
    virtual void on_update();

    void setPos(const Vec *pos);
    void hide();
    void show();
    void drop(const Vec *pos);      /* comes down to the thrower */
    void throwOut(const Vec *vel);
    void hitWall();
    void setVel(const Vec *vel);
    void setRotY(float deg);
    void procIdle();
    void procDrop();
    void procMove();
    void onStop(const CEvent *event);
    void onEnd(const CEvent *event);
    void procStop();
    void procEnd();
    void idle();
    void roll(const Vec *from, const Vec *to);

    Vec getPos() const { return m_hit.m_pos; }
    Vec getVel() const { return m_vel; }
    float getSpeed() const { return m_speed; }
    void setSpeed(float speed) { m_speed = speed; }
    bool isMove() { return m_moveF; }
    bool isEnable() { return m_hit.isEnable() == true; }
    bool isStop() { return m_stopF; }

private:
    static void MatHook(HU3D_DRAW_OBJ *drawObj, HSF_MATERIAL *material);
    void matHook(HU3D_DRAW_OBJ *drawObj, HSF_MATERIAL *material);

    MtxPtr getModelMtx() { return *static_cast<CModel *>(this)->getMatrix(); }
    void setProc(ProcFunc proc) { m_proc = proc; }

    CHitSphere m_hit;              /* 0x14 */
    Vec m_vel;                     /* 0x3C */
    Mtx m_mtx;                     /* 0x48 */
    Quaternion m_rot;              /* 0x78 */
    bool m_moveF;                  /* 0x88 */
    int m_no;                      /* 0x8C */
    float m_speed;                 /* 0x90 */
    float m_brake;                 /* 0x94 */
    float m_scale;                 /* 0x98 */
    float m_time;                  /* 0x9C seconds */
    bool m_slowF;                  /* 0xA0 */
    bool m_landF;                  /* 0xA1 */
    bool m_stopF;                  /* 0xA2 */
    bool m_seF;                    /* 0xA3 */
    std::auto_ptr<CSmoke> m_smoke; /* 0xA4 */
    std::auto_ptr<CMark> m_mark;   /* 0xA8 */
    CEventHM m_event;              /* 0xAC of channel 0 */
    ProcFunc m_proc;               /* 0xB4 */
};

} // namespace m671

#endif
