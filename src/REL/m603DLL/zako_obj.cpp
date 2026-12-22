#include "REL/m603DLL/minigame.h"
#include "REL/m603DLL/zako.h"
#include "REL/m603DLL/angle.h"
#include "REL/m603DLL/camera_obj.h"
#include "REL/m603DLL/random.h"
#include "REL/m603DLL/rider.h"
#include "REL/m603DLL/score.h"

namespace m603 {

static bool s_initF;
static Vec s_ringOut[33];
static Vec s_ringIn[33];
static Vec s_circle[33];
TLinkList<CZako> CZako::list;

static const int s_camBit[4] = { 1, 2, 4, 8 };
static char *s_objName[CZako::NUMBEROF_ZAKO] = {
    "mapmodel-dmy_a", "mapmodel-dmy_b", "mapmodel-dmy_c", "mapmodel-dmy_d", "mapmodel-dmy_e",
    "mapmodel-dmy_f", "mapmodel-dmy_g", "mapmodel-dmy_h", "mapmodel-dmy_i", "mapmodel-dmy_j",
    "mapmodel-dmy_k", "mapmodel-dmy_l", "mapmodel-dmy_m", "mapmodel-dmy_n", "mapmodel-dmy_o",
    "mapmodel-dmy_p", "mapmodel-dmy_q",
};

CZako::CZako(CModel &model, unsigned int dataNum, int no, int player)
    : m_model(model), m_mapModel(dataNum), m_activeF(false), m_startF(false), m_no(no), m_player(player), m_moveF(false),
      m_stopF(false), m_outF(false), m_hitF(false), m_riderF(false), m_scoreF(false), m_finishF(false)
{
    insertBack(&list);
    m_motion = -1;
    HU3D_MODELID id = m_model.id();
    Hu3DModelAttrReset(id, HU3D_ATTR_DISPOFF);
    Hu3DModelLayerSet(id, 0);
    Hu3DModelCameraSet(id, s_camBit[player]);
    Hu3DModelAttrSet(id, 0x4000);
    HU3D_MODELID mapId = m_mapModel.id();
    Hu3DModelAttrReset(mapId, HU3D_ATTR_DISPOFF);
    Hu3DModelCameraSet(mapId, s_camBit[player]);
    HU3D_MOTIONID motion = Hu3DMotionIDGet(mapId);
    Hu3DMotionSet(mapId, motion);
    Hu3DModelAttrSet(mapId, HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrReset(mapId, HU3D_MOTATTR_LOOP);
    Hu3DMotionSpeedSet(mapId, 0.05f);
    Hu3DMotionTimeSet(mapId, Hu3DMotionMaxTimeGet(mapId) / 2.0f);
    m_frame = 0;
    m_pos.x = m_pos.y = m_pos.z = 0.0f;
    m_hookModel = Hu3DHookFuncCreate((HU3D_MODEL_HOOK)DrawHook);
    HU3D_MODEL *modelP = &Hu3DData[m_hookModel];
    modelP->hookData = this;
    Hu3DModelLayerSet(m_hookModel, 6);
    Hu3DModelCameraSet(m_hookModel, s_camBit[player]);
    m_model.setPos(&m_pos);
    setMotion(0, false);
    setProc(&CZako::procIntro);
    if (!s_initF) {
        s_initF = true;
        for (int i = 0; i < 33; i++) {
            float rad;
            float angle = 360.0f * ((i & 31) / 32.0f) - 180.0f;
            angle += 90.0f;
            if (angle > 180.0f) {
                angle -= 360.0f;
            }
            rad = DEG_TO_RAD(angle);
            s_ringIn[i].x = 70.0 * cos(rad);
            s_ringIn[i].y = 70.0 * sin(rad);
            s_ringIn[i].z = 0.0f;
            s_ringOut[i].x = 80.0 * cos(rad);
            s_ringOut[i].y = 80.0 * sin(rad);
            s_ringOut[i].z = 0.0f;
            s_circle[i].x = 50.0 * cos(rad);
            s_circle[i].y = 0.0f;
            s_circle[i].z = 50.0 * sin(rad);
        }
    }
}

CZako::~CZako()
{
    Hu3DModelKill(m_hookModel);
}

void CZako::Close()
{
    while (!list.isEmpty()) {
        delete list.last();
    }
}

void CZako::UpdateAll()
{
    TLinkList<CZako>::exec(&list, Update);
}

bool CZako::CheckReady(CZako *zako)
{
    for (int i = 0; i < 4; i++) {
        if (!zako->m_stopF && !zako->m_moveF) {
            return true;
        }
        if (i == 3) {
            break;
        }
        for (int j = 0; j < NUMBEROF_ZAKO; j++) {
            zako = zako->next();
        }
    }
    return false;
}

void CZako::StartRandom()
{
    int mode = CGameObject::GetUpdateMode();
    if (mode == 2) {
        CZako *zako = list.begin();
        CLinkNode *end = list.end();
        int table[64] = {
            0,  1,  0,  3,  4,  5,  6,  7,  8,  9,  10, 11, 12, 13, 14, 15,
            0,  1,  16, 3,  4,  5,  6,  7,  8,  9,  10, 11, 12, 13, 14, 15,
            0,  1,  8,  3,  4,  5,  6,  7,  8,  9,  10, 11, 12, 13, 14, 15,
            0,  0,  0,  8,  8,  8,  16, 16, 16, 16, 16, 16, 7,  7,  8,  8,
        };
        int no = table[CRandom::irandom() & 63];
        bool riderF = false;
        if (GWMgTimeGet() == 0) {
            riderF = (CRandom::irandom() & 15) == 0;
        }
        for (int i = 0; i != no; i++) {
            zako = zako->next();
        }
        if (CheckReady(zako)) {
            float sec = 0.5f + 2.0f * CRandom::randomMantissa();
            zako->start(riderF, sec);
            for (int i = 0; i < NUMBEROF_ZAKO; i++) {
                zako = zako->next();
            }
            zako->start(riderF, sec);
            for (int i = 0; i < NUMBEROF_ZAKO; i++) {
                zako = zako->next();
            }
            zako->start(riderF, sec);
            for (int i = 0; i < NUMBEROF_ZAKO; i++) {
                zako = zako->next();
            }
            zako->start(riderF, sec);
        }
    }
}

void CZako::StopAll(int player)
{
    CZako *zako = list.begin();
    CLinkNode *end = list.end();
    while (zako != end) {
        zako->stop(player);
        zako = zako->next();
    }
}

void CZako::FinishAll()
{
    CZako *zako = list.begin();
    CLinkNode *end = list.end();
    while (zako != end) {
        zako->m_finishF = true;
        zako = zako->next();
    }
}

void CZako::StartAll()
{
    CZako *zako = list.begin();
    CLinkNode *end = list.end();
    while (zako != end) {
        zako->m_startF = true;
        zako->m_startWait = zako->m_no * 4;
        zako = zako->next();
    }
}

bool CZako::CheckPos(const Vec *pos, int player)
{
    Vec p = *pos;
    if (CCameraObj::IsVisible(&p, player, true)) {
        return true;
    }
    return false;
}

int CZako::GetHitNum(int player, bool hitF)
{
    CZako *zako = list.begin();
    CLinkNode *end = list.end();
    int points = 0;
    int num = 0;
    while (zako != end) {
        if (zako->m_activeF && zako->m_player == player && zako->m_outF) {
            if (CheckPos(&zako->m_pos, player)) {
                if (hitF) {
                    zako->m_hitF = true;
                    zako->m_hitTime = -(num + 1) * SecToFrameF(0.2f);
                }
                if (zako->m_riderF) {
                    points += 3;
                } else {
                    points += 1;
                }
                num++;
            }
        }
        zako = zako->next();
    }
    return points;
}

void CZako::Update(CZako *zako)
{
    (zako->*zako->m_proc)();
    zako->updateModel();
}

void CZako::updateModel()
{
    HU3D_MODELID id = m_mapModel.id();
    Vec rot;
    Vec pos;
    Hu3DModelObjPosGet(id, s_objName[m_no], (HuVecF *)&pos);
    m_mapModel.shadowOnObj(s_objName[m_no]);
    float angle = RAD_TO_DEG(atan2(pos.x, -pos.z));
    m_pos.x = pos.x;
    m_pos.y = pos.y;
    m_pos.z = pos.z;
    m_pos.y += 50.0f;
    SetVec(&rot, 0.0f, -angle, 0.0f);
    Vec ofs;
    SetVec(&ofs, 0.0f, 0.0f, 0.0f);
    if (m_riderF) {
        CRider::Set(m_riderNo, &pos, &rot);
    } else {
        m_model.setRot(&rot);
        m_model.setPos(&pos);
    }
}

void CZako::setMotion(int no, bool once)
{
    CZakoMan *man = CZakoMan::getInstance();
    HU3D_MODELID id = m_model.id();
    s16 motion = man->m_mot_id[no];
    if (m_motion != no) {
        Hu3DModelAttrReset(id, HU3D_MOTATTR_PAUSE);
        Hu3DMotionShiftSet(id, motion, 0.0f, 8.0f, !once ? HU3D_MOTATTR_LOOP : 0);
        m_motion = no;
    }
}

void CZako::stop(int player)
{
    if (m_player == player && !m_stopF) {
        m_stopF = true;
        HU3D_MODELID mapId = m_mapModel.id();
        Hu3DModelAttrSet(mapId, HU3D_MOTATTR_PAUSE);
        HU3D_MODELID id = m_model.id();
        Hu3DModelAttrSet(id, HU3D_MOTATTR_PAUSE);
        setProc(&CZako::procStop);
        if (m_riderF) {
            CRider::StopAll(player);
        }
    }
}

void CZako::procIntro()
{
    if (m_startF && --m_startWait < 0) {
        HU3D_MODELID mapId = m_mapModel.id();
        Hu3DModelAttrReset(mapId, HU3D_MOTATTR_PAUSE);
        Hu3DModelAttrReset(mapId, HU3D_MOTATTR_LOOP);
        setProc(&CZako::procIntroOut);
    }
    setMotion(1, false);
}

void CZako::procIntroOut()
{
    if (m_frame > 10) {
        HU3D_MODELID mapId = m_mapModel.id();
        if (Hu3DMotionEndCheck(mapId) == TRUE) {
            HU3D_MODELID id = m_model.id();
            Hu3DModelAttrSet(id, HU3D_ATTR_DISPOFF);
            HU3D_MODELID mapId = m_mapModel.id();
            Hu3DModelAttrSet(mapId, HU3D_ATTR_DISPOFF);
            setProc(&CZako::procReady);
        }
    }
    setMotion(1, false);
}

void CZako::procReady()
{
    int mode = CGameObject::GetUpdateMode();
    if (mode == 1 || mode == 2) {
        HU3D_MODELID id = m_model.id();
        Hu3DModelAttrReset(id, HU3D_ATTR_DISPOFF);
        HU3D_MODELID mapId = m_mapModel.id();
        Hu3DModelAttrReset(mapId, HU3D_ATTR_DISPOFF);
        setProc(&CZako::procReset);
    }
}

void CZako::procStop() {}

void CZako::procReset()
{
    HU3D_MODELID id = m_model.id();
    Hu3DModelAttrReset(id, HU3D_ATTR_DISPOFF);
    setMotion(0, false);
    if (m_riderF) {
        CRider::Reset(m_riderNo);
    }
    m_frame = 0;
    m_riderF = false;
    m_outF = false;
    m_activeF = false;
    m_moveF = false;
}

void CZako::start(bool riderF, float sec)
{
    if (!m_stopF) {
        if (riderF) {
            if ((m_riderNo = CRider::GetFree(m_player)) >= 0) {
                m_riderF = riderF;
            }
        }
        HU3D_MODELID mapId = m_mapModel.id();
        Hu3DModelAttrReset(mapId, HU3D_MOTATTR_PAUSE);
        Hu3DModelAttrReset(mapId, HU3D_MOTATTR_LOOP);
        Hu3DMotionTimeSet(mapId, 0.0f);
        m_sec = sec;
        m_maxTime = Hu3DMotionMaxTimeGet(mapId);
        m_speed = m_sec / 60.0f;
        Hu3DMotionSpeedSet(mapId, m_speed);
        m_frame = 0;
        m_activeF = false;
        m_moveF = true;
        setProc(&CZako::procMove);
    }
}

/* per path, the parts of the motion where the target changes between behind cover (even) and in the open (odd) */
static float s_outTime[CZako::NUMBEROF_ZAKO][12] = {
    { 0.0f, 0.2f, 0.8f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f },
    { 0.0f, 0.3f, 0.7f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f },
    { 0.0f, 0.3f, 0.7f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f },
    { 0.0f, 0.1f, 0.23f, 0.27f, 0.38f, 0.66f, 0.73f, 0.76f, 0.86f, 1.0f, 1.0f, 1.0f },
    { 0.0f, 0.11f, 0.84f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f },
    { 0.0f, 0.24f, 0.76f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f },
    { 0.0f, 0.12f, 0.38f, 0.68f, 0.83f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f },
    { 0.0f, 0.07f, 0.44f, 0.63f, 0.87f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f },
    { 0.0f, 0.22f, 0.77f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f },
    { 0.0f, 0.06f, 0.175f, 0.22f, 0.305f, 0.35f, 0.69f, 0.72f, 0.76f, 0.79f, 0.9f, 1.0f },
    { 0.0f, 0.12f, 0.4f, 0.66f, 0.83f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f },
    { 0.0f, 0.21f, 0.77f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f },
    { 0.0f, 0.16f, 0.81f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f },
    { 0.0f, 0.11f, 0.84f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f },
    { 0.0f, 0.23f, 0.76f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f },
    { 0.0f, 0.12f, 0.81f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f },
    { 0.0f, 0.2f, 0.79f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f },
};

void CZako::procMove()
{
    m_outF = false;
    float time = m_frame * m_speed / m_maxTime;
    for (int i = 0; i < 11; i++) {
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
            setProc(&CZako::procReset);
            return;
        }
    }
    m_activeF = true;
    m_moveF = true;
    m_frame++;
}

void CZako::DrawHook(HU3D_MODEL *modelP, Mtx *mtx)
{
    Hu3DModelObjDrawInit();
    CZako *zako = (CZako *)modelP->hookData;
    zako->draw(mtx);
}

void CZako::draw(Mtx *mtx)
{
    if (m_finishF && m_hitF) {
        drawHit(mtx);
    }
    if (m_no != 11) {
        drawShadow(mtx);
    }
}

void CZako::drawHit(Mtx *mtx)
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
            int score = 1;
            if (m_riderF) {
                score = 3;
            }
            CScore::getInstance()->addScore(m_player, score);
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
    if (m_riderF) {
        for (int i = 0; i < 33; i++) {
            GXPosition3f32(scale * s_ringOut[i].x, scale * s_ringOut[i].y, 0.0f);
            GXColor4u8(255, green, 0, alpha);
            GXPosition3f32(scale * s_ringIn[i].x, scale * s_ringIn[i].y, 0.0f);
            GXColor4u8(255, green, 0, alpha);
        }
    } else {
        for (int i = 0; i < 33; i++) {
            GXPosition3f32(scale * s_ringOut[i].x, scale * s_ringOut[i].y, 0.0f);
            GXColor4u8(255, 0, 0, alpha);
            GXPosition3f32(scale * s_ringIn[i].x, scale * s_ringIn[i].y, 0.0f);
            GXColor4u8(255, 0, 0, alpha);
        }
    }
    GXEnd();
}

void CZako::drawShadow(Mtx *mtx)
{
    GXLoadPosMtxImm(*mtx, GX_PNMTX0);
    GXSetNumTevStages(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, 0, GX_DF_NONE, GX_AF_NONE);
    GXSetNumChans(1);
    GXSetNumTexGens(0);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
    GXSetCullMode(GX_CULL_NONE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXBegin(GX_TRIANGLEFAN, GX_VTXFMT0, 34);
    GXPosition3f32(m_pos.x, m_pos.y - 49.0f, m_pos.z);
    GXColor4u8(0, 0, 0, 0x80);
    for (int i = 0; i < 33; i++) {
        GXPosition3f32(m_pos.x + s_circle[i].x, m_pos.y - 49.0f, m_pos.z + s_circle[i].z);
        GXColor4u8(0, 0, 0, 0);
    }
    GXEnd();
}

} // namespace m603
