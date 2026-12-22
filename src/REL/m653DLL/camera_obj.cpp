/* camera_obj.cpp -- the game camera. This file includes math.h itself: sqrtf's two static constants open its .rodata
 * (see game.h). They stay apart from sound3d.cpp's in retail, so sqrtf has C++ linkage here. */
#define M653DLL_MATH_H
#include <math.h>
#include "REL/m653DLL/camera_obj.h"
#include "REL/m653DLL/random.h"
#include "REL/m653DLL/sec.h"

namespace m653 {

static inline void VecSet(Vec *v, double x, double y, double z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

CCameraObj::CCameraObj() : CGameObj(0x8000), m_shake(0)
{
    Hu3DCameraCreate(1);
    listen(0);
    m_motModel = -1;
    createMotion();
    setProc(&CCameraObj::procIntro);
}

void CCameraObj::on_update()
{
    (this->*m_proc)();
    if (!m_debugCamera.m_flag80) {
        float width = UpdateLerp(m_shake);
        if (width > 0.0f) {
            static CCamera s_camera;

            s_camera = m_camera;
            Vec ofs;
            VecSet(&ofs, CRandom::frandom(-width, width), CRandom::frandom(-width, width),
                   CRandom::frandom(-width, width));
            s_camera.applyOffsetLocal(&ofs);
            s_camera.setPos(1);
        }
    }
    m_debugCamera.update(0, 1);
}

void CCameraObj::on_event(const CEvent *event)
{
    switch (event->type) {
        case 0:
            m_shake.set(25.0f, 0);
            m_shake.set(0.0f, SecToFrame(2));
            break;
        case 1:
            printf("EVENT_ENV_RESULT_CAM\n");
            setProc(&CCameraObj::procResult);
            break;
    }
}

void CCameraObj::procIntro()
{
    m_camera.getPos(1);
    m_debugCamera.getPos(1);
    if (Hu3DMotionEndCheck(m_motModel)) {
        setProc(&CCameraObj::procGame);
        killMotion();
        return;
    }
}

void CCameraObj::procGame() {}

/* after the finish */
static const CCameraView s_view = {
    { 0.0f, 914.58264f, 1521.375f }, { -0.24166475f, 0.0f, -0.0f, 0.97035986f }
};

void CCameraObj::procResult()
{
    m_camera.setView(&s_view);
    m_camera.setPos(1);
}

void CCameraObj::createMotion()
{
    HU3D_MOTIONID motion = Hu3DMotionCreate(HuDataSelHeapReadNum(0x700006, HU_MEMNUM_OVL, HEAP_MODEL));

    m_motion = (int)motion;
    m_motModel = Hu3DModelCameraCreate((int)motion, 1);
    Hu3DCameraMotionStart(m_motModel, 1);
    Hu3DModelLayerSet(m_motModel, 0);
}

void CCameraObj::killMotion()
{
    if (m_motModel != -1) {
        Hu3DModelKill(m_motModel);
        m_motModel = -1;
    }
}

CCameraObj::~CCameraObj() {}

} // namespace m653
