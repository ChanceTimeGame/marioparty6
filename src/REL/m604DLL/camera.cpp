/* camera.cpp -- CCamera: a look-at camera (eye m_pos, m_up, look-at point m_target). */
#include "REL/m604DLL/camera.h"

static const char rcsid[] = "$Id: camera.cpp,v 1.31.2.2 2004/04/16 11:22:07 shohyama Exp $";

/* pitch about the camera's own x axis by a degrees, then yaw about world Y by b degrees; keeps the eye */
void CCamera::rotateCamera(float a, float b)
{
    Vec x, y, z;
    Mtx rotAxis, rotY, m;

    getLookAtVec(&x, &y, &z);
    MTXRotAxisRad(rotAxis, &x, MTXDegToRad(a));
    MTXRotRad(rotY, 'Y', MTXDegToRad(b));
    MTXConcat(rotAxis, rotY, m);
    MTXMultVecSR(m, &z, &z);
    MTXMultVecSR(m, &y, &m_up);
    VECSubtract(&m_pos, &z, &m_target);
}

static inline float Square(const float &x)
{
    return x * x;
}

/* turns the camera about its own x axis until its pitch is deg degrees */
void CCamera::setPitch(float deg)
{
    Vec x, y, z;
    Mtx m;

    getLookAtVec(&x, &y, &z);
    deg = MTXDegToRad(deg);
    deg -= atan2(-z.y, sqrt(Square(z.x) + Square(z.z)));
    MTXRotAxisRad(m, &x, deg);
    MTXMultVecSR(m, &z, &z);
    MTXMultVecSR(m, &y, &m_up);
    VECSubtract(&m_pos, &z, &m_target);
}

/* rolls the up vector about the view direction by deg degrees */
void CCamera::rotateCameraUp(float deg)
{
    Vec dir;
    Mtx m;

    VECSubtract(&m_target, &m_pos, &dir);
    MTXRotAxisRad(m, &dir, MTXDegToRad(deg));
    MTXMultVec(m, &m_up, &m_up);
}

/* makes the camera's x axis horizontal */
void CCamera::resetRoll()
{
    Vec x, y, z;

    getLookAtVec(&x, &y, &z);
    x.y = 0.0f;
    VECCrossProduct(&z, &x, &m_up);
}

/* the look-at matrix rows: x = right, y = up, z = backwards (towards the eye) */
void CCamera::getLookAtVec(Vec *x, Vec *y, Vec *z)
{
    Mtx m;

    MTXLookAt(m, &m_pos, &m_up, &m_target);
    x->x = m[0][0];
    x->y = m[0][1];
    x->z = m[0][2];
    y->x = m[1][0];
    y->y = m[1][1];
    y->z = m[1][2];
    z->x = m[2][0];
    z->y = m[2][1];
    z->z = m[2][2];
}

/* camera space to world space */
void CCamera::getLookAtMtxInverse(MtxPtr m)
{
    MTXLookAt(m, &m_pos, &m_up, &m_target);
    MTXInverse(m, m);
}

/* moves eye and target by v given in camera space */
void CCamera::applyOffsetLocal(Vec *v)
{
    Vec ofs;
    Mtx m;

    getLookAtMtxInverse(m);
    MTXMultVecSR(m, v, &ofs);
    applyOffset(&ofs);
}

/* moves eye and target by v (world space) */
void CCamera::applyOffset(Vec *v)
{
    VECAdd(v, &m_target, &m_target);
    VECAdd(v, &m_pos, &m_pos);
}

void CCamera::resetLookAt()
{
    m_up.x = 0.0f;
    m_up.y = 1.0f;
    m_up.z = 0.0f;
    m_pos.x = 0.0f;
    m_pos.y = 0.0f;
    m_pos.z = 5000.0f;
    m_target.x = 0.0f;
    m_target.y = 0.0f;
    m_target.z = 0.0f;
}

/* moves the eye to p and the target with it (keeps the view direction; retail name) */
void CCamera::getOffset(Vec *p)
{
    Vec d;

    VECSubtract(p, &m_pos, &d);
    m_pos.x = p->x;
    m_pos.y = p->y;
    m_pos.z = p->z;
    VECAdd(&m_target, &d, &m_target);
}

/* getOffset to the point a + (b - a) * t */
void CCamera::getOffsetTo(Vec *a, Vec *b, float t)
{
    Vec pa, p;

    VECScale(a, &pa, 1.0f - t);
    VECScale(b, &p, t);
    VECAdd(&pa, &p, &p);
    getOffset(&p);
}

void CCamera::setPos(int camBit)
{
    Hu3DCameraPosSetV(camBit, &m_pos, &m_up, &m_target);
}

void CCamera::getPos(int camBit)
{
    Hu3DCameraPosGet(camBit, &m_pos, &m_up, &m_target);
}

void CCamera::setShadowPos()
{
    Hu3DShadowPosSet(&m_pos, &m_up, &m_target);
}
