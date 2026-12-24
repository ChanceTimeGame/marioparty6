#include "REL/m613Dll/m613.h"
#include "math.h"
#include "humath.h"

M613_CAMERA lbl_1_data_178 = { HU3D_CAM0, 15.0f, 10.0f, 10000.0f, 1.2f, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f,
    { 0.0f, 0.0f, 1000.0f }, { 0.0f, 1.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } };

M613_CAMERA_POS lbl_1_data_1C8 = { { 0.0f, 3300.0f, 3712.5f }, { 0.0f, 1.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } };

M613_CAMERA_POS lbl_1_data_1EC = { { 0.0f, 430.0f, 900.0f }, { 0.0f, 1.0f, 0.0f }, { 0.0f, 180.0f, -110.0f } };

HuVecF fn_1_EE98(HuVecF *start, HuVecF *end, s16 maxTime, s16 time)
{
    HuVecF pos;
    f32 t = HuCos((180.0f / maxTime) * time);

    t = 1.0f - (0.5f * (1.0f + t));
    pos.x = end->x - start->x;
    pos.y = end->y - start->y;
    pos.z = end->z - start->z;
    pos.x *= t;
    pos.y *= t;
    pos.z *= t;
    pos.x += start->x;
    pos.y += start->y;
    pos.z += start->z;
    return pos;
}

void fn_1_F048(void)
{
    Hu3DCameraCreate(lbl_1_data_178.bit);
    Hu3DCameraViewportSet(lbl_1_data_178.bit, lbl_1_data_178.vpX, lbl_1_data_178.vpY, lbl_1_data_178.vpW, lbl_1_data_178.vpH,
        lbl_1_data_178.vpNearZ, lbl_1_data_178.vpFarZ);
    Hu3DCameraPerspectiveSet(lbl_1_data_178.bit, lbl_1_data_178.fov, lbl_1_data_178.near, lbl_1_data_178.far, lbl_1_data_178.aspect);
    Hu3DCameraScissorSet(lbl_1_data_178.bit, lbl_1_data_178.vpX, lbl_1_data_178.vpY, lbl_1_data_178.vpW, lbl_1_data_178.vpH);
    lbl_1_data_178.pos = lbl_1_data_1C8.pos;
    lbl_1_data_178.up = lbl_1_data_1C8.up;
    lbl_1_data_178.target = lbl_1_data_1C8.target;
    Hu3DCameraPosSetV(lbl_1_data_178.bit, &lbl_1_data_178.pos, &lbl_1_data_178.up, &lbl_1_data_178.target);
}

u8 fn_1_F23C(s16 time)
{
    s16 stepTime;

    if (time < 60) {
        stepTime = time;
    } else if (time < 180) {
        stepTime = time - 60;
    } else if (time < 230) {
        stepTime = time - 180;
    } else {
        return TRUE;
    }
    return FALSE;
}

void fn_1_F2A0(void)
{
}

void fn_1_F2A4(void)
{
    lbl_1_data_178.pos = lbl_1_data_1EC.pos;
    lbl_1_data_178.up = lbl_1_data_1EC.up;
    lbl_1_data_178.target = lbl_1_data_1EC.target;
    lbl_1_data_178.fov = 40.0f;
    Hu3DCameraPerspectiveSet(lbl_1_data_178.bit, lbl_1_data_178.fov, lbl_1_data_178.near, lbl_1_data_178.far, lbl_1_data_178.aspect);
    Hu3DCameraPosSetV(lbl_1_data_178.bit, &lbl_1_data_178.pos, &lbl_1_data_178.up, &lbl_1_data_178.target);
}
