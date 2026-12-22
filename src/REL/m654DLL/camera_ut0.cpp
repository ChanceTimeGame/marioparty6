/* camera_ut0.cpp -- FitCamera and CCameraFrame. The points are turned into view space; the nearest one's plane is the
 * plane of the target, and the frame at that plane must hold them all. */
#include "REL/m654DLL/camera_ut0.h"

static const char rcsid[] = "$Id: camera_ut0.cpp,v 1.23 2004/09/09 12:24:38 saf Exp $";

template <class T>
inline T Min(T a, T b)
{
    return a < b ? a : b;
}

template <class T>
inline T Max(T a, T b)
{
    return a > b ? a : b;
}

/* size 0x78 */
class CCameraFit {
public:
    void fit(CCamera *camera, const CCameraFrame &frame, const std::vector<CCtrlPoint *> &points);
    int setPoints(CCamera *camera, const std::vector<CCtrlPoint *> &points);
    void setFrame(const CCameraFrame &frame);
    void calcArea();
    void calcCamera(CCamera *camera, const CCameraFrame &frame);

    float m_dist;                 /* 0x00 */
    Mtx m_view;                   /* 0x04 */
    std::vector<Vec> m_points;    /* 0x34 in view space */
    std::vector<float> m_weights; /* 0x40 */
    float m_nearZ;                /* 0x4C */
    float m_aspect;               /* 0x50 */
    float m_tan;                  /* 0x54 of half the fov */
    float m_tanX;                 /* 0x58 inside the margins */
    float m_tanY;                 /* 0x5C */
    float m_left;                 /* 0x60 */
    float m_right;                /* 0x64 */
    float m_top;                  /* 0x68 */
    float m_bottom;               /* 0x6C */
    float m_distX;                /* 0x70 */
    float m_distY;                /* 0x74 */
};

float FitCamera(CCamera *camera, const CCameraFrame &frame, const std::vector<CCtrlPoint *> &points)
{
    CCameraFit fit;

    fit.fit(camera, frame, points);
    return fit.m_dist;
}

void CCameraFit::fit(CCamera *camera, const CCameraFrame &frame, const std::vector<CCtrlPoint *> &points)
{
    if (setPoints(camera, points) > 0) {
        setFrame(frame);
        calcArea();
        calcCamera(camera, frame);
    }
}

int CCameraFit::setPoints(CCamera *camera, const std::vector<CCtrlPoint *> &points)
{
    int num = points.size();

    if (num <= 0) {
        return 0;
    }
    C_MTXLookAt(m_view, &camera->m_pos, &camera->m_up, &camera->m_target);
    m_points.clear();
    m_weights.clear();
    m_points.reserve(num);
    m_weights.reserve(num);
    for (int i = 0; i < num; i++) {
        CCtrlPoint *point = points[i];
        float w = point->getW();
        if (w <= 0.0f) {
            continue;
        }
        m_points.push_back(*(Vec *)point);
        m_weights.push_back(w);
    }
    num = m_points.size();
    if (num <= 0) {
        return 0;
    }
    if (num > 1) {
        MTXMultVecArraySR(m_view, m_points.begin(), m_points.begin(), num);
    } else {
        MTXMultVecSR(m_view, m_points.begin(), m_points.begin());
    }
    return num;
}

void CCameraFit::setFrame(const CCameraFrame &frame)
{
    int num = m_points.size();

    m_nearZ = m_points[0].z - m_weights[0];
    for (int i = 1; i < num; i++) {
        m_nearZ = Min(m_nearZ, m_points[i].z - m_weights[i]);
    }
    m_aspect = (float)frame.width / (float)frame.height;
    m_tan = tan(frame.fov / 2.0f);
    m_tanX = m_aspect * (m_tan * ((float)(frame.width - (frame.left + frame.right)) / (float)frame.width));
    m_tanY = m_tan * ((float)(frame.height - (frame.top + frame.bottom)) / (float)frame.height);
}

void CCameraFit::calcArea()
{
    int num = m_points.size();

    m_left = m_points[0].x;
    m_right = m_points[0].x;
    m_top = m_points[0].y;
    m_bottom = m_points[0].y;
    for (int i = 0; i < num; i++) {
        const Vec &point = m_points[i];
        float z = point.z - m_nearZ;
        if (z < 0.0f) {
            continue;
        }
        float w = m_tanX * z + m_weights[i];
        float h = m_tanY * z + m_weights[i];
        m_left = Min(m_left, point.x - w);
        m_right = Max(m_right, point.x + w);
        m_top = Max(m_top, point.y + h);
        m_bottom = Min(m_bottom, point.y - h);
    }
}

void CCameraFit::calcCamera(CCamera *camera, const CCameraFrame &frame)
{
    m_distX = (m_right - m_left) / 2.0f / m_tanX;
    m_distY = (m_top - m_bottom) / 2.0f / m_tanY;
    m_dist = Max(m_distX, m_distY);

    const int &frameW = frame.width;
    const int &frameH = frame.height;
    const int &left = frame.left;
    const int &right = frame.right;
    const int &top = frame.top;
    const int &bottom = frame.bottom;
    int w = frameW - (left + right);
    int h = frameH - (top + bottom);

    if (m_distX > m_distY) {
        m_distX = m_right - m_left;
        m_distY = m_distX * ((float)h / (float)w);
        float center = (m_top + m_bottom) / 2.0f;
        float half = m_distY / 2.0f;
        m_top = center + half;
        m_bottom = center - half;
    } else if (m_distY > m_distX) {
        m_distY = m_top - m_bottom;
        m_distX = m_distY * ((float)w / (float)h);
        float center = (m_left + m_right) / 2.0f;
        float half = m_distX / 2.0f;
        m_left = center - half;
        m_right = center + half;
    }
    m_left -= m_distX * ((float)left / (float)w);
    m_right += m_distX * ((float)right / (float)w);
    m_top += m_distY * ((float)top / (float)h);
    m_bottom -= m_distY * ((float)bottom / (float)h);
    camera->m_target.x = (m_left + m_right) / 2.0f;
    camera->m_target.y = (m_top + m_bottom) / 2.0f;
    camera->m_target.z = m_nearZ;
    camera->m_pos.x = camera->m_target.x;
    camera->m_pos.y = camera->m_target.y;
    camera->m_pos.z = camera->m_target.z + m_dist;
    MTXTranspose(m_view, m_view);
    MTXMultVecSR(m_view, &camera->m_target, &camera->m_target);
    MTXMultVecSR(m_view, &camera->m_pos, &camera->m_pos);
}

CCameraFrame::CCameraFrame()
{
    width = 576;
    height = 480;
    left = 16;
    right = 16;
    top = 40;
    bottom = 40;
    fov = M_PI / 4;
}

void CCameraFrame::setCamera(int camBit)
{
    float nearZ, farZ, fovOld;

    Hu3DCameraPerspectiveGet(camBit, &fovOld, &nearZ, &farZ);
    Hu3DCameraPerspectiveSet(camBit, (float)(180.0 / M_PI) * fov, nearZ, farZ, width / height);
}

void CCameraFrame::getCamera(int camBit)
{
    float dummy;

    Hu3DCameraPerspectiveGet(camBit, &fov, &dummy, &dummy);
    fov = (float)(M_PI / 180.0) * fov;
}
