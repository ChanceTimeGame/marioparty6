/* bird.cpp -- the birds. The file name is ours: retail has no Id string here. */
#include "REL/m611DLL/minigame.h"
#include "REL/m611DLL/bird.h"
#include "REL/m611DLL/angle.h"
#include "REL/m611DLL/random.h"

namespace m611 {

TLinkList<CBird> CBird::list;

void CBirdMan::GetRandomPos(Vec *pos)
{
    pos->x = 100.0f * (30.0f * (CRandom::randomMantissa() - 0.5f));
    pos->y = 0.0f;
    pos->z = 100.0f * (30.0f * (CRandom::randomMantissa() - 0.5f));
}

CBirdMan::CBirdMan() : m_model(0x460018U)
{
    HU3D_MODELID id = m_model.id();
    Hu3DModelAttrSet(id, HU3D_ATTR_DISPOFF);
    for (int i = 0; i < BIRD_MAX; i++) {
        Vec pos;
        pos.x = 3000.0 * (CRandom::randomMantissa() - 0.5);
        pos.y = 700 + i * 80;
        pos.z = 3000.0 * (CRandom::randomMantissa() - 0.5);
        new CBird(m_model, &pos);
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

CBird::CBird(CModel &model, Vec *pos) : m_pos(*pos), m_model(model), m_speed(1.0f), m_unk40(0), m_turn(0.0f)
{
    insertBack(&list);
    HU3D_MODELID id = m_model.id();
    float scale = 0.15f;
    Hu3DModelScaleSet(id, scale, scale, scale);
    Hu3DModelAttrReset(id, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrReset(id, HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrSet(id, HU3D_MOTATTR_LOOP);
    Hu3DMotionTimeSet(id, 0.0f);
    Hu3DModelLayerSet(id, 4);
    Hu3DModelCameraSet(id, 1);
    m_rotY = 360.0f * CRandom::randomMantissa() - 180.0f;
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
    m_target.x = 100.0f * (30.0f * (CRandom::randomMantissa() - 0.5f));
    m_target.z = 100.0f * (30.0f * (CRandom::randomMantissa() - 0.5f));
    m_target.y = 0.0f;
    float base = 1.0f;
    m_targetTurn = 0.1 * base + base * CRandom::randomMantissa();
    m_targetSpeed = 1.5f + CRandom::randomMantissa();
}

void CBird::procFly()
{
    if (--m_timer < 0) {
        setTarget();
    }
    m_speed += 0.05f * (m_targetSpeed - m_speed);
    m_turn += 0.05f * (m_targetTurn - m_turn);
    float angle = RAD_TO_DEG(atan2(m_target.x - m_pos.x, m_target.z - m_pos.z));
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
    vel.z = 400.0f * m_speed / second;
    MTXRotRad(m, 'y', 0.017453292f * m_rotY);
    MTXMultVec(m, &vel, &dir);
    m_pos.x += dir.x;
    m_pos.z += dir.z;
}

} // namespace m611
