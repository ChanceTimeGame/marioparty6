/* act_player.cpp -- the players that run from the light. It includes math.h (the two sqrtf statics come first in its
 * .rodata). */
#define M628DLL_MATH_H
extern "C" double sin(double x);
#include <math.h>

/* declared before <vector>, which puts its members before vector's at the end of the file */
template <class F>
class CEventFunc;

/* the order of these is the order of the singletons in .bss, reversed */
#include "REL/m628DLL/event.h"
#include "REL/m628DLL/minigame.h"
#include "REL/m628DLL/player.h"
#include "REL/m628DLL/game_object_man.h"
#include "REL/m628DLL/com_info.h"
#include "REL/m628DLL/event_func.h"
#include "REL/m628DLL/sound3d.h"
#include "REL/m628DLL/util.h"

namespace m628 {

enum {
    MOTION_IDLE,
    MOTION_INTRO,
    MOTION_START,
    MOTION_LAND,
    MOTION_DEAD,
    MOTION_WAIT,
    MOTION_STAND,
    MOTION_WIN,
    MOTION_LOSE,
    NUMBEROF_MOTION
};

static float s_gravity = 980.665f;
static float s_gravityFrame = 1.0 / 60.0 * (1.0 / 60.0 * s_gravity);
static int s_showNum;

CCom *CreateCom(CPlayer *player, int playerNo)
{
    if (GwPlayerConf[playerNo].type != 0) {
        return new CComPlayer(player, GwPlayerConf[playerNo].comDif);
    } else {
        return new CComHuman(player);
    }
}

static const Vec s_startPos[4] = {
    { 0.0f, 0.0f, 0.0f },
    { -200.0f, 0.0f, -200.0f },
    { 200.0f, 0.0f, -200.0f },
    { -200.0f, 0.0f, 200.0f },
};

CPlayer::CPlayer(int playerNo, int no)
    : CGameObj(0x40), m_hit(50.0f), m_time(0.0f), m_frame(0), m_playerNo(playerNo), m_com(NULL), m_singleF(no == 0),
      m_no(no), m_deadF(false), m_readyF(false), m_introState(0), m_introTime(0.0f), m_moveF(false), m_A0(0.0f),
      m_touchF(false), m_touchNum(0), m_sceneEvent(1), m_event(0), m_motionNo(-1)
{
    AddEventFunc(m_sceneEvent, std::bind1st(std::mem_fun(&CPlayer::onIntro), this), 0);
    AddEventFunc(m_sceneEvent, std::bind1st(std::mem_fun(&CPlayer::onStart), this), 2);
    AddEventFunc(m_sceneEvent, std::bind1st(std::mem_fun(&CPlayer::onEnd), this), 3);
    AddEventFunc(m_sceneEvent, std::bind1st(std::mem_fun(&CPlayer::onResult), this), 4);
    AddEventFunc(m_event, std::bind1st(std::mem_fun(&CPlayer::onEvent2), this), 0);
    Vec pos;
    if (m_singleF == true) {
        pos.x = 0.0f;
        pos.y = 0.0f;
        pos.z = 200.0f;
    } else {
        int start = m_no;
        pos.x = s_startPos[start].x;
        pos.y = s_startPos[start].y;
        pos.z = s_startPos[start].z;
    }
    CopyVec(m_pos, (m_hit.setPos(pos), m_hit.getPos()));
    m_vel.x = 0.0f;
    m_vel.y = 0.0f;
    m_vel.z = 0.0f;
    m_7C.x = 0.0f;
    m_7C.y = 0.0f;
    m_7C.z = 0.0f;
    m_rotY = 0.0f;
    m_blinkF = false;
    m_com.reset(CreateCom(this, playerNo));
    MGACTOR_PARAM param;
    param.height = 150.0f;
    param.radius = 100.0f * 0.6f;
    param.param = no;
    param.type = 0;
    param.attr = 0;
    param.correctHookParam = 0;
    param.narrowHook = OnHit;
    param.correctHook = NULL;
    m_player = MgPlayerCreate(playerNo, &param, 4, HU3D_CAM0, 0x23, NULL);
    MgActorPosSet(m_player->actor, &pos);
    MgPlayerVibrateCreate(m_player);
    MgPlayerDespawn(m_player);
    m_model = m_player->actor->mdlId;
    m_charNo = m_player->charNo;
    Hu3DModelShadowSet(m_model);
    CharEffectLayerSet(7);
    Hu3DModelLayerSet(m_model, 7);
    saveColor();
    initMotion();
    setProc(&CPlayer::procIdle);
    s_showNum = 0;
}

CPlayer::~CPlayer()
{
    MgActorKill(m_player->actor);
}

int CPlayer::OnHit(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b)
{
    if (b->type != 0) {
        return 0;
    }
    int no = b->paramB;
    if (no == 0) {
        return 0;
    }
    CComInfo *info = CComInfo::getInstance();
    CPlayer *player = info->getPlayer(no);
    player->addTouch();
    return 1;
}

void CPlayer::addTouch()
{
    m_touchF = true;
    m_touchNum++;
}

void CPlayer::addMotion(unsigned int dataNum)
{
    m_motion_id.push_back(CharMotionCreate(m_charNo, dataNum));
}

void CPlayer::initMotion()
{
    m_motion_id.clear();
    addMotion(0x930000);
    addMotion(0x930017);
    addMotion(0x930018);
    addMotion(0x930004);
    addMotion(0x930014);
    addMotion(0x930039);
    addMotion(0x930001);
    addMotion(0x930027);
    addMotion(0x930028);
#line 221
    assert(m_motion_id.size() == NUMBEROF_MOTION);
    CharMotionDataClose(m_charNo);
}

void CPlayer::setMotion(unsigned int no, bool force, bool onceF, float shift)
{
    if (m_motionNo == no && !force) {
        return;
    }
    s16 motion = getMotion(no);
    CharModelAttrSet(m_charNo, HU3D_MOTATTR_PAUSE);
    CharMotionShiftSet(m_charNo, motion, 0.0f, shift, !onceF ? HU3D_MOTATTR_LOOP : HU3D_MOTATTR_NONE);
    m_motionNo = no;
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
        material->color[0] *= r;
        material->color[1] *= g;
        material->color[2] *= b;
    }
    modelP->ambR = r;
    modelP->ambG = g;
    modelP->ambB = b;
}

void CPlayer::show()
{
    Hu3DModelAttrReset(m_model, HU3D_ATTR_DISPOFF);
}

void CPlayer::hide()
{
    Hu3DModelAttrSet(m_model, HU3D_ATTR_DISPOFF);
}

void CPlayer::updatePos()
{
    Vec pos;
    MgActorPosGet(m_player->actor, &pos);
    CopyVec(m_pos, (m_hit.setPos(pos), m_hit.getPos()));
    m_hit.m_pos.y += 50.0f;
}

void CPlayer::updateRotY()
{
    MgActorRotYGet(m_player->actor, &m_rotY);
}

/* keeps it on the field; true if it had to */
bool CPlayer::clampPos()
{
    if (m_deadF == true) {
        return false;
    }
    bool ret = false;
    float maxX = 390.0f;
    if (m_pos.x < -maxX) {
        m_pos.x = -maxX;
        ret = true;
    }
    if (m_pos.x > maxX) {
        m_pos.x = maxX;
        ret = true;
    }
    float maxZ = 390.0f;
    if (m_pos.z < -maxZ) {
        m_pos.z = -maxZ;
        ret = true;
    }
    if (m_pos.z > maxZ) {
        m_pos.z = maxZ;
        ret = true;
    }
    return ret;
}

void CPlayer::on_update()
{
    CCom *com = m_com.get();
    com->update();
    if (m_proc) {
        (this->*m_proc)();
    }
    bool floorF = false;
    if (m_pos.y < 0.0f) {
        m_pos.y = 0.0f;
        floorF = true;
    }
    bool clampF = clampPos();
    if (floorF == true || clampF == true) {
        MgActorPosSetRaw(m_player->actor, &m_pos);
        Hu3DModelPosSetV(m_model, &m_pos);
    }
    m_hit.m_pos.y = 50.0f + m_pos.y;
    m_frame++;
}

void CPlayer::procPlay()
{
    updatePos();
    updateRotY();
    int hit = m_hit.getHit();
    if (m_hit.isEnable() != false) {
        if (hit == HIT_SPHERE) {
            m_time = 0.0f;
            float speed = 200.0f * s_gravityFrame;
            SetVec(&m_vel, 0.0, speed, 0.0);
            MgPlayerDespawn(m_player);
            show();
            m_deadF = true;
            m_moveF = false;
            omVibrate(m_playerNo, 90, 4, 4);
            CharFXPlay(m_charNo, 0x240);
            MgActorColAttrSet(m_player->actor, 0x10);
            MgPlayerAttrSet(m_player, MGPLAYER_ATTR_COMSTK);
            MgPlayerAttrSet(m_player, MGPLAYER_ATTR_ANGLELOCK | MGPLAYER_ATTR_MOVEOFF);
            m_hit.setEnable(false);
            PlaySound3D(1, 0x71D, &m_pos);
            PlaySound3D(1, 0x71E, &m_pos);
            setMotion(MOTION_DEAD);
            setProc(&CPlayer::procDead);
        } else if (hit == HIT_BEAM) {
            m_blinkF = true;
            MgPlayerAttrSet(m_player, MGPLAYER_ATTR_COMSTK);
            MgPlayerDespawn(m_player);
            m_blinkFrame = 0;
            Hu3DModelAttrSet(m_model, HU3D_MOTATTR_PAUSE);
            m_moveF = false;
            omVibrate(m_playerNo, 20, 7, 3);
            PlaySound3D(1, 0x71D, &m_pos);
            setProc(&CPlayer::procStun);
        }
    }
}

void CPlayer::procIdle() {}

void CPlayer::procIntro()
{
    switch (m_introState) {
        case 0:
            m_introTime += 1.0 / 60.0;
            if (m_introTime < 2.5f) {
                break;
            }
            omVibrate(m_playerNo, 20, 7, 3);
            setMotion(MOTION_START, false, true);
            m_introState++;
            /* fallthrough */
        case 1:
            if (!CharMotionEndCheck(m_charNo)) {
                break;
            }
            setMotion(MOTION_IDLE);
            m_introState++;
            /* fallthrough */
        case 2:
            m_introState++;
            break;
    }
}

void CPlayer::procReady()
{
    m_readyF = true;
}

/* a beam has touched it: it stands still and flashes red */
void CPlayer::procStun()
{
    if ((m_blinkFrame & 2) == 0) {
        setColor(1.0f, 0.5f, 0.5f);
    } else {
        resetColor();
    }
    m_blinkFrame++;
    if (m_blinkFrame < 12.0f) {
        return;
    }
    m_blinkFrame = 0;
    resetColor();
    updatePos();
    MgPlayerSpawn(m_player, &m_pos);
    MgPlayerAttrReset(m_player, MGPLAYER_ATTR_COMSTK);
    Hu3DModelAttrReset(m_model, HU3D_MOTATTR_PAUSE);
    m_moveF = true;
    setProc(&CPlayer::procBlink);
}

void CPlayer::procBlink()
{
    if ((m_blinkFrame & 1) == 0) {
        hide();
    } else {
        show();
    }
    updatePos();
    m_blinkFrame++;
    if (m_blinkFrame < 9.0f) {
        return;
    }
    show();
    m_blinkF = false;
    setProc(&CPlayer::procPlay);
}

/* it flies off the field; two seconds later it is put above the place of the losers */
void CPlayer::procDead()
{
    float vel = m_vel.y;
    m_vel.y += -s_gravityFrame;
    vel = 0.5f * (vel + m_vel.y);
    m_pos.z += 30.0;
    m_pos.y += vel;
    Hu3DModelPosSetV(m_model, &m_pos);
    MgActorPosSetRaw(m_player->actor, &m_pos);
    MgActorColAttrSet(m_player->actor, 0x10);
    m_time += 1.0 / 60.0;
    if (m_time < 2.0f) {
        return;
    }
    resetColor();
    float z = -(100.0f * (1.5f * (m_no - 1))) - 100.0f * 0.6f;
    SetVec(&m_pos, -650.0, 1000.0, z);
    MgActorPosSetRaw(m_player->actor, &m_pos);
    MgPlayerSpawn(m_player, &m_pos);
    MgPlayerModeSet(m_player, 0);
    MgPlayerPosSet(m_player, &m_pos);
    setProc(&CPlayer::procAppear);
}

void CPlayer::stop()
{
    Hu3DModelAttrReset(m_model, HU3D_MOTATTR_PAUSE);
    resetColor();
    setProc(&CPlayer::procIdle);
}

/* the game is over: it falls to the floor and turns to the front */
void CPlayer::procStop()
{
    updatePos();
    if (m_pos.y > 10.0f) {
        return;
    }
    if (m_player->motNo != 0) {
        return;
    }
    m_pos.y = 0.0f;
    Hu3DModelPosSetV(m_model, &m_pos);
    MgActorPosSetRaw(m_player->actor, &m_pos);
    setMotion(MOTION_STAND);
    if (ABS(m_rotY) < 2.0f) {
        m_rotY = 0.0f;
        setMotion(MOTION_IDLE);
        setProc(&CPlayer::procReady);
    }
    m_rotY += -m_rotY / 12.0f;
    MgActorRotYSet(m_player->actor, m_rotY);
    Vec rot;
    SetVec(&rot, 0.0, m_rotY, 0.0);
    Hu3DModelRotSetV(m_model, &rot);
}

/* falls to the place of the losers */
void CPlayer::procAppear()
{
    updatePos();
    m_pos.x = -650.0f;
    m_pos.z = -(100.0f * (1.5f * (m_no - 1))) - 100.0f * 0.6f;
    Hu3DModelPosSetV(m_model, &m_pos);
    MgActorPosSetRaw(m_player->actor, &m_pos);
    if (m_pos.y > 200.0f) {
        return;
    }
    m_pos.y = 200.0f;
    MgPlayerDespawn(m_player);
    Hu3DModelPosSetV(m_model, &m_pos);
    MgActorPosSetRaw(m_player->actor, &m_pos);
    Vec rot;
    SetVec(&rot, 0.0, 0.0, 0.0);
    Hu3DModelRotSetV(m_model, &rot);
    CharModelLandDustCreate(m_charNo, &m_pos);
    setMotion(MOTION_LAND, false, true);
    setProc(&CPlayer::procLand);
}

void CPlayer::procLand()
{
    if (!CharMotionEndCheck(m_charNo)) {
        return;
    }
    setMotion(MOTION_WAIT);
    setProc(&CPlayer::procReady);
}

void CPlayer::setResult(bool winF)
{
    MgPlayerDespawn(m_player);
    m_moveF = false;
    if (winF) {
        setMotion(MOTION_WIN, false, true);
        CMinigameCore::AddWinner(m_playerNo);
    } else {
        setMotion(MOTION_LOSE, false, true);
    }
}

void CPlayer::onIntro(const CEvent *event)
{
    Hu3DModelPosSetV(m_model, &m_pos);
    setMotion(MOTION_INTRO);
    setProc(&CPlayer::procIntro);
}

void CPlayer::onStart(const CEvent *event)
{
    MgPlayerSpawn(m_player, &m_pos);
    m_moveF = true;
    m_com->on_start();
    m_hit.setEnable(true);
    setProc(&CPlayer::procPlay);
}

void CPlayer::onEnd(const CEvent *event)
{
    if (m_deadF == true) {
        return;
    }
    int aliveNum = *(int *)event->data;
    MgPlayerSpawn(m_player, &m_pos);
    MgPlayerAttrSet(m_player, MGPLAYER_ATTR_COMSTK);
    resetColor();
    show();
    setProc(&CPlayer::procStop);
    s_showNum++;
}

/* event->data: true when the player with the light has won */
void CPlayer::onResult(const CEvent *event)
{
    const bool *lightWinF = (const bool *)event->data;
    if (*lightWinF == false) {
        setResult(true);
    } else {
        setResult(false);
    }
}

void CPlayer::onEvent2(const CEvent *event) {}

} // namespace m628
