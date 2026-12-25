/* ev_wanwan.cpp -- event 12. The file name is ours: retail has no Id string here. */
#include "REL/m677DLL/effect_man.h"
#include "REL/m677DLL/ev_wanwan.h"
#include "REL/m677DLL/m677.h"
#include "REL/m677DLL/player.h"
#include "REL/m677DLL/random.h"
#include "REL/m677DLL/sound3d.h"

namespace m677 {

#define DEG_TO_RAD(deg) (M_PI * (deg) / 180.0)
#define RAD_TO_DEG(rad) (180.0 * ((rad) / M_PI))

static const unsigned int s_motion[] = { 0x930018, 0x930017, 0x930019 };

/* the places on the ground: the first four are the ropes' */
enum {
    POINT_CENTER = 4,
    POINT_LEFT,
    POINT_BACK,
    POINT_RIGHT,
    POINT_FRONT,
    POINT_OUT,
    POINT_EXIT,
    NUMBER_OF_POINT
};
static Vec s_point[NUMBER_OF_POINT] = {
    { MeterToCm(-4.0), 0.0f, MeterToCm(4.0) },
    { MeterToCm(-1.35), 0.0f, MeterToCm(4.0) },
    { MeterToCm(1.35), 0.0f, MeterToCm(4.0) },
    { MeterToCm(4.0), 0.0f, MeterToCm(4.0) },
    { 0.0f, 0.0f, MeterToCm(6.67) },
    { MeterToCm(-4.0), 0.0f, MeterToCm(4.5) },
    { 0.0f, 0.0f, MeterToCm(6.0) },
    { MeterToCm(4.0), 0.0f, MeterToCm(4.5) },
    { 0.0f, 0.0f, MeterToCm(3.0) },
    { 0.0f, 0.0f, MeterToCm(12.0) },
    { 0.0f, 0.0f, MeterToCm(10.0) },
};

/* the ellipse between the four places */
static const float s_radiusX = (s_point[POINT_RIGHT].x - s_point[POINT_LEFT].x) / 2;
static const float s_radiusZ = (s_point[POINT_BACK].z - s_point[POINT_FRONT].z) / 2;
static Vec s_center = {
    (s_point[POINT_LEFT].x + s_point[POINT_RIGHT].x) / 2,
    0.0f,
    (s_point[POINT_BACK].z + s_point[POINT_FRONT].z) / 2,
};

/* the ways that the player runs */
static std::vector<Vec> s_rightWay;
static std::vector<Vec> s_leftWay;

CEvWanwan::CEvWanwan() : m_proc(&CEvWanwan::procStart), m_model(0), m_state(STATE_START), m_seTimer(0), m_rumbleTimer(0),
      m_angle(0.0f, 360.0f, 180.0f), m_goalAngle(180.0f), m_timer(0)
{
    s_rightWay.clear();
    s_leftWay.clear();
    makeRightWay(s_rightWay);
    makeLeftWay(s_leftWay);
}

CEvWanwan::~CEvWanwan()
{
}

bool CEvWanwan::isEnd()
{
    if (!m_proc) {
        return true;
    }
    (this->*m_proc)();
    if (m_state >= STATE_APPEAR) {
        if (!m_path.isEnd()) {
            move();
        }
        updateEffect();
    }
    return false;
}

void CEvWanwan::init()
{
    CPlayer &player = *CPlayer::getInstance();

    player.add(s_motion, 3);
    SetVec(&m_path.m_pos, 0.0, 0.0, MeterToCm(10.0));
    m_path.setSpeed(7.0f);
    m_model.reset(new CModelMotion(0x880025u));
    m_model->addMotion(0x880026);
    m_model->setMotion(0x880026);
    m_model->setAttr(HU3D_MOTATTR_LOOP);
    m_model->setAttr(HU3D_ATTR_DISPOFF);
    m_model->setLayer(2);
    m_model->setShadow();
    m_model->setPos(&m_path.m_pos);
    m_model->setRotY(m_angle.get());
    m_timer.set(0);
    m_motTime = 0.0f;
    m_seTimer.set(1);
    m_rumbleTimer.set(3);
}

void CEvWanwan::procStart()
{
    CPlayer &player = *CPlayer::getInstance();

    player.shift(0x930017, 16.0f, 0.0f, HU3D_MOTATTR_LOOP);
    m_timer.set(SecToFrame(2.0));
    setProc(&CEvWanwan::procWait);
}

void CEvWanwan::procWait()
{
    if (m_timer.update()) {
        setProc(&CEvWanwan::procRun);
    }
}

void CEvWanwan::procRun()
{
    CPlayer &player = *CPlayer::getInstance();
    const Vec &pos = player.getPos();

    switch (m_state) {
        case STATE_START:
            m_way.push_back(s_point[player.getRope()]);
            if (player.getRope() / 2 == 0) {
                makeLeftWay(m_way);
            } else {
                makeRightWay(m_way);
            }
            m_model->resetAttr(HU3D_ATTR_DISPOFF);
            m_state = STATE_APPEAR;
            break;
        case STATE_APPEAR:
            player.shift(0x930018, SecToFrame(0.2), 0.0f, 0);
            player.setAngle(RAD_TO_DEG(atan2(m_path.m_pos.x - pos.x, m_path.m_pos.z - pos.z)), false);
            player.rumble(1, 24);
            m_path.add(m_way);
            m_state = STATE_RUN;
            break;
        case STATE_RUN:
            if (isNear(pos, m_path.m_pos)) {
                if (player.getRope() / 2 == 0) {
                    player.walk(s_leftWay, 7.0f);
                } else {
                    player.walk(s_rightWay, 7.0f);
                }
                setProc(&CEvWanwan::procEnd);
            }
            break;
    }
}

void CEvWanwan::procEnd()
{
    if (m_path.isEnd()) {
        CPlayer &player = *CPlayer::getInstance();

        player.setVisible(false);
        player.CModel::setAttr(HU3D_MOTATTR_PAUSE);
        m_model->setAttr(HU3D_ATTR_DISPOFF);
        setProc(0);
    }
}

void CEvWanwan::move()
{
    m_path.update();
    m_goalAngle = m_path.getAngle();
    m_angle.approach(m_goalAngle, 0.1);
    m_model->setPos(&m_path.m_pos);
    m_model->setRotY(m_angle.get());
}

/* round the right side and out */
void CEvWanwan::makeRightWay(std::vector<Vec> &way)
{
    way.push_back(s_point[POINT_FRONT]);
    Vec pos;
    pos.y = 0.0f;
    for (int i = 0; i <= 64; i++) {
        float angle = DEG_TO_RAD(Lerp(270.0, -180.0, i / 64.0));

        pos.x = s_center.x + s_radiusX * cos(angle);
        pos.z = s_center.z + s_radiusZ * sin(angle);
        way.push_back(pos);
    }
    way.push_back(s_point[POINT_OUT]);
}

/* round the left side and out */
void CEvWanwan::makeLeftWay(std::vector<Vec> &way)
{
    way.push_back(s_point[POINT_FRONT]);
    Vec pos;
    pos.y = 0.0f;
    for (int i = 0; i <= 64; i++) {
        float angle = DEG_TO_RAD(Lerp(-90.0, 360.0, i / 64.0));

        pos.x = s_center.x + s_radiusX * cos(angle);
        pos.z = s_center.z + s_radiusZ * sin(angle);
        way.push_back(pos);
    }
    way.push_back(s_point[POINT_EXIT]);
    way.push_back(s_point[POINT_OUT]);
}

inline float SquareDistance(const Vec &a, const Vec &b)
{
    return PSVECSquareDistance(&a, &b);
}

bool CEvWanwan::isNear(const Vec &pos1, const Vec &pos2)
{
    return SquareDistance(pos1, pos2) <= Square(MeterToCm(2.0f));
}

/* the dust, the rumble and the sounds, once each time that the motion starts again */
void CEvWanwan::updateEffect()
{
    float time = m_model->getMotTime();

    if (time < m_motTime) {
        CEffectMan &effect = *CEffectMan::getInstance();

        effect.createDust(&m_path.m_pos, 3, 1.0f, 0.5f, 4);
        if (m_rumbleTimer.update()) {
            m_rumbleTimer.set(1);
            CPlayer &player = *CPlayer::getInstance();
            player.rumble(0, SecToFrame(0.12));
        }
        if (m_seTimer.update()) {
            m_seTimer.set(CRandom::frandom(2.0f, 6.0f));
            PlaySe(0x3E9);
        }
    }
    m_motTime = time;
}

} // namespace m677
