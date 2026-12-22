#include "REL/m648DLL/camera_obj.h"
#include "REL/m648DLL/player.h"

namespace m648 {

static const CCameraView s_debugView = { { 0.0f, 2998.029f, 2868.291f }, { -0.40940636f, 0.0f, -0.0f, 0.9123522f } };

/* the position and the unit view direction of camera 1 */
void CCameraObj::GetPosDir(Vec *pos, Vec *dir)
{
    Vec up, target;
    Hu3DCameraPosGet(1, pos, &up, &target);
    PSVECSubtract(&target, pos, dir);
    PSVECNormalize(dir, dir);
}

CCameraObj::CCameraObj() : m_proc(&CCameraObj::procIdle), m_target(0), m_cameraModel(-1), m_listenerF(false)
{
    Hu3DCameraCreate(1);
    Hu3DBGColorSet(0, 0, 0);
}

CCameraObj::~CCameraObj()
{
    if (m_listenerF) {
        HuAudFXListnerKill();
    }
}

void CCameraObj::procIntro()
{
    if (m_cameraModel != -1) {
        m_camera.getPos(1);
        if (Hu3DMotionEndCheck(m_cameraModel)) {
            CPlayer::StartAll();
            m_wait = 120;
            setProc(&CCameraObj::procWait);
        }
    }
}

void CCameraObj::procWait()
{
    if (--m_wait < 0) {
        setProc(&CCameraObj::procIdle);
        m_execFlags &= ~1;
    }
}

void CCameraObj::procIdle()
{
    m_camera.setPos(1);
}

void CCameraObj::procPlay()
{
    m_camera.setPos(1);
}

void CCameraObj::procWinner()
{
    if (++m_frame < 90.0f) {
        return;
    }
    static const Vec eyeOfs = { 0.0f, 300.0f, 600.0f };
    static const Vec targetOfs = { 0.0f, 200.0f, 0.0f };
    Vec *pos = &m_target->m_pos;
    CCamera camera;
    PSVECAdd(pos, &eyeOfs, &camera.m_pos);
    PSVECAdd(pos, &targetOfs, &camera.m_target);
    camera.m_up.x = 0.0f;
    camera.m_up.y = 1.0f;
    camera.m_up.z = 0.0f;
    CCameraView from;
    CCameraView to;
    m_camera.getView(&from);
    camera.getView(&to);
    m_camera.lerpView(&from, &to, 0.05f);
    m_camera.setPos(1);
}

void CCameraObj::startWinnerZoom(CPlayer *player)
{
    m_frame = 0;
    m_target = player;
    setProc(&CCameraObj::procWinner);
}

template <class T>
inline T Abs(T x)
{
    return x < 0 ? -x : x;
}

void CCameraObj::on_new_mode(int mode)
{
    switch (mode) {
        case 0: {
            startMotion();
            Vec pos, dir;
            GetPosDir(&pos, &dir);
            HuAudFXListnerSet(&pos, &dir, 1500.0f + Abs(pos.z), 1000.0f);
            m_listenerF = true;
            setProc(&CCameraObj::procIntro);
            break;
        }
        case 1:
            killMotion();
            m_execFlags &= ~(1 << mode);
            break;
        case 2:
            setProc(&CCameraObj::procPlay);
            m_execFlags &= ~(1 << mode);
            break;
        case 3:
            m_execFlags &= ~(1 << mode);
            break;
        case 4:
            m_execFlags &= ~(1 << mode);
            break;
    }
}

void CCameraObj::on_update()
{
    if (m_proc) {
        (this->*m_proc)();
    }
    if (m_listenerF) {
        Vec pos, dir;
        GetPosDir(&pos, &dir);
        HuAudFXListnerUpdate(&pos, &dir);
    }
}

void CCameraObj::startMotion()
{
    HU3D_MOTIONID motion = Hu3DMotionCreate(HuDataSelHeapReadNum(0x6B0004, HU_MEMNUM_OVL, HEAP_MODEL));
    m_cameraModel = Hu3DModelCameraCreate((int)motion, 1);
    Hu3DCameraMotionStart(m_cameraModel, 1);
}

void CCameraObj::killMotion()
{
    Hu3DModelKill(m_cameraModel);
    m_cameraModel = -1;
}

} // namespace m648
