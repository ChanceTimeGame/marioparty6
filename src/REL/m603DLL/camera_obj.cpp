/* camera_obj.cpp -- CCameraObj. The file name is ours: retail has no Id string here. */
#include "REL/m603DLL/camera_obj.h"
#include "REL/m603DLL/player.h"

extern "C" {
#include "game/hsfex.h"
}

namespace m603 {

/* the Hu3D camera of each quarter */
static const int s_camBit[4] = { 1, 2, 4, 8 };

/* the volume of each player's sound effects; always 1 */
static float s_vol[4];

CCameraObj::CCameraObj() : m_splitF(false), m_proc(&CCameraObj::procWait), m_winner(-1)
{
    /* not used */
    Vec origin[4] = {
        { 0.0f, 0.0f, 0.0f },
        { 361.0f, 0.0f, 0.0f },
        { 0.0f, 240.0f, 0.0f },
        { 361.0f, 240.0f, 0.0f },
    };
    static const Vec startPos = { 0.0f, 2800.0f, 3000.0f };
    static const Vec startUp = { 0.0f, 1.0f, 0.0f };
    static const Vec startTarget = { 0.0f, 0.0f, 200.0f };
    for (int i = 0; i < 4; i++) {
        SubCam *c = &m_cam[i];
        c->cam.m_pos.x = startPos.x;
        c->cam.m_pos.y = startPos.y;
        c->cam.m_pos.z = startPos.z;
        c->cam.m_up.x = startUp.x;
        c->cam.m_up.y = startUp.y;
        c->cam.m_up.z = startUp.z;
        c->cam.m_target.x = startTarget.x;
        c->cam.m_target.y = startTarget.y;
        c->cam.m_target.z = startTarget.z;
        c->active = false;
        c->backF = false;
        m_frame = 0;
    }
    for (int i = 0; i < 4; i++) {
        s_vol[i] = 1.0f;
    }
}

void CCameraObj::startBack(int no)
{
    SubCam *c = &m_cam[no];
    c->backF = true;
}

/* the viewport in 722x480 units, drawn at 84% in the 640x480 frame; an empty one kills its Hu3D camera */
void CCameraObj::setViewport(int no, float x, float y, float w, float h)
{
    SubCam *c = &m_cam[no];
    if (x < 0.0f) {
        x = 0.0f;
    }
    if (y < 0.0f) {
        y = 0.0f;
    }
    if (x > 722.0f) {
        x = 722.0f;
    }
    if (y > 480.0f) {
        y = 480.0f;
    }
    if (w < 0.0f) {
        w = 0.0f;
    }
    if (h < 0.0f) {
        h = 0.0f;
    }
    if (w > 722.0f) {
        w = 722.0f;
    }
    if (h > 480.0f) {
        h = 480.0f;
    }
    c->x = x;
    c->y = y;
    c->w = w;
    c->h = h;
    if (0.0f != w && 0.0f != h) {
        if (!c->active) {
            Hu3DCameraCreate(s_camBit[no]);
            c->active = true;
            printf("Create %d\n", no);
        }
    } else if (c->active == true) {
        Hu3DCameraKill(s_camBit[no]);
        c->active = false;
    }
    if (c->active) {
        Hu3DCameraPerspectiveSet(s_camBit[no], 45.0f, 100.0f, 5000.0f, 722.0f / 480.0f * 0.9f);
        x = 17.0 + 0.84 * x;
        y = 39.0 + 0.84 * y;
        w *= 0.84;
        h *= 0.84;
        Hu3DCameraViewportSet(s_camBit[no], x, y, w, h, 0.0f, 1.0f);
        Hu3DCameraScissorSet(s_camBit[no], x, y, w, h);
    }
}

/* the four quarters around a point, two units apart */
void CCameraObj::setSplit(float cx, float cy)
{
    m_split.x = cx;
    m_split.y = cy;
    float x;
    float y;
    float w;
    float h;
    x = y = 0.0f;
    w = cx - 1.0f;
    h = cy - 1.0f;
    setViewport(0, x, y, w, h);
    x = 1.0f + cx;
    y = 0.0f;
    w = 721.0f - cx;
    h = cy - 1.0f;
    setViewport(1, x, y, w, h);
    x = 0.0f;
    y = 1.0f + cy;
    w = cx - 1.0f;
    h = 479.0f - cy;
    setViewport(2, x, y, w, h);
    x = 1.0f + cx;
    y = 1.0f + cy;
    w = 721.0f - cx;
    h = 479.0f - cy;
    setViewport(3, x, y, w, h);
}

static inline void VecSub(Vec *a, Vec *b, Vec *d)
{
    PSVECSubtract(a, b, d);
}

static inline void VecAdd(Vec *a, Vec *b, Vec *d)
{
    PSVECAdd(a, b, d);
}

static inline void VecScale(Vec *a, Vec *d, float s)
{
    PSVECScale(a, d, s);
}

/* target and pos: where camera no should be; on return, one step of the way there */
void CCameraObj::smooth(int no, Vec *target, Vec *pos)
{
    SubCam *c = &m_cam[no];
    VecSub(target, &c->cam.m_target, target);
    VecScale(target, target, 0.1f);
    VecAdd(target, &c->cam.m_target, target);
    VecSub(pos, &c->cam.m_pos, pos);
    VecScale(pos, pos, 0.05f);
    VecAdd(pos, &c->cam.m_pos, pos);
}

void CCameraObj::getFollow(int no, Vec *target, Vec *pos)
{
    Vec t;
    Vec p;
    CPlayer::GetCameraPos(no, &t, &p);
    *target = t;
    *pos = p;
}

/* the result is lost */
void CCameraObj::getFollowResult(int no, Vec *target, Vec *pos)
{
    Vec t;
    Vec p;
    CPlayer::GetFrontCameraPos(no, &t, &p);
}

void CCameraObj::follow()
{
    for (int i = 0; i < 4; i++) {
        SubCam *c = &m_cam[i];
        if (c->active == true) {
            Vec p;
            Vec t;
            CPlayer::GetCameraPos(i, &t, &p);
            c->cam.m_target = t;
            c->cam.m_pos = p;
            if (c->backF) {
                Vec dir;
                dir.x = c->cam.m_pos.x - c->cam.m_target.x;
                dir.y = c->cam.m_pos.y - c->cam.m_target.y;
                dir.z = c->cam.m_pos.z - c->cam.m_target.z;
                float len = sqrt(dir.z * dir.z + (dir.x * dir.x + dir.y * dir.y));
                c->cam.m_pos.x += 50.0f * dir.x / len;
                c->cam.m_pos.y += 50.0f * dir.y / len;
                c->cam.m_pos.z += 50.0f * dir.z / len;
            }
            c->cam.setPos(s_camBit[i]);
        }
    }
}

void CCameraObj::procWait()
{
    for (int i = 0; i < 4; i++) {
        SubCam *c = &m_cam[i];
        if (c->active == true) {
            getFollow(i, &c->cam.m_target, &c->cam.m_pos);
            if (c->backF) {
                Vec dir;
                dir.x = c->cam.m_pos.x - c->cam.m_target.x;
                dir.y = c->cam.m_pos.y - c->cam.m_target.y;
                dir.z = c->cam.m_pos.z - c->cam.m_target.z;
                float len = sqrt(dir.z * dir.z + (dir.x * dir.x + dir.y * dir.y));
                c->cam.m_pos.x += 50.0f * dir.x / len;
                c->cam.m_pos.y += 50.0f * dir.y / len;
                c->cam.m_pos.z += 50.0f * dir.z / len;
            }
            c->cam.setPos(s_camBit[i]);
        }
    }
}

void CCameraObj::procPlay()
{
    for (int i = 0; i < 4; i++) {
        SubCam *c = &m_cam[i];
        if (c->active == true) {
            getFollow(i, &c->cam.m_target, &c->cam.m_pos);
            if (c->backF) {
                Vec dir;
                dir.x = c->cam.m_pos.x - c->cam.m_target.x;
                dir.y = c->cam.m_pos.y - c->cam.m_target.y;
                dir.z = c->cam.m_pos.z - c->cam.m_target.z;
                float len = sqrt(dir.z * dir.z + (dir.x * dir.x + dir.y * dir.y));
                c->cam.m_pos.x += 50.0f * dir.x / len;
                c->cam.m_pos.y += 50.0f * dir.y / len;
                c->cam.m_pos.z += 50.0f * dir.z / len;
            }
            c->cam.setPos(s_camBit[i]);
        }
    }
}

/* the four players side by side, on the full screen */
void CCameraObj::procResult()
{
    SubCam *c = &m_cam[0];
    c->cam.m_pos.x = 0.0f;
    c->cam.m_pos.y = 550.0f;
    c->cam.m_pos.z = 250.0f;
    c->cam.m_target.x = 0.0f;
    c->cam.m_target.y = 120.0f;
    c->cam.m_target.z = -350.0f;
    c->cam.setPos(s_camBit[0]);
}

void CCameraObj::procDebug()
{
    m_debugCamera.debugView(0);
    if (HuPadBtnDown[0] & PAD_BUTTON_Y) {
        setProc(&CCameraObj::procPlay);
    }
    m_debugCamera.setPos(1);
}

/* waits for startSplit; from then on it splits the screen again every frame until mode 2 */
void CCameraObj::procSplit()
{
    if (m_splitF) {
        Hu3DModelKill(m_cameraModel);
        setSplit(361.0f, 240.0f);
        procPlay();
    }
}

void CCameraObj::procIntro()
{
    if (m_frame > 60.0f) {
        if (m_frame > 120.0f) {
            m_execFlags &= ~1;
            setProc(&CCameraObj::procSplit);
        }
        if (Hu3DMotionEndCheck(m_cameraModel)) {
            Hu3DModelKill(m_cameraModel);
            m_frame = 0;
            setProc(&CCameraObj::procSplit);
            for (int i = 0; i < 4; i++) {
                SubCam *c = &m_cam[i];
                Vec pos;
                Vec up;
                Vec target;
                Hu3DCameraPosGet(s_camBit[0], &pos, &up, &target);
                c->cam.m_pos = pos;
                c->cam.m_up = up;
                c->cam.m_target = target;
            }
        }
    }
    m_frame++;
}

/* camera 1 on the full screen; kills the others */
void CCameraObj::setFull()
{
    Hu3DCameraPerspectiveSet(1, 45.0f, 100.0f, 5000.0f, 1.2f);
    Hu3DCameraViewportSet(1, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(1, 0, 0, 640, 480);
    for (int i = 1; i < 4; i++) {
        SubCam *c = &m_cam[i];
        if (c->active == true) {
            Hu3DCameraKill(s_camBit[i]);
            c->active = false;
        }
    }
}

static int s_mode;

void CCameraObj::on_new_mode(int mode)
{
    s_mode = mode;
    switch (mode) {
        case 0: {
            m_frame = 0;
            setProc(&CCameraObj::procIntro);
            SubCam *c = &m_cam[0]; /* not used */
            Hu3DCameraCreate(1);
            HU3D_MOTIONID motion = Hu3DMotionCreate(HuDataSelHeapReadNum(0x3E0007, HU_MEMNUM_OVL, HEAP_MODEL));
            m_cameraModel = Hu3DModelCameraCreate(motion, 1);
            Hu3DCameraMotionStart(m_cameraModel, 1);
            setFull();
            break;
        }
        case 1:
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
            setFull();
            setProc(&CCameraObj::procResult);
            m_execFlags &= ~(1 << mode);
            break;
    }
}

void CCameraObj::on_update()
{
    if (m_proc) {
        (this->*m_proc)();
    }
}

#define PAN_VALUE(f) ((int)(32.0f + (f)))

/* 0 to 127, from the place of pos on the screen of player no */
s16 CCameraObj::GetPan(const Vec *pos, int no)
{
    CCameraObj *camera = getInstance();
    int view = no;
    if (s_mode == 1) {
        view = 0;
    }
    if (s_mode == 3 && camera->m_winner >= 0) {
        view = camera->m_winner;
    }
    Vec out;
    Hu3D3Dto2D((Vec *)pos, s_camBit[view], &out);
    float r = out.x / 576.0f;
    float f = camera->m_cam[view].x + r * camera->m_cam[view].w;
    f *= 0.11111111f;
    int pan;
    if (PAN_VALUE(f) < 0) {
        pan = 0;
    } else if (PAN_VALUE(f) > 127) {
        pan = 127;
    } else {
        pan = PAN_VALUE(f);
    }
    return pan;
}

/* GetPan, inlined in the three functions below */
static inline s16 CalcPan(const Vec *pos, int no)
{
    CCameraObj *camera = CCameraObj::getInstance();
    int view = no;
    if (s_mode == 1) {
        view = 0;
    }
    if (s_mode == 3 && camera->m_winner >= 0) {
        view = camera->m_winner;
    }
    Vec out;
    Hu3D3Dto2D((Vec *)pos, s_camBit[view], &out);
    float r = out.x / 576.0f;
    float f = camera->m_cam[view].x + r * camera->m_cam[view].w;
    f *= 0.11111111f;
    int value = 32.0f + f;
    int pan;
    if (value < 0) {
        pan = 0;
    } else if (value > 127) {
        pan = 127;
    } else {
        pan = value;
    }
    return pan;
}

int CCameraObj::PlaySe(const Vec *pos, int seNo, int no)
{
    int handle = HuAudFXPlay(seNo);
    HuAudFXPanning(handle, CalcPan(pos, no));
    return handle;
}

int CCameraObj::PlaySePlay(const Vec *pos, int seNo, int no)
{
    int handle = -1;
    if (CGameObject::GetUpdateMode() == 2) {
        handle = HuAudFXPlay(seNo);
        HuAudFXPanning(handle, CalcPan(pos, no));
    }
    return handle;
}

void CCameraObj::UpdateSe(const Vec *pos, int handle, int no, float pitch)
{
    int value = 8191.0 * (2.0 * (pitch - 0.5));
    if (value > 8191) {
        value = 8191;
    }
    if (value < -8192) {
        value = -8192;
    }
    HuAudFXPanning(handle, CalcPan(pos, no));
    HuAudFXPitchSet(handle, value);
    HuAudFXVolSet(handle, 112.0f * s_vol[no]);
}

/* is pos on the photo of player no? Only its place from left to right counts */
bool CCameraObj::IsVisible(const Vec *pos, int no, bool shotF)
{
    Vec out;
    Hu3D3Dto2D((Vec *)pos, s_camBit[no], &out);
    float width = 640.0f;
    if (shotF) {
        width *= 0.9602649f;
    }
    float center = 288.0f;
    float x = (out.x - center) / center;
    bool ret = false;
    if (x > -(722.0f / width) && x < 722.0f / width) {
        ret = true;
    }
    return ret;
}

void CCameraObj::PrintCenter(const Vec *pos, int no)
{
    Vec out;
    Hu3D3Dto2D((Vec *)pos, s_camBit[no], &out);
    printf("center %f\n", out.x);
}

CCameraObj::~CCameraObj() {}

} // namespace m603
