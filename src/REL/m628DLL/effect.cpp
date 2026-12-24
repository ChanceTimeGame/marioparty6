/* effect.cpp -- the parts of the light. The file name is ours: retail has no Id string here. */
/* declared before <vector>, which puts its members before vector's at the end of the file */
template <class F>
class CEventFunc;

#include "REL/m628DLL/effect.h"
#include "REL/m628DLL/event_func.h"
#include "REL/m628DLL/random.h"
#include "REL/m628DLL/sound3d.h"
#include "REL/m628DLL/util.h"

extern "C" void HuSprTexLoad(ANIMDATA *anim, s16 bmpNo, s16 texMapId, GXTexWrapMode wrapS, GXTexWrapMode wrapT, GXTexFilter filter);

namespace m628 {

#define FRAME_TIME (1.0 / 60.0)

/* cm per second squared, and per frame squared; neither is used here */
static float s_gravity = 980.665f;
static float s_gravityFrame = FRAME_TIME * (FRAME_TIME * s_gravity);

CSceneCopy::CSceneCopy()
{
    setLayer(5);
    GXInitTexObj(&m_texObj, m_tex, WIDTH, HEIGHT, GX_TF_RGB565, GX_CLAMP, GX_CLAMP, GX_FALSE);
    GXInitTexObjLOD(&m_texObj, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
}

CSceneCopy::~CSceneCopy()
{
    GXSetNumIndStages(0);
    GXSetTevDirect(GX_TEVSTAGE0);
    GXSetTevDirect(GX_TEVSTAGE1);
    GXSetTevDirect(GX_TEVSTAGE2);
    GXSetTexCoordScaleManually(GX_TEXCOORD0, GX_FALSE, 0, 0);
    GXSetTexCoordScaleManually(GX_TEXCOORD1, GX_FALSE, 0, 0);
    GXSetTexCoordScaleManually(GX_TEXCOORD2, GX_FALSE, 0, 0);
}

void CSceneCopy::on_update() {}

void CSceneCopy::draw(Mtx *mtx)
{
    GXLoadPosMtxImm(*mtx, GX_PNMTX0);
    HU3D_CAMERA *camera = &Hu3DCamera[0];
    GXSetNumTexGens(1);
    Mtx m;
    Mtx proj;
    C_MTXLightPerspective(proj, camera->fov, camera->aspect, 0.5f, -0.5f, 0.5f, 0.5f);
    PSMTXConcat(proj, *mtx, m);
    GXLoadTexMtxImm(m, GX_TEXMTX0, GX_MTX3x4);
    GXSetTexCoordGen(GX_TEXCOORD0, GX_TG_MTX3x4, GX_TG_POS, GX_TEXMTX0);
    GXSetTexCopySrc(0, 0, WIDTH, HEIGHT);
    GXSetTexCopyDst(WIDTH, HEIGHT, GX_TF_RGB565, GX_FALSE);
    GXCopyTex(m_tex, GX_FALSE);
}

CBolt::CBolt() : m_hit(MeterToCm(0.3f), MeterToCm(12.0f)), m_event(0)
{
    PSMTXIdentity(m_mtx);
    m_hit.m_mtx = &m_mtx;
    setLayer(4);
    init();
}

CBolt::~CBolt() {}

void CBolt::init()
{
    static const GXColor s_color = { 20, 40, 140, 160 };

    for (int i = 0; i < POINT_NUM; i++) {
        Vec pos;
        SetVec(&pos, CRandom::frandom(-MeterToCm(0.3f), MeterToCm(0.3f)), CRandom::frandom(-MeterToCm(0.3f), MeterToCm(0.3f)),
            MeterToCm(0.88f * i) - MeterToCm(6.6f));
        if (i == 0 || i == POINT_NUM - 1) {
            pos.y = 0.0f;
        }
        m_point.push_back(pos);
    }
    m_hit.m_pos.x = 0.0f;
    m_hit.m_pos.y = MeterToCm(0.3f);
    m_hit.m_pos.z = 0.0f;
    m_rot.x = 0.0f;
    m_rot.y = 0.0f;
    m_rot.z = 0.0f;
    m_rotSpeed = 0.0f;
    m_frame = 0;
    m_color.r = s_color.r;
    m_color.g = s_color.g;
    m_color.b = s_color.b;
    m_color.a = s_color.a;
    m_time = 0.0f;
    m_98 = 0;
    m_alpha = 0.0f;
    m_seF = false;
    AddEventFunc(m_event, std::bind1st(std::mem_fun(&CBolt::onMove), this), 0);
    setProc(&CBolt::procIdle);
}

void CBolt::on_update()
{
    if (m_proc) {
        (this->*m_proc)();
    }
    m_rot.z += m_rotSpeed;
    float half = MeterToCm(6.6f);
    Mtx trans, rot;
    PSMTXTrans(trans, m_hit.m_pos.x, m_hit.m_pos.y, m_hit.m_pos.z - half);
    MTXRotDeg(rot, 'y', m_rot.y);
    PSMTXConcat(trans, rot, m_mtx);
    m_frame++;
}

void CBolt::onMove(const CEvent *event)
{
    Vec *move = (Vec *)event->data;
    if (0.0f == m_rot.y) {
        m_hit.m_pos.x += move->x;
    } else {
        m_hit.m_pos.z += move->z;
    }
}

void CBolt::setPos(const Vec &pos)
{
    m_hit.setPos(pos);
}

void CBolt::setRotSpeed(float speed)
{
    m_rotSpeed = speed;
}

void CBolt::setRot(const Vec &rot)
{
    CopyVec(m_rot, rot);
}

void CBolt::setColor(const GXColor &color)
{
    m_color = color;
}

void CBolt::draw(Mtx *mtx)
{
    Mtx m, rot, trans;

    MTXRotDeg(rot, 'z', m_rot.z);
    MTXRotDeg(m, 'y', m_rot.y);
    PSMTXTrans(trans, m_hit.m_pos.x, m_hit.m_pos.y, m_hit.m_pos.z);
    PSMTXConcat(*mtx, trans, trans);
    PSMTXConcat(trans, m, m);
    PSMTXConcat(m, rot, rot);
    GXLoadPosMtxImm(rot, GX_PNMTX0);
    GXSetCullMode(GX_CULL_NONE);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_ONE, GX_LO_NOOP);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, 0, GX_DF_NONE, GX_AF_NONE);
    GXSetNumTexGens(0);
    GXColor color = m_color;
    color.a *= m_alpha;
    GXSetTevColor(GX_TEVREG0, color);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_C0);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_A0);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetLineWidth(24, GX_TO_ZERO);
    int num = m_point.size();
    Vec pos;
    GXBegin(GX_LINESTRIP, GX_VTXFMT0, num);
    CopyVec(pos, getPoint(0));
    GXPosition3f32(pos.x, pos.y, pos.z);
    for (int i = 0; i < num - 2; i++) {
        int no = (i + m_frame / 2) % (num - 2) + 1;
        CopyVec(pos, getPoint(no));
        pos.z = MeterToCm(0.88f * (i + 1)) - MeterToCm(6.6f);
        GXPosition3f32(pos.x, pos.y, pos.z);
    }
    CopyVec(pos, getPoint(num - 1));
    GXPosition3f32(pos.x, pos.y, pos.z);
}

void CBolt::procIdle() {}

void CBolt::procShow() {}

void CBolt::procBlink()
{
    if (m_time > 1.1f) {
        if (!m_seF) {
            Vec pos;
            pos.x = 0.0f;
            pos.y = 0.0f;
            pos.z = 0.0f;
            m_se = HuAudFXPlay(0x71F);
            SetSePan(1, m_se, &pos);
            m_seF = true;
        }
        if ((m_frame & 7) == 0) {
            m_alpha = 1.0f;
        } else {
            m_alpha = 0.0f;
        }
        if (m_time > 2.8f) {
            m_alpha = 1.0f;
            Vec pos;
            pos.x = 0.0f;
            pos.y = 0.0f;
            pos.z = 0.0f;
            PlaySound3D(1, 0x71B, &pos);
            setProc(&CBolt::procShow);
        }
    }
    m_time += FRAME_TIME;
}

void CBolt::procEnd()
{
    m_alpha -= 0.01f;
    HuAudFXVolSet(m_se, 127.0f * m_alpha);
    if (m_alpha > 0.0f) {
        return;
    }
    m_alpha = 0.0f;
    HuAudFXStop(m_se);
    setProc(&CBolt::procIdle);
}

void CBolt::onGame(int type)
{
    switch (type) {
        case GAME_FADEIN:
            m_time = 0.0f;
            m_98 = 0;
            setProc(&CBolt::procBlink);
            break;
        case GAME_FINISH:
            setProc(&CBolt::procEnd);
            break;
    }
}

CRays::CRays(ANIMDATA *anim) : m_anim(anim), m_event(0)
{
    setLayer(4);
    init();
}

void CRays::init()
{
    static const GXColor s_color = { 20, 40, 140, 160 };

    for (int i = 0; i < RAY_NUM; i++) {
        Ray ray;
        initRay(&ray);
        m_ray.push_back(ray);
    }
    m_pos.x = 0.0f;
    m_pos.y = MeterToCm(0.5f);
    m_pos.z = 0.0f;
    m_rot.x = 0.0f;
    m_rot.y = 0.0f;
    m_rot.z = 0.0f;
    m_color.r = s_color.r;
    m_color.g = s_color.g;
    m_color.b = s_color.b;
    m_color.a = s_color.a;
    m_frame = 0;
    m_time = 0.0f;
    m_48 = 0;
    m_alpha = 0.0f;
    AddEventFunc(m_event, std::bind1st(std::mem_fun(&CRays::onMove), this), 0);
    setProc(&CRays::procIdle);
}

void CRays::initRay(Ray *ray)
{
    ray->dispF = false;
    ray->ofs = CRandom::frandom(-40.0f, 40.0f);
    if (0.0f == m_rot.y) {
        SetVec(&ray->pos, m_pos.x + ray->ofs, m_pos.y, CRandom::frandom(-600.0f, 600.0f));
        ray->rot = ray->ofs < 0.0f ? 0.0f : 180.0f;
    } else {
        SetVec(&ray->pos, CRandom::frandom(-600.0f, 600.0f), m_pos.y, m_pos.z + ray->ofs);
        ray->rot = ray->ofs < 0.0f ? -90.0f : 90.0f;
    }
    ray->alpha = 200.0f;
    ray->step = 0;
    ray->wait = CRandom::irandom() & 127;
    ray->frame = 0;
}

void CRays::on_update()
{
    if (m_proc) {
        (this->*m_proc)();
    }
    int num = m_ray.size();
    for (int i = 0; i < num; i++) {
        Ray &ray = m_ray.at(i);
        switch (ray.step) {
            case 0:
                ray.frame++;
                if (ray.frame < ray.wait) {
                    break;
                }
                ray.dispF = true;
                ray.step++;
            case 1:
                ray.alpha -= 8.0f;
                if (0.0f == m_rot.y) {
                    ray.pos.x = m_pos.x + ray.ofs;
                } else {
                    ray.pos.z = m_pos.z + ray.ofs;
                }
                if (ray.alpha > 0.0f) {
                    break;
                }
                ray.alpha = 0.0f;
                ray.dispF = false;
                ray.step++;
            case 2:
                initRay(&ray);
                break;
        }
    }
    m_frame++;
}

void CRays::onMove(const CEvent *event)
{
    Vec *move = (Vec *)event->data;
    if (0.0f == m_rot.y) {
        m_pos.x += move->x;
    } else {
        m_pos.z += move->z;
    }
}

void CRays::setPos(const Vec &pos)
{
    CopyVec(m_pos, pos);
}

void CRays::setRot(const Vec &rot)
{
    CopyVec(m_rot, rot);
}

void CRays::setColor(const GXColor &color)
{
    m_color = color;
}

void CRays::draw(Mtx *mtx)
{
    Mtx trans, m, inv;

    PSMTXTranspose(*mtx, inv); /* turns to the camera */
    GXSetCullMode(GX_CULL_NONE);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_ONE, GX_LO_NOOP);
    HuSprTexLoad(m_anim, 0, GX_TEXMAP0, GX_REPEAT, GX_REPEAT, GX_LINEAR);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_ONE, GX_LO_NOOP);
    GXSetZCompLoc(GX_TRUE);
    GXSetAlphaUpdate(GX_TRUE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_OR, GX_ALWAYS, 0);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_C0);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_A0, GX_CA_TEXA, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetNumTexGens(1);
    GXSetTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY);
    GXSetZMode(GX_TRUE, GX_ALWAYS, GX_FALSE);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_REG, 0, GX_DF_NONE, GX_AF_NONE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    float w = 40.0f;
    float h = 80.0f;
    int num = m_ray.size();
    for (int i = 0; i < num; i++) {
        Ray ray = getRay(i);
        if (!ray.dispF) {
            continue;
        }
        Vec pos = ray.pos;
        PSMTXTrans(trans, pos.x, pos.y, pos.z);
        MTXRotDeg(m, 'z', ray.rot);
        PSMTXConcat(inv, m, m);
        PSMTXConcat(trans, m, m);
        PSMTXConcat(*mtx, m, m);
        GXLoadPosMtxImm(m, GX_PNMTX0);
        GXColor color = m_color;
        color.a = ray.alpha * m_alpha;
        GXSetTevColor(GX_TEVREG0, color);
        GXBegin(GX_QUADS, GX_VTXFMT0, 4);
        GXPosition3f32(-w, -h, 0.0f);
        GXTexCoord2f32(0.0f, 0.0f);
        GXPosition3f32(w, -h, 0.0f);
        GXTexCoord2f32(1.0f, 0.0f);
        GXPosition3f32(w, h, 0.0f);
        GXTexCoord2f32(1.0f, 1.0f);
        GXPosition3f32(-w, h, 0.0f);
        GXTexCoord2f32(0.0f, 1.0f);
    }
}

void CRays::procIdle() {}

void CRays::procShow() {}

void CRays::procBlink()
{
    if (m_time > 1.1f) {
        if ((m_frame & 7) == 0) {
            m_alpha = 1.0f;
        } else {
            m_alpha = 0.0f;
        }
        if (m_time > 2.8f) {
            m_alpha = 1.0f;
            setProc(&CRays::procShow);
        }
    }
    m_time += FRAME_TIME;
}

void CRays::procEnd()
{
    m_alpha -= 0.01f;
    if (m_alpha > 0.0f) {
        return;
    }
    m_alpha = 0.0f;
    setProc(&CRays::procIdle);
}

void CRays::onGame(int type)
{
    switch (type) {
        case GAME_FADEIN:
            m_time = 0.0f;
            m_48 = 0;
            setProc(&CRays::procBlink);
            break;
        case GAME_FINISH:
            setProc(&CRays::procEnd);
            break;
    }
}

CArcs::CArcs() : m_event(0)
{
    setLayer(6);
    init();
}

void CArcs::init()
{
    static const GXColor s_color = { 140, 200, 200, 160 };

    for (int i = 0; i < ARC_NUM; i++) {
        Arc arc;
        initArc(&arc);
        m_arc.push_back(arc);
    }
    m_pos.x = 0.0f;
    m_pos.y = MeterToCm(0.3f);
    m_pos.z = 0.0f;
    m_color.r = s_color.r;
    m_color.g = s_color.g;
    m_color.b = s_color.b;
    m_color.a = s_color.a;
    m_frame = 0;
    m_time = 0.0f;
    m_38 = 0;
    m_alpha = 0.0f;
    AddEventFunc(m_event, std::bind1st(std::mem_fun(&CArcs::onMove), this), 0);
    setProc(&CArcs::procIdle);
}

void CArcs::initArc(Arc *arc)
{
    for (int i = 0; i < POINT_NUM; i++) {
        Point *point = &arc->point[i];
        point->pos.x = CRandom::frandom(-10.0f, 10.0f);
        point->pos.y = MeterToCm(1.1f * sin(M_PI * (10.0f * i) / 180.0));
        point->pos.z = MeterToCm(1.1f * cos(M_PI * (10.0f * i) / 180.0));
        if (i == 0 || i == POINT_NUM - 1) {
            point->alpha = 0.0f;
        } else {
            point->alpha = 255.0f;
        }
    }
    SetVec(&arc->rot, CRandom::frandom(360.0f), 0.0, CRandom::frandom(360.0f));
    arc->step = 0;
    arc->wait = CRandom::irandom() & 127;
    arc->frame = 0;
    arc->endF = false;
    arc->dispF = false;
}

void CArcs::resetArc(Arc *arc)
{
    for (int i = 0; i < POINT_NUM; i++) {
        Point *point = &arc->point[i];
        if (i == 0 || i == POINT_NUM - 1) {
            point->alpha = 0.0f;
        } else {
            point->alpha = 255.0f;
        }
    }
    SetVec(&arc->rot, CRandom::frandom(360.0f), 0.0, CRandom::frandom(360.0f));
    arc->step = 0;
    arc->wait = CRandom::irandom() & 127;
    arc->frame = 0;
    arc->endF = false;
    arc->dispF = false;
}

void CArcs::fadeArc(Arc *arc)
{
    int num = 0;

    for (int i = 0; i < POINT_NUM; i++) {
        Point *point = &arc->point[i];
        point->alpha -= 2.0f * (i + 1);
        if (point->alpha > 0.0f) {
            continue;
        }
        point->alpha = 0.0f;
        num++;
    }
    if (num == POINT_NUM) {
        arc->endF = true;
    }
}

void CArcs::on_update()
{
    if (m_proc) {
        (this->*m_proc)();
    }
    int num = m_arc.size();
    for (int i = 0; i < num; i++) {
        Arc &arc = m_arc.at(i);
        switch (arc.step) {
            case 0:
                arc.frame++;
                if (arc.frame < arc.wait) {
                    break;
                }
                arc.dispF = true;
                arc.step++;
            case 1:
                fadeArc(&arc);
                if (!arc.endF) {
                    break;
                }
                arc.dispF = false;
                arc.step++;
            case 2:
                resetArc(&arc);
                break;
        }
    }
    m_frame++;
}

void CArcs::onMove(const CEvent *event)
{
    Vec *move = (Vec *)event->data;
    m_pos.x += move->x;
    m_pos.z += move->z;
}

void CArcs::setColor(const GXColor &color)
{
    m_color = color;
}

void CArcs::draw(Mtx *mtx)
{
    Mtx m, rot, trans;

    GXSetCullMode(GX_CULL_NONE);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_ONE, GX_LO_NOOP);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, 0, GX_DF_NONE, GX_AF_NONE);
    GXSetNumTexGens(0);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_RASC);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_RASA);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetLineWidth(30, GX_TO_ZERO);
    GXColor color = m_color;
    PSMTXTrans(trans, m_pos.x, m_pos.y, m_pos.z);
    int num = m_arc.size();
    for (int i = 0; i < num; i++) {
        Arc arc = getArc(i);
        if (!arc.dispF) {
            continue;
        }
        MTXRotDeg(m, 'x', arc.rot.x);
        MTXRotDeg(rot, 'z', arc.rot.z);
        PSMTXConcat(rot, m, m);
        PSMTXConcat(trans, m, m);
        PSMTXConcat(*mtx, m, m);
        GXLoadPosMtxImm(m, GX_PNMTX0);
        GXBegin(GX_LINESTRIP, GX_VTXFMT0, POINT_NUM);
        for (int j = 0; j < POINT_NUM; j++) {
            Point point = arc.point[j];
            u8 alpha = point.alpha * m_alpha;
            Vec pos;
            CopyVec(pos, point.pos);
            GXPosition3f32(pos.x, pos.y, pos.z);
            GXColor4u8(color.r, color.g, color.b, alpha);
        }
    }
}

void CArcs::procIdle() {}

void CArcs::procShow() {}

void CArcs::procBlink()
{
    if (m_time > 1.1f) {
        if ((m_frame & 7) == 0) {
            m_alpha = 1.0f;
        } else {
            m_alpha = 0.0f;
        }
        if (m_time > 2.8f) {
            m_alpha = 1.0f;
            setProc(&CArcs::procShow);
        }
    }
    m_time += FRAME_TIME;
}

void CArcs::procEnd()
{
    m_alpha -= 0.01f;
    if (m_alpha > 0.0f) {
        return;
    }
    m_alpha = 0.0f;
    setProc(&CArcs::procIdle);
}

void CArcs::onGame(int type)
{
    switch (type) {
        case GAME_FADEIN:
            m_time = 0.0f;
            m_38 = 0;
            setProc(&CArcs::procBlink);
            break;
        case GAME_FINISH:
            setProc(&CArcs::procEnd);
            break;
    }
}

void CSpark::initData(HU3D_PARTICLE_DATA *data)
{
    static const GXColor s_color[] = {
        { 0x64, 0x64, 0xC8, 0xA0 },
        { 0x64, 0xC8, 0xC8, 0xA0 },
    };

    data->time = 0;
    data->parManId = (CRandom::irandom() & 15) + 5;
    data->pos.x = m_pos.x;
    data->pos.y = m_pos.y;
    data->pos.z = m_pos.z;
    data->vel.x = SpeedToFrame(4.0f * CRandom::frandom(-200.0f, 200.0f));
    data->vel.y = SpeedToFrame(4.0f * CRandom::frandom(-200.0f, 200.0f));
    data->vel.z = SpeedToFrame(4.0f * CRandom::frandom(-200.0f, 200.0f));
    data->color = s_color[CRandom::irandom() & 1];
    data->color.a = 255;
    data->scale = MeterToCm(0.1f + CRandom::frandom(0.1f));
    data->zRot = MTXDegToRad(CRandom::frandom(360.0f));
}

CSpark::CSpark(ANIMDATA *anim, int num) : m_endF(false), m_event(0)
{
    const HU3D_MODELID model = Hu3DParticleCreate(anim, num);
    m_particle = (HU3D_PARTICLE *)Hu3DData[model].hookData;
    m_particle->work = this;
    Hu3DParticleHookSet(model, Hook);
    Hu3DParticleBlendModeSet(model, HU3D_PARTICLE_BLEND_ADDCOL);
    Hu3DModelLayerSet(model, 7);
    Hu3DModelCameraSet(model, HU3D_CAM0);
    Hu3DModelPosSet(model, 0.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(model, 0.0f, 0.0f, 0.0f);
    m_model = model;
    HU3D_PARTICLE_DATA *data = m_particle->data;
    HU3D_PARTICLE_DATA *end = m_particle->data + m_particle->maxCnt;
    for (int i = 0; data != end; data++, i++) {
        initData(data);
    }
    m_pos.x = 0.0f;
    m_pos.y = 0.0f;
    m_pos.z = 0.0f;
    m_time = 0.0f;
    m_30 = 0;
    m_frame = 0;
    AddEventFunc(m_event, std::bind1st(std::mem_fun(&CSpark::onMove), this), 0);
    setProc(&CSpark::procIdle);
}

CSpark::~CSpark()
{
    m_particle->work = NULL;
    Hu3DModelKill(m_model);
}

void CSpark::on_update()
{
    if (m_proc) {
        (this->*m_proc)();
    }
    m_frame++;
}

void CSpark::onMove(const CEvent *event)
{
    Vec *move = (Vec *)event->data;
    m_pos.x += move->x;
    m_pos.z += move->z;
}

void CSpark::Hook(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx)
{
    CSpark *spark = (CSpark *)particle->work;
    spark->hook(modelP, particle, mtx);
}

void CSpark::hook(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx)
{
    HU3D_PARTICLE_DATA *data = particle->data;
    HU3D_PARTICLE_DATA *end = particle->data + particle->maxCnt;

    for (; data != end; data++) {
        if (data->time == 255) {
            continue;
        }
        PSVECAdd(&data->pos, &data->vel, &data->pos);
        PSVECScale(&data->vel, &data->vel, 0.96f);
        data->zRot += MTXDegToRad(2.0f);
        data->color.a -= data->parManId;
        if (data->color.a > 21) {
            continue;
        }
        data->color.a = 0;
        data->time = 255;
        if (m_endF == true) {
            continue;
        }
        initData(data);
    }
}

void CSpark::procIdle() {}

void CSpark::procBlink()
{
    if (m_time > 1.1f) {
        if ((m_frame & 7) == 0) {
            Hu3DModelScaleSet(m_model, 1.0f, 1.0f, 1.0f);
        } else {
            Hu3DModelScaleSet(m_model, 0.0f, 0.0f, 0.0f);
        }
        if (m_time > 2.8f) {
            Hu3DModelScaleSet(m_model, 1.0f, 1.0f, 1.0f);
            setProc(&CSpark::procShow);
        }
    }
    m_time += FRAME_TIME;
}

void CSpark::procShow() {}

void CSpark::procEnd() {}

void CSpark::onGame(int type)
{
    switch (type) {
        case GAME_FADEIN:
            m_time = 0.0f;
            m_30 = 0;
            setProc(&CSpark::procBlink);
            break;
        case GAME_FINISH:
            m_endF = true;
            setProc(&CSpark::procEnd);
            break;
    }
}

CGlow::CGlow(ANIMDATA *anim) : m_anim(anim), m_event(0)
{
    setLayer(4);
    init();
}

void CGlow::init()
{
    static const GXColor s_color = { 20, 40, 140, 160 };

    m_pos.x = 0.0f;
    m_pos.y = 0.0f;
    m_pos.z = 0.0f;
    m_rot.x = 0.0f;
    m_rot.y = 0.0f;
    m_rot.z = 0.0f;
    m_color.r = s_color.r;
    m_color.g = s_color.g;
    m_color.b = s_color.b;
    m_color.a = s_color.a;
    m_frame = 0;
    m_time = 0.0f;
    m_3C = 0;
    m_alpha = 0.0f;
    AddEventFunc(m_event, std::bind1st(std::mem_fun(&CGlow::onMove), this), 0);
    setProc(&CGlow::procIdle);
}

void CGlow::on_update()
{
    if (m_proc) {
        (this->*m_proc)();
    }
    m_frame++;
}

void CGlow::onMove(const CEvent *event)
{
    Vec *move = (Vec *)event->data;
    if (0.0f == m_rot.y) {
        m_pos.x += move->x;
    } else {
        m_pos.z += move->z;
    }
}

void CGlow::draw(Mtx *mtx)
{
    Mtx m, trans;

    MTXRotDeg(m, 'y', m_rot.y);
    PSMTXTrans(trans, m_pos.x, m_pos.y, m_pos.z);
    PSMTXConcat(*mtx, trans, trans);
    PSMTXConcat(trans, m, m);
    GXLoadPosMtxImm(m, GX_PNMTX0);
    HuSprTexLoad(m_anim, 0, GX_TEXMAP0, GX_REPEAT, GX_REPEAT, GX_LINEAR);
    GXSetCullMode(GX_CULL_NONE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_ONE, GX_LO_NOOP);
    GXSetZCompLoc(GX_TRUE);
    GXSetAlphaUpdate(GX_TRUE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_OR, GX_ALWAYS, 0);
    GXColor color = m_color;
    color.a *= m_alpha;
    GXSetTevColor(GX_TEVREG0, color);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_C0);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_A0, GX_CA_TEXA, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetNumTexGens(1);
    GXSetTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY);
    GXSetZMode(GX_TRUE, GX_ALWAYS, GX_FALSE);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_REG, 0, GX_DF_NONE, GX_AF_NONE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    float w = MeterToCm(1.2f);
    float h = MeterToCm(5.2f);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(-w, 0.0f, -h);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(w, 0.0f, -h);
    GXTexCoord2f32(1.0f, 0.0f);
    GXPosition3f32(w, 0.0f, h);
    GXTexCoord2f32(1.0f, 1.0f);
    GXPosition3f32(-w, 0.0f, h);
    GXTexCoord2f32(0.0f, 1.0f);
}

void CGlow::procIdle() {}

void CGlow::procShow() {}

void CGlow::procBlink()
{
    if (m_time > 1.1f) {
        if ((m_frame & 7) == 0) {
            m_alpha = 1.0f;
        } else {
            m_alpha = 0.0f;
        }
        if (m_time > 2.8f) {
            m_alpha = 1.0f;
            setProc(&CGlow::procShow);
        }
    }
    m_time += FRAME_TIME;
}

void CGlow::procEnd()
{
    m_alpha -= 0.01f;
    if (m_alpha > 0.0f) {
        return;
    }
    m_alpha = 0.0f;
    setProc(&CGlow::procIdle);
}

void CGlow::onGame(int type)
{
    switch (type) {
        case GAME_FADEIN:
            m_time = 0.0f;
            m_3C = 0;
            setProc(&CGlow::procBlink);
            break;
        case GAME_FINISH:
            setProc(&CGlow::procEnd);
            break;
    }
}

int CSource::initData(HU3D_PARTICLE_DATA *data)
{
    data->time = 0;
    data->parManId = (CRandom::irandom() & 31) + 15;
    data->pos.x = CRandom::frandom(-20.0f, 20.0f);
    data->pos.y = CRandom::frandom(-20.0f, 20.0f);
    data->pos.z = CRandom::frandom(-20.0f, 20.0f);
    data->scale = MeterToCm(0.6f + CRandom::frandom(0.4f));
    data->zRot = MTXDegToRad(CRandom::frandom(360.0f));
    data->color.a = 0;
    return 0;
}

CSource::CSource(ANIMDATA *anim, bool xF) : m_xF(xF), m_event(0)
{
    static const GXColor s_color = { 0x40, 0x40, 0xF0, 0xFF };
    const HU3D_MODELID model = Hu3DParticleCreate(anim, NUM);
    m_particle = (HU3D_PARTICLE *)Hu3DData[model].hookData;
    m_particle->work = this;
    Hu3DParticleHookSet(model, Hook);
    Hu3DParticleColSet(model, s_color.r, s_color.g, s_color.b);
    Hu3DParticleBlendModeSet(model, HU3D_PARTICLE_BLEND_ADDCOL);
    Hu3DModelLayerSet(model, 5);
    Hu3DModelCameraSet(model, HU3D_CAM0);
    Hu3DModelPosSet(model, 0.0f, 0.0f, 2000.0f);
    m_model = model;
    HU3D_PARTICLE_DATA *data = m_particle->data;
    HU3D_PARTICLE_DATA *end = m_particle->data + m_particle->maxCnt;
    for (int i = 0; data != end; data++, i++) {
        initData(data);
    }
    m_pos.x = 0.0f;
    m_pos.y = 0.0f;
    m_pos.z = 2000.0f;
    AddEventFunc(m_event, std::bind1st(std::mem_fun(&CSource::onMove), this), 0);
}

CSource::~CSource()
{
    m_particle->work = NULL;
    Hu3DModelKill(m_model);
}

void CSource::setPos(const Vec &pos)
{
    CopyVec(m_pos, pos);
    Hu3DModelPosSet(m_model, pos.x, pos.y, pos.z);
}

void CSource::setColor(const GXColor &color)
{
    Hu3DParticleColSet(m_model, color.r, color.g, color.b);
}

void CSource::on_update() {}

void CSource::onMove(const CEvent *event)
{
    Vec *move = (Vec *)event->data;
    if (m_xF == true) {
        m_pos.x += move->x;
    } else {
        m_pos.z += move->z;
    }
    setPos(m_pos);
}

void CSource::Hook(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx)
{
    CSource *source = (CSource *)particle->work;
    source->hook(modelP, particle, mtx);
}

void CSource::hook(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx)
{
    HU3D_PARTICLE_DATA *data = particle->data;
    HU3D_PARTICLE_DATA *end = particle->data + particle->maxCnt;

    for (; data != end; data++) {
        switch (data->time) {
            case 0:
                data->color.a += 32;
                if (data->color.a < 200) {
                    break;
                }
                data->color.a = 200;
                data->time++;
            case 1:
                data->color.a -= data->parManId;
                if (data->color.a > 50) {
                    break;
                }
                data->color.a = 0;
                data->time++;
            case 2:
                initData(data);
                continue;
        }
        data->zRot += MTXDegToRad(1.0f);
    }
}

void CBall::MatHook(HU3D_DRAW_OBJ *drawObj, HSF_MATERIAL *material)
{
    ((CBall *)drawObj->model->hookData)->setMaterial(drawObj, material);
}

void CBall::HaloHook(HU3D_MODEL *modelP, Mtx *mtx)
{
    ((CBall *)modelP->hookData)->drawHalo(mtx);
}

void CBall::CoreHook(HU3D_MODEL *modelP, Mtx *mtx)
{
    ((CBall *)modelP->hookData)->drawCore(mtx);
}

CBall::CBall(CModel *model, ANIMDATA *indAnim, ANIMDATA *coreAnim, ANIMDATA *haloAnim)
    : m_model(model), m_indAnim(indAnim), m_coreAnim(coreAnim), m_haloAnim(haloAnim), m_hit(150.0f), m_event(0)
{
    init();
}

CBall::CBall(const CModel &model, ANIMDATA *indAnim, ANIMDATA *coreAnim, ANIMDATA *haloAnim)
    : m_model(new CModel(model)), m_core(new CModel(CoreHook)), m_halo(new CModel(HaloHook)), m_indAnim(indAnim),
      m_coreAnim(coreAnim), m_haloAnim(haloAnim), m_hit(100.0f), m_event(0)
{
    init();
    m_hit.m_type = 0;
}

void CBall::init()
{
    m_model->setAttr(HU3D_ATTR_DISPOFF);
    m_model->setLayer(6);
    m_model->setShadow();
    m_model->setHookData(this);
    m_halo->setAttr(HU3D_ATTR_DISPOFF);
    m_halo->setLayer(6);
    m_halo->setHookData(this);
    m_core->setAttr(HU3D_ATTR_DISPOFF);
    m_core->setLayer(6);
    m_core->setHookData(this);
    Hu3DModelMatHookSet(GetModelId(m_model.get()), MatHook);
    m_scroll.x = 0.0f;
    m_scroll.y = 0.0f;
    m_scroll.z = 0.0f;
    setScale(0.0f);
    m_hit.m_pos.x = 0.0f;
    m_hit.m_pos.y = 0.0f;
    m_hit.m_pos.z = 0.0f;
    m_time = 0.0f;
    m_wave = 0.0f;
    m_haloRot = 0.0f;
    m_startTime = 0.0f;
    m_step = 0;
    for (int i = 0; i < HALO_NUM; i++) {
        m_haloWave[i] = 0.0f;
    }
    AddEventFunc(m_event, std::bind1st(std::mem_fun(&CBall::onMove), this), 0);
    setProc(&CBall::procIdle);
}

void CBall::setPos(const Vec &pos)
{
    m_hit.setPos(pos);
    m_model->setPos(&pos);
}

void CBall::setScale(float scale)
{
    m_model->setScale(scale);
    m_scale = scale;
}

void CBall::on_update()
{
    if (m_proc) {
        (this->*m_proc)();
    }
    m_scroll.y -= 0.006;
    m_wave = sin(M_PI * (4.0f * (360.0f * m_time)) / 180.0);
    for (int i = 0; i < HALO_NUM; i++) {
        m_haloWave[i] = sin(M_PI * (0.5f * (360.0f * m_time) * (0.5f * i)) / 180.0);
    }
    m_model->setScale(m_scale + 0.1f * m_wave);
    m_haloRot += 1.0 / 60.0 * 10.0;
    m_time += FRAME_TIME;
}

void CBall::onMove(const CEvent *event)
{
    Vec *move = (Vec *)event->data;
    m_hit.m_pos.x += move->x;
    m_hit.m_pos.z += move->z;
    setPos(m_hit.m_pos);
}

void CBall::setMaterial(HU3D_DRAW_OBJ *drawObj, HSF_MATERIAL *material)
{
    static float s_indMtx[2][3] = { { 0.3f, 0.0f, 0.0f }, { 0.0f, 0.3f, 0.0f } };
    CSceneCopy *copy = CSceneCopy::getInstance();
    Mtx world, scale, m, proj, inv;
    GXTexObj texObj = copy->getTexObj();
    const GXColor color = { 0x60, 0x60, 0xE0, 0x40 };
    HU3D_CAMERA *camera = &Hu3DCamera[Hu3DCameraNo];

    GXLoadTexObj(&texObj, GX_TEXMAP0);
    HuSprTexLoad(m_indAnim, 0, GX_TEXMAP1, GX_REPEAT, GX_REPEAT, GX_LINEAR);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    GXSetNumTexGens(2);
    GXSetNumTevStages(1);
    C_MTXLightPerspective(proj, camera->fov, 1.2f, 0.5f, -0.5f, 0.5f, 0.5f);
    PSMTXInverse(Hu3DCameraMtx, inv);
    PSMTXConcat(inv, drawObj->matrix, world);
    PSMTXConcat(proj, Hu3DCameraMtx, m);
    PSMTXConcat(m, world, m);
    GXLoadTexMtxImm(m, GX_TEXMTX1, GX_MTX3x4);
    GXSetTexCoordGen(GX_TEXCOORD0, GX_TG_MTX3x4, GX_TG_POS, GX_TEXMTX1);
    GXSetTevColor(GX_TEVREG0, color);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_TEXC, GX_CC_C0, GX_CC_ZERO);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_KONST);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetNumIndStages(1);
    PSMTXTrans(world, m_scroll.x, m_scroll.y, m_scroll.z);
    PSMTXScale(scale, 0.1f, 0.1f, 1.0f);
    PSMTXConcat(scale, world, m);
    GXLoadTexMtxImm(m, GX_TEXMTX0, GX_MTX2x4);
    GXSetTexCoordGen(GX_TEXCOORD1, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX0);
    GXSetIndTexOrder(GX_INDTEXSTAGE0, GX_TEXCOORD1, GX_TEXMAP1);
    GXSetIndTexCoordScale(GX_INDTEXSTAGE0, GX_ITS_1, GX_ITS_1);
    GXSetTevIndWarp(GX_TEVSTAGE0, GX_INDTEXSTAGE0, GX_TRUE, GX_FALSE, GX_ITM_0);
    GXSetIndTexMtx(GX_ITM_0, s_indMtx, -1);
    Hu3DMatLightSet(drawObj->model, 0, material->hiliteScale);
}

void CBall::drawHalo(Mtx *mtx)
{
    Mtx trans, m, inv;

    PSMTXTranspose(*mtx, inv); /* turns to the camera */
    PSMTXTrans(trans, m_hit.m_pos.x, m_hit.m_pos.y, m_hit.m_pos.z);
    HuSprTexLoad(m_haloAnim, 0, GX_TEXMAP0, GX_CLAMP, GX_CLAMP, GX_LINEAR);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_ONE, GX_LO_NOOP);
    GXSetZCompLoc(GX_TRUE);
    GXSetAlphaUpdate(GX_TRUE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_OR, GX_ALWAYS, 0);
    const GXColor color = { 0xC8, 0xC8, 0xFA, 0x80 };
    GXSetTevColor(GX_TEVREG0, color);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_C0);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_A0, GX_CA_TEXA, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetNumTexGens(1);
    GXSetTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY);
    GXSetZMode(GX_TRUE, GX_ALWAYS, GX_FALSE);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_REG, 0, GX_DF_NONE, GX_AF_NONE);
    GXSetCullMode(GX_CULL_NONE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    for (int i = 0; i < HALO_NUM; i++) {
        float size = 100.0f;
        float scale = m_scale + 0.6f * m_haloWave[i];
        size *= scale;
        float rot = (i & 1) == 0 ? m_haloRot : -m_haloRot;
        MTXRotDeg(m, 'z', rot);
        PSMTXConcat(inv, m, m);
        PSMTXConcat(trans, m, m);
        PSMTXConcat(*mtx, m, m);
        GXLoadPosMtxImm(m, GX_PNMTX0);
        GXBegin(GX_QUADS, GX_VTXFMT0, 4);
        GXPosition3f32(-size, -size, 0.0f);
        GXTexCoord2f32(0.0f, 0.0f);
        GXPosition3f32(size, -size, 0.0f);
        GXTexCoord2f32(1.0f, 0.0f);
        GXPosition3f32(size, size, 0.0f);
        GXTexCoord2f32(1.0f, 1.0f);
        GXPosition3f32(-size, size, 0.0f);
        GXTexCoord2f32(0.0f, 1.0f);
    }
}

void CBall::drawCore(Mtx *mtx)
{
    Mtx trans, inv;

    PSMTXTranspose(*mtx, inv); /* turns to the camera */
    PSMTXTrans(trans, m_hit.m_pos.x, m_hit.m_pos.y, m_hit.m_pos.z);
    PSMTXConcat(trans, inv, trans);
    PSMTXConcat(*mtx, trans, trans);
    GXLoadPosMtxImm(trans, GX_PNMTX0);
    HuSprTexLoad(m_coreAnim, 0, GX_TEXMAP0, GX_CLAMP, GX_CLAMP, GX_LINEAR);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_ONE, GX_LO_NOOP);
    GXSetZCompLoc(GX_TRUE);
    GXSetAlphaUpdate(GX_TRUE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_OR, GX_ALWAYS, 0);
    const GXColor color = { 0xDC, 0xC8, 0xFA, 0xC8 };
    GXSetTevColor(GX_TEVREG0, color);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_C0);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_A0, GX_CA_TEXA, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetNumTexGens(1);
    GXSetTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY);
    GXSetZMode(GX_TRUE, GX_ALWAYS, GX_FALSE);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_REG, 0, GX_DF_NONE, GX_AF_NONE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    float size = 52.0f;
    float scale = m_scale + 0.05f * m_wave;
    size *= scale;
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(-size, -size, 0.0f);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(size, -size, 0.0f);
    GXTexCoord2f32(1.0f, 0.0f);
    GXPosition3f32(size, size, 0.0f);
    GXTexCoord2f32(1.0f, 1.0f);
    GXPosition3f32(-size, size, 0.0f);
    GXTexCoord2f32(0.0f, 1.0f);
}

void CBall::procIdle() {}

void CBall::procStart()
{
    switch (m_step) {
        case 0:
            if (m_startTime < 2.8f) {
                break;
            }
            m_flash.reset(new CModel(0x570007u));
            m_flash->setLayer(7);
            m_flash->setAttr(HU3D_ATTR_ZCMP_OFF);
            m_model->resetAttr(HU3D_ATTR_DISPOFF);
            m_halo->resetAttr(HU3D_ATTR_DISPOFF);
            m_core->resetAttr(HU3D_ATTR_DISPOFF);
            m_step++;
        case 1:
            if (!Hu3DMotionEndCheck(GetModelId(m_flash.get()))) {
                break;
            }
            m_flash.reset();
            setProc(&CBall::procShow);
            m_step++;
            break;
    }
    if (m_startTime > 3.0f) {
        float scale = 7.0f - 5.0f * ((m_startTime - 3.0f) / 0.4f);
        if (m_startTime > 3.4f) {
            scale = 2.0f;
        }
        setScale(scale);
    }
    m_startTime += FRAME_TIME;
}

void CBall::procShow() {}

void CBall::procEnd()
{
    m_scale -= 0.02f;
    setScale(m_scale);
    if (m_scale > 0.0f) {
        return;
    }
    m_halo->setAttr(HU3D_ATTR_DISPOFF);
    m_model->setAttr(HU3D_ATTR_DISPOFF);
    m_core->setAttr(HU3D_ATTR_DISPOFF);
    setProc(&CBall::procIdle);
}

void CBall::onGame(int type)
{
    switch (type) {
        case GAME_FADEIN:
            m_startTime = 0.0f;
            m_step = 0;
            setProc(&CBall::procStart);
            break;
        case GAME_FINISH:
            setProc(&CBall::procEnd);
            break;
    }
}

} // namespace m628
