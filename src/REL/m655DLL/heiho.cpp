/* heiho.cpp */
#include "REL/m655DLL/heiho.h"
#include "REL/m655DLL/assert.h"
#include "REL/m655DLL/cangle.h"
#include "REL/m655DLL/goal.h"
#include "REL/m655DLL/m655.h"
#include "REL/m655DLL/player.h"
#include "REL/m655DLL/rope.h"
#include "REL/m655DLL/sound3d.h"
#include "REL/m655DLL/sphere.h"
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

namespace m655 {

static const int s_motion[] = { 0x720003, 0x720004, 0x720005 };
static const int s_helpMotion[] = { 0x720007, 0x720008, 0x720009 };

static inline Vec &CopyVec(Vec &dst, const Vec &src)
{
    dst.x = src.x;
    dst.y = src.y;
    dst.z = src.z;
    return dst;
}

static inline Vec &Add(Vec &v, const Vec &a)
{
    PSVECAdd(&a, &v, &v);
    return v;
}

void CHeiho::Create()
{
    for (int i = 0; i < CRope::NUMBEROF_ROPE; i++) {
        new CHeiho(i);
    }
}

CHeiho::CHeiho(int no)
    : CGameObj(no + 4), CModelMotion(0x720002), m_event(0), m_noEvent(no + 1), m_proc(&CHeiho::procHold), m_holdF(true),
      m_endF(false), m_no(no), m_point(0)
{
    static Vec pos[] = { { -MeterToCm(2.5), MeterToCm(4.05), -MeterToCm(6.3) },
        { MeterToCm(0.0), MeterToCm(4.05), -MeterToCm(6.3) }, { MeterToCm(2.5), MeterToCm(4.05), -MeterToCm(6.3) } };

    setPos(&pos[no]);
    setLayer(1);
    setShadow();
    SetPointRadius(m_point, MeterToCm(0.5));
    addMotion(s_motion, 3);
    setMotion(0x720004);
    setAttr(0x40000001);
    AddEventFunc(m_event, std::bind1st(std::mem_fun(&CHeiho::onEnd), this), 6);
    AddEventFunc(m_noEvent, std::bind1st(std::mem_fun(&CHeiho::onRelease), this), 0);
    AddEventFunc(m_noEvent, std::bind1st(std::mem_fun(&CHeiho::onPush), this), 3);
    AddEventFunc(m_noEvent, std::bind1st(std::mem_fun(&CHeiho::onHide), this), 4);
}

CHeiho::~CHeiho()
{
}

void CHeiho::onRelease(const CEvent *event)
{
    m_holdF = false;
}

void CHeiho::onEnd(const CEvent *event)
{
    m_endF = true;
}

void CHeiho::onPush(const CEvent *event)
{
    m_endF = true;
    SendEvent(m_no + 1, 4, 0.3f);
}

void CHeiho::onHide(const CEvent *event)
{
    m_point.disable();
}

void CHeiho::on_update()
{
    (this->*m_proc)();
    if (m_point.m_enable) {
        getObjPos("itemhook_C", (Vec *)&m_point);
    }
}

void CHeiho::procHold()
{
    holdRope();
    if (!m_holdF) {
        shiftMotion(0x720005, SecToFrame(0.3), 0.0f, 0);
        setMotSpeed(0.5f);
        setProc(&CHeiho::procRelease);
    } else if (m_endF) {
        shiftMotion(0x720003, SecToFrame(0.3), 0.0f, 0x40000001);
        setProc(&CHeiho::procPush);
    }
}

void CHeiho::procRelease()
{
    holdRope();
    if (!(getMotTime() < 14.0f)) {
        setProc(&CHeiho::procReleaseEnd);
    }
}

void CHeiho::procReleaseEnd()
{
    if (isMotEnd()) {
        Vec pos;
        getPos(&pos);
        pos.x -= MeterToCm(1.0);
        pos.z -= MeterToCm(0.5);
        setPos(&pos);
        setMotion(0x720003);
        setMotSpeed(1.0f);
        setAttr(0x40000001);
        calcMot();
        setProc(&CHeiho::procPush);
    }
}

/* keeps the players away */
void CHeiho::procPush()
{
    std::vector<CSphere *> list;
    int num = CPlayer::GetSpheres(list);
    if (num <= 0) {
        return;
    }
    for (int i = 0; i < num; i++) {
        CSphere *sphere = list[i];
        float y = sphere->m_pos.y;
        HitPushSphere((CSphere *)&m_point, sphere, 0.0f, 0.1f);
        sphere->m_pos.y = y;
    }
}

void CHeiho::holdRope()
{
    Vec pos;
    Vec posR;
    getObjPos("itemhook_L", &pos);
    getObjPos("itemhook_R", &posR);
    Scale(Add(pos, posR), 0.5f);
    CRope *rope = CRope::Get(m_no);
    rope->pull(&pos, &posR, 1.0f);
}

CHeihoHelp::CHeihoHelp()
    : CGameObj(3), CModelMotion(0x720006), m_proc(&CHeihoHelp::procRise), m_target_id(CPlayer::GetRandomNo()), m_count(0),
      m_point(0), m_camPoint(1), m_seNo(-1)
{
#line 216
    assert(m_target_id >= 0);
    setLayer(3);
    setShadow();
    CPlayer *player = CPlayer::GetPlayer(m_target_id);
    const Vec &playerPos = player->m_sphere.m_pos;
    CopyVec(m_pos, CopyVec(m_start, playerPos));
    CopyVec(m_goal, (const Vec &)CGoal::getInstance()->getPoint());
    m_goal.y += player->getHeight() + MeterToCm(0.5);
    m_goal.z -= MeterToCm(0.5);
    setPos(&m_pos);
    addMotion(s_helpMotion, 3);
    setMotion(0x720009);
    setAttr(0x40000001);
    float r = MeterToCm(0.75);
    SetPointRadius(m_point, r);
    SetPointRadius(m_camPoint, r);
    player->respawn();
}

CHeihoHelp::~CHeihoHelp()
{
}

void CHeihoHelp::on_update()
{
    (this->*m_proc)();
    setPos(&m_pos);
    float r = m_point.getW();
    Vec pos;
    SetVec(&pos, m_pos.x, Max(m_pos.y + r, r + MeterToCm(-4.0f)), m_pos.z);
    m_point.setPos(pos);
    m_camPoint.setPos(pos);
    updateSe();
}

void CHeihoHelp::procRise()
{
    float speed = SpeedToFrame(300);
    float oldY = m_pos.y;
    float stageY = -100.0f;
    float y = m_pos.y + speed;
    float rate = (y - m_start.y) / (m_goal.y - m_start.y);
    float t = Square(Square(Square(rate)));
    Vec v;
    SetVec(&v, Lerp(m_start.x, m_goal.x, t), y, Lerp(m_start.z, m_goal.z, t));
    PSVECSubtract(&v, &m_pos, &v);
    Scale(Normalize(v), speed);
    PSVECAdd(&v, &m_pos, &m_pos);
    if (oldY < stageY && m_pos.y >= stageY) {
        SendEvent(0, 5, 0.0f);
    }
    bool endF = m_pos.y >= m_goal.y;
    if (endF) {
        CopyVec(m_pos, m_goal);
        setCount(SecToFrame(2));
        shiftMotion(0x720007, SecToFrame(0.3), 0.0f, 0x40000001);
        setProc(&CHeihoHelp::procWait);
    }
    hangPlayer();
    if (endF) {
        CPlayer::GetPlayer(m_target_id)->startLand();
    }
}

void CHeihoHelp::procWait()
{
    if (countDown()) {
        m_point.disable();
        m_camPoint.disable();
        shiftMotion(0x720008, SecToFrame(0.3), 0.0f, 0x40000001);
        setProc(&CHeihoHelp::procLeave);
    }
}

void CHeihoHelp::procLeave()
{
    float speed = SpeedToFrame(300);
    Vec v;
    SetVec(&v, m_goal.x - m_start.x, SpeedToFrame(10.0), 0.1 * (m_goal.z - m_start.z));
    Scale(Normalize(v), speed);
    PSVECAdd(&v, &m_pos, &m_pos);
    float rotY = 180.0 * (atan2(v.x, v.z) / M_PI);
    CAngle<float> angle(0.0f, 360.0f, getRotY());
    setRotY(angle.approach(rotY, 0.1));
}

void CHeihoHelp::hangPlayer()
{
    Vec pos;
    getObjPos("itemhook_C", &pos);
    pos.y -= MeterToCm(0.5);
    pos.z += MeterToCm(0.5);
    CPlayer::GetPlayer(m_target_id)->setHookPos(&pos);
}

void CHeihoHelp::updateSe()
{
    if (m_seNo == -1) {
        m_seNo = PlaySe(0x3C3);
    }
    Vec pos = m_pos;
    pos.y += m_camPoint.getW();
    SetSeVol(1, m_seNo, &pos);
    SetSePan(1, m_seNo, &pos);
}

} // namespace m655
