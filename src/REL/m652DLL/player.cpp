/* player.cpp -- m652::CPlayer: a player on its lane. */
#define M652DLL_MINIGAME_AFTER
#include "REL/m652DLL/player.h"
#include "REL/m652DLL/m652.h"
#include "REL/m652DLL/minigame.h"
#include "REL/m652DLL/carrier.h"
#include "REL/m652DLL/event.h"
#include "REL/m652DLL/man_map.h"
#include "REL/m652DLL/player_table_1vs1.h"
#include "REL/m652DLL/random.h"
#include "REL/m652DLL/sound3d.h"

static inline Vec &Subtract(const Vec &a, const Vec &b, Vec &out)
{
    PSVECSubtract(&a, &b, &out);
    return out;
}

int Random(int max)
{
    return CRandom::irandom(max);
}

/* swaps each element with one of those from it on */
template <class Iterator>
inline void Shuffle(Iterator first, Iterator last)
{
    int num = last - first;
    if (num > 1) {
        --last;
        for (; first < last; ++first, --num) {
            std::swap(*first, *(first + Random(num)));
        }
    }
}

namespace m652 {

static const unsigned int s_motion[] = { 0x930022, 0x93003F, 0x930006, 0x930028 };

static std::vector<CPlayer *> sm_players;
static int s_goalNum;

void CPlayer::Create()
{
    static Vec pos = { MeterToCm(0.0), MeterToCm(4.05), MeterToCm(1.0) };
    int table[entry_num];
    GetPlayerTable1vs1(table);
    std::vector<int> order(entry_num, 0);
    order.clear();
    for (int i = 0; i < entry_num; i++) {
        order.push_back(i);
    }
    Shuffle(order.begin(), order.end());
    sm_players.clear();
    for (int i = 0; i < entry_num; i++) {
        int &no = order.at(i);
        const int &playerNo = table[no];
        sm_players.push_back(new CPlayer(playerNo, no, &pos));
    }
    CharEffectLayerSet(2);
    s_goalNum = 0;
}

void CPlayer::StartAll()
{
    CallAll(&CPlayer::start);
}

void CPlayer::FinishAll()
{
    CallAll(&CPlayer::finish);
}

void CPlayer::ResultAll()
{
    CallAll(&CPlayer::result);
}








































bool CPlayer::IsIdleAll()
{
    assert(sm_players.size() == entry_num);
    for (int i = 0; i < entry_num; i++) {
        CPlayer *player = sm_players[i];
        ProcFunc idle = &CPlayer::procIdle;
        if (player->m_proc != idle) {
            return false;
        }
    }
    return true;
}

void CPlayer::procIdle() {}

int CPlayer::GetGoalNum()
{
    return s_goalNum;
}




void CPlayer::CallAll(ProcFunc proc)
{
    assert(sm_players.size() == entry_num);
    for (int i = 0; i < entry_num; i++) {
        CPlayer *player = sm_players[i];
        (player->*proc)();
    }
}

CPlayer::CPlayer(int playerNo, int no, const Vec *pos)
    : CPlayerInfo(playerNo), CCharaMotion(getCharNo()), CGameObj(1), m_proc(&CPlayer::procIdle), m_no(no), m_camBit(1 << no),
      m_deadF(false), m_finishF(false), m_goalF(false), m_laneF(false), m_pos(*pos), m_rotY(180.0f), m_camPoint(no),
      m_shadowPoint(no + 2), m_com(isCom() ? (CCom *)new CComPlayer(this) : (CCom *)new CComNone(this))
{
    MGACTOR_PARAM param = { 0.0f };
    param.height = getHeight();
    param.radius = 42.0f;
    param.param = playerNo;
    m_player = MgPlayerCreate(playerNo, &param, 1, m_camBit, 3, NULL);
    MgPlayerAttrSet(m_player, 2);
    MgPlayerAttrSet(m_player, 1);
    MgActorColAttrSet(m_player->actor, 4);
    MgPlayerVibrateCreate(m_player);
    s16 model = m_player->actor->mdlId;
    Hu3DModelLayerSet(model, 2);
    add(s_motion, 4);
    MgActorPosSet(m_player->actor, (Vec *)pos);
    SetVec(&m_vel, 0.0, 0.0, 0.0);
    m_camPoint.setW(MeterToCm(3.5f));
    m_shadowPoint.setW(MeterToCm(1.5f));
    m_camPoint.setPos(*pos);
    m_shadowPoint.setPos(*pos);
    MgActorRotYSet(m_player->actor, m_rotY);
    showShadow();
    setProc(&CPlayer::procIdle);
    new CCarrier(this, no);
}

CPlayer::~CPlayer() {}

void CPlayer::on_update()
{
    (this->*m_proc)();
    updateShadow();
    updatePos();
}

void CPlayer::start()
{
    MgPlayerAttrReset(m_player, 1);
    m_com->on_start();
    setProc(&CPlayer::procPlay);
}

void CPlayer::procPlay()
{
    if (m_finishF) {
        turn();
        return;
    }
    m_com->on_update();
    if (checkFall()) {
        return;
    }
    checkLane();
    if (checkGoal()) {
        return;
    }
}

bool CPlayer::checkFall()
{
    if (m_pos.y < MeterToCm(-2.0f)) {
        fall();
        return true;
    }
    return false;
}

/* the code of the ground below, 0 in the air */
u32 CPlayer::getColCode()
{
    u32 code = 0;
    if (MgActorColCodeGet(m_player->actor, &code)) {
        return code;
    }
    return 0;
}

void CPlayer::checkLane()
{
    if (!m_laneF && (getColCode() & 4)) {
        CMap::getInstance()->openGoal(m_no);
        m_laneF = true;
    }
}

bool CPlayer::checkGoal()
{
    if (!(getColCode() & 2)) {
        return false;
    }
    if (s_goalNum < 1) {
        CMinigameCore::AddWinner(getNo());
        if (!isCom()) {
            SendEvent(0, 1, 0.0f);
        }
        m_goalF = true;
        s_goalNum++;
        goal();
    } else {
        turn();
    }
    return true;
}

void CPlayer::fall()
{
    m_vel.x = 0.0f;
    m_deadF = true;
    MgPlayerAttrSet(m_player, 1);
    MgPlayerDespawn(m_player);
    shift(0x930022, SecToFrame(0.3), 0.0f, HU3D_MOTATTR_LOOP);
    int seId = m_no == 0 ? 0x80F : 0x810;
    PlaySound3D(m_camBit, seId, &m_pos);
    setProc(&CPlayer::procFall);
}

void CPlayer::procFall()
{
    m_vel.y -= s_gravity;
    if (m_pos.y > MeterToCm(-20.0f)) {
        return;
    }
    SetVec(&m_vel, 0.0, 0.0, 0.0);
    setVisible(false);
    rumble(RUMBLE_HEAVY, 24);
    SendEvent(m_no + 2, 0, 1.0f);
    setProc(&CPlayer::procIdle);
}

void CPlayer::procLand()
{
    if (isGround()) {
        if (m_finishF) {
            turn();
        } else {
            start();
        }
    } else {
        checkFall();
    }
}

void CPlayer::finish()
{
    MgPlayerAttrSet(m_player, 1);
    m_finishF = true;
}

void CPlayer::goal()
{
    MgActorGravitySet(m_player->actor, 1.0f);
    MgPlayerComStkOn(m_player);
    setProc(&CPlayer::procGoal);
}

void CPlayer::procGoal()
{
    Vec pos = { 0.0f, 0.0f, 0.0f };
    pos.y = 405.0f;
    pos.z = -5050.0f;
    if (MgPlayerVecChase(m_player, &pos, SpeedToFrame(200.0), 30.0f)) {
        SendEvent(m_no + 1, 2, 0.0f);
        turn();
    }
}

void CPlayer::turn()
{
    MgPlayerAttrSet(m_player, 1);
    setProc(&CPlayer::procTurn);
}

void CPlayer::procTurn()
{
    Vec camPos;
    Vec dummy;
    Hu3DCameraPosGet(m_camBit, &camPos, &dummy, &dummy);
    const Vec &pos = m_player->actor->pos;
    float goal = 180.0 * (atan2(camPos.x - pos.x, camPos.z - pos.z) / M_PI);
    float rotY;
    MgActorRotYGet(m_player->actor, &rotY);
    CAngle<float> angle(0.0f, 360.0f, rotY);
    MgActorRotYSet(m_player->actor, angle.approach(goal, 0.2));
    if (fabs(angle.diff(goal)) < 1.0) {
        setProc(&CPlayer::procIdle);
    }
}

void CPlayer::result()
{
    shift(m_goalF ? 0x930006 : 0x930028, 16.0f, 0.0f, 0);
    setProc(&CPlayer::procIdle);
}

void CPlayer::updatePos()
{
    const s16 model = m_player->actor->mdlId;
    if (!m_deadF) {
        Vec oldPos = m_pos;
        MgActorPosGet(m_player->actor, &m_pos);
        PSVECSubtract(&m_pos, &oldPos, &m_vel);
        MgActorRotYGet(m_player->actor, &m_rotY);
    } else {
        PSVECAdd(&m_vel, &m_pos, &m_pos);
        Hu3DModelPosSetV(model, &m_pos);
        MgActorPosSet(m_player->actor, &m_pos);
        Vec rot = { 0.0f, 0.0f, 0.0f };
        rot.y = m_rotY;
        Hu3DModelRotSetV(model, &rot);
        MgActorRotYSet(m_player->actor, m_rotY);
    }
    m_camPoint.x = Clamp(m_pos.x, MeterToCm(-5.5f), MeterToCm(5.5f));
    m_camPoint.y = Clamp(m_pos.y + MeterToCm(1.0f), MeterToCm(-5.0f), MeterToCm(5.0f));
    m_camPoint.z = Clamp(m_pos.z, MeterToCm(-56.0f), MeterToCm(-1.2f));
    m_shadowPoint.setPos(m_pos);
    m_shadowPoint.y += m_shadowPoint.getW();
    SetVoicePan(m_camBit, getCharNo(), &m_pos);
}

bool CPlayer::isGround()
{
    if (m_deadF) {
        return false;
    }
    u32 code = 0;
    MgActorColCodeGet(m_player->actor, &code);
    return code & 0x407F;
}

bool CPlayer::isWall()
{
    if (m_deadF) {
        return false;
    }
    u32 code = 0;
    MgActorColCodeGet(m_player->actor, &code);
    return code & 0xBF80;
}

void CPlayer::showShadow()
{
    s16 model = m_player->actor->mdlId;
    Hu3DModelShadowSet(model);
}

void CPlayer::hideShadow()
{
    s16 model = m_player->actor->mdlId;
    Hu3DModelShadowReset(model);
}

/* no shadow in the air when there is no ground around */
void CPlayer::updateShadow()
{
    if (isGround()) {
        showShadow();
        return;
    }
    float radius = MeterToCm(1.0f);
    float start = CRandom::frandom(2.0 * M_PI);
    for (int i = 0; i < 3; i++) {
        float angle = start + 2.0 * M_PI * i / 3.0;
        Vec from;
        const Vec &pos = SetVec(&from, radius * sin(angle), 10.0f, radius * cos(angle));
        Vec to;
        to.x = pos.x;
        to.y = pos.y;
        to.z = pos.z;
        PSVECAdd(&m_pos, &from, &from);
        PSVECAdd(&m_pos, &to, &to);
        to.y = -1000.0f;
        MGACTOR_COLMAP_POLY poly;
        if (MgActorColMapPolyGet(&from, &to, 1, &poly)) {
            showShadow();
            return;
        }
    }
    hideShadow();
}

void CPlayer::setVisible(bool visibleF)
{
    int charNo = getCharNo();
    if (visibleF) {
        CharModelAttrReset(charNo, HU3D_ATTR_DISPOFF);
    } else {
        CharModelAttrSet(charNo, HU3D_ATTR_DISPOFF);
    }
    CharModelVoiceFlagSet(charNo, visibleF);
}

void CPlayer::startCarry()
{
    m_rotY = 0.0f;
    shift(0x93003F, 0.0f, 0.0f, HU3D_MOTATTR_LOOP);
    setVisible(true);
    setProc(&CPlayer::procCarry);
}

void CPlayer::procCarry() {}

/* pos is for the item hook */
void CPlayer::setHookPos(const Vec *pos)
{
    const s16 model = m_player->actor->mdlId;
    char *hook = CharModelItemHookGet(getCharNo(), 1, 4);
    Vec ofs;
    Hu3DModelObjPosGet(model, hook, &ofs);
    const Vec &diff = Subtract(m_pos, ofs, ofs);
    PSVECAdd(pos, &diff, &m_pos);
}

void CPlayer::endCarry()
{
    m_deadF = false;
    MgPlayerSpawn(m_player, &m_pos);
    MgPlayerPosSet(m_player, &m_pos);
    MgActorVelYSet(m_player->actor, 0.0f);
    setProc(&CPlayer::procLand);
}

} // namespace m652
