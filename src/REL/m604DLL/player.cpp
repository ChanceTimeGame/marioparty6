/* player.cpp -- CPlayer, the base, and the players of the two games: CPlayerDay climbs, CPlayerNight falls. */
#include "REL/m604DLL/player.h"
#include "REL/m604DLL/patapata.h"
#include "REL/m604DLL/camera_obj.h"
#include "REL/m604DLL/vec.h"
#include "REL/m604DLL/confetti.h"
#include "REL/m604DLL/input.h"
#include "REL/m604DLL/intro.h"
#include "REL/m604DLL/minigame.h"
#include "REL/m604DLL/score.h"
#include "REL/m604DLL/splash.h"

#define ABS(x) (((x) < 0) ? -(x) : (x))

namespace m604 {

static const s16 s_camBit[4] = { 1, 2, 4, 8 };

/* a turned towards b by the part t of the shorter way round, in degrees */
float LerpAngle(float a, float b, float t)
{
    float diff = fmod(b - a, 360.0);
    if (diff < 0.0f) {
        diff += 360.0f;
    }
    if (diff > 180.0f) {
        diff -= 360.0f;
    }
    float angle = fmod(a + t * diff, 360.0);
    if (angle < 0.0f) {
        angle += 360.0f;
    }
    return angle;
}

float GetYaw(const Vec *dir)
{
    return 180.0 * atan2(dir->x, dir->z) / M_PI;
}

CPlayer::CPlayer(int no)
    : m_no(no), m_row(-1), m_motion(-1), m_turning(1), m_charNo(GwPlayerConf[no].charNo), m_turnState(0), m_unk50(0.0f),
      m_unk54(0), m_jumpTime(0.0f), m_finish(false), m_groundTime(0.0f), m_frame(0), m_unk6C(0), m_mot_id(),
      m_model(new CModel(GwPlayerConf[no].charNo, 3)), m_itemModel(0), m_unk9C(false), m_airTime(0.0f),
      m_finishTime(0.0f)
{
    insertBack(ASet<CPlayer>::instance());
    m_mot_id.clear();
    m_mot_id.reserve(NUMBEROF_MOTION);
    addMotion(0x930000);
    addMotion(0x930001);
    addMotion(0x930002);
    addMotion(0x930003);
    addMotion(0x930003);
    addMotion(0x930022);
    addMotion(0x930004);
    addMotion(0x930006);
    addMotion(0x930007);
    addMotion(0x93003F);
    addMotion(0x8E005D);
#line 93
    assert(m_mot_id.size() == NUMBEROF_MOTION);
    CharMotionDataClose(m_charNo);
    m_model->setLayer(3);
    m_model->setCamera(s_camBit[no]);
    m_model->setShadow();
    m_shadow = true;
    CharEffectLayerSet(5);
    setMotion(0, false, false, 4.0f);
    SetVec(&m_pos, 0.0f, 0.0f, 0.0f);
    SetVec(&m_rot, 0.0f, 0.0f, 0.0f);
    SetVec(&m_vel, 0.0f, 0.0f, 0.0f);
    setProc(&CPlayer::procIdle);
    m_night = GWMgTimeGet();
    createItem();
    CharModelStepSet(m_charNo, 0);
    Hu3DMotionAttrSet(m_mot_id.at(10), 1);
    CharMotionUpdateSet(m_charNo, 0x930001, FALSE);
    CharMotionUpdateSet(m_charNo, 0x930002, FALSE);
    CharMotionUpdateSet(m_charNo, 0x930004, FALSE);
    static const int s_pan[4] = { 48, 56, 72, 80 };
    static const int s_se[4] = { 0x639, 0x63A, 0x63B, 0x63C };
    CharModelVoicePanSet(m_charNo, s_pan[no]);
    m_seNo = HuAudFXPlay(s_se[no]);
    HuAudFXPanning(m_seNo, s_pan[no]);
    HuAudFXVolSet(m_seNo, 0);
}

void CPlayer::procIdle() {}

CPlayer::~CPlayer()
{
    HuAudFXStop(m_seNo);
    deleteItem();
}

void CPlayer::addMotion(unsigned int dataNum)
{
    s16 motion = CharMotionCreate(m_charNo, dataNum);
    m_mot_id.push_back(motion);
}

void CPlayer::setMotion(int no, bool force, bool once, float shift)
{
    HU3D_MODELID id = m_model->id();
    s16 motion = m_mot_id.at(no);
    if (m_motion != no || force) {
        Hu3DModelAttrReset(id, HU3D_MOTATTR_PAUSE);
        CharMotionShiftSet(m_charNo, motion, 0.0f, shift, !once ? HU3D_MOTATTR_LOOP : 0);
        m_motion = no;
        if (no == 5) {
            HuAudFXVolSet(m_seNo, 127);
            CharFXPlay(m_charNo, 0x246);
        } else {
            HuAudFXVolSet(m_seNo, 0);
        }
    }
}

int CPlayer::getMotion() const
{
    return m_motion;
}

bool CPlayer::isCom() const
{
    return (bool)(GwPlayerConf[m_no].type != 0);
}

/* the item appears at the player's hook; it keeps its distance from the player */
void CPlayer::showItem()
{
    s16 id = m_model->id();
    char *hook = CharModelItemHookGet(m_charNo, 8, 4);
    Vec pos;
    Hu3DModelObjPosGet(m_model->id(), hook, &pos);
    PSVECSubtract(&pos, &m_pos, &m_itemOfs);
    m_itemModel->setAttr(HU3D_MOTATTR_PAUSE);
    m_itemModel->resetAttr(HU3D_ATTR_DISPOFF);
    m_itemModel->setMotTime(0.0f);
}

void CPlayer::createItem()
{
    static const unsigned int s_itemModel[2] = { 0x3F0030, 0x3F0019 };
    Vec pos = { 0.0f, 0.0f, 0.0f };
    m_itemModel.reset(new CModel(s_itemModel[m_night]));
    m_itemModel->setAttr(HU3D_MOTATTR_PAUSE);
    m_itemModel->setAttr(HU3D_ATTR_DISPOFF);
    m_itemModel->setCamera(s_camBit[m_no]);
    m_itemModel->setLayer(3);
    m_itemModel->setScale(0.0f);
    m_itemModel->setPos(&pos);
    m_itemModel->resetShadow();
    m_itemScale = 0.0f;
    m_angle = 0.0f;
    SetVec(&m_itemPos, 0.0f, 0.0f, 0.0f);
}

void CPlayer::deleteItem()
{
    if (1.0f == m_itemScale) {
        m_itemModel.reset(0);
    }
}

/* turns the player to the camera, then stands still */
void CPlayer::procTurn()
{
    switch (m_turnState) {
    case 0:
        if (m_motion != 0 && m_motion != 6 && m_motion != 2) {
            setMotion(6, false, true, 16.0f);
        }
        m_turnState++;
    case 1:
        if (m_motion == 6 && !CharMotionEndCheck(m_charNo)) {
            break;
        }
        setMotion(1, false, false, 4.0f);
        m_turnState++;
    case 2: {
        CCameraObj *camera = CCameraObj::getInstance();
        float yaw = camera->getYaw(m_no);
        m_rot.y += (yaw - m_rot.y) / 12.0f;
        if (ABS(yaw - m_rot.y) > 1.0f) {
            break;
        }
        setMotion(0, false, false, 4.0f);
        m_turning = 0;
        setProc(&CPlayer::procFaceCamera);
        m_turnState = 4;
        break;
    }
    }
}

/* the item bobs above the final height */
void CPlayer::procFaceCamera()
{
    CCameraObj *camera = CCameraObj::getInstance();
    float yaw = camera->getYaw(m_no);
    m_rot.y += (yaw - m_rot.y) / 12.0f;
    if (m_score != 0) {
        m_angle += 2.0f;
        m_pos.y = m_score * 100 + 100.0 * (0.3f * sin(M_PI * m_angle / 180.0));
        PSVECAdd(&m_pos, &m_itemOfs, &m_itemPos);
        m_itemModel->setPos(&m_itemPos);
    }
    m_turning = 0;
}

CInput *CPlayerDay::CreateInput(CPlayer *player, int no)
{
    if (GwPlayerConf[no].type) {
        return new CInputDay(player, GwPlayerConf[no].comDif);
    }
    return new CInputPad(player);
}

CPlayerDay::CPlayerDay(int no)
    : CPlayer(no), m_input(CreateInput(this, no)), m_trail(0), m_splash(0)
{
    m_score = 0;
    m_trail.reset(new CTrail(&m_pos, s_camBit[no]));
    if (m_no == 0) {
        m_pos.x = -400.0f;
        m_pos.y = 100.0f;
        m_rot.y = 45.0f;
        m_splash.reset(new CSplash(no));
    }
}

CPlayerDay::~CPlayerDay() {}

void CPlayerDay::update()
{
    if (m_proc) {
        (this->*m_proc)();
    }
    m_pos.z = -35.0f;
    m_model->setPos(&m_pos);
    m_model->setRot(&m_rot);
    if (m_motion == 3 && m_jumpTime < 0.3f) {
        m_trail->addPoint(&m_pos);
    }
    m_unk6C++;
    if (m_pos.y < 1000.0f) {
        if (m_shadow == false) {
            m_model->setShadow();
            m_shadow = true;
        }
    } else if (m_shadow == true) {
        m_model->resetShadow();
        m_shadow = false;
    }
    CCameraObj *camera = CCameraObj::getInstance();
    Vec cur = camera->getPos(m_no);
    Vec pos;
    Vec target;
    pos.x = target.x = m_pos.x;
    pos.z = target.z = m_pos.z;
    if (m_finish == false) {
        pos.y = target.y = 300.0f + m_pos.y;
    } else if (m_turnState == 4) {
        pos.y = target.y = cur.y;
    } else {
        pos.y = target.y = m_pos.y;
    }
    if (pos.y < 300.0f) {
        pos.y = target.y = 300.0f;
    }
    pos.z = 2500.0f + m_pos.z;
    pos.x = target.x = 0.4f * m_pos.x;
    camera->setView(m_no, &target, &pos);
    if (m_finish != true) {
        CScore *score = CScore::getInstance();
        score->setScore(m_no, m_score);
    }
}

/* player 1 rides the intro's model in, jumps off it into the ground and gets up */
void CPlayerDay::procIntro()
{
    if (m_no != 0) {
        return;
    }
    float time = m_frame / 60.0f;
    if (time > 3.0f) {
        return;
    }
    CIntro *intro = CIntro::getInstance();
    Vec pos = intro->getPos();
    if (m_frame == 0) {
        SetVec(&m_pos, pos);
    }
    if (m_frame == 60) {
        setMotion(3, false, true, 4.0f);
        m_unk6C = 0;
    }
    if (m_frame == 110) {
        Vec splashPos = { 0.0f, -50.0f, 0.0f };
        m_splash->start(&splashPos);
    }
    if (m_frame == 119) {
        setMotion(6, false, true, 4.0f);
    }
    if (m_motion == 6 && CharMotionEndCheck(m_charNo) == TRUE) {
        setMotion(1, false, false, 4.0f);
    }
    if (m_motion == 1) {
        m_rot.y += -m_rot.y / 12.0f;
    }
    if (m_frame < 60) {
        SetVec(&m_pos, pos);
    } else {
        m_vel.y = 15.0f - 70.0f * (0.5f * (time - 1.0f));
        m_pos.y += m_vel.y;
        m_pos.x += 250.0f / 60.0f;
        if (m_pos.y < 0.0f) {
            m_pos.y = 0.0f;
        }
        if (m_pos.x > 0.0f) {
            m_pos.x = 0.0f;
        }
    }
    if (m_frame == 175) {
        m_splash.reset(0);
        setMotion(0, false, false, 4.0f);
    }
    m_frame++;
}

void CPlayerDay::procStart()
{
    setMotion(0, false, false, 4.0f);
    setProc(&CPlayerDay::procPlay);
}

/* the stick runs, A jumps; rows are landed on from above and bumped into from below */
void CPlayerDay::procPlay()
{
    int no = m_no;
    Vec old = m_pos;
    CInput *input = m_input.get();
    input->update();
    u32 btn = input->m_data.btn;
    Vec stick; /* on the xz plane, the magnitude in y */
    stick.x = input->m_data.x;
    stick.z = -input->m_data.y;
    stick.y = input->m_data.mag;
    SetVec(&m_vel, 0.0f, 0.0f, 0.0f);
    HU3D_MODELID id = m_model->id();
    float mag = stick.y;
    if (0.0f != mag) {
        m_rot.y = LerpAngle(m_rot.y, GetYaw(&stick), 0.2f);
    }
    float angle = M_PI * m_rot.y / 180.0;
    float speed = 0.0f;
    if (m_motion == 3) {
        speed = 500.0 / 60.0 * mag;
    } else if (0.0f != mag) {
        if (m_motion != 5) {
            setMotion(2, false, false, 4.0f);
        }
        speed = 500.0 / 60.0 * mag;
    } else if (m_motion != 5) {
        setMotion(0, false, false, 4.0f);
    }
    m_vel.x = speed * sin(angle);
    m_vel.z = speed * cos(angle);
    if ((btn & PAD_BUTTON_A) && 0.0f != m_groundTime && (m_motion == 0 || m_motion == 6 || m_motion == 2)) {
        setMotion(3, false, true, 4.0f);
        m_jumpTime = 0.0f;
        m_groundTime = 0.0f;
        m_airTime = 0.0f;
        m_trail->start(&m_pos);
        m_unk6C = 0;
    }
    if (m_motion == 3 && m_jumpTime <= 0.55f) {
        m_jumpTime += 1.0 / 60.0;
        m_vel.y = 50.0f - 125.0f * m_jumpTime;
    } else {
        m_vel.y = -18.75f;
    }
    PSVECAdd(&m_pos, &m_vel, &m_pos);
    int row;
    if (m_vel.y < 0.0f) {
        Vec hit;
        Vec to = m_pos;
        to.y += -10.0f;
        Vec from = old;
        from.y += 10.0f;
        CPatapataSet *set = CPatapataSet::getInstance();
        int ret = set->checkHit(0, no, &row, &from, &to, &hit);
        if (ret != -1) {
            if (ret == 0) {
                SetVec(&m_pos, hit);
                if (m_motion != 0 && (m_motion == 3 || m_motion == 5)) {
                    if (m_motion == 5) {
                        HuAudFXVolSet(m_seNo, 0);
                        omVibrate(no, 20, 7, 3);
                    }
                    setMotion(6, false, true, 4.0f);
                    m_airTime = 0.0f;
                }
            } else {
                SetVec(&m_pos, hit);
                if (m_motion != 0 && (m_motion == 3 || m_motion == 5)) {
                    if (m_motion == 5) {
                        HuAudFXVolSet(m_seNo, 0);
                        omVibrate(no, 20, 7, 3);
                    }
                    setMotion(6, false, true, 4.0f);
                    m_airTime = 0.0f;
                }
            }
            m_groundTime += 1.0 / 60.0;
            m_row = row;
        } else {
            if (m_motion != 5) {
                if (m_airTime > 0.7f && m_pos.y > 0.0f) {
                    setMotion(5, false, false, 4.0f);
                } else {
                    m_airTime += 1.0 / 60.0;
                }
            }
            m_groundTime = 0.0f;
        }
    }
    if (m_vel.y > 0.0f) {
        Vec hit;
        Vec to = m_pos;
        to.y += 90.0f;
        Vec from = old;
        from.y += 80.0f;
        CPatapataSet *set = CPatapataSet::getInstance();
        int ret = set->checkHit(1, no, &row, &from, &to, &hit);
        if (ret != -1) {
            if (ret == 0) {
                Vec rot = { 0.0f, 0.0f, 0.0f };
                CharEffectHitCreate(s_camBit[no], &m_pos, &rot);
                m_pos.y += -20.0f;
                m_jumpTime = 1.0f;
                setMotion(5, false, false, 4.0f);
            }
        }
    }
    if (m_pos.y < 0.0f) {
        if (m_motion != 0 && (m_motion == 3 || m_motion == 5)) {
            if (m_motion == 5) {
                omVibrate(no, 20, 7, 3);
            }
            setMotion(6, false, true, 16.0f);
            m_airTime = 0.0f;
        }
        m_pos.y = 0.0f;
        m_row = -1;
        m_groundTime += 1.0 / 60.0;
    }
    if (m_pos.x < -170.0f) {
        m_pos.x = -170.0f;
    }
    if (m_pos.x > 170.0f) {
        m_pos.x = 170.0f;
    }
    if (m_motion == 6 && CharMotionEndCheck(m_charNo) == TRUE) {
        setMotion(0, false, false, 4.0f);
    }
    m_score = (50.0f + m_pos.y) / 100.0f;
}

/* the item appears; the player moves to the middle at the height that was scored */
void CPlayerDay::procFinish()
{
    CCameraObj *camera = CCameraObj::getInstance();
    float yaw = camera->getYaw(m_no);
    m_rot.y += (yaw - m_rot.y) / 12.0f;
    bool end = true;
    switch (m_turnState) {
    case 0:
        m_finishTime += 1.0 / 60.0;
        if (m_finishTime < 0.4f) {
            return;
        }
        m_turnState++;
    case 1:
        m_climb = (m_score * 100 - m_pos.y) / 180.0f;
        m_jumpTime = 0.0f;
        m_turnState++;
        break;
    case 2:
        if (m_score != 0) {
            showItem();
        } else {
            setMotion(0, false, false, 4.0f);
        }
        m_turnState++;
    case 3:
        if (ABS(m_pos.y - m_score * 100) > 2.0f) {
            m_pos.y += m_climb;
            end = false;
        }
        m_pos.x += 0.05f * -m_pos.x;
        if (ABS(m_pos.x) > 10.0f) {
            end = false;
        }
        if (m_score != 0 && m_itemScale < 1.0f) {
            end = false;
        }
        if (end) {
            setProc(&CPlayerDay::procFaceCamera);
            m_turnState++;
        }
        break;
    }
    if (m_score != 0) {
        PSVECAdd(&m_pos, &m_itemOfs, &m_itemPos);
        m_itemModel->setPos(&m_itemPos);
        float scale = m_itemScale;
        scale += 1.0 / 60.0;
        if (scale > 1.0f) {
            scale = 1.0f;
        }
        m_itemModel->setScale(scale);
        m_itemScale = scale;
    }
}

/* down to the ground while the item flies off */
void CPlayerDay::procLose()
{
    m_pos.y -= 400.0 / 60.0;
    m_itemPos.y += 20.0f;
    m_itemModel->setPos(&m_itemPos);
    HU3D_MODELID id = m_itemModel->id();
    if (Hu3DMotionEndCheck(id) == TRUE) {
        m_itemModel->setAttr(HU3D_ATTR_DISPOFF);
    }
    if (m_pos.y < 0.0f) {
        setMotion(8, false, true, 4.0f);
        m_pos.y = 0.0f;
    }
}

void CPlayerDay::setResult(bool win)
{
    if (win) {
        CharFXPlay(m_charNo, 0x241);
        setMotion(10, false, false, 4.0f);
        CMinigameCore::AddWinner(m_no);
    } else if (m_score != 0) {
        int pan[4] = { 48, 56, 72, 80 };
        HuAudFXPlayPan(0x63D, pan[m_no]);
        setMotion(5, false, false, 4.0f);
        CharModelVoiceVolSet(m_charNo, 0);
        m_itemModel->resetAttr(HU3D_MOTATTR_PAUSE);
        setProc(&CPlayerDay::procLose);
        m_unk9C = true;
        omVibrate(m_no, 90, 7, 3);
    } else {
        setMotion(8, false, true, 4.0f);
    }
}

void CPlayerDay::finish()
{
    m_finish = true;
    if (m_score != 0) {
        setMotion(9, false, false, 8.0f);
        setProc(&CPlayerDay::procFinish);
    } else {
        setProc(&CPlayerDay::procTurn);
        m_pos.y = 0.0f;
        m_score = 0;
    }
}

CInput *CPlayerNight::CreateInput(CPlayer *player, int no)
{
    if (GwPlayerConf[no].type) {
        return new CInputNight(player, GwPlayerConf[no].comDif);
    }
    return new CInputPad(player);
}

CPlayerNight::CPlayerNight(int no)
    : CPlayer(no), m_input(CreateInput(this, no)), m_confetti(0)
{
    m_score = 200;
    setMotion(9, false, false, 4.0f);
    m_confetti.reset(new CConfetti(&m_pos, s_camBit[no]));
    m_pos.y = 26000.0f;
}

CPlayerNight::~CPlayerNight() {}

void CPlayerNight::update()
{
    if (m_proc) {
        (this->*m_proc)();
    }
    m_pos.z = -35.0f;
    m_model->setPos(&m_pos);
    m_model->setRot(&m_rot);
    if (m_motion == 4) {
        m_confetti->start(&m_pos);
    } else {
        m_confetti->stop();
    }
    m_unk6C++;
    if (m_pos.y < 1000.0f) {
        if (m_shadow == false) {
            Hu3DModelShadowSet(m_model->id());
            Hu3DModelShadowDispOn(m_model->id());
            m_shadow = true;
        }
    } else if (m_shadow == true) {
        Hu3DModelShadowReset(m_model->id());
        Hu3DModelShadowDispOff(m_model->id());
        m_shadow = false;
    }
    CCameraObj *camera = CCameraObj::getInstance();
    Vec cur = camera->getPos(m_no);
    Vec pos;
    Vec target;
    pos.x = target.x = m_pos.x;
    pos.z = target.z = m_pos.z;
    if (m_finish == false) {
        pos.y = target.y = m_pos.y - 200.0f;
    } else if (m_turnState == 4) {
        pos.y = target.y = cur.y;
    } else {
        pos.y = target.y = m_pos.y;
    }
    if (pos.y < 300.0f) {
        pos.y = target.y = 300.0f;
    }
    pos.z = 2500.0f + m_pos.z;
    pos.x = target.x = 0.4f * m_pos.x;
    camera->setView(m_no, &target, &pos);
    if (m_finish != true) {
        CScore *score = CScore::getInstance();
        score->setScore(m_no, m_score);
    }
}

/* the players hang from their items high above the course */
void CPlayerNight::procIntro()
{
    if (m_frame == 1) {
        showItem();
        m_itemModel->setScale(1.0f);
    }
    m_frame++;
    if (m_frame < 30.0f) {
        return;
    }
    float div = 12.0f;
    float time = m_frame - 30.0f;
    float y = 50.0 * sin(M_PI * (5.0f * time) / 180.0);
    float rate = 1.0f - (0.2f * m_frame - 30.0f) / div;
    if (rate < 0.4f) {
        rate = 0.4f;
    }
    y *= rate;
    float posY = 20000.0f + y;
    m_pos.y += (posY - m_pos.y) / div;
    PSVECAdd(&m_pos, &m_itemOfs, &m_itemPos);
    m_itemModel->setPos(&m_itemPos);
}

void CPlayerNight::procStart()
{
    setMotion(0, false, false, 4.0f);
    m_confetti->initAll();
    int pan[4] = { 48, 56, 72, 80 };
    HuAudFXPlayPan(0x63D, pan[m_no]);
    m_itemModel->resetAttr(HU3D_MOTATTR_PAUSE);
    setProc(&CPlayerNight::procPlay);
}

/* the stick runs, A jumps; rows are landed on from above and bumped into from below */
void CPlayerNight::procPlay()
{
    HU3D_MODELID itemId = m_itemModel->id();
    if (Hu3DMotionEndCheck(itemId) == TRUE) {
        m_itemModel->setAttr(HU3D_ATTR_DISPOFF);
    }
    int no = m_no;
    Vec old = m_pos;
    CInput *input = m_input.get();
    input->update();
    u32 btn = input->m_data.btn;
    Vec stick; /* on the xz plane, the magnitude in y */
    stick.x = input->m_data.x;
    stick.z = -input->m_data.y;
    stick.y = input->m_data.mag;
    SetVec(&m_vel, 0.0f, 0.0f, 0.0f);
    HU3D_MODELID id = m_model->id();
    float mag = stick.y;
    if (0.0f != mag) {
        m_rot.y = LerpAngle(m_rot.y, GetYaw(&stick), 0.2f);
    }
    float angle = M_PI * m_rot.y / 180.0;
    float speed = 0.0f;
    if (m_motion == 3) {
        speed = 500.0 / 60.0 * mag;
    } else if (0.0f != mag) {
        if (m_motion != 5 && m_motion != 4) {
            setMotion(2, false, false, 4.0f);
        }
        speed = 500.0 / 60.0 * mag;
    } else if (m_motion != 5 && m_motion != 4) {
        setMotion(0, false, false, 4.0f);
    }
    m_vel.x = speed * sin(angle);
    m_vel.z = speed * cos(angle);
    if ((btn & PAD_BUTTON_A) && 0.0f != m_groundTime && (m_motion == 0 || m_motion == 6 || m_motion == 2)) {
        setMotion(3, false, true, 4.0f);
        m_jumpTime = 0.0f;
        m_groundTime = 0.0f;
        m_airTime = 0.0f;
    }
    if (m_motion == 3 && m_jumpTime <= 0.55f) {
        m_jumpTime += 1.0 / 60.0;
        m_vel.y = 50.0f - 125.0f * m_jumpTime;
    } else {
        m_vel.y = -18.75f;
    }
    PSVECAdd(&m_pos, &m_vel, &m_pos);
    int row;
    if (m_vel.y < 0.0f) {
        Vec hit;
        Vec to = m_pos;
        to.y += -10.0f;
        Vec from = old;
        from.y += 10.0f;
        CPatapataSet *set = CPatapataSet::getInstance();
        int ret = set->checkHit(0, no, &row, &from, &to, &hit);
        if (ret != -1) {
            if (ret == 0) {
                SetVec(&m_pos, hit);
                if (m_motion != 0 && (m_motion == 3 || m_motion == 5 || m_motion == 4)) {
                    if (m_motion == 5 || m_motion == 4) {
                        omVibrate(no, 20, 7, 3);
                    }
                    setMotion(6, false, true, 4.0f);
                    m_airTime = 0.0f;
                }
            } else {
                SetVec(&m_pos, hit);
                if (m_motion != 0 && (m_motion == 3 || m_motion == 5 || m_motion == 4)) {
                    if (m_motion == 5 || m_motion == 4) {
                        omVibrate(no, 20, 7, 3);
                    }
                    setMotion(6, false, true, 4.0f);
                    m_airTime = 0.0f;
                }
            }
            m_groundTime += 1.0 / 60.0;
            m_row = row;
        } else {
            if (m_motion != 5 && m_airTime > 0.7f && m_pos.y > 0.0f) {
                setMotion(4, false, true, 2.0f);
            }
            if (m_motion != 3) {
                setMotion(4, false, true, 2.0f);
            }
            m_groundTime = 0.0f;
        }
    }
    if (m_vel.y > 0.0f) {
        Vec hit;
        Vec to = m_pos;
        to.y += 90.0f;
        Vec from = old;
        from.y += 80.0f;
        CPatapataSet *set = CPatapataSet::getInstance();
        int ret = set->checkHit(1, no, &row, &from, &to, &hit);
        if (ret != -1) {
            if (ret == 0) {
                Vec rot = { 0.0f, 0.0f, 0.0f };
                CharEffectHitCreate(s_camBit[no], &m_pos, &rot);
                m_pos.y += -20.0f;
                m_jumpTime = 1.0f;
                setMotion(5, false, false, 4.0f);
            }
        }
    }
    if (m_pos.y < 0.0f) {
        setProc(&CPlayerNight::procTurn);
        omVibrate(no, 20, 7, 3);
        m_pos.y = 0.0f;
        m_score = 0;
        return;
    }
    if (m_pos.x < -170.0f) {
        m_pos.x = -170.0f;
    }
    if (m_pos.x > 170.0f) {
        m_pos.x = 170.0f;
    }
    if (m_motion == 6 && CharMotionEndCheck(m_charNo) == TRUE) {
        setMotion(0, false, false, 4.0f);
    }
    m_score = (50.0f + m_pos.y) / 100.0f;
}

/* the item appears; the player moves to the middle at the height that was scored */
void CPlayerNight::procFinish()
{
    CCameraObj *camera = CCameraObj::getInstance();
    float yaw = camera->getYaw(m_no);
    m_rot.y += (yaw - m_rot.y) / 12.0f;
    bool end = true;
    switch (m_turnState) {
    case 0:
        m_finishTime += 1.0 / 60.0;
        if (m_finishTime < 0.4f) {
            return;
        }
        m_turnState++;
    case 1:
        m_climb = (m_score * 100 - m_pos.y) / 180.0f;
        m_jumpTime = 0.0f;
        m_turnState++;
        break;
    case 2:
        if (m_score != 0) {
            showItem();
        } else {
            setMotion(0, false, false, 4.0f);
        }
        m_turnState++;
    case 3:
        if (ABS(m_pos.y - m_score * 100) > 2.0f) {
            m_pos.y += m_climb;
            end = false;
        }
        m_pos.x += 0.05f * -m_pos.x;
        if (ABS(m_pos.x) > 10.0f) {
            end = false;
        }
        if (m_score != 0 && m_itemScale < 1.0f) {
            end = false;
        }
        if (end) {
            setProc(&CPlayerNight::procFaceCamera);
            m_turnState++;
        }
        break;
    }
    if (m_score != 0) {
        PSVECAdd(&m_pos, &m_itemOfs, &m_itemPos);
        m_itemModel->setPos(&m_itemPos);
        float scale = m_itemScale;
        scale += 1.0 / 60.0;
        if (scale > 1.0f) {
            scale = 1.0f;
        }
        m_itemModel->setScale(scale);
        m_itemScale = scale;
    }
}

/* down to the ground while the item flies off */
void CPlayerNight::procLose()
{
    HU3D_MODELID id = m_itemModel->id();
    m_pos.y -= 400.0 / 60.0;
    m_itemPos.y += 20.0f;
    m_itemModel->setPos(&m_itemPos);
    if (Hu3DMotionEndCheck(id) == TRUE) {
        m_itemModel->setAttr(HU3D_ATTR_DISPOFF);
    }
    if (m_pos.y < 0.0f) {
        setMotion(8, false, true, 4.0f);
        m_pos.y = 0.0f;
    }
}

void CPlayerNight::setResult(bool win)
{
    if (win) {
        if (m_score != 0) {
            CharFXPlay(m_charNo, 0x241);
            setMotion(10, false, false, 4.0f);
        } else {
            setMotion(7, false, true, 4.0f);
        }
        CMinigameCore::AddWinner(m_no);
    } else if (m_score != 0) {
        int pan[4] = { 48, 56, 72, 80 };
        HuAudFXPlayPan(0x63D, pan[m_no]);
        setMotion(5, false, false, 4.0f);
        CharModelVoiceVolSet(m_charNo, 0);
        m_itemModel->resetAttr(HU3D_MOTATTR_PAUSE);
        setProc(&CPlayerNight::procLose);
        m_unk9C = true;
        omVibrate(m_no, 90, 7, 3);
    } else {
        setMotion(8, false, true, 4.0f);
    }
}

void CPlayerNight::finish()
{
    m_confetti->stop();
    m_finish = true;
    if (m_score != 0) {
        setMotion(9, false, false, 8.0f);
        setProc(&CPlayerNight::procFinish);
    }
}

} // namespace m604
