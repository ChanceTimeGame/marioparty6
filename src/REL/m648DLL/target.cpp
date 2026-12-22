/* this file alone uses math.h itself (its sqrtf constants open .rodata); see game.h */
#define M648DLL_MATH_H
#include <math.h>
#include "REL/m648DLL/target.h"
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

TLinkList<CTarget> CTarget::list;

static inline void ModelDispOn(HU3D_MODELID id)
{
    Hu3DModelAttrReset(id, HU3D_ATTR_DISPOFF);
}

static inline void ModelDispOff(HU3D_MODELID id)
{
    Hu3DModelAttrSet(id, HU3D_ATTR_DISPOFF);
}

CTargetMan::CTargetMan() {}

CTargetMan::~CTargetMan()
{
    CTarget::Close();
}

void CTargetMan::on_update()
{
    CTarget::UpdateAll();
}

void CTargetMan::on_new_mode(int mode)
{
    m_execFlags &= ~(1 << mode);
    switch (mode) {
        case 0:
        case 1:
            break;
        case 2:
            CTarget::StartAll();
            break;
        case 3:
        case 4:
            break;
    }
}

CTarget::CTarget(Vec *pos)
    : m_model(0x6B0005U), m_shadowModel(0x6B0006U), m_finishF(false), m_readyF(false), m_rot(0.0f), m_frame(0)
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

CTarget::~CTarget() {}

void CTarget::StartAll()
{
    CTarget *target = list.begin();
    CLinkNode *end = list.end();
    while (target != end) {
        target->start();
        target = target->next();
    }
}

void CTarget::Close()
{
    while (!list.isEmpty()) {
        delete list.last();
    }
}

void CTarget::UpdateAll()
{
    TLinkList<CTarget>::exec(&list, Update);
}

void CTarget::dispOn()
{
    ModelDispOn(m_model);
}

void CTarget::Update(CTarget *target)
{
    (target->*target->m_proc)();
    target->updateModel();
    target->m_frame++;
}

void CTarget::updateModel()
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

void CTarget::start()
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
    setProc(&CTarget::procAppear);
}

void CTarget::hit(bool finish)
{
    m_finishF = finish;
    m_readyF = false;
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
    new CStar(&m_pos);
    setProc(&CTarget::procHit);
}

void CTarget::miss()
{
    m_readyF = false;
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
    setProc(&CTarget::procMiss);
}

void CTarget::procAppear()
{
    if ((m_tpLvl += 0.13333334f) > 1.0f) {
        m_tpLvl = 1.0f;
        m_readyF = true;
    }
}

void CTarget::procHit()
{
    m_vel.y -= GRAVITY;
    VECAdd(&m_pos, &m_vel, &m_pos);
    if (m_pos.z > m_cameraZ - 20.0f) {
        m_tpLvl = 0.0f;
        if (!m_finishF) {
            start();
        } else {
            setProc(&CTarget::procEnd);
        }
        HuAudFXStop(m_seNo);
    } else {
        HuAudFXEmiterUpDate(m_seNo, &m_pos);
    }
    m_rot += 20.0f;
    m_hitFrame++;
    if ((m_hitFrame & 3) == 0) {
        new CRing(&m_pos);
    }
}

void CTarget::procEnd()
{
    ModelDispOff(m_model);
}

void CTarget::procMiss()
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
