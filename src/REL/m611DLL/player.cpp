#include "REL/m611DLL/minigame.h"
#include "REL/m611DLL/player.h"
#include "REL/m611DLL/angle.h"
#include "REL/m611DLL/p_info.h"
#include "REL/m611DLL/random.h"
#include "REL/m611DLL/score.h"
#include "REL/m611DLL/sound3d.h"
#include "REL/m611DLL/treasure.h"
#include "REL/m611DLL/water.h"

namespace m611 {

static CPlayer *s_winner; /* the only winner */

TLinkList<CPlayer> CPlayer::list;

static inline float Mag(const Vec *v)
{
    return PSVECMag(v);
}

float CPlayer::SubAngle(float a, float b)
{
    int ia = DegToAngle(a);
    int ib = DegToAngle(b);
    int d = AngleSub(ia, ib);
    return AngleToDeg(d);
}

float CPlayer::SubAngleMax(float a, float b, float max)
{
    float d = SubAngle(a, b);
    float ret;
    if (d < -max) {
        ret = -max;
    } else if (d > max) {
        ret = max;
    } else {
        ret = d;
    }
    return ret;
}

void CPlayer::GetStartPos(Vec *pos, int no)
{
    float angle[4] = { 0.0f, 90.0f, 270.0f, 180.0f };
    float r = 1200.0f;
    float deg = 45.0f + (180.0f + angle[no]);
    float rad = M_PI * deg / 180.0;
    SetVec(pos, r * cos(rad), 0.0f, r * sin(rad));
}

void CPlayer::Close()
{
    while (!list.isEmpty()) {
        delete list.last();
    }
}

static const unsigned int s_craneData[8] = {
    0x460006, 0x460006, 0x460007, 0x460007, 0x460008, 0x460008, 0x460009, 0x460009,
};
static const unsigned int s_boxData[8] = {
    0x46000A, 0x46000A, 0x46000B, 0x46000B, 0x46000C, 0x46000C, 0x46000D, 0x46000D,
};
static const unsigned int s_clawData[8] = {
    0x46000E, 0x46000E, 0x46000F, 0x46000F, 0x460010, 0x460010, 0x460011, 0x460011,
};

CPlayer::CPlayer(int no, int type, bool day)
    : m_finishF(false), m_catchF(false), m_unk3C(0.0f), m_speed(0.0f), m_state(0), m_model(GwPlayerConf[no].charNo, 3),
      m_craneModel(s_craneData[type]), m_boxModel(s_boxData[type]), m_clawModel(s_clawData[type]),
      m_bombModel(0x46001DU), m_blastModel(0x460020U), m_item0Model(day ? 0x460022U : 0x460024U),
      m_item1Model(day ? 0x460021U : 0x460023U), m_winF(false), m_finishEndF(false), m_comTime(0), m_item(-1),
      m_itemF(false), m_catchTime(0), m_treasure(-1), m_score(0), m_onF(false), m_newF(false), m_onWait(0),
      m_hitTime(30), m_unk98(0), m_frame(0), m_comTarget(-1), m_clawCloseF(false), m_clawOpenF(false), m_stunF(false),
      m_unkCE(false), m_blastF(false), m_blastStartF(false), m_swingF(false), m_stunTime(0), m_vibrate(0),
      m_sprayF(false), m_depth(0.0f), m_underF(false), m_moveSe(0), m_catchSe(0)
{
    insertBack(&list);
    m_playerNo = no;
    m_charNo = GwPlayerConf[no].charNo;
    m_comDif = GwPlayerConf[no].comDif;
    m_padNo = (GwPlayerConf[no].type != 0) ? -1 : GwPlayerConf[no].padNo;
    m_motion = -1;
    m_mot_id.clear();
    m_mot_id.reserve(NUMBEROF_MOTION);
    addMotion(0x8E0020);
#line 180
    assert(m_mot_id.size() == NUMBEROF_MOTION);
    CharMotionDataClose(m_charNo);
    HU3D_MODELID id = m_model.id();
    Hu3DModelLayerSet(id, 4);
    Hu3DModelCameraSet(id, 1);
    Hu3DModelPosSet(id, 0.0f, 10.0f, 15.0f);
    id = m_boxModel.id();
    Hu3DModelLayerSet(id, 4);
    Hu3DModelCameraSet(id, 1);
    Hu3DModelAttrSet(id, HU3D_MOTATTR_PAUSE);
    id = m_clawModel.id();
    Hu3DModelLayerSet(id, 1);
    Hu3DModelCameraSet(id, 1);
    if (day) {
        Hu3DModelShadowSet(id);
        Hu3DModelShadowDispOn(id);
    }
    Hu3DModelAttrSet(id, HU3D_MOTATTR_PAUSE);
    m_clawTime = Hu3DMotionMaxTimeGet(id);
    id = m_craneModel.id();
    Hu3DModelLayerSet(id, 1);
    Hu3DModelCameraSet(id, 1);
    Hu3DModelAttrSet(id, HU3D_MOTATTR_PAUSE);
    if (day) {
        Hu3DModelShadowSet(id);
        Hu3DModelShadowDispOn(id);
    }
    Hu3DModelHookSet(m_craneModel.id(), "Box_T", m_boxModel.id());
    Hu3DModelHookSet(m_craneModel.id(), "Chara_T", m_model.id());
    id = m_bombModel.id();
    Hu3DModelLayerSet(id, 1);
    Hu3DModelCameraSet(id, 1);
    Hu3DModelDispOff(id);
    Hu3DModelAttrSet(id, HU3D_MOTATTR_PAUSE);
    m_bombMotion[0] = Hu3DJointMotion(id, HuDataSelHeapReadNum(0x46001E, HU_MEMNUM_OVL, HEAP_MODEL));
    m_bombMotion[1] = Hu3DJointMotion(id, HuDataSelHeapReadNum(0x46001F, HU_MEMNUM_OVL, HEAP_MODEL));
    id = m_blastModel.id();
    Hu3DModelLayerSet(id, 4);
    Hu3DModelCameraSet(id, 1);
    Hu3DModelDispOff(id);
    Hu3DModelAttrSet(id, HU3D_MOTATTR_PAUSE);
    id = m_item0Model.id();
    Hu3DModelLayerSet(id, 1);
    Hu3DModelCameraSet(id, 1);
    Hu3DModelDispOff(id);
    id = m_item1Model.id();
    Hu3DModelLayerSet(id, 1);
    Hu3DModelCameraSet(id, 1);
    Hu3DModelDispOff(id);
    Hu3DModelAttrSet(id, HU3D_MOTATTR_PAUSE);
    GetStartPos(&m_pos, no);
    m_rotY = m_targetRotY = m_rotY = getRingAngle() + 90.0f;
    m_radius = 500.0f;
    m_craneModel.setPos(&m_pos);
    setProc(&CPlayer::procIntro);
    CScore::getInstance()->create(m_playerNo, m_charNo);
    CScore::getInstance()->setScore(m_playerNo, 0);
    m_rope = new CRope;
    m_notice = new CNotice;
    setComTarget();
    setMotion(0, false);
}

CPlayer::~CPlayer()
{
    delete m_rope;
    delete m_notice;
}

s16 CPlayer::addMotion(unsigned int dataNum)
{
    s16 id = CharMotionCreate(m_charNo, dataNum);
    m_mot_id.push_back(id);
    return id;
}

/* the first player goes to the end of the list, so nobody is always updated first */
void CPlayer::UpdateAll()
{
    TLinkList<CPlayer>::exec(&list, Update);
    TLinkList<CPlayer>::exec(&list, UpdateAfter);
    CPlayer *player = list.begin();
    if (player != list.end()) {
        player->unlink();
        player->insertBack(&list);
    }
}

void CPlayer::FinishAll()
{
    CPlayer *player = list.begin();
    CLinkNode *end = list.end();
    CPlayer *tbl[4];
    int score[4];
    int num;
    int i;
    int j;
    int n;
    int k;
    int m;
    s_winner = 0;
    int order[4] = { 0, 1, 2, 3 };
    int unused = 0; /* not used */
    num = 0;
    for (; player != end; player = player->next()) {
        tbl[num] = player;
        score[num] = player->m_score;
        num++;
    }
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            if (score[j] < score[j + 1]) {
                int a = score[j];
                int b = score[j + 1];
                score[j] = b;
                score[j + 1] = a;
                a = order[j];
                b = order[j + 1];
                order[j] = b;
                order[j + 1] = a;
            }
        }
    }
    n = 1;
    for (k = 1; k < 4; k++) {
        if (score[0] == score[k]) {
            n++;
        }
    }
    if (n == 4 && score[0] == 0) {
        return;
    }
    if (n == 1) {
        s_winner = tbl[order[0]];
    }
    for (m = 0; m < n; m++) {
        tbl[order[m]]->m_winF = true;
        CMinigameCore::AddWinner(tbl[order[m]]->m_playerNo);
    }
}

void CPlayer::StopAll()
{
    CPlayer *player = list.begin();
    CLinkNode *end = list.end();
    for (; player != end; player = player->next()) {
        player->m_finishF = true;
        player->setProc(&CPlayer::procFinish);
        player->m_state = 1;
    }
}

void CPlayer::GetAllPos(Vec *pos)
{
    CPlayer *player = list.begin();
    CLinkNode *end = list.end();
    int i = 0;
    for (; player != end; player = player->next(), i++) {
        pos[i].x = player->m_pos.x;
        pos[i].y = player->m_pos.y;
        pos[i].z = player->m_pos.z;
    }
}

bool CPlayer::IsBusy()
{
    CPlayer *player = list.begin();
    CLinkNode *end = list.end();
    for (; player != end; player = player->next()) {
        if (player->m_catchF) {
            return true;
        }
        if (player->m_stunF) {
            return true;
        }
        if (!player->m_finishEndF) {
            return true;
        }
    }
    return false;
}

void CPlayer::procFinish()
{
    if (m_catchF) {
        procCatch();
    } else if (m_stunF) {
        procStun();
    }
    float turn = SubAngleMax(-45.0f, m_rotY, 5.0f / 3.0f);
    m_rotY += turn;
    if (HuAbs(turn) < 0.01f) {
        setMotion(0, false);
        m_finishEndF = true;
    } else {
        m_moveF = true;
    }
}

void CPlayer::procIntro()
{
    Vec target;
    Vec dir;
    float angle[4] = { 0.0f, 90.0f, 270.0f, 180.0f };
    float r = 800.0f;
    m_moveF = true;
    float deg = 45.0f + (180.0f + angle[m_playerNo]);
    float rad = M_PI * deg / 180.0;
    SetVec(&target, r * cos(rad), 0.0f, r * sin(rad));
    PSVECSubtract(&target, &m_pos, &dir);
    float dist = Mag(&dir);
    if (dist > 25.0f) {
        PSVECScale(&dir, &dir, 1.0f / dist);
        move(&dir);
    } else {
        float turn = SubAngleMax(0.0f, m_rotY, 5.0f / 3.0f);
        m_rotY += turn;
        if (HuAbs(turn) < 0.01f) {
            setProc(&CPlayer::procIdle);
        } else {
            int state = 18;
            m_state = state;
        }
        m_speed = 0.0f;
    }
    setMotion(0, false);
}

bool CPlayer::ResultAll()
{
    CPlayer *player = list.begin();
    CLinkNode *end = list.end();
    s16 charNo[4]; /* not used */
    bool draw = true;
    int i = 0;
    for (; player != end; player = player->next()) {
        charNo[i++] = player->m_charNo;
        if (player->m_winF) {
            player->startWin();
            draw = false;
        } else {
            player->startLose();
        }
    }
    return draw;
}

void CPlayer::startWin()
{
    HU3D_MODELID id = m_craneModel.id();
    Hu3DModelAttrReset(id, HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrSet(id, HU3D_MOTATTR_LOOP);
    Hu3DMotionStartEndSet(id, 391.0f, Hu3DMotionMaxTimeGet(id));
    Hu3DMotionTimeSet(id, 391.0f);
    setProc(&CPlayer::procWin);
}

void CPlayer::procWin() {}

void CPlayer::startLose()
{
    HU3D_MODELID id = m_craneModel.id();
    Hu3DModelAttrReset(id, HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrReset(id, HU3D_MOTATTR_LOOP);
    Hu3DMotionStartEndSet(id, 0.0f, 60.0f);
    Hu3DMotionTimeSet(id, 0.0f);
    setProc(&CPlayer::procLose);
}

void CPlayer::procLose() {}

void CPlayer::Update(CPlayer *player)
{
    HU3D_MODELID id = player->m_craneModel.id();
    Hu3DModelObjPosGet(id, "Crane05S", &player->m_cranePos);
    (player->*(player->m_proc))();
    player->m_frame++;
}

void CPlayer::updateModel()
{
    Vec rot;
    Vec pos;
    updateCrane(&rot);
    updateClaw(&pos, &rot);
    updateItem(&pos, &rot);
    updateNotice();
    updateSound();
}

void CPlayer::updateNotice()
{
    Vec pos;
    pos.x = m_pos.x;
    pos.y = 250.0f + m_pos.y;
    pos.z = m_pos.z;
    m_notice->setPos(&pos);
}

static const int s_moveSe[4] = { 0x67F, 0x680, 0x681, 0x682 };
static const Vec s_wakeOfs = { 0.0f, 0.0f, -200.0f };

void CPlayer::updateSound()
{
    if (m_moveF) {
        if (m_moveSe >= 0) {
            SetSePan(1, m_moveSe, &m_pos);
            SetSeVol(1, m_moveSe, &m_pos);
        } else {
            m_moveSe = PlaySeVolPan(1, s_moveSe[m_playerNo], &m_pos);
        }
    } else {
        HuAudFXStop(m_moveSe);
        m_moveSe = -1;
    }
    if ((m_frame & 7) == 0 && m_moveF) {
        m_moveF = false;
        Mtx m;
        Vec pos;
        PSMTXRotRad(m, 'y', 0.017453292f * m_rotY);
        PSMTXMultVec(m, (Vec *)&s_wakeOfs, &pos);
        pos.x += m_pos.x;
        pos.z += m_pos.z;
        new CWake(&pos, m_rotY);
    }
}

void CPlayer::updateCrane(Vec *rot)
{
    if (m_stunTime > 0 && m_swingF) {
        float angle = 360.0f * (m_stunTime & 31) / 32.0f - 180.0f;
        float r = m_stunTime / 10.0f;
        rot->x = r * cos(M_PI * angle / 180.0);
        rot->z = r * sin(M_PI * angle / 180.0);
    } else {
        m_swingF = false;
        rot->x = rot->z = 0.0f;
    }
    rot->y = m_rotY;
    m_craneModel.setRot(rot);
    m_craneModel.setPos(&m_pos);
}

static const int s_underSe[4] = { 0x69E, 0x69F, 0x6A0, 0x6A1 };

void CPlayer::updateClaw(Vec *pos, Vec *rot)
{
    HU3D_MODELID id = m_craneModel.id();
    Vec top;
    Hu3DModelObjPosGet(id, "Crane05S", &top);
    pos->x = top.x;
    pos->y = top.y;
    pos->z = top.z;
    pos->y -= m_depth;
    if (pos->y < 0.0f && (m_frame & 1) == 0) {
        new CRipple(pos, 250.0f);
    }
    m_clawModel.setRot(rot);
    m_clawModel.setPos(pos);
    if (m_sprayF) {
        m_sprayF = false;
        new CWaterSpray(pos);
    }
    if (pos->y < 100.0f) {
        if (!m_underF) {
            m_underF = true;
            new CSink(pos);
            PlaySeVolPan(1, s_underSe[m_playerNo], pos);
        }
    } else if (m_underF) {
        m_underF = false;
        new CSink(pos);
    }
    m_rope->setPos(&top, pos);
}

/* the model of the catch, or -1; the bomb is lit here */
HU3D_MODELID CPlayer::getItemModel(Vec *pos)
{
    HU3D_MODELID id = -1;
    if (m_itemF) {
        switch (m_item) {
            case CTreasure::TYPE_0:
                id = m_item0Model.id();
                break;
            case CTreasure::TYPE_1:
                id = m_item1Model.id();
                break;
            case CTreasure::TYPE_BOMB:
                id = m_bombModel.id();
                if (m_bombState == 0) {
                    m_bombState = 1;
                    Hu3DModelAttrReset(id, HU3D_MOTATTR_PAUSE);
                    Hu3DModelAttrSet(id, HU3D_MOTATTR_LOOP);
                    Hu3DMotionTimeSet(id, 0.0f);
                    Hu3DMotionSet(id, m_bombMotion[0]);
                }
                if (m_bombState == 2) {
                    m_bombState = 3;
                    Hu3DModelAttrReset(id, HU3D_MOTATTR_PAUSE);
                    Hu3DModelAttrSet(id, HU3D_MOTATTR_LOOP);
                    Hu3DMotionTimeSet(id, 0.0f);
                    Hu3DMotionSet(id, m_bombMotion[1]);
                    PlaySound3D(1, 0x3A1, pos);
                }
                break;
        }
    } else {
        m_bombModel.setAttr(HU3D_ATTR_DISPOFF);
        m_item0Model.setAttr(HU3D_ATTR_DISPOFF);
        m_item1Model.setAttr(HU3D_ATTR_DISPOFF);
    }
    return id;
}

/* TYPE_1's motion starts when it leaves the water */
void CPlayer::updateFloatItem(HU3D_MODELID id, float y)
{
    if (id == m_item1Model.id()) {
        if (y < 0.0f) {
            Hu3DMotionTimeSet(id, 0.0f);
            Hu3DModelAttrSet(id, HU3D_MOTATTR_PAUSE);
            m_floatF = false;
        } else if (!m_floatF) {
            m_floatF = true;
            Hu3DMotionTimeSet(id, 0.0f);
            Hu3DModelAttrReset(id, HU3D_MOTATTR_PAUSE);
            Hu3DModelAttrReset(id, HU3D_MOTATTR_LOOP);
        }
    }
}

/* t: 0 on the claw, 1 in the box behind the player */
void CPlayer::moveItem(HU3D_MODELID id, Vec *pos, Vec *rot, float t)
{
    Mtx m;
    Mtx mRot;
    Vec ofs = { 0.0f, 0.0f, -160.0f };
    Vec itemPos;
    Vec boxPos;
    float s = 1.0f - t;
    PSMTXRotRad(m, 'X', 0.017453292f * rot->x);
    PSMTXRotRad(mRot, 'Y', 0.017453292f * rot->y);
    PSMTXConcat(mRot, m, m);
    PSMTXRotRad(mRot, 'Z', 0.017453292f * rot->z);
    PSMTXConcat(mRot, m, m);
    PSMTXMultVecSR(m, &ofs, &boxPos);
    boxPos.x += m_pos.x;
    boxPos.y += m_pos.y;
    boxPos.z += m_pos.z;
    itemPos.x = pos->x * s + boxPos.x * t;
    itemPos.y = (pos->y - 170.0f) * s + boxPos.y * t;
    itemPos.z = pos->z * s + boxPos.z * t;
    Hu3DModelPosSet(id, itemPos.x, itemPos.y, itemPos.z);
    Hu3DModelRotSet(id, 0.0f, m_rotY, 0.0f);
}

static const int s_blastSe[4] = { 0x699, 0x69A, 0x69B, 0x69C };

void CPlayer::updateItem(Vec *pos, Vec *rot)
{
    HU3D_MODELID id = getItemModel(pos);
    if (id >= 0 && m_item >= 0) {
        if (m_catchFrame < 319.8f) {
            updateFloatItem(id, pos->y);
            if (id == m_item1Model.id() && pos->y > 0.0f) {
                Vec dropPos = *pos;
                dropPos.y -= 170.0f;
                new CWaterDrop(&dropPos);
            }
            Hu3DModelPosSet(id, pos->x, pos->y - 170.0f, pos->z);
            Hu3DModelRotSet(id, 0.0f, m_rotY, 0.0f);
            if (m_blastF == true && m_item == CTreasure::TYPE_BOMB) {
                Hu3DModelDispOff(id);
            } else {
                Hu3DModelDispOn(id);
            }
            if (m_blastStartF) {
                m_blastStartF = false;
                HU3D_MODELID blastId = m_blastModel.id();
                Vec blastPos = *pos;
                blastPos.y -= 170.0f;
                PlaySound3D(1, s_blastSe[m_playerNo], &blastPos);
                Hu3DModelPosSet(blastId, pos->x, pos->y - 170.0f, pos->z);
                Hu3DModelRotSet(blastId, 0.0f, m_rotY, 0.0f);
                Hu3DModelDispOn(blastId);
                Hu3DModelAttrReset(blastId, HU3D_MOTATTR_PAUSE);
                Hu3DModelAttrReset(blastId, HU3D_MOTATTR_LOOP);
                Hu3DMotionTimeSet(blastId, 0.0f);
            }
        } else {
            if (!m_clawOpenF) {
                m_clawOpenF = true;
                Hu3DMotionStartEndSet(m_clawModel.id(), 0.8 * m_clawTime, m_clawTime);
                Hu3DMotionTimeSet(m_clawModel.id(), 0.8 * m_clawTime);
            }
            float t = (m_catchFrame - 319.8f) / 12.0f;
            if (t > 1.0f) {
                t = 1.0f;
                CScore::getInstance()->setScore(m_playerNo, m_score);
            }
            moveItem(id, pos, rot, t);
        }
    }
}

/* a short pulse over a treasure, a long one from the bomb; without rumble, the notice instead */
void CPlayer::updateVibrate()
{
    int type = 0;
    bool rumble = checkRumble();
    if (m_vibrate > 0) {
        type = 2;
        m_vibrate--;
    }
    bool notice = false;
    if (m_newF) {
        m_newF = false;
        m_onWait = 12;
        notice = true;
    }
    if (m_onF) {
        m_onF = false;
        if (rumble) {
            m_onWait--;
            if (m_onWait > 0) {
                type = 1;
            } else if (m_onWait < -30.0f) {
                m_onWait = 12;
                notice = true;
            }
        } else {
            notice = true;
        }
    }
    if (notice && !rumble) {
        m_notice->show();
    }
    if (m_padNo >= 0 && type > 0) {
        if (type == 1) {
            omVibrate(m_playerNo, 20, 7, 3);
        } else {
            omVibrate(m_playerNo, 20, 20, 0);
        }
    }
    m_hitTime++;
}

void CPlayer::UpdateAfter(CPlayer *player)
{
    player->m_clampF = false;
    player->hitCheck();
    player->m_clampF |= player->clampArea();
    if (CGameObject::GetUpdateMode() == 2) {
        player->updateVibrate();
    }
    player->updateModel();
}

/* what separates two circles that touch: half of it each; false when they do not */
bool CPlayer::calcPush(Vec *a, Vec *b, Vec *pushA, Vec *pushB)
{
    static double s_dist = 100.0 * 2.3;
    double dx = b->x - a->x;
    double dz = b->z - a->z;
    double d = sqrt(dx * dx + dz * dz);
    if (d > s_dist || d == 0) {
        pushA->x = 0.0f;
        pushA->y = 0.0f;
        pushA->z = 0.0f;
        pushB->x = 0.0f;
        pushB->y = 0.0f;
        pushB->z = 0.0f;
        return false;
    }
    double nx = dx * s_dist / d;
    double nz = dz * s_dist / d;
    double mx = 0.5 * (b->x + a->x);
    double mz = 0.5 * (b->z + a->z);
    nx *= 0.5;
    nz *= 0.5;
    pushA->x = mx - nx - a->x;
    pushA->z = mz - nz - a->z;
    pushB->x = mx + nx - b->x;
    pushB->z = mz + nz - b->z;
    return true;
}

/* the cranes against each other: four circles along the hull and one under the arm */
void CPlayer::hitCheck()
{
    Vec circle[4] = { { 0.0f, 0.0f, 180.0f }, { 0.0f, 0.0f, 60.0f }, { 0.0f, 0.0f, -60.0f }, { 0.0f, 0.0f, -180.0f } };
    CPlayer *player = list.begin();
    CLinkNode *end = list.end();
    for (; player != end; player = player->next()) {
        if (this == player) {
            continue;
        }
        double dx = player->m_pos.x - m_pos.x;
        double dz = player->m_pos.z - m_pos.z;
        double d = sqrt(dx * dx + dz * dz);
        if (d > 900.0 || d == 0) {
            continue;
        }
        Mtx ma;
        Mtx mb;
        Vec ca[5];
        Vec cb[5];
        PSMTXRotRad(ma, 'y', 0.017453292f * m_rotY);
        PSMTXRotRad(mb, 'y', 0.017453292f * player->m_rotY);
        for (int i = 0; i < 4; i++) {
            PSMTXMultVec(ma, &circle[i], &ca[i]);
            PSMTXMultVec(mb, &circle[i], &cb[i]);
            ca[i].x += m_pos.x;
            ca[i].z += m_pos.z;
            cb[i].x += player->m_pos.x;
            cb[i].z += player->m_pos.z;
        }
        ca[4].x = 0.25 * (3.0f * m_cranePos.x + ca[0].x);
        ca[4].z = 0.25 * (3.0f * m_cranePos.z + ca[0].z);
        cb[4].x = 0.25 * (3.0f * player->m_cranePos.x + cb[0].x);
        cb[4].z = 0.25 * (3.0f * player->m_cranePos.z + cb[0].z);
        for (int j = 0; j < 5; j++) {
            for (int k = 0; k < 5; k++) {
                Vec pushA;
                Vec pushB;
                bool hit = calcPush(&ca[j], &cb[k], &pushA, &pushB);
                m_pos.x += pushA.x;
                m_pos.z += pushA.z;
                player->m_pos.x += pushB.x;
                player->m_pos.z += pushB.z;
                m_cranePos.x += pushA.x;
                m_cranePos.z += pushA.z;
                player->m_cranePos.x += pushB.x;
                player->m_cranePos.z += pushB.z;
                for (int n = 0; n < 5; n++) {
                    ca[n].x += pushA.x;
                    ca[n].z += pushA.z;
                    cb[n].x += pushB.x;
                    cb[n].z += pushB.z;
                }
                if (hit) {
                    bool se = false;
                    if ((float)m_hitTime > 30.0f) {
                        m_hitTime = 0;
                        se = true;
                    }
                    if ((float)player->m_hitTime > 30.0f) {
                        player->m_hitTime = 0;
                        se = true;
                    }
                    if (se) {
                        PlaySeVolPan(1, 0x687, &m_pos);
                    }
                }
            }
        }
        clampArea();
        player->clampArea();
    }
}

void CPlayer::setMotion(int no, bool once)
{
    HU3D_MODELID id = m_model.id();
    s16 &ref = m_mot_id.at(no);
    s16 motion = ref;
    if (m_motion != no) {
        Hu3DModelAttrReset(id, HU3D_MOTATTR_PAUSE);
        CharMotionShiftSet(m_charNo, motion, 0.0f, 8.0f, !once ? HU3D_MOTATTR_LOOP : 0);
        m_motion = no;
    }
}

void CPlayer::procIdle()
{
    m_unkA8 = 0;
    setMotion(0, false);
    if (CGameObject::GetUpdateMode() == 2) {
        setProc(&CPlayer::procPlay);
    }
}

void CPlayer::procPlay()
{
    bool catchF = false;
    m_unk9C = true;
    m_unkA8 = 0;
    int type = CTreasure::getInstance()->check(&m_pos);
    if (m_padNo < 0) {
        switch (m_comDif) {
            case 0:
                if ((CRandom::irandom() & 0xFF) == 0) {
                    catchF = true;
                }
                break;
            case 1:
                if ((CRandom::irandom() & 0xFF) == 0) {
                    catchF = true;
                }
                if (type >= 0) {
                    catchF = true;
                }
                break;
            case 2:
                if ((CRandom::irandom() & 0xFF) == 0) {
                    catchF = true;
                }
                if (type >= 0) {
                    catchF = true;
                }
                break;
            case 3:
                if ((CRandom::irandom() & 0x1FF) == 0) {
                    catchF = true;
                }
                if (type >= 0) {
                    catchF = true;
                }
                break;
        }
        m_onF = type >= 0 ? true : false;
        if (m_treasure != type) {
            m_treasure = type;
            if (m_treasure >= 0) {
                m_newF = true;
            }
        }
    } else {
        m_onF = type >= 0 ? true : false;
        if (m_treasure != type) {
            m_treasure = type;
            if (m_treasure >= 0) {
                m_newF = true;
            }
        }
        if (HuPadBtnDown[m_padNo] & PAD_BUTTON_A) {
            catchF = true;
        }
    }
    if (catchF) {
        startCatch();
    } else {
        Vec dir;
        getInput(&dir);
        if (dir.x * dir.x + dir.z * dir.z > 0.01) {
            m_moveF = true;
        }
        move(&dir);
        setMotion(0, false);
    }
}

static const int s_catchSe[4] = { 0x68E, 0x68F, 0x690, 0x691 };

void CPlayer::startCatch()
{
    int item = CTreasure::getInstance()->take(&m_pos);
    m_item = item;
    switch (m_item) {
        case CTreasure::TYPE_0:
        case CTreasure::TYPE_1: {
            HU3D_MODELID id = m_craneModel.id();
            Hu3DModelAttrReset(id, HU3D_MOTATTR_PAUSE);
            Hu3DModelAttrReset(id, HU3D_MOTATTR_LOOP);
            Hu3DMotionStartEndSet(id, 0.0f, 390.0f);
            Hu3DMotionTimeSet(id, 0.0f);
            id = m_boxModel.id();
            Hu3DModelAttrReset(id, HU3D_MOTATTR_PAUSE);
            Hu3DModelAttrReset(id, HU3D_MOTATTR_LOOP);
            Hu3DMotionTimeSet(id, 0.0f);
            break;
        }
        case CTreasure::TYPE_NONE:
        case CTreasure::TYPE_BOMB: {
            HU3D_MODELID id = m_craneModel.id();
            Hu3DModelAttrReset(id, HU3D_MOTATTR_PAUSE);
            Hu3DModelAttrReset(id, HU3D_MOTATTR_LOOP);
            Hu3DMotionStartEndSet(id, 0.0f, 240.0f);
            Hu3DMotionMaxTimeGet(id);
            Hu3DMotionTimeSet(id, 0.0f);
            break;
        }
    }
    m_catchF = true;
    m_bombState = 0;
    m_catchFrame = 0.0f;
    m_catchSeF = false;
    m_catchSe = PlaySeVolPan(1, s_catchSe[m_playerNo], &m_pos);
    setProc(&CPlayer::procCatch);
}

static const int s_boxSe[4] = { 0x693, 0x694, 0x695, 0x696 };

/* the claw goes down for s_downTime frames, closes, and comes up */
void CPlayer::procCatch()
{
    int frame = m_catchFrame++ - 79.8f;
    if (frame < 0) {
        m_itemF = false;
        return;
    }
    static int s_downTime = 33;
    if (!m_catchSeF && m_catchFrame > 306.0f) {
        PlaySound3D(1, s_boxSe[m_playerNo], &m_pos);
        m_catchSeF = true;
    }
    if (frame < s_downTime) {
        m_depth = 1700.0f * frame / 60.0f;
        m_clawCloseF = false;
        m_clawOpenF = false;
        m_itemF = false;
        m_catchTime = 0;
    } else {
        if (m_catchTime == 0) {
            m_sprayF = true;
            if (m_item == CTreasure::TYPE_0) {
                m_score++;
            }
            if (m_item == CTreasure::TYPE_1) {
                m_score += 3;
            }
        }
        if (m_catchTime == s_downTime) {
            m_sprayF = true;
        }
        m_catchTime++;
        if (!m_clawCloseF) {
            m_clawCloseF = true;
            HU3D_MODELID id = m_clawModel.id();
            Hu3DModelAttrReset(id, HU3D_MOTATTR_PAUSE);
            Hu3DModelAttrReset(id, HU3D_MOTATTR_LOOP);
            Hu3DMotionStartEndSet(id, 0.0f, m_clawTime / 2.0f);
            Hu3DMotionTimeSet(id, 0.0f);
            m_itemF = true;
        }
        frame = frame - (s_downTime + SecToFrameF(0.56f));
        if (frame < 0) {
            frame = 0;
        }
        m_depth = 1700.0f * (s_downTime - frame) / 60.0f;
        if (m_depth < 0.0f) {
            m_depth = 0.0f;
        }
    }
    if (Hu3DMotionEndCheck(m_craneModel.id())) {
        HuAudFXStop(m_catchSe);
        m_catchSe = -1;
        m_catchF = false;
        switch (m_item) {
            case CTreasure::TYPE_0:
            case CTreasure::TYPE_1:
                m_itemF = false;
                if (!m_finishF) {
                    setProc(&CPlayer::procPlay);
                }
                break;
            case CTreasure::TYPE_BOMB:
                m_stunF = true;
                m_blastF = false;
                m_unkD2 = false;
                m_stunTime = 180;
                if (!m_finishF) {
                    setProc(&CPlayer::procStun);
                }
                break;
            default:
                m_itemF = false;
                Hu3DMotionStartEndSet(m_clawModel.id(), 0.7 * m_clawTime, m_clawTime);
                Hu3DMotionTimeSet(m_clawModel.id(), 0.7 * m_clawTime);
                if (!m_finishF) {
                    setProc(&CPlayer::procRelease);
                }
                break;
        }
    } else {
        SetSePan(1, m_catchSe, &m_pos);
        SetSeVol(1, m_catchSe, &m_pos);
    }
}

/* the bomb blows up after one second */
void CPlayer::procStun()
{
    if (m_bombState == 1) {
        m_bombState = 2;
    }
    if (m_stunTime-- < 0) {
        m_stunTime = 0;
        m_stunF = false;
        m_itemF = false;
        m_blastF = false;
        if (!m_finishF) {
            setProc(&CPlayer::procPlay);
        }
    }
    if (m_stunTime == SecToFrameF(2.0f)) {
        Hu3DMotionStartEndSet(m_clawModel.id(), 0.7 * m_clawTime, m_clawTime);
        Hu3DMotionTimeSet(m_clawModel.id(), 0.7 * m_clawTime);
        m_vibrate = 30;
        m_blastF = true;
        m_blastStartF = true;
        m_swingF = true;
    }
}

void CPlayer::procRelease()
{
    if (Hu3DMotionEndCheck(m_clawModel.id())) {
        setProc(&CPlayer::procPlay);
    }
}

bool CPlayer::move(Vec *dir)
{
    m_speed = PSVECMag(dir);
    if (m_speed < 0.01f) {
        Hu3DMotionSpeedSet(m_model.id(), 1.0f);
        return false;
    }
    float speed = m_speed;
    if (m_speed < 0.5) {
        speed = 2.0f * m_speed;
    }
    Hu3DMotionSpeedSet(m_model.id(), speed);
    m_targetRotY = 180.0 * (atan2(dir->x, dir->z) / M_PI);
    m_rotY += SubAngleMax(m_targetRotY, m_rotY, 5.0f / 3.0f);
    float rad = M_PI * m_rotY / 180.0;
    Vec front;
    SetVec(&front, sin(rad), 0.0f, cos(rad));
    float dot = PSVECDotProduct(&front, dir);
    if (dot < 0.0f) {
        return true;
    }
    float step = 7.0f;
    step *= 5.0 / 3.0 * dot;
    Vec v;
    PSVECScale(&front, &v, step * m_speed);
    PSVECAdd(&v, &m_pos, &m_pos);
    return true;
}

/* for each quarter of the sea, the other three */
static const int s_nextArea[4][3] = { { 1, 2, 3 }, { 0, 2, 3 }, { 1, 0, 3 }, { 1, 2, 0 } };
static const Vec s_areaPos[4] = {
    { -1100.0f, 0.0f, -1100.0f },
    { 0.0f, 0.0f, -1100.0f },
    { -1100.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
};

void CPlayer::setComTarget()
{
    switch (m_comDif) {
        case 0:
            m_comPos.x = 100.0 * (11.0 * (2.0f * (CRandom::randomMantissa() - 0.5f)));
            m_comPos.y = 0.0f;
            m_comPos.z = 100.0 * (11.0 * (2.0f * (CRandom::randomMantissa() - 0.5f)));
            break;
        case 3:
            if (CRandom::irandom() & 1) {
                m_comTarget = CTreasure::getInstance()->getNearestPos(&m_comPos, &m_pos, m_comTarget);
                break;
            }
        case 2:
            if (CRandom::irandom() & 1) {
                m_comTarget = CTreasure::getInstance()->getRandomPos(&m_comPos);
                break;
            }
        case 1: {
            int now = (m_pos.x < 0.0f ? 0 : 1) + (m_pos.y < 0.0f ? 0 : 2); /* y, not z: retail bug */
            int no = ((CRandom::irandom() & 0xFFFF) * 3) >> 16;
            int area = s_nextArea[now][no];
            m_comPos.x = s_areaPos[area].x + 100.0 * (11.0 * CRandom::randomMantissa());
            m_comPos.y = 0.0f;
            m_comPos.z = s_areaPos[area].z + 100.0 * (11.0 * CRandom::randomMantissa());
            break;
        }
    }
    m_comTime = 300;
}

void CPlayer::getComInput(Vec *dir)
{
    PSVECSubtract(&m_comPos, &m_pos, dir);
    float dist = Mag(dir);
    if (dist > 20.0f) {
        PSVECScale(dir, dir, 1.0f / dist);
        if (--m_comTime < 0) {
            setComTarget();
        }
    } else {
        dir->x = dir->z = 0.0f;
        setComTarget();
    }
}

void CPlayer::getInput(Vec *dir)
{
    dir->x = 0.0f;
    dir->y = 0.0f;
    dir->z = 0.0f;
    if (CGameObject::GetUpdateMode() == 2) {
        float x = 0.0f;
        float y = 0.0f;
        if (m_padNo < 0) {
            getComInput(dir);
            if (m_comDif == 1) {
                PSVECScale(dir, dir, 0.6f);
            }
            if (m_comDif == 2) {
                PSVECScale(dir, dir, 0.7f);
            }
            if (m_comDif == 3) {
                PSVECScale(dir, dir, 0.8f);
            }
        } else {
            x = HuPadStkXf[m_padNo];
            y = HuPadStkYf[m_padNo];
            SetVec(dir, x, 0.0f, -y);
        }
    }
}

bool CPlayer::clampArea()
{
    bool hit = false;
    if (m_pos.x > 1100.0f) {
        m_pos.x = 1100.0f;
        hit = true;
    }
    if (m_pos.z > 950.0f) {
        m_pos.z = 950.0f;
        hit = true;
    }
    if (m_pos.x < -1100.0f) {
        m_pos.x = -1100.0f;
        hit = true;
    }
    if (m_pos.z < -1100.0f) {
        m_pos.z = -1100.0f;
        hit = true;
    }
    return hit;
}

float CPlayer::getRingAngle()
{
    float x = m_pos.x;
    float z = m_pos.z;
    float angle = 90.0 + 180.0 * (atan2(x, z) / M_PI);
    if (angle > 180.0f) {
        angle -= 360.0f;
    }
    return angle;
}

bool CPlayer::checkRumble()
{
    return CPlayerInfo::CheckNoRumble();
}

} // namespace m611
