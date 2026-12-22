/* shadow.cpp -- the file name is ours: retail has no Id string here. */
#include "REL/m672DLL/shadow.h"
#include "REL/m672DLL/util.h"

extern "C" {
/* its prototype is commented out in game/sprite.h */
void HuSprTexLoad(ANIMDATA *anim, s16 bmpNo, s16 texMapId, GXTexWrapMode wrapS, GXTexWrapMode wrapT, GXTexFilter filter);
}

namespace m672 {

CShadow::CShadow(ANIMDATA *anim, const Vec *pos)
    : CGameObj(16), CModel((HU3D_MODEL_HOOK)Hook), m_anim(anim), m_pos(*pos), m_scale(1.0f), m_alpha(1.0f)
{
    setHookData(this);
    setLayer(2);
}

CShadow::~CShadow()
{
}

void CShadow::setDisp(bool dispF)
{
    if (dispF == true) {
        Hu3DModelAttrReset(ModelId(this), 1);
    } else {
        Hu3DModelAttrSet(ModelId(this), 1);
    }
}

void CShadow::on_update()
{
}

void CShadow::Hook(HU3D_MODEL *modelP, Mtx *mtx)
{
    ((CShadow *)modelP->hookData)->draw(mtx);
}

void CShadow::draw(Mtx *mtx)
{
    static const GXColor shadowColor = { 0, 0, 64, 128 };
    Mtx m;

    PSMTXTrans(m, m_pos.x, m_pos.y, m_pos.z);
    mtxScaleCat(m, m_scale, m_scale, m_scale);
    PSMTXConcat(*mtx, m, m);
    GXLoadPosMtxImm(m, GX_PNMTX0);
    HuSprTexLoad(m_anim, 0, 0, GX_CLAMP, GX_CLAMP, GX_LINEAR);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    GXSetZCompLoc(GX_TRUE);
    GXSetAlphaUpdate(GX_TRUE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_OR, GX_ALWAYS, 0);
    GXColor color = shadowColor;
    color.a = color.a * m_alpha;
    GXSetTevColor(GX_TEVREG0, color);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_C0);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_A0, GX_CA_TEXA, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetNumTexGens(1);
    GXSetTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_REG, GX_LIGHT0, GX_DF_CLAMP, GX_AF_SPOT);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(-0.5f, 0.0f, -0.5f);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(0.5f, 0.0f, -0.5f);
    GXTexCoord2f32(0.0f, 1.0f);
    GXPosition3f32(0.5f, 0.0f, 0.5f);
    GXTexCoord2f32(1.0f, 1.0f);
    GXPosition3f32(-0.5f, 0.0f, 0.5f);
    GXTexCoord2f32(1.0f, 0.0f);
    GXEnd();
}

} // namespace m672
