#define M655DLL_MINIGAME_AFTER
#include "REL/m655DLL/player.h"
#include "REL/m655DLL/m655.h"
#include "REL/m655DLL/minigame.h"
#include "REL/m655DLL/player_table_1vs1.h"
#include "REL/m655DLL/random.h"
#include "REL/m655DLL/rope.h"
#include "REL/m655DLL/shaft.h"
#include "REL/m655DLL/sound3d.h"
#include "REL/m655DLL/stage.h"

#define RAD_TO_DEG(rad) (180.0 * ((rad) / M_PI))

namespace m655 {

static const unsigned int s_motion[] = {
    0x930000, 0x930001, 0x93003C, 0x8E009C, 0x93003F, 0x930004, 0x930022, 0x930006, 0x930028,
};

static Vec s_startPos[entry_num] = {
    { MeterToCm(-1.5), MeterToCm(4.05), MeterToCm(-7.5) },
    { MeterToCm(0.9), MeterToCm(4.05), MeterToCm(-7.5) },
};
static Vec s_placePos[CRope::NUMBEROF_ROPE] = {
    { MeterToCm(-2.5), MeterToCm(4.05), MeterToCm(-6.5) },
    { MeterToCm(0.0), MeterToCm(4.05), MeterToCm(-6.5) },
    { MeterToCm(2.5), MeterToCm(4.05), MeterToCm(-6.5) },
};

static std::vector<CPlayer *> sm_players;
static int s_landNum;
static int s_readyNum;
static bool s_usedF[CRope::NUMBEROF_ROPE]; /* the ropes that the players stand at */

void CPlayer::Create()
{
    const Vec *pos = s_startPos;
    int table[entry_num];
    GetPlayerTable1vs1(table);
    sm_players.clear();
    for (int i = 0; i < entry_num; i++) {
        sm_players.push_back(new CPlayer(table[i], i, pos++));
    }
    CharEffectLayerSet(3);
    s_landNum = 0;
    s_readyNum = 0;
    s_usedF[0] = true;
    s_usedF[1] = false;
    s_usedF[2] = true;
}

void CPlayer::SelectAll()
{
#line 116
    assert(sm_players.size() == entry_num);
    for (int i = 0; i < entry_num; i++) {
        CPlayer *player = sm_players[i];
        player->m_icon.reset(new CIcon(player->m_no, player->getCharNo()));
        player->m_icon->setPos(player->m_place);
        player->m_icon->show();
    }
}

void CPlayer::StartAll()
{
#line 128
    assert(sm_players.size() == entry_num);
    for (int i = 0; i < entry_num; i++) {
        CPlayer *player = sm_players[i];
        player->m_com->on_start();
        player->setProc(&CPlayer::procSelect);
    }
}

bool CPlayer::IsIdleAll()
{
#line 139
    assert(sm_players.size() == entry_num);
    for (int i = 0; i < entry_num; i++) {
        CPlayer *player = sm_players[i];
        if (!player->isProc(&CPlayer::procIdle) && !player->isProc(&CPlayer::procSelect)
            && !player->isProc(&CPlayer::procWait)) {
            return false;
        }
    }
    return true;
}

void CPlayer::ResultAll()
{
#line 156
    assert(sm_players.size() == entry_num);
    for (int i = 0; i < entry_num; i++) {
        sm_players[i]->result();
    }
}

int CPlayer::GetReadyNum()
{
    return s_readyNum;
}

int CPlayer::GetLandNum()
{
    return s_landNum;
}

int CPlayer::GetRandomNo()
{
    if (s_readyNum <= 0) {
        return -1;
    }
    if (s_landNum > 0) {
        return -1;
    }
#line 186
    assert(sm_players.size() == entry_num);
    std::vector<int> list;
    for (int i = 0; i < entry_num; i++) {
        CPlayer *player = sm_players[i];
        if (player->m_decideF) {
            list.push_back(player->m_no);
        }
    }
    return list[CRandom::irandom() % list.size()];
}

CPlayer *CPlayer::GetPlayer(int no)
{
#line 201
    assert(sm_players.size() == entry_num);
    for (int i = 0; i < entry_num; i++) {
        CPlayer *player = sm_players[i];
        if (player->m_no == no) {
            return player;
        }
    }
#line 209
    assert(!"No player found.\n");
    return NULL;
}

int CPlayer::GetSpheres(std::vector<CSphere *> &list)
{
#line 216
    assert(sm_players.size() == entry_num);
    list.clear();
    for (int i = 0; i < entry_num; i++) {
        CPlayer *player = sm_players[i];
        list.push_back(&player->m_sphere);
    }
    return list.size();
}

/* keeps two players apart; the one behind steps back */
void CPlayer::Push(CPlayer *a, CPlayer *b)
{
    CSphere *sphereA = &a->m_sphere;
    CSphere *sphereB = &b->m_sphere;
    if (PushSphere(sphereA, sphereB, 0.5f, 1.0f)) {
        float speed = SpeedToFrame(100.0);
        if (sphereA->m_pos.z < sphereB->m_pos.z) {
            sphereA->m_pos.z -= speed;
        } else {
            sphereB->m_pos.z -= speed;
        }
    }
}

static inline void SetW(CCtrlPoint &point, float w)
{
    point.w = w;
}

CPlayer::CPlayer(int playerNo, int no, const Vec *pos)
    : CPlayerChara(playerNo, 1), CGameObj(0), m_proc(&CPlayer::procIdle), m_no(no), m_height(0.8 * getHeight()),
      m_decideF(false), m_landF(false), m_sphere(*pos, 0.3 * getHeight()), m_rotY(0.0f, 360.0f, 0.0f),
      m_rotX(0.0f, 360.0f, 0.0f), m_place(no == 0 ? 0 : 2), m_shadowPoint(0), m_camPoint(1),
      m_com(isCom() ? (CCom *)new CComPlayer(this) : (CCom *)new CComHuman(this))
{
    setLayer(3);
    setShadow();
    listen(0);
    SetVec(&m_vel, 0.0, 0.0, 0.0);
    updateModel();
    initMotion();
    set(0x930000);
    SetW(m_shadowPoint, 0.5 * getHeight());
    SetW(m_camPoint, m_height);
}

CPlayer::~CPlayer() {}

/* not used */
inline void CPlayer::start()
{
    m_com->on_start();
    setProc(&CPlayer::procSelect);
}

/* not used */
inline void CPlayer::stop()
{
    setProc(&CPlayer::procIdle);
}

/* calls func for every pair of the list's items */
template <class List, class Func>
void ForEachPair(List &list, Func func)
{
    typename List::iterator it = list.begin();
    typename List::iterator end = list.end();
    typename List::iterator last = end - 1;
    while (it != last) {
        typename List::iterator a = it++;
        typename List::iterator b = it;
        while (b != end) {
            func(*a, *b++);
        }
    }
}

void CPlayer::on_update()
{
    (this->*m_proc)();
    ForEachPair(sm_players, Push);
    updateModel();
}

void CPlayer::on_event(const CEvent *event)
{
    switch (event->type) {
        case 2:
            decide();
            break;
        case 3:
            jump();
            break;
    }
}

void CPlayer::updateModel()
{
    Vec rot = { 0.0f, 0.0f, 0.0f };
    rot.x = m_rotX.get();
    rot.y = m_rotY.get();
    setPos(&m_sphere.m_pos);
    setRot(&rot);
    SetVoicePan(1, getCharNo(), &m_sphere.m_pos);
    /* the way from the rope to the stage: the camera's point is the largest in the middle */
    float startZ = s_placePos[m_place].z;
    float endZ = CStage::getInstance()->getPoint().z;
    float z = m_sphere.m_pos.z;
    float rate = Clamp((z - startZ) / (endZ - startZ), 0.0f, 1.0f);
    float t = rate < 0.2 ? Lerp(0.0, 0.5, rate / 0.2) : Lerp(0.5, 1.0, (rate - 0.2) / 0.8);
    float level = (1.0 - cos(M_PI * (2.0f * t))) / 2.0;
    float size = Lerp(m_height, MeterToCm(8.4f), level);
    SetW(m_camPoint, Lerp(m_camPoint.getW(), size, 0.05));
    CShaft::getInstance()->setLevel(level);
    const Vec &shadowPos = m_sphere.getPos();
    m_shadowPoint.setPos(shadowPos);
    const Vec &camPos = m_sphere.getPos();
    m_camPoint.setPos(camPos);
    m_shadowPoint.y += m_shadowPoint.getW();
    m_camPoint.y += m_camPoint.getW();
}

void CPlayer::procIdle() {}

template <class T>
static inline int Sign(T x)
{
    return x == 0 ? 0 : x < 0 ? -1 : 1;
}

/* to the next rope that is free */
void CPlayer::movePlace(int dir)
{
    if (dir == 0) {
        return;
    }
    int step = dir == 0 ? 0 : dir < 0 ? -1 : 1;
    for (int place = m_place + step; place >= 0 && place < CRope::NUMBEROF_ROPE; place += step) {
        if (!s_usedF[place]) {
            s_usedF[m_place] = false;
            s_usedF[place] = true;
            m_place = place;
            PlaySe(0x81E);
            return;
        }
    }
}

void CPlayer::procSelect()
{
    m_com->on_update();
    m_icon->setPos(m_place);
}

void CPlayer::decide()
{
    if (!m_decideF) {
        m_decideF = true;
        shift(0x930001, SecToFrame(0.1), 0.0f, HU3D_MOTATTR_LOOP);
        m_icon->hide();
        PlaySe(0x81F);
        setProc(&CPlayer::procWalk);
    }
}

static inline float Atan2(float y, float x)
{
    return atan2(y, x);
}

static inline double Distance(const Vec &a, const Vec &b)
{
    return sqrt(PSVECSquareDistance(&a, &b));
}

/* to the rope */
void CPlayer::procWalk()
{
    const Vec &goal = s_placePos[m_place];
    Vec dir;
    double len = Distance(goal, m_sphere.m_pos, dir);
    double speed = SpeedToFrame(250.0);
    double move = Min(speed, len);
    if (move > 0.0) {
        m_rotY.approach(RAD_TO_DEG(Atan2(dir.x, dir.z)), 0.1);
        const Vec &step = Scale(dir, move / len);
        PSVECAdd(&step, &m_sphere.m_pos, &m_sphere.m_pos);
        double range = 28.0 * speed;
        if (Distance(goal, m_sphere.m_pos) <= range) {
            SendEvent(m_place + 1, 0, 0.0f);
        }
        return;
    }
    if (++s_readyNum >= entry_num) {
        SendEvent(0, 1, 0.0f);
    }
    m_hold.set(0.0f, 1.0f, SecToFrame(0.4));
    shift(0x93003C, SecToFrame(0.4), 0.0f, HU3D_MOTATTR_LOOP);
    PlaySound3D(1, 0x820, &m_sphere.m_pos);
    setProc(&CPlayer::procTurn);
}

static inline double FAbs(float x)
{
    return fabs(x);
}

/* takes the rope */
void CPlayer::procTurn()
{
    holdRope(true, m_hold.update());
    m_rotY.approach(0.0f, 0.2);
    if (FAbs(m_rotY.diff(0.0f)) > 1.0 || !isShiftEnd()) {
        return;
    }
    m_rotY.set(0.0f);
    if (!m_hold.isRunning()) {
        setProc(&CPlayer::procWait);
    }
}

void CPlayer::procWait()
{
    holdRope(true, 1.0f);
}

void CPlayer::jump()
{
    if (m_decideF) {
        setProc(&CPlayer::procJump);
        shift(0x8E009C, SecToFrame(0.3), 0.0f, HU3D_MOTATTR_LOOP);
    }
}

void CPlayer::procJump()
{
    holdRope(true, 1.0f);
    if (getMotTime() < 9.0f) {
        return;
    }
    SetVec(&m_vel, 0.0, SpeedToFrame(500), SpeedToFrame(200));
    setProc(&CPlayer::procSwing);
}

void CPlayer::procSwing()
{
    Vec oldPos = m_sphere.m_pos;
    PSVECAdd(&m_vel, &m_sphere.m_pos, &m_sphere.m_pos);
    m_sphere.m_pos.y -= s_gravity;
    m_vel.y -= s_gravity;
    holdRope(false, 1.0f);
    float seZ = -450.0f;
    if (oldPos.z < seZ && m_sphere.m_pos.z >= seZ) {
        PlaySound3D(1, 0x821, &m_sphere.m_pos);
    }
    bool stageF = CStage::getInstance()->getPlace() == m_place;
    if (stageF) {
        CStage::getInstance()->setPosX(m_sphere.m_pos.x);
    }
    float landZ = CStage::getInstance()->getPoint().z - MeterToCm(0.6);
    Vec landPos;
    if (!getLandPos(&landPos)) {
        return;
    }
    if (landPos.z < landZ) {
        return;
    }
    shift(0x930004, SecToFrame(0.3), 0.0f, 0x40000010);
    Vec handPos;
    Vec vel = { 0.0f, 0.0f, 0.0f };
    vel.z = SpeedToFrame(1600.0);
    getHandPos(&handPos);
    PSVECAdd(&vel, &handPos, &handPos);
    CRope::Get(m_place)->pull(&handPos, &vel, 1.0f);
    setProc(stageF ? &CPlayer::procLand : &CPlayer::procFall);
}

void CPlayer::procLand()
{
    PSVECAdd(&m_vel, &m_sphere.m_pos, &m_sphere.m_pos);
    m_vel.y -= s_gravity;
    m_rotX.approach(0.0f, 0.05);
    CStage::getInstance()->setPosX(m_sphere.m_pos.x);
    float landY = CStage::getInstance()->getPoint().y;
    if (m_sphere.m_pos.y > landY) {
        return;
    }
    m_sphere.m_pos.y = landY;
    SetVec(&m_vel, 0.0, 0.0, 0.0);
    m_rotX.set(0.0f);
    m_landF = true;
    s_landNum++;
    CMinigameCore::AddWinner(getNo());
    resetAttr(HU3D_MOTATTR_PAUSE);
    setProc(&CPlayer::procLandEnd);
}

void CPlayer::procLandEnd()
{
    if (!isShiftEnd() || !isEnd()) {
        return;
    }
    shift(0x930000, SecToFrame(0.3), 0.0f, HU3D_MOTATTR_LOOP);
    setProc(&CPlayer::procIdle);
}

void CPlayer::procFall()
{
    float oldY = m_sphere.m_pos.y;
    PSVECAdd(&m_vel, &m_sphere.m_pos, &m_sphere.m_pos);
    m_vel.y -= s_gravity;
    m_rotX.approach(0.0f, 0.05);
    float landY = CStage::getInstance()->getPoint().y;
    float voiceY = landY + MeterToCm(0.0f);
    float hideY = landY - MeterToCm(5.0f);
    float endY = -1000.0f;
    if (m_sphere.m_pos.y < voiceY) {
        shift(0x930022, SecToFrame(0.3), 0.0f, HU3D_MOTATTR_LOOP);
        if (oldY >= voiceY) {
            PlaySound3D(1, 0x822, &m_sphere.m_pos);
        }
    }
    if (m_sphere.m_pos.y < hideY) {
        m_shadowPoint.disable();
        m_camPoint.disable();
    }
    if (m_sphere.m_pos.y > endY) {
        return;
    }
    m_sphere.m_pos.y = endY;
    SetVec(&m_vel, 0.0, 0.0, 0.0);
    CModel::setAttr(HU3D_ATTR_DISPOFF);
    CharModelVoiceFlagSet(getCharNo(), FALSE);
    rumble(RUMBLE_MIDDLE, SecToFrame(0.4));
    setProc(&CPlayer::procIdle);
}

void CPlayer::respawn()
{
    m_shadowPoint.enable();
    m_camPoint.enable();
    set(0x93003F);
    CModel::setAttr(HU3D_MOTATTR_LOOP);
    resetAttr(HU3D_ATTR_DISPOFF);
    CharModelVoiceFlagSet(getCharNo(), TRUE);
}

static inline Vec &Subtract(const Vec &a, const Vec &b, Vec &out)
{
    PSVECSubtract(&a, &b, &out);
    return out;
}

/* pos is for the item hook */
void CPlayer::setHookPos(const Vec *pos)
{
    char *hook = CharModelItemHookGet(getCharNo(), 2, 4);
    Vec ofs;
    getObjPos(hook, &ofs);
    const Vec &move = Subtract(m_sphere.m_pos, ofs, ofs);
    PSVECAdd(pos, &move, &m_sphere.m_pos);
}

void CPlayer::startLand()
{
    m_place = CStage::getInstance()->getPlace();
    SetVec(&m_vel, 0.0, 0.0, 0.0);
    shift(0x930004, SecToFrame(0.3), 0.0f, 0x40000010);
    setProc(&CPlayer::procLand);
}

Vec *CPlayer::getHandPos(Vec *pos)
{
    char *hook = CharModelItemHookGet(getCharNo(), 2, 0);
    getObjPos(hook, pos);
    return pos;
}

static inline void MtxTrans(Mtx m, float x, float y, float z)
{
    PSMTXTrans(m, x, y, z);
}

static inline void MtxTransApply(Mtx m, float x, float y, float z)
{
    PSMTXTransApply(m, m, x, y, z);
}

void CPlayer::holdRope(bool fixF, float rate)
{
    CRope *rope = CRope::Get(m_place);
    Vec handPos;
    Vec ropePos;
    Vec *hand = getHandPos(&handPos);
    if (rope->pull(hand, &ropePos, rate) && !fixF) {
        Vec move;
        PSVECSubtract(&ropePos, &handPos, &move);
        float angle = RAD_TO_DEG(Atan2(move.z, move.y));
        float turn = 0.2 * m_rotX.diff(angle);
        m_rotX.add(turn);
        PSVECAdd(&move, &m_sphere.m_pos, &m_sphere.m_pos);
        const Vec &force = Scale(move, 0.5f);
        PSVECAdd(&force, &m_vel, &m_vel);
        Mtx m;
        Mtx rot;
        MtxTrans(m, -ropePos.x, -ropePos.y, -ropePos.z);
        PSMTXRotRad(rot, 'x', MTXDegToRad(-turn));
        PSMTXConcat(rot, m, m);
        MtxTransApply(m, ropePos.x, ropePos.y, ropePos.z);
        PSMTXMultVec(m, &m_sphere.m_pos, &m_sphere.m_pos);
    }
}

bool CPlayer::getLandPos(Vec *pos)
{
    const float height = m_sphere.m_pos.y - CStage::getInstance()->getPoint().y;
    if (height < 0.0f) {
        return false;
    }
    float time = m_vel.y / s_gravity + sqrt(2.0 * height / s_gravity);
    SetVec(pos, m_sphere.m_pos.x + time * m_vel.x, CStage::getInstance()->getPoint().y,
        m_sphere.m_pos.z + time * m_vel.z);
    return true;
}

void CPlayer::result()
{
    if (m_landF) {
        shift(0x930006, 16.0f, 0.0f, 0);
    } else {
        !m_decideF;
    }
    setProc(&CPlayer::procIdle);
}

void CPlayer::initMotion()
{
    add(s_motion, 9);
    CCharaMotion::setAttr(0x8E009C, 1);
}

} // namespace m655
