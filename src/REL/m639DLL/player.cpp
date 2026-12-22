/* player.cpp -- m639::CPlayer: a player at the handle of a fan. */
#define M639DLL_MINIGAME_AFTER
#include "REL/m639DLL/player.h"
#include "REL/m639DLL/param.h"
#include "REL/m639DLL/minigame.h"
#include "REL/m639DLL/event.h"
#include "REL/m639DLL/game_object_man.h"
#include "REL/m639DLL/judge.h"
#include "REL/m639DLL/sound3d.h"

namespace m639 {

static const Vec s_pos[] = {
    { 719.37067f, -841.4495f, 1805.898f },
    { 401.1726f, -841.4495f, 1487.7003f },
    { 82.97457f, -841.4495f, 1169.5018f },
    { -235.2234f, -841.4495f, 851.30396f },
};

CTurnCount::CTurnCount() : m_count(0), m_frame()
{
    for (int i = 0; i < 60; i++) {
        m_frame.push(false);
    }
}

int CTurnCount::get()
{
    return m_count;
}

void CTurnCount::update(u8 turnF)
{
    if (turnF) {
        m_count++;
    }
    if (m_frame.front()) {
        m_count--;
    }
    m_frame.pop();
    m_frame.push(turnF);
}

void CPlayer::Create()
{
    int members[2] = { 0, 0 };
    for (int i = 0; i < 4; i++) {
        int team = GwPlayerConf[i].grpNo == 0 ? 0 : 1;
        if (members[team] >= 2) {
            team = team == 0 ? 1 : 0;
        }
        int &num = members[team];
        int no = num + team * 2;
        new CPlayer(i, team, no);
        num++;
    }
#line 98
    assert(members[0] == 2);
    assert(members[1] == 2);
}

inline void CPlayer::start()
{
    m_startF = true;
    m_com->on_start();
    setProc(&CPlayer::procPlay);
}

void CPlayer::StartAll()
{
    std::vector<CPlayer *> players;
    GetAll(players);
    int num = players.size();
    for (int i = 0; i < num; i++) {
        players[i]->start();
    }
}

void CPlayer::FinishAll()
{
    int team = -1;
    int winner = CJudge::getInstance()->getWinner();
    switch (winner) {
        case 0:
            team = 0;
            break;
        case 1:
            team = 1;
            break;
    }
    std::vector<CPlayer *> players;
    GetAll(players);
    int num = players.size();
    for (int i = 0; i < num; i++) {
        CPlayer *player = players[i];
        if (player->m_team == team) {
            player->m_winF = true;
            CMinigameCore::AddWinner(player->getNo());
        }
        player->finish();
    }
}

void CPlayer::ResultAll()
{
    std::vector<CPlayer *> players;
    GetAll(players);
    int num = players.size();
    for (int i = 0; i < num; i++) {
        players[i]->result();
    }
}

void CPlayer::GetAll(std::vector<CPlayer *> &players)
{
    std::vector<CGameObj *> objs;
    std::vector<CGameObj *> objs1;
    CGameObjMan::GetObjs(0, objs);
    CGameObjMan::GetObjs(1, objs1);
    objs.insert(objs.end(), objs1.begin(), objs1.end());
    int num = objs.size();
    players.clear();
    for (int i = 0; i < num; i++) {
        players.push_back(static_cast<CPlayer *>(objs[i]));
    }
}

/* the character at place no */
int CPlayer::GetCharNo(int no)
{
    std::vector<CGameObj *> objs;
    CGameObjMan::GetObjs(no / 2, objs);
    int n = objs.size();
#line 166
    assert(n > 0);
    for (int i = 0; i < n; i++) {
        CPlayer *player = static_cast<CPlayer *>(objs[i]);
        if (player->m_ch - 1 == no) {
            return player->getCharNo();
        }
    }
    return -1;
}

void CPlayer::GetShadowPoints(std::vector<CSphere> &points)
{
    std::vector<CPlayer *> players;
    GetAll(players);
    int num = players.size();
    points.clear();
    for (int i = 0; i < num; i++) {
        CPlayer *player = players[i];
        CSphere point;
        Hu3DModelPosGet(GetId(player), &point.pos);
        point.pos.x -= 120.0;
        point.pos.y += 120.0;
        point.pos.z += 120.0;
        point.setRadius(MeterToCm(2.1));
        points.push_back(point);
    }
}

CPlayer::CPlayer(int playerNo, int team, int no)
    : CPlayerChara(playerNo, 2), CGameObj(team), m_proc(&CPlayer::procIdle), m_hook(CharModelItemHookGet(getCharNo(), 4, 0)),
      m_team(team), m_ch(no + 1), m_no(no), m_item(team == 0 ? 0x62000AU : 0x62000BU), m_startF(false), m_winF(false),
      m_stick(0.0f), m_preStick(0.0f), m_speed(0.0f), m_dir(0.0f), m_motTime(0.0f), m_wait(0),
      m_com(isCom() ? (CCom *)new CComPlayer(this) : (CCom *)new CComNone(this))
{
    setLayer(5);
    setShadow();
    addMotions();
    setPos(&s_pos[no]);
    m_rot.x = 0.0f;
    m_rot.y = -45.0f;
    m_rot.z = 0.0f;
    setRot(&m_rot);
    int id = GetId(this);
    Hu3DModelHookSet(id, m_hook, m_item.id());
    m_item.setShadow();
    set(0x8E0073);
}

CPlayer::~CPlayer() {}

void CPlayer::on_update()
{
    m_com->on_update();
    (this->*m_proc)();
    SetVoicePan(1, getCharNo(), &s_pos[m_no]);
}

void CPlayer::procIdle() {}

void CPlayer::procPlay()
{
    if (0.0f == m_stick) {
        if (0.0f != m_preStick) {
            m_wait.set(SecToFrame(1));
        } else if (m_wait.update()) {
            m_dir = 0.0f;
        }
    }
    float diff = m_stick - m_preStick;
    float dir = Sign(diff);
    bool stopF = 0.0f == m_dir;
    bool moveF = 0.0f != dir;
    if (stopF && moveF) {
        m_dir = dir;
    }
    bool turnF = fabs(m_stick) >= 1.0 && m_dir == dir;
    if (turnF) {
        m_dir = -m_dir;
        SendEvent(m_ch, 0, 0.0f);
    }
    m_preStick = m_stick;
    m_turn.update(turnF);
    m_speed = Lerp(m_speed, 0.2f * m_turn.get(), 0.2);
    if (m_speed < 0.1) {
        if (isShiftEnd()) {
            shift(0x8E0073, 16.0f, 0.0f, HU3D_MOTATTR_LOOP);
            resetAttr(HU3D_MOTATTR_PAUSE);
        }
    } else {
        shift(0x8E0074, 8.0f, 5.0f, HU3D_MOTATTR_LOOP);
        setMotSpeed(m_speed);
        float time = CChara::getMotTime();
        if ((m_motTime < 5.0 && time >= 5.0) || (m_motTime < 15.0 && time >= 15.0)) {
            PlaySound3D(1, 0x76B, &s_pos[m_no]);
        }
        m_motTime = time;
    }
}

/* turns to the camera */
void CPlayer::procFinish()
{
    m_rot.y = Lerp(m_rot.y, -180.0f, 0.1);
    setRot(&m_rot);
}

void CPlayer::setPower(float x)
{
    m_stick = Clamp(x / 0.7f, -1.0f, 1.0f);
}

void CPlayer::finish()
{
    CharModelHookDustCreate(getCharNo(), m_hook);
    shift(0x930000, 16.0f, 0.0f, HU3D_MOTATTR_LOOP);
    resetAttr(HU3D_MOTATTR_PAUSE);
    setProc(&CPlayer::procFinish);
}

void CPlayer::result()
{
    shift(m_winF ? 0x930006 : 0x930028, 16.0f, 0.0f, 0);
    setProc(&CPlayer::procIdle);
}

void CPlayer::addMotions()
{
    static const unsigned int motion[] = { 0x8E0073, 0x8E0074, 0x930000, 0x930006, 0x930028 };
    add(motion, 5);
}

} // namespace m639
