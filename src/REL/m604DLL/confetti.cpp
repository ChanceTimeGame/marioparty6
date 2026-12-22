/* confetti.cpp -- confetti, trails, fireworks and the sky. The file name is ours: retail has no Id string here. */
#include "REL/m604DLL/confetti.h"
#include "REL/m604DLL/camera_obj.h"

extern "C" {
#include "game/frand.h"
/* its prototype is commented out in game/sprite.h */
void HuSprTexLoad(ANIMDATA *anim, s16 bmpNo, s16 texMapId, GXTexWrapMode wrapS, GXTexWrapMode wrapT, GXTexFilter filter);
}

#define ABS(x) (((x) < 0) ? -(x) : (x))
/* 0 to 1, -1 to 1 */
#define RND() ((1.0f / 65536) * (frand() & 0xFFFF))
#define RND2() ((1.0f / 32768) * ((frand() & 0xFFFF) - 32768.0f))
#define DEG2RAD ((float)(M_PI / 180.0))

namespace m604 {

static inline void SetVec(Vec *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void ScaleVec(Vec *v, float scale)
{
    PSVECScale(v, v, scale);
}

static const s16 s_cameraBit[4] = { 1, 2, 4, 8 };

void CConfetti::Hook(HU3D_MODEL *modelP, HU3D_PARTICLE *particleP, Mtx mtx)
{
    CConfetti *self = (CConfetti *)particleP->work;
    self->updateParticle(mtx);
}

CConfetti::CConfetti(Vec *pos, int cameraBit) : m_dispF(false), m_stopF(false)
{
    m_anim = HuSprAnimRead(HuDataSelHeapReadNum(0x3F001A, HU_MEMNUM_OVL, HEAP_MODEL));
    HuSprAnimLock(m_anim);
    HU3D_MODELID id = Hu3DParticleCreate(m_anim, 32);
    m_particle = (HU3D_PARTICLE *)Hu3DData[(int)id].hookData;
    m_particle->work = this;
    Hu3DParticleHookSet((int)id, Hook);
    Hu3DParticleColSet((int)id, 255, 255, 255);
    Hu3DParticleTPLvlSet((int)id, 0.0f);
    Hu3DParticleBlendModeSet((int)id, HU3D_PARTICLE_BLEND_ADDCOL);
    Hu3DParticleHookSet((int)id, Hook);
    Hu3DModelLayerSet((int)id, 5);
    Hu3DModelCameraSet((int)id, cameraBit);
    Hu3DModelPosSet((int)id, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet((int)id, 0.0f, 0.0f, 0.0f);
    m_pos = *pos;
    m_vel.x = 0.0f;
    m_vel.y = 0.0f;
    m_vel.z = 0.0f;
    m_model = (int)id;
}

CConfetti::~CConfetti()
{
    m_particle->work = 0;
    Hu3DModelKill(m_model);
    HuSprAnimKill(m_anim);
}

void CConfetti::initParticle(HU3D_PARTICLE_DATA *data)
{
    data->time = 0;
    data->parManId = (frand() & 15) + 4;
    data->pos.x = m_pos.x + 50.0f * RND2();
    data->pos.y = m_pos.y;
    data->pos.z = m_pos.z + 50.0f * RND2();
    data->scale = 100.0f * (0.2f + 0.2f * RND());
    data->zRot = DEG2RAD * (360.0f * RND());
    u32 rgb = frand();
    data->color.r = rgb & 0xFF;
    data->color.g = (rgb >> 8) & 0xFF;
    data->color.b = (rgb >> 16) & 0xFF;
    data->color.a = 0;
}

/* time: 0 fades in, 1 fades out, 255 dead */
void CConfetti::updateParticle(Mtx mtx)
{
    if (m_dispF) {
        HU3D_MODEL *modelP = &Hu3DData[m_model]; /* unused */
        HU3D_PARTICLE *particleP = m_particle;
        bool endF = true;
        int i;
        HU3D_PARTICLE_DATA *data;
        for (i = 0, data = particleP->data; i < particleP->maxCnt; i++, data++) {
            if (data->time == 255) {
                if (m_stopF) {
                    continue;
                }
                initParticle(data);
            }
            if (data->time == 0) {
                data->color.a += 16;
                if (data->color.a > 238) {
                    data->color.a = 255;
                    data->time++;
                }
            } else {
                data->color.a -= data->parManId;
                if (data->color.a < 20) {
                    data->color.a = 0;
                    data->time = 255;
                }
            }
            data->zRot += DEG2RAD;
            data->pos.y -= 100.0 / 60.0;
            endF = false;
        }
        if (endF == true) {
            m_stopF = true;
            Hu3DModelAttrSet(m_model, HU3D_ATTR_DISPOFF);
        }
    }
}

void CConfetti::start(Vec *pos)
{
    m_pos = *pos;
    m_dispF = true;
    m_stopF = false;
    Hu3DModelAttrReset(m_model, HU3D_ATTR_DISPOFF);
}

void CConfetti::setVel(Vec *vel)
{
    m_vel = *vel;
}

void CConfetti::initAll()
{
    HU3D_PARTICLE *particleP = m_particle;
    HU3D_PARTICLE_DATA *data = particleP->data;
    m_dispF = true;
    m_stopF = false;
    for (int i = 0; i < particleP->maxCnt; i++, data++) {
        initParticle(data);
    }
}

void CConfetti::stop()
{
    m_stopF = true;
}

void CTrail::Hook(HU3D_MODEL *modelP, Mtx *mtx)
{
    CTrail *self = (CTrail *)modelP->hookData;
    self->draw(mtx);
}

CTrail::CTrail(Vec *pos, int cameraBit) : m_num(0), m_alpha(0), m_dispF(false)
{
    HU3D_MODELID id = Hu3DHookFuncCreate(Hook);
    HU3D_MODEL *modelP = &Hu3DData[(int)id];
    modelP->hookData = this;
    m_model = (int)id;
    m_anim = HuSprAnimRead(HuDataSelHeapReadNum(0x3F0035, HU_MEMNUM_OVL, HEAP_MODEL));
    HuSprAnimLock(m_anim);
    Hu3DModelLayerSet((int)id, 5);
    Hu3DModelCameraSet((int)id, cameraBit);
    Hu3DModelPosSet((int)id, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet((int)id, 0.0f, 0.0f, 0.0f);
    m_pos.x = 0.0f;
    m_pos.y = 0.0f;
    m_pos.z = 0.0f;
    m_rot.x = 0.0f;
    m_rot.y = 0.0f;
    m_rot.z = 0.0f;
    m_scale.x = m_scale.y = m_scale.z = 1.0f;
    initPoint();
}

CTrail::~CTrail()
{
    Hu3DModelKill(m_model);
    HuSprAnimKill(m_anim);
}

void CTrail::on_new_mode(int mode)
{
    m_execFlags &= ~(1 << mode);
}

void CTrail::on_update()
{
    if (m_dispF) {
        m_alpha -= 2;
        if (m_alpha <= 0) {
            m_alpha = 0;
            m_num = 0;
            m_dispF = false;
        }
    }
}

void CTrail::draw(Mtx *mtx)
{
    Mtx m;
    Mtx rot;
    Vec pos = m_pos;

    PSMTXRotRad(rot, 'y', DEG2RAD * m_rot.y);
    PSMTXTrans(m, pos.x, pos.y, pos.z);
    PSMTXConcat(m, rot, m);
    PSMTXConcat(*mtx, m, m);
    GXLoadPosMtxImm(m, GX_PNMTX0);
    HuSprTexLoad(m_anim, 0, GX_TEXMAP0, GX_CLAMP, GX_CLAMP, GX_LINEAR);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_ONE, GX_LO_NOOP);
    GXSetZCompLoc(GX_TRUE);
    GXSetAlphaUpdate(GX_TRUE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_OR, GX_ALWAYS, 0);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_CLAMP, GX_AF_NONE);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_TEXC, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_RASA, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXSetCullMode(GX_CULL_NONE);
    drawEdge();
}

void CTrail::initPoint()
{
    Vec *p = m_point;
    for (int i = 0; i < NUM_POINT; i++, p++) {
        SetVec(p, 0.0f, 0.0f, 0.0f);
        for (int j = 0; j < 2; j++) {
            SetVec(&m_edge[i][j], 0.0f, 0.0f, 0.0f);
        }
    }
}

void CTrail::start(Vec *pos)
{
    Vec *p = m_point;
    for (int i = 0; i < NUM_POINT; i++, p++) {
        *p = *pos;
    }
    m_dispF = true;
    m_num = 0;
    m_alpha = 255;
}

/* the two edges of the ribbon, 30 to each side of every point; retail also writes the next point's pair, and for
 * the last point (m_num is at most 15) that pair is still inside the array */
void CTrail::calcEdge()
{
    int i, j;
    for (i = 0, j = 1; i < m_num; i++, j++) {
        int a = i & (NUM_POINT - 1);
        int b = j & (NUM_POINT - 1);
        Vec p0;
        Vec p1;
        Vec dir;
        Vec side;
        Vec left;
        Vec right;
        p0 = m_point[a];
        p1 = m_point[b];
        PSVECSubtract(&p0, &p1, &dir);
        side.x = dir.y;
        side.y = -dir.x;
        side.z = 0.0f;
        if ((0.0f == side.x && 0.0f == side.y) || i == NUM_POINT - 1) {
            SetVec(&side, 0.0f, 1.0f, 0.0f);
        }
        PSVECNormalize(&side, &side);
        left = right = side;
        ScaleVec(&left, 1800 * (1.0f / 60));
        ScaleVec(&right, -1800 * (1.0f / 60));
        PSVECAdd(&left, &p0, &left);
        PSVECAdd(&right, &p0, &right);
        m_edge[i][0] = m_edge[j][0] = left;
        m_edge[i][1] = m_edge[j][1] = right;
    }
}

/* the newest end is the most opaque; the last ten points fade out too */
void CTrail::drawEdge()
{
    if (!m_dispF) {
        return;
    }
    if (m_num < 2) {
        return;
    }
    if (m_alpha == 0) {
        return;
    }
    calcEdge();
    int last = m_num - 1;
    float step = 256 / m_num;
    GXBegin(GX_QUADS, GX_VTXFMT0, (m_num - 2) * 4);
    int i, j;
    for (i = 0, j = 1; i < m_num - 2; i++, j++) {
        Vec v0;
        Vec v1;
        Vec v2;
        Vec v3;
        v0 = m_edge[i][0];
        v1 = m_edge[i][1];
        v2 = m_edge[j][0];
        v3 = m_edge[j][1];
        int alpha0 = m_alpha - step * (last - i);
        if (alpha0 < 0) {
            alpha0 = 0;
        }
        int alpha1 = m_alpha - step * (last - j);
        if (alpha1 < 0) {
            alpha1 = 0;
        }
        float rate0 = 0.1f * (m_num - 3 - i);
        if (rate0 > 1.0f) {
            rate0 = 1.0f;
        }
        float rate1 = 0.1f * (m_num - 2 - j);
        if (rate1 > 1.0f) {
            rate1 = 1.0f;
        }
        alpha0 *= rate0;
        alpha1 *= rate1;
        GXPosition3f32(v0.x, v0.y, v0.z);
        GXColor4u8(255, 255, 255, alpha0);
        GXTexCoord2f32(0.0f, 1.0f);
        GXPosition3f32(v2.x, v2.y, v2.z);
        GXColor4u8(255, 255, 255, alpha1);
        GXTexCoord2f32(0.0f, 0.0f);
        GXPosition3f32(v3.x, v3.y, v3.z);
        GXColor4u8(255, 255, 255, alpha1);
        GXTexCoord2f32(1.0f, 0.0f);
        GXPosition3f32(v1.x, v1.y, v1.z);
        GXColor4u8(255, 255, 255, alpha0);
        GXTexCoord2f32(1.0f, 1.0f);
    }
}

void CTrail::addPoint(Vec *pos)
{
    if (m_num <= NUM_POINT - 2) {
        m_point[m_num] = *pos;
        m_point[m_num + 1] = *pos;
        m_num++;
    }
}

void CFirework::Hook(HU3D_MODEL *modelP, HU3D_PARTICLE *particleP, Mtx mtx)
{
    CFirework *self = (CFirework *)particleP->work;
    self->updateParticle(mtx);
}

static const HuVec2f s_fireworkRot[5] = {
    { 0.0f, 0.0f }, { 45.0f, 45.0f }, { 45.0f, -45.0f }, { -45.0f, -45.0f }, { -45.0f, 45.0f },
};

CFirework::CFirework(Vec *pos, int color, int no)
    : m_pos(*pos), m_basePos(*pos), m_color(color), m_endF(false), m_no(no)
{
    CFireworkMgr *mgr = CFireworkMgr::getInstance();
    HU3D_MODELID id = Hu3DParticleCreate(mgr->getAnim(), 64);
    m_particle = (HU3D_PARTICLE *)Hu3DData[(int)id].hookData;
    m_particle->work = this;
    Hu3DParticleHookSet((int)id, Hook);
    Hu3DParticleColSet((int)id, 255, 255, 255);
    Hu3DParticleTPLvlSet((int)id, 0.0f);
    Hu3DParticleBlendModeSet((int)id, HU3D_PARTICLE_BLEND_ADDCOL);
    Hu3DParticleHookSet((int)id, Hook);
    Hu3DModelLayerSet((int)id, 5);
    Hu3DModelCameraSet((int)id, s_cameraBit[no]);
    Hu3DModelPosSet((int)id, 0.0f, 0.0f, 0.0f);
    int rot = ABS(frand() % 5);
    Hu3DModelRotSet((int)id, 0.0f, s_fireworkRot[rot].x, s_fireworkRot[rot].y);
    m_model = (int)id;
    int i = 0;
    HU3D_PARTICLE_DATA *data = m_particle->data;
    for (; i < m_particle->maxCnt; i++, data++) {
        initParticle(data, i, m_particle->maxCnt);
    }
}

CFirework::~CFirework()
{
    m_particle->work = 0;
    Hu3DModelKill(m_model);
}

void CFirework::on_new_mode(int mode)
{
    m_execFlags &= ~(1 << mode);
}

void CFirework::on_update()
{
    CCameraObj *camera = CCameraObj::getInstance();
    Vec pos = camera->getPos(m_no);
    m_pos.y = m_basePos.y + 0.8f * pos.y;
    m_pos.x = m_basePos.x + pos.x;
    Hu3DModelPosSet(m_model, m_pos.x, m_pos.y, m_pos.z);
    if (m_endF) {
        delete this;
    }
}

static const Vec s_fireworkColor[4] = {
    { 1.0f, 0.7f, 0.7f }, { 0.7f, 1.0f, 0.7f }, { 0.7f, 0.7f, 1.0f }, { 1.0f, 1.0f, 1.0f },
};

/* four rings of 16, each slower than the next and turned by 10 degrees */
void CFirework::initParticle(HU3D_PARTICLE_DATA *data, int idx, int num)
{
    int ring = idx >> 4;
    data->time = 0;
    data->parManId = (frand() & 7) + 2;
    data->pos.x = 0.0f;
    data->pos.y = 0.0f;
    data->pos.z = 0.0f;
    data->scale = 2.5f * (100.0f * (0.1f + 0.2f * RND()));
    data->zRot = DEG2RAD * (360.0f * RND());
    float speed = 0.5f * ((0.5f + (idx * 2 / 16) / 4.0f) / 2.0f);
    float angle = DEG2RAD * (10.0f * ring + (360.0f * idx) / (num / 4.0f));
    data->vel.x = speed * (28 * 980.665 / (60 * 60) * sin(angle));
    data->vel.y = speed * (28 * 980.665 / (60 * 60) * cos(angle));
    data->vel.z = 0.0f;
    u32 rgb = frand();
    data->color.r = rgb & 0xFF;
    data->color.g = (rgb >> 8) & 0xFF;
    data->color.b = (rgb >> 16) & 0xFF;
    data->color.a = 0;
    int color = m_color;
    data->color.r *= s_fireworkColor[color].x;
    data->color.g *= s_fireworkColor[color].y;
    data->color.b *= s_fireworkColor[color].z;
}

void CFirework::updateParticle(Mtx mtx)
{
    HU3D_MODEL *modelP = &Hu3DData[m_model]; /* unused */
    HU3D_PARTICLE *particleP = m_particle;
    m_endF = true;
    int i = 0;
    HU3D_PARTICLE_DATA *data = particleP->data;
    for (; i < particleP->maxCnt; i++, data++) {
        if (data->time == 255) {
            continue;
        }
        switch (data->time) {
            case 0:
                data->color.a += 16;
                if (data->color.a < 235) {
                    break;
                }
                data->color.a = 255;
                data->time++;
            case 1:
                data->color.a -= data->parManId;
                if (data->color.a <= 20) {
                    data->color.a = 0;
                    data->time = 255;
                }
                break;
        }
        data->zRot += DEG2RAD;
        PSVECScale(&data->vel, &data->vel, 0.99f);
        PSVECAdd(&data->pos, &data->vel, &data->pos);
        m_endF = false;
    }
}

CFireworkMgr::CFireworkMgr() : m_state(0), m_wait(0), m_timer(0), m_time(0.0f)
{
    m_anim = HuSprAnimRead(HuDataSelHeapReadNum(0x3F001A, HU_MEMNUM_OVL, HEAP_MODEL));
    HuSprAnimLock(m_anim);
}

CFireworkMgr::~CFireworkMgr()
{
    HuSprAnimKill(m_anim);
}

void CFireworkMgr::on_new_mode(int mode)
{
    m_execFlags &= ~(1 << mode);
}

void CFireworkMgr::on_update()
{
    CCameraObj *camera = CCameraObj::getInstance();
    for (int i = 0; i < 4; i++) {
        Vec cameraPos = camera->getPos(i);
        if (cameraPos.y > 15000.0f) {
            switch (m_state) {
                case 0:
                    m_wait = ABS(frand() % 35) + 40;
                    m_timer = 0;
                    m_state++;
                case 1:
                    m_timer++;
                    if (m_timer >= m_wait) {
                        Vec pos;
                        pos.x = 100.0f * (3.0f * RND2());
                        pos.y = 4000.0f + 100.0f * (3.0f * RND2());
                        pos.z = -2000.0f + 100.0f * (4.0f * RND2());
                        new CFirework(&pos, frand() & 3, i);
                        m_state = 0;
                    }
                    break;
            }
        }
    }
    m_timer++;
    m_time += 1.0 / 60.0;
    if (m_time < 5.0f) {
        return;
    }
    delete this;
}

void CSky::Hook(HU3D_MODEL *modelP, Mtx *mtx)
{
    CSky *self = (CSky *)modelP->hookData;
    self->draw(mtx);
}

CSky::CSky(int no) : m_no(no)
{
    HU3D_MODELID id = Hu3DHookFuncCreate(Hook);
    Hu3DModelLayerSet((int)id, 0);
    Hu3DModelCameraSet((int)id, s_cameraBit[no]);
    HU3D_MODEL *modelP = &Hu3DData[(int)id];
    modelP->hookData = this;
    m_model = (int)id;
    m_pos.x = 0.0f;
    m_pos.y = 0.0f;
    m_pos.z = 0.0f;
    m_pos.z = -4000.0f;
    m_mgTime = GWMgTimeGet();
}

CSky::~CSky()
{
    Hu3DModelKill(m_model);
}

void CSky::on_new_mode(int mode)
{
    m_execFlags &= ~(1 << mode);
}

void CSky::on_update()
{
    CCameraObj *camera = CCameraObj::getInstance();
    m_pos = camera->getPos(m_no);
    m_pos.y = 0.75f * m_pos.y;
    m_pos.z = -4000.0f;
    if (m_pos.y > 15000.0f) {
        m_pos.y = 15000.0f;
    }
}

/* day, night */
static const GXColor s_skyTop[2] = { { 0, 0, 204, 0 }, { 0, 0, 86, 0 } };
static const GXColor s_skyBottom[2] = { { 101, 255, 229, 0 }, { 0, 159, 112, 0 } };

void CSky::draw(Mtx *mtx)
{
    Mtx m;
    Vec pos = m_pos;

    PSMTXTrans(m, pos.x, pos.y, pos.z);
    PSMTXConcat(*mtx, m, m);
    GXLoadPosMtxImm(m, GX_PNMTX0);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    GXSetZCompLoc(GX_TRUE);
    GXSetAlphaUpdate(GX_TRUE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_OR, GX_ALWAYS, 0);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_CLAMP, GX_AF_NONE);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_RASC, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_RASA, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetCullMode(GX_CULL_NONE);
    int mgTime = m_mgTime;
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(-2500.0f, 10000.0f, 0.0f);
    GXColor4u8(s_skyTop[mgTime].r, s_skyTop[mgTime].g, s_skyTop[mgTime].b, 255);
    GXPosition3f32(2500.0f, 10000.0f, 0.0f);
    GXColor4u8(s_skyTop[mgTime].r, s_skyTop[mgTime].g, s_skyTop[mgTime].b, 255);
    GXPosition3f32(2500.0f, -2500.0f, 0.0f);
    GXColor4u8(s_skyBottom[mgTime].r, s_skyBottom[mgTime].g, s_skyBottom[mgTime].b, 255);
    GXPosition3f32(-2500.0f, -2500.0f, 0.0f);
    GXColor4u8(s_skyBottom[mgTime].r, s_skyBottom[mgTime].g, s_skyBottom[mgTime].b, 255);
}

} // namespace m604
