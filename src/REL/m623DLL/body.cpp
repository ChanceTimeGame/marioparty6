/* body.cpp -- how a player moves. The file name is ours: retail has no Id string here. */
#include "REL/m623DLL/body.h"
#include "REL/m623DLL/gameobject.h"
#include "REL/m623DLL/m623.h"
#include "REL/m623DLL/util.h"

namespace m623 {

#define RADIUS 80.0f
#define FRAME_TIME (1.0 / 60.0)

/* seconds */

CBody::CBody(bool soloF) : CGameObj(0), m_colli(CreateTriColli()), m_soloF(soloF)
{
    m_vel.x = 0.0f;
    m_vel.y = 0.0f;
    m_vel.z = 0.0f;
    m_move.x = 0.0f;
    m_move.y = 0.0f;
    m_move.z = 0.0f;
    m_sphere.m_pos.x = 0.0f;
    m_sphere.m_pos.y = 0.0f;
    m_sphere.m_pos.z = 0.0f;
    m_prevPos.x = 0.0f;
    m_prevPos.y = 0.0f;
    m_prevPos.z = 0.0f;
    float radius = RADIUS;
    m_sphere.setRadius(radius);
    m_jumpF = false;
    m_proc = soloF ? &CBody::moveSolo : &CBody::moveTeam;
    m_stick = 0.0f;
}

CBody::~CBody() {}

void CBody::setPos(const Vec *pos)
{
    SetCenter(&m_sphere, *pos);
    m_sphere.m_pos.y += 100.0f;
    m_prevPos.x = m_sphere.m_pos.x;
    m_prevPos.y = m_sphere.m_pos.y;
    m_prevPos.z = m_sphere.m_pos.z;
}

void CBody::on_update()
{
    double frameSq = FRAME_TIME;
    frameSq *= FRAME_TIME;
    m_vel.y -= 2940.0 * frameSq;
    if (m_jumpF && m_vel.y < 0.0f) {
        return;
    }
    PSVECAdd(&m_vel, &m_sphere.m_pos, &m_sphere.m_pos);
    if (!m_jumpF) {
        collide();
        float speed = 40.0f;
        if (CGameObject::GetUpdateMode() >= 2) {
            m_vel.x = speed;
        }
        m_vel.z *= 0.95f;
    }
    PSVECSubtract(&m_sphere.m_pos, &m_prevPos, &m_move);
    m_prevPos.x = m_sphere.m_pos.x;
    m_prevPos.y = m_sphere.m_pos.y;
    m_prevPos.z = m_sphere.m_pos.z;
    m_stick = 0.0f;
}

void CBody::move(float x, float y)
{
    m_stick = x;
    (this->*m_proc)(x, y);
    collide();
}

/* slides on the board */
void CBody::moveSolo(float x, float y)
{
    x = FRAME_TIME * (x * MeterToCm(5.0f));
    m_vel.z += 0.1f * x;
    m_sphere.m_pos.x += FRAME_TIME * (y * MeterToCm(16.0f));
}

void CBody::moveTeam(float x, float y)
{
    m_sphere.m_pos.z += FRAME_TIME * (x * MeterToCm(5.0f));
    m_sphere.m_pos.x += FRAME_TIME * (y * MeterToCm(16.0f));
}

static inline float Distance(const CPlane &plane, const Vec &pos)
{
    return plane.m_d + Dot(plane.m_normal, pos);
}

/* out of the course's walls and its ground */
void CBody::collide()
{
    std::vector<CTriHit> hit;
    Vec from = m_prevPos;
    Vec to = m_sphere.m_pos;
    m_colli->checkSphere(&from, &to, m_sphere.radius(), &hit);
    for (int i = 0, num = hit.size(); i < num; i++) {
        const CPlane &plane = hit[i].m_plane;
        float dist = Distance(plane, m_sphere.m_pos);
        if (dist >= 0.0f) {
            continue;
        }
        Vec push;
        PSVECScale(&plane.m_normal, &push, -dist);
        PSVECAdd(&push, &m_sphere.m_pos, &m_sphere.m_pos);
        PSVECAdd(&push, &m_vel, &m_vel);
    }
    if (m_sphere.m_pos.y < 0.0f) {
        m_vel.y += -m_sphere.m_pos.y;
        m_sphere.m_pos.y = 0.0f;
    }
    m_sphere.m_pos.x = Clamp(m_sphere.m_pos.x, GetMinX(), GetMaxX());
}

void CBody::Push(CBody *a, CBody *b)
{
    float aY = a->m_sphere.m_pos.y;
    float bY = b->m_sphere.m_pos.y;
    if (HitPushSphere(&a->m_sphere, &b->m_sphere, 0.5f, 1.001f)) {
        a->m_sphere.m_pos.y = aY;
        b->m_sphere.m_pos.y = bY;
    }
    a->m_sphere.m_pos.x = Clamp(a->m_sphere.m_pos.x, GetMinX(), GetMaxX());
    b->m_sphere.m_pos.x = Clamp(b->m_sphere.m_pos.x, GetMinX(), GetMaxX());
}

void CBody::jump()
{
    m_vel.x = 0.0f;
    m_vel.y += 4000.0 / 60.0;
    m_jumpF = true;
}

} // namespace m623
