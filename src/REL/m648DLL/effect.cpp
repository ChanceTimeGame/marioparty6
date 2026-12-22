#include "REL/m648DLL/effect.h"
#include "REL/m648DLL/random.h"

namespace m648 {

enum { RING_DIV = 32 };

/* the ring's outer and inner circles */
static Vec s_ringOut[RING_DIV + 1];
static Vec s_ringIn[RING_DIV + 1];

TLinkList<CSpark> CSpark::list;
TLinkList<CStar> CStar::list;
TLinkList<CRing> CRing::list;

/* CSpark's and CStar's textures */
static const unsigned int s_animData[CEffect::NUMBEROF_ANIM] = { 0x460019, 0x46001B };

CEffect::CEffect()
{
    for (int i = 0; i < NUMBEROF_ANIM; i++) {
        m_anim[i] = HuSprAnimRead(HuDataSelHeapReadNum(s_animData[i], HU_MEMNUM_OVL, HEAP_MODEL));
        HuSprAnimLock(m_anim[i]);
    }
    for (int i = 0; i < RING_DIV + 1; i++) {
        float angle = 360.0f * ((i & (RING_DIV - 1)) / 32.0f) - 180.0f;
        angle += 90.0f;
        if (angle > 180.0f) {
            angle -= 360.0f;
        }
        float rad = M_PI * angle / 180.0;
        s_ringIn[i].x = 0.7 * cos(rad);
        s_ringIn[i].y = 0.7 * sin(rad);
        s_ringIn[i].z = 0.0f;
        s_ringOut[i].x = cos(rad);
        s_ringOut[i].y = sin(rad);
        s_ringOut[i].z = 0.0f;
    }
}

CEffect::~CEffect()
{
    CSpark::DeleteAll();
    CStar::DeleteAll();
    CRing::DeleteAll();
    for (int i = 0; i < NUMBEROF_ANIM; i++) {
        HuSprAnimKill(m_anim[i]);
    }
}

ANIMDATA *CEffect::GetAnim(int no)
{
    return getInstance()->m_anim[no];
}

void CEffect::on_new_mode(int mode)
{
    m_execFlags &= ~(1 << mode);
}

void CEffect::on_update()
{
    CSpark::UpdateAll();
    CStar::UpdateAll();
    CRing::UpdateAll();
}

CSpark::CSpark(Vec *pos)
{
    insertBack(&list);
    ANIMDATA *anim = CEffect::GetAnim(0);
    m_model = Hu3DParticleCreate(anim, 1);
    Hu3DModelPosSetV(m_model, pos);
    Hu3DModelLayerSet(m_model, 5);
    Hu3DParticleScaleSet(m_model, 100.0f);
    Hu3DParticleHookSet(m_model, Hook);
    Hu3DParticleTPLvlSet(m_model, 0.0f);
    Hu3DParticleBlendModeSet(m_model, 0);
    m_unk0C = 0;
}

CSpark::~CSpark()
{
    Hu3DModelKill(m_model);
}

void CSpark::DeleteAll()
{
    while (!list.isEmpty()) {
        CSpark *spark = list.last();
        delete spark;
    }
}

void CSpark::UpdateAll()
{
    TLinkList<CSpark>::exec(&list, Update);
}

/* deletes the spark once its hook has marked the particle as finished */
void CSpark::Update(CSpark *spark)
{
    HU3D_PARTICLE *particle = (HU3D_PARTICLE *)Hu3DData[spark->m_model].hookData;
    if (particle->dataCnt < 0) {
        delete spark;
    }
}

void CSpark::Hook(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx)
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
    DCStoreRangeNoSync(particle->data, particle->maxCnt * sizeof(HU3D_PARTICLE_DATA));
}

CStar::CStar(Vec *pos)
{
    insertBack(&list);
    ANIMDATA *anim = CEffect::GetAnim(1);
    m_model = Hu3DParticleCreate(anim, 8);
    Hu3DModelPosSetV(m_model, pos);
    Hu3DModelLayerSet(m_model, 5);
    Hu3DParticleScaleSet(m_model, 40.0f);
    Hu3DParticleHookSet(m_model, Hook);
    Hu3DParticleTPLvlSet(m_model, 0.0f);
    Hu3DParticleBlendModeSet(m_model, 0);
    m_unk0C = 0;
}

CStar::~CStar()
{
    Hu3DModelKill(m_model);
}

void CStar::DeleteAll()
{
    while (!list.isEmpty()) {
        CStar *star = list.last();
        delete star;
    }
}

void CStar::UpdateAll()
{
    TLinkList<CStar>::exec(&list, Update);
}

void CStar::Update(CStar *star)
{
    HU3D_PARTICLE *particle = (HU3D_PARTICLE *)Hu3DData[star->m_model].hookData;
    if (particle->dataCnt < 0) {
        delete star;
    }
}

static const GXColor s_starColor[8] = {
    { 255, 255, 255, 255 },
    { 255, 255, 192, 255 },
    { 255, 192, 255, 255 },
    { 255, 192, 192, 255 },
    { 192, 255, 255, 255 },
    { 192, 255, 192, 255 },
    { 192, 192, 255, 255 },
    { 255, 255, 255, 255 },
};

void CStar::Hook(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx)
{
    HU3D_PARTICLE_DATA *end = &particle->data[particle->maxCnt];
    if (particle->count == 0) {
        for (HU3D_PARTICLE_DATA *data = particle->data; data != end; data++) {
            data->vel.x = 2.5f * CRandom::frandom(-1.0f, 1.0f);
            data->vel.y = 2.5f * CRandom::frandom(-1.0f, 1.0f);
            data->vel.z = CRandom::frandom(0.0f, 4.0f);
            data->pos.x = data->pos.y = data->pos.z = 0.0f;
            GXColor *color = (GXColor *)&s_starColor[CRandom::irandom() & 7];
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
    DCStoreRangeNoSync(particle->data, particle->maxCnt * sizeof(HU3D_PARTICLE_DATA));
}

CRing::CRing(Vec *pos) : m_model(Hook), m_pos(*pos)
{
    insertBack(&list);
    m_model.setHookData(this);
    m_model.setLayer(5);
    m_time = MAX_TIME;
}

CRing::~CRing() {}

void CRing::Hook(HU3D_MODEL *modelP, Mtx *mtx)
{
    CRing *ring = (CRing *)modelP->hookData;
    ring->draw(mtx);
}

void CRing::DeleteAll()
{
    while (!list.isEmpty()) {
        CRing *ring = list.last();
        delete ring;
    }
}

void CRing::UpdateAll()
{
    TLinkList<CRing>::execSafe(&list, Update);
}

void CRing::Update(CRing *ring)
{
    ring->update();
}

void CRing::update()
{
    m_time--;
    if (m_time < 0) {
        delete this;
    }
}

/* a flat ring that faces the camera; it fades from the outside in */
void CRing::draw(Mtx *mtx)
{
    Mtx inv;
    Mtx m;
    PSMTXInverse(*mtx, inv);
    inv[0][3] = inv[1][3] = inv[2][3] = 0.0f;
    PSMTXTrans(m, m_pos.x, m_pos.y, m_pos.z);
    PSMTXConcat(*mtx, m, m);
    PSMTXConcat(m, inv, m);
    GXLoadPosMtxImm(m, GX_PNMTX0);
    GXSetNumTevStages(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetNumChans(1);
    GXSetNumTexGens(0);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
    GXSetCullMode(GX_CULL_NONE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    int alpha = m_time * 4;
    float radius = 1.5f * (16 - m_time);
    GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, (RING_DIV + 1) * 2);
    for (int i = 0; i < RING_DIV + 1; i++) {
        GXPosition3f32(radius * s_ringOut[i].x, radius * s_ringOut[i].y, 0.0f);
        GXColor4u8(255, 255, 255, alpha);
        GXPosition3f32(radius * s_ringIn[i].x, radius * s_ringIn[i].y, 0.0f);
        GXColor4u8(0, 255, 255, 0);
    }
    GXEnd();
}

} // namespace m648
