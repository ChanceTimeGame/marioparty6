/* fish.cpp -- the fish. The file name is ours: retail has no Id string here.
 * This file uses math.h itself: sqrtf's two static constants open its .rodata (see game.h). They stay apart from
 * sound3d.cpp's in retail, so sqrtf has C++ linkage here, while atan2 has C linkage. */
#define M611DLL_MATH_H
extern "C" double atan2(double y, double x);
#include <math.h>
#include "REL/m611DLL/fish.h"
#include "REL/m611DLL/minigame.h"
#include "REL/m611DLL/camera_obj.h"
#include "REL/m611DLL/angle.h"
#include "REL/m611DLL/random.h"

namespace m611 {

TLinkList<CFish> CFish::list;

void CFishMan::GetRandomPos(Vec *pos)
{
    pos->x = 100.0f * (30.0f * (CRandom::randomMantissa() - 0.5f));
    pos->y = 0.0f;
    pos->z = 100.0f * (30.0f * (CRandom::randomMantissa() - 0.5f));
}

CFishMan::CFishMan(bool day)
    : m_model0(day ? 0x460012U : 0x460013U), m_model1(day ? 0x460014U : 0x460015U), m_model2(day ? 0x460016U : 0x460017U)
{
    HU3D_MODELID id = m_model0.id();
    Hu3DModelAttrSet(id, HU3D_ATTR_DISPOFF);
    id = m_model1.id();
    Hu3DModelAttrSet(id, HU3D_ATTR_DISPOFF);
    id = m_model2.id();
    Hu3DModelAttrSet(id, HU3D_ATTR_DISPOFF);
    for (int i = 0; i < NUMBEROF_SCHOOL; i++) {
        GetRandomPos(&m_target[i]);
        m_timer[i] = SecToFrameF(2.0f) + CRandom::randomMantissa() * SecToFrameF(3.0f);
    }
    for (int i = 0; i < FISH_MAX; i++) {
        Vec pos;
        pos.x = 3000.0 * (CRandom::randomMantissa() - 0.5);
        pos.y = -100.0 - i * 60;
        pos.z = 3000.0 * (CRandom::randomMantissa() - 0.5);
        new CFish(m_model0, &pos, 0);
    }
    for (int i = 0; i < FISH_MAX; i++) {
        Vec pos;
        pos.x = 3000.0 * (CRandom::randomMantissa() - 0.5);
        pos.y = -120.0 - i * 60;
        pos.z = 3000.0 * (CRandom::randomMantissa() - 0.5);
        new CFish(m_model1, &pos, 1);
    }
    for (int i = 0; i < FISH_MAX; i++) {
        Vec pos;
        pos.x = 3000.0 * (CRandom::randomMantissa() - 0.5);
        pos.y = -140.0 - i * 60;
        pos.z = 3000.0 * (CRandom::randomMantissa() - 0.5);
        new CFish(m_model2, &pos, 2);
    }
}

CFishMan::~CFishMan()
{
    CFish::Close();
}

void CFishMan::on_update()
{
    for (int i = 0; i < NUMBEROF_SCHOOL; i++) {
        if (--m_timer[i] < 0) {
            GetRandomPos(&m_target[i]);
            m_timer[i] = SecToFrameF(2.0f) + CRandom::randomMantissa() * SecToFrameF(3.0f);
        }
    }
    CFish::UpdateAll();
}

void CFishMan::on_new_mode(int mode)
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

CFish::CFish(CModel &model, Vec *pos, int no) : m_no(no), m_model(model), m_speed(1.0f), m_turn(0.0f)
{
    insertBack(&list);
    m_pos.x = pos->x;
    m_pos.y = pos->y;
    m_pos.z = pos->z;
    HU3D_MODELID id = m_model.id();
    float scale = 0.3f + 0.3f * CRandom::randomMantissa();
    Hu3DModelScaleSet(id, scale, scale, scale);
    Hu3DModelAttrReset(id, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrReset(id, HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrSet(id, HU3D_MOTATTR_LOOP);
    Hu3DMotionTimeSet(id, 2.0f);
    Hu3DModelLayerSet(id, 0);
    Hu3DModelCameraSet(id, 1);
    m_rotY = 360.0f * CRandom::randomMantissa() - 180.0f;
    m_model.setPos(&m_pos);
    setTarget();
    setProc(&CFish::procSwim);
}

void CFish::Close()
{
    while (!list.isEmpty()) {
        delete list.last();
    }
}

void CFish::UpdateAll()
{
    TLinkList<CFish>::exec(&list, Update);
    CFish *fish = list.begin();
    if (fish != list.end()) {
        fish->unlink();
        fish->insertBack(&list);
    }
}

void CFish::Update(CFish *fish)
{
    (fish->*fish->m_proc)();
    fish->updateModel();
}

void CFish::updateModel()
{
    Vec rot;
    SetVec(&rot, 0.0f, m_rotY, 0.0f);
    m_model.setRot(&rot);
    m_model.setPos(&m_pos);
}

void CFish::setTarget()
{
    m_timer = SecToFrameF(1.0f) + CRandom::randomMantissa() * SecToFrameF(2.0f);
    CFishMan::GetTarget(&m_target, m_no);
    float base = 1.0f;
    m_targetTurn = 0.2 * base + base * CRandom::randomMantissa();
    m_targetSpeed = 0.5f + CRandom::randomMantissa();
}

void CFish::procSwim()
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

void CFish::move()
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
    m_pos.y += dir.y;
    m_pos.z += dir.z;
}

} // namespace m611
