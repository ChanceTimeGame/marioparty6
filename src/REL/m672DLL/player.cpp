/* player.cpp */
#include "REL/m672DLL/minigame.h"
#include "REL/m672DLL/player.h"
#include "REL/m672DLL/event_func.h"
#include "REL/m672DLL/random.h"
#include "REL/m672DLL/sound3d.h"
#include "REL/m672DLL/util.h"
#include "REL/m672DLL/world.h"

#define ABS(x) ((x) < 0.0f ? -(x) : (x))

static inline void ScaleVec(const Vec *src, Vec *dst, float scale)
{
    PSVECScale(src, dst, scale);
}

namespace m672 {

static float s_gravity = 980.665f;
static float s_gravityFrame = 1.0 / 60.0 * (1.0 / 60.0 * s_gravity);

/* from a toward b, the short way around */
static float LerpAngle(float a, float b, float t)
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

/* the way v points, degrees around y */
static float VecToAngle(const Vec &v)
{
    return 180.0 * atan2(v.x, v.z) / M_PI;
}

static CCom *CreateCom(CPlayer *player, int no)
{
    if (GwPlayerConf[no].type != 0) {
        return new CComPlayer(player, GwPlayerConf[no].comDif);
    } else {
        return new CComHuman(player);
    }
}

CPlayer::CPlayer(int no, const Vec *pos)
    : CGameObj(1), m_no(no), m_deadF(false), m_endF(false), m_blownTime(0.0f), m_warpObj(new CModelMotion(0x830009)),
      m_startPos(*pos), m_event(0), m_motionNo(-1)
{
    AddEventFunc(m_event, std::bind1st(std::mem_fun(&CPlayer::onIntro), this), 0);
    AddEventFunc(m_event, std::bind1st(std::mem_fun(&CPlayer::onStart), this), 2);
    AddEventFunc(m_event, std::bind1st(std::mem_fun(&CPlayer::onEnd), this), 3);
    AddEventFunc(m_event, std::bind1st(std::mem_fun(&CPlayer::onResult), this), 4);
    m_com.reset(CreateCom(this, no));
    MGACTOR_PARAM param;
    static unsigned int s_motion[] = { 0x930015, 0x930076, 0x930076, 0x930003, 0x930004, 0x930005, 0x930007, 0x930008,
        0x93000A, 0x930009, 0x93000F, 0x930010, 0x930011, 0x930012, 0x930016, 0x930016, 0 };
    param.height = MeterToCm(1.5f);
    param.radius = MeterToCm(0.6f);
    param.param = no;
    param.type = 0;
    param.attr = 0;
    param.correctHookParam = 0;
    param.narrowHook = NULL;
    param.correctHook = NULL;
    m_player = MgPlayerCreate(no, &param, 8, 1, 1, s_motion);
    m_model = m_player->actor->mdlId;
    m_charNo = m_player->charNo;
    Hu3DModelLayerSet(m_model, 3);
    CharEffectLayerSet(4);
    CharModelVoiceFlagSet(m_charNo, FALSE);
    MgPlayerAttrSet(m_player, 1);
    initMotion();
    m_rotY = 180.0f;
    m_pos.x = 0.0f;
    m_pos.y = 0.0f;
    m_pos.z = 0.0f;
    m_vel.x = 0.0f;
    m_vel.y = 0.0f;
    m_vel.z = 0.0f;
    MgActorPosSet(m_player->actor, &m_pos);
    MgActorRotYSet(m_player->actor, m_rotY);
    Hu3DModelRotSet(m_model, 0.0f, m_rotY, 0.0f);
    MgPlayerDespawn(m_player);
    setMotion(MOTION_IDLE, true);
    saveColor();
    m_warpRotY = 0.0f;
    m_warpObj->setPos(&m_startPos);
    m_warpObj->setRotY(m_warpRotY);
    m_warpObj->setLayer(5);
    m_warpObj->setAttr(0x40000002);
    Hu3DModelHookSet(ModelId(m_warpObj.get()), "itemhook_char", m_model);
    CWorld *world = CWorld::getInstance();
    m_shadow.reset(new CShadow(world->getAnim(1), &m_startPos));
    m_shadow->setAlpha(0.0f);
    m_shadow->setScale(200.0f);
    m_shadow->setDisp(true);
    Vec warpPos = m_startPos;
    warpPos.y = 0.0f;
    m_warp.reset(new CWarp(world->getAnim(3), world->getAnim(0), 10, 2, warpPos));
    m_seFrame = 0;
    m_seNo = -1;
    setProc(&CPlayer::procIdle);
}

CPlayer::~CPlayer()
{
    MgActorKill(m_player->actor);
}

void CPlayer::on_update()
{
    MgActorPosGet(m_player->actor, &m_pos);
    CCom *com = m_com.get();
    com->update();
    if (m_proc) {
        (this->*m_proc)();
    }
}

void CPlayer::limitPos()
{
    if (m_pos.z < -200.0f) {
        return;
    }
    m_pos.z = -200.0f;
    Hu3DModelPosSetV(m_model, &m_pos);
    MgActorPosSetRaw(m_player->actor, &m_pos);
}

/* out of the statues */
void CPlayer::hitStatue()
{
    int num = CHitSphere::s_list.size();
    Vec pos = m_pos;
    pos.y += 50.0f;
    for (int i = 0; i < num; i++) {
        CHitSphere *hit = CHitSphere::s_list.at(i);
        int type = hit->getType();
        if (hit->isOn() != false && type == CHit::TYPE_STATUE) {
            Vec hitPos = hit->m_pos;
            Vec move;
            Vec push;
            Vec d;
            PSVECSubtract(&pos, &hitPos, &d);
            float dist = Length(d);
            float radius = MeterToCm(0.6f) + hit->getRadius();
            if (dist >= radius) {
                continue;
            }
            ScaleVec(&d, &push, (radius - dist) / dist);
            ScaleVec(&push, &move, 1.0f);
            PSVECAdd(&move, &pos, &pos);
            SetVec(&m_pos, pos.x, m_pos.y, pos.z);
            MgActorPosSetRaw(m_player->actor, &m_pos);
        }
    }
}

/* through the gate */
void CPlayer::checkOut()
{
    if (m_pos.z > -2880.0f) {
        return;
    }
    m_outTime = 0.0f;
    m_outState = 0;
    MgPlayerDespawn(m_player);
    setMotion(MOTION_RUN, true);
    m_deadF = true;
    Hu3DModelRotSet(m_model, 0.0f, 180.0f, 0.0f);
    Hu3DModelShadowDispOff(m_model);
    SendEvent(1, 2, 0.0f);
    setProc(&CPlayer::procOut);
}

/* runs on, out of the light, and comes back beside the enemy */
void CPlayer::procOut()
{
    static const Vec s_start = { -1200.0f, 549.0f, -1540.0f };
    static const Vec s_goal[] = { { -950.0f, 549.0f, -1390.0f }, { -900.0f, 549.0f, -1465.0f }, { -850.0f, 549.0f, -1615.0f },
        { -800.0f, 549.0f, -1690.0f } };
    static const float s_goalRotY[] = { 22.5f, 22.5f, 22.5f, 22.5f };

    switch (m_outState) {
        case 0: {
            m_pos.z -= 500.0 / 60.0;
            Hu3DModelPosSetV(m_model, &m_pos);
            MgActorPosSetRaw(m_player->actor, &m_pos);
            float level = (3800.0f + m_pos.z) / 1200.0f;
            if (level > 1.0f) {
                level = 1.0f;
            }
            setColor(level, level, level);
            if (m_pos.z > -3800.0f) {
                break;
            }
            m_pos.x = s_start.x;
            m_pos.y = s_start.y;
            m_pos.z = s_start.z;
            m_rotY = 90.0f;
            Hu3DModelRotSet(m_model, 0.0f, 90.0f, 0.0f);
            setMotion(MOTION_WALK, true);
            m_outState++;
        }
        case 1: {
            const Vec *goal = &s_goal[m_no];
            Vec dir;
            PSVECSubtract(goal, &m_pos, &dir);
            float dist = Length(dir);
            if (dist > 0.0f) {
                PSVECNormalize(&dir, &dir);
            }
            m_rotY = VecToAngle(dir);
            Hu3DModelRotSet(m_model, 0.0f, m_rotY, 0.0f);
            m_pos.x += 200.0 / 60.0 * dir.x;
            m_pos.z += 200.0 / 60.0 * dir.z;
            float level = ABS(m_pos.x - s_start.x) / ABS(1000.0f + s_start.x);
            if (level > 1.0f) {
                level = 1.0f;
            }
            setColor(level, level, level);
            Hu3DModelPosSetV(m_model, &m_pos);
            MgActorPosSetRaw(m_player->actor, &m_pos);
            if (m_pos.x < s_goal[m_no].x) {
                break;
            }
            m_outState++;
        }
        case 2:
            m_rotY = LerpAngle(m_rotY, s_goalRotY[m_no], 0.2f);
            Hu3DModelRotSet(m_model, 0.0f, m_rotY, 0.0f);
            if (ABS(s_goalRotY[m_no] - m_rotY) > 1.0f) {
                break;
            }
            m_rotY = s_goalRotY[m_no];
            Hu3DModelRotSet(m_model, 0.0f, m_rotY, 0.0f);
            setMotion(MOTION_IDLE, true);
            setProc(&CPlayer::procEnd);
            m_outState++;
            break;
        case 3:
            break;
    }
}

void CPlayer::saveColor()
{
    HU3D_MODEL *modelP = &Hu3DData[m_model];
    HSF_MATERIAL *material = modelP->hsf->material;
    int num = modelP->hsf->materialNum;
    for (int i = 0; i < num; i++, material++) {
        GXColor color;
        color.r = material->color[0];
        color.g = material->color[1];
        color.b = material->color[2];
        m_color.push_back(color);
    }
}

void CPlayer::resetColor()
{
    HU3D_MODEL *modelP = &Hu3DData[m_model];
    HSF_MATERIAL *material = modelP->hsf->material;
    int num = modelP->hsf->materialNum;
    for (int i = 0; i < num; i++, material++) {
        GXColor color = m_color.at(i);
        material->color[0] = color.r;
        material->color[1] = color.g;
        material->color[2] = color.b;
    }
    modelP->ambR = 1.0f;
    modelP->ambG = 1.0f;
    modelP->ambB = 1.0f;
}

void CPlayer::setColor(float r, float g, float b)
{
    HU3D_MODEL *modelP = &Hu3DData[m_model];
    HSF_MATERIAL *material = modelP->hsf->material;
    int num = modelP->hsf->materialNum;
    for (int i = 0; i < num; i++, material++) {
        GXColor color = m_color.at(i);
        material->color[0] = color.r * r;
        material->color[1] = color.g * g;
        material->color[2] = color.b * b;
    }
    modelP->ambR = r;
    modelP->ambG = g;
    modelP->ambB = b;
}

void CPlayer::procEnd()
{
    m_endF = true;
}

void CPlayer::procIdle()
{
}

/* falls out of the ring of light */
void CPlayer::procIntro()
{
    switch (m_state) {
        case 0:
            if (m_time < m_wait) {
                break;
            }
            m_warpObj->resetAttr(0x40000002);
            m_warp->start();
            m_time = 0.0f;
            m_state++;
        case 1:
            if (m_time < 1.0f) {
                break;
            }
            m_time = 0.0f;
            setMotion(MOTION_FALL, true);
            m_state++;
        case 2:
            if (m_time < 1.0f) {
                break;
            }
            m_time = 0.0f;
            m_state++;
        case 3:
            Hu3DModelHookReset(ModelId(m_warpObj.get()));
            m_rotY = 180.0f;
            m_pos.x = m_startPos.x;
            m_pos.y = m_startPos.y;
            m_pos.z = m_startPos.z;
            m_pos.y += 278.7f;
            MgActorPosSet(m_player->actor, &m_pos);
            MgActorRotYSet(m_player->actor, m_rotY);
            Hu3DModelPosSetV(m_model, &m_pos);
            Hu3DModelRotSet(m_model, 0.0f, 180.0f, 0.0f);
            Hu3DModelShadowSet(m_model);
            m_vel.y = -200.0 / 60.0;
            m_state++;
        case 4: {
            Vec vel = m_vel;
            m_vel.y += 5.0f * -s_gravityFrame;
            vel.y = 0.5f * (vel.y + m_vel.y);
            PSVECAdd(&vel, &m_pos, &m_pos);
            MgActorPosSet(m_player->actor, &m_pos);
            MgActorRotYSet(m_player->actor, m_rotY);
            Hu3DModelPosSetV(m_model, &m_pos);
            Hu3DModelRotSet(m_model, 0.0f, 180.0f, 0.0f);
            if (m_pos.y > 0.0f) {
                break;
            }
            omVibrate(m_no, 45, 7, 3);
            MgPlayerSpawn(m_player, &m_pos);
            setMotion(MOTION_LAND, true);
            MgActorPosSet(m_player->actor, &m_pos);
            MgActorRotYSet(m_player->actor, m_rotY);
            Hu3DModelRotSet(m_model, 0.0f, 180.0f, 0.0f);
            CharModelVoiceFlagSet(m_charNo, TRUE);
            m_warp->stop();
            m_state++;
        }
        case 5:
            if (!Hu3DMotionEndCheck(ModelId(m_warpObj.get()))) {
                break;
            }
            Hu3DModelAttrSet(ModelId(m_warpObj.get()), 1);
            m_shadow.reset();
            m_state++;
            break;
    }
    if (m_state >= 3) {
        if (m_time < 0.5f) {
            m_shadow->setAlpha(0.4f * (1.0f - m_time / 0.5f));
        }
    } else if (m_state == 1) {
        m_shadow->setAlpha(0.4f / 1.0 * m_time);
    }
    if (m_state > 0) {
        if (m_seFrame == 0) {
            m_seNo = PlaySound3D(1, 0x8A5, &m_pos);
        }
        if (m_seFrame == 121) {
            PlaySound3D(1, 0x8A6, &m_pos);
        }
        if (m_seFrame < 140) {
            s16 pitch = 8191.0f * (1.0f - 0.5f * (m_seFrame / 140.0f));
            SetSePitch(m_seNo, pitch);
        }
        if (m_seFrame > 150) {
            s16 pitch = 8191.0f * (0.5f * ((m_seFrame - 150) / 87.0f));
            SetSePitch(m_seNo, pitch);
        }
        if (m_seFrame > 236 && m_seNo != -1) {
            HuAudFXStop(m_seNo);
            m_seNo = -1;
        }
        m_seFrame++;
    }
    m_time += 1.0 / 60.0;
}

void CPlayer::procPlay()
{
    hitStatue();
    checkOut();
    limitPos();
}

void CPlayer::procBlown()
{
    float vel = m_vel.y;
    m_vel.y += -s_gravityFrame;
    vel = 0.5f * (vel + m_vel.y);
    m_pos.z += 30.0;
    m_pos.y += vel;
    Hu3DModelPosSetV(m_model, &m_pos);
    MgActorPosSetRaw(m_player->actor, &m_pos);
    m_blownTime += 1.0 / 60.0;
    if (m_blownTime < 2.0f) {
        return;
    }
    Hu3DModelAttrSet(m_model, 1);
    setProc(&CPlayer::procEnd);
}

/* the time is up: until the gas hits it */
void CPlayer::procGas()
{
    bool hitF = false;
    int num = CHitSphere::s_list.size();
    Vec pos = m_pos;
    pos.y += 50.0f;
    for (int i = 0; i < num; i++) {
        CHitSphere *hit = CHitSphere::s_list.at(i);
        int type = hit->getType();
        if (hit->isOn() != false && type == CHit::TYPE_GAS) {
            Vec hitPos = hit->m_pos;
            Vec d;
            PSVECSubtract(&pos, &hitPos, &d);
            float dist = Length(d);
            float radius = MeterToCm(0.6f) + hit->getRadius();
            if (dist >= radius) {
                continue;
            }
            hitF = true;
            break;
        }
    }
    if (hitF) {
        CharFXPlay(m_charNo, 0x240);
        setMotion(MOTION_BLOWN, true);
        float vel = 200.0f * s_gravityFrame;
        SetVec(&m_vel, 0.0f, vel, 0.0f);
        SendEvent(1, 3, 0.0f);
        omVibrate(m_no, 45, 7, 3);
        setProc(&CPlayer::procBlown);
    }
}

void CPlayer::procWin()
{
}

void CPlayer::initMotion()
{
    m_motion.clear();
    addMotion(0x930000);
    addMotion(0x930001);
    addMotion(0x930002);
    addMotion(0x930015);
    addMotion(0x930016);
    addMotion(0x930076);
    addMotion(0x930014);
    addMotion(0x930026);
    addMotion(0x930028);
    CharMotionDataClose(m_charNo);
}

void CPlayer::addMotion(unsigned int dataNum)
{
    m_motion.push_back(CharMotionCreate(m_charNo, dataNum));
}

void CPlayer::setMotion(unsigned int no, bool loopF)
{
    if (m_motionNo != no) {
        s16 motion = getMotion(no);
        Hu3DModelAttrSet(m_model, 0x40000002);
        CharMotionShiftSet(m_charNo, motion, 0.0f, 8.0f, loopF ? 0x40000001 : 0);
        CharMotionSpeedSet(m_charNo, 1.0f);
        m_motionNo = no;
    }
}

void CPlayer::onIntro(const CEvent *event)
{
    m_state = 0;
    m_time = 0.0f;
    m_wait = CRandom::frandom(0.0f, 1.0f);
    setProc(&CPlayer::procIntro);
}

void CPlayer::onStart(const CEvent *event)
{
    MgPlayerAttrReset(m_player, 1);
    m_com->on_start();
    setProc(&CPlayer::procPlay);
}

void CPlayer::onEnd(const CEvent *event)
{
    MgPlayerDespawn(m_player);
    if (!m_deadF) {
        m_motionNo = -1;
        setMotion(MOTION_LAND, true);
        setProc(&CPlayer::procGas);
    }
}

void CPlayer::onResult(const CEvent *event)
{
    MgPlayerDespawn(m_player);
    if (m_deadF) {
        setMotion(MOTION_WIN, false);
        CMinigameCore::AddWinner(m_no);
        setProc(&CPlayer::procWin);
    }
}

} // namespace m672
