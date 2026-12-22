/* ball.cpp */
#include "REL/m671DLL/ball.h"
#include "REL/m671DLL/boss.h"
#include "REL/m671DLL/sound3d.h"
#include "REL/m671DLL/world.h"
#include "REL/m671DLL/util.h"
#include <functional>

/* a handler that calls F with the event */
template <class F>
class CEventFunc : public CEventHandler {
public:
    CEventFunc(const F &func) : m_func(func) {}
    virtual ~CEventFunc() {}
    virtual void exec(const CEvent *event) { m_func(event); }

private:
    F m_func; /* 0x4 */
};

template <class F>
void AddEventFunc(CEventHM &hm, const F &func, int type)
{
    hm.add(new CEventFunc<F>(func), type);
}

namespace m671 {

#define FRAME_TIME (1.0 / 60.0)

/* cm per second squared, and per frame squared */
static float s_gravity = 980.665f;
static float s_gravityFrame = FRAME_TIME * (FRAME_TIME * s_gravity);

static float s_speed = FRAME_TIME * 400.0f;
static float s_radius = 100.0f;
static float s_dropY = 1500.0f; /* where a ball comes from */
/* the height of the thrower and of the ball over it */
static float s_bossY = 400.0f;
static float s_ballOfsY = 310.0f;
static float s_ballY = s_bossY + s_ballOfsY;

static Vec s_lightPos = { 0.0f, 600.0f, 0.1f };

/* the turn from one direction to the other */
static void QuatRotArc(Quaternion *q, const Vec *from, const Vec *to)
{
    Vec a, b, c;
    PSVECNormalize(from, &a);
    PSVECNormalize(to, &b);
    float d = PSVECDotProduct(&a, &b);
    double t = d;
    double s = sqrt(2.0 + 2.0 * t);
    q->w = s / 2.0;
    s = 1.0 / s;
    PSVECCrossProduct(&a, &b, &c);
    q->x = c.x * s;
    q->y = c.y * s;
    q->z = c.z * s;
}

/* mirrors v at a wall with the normal n */
static void Reflect(const Vec *n, Vec *v)
{
    Vec t;
    float s = -2.0f * Dot(*n, *v);

    PSVECScale(n, &t, s);
    PSVECAdd(v, &t, &t);
    v->x = t.x;
    v->y = t.y;
    v->z = t.z;
}

inline Vec &ReflectVec(Vec &v, const Vec &n)
{
    Reflect(&n, &v);
    return v;
}

void CBall::MatHook(HU3D_DRAW_OBJ *drawObj, HSF_MATERIAL *material)
{
    ((CBall *)drawObj->model->hookData)->matHook(drawObj, material);
}

/* turns the stage's light to the ball */
void CBall::matHook(HU3D_DRAW_OBJ *drawObj, HSF_MATERIAL *material)
{
    CWorld *world = CWorld::getInstance();
    HU3D_LIGHTID light = world->getLight();
    Vec dir;
    Vec pos = m_hit.m_pos;

    PSVECSubtract(&pos, &s_lightPos, &dir);
    PSVECNormalize(&dir, &dir);
    Hu3DGLightPosSetV(light, &s_lightPos, &dir);
    Hu3DTevStageTexSet(drawObj, material);
    Hu3DMatLightSet(drawObj->model, 0, material->hiliteScale);
}

CBall::CBall(unsigned int dataNum, int no)
    : CGameObj(1), CModel(dataNum), m_hit(s_radius), m_moveF(false), m_no(no), m_time(0.0f), m_slowF(false),
      m_stopF(false), m_event(0)
{
    SetVec(&m_hit.m_pos, 0.0, s_dropY, 0.0);
    m_vel.x = 0.0f;
    m_vel.y = 0.0f;
    m_vel.z = 0.0f;
    m_speed = 0.0f;
    m_brake = 0.0f;
    m_scale = 1.0f;
    setCamera(1);
    resetAttr(0x40000002);
    setMotTime(0.0f);
    setLayer(5);
    setHookData(this);
    Hu3DModelMatHookSet(static_cast<CModel *>(this)->id(), MatHook);
    hide();
    CModel::setPos(&m_hit.m_pos);
    setScale(m_scale);
    m_hit.m_enable = false;
    m_hit.m_type = HIT_BALL;
    PSMTXIdentity(m_mtx);
    PSMTXRotRad(m_mtx, 'y', 0.0f);
    m_hit.m_mtx = m_mtx;
    m_rot.x = m_rot.y = m_rot.z = 0.0f;
    m_rot.w = 1.0f;
    m_landF = false;
    AddEventFunc(m_event, std::bind1st(std::mem_fun(&CBall::onStop), this), 4);
    AddEventFunc(m_event, std::bind1st(std::mem_fun(&CBall::onEnd), this), 5);
    m_smoke.reset(new CSmoke);
    m_mark.reset(new CMark);
    m_seF = false;
    setProc(&CBall::procIdle);
}

CBall::~CBall()
{
}

void CBall::on_update()
{
    if (m_proc) {
        (this->*m_proc)();
    }
    CModel::setPos(&m_hit.m_pos);
    if (m_moveF && m_landF != true && m_hit.m_pos.y > 100.0f) {
        Vec pos = m_hit.m_pos;
        pos.y = 0.0f;
        m_mark->setPos(&pos);
        float rate = m_hit.m_pos.y / 1000.0f;
        if (rate > 1.0f) {
            rate = 1.0f;
        }
        float tpLvl = 0.5f * (1.0f - rate);
        m_mark->setTPLvl(tpLvl);
        float scale = 1.4f * rate;
        if (scale < 0.7f) {
            scale = 0.7f;
        }
        m_mark->setScale(scale);
        m_mark->setDisp(true);
    }
}

void CBall::setPos(const Vec *pos)
{
    Vec &hitPos = m_hit.getPos();
    hitPos.x = pos->x;
    hitPos.y = pos->y;
    hitPos.z = pos->z;
    CModel::setPos(&m_hit.m_pos);
}

void CBall::hide()
{
    setAttr(1);
}

void CBall::show()
{
    resetAttr(1);
}

void CBall::drop(const Vec *pos)
{
    Vec &hitPos = m_hit.getPos();
    hitPos.x = pos->x;
    hitPos.y = pos->y;
    hitPos.z = pos->z;
    m_hit.m_pos.y = s_dropY;
    resetAttr(1);
    m_seF = false;
    setProc(&CBall::procDrop);
}

void CBall::throwOut(const Vec *vel)
{
    m_vel.x = vel->x;
    m_vel.y = vel->y;
    m_vel.z = vel->z;
    m_hit.m_enable = true;
    m_moveF = true;
    setProc(&CBall::procMove);
}

/* the ground, and the wall around the field */
void CBall::hitWall()
{
    if (m_hit.m_pos.y < 100.0f) {
        m_vel.y = 0.0f;
        m_hit.m_pos.y = 100.0f;
    }
    static float wallRadius = MeterToCm(5.0f);
    Vec flat;
    SetVec(&flat, m_hit.m_pos.x, 0.0, m_hit.m_pos.z);
    float dist = Length(m_hit.m_pos);
    if (m_hit.m_pos.y > 100.0f) {
        return;
    }
    if (!m_landF) {
        Vec pos = m_hit.m_pos;
        pos.y = 0.0f;
        m_vel.y = 0.0f;
        Vec vel = m_vel;
        if (0.0f == vel.x && 0.0f == vel.z) {
            Vec d;
            Vec bossPos = CBoss::getInstance()->getPos();
            PSVECSubtract(&m_hit.m_pos, &bossPos, &d);
            d.y = 0.0f;
            PSVECNormalize(&d, &vel);
        }
        PSVECNormalize(&vel, &vel);
        Scale(vel, s_speed);
        setVel(&vel);
        SendEvent(2, 0, &pos, 0.0f);
        SendEvent(1, 0, 0.0f);
        m_smoke->start(&m_hit.m_pos);
        m_mark->setDisp(false);
        setShadow();
        m_landF = true;
        PlaySound3D(1, 0x89D, &pos);
    }
    float limit = wallRadius - s_radius;
    if (dist > limit) {
        float over = limit - dist;
        Vec push;
        PSVECScale(&flat, &push, over / dist);
        PSVECAdd(&push, &m_hit.m_pos, &m_hit.m_pos);
        Vec vel = m_vel;
        vel.y = 0.0f;
        PSVECNormalize(&vel, &vel);
        Vec n = m_hit.m_pos;
        n.y = 0.0f;
        PSVECNormalize(&n, &n);
        PSVECScale(&n, &n, -1.0f);
        ReflectVec(vel, n);
        Scale(vel, m_vel, m_speed);
        if (0.0f != m_speed) {
            Vec hitPos = m_hit.m_pos;
            float r = s_radius + Length(hitPos);
            PSVECNormalize(&hitPos, &hitPos);
            Vec rot = hitPos;
            PSVECScale(&hitPos, &hitPos, r);
            SetVec(&rot, hitPos.z, 0.0, -hitPos.x);
            CharEffectHitCreate(1, &hitPos, &rot);
            PlaySound3D(1, 0x89F, &hitPos);
        }
    }
}

void CBall::setVel(const Vec *vel)
{
    m_vel.x = vel->x;
    m_vel.y = vel->y;
    m_vel.z = vel->z;
    m_speed = Length(m_vel);
}

void CBall::setRotY(float deg)
{
    Mtx m;

    PSMTXIdentity(m_mtx);
    PSMTXRotRad(m, 'Y', MTXDegToRad(deg));
    PSMTXConcat(m_mtx, m, m_mtx);
    PSMTXCopy(m_mtx, getModelMtx());
}

void CBall::procIdle() {}

void CBall::procDrop()
{
    Vec ofs = CBoss::getInstance()->getOffset();
    float speed = (s_dropY - s_ballY) / 30.0f;

    m_hit.m_pos.y -= speed;
    if (m_hit.m_pos.y < s_ballY + ofs.y) {
        m_hit.m_pos.y = s_ballY + ofs.y;
    }
    if (!m_seF) {
        PlaySound3D(1, 0x8A1, &m_hit.m_pos);
        m_seF = true;
    }
}

void CBall::procMove()
{
    Vec old = m_hit.m_pos;
    Vec vel = m_vel;

    m_vel.y += 4.0f * -s_gravityFrame;
    vel.y = 0.5f * (vel.y + m_vel.y);
    PSVECAdd(&vel, &m_hit.m_pos, &m_hit.m_pos);
    hitWall();
    roll(&old, &m_hit.m_pos);
    m_hit.m_hit = HIT_NONE;
    m_smoke->setPos(&m_hit.m_pos);
    m_time += FRAME_TIME;
    if (m_no == 0 && m_slowF != true && m_time > 5.0f) {
        m_speed -= s_speed / 300.0f;
        if (m_speed < 10.0 / 60.0) {
            m_speed = 10.0 / 60.0;
            m_slowF = true;
        }
    }
}

void CBall::onStop(const CEvent *event)
{
    m_brake = m_speed / 300.0f;
    m_stopF = true;
    setProc(&CBall::procStop);
}

void CBall::onEnd(const CEvent *event)
{
    return;
    setProc(&CBall::idle); /* not reached; its pointer is in the original's data */
}

void CBall::procStop()
{
    m_speed -= m_brake;
    if (m_speed < 0.0f) {
        m_speed = 0.0f;
    }
    m_vel.y = 0.0f;
    PSVECNormalize(&m_vel, &m_vel);
    Scale(m_vel, m_speed);
    procMove();
    if (m_speed > 0.0f) {
        return;
    }
    m_smoke->stop();
    setProc(&CBall::procEnd);
}

void CBall::procEnd() {}

void CBall::idle()
{
    setProc(&CBall::procIdle);
}

/* turns the ball by its way on the ground */
void CBall::roll(const Vec *from, const Vec *to)
{
    float radius = s_radius;
    Vec b, a;
    Quaternion q;

    SetVec(&b, from->x - to->x, -radius, from->z - to->z);
    SetVec(&a, 0.0, -radius, 0.0);
    QuatRotArc(&q, &a, &b);
    PSQUATMultiply(&q, &m_rot, &m_rot);
    PSQUATNormalize(&m_rot, &m_rot);
    PSMTXQuat(m_mtx, &m_rot);
    PSMTXCopy(m_mtx, getModelMtx());
}

} // namespace m671
