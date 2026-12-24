/* effect.h -- effect.cpp: the parts of the light (the ball in the middle and the beams it moves). A beam is made of bolts, rays,
 * arcs and a glow on the floor; each part blinks at the start, stays, and fades at the finish. An event of channel 0 moves
 * them all: a part that lies along z follows its x, one that lies along x its z. The names are guesses. */
#ifndef M628DLL_EFFECT_H
#define M628DLL_EFFECT_H

#include "REL/m628DLL/effect_obj.h"
#include "REL/m628DLL/event_hm.h"
#include "REL/m628DLL/hit_obj.h"
#include "REL/m628DLL/singleton.h"
#include <memory>
#include <vector>

namespace m628 {

/* what has been drawn so far, as a texture for the ball. Size 0x96040 */
class CSceneCopy : public CSingleton<CSceneCopy>, public CHookEffect {
public:
    enum { WIDTH = 640, HEIGHT = 480 };

    CSceneCopy();
    virtual ~CSceneCopy();
    virtual void on_update();
    virtual void draw(Mtx *mtx);
    const GXTexObj &getTexObj() const { return m_texObj; }

private:
    GXTexObj m_texObj;                                         /* 0x14 */
    u8 m_tex[WIDTH * HEIGHT * 2] __attribute__((aligned(32))); /* 0x40 */
};

/* a jagged line that turns round the beam, and what the beam hits. Size 0xBC */
class CBolt : public CHookEffect {
public:
    typedef void (CBolt::*ProcFunc)();

    CBolt();
    virtual ~CBolt();
    void init();
    virtual void on_update();
    void onMove(const CEvent *event);
    void setPos(const Vec &pos);
    void setRotSpeed(float speed);
    void setRot(const Vec &rot);
    void setColor(const GXColor &color);
    virtual void draw(Mtx *mtx);
    void procIdle();
    void procShow();
    void procBlink();
    void procEnd();
    virtual void onGame(int type);

private:
    enum { POINT_NUM = 16 };

    const Vec &getPoint(int no) const { return m_point.at(no); }
    void setProc(ProcFunc proc) { m_proc = proc; }

    std::vector<Vec> m_point; /* 0x14 */
    CHitCylinder m_hit;       /* 0x20 */
    Mtx m_mtx;                /* 0x4C of m_hit */
    Vec m_rot;                /* 0x7C degrees */
    float m_rotSpeed;         /* 0x88 about the beam */
    unsigned int m_frame;     /* 0x8C */
    GXColor m_color;          /* 0x90 */
    float m_time;             /* 0x94 seconds since the scene faded in */
    int m_98;                 /* 0x98 never used */
    float m_alpha;            /* 0x9C */
    int m_se;                 /* 0xA0 */
    bool m_seF;               /* 0xA4 */
    CEventHM m_event;         /* 0xA8 */
    ProcFunc m_proc;          /* 0xB0 */
};

/* lights that come out of the beam and shrink. Size 0x64 */
class CRays : public CHookEffect {
public:
    typedef void (CRays::*ProcFunc)();

    /* Size 0x28 */
    struct Ray {
        Vec pos;     /* 0x00 */
        float alpha; /* 0x0C */
        float rot;   /* 0x10 degrees */
        float ofs;   /* 0x14 from the beam */
        int step;    /* 0x18 */
        int wait;    /* 0x1C frames */
        int frame;   /* 0x20 */
        bool dispF;  /* 0x24 */
    };

    CRays(ANIMDATA *anim);
    void init();
    void initRay(Ray *ray);
    virtual void on_update();
    void onMove(const CEvent *event);
    void setPos(const Vec &pos);
    void setRot(const Vec &rot);
    void setColor(const GXColor &color);
    virtual void draw(Mtx *mtx);
    void procIdle();
    void procShow();
    void procBlink();
    void procEnd();
    virtual void onGame(int type);

private:
    enum { RAY_NUM = 4 };

    const Ray &getRay(int no) const { return m_ray.at(no); }
    void setProc(ProcFunc proc) { m_proc = proc; }

    std::vector<Ray> m_ray; /* 0x14 */
    ANIMDATA *m_anim;       /* 0x20 */
    Vec m_pos;              /* 0x24 */
    Vec m_rot;              /* 0x30 degrees */
    GXColor m_color;        /* 0x3C */
    int m_frame;            /* 0x40 */
    float m_time;           /* 0x44 seconds since the scene faded in */
    int m_48;               /* 0x48 never used */
    float m_alpha;          /* 0x4C */
    CEventHM m_event;       /* 0x50 */
    ProcFunc m_proc;        /* 0x58 */
};

/* half circles of light round the ball. Size 0x54 */
class CArcs : public CHookEffect {
public:
    typedef void (CArcs::*ProcFunc)();

    enum { POINT_NUM = 16 };

    /* Size 0x10 */
    struct Point {
        Vec pos;     /* 0x00 */
        float alpha; /* 0x0C */
    };
    /* Size 0x11C */
    struct Arc {
        Point point[POINT_NUM]; /* 0x000 */
        Vec rot;                /* 0x100 degrees */
        int step;               /* 0x10C */
        int wait;               /* 0x110 frames */
        int frame;              /* 0x114 */
        bool endF;              /* 0x118 */
        bool dispF;             /* 0x119 */
    };

    CArcs();
    void init();
    void initArc(Arc *arc);
    void resetArc(Arc *arc);
    void fadeArc(Arc *arc);
    virtual void on_update();
    void onMove(const CEvent *event);
    void setColor(const GXColor &color);
    virtual void draw(Mtx *mtx);
    void procIdle();
    void procShow();
    void procBlink();
    void procEnd();
    virtual void onGame(int type);

private:
    enum { ARC_NUM = 64 };

    const Arc &getArc(int no) const { return m_arc.at(no); }
    void setProc(ProcFunc proc) { m_proc = proc; }

    std::vector<Arc> m_arc; /* 0x14 */
    Vec m_pos;              /* 0x20 */
    GXColor m_color;        /* 0x2C */
    int m_frame;            /* 0x30 */
    float m_time;           /* 0x34 seconds since the scene faded in */
    int m_38;               /* 0x38 never used */
    float m_alpha;          /* 0x3C */
    CEventHM m_event;       /* 0x40 */
    ProcFunc m_proc;        /* 0x48 */
};

/* sparks that fly from the ball. Size 0x4C */
class CSpark : public CEffectObj {
public:
    typedef void (CSpark::*ProcFunc)();

    void initData(HU3D_PARTICLE_DATA *data);
    CSpark(ANIMDATA *anim, int num);
    virtual ~CSpark();
    virtual void on_update();
    void onMove(const CEvent *event);
    static void Hook(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx);
    void hook(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx);
    void procIdle();
    void procBlink();
    void procShow();
    void procEnd();
    virtual void onGame(int type);

private:
    void setProc(ProcFunc proc) { m_proc = proc; }

    HU3D_MODELID m_model;      /* 0x10 */
    int m_14;                  /* 0x14 not read or written */
    HU3D_PARTICLE *m_particle; /* 0x18 */
    Vec m_pos;                 /* 0x1C */
    bool m_endF;               /* 0x28 no new ones */
    float m_time;              /* 0x2C seconds since the scene faded in */
    int m_30;                  /* 0x30 never used */
    int m_frame;               /* 0x34 */
    ProcFunc m_proc;           /* 0x38 */
    CEventHM m_event;          /* 0x44 */
};

/* the glow of a beam on the floor. Size 0x58 */
class CGlow : public CHookEffect {
public:
    typedef void (CGlow::*ProcFunc)();

    CGlow(ANIMDATA *anim);
    void init();
    virtual void on_update();
    void onMove(const CEvent *event);
    void setPos(const Vec &pos) { CopyVec(m_pos, pos); }
    void setRot(const Vec &rot) { CopyVec(m_rot, rot); }
    void setColor(const GXColor &color) { m_color = color; }
    virtual void draw(Mtx *mtx);
    void procIdle();
    void procShow();
    void procBlink();
    void procEnd();
    virtual void onGame(int type);

private:
    void setProc(ProcFunc proc) { m_proc = proc; }

    ANIMDATA *m_anim; /* 0x14 */
    Vec m_pos;        /* 0x18 */
    Vec m_rot;        /* 0x24 degrees */
    GXColor m_color;  /* 0x30 */
    int m_frame;      /* 0x34 */
    float m_time;     /* 0x38 seconds since the scene faded in */
    int m_3C;         /* 0x3C never used */
    float m_alpha;    /* 0x40 */
    CEventHM m_event; /* 0x44 */
    ProcFunc m_proc;  /* 0x4C */
};

/* the lights at one end of a beam. Size 0x34 */
class CSource : public CEffectObj {
public:
    int initData(HU3D_PARTICLE_DATA *data);
    CSource(ANIMDATA *anim, bool xF);
    virtual ~CSource();
    void setPos(const Vec &pos);
    void setColor(const GXColor &color);
    virtual void on_update();
    void onMove(const CEvent *event);
    static void Hook(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx);
    void hook(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx);

private:
    enum { NUM = 32 };

    HU3D_MODELID m_model;      /* 0x10 */
    int m_14;                  /* 0x14 not read or written */
    HU3D_PARTICLE *m_particle; /* 0x18 */
    Vec m_pos;                 /* 0x1C */
    bool m_xF;                 /* 0x28 it moves in x, not z */
    CEventHM m_event;          /* 0x2C */
};

/* the ball where the beams cross; what is behind it shows through, bent. Size 0x94 */
class CBall : public CEffectObj {
public:
    typedef void (CBall::*ProcFunc)();

    static void MatHook(HU3D_DRAW_OBJ *drawObj, HSF_MATERIAL *material);
    static void HaloHook(HU3D_MODEL *modelP, Mtx *mtx);
    static void CoreHook(HU3D_MODEL *modelP, Mtx *mtx);
    CBall(CModel *model, ANIMDATA *indAnim, ANIMDATA *coreAnim, ANIMDATA *haloAnim); /* never used */
    CBall(const CModel &model, ANIMDATA *indAnim, ANIMDATA *coreAnim, ANIMDATA *haloAnim);
    void init();
    void setPos(const Vec &pos);
    void setScale(float scale);
    virtual void on_update();
    void onMove(const CEvent *event);
    void setMaterial(HU3D_DRAW_OBJ *drawObj, HSF_MATERIAL *material);
    void drawHalo(Mtx *mtx);
    void drawCore(Mtx *mtx);
    void procIdle();
    void procStart();
    void procShow();
    void procEnd();
    virtual void onGame(int type);

private:
    enum { HALO_NUM = 2 };

    void setProc(ProcFunc proc) { m_proc = proc; }

    std::auto_ptr<CModel> m_model; /* 0x10 */
    std::auto_ptr<CModel> m_core;  /* 0x14 */
    std::auto_ptr<CModel> m_halo;  /* 0x18 */
    std::auto_ptr<CModel> m_flash; /* 0x1C only at the start */
    ANIMDATA *m_indAnim;           /* 0x20 how the scene behind is bent */
    ANIMDATA *m_coreAnim;          /* 0x24 */
    ANIMDATA *m_haloAnim;          /* 0x28 */
    CHitSphere m_hit;              /* 0x2C */
    Vec m_scroll;                  /* 0x54 of m_indAnim */
    float m_scale;                 /* 0x60 */
    float m_time;                  /* 0x64 seconds */
    float m_wave;                  /* 0x68 -1 to 1 */
    float m_haloWave[HALO_NUM];    /* 0x6C */
    float m_haloRot;               /* 0x74 degrees */
    float m_startTime;             /* 0x78 seconds since the scene faded in */
    int m_step;                    /* 0x7C of procStart() */
    CEventHM m_event;              /* 0x80 */
    ProcFunc m_proc;               /* 0x88 */
};

} // namespace m628

#endif
