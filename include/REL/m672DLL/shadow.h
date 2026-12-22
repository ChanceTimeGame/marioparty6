/* shadow.h -- m672::CShadow (shadow.cpp): a texture that darkens the floor under an object. Size 0x2C. */
#ifndef M672DLL_SHADOW_H
#define M672DLL_SHADOW_H

#include "REL/m672DLL/game_object.h"
#include "REL/m672DLL/model.h"

namespace m672 {

class CShadow : public CGameObj, public CModel {
public:
    CShadow(ANIMDATA *anim, const Vec *pos);
    virtual ~CShadow();
    void setDisp(bool dispF);
    virtual void on_update();
    void setScale(float scale) { m_scale = scale; }
    void setAlpha(float alpha) { m_alpha = alpha; }

private:
    static void Hook(HU3D_MODEL *modelP, Mtx *mtx);
    void draw(Mtx *mtx);

    ANIMDATA *m_anim; /* 0x14 */
    Vec m_pos;        /* 0x18 */
    float m_scale;    /* 0x24 */
    float m_alpha;    /* 0x28 */
};

} // namespace m672

#endif
