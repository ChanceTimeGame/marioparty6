/* boss.cpp -- the enemy. The file name is ours: retail has no Id string here. */
#include "REL/m673DLL/boss.h"
#include "REL/m673DLL/event_func.h"
#include "REL/m673DLL/random.h"
#include "REL/m673DLL/sound3d.h"
#include "REL/m673DLL/util.h"
#include "REL/m673DLL/world.h"

namespace m673 {

enum {
    MOT_IDLE = 0x84000E,
    MOT_WALK = 0x84000F,
    MOT_DASH = 0x840010,
    MOT_FLAME = 0x840011,
    MOT_START = 0x840012,
    MOT_WIN = 0x840013,
    MOT_LOSE = 0x840014
};

enum { SE_WALK = 969, SE_DASH = 970, SE_START = 974, SE_LAND = 2218, SE_FLAME = 2219 };

/* half the size of the field that it stays in */
#define FIELD_X (100.0f * 4.8f)
#define FIELD_Z (100.0f * 4.2f)

#define WALK_SPEED (400.0f / 60.0f)
#define DASH_SPEED (800.0f / 60.0f)
#define FALL_SPEED (1600.0f / 60.0f)
#define FALL_ACCEL (8.0 * (100.0 * 9.80665 / 60.0 / 60.0))

/* the places that it walks to */
static const Vec s_point[CBoss::POINT_NUM] = {
    { -400.0f, 0.0f, -300.0f },
    { -200.0f, 0.0f, -300.0f },
    { 200.0f, 0.0f, -300.0f },
    { 400.0f, 0.0f, -300.0f },
    { -400.0f, 0.0f, 0.0f },
    { -200.0f, 0.0f, 0.0f },
    { 200.0f, 0.0f, 0.0f },
    { 400.0f, 0.0f, 0.0f },
    { -400.0f, 0.0f, 300.0f },
    { -200.0f, 0.0f, 300.0f },
    { 200.0f, 0.0f, 300.0f },
    { 400.0f, 0.0f, 300.0f },
    { -300.0f, 0.0f, 400.0f },
    { 300.0f, 0.0f, 400.0f },
    { -300.0f, 0.0f, -400.0f },
    { 300.0f, 0.0f, -400.0f },
};
static const int s_motion[] = { MOT_IDLE, MOT_START, MOT_WALK, MOT_DASH, MOT_FLAME, MOT_WIN, MOT_LOSE };
static const GXColor s_lightColor = { 255, 160, 160, 127 };
static const Vec s_center = { 0.0f, 0.0f, 0.0f };

float GetAngle(const Vec *from, const Vec *to);

static inline s16 GetModelId(const CModelHandle *model)
{
    return model->id();
}

/* removes item no */
static inline void Erase(std::vector<Vec> &list, int no)
{
    std::vector<Vec>::iterator it = &list.at(no);
    list.erase(it);
}

CBoss::CBoss(unsigned int dataNum, const Vec &pos, float rotY)
    : CGameObj(2), CModelMotion(dataNum), m_hit(100.0f), m_rotY(rotY), m_goal(pos), m_goalRotY(0.0f),
      m_state(STATE_NONE), m_lightOfs(50.0f), m_lightLevel(0.0f), m_endF(false), m_fallSpeed(FALL_SPEED),
      m_introCount(0), m_riseCount(0), m_finishTime(0.0f), m_time(30.0f), m_walkCount(0), m_dashCount(0),
      m_flameSe(0), m_carrier(new CModel(0x84000A)), m_goalNo(0), m_motNo(-1), m_flame(NULL), m_light(NULL),
      m_event(0), m_sceneEvent(1), m_nextMotNo(MOT_IDLE)
{
    setLayer(3);
    CModel::setPos(&pos);
    setRotY(rotY);
    setScale(1.0f);
    SetVec(&m_lightPos, pos);
    m_hit.setPos(pos);
    m_hit.m_activeF = true;
    m_hit.m_type = HIT_BOSS;
    SetVec(&m_dir, 0.0f, 0.0f, 0.0f);
    SetVec(&m_vel, 0.0f, 0.0f, 0.0f);
    m_rotY = rotY;

    std::vector<Vec> list;
    for (int i = 0; i < POINT_NUM; i++) {
        list.push_back(s_point[i]);
    }
    int num = POINT_NUM;
    for (int i = 0; i < POINT_NUM; i++) {
        int no = CRandom::irandom() % num;
        Vec point = list.at(no);
        m_goalList.push_back(point);
        Erase(list, no);
        num--;
    }

    m_act = NULL;
    m_nextAct = NULL;
    m_flameCount = 0;
    m_flameRate = 30;
    m_dashRate = 0;
    AddEventFunc(m_event, std::bind1st(std::mem_fun(&CBoss::onStart), this), 0);
    AddEventFunc(m_event, std::bind1st(std::mem_fun(&CBoss::onReady), this), 1);
    AddEventFunc(m_event, std::bind1st(std::mem_fun(&CBoss::onPlay), this), 2);
    AddEventFunc(m_event, std::bind1st(std::mem_fun(&CBoss::onFinish), this), 4);
    AddEventFunc(m_event, std::bind1st(std::mem_fun(&CBoss::onResult), this), 5);
    addMotion(s_motion, 7);
    changeMotion(MOT_IDLE, true);
    SetVec(&m_carrierPos, pos);
    m_carrier->setPos(&pos);
    m_carrier->setLayer(3);
    setShadow();
    CWorld *world = CWorld::getInstance();
    m_flame.reset(new CFlame(world->getAnim(CWorld::ANIM_FLAME), 30, 2, pos));
    m_light.reset(new CLight(&m_lightPos, 300.0f, world->getAnim(CWorld::ANIM_BOSS_LIGHT)));
    m_light->setLevel(m_lightLevel);
    GXColor color = s_lightColor;
    m_light->setColor(color);
    setProc(NULL);

    /* it falls to the middle of the stage: how fast it has to go sideways */
    Vec way = m_hit.m_pos;
    float speed = m_fallSpeed;
    float frame = 0.0f;
    while (way.y > 0.0f) {
        float oldSpeed = speed;
        speed -= FALL_ACCEL;
        float fall = 0.5f * (speed + oldSpeed);
        way.y += fall;
        frame += 1.0f;
    }
    PSVECSubtract(&s_center, &way, &way);
    Scale(way, 1.0f / frame);
    m_vel.x = way.x;
    m_vel.z = way.z;
}

CBoss::~CBoss()
{
}

void CBoss::on_update()
{
    if (m_proc) {
        (this->*m_proc)();
    }
    m_carrier->setPos(&m_carrierPos);
    m_flame->setPos(m_hit.m_pos);
    setRotY(m_rotY);
    CModel::setPos(&m_hit.m_pos);
}

void CBoss::changeMotion(unsigned int dataNum, bool loopF)
{
    if (m_motNo == dataNum) {
        return;
    }
    setAttr(HU3D_MOTATTR_SHAPE_PAUSE | HU3D_ATTR_DISPOFF);
    shiftMotion(dataNum, 16.0f, 0.0f, !loopF ? 0 : HU3D_MOTATTR_LOOP | HU3D_MOTATTR_SHAPE_LOOP);
    m_motNo = dataNum;
}

void CBoss::procEnd()
{
    m_endF = true;
}

/* its carrier leaves and it falls */
void CBoss::procIntro()
{
    static int s_fallWait = SecToFrame(0.5);
    static int s_riseWait = SecToFrame(0.5);
    if (m_introCount++ < s_fallWait) {
        return;
    }
    if (m_riseCount < s_riseWait) {
        m_riseCount++;
    } else {
        m_carrierPos.y += 800.0f / 60.0f;
        if (m_carrierPos.y > 450.0f) {
            m_carrier->setLayer(7);
        }
    }
    float speed = m_fallSpeed;
    if (m_hit.m_pos.y > 0.0f) {
        m_hit.m_pos.x += m_vel.x;
        m_hit.m_pos.z += m_vel.z;
        m_fallSpeed -= FALL_ACCEL;
        float fall = 0.5f * (m_fallSpeed + speed);
        m_hit.m_pos.y += fall;
        if (m_hit.m_pos.y < 0.0f) {
            m_hit.m_pos.y = 0.0f;
            PlaySound3D(1, SE_LAND, &m_hit.m_pos);
            SendEvent(1, 0, 0.0f);
            SendEvent(2, 0, &m_hit.m_pos, 0.0f);
            changeMotion(MOT_IDLE, true);
        }
    }
}

void CBoss::procPlay()
{
    m_time -= 1.0 / 60.0;
    if (m_act) {
        (this->*m_act)();
    }
    Vec ofs;
    float lightOfs = m_lightOfs;
    PSVECScale(&m_dir, &ofs, lightOfs);
    PSVECAdd(&m_hit.m_pos, &ofs, &m_lightPos);
    m_lightPos.y += 100.0f;
    m_light->setLevel(m_lightLevel);
}

void CBoss::actTurnWalk()
{
    m_state = STATE_TURN;
    setAct(&CBoss::actTurn);
    setNextGoal();
}

void CBoss::actWalk()
{
    Vec way;
    PSVECSubtract(&m_hit.m_pos, &m_goal, &way);
    m_state = STATE_WALK;
    if (Length(way) < WALK_SPEED) {
        m_hit.setPos(m_goal);
        setAct(&CBoss::actSelect);
    } else {
        Vec vel;
        PSVECScale(&m_dir, &vel, WALK_SPEED);
        PSVECAdd(&m_hit.m_pos, &vel, &m_hit.m_pos);
    }
    if (m_walkCount % 30 == 0) {
        PlaySound3D(1, SE_WALK, &m_hit.m_pos);
    }
    m_walkCount++;
}

void CBoss::actTurnDash()
{
    m_state = STATE_TURN;
    setAct(&CBoss::actTurn);
    setNextGoal();
}

/* it does not stop at its goal but at the edge */
void CBoss::actDash()
{
    m_state = STATE_DASH;
    if (m_hit.m_pos.x > FIELD_X || m_hit.m_pos.x < -FIELD_X || m_hit.m_pos.z > FIELD_Z || m_hit.m_pos.z < -FIELD_Z) {
        setAct(&CBoss::actSelect);
    } else {
        Vec vel;
        PSVECScale(&m_dir, &vel, DASH_SPEED);
        PSVECAdd(&m_hit.m_pos, &vel, &m_hit.m_pos);
    }
    if (m_dashCount % 16 == 0) {
        PlaySound3D(1, SE_DASH, &m_hit.m_pos);
    }
    m_dashCount++;
}

void CBoss::actTurnFlame()
{
    m_state = STATE_TURN;
    m_flameCount = 0;
    setAct(&CBoss::actTurn);
    setNextGoal();
}

void CBoss::actFlame()
{
    static int s_start = SecToFrame(0.9f);
    static int s_lightStart = SecToFrame(1.0f);
    static int s_lightEnd = SecToFrame(2.0f);
    static int s_end = SecToFrame(4.5f);
    m_state = STATE_FLAME;
    m_flameCount++;
    if (m_flameCount == s_start) {
        m_flame->start(m_rotY);
        m_flameSe = PlaySound3D(1, SE_FLAME, &m_hit.m_pos);
    }
    if (m_lightLevel < 1.0f && m_flameCount < s_lightEnd && m_flameCount >= s_lightStart) {
        m_lightLevel += 1.0 / 12.0;
        if (m_lightLevel > 1.0f) {
            m_lightLevel = 1.0f;
        }
    }
    if (m_lightLevel > 0.0f && m_flameCount >= s_lightEnd) {
        m_lightLevel -= 1.0 / 12.0;
        if (m_lightLevel < 0.0f) {
            m_lightLevel = 0.0f;
        }
        return;
    }
    if (m_motNo == MOT_FLAME && Hu3DMotionEndCheck(GetModelId(this))) {
        changeMotion(MOT_IDLE, true);
    }
    if (m_flameCount >= s_end) {
        m_flameCount = 0;
        m_flame->stop();
        HuAudFXStop(m_flameSe);
        setAct(&CBoss::actSelect);
    }
}

/* chooses what to do next */
void CBoss::actSelect()
{
    s16 modelId = GetModelId(this); /* not used */
    if (CRandom::irandom() % 100 < m_flameRate && m_time > 5.0f) {
        m_nextMotNo = MOT_FLAME;
        m_nextAct = &CBoss::actFlame;
        setAct(&CBoss::actTurnFlame);
        m_flameRate = 0;
    } else if (CRandom::irandom() % 100 < m_dashRate && m_time > 3.0f) {
        m_nextMotNo = MOT_DASH;
        m_nextAct = &CBoss::actDash;
        m_dashCount = 0;
        setAct(&CBoss::actTurnDash);
        m_flameRate += 33;
        m_dashRate = 0;
    } else {
        m_nextMotNo = MOT_WALK;
        m_nextAct = &CBoss::actWalk;
        m_walkCount = 0;
        setAct(&CBoss::actTurnWalk);
        m_flameRate += 20;
        m_dashRate += 20;
    }
    m_walkCount = 0;
    changeMotion(MOT_WALK, true);
}

/* turns to its goal, then does m_nextAct */
void CBoss::actTurn()
{
    if (turn(m_rotY, m_goalRotY)) {
        setAct(m_nextAct);
        if (m_nextAct != &CBoss::actFlame) {
            changeMotion(m_nextMotNo, true);
        } else {
            changeMotion(m_nextMotNo, false);
        }
        m_walkCount = 0;
    }
    if (m_walkCount % 30 == 0) {
        PlaySound3D(1, SE_WALK, &m_hit.m_pos);
    }
    m_walkCount++;
}

void CBoss::setNextGoal()
{
    SetVec(&m_goal, m_goalList.at(m_goalNo));
    m_goalNo++;
    m_goalNo %= POINT_NUM;
    Vec dir;
    PSVECSubtract(&m_goal, &m_hit.m_pos, &dir);
    SetVec(&m_dir, Normalize(dir));
    m_goalRotY = GetAngle(&m_hit.m_pos, &m_goal);
}

/* ends its attack, turns to the front and stands for a second */
void CBoss::procFinish()
{
    if (m_act == &CBoss::actFlame || m_act == &CBoss::actDash) {
        (this->*m_act)();
        if (m_act == &CBoss::actSelect) {
            if (fabs(m_rotY) > 10.0) {
                changeMotion(MOT_WALK, true);
            }
        }
        return;
    }
    if (turn(m_rotY, 0.0f)) {
        changeMotion(MOT_IDLE, true);
        m_finishTime += 1.0 / 60.0;
        if (m_finishTime < 1.0f) {
            return;
        }
        setProc(&CBoss::procEnd);
    }
}

void CBoss::procIdle()
{
}

void CBoss::onStart(const CEvent *event)
{
    setProc(&CBoss::procIntro);
    PlaySound3D(1, SE_START, &m_hit.m_pos);
    changeMotion(MOT_START, false);
}

void CBoss::onReady(const CEvent *event)
{
    m_carrier->setAttr(HU3D_ATTR_DISPOFF);
}

void CBoss::onPlay(const CEvent *event)
{
    setProc(&CBoss::procPlay);
    setAct(&CBoss::actSelect);
}

void CBoss::onFinish(const CEvent *event)
{
    m_lightLevel = 0.0f;
    m_light->setLevel(m_lightLevel);
    setProc(&CBoss::procFinish);
}

/* the event's data is the number of players that it caught */
void CBoss::onResult(const CEvent *event)
{
    setProc(&CBoss::procIdle);
    int *deadNum = (int *)event->data;
    if (*deadNum == 4) {
        changeMotion(MOT_WIN, false);
        PlaySeDelayPan(1, 971, &m_hit.m_pos, 30);
        PlaySeDelayPan(1, 973, &m_hit.m_pos, 110);
    } else {
        changeMotion(MOT_LOSE, false);
        PlaySound3D(1, 975, &m_hit.m_pos);
        PlaySeDelayPan(1, SE_WALK, &m_hit.m_pos, 65);
        PlaySeDelayPan(1, SE_WALK, &m_hit.m_pos, 90);
        PlaySeDelayPan(1, 972, &m_hit.m_pos, 120);
    }
}

/* turns angle toward goal, the short way round, more slowly as it gets near; returns true when it is there */
bool CBoss::turn(float &angle, float goal)
{
    int sign = 1;
    if (angle < 0.0f) {
        sign *= -1;
    }
    while (fabs(angle) > 180.0) {
        angle -= 360.0f * sign;
    }
    float diff = fabs(angle - goal);
    int dir = 1;
    if (angle < goal) {
        dir *= -1;
    }
    if (diff > 180.0f) {
        dir *= -1;
    }
    float rate = 0.0f;
    if (diff > 180.0f) {
        rate = (360.0 - fabs(angle - goal)) / 180.0;
    } else {
        rate = fabs(angle - goal) / 180.0;
    }
    if (rate < 0.2f) {
        rate = 0.2f;
    }
    float speed = 12.0f * rate;
    float speedMin = 2.0f * rate; /* not used */
    if (speedMin < 1.0f) {
        speedMin = 1.0f;
    }
    if (diff > speed) {
        angle -= speed * dir;
    } else {
        angle = goal;
        return true;
    }
    return false;
}

float GetAngle(const Vec *from, const Vec *to)
{
    Vec way;
    PSVECSubtract(to, from, &way);
    return 180.0 * (atan2(way.x, way.z) / M_PI);
}

} // namespace m673
