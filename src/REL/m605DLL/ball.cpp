/* ball.cpp -- the rock. The file name is ours: retail has no Id string here. */
#include "REL/m605DLL/ball.h"
#include "REL/m605DLL/m605.h"
#include "REL/m605DLL/rotarc.h"
#include "REL/m605DLL/sound3d.h"
#include "REL/m605DLL/stage.h"
#include "REL/m605DLL/util.h"
#include "REL/m605DLL/world.h"

namespace m605 {

#define BALL_SPEED (1000.0f / 60.0f) /* cm per frame */
#define COURSE_WIDTH 550.0f          /* half of it */
#define COURSE_END 47500.0f          /* the ball falls */
#define COURSE_WALL 48500.0f         /* the ball stops */

static int s_dropSe;
static int s_playerNum; /* players hit so far */
static int s_rollSe;

CBall::CBall() : CGameObj(1), m_model(0x400001U), m_point(0), m_front(0), m_view(0)
{
    g_ball = this;
    m_model.setShadow();
    float radius = 450.0f;
    m_point.w = radius;
    SetVec((Vec *)&m_point, 0.0f, 2400.0f + radius, -2400.0f);
    m_prevPos.x = m_point.x;
    m_prevPos.y = m_point.y;
    m_prevPos.z = m_point.z;
    updateSphere();
    m_view = m_point;
    m_view.y = radius;
    m_view.enable();
    m_rot.x = 0.0f;
    m_rot.y = 0.0f;
    m_rot.z = 0.0f;
    m_rot.w = 1.0f;
    m_vel.x = 0.0f;
    m_vel.y = 0.0f;
    m_vel.z = 0.0f;
    m_proc = &CBall::procDrop;
    m_groundF = false;
    m_endF = false;
    m_gravity = 0.0f;
    m_swing = 0.0f;
    m_point.disable();
    m_front.disable();
    listen(0);
    s_dropSe = PlaySe(0x644);
    s_playerNum = 0;
}

void CBall::on_event(const CEvent *event)
{
    switch (event->type) {
        case 0:
            m_gravity = -100.0f / 60.0f;
            break;
        case 1:
            m_vel.y += 1000.0 / 60.0;
            s_playerNum++;
            if (s_playerNum == 10 || s_playerNum == 9) {
                m_vel.z *= 0.8f;
            }
            break;
    }
}

void CBall::procDrop()
{
    if (m_groundF) {
        Vec pos = *(Vec *)&m_point;
        pos.y = getBottom();
        m_dust.reset(CWorld::CreateBallDust());
        m_dust->setPos(&pos);
        m_proc = &CBall::procStart;
        m_view.disable();
        m_point.enable();
        m_front.enable();
        SendEvent(1, 0, 0.0f);
        s_rollSe = PlaySe(0x63F);
        HuAudFXFadeOut(s_dropSe, 100);
    }
}

static float GetY(float z)
{
    if (z > COURSE_END) {
        return -5000.0f;
    }
    return GetGroundY(z);
}

void CBall::procStart()
{
    m_vel.z += 10.0 / 60.0;
    if (m_vel.z > BALL_SPEED) {
        m_vel.z = BALL_SPEED;
        m_proc = &CBall::procRoll;
        SendEvent(1, 2, 0.0f);
    }
}

void CBall::procRoll()
{
    if (m_point.z > COURSE_END) {
        m_point.disable();
        m_front.disable();
        m_proc = &CBall::procFall;
        m_model.resetShadow();
        m_view = m_front;
        m_view.enable();
        HuAudFXFadeOut(s_rollSe, 100);
    }
}

void CBall::procFall()
{
    if (m_groundF) {
        SendEvent(1, 3, 0.0f);
        m_proc = NULL;
        m_endF = true;
    }
}

void CBall::on_update()
{
    if (m_proc) {
        (this->*m_proc)();
    }
    m_prevPos.x = m_point.x;
    m_prevPos.y = m_point.y;
    m_prevPos.z = m_point.z;
    m_vel.y += m_gravity;
    PSVECAdd(&m_vel, (Vec *)&m_point, (Vec *)&m_point);
    float y = GetY(m_point.z) + getRadius();
    if (m_point.y < y) {
        m_point.y = y;
        m_vel.y = 0.0f;
        m_groundF = true;
    } else {
        m_groundF = false;
    }
    m_point.z = Min(m_point.z, COURSE_WALL - getRadius());
    updateRot();
    updateMatrix();
    updateSphere();
    if (m_dust.get() != NULL) {
        Vec pos = *(Vec *)&m_point;
        pos.y = getBottom();
        m_dust->setPos(&pos);
    }
    if (m_endF) {
        return;
    }
}

/* turns the way it has rolled */
void CBall::updateRot()
{
    float radius = getRadius();
    Vec &prev = m_prevPos;
    Vec &pos = *(Vec *)&m_point;
    Vec to;
    SetVec(&to, prev.x - pos.x, -radius, prev.z - pos.z);
    Vec from;
    SetVec(&from, 0.0f, -radius, 0.0f);
    Quaternion q;
    QuatRotArc(&q, &from, &to);
    PSQUATMultiply(&q, &m_rot, &m_rot);
    PSQUATNormalize(&m_rot, &m_rot);
}

static inline void Translate(Mtx m, float x, float y, float z)
{
    PSMTXTransApply(m, m, x, y, z);
}

void CBall::updateMatrix()
{
    Mtx m;
    PSMTXQuat(m, &m_rot);
    float speed = m_vel.z / BALL_SPEED;
    float rot = 6.0f * Sin(m_swing += 1.0 / 60.0 * (float)M_PI * speed);
    Mtx rotM;
    PSMTXRotRad(rotM, 'Z', MTXDegToRad(rot));
    PSMTXConcat(rotM, m, m);
    Translate(m, m_point.x, m_point.y, m_point.z);
    Mtx *model = m_model.getMatrix();
    PSMTXCopy(m, *model);
}

void CBall::updateSphere()
{
    float radius = getRadius();
    float width = COURSE_WIDTH - radius;
    m_left.m_pos.x = m_point.x;
    m_left.m_pos.y = m_point.y;
    m_left.m_pos.z = m_point.z;
    m_left.m_radius = m_point.w;
    m_right.m_pos.x = m_point.x;
    m_right.m_pos.y = m_point.y;
    m_right.m_pos.z = m_point.z;
    m_right.m_radius = m_point.w;
    m_left.m_pos.x -= width;
    m_right.m_pos.x += width;
    m_front.x = 0.0f;
    m_front.z = 1200.0f + m_point.z;
    m_front.y = Max(GetY(m_front.z), -700.0f);
    g_ballZ = m_point.z;
}

bool CBall::isHit(const CSphere &sphere)
{
    CSphere s = sphere;
    float radius = 50.0f;
    s.m_radius = radius;
    if (HitCheckSphere((CSphere *)&m_point, &s)) {
        return true;
    }
    if (HitCheckSphere(&m_left, &s)) {
        return true;
    }
    if (HitCheckSphere(&m_right, &s)) {
        return true;
    }
    return false;
}

bool CBall::push(CSphere *sphere)
{
    bool left = HitPushSphere(&m_left, sphere, 0.5f, 1.0f);
    bool right = HitPushSphere(&m_right, sphere, 0.5f, 1.0f);
    bool centre = HitPushSphere((CSphere *)&m_point, sphere, 0.5f, 1.0f);
    return right | (centre | left);
}

} // namespace m605
