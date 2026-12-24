#include "REL/m611DLL/stage.h"
#include "REL/m611DLL/scene_shadow.h"

namespace m611 {

CStage::CStage(bool day) : m_model(day ? 0x460000U : 0x460003U), m_subModel(day ? 0x460002U : 0x460004U)
{
    HU3D_MODELID id = m_model.id();
    Hu3DModelLightInfoSet(id, TRUE);
    m_model.setLayer(3);
    m_model.setAttr(HU3D_MOTATTR_LOOP);
    m_subModel.setLayer(0);
    m_subModel.setAttr(HU3D_MOTATTR_LOOP);
    if (day) {
        Vec dir = { 0.0f, -1.0f, 0.01f };
        Vec target = { 0.0f, 0.0f, 0.0f };
        SetShadowDir(1, &dir, &target, 3000.0f, 3000.0f, 5.0f);
        Hu3DShadowTPLvlSet(0.2f);
    }
}

void CStage::on_update() {}

void CStage::on_new_mode(int mode)
{
    m_execFlags &= ~(1 << mode);
    switch (mode) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
            break;
    }
}

void CStage::DrawHook(HU3D_MODEL *modelP, Mtx *mtx)
{
    Hu3DModelObjDrawInit();
    CStage *stage = getInstancePtr();
    stage->draw(mtx);
}

void CStage::draw(Mtx *mtx)
{
    GXLoadPosMtxImm(*mtx, GX_PNMTX0);
    DrawRing();
}

void CStage::DrawRing()
{
    float X[80];
    float Z[80];
    int i;
    int n = 0;
    for (i = 0; i < 33; i++) {
        float d = 360.0f * ((i & 31) / 32.0f) - 180.0f;
        d += 90.0f;
        if (d > 180.0f) {
            d -= 360.0f;
        }
        float a = M_PI * d / 180.0;
        X[n] = 100.0 * (11.5 * cos(a));
        Z[n] = 100.0 * (11.5 * sin(a));
        n++;
        X[n] = 100.0 * (4.5 * cos(a));
        Z[n] = 100.0 * (4.5 * sin(a));
        n++;
    }
    GXSetNumTevStages(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetNumChans(1);
    GXSetNumTexGens(0);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
    GXSetCullMode(GX_CULL_NONE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, n);
    for (i = 0; i < n; i++) {
        GXPosition3f32(X[i], 0.0f, Z[i]);
        GXColor4u8(0x40, 0x40, 0x40, 0xFF);
    }
    GXEnd();
}

CStage::~CStage() {}

} // namespace m611
