#include "REL/m625Dll/m625.h"
#include "math.h"
#include "humath.h"

M625CAMERA lbl_1_data_0 = { HU3D_CAM0, 25.0f, 10.0f, 10000.0f, 1.2f, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f,
    { 0.0f, 0.0f, 1000.0f }, { 0.0f, 1.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } };

M625CAMERAPOS lbl_1_data_50 = { { 0.0f, 0.0f, 3300.0f }, { 0.0f, 1.0f, 0.0f }, { 0.0f, -100.0f, -265.0f } };

M625CAMERAPOS lbl_1_data_74[2] = {
    { { 0.0f, 170.0f, 1500.0f }, { 0.0f, 1.0f, 0.0f }, { 0.0f, 170.0f, 0.0f } },
    { { 0.0f, -350.0f, 1500.0f }, { 0.0f, 1.0f, 0.0f }, { 0.0f, -350.0f, 0.0f } },
};

M625CAMERAPOS lbl_1_data_BC[2] = {
    { { 0.0f, 170.0f, 1500.0f }, { 0.0f, 1.0f, 0.0f }, { 0.0f, 170.0f, 0.0f } },
    { { 0.0f, 0.0f, 2000.0f }, { 0.0f, 1.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
};

HuVecF fn_1_0(HuVecF start, HuVecF end, s16 maxTime, s16 time)
{
    HuVecF pos;
    f32 t = HuCos((180.0f / maxTime) * time);

    t = 1.0f - (0.5f * (1.0f + t));
    pos.x = end.x - start.x;
    pos.y = end.y - start.y;
    pos.z = end.z - start.z;
    pos.x *= t;
    pos.y *= t;
    pos.z *= t;
    pos.x += start.x;
    pos.y += start.y;
    pos.z += start.z;
    return pos;
}

void fn_1_1B0(void)
{
    lbl_1_data_0.pos = lbl_1_data_50.pos;
    lbl_1_data_0.up = lbl_1_data_50.up;
    lbl_1_data_0.target = lbl_1_data_50.target;
    Hu3DCameraCreate(lbl_1_data_0.bit);
    Hu3DCameraViewportSet(lbl_1_data_0.bit, lbl_1_data_0.vpX, lbl_1_data_0.vpY, lbl_1_data_0.vpW, lbl_1_data_0.vpH,
        lbl_1_data_0.vpNearZ, lbl_1_data_0.vpFarZ);
    Hu3DCameraPerspectiveSet(lbl_1_data_0.bit, lbl_1_data_0.fov, lbl_1_data_0.near, lbl_1_data_0.far, lbl_1_data_0.aspect);
    Hu3DCameraScissorSet(lbl_1_data_0.bit, lbl_1_data_0.vpX, lbl_1_data_0.vpY, lbl_1_data_0.vpW, lbl_1_data_0.vpH);
    lbl_1_data_0.pos = lbl_1_data_74[0].pos;
    lbl_1_data_0.up = lbl_1_data_74[0].up;
    lbl_1_data_0.target = lbl_1_data_74[0].target;
    Hu3DCameraPosSetV(lbl_1_data_0.bit, &lbl_1_data_0.pos, &lbl_1_data_0.up, &lbl_1_data_0.target);
}

u8 fn_1_41C(s16 time)
{
    HuVecF pos;
    HuVecF target;
    s16 stepTime;

    if (time < 60) {
        stepTime = time;
    } else if (time < 120) {
        stepTime = time - 60;
        pos = fn_1_0(lbl_1_data_74[0].pos, lbl_1_data_74[1].pos, 59, stepTime);
        target = fn_1_0(lbl_1_data_74[0].target, lbl_1_data_74[1].target, 59, stepTime);
        lbl_1_data_0.pos = pos;
        lbl_1_data_0.target = target;
        Hu3DCameraPosSetV(lbl_1_data_0.bit, &lbl_1_data_0.pos, &lbl_1_data_0.up, &lbl_1_data_0.target);
    } else if (time < 180) {
        stepTime = time - 120;
    } else if (time < 240) {
        stepTime = time - 180;
        pos = fn_1_0(lbl_1_data_74[1].pos, lbl_1_data_50.pos, 59, stepTime);
        target = fn_1_0(lbl_1_data_74[1].target, lbl_1_data_50.target, 59, stepTime);
        lbl_1_data_0.pos = pos;
        lbl_1_data_0.target = target;
        Hu3DCameraPosSetV(lbl_1_data_0.bit, &lbl_1_data_0.pos, &lbl_1_data_0.up, &lbl_1_data_0.target);
        lbl_1_data_0.fov -= 5.0f / 60.0f;
        Hu3DCameraPerspectiveSet(lbl_1_data_0.bit, lbl_1_data_0.fov, lbl_1_data_0.near, lbl_1_data_0.far, lbl_1_data_0.aspect);
    } else if (time < 300) {
        stepTime = time - 240;
    } else {
        lbl_1_data_0.pos = lbl_1_data_50.pos;
        lbl_1_data_0.up = lbl_1_data_50.up;
        lbl_1_data_0.target = lbl_1_data_50.target;
        Hu3DCameraPosSetV(lbl_1_data_0.bit, &lbl_1_data_0.pos, &lbl_1_data_0.up, &lbl_1_data_0.target);
        return TRUE;
    }
    return FALSE;
}

void fn_1_CB0(void)
{
}

u8 fn_1_CB4(s16 time)
{
    HuVecF pos;
    HuVecF target;
    s16 stepTime;

    if (time < 30) {
        stepTime = time;
    } else if (time < 70) {
        stepTime = time - 30;
        if (lbl_1_bss_814 == 0) {
            pos = fn_1_0(lbl_1_data_50.pos, lbl_1_data_BC[0].pos, 40, stepTime);
            target = fn_1_0(lbl_1_data_50.target, lbl_1_data_BC[0].target, 40, stepTime);
        } else {
            pos = fn_1_0(lbl_1_data_50.pos, lbl_1_data_BC[1].pos, 40, stepTime);
            target = fn_1_0(lbl_1_data_50.target, lbl_1_data_BC[1].target, 40, stepTime);
        }
        lbl_1_data_0.pos = pos;
        lbl_1_data_0.target = target;
        Hu3DCameraPosSetV(lbl_1_data_0.bit, &lbl_1_data_0.pos, &lbl_1_data_0.up, &lbl_1_data_0.target);
    } else {
        return TRUE;
    }
    return FALSE;
}

/* The point at depth z on the line from the camera through pos */
HuVecF fn_1_1398(HuVecF pos, f32 z)
{
    HuVecF work;
    HuVecF normal = { 0.0f, 0.0f, 1.0f };
    HuVecF plane = { 0.0f, 0.0f, 0.0f };
    HuVecF result = { 0.0f, 0.0f, 0.0f };
    HuVecF dir;
    f32 t;
    f32 dirDot;
    f32 dot;

    plane.z = z;
    dir.x = lbl_1_data_0.pos.x - pos.x;
    dir.y = lbl_1_data_0.pos.y - pos.y;
    dir.z = lbl_1_data_0.pos.z - pos.z;
    work.x = plane.x - pos.x;
    work.y = plane.y - pos.y;
    work.z = plane.z - pos.z;
    dot = work.x * normal.x + work.y * normal.y + work.z * normal.z;
    dirDot = dir.x * normal.x + dir.y * normal.y + dir.z * normal.z;
    if (0.0 == dirDot) {
        return result;
    }
    if (0.0f != dot && 0.0f != dirDot) {
        t = dot / dirDot;
    } else {
        t = 0.0f;
    }
    result.x = pos.x + t * dir.x;
    result.y = pos.y + t * dir.y;
    result.z = pos.z + t * dir.z;
    return result;
}
