/* confetti.h -- confetti.cpp's classes: the confetti a player leaves, the trail behind a player, the fireworks at the
 * top of the course and the sky behind it. */
#ifndef M604DLL_CONFETTI_H
#define M604DLL_CONFETTI_H

#include "REL/m604DLL/gameobject.h"
#include "REL/m604DLL/singleton.h"

namespace m604 {

/* coloured confetti falling around a point. Size 0x28 */
class CConfetti {
public:
    static void Hook(HU3D_MODEL *modelP, HU3D_PARTICLE *particleP, Mtx mtx);
    CConfetti(Vec *pos, int cameraBit);
    ~CConfetti();
    void initParticle(HU3D_PARTICLE_DATA *data);
    void updateParticle(Mtx mtx);
    void start(Vec *pos);
    void setVel(Vec *vel);
    void initAll();
    void stop(); /* no new particles; the live ones fade out */

    HU3D_MODELID m_model;      /* 0x00 */
    ANIMDATA *m_anim;          /* 0x04 */
    HU3D_PARTICLE *m_particle; /* 0x08 */
    Vec m_pos;                 /* 0x0C */
    Vec m_vel;                 /* 0x18 never read */
    bool m_dispF;              /* 0x24 */
    bool m_stopF;              /* 0x25 */
};

/* a ribbon through up to 16 points. Size 0x288 */
class CTrail : public CGameObject {
public:
    enum { NUM_POINT = 16 };

    static void Hook(HU3D_MODEL *modelP, Mtx *mtx);
    CTrail(Vec *pos, int cameraBit);
    virtual ~CTrail();
    virtual void on_new_mode(int mode);
    virtual void on_update();
    void draw(Mtx *mtx);
    void initPoint();
    void start(Vec *pos);
    void calcEdge();
    void drawEdge();
    void addPoint(Vec *pos);

    HU3D_MODELID m_model;      /* 0x10 */
    ANIMDATA *m_anim;          /* 0x14 */
    int m_num;                 /* 0x18 points used */
    Vec m_pos;                 /* 0x1C */
    Vec m_rot;                 /* 0x28 only y is used */
    Vec m_scale;               /* 0x34 never read */
    Vec m_point[NUM_POINT];    /* 0x40 */
    Vec m_edge[NUM_POINT][2];  /* 0x100 */
    int m_alpha;               /* 0x280 */
    bool m_dispF;              /* 0x284 */
};

/* one burst. Size 0x3C */
class CFirework : public CGameObject {
public:
    static void Hook(HU3D_MODEL *modelP, HU3D_PARTICLE *particleP, Mtx mtx);
    CFirework(Vec *pos, int color, int no);
    virtual ~CFirework();
    virtual void on_new_mode(int mode);
    virtual void on_update();
    void initParticle(HU3D_PARTICLE_DATA *data, int idx, int num);
    void updateParticle(Mtx mtx);

    HU3D_MODELID m_model;      /* 0x10 */
    HU3D_PARTICLE *m_particle; /* 0x14 */
    Vec m_pos;                 /* 0x18 */
    Vec m_basePos;             /* 0x24 */
    int m_color;               /* 0x30 */
    bool m_endF;               /* 0x34 no particle is left */
    int m_no;                  /* 0x38 the screen it is shown on */
};

/* fires a burst now and then on the screens that show the top of the course; lives 5 seconds. Size 0x24 */
class CFireworkMgr : public CGameObject, public CSingleton<CFireworkMgr> {
public:
    CFireworkMgr();
    virtual ~CFireworkMgr();
    virtual void on_new_mode(int mode);
    virtual void on_update();
    ANIMDATA *getAnim() { return m_anim; }

    ANIMDATA *m_anim; /* 0x10 */
    int m_state;      /* 0x14 */
    u32 m_wait;       /* 0x18 frames */
    u32 m_timer;      /* 0x1C */
    float m_time;     /* 0x20 seconds */
};

/* the gradient behind one screen. Size 0x28 */
class CSky : public CGameObject {
public:
    static void Hook(HU3D_MODEL *modelP, Mtx *mtx);
    CSky(int no);
    virtual ~CSky();
    virtual void on_new_mode(int mode);
    virtual void on_update();
    void draw(Mtx *mtx);

    HU3D_MODELID m_model; /* 0x10 */
    Vec m_pos;            /* 0x14 */
    int m_no;             /* 0x20 */
    s16 m_mgTime;         /* 0x24 day or night */
};

} // namespace m604

#endif
