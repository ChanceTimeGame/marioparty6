/* this file alone uses math.h itself (its sqrtf constants open .rodata); see game.h */
#define M648DLL_MATH_H
#include <math.h>
#include "REL/m624DLL/param.h"
#include "REL/m624DLL/attacker.h"
#include "REL/m624DLL/random.h"
#include "REL/m624DLL/sound3d.h"
#include "REL/m624DLL/stage.h"
#include "REL/m624DLL/util.h"

namespace m624 {

static const GXColor s_lightColor = { 255, 255, 255, 255 };

static Vec s_startPos = { Cm(0.0f), Cm(400.0f), Cm(-720.0f) };
static int s_shakeTime = SecToFrame(2);









CAttacker::CAttacker()
    : m_proc(&CAttacker::procNone), m_model(0x530006U), m_pos(s_startPos), m_velY(0.0f), m_rot(0.0f), m_timer(0)
{
    m_side = CRandom::randomMantissa() < 0.5 ? 0 : 1;
    m_model.setLayer(4);
    m_model.setShadow();
    m_model.setScale(1.1f);
    static Vec s_lightPos = { 0.0f, Cm(100.0f), Cm(-2000.0f) };
    Vec dir = s_startPos;
    PSVECSubtract(&dir, &s_lightPos, &dir);
    m_light_id = Hu3DLLightCreateV(m_model.id(), &dir, &s_lightPos, (GXColor *)&s_lightColor);
#line 50
    assert(m_light_id >= 0);
}

void CAttacker::procNone() {}

CAttacker::~CAttacker()
{
    Hu3DLLightKill(m_model.id(), m_light_id);
}

void CAttacker::on_update()
{
    (this->*m_proc)();
    CountDown(m_timer);
    m_rot.update();
    updateModel();
}

void CAttacker::on_start()
{
    setTimer(CRandom::frandom(SecToFrame(2), SecToFrame(10)));
    setProc(&CAttacker::procWait);
}

void CAttacker::procWait()
{
    if (CGameObject::GetUpdateMode() == 3) {
        setProc(&CAttacker::procNone);
    } else if (m_timer <= 0) {
        m_timer = s_shakeTime;
        setProc(&CAttacker::procShake);
    }
}

void CAttacker::procShake()
{
    if (CGameObject::GetUpdateMode() != 2) {
        m_pos.x = s_startPos.x;
        m_pos.y = s_startPos.y;
        m_pos.z = s_startPos.z;
        setProc(&CAttacker::procNone);
    } else {
        float t = (float)getTimer() / (float)s_shakeTime;
        float width = 10.0f;
        Vec ofs = { 0.0f, 0.0f, 0.0f };
        ofs.x = width * CRandom::frandom(-t, t);
        ofs.z = width * CRandom::frandom(-t, t);
        PSVECAdd(&s_startPos, &ofs, &m_pos);
        if (m_timer <= 0) {
            jump();
        }
    }
}

void CAttacker::procLean()
{
    updateLean();
    if (m_rot.m_count > m_rot.m_n) {
        CStage::getInstance()->shake();
        CStage::getInstance()->lean();
        setTimer(SecToFrame(0.5));
        setProc(&CAttacker::procLeanWait);
    }
}

void CAttacker::procLeanWait()
{
    if (m_timer <= 0) {
        m_rot.set(0.0f, SecToFrame(1.5));
        setProc(&CAttacker::procLeanBack);
    }
}

void CAttacker::procLeanBack()
{
    updateLean();
    if (m_rot.m_count > m_rot.m_n) {
        on_start();
    }
}

/* a turn by m_rot about the point */
inline void CAttacker::makeLeanMtx(Mtx mtx, const Vec &pivot)
{
    Mtx rot;
    MtxTrans(mtx, -pivot.x, -pivot.y, -pivot.z);
    MtxRotDeg(rot, 'z', m_rot.get());
    PSMTXConcat(rot, mtx, mtx);
    MtxTransApply(mtx, pivot.x, pivot.y, pivot.z);
}

/* turned about the foot on the side that it leans to */
void CAttacker::updateLean()
{
    float width = 110.0f;
    Vec pivot = s_startPos;
    pivot.x -= (double)width * Sign(m_rot);
    Mtx mtx;
    makeLeanMtx(mtx, pivot);
    PSMTXMultVec(mtx, &s_startPos, &m_pos);
}

void CAttacker::jump()
{
    m_velY = SpeedToFrame(800);
    setProc(&CAttacker::procJump);
}

void CAttacker::procJump()
{
    m_velY -= s_gravity;
    if (!(m_pos.y > s_startPos.y)) {
        CStage::getInstance()->shake();
        CStage::getInstance()->lean();
        PlaySound3D(1, 0x3AB, &m_pos);
        m_pos.y = s_startPos.y;
        m_velY = 0.0f;
        setTimer(SecToFrame(0.5));
        on_start();
    }
}

void CAttacker::updateModel()
{
    Vec rot = { 0.0f, 0.0f, 0.0f };
    rot.z = m_rot.get();
    m_pos.y += m_velY;
    m_model.setPos(&m_pos);
    m_model.setRot(&rot);
}

} // namespace m624
