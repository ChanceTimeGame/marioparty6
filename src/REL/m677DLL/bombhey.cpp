/* bombhey.cpp -- the file name is ours: retail has no Id string here. */
#define M677DLL_MATH_H /* game.h: this file has the constants of sqrt */
#include "REL/m677DLL/bombhey.h"
#include "REL/m677DLL/m677.h"
#include "REL/m677DLL/player.h"
#include "REL/m677DLL/sound3d.h"
#include "REL/m677DLL/effect_man.h"

#define DEG_TO_RAD(deg) (M_PI * (deg) / 180.0)
#define RAD_TO_DEG(rad) (180.0 * ((rad) / M_PI))

namespace m677 {

static const int s_motion[] = { 0x880028, 0x88002A, 0x88002B };

/* the four ropes, and the way out */
enum { POINT_OUT = 4, NUMBER_OF_POINT };
static Vec s_point[NUMBER_OF_POINT] = {
    { MeterToCm(-4.0), 0.0f, MeterToCm(4.0) },
    { MeterToCm(-1.35), 0.0f, MeterToCm(4.0) },
    { MeterToCm(1.35), 0.0f, MeterToCm(4.0) },
    { MeterToCm(4.0), 0.0f, MeterToCm(4.0) },
    { MeterToCm(0.0), 0.0f, MeterToCm(12.0) },
};

CBombhey::CBombhey()
    : CGameObj(ID), m_model(0), m_angle(0.0f, 360.0f, 180.0f), m_goalAngle(180.0f), m_turnSpeed(12.0f), m_speed(0.0f),
      m_chargeSpeed(SpeedToFrame(300.0)), m_arrivedF(true), m_turnedF(true), m_dustTimer(SecToFrame(0.2))
{
    CPlayer &player = *CPlayer::getInstance();

    m_model.reset(new CModelMotion(0x880027u));
    m_model->addMotion(s_motion, 3);
    m_model->setMotion(0x88002A);
    m_model->setAttr(HU3D_MOTATTR_LOOP);
    m_model->setShadow();
    setProc(&CBombhey::procIdle);
    SetVec(&m_pos, 0.0, 0.0, 0.0);
    SetVec(&m_target, 0.0, 0.0, 0.0);
    m_pos.x = s_point[POINT_OUT].x;
    m_pos.y = s_point[POINT_OUT].y;
    m_pos.z = s_point[POINT_OUT].z;
    m_model->setPos(&m_pos);
    m_model->setRotY(m_angle.get());
}

void CBombhey::procIdle()
{
}

CBombhey::~CBombhey()
{
}

bool CBombhey::walk()
{
    CEffectMan &effect = *CEffectMan::getInstance();

    updateDir();
    m_pos.x += m_speed * m_dir.x;
    m_pos.y += m_speed * m_dir.y;
    m_pos.z += m_speed * m_dir.z;
    if (getDistance(m_pos, m_target) >= m_chargeSpeed) {
        m_goalAngle = RAD_TO_DEG(atan2(m_target.x - m_pos.x, m_target.z - m_pos.z));
    }
    m_turnedF = false;
    if (getDistance(m_pos, m_target) < m_speed) {
        m_pos.x = m_target.x;
        m_pos.y = m_target.y;
        m_pos.z = m_target.z;
        m_path.pop_front();
        if (m_path.empty()) {
            m_arrivedF = true;
        } else {
            const Vec &target = m_path.front();

            m_target.x = target.x;
            m_target.y = target.y;
            m_target.z = target.z;
        }
    }
    if (m_dustTimer.update()) {
        effect.createDust(&m_pos, 4, 0.4f, 0.01f, 4);
        PlaySe(0x3D4);
        m_dustTimer.set(SecToFrame(0.2));
    }
    return m_arrivedF;
}

bool CBombhey::turn()
{
    m_angle.approach(m_goalAngle, 0.1);
    if (m_angle.isEqual(m_goalAngle)) {
        m_turnedF = true;
    }
    return m_turnedF;
}

void CBombhey::addPath(Vec pos, float speed)
{
    m_path.push_back(pos);
    m_speed = speed;
    m_model->shiftMotion(0x88002A, 4.0f, 0.0f, HU3D_MOTATTR_LOOP);
    m_arrivedF = false;
}

void CBombhey::setAngle(float angle, float speed)
{
    m_goalAngle = angle;
    m_turnSpeed = speed;
    m_turnedF = false;
}

void CBombhey::on_update()
{
    (this->*m_proc)();
    updateTarget();
    if (!m_arrivedF) {
        walk();
    }
    if (!m_turnedF) {
        turn();
    }
    m_model->setPos(&m_pos);
    m_model->setRotY(m_angle.get());
}

double CBombhey::getDistance(Vec pos1, Vec pos2)
{
    Vec diff;

    PSVECSubtract(&pos1, &pos2, &diff);
    return sqrt(PSVECSquareMag(&diff));
}

void CBombhey::updateDir()
{
    Vec dir;

    PSVECSubtract(&m_target, &m_pos, &dir);
    PSVECNormalize(&dir, &m_dir);
}

void CBombhey::updateTarget()
{
    if (!m_path.empty()) {
        const Vec &target = m_path.front();

        m_target.x = target.x;
        m_target.y = target.y;
        m_target.z = target.z;
        m_arrivedF = false;
    }
}

void CBombhey::procTurn()
{
    CPlayer &player = *CPlayer::getInstance();
    Vec pos = player.getPos();

    if (m_path.empty()) {
        m_model->shiftMotion(0x880028, 32.0f, 0.0f, HU3D_MOTATTR_LOOP);
        setAngle(RAD_TO_DEG(atan2(pos.x - m_pos.x, pos.z - m_pos.z)), 3.0f);
        setProc(&CBombhey::procIdle);
    }
}

void CBombhey::procCharge()
{
    CPlayer &player = *CPlayer::getInstance();
    Vec pos = player.getPos();

    pos.x += 100.0 * cos(DEG_TO_RAD(m_side));
    pos.z += 100.0 * sin(DEG_TO_RAD(m_side));
    addPath(pos, m_chargeSpeed);
    m_model->shiftMotion(0x88002B, 4.0f, 0.0f, 1);
    setProc(&CBombhey::procIdle);
}

} // namespace m677
