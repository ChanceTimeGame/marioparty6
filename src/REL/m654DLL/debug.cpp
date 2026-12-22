/* debug.cpp -- the pad-driven debug camera; retail keeps the shells of printView, debugView and update. */
#include "REL/m654DLL/camera.h"

static const char rcsid[] = "$Id: debug.cpp,v 1.13.2.2 2004/04/16 11:22:07 shohyama Exp $";

void CCamera::printView()
{
    CCameraView v;

    getView(&v);
}

float CCamera::GetStickX(int pad)
{
    return (1.0f / 56.0f) * HuPadStkX[pad];
}

float CCamera::GetStickY(int pad)
{
    return (1.0f / 56.0f) * HuPadStkY[pad];
}

float CCamera::GetSubStickX(int pad)
{
    return (1.0f / 44.0f) * HuPadSubStkX[pad];
}

float CCamera::GetSubStickY(int pad)
{
    return (1.0f / 44.0f) * HuPadSubStkY[pad];
}

void CCamera::debugView(int pad)
{
}

CDebugCamera::CDebugCamera()
{
    m_flag80 = 0;
    m_flag40 = 0;
    m_flag20 = 1;
    resetLookAt();
}

void CDebugCamera::update(CCamera *camera, int camBit)
{
}

void CDebugCamera::setCamera(CCamera *camera)
{
    CCamera *self = this;
    *self = *camera;
}
