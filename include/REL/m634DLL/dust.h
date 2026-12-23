/* dust.h -- m634's particles (dust.cpp). The names are guesses. */
#ifndef M634DLL_DUST_H
#define M634DLL_DUST_H

#include "REL/m634DLL/effect_obj.h"

namespace m634 {

/* a particle model with virtual functions for its hook. Size 0x44 */
class CParticleObj : public CEffectObj {
public:
    typedef void (CParticleObj::*ProcFunc)();

    CParticleObj(ANIMDATA *anim, const Vec *pos, int num);
    virtual ~CParticleObj();
    void procIdle();
    void procBlink();
    void procShow();
    void procEnd();
    virtual void on_update() {}
    virtual void onGame(int type);
    virtual void init(HU3D_PARTICLE_DATA *data) {}
    virtual void hook(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx) {}

protected:
    void setBaseProc(ProcFunc proc) { m_baseProc = proc; }

    HU3D_MODELID m_model;      /* 0x10 */
    int m_14;                  /* 0x14 not read or written */
    HU3D_PARTICLE *m_particle; /* 0x18 */
    Vec m_vel;                 /* 0x1C never used */
    bool m_endF;               /* 0x28 */
    float m_time;              /* 0x2C seconds */
    int m_30;                  /* 0x30 never used */
    int m_frame;               /* 0x34 */
    ProcFunc m_baseProc;       /* 0x38 onGame sets it, but nothing calls it */
};

/* the dust that flies up while someone cleans. Size 0x50 */
class CDust : public CParticleObj {
public:
    typedef void (CDust::*ProcFunc)();

    virtual void init(HU3D_PARTICLE_DATA *data);
    CDust(ANIMDATA *anim, const Vec *pos, int num, int layer);
    virtual ~CDust();
    virtual void on_update();
    static void Hook(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx);
    virtual void hook(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx);

private:
    void setProc(ProcFunc proc) { m_proc = proc; }

    ProcFunc m_proc; /* 0x44 */
};

/* a ring of light that grows, with lights inside it, when a piece of furniture is clean. Size 0x64 */
class CRing : public CParticleObj {
public:
    typedef void (CRing::*ProcFunc)();

    void initLight(HU3D_PARTICLE_DATA *data, HU3D_MODELID model, int no);
    CRing(ANIMDATA *anim, const Vec *pos, int num, int layer, int no, float delay);
    virtual ~CRing();
    virtual void on_update();
    static void Hook(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx);
    virtual void hook(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx);
    void updateRing(HU3D_PARTICLE_DATA *data);
    void updateLight(HU3D_PARTICLE_DATA *data);

private:
    enum { RING_NUM = 36, LIGHT_NUM = 12 };

    void setProc(ProcFunc proc) { m_proc = proc; }

    ProcFunc m_proc; /* 0x44 */
    float m_wait;    /* 0x50 seconds since the start */
    float m_delay;   /* 0x54 the ring shows after it */
    int m_no;        /* 0x58 never read */
    int m_num;       /* 0x5C the particles left */
    bool m_startF;   /* 0x60 */
};

} // namespace m634

#endif
