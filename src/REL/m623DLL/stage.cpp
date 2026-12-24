/* stage.cpp -- the course. The file name is ours: retail has no Id string here. */
#include "REL/m623DLL/stage.h"
#include "REL/m623DLL/colli_draw.h"
#include "REL/m623DLL/m623.h"
#include "REL/m623DLL/torch.h"
#include "REL/m623DLL/util.h"

extern "C" {
int printf(const char *format, ...);
void HuSprTexLoad(ANIMDATA *anim, s16 bmp, s16 texMapId, GXTexWrapMode wrapS, GXTexWrapMode wrapT, GXTexFilter filter);
void GXSetVtxAttrFmtv(GXVtxFmt vtxfmt, GXVtxAttrFmtList *list);
}

namespace m623 {

enum { WAVE_MAX = 128, STRIP_DIV = 15 };

struct StripVtx {
    float x;
    float z;
    int alpha;
    float u;
};

static ANIMDATA *s_fireAnim;
static ANIMDATA *s_stripAnim;
static float s_wave[WAVE_MAX];
static StripVtx s_strip[STRIP_DIV * 2];

static ANIMDATA *LoadAnim(unsigned int dataNum)
{
    ANIMDATA *anim = HuSprAnimRead(HuDataSelHeapReadNum(dataNum, HU_MEMNUM_OVL, HEAP_MODEL));
    HuSprAnimLock(anim);
    return anim;
}

CStage::CStage(u8 dayF)
    : CModel(Hook),
      m_model12(dayF ? 0x520000 : 0x520001),
      m_model14(dayF ? 0x520002 : 0x520003),
      m_model16(dayF ? 0x520004 : 0x520005),
      m_model18(dayF ? 0x520006 : 0x520007),
      m_model1A(dayF ? 0x520008 : 0x520009),
      m_model1C(dayF ? 0x52000A : 0x52000B),
      m_model1E(dayF ? 0x52000E : 0x52000F),
      m_model20(dayF ? 0x520010 : 0x520011),
      m_model22(dayF ? 0x52001A : 0x52001B),
      m_grid(dayF ? 0x520014 : 0x520015),
      m_path(0x520021),
      m_resultPoint(0),
      m_stripF(true),
      m_dayF(dayF)
{
    m_model12.setLightInfo(false);
    m_model12.setLayer(0);
    m_model12.setAttr(HU3D_MOTATTR_LOOP);
    m_model14.setLayer(1);
    m_model14.setAttr(HU3D_MOTATTR_LOOP);
    m_model14.setAttr(0x4000);
    m_model16.setLayer(1);
    m_model16.setAttr(HU3D_MOTATTR_LOOP);
    m_model16.setAttr(0x4000);
    m_model18.setLayer(1);
    m_model18.setAttr(HU3D_MOTATTR_LOOP);
    m_model18.setAttr(0x4000);
    m_model1A.setLayer(1);
    m_model1A.setAttr(HU3D_MOTATTR_LOOP);
    m_model1A.setAttr(0x4000);
    m_model1C.setLayer(4);
    m_model1C.setAttr(HU3D_MOTATTR_LOOP);
    m_model1C.setAttr(0x4000);
    m_model1C.setShadowMap();
    m_model1E.setLayer(2);
    m_model1E.setAttr(HU3D_MOTATTR_LOOP);
    m_model1E.setAttr(0x4000);
    m_model20.setLayer(3);
    m_model20.setAttr(HU3D_MOTATTR_LOOP);
    m_model20.setAttr(0x4000);
    m_model22.setLayer(4);
    m_model22.setAttr(HU3D_MOTATTR_LOOP);
    m_model22.setAttr(0x4000);
    Hu3DZClearLayerSet(3);
    m_grid.setAttr(HU3D_MOTATTR_PAUSE);
    m_grid.setLayer(4);
    m_grid.setAttr(0x4000);
    s_stripAnim = LoadAnim(0x520037);
    setHookData(this);
    setLayer(6);
    makePath();
    for (int i = 0; i < WAVE_MAX; i++) {
        float angle = 360.0f * (i / 128.0f) - 180.0f;
        float rad = M_PI * angle / 180.0;
        s_wave[i] = 20.0 * sin(rad);
    }
    for (int i = 0; i < STRIP_DIV; i++) {
        int front = i * 2;
        int back = i * 2 + 1;
        int alpha = 255;
        if (!m_dayF) {
            alpha = 80;
        }
        if (i == 0 || i == STRIP_DIV - 1) {
            alpha = 0;
        }
        if (i == 1 || i == STRIP_DIV - 2) {
            alpha /= 4;
        }
        if (i == 2 || i == STRIP_DIV - 3) {
            alpha /= 2;
        }
        s_strip[front].alpha = alpha;
        s_strip[back].alpha = alpha / 4;
        s_strip[front].x = s_strip[back].x = 50.0f + 100.0f * (7 - i);
        s_strip[front].u = s_strip[back].u = i / 14.0f;
        float angle = 180.0f * (i / 14.0f);
        float rad = M_PI * angle / 180.0;
        s_strip[front].z = 300.0 * -sin(rad);
        s_strip[back].z = 200.0 * -sin(rad);
    }
    m_resultPoint.disable();
}

CStage::~CStage()
{
    HuSprAnimKill(s_stripAnim);
    if (s_fireAnim) {
        HuSprAnimKill(s_fireAnim);
    }
}

static void Hide(CModel &model)
{
    model.setAttr(HU3D_ATTR_DISPOFF);
}

inline CModel *CStage::startResult()
{
    Hide(m_model12);
    Hide(m_model14);
    Hide(m_model16);
    Hide(m_model18);
    Hide(m_model1A);
    Hide(m_model1C);
    Hide(m_model1E);
    Hide(m_model20);
    Hide(m_model22);
    m_stripF = false;
    if (m_dayF) {
        m_result = new CModel(0x520016u);
        m_resultShadow = new CModel(0x520018u);
    } else {
        m_result = new CModel(0x520017u);
        m_resultShadow = new CModel(0x520019u);
    }
    m_resultShadow->setAttr(HU3D_MOTATTR_LOOP);
    m_resultShadow->setShadow();
    m_result->setLightInfo(false);
    m_result->setShadowMap();
    static const Vec s_resultPos = { 46700.0f, 0.0f, 3000.0f };
    m_resultPoint.setPos(s_resultPos);
    m_resultPoint.setW(MeterToCm(20.0f));
    m_resultPoint.enable();
    if (!m_dayF) {
        static char *s_fireName[] = { "fire", "fire1", "fire2", "fire3", "fire4" };
        m_result->calcMot();
        s_fireAnim = LoadAnim(0x520033);
        for (int i = 0; i < 5; i++) {
            CTorch *torch = new CTorch(s_fireAnim);
            Vec pos;
            m_result->getObjPos(s_fireName[i], &pos);
            Hu3DModelPosSet(*torch, pos.x, pos.y, pos.z);
            printf("fire  %f %f %f\n", pos.x, pos.y, pos.z);
        }
    }
    return m_result;
}

CModel *CStage::StartResult()
{
    return getInstance()->startResult();
}

void CStage::DrawLimit()
{
    Vec pos[4];
    pos[3].x = pos[2].x = pos[1].x = pos[0].x = GetMaxX();
    pos[0].y = pos[1].y = g_soloY - MeterToCm(5.0f);
    pos[2].y = pos[3].y = g_soloY + MeterToCm(5.0f);
    pos[0].z = pos[3].z = g_soloZ - MeterToCm(10.0f);
    pos[1].z = pos[2].z = g_soloZ + MeterToCm(10.0f);
    CColliDraw::Triangle(&pos[0], &pos[1], &pos[2], 0xFF000088);
    CColliDraw::Triangle(&pos[2], &pos[3], &pos[0], 0xFF000088);
    pos[3].x = pos[2].x = pos[1].x = pos[0].x = GetMinX();
    CColliDraw::Triangle(&pos[0], &pos[1], &pos[2], 0x00FF0088);
    CColliDraw::Triangle(&pos[2], &pos[3], &pos[0], 0x00FF0088);
}

void CStage::on_update()
{
    m_time++;
}

inline void CStage::showGrid()
{
    m_grid.resetAttr(HU3D_MOTATTR_PAUSE);
}

void CStage::ShowGrid()
{
    getInstance()->showGrid();
}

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

/* one position for each thousandth of the motion */
void CStage::makePath()
{
    HU3D_MODELID model = m_path;
    float maxTime = Hu3DMotionMaxTimeGet(model);
    Hu3DModelAttrReset(model, HU3D_MOTATTR_PAUSE);
    for (int i = 0; i < PATH_MAX + 1; i++) {
        float time = maxTime * i / 1000.0f;
        Hu3DMotionTimeSet(model, time);
        Hu3DMotionCalc(model);
        Vec pos;
        Hu3DModelObjPosGet(model, "grid1", &pos);
        pos.y = 25.0f + GetGroundY(pos.x, pos.z);
        m_pathPos[i] = pos;
    }
    Vec up = { 0.0f, 1.0f, 0.0f };
    for (int i = 0; i < PATH_MAX; i++) {
        float x = m_pathPos[i].x - m_pathPos[i + 1].x;
        float y = m_pathPos[i].y - m_pathPos[i + 1].y;
        float z = m_pathPos[i].z - m_pathPos[i + 1].z;
        if (x * x + y * y + z * z > 100.0f) {
            m_pathF[i] = true;
            Vec eye = m_pathPos[i];
            Vec target = m_pathPos[i + 1];
            Mtx look;
            Mtx rot;
            MTXLookAt(look, &eye, &up, &target);
            MTXTranspose(look, rot);
            QUATMtx(&m_pathRot[i], rot);
        } else {
            m_pathF[i] = false;
        }
    }
}

void CStage::Hook(HU3D_MODEL *modelP, Mtx *mtx)
{
    CStage *stage = (CStage *)modelP->hookData;
    stage->draw(mtx);
}

static inline MtxPtr Identity(MtxPtr mtx)
{
    MTXIdentity(mtx);
    return mtx;
}

static void SetupGX()
{
    static const GXVtxDescList s_vtxDesc[]
        = { { GX_VA_POS, GX_DIRECT }, { GX_VA_CLR0, GX_DIRECT }, { GX_VA_TEX0, GX_DIRECT }, { GX_VA_NULL, GX_NONE } };
    static const GXVtxAttrFmtList s_vtxFmt[] = { { GX_VA_POS, GX_POS_XYZ, GX_F32, 0 }, { GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0 },
        { GX_VA_TEX0, GX_TEX_ST, GX_F32, 0 }, { GX_VA_NULL, GX_POS_XY, GX_U8, 0 } };

    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    HuSprTexLoad(s_stripAnim, 0, GX_TEXMAP0, GX_REPEAT, GX_CLAMP, GX_LINEAR);
    Mtx texMtx;
    GXLoadTexMtxImm(Identity(texMtx), GX_TEXMTX0, GX_MTX2x4);
    GXSetNumTexGens(1);
    GXSetTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX0);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ONE);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_TEXA, GX_CA_RASA, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetCullMode(GX_CULL_BACK);
    GXSetColorUpdate(GX_TRUE);
    GXSetAlphaUpdate(GX_FALSE);
    GXSetZCompLoc(GX_TRUE);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
    GXSetAlphaCompare(GX_GREATER, 0, GX_AOP_AND, GX_LEQUAL, 255);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    GXClearVtxDesc();
    GXSetVtxDescv((GXVtxDescList *)s_vtxDesc);
    GXSetVtxAttrFmtv(GX_VTXFMT0, (GXVtxAttrFmtList *)s_vtxFmt);
}

static void DrawStrip(Mtx mtx, int wave, float len)
{
    GXLoadPosMtxImm(mtx, GX_PNMTX0);
    GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, STRIP_DIV * 2);
    for (int i = 0; i < STRIP_DIV; i++) {
        int front = i * 2;
        int back = i * 2 + 1;
        wave = (wave + 15) & (WAVE_MAX - 1);
        GXPosition3f32(s_strip[front].x, 0.0f, s_strip[front].z + s_wave[wave] - len);
        GXColor4u8(255, 255, 255, s_strip[front].alpha);
        GXTexCoord2f32(s_strip[front].u, 1.0f);
        GXPosition3f32(s_strip[back].x, 0.0f, len + (s_strip[back].z + s_wave[(wave + 32) & (WAVE_MAX - 1)]));
        GXColor4u8(0, 255, 255, s_strip[back].alpha);
        GXTexCoord2f32(s_strip[back].u, 0.0f);
    }
    GXEnd();
}

static inline float Abs(float x)
{
    if (x < 0.0f) {
        return -x;
    }
    return x;
}

static inline float Sqrt(float x)
{
    volatile float y;
    if (x > 0.0f) {
        double guess = __frsqrte((double)x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        y = (float)(x * guess);
        return y;
    }
    return x;
}

/* a piece of the strip at every 16th position of the path that is near enough */
void CStage::draw(Mtx *mtx)
{
    if (m_stripF) {
        SetupGX();
        Vec zero = { 0.0f, 0.0f, 0.0f };
        Mtx inv;
        Vec eye;
        MTXInverse(*mtx, inv);
        MTXMultVec(inv, &zero, &eye);
        for (int i = m_time & 15; i < PATH_MAX - 1; i += 16) {
            int wave = m_time + i * 4;
            if (m_pathF[i]) {
                if (Abs(eye.x - m_pathPos[i].x) < 10000.0f) {
                    Mtx m;
                    MTXQuat(m, &m_pathRot[i]);
                    MTXTransApply(m, m, m_pathPos[i].x, m_pathPos[i].y, m_pathPos[i].z);
                    MTXConcat(*mtx, m, m);
                    float len;
                    float x = len = m_pathPos[i + 1].x - m_pathPos[i].x;
                    float z = len = m_pathPos[i + 1].z - m_pathPos[i].z;
                    len = Sqrt(x * x + z * z);
                    DrawStrip(m, wave, 7.0f * len);
                }
            }
        }
    }
}

} // namespace m623
