/* effect.h -- effect.cpp: groups of flat particles, each with a hook model that draws them. m672::CSmoke rises and fades,
 * CGas grows out of a pot and hits what it reaches, CWarp is a ring of light with sparks around it. The names are guesses. */
#ifndef M672DLL_EFFECT_H
#define M672DLL_EFFECT_H

#include "REL/m672DLL/game_object2.h"
#include "REL/m672DLL/hit.h"
#include "REL/m672DLL/util.h"
#include <vector>

namespace m672 {

/* Size 0x28 */
class CEffect : public CHookObj {
public:
    CEffect(ANIMDATA *anim, int num, const Vec &pos);
    virtual ~CEffect() {}

    ANIMDATA *m_anim; /* 0x14 */
    Vec m_pos;        /* 0x18 */
    int m_num;        /* 0x24 the number of particles */
};

/* Size 0x3C */
struct CSmokeParticle {
    enum { STATE_WAIT, STATE_IN, STATE_MOVE, STATE_END };

    Vec m_pos;           /* 0x00 */
    Vec m_dir;           /* 0x0C */
    float m_rot;         /* 0x18 degrees */
    float m_width;       /* 0x1C */
    float m_height;      /* 0x20 */
    float m_scale;       /* 0x24 */
    float m_speed;       /* 0x28 */
    float m_alpha;       /* 0x2C 0 to 255 */
    unsigned int m_wait; /* 0x30 frames */
    int m_state;         /* 0x34 */
    bool m_dispF;        /* 0x38 */
};

/* Size 0x44 */
class CSmoke : public CEffect {
public:
    typedef void (CSmoke::*ProcFunc)();

    CSmoke(ANIMDATA *anim, int num, int layer, Vec pos);
    virtual ~CSmoke();
    void setPos(Vec pos) { CopyVec(m_pos, pos); }
    void initParticle(CSmokeParticle &p);
    virtual void on_update();
    virtual void draw(Mtx *mtx);
    void stop() { m_stopF = true; }

private:
    const CSmokeParticle &getParticle(int no) const { return m_particle.at(no); }

    bool m_stopF;                           /* 0x28 a particle that has faded out does not come back */
    std::vector<CSmokeParticle> m_particle; /* 0x2C */
    ProcFunc m_proc;                        /* 0x38 always null */
};

/* Size 0x44 */
struct CGasParticle {
    enum { STATE_WAIT, STATE_IN, STATE_MOVE, STATE_END };

    Vec m_pos;           /* 0x00 from the pot, before it is turned by m_rotY */
    Vec m_dir;           /* 0x0C */
    float m_rotY;        /* 0x18 degrees */
    float m_rot;         /* 0x1C */
    float m_width;       /* 0x20 */
    float m_height;      /* 0x24 */
    float m_scale;       /* 0x28 */
    float m_scaleSpeed;  /* 0x2C */
    float m_speed;       /* 0x30 */
    float m_alpha;       /* 0x34 0 to 255 */
    unsigned int m_wait; /* 0x38 frames */
    int m_state;         /* 0x3C */
    bool m_dispF;        /* 0x40 */
};

/* Size 0x64 */
class CGas : public CEffect {
public:
    typedef void (CGas::*ProcFunc)();

    CGas(ANIMDATA *anim, int num, int layer, Vec pos);
    virtual ~CGas();
    void initParticle(CGasParticle &p);
    virtual void on_update();
    virtual void draw(Mtx *mtx);
    void start();
    void stop();
    void setOfs(Vec ofs) { CopyVec(m_ofs, ofs); }
    void setRotY(float rotY) { m_rotY = rotY; }
    void setDrawRotY(float rotY) { m_drawRotY = rotY; }

    Vec m_ofs;    /* 0x28 where the gas comes out, turned by m_drawRotY */
    float m_rotY; /* 0x34 the way new particles go */
    float m_drawRotY; /* 0x38 */
    bool m_startF; /* 0x3C */
    bool m_stopF; /* 0x3D */

private:
    const CGasParticle &getParticle(int no) const { return m_particle.at(no); }

    std::vector<CGasParticle> m_particle; /* 0x40 */
    std::vector<CHit *> m_hit;            /* 0x4C one for each particle */
    ProcFunc m_proc;                      /* 0x58 always null */
};

/* Size 0x30 */
struct CWarpParticle {
    Vec m_pos;          /* 0x00 */
    float m_width;      /* 0x0C */
    float m_height;     /* 0x10 */
    float m_scale;      /* 0x14 */
    float m_wave;       /* 0x18 degrees; it goes up and down */
    float m_angle;      /* 0x1C degrees, around the ring */
    float m_waveSpeed;  /* 0x20 */
    float m_angleSpeed; /* 0x24 */
    float m_radius;     /* 0x28 */
    float m_rot;        /* 0x2C */
};

/* Size 0x5C */
class CWarp : public CEffect {
public:
    enum { STATE_IN, STATE_MOVE };

    CWarp(ANIMDATA *anim, ANIMDATA *sparkAnim, int num, int layer, Vec pos);
    virtual ~CWarp();
    void init();
    void initParticle(CWarpParticle &p, int no);
    virtual void on_update();
    virtual void draw(Mtx *mtx);
    void start();
    void stop();

private:
    const CWarpParticle &getParticle(int no) const { return m_particle.at(no); }

    float m_width;                         /* 0x28 */
    float m_height;                        /* 0x2C */
    float m_scale;                         /* 0x30 */
    float m_scaleOfs;                      /* 0x34 */
    float m_wave;                          /* 0x38 degrees */
    float m_rotY;                          /* 0x3C degrees */
    float m_alpha;                         /* 0x40 0 to 255 */
    bool m_startF;                         /* 0x44 */
    bool m_stopF;                          /* 0x45 */
    int m_state;                           /* 0x48 */
    ANIMDATA *m_sparkAnim;                 /* 0x4C */
    std::vector<CWarpParticle> m_particle; /* 0x50 */
};

} // namespace m672

#endif
