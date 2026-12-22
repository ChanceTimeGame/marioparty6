/* scene_shadow.cpp -- the shadow cameras. */
#include "REL/m648DLL/scene_shadow.h"
#include "REL/m648DLL/angle.h"

static const char rcsid[] = "$Id: scene_shadow.cpp,v 1.17.2.6 2004/07/16 11:12:51 shohyama Exp $";

/* the camera's up vector for a light direction; returns up */
Vec *GetShadowUp(const Vec *dir, Vec *up)
{
    if (0.0f == dir->x && 0.0f == dir->z) {
        up->x = 0.0f;
        up->y = 0.0f;
        up->z = 1.0f;
    } else {
        up->x = 0.0f;
        up->y = 1.0f;
        up->z = 0.0f;
    }
    return up;
}

inline Vec &Normalize(const Vec *a, Vec *out)
{
    VECNormalize(a, out);
    return *out;
}

inline Vec &Scale(const Vec *a, Vec *out, float scale)
{
    VECScale(a, out, scale);
    return *out;
}

inline Vec &Subtract(const Vec *a, const Vec *b, Vec *out)
{
    VECSubtract(a, b, out);
    return *out;
}

/* the camera's position to see width around the target; returns the distance */
float GetShadowPos(Vec *pos, const Vec *dir, const Vec *target, float width, float fov)
{
    float dist = width / tan(fov);

    Vec &vec = Scale(dir, pos, dist);
    VECSubtract(target, &vec, &vec);
    return dist;
}

/* the same for a pos of its own */
inline float CalcShadowPos(Vec *pos, const Vec *dir, const Vec *target, float width, float fov)
{
    float dist = width / tan(fov);

    VECScale(dir, pos, dist);
    Subtract(target, pos, pos);
    return dist;
}

void SetShadowDir(s16 camBit, Vec *dir, Vec *target, float width, float depth, float fov)
{
    Vec pos;
    Vec vec;
    Vec up;
    float angle = DEG_TO_RAD(fov / 2.0f);

    width = width / 2.0f;
    depth = depth / 2.0f;
    VECNormalize(dir, &vec);
    if (0.0f == dir->x && 0.0f == dir->z) {
        up.x = 0.0f;
        up.y = 0.0f;
        up.z = 1.0f;
    } else {
        up.x = 0.0f;
        up.y = 1.0f;
        up.z = 0.0f;
    }
    float dist = CalcShadowPos(&pos, &vec, target, width, angle);
    float nearZ = dist - depth;
    float farZ = dist + depth;
    Hu3DShadowMultiCreate(fov, nearZ, farZ, camBit);
    Hu3DShadowMultiPosSet(&pos, &up, target, camBit);
    Hu3DShadowMultiSizeSet(480, camBit);
    Hu3DShadowMultiTPLvlSet(0.4f, camBit);
}

CSceneShadow::CSceneShadow(s16 camBit, const Vec *dir, float fov, int no) : CSceneObject(no), m_camBit(camBit), m_activeF(1), m_dir(Normalize(dir, &m_dir))
{
    CCameraFrame &frame = m_frame;
    frame.left = frame.right = frame.top = frame.bottom = 8;
    frame.fov = DEG_TO_RAD(fov);
    Hu3DShadowMultiCreate(RAD_TO_DEG(frame.fov), 0.1f, 1.0f, camBit);
    Hu3DShadowMultiSizeSet(480, camBit);
    Hu3DShadowMultiTPLvlSet(0.4f, camBit);
    for (int i = 0; i < NUMBEROF_CAMERA; i++) {
        m_ids[i].clear();
        if (camBit & (1u << i)) {
            m_ids[i].push_back(0);
        }
        m_points[i].clear();
    }
}

CSceneShadow::~CSceneShadow()
{
}

void CSceneShadow::activate()
{
    m_activeF = 1;
}

void CSceneShadow::deactivate()
{
    m_activeF = 0;
}

void CSceneShadow::setHalfSize(bool half)
{
    Hu3DShadowMultiSizeSet(half ? 240 : 480, m_camBit);
}

void CSceneShadow::setColor(GXColor &color)
{
    Hu3DShadowMultiColSet(color.r, color.g, color.b, m_camBit);
    Hu3DShadowMultiTPLvlSet(color.a / 255.0, m_camBit);
}

void CSceneShadow::setColor(u8 r, u8 g, u8 b, u8 a)
{
    Hu3DShadowMultiColSet(r, g, b, m_camBit);
    Hu3DShadowMultiTPLvlSet(a / 255.0, m_camBit);
}

void CSceneShadow::setTPLvl(float tpLvl)
{
    Hu3DShadowMultiTPLvlSet(tpLvl, m_camBit);
}

void CSceneShadow::setDir(const Vec *dir)
{
    VECNormalize(dir, &m_dir);
}

void CSceneShadow::addPoints(std::vector<CCtrlPoint *> &points, s16 camBit)
{
    s16 bits = m_camBit & camBit;

    if (bits) {
        for (int i = 0; i < NUMBEROF_CAMERA; i++) {
            if (bits & (1u << i)) {
                std::vector<CCtrlPoint *> &list = m_points[i];
                list.insert(list.end(), points.begin(), points.end());
            }
        }
    }
}

void CSceneShadow::setId(int id, s16 camBit)
{
    s16 bits = m_camBit & camBit;

    if (bits) {
        for (int i = 0; i < NUMBEROF_CAMERA; i++) {
            if (bits & (1u << i)) {
                std::vector<int> &list = m_ids[i];
                list.clear();
                list.push_back(id);
            }
        }
    }
}

void CSceneShadow::setIds(std::vector<int> &ids, s16 camBit)
{
    s16 bits = m_camBit & camBit;

    if (bits) {
        for (int i = 0; i < NUMBEROF_CAMERA; i++) {
            if (bits & (1u << i)) {
                std::vector<int> &list = m_ids[i];
                list.clear();
                list = ids;
            }
        }
    }
}

void CSceneShadow::addId(int id, s16 camBit)
{
    s16 bits = m_camBit & camBit;

    if (bits) {
        for (int i = 0; i < NUMBEROF_CAMERA; i++) {
            if (bits & (1u << i)) {
                m_ids[i].push_back(id);
            }
        }
    }
}

void CSceneShadow::addIds(std::vector<int> &ids, s16 camBit)
{
    s16 bits = m_camBit & camBit;

    if (bits) {
        for (int i = 0; i < NUMBEROF_CAMERA; i++) {
            if (bits & (1u << i)) {
                std::vector<int> &list = m_ids[i];
                list.insert(list.end(), ids.begin(), ids.end());
            }
        }
    }
}

void CSceneShadow::update()
{
    if (m_camBit == 0) {
        return;
    }
    for (int i = 0; i < NUMBEROF_CAMERA; i++) {
        if (m_camBit & (1u << i)) {
            std::vector<int> &ids = m_ids[i];
            std::vector<CCtrlPoint *> &points = m_points[i];
            std::vector<CCtrlPoint *> list;
            if (m_activeF) {
                int num = ids.size();
                for (int j = 0; j < num; j++) {
                    CCtrlPoint::CollectActive(list, ids[j]);
                }
            }
            list.insert(list.end(), points.begin(), points.end());
            if (list.size() == 0) {
                continue;
            }
            CCamera camera;
            camera.m_pos.x = 0.0f;
            camera.m_pos.y = 0.0f;
            camera.m_pos.z = 0.0f;
            camera.m_target.x = m_dir.x;
            camera.m_target.y = m_dir.y;
            camera.m_target.z = m_dir.z;
            GetShadowUp(&m_dir, &camera.m_up);
            float dist = FitCamera(&camera, m_frame, list);
            HU3D_SHADOW *shadow = &Hu3DShadowBuf[i];
            shadow->far = dist;
            shadow->camPos.x = camera.m_pos.x;
            shadow->camPos.y = camera.m_pos.y;
            shadow->camPos.z = camera.m_pos.z;
            shadow->camTarget.x = camera.m_target.x;
            shadow->camTarget.y = camera.m_target.y;
            shadow->camTarget.z = camera.m_target.z;
            shadow->camUp.x = camera.m_up.x;
            shadow->camUp.y = camera.m_up.y;
            shadow->camUp.z = camera.m_up.z;
            points.clear();
        }
    }
}
