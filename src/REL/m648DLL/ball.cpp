/* this file alone uses math.h itself (its sqrtf constants open .rodata); see game.h */
#define M648DLL_MATH_H
#include <math.h>
#include "REL/m648DLL/ball.h"
#include "REL/m648DLL/minigame.h"
#include "REL/m648DLL/camera_obj.h"
#include "REL/m648DLL/effect.h"
#include "REL/m648DLL/score.h"
#include "REL/m648DLL/angle.h"
#include "REL/m648DLL/random.h"
#include "REL/m648DLL/sound3d.h"

namespace m648 {

/* 980.665 cm/s^2 at 60 frames a second */
#define GRAVITY (980.665 / 60.0 / 60.0)

TLinkList<CBall> CBall::list;

static inline void ModelDispOn(HU3D_MODELID id)
{
    Hu3DModelAttrReset(id, HU3D_ATTR_DISPOFF);
}

static inline void ModelDispOff(HU3D_MODELID id)
{
    Hu3DModelAttrSet(id, HU3D_ATTR_DISPOFF);
}

CBallMan::CBallMan() {}

CBallMan::~CBallMan()
{
    CBall::Close();
}

void CBallMan::on_update()
{
    CBall::UpdateAll();
}

void CBallMan::on_new_mode(int mode)
{
    m_execFlags &= ~(1 << mode);
    switch (mode) {
        case 0:
        case 1:
            break;
        case 2:
            CBall::StartAll();
            break;
        case 3:
        case 4:
            break;
    }
}

CBall::CBall(const Vec *pos)
    : m_model(0x6B0005U), m_shadowModel(0x6B0006U), m_last(false), m_ready(false), m_rot(0.0f), m_frame(0)
{
    insertBack(&list);
    m_startPos.x = pos->x;
    m_startPos.y = pos->y;
    m_startPos.z = pos->z;
    m_tpLvl = 0.0f;
    HU3D_MODELID id = m_model.id();
    Hu3DModelLayerSet(id, 4);
    Hu3DModelCameraSet(id, 1);
    Hu3DModelAttrSet(id, HU3D_ATTR_DISPOFF);
    Hu3DModelShadowSet(id);
    Hu3DModelShadowDispOn(id);
    id = m_shadowModel.id();
    Hu3DModelLayerSet(id, 4);
    Hu3DModelCameraSet(id, 1);
    Hu3DModelAttrReset(id, HU3D_ATTR_DISPOFF);
    start();
}

CBall::~CBall() {}

void CBall::StartAll()
{
    CBall *ball = list.begin();
    CLinkNode *end = list.end();
    while (ball != end) {
        ball->start();
        ball = ball->next();
    }
}

void CBall::Close()
{
    while (!list.isEmpty()) {
        delete list.last();
    }
}

void CBall::UpdateAll()
{
    TLinkList<CBall>::exec(&list, Update);
}

void CBall::dispOn()
{
    ModelDispOn(m_model);
}

void CBall::Update(CBall *ball)
{
    (ball->*ball->m_proc)();
    ball->updateModel();
    ball->m_frame++;
}

void CBall::updateModel()
{
    if (m_rot > 180.0f) {
        m_rot -= 360.0f;
    }
    Vec rot;
    SetVec(&rot, m_rot, 0.0f, 0.0f);
    m_model.setPos(&m_pos);
    m_model.setRot(&rot);
    m_model.setTPLvl(m_tpLvl);
    m_shadowModel.setPos(&m_shadowPos);
}

void CBall::start()
{
    m_pos.x = m_startPos.x;
    m_pos.y = m_startPos.y;
    m_pos.z = m_startPos.z;
    m_shadowPos.x = m_startPos.x;
    m_shadowPos.y = m_startPos.y;
    m_shadowPos.z = m_startPos.z;
    m_pos.y += 7.0f;
    HU3D_MODELID id = m_model.id();
    Hu3DModelAttrReset(id, HU3D_ATTR_DISPOFF);
    setProc(&CBall::procAppear);
}

void CBall::hit(bool last)
{
    m_last = last;
    m_ready = false;
    Vec pos;
    Vec up;
    Vec target;
    Hu3DCameraPosGet(1, &pos, &up, &target);
    m_cameraZ = pos.z;
    VECSubtract(&pos, &m_pos, &m_vel);
    VECScale(&m_vel, &m_vel, 0.03f);
    m_vel.y += GRAVITY * 20.0;
    m_hitFrame = 0;
    m_seNo = HuAudFXEmiterPlay(0x7DE, &m_pos);
    PlaySound3D(1, 0x7DD, &m_pos);
    new CHitEffect(&m_pos);
    setProc(&CBall::procHit);
}

void CBall::miss()
{
    m_ready = false;
    Vec pos;
    Vec up;
    Vec target;
    Hu3DCameraPosGet(1, &pos, &up, &target);
    m_cameraZ = pos.z;
    m_vel.x = 3.0f * (CRandom::randomMantissa() - 0.5f);
    m_vel.y = GRAVITY * 15.0;
    m_vel.z = 100.0f / 60.0f;
    m_timer = 120;
    PlaySound3D(1, 0x7DF, &m_pos);
    setProc(&CBall::procMiss);
}

void CBall::procAppear()
{
    if ((m_tpLvl += 0.13333334f) > 1.0f) {
        m_tpLvl = 1.0f;
        m_ready = true;
    }
}

void CBall::procHit()
{
    m_vel.y -= GRAVITY;
    VECAdd(&m_pos, &m_vel, &m_pos);
    if (m_pos.z > m_cameraZ - 20.0f) {
        m_tpLvl = 0.0f;
        if (!m_last) {
            start();
        } else {
            setProc(&CBall::procEnd);
        }
        HuAudFXStop(m_seNo);
    } else {
        HuAudFXEmiterUpDate(m_seNo, &m_pos);
    }
    m_rot += 20.0f;
    m_hitFrame++;
    if ((m_hitFrame & 3) == 0) {
        new CBallEffect(&m_pos);
    }
}

void CBall::procEnd()
{
    ModelDispOff(m_model);
}

void CBall::procMiss()
{
    m_vel.y -= GRAVITY;
    VECAdd(&m_pos, &m_vel, &m_pos);
    if (m_vel.y < 0.0f && m_pos.y < 3.0f) {
        m_pos.y = 3.0f;
        m_vel.y *= -0.8;
    }
    if (--m_timer < 0) {
        start();
    } else {
        float timer = m_timer;
        m_tpLvl = 0.05f * timer;
        if (m_tpLvl > 1.0f) {
            m_tpLvl = 1.0f;
        }
    }
    m_rot += 10.0f;
}

} // namespace m648
