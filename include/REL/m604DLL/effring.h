/* effring.h -- m604::CEffRing (effring.cpp): the sun's lens flare on the four split screens. Size 0x24 */
#ifndef M604DLL_EFFRING_H
#define M604DLL_EFFRING_H

#include "REL/m604DLL/gameobject.h"

namespace m604 {

class CEffRing : public CGameObject {
public:
    enum { NUM_ANIM = 4, NUM_FLARE = 8 };

    static void Hook(HU3D_MODEL *modelP, Mtx *mtx);
    CEffRing();
    virtual ~CEffRing();
    virtual void on_new_mode(int mode);
    void loadTex();
    void draw(Mtx *mtx);
    void drawFlare(float alpha, Vec pos, float size, u32 color, int tex);
    Vec project(Vec pos, Mtx *mtx);
    virtual void on_update() {}

    HU3D_MODELID m_model;       /* 0x10 */
    ANIMDATA *m_anim[NUM_ANIM]; /* 0x14 */
};

} // namespace m604

#endif
