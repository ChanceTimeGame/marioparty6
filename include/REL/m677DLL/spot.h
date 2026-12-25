/* spot.h -- m677::CSpot (spot.cpp): the hole that opens in the floor. Size 0x40. */
#ifndef M677DLL_SPOT_H
#define M677DLL_SPOT_H

#include "REL/m677DLL/game.h"
#include "REL/m677DLL/game_object.h"
#include "REL/m677DLL/lerp.h"
#include "REL/m677DLL/model.h"
#include <memory>
#include <vector>

namespace m677 {

class CSpot : public CGameObj {
public:
    CSpot(const Vec *pos, float radius, float sec);
    virtual ~CSpot();
    virtual void on_update();
    void setRadius(float radius, float sec);

private:
    /* a hook model with a texture of its own; size 0x30 */
    class CTexModel : public CModel {
    public:
        CTexModel(HU3D_MODEL_HOOK hook) : CModel(hook) {}
        void create(u16 w, u16 h, GXTexFmt fmt, s8 x);
        void *getBuf() { return &*m_buf.begin(); }
        void load(GXTexMapID id) { GXLoadTexObj(&m_tex, id); }

    private:
        std::vector<s8> m_buf; /* 0x04 */
        GXTexObj m_tex;        /* 0x10 */
    };

    static void DrawHole(HU3D_MODEL *model, Mtx *mtx);
    static void DrawEdge(HU3D_MODEL *model, Mtx *mtx);
    void copyFrame();
    void loadMtx(Mtx view, Mtx mtx);
    void drawHole();
    void drawEdge(Mtx mtx);

    Vec m_pos;                       /* 0x10 */
    CLerp<float> m_radius;           /* 0x1C */
    std::auto_ptr<CTexModel> m_hole; /* 0x30 */
    std::auto_ptr<CTexModel> m_edge; /* 0x34 */
    float m_fov;                     /* 0x38 */
    CModel m_model;                  /* 0x3C */
    CModel m_light;                  /* 0x3E */
};

} // namespace m677

#endif
