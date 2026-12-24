/* sea.cpp -- the sea. The file name is ours: retail has no Id string here.
 * This file includes math.h itself: sqrtf's two static constants open its .rodata (see game.h). They stay apart from
 * sound3d.cpp's in retail, so sqrtf has C++ linkage here. */
#define M610DLL_MATH_H
#include <math.h>
#include "REL/m610DLL/sea.h"
#include "REL/m610DLL/event.h"
#include "REL/m610DLL/random.h"

extern "C" {
void HuSprTexLoad(ANIMDATA *anim, s16 bmpNo, s16 texMapId, GXTexWrapMode wrapS, GXTexWrapMode wrapT, GXTexFilter filter);
}

namespace m610 {

/* how far the waves bend the picture: by day, by night */
static float s_indMtxDay[2][3] = { { 0.04f, 0.0f, 0.0f }, { 0.0f, 0.04f, 0.0f } };
static float s_indMtxNight[2][3] = { { 0.05f, 0.0f, 0.0f }, { 0.0f, 0.05f, 0.0f } };

CSea::CSea(ANIMDATA *anim, ANIMDATA *anim2) : CGameObj(16), CModel(Hook), m_anim(anim), m_anim2(anim2)
{
    m_night = GWMgTimeGet();
    m_time = 0.0f;
    setHookData(this);
    setLayer(1);
    GXInitTexObj(&m_tex, m_buf, WIDTH, HEIGHT, GX_TF_RGB565, GX_CLAMP, GX_CLAMP, GX_FALSE);
    GXInitTexObjLOD(&m_tex, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
    m_u = 0.0f;
    m_v = 0.0f;
    m_unk96054 = 0.0f;
}

void CSea::on_update()
{
    if (m_night == 0) {
        m_u += 0.001;
        m_v += 0.001;
    } else {
        m_u += 0.001;
        m_v += 0.001;
        if (m_frame % 16u == 0) {
            Vec pos; /* y is never set (retail) */
            float y = 100.0f + CRandom::frandom(200.0f);
            pos.x = CRandom::frandom(-3467.0f, -1063.0f);
            pos.z = CRandom::frandom(-5205.0f, -3745.0f);
            if (CRandom::irandom() & 1) {
                pos.x = -pos.x;
            }
            SendEvent(1, 1, &pos, 0.0f);
        }
        m_frame++;
    }
    if (m_u > 1.0f) {
        m_u = 0.0f;
    }
    if (m_v > 1.0f) {
        m_v = 0.0f;
    }
    m_time += 1.0 / 60.0;
}

/* the picture so far to the texture, and where a point of the surface is on it */
void CSea::copyFrame(Mtx *mtx)
{
    HU3D_CAMERA *camera = &Hu3DCamera[0];
    Mtx texMtx;
    Mtx proj;

    GXSetNumTexGens(1);
    C_MTXLightPerspective(proj, camera->fov, camera->aspect, 0.5f, -0.5f, 0.5f, 0.5f);
    PSMTXConcat(proj, *mtx, texMtx);
    GXLoadTexMtxImm(texMtx, GX_TEXMTX0, GX_MTX3x4);
    GXSetTexCoordGen(GX_TEXCOORD0, GX_TG_MTX3x4, GX_TG_POS, GX_TEXMTX0);
    GXSetTexCopySrc(0, 0, WIDTH, HEIGHT);
    GXSetTexCopyDst(WIDTH, HEIGHT, GX_TF_RGB565, GX_FALSE);
    GXCopyTex(m_buf, GX_FALSE);
    GXLoadTexObj(&m_tex, GX_TEXMAP0);
    HuSprTexLoad(m_anim, 0, GX_TEXMAP1, GX_REPEAT, GX_REPEAT, GX_LINEAR);
}

void CSea::Hook(HU3D_MODEL *modelP, Mtx *mtx)
{
    ((CSea *)modelP->hookData)->draw(mtx);
}

void CSea::draw(Mtx *mtx)
{
    static const Vec s_area[2] = { { -3500.0f, -170.0f, -6000.0f }, { 3500.0f, -170.0f, -2000.0f } };
    static const GXColor s_color[2] = { { 0xF0, 0xF0, 0xFA, 0x80 }, { 0xFF, 0xFF, 0xFA, 0x80 } };
    Mtx trans;
    Mtx scale;
    Mtx texMtx;

    GXLoadPosMtxImm(*mtx, GX_PNMTX0);
    copyFrame(mtx);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    GXSetZCompLoc(GX_TRUE);
    GXSetAlphaUpdate(GX_TRUE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_OR, GX_ALWAYS, 0);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_CLAMP, GX_AF_NONE);
    GXSetNumTevStages(1);
    GXSetTevColor(GX_TEVREG0, s_color[m_night]);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_TEXC, GX_CC_C0, GX_CC_ZERO);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetNumTexGens(2);
    PSMTXTrans(trans, m_u, 0.0f, m_v);
    PSMTXScale(scale, 1.0f, 1.0f, 1.0f);
    PSMTXConcat(scale, trans, texMtx);
    GXLoadTexMtxImm(texMtx, GX_TEXMTX1, GX_MTX2x4);
    GXSetTexCoordGen(GX_TEXCOORD1, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX1);
    GXSetNumIndStages(1);
    GXSetIndTexOrder(GX_INDTEXSTAGE0, GX_TEXCOORD1, GX_TEXMAP1);
    GXSetIndTexCoordScale(GX_INDTEXSTAGE0, GX_ITS_1, GX_ITS_1);
    GXSetTevIndWarp(GX_TEVSTAGE0, GX_INDTEXSTAGE0, GX_TRUE, GX_FALSE, GX_ITM_1);
    if (m_night == 0) {
        GXSetIndTexMtx(GX_ITM_1, s_indMtxDay, 0);
    } else {
        GXSetIndTexMtx(GX_ITM_1, s_indMtxNight, 0);
    }
    GXSetBlendMode(GX_BM_NONE, GX_BL_ONE, GX_BL_ZERO, GX_LO_COPY);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(s_area[0].x, s_area[0].y, s_area[0].z);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(s_area[1].x, s_area[0].y, s_area[0].z);
    GXTexCoord2f32(0.0f, 1.0f);
    GXPosition3f32(s_area[1].x, s_area[1].y, s_area[1].z);
    GXTexCoord2f32(1.0f, 1.0f);
    GXPosition3f32(s_area[0].x, s_area[1].y, s_area[1].z);
    GXTexCoord2f32(1.0f, 0.0f);
    GXSetNumIndStages(0);
    GXSetTevDirect(GX_TEVSTAGE0);
    GXSetTevDirect(GX_TEVSTAGE1);
    GXSetTevDirect(GX_TEVSTAGE2);
    GXSetTexCoordScaleManually(GX_TEXCOORD0, GX_FALSE, 0, 0);
    GXSetTexCoordScaleManually(GX_TEXCOORD1, GX_FALSE, 0, 0);
    GXSetTexCoordScaleManually(GX_TEXCOORD2, GX_FALSE, 0, 0);
}

} // namespace m610
