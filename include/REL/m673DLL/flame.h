/* flame.h -- flame.cpp: groups of flat particles that turn to the camera. m673::CSmoke rises and fades; CFlame is the
 * boss's breath, a row of CFlameItems that hurt what they touch. The names are guesses. */
#ifndef M673DLL_FLAME_H
#define M673DLL_FLAME_H

#include "REL/m673DLL/game_object2.h"
#include "REL/m673DLL/hit.h"
#include "REL/m673DLL/light.h"
#include <vector>

namespace m673 {

/* Size 0x28 */
class CFlameBase : public CHookObj {
public:
    CFlameBase(ANIMDATA *anim, int num, const Vec &pos);
    virtual ~CFlameBase() {}
    virtual void on_update() = 0;
    virtual void draw(Mtx *mtx) = 0;

protected:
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

/* Size 0x4C */
class CSmoke : public CFlameBase {
public:
    typedef void (CSmoke::*ProcFunc)();

    CSmoke(ANIMDATA *anim, int num, int layer, Vec pos);
    virtual ~CSmoke();
    void initParticle(CSmokeParticle &p);
    virtual void on_update();
    virtual void draw(Mtx *mtx);
    void setDisp(bool dispF);

private:
    const CSmokeParticle &getParticle(int no) const { return m_particle.at(no); }

    bool m_stopF;                           /* 0x28 a particle that has faded out does not come back */
    float m_level;                          /* 0x2C */
    std::vector<CSmokeParticle> m_particle; /* 0x30 */
    bool m_dispF;                           /* 0x3C */
    ProcFunc m_proc;                        /* 0x40 always null */
};

/* Size 0xBC */
class CFlameItem {
public:
    typedef void (CFlameItem::*ProcFunc)();

    CFlameItem(int no, int num);
    ~CFlameItem();
    void init(float rotY);
    void start(float rotY, Vec base);
    void update();
    void setProc(ProcFunc proc) { m_proc = proc; }

    void procWait();
    void procIdle();
    void procIn();
    void procMove();

    ProcFunc m_proc;     /* 0x00 */
    Vec m_base;          /* 0x0C where it started */
    Vec m_pos;           /* 0x18 from m_base */
    Vec m_dir;           /* 0x24 */
    CHitSphere m_hit;    /* 0x30 */
    float m_rotY;        /* 0x58 degrees */
    float m_rot;         /* 0x5C */
    float m_width;       /* 0x60 */
    float m_height;      /* 0x64 */
    float m_scale;       /* 0x68 */
    float m_scaleSpeed;  /* 0x6C */
    float m_speed;       /* 0x70 */
    float m_alpha;       /* 0x74 0 to 255 */
    bool m_dispF;        /* 0x78 */
    unsigned int m_wait; /* 0x7C frames */
    int m_no;            /* 0x80 */
    CLight m_light;      /* 0x84 */
    Vec m_lightPos;      /* 0xB0 */
};

/* Size 0x50 */
class CFlame : public CFlameBase {
public:
    CFlame(ANIMDATA *anim, int num, int layer, const Vec &pos);
    virtual ~CFlame();
    virtual void on_update();
    virtual void draw(Mtx *mtx);
    void start(float rotY);
    void stop();
    void setPos(const Vec &pos) { PSVECAdd(&m_ofs, &pos, &m_pos); }

private:
    CFlameItem *const &getItem(int no) const { return m_item.at(no); }

    Vec m_ofs;                        /* 0x28 from the boss to the mouth */
    float m_rotY;                     /* 0x34 degrees */
    float m_swing;                    /* 0x38 degrees */
    unsigned int m_count;             /* 0x3C frames */
    bool m_onF;                       /* 0x40 */
    std::vector<CFlameItem *> m_item; /* 0x44 */
};

} // namespace m673

#endif
