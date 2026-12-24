/* water.h -- water.cpp's classes: m611::CWater, the textures of the water effects, and the effects that use them. */
#ifndef M611DLL_WATER_H
#define M611DLL_WATER_H

#include "REL/m611DLL/gameobject.h"
#include "REL/m611DLL/model.h"
#include "REL/m611DLL/singleton.h"
#include "REL/m611DLL/tlink.h"

namespace m611 {

/* Size 0x20 */
class CWater : public CGameObject, public CSingleton<CWater> {
public:
    enum { NUMBEROF_ANIM = 4 };

    CWater();
    virtual ~CWater();
    static ANIMDATA *GetAnim(int no);
    virtual void on_new_mode(int mode);
    virtual void on_update();

    ANIMDATA *m_anim[NUMBEROF_ANIM]; /* 0x10 */
};

/* 32 drops that spread in a circle and rise. Size 0x10 */
class CWaterSpray : public TLinkItem<CWaterSpray> {
public:
    CWaterSpray(Vec *pos);
    ~CWaterSpray();
    static void DeleteAll();
    static void UpdateAll();
    static void Update(CWaterSpray *item);
    static void Hook(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx);

    static TLinkList<CWaterSpray> list;

    HU3D_MODELID m_model; /* 0x08 */
    int m_unk0C;          /* 0x0C */
};

/* One spark; not used. Size 0x10 */
class CWaterSpark : public TLinkItem<CWaterSpark> {
public:
    CWaterSpark(Vec *pos);
    ~CWaterSpark();
    static void DeleteAll();
    static void UpdateAll();
    static void Update(CWaterSpark *item);
    static void Hook(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx);

    static TLinkList<CWaterSpark> list;

    HU3D_MODELID m_model; /* 0x08 */
    int m_unk0C;          /* 0x0C */
};

/* One drop that flies in a random direction. Size 0x10 */
class CWaterDrop : public TLinkItem<CWaterDrop> {
public:
    CWaterDrop(Vec *pos);
    ~CWaterDrop();
    static void DeleteAll();
    static void UpdateAll();
    static void Update(CWaterDrop *item);
    static void Hook(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx);

    static TLinkList<CWaterDrop> list;

    HU3D_MODELID m_model; /* 0x08 */
    int m_unk0C;          /* 0x0C */
};

/* A growing patch above something under the water; it rises to the surface. Size 0x28 */
class CRipple : public TLinkItem<CRipple> {
public:
    CRipple(Vec *pos, float maxRadius);
    ~CRipple();
    static void Hook(HU3D_MODEL *modelP, Mtx *mtx);
    static void DeleteAll();
    static void UpdateAll();
    static void Update(CRipple *item);
    void update();
    void draw(Mtx *mtx);

    static TLinkList<CRipple> list;

    CModel m_model; /* 0x08 the hook model */
    Vec m_pos;         /* 0x0C */
    float m_radius;    /* 0x18 */
    float m_maxRadius; /* 0x1C */
    float m_alpha;     /* 0x20 */
    int m_time;        /* 0x24 */
};

/* Two rings that grow for ever, half a turn apart. Size 0x28 */
class CRing : public TLinkItem<CRing> {
public:
    CRing(Vec *pos, float maxRadius);
    ~CRing();
    static void Hook(HU3D_MODEL *modelP, Mtx *mtx);
    static void DeleteAll();
    static void UpdateAll();
    static void Update(CRing *item);
    void update();
    void draw(Mtx *mtx, float radius, float alpha);

    static TLinkList<CRing> list;

    CModel m_model; /* 0x08 the hook model */
    Vec m_pos;         /* 0x0C */
    float m_radius0;   /* 0x18 */
    float m_radius1;   /* 0x1C */
    float m_maxRadius; /* 0x20 */
    int m_time;        /* 0x24 */
};

/* A half ring behind a boat. Size 0x2C */
class CWake : public TLinkItem<CWake> {
public:
    CWake(Vec *pos, float rotY);
    ~CWake();
    static void Hook(HU3D_MODEL *modelP, Mtx *mtx);
    static void DeleteAll();
    static void UpdateAll();
    static void Update(CWake *item);
    void update();
    void draw(Mtx *mtx);

    static TLinkList<CWake> list;

    CModel m_model; /* 0x08 the hook model */
    Vec m_pos;         /* 0x0C */
    float m_radius;    /* 0x18 */
    float m_rotY;      /* 0x1C */
    float m_maxRadius; /* 0x20 */
    int m_time;        /* 0x24 */
    int m_alpha;       /* 0x28 */
};

/* One growing ring. Size 0x28 */
class CSink : public TLinkItem<CSink> {
public:
    CSink(Vec *pos);
    ~CSink();
    static void Hook(HU3D_MODEL *modelP, Mtx *mtx);
    static void DeleteAll();
    static void UpdateAll();
    static void Update(CSink *item);
    void update();
    void draw(Mtx *mtx);

    static TLinkList<CSink> list;

    CModel m_model; /* 0x08 the hook model */
    Vec m_pos;         /* 0x0C */
    float m_radius;    /* 0x18 */
    float m_maxRadius; /* 0x1C */
    int m_time;        /* 0x20 */
    int m_alpha;       /* 0x24 */
};

/* The rain of the night. Size 0x232F8 */
class CRain : public TLinkItem<CRain> {
public:
    enum { NUMBEROF_DROP = 6000, CIRCLE_DIV = 8 };
    struct Drop {
        Vec pos;
        Vec vel;
    };

    CRain();
    ~CRain();
    static void Hook(HU3D_MODEL *modelP, Mtx *mtx);
    static void DeleteAll();
    static void UpdateAll();
    static void Update(CRain *item);
    void update();
    void draw(Mtx *mtx);

    static TLinkList<CRain> list;

    CModel m_model; /* 0x08 the hook model */
    Drop m_drop[NUMBEROF_DROP]; /* 0x0C */
    Vec m_circle[CIRCLE_DIV + 1]; /* 0x2328C */
};

/* The rope of a crane. Size 0x24 */
class CRope : public TLinkItem<CRope> {
public:
    CRope();
    ~CRope();
    static void Hook(HU3D_MODEL *modelP, Mtx *mtx);
    static void DeleteAll();
    static void UpdateAll();
    static void Update(CRope *item);
    void setPos(Vec *top, Vec *end)
    {
        m_top.x = top->x;
        m_top.y = top->y;
        m_top.z = top->z;
        m_end.x = end->x;
        m_end.y = end->y;
        m_end.z = end->z;
    }
    void update();
    void draw(Mtx *mtx);

    static TLinkList<CRope> list;

    CModel m_model; /* 0x08 the hook model */
    Vec m_top; /* 0x0C */
    Vec m_end; /* 0x18 */
};

/* A blinking mark that faces the camera; it fades when show() is no longer called. Size 0x24 */
class CNotice : public TLinkItem<CNotice> {
public:
    CNotice();
    ~CNotice();
    static void Hook(HU3D_MODEL *modelP, Mtx *mtx);
    static void DeleteAll();
    static void UpdateAll();
    static void Update(CNotice *item);
    void show();
    void setPos(Vec *pos)
    {
        m_pos.x = pos->x;
        m_pos.y = pos->y;
        m_pos.z = pos->z;
    }
    void update();
    void draw(Mtx *mtx);

    static TLinkList<CNotice> list;

    CModel m_model; /* 0x08 the hook model */
    int m_time;  /* 0x0C frames left */
    int m_phase; /* 0x10 */
    int m_alpha; /* 0x14 */
    Vec m_pos;   /* 0x18 */
};

} // namespace m611

#endif
