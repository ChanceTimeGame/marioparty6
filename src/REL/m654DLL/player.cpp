#include "REL/m654DLL/player.h"
#include "REL/m654DLL/param.h"
#include "REL/m654DLL/minigame.h"
#include "REL/m654DLL/angle.h"
#include "REL/m654DLL/man_map.h"
#include "REL/m654DLL/player_table_1vs1.h"
#include "REL/m654DLL/random.h"
#include "REL/m654DLL/score.h"
#include "REL/m654DLL/sound3d.h"

namespace m654 {

/* (1 - t) a + t b */
template <class T>
static inline T Lerp(T a, T b, double t)
{
    return (1.0 - t) * a + t * b;
}

std::vector<CPlayer *> CPlayer::sm_players;
static int s_clearNum;

static const unsigned int s_motionData[3] = { 0x93001E, 0x930006, 0x930028 };

static CPlayerPos s_startPos[CPlayer::entry_num] = {
    { { Meter(-7.5), Meter(5.26), Meter(-12.0) },
      { { Meter(-6.5), Meter(5.26), Meter(-6.5) }, { Meter(-1.4), Meter(1.1), Meter(-0.6) } } },
    { { Meter(7.5), Meter(5.26), Meter(-12.0) },
      { { Meter(6.5), Meter(5.26), Meter(-6.5) }, { Meter(1.4), Meter(1.1), Meter(-0.6) } } },
};

void CPlayer::Create()
{
    const CPlayerPos *pos = s_startPos;
    CPlayerTable table;
    table.init();
    sm_players.clear();
    for (int i = 0; i < entry_num; i++) {
        sm_players.push_back(new CPlayer(table.m_no[i], pos++));
    }
    sm_players[CRandom::irandom(entry_num)]->m_turnF = true;
    CharEffectLayerSet(3);
    s_clearNum = 0;
}

/* the asserts stay on their retail lines */





















































/* 0: to the first point of the way in, and the stage's motion starts; 1: to the second */
void CPlayer::EnterAll(int no)
{
    assert(sm_players.size() == entry_num);
    for (int i = 0; i < entry_num; i++) {
        CPlayer *player = sm_players[i];
        if (no == 0) {
            player->enter();
        } else {
            player->enterStage();
        }
    }
    if (no == 0) {
        CMapMan::getInstance()->startMotion();
    }
}


void CPlayer::StartAll()
{
    assert(sm_players.size() == entry_num);
    for (int i = 0; i < entry_num; i++) {
        CPlayer *player = sm_players[i];
        player->start();
    }
}




bool CPlayer::IsIdleAll()
{
    assert(sm_players.size() == entry_num);
    for (int i = 0; i < entry_num; i++) {
        CPlayer *player = sm_players[i];
        if (!player->isProc(&CPlayer::procIdle)) {
            return false;
        }
    }
    return true;
}




/* the players walk to the front of the stage */
void CPlayer::FinishAll()
{
    assert(sm_players.size() == entry_num);
    for (int i = 0; i < entry_num; i++) {
        CPlayer *player = sm_players[i];
        Vec pos;
        pos.x = Lerp(-140.0, 140.0, i);
        pos.y = 110.0f;
        pos.z = 200.0f;
        player->finish();
        player->m_path.push_back(pos);
    }
}





void CPlayer::ResultAll()
{
    assert(sm_players.size() == entry_num);
    for (int i = 0; i < entry_num; i++) {
        CPlayer *player = sm_players[i];
        player->result();
    }
}

int CPlayer::GetClearNum()
{
    return s_clearNum;
}

#define SIGN(x) ((x) == 0.0f ? 0.0f : ((x) < 0.0f ? -1.0f : 1.0f))

CPlayer::CPlayer(int no, const CPlayerPos *pos)
    : CPlayerInfo(no),
      CCharaMotion(getCharNo()),
      CGameObj(0),
      m_proc(&CPlayer::procIdle),
      m_despawnF(true),
      m_pushF(false),
      m_turnF(false),
      m_finishF(false),
      m_clearF(false),
      m_score(CScoreMan::Create(no, getCharNo(), SIGN(pos->start.x))),
      m_path(pos->path, pos->path + 2),
      m_pos(pos->start),
      m_rotY(0.0f),
      m_input(isCom() ? (CInput *)new CInputCom(this) : (CInput *)new CInputPad(this))
{
    MGACTOR_PARAM param = { 0.0f, 0.0f, 0, 0, NarrowHook, 0, 0, NULL };
    param.height = getHeight();
    param.radius = 42.0f;
    param.param = no;
    m_mp = MgPlayerCreate(no, &param, 1, 1, MGPLAYER_ACTFLAG_WALK | MGPLAYER_ACTFLAG_JUMP | MGPLAYER_ACTFLAG_HIPDROP | MGPLAYER_ACTFLAG_STUN, NULL);
    MgActorColMaskSet(m_mp->actor, 1);
    MgPlayerAttrSet(m_mp, MGPLAYER_ATTR_COMSTK);
    MgPlayerVibrateCreate(m_mp);
    add(s_motionData, 3);
    HU3D_MODELID id = m_mp->actor->mdlId;
    Hu3DModelLayerSet(id, 3);
    m_vel.x = 0.0f;
    m_vel.y = 0.0f;
    m_vel.z = 0.0f;
    MgActorPosSet(m_mp->actor, &m_pos);
    MgActorRotYSet(m_mp->actor, m_rotY);
    MgPlayerDespawn(m_mp);
    setDisp(false);
    setShadow(false);
    listen(getPlayerNo() + 1);
    setProc(&CPlayer::procIdle);
}

CPlayer::~CPlayer() {}

void CPlayer::on_update()
{
    (this->*m_proc)();
    updatePos();
    m_pushF = false;
}

void CPlayer::on_event(const CEvent *event)
{
    switch (event->type) {
        case 2:
            addPoint();
            break;
        case 3:
            miss();
            break;
    }
}

void CPlayer::enter()
{
    m_despawnF = false;
    MgPlayerSpawn(m_mp, &m_pos);
    setDisp(true);
    setShadow(true);
    MgPlayerComStkOn(m_mp);
    setProc(&CPlayer::procEnter);
}

void CPlayer::procEnter()
{
    Vec *pos = &*m_path.begin();
    if (MgPlayerVecChase(m_mp, pos, SecToFrameSpeed(250.0), 10.0f)) {
        Vec *it = m_path.begin();
        m_path.erase(it);
        setProc(&CPlayer::procIdle);
    }
}

void CPlayer::enterStage()
{
    MgPlayerModeSet(m_mp, MGPLAYER_MODE_JUMP);
    setProc(&CPlayer::procEnterStage);
}

void CPlayer::procEnterStage()
{
    Vec *pos = &*m_path.begin();
    if (MgPlayerVecChase(m_mp, pos, SecToFrameSpeed(1000.0), 20.0f)) {
        Vec *it = m_path.begin();
        m_path.erase(it);
        MgActorColMaskSet(m_mp->actor, 2);
        setProc(&CPlayer::procIdle);
    }
}

void CPlayer::start()
{
    MgPlayerAttrReset(m_mp, MGPLAYER_ATTR_COMSTK);
    m_input->start();
    setProc(&CPlayer::procPlay);
}

void CPlayer::procPlay()
{
    if (m_finishF) {
        startResult();
    } else {
        m_input->update();
        if (MgPlayerVibAttrCheck(m_mp, 0x200)) {
            SendEvent(getPlayerNo() + 1, 1, &m_pos, 0.0f);
        }
    }
}

void CPlayer::addPoint()
{
    if (m_score->getPoint() < 3 && m_score->addPoint() >= 3) {
        m_clearF = true;
        s_clearNum++;
        CMinigameCore::AddWinner(getPlayerNo());
    }
}

void CPlayer::miss()
{
    if (isProc(&CPlayer::procPlay)) {
        m_despawnF = true;
        MgPlayerDespawn(m_mp);
        MgPlayerVibrateKill(m_mp);
        set(0x93001E);
        setProc(&CPlayer::procMiss);
    }
}

void CPlayer::procMiss()
{
    rumble(RUMBLE_HEAVY, SecToFrame(0.8));
    setProc(&CPlayer::procMissWait);
}

void CPlayer::procMissWait()
{
    if (isEnd()) {
        m_despawnF = false;
        MgPlayerSpawn(m_mp, &m_pos);
        MgPlayerVibrateCreate(m_mp);
        MgPlayerStunSet(m_mp, MGPLAYER_STUN_KNOCKBACK, 180.0f + m_rotY, SecToFrame(0.5));
        setProc(&CPlayer::procStun);
    }
}

void CPlayer::procStun()
{
    switch (m_mp->subMode) {
        case 1:
            CharMotionShiftSet(m_mp->charNo, m_mp->omObj->mtnId[14], 0.0f, 5.0f, HU3D_MOTATTR_LOOP);
            m_mp->motNo = MGPLAYER_MOT_KNOCKBACK_BACK_END;
            m_mp->timer = SecToFrame(1.5);
            m_mp->subMode = 2;
            break;
        case 2:
            break;
        default:
            m_input->start();
            setProc(&CPlayer::procPlay);
            break;
    }
}

void CPlayer::finish()
{
    MgPlayerAttrSet(m_mp, MGPLAYER_ATTR_COMSTK);
    m_finishF = true;
}

void CPlayer::startResult()
{
    MgPlayerComStkOn(m_mp);
    setProc(&CPlayer::procResultWalk);
}

/* a player who is in the other one's way jumps; the right to jump then goes to the other one */
void CPlayer::procResultWalk()
{
    if (m_pushF && m_turnF) {
        MgPlayerModeSet(m_mp, MGPLAYER_MODE_JUMP);
    }
    Vec *pos = &*m_path.begin();
    if (MgPlayerVecChase(m_mp, pos, SecToFrameSpeed(400.0), 10.0f) && isGround()) {
        if (m_turnF) {
            for (int i = 0; i < entry_num; i++) {
                CPlayer *player = sm_players[i];
                if (!player->m_turnF) {
                    player->m_turnF = true;
                    break;
                }
            }
            m_turnF = false;
        }
        if (m_clearF) {
            SendEvent(0, 4, &m_pos, 0.0f);
        }
        setProc(&CPlayer::procResultTurn);
    }
}

/* turns to the camera */
void CPlayer::procResultTurn()
{
    if (m_mp->motNo == MGPLAYER_MOT_IDLE) {
        Vec cameraPos, dummy;
        Hu3DCameraPosGet(1, &cameraPos, &dummy, &dummy);
        const Vec *pos = &m_mp->actor->pos;
        float rot = RAD_TO_DEG(atan2(cameraPos.x - pos->x, cameraPos.z - pos->z));
        float rotY;
        MgActorRotYGet(m_mp->actor, &rotY);
        CAngle<float> angle(0.0f, 360.0f, rotY);
        MgActorRotYSet(m_mp->actor, angle.approach(rot, 0.1));
        if (fabs(angle.diff(rot)) < 1.0) {
            angle.set(rot);
            MgPlayerAttrSet(m_mp, MGPLAYER_ATTR_STUNOFF);
            setProc(&CPlayer::procIdle);
        }
    }
}

void CPlayer::result()
{
    shift(m_clearF ? 0x930006 : 0x930028, SecToFrame(0.3), 0.0f, 0);
    setProc(&CPlayer::procIdle);
}

void CPlayer::updatePos()
{
    if (!m_despawnF) {
        Vec old = m_pos;
        MgActorPosGet(m_mp->actor, &m_pos);
        VECSubtract(&m_pos, &old, &m_vel);
        MgActorRotYGet(m_mp->actor, &m_rotY);
        SetVoicePan(1, getCharNo(), &m_pos);
    }
}

bool CPlayer::isGround()
{
    u32 code = 0;
    MgActorColCodeGet(m_mp->actor, &code);
    return code & 0x407F;
}

void CPlayer::setDisp(bool on)
{
    int charNo = getCharNo();
    if (on) {
        CharModelAttrReset(charNo, HU3D_ATTR_DISPOFF);
    } else {
        CharModelAttrSet(charNo, HU3D_ATTR_DISPOFF);
    }
    CharModelVoiceFlagSet(charNo, on);
}

void CPlayer::setShadow(bool on)
{
    HU3D_MODELID id = m_mp->actor->mdlId;
    if (on) {
        Hu3DModelShadowSet((int)id);
    } else {
        Hu3DModelShadowReset((int)id);
    }
}














































































/* the actors touch: sets m_pushF of a's player */
int CPlayer::NarrowHook(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b)
{
    if (a->type != 0 || b->type != 0) {
        return 0;
    }
    assert(sm_players.size() == entry_num);
    CPlayer *player = NULL;
    for (int i = 0; i < entry_num; i++) {
        CPlayer *p = sm_players[i];
        if (a->paramB == p->m_mp->actor->param) {
            player = p;
            break;
        }
    }
    if (!player) {
        return 0;
    }
    player->m_pushF = true;
    return 1;
}

} // namespace m654
