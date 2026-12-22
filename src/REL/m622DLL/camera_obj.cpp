#include "REL/m622DLL/camera_obj.h"
#include "REL/m622DLL/player.h"

extern "C" {
#include "game/hsfex.h"
}

namespace m622 {

static const CCameraView s_debugView = { { -90.550957f, 1898.2443f, 12093.716f }, { -0.087461203f, 0.0f, -0.0f, 0.99616796f } };

CCameraObj::CCameraObj() : m_proc(&CCameraObj::procIdle), m_target(0), m_cameraModel(-1)
{
    Hu3DCameraCreate(1);
    Hu3DBGColorSet(0, 0, 0);
    m_debugCamera.setView(&s_debugView);
}

CCameraObj::~CCameraObj() {}

void CCameraObj::procIntro()
{
    if (m_cameraModel != -1) {
        m_camera.getPos(1);
        if (Hu3DMotionEndCheck(m_cameraModel)) {
            setProc(&CCameraObj::procIdle);
            m_execFlags &= ~1;
        }
    }
}

void CCameraObj::procNull() {}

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
    static const Vec eyeOfs = { 0.0f, 900.0f, 700.0f };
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

void CCameraObj::on_new_mode(int mode)
{
    switch (mode) {
        case 0:
            startMotion();
            setProc(&CCameraObj::procIntro);
            break;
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
    m_debugCamera.update(0, 1);
}

void CCameraObj::startMotion()
{
    HU3D_MOTIONID motion = Hu3DMotionCreate(HuDataSelHeapReadNum(0x510003, HU_MEMNUM_OVL, HEAP_MODEL));
    m_cameraModel = Hu3DModelCameraCreate((int)motion, 1);
    Hu3DCameraMotionStart(m_cameraModel, 1);
}

void CCameraObj::killMotion()
{
    Hu3DModelKill(m_cameraModel);
    m_cameraModel = -1;
}

s16 CCameraObj::GetSePan(Vec *pos)
{
    Vec screen;
    Hu3D3Dto2D(pos, 1, &screen);
    screen.x *= 0.055555556f;
    int result;
    int pan = 48.0f + screen.x;
    if (pan < 0) {
        result = 0;
    } else if (pan > 127) {
        result = 127;
    } else {
        result = pan;
    }
    return result;
}

s16 CCameraObj::GetSeVol(Vec *pos)
{
    Vec cameraPos, up, target, dir;
    Hu3DCameraPosGet(1, &cameraPos, &up, &target);
    PSVECSubtract(pos, &cameraPos, &dir);
    double dist = sqrt(dir.z * dir.z + (dir.x * dir.x + dir.y * dir.y)) / 100.0;
    float weight = (dist - 14.0) / 11.0;
    s16 vol = 127.0f - 32.0f * weight;
    int result;
    if (vol < 96) {
        result = 96;
    } else if (vol > 127) {
        result = 127;
    } else {
        result = vol;
    }
    return result;
}

void CCameraObj::PlaySe(Vec *pos, int seNo)
{
    float t = 9.0f + pos->z / 100.0f;
    if (t < 0.0f) {
        t = 0.0f;
    }
    if (t > 18.0f) {
        t = 18.0f;
    }
    int vol = 96.0 + 31.0 * t / 18.0;
    HuAudFXPlayVolPan(seNo, vol, GetSePan(pos));
}

} // namespace m622
