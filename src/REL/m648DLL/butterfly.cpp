#include "REL/m648DLL/minigame.h"
#include "REL/m648DLL/butterfly.h"
#include "REL/m648DLL/angle.h"
#include "REL/m648DLL/random.h"

namespace m648 {

TLinkList<CButterfly> CButterfly::list;


void CButterfly::GetRandomPos(Vec *pos, int no)
{
    float angle = 40.0f + (no * 10 + 30.0f * CRandom::randomMantissa() - 180.0f);
    float r = 1200.0f + 600.0f * CRandom::randomMantissa();
    pos->x = r * cos(DEG_TO_RAD(angle));
    pos->z = r * sin(DEG_TO_RAD(angle));
    pos->y = 50.0f + 200.0f * CRandom::randomMantissa();
}

CButterflyMan::CButterflyMan() : m_model0(0x6B000EU), m_model1(0x6B000FU), m_model2(0x6B0010U)
{
    HU3D_MODELID id = m_model0.id();
    Hu3DModelAttrSet(id, HU3D_ATTR_DISPOFF);
    id = m_model1.id();
    Hu3DModelAttrSet(id, HU3D_ATTR_DISPOFF);
    id = m_model2.id();
    Hu3DModelAttrSet(id, HU3D_ATTR_DISPOFF);
    int table[9] = { 0, 0, 0, 1, 1, 1, 2, 2, 2 };
    for (int i = 0; i < 9; i++) {
        int j = ((CRandom::irandom() & 0xFFFF) * 9) >> 16;
        int a = table[i];
        int b = table[j];
        table[i] = b;
        table[j] = a;
    }
    for (int i = 0; i < 8; i++) {
        int no = i & 7;
        int type = table[i];
        switch (type) {
            case 0:
                new CButterfly(m_model0, no);
                break;
            case 1:
                new CButterfly(m_model1, no);
                break;
            case 2:
                new CButterfly(m_model2, no);
                break;
        }
    }
}

CButterflyMan::~CButterflyMan()
{
    CButterfly::Close();
}

void CButterflyMan::on_update()
{
    CButterfly::UpdateAll();
}

void CButterflyMan::on_new_mode(int mode)
{
    m_execFlags &= ~(1 << mode);
    switch (mode) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
            break;
    }
}

CButterfly::CButterfly(CModel &model, int no) : m_no(no), m_model(model), m_speed(1.0f), m_turn(0.0f)
{
    insertBack(&list);
    GetRandomPos(&m_pos, m_no);
    HU3D_MODELID id = m_model.id();
    Hu3DModelAttrReset(id, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrReset(id, HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrSet(id, HU3D_MOTATTR_LOOP);
    Hu3DMotionTimeSet(id, CRandom::randomMantissa() * Hu3DMotionMaxTimeGet(id));
    Hu3DModelLayerSet(id, 2);
    Hu3DModelCameraSet(id, 1);
    m_rotY = 360.0f * CRandom::randomMantissa() - 180.0f;
    m_model.setPos(&m_pos);
    setTarget();
    setProc(&CButterfly::procFly);
}

void CButterfly::Close()
{
    while (!list.isEmpty()) {
        delete list.last();
    }
}

void CButterfly::UpdateAll()
{
    TLinkList<CButterfly>::exec(&list, Update);
    CButterfly *butterfly = list.begin();
    if (butterfly != list.end()) {
        butterfly->unlink();
        butterfly->insertBack(&list);
    }
}

void CButterfly::Update(CButterfly *butterfly)
{
    (butterfly->*butterfly->m_proc)();
    butterfly->updateModel();
}

void CButterfly::updateModel()
{
    Vec rot;
    SetVec(&rot, 0.0f, m_rotY, 0.0f);
    m_model.setRot(&rot);
    m_model.setPos(&m_pos);
}

void CButterfly::setTarget()
{
    m_timer = SecToFrameF(1.0f) + CRandom::randomMantissa() * SecToFrameF(2.0f);
    GetRandomPos(&m_target, m_no);
    float base = 1.0f;
    m_targetTurn = 0.2 * base + base * CRandom::randomMantissa();
    m_targetSpeed = 0.5f + CRandom::randomMantissa();
}

void CButterfly::procFly()
{
    if (--m_timer < 0) {
        setTarget();
    }
    m_speed += 0.05f * (m_targetSpeed - m_speed);
    m_turn += 0.05f * (m_targetTurn - m_turn);
    float angle;
    if (fabs(m_target.x - m_pos.x) < 0.1 && fabs(m_target.z - m_pos.z) < 0.1) {
        angle = m_rotY;
    } else {
        angle = RAD_TO_DEG(atan2(m_target.x - m_pos.x, m_target.z - m_pos.z));
    }
    m_rotY += SubAngleMax(angle, m_rotY, m_turn);
    move();
}

void CButterfly::move()
{
    static double second = SecToFrameD(1.0);
    Vec vel;
    Vec dir;
    Mtx m;
    vel.x = 0.0f;
    vel.y = 0.0f;
    vel.z = 100.0f * m_speed / second;
    MTXRotRad(m, 'y', 0.017453292f * m_rotY);
    MTXMultVec(m, &vel, &dir);
    dir.y = 0.01f * (m_target.y - m_pos.y);
    m_pos.x += dir.x;
    m_pos.y += dir.y;
    m_pos.z += dir.z;
}

TLinkList<CBird> CBird::list;

void CBird::GetRandomPos(Vec *pos, int no)
{
    float angle = 40.0f + (no * 10 + 30.0f * CRandom::randomMantissa() - 180.0f);
    float r = 1200.0f + 600.0f * CRandom::randomMantissa();
    pos->x = r * cos(DEG_TO_RAD(angle));
    pos->z = r * sin(DEG_TO_RAD(angle));
    pos->y = 50.0f + 400.0f * CRandom::randomMantissa();
}

CBirdMan::CBirdMan() : m_model(0x6B0011U)
{
    HU3D_MODELID id = m_model.id();
    Hu3DModelAttrSet(id, HU3D_ATTR_DISPOFF);
    for (int i = 0; i < 16; i++) {
        int no = i & 7;
        new CBird(m_model, no);
    }
}

CBirdMan::~CBirdMan()
{
    CBird::Close();
}

void CBirdMan::on_update()
{
    CBird::UpdateAll();
}

void CBirdMan::on_new_mode(int mode)
{
    m_execFlags &= ~(1 << mode);
    switch (mode) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
            break;
    }
}

CBird::CBird(CModel &model, int no) : m_no(no), m_model(model), m_speed(1.0f), m_turn(0.0f)
{
    insertBack(&list);
    GetRandomPos(&m_pos, m_no);
    HU3D_MODELID id = m_model.id();
    Hu3DModelAttrReset(id, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrReset(id, HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrSet(id, HU3D_MOTATTR_LOOP);
    Hu3DMotionTimeSet(id, CRandom::randomMantissa() * Hu3DMotionMaxTimeGet(id));
    Hu3DModelLayerSet(id, 2);
    Hu3DModelCameraSet(id, 1);
    m_rotY = 360.0f * CRandom::randomMantissa() - 180.0f;
    m_model.setPos(&m_pos);
    setTarget();
    setProc(&CBird::procFly);
}

void CBird::Close()
{
    while (!list.isEmpty()) {
        delete list.last();
    }
}

void CBird::UpdateAll()
{
    TLinkList<CBird>::exec(&list, Update);
    CBird *bird = list.begin();
    if (bird != list.end()) {
        bird->unlink();
        bird->insertBack(&list);
    }
}

void CBird::Update(CBird *bird)
{
    (bird->*bird->m_proc)();
    bird->updateModel();
}

void CBird::updateModel()
{
    Vec rot;
    SetVec(&rot, 0.0f, m_rotY, 0.0f);
    m_model.setRot(&rot);
    m_model.setPos(&m_pos);
}

void CBird::setTarget()
{
    m_timer = SecToFrameF(1.0f) + CRandom::randomMantissa() * SecToFrameF(2.0f);
    GetRandomPos(&m_target, m_no);
    float base = 2.0f;
    m_targetTurn = 0.2 * base + base * CRandom::randomMantissa();
    m_targetSpeed = 0.5f + 3.0f * CRandom::randomMantissa();
}

void CBird::procFly()
{
    if (--m_timer < 0) {
        setTarget();
    }
    m_speed += 0.05f * (m_targetSpeed - m_speed);
    m_turn += 0.05f * (m_targetTurn - m_turn);
    float angle;
    if (fabs(m_target.x - m_pos.x) < 0.1 && fabs(m_target.z - m_pos.z) < 0.1) {
        angle = m_rotY;
    } else {
        angle = RAD_TO_DEG(atan2(m_target.x - m_pos.x, m_target.z - m_pos.z));
    }
    m_rotY += SubAngleMax(angle, m_rotY, m_turn);
    move();
}

void CBird::move()
{
    static double second = SecToFrameD(1.0);
    Vec vel;
    Vec dir;
    Mtx m;
    vel.x = 0.0f;
    vel.y = 0.0f;
    vel.z = 100.0f * m_speed / second;
    MTXRotRad(m, 'y', 0.017453292f * m_rotY);
    MTXMultVec(m, &vel, &dir);
    dir.y = 0.01f * (m_target.y - m_pos.y);
    m_pos.x += dir.x;
    m_pos.y += dir.y;
    m_pos.z += dir.z;
}

} // namespace m648
