/* effect.h -- m677's particles (effect.cpp). The names are guesses. */
#ifndef M677DLL_EFFECT_H
#define M677DLL_EFFECT_H

#include "REL/m677DLL/game.h"
#include "REL/m677DLL/game_object.h"

namespace m677 {

/* a particle model with virtual functions for its hook. Size 0x74 */
class CParticleObj : public CGameObj {
public:
    typedef void (CParticleObj::*ProcFunc)();

    CParticleObj(ANIMDATA *anim, const Vec *pos, int num);
    virtual ~CParticleObj();
    void procIdle();
    void procEnd();
    virtual void init(HU3D_PARTICLE_DATA *data) {}
    virtual void on_update() {}
    virtual void hook(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx) {}

protected:
    void setProc(ProcFunc proc) { m_proc = proc; }

    HU3D_MODELID m_model;      /* 0x10 */
    int m_14;                  /* 0x14 not read or written */
    HU3D_PARTICLE *m_particle; /* 0x18 */
    Vec m_vel;                 /* 0x1C never used */
    bool m_endF;               /* 0x28 */
    float m_time;              /* 0x2C never used */
    int m_30;                  /* 0x30 never used */
    int m_count;               /* 0x34 the particles that are out; of CSpark, frames */
    int m_num;                 /* 0x38 */
    int m_3C[5];               /* 0x3C not read or written */
    float m_size;              /* 0x50 metres; of CTwinkle, cm */
    float m_speed;             /* 0x54 metres per second */
    int m_58[2];               /* 0x58 not read or written */
    int m_fade;                /* 0x60 what the alpha loses a frame */
    int m_64;                  /* 0x64 not read or written */
    ProcFunc m_proc;           /* 0x68 */
};

/* smoke that rises. */
class CSmoke : public CParticleObj {
public:
    CSmoke(ANIMDATA *anim, const Vec *pos, int num, float size, float speed, int fade);
    virtual ~CSmoke();
    virtual void init(HU3D_PARTICLE_DATA *data);
    virtual void on_update();
    static void Hook(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx);
    virtual void hook(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx);
};

/* sparks that fly to all sides */
class CSpark : public CParticleObj {
public:
    CSpark(ANIMDATA *anim, const Vec *pos, int num, float size, float speed);
    virtual ~CSpark();
    virtual void init(HU3D_PARTICLE_DATA *data);
    virtual void on_update();
    static void Hook(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx);
    virtual void hook(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx);
};

/* dust that flies to all sides, most of it up or down */
class CDust : public CParticleObj {
public:
    CDust(ANIMDATA *anim, const Vec *pos, int num, float size, float speed, int fade);
    virtual ~CDust();
    virtual void init(HU3D_PARTICLE_DATA *data);
    virtual void on_update();
    static void Hook(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx);
    virtual void hook(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx);
};

/* lights that rise, grow and shrink */
class CTwinkle : public CParticleObj {
public:
    CTwinkle(ANIMDATA *anim, const Vec *pos, int num, float size);
    virtual ~CTwinkle();
    virtual void init(HU3D_PARTICLE_DATA *data);
    virtual void on_update();
    static void Hook(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx);
    virtual void hook(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx);
};

} // namespace m677

#endif
