/* Camera moves between the fixed views */
/* Retail does not carry math.h's sqrtf statics in this file's .rodata:
 * keep include/math.h out and declare what this file uses. */
#define _MATH_H
#define M_PI 3.141592653589793
double sin(double x);
#include "REL/mgmbingodll/mgmbingo.h"
#include "humath.h"
#include "game/hsfex.h"

#define CAMERA_VIEW_MAX 6

/* .bss comes out in reverse definition order */
BINGO_CAMERA_VIEW lbl_1_bss_AC;
OMOBJ *lbl_1_bss_A8;

BINGO_CAMERA_VIEW lbl_1_data_0[CAMERA_VIEW_MAX] = {
    { { 0.0f, 2800.0f, 1600.0f }, { 0.0f, 2400.0f, 220.0f } },
    { { 0.0f, 870.0f, 2500.0f }, { 0.0f, 870.0f, 220.0f } },
    { { -200.0f, 1070.0f, 1500.0f }, { -200.0f, 1070.0f, 220.0f } },
    { { 200.0f, 1070.0f, 1500.0f }, { 200.0f, 1070.0f, 220.0f } },
    { { -200.0f, 770.0f, 1500.0f }, { -200.0f, 770.0f, 220.0f } },
    { { 200.0f, 770.0f, 1500.0f }, { 200.0f, 770.0f, 220.0f } },
};

void fn_1_E9C(void)
{
    Hu3DCameraCreate(HU3D_CAM0);
    Hu3DCameraPerspectiveSet(HU3D_CAM0, 20.0f, 10.0f, 5000.0f, 1.2f);
    Hu3DCameraViewportSet(HU3D_CAM0, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraPosSet(HU3D_CAM0, 0.0f, 150.0f, 5000.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    lbl_1_bss_A8 = omAddObj(lbl_1_bss_B00, 0xF00, 0, 0, fn_1_10CC);
    lbl_1_bss_A8->work[0] = 1;
    lbl_1_bss_A8->work[1] = 1;
    lbl_1_bss_A8->work[2] = 1;
    lbl_1_bss_AC = lbl_1_data_0[lbl_1_bss_A8->work[0]];
}

void fn_1_1088(void)
{
}

void fn_1_108C(s16 viewNo, s16 time)
{
    lbl_1_bss_A8->work[0] = viewNo;
    lbl_1_bss_A8->work[1] = time;
    lbl_1_bss_A8->work[2] = 0;
}

void fn_1_10CC(OMOBJ *obj)
{
    if (obj->work[0] < CAMERA_VIEW_MAX) {
        fn_1_1214(&Hu3DCamera[0], &lbl_1_bss_AC.pos, &lbl_1_bss_AC.target,
            &lbl_1_data_0[obj->work[0]].pos, &lbl_1_data_0[obj->work[0]].target,
            obj->work[1], obj->work[2]);
        obj->work[2]++;
        if (obj->work[2] > obj->work[1]) {
            obj->work[1] = obj->work[2] = 1;
            lbl_1_bss_AC = lbl_1_data_0[lbl_1_bss_A8->work[0]];
        }
    }
}

void fn_1_1214(HU3D_CAMERA *cameraP, HuVecF *posStart, HuVecF *targetStart, HuVecF *posEnd, HuVecF *targetEnd, float maxTime, float time)
{
    float timeTbl[4];
    float value[4];
    float diff;

    timeTbl[0] = -1.0f * maxTime;
    timeTbl[1] = 0.0f;
    timeTbl[2] = maxTime;
    timeTbl[3] = 2.0f * maxTime;
    time = maxTime * HuSin(90.0f * (time / maxTime));
    diff = posEnd->x - posStart->x;
    value[0] = posStart->x - diff;
    value[1] = posStart->x;
    value[2] = posEnd->x;
    value[3] = posEnd->x + diff;
    cameraP->pos.x = InterpolateBMLine(value, timeTbl, time);
    diff = posEnd->y - posStart->y;
    value[0] = posStart->y - diff;
    value[1] = posStart->y;
    value[2] = posEnd->y;
    value[3] = posEnd->y + diff;
    cameraP->pos.y = InterpolateBMLine(value, timeTbl, time);
    diff = posEnd->z - posStart->z;
    value[0] = posStart->z - diff;
    value[1] = posStart->z;
    value[2] = posEnd->z;
    value[3] = posEnd->z + diff;
    cameraP->pos.z = InterpolateBMLine(value, timeTbl, time);
    diff = targetEnd->x - targetStart->x;
    value[0] = targetStart->x - diff;
    value[1] = targetStart->x;
    value[2] = targetEnd->x;
    value[3] = targetEnd->x + diff;
    cameraP->target.x = InterpolateBMLine(value, timeTbl, time);
    diff = targetEnd->y - targetStart->y;
    value[0] = targetStart->y - diff;
    value[1] = targetStart->y;
    value[2] = targetEnd->y;
    value[3] = targetEnd->y + diff;
    cameraP->target.y = InterpolateBMLine(value, timeTbl, time);
    diff = targetEnd->z - targetStart->z;
    value[0] = targetStart->z - diff;
    value[1] = targetStart->z;
    value[2] = targetEnd->z;
    value[3] = targetEnd->z + diff;
    cameraP->target.z = InterpolateBMLine(value, timeTbl, time);
}
