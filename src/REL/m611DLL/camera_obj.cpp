#include "REL/m611DLL/camera_obj.h"
#include "REL/m611DLL/camera_ut0.h"
#include "REL/m611DLL/ctrl_point.h"
#include "REL/m611DLL/player.h"
#include <vector>

extern "C" {
#include "game/hsfex.h"
}

namespace m611 {

static const CCameraView s_debugView = { { 0.0f, 2998.029f, 2868.291f }, { -0.40940636f, 0.0f, -0.0f, 0.9123522f } };

CCameraObj::CCameraObj() : m_proc(&CCameraObj::procFollow), m_target(0), m_cameraModel(-1)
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
            setProc(&CCameraObj::procFollow);
            m_execFlags &= ~1;
        }
    }
}

static inline void CopyPos(Vec *dst, const Vec &src)
{
    dst->x = src.x;
    dst->y = src.y;
    dst->z = src.z;
}

/* a sphere, laid out like the start of a CCtrlPoint (x, y, z, w): all that FitCamera reads */
class CSphere {
public:
    void setPos(const Vec &pos)
    {
        Vec *dst = &m_pos;
        CopyPos(dst, pos);
    }
    void setRadius(float radius) { m_radius = radius; }

    Vec m_pos;      /* 0x0 */
    float m_radius; /* 0xC */
};

void CCameraObj::fitCamera()
{
    CCameraFrame frame;
    std::vector<CCtrlPoint *> points;
    CSphere sphere[4];
    Vec pos[4];
    CPlayer::GetAllPos(pos);
    for (int i = 0; i < 4; i++) {
        CSphere *point = &sphere[i];
        point->setPos(pos[i]);
        point->setRadius(500.0f);
        points.push_back((CCtrlPoint *&)point);
    }
    FitCamera(&m_camera, frame, points);
}

void CCameraObj::procFollow()
{
    CCameraView from;
    CCameraView to;
    m_camera.getView(&from);
    fitCamera();
    m_camera.getView(&to);
    m_camera.lerpView(&from, &to, 0.05f);
    m_camera.setPos(1);
}

void CCameraObj::procPlay()
{
    fitCamera();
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
    HU3D_MOTIONID motion = Hu3DMotionCreate(HuDataSelHeapReadNum(0x460005, HU_MEMNUM_OVL, HEAP_MODEL));
    m_cameraModel = Hu3DModelCameraCreate((int)motion, 1);
    Hu3DCameraMotionStart(m_cameraModel, 1);
}

void CCameraObj::killMotion()
{
    Hu3DModelKill(m_cameraModel);
    m_cameraModel = -1;
}

static inline int Clamp(int value, int lo, int hi)
{
    if (value < lo) {
        return lo;
    }
    if (value > hi) {
        return hi;
    }
    return value;
}

s16 CCameraObj::GetSePan(Vec *pos)
{
    Vec screen;
    Hu3D3Dto2D(pos, 1, &screen);
    screen.x *= 0.055555556f;
    return Clamp(48.0f + screen.x, 0, 127);
}

s16 CCameraObj::GetSeVol(Vec *pos)
{
    Vec cameraPos, up, target, dir;
    Hu3DCameraPosGet(1, &cameraPos, &up, &target);
    PSVECSubtract(pos, &cameraPos, &dir);
    double dist = sqrt(dir.z * dir.z + (dir.x * dir.x + dir.y * dir.y)) / 100.0;
    float weight = (dist - 14.0) / 11.0;
    s16 vol = 127.0f - 32.0f * weight;
    return Clamp(vol, 96, 127);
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

} // namespace m611
