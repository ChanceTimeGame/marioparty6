/* effect.h -- m611::CEffect (effect.cpp): the splash texture, and m611::CSplash, the 32 drops of a splash. Size 0x10 */
#ifndef M611DLL_EFFECT_H
#define M611DLL_EFFECT_H

#include "REL/m611DLL/gameobject.h"
#include "REL/m611DLL/singleton.h"
#include "REL/m611DLL/tlink.h"

namespace m611 {

class CEffect : public CGameObject, public CSingleton<CEffect> {
public:
    CEffect();
    virtual ~CEffect();
    virtual void on_new_mode(int mode);
    virtual void on_update();

    static ANIMDATA *anim;
};

/* Size 0x10 */
class CSplash : public TLinkItem<CSplash> {
public:
    enum { MAX_TIME = 64 };

    CSplash(Vec *pos, int type); /* 0: small, else big */
    ~CSplash();
    static void DeleteAll();
    static void UpdateAll();
    static void Update(CSplash *splash);
    static void HookSmall(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx);
    static void HookBig(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx);

    static TLinkList<CSplash> list;

    HU3D_MODELID m_model; /* 0x08 */
    int m_time;           /* 0x0C */
};

} // namespace m611

#endif
