/* player.cpp -- the players. The file name is ours: retail has no Id string here. */
#include "REL/m673DLL/minigame.h"
#include "REL/m673DLL/player.h"
#include "REL/m673DLL/com_info.h"
#include "REL/m673DLL/event_func.h"
#include "REL/m673DLL/util.h"
#include "REL/m673DLL/world.h"

namespace m673 {

enum {
    MOT_IDLE = 0,
    MOT_WALK = 1,
    MOT_QUAKE = 2,
    MOT_HIT = 3,
    MOT_FALL = 4,
    MOT_WIN = 5,
    MOT_LOSE = 6
};

CInput *CreateInput(CPlayer *player, int playerNo)
{
    if (GwPlayerConf[playerNo].type) {
        return new CComInput(player, GwPlayerConf[playerNo].comDif);
    } else {
        return new CPadInput(player);
    }
}

CPlayer::CPlayer(int playerNo, const Vec &pos)
    : CGameObj(1), m_playerNo(playerNo), m_endF(false), m_input(NULL), m_hit(60.0f), m_aliveF(true), m_light(NULL),
      m_count(0), m_wallTime(0), m_event(0), m_sceneEvent(1), m_quakeEvent(2), m_motNo(-1)
{
    AddEventFunc(m_event, std::bind1st(std::mem_fun(&CPlayer::onStart), this), 0);
    AddEventFunc(m_event, std::bind1st(std::mem_fun(&CPlayer::onPlay), this), 2);
    AddEventFunc(m_event, std::bind1st(std::mem_fun(&CPlayer::onFinish), this), 4);
    AddEventFunc(m_event, std::bind1st(std::mem_fun(&CPlayer::onResult), this), 5);
    AddEventFunc(m_sceneEvent, std::bind1st(std::mem_fun(&CPlayer::onLight), this), 8);
    AddEventFunc(m_sceneEvent, std::bind1st(std::mem_fun(&CPlayer::onDark), this), 7);
    AddEventFunc(m_quakeEvent, std::bind1st(std::mem_fun(&CPlayer::onQuake), this), 0);
    m_input.reset(CreateInput(this, playerNo));

    MGACTOR_PARAM param;
    param.height = 150.0f;
    param.radius = 100.0f * 0.6f;
    param.param = playerNo;
    param.type = 0;
    param.attr = 0;
    param.correctHookParam = 0;
    param.narrowHook = OnHit;
    param.correctHook = NULL;
    CharEffectLayerSet(3);
    m_player = MgPlayerCreate(playerNo, &param, 8, 1, 1, NULL);
    m_model = m_player->actor->mdlId;
    m_charNo = m_player->charNo;
    Hu3DModelShadowSet(m_model);
    Hu3DModelLayerSet(m_model, 3);
    CharModelVoiceFlagSet(m_charNo, 1);
    MgPlayerAttrSet(m_player, MGPLAYER_ATTR_COMSTK);

    CPlayerStart table[GW_PLAYER_MAX] = {
        { 580.0f, 40.0f, 630.0f, 400.0f, 3.0f },
        { 580.0f, -40.0f, 630.0f, 320.0f, 3.0f },
        { 550.0f, -70.0f, 520.0f, 290.0f, 3.0f },
        { 450.0f, -116.0f, 500.0f, 244.0f, 3.0f },
    };
    const CPlayerStart &start = table[m_playerNo];
    m_start.y = start.y;
    m_start.angle = start.angle;
    m_start.radius = start.radius;
    m_start.height = start.height;
    m_start.time = start.time;
    /* computed, but the player starts at pos */
    Vec startPos = { 0.0f, 0.0f, 0.0f };
    startPos.x = m_start.radius * sin(M_PI * m_start.angle / 180.0);
    startPos.y = table[m_playerNo].y;
    startPos.z = m_start.radius * cos(M_PI * m_start.angle / 180.0);
    m_hit.setPos(pos);
    m_rotY = 0.0f;
    MgActorPosSet(m_player->actor, &m_hit.m_pos);
    Hu3DModelPosSetV(m_model, &m_hit.m_pos);
    MgActorRotYSet(m_player->actor, m_rotY);
    initMotion();
    setMotion(MOT_IDLE, true);
    CharMotionUpdateSet(m_charNo, 0x930014, 0);
    m_hit.m_activeF = true;
    m_hit.m_type = HIT_PLAYER;
    CWorld *world = CWorld::getInstance();
    SetVec(&m_lightPos, m_hit.m_pos.x, 100.0f + m_hit.m_pos.y, m_hit.m_pos.z);
    m_light.reset(new CLight(&m_lightPos, 350.0f, world->getAnim(CWorld::ANIM_LIGHT)));
    m_light->setLevel(0.0f);
    setProc(&CPlayer::procIdle);
}

CPlayer::~CPlayer()
{
    MgActorKill(m_player->actor);
}

void CPlayer::on_update()
{
    CInput *input = m_input.get();
    input->update();
    SetVec(&m_lightPos, m_hit.m_pos.x, 100.0f + m_hit.m_pos.y, m_hit.m_pos.z);
    if (m_proc) {
        (this->*m_proc)();
    }
}

void CPlayer::procIdle()
{
}

void CPlayer::procIntro()
{
    if (m_motNo == MOT_QUAKE && Hu3DMotionEndCheck(m_model)) {
        setMotion(MOT_IDLE, true);
    }
}

void CPlayer::procPlay()
{
    Vec pos;
    MgActorPosGet(m_player->actor, &pos);
    m_hit.setPos(pos);
    if (m_hit.getHit() != HIT_NONE) {
        if (m_hit.getHit() == HIT_ATTACK) {
            CharMotionUpdateSet(m_charNo, 0x930014, 1);
        }
        CharFXPlay(m_charNo, 576);
        m_hit.m_hit = HIT_NONE;
        m_hit.m_activeF = false;
        MgPlayerDespawn(m_player);
        Hu3DModelRotSet(m_model, 0.0f, 0.0f, 0.0f);
        omVibrate(m_playerNo, 45, 7, 3);
        setMotion(MOT_HIT, true);
        Hu3DModelShadowReset(m_model);
        Hu3DModelLayerSet(m_model, 7);
        setProc(&CPlayer::procFlyAway);
        m_aliveF = false;
    }
    if (pos.y < -10.0f) {
        Hu3DModelShadowDispOff(m_model);
        setProc(&CPlayer::procFall);
        MgPlayerDespawn(m_player);
        omVibrate(m_playerNo, 45, 7, 3);
        m_motNo = -1;
        setMotion(MOT_QUAKE, false);
        m_aliveF = false;
    }
    m_hit.setPos(pos);
    MgActorPosSetRaw(m_player->actor, &pos);
}

void CPlayer::procFlyAway()
{
    Vec pos;
    getPos(&pos);
    if (pos.y < 2000.0) {
        Vec vel;
        vel.x = 0.0f;
        vel.y = 50.0f;
        vel.z = 0.0f;
        PSVECAdd(&vel, &pos, &pos);
        m_light->setLevel(1.0f - m_hit.m_pos.y / 2000.0f);
        SetVec(&m_lightPos, m_hit.m_pos.x, 100.0f, m_hit.m_pos.z);
    } else {
        m_light->setLevel(0.0f);
        m_endF = true;
        Hu3DModelAttrSet(m_model, HU3D_ATTR_DISPOFF);
    }
    m_hit.setPos(pos);
    Hu3DModelPosSetV(m_model, &m_hit.m_pos);
}

void CPlayer::procFall()
{
    if (m_count < SecToFrame(0.5f)) {
        float size = 100.0 * sin(M_PI * (180.0f * (m_count / 30.0f)) / 180.0);
        m_count++;
        m_light->setSize(350.0f + size);
        if (m_count >= SecToFrame(0.5f)) {
            setMotion(MOT_FALL, true);
        }
        return;
    }
    Vec pos;
    getPos(&pos);
    if (pos.y > -1500.0f) {
        pos.y -= 25.0;
        float level = 1.0 - fabs(pos.y) / 1600.0;
        m_light->setLevel(level);
        m_light->setSize(350.0 * level * level);
        SetVec(&m_lightPos, m_hit.m_pos.x, 100.0f, m_hit.m_pos.z);
    } else {
        m_light->setLevel(0.0f);
        Hu3DModelAttrSet(m_model, HU3D_ATTR_DISPOFF);
        m_endF = true;
        setProc(&CPlayer::procIdle);
    }
    m_hit.setPos(pos);
    Hu3DModelPosSetV(m_model, &pos);
}

/* turns to the front */
void CPlayer::procTurn()
{
    float rotY;
    MgActorRotYGet(m_player->actor, &rotY);
    if (rotY > 0.0f) {
        if (fabs(rotY) > 4.0) {
            rotY -= 4.0f;
        } else {
            rotY = 0.0f;
            m_endF = true;
            setMotion(MOT_IDLE, true);
            setProc(&CPlayer::procIdle);
        }
    } else {
        if (fabs(rotY) > 4.0) {
            rotY += 4.0f;
        } else {
            rotY = 0.0f;
            m_endF = true;
            setMotion(MOT_IDLE, true);
            setProc(&CPlayer::procIdle);
        }
    }
    MgActorRotYSet(m_player->actor, rotY);
}

void CPlayer::procEnd()
{
}

void CPlayer::initMotion()
{
    m_motion.clear();
    addMotion(0x930000);
    addMotion(0x930001);
    addMotion(0x930018);
    addMotion(0x930014);
    addMotion(0x930022);
    addMotion(0x930026);
    addMotion(0x930028);
    CharMotionDataClose(m_charNo);
}

void CPlayer::addMotion(int dataNum)
{
    m_motion.push_back(CharMotionCreate(m_charNo, dataNum));
}

void CPlayer::setMotion(unsigned int no, bool loopF)
{
    if (m_motNo == no) {
        return;
    }
    s16 motId = m_motion[no];
    Hu3DModelAttrSet(m_model, HU3D_MOTATTR_PAUSE);
    CharMotionShiftSet(m_charNo, motId, 0.0f, 8.0f, loopF ? HU3D_MOTATTR_LOOP : HU3D_MOTATTR_NONE);
    CharMotionSpeedSet(m_charNo, 1.0f);
    m_motNo = no;
}

void CPlayer::onStart(const CEvent *event)
{
    MgPlayerDespawn(m_player);
    setProc(&CPlayer::procIntro);
}

void CPlayer::onPlay(const CEvent *event)
{
    MgPlayerSpawn(m_player, &m_hit.m_pos);
    setProc(&CPlayer::procPlay);
    MgPlayerAttrReset(m_player, MGPLAYER_ATTR_COMSTK);
}

void CPlayer::onFinish(const CEvent *event)
{
    m_hit.m_activeF = false;
    MgPlayerAttrSet(m_player, MGPLAYER_ATTR_COMSTK);
    if (m_aliveF) {
        MgPlayerPosSet(m_player, &m_hit.m_pos);
        setMotion(MOT_WALK, true);
        setProc(&CPlayer::procTurn);
    }
}

void CPlayer::onResult(const CEvent *event)
{
    setProc(&CPlayer::procEnd);
    MgPlayerDespawn(m_player);
    if (m_aliveF) {
        CMinigameCore::AddWinner(m_playerNo);
        setMotion(MOT_WIN, false);
    } else {
        setMotion(MOT_LOSE, false);
    }
}

void CPlayer::onLight(const CEvent *event)
{
    m_light->setLevel(1.0f);
}

void CPlayer::onDark(const CEvent *event)
{
    m_light->setLevel(0.0f);
}

void CPlayer::onQuake(const CEvent *event)
{
    omVibrate(m_playerNo, 45, 7, 3);
    setMotion(MOT_QUAKE, false);
}

/* called when a player touches something; type 0 is the stage */
int CPlayer::OnHit(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b)
{
    if (b->type != 0) {
        return 0;
    }
    CComInfo *info = CComInfo::getInstance();
    CPlayer *player = info->getPlayer(b->paramB);
    player->addWallTime();
    return 1;
}

void CPlayer::addWallTime()
{
    m_wallTime++;
}

} // namespace m673
