/* player.cpp */
#include "REL/m677DLL/player.h"
#include "REL/m677DLL/m677.h"
#include "REL/m677DLL/rope.h"
#include "REL/m677DLL/sound3d.h"
#include <functional>

/* calls a function object with the event. Size 0x14 */
template <class F>
class CEventFunc : public CEventHandler {
public:
    CEventFunc(const F &func) : m_func(func) {}
    virtual void exec(const CEvent *event) { m_func(event); }

private:
    F m_func; /* 0x4 */
};

template <class F>
void AddEventFunc(CEventHM &hm, const F &func, int type)
{
    hm.add(new CEventFunc<F>(func), type);
}

namespace m677 {

static const unsigned int s_motion[] = { 0x930000, 0x930001, 0x930002, 0x930023, 0x8E004B, 0x8E004C };

/* under the ropes */
static Vec s_ropePos[] = { { -MeterToCm(4.0), 0.0f, MeterToCm(4.0) }, { -MeterToCm(1.35), 0.0f, MeterToCm(4.0) },
    { MeterToCm(1.35), 0.0f, MeterToCm(4.0) }, { MeterToCm(4.0), 0.0f, MeterToCm(4.0) } };

static float s_groundY;

CPlayer::CPlayer(int no, const Vec *pos)
    : CPlayerChara(no, 2), CGameObj(0), m_event(0), m_proc(&CPlayer::procNone), m_path(pos, 0.0f),
      m_angle(0.0f, 360.0f, 180.0f), m_goalAngle(180.0f), m_icon(new CIcon), m_color(new CModelColor(this)),
      m_selectF(false), m_rope(0, 4, 0), m_pullF(false), m_pull(0.0f, 0),
      m_com(isCom() ? (CCom *)new CComPlayer(this) : (CCom *)new CComHuman(this))
{
    m_icon->setPos(m_rope.get());
    setLayer(2);
    setShadow();
    CharEffectLayerSet(5);
    m_vel.x = 0.0f;
    m_vel.y = 0.0f;
    m_vel.z = 0.0f;
    setPos(&m_path.m_pos);
    setRotY(m_angle.get());
    add(s_motion, sizeof(s_motion) / sizeof(s_motion[0]));
    set(0x930000);
    AddEventFunc(m_event, std::bind1st(std::mem_fun(&CPlayer::onReady), this), 2);
    AddEventFunc(m_event, std::bind1st(std::mem_fun(&CPlayer::onEnd), this), 4);
    AddEventFunc(m_event, std::bind1st(std::mem_fun(&CPlayer::onFinish), this), 5);
    char **eye = CharModelEyeBmpGet(getCharNo(), 4);
    m_color->addExclude(eye[0]);
    m_color->addExclude(eye[1]);
    s_groundY = 0.0f;
}

CPlayer::~CPlayer()
{
}

void CPlayer::on_update()
{
    (this->*m_proc)();
    move();
    if (m_pullF) {
        pullRope();
    }
}

void CPlayer::move()
{
    float y = m_path.m_pos.y;
    PSVECAdd(&m_vel, &m_path.m_pos, &m_path.m_pos);
    m_vel.y -= s_gravity;
    if (m_path.m_pos.y <= s_groundY) {
        m_path.m_pos.y = s_groundY;
        m_vel.y = Max(0.0f, m_vel.y);
    }
    m_angle.approach(m_goalAngle, 0.2);
    setPos(&m_path.m_pos);
    setRotY(m_angle.get());
}

void CPlayer::procNone()
{
}

void CPlayer::setAngle(float angle, bool nowF)
{
    m_goalAngle = angle;
    if (nowF) {
        m_angle.set(angle);
    }
}

void CPlayer::setColorRate(float rate)
{
    m_color->setRate(rate);
}

void CPlayer::setVisible(bool visibleF)
{
    s16 charNo = getCharNo();
    if (visibleF) {
        CharModelAttrReset(charNo, 1);
    } else {
        CharModelAttrSet(charNo, 1);
    }
    CharModelVoiceFlagSet(charNo, visibleF);
}

void CPlayer::setVoice(bool voiceF)
{
    CharModelVoiceFlagSet(getCharNo(), voiceF);
}

void CPlayer::startSelect()
{
    m_com->on_start();
    setProc(&CPlayer::procSelect);
}

void CPlayer::procSelect()
{
    m_com->on_update();
}

static inline int Sign(int x)
{
    return x == 0 ? 0 : x < 0 ? -1 : 1;
}

void CPlayer::moveSelect(int dir)
{
    if (dir != 0) {
        m_rope.add(Sign(dir));
        m_icon->setPos(m_rope.get());
        PlaySe(0x8BD);
    }
}

void CPlayer::select()
{
    if (!m_selectF) {
        m_selectF = true;
        m_icon->hide();
        walk(&s_ropePos[m_rope.get()], 2.5f);
        SendEvent(0, 4, 0.0f);
        PlaySe(0x8BE);
    }
}

/* the time is up: the rope with the arrow it is */
void CPlayer::onEnd(const CEvent *event)
{
    select();
}

void CPlayer::startPull()
{
    m_pullF = true;
    m_pull.set(0.0f, 1.0f, SecToFrame(0.2));
}

unsigned int CPlayer::GetWalkMotion(float speed)
{
    if (speed < 3.0) {
        return 0x930001;
    }
    if (speed < 6.0) {
        return 0x930002;
    }
    return 0x930023;
}

void CPlayer::walk(const Vec *goal, float speed)
{
    m_path.add(goal);
    m_path.setSpeed(speed);
    shift(GetWalkMotion(speed), SecToFrame(0.2), 0.0f, 0x40000001);
    setProc(&CPlayer::procWalk);
}

void CPlayer::walk(const std::vector<Vec> &goal, float speed)
{
    m_path.add(goal);
    m_path.setSpeed(speed);
    shift(GetWalkMotion(speed), SecToFrame(0.2), 0.0f, 0x40000001);
    setProc(&CPlayer::procWalk);
}

void CPlayer::procWalk()
{
    m_vel.x = 0.0f;
    m_vel.y = 0.0f;
    m_vel.z = 0.0f;
    bool endF = m_path.update();
    m_goalAngle = m_path.getAngle();
    if (endF) {
        setProc(&CPlayer::procNone);
    }
}

Vec *CPlayer::getHandPos(Vec *pos)
{
    char *name = CharModelItemHookGet(getCharNo(), 4, 0);
    getObjPos(name, pos);
    return pos;
}

void CPlayer::pullRope()
{
    CRope *rope = CRope::Get(m_rope.get());
    char *name = CharModelItemHookGet(getCharNo(), 4, 0);
    Vec pos;
    Vec *hand = getObjPos(name, &pos);
    rope->pull(&pos, m_pull.update());
}

void CPlayer::onReady(const CEvent *event)
{
    m_icon->show();
}

void CPlayer::onFinish(const CEvent *event)
{
    setProc(&CPlayer::procNone);
}

} // namespace m677
