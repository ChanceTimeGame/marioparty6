/* camera_ut1.cpp -- CCamera: conversion to and from a CCameraView, and interpolation. */
#include "REL/m623DLL/camera.h"

static const char rcsid[] = "$Id: camera_ut1.cpp,v 1.5 2004/02/17 09:22:00 hanamasu Exp $";

void CCamera::setView(const CCameraView *v)
{
    Mtx m;

    MTXQuat(m, (Quaternion *)&v->rot);
    m_up.x = m[0][1];
    m_up.y = m[1][1];
    m_up.z = m[2][1];
    m_pos.x = v->pos.x;
    m_pos.y = v->pos.y;
    m_pos.z = v->pos.z;
    m_target.x = v->pos.x - m[0][2];
    m_target.y = v->pos.y - m[1][2];
    m_target.z = v->pos.z - m[2][2];
}

void CCamera::getView(CCameraView *v)
{
    Mtx m;

    getLookAtMtxInverse(m);
    v->pos.x = m_pos.x;
    v->pos.y = m_pos.y;
    v->pos.z = m_pos.z;
    QUATMtx(&v->rot, m);
}

/* slerps the orientation and lerps the position from a (t = 0) to b (t = 1) */
void CCamera::lerpView(CCameraView *a, CCameraView *b, float t)
{
    Vec pa, pb;
    CCameraView v;

    QUATSlerp(&a->rot, &b->rot, &v.rot, t);
    VECScale(&a->pos, &pa, 1.0f - t);
    VECScale(&b->pos, &pb, t);
    VECAdd(&pa, &pb, &v.pos);
    setView(&v);
}

void CCamera::lerpCamera(CCamera *a, CCamera *b, float t)
{
    CCameraView va, vb;

    a->getView(&va);
    b->getView(&vb);
    lerpView(&va, &vb, t);
}
