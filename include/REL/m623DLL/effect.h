/* effect.h -- m623::CEffect (effect.cpp): the particle textures and the small effects that use them. The names are
 * guesses. */
#ifndef M623DLL_EFFECT_H
#define M623DLL_EFFECT_H

#include "REL/m623DLL/gameobject.h"
#include "REL/m623DLL/singleton.h"
#include "REL/m623DLL/tlink.h"

namespace m623 {

/* Size 0x1C */
class CEffect : public CGameObject, public CSingleton<CEffect> {
public:
    enum { ANIM_SPARK, ANIM_GET, ANIM_RUN, ANIM_MAX };

    CEffect();
    virtual ~CEffect();
    static ANIMDATA *GetAnim(int no);
    virtual void on_new_mode(int mode);
    virtual void on_update();

private:
    ANIMDATA *m_anim[ANIM_MAX]; /* 0x10 */
};

/* a blue spark, not used. Size 0x10 */
class CSparkEffect : public TLinkItem<CSparkEffect> {
public:
    CSparkEffect(const Vec *pos, int no); /* no: the view it is drawn in */
    ~CSparkEffect();
    static void DeleteAll();
    static void UpdateAll();
    static void Update(CSparkEffect *effect);
    static void Hook(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx);

    static TLinkList<CSparkEffect> list;

    HU3D_MODELID m_model; /* 0x8 */
    int m_unkC;           /* 0xC */
};

/* coloured stars around a coin that is taken. Size 0x10 */
class CGetEffect : public TLinkItem<CGetEffect> {
public:
    CGetEffect(const Vec *pos, int no); /* no: the view it is drawn in */
    ~CGetEffect();
    static void DeleteAll();
    static void UpdateAll();
    static void Update(CGetEffect *effect);
    static void Hook(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx);

    static TLinkList<CGetEffect> list;

    HU3D_MODELID m_model; /* 0x8 */
    int m_unkC;           /* 0xC */
};

/* what flies up behind a player. Size 0x10 */
class CRunEffect : public TLinkItem<CRunEffect> {
public:
    CRunEffect(const Vec *pos, int no); /* no: the view it is drawn in */
    ~CRunEffect();
    static void DeleteAll();
    static void UpdateAll();
    static void Update(CRunEffect *effect);
    static void Hook(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx);

    static TLinkList<CRunEffect> list;

    HU3D_MODELID m_model; /* 0x8 */
    int m_unkC;           /* 0xC */
};

} // namespace m623

#endif
