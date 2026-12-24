/* obstacle.cpp -- the things in the way of the carts: the Whomps, the fliers and the turning bars. The file name is ours:
 * retail has no Id string here. */
#include "REL/m610DLL/bar.h"
#include "REL/m610DLL/battan.h"
#include "REL/m610DLL/dossun.h"
#include "REL/m610DLL/event.h"
#include "REL/m610DLL/m610.h"
#include "REL/m610DLL/random.h"
#include "REL/m610DLL/sound3d.h"
#include "REL/m610DLL/util.h"

namespace m610 {

#define FRAME_TIME (1.0 / 60.0)

/* cm per second squared, and per frame squared */
static float s_gravity = 980.665f;
static float s_gravityFrame = FRAME_TIME * (FRAME_TIME * s_gravity);

static inline void VecClear(Vec &v)
{
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
}

CDossun::CDossun(const CModel &model, ANIMDATA *shadow, const Vec *pos)
    : CGameObj(1), m_hit(HIT_DOSSUN, this), m_model(new CModel(model)), m_shadow(NULL), m_tpLvl(0.2f)
{
    m_pos.x = pos->x;
    m_pos.y = pos->y;
    m_pos.z = pos->z;
    m_hit.setRadius(Meter(2.7f));
    Vec color = { 1.5f, 1.5f, 1.5f };
    m_model->setScale(2.0f);
    m_model->setTPLvl(m_tpLvl);
    m_model->setAmbColor(&color);
    m_model->setAttr(0x40000002);
    m_model->resetAttr(HU3D_ATTR_DISPOFF);
    m_model->setMotTime(0.0f);
    m_model->setLayer(5);
    m_model->setMotSpeed(2.0f);
    m_time = 0.1f * (CRandom::irandom() & 31);
    m_waitTime = CRandom::frandom(10.0f);
    VecClear(m_rot);
    VecClear(m_vel);
    Vec shadowPos;
    SetVec(&shadowPos, m_pos.x - 20.0f, 0.0f, m_pos.z + 20.0f);
    m_shadow.reset(new CShadow(shadow, &shadowPos));
    int night = GWMgTimeGet();
    if (night == 0) {
        Vec lightPos = { 0.0f, 0.0f, 1000.0f };
        Vec lightDir = { 0.0f, 0.0f, -1.0f };
        GXColor lightColor = { 255, 255, 255, 255 };
        HU3D_MODELID id = m_model->id();
        m_light = Hu3DLLightCreateV(id, &lightPos, &lightDir, &lightColor);
        Hu3DLLightStaticSet(id, m_light, TRUE);
        Hu3DLLightInfinitytSet(id, m_light);
    }
    setProc(&CDossun::procWait);
}

CDossun::~CDossun()
{
    if (GWMgTimeGet() == 0) {
        Hu3DLLightKill(m_model->id(), m_light);
    }
}

void CDossun::on_update()
{
    if (m_proc) {
        (this->*m_proc)();
    }
    m_model->setPos(&m_pos);
    m_model->setRot(&m_rot);
    m_hit.m_pos.x = m_pos.x;
    m_hit.m_pos.y = m_pos.y + Meter(2.0f);
    m_hit.m_pos.z = m_pos.z;
    m_shadow->setScale(1.0f + 0.15f * (m_pos.y / 500.0f));
    m_shadow->setAlpha(m_tpLvl);
}

void CDossun::procWait()
{
    m_time += FRAME_TIME;
    if (m_time < m_waitTime) {
        return;
    }
    m_model->setTPLvl(0.2f);
    m_tpLvl = 0.2f;
    m_model->resetAttr(0x40000002);
    setProc(&CDossun::procShake);
}

void CDossun::procShake()
{
    float tpLvl = m_tpLvl;
    tpLvl += 0.02f;
    if (tpLvl > 1.0f) {
        tpLvl = 1.0f;
    }
    m_model->setTPLvl(tpLvl);
    m_tpLvl = tpLvl;
    if (m_model->getMotTime() < 110.0f) {
        return;
    }
    float speed = 1.0f / 3.0f;
    m_model->setMotSpeed(speed);
    setProc(&CDossun::procFall);
}

void CDossun::procFall()
{
    float vel = m_vel.y;
    m_vel.y += 4.0f * -s_gravityFrame;
    float move = 0.5f * (vel + m_vel.y);
    m_pos.y += move;
    if (m_pos.y > 0.0f) {
        return;
    }
    m_time = 0.0f;
    m_pos.y = 0.0f;
    VecClear(m_vel);
    m_model->setMotSpeed(1.0f);
    setProc(&CDossun::procLand);
}

void CDossun::procLand()
{
    SendEvent(1, 0, &m_pos, 0.0f);
    m_time = 0.0f;
    m_model->resetAttr(0x40000002);
    setProc(&CDossun::procDown);
    if (!g_finishF) {
        PlaySe(0x3AB);
    }
}

void CDossun::procDown()
{
    m_time += FRAME_TIME;
    if (m_time < 2.0f) {
        return;
    }
    m_model->setMotTime(0.0f);
    m_model->setAttr(0x40000002);
    setProc(&CDossun::procRise);
}

void CDossun::procRise()
{
    float tpLvl = m_tpLvl;
    tpLvl -= 0.02f;
    if (tpLvl < 0.2f) {
        tpLvl = 0.2f;
    }
    m_model->setTPLvl(tpLvl);
    m_tpLvl = tpLvl;
    m_pos.y += FRAME_TIME * 800.0;
    if (m_pos.y < 500.0f) {
        return;
    }
    m_pos.y = 500.0f;
    m_time = 0.0f;
    m_waitTime = CRandom::frandom(5.0f);
    m_model->setMotSpeed(2.0f);
    setProc(&CDossun::procWait);
}

CBattan::CBattan(const CModel &model) : CGameObj(2), m_model(new CModel(model))
{
    void *data = HuDataSelHeapReadNum(0x45000A, HU_MEMNUM_OVL, HEAP_MODEL);
    m_motion = Hu3DJointMotion(m_model->id(), data);
    Hu3DMotionSet(m_model->id(), m_motion);
    /* by day and by night */
    Vec color[2] = {
        { 1.7f, 1.7f, 1.7f },
        { 1.5f, 1.5f, 1.5f },
    };
    m_model->setScale(1.3f);
    m_model->setShadow();
    m_model->setAttr(0x40000001);
    m_model->resetAttr(HU3D_ATTR_DISPOFF);
    m_model->setLayer(5);
    int night = GWMgTimeGet();
    m_model->setAmbColor(&color[night]);
    m_model->setMotTime(CRandom::frandom(96.0f));
    m_model->setMotSpeed(CRandom::frandom(0.5f, 1.5f));
}

CBattan::~CBattan() {}

void CBattan::on_update()
{
    m_model->setPos(&m_pos);
}

/* the place of one of num things that stand width apart around 0 */
float GetLineupX(int no, int num, float width)
{
    num--;
    return width * no - width * num / 2.0f;
}

CBar::CBar(CModel *model) : CGameObj(3), m_model(model)
{
    m_model->setShadow();
    m_model->setAttr(0x40000001);
    m_model->setLayer(5);
    m_model->setMotSpeed(0.1f);
    m_model->setShadow();
    for (int i = 0; i < BAR_MAX; i++) {
        m_hit[i].reset(new CBarHit);
    }
}

/* the two ends of each bar */
static char *s_barName[][2] = {
    { "bar03a", "bar03b" },
    { "bar04a", "bar04b" },
    { "bar05ad", "bar05b" },
    { "bar07a", "bar07b" },
    { "bar08a", "bar08b" },
};

void CBar::on_update()
{
    static int time = 1;

    for (int i = 0; i < BAR_MAX; i++) {
        Vec *start = &m_hit[i]->m_start;
        Vec *end = &m_hit[i]->m_end;
        CSphere *hit = &m_hit[i]->m_hit;
        m_model->getObjPos(s_barName[i][0], start);
        m_model->getObjPos(s_barName[i][1], end);
        hit->m_pos.x = 0.5f * (start->x + end->x);
        hit->m_pos.y = 0.5f * (start->y + end->y);
        hit->m_pos.z = 0.5f * (start->z + end->z);
        Vec d;
        PSVECSubtract(start, end, &d);
        hit->setRadius(0.5f * VecMag(&d));
    }
    if (time % SecToFrame(2) == 0) {
        static int no = 0;
        Vec pos;
        SetVec(&pos, GetLineupX(no, 4, 800.0f), 0.0f, Meter(28.0));
        PlaySound3D(1, no + 0x672, &pos);
        no++;
        no %= 4;
    }
    time++;
}

CBar::~CBar() {}

} // namespace m610
