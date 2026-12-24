/* water.cpp -- the effects on the water. The file name is ours: retail has no Id string here. */
#include "REL/m611DLL/water.h"
#include "REL/m611DLL/random.h"

extern "C" {
void HuSprTexLoad(ANIMDATA *anim, s16 bmpNo, s16 texMapId, GXTexWrapMode wrapS, GXTexWrapMode wrapT, GXTexFilter filter);
void GXSetVtxAttrFmtv(GXVtxFmt vtxfmt, GXVtxAttrFmtList *list);
}

namespace m611 {

/* the spray and the ripple, the rings, the drop, the notice */
static const unsigned int s_animData[CWater::NUMBEROF_ANIM] = { 0x460019, 0x46001A, 0x46001B, 0x46001C };

enum { NUMBEROF_RING = 23 };

/* the rings along the shore */
static const Vec s_ringPos[NUMBEROF_RING] = {
    { 800.0f, 0.0f, 1600.0f },
    { -400.0f, 0.0f, 1600.0f },
    { -800.0f, 0.0f, 1600.0f },
    { -1200.0f, 0.0f, 1600.0f },
    { -1600.0f, 0.0f, 1600.0f },
    { -1600.0f, 0.0f, 800.0f },
    { -1600.0f, 0.0f, 400.0f },
    { -1600.0f, 0.0f, 0.0f },
    { -1600.0f, 0.0f, -400.0f },
    { -1600.0f, 0.0f, -800.0f },
    { -1600.0f, 0.0f, -1200.0f },
    { -1600.0f, 0.0f, -1600.0f },
    { -800.0f, 0.0f, -1600.0f },
    { -400.0f, 0.0f, -1600.0f },
    { 0.0f, 0.0f, -1600.0f },
    { 800.0f, 0.0f, -1600.0f },
    { 1200.0f, 0.0f, -1600.0f },
    { 1600.0f, 0.0f, -1600.0f },
    { 1600.0f, 0.0f, -1200.0f },
    { 1600.0f, 0.0f, -800.0f },
    { 1600.0f, 0.0f, -400.0f },
    { 1600.0f, 0.0f, 800.0f },
    { 1600.0f, 0.0f, -1200.0f },
};

CWater::CWater()
{
    for (int i = 0; i < NUMBEROF_ANIM; i++) {
        m_anim[i] = HuSprAnimRead(HuDataSelHeapReadNum(s_animData[i], HU_MEMNUM_OVL, HEAP_MODEL));
        HuSprAnimLock(m_anim[i]);
    }
    for (int i = 0; i < NUMBEROF_RING; i++) {
        new CRing((Vec *)&s_ringPos[i], 568.0f);
    }
    if (GWMgTimeGet() != 0) {
        new CRain;
    }
}

CWater::~CWater()
{
    CWaterSpark::DeleteAll();
    CWaterSpray::DeleteAll();
    CWaterDrop::DeleteAll();
    CRing::DeleteAll();
    CWake::DeleteAll();
    CSink::DeleteAll();
    CRain::DeleteAll();
    CRipple::DeleteAll();
    for (int i = 0; i < NUMBEROF_ANIM; i++) {
        HuSprAnimKill(m_anim[i]);
    }
}

ANIMDATA *CWater::GetAnim(int no)
{
    return getInstance()->m_anim[no];
}

void CWater::on_new_mode(int mode)
{
    m_execFlags &= ~(1 << mode);
}

void CWater::on_update()
{
    CWaterSpark::UpdateAll();
    CWaterSpray::UpdateAll();
    CWaterDrop::UpdateAll();
    CRing::UpdateAll();
    CWake::UpdateAll();
    CSink::UpdateAll();
    CRain::UpdateAll();
    CRipple::UpdateAll();
    CNotice::UpdateAll();
}

TLinkList<CWaterSpray> CWaterSpray::list;

CWaterSpray::CWaterSpray(Vec *pos)
{
    insertBack(&list);
    ANIMDATA *anim = CWater::GetAnim(0);
    m_model = Hu3DParticleCreate(anim, 32);
    Hu3DModelPosSetV(m_model, pos);
    Hu3DModelLayerSet(m_model, 0);
    Hu3DParticleScaleSet(m_model, 0.0f);
    Hu3DParticleHookSet(m_model, Hook);
    Hu3DParticleTPLvlSet(m_model, 0.0f);
    Hu3DParticleBlendModeSet(m_model, 0);
    m_unk0C = 0;
}

CWaterSpray::~CWaterSpray()
{
    Hu3DModelKill(m_model);
}

void CWaterSpray::DeleteAll()
{
    while (!list.isEmpty()) {
        CWaterSpray *item = list.last();
        delete item;
    }
}

void CWaterSpray::UpdateAll()
{
    TLinkList<CWaterSpray>::exec(&list, Update);
}

/* deletes the item once its hook has marked the particle as finished */
void CWaterSpray::Update(CWaterSpray *item)
{
    HU3D_PARTICLE *particle = (HU3D_PARTICLE *)Hu3DData[item->m_model].hookData;
    if (particle->dataCnt < 0) {
        delete item;
    }
}

void CWaterSpray::Hook(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx)
{
    HU3D_PARTICLE_DATA *end = &particle->data[particle->maxCnt];
    int count;
    if (particle->count == 0) {
        for (HU3D_PARTICLE_DATA *data = particle->data; data != end; data++) {
            float rad = M_PI * (360.0f * CRandom::randomMantissa() - 180.0f) / 180.0;
            data->vel.x = cos(rad);
            data->vel.y = 0.0f;
            data->vel.z = sin(rad);
            data->pos.x = 30.0f * data->vel.x;
            data->pos.y = 50.0f;
            data->pos.z = 30.0f * data->vel.z;
            data->vel.x *= 5.0f;
            data->vel.z *= 5.0f;
            data->color.r = 192;
            data->color.g = 192;
            data->color.b = 255;
            data->color.a = 128;
            data->scale = 200.0f;
        }
    }
    count = 0;
    for (HU3D_PARTICLE_DATA *data = particle->data; data != end; data++) {
        PSVECAdd(&data->vel, &data->pos, &data->pos);
        data->vel.x *= 0.95;
        data->vel.y += 0.05;
        data->vel.z *= 0.95;
        int a = data->color.a;
        a -= 2;
        if (a < 0) {
            a = 0;
            data->scale = 0.0f;
            particle->dataCnt = -1;
        }
        data->color.a = a;
        count++;
    }
    particle->emitCnt = count;
    DCStoreRangeNoSync(particle->data, particle->maxCnt * sizeof(HU3D_PARTICLE_DATA));
}

TLinkList<CWaterSpark> CWaterSpark::list;

CWaterSpark::CWaterSpark(Vec *pos)
{
    insertBack(&list);
    ANIMDATA *anim = CWater::GetAnim(0);
    m_model = Hu3DParticleCreate(anim, 1);
    Hu3DModelPosSetV(m_model, pos);
    Hu3DModelLayerSet(m_model, 6);
    Hu3DParticleScaleSet(m_model, 100.0f);
    Hu3DParticleHookSet(m_model, Hook);
    Hu3DParticleTPLvlSet(m_model, 0.0f);
    Hu3DParticleBlendModeSet(m_model, 0);
    m_unk0C = 0;
}

CWaterSpark::~CWaterSpark()
{
    Hu3DModelKill(m_model);
}

void CWaterSpark::DeleteAll()
{
    while (!list.isEmpty()) {
        CWaterSpark *item = list.last();
        delete item;
    }
}

void CWaterSpark::UpdateAll()
{
    TLinkList<CWaterSpark>::exec(&list, Update);
}

/* deletes the item once its hook has marked the particle as finished */
void CWaterSpark::Update(CWaterSpark *item)
{
    HU3D_PARTICLE *particle = (HU3D_PARTICLE *)Hu3DData[item->m_model].hookData;
    if (particle->dataCnt < 0) {
        delete item;
    }
}

void CWaterSpark::Hook(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx)
{
    HU3D_PARTICLE_DATA *end = &particle->data[particle->maxCnt];
    int count;
    if (particle->count == 0) {
        for (HU3D_PARTICLE_DATA *data = particle->data; data != end; data++) {
            data->vel.x = 2.5f * CRandom::frandom(-1.0f, 1.0f);
            data->vel.y = 2.5f * CRandom::frandom(-1.0f, 1.0f);
            data->vel.z = 2.5f * CRandom::frandom(-1.0f, 1.0f);
            data->pos.x = data->pos.y = data->pos.z = 0.0f;
            data->color.r = 128;
            data->color.g = 255;
            data->color.b = 255;
            data->color.a = 128;
        }
    }
    count = 0;
    for (HU3D_PARTICLE_DATA *data = particle->data; data != end; data++) {
        data->vel.y = data->vel.y - 980.665 / 60.0 / 60.0;
        PSVECScale(&data->vel, &data->vel, 0.8f);
        PSVECAdd(&data->vel, &data->pos, &data->pos);
        data->color.r = 255;
        int g = data->color.g;
        g += 32;
        if (g > 255) {
            g = 255;
        }
        data->color.g = g;
        int b = data->color.b;
        b += 32;
        if (b > 255) {
            b = 255;
        }
        data->color.b = b;
        int a = data->color.a;
        a -= 8;
        if (a < 0) {
            a = 0;
            data->scale = 0.0f;
            particle->dataCnt = -1;
        }
        data->color.a = a;
        count++;
    }
    particle->emitCnt = count;
}

TLinkList<CWaterDrop> CWaterDrop::list;

CWaterDrop::CWaterDrop(Vec *pos)
{
    insertBack(&list);
    ANIMDATA *anim = CWater::GetAnim(2);
    m_model = Hu3DParticleCreate(anim, 1);
    Hu3DModelPosSetV(m_model, pos);
    Hu3DModelLayerSet(m_model, 6);
    Hu3DParticleScaleSet(m_model, 30.0f + 50.0f * CRandom::randomMantissa());
    Hu3DParticleHookSet(m_model, Hook);
    Hu3DParticleTPLvlSet(m_model, 0.0f);
    Hu3DParticleBlendModeSet(m_model, 0);
    m_unk0C = 0;
}

CWaterDrop::~CWaterDrop()
{
    Hu3DModelKill(m_model);
}

void CWaterDrop::DeleteAll()
{
    while (!list.isEmpty()) {
        CWaterDrop *item = list.last();
        delete item;
    }
}

void CWaterDrop::UpdateAll()
{
    TLinkList<CWaterDrop>::exec(&list, Update);
}

/* deletes the item once its hook has marked the particle as finished */
void CWaterDrop::Update(CWaterDrop *item)
{
    HU3D_PARTICLE *particle = (HU3D_PARTICLE *)Hu3DData[item->m_model].hookData;
    if (particle->dataCnt < 0) {
        delete item;
    }
}

/* the drop's direction before the random rotation, and its colours */
static const Vec s_dropDir = { 0.0f, 0.0f, 75.0f };
static const GXColor s_dropColor[8] = {
    { 255, 255, 255, 255 },
    { 255, 255, 192, 255 },
    { 255, 192, 255, 255 },
    { 255, 192, 192, 255 },
    { 192, 255, 255, 255 },
    { 192, 255, 192, 255 },
    { 192, 192, 255, 255 },
    { 255, 255, 255, 255 },
};

void CWaterDrop::Hook(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx)
{
    HU3D_PARTICLE_DATA *end = &particle->data[particle->maxCnt];
    if (particle->count == 0) {
        for (HU3D_PARTICLE_DATA *data = particle->data; data != end; data++) {
            float k = 1.0f / 60.0f;
            Mtx rotX;
            Mtx rotY;
            Vec v;
            PSMTXRotRad(rotX, 'X', 0.017453292f * (180.0f * CRandom::randomMantissa() - 90.0f));
            PSMTXRotRad(rotY, 'Y', 0.017453292f * (360.0f * CRandom::randomMantissa() - 180.0f));
            PSMTXConcat(rotY, rotX, rotX);
            PSMTXMultVec(rotX, &s_dropDir, &v);
            data->vel.x = v.x * k;
            data->vel.y = v.y * k;
            data->vel.z = v.z * k;
            data->pos.x = v.x;
            data->pos.y = v.y;
            data->pos.z = v.z;
            GXColor *color = (GXColor *)&s_dropColor[CRandom::irandom() & 7];
            data->color.r = color->r;
            data->color.g = color->g;
            data->color.b = color->b;
            data->color.a = color->a;
            data->zRot = M_PI * (360.0f * CRandom::randomMantissa()) / 180.0;
        }
    }
    for (HU3D_PARTICLE_DATA *data = particle->data; data != end; data++) {
        PSVECAdd(&data->vel, &data->pos, &data->pos);
        int a = data->color.a;
        a -= particle->emitCnt;
        if (a < 0) {
            a = 0;
            data->scale = 0.0f;
            particle->dataCnt = -1;
        }
        data->color.a = a;
        data->zRot = M_PI * (5.0 + 180.0 * (data->zRot / M_PI)) / 180.0;
    }
    particle->emitCnt++;
}

static inline MtxPtr IdentityMtx(Mtx m)
{
    PSMTXIdentity(m);
    return m;
}

static inline float Clamp(float value, float lo, float hi)
{
    if (value < lo) {
        return lo;
    }
    if (value > hi) {
        return hi;
    }
    return value;
}

TLinkList<CRipple> CRipple::list;

CRipple::CRipple(Vec *pos, float maxRadius) : m_model(Hook), m_pos(*pos), m_maxRadius(maxRadius), m_alpha(0.0f)
{
    if (m_pos.y > 0.0f) {
        delete this;
        return;
    }
    insertBack(&list);
    m_model.setHookData(this);
    m_model.setLayer(0);
    m_radius = 0.0f;
    m_time = 0;
}

CRipple::~CRipple() {}

void CRipple::Hook(HU3D_MODEL *modelP, Mtx *mtx)
{
    CRipple *item = (CRipple *)modelP->hookData;
    item->draw(mtx);
}

void CRipple::DeleteAll()
{
    while (!list.isEmpty()) {
        CRipple *item = list.last();
        delete item;
    }
}

void CRipple::UpdateAll()
{
    TLinkList<CRipple>::execSafe(&list, Update);
}

void CRipple::Update(CRipple *item)
{
    item->update();
}

void CRipple::update()
{
    m_time++;
    m_radius = m_maxRadius * (m_time / 60.0f);
    m_alpha = 255.0 * (1.0 - m_radius / m_maxRadius) / (1.0f + -m_pos.y / 100.0f);
    m_pos.y += 1.0f / 30.0f;
    if (m_pos.y > -1.0f) {
        m_pos.y = -1.0f;
    }
    if (m_alpha < 0.0f) {
        delete this;
    }
}

static const GXColor s_rippleColor = { 0, 0, 255, 0 };
static const GXVtxDescList s_rippleDesc[] = {
    { GX_VA_POS, GX_DIRECT },
    { GX_VA_TEX0, GX_DIRECT },
    { GX_VA_NULL, GX_NONE },
};
static const GXVtxAttrFmtList s_rippleFmt[] = {
    { GX_VA_POS, GX_POS_XYZ, GX_F32, 0 },
    { GX_VA_TEX0, GX_TEX_ST, GX_F32, 0 },
    { GX_VA_NULL, GX_POS_XY, GX_U8, 0 },
};

/* the deeper, the darker */
void CRipple::draw(Mtx *mtx)
{
    Mtx m;
    PSMTXScale(m, 150.0f + m_radius, 1.0f, 150.0f + m_radius);
    PSMTXTransApply(m, m, m_pos.x, m_pos.y, m_pos.z);
    PSMTXConcat(*mtx, m, m);
    GXLoadPosMtxImm(m, GX_PNMTX0);
    GXSetNumChans(0);
    GXSetChanCtrl(GX_COLOR_NULL, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    ANIMDATA *anim = CWater::GetAnim(0);
    HuSprTexLoad(anim, 0, GX_TEXMAP0, GX_CLAMP, GX_CLAMP, GX_LINEAR);
    GXLoadTexMtxImm(IdentityMtx(m), GX_TEXMTX0, GX_MTX2x4);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX0, GX_FALSE, GX_PTIDENTITY);
    float depth = 1500.0f;
    int light = Clamp(255.0f + 255.0f * (m_pos.y / depth), 0.0f, 255.0f);
    GXColor color = s_rippleColor;
    color.r = light;
    color.g = light;
    color.a = m_alpha;
    GXSetTevColor(GX_TEVREG0, color);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_C0);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_TEXA, GX_CA_A0, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetCullMode(GX_CULL_BACK);
    GXSetColorUpdate(GX_TRUE);
    GXSetAlphaUpdate(GX_FALSE);
    GXSetZCompLoc(GX_TRUE);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
    GXSetAlphaCompare(GX_GREATER, 0, GX_AOP_AND, GX_LEQUAL, 255);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    GXClearVtxDesc();
    GXSetVtxDescv((GXVtxDescList *)s_rippleDesc);
    GXSetVtxAttrFmtv(GX_VTXFMT0, (GXVtxAttrFmtList *)s_rippleFmt);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(-0.5f, 1.0f, -0.5f);
    GXTexCoord2f32(0.0f, 1.0f);
    GXPosition3f32(0.5f, 1.0f, -0.5f);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(0.5f, 1.0f, 0.5f);
    GXTexCoord2f32(1.0f, 0.0f);
    GXPosition3f32(-0.5f, 1.0f, 0.5f);
    GXTexCoord2f32(1.0f, 1.0f);
    GXEnd();
}

TLinkList<CRing> CRing::list;

CRing::CRing(Vec *pos, float maxRadius) : m_model(Hook), m_pos(*pos), m_maxRadius(maxRadius)
{
    insertBack(&list);
    m_model.setHookData(this);
    m_model.setLayer(0);
    m_time = CRandom::irandom() & 0x1FF;
    m_radius0 = 0.0f;
    m_radius1 = 0.0f;
}

CRing::~CRing() {}

void CRing::Hook(HU3D_MODEL *modelP, Mtx *mtx)
{
    CRing *item = (CRing *)modelP->hookData;
    float alpha = 255.0 * (1.0 - item->m_radius0 / item->m_maxRadius);
    item->draw(mtx, item->m_radius0, alpha);
    alpha = 255.0 * (1.0 - item->m_radius1 / item->m_maxRadius);
    item->draw(mtx, item->m_radius1, alpha);
}

void CRing::DeleteAll()
{
    while (!list.isEmpty()) {
        CRing *item = list.last();
        delete item;
    }
}

void CRing::UpdateAll()
{
    TLinkList<CRing>::execSafe(&list, Update);
}

void CRing::Update(CRing *item)
{
    item->update();
}

void CRing::update()
{
    m_time = (m_time + 1) & 0x1FF;
    m_radius0 = m_time / 511.0f * m_maxRadius;
    m_radius1 = ((m_time + 0x100) & 0x1FF) / 511.0f * m_maxRadius;
}

static const GXColor s_ringColor = { 0, 0, 0, 0 };
static const GXVtxDescList s_ringDesc[] = {
    { GX_VA_POS, GX_DIRECT },
    { GX_VA_TEX0, GX_DIRECT },
    { GX_VA_NULL, GX_NONE },
};
static const GXVtxAttrFmtList s_ringFmt[] = {
    { GX_VA_POS, GX_POS_XYZ, GX_F32, 0 },
    { GX_VA_TEX0, GX_TEX_ST, GX_F32, 0 },
    { GX_VA_NULL, GX_POS_XY, GX_U8, 0 },
};

void CRing::draw(Mtx *mtx, float radius, float alpha)
{
    Mtx m;
    PSMTXScale(m, radius, 1.0f, radius);
    PSMTXTransApply(m, m, m_pos.x, 0.0f, m_pos.z);
    PSMTXConcat(*mtx, m, m);
    GXLoadPosMtxImm(m, GX_PNMTX0);
    GXSetNumChans(0);
    GXSetChanCtrl(GX_COLOR_NULL, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    ANIMDATA *anim = CWater::GetAnim(1);
    HuSprTexLoad(anim, 0, GX_TEXMAP0, GX_CLAMP, GX_CLAMP, GX_LINEAR);
    GXLoadTexMtxImm(IdentityMtx(m), GX_TEXMTX0, GX_MTX2x4);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX0, GX_FALSE, GX_PTIDENTITY);
    GXColor color = s_ringColor;
    color.a = alpha;
    GXSetTevColor(GX_TEVREG0, color);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ONE);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_TEXA, GX_CA_A0, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetCullMode(GX_CULL_BACK);
    GXSetColorUpdate(GX_TRUE);
    GXSetAlphaUpdate(GX_FALSE);
    GXSetZCompLoc(GX_TRUE);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
    GXSetAlphaCompare(GX_GREATER, 0, GX_AOP_AND, GX_LEQUAL, 255);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    GXClearVtxDesc();
    GXSetVtxDescv((GXVtxDescList *)s_ringDesc);
    GXSetVtxAttrFmtv(GX_VTXFMT0, (GXVtxAttrFmtList *)s_ringFmt);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(-0.5f, 1.0f, -0.5f);
    GXTexCoord2f32(0.0f, 1.0f);
    GXPosition3f32(0.5f, 1.0f, -0.5f);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(0.5f, 1.0f, 0.5f);
    GXTexCoord2f32(1.0f, 0.0f);
    GXPosition3f32(-0.5f, 1.0f, 0.5f);
    GXTexCoord2f32(1.0f, 1.0f);
    GXEnd();
}

TLinkList<CWake> CWake::list;

CWake::CWake(Vec *pos, float rotY) : m_model(Hook), m_pos(*pos), m_rotY(rotY)
{
    insertBack(&list);
    m_model.setHookData(this);
    m_model.setLayer(0);
    m_alpha = 0;
    m_time = 0;
    m_radius = 0.0f;
    m_maxRadius = 600.0f;
}

CWake::~CWake() {}

void CWake::Hook(HU3D_MODEL *modelP, Mtx *mtx)
{
    CWake *item = (CWake *)modelP->hookData;
    item->draw(mtx);
}

void CWake::DeleteAll()
{
    while (!list.isEmpty()) {
        CWake *item = list.last();
        delete item;
    }
}

void CWake::UpdateAll()
{
    TLinkList<CWake>::execSafe(&list, Update);
}

void CWake::Update(CWake *item)
{
    item->update();
}

void CWake::update()
{
    m_radius = m_maxRadius * (m_time / 90.0f);
    m_alpha = 255.0 * (1.0 - m_radius / m_maxRadius);
    if (m_alpha < 0) {
        delete this;
    }
    m_time++;
}

static const GXVtxDescList s_wakeDesc[] = {
    { GX_VA_POS, GX_DIRECT },
    { GX_VA_CLR0, GX_DIRECT },
    { GX_VA_TEX0, GX_DIRECT },
    { GX_VA_NULL, GX_NONE },
};
static const GXVtxAttrFmtList s_wakeFmt[] = {
    { GX_VA_POS, GX_POS_XYZ, GX_F32, 0 },
    { GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0 },
    { GX_VA_TEX0, GX_TEX_ST, GX_F32, 0 },
    { GX_VA_NULL, GX_POS_XY, GX_U8, 0 },
};

void CWake::draw(Mtx *mtx)
{
    Mtx m;
    Mtx rot;
    PSMTXScale(m, m_radius, 1.0f, m_radius);
    PSMTXRotRad(rot, 'y', 0.017453292f * m_rotY);
    PSMTXConcat(m, rot, m);
    PSMTXTransApply(m, m, m_pos.x, 0.0f, m_pos.z);
    PSMTXConcat(*mtx, m, m);
    GXLoadPosMtxImm(m, GX_PNMTX0);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    ANIMDATA *anim = CWater::GetAnim(1);
    HuSprTexLoad(anim, 0, GX_TEXMAP0, GX_CLAMP, GX_CLAMP, GX_LINEAR);
    GXLoadTexMtxImm(IdentityMtx(m), GX_TEXMTX0, GX_MTX2x4);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX0, GX_FALSE, GX_PTIDENTITY);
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
    GXSetVtxDescv((GXVtxDescList *)s_wakeDesc);
    GXSetVtxAttrFmtv(GX_VTXFMT0, (GXVtxAttrFmtList *)s_wakeFmt);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(-0.5f, 1.0f, -0.5f);
    GXColor4u8(255, 255, 255, m_alpha);
    GXTexCoord2f32(0.0f, 1.0f);
    GXPosition3f32(0.5f, 1.0f, -0.5f);
    GXColor4u8(255, 255, 255, m_alpha);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(0.5f, 1.0f, 0.5f);
    GXColor4u8(255, 255, 255, 0);
    GXTexCoord2f32(1.0f, 0.0f);
    GXPosition3f32(-0.5f, 1.0f, 0.5f);
    GXColor4u8(255, 255, 255, 0);
    GXTexCoord2f32(1.0f, 1.0f);
    GXEnd();
}

TLinkList<CSink> CSink::list;

CSink::CSink(Vec *pos) : m_model(Hook), m_pos(*pos)
{
    insertBack(&list);
    m_model.setHookData(this);
    m_model.setLayer(0);
    m_alpha = 0;
    m_time = 0;
    m_radius = 0.0f;
    m_maxRadius = 500.0f;
}

CSink::~CSink() {}

void CSink::Hook(HU3D_MODEL *modelP, Mtx *mtx)
{
    CSink *item = (CSink *)modelP->hookData;
    item->draw(mtx);
}

void CSink::DeleteAll()
{
    while (!list.isEmpty()) {
        CSink *item = list.last();
        delete item;
    }
}

void CSink::UpdateAll()
{
    TLinkList<CSink>::execSafe(&list, Update);
}

void CSink::Update(CSink *item)
{
    item->update();
}

void CSink::update()
{
    m_radius = m_maxRadius * (m_time / 60.0f);
    m_alpha = 255.0 * (1.0 - m_radius / m_maxRadius);
    if (m_alpha < 0) {
        delete this;
    }
    m_time++;
}

static const GXColor s_sinkColor = { 0, 0, 0, 0 };
static const GXVtxDescList s_sinkDesc[] = {
    { GX_VA_POS, GX_DIRECT },
    { GX_VA_TEX0, GX_DIRECT },
    { GX_VA_NULL, GX_NONE },
};
static const GXVtxAttrFmtList s_sinkFmt[] = {
    { GX_VA_POS, GX_POS_XYZ, GX_F32, 0 },
    { GX_VA_TEX0, GX_TEX_ST, GX_F32, 0 },
    { GX_VA_NULL, GX_POS_XY, GX_U8, 0 },
};

void CSink::draw(Mtx *mtx)
{
    Mtx m;
    PSMTXScale(m, m_radius, 1.0f, m_radius);
    PSMTXTransApply(m, m, m_pos.x, 0.0f, m_pos.z);
    PSMTXConcat(*mtx, m, m);
    GXLoadPosMtxImm(m, GX_PNMTX0);
    GXSetNumChans(0);
    GXSetChanCtrl(GX_COLOR_NULL, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    ANIMDATA *anim = CWater::GetAnim(1);
    HuSprTexLoad(anim, 0, GX_TEXMAP0, GX_CLAMP, GX_CLAMP, GX_LINEAR);
    GXLoadTexMtxImm(IdentityMtx(m), GX_TEXMTX0, GX_MTX2x4);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX0, GX_FALSE, GX_PTIDENTITY);
    GXColor color = s_sinkColor;
    color.a = m_alpha;
    GXSetTevColor(GX_TEVREG0, color);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ONE);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_TEXA, GX_CA_A0, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetCullMode(GX_CULL_BACK);
    GXSetColorUpdate(GX_TRUE);
    GXSetAlphaUpdate(GX_FALSE);
    GXSetZCompLoc(GX_TRUE);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
    GXSetAlphaCompare(GX_GREATER, 0, GX_AOP_AND, GX_LEQUAL, 255);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    GXClearVtxDesc();
    GXSetVtxDescv((GXVtxDescList *)s_sinkDesc);
    GXSetVtxAttrFmtv(GX_VTXFMT0, (GXVtxAttrFmtList *)s_sinkFmt);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(-0.5f, 1.0f, -0.5f);
    GXTexCoord2f32(0.0f, 1.0f);
    GXPosition3f32(0.5f, 1.0f, -0.5f);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(0.5f, 1.0f, 0.5f);
    GXTexCoord2f32(1.0f, 0.0f);
    GXPosition3f32(-0.5f, 1.0f, 0.5f);
    GXTexCoord2f32(1.0f, 1.0f);
    GXEnd();
}

static inline float PerFrame(float perSec)
{
    return perSec / 60.0f;
}

TLinkList<CRain> CRain::list;

CRain::CRain() : m_model(Hook)
{
    insertBack(&list);
    m_model.setHookData(this);
    m_model.setLayer(4);
    for (int i = 0; i < NUMBEROF_DROP; i++) {
        Drop *drop = &m_drop[i];
        drop->pos.x = 100.0 * (35.0 * (CRandom::randomMantissa() - 0.5));
        drop->pos.y = 100.0f * (15.0f * CRandom::randomMantissa());
        drop->pos.z = 100.0 * (35.0 * (CRandom::randomMantissa() - 0.5));
        static float speed = PerFrame(300.0f);
        drop->vel.x = speed * (1.0 + CRandom::randomMantissa());
        drop->vel.y = speed * -(3.0f + CRandom::randomMantissa());
        drop->vel.z = speed * (CRandom::randomMantissa() - 0.5);
    }
    for (int i = 0; i < CIRCLE_DIV + 1; i++) {
        float angle = 360.0f * ((i & (CIRCLE_DIV - 1)) / 8.0f) - 180.0f;
        angle += 90.0f;
        if (angle > 180.0f) {
            angle -= 360.0f;
        }
        float rad = M_PI * angle / 180.0;
        m_circle[i].x = cos(rad);
        m_circle[i].y = 0.0f;
        m_circle[i].z = sin(rad);
    }
}

CRain::~CRain() {}

void CRain::Hook(HU3D_MODEL *modelP, Mtx *mtx)
{
    ((CRain *)modelP->hookData)->draw(mtx);
}

void CRain::DeleteAll()
{
    while (!list.isEmpty()) {
        CRain *item = list.last();
        delete item;
    }
}

void CRain::UpdateAll()
{
    TLinkList<CRain>::execSafe(&list, Update);
}

void CRain::Update(CRain *item)
{
    item->update();
}

void CRain::update()
{
    for (int i = 0; i < NUMBEROF_DROP; i++) {
        Drop *drop = &m_drop[i];
        drop->pos.x += drop->vel.x;
        drop->pos.y += drop->vel.y;
        drop->pos.z += drop->vel.z;
        if (drop->pos.y < 0.0f) {
            drop->pos.x = 100.0 * (50.0 * (CRandom::randomMantissa() - 0.5));
            drop->pos.y = 100.0f * (10.0f + CRandom::randomMantissa());
            drop->pos.z = 100.0 * (45.0 * (CRandom::randomMantissa() - 0.5));
            static float speed = PerFrame(300.0f);
            drop->vel.x = speed * (1.0 + CRandom::randomMantissa());
            drop->vel.y = speed * -(3.0f + CRandom::randomMantissa());
            drop->vel.z = speed * (CRandom::randomMantissa() - 0.5);
        }
    }
}

/* each drop is a streak of five frames; one that has met the sea also draws a disc on it */
void CRain::draw(Mtx *mtx)
{
    GXLoadPosMtxImm(*mtx, GX_PNMTX0);
    GXSetNumTevStages(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetNumChans(1);
    GXSetNumTexGens(0);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
    GXSetCullMode(GX_CULL_NONE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXSetZMode(GX_TRUE, GX_LESS, GX_FALSE);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    for (int i = 0; i < NUMBEROF_DROP; i++) {
        Drop *drop = &m_drop[i];
        Vec tail;
        tail.x = drop->pos.x + 5.0f * drop->vel.x;
        tail.y = drop->pos.y + 5.0f * drop->vel.y;
        tail.z = drop->pos.z + 5.0f * drop->vel.z;
        GXBegin(GX_QUADS, GX_VTXFMT0, 4);
        GXPosition3f32(drop->pos.x - 0.1, drop->pos.y, drop->pos.z);
        GXColor4u8(0, 0, 255, 0);
        GXPosition3f32(0.1 + drop->pos.x, drop->pos.y, drop->pos.z);
        GXColor4u8(0, 0, 255, 0);
        GXPosition3f32(1.0f + tail.x, tail.y, tail.z);
        GXColor4u8(255, 255, 255, 128);
        GXPosition3f32(tail.x - 1.0f, tail.y, tail.z);
        GXColor4u8(255, 255, 255, 128);
        GXEnd();
        if (tail.y < 0.0f && drop->pos.y > 0.0f) {
            float t = -tail.y / (drop->pos.y - tail.y);
            Vec hit;
            hit.x = tail.x + t * (drop->pos.x - tail.x);
            hit.y = 1.0f;
            hit.z = tail.z + t * (drop->pos.z - tail.z);
            float radius = -tail.y / 3.5f;
            int alpha = 192.0f + 2.0f * tail.y;
            if (alpha < 0) {
                alpha = 0;
            }
            GXBegin(GX_TRIANGLEFAN, GX_VTXFMT0, CIRCLE_DIV + 2);
            GXPosition3f32(hit.x, hit.y, hit.z);
            GXColor4u8(0, 0, 0, 0);
            for (int j = 0; j < CIRCLE_DIV + 1; j++) {
                GXPosition3f32(hit.x + m_circle[j].x * radius, hit.y, hit.z + m_circle[j].z * radius);
                GXColor4u8(255, 255, 255, alpha);
            }
            GXEnd();
        }
    }
}

TLinkList<CRope> CRope::list;

CRope::CRope() : m_model(Hook)
{
    insertBack(&list);
    m_model.setHookData(this);
    m_model.setLayer(1);
    m_top.x = m_top.y = m_top.z = 0.0f;
    m_end.x = m_end.y = m_end.z = 0.0f;
}

CRope::~CRope() {}

void CRope::Hook(HU3D_MODEL *modelP, Mtx *mtx)
{
    ((CRope *)modelP->hookData)->draw(mtx);
}

void CRope::DeleteAll()
{
    while (!list.isEmpty()) {
        CRope *item = list.last();
        delete item;
    }
}

void CRope::UpdateAll()
{
    TLinkList<CRope>::execSafe(&list, Update);
}

void CRope::Update(CRope *item)
{
    item->update();
}

void CRope::update() {}

/* a square prism from the top to the end */
void CRope::draw(Mtx *mtx)
{
    GXLoadPosMtxImm(*mtx, GX_PNMTX0);
    GXSetNumTevStages(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetNumChans(1);
    GXSetNumTexGens(0);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
    GXSetCullMode(GX_CULL_NONE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXSetZMode(GX_TRUE, GX_LESS, GX_FALSE);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, 10);
    GXPosition3f32(m_top.x - 3.0f, m_top.y, m_top.z - 3.0f);
    GXColor4u8(128, 128, 128, 255);
    GXPosition3f32(m_end.x - 3.0f, m_end.y, m_end.z - 3.0f);
    GXColor4u8(128, 128, 128, 255);
    GXPosition3f32(3.0f + m_top.x, m_top.y, m_top.z - 3.0f);
    GXColor4u8(128, 128, 128, 255);
    GXPosition3f32(3.0f + m_end.x, m_end.y, m_end.z - 3.0f);
    GXColor4u8(128, 128, 128, 255);
    GXPosition3f32(3.0f + m_top.x, m_top.y, 3.0f + m_top.z);
    GXColor4u8(128, 128, 128, 255);
    GXPosition3f32(3.0f + m_end.x, m_end.y, 3.0f + m_end.z);
    GXColor4u8(128, 128, 128, 255);
    GXPosition3f32(m_top.x - 3.0f, m_top.y, 3.0f + m_top.z);
    GXColor4u8(128, 128, 128, 255);
    GXPosition3f32(m_end.x - 3.0f, m_end.y, 3.0f + m_end.z);
    GXColor4u8(128, 128, 128, 255);
    GXPosition3f32(m_top.x - 3.0f, m_top.y, m_top.z - 3.0f);
    GXColor4u8(128, 128, 128, 255);
    GXPosition3f32(m_end.x - 3.0f, m_end.y, m_end.z - 3.0f);
    GXColor4u8(128, 128, 128, 255);
    GXEnd();
}

TLinkList<CNotice> CNotice::list;

CNotice::CNotice() : m_model(Hook), m_time(0)
{
    insertBack(&list);
    m_model.setHookData(this);
    m_model.setLayer(4);
}

CNotice::~CNotice() {}

void CNotice::Hook(HU3D_MODEL *modelP, Mtx *mtx)
{
    CNotice *item = (CNotice *)modelP->hookData;
    if (item->m_time > 0) {
        item->draw(mtx);
    }
}

void CNotice::DeleteAll()
{
    while (!list.isEmpty()) {
        CNotice *item = list.last();
        delete item;
    }
}

void CNotice::UpdateAll()
{
    TLinkList<CNotice>::execSafe(&list, Update);
}

void CNotice::Update(CNotice *item)
{
    item->update();
}

void CNotice::show()
{
    if (m_time == 0) {
        m_phase = 0;
    }
    m_time = 10;
}

void CNotice::update()
{
    m_alpha = 0;
    if (m_time > 0) {
        m_time--;
        m_alpha = m_time * 32;
        if (m_alpha > 255) {
            m_alpha = 255;
        }
    }
    m_phase--;
}

static const GXColor s_noticeColor = { 0, 0, 0, 0 };
static const GXVtxDescList s_noticeDesc[] = {
    { GX_VA_POS, GX_DIRECT },
    { GX_VA_TEX0, GX_DIRECT },
    { GX_VA_NULL, GX_NONE },
};
static const GXVtxAttrFmtList s_noticeFmt[] = {
    { GX_VA_POS, GX_POS_XYZ, GX_F32, 0 },
    { GX_VA_TEX0, GX_TEX_ST, GX_F32, 0 },
    { GX_VA_NULL, GX_POS_XY, GX_U8, 0 },
};

void CNotice::draw(Mtx *mtx)
{
    Mtx inv;
    Mtx m;
    PSMTXInverse(*mtx, inv);
    inv[0][3] = inv[1][3] = inv[2][3] = 0.0f;
    PSMTXTrans(m, m_pos.x, m_pos.y, m_pos.z);
    PSMTXConcat(*mtx, m, m);
    PSMTXConcat(m, inv, m);
    GXLoadPosMtxImm(m, GX_PNMTX0);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    ANIMDATA *anim = CWater::GetAnim(3);
    HuSprTexLoad(anim, 0, GX_TEXMAP0, GX_CLAMP, GX_CLAMP, GX_LINEAR);
    GXLoadTexMtxImm(IdentityMtx(m), GX_TEXMTX0, GX_MTX2x4);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX0, GX_FALSE, GX_PTIDENTITY);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_TEXC);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_TEXA, GX_CA_A0, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetCullMode(GX_CULL_NONE);
    GXSetColorUpdate(GX_TRUE);
    GXSetAlphaUpdate(GX_FALSE);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    GXSetAlphaCompare(GX_GREATER, 0, GX_AOP_AND, GX_LEQUAL, 255);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    GXColor color = s_noticeColor;
    color.a = m_alpha;
    GXSetTevColor(GX_TEVREG0, color);
    GXClearVtxDesc();
    GXSetVtxDescv((GXVtxDescList *)s_noticeDesc);
    GXSetVtxAttrFmtv(GX_VTXFMT0, (GXVtxAttrFmtList *)s_noticeFmt);
    float size = 70 + (m_phase & 7) * 3;
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(-size, -size, 0.0f);
    GXTexCoord2f32(0.0f, 1.0f);
    GXPosition3f32(size, -size, 0.0f);
    GXTexCoord2f32(1.0f, 1.0f);
    GXPosition3f32(size, size, 0.0f);
    GXTexCoord2f32(1.0f, 0.0f);
    GXPosition3f32(-size, size, 0.0f);
    GXTexCoord2f32(0.0f, 0.0f);
    GXEnd();
}

} // namespace m611
