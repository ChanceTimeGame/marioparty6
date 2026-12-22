/* camera.h -- CCamera (camera.cpp, camera_ut1.cpp, debug.cpp): a look-at camera; CCameraView: its position and
 * orientation; CDebugCamera (debug.cpp): a CCamera with debug flags, whose update is empty in retail. */
#ifndef M648DLL_CAMERA_H
#define M648DLL_CAMERA_H

#include "REL/m681DLL/game.h"

class CCameraView {
public:
    Vec pos;        /* 0x00 */
    Quaternion rot; /* 0x0C */
};

class CCamera {
public:
    /* camera.cpp */
    void rotateCamera(float a, float b);
    void setPitch(float deg);
    void rotateCameraUp(float deg);
    void resetRoll();
    void getLookAtVec(Vec *x, Vec *y, Vec *z);
    void getLookAtMtxInverse(MtxPtr m);
    void applyOffsetLocal(Vec *v);
    void applyOffset(Vec *v);
    void resetLookAt();
    void getOffset(Vec *p);
    void getOffsetTo(Vec *a, Vec *b, float t);
    void setPos(int camBit);
    void getPos(int camBit);
    void setShadowPos();
    /* camera_ut1.cpp */
    void setView(const CCameraView *v);
    void getView(CCameraView *v);
    void lerpView(CCameraView *a, CCameraView *b, float t);
    void lerpCamera(CCamera *a, CCamera *b, float t);
    /* debug.cpp */
    void printView();
    static float GetStickX(int pad);
    static float GetStickY(int pad);
    static float GetSubStickX(int pad);
    static float GetSubStickY(int pad);
    void debugView(int pad);

    Vec m_pos;    /* 0x00 eye */
    Vec m_up;     /* 0x0C */
    Vec m_target; /* 0x18 look-at point */
};

class CDebugCamera : public CCamera {
public:
    CDebugCamera();
    void update(CCamera *camera, int camBit);
    void setCamera(CCamera *camera);

    u8 m_flag80 : 1; /* 0x24 */
    u8 m_flag40 : 1;
    u8 m_flag20 : 1;
};

#endif
