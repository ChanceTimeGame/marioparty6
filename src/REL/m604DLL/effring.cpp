/* effring.cpp -- CEffRing: the lens flare, from MP5 m511's. */
#include "REL/m604DLL/effring.h"

extern "C" {
/* its prototype is commented out in game/sprite.h */
void HuSprTexLoad(ANIMDATA *anim, s16 bmpNo, s16 texMapId, GXTexWrapMode wrapS, GXTexWrapMode wrapT, GXTexFilter filter);
}

namespace m604 {

/* the sun; it follows the camera, so x and y are set at every draw */
static Vec s_sunPos = { -100.0f, 4200.0f, 0.0f };

void CEffRing::Hook(HU3D_MODEL *modelP, Mtx *mtx)
{
    CEffRing *self = (CEffRing *)modelP->hookData;
    self->draw(mtx);
}

static const u32 s_animNum[CEffRing::NUM_ANIM] = { 0x3F0031, 0x3F0032, 0x3F0033, 0x3F0034 };

CEffRing::CEffRing()
{
    HU3D_MODELID id = Hu3DHookFuncCreate(Hook);
    Hu3DModelLayerSet((int)id, 6);
    Hu3DModelCameraSet((int)id, 15);
    HU3D_MODEL *modelP = &Hu3DData[(int)id];
    modelP->hookData = this;
    m_model = (int)id;
    for (int i = 0; i < NUM_ANIM; i++) {
        m_anim[i] = HuSprAnimRead(HuDataSelHeapReadNum(s_animNum[i], HU_MEMNUM_OVL, HEAP_MODEL));
        HuSprAnimLock(m_anim[i]);
    }
}

CEffRing::~CEffRing()
{
    Hu3DModelKill(m_model);
    for (int i = 0; i < NUM_ANIM; i++) {
        HuSprAnimKill(m_anim[i]);
    }
}

void CEffRing::on_new_mode(int mode)
{
    m_execFlags &= ~(1 << mode);
}

static const int s_texMap[CEffRing::NUM_ANIM] = { 0, 1, 2, 3 };

void CEffRing::loadTex()
{
    for (int i = 1; i < NUM_ANIM; i++) {
        HuSprTexLoad(m_anim[i], 0, (s16)s_texMap[i], GX_REPEAT, GX_REPEAT, GX_LINEAR);
    }
}

/* pos: the place along the line from the sun through the centre; color: 0xAABBGGRR */
struct Flare {
    float size;
    float pos;
    u32 color;
    int tex;
};

static const Flare s_flare[CEffRing::NUM_FLARE] = {
    { 8.0f, -1.0f, 0xFFFFFFFF, 0 }, { 8.0f, -0.8f, 0x30FFFF80, 2 },  { 7.0f, -0.7f, 0x60C080FF, 1 },
    { 5.0f, 0.1f, 0x50FFFFFF, 1 },  { 10.0f, 0.2f, 0x30FFFFC0, 2 },  { 15.0f, 0.7f, 0x60FFFFFF, 1 },
    { 20.0f, 0.8f, 0x40FFC0FF, 2 }, { 12.0f, 1.0f, 0x30C0FFFF, 1 },
};

void CEffRing::draw(Mtx *mtx)
{
    Mtx id;
    Vec dir;
    Vec eye;
    Vec viewDir;
    Vec p;

    HU3D_CAMERA *camera = &Hu3DCamera[Hu3DCameraNo];
    eye = camera->pos;
    s_sunPos.y = 4200.0f + 0.8f * eye.y;
    s_sunPos.x = eye.x - 100.0f;
    eye.x += 500.0f;
    PSVECSubtract(&eye, &s_sunPos, &dir);
    PSVECNormalize(&dir, &dir);
    PSMTXIdentity(id);
    GXLoadPosMtxImm(id, GX_PNMTX0);
    PSMTXMultVecSR(*mtx, &dir, &viewDir);
    float k = viewDir.z;
    if (k < 0.0f) {
        return;
    }
    HuSprTexLoad(m_anim[0], 0, GX_TEXMAP0, GX_REPEAT, GX_REPEAT, GX_LINEAR);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXSetNumTevStages(1);
    GXSetTevOp(GX_TEVSTAGE0, GX_MODULATE);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXSetZMode(GX_TRUE, GX_ALWAYS, GX_FALSE);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT0, GX_DF_CLAMP, GX_AF_SPOT);
    GXSetZCompLoc(GX_FALSE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_OR, GX_ALWAYS, 0);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_ONE, GX_LO_NOOP);
    GXSetAlphaUpdate(GX_TRUE);
    float len = 120.0f * s_flare[0].pos;
    p.x = viewDir.x * len;
    p.y = viewDir.y * len;
    p.z = -100.0f;
    drawFlare(1.0f, p, 0.5f * s_flare[0].size, s_flare[0].color, s_flare[0].tex);
    float fov = camera->fov;
    float c = cos(0.017453292f * fov);
    k = (k - c) / (1.0f - c);
    PSVECScale(&viewDir, &viewDir, 1.0f - c);
    if (k < 0.0f) {
        return;
    }
    Vec screen;
    Vec sun = s_sunPos;
    screen = project(sun, mtx);
    int x = screen.x; /* unused */
    int y = screen.y;
    loadTex();
    for (int i = 1; i < NUM_FLARE; i++) {
        float len = 120.0f * s_flare[i].pos;
        p.x = viewDir.x * len;
        p.y = viewDir.y * len;
        p.z = -100.0f;
        drawFlare(k, p, 0.5f * s_flare[i].size, s_flare[i].color, s_flare[i].tex);
    }
    if (k < 0.9f) {
        return;
    }
    float white = (k - 0.9f) / 0.2f;
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
    float alpha = 80.0f * white;
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(-79.0f, -240.0f, -100.0f);
    GXColor4u8(255, 255, 255, alpha);
    GXPosition3f32(-79.0f, 240.0f, -100.0f);
    GXColor4u8(255, 255, 255, alpha);
    GXPosition3f32(79.0f, 240.0f, -100.0f);
    GXColor4u8(255, 255, 255, alpha);
    GXPosition3f32(79.0f, -240.0f, -100.0f);
    GXColor4u8(255, 255, 255, alpha);
    GXEnd();
}

void CEffRing::drawFlare(float alpha, Vec pos, float size, u32 color, int tex)
{
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, (GXTexMapID)tex, GX_COLOR0A0);
    u8 r0 = color;
    u8 r = r0;
    u8 g0 = color >> 8;
    u8 g = g0;
    u8 b0 = color >> 16;
    u8 b = b0;
    u8 a0 = color >> 24;
    u8 a = alpha * a0;
    float h = size * alpha;
    pos.y += 15.0f;
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(pos.x - h, pos.y - h, pos.z);
    GXColor4u8(r, g, b, a);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(pos.x - h, pos.y + h, pos.z);
    GXColor4u8(r, g, b, a);
    GXTexCoord2f32(0.0f, 1.0f);
    GXPosition3f32(pos.x + h, pos.y + h, pos.z);
    GXColor4u8(r, g, b, a);
    GXTexCoord2f32(1.0f, 1.0f);
    GXPosition3f32(pos.x + h, pos.y - h, pos.z);
    GXColor4u8(r, g, b, a);
    GXTexCoord2f32(1.0f, 0.0f);
    GXEnd();
}

/* view space to one 158 x 480 screen */
Vec CEffRing::project(Vec pos, Mtx *mtx)
{
    HU3D_CAMERA *camera = &Hu3DCamera[Hu3DCameraNo];
    Vec v;
    PSMTXMultVec(*mtx, &pos, &v);
    float w = 142.2f * (v.z * (sin(M_PI * (camera->fov / 2.0f) / 180.0) / cos(M_PI * (camera->fov / 2.0f) / 180.0)));
    float h = v.z * (sin(M_PI * (camera->fov / 2.0f) / 180.0) / cos(M_PI * (camera->fov / 2.0f) / 180.0));
    Vec ret;
    ret.x = 79.0f + v.x * (79.0f / -w);
    ret.y = 240.0f + v.y * (240.0f / h);
    ret.z = 0.0f;
    return ret;
}

} // namespace m604
