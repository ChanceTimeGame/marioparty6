#include "REL/m633dll/m633.h"
#include "math.h"

u32 lbl_1_data_1B8[6] = {
    DATANUM(DATA_m633, 0x0C),
    DATANUM(DATA_m633, 0x0D),
    DATANUM(DATA_m633, 0x0E),
    DATANUM(DATA_m633, 0x0F),
    DATANUM(DATA_m633, 0x14),
    DATANUM(DATA_m633, 0x15),
};

u32 lbl_1_data_1D0[4] = {
    DATANUM(DATA_m633, 0x19),
    DATANUM(DATA_m633, 0x1B),
    DATANUM(DATA_m633, 0x1A),
    DATANUM(DATA_m633, 0x18),
};

unsigned int lbl_1_data_1E0[16] = {
    DATANUM(DATA_mariomot, 0x00),
    DATANUM(DATA_mariomot, 0x01),
    DATANUM(DATA_mariomot, 0x02),
    DATANUM(DATA_mariomot, 0x03),
    DATANUM(DATA_mariomot, 0x04),
    DATANUM(DATA_mariomot, 0x06),
    DATANUM(DATA_mariomot, 0x28),
    DATANUM(DATA_mariomot, 0x23),
    DATANUM(DATA_mariomot, 0x0A),
    DATANUM(DATA_mariomot, 0x09),
    DATANUM(DATA_mariomot, 0x1E),
    DATANUM(DATA_mariomot, 0x14),
    DATANUM(DATA_mariomot, 0x3D),
    DATANUM(DATA_mario, 0x56),
    DATANUM(DATA_mariomot, 0x18),
    0,
};

unsigned int lbl_1_data_220[16] = {
    DATANUM(DATA_mariomot, 0x00),
    DATANUM(DATA_mariomot, 0x01),
    DATANUM(DATA_mariomot, 0x02),
    DATANUM(DATA_mariomot, 0x03),
    DATANUM(DATA_mariomot, 0x04),
    DATANUM(DATA_mariomot, 0x26),
    DATANUM(DATA_mariomot, 0x28),
    DATANUM(DATA_mariomot, 0x23),
    DATANUM(DATA_mariomot, 0x0A),
    DATANUM(DATA_mariomot, 0x09),
    DATANUM(DATA_mariomot, 0x1E),
    DATANUM(DATA_mariomot, 0x14),
    DATANUM(DATA_mariomot, 0x3D),
    DATANUM(DATA_mario, 0x56),
    DATANUM(DATA_mariomot, 0x18),
    0,
};

s32 lbl_1_data_260[4] = { 100, 70, 30, 0 };
s32 lbl_1_data_270[4] = { 20, 45, 55, 100 };
s32 lbl_1_data_280[4] = { 15, 25, 40, 100 };


/* MSL's sqrtf with plain constants (0.5 and 3.0 sit in this unit's .rodata pool) */
static inline float M633Sqrtf(float x)
{
    const double _half = .5;
    const double _three = 3.0;
    volatile float y;
    if (x > 0.0f) {
        double guess = __frsqrte((double)x);
        guess = _half * guess * (_three - guess * guess * x);
        guess = _half * guess * (_three - guess * guess * x);
        guess = _half * guess * (_three - guess * guess * x);
        y = (float)(x * guess);
        return y;
    }
    return x;
}

void fn_1_73D8(OMOBJ *obj)
{
    HuVecF pos;
    HuVecF target;
    HuVecF up;
    HuVecF dir;
    HuVecF camPos;
    HuVecF camTarget;
    HuVecF newUp;
    HuVecF camUp;
    HuVecF axis;
    float rotX;
    float rotY;
    float rotZ;

    lbl_1_bss_0.camTime = Hu3DMotionTimeGet(lbl_1_bss_0.camMotNo);
    Hu3DCameraPosGet(1, &pos, &up, &target);
    Center = target;
    dir.x = pos.x - target.x;
    dir.y = pos.y - target.y;
    dir.z = pos.z - target.z;
    CRot.x = HuAtan(-dir.y, M633Sqrtf((dir.x * dir.x) + (dir.z * dir.z)));
    CRot.y = HuAtan(dir.x, dir.z);
    CRot.z = 0.0f;
    CZoom = M633Sqrtf((dir.z * dir.z) + ((dir.x * dir.x) + (dir.y * dir.y)));
    rotX = CRot.x;
    rotY = CRot.y;
    rotZ = CRot.z;
    camPos.x = Center.x + (CZoom * (HuSin(rotY) * HuCos(rotX)));
    camPos.y = Center.y + (CZoom * -HuSin(rotX));
    camPos.z = Center.z + (CZoom * (HuCos(rotY) * HuCos(rotX)));
    camTarget.x = Center.x;
    camTarget.y = Center.y;
    camTarget.z = Center.z;
    camUp.x = HuSin(rotY) * HuSin(rotX);
    camUp.y = HuCos(rotX);
    camUp.z = HuCos(rotY) * HuSin(rotX);
    PSVECSubtract(&camPos, &camTarget, &axis);
    PSVECNormalize(&axis, &axis);
    newUp.x = (camUp.x * ((axis.x * axis.x) + ((1.0f - (axis.x * axis.x)) * HuCos(rotZ))))
        + (camUp.y * (((axis.x * axis.y) * (1.0 - HuCos(rotZ))) - (axis.z * HuSin(rotZ))))
        + (camUp.z * (((axis.x * axis.z) * (1.0 - HuCos(rotZ))) + (axis.y * HuSin(rotZ))));
    newUp.y = (camUp.y * ((axis.y * axis.y) + ((1.0f - (axis.y * axis.y)) * HuCos(rotZ))))
        + (camUp.x * (((axis.x * axis.y) * (1.0 - HuCos(rotZ))) + (axis.z * HuSin(rotZ))))
        + (camUp.z * (((axis.y * axis.z) * (1.0 - HuCos(rotZ))) - (axis.x * HuSin(rotZ))));
    newUp.z = (camUp.z * ((axis.z * axis.z) + ((1.0f - (axis.z * axis.z)) * HuCos(rotZ))))
        + ((camUp.x * (((axis.x * axis.z) * (1.0 - HuCos(rotZ))) - (axis.y * HuSin(rotZ))))
        + (camUp.y * (((axis.y * axis.z) * (1.0 - HuCos(rotZ))) + (axis.x * HuSin(rotZ)))));
    PSVECNormalize(&newUp, &newUp);
    Hu3DCameraPosSet(1, camPos.x, camPos.y, camPos.z, newUp.x, newUp.y, newUp.z, camTarget.x, camTarget.y, camTarget.z);
}

void fn_1_7E70(s32 camNo)
{
    HU3D_MOTIONID motId = lbl_1_bss_0.camMot[camNo];
    HU3D_MODELID mdlId = lbl_1_bss_0.camId[camNo];

    Hu3DCameraMotionStart(mdlId, HU3D_CAM0);
    lbl_1_bss_0.camTime = 0.0f;
    lbl_1_bss_0.camSpeed = Hu3DMotionMaxTimeGet(mdlId);
    if (lbl_1_bss_0.camMotNo != -1) {
        Hu3DCameraMotionOff(lbl_1_bss_0.camMotNo);
    }
    lbl_1_bss_0.camMotNo = mdlId;
    Hu3DCameraMotionOn(mdlId, HU3D_CAM0);
}

s32 fn_1_7F40(void)
{
    return Hu3DMotionEndCheck(lbl_1_bss_0.camMotNo);
}
