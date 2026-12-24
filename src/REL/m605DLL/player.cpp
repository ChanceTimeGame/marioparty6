/* player.cpp -- the players. The file name is ours: retail has no Id string here. */
#include "REL/m605DLL/event_func.h"
#include "REL/m605DLL/minigame.h"
#include "REL/m605DLL/player.h"
#include "REL/m605DLL/ball.h"
#include "REL/m605DLL/camera_obj.h"
#include "REL/m605DLL/com.h"
#include "REL/m605DLL/game_object_man.h"
#include "REL/m605DLL/m605.h"
#include "REL/m605DLL/stage.h"
#include "REL/m605DLL/state.h"
#include "REL/m605DLL/util.h"
#include <functional>
#include <vector>

float SubAngleMax(float a, float b, float max); /* misc_diff_deg.cpp */

#define RAD_TO_DEG(rad) (180.0 * ((rad) / M_PI))

namespace m605 {

typedef std::vector<CGameObj *> ObjList;

float GetLineupX(int no, int num, float width);

/* calls func with every pair of the elements */
template <class Container, class Func>
void ForEachPair(Container &container, Func func)
{
    typename Container::iterator first = container.begin();
    typename Container::iterator end = container.end();
    typename Container::iterator last = end - 1;
    while (first != last) {
        typename Container::iterator a = first;
        ++first;
        for (typename Container::iterator b = first; b != end; ) {
            func(*a, *b++);
        }
    }
}

/* the ends of a list, for the algorithms */
template <class Container>
inline typename Container::iterator Begin(Container &container)
{
    return container.begin();
}

template <class Container>
inline typename Container::iterator End(Container &container)
{
    return container.end();
}

inline Vec &ScaleTo(const Vec &src, Vec &dst, float s)
{
    PSVECScale(&src, &dst, s);
    return dst;
}

inline void SetY(Vec &v, float y)
{
    v.y = y;
}

inline float PlaneDistance(const CPlane &plane, const Vec &v)
{
    return plane.m_d + Dot(plane.m_normal, v);
}

/* moves a point to the plane */
inline void MoveToPlane(const CPlane &plane, Vec &v)
{
    float dist = PlaneDistance(plane, v);
    Vec ofs;
    PSVECScale(&plane.m_normal, &ofs, -dist);
    PSVECAdd(&v, &ofs, &v);
}

inline Vec &ScaleBack(const Vec &src, Vec &dst, const float &s)
{
    PSVECScale(&src, &dst, -s);
    return dst;
}

inline Vec &ScaleForth(const Vec &src, Vec &dst, const float &s)
{
    PSVECScale(&src, &dst, s);
    return dst;
}

void SetStartPos(Vec &pos, int no)
{
    pos.x = GetLineupX(no, 4, 120.00001f);
    pos.y = 0.0f;
    pos.z = 0.0f;
}

static void PostUpdate();

static const unsigned int s_motion[] = { 0x930000, 0x930001, 0x930002, 0x930003, 0x930004, 0x930006, 0x930011, 0x930012, 0x930013,
    0x930017, 0x930018 };

CPlayer::CPlayer(CPlayerChara *chara, CTriColli *colli, int playerNo)
    : CGameObj(0), m_playerNo(playerNo), m_point(0), m_event1(1), m_event0(0), m_chara(chara), m_colli(colli)
{
    CGameObjMan::SetPostFunc(getId(), PostUpdate);
    m_pos.setRadius(MeterToCm(0.6f));
    m_point.setW(0.5f * m_chara->getHeight());
    m_motion = -1;
    m_chara->add(s_motion, 11);
    SetStartPos(m_pos.m_pos, m_chara->getNo());
    CopyVec(m_prevPos, m_pos.m_pos);
    setModel();
    m_groundF = true;
    m_slopeF = true;
    m_jumpF = false;
    m_deadF = false;
    m_goalF = false;
    m_rot = m_rotTo = 0.0f;
    m_flag04 = true;
    m_dir.x = 0.0f;
    m_dir.y = 0.0f;
    m_dir.z = 0.0f;
    m_push.x = 0.0f;
    m_push.y = 0.0f;
    m_push.z = 0.0f;
    m_vel.x = 0.0f;
    m_vel.y = 0.0f;
    m_vel.z = 0.0f;
    setState(new CStateIdle);
    AddEventFunc(m_event1, std::bind1st(std::mem_fun(&CPlayer::onHurry), this), 0);
    AddEventFunc(m_event1, std::bind1st(std::mem_fun(&CPlayer::onVibrate), this), 0);
    AddEventFunc(m_event1, std::bind1st(std::mem_fun(&CPlayer::onVibrate), this), 3);
    AddEventFunc(m_event0, std::bind1st(std::mem_fun(&CPlayer::onStandby), this), 2);
    AddEventFunc(m_event0, std::bind1st(std::mem_fun(&CPlayer::onStart), this), 3);
    AddEventFunc(m_event0, std::bind1st(std::mem_fun(&CPlayer::onResult), this), 4);
}

void CPlayer::setState(CState *state)
{
    if (m_state.get() != NULL) {
        m_state->finish(this);
    }
    m_state.reset(state);
    m_state->begin(this);
}

void CPlayer::on_update()
{
    if (m_deadF) {
        float time = g_time - m_deadTime;
        if (time > 1.5f) {
            return;
        }
    }
    input();
    m_state->run(this);
    switch (m_state->getNo()) {
    case STATE_RUN:
    case STATE_WALK:
        if (0.0f != m_vel.x || 0.0f != m_vel.z) {
            if (m_vel.z > 0.0f) {
                m_rotTo = RAD_TO_DEG(atan2(m_vel.x, m_vel.z));
            }
        }
        break;
    }
    m_push.y += -AccelToFrame(3.0 * 980.665);
    move();
    hitWall(m_deadF ? false : true);
    bool deadF = m_deadF;
    if (!m_deadF) {
        m_pos.m_pos.y += m_pos.radius();
        if (g_ball) {
            m_deadF |= g_ball->isHit(m_pos);
        }
        m_pos.m_pos.y -= m_pos.radius();
    } else {
        m_pos.m_pos.y += m_pos.radius();
        g_ball->isHit(m_pos);
        m_pos.m_pos.y -= m_pos.radius();
    }
    if (IsUnderGround(m_pos.m_pos.y + MeterToCm(0.2), m_pos.m_pos.z)) {
        m_chara->resetShadow();
    } else {
        m_chara->setShadow();
    }
    if (IsUnderGround(m_pos.m_pos.y + MeterToCm(0.8), m_pos.m_pos.z)) {
        m_point.disable();
        m_deadF = true;
    }
    if (!deadF && m_deadF) {
        m_deadTime = g_time;
        CCameraObj::StartChange();
        setState(new CStateHit);
    }
}

bool Collide(CGameObj *a, CGameObj *b);
void LineUp();

static void PostUpdate()
{
    ObjList list;
    CGameObjMan::GetObjs(0, list);
    ForEachPair(list, std::ptr_fun(Collide));
    int num = list.size();
    for (int i = 0; i < num; i++) {
        CPlayer *player = (CPlayer *)list[i];
        player->hitWall(false);
        player->setModel();
        player->checkGround();
        CopyVec(player->m_prevPos, player->m_pos.m_pos);
    }
    LineUp();
}

void CPlayer::checkGround()
{
    CTriColli *colli = m_colli.get();
    Vec from = m_pos.m_pos;
    Vec to = m_pos.m_pos;
    SetY(from, m_pos.m_pos.y + m_pos.m_radius);
    if (IsSlope(m_pos.m_pos.z)) {
        SetY(to, m_pos.m_pos.y - m_pos.m_radius);
    }
    if (!colli->check(&from, &to) || !(colli->getTime() < 1.05f)) {
        m_groundF = false;
        float y = GetGroundY(m_pos.m_pos.z);
        m_ground.set(&CVec3(0.0f, 1.0f, 0.0f), &CVec3(0.0f, y, 0.0f));
    } else {
        m_groundF = true;
        m_ground = colli->getPlane();
    }
}

void CPlayer::input()
{
    m_dir.x = 0.0f;
    m_dir.y = 0.0f;
    m_dir.z = 0.0f;
    m_jumpF = false;
    if (CGameObject::GetUpdateMode() != 2) {
        return;
    }
    if (m_chara->isCom()) {
        ComUpdate(this);
    } else {
        int btn = m_chara->getBtnDown();
        float stkX = m_chara->getStkX();
        float stkY = m_chara->getStkY();
        SetVec(&m_dir, stkX, 0.0, -stkY);
        m_jumpF = (btn & PAD_BUTTON_A) != 0;
    }
}

void CPlayer::setModel()
{
    const Vec &pos = m_pos.m_pos;
    m_point.setPos(pos);
    if (PlaneDistance(m_ground, pos) < 0.0f) {
        MoveToPlane(m_ground, *(Vec *)&m_point);
    }
    m_point.z += 400.0f;
    m_point.y += m_point.getW();
    m_chara->setPos(&m_pos.m_pos);
    m_chara->setRotY(m_rot += SubAngleMax(m_rotTo, m_rot, 820.0f / 60.0f));
}

void CPlayer::hitWall(bool pushF)
{
    if (!m_deadF && m_pos.m_pos.z < 46000.0f) {
        m_pos.m_pos.z = Max(m_pos.m_pos.z, g_ballZ - 100.0f);
        m_pos.m_pos.z = Min(m_pos.m_pos.z, g_ballZ + MeterToCm(12.0f));
    }
    float t = (m_pos.m_pos.z - 35700.0f) / 1200.0f;
    if (t > 0.8f && t < 1.8f) {
        m_pos.m_pos.y = Max(m_pos.m_pos.y, GetGroundY(m_pos.m_pos.z));
    }
    if (t >= 0.0f) {
        m_pos.m_pos.x = Clamp(m_pos.m_pos.x, -467.0f, 467.0f);
    }
    CTriColli *colli = m_colli.get();
    std::vector<CTriHit> hit;
    float radius = 40.0f;
    m_pos.m_pos.y += radius;
    m_prevPos.y += radius;
    colli->checkSphere(&m_prevPos, &m_pos.m_pos, radius, &hit);
    m_slopeF = false;
    for (int i = 0, num = hit.size(); i < num; i++) {
        CTriHit &tri = hit[i];
        if (tri.m_plane.m_normal.y > 0.2f) {
            m_slopeF = true;
        }
        if (PlaneDistance(tri.m_plane, m_pos.m_pos) >= 0.0f) {
            continue;
        }
        Vec ofs = m_pos.m_pos;
        MoveToPlane(tri.m_plane, m_pos.m_pos);
        if (pushF) {
            PSVECSubtract(&m_pos.m_pos, &ofs, &ofs);
            PSVECAdd(&ofs, &m_vel, &m_vel);
        }
    }
    if (m_slopeF) {
        m_vel.y = 0.0f;
    }
    m_pos.m_pos.y -= radius;
    m_prevPos.y -= radius;
}

void CPlayer::move()
{
    Vec push = m_push;
    m_push.x = 0.0f;
    m_push.y = 0.0f;
    m_push.z = 0.0f;
    Vec vel = m_vel;
    PSVECAdd(&push, &m_vel, &m_vel);
    if (m_vel.y > 26.0f) {
        m_vel.y = 26.0f;
    }
    Vec d;
    PSVECAdd(&vel, &m_vel, &d);
    PSVECScale(&d, &d, 0.5f);
    PSVECAdd(&m_pos.m_pos, &d, &m_pos.m_pos);
}

void CPlayer::setMotion(unsigned int dataNum, bool loopF)
{
    if (m_motion == dataNum && !m_chara->isEnd()) {
        return;
    }
    m_motion = dataNum;
    m_chara->CModel::setAttr(HU3D_MOTATTR_PAUSE);
    m_chara->shift(dataNum, 16.0f, 0.0f, loopF ? HU3D_MOTATTR_LOOP : 0);
}

void CPlayer::onStandby(const CEvent *event)
{
    setState(new CStateKyoro);
}

void CPlayer::onStart(const CEvent *event)
{
    setState(new CStateRun);
    m_rotTo = 0.0f;
}

void CPlayer::onResult(const CEvent *event)
{
    if (!m_deadF) {
        setMotion(0x930006, false);
    }
}

void CPlayer::onVibrate(const CEvent *event)
{
    if (!m_deadF) {
        m_chara->rumble(CPlayerInfo::RUMBLE_HEAVY, 24);
    }
}

void CPlayer::onHurry(const CEvent *event)
{
    setState(new CStateBikkuri);
}

bool IsDeadPlayer(CGameObj *obj);
bool IsGoalPlayer(CGameObj *obj);
bool ComparePlayer(CGameObj *a, CGameObj *b);

bool CPlayer::IsAllDead()
{
    ObjList list;
    CGameObjMan::GetObjs(0, list);
    int num = std::count_if(Begin(list), End(list), std::ptr_fun(IsDeadPlayer));
    return num == list.size();
}

bool CPlayer::IsGoal()
{
    ObjList list;
    CGameObjMan::GetObjs(0, list);
    int goalNum = std::count_if(Begin(list), End(list), std::ptr_fun(IsGoalPlayer));
    int deadNum = std::count_if(Begin(list), End(list), std::ptr_fun(IsDeadPlayer));
    int num = list.size() - deadNum;
    return num != 0 && num == goalNum;
}

void CPlayer::SetWinner()
{
    ObjList list;
    CGameObjMan::GetObjs(0, list);
    for (int i = 0; i < list.size(); i++) {
        CPlayer *player = (CPlayer *)list[i];
        if (IsGoalPlayer(player)) {
            CMinigameCore::AddWinner(player->m_chara->getNo());
        }
    }
}

/* gives the living players their places in the goal, from the left to the right */
void LineUp()
{
    ObjList list;
    ObjList alive;
    CGameObjMan::GetObjs(0, list);
    for (int i = 0; i < list.size(); i++) {
        CPlayer *player = (CPlayer *)list[i];
        if (!player->m_deadF) {
            alive.push_back(list[i]);
        }
    }
    std::sort(alive.begin(), alive.end(), std::ptr_fun(ComparePlayer));
    int num = alive.size();
    for (int i = 0; i < num; i++) {
        CPlayer *player = (CPlayer *)alive[i];
        player->m_goalX = GetLineupX(i, num, 160.0f);
    }
}

bool IsDeadPlayer(CGameObj *obj)
{
    CPlayer *player = (CPlayer *)obj;
    if (!player->m_deadF) {
        return false;
    }
    float time = g_time - player->m_deadTime;
    return time > 0.5f;
}

bool IsGoalPlayer(CGameObj *obj)
{
    CPlayer *player = (CPlayer *)obj;
    return player->isGoal();
}

bool ComparePlayer(CGameObj *a, CGameObj *b)
{
    CPlayer *p = (CPlayer *)a;
    CPlayer *q = (CPlayer *)b;
    return p->m_pos.m_pos.x < q->m_pos.m_pos.x;
}

/* pushes two overlapping spheres apart on the level, by k of the overlap: ratio of it moves a, the rest b. normal is the
 * direction from a to b */
bool PushSphere(CSphere *a, CSphere *b, float ratio, float k, Vec *normal)
{
    float sum = a->radius() + b->radius();
    Vec d;
    PSVECSubtract(&b->m_pos, &a->m_pos, &d);
    float dist = Length(d);
    if (dist > 0.00001f) {
        ScaleTo(d, *normal, 1.0f / dist);
    }
    d.y = 0.0f;
    dist = Length(d);
    if (dist >= sum) {
        return false;
    }
    float ratioA = ratio;
    float ratioB = 1.0f - ratio;
    ScaleTo(d, d, k * (sum - dist) / dist);
    Vec ofs;
    Add(a->m_pos, ScaleBack(d, ofs, ratioA));
    Add(b->m_pos, ScaleForth(d, ofs, ratioB));
    return true;
}

/* the direction from a to b (unused) */
void GetDirection(const Vec *a, const Vec *b, Vec *out)
{
    PSVECSubtract(b, a, out);
    float dist = Length(*out);
    if (dist <= 0.000001f) {
        return;
    }
    PSVECScale(out, out, 1.0f / dist);
}

/* takes the part of a speed that goes against normal out of it, on the level (unused) */
void Slide(const Vec *normal, Vec *vel)
{
    float dot = Dot(*normal, *vel);
    if (dot < 0.0f) {
        return;
    }
    Vec ofs;
    PSVECScale(normal, &ofs, -dot);
    ofs.y = 0.0f;
    PSVECAdd(&ofs, vel, vel);
}

bool Collide(CGameObj *a, CGameObj *b)
{
    CPlayer *p = (CPlayer *)a;
    CPlayer *q = (CPlayer *)b;
    for (int i = 10; --i != 0;) {
        Vec normal;
        if (!PushSphere(&p->m_pos, &q->m_pos, 0.5f, 1.0f, &normal)) {
            break;
        }
    }
    return false;
}

CPlayer::~CPlayer() {}

/* the place of one of num things in a row that is centred on 0 */
float GetLineupX(int no, int num, float width)
{
    num--;
    return width * no - width * num / 2.0f;
}

} // namespace m605
