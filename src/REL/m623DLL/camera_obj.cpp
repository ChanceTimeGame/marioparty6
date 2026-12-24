/* camera_obj.cpp -- the views of the two sides. The file name is ours: retail has no Id string here. */
#include "REL/m623DLL/lerp.h"
#include "REL/m623DLL/util.h"
#include "REL/m623DLL/camera_man.h"
#include "REL/m623DLL/camera_obj.h"
#include "REL/m623DLL/camera_ut0.h"
#include "REL/m623DLL/gameobject.h"
#include "game/disp.h"

#define RAD_TO_DEG(rad) (180.0 * ((rad) / M_PI))

namespace m623 {

CCameraMan::CCameraMan() : CGameObj(0x7FFF), m_changeF(true), m_right(NUMBEROF_CAMERA, HU_FB_WIDTH), m_space(0)
{
    u16 camBit = 0;
    for (int i = 0; i < NUMBEROF_CAMERA; i++) {
        camBit |= 1 << i;
    }
    Hu3DBGColorSet(0, 0, 0);
    Hu3DCameraCreate(camBit);
    on_update();
}

CCameraMan::~CCameraMan() {}

void CCameraMan::setRight(unsigned int no, int right)
{
    if (no < m_right.size() - 1) {
        m_right[no] = right;
        m_changeF = true;
    }
}

void CCameraMan::setSpace(int space)
{
    m_space = space / 2;
    m_changeF = true;
}

/* 16 pixels at both sides of the screen are not used */
void CCameraMan::on_update()
{
    for (int i = 0; i < m_right.size(); i++) {
    }
    if (m_changeF) {
        int camBit = 1;
        int left = 0;
        for (int i = 0; i < NUMBEROF_CAMERA; i++, camBit <<= 1) {
            int right = m_right[i];
            int width = right - left;
            if (width <= 0) {
                Hu3DCameraKill(camBit);
                continue;
            }
            int marginL = Max(0, 16 - left);
            int marginR = Max(0, right - (HU_FB_WIDTH - 16));
            int margin = Max(marginL, marginR);
            int viewX = Clamp(left, 16, HU_FB_WIDTH - 16) - margin;
            int viewRight = margin + Clamp(right, 16, HU_FB_WIDTH - 16);
            int viewW = Max(0, viewRight - viewX);
            int x = m_space + Lerp(-m_space, m_space + HU_FB_WIDTH, left / (double)HU_FB_WIDTH);
            int x2 = Lerp(-m_space, m_space + HU_FB_WIDTH, right / (double)HU_FB_WIDTH) - m_space;
            int w = Max(1, x2 - x);
            Hu3DCameraViewportSet(camBit, viewX, 0.0f, viewW, HU_FB_HEIGHT, 0.0f, 1.0f);
            Hu3DCameraScissorSet(camBit, x, 0, w, HU_FB_HEIGHT);
            Hu3DCameraPerspectiveSet(camBit, 55.0f, 100.0f, 100000.0f, HU_DISP_ASPECT / 640.0 * viewW);
            left = right;
        }
        m_changeF = false;
    }
}

static CCameraMan *s_cameraMan;
static HU3D_MODELID s_movieModel;

static void ResetCamera(CCamera *camera)
{
    camera->m_pos.x = 0.0f;
    camera->m_pos.y = 0.0f;
    camera->m_pos.z = 0.0f;
    camera->m_target.x = 1.0f;
    camera->m_target.y = -0.8f;
    camera->m_target.z = 0.0f;
    camera->m_up.x = 0.0f;
    camera->m_up.y = 1.0f;
    camera->m_up.z = 0.0f;
}

static float Smooth(float t)
{
    return 3.0f * (t * t) - 2.0f * (t * (t * t));
}

CCameraObj::CCameraObj() : CGameObj(0x8000), m_start(0.0f, 0), m_change(0.0f, 0)
{
    ResetCamera(&m_debug);
    ResetCamera(&m_solo);
    ResetCamera(&m_team);
    CCameraMan *man = new CCameraMan;
    man->setRight(0, HU_FB_WIDTH / 2);
    man->setRight(1, HU_FB_WIDTH);
    man->setSpace(4);
    s_cameraMan = man;
    Hu3DCameraCreate(HU3D_CAM0 | HU3D_CAM1);
    m_change.set(0.0f, -1);
    HU3D_MOTIONID motion = Hu3DMotionCreate(HuDataSelHeapReadNum(0x520020, HU_MEMNUM_OVL, HEAP_MODEL));
    HU3D_MODELID model = Hu3DModelCameraCreate(motion, HU3D_CAM0);
    s_movieModel = model;
    Hu3DCameraMotionStart(model, HU3D_CAM0);
    Hu3DModelLayerSet(model, 0);
    setProc(&CCameraObj::procMovie);
}

CCameraObj::~CCameraObj()
{
    delete CCameraMan::getInstancePtr();
}

void CCameraObj::on_update()
{
    m_debug.update(0, 1);
    if (m_debug.m_flag80) {
        m_debug.setPos(HU3D_CAM1);
    } else {
        (this->*m_proc)();
    }
}

void CCameraObj::StartChange()
{
    CCameraObj *obj = getInstance();
    obj->m_change.set(0.0f, 1.0f, SecToFrame(1.5f));
    obj->m_from = obj->m_team;
}

void CCameraObj::StartResult(CModel *model)
{
    model->setCameraInfo(HU3D_CAM0);
    CCameraObj *obj = getInstance();
    obj->setProc(&CCameraObj::procResult);
    s_cameraMan->setRight(0, HU_FB_WIDTH);
    s_cameraMan->setSpace(0);
}

/* both views show the opening */
void CCameraObj::procMovie()
{
    HU3D_CAMERA *src = &Hu3DCamera[0];
    HU3D_CAMERA *dst = &Hu3DCamera[1];
    dst->fov = src->fov;
    dst->near = src->near;
    dst->far = src->far;
    dst->aspect = src->aspect;
    dst->upRot = src->upRot;
    dst->pos.x = src->pos.x;
    dst->pos.y = src->pos.y;
    dst->pos.z = src->pos.z;
    dst->up.x = src->up.x;
    dst->up.y = src->up.y;
    dst->up.z = src->up.z;
    dst->target.x = src->target.x;
    dst->target.y = src->target.y;
    dst->target.z = src->target.z;
    m_movie.getPos(HU3D_CAM0);
    if (Hu3DMotionEndCheck(s_movieModel)) {
        Hu3DCameraMotionOff(s_movieModel);
        setProc(&CCameraObj::procPlay);
        m_start.set(0.0f, 1.0f, SecToFrame(2.5f));
    }
}

void CCameraObj::procPlay()
{
    CCameraFrame frame;
    frame.width /= 2;
    std::vector<CCtrlPoint *> soloPoints;
    std::vector<CCtrlPoint *> teamPoints;
    CCtrlPoint::Collect(soloPoints, 0);
    CCtrlPoint::Collect(teamPoints, 1);
    frame.getCamera(HU3D_CAM0);
    ResetCamera(&m_solo);
    FitCamera(&m_solo, frame, soloPoints);
    m_solo.setPos(HU3D_CAM0);
    m_debug.setCamera(&m_solo);
    if (teamPoints.size() != 0) {
        frame.getCamera(HU3D_CAM1);
        ResetCamera(&m_team);
        FitCamera(&m_team, frame, teamPoints);
        if (m_change.m_count <= m_change.m_n) {
            m_team.lerpCamera(&m_from, &m_team, UpdateLerp(m_change));
        }
        m_team.setPos(HU3D_CAM1);
    }
    if (m_start.m_count <= m_start.m_n) {
        float t = UpdateLerp(m_start);
        t = Smooth(t);
        m_solo.lerpCamera(&m_movie, &m_solo, t);
        m_team.lerpCamera(&m_movie, &m_team, t);
        m_solo.setPos(HU3D_CAM0);
        m_team.setPos(HU3D_CAM1);
    }
}

void CCameraObj::procResult() {}

static const CCameraView s_resultView = { { 42332.59f, 421.77472f, 3422.0432f }, { -0.113745674f, -0.60897046f, -0.088809945f, 0.77995497f } };

/* puts a player before the camera, on the ground */
void SetResultPos(int no, CModel *model)
{
    float ground = 0.0f;
    CCamera camera;
    camera.getPos(HU3D_CAM0);
    Vec x;
    Vec y;
    Vec z;
    camera.getLookAtVec(&x, &y, &z);
    float from = camera.m_pos.y - ground;
    float to = camera.m_pos.y - z.y - ground;
    PSVECScale(&z, &z, -((ground - from) / (to - from)));
    Vec pos;
    PSVECAdd(&camera.m_pos, &z, &pos);
    Vec side;
    float sideX = GetLineupX(no, 4, 230.0f);
    Scale(x, side, sideX);
    Add(pos, side);
    Vec dir = z;
    dir.y = 0.0f;
    Normalize(dir);
    float dist = -500.0f;
    Scale(dir, dist);
    Add(pos, dir);
    float width = 50.0f;
    Vec ofs;
    Scale(x, ofs, no == 0 ? -width : width);
    Add(pos, ofs);
    model->setPos(&pos);
    model->setRotY(RAD_TO_DEG(atan2(-z.x, -z.z)));
}

} // namespace m623
