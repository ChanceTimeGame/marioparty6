/* effect.h -- m671's effects (effect.cpp). The names are guesses. */
#ifndef M671DLL_EFFECT_H
#define M671DLL_EFFECT_H

#include "REL/m671DLL/game_object2.h"
#include "REL/m671DLL/particle.h"

namespace m671 {

/* a ring of sparks; deletes itself when it is over. Size 0x18 */
class CHitEffect : public CGameObj {
public:
    CHitEffect(ANIMDATA *anim, const Vec *pos);
    virtual ~CHitEffect();
    virtual void on_update();

private:
    enum { PARTICLE_NUM = 32 };
    static void Hook(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx);

    CParticle m_particle; /* 0x10 */
};

/* a puff that comes out of the ship again and again. Size 0x34 */
class CSteam : public CGameObj {
public:
    CSteam(ANIMDATA *anim, const Vec *pos, const Vec *rot);
    virtual ~CSteam();
    virtual void on_update();

private:
    enum { PARTICLE_NUM = 64 };
    enum { STATE_WAIT, STATE_START, STATE_BLOW };
    static void Hook(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx);
    void init(HU3D_PARTICLE_DATA *data);
    void hook(MtxPtr mtx);

    HU3D_MODELID m_model;      /* 0x10 */
    HU3D_PARTICLE *m_particle; /* 0x14 */
    Vec m_pos;                 /* 0x18 */
    float m_time;              /* 0x24 */
    float m_wait;              /* 0x28 */
    int m_state;               /* 0x2C */
    bool m_endF;               /* 0x30 */
};

/* the dust under a ball. Size 0x28 */
class CSmoke {
public:
    CSmoke();
    ~CSmoke();
    void setPos(const Vec *pos);
    void setVel(const Vec *vel);
    void start(const Vec *pos);
    void stop();

private:
    enum { PARTICLE_NUM = 32 };
    enum { STATE_FADEIN, STATE_FADEOUT, STATE_END = 0xFF };
    static void Hook(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx);
    void init(HU3D_PARTICLE_DATA *data);
    void hook(MtxPtr mtx);

    HU3D_MODELID m_model;      /* 0x00 */
    ANIMDATA *m_anim;          /* 0x04 */
    HU3D_PARTICLE *m_particle; /* 0x08 */
    Vec m_pos;                 /* 0x0C */
    Vec m_vel;                 /* 0x18 */
    bool m_startF;             /* 0x24 */
    bool m_stopF;              /* 0x25 */
};

/* the mark on the ground where a ball falls. Size 0x2C */
class CMark : public CHookObj {
public:
    CMark();
    virtual ~CMark() {}
    void setDisp(bool dispF);
    virtual void on_update();
    virtual void draw(Mtx *mtx);
    void setPos(const Vec *pos)
    {
        m_pos.x = pos->x;
        m_pos.y = pos->y;
        m_pos.z = pos->z;
    }
    void setTPLvl(float tpLvl) { m_tpLvl = tpLvl; }
    void setScale(float scale) { m_scale = scale; }

private:
    ANIMDATA *m_anim; /* 0x14 */
    float m_tpLvl;    /* 0x18 */
    Vec m_pos;        /* 0x1C */
    float m_scale;    /* 0x28 */
};

/* sets the stage's light for the layers that follow: from above. Size 0x14 */
class CLightDown : public CHookObj {
public:
    CLightDown();
    virtual ~CLightDown() {}
    virtual void on_update();
    virtual void draw(Mtx *mtx);
};

/* the same from below. Size 0x14 */
class CLightUp : public CHookObj {
public:
    CLightUp();
    virtual ~CLightUp() {}
    virtual void on_update();
    virtual void draw(Mtx *mtx);
};

} // namespace m671

#endif
