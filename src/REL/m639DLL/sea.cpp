/* sea.cpp -- m639::CSea: the waves of the sea. */
#include "REL/m639DLL/sea.h"
#include "REL/m639DLL/param.h"

extern "C" {
void HuSprTexLoad(ANIMDATA *anim, s16 bmpNo, s16 texMapId, GXTexWrapMode wrapS, GXTexWrapMode wrapT, GXTexFilter filter);
}

namespace m639 {

CSea::CSea(const CModel &model)
    : CGameObj(5), m_anim(HuSprAnimRead(HuDataSelHeapReadNum(0x620022, 0x10000000, HEAP_MODEL))), m_time(0.0f)
{
    Hu3DModelMatHookSet(model.id(), MatHook);
}

CSea::~CSea() {}

void CSea::on_update()
{
    m_time += SpeedToFrame(0.5);
}

void CSea::MatHook(HU3D_DRAW_OBJ *drawObj, HSF_MATERIAL *material)
{
    CSea *sea = CSea::getInstance();
    float time = sea->m_time;
    Mtx m;
    PSMTXScale(m, 12.0f, 12.0f, 1.0f);
    PSMTXTransApply(m, m, time / 10.0f, -time, 0.0f);
    GXLoadTexMtxImm(m, GX_TEXMTX0, GX_MTX2x4);
    GXSetNumTexGens(2);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXSetTexCoordGen2(GX_TEXCOORD1, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX0, GX_FALSE, GX_PTIDENTITY);
    HuSprTexLoad(sea->m_anim, 0, GX_TEXMAP1, GX_REPEAT, GX_REPEAT, GX_LINEAR);
    GXSetNumIndStages(1);
    static const float indMtx[2][3] = { { 0.01f, 0.0f, 0.0f }, { 0.0f, 0.01f, 0.0f } };
    GXSetIndTexMtx(GX_ITM_0, (float(*)[3])indMtx, 0);
    GXSetIndTexOrder(GX_INDTEXSTAGE0, GX_TEXCOORD1, GX_TEXMAP1);
    GXSetIndTexCoordScale(GX_INDTEXSTAGE0, GX_ITS_1, GX_ITS_1);
    static const GXColor s_color = { 0x20, 0x20, 0x10, 0xBC };
    GXColor color = s_color;
    GXSetTevColor(GX_TEVREG0, color);
    GXSetNumTevStages(1);
    GXSetTevIndWarp(GX_TEVSTAGE0, GX_INDTEXSTAGE0, GX_TRUE, GX_FALSE, GX_ITM_0);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_TEXC, GX_CC_A0, GX_CC_C0, GX_CC_TEXC);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_COMP_BGR24_GT, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_TEXA);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
}

} // namespace m639
