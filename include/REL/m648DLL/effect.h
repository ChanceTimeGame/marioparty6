/* effect.h -- m648::CEffect (effect.cpp): the particle textures and the small effects that use them: CSpark (a blue
 * spark, not used), CStar (eight coloured stars) and CRing (a white ring that grows). Size 0x18 */
#ifndef M648DLL_EFFECT_H
#define M648DLL_EFFECT_H

#include "REL/m648DLL/gameobject.h"
#include "REL/m648DLL/model.h"
#include "REL/m648DLL/singleton.h"
#include "REL/m648DLL/tlink.h"

namespace m648 {

class CEffect : public CGameObject, public CSingleton<CEffect> {
public:
    enum { NUMBEROF_ANIM = 2 };

    CEffect();
    virtual ~CEffect();
    static ANIMDATA *GetAnim(int no);
    virtual void on_new_mode(int mode);
    virtual void on_update();

    ANIMDATA *m_anim[NUMBEROF_ANIM]; /* 0x10 */
};

/* Size 0x10 */
class CSpark : public TLinkItem<CSpark> {
public:
    CSpark(Vec *pos);
    ~CSpark();
    static void DeleteAll();
    static void UpdateAll();
    static void Update(CSpark *spark);
    static void Hook(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx);

    static TLinkList<CSpark> list;

    HU3D_MODELID m_model; /* 0x08 */
    int m_unk0C;          /* 0x0C */
};

/* Size 0x10 */
class CStar : public TLinkItem<CStar> {
public:
    CStar(Vec *pos);
    ~CStar();
    static void DeleteAll();
    static void UpdateAll();
    static void Update(CStar *star);
    static void Hook(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx);

    static TLinkList<CStar> list;

    HU3D_MODELID m_model; /* 0x08 */
    int m_unk0C;          /* 0x0C */
};

/* Size 0x1C */
class CRing : public TLinkItem<CRing> {
public:
    enum { MAX_TIME = 15 };

    CRing(Vec *pos);
    ~CRing();
    static void Hook(HU3D_MODEL *modelP, Mtx *mtx);
    static void DeleteAll();
    static void UpdateAll();
    static void Update(CRing *ring);
    void update();
    void draw(Mtx *mtx);

    static TLinkList<CRing> list;

    CModel m_model; /* 0x08 the hook model */
    Vec m_pos;      /* 0x0C */
    int m_time;     /* 0x18 frames left */
};

} // namespace m648

#endif
