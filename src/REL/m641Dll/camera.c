#include "REL/m641Dll/m641.h"
#include "math.h"
#include "humath.h"

M641CAMERA lbl_1_data_0[2][2] = {
    {
        { HU3D_CAM0, 15.0f, 10.0f, 15000.0f, 2.2857144f, 0.0f, 0.0f, 640.0f, 280.0f, 0.0f, 1.0f,
            0, 0, 640, 238, { 0.0f, 210.0f, 2400.0f }, { 0.0f, 1.0f, 0.0f }, { 0.0f, 210.0f, 0.0f } },
        { HU3D_CAM1, 15.0f, 10.0f, 15000.0f, 2.2857144f, 0.0f, 200.0f, 640.0f, 280.0f, 0.0f, 1.0f,
            0, 242, 640, 238, { 0.0f, 220.0f, 2400.0f }, { 0.0f, 1.0f, 0.0f }, { 0.0f, 220.0f, 0.0f } },
    },
    {
        { HU3D_CAM0, 15.0f, 10.0f, 15000.0f, 2.2857144f, 0.0f, 0.0f, 640.0f, 280.0f, 0.0f, 1.0f,
            0, 0, 640, 238, { 0.0f, 207.0f, 2297.0f }, { 0.0f, 1.0f, 0.0f }, { 0.0f, 207.0f, 0.0f } },
        { HU3D_CAM1, 15.0f, 10.0f, 15000.0f, 2.2857144f, 0.0f, 200.0f, 640.0f, 280.0f, 0.0f, 1.0f,
            0, 242, 640, 238, { 0.0f, 207.0f, 2297.0f }, { 0.0f, 1.0f, 0.0f }, { 0.0f, 207.0f, 0.0f } },
    },
};

HuVecF fn_1_10BC(HuVecF *start, HuVecF *end, s16 maxTime, s16 time)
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

void fn_1_126C(void)
{
    s16 i;
    s16 nightF;

    if (lbl_1_bss_7DC == 0) {
        nightF = 0;
    }
    else {
        nightF = 1;
    }
    for (i = 0; i < 2; i++) {
        Hu3DCameraCreate(lbl_1_data_0[nightF][i].bit);
        Hu3DCameraPerspectiveSet(lbl_1_data_0[nightF][i].bit, lbl_1_data_0[nightF][i].fov, lbl_1_data_0[nightF][i].near,
            lbl_1_data_0[nightF][i].far, lbl_1_data_0[nightF][i].aspect);
        Hu3DCameraViewportSet(lbl_1_data_0[nightF][i].bit, lbl_1_data_0[nightF][i].vpX, lbl_1_data_0[nightF][i].vpY,
            lbl_1_data_0[nightF][i].vpW, lbl_1_data_0[nightF][i].vpH, lbl_1_data_0[nightF][i].vpNearZ,
            lbl_1_data_0[nightF][i].vpFarZ);
        Hu3DCameraScissorSet(lbl_1_data_0[nightF][i].bit, lbl_1_data_0[nightF][i].scissorX, lbl_1_data_0[nightF][i].scissorY,
            lbl_1_data_0[nightF][i].scissorW, lbl_1_data_0[nightF][i].scissorH);
        Hu3DCameraPosSetV(lbl_1_data_0[nightF][i].bit, &lbl_1_data_0[nightF][i].pos, &lbl_1_data_0[nightF][i].up,
            &lbl_1_data_0[nightF][i].target);
    }
}
