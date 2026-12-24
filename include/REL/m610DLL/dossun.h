/* dossun.h -- m610::CDossun (obstacle.cpp): a Whomp that falls on the carts. The names are guesses. */
#ifndef M610DLL_DOSSUN_H
#define M610DLL_DOSSUN_H

#include "REL/m610DLL/game_object.h"
#include "REL/m610DLL/hit.h"
#include "REL/m610DLL/model.h"
#include "REL/m610DLL/shadow.h"
#include <memory>

namespace m610 {

/* Size 0x78 */
class CDossun : public CGameObj {
public:
    typedef void (CDossun::*ProcFunc)();

    CDossun(const CModel &model, ANIMDATA *shadow, const Vec *pos);
    virtual ~CDossun();
    virtual void on_update();
    const Vec &getPos() const { return m_hit.m_pos; }
    const CHitObj *getHit() const { return &m_hit; }
    bool isFalling() const { return m_vel.y < 0.0f; }

private:
    void setProc(ProcFunc proc) { m_proc = proc; }
    void procWait();  /* up in the air, transparent */
    void procShake(); /* appears */
    void procFall();
    void procLand();
    void procDown(); /* lies on the floor */
    void procRise(); /* disappears */

public:
    ProcFunc m_proc;                 /* 0x10 */
    CHitObj m_hit;                   /* 0x1C */
    Vec m_pos;                       /* 0x3C */
    Vec m_rot;                       /* 0x48 */
    Vec m_vel;                       /* 0x54 cm per frame */
    std::auto_ptr<CModel> m_model;   /* 0x60 */
    std::auto_ptr<CShadow> m_shadow; /* 0x64 */
    s16 m_light;                     /* 0x68 only by day */
    float m_tpLvl;                   /* 0x6C */
    float m_time;                    /* 0x70 seconds since the state began */
    float m_waitTime;                /* 0x74 seconds */
};

} // namespace m610

#endif
