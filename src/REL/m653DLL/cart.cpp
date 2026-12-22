/* cart.cpp -- the motion of the players' carts */
#include "REL/m653DLL/cart.h"
#include "REL/m653DLL/field.h"
#include "REL/m653DLL/m653.h"
#include "REL/m653DLL/sound3d.h"
#include "REL/m653DLL/util.h"

namespace m653 {

CCart::CCart(CPlayer *player, CPlayerInfo *info) : m_player(player), m_info(info), m_hit(HIT_PLAYER, this)
{
    Vec pos;
    setPos(VecSet(&pos, 0.0f, 0.0f, 0.0f));
    float radius = 150.0f;
    m_hit.setRadius(radius);
    m_rumble = -1;
    m_rumbleOld = -1;
    PSMTXIdentity(m_mtx);
    m_angle = 90.0f;
    m_leftSpeed = 0.0f;
    m_rightSpeed = 0.0f;
    m_fallF = false;
    m_fallVel.x = 0.0f;
    m_fallVel.y = 0.0f;
    m_fallVel.z = 0.0f;
    m_pushVel.x = 0.0f;
    m_pushVel.y = 0.0f;
    m_pushVel.z = 0.0f;
    m_rotVel.x = 0.0f;
    m_rotVel.y = 0.0f;
    m_rotVel.z = 0.0f;
    m_rotVel.w = 1.0f;
    float weight = 200.0f;
    m_point.setW(weight);
    int grpNo = m_info->getGrpNo();
    m_engineMuteF = false;
    m_engineSe = PlaySe(0x818 + grpNo);
    m_unkEC = -1;
}

void CCart::push(const CSphere *sphere)
{
    CSphere other = *sphere;
    Vec old = m_hit.m_pos;
    Vec move;

    HitPushSphere(&other, &m_hit, 0.0f, 1.0f);
    PSVECSubtract(&m_hit.m_pos, &old, &move);
    m_pos.x += move.x;
    m_pos.z += move.z;
}

void CCart::hit(CCart *other)
{
    Vec old = m_hit.m_pos;
    Vec otherOld = other->m_hit.m_pos;

    if (HitPushSphere(&m_hit, &other->m_hit, 0.5f, 1.0f)) {
        setRumble(CPlayerInfo::RUMBLE_MIDDLE);
        other->setRumble(CPlayerInfo::RUMBLE_MIDDLE);
        PSVECSubtract(&m_hit.m_pos, &old, &m_pushVel);
        PSVECSubtract(&other->m_hit.m_pos, &otherOld, &other->m_pushVel);
        if (VecMag(&m_pushVel) > 1.0f) {
            HU3D_MODELID model = Hu3DModelDieCreate(HuDataSelHeapReadNum(0x70000C, HU_MEMNUM_OVL, HEAP_MODEL));
            Vec pos;
            pos.x = Lerp(old.x, otherOld.x, 0.5);
            pos.y = Lerp(old.y, otherOld.y, 0.5);
            pos.z = Lerp(old.z, otherOld.z, 0.5);
            pos.y += 150.0;
            Hu3DModelPosSetV(model, &pos);
        }
        m_pushVel.y = 0.0f;
        other->m_pushVel.y = 0.0f;
        PSVECScale(&m_pushVel, &m_pushVel, 5.2f);
        PSVECScale(&other->m_pushVel, &other->m_pushVel, 5.2f);
    }
}

void CCart::setPos(const Vec &pos)
{
    m_pos.x = pos.x;
    m_pos.y = pos.y;
    m_pos.z = pos.z;
}

void CCart::update()
{
    m_point.setPos(m_pos);
    if (m_fallF) {
        static const double frameSec = 1.0 / 60.0;

        m_fallVel.y -= 300.0 * Square(frameSec);
        PSVECAdd(&m_fallVel, &m_pos, &m_pos);
        getHit().setPos(m_pos);
        PSQUATMultiply(&m_rotVel, &m_rot, &m_rot);
    } else if (g_playF) {
        updateRumble();
        PSVECAdd(&m_pushVel, &m_pos, &m_pos);
        PSVECScale(&m_pushVel, &m_pushVel, 0.9f);
        if (!m_fallF && FieldGetHeight(m_pos.x, m_pos.z) < 0.0f) {
            Vec v;

            m_fallF = true;
            FieldGetWall(m_pos.x, m_pos.z, &v);
            Vec down;
            VecSet(&down, 0.0f, -1.0f, 0.0f);
            PSVECCrossProduct(&down, &v, &v);
            C_QUATRotAxisRad(&m_rotVel, &v, MTXDegToRad(1.0f));
            VecSet(&v, 0.0f, 0.0f, 243.14915f);
            PSVECSubtract(&m_pos, &v, &v);
            VecScale(&v, 2.0f / VecMag(&v));
            PSVECAdd(&v, &m_fallVel, &m_fallVel);
        }
        float left = m_leftSpeed;
        float right = m_rightSpeed;
        m_leftSpeed = 0.0f;
        m_rightSpeed = 0.0f;
        float sum = Abs(left) + Abs(right);
        if (sum > 0.01f) {
            float turn = -left + right;
            m_angle += turn / sum;
            Vec dir;
            dir.x = m_mtx[0][2];
            dir.y = m_mtx[1][2];
            dir.z = m_mtx[2][2];
            PSVECScale(&dir, &dir, 0.7f * (left + right));
            PSVECAdd(&dir, &m_pos, &m_pos);
        }
        getHit().setPos(m_pos);
    }
}

void CCart::setRumble(int type)
{
    m_rumble = type;
}

/* once for each new contact */
void CCart::updateRumble()
{
    if (m_rumbleOld < m_rumble && m_rumble >= 0) {
        m_info->rumble(m_rumble, 20);
    }
    m_rumbleOld = m_rumble;
    m_rumble = -1;
}

void CCart::addLeftSpeed(float speed)
{
    m_leftSpeed += speed;
}

void CCart::addRightSpeed(float speed)
{
    m_rightSpeed += speed;
}

void CCart::stop() {}

void CCart::getMtx(Mtx mtx)
{
    Mtx rot;
    Mtx rotY;

    PSMTXQuat(rot, &m_rot);
    MtxRotDeg(rotY, 'Y', m_angle);
    PSMTXConcat(rot, rotY, m_mtx);
    MtxTransApply(m_mtx, m_pos.x, m_pos.y, m_pos.z);
    PSMTXCopy(m_mtx, mtx);
}

void CCart::setMtx(Mtx mtx)
{
    C_QUATMtx(&m_rot, mtx);
    m_pos.x = mtx[0][3];
    m_pos.y = mtx[1][3];
    m_pos.z = mtx[2][3];
}

void CCart::onFinish() {}

/* se: the first player's sound effect. Retail compares with the status of a paused one, so a sound that still plays
 * starts again */
void CCart::playSe(int se)
{
    int status = HuAudFXStatusGet(m_seList[se]);

    if (status != MSM_SE_PAUSEIN) {
        m_seList[se] = PlaySound3D(1, se + m_info->getNo(), &m_pos);
    }
}

void CCart::setEngine(float pitch)
{
    if (m_engineMuteF != false) {
        m_engineMuteF = false;
    }
    HuAudFXVolSet(m_engineSe, 127);
    HuAudFXPitchSet(m_engineSe, 8191.0f * pitch);
}

void CCart::stopEngine()
{
    if (m_engineMuteF != true) {
        m_engineMuteF = true;
        HuAudFXVolSet(m_engineSe, 0);
    }
}

} // namespace m653
