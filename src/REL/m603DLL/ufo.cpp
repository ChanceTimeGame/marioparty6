#include "REL/m603DLL/minigame.h"
#include "REL/m603DLL/ufo.h"
#include "REL/m603DLL/angle.h"
#include "REL/m603DLL/camera_obj.h"
#include "REL/m603DLL/random.h"
#include "REL/m603DLL/score.h"

namespace m603 {

static Vec s_ringOut[33];
static Vec s_ringIn[33];
static Vec s_circle[33];
static bool s_finishF;
TLinkList<CUfo> CUfo::list;

static const unsigned int s_mapNum[CUfo::NUMBEROF_UFO] = { 0x3E0011, 0x3E0012, 0x3E0013 };

CUfoMan::CUfoMan() : m_model(0x3E0010U)
{
    HU3D_MODELID id = m_model.id();
    Hu3DModelAttrSet(id, HU3D_ATTR_DISPOFF);
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < CUfo::NUMBEROF_UFO; j++) {
            new CUfo(m_model, s_mapNum[j], j, i);
        }
    }
    for (int i = 0; i < 33; i++) {
        float rad;
        float angle = 360.0f * ((i & 31) / 32.0f) - 180.0f;
        angle += 90.0f;
        if (angle > 180.0f) {
            angle -= 360.0f;
        }
        rad = DEG_TO_RAD(angle);
        s_ringIn[i].x = 2.0 * (70.0 * cos(rad));
        s_ringIn[i].y = 2.0 * (70.0 * sin(rad));
        s_ringIn[i].z = 0.0f;
        s_ringOut[i].x = 2.0 * (80.0 * cos(rad));
        s_ringOut[i].y = 2.0 * (80.0 * sin(rad));
        s_ringOut[i].z = 0.0f;
        s_circle[i].x = 50.0 * cos(rad);
        s_circle[i].y = 0.0f;
        s_circle[i].z = 50.0 * sin(rad);
    }
    s_finishF = false;
}

CUfoMan::~CUfoMan()
{
    CUfo::Close();
}

void CUfoMan::on_update()
{
    if ((CRandom::irandom() & 511) == 0) {
        CUfo::StartRandom();
    }
    CUfo::UpdateAll();
}

void CUfoMan::on_new_mode(int mode)
{
    m_execFlags &= ~(1 << mode);
    switch (mode) {
        case 0:
        case 1:
        case 2:
            break;
        case 3:
            CUfo::StopSeAll();
            break;
        case 4:
            break;
    }
}

void CUfo::SetFinish()
{
    s_finishF = true;
}

static const int s_camBit[4] = { 1, 2, 4, 8 };
static char *s_objName[CUfo::NUMBEROF_UFO] = { "mapmodel10-ufo_act", "mapmodel12-ufo_act_b", "mapmodel14-ufo_act_c" };

CUfo::CUfo(CModel &model, unsigned int dataNum, int no, int player)
    : m_model(model), m_mapModel(dataNum), m_activeF(false), m_no(no), m_player(player), m_moveF(false), m_stopF(false),
      m_outF(false), m_hitF(false), m_rotY(0.0f), m_scoreF(false), m_se(-1)
{
    insertBack(&list);
    HU3D_MODELID id = m_model.id();
    Hu3DModelAttrReset(id, HU3D_ATTR_DISPOFF);
    Hu3DModelLayerSet(id, 0);
    Hu3DModelCameraSet(id, s_camBit[player]);
    Hu3DModelAttrSet(id, 0x4000);
    HU3D_MODELID mapId = m_mapModel.id();
    Hu3DModelAttrSet(mapId, HU3D_ATTR_DISPOFF);
    Hu3DModelCameraSet(mapId, s_camBit[player]);
    Hu3DModelHookSet(m_mapModel.id(), s_objName[no], m_model.id());
    m_mapModel.shadowOnObj(s_objName[m_no]);
    HU3D_MOTIONID motion = Hu3DMotionIDGet(mapId);
    Hu3DMotionSet(mapId, motion);
    Hu3DModelAttrSet(mapId, HU3D_MOTATTR_PAUSE);
    m_frame = 0;
    m_pos.x = m_pos.y = m_pos.z = 0.0f;
    m_hookModel = Hu3DHookFuncCreate((HU3D_MODEL_HOOK)DrawHook);
    HU3D_MODEL *modelP = &Hu3DData[m_hookModel];
    modelP->hookData = this;
    Hu3DModelLayerSet(m_hookModel, 6);
    Hu3DModelCameraSet(m_hookModel, s_camBit[player]);
    m_model.setPos(&m_pos);
    setProc(&CUfo::procReset);
}

CUfo::~CUfo()
{
    if (m_se >= 0) {
        HuAudFXStop(m_se);
        m_se = -1;
    }
    Hu3DModelKill(m_hookModel);
}

void CUfo::Close()
{
    while (!list.isEmpty()) {
        delete list.last();
    }
}

void CUfo::UpdateAll()
{
    TLinkList<CUfo>::exec(&list, Update);
}

bool CUfo::CheckReady(CUfo *ufo)
{
    for (int i = 0; i < 4; i++) {
        if (!ufo->m_stopF && !ufo->m_moveF) {
            return true;
        }
        if (i == 3) {
            break;
        }
        for (int j = 0; j < NUMBEROF_UFO; j++) {
            ufo = ufo->next();
        }
    }
    return false;
}

void CUfo::StartRandom()
{
    int mode = CGameObject::GetUpdateMode();
    if (mode == 2) {
        CUfo *ufo = list.begin();
        CLinkNode *end = list.end();
        int no = ((CRandom::irandom() & 0xFFFF) * NUMBEROF_UFO) >> 16;
        for (int i = 0; i != no; i++) {
            ufo = ufo->next();
        }
        if (CheckReady(ufo)) {
            ufo->start(0);
            for (int i = 0; i < NUMBEROF_UFO; i++) {
                ufo = ufo->next();
            }
            ufo->start(1);
            for (int i = 0; i < NUMBEROF_UFO; i++) {
                ufo = ufo->next();
            }
            ufo->start(2);
            for (int i = 0; i < NUMBEROF_UFO; i++) {
                ufo = ufo->next();
            }
            ufo->start(3);
        }
    }
}

void CUfo::StopAll(int player)
{
    CUfo *ufo = list.begin();
    CLinkNode *end = list.end();
    while (ufo != end) {
        ufo->stop(player);
        ufo = ufo->next();
    }
}

void CUfo::StopSeAll()
{
    CUfo *ufo = list.begin();
    CLinkNode *end = list.end();
    while (ufo != end) {
        ufo->stopSe();
        ufo = ufo->next();
    }
}

void CUfo::stopSe()
{
    if (m_se >= 0) {
        HuAudFXStop(m_se);
        m_se = -1;
    }
}

/* any of eight points around the UFO */
bool CUfo::CheckPos(const Vec *pos, int player)
{
    for (int i = 0; i < 8; i++) {
        float angle = i * 360 / 8.0f - 180.0f;
        float rad = DEG_TO_RAD(angle);
        Vec p;
        p.x = pos->x + 150.0 * cos(rad);
        p.y = pos->y + 150.0 * sin(rad);
        p.z = pos->z;
        if (CCameraObj::IsVisible(&p, player, true)) {
            return true;
        }
    }
    return false;
}

int CUfo::GetHitNum(int player, bool hitF, int num)
{
    CUfo *ufo = list.begin();
    CLinkNode *end = list.end();
    int points = 0;
    while (ufo != end) {
        if (ufo->m_activeF && ufo->m_player == player && ufo->m_outF) {
            if (CheckPos(&ufo->m_pos, player)) {
                if (hitF) {
                    ufo->m_hitF = true;
                    ufo->m_hitTime = -(num + 1) * SecToFrameF(0.2f);
                }
                points += 3;
                num++;
            }
        }
        ufo = ufo->next();
    }
    return points;
}

void CUfo::Update(CUfo *ufo)
{
    (ufo->*ufo->m_proc)();
    ufo->updateModel();
}

void CUfo::updateModel()
{
    HU3D_MODELID id = m_mapModel.id();
    Vec rot;
    Vec pos;
    Hu3DModelObjPosGet(id, s_objName[m_no], (HuVecF *)&pos);
    m_pos.x = pos.x;
    m_pos.y = pos.y;
    m_pos.z = pos.z;
    m_pos.y += 50.0f;
    if (!m_stopF) {
        m_rotY += 3.0f;
        if (m_rotY > 180.0f) {
            m_rotY -= 360.0f;
        }
    }
    float angle = m_rotY;
    SetVec(&rot, 0.0f, angle, 0.0f);
    Vec ofs;
    SetVec(&ofs, 0.0f, 0.0f, 0.0f);
    m_model.setRot(&rot);
    m_model.setPos(&ofs);
}

void CUfo::stop(int player)
{
    if (m_player == player && !m_stopF) {
        stopSe();
        m_stopF = true;
        HU3D_MODELID mapId = m_mapModel.id();
        Hu3DModelAttrSet(mapId, HU3D_MOTATTR_PAUSE);
        setProc(&CUfo::procStop);
    }
}

void CUfo::procStop() {}

void CUfo::procReset()
{
    HU3D_MODELID id = m_model.id();
    Hu3DModelAttrSet(id, HU3D_ATTR_DISPOFF);
    HU3D_MODELID mapId = m_mapModel.id();
    Hu3DModelAttrSet(mapId, HU3D_ATTR_DISPOFF);
    m_frame = 0;
    m_outF = false;
    m_activeF = false;
    m_moveF = false;
}

static const int s_se[4] = { 0x634, 0x635, 0x636, 0x637 };

void CUfo::start(int player)
{
    if (!m_stopF) {
        m_se = HuAudFXPlay(s_se[player]);
        HU3D_MODELID mapId = m_mapModel.id();
        Hu3DModelAttrReset(mapId, HU3D_MOTATTR_PAUSE);
        Hu3DModelAttrReset(mapId, HU3D_MOTATTR_LOOP);
        Hu3DMotionTimeSet(mapId, 0.0f);
        m_sec = 0.8f + 1.2f * CRandom::randomMantissa();
        m_maxTime = Hu3DMotionMaxTimeGet(mapId);
        m_speed = m_sec / 60.0f;
        Hu3DMotionSpeedSet(mapId, m_speed);
        m_frame = 0;
        m_activeF = false;
        m_moveF = true;
        setProc(&CUfo::procMove);
    }
}

/* per path, the parts of the motion where the UFO changes between behind cover (even) and in the open (odd) */
static float s_outTime[CUfo::NUMBEROF_UFO][8] = {
    { 0.0f, 0.175f, 0.405f, 0.6f, 0.62f, 0.703f, 0.79f, 1.0f },
    { 0.0f, 0.123f, 0.25f, 0.715f, 0.8f, 1.0f, 1.0f, 1.0f },
    { 0.0f, 0.06f, 0.254f, 0.66f, 0.806f, 0.886f, 0.94f, 1.0f },
};

void CUfo::procMove()
{
    m_outF = false;
    float time = m_frame * m_speed / m_maxTime;
    for (int i = 0; i < 7; i++) {
        if (s_outTime[m_no][i] <= time && s_outTime[m_no][i + 1] > time) {
            if (i & 1) {
                m_outF = true;
            }
            break;
        }
    }
    if (m_frame > 10) {
        HU3D_MODELID mapId = m_mapModel.id();
        if (Hu3DMotionEndCheck(mapId) == TRUE) {
            stopSe();
            setProc(&CUfo::procReset);
            return;
        }
    }
    HU3D_MODELID id = m_model.id();
    Hu3DModelAttrReset(id, HU3D_ATTR_DISPOFF);
    HU3D_MODELID mapId = m_mapModel.id();
    Hu3DModelAttrReset(mapId, HU3D_ATTR_DISPOFF);
    m_activeF = true;
    m_moveF = true;
    m_frame++;
}

void CUfo::DrawHook(HU3D_MODEL *modelP, Mtx *mtx)
{
    Hu3DModelObjDrawInit();
    CUfo *ufo = (CUfo *)modelP->hookData;
    ufo->draw(mtx);
}

void CUfo::draw(Mtx *mtx)
{
    if (s_finishF && m_hitF) {
        drawHit(mtx);
    }
}

void CUfo::drawHit(Mtx *mtx)
{
    if (++m_hitTime < 0) {
        return;
    }
    if (m_hitTime == 0) {
        CScore::getInstance()->playSe();
    }
    if (m_hitTime > (double)MAX_HITTIME) {
        if (!m_scoreF) {
            m_scoreF = true;
            CScore::getInstance()->addScore(m_player, 3);
        }
        m_hitTime = MAX_HITTIME;
    }
    int alpha = 255.0f * (m_hitTime / 12.0f);
    float scale = (float)(383 - alpha) / 128.0;
    Mtx inv;
    Mtx m;
    MTXInverse(*mtx, inv);
    inv[0][3] = inv[1][3] = inv[2][3] = 0.0f;
    MTXTrans(m, m_pos.x, m_pos.y, m_pos.z);
    MTXConcat(*mtx, m, m);
    MTXConcat(m, inv, m);
    GXLoadPosMtxImm(m, GX_PNMTX0);
    GXSetNumTevStages(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, 0, GX_DF_NONE, GX_AF_NONE);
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
    GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, 66);
    int green = (m_flash++ & 7) * 32;
    for (int i = 0; i < 33; i++) {
        GXPosition3f32(scale * s_ringOut[i].x, scale * s_ringOut[i].y, 0.0f);
        GXColor4u8(255, green, 0, alpha);
        GXPosition3f32(scale * s_ringIn[i].x, scale * s_ringIn[i].y, 0.0f);
        GXColor4u8(255, green, 0, alpha);
    }
    GXEnd();
}

} // namespace m603
