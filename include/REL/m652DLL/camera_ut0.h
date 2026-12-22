/* camera_ut0.h -- CCameraFrame: a picture's size, margins and field of view; FitCamera (camera_ut0.cpp): moves a
 * camera so that every control point, a sphere of the radius w, is inside the frame's margins. */
#ifndef M648DLL_CAMERA_UT0_H
#define M648DLL_CAMERA_UT0_H

#include "REL/m652DLL/camera.h"
#include "REL/m652DLL/ctrl_point.h"

class CCameraFrame {
public:
    CCameraFrame();
    void setCamera(int camBit); /* the fov to the camera; near and far are kept */
    void getCamera(int camBit); /* the fov from the camera */

    int width;  /* 0x00 */
    int height; /* 0x04 */
    int left;   /* 0x08 the margins */
    int right;  /* 0x0C */
    int top;    /* 0x10 */
    int bottom; /* 0x14 */
    float fov;  /* 0x18 radians */
};

/* returns the distance from the target */
float FitCamera(CCamera *camera, const CCameraFrame &frame, const std::vector<CCtrlPoint *> &points);

#endif
