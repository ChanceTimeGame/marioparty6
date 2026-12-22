/* Camera moves between the stage's fixed views */
/* Retail does not carry math.h's sqrtf statics in this file's .rodata:
 * keep include/math.h out and declare what this file uses. */
#define _MATH_H
#define M_PI 3.141592653589793
double sin(double x);
#include "REL/mgmtournamentdll/mgmtournament.h"
#include "humath.h"

typedef struct MgtCameraView_s {
    HuVecF pos;
    HuVecF target;
} MGT_CAMERA_VIEW;

static void fn_1_14C8(OMOBJ *obj);
static void fn_1_16F8(HU3D_CAMERA *cameraP, HuVecF *posStart, HuVecF *targetStart, HuVecF *posEnd, HuVecF *targetEnd, float maxTime, float time);

HU3D_MOTIONID lbl_1_bss_C6;
HU3D_MODELID lbl_1_bss_C4;
MGT_CAMERA_VIEW lbl_1_bss_AC;
OMOBJ *lbl_1_bss_A8;

s32 lbl_1_data_0 = DATANUM(DATA_mgmtournament, 9);
MGT_CAMERA_VIEW lbl_1_data_4[13] = {
    { { 0.0f, -1120.0f, 3960.0f }, { 0.0f, -1500.0f, 230.0f } },
    { { 0.0f, 100.0f, 3960.0f }, { 0.0f, -300.0f, 230.0f } },
    { { 0.0f, 240.0f, 3900.0f }, { 0.0f, 100.0f, 230.0f } },
    { { -400.0f, 350.0f, 2400.0f }, { -400.0f, 210.0f, 230.0f } },
    { { -400.0f, 500.0f, 3000.0f }, { -400.0f, 360.0f, 230.0f } },
    { { 400.0f, 350.0f, 2400.0f }, { 400.0f, 210.0f, 230.0f } },
    { { 400.0f, 500.0f, 3000.0f }, { 400.0f, 360.0f, 230.0f } },
    { { 0.0f, 350.0f, 2400.0f }, { 0.0f, 210.0f, 230.0f } },
    { { 0.0f, 0.0f, 3200.0f }, { 0.0f, -140.0f, 230.0f } },
    { { 0.0f, 850.0f, 2000.0f }, { 0.0f, 710.0f, -220.0f } },
    { { 0.0f, 1000.0f, 2600.0f }, { 0.0f, 860.0f, -220.0f } },
    { { 0.0f, 1450.0f, 1535.0f }, { 0.0f, 1030.0f, -1050.0f } },
    { { 0.0f, 50.0f, 6390.0f }, { 0.0f, 150.0f, 0.0f } },
};

void fn_1_E9C(void)
{
    Hu3DCameraCreate(HU3D_CAM0);
    Hu3DCameraPerspectiveSet(HU3D_CAM0, 20.0f, 20.0f, 10000.0f, 1.2f);
    Hu3DCameraViewportSet(HU3D_CAM0, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    lbl_1_bss_C6 = Hu3DMotionCreateData(lbl_1_data_0);
    lbl_1_bss_C4 = Hu3DModelCameraCreate(lbl_1_bss_C6, HU3D_CAM0);
    Hu3DCameraMotionOn(lbl_1_bss_C4, HU3D_CAM0);
    Hu3DModelAttrSet(lbl_1_bss_C4, MGT_MOTATTR_PAUSE_ALL);
    Hu3DMotionTimeSet(lbl_1_bss_C4, 0.0f);
    lbl_1_bss_A8 = NULL;
}

void fn_1_FE8(void)
{
    Hu3DCameraMotionOff(lbl_1_bss_C4);
    Hu3DModelKill(lbl_1_bss_C4);
    lbl_1_bss_C4 = 0;
    lbl_1_bss_A8 = omAddObj(lbl_1_bss_12C, 0xF00, 0, 0, fn_1_14C8);
    lbl_1_bss_A8->work[0] = MgGameNo;
    lbl_1_bss_A8->work[1] = 1;
    lbl_1_bss_A8->work[2] = 1;
    lbl_1_bss_AC = lbl_1_data_4[lbl_1_bss_A8->work[0]];
    Hu3DCamera[0].near = 20.0f;
    Hu3DCamera[0].far = 10000.0f;
}

void fn_1_1134(void)
{
}

void fn_1_1138(void)
{
    HU3D_CAMERA camera;
    float time;
    float maxTime;

    Hu3DCameraMotionStart(lbl_1_bss_C4, HU3D_CAM0);
    Hu3DModelAttrReset(lbl_1_bss_C4, MGT_MOTATTR_PAUSE_ALL);
    Hu3DMotionTimeSet(lbl_1_bss_C4, 0.0f);
    time = 0.0f;
    maxTime = 1.0f;
    while (time < maxTime) {
        HuPrcVSleep();
        time = 1.0f + Hu3DMotionTimeGet(lbl_1_bss_C4);
        maxTime = Hu3DMotionMaxTimeGet(lbl_1_bss_C4);
    }
    Hu3DModelAttrSet(lbl_1_bss_C4, MGT_MOTATTR_PAUSE_ALL);
    Hu3DCameraMotionOff(lbl_1_bss_C4);
    Hu3DModelKill(lbl_1_bss_C4);
    lbl_1_bss_C4 = 0;
    camera = Hu3DCamera[0];
    lbl_1_bss_A8 = omAddObj(lbl_1_bss_12C, 0xF00, 0, 0, fn_1_14C8);
    lbl_1_bss_A8->work[0] = 0;
    lbl_1_bss_A8->work[1] = 1;
    lbl_1_bss_A8->work[2] = 1;
    lbl_1_bss_AC = lbl_1_data_4[lbl_1_bss_A8->work[0]];
    camera.near = 20.0f;
    camera.far = 10000.0f;
    Hu3DCamera[0] = camera;
    HuPrcVSleep();
}

void fn_1_13A4(s32 time)
{
    s16 round;

    round = fn_1_A42C();
    if (round == 0) {
        fn_1_143C(3, time);
    } else if (round == 1) {
        fn_1_143C(5, time);
    } else if (round == 2) {
        fn_1_143C(7, time);
    } else {
        fn_1_143C(9, time);
    }
}

void fn_1_143C(s16 viewNo, s32 time)
{
    lbl_1_bss_A8->work[0] = viewNo;
    lbl_1_bss_A8->work[1] = time;
    lbl_1_bss_A8->work[2] = 0;
    lbl_1_bss_AC.pos = Hu3DCamera[0].pos;
    lbl_1_bss_AC.target = Hu3DCamera[0].target;
}

static void fn_1_14C8(OMOBJ *obj)
{
    HuVecF pos;
    HuVecF up;
    HuVecF target;
    HuVecF center;

    if (obj->work[0] < 13) {
        fn_1_16F8(&Hu3DCamera[0], &lbl_1_bss_AC.pos, &lbl_1_bss_AC.target,
            &lbl_1_data_4[obj->work[0]].pos, &lbl_1_data_4[obj->work[0]].target,
            obj->work[1], obj->work[2]);
        obj->work[2]++;
        if (obj->work[2] > obj->work[1]) {
            obj->work[1] = obj->work[2] = 1;
            lbl_1_bss_AC = lbl_1_data_4[lbl_1_bss_A8->work[0]];
        }
        MgGameNo = obj->work[0];
    }
    if (Hu3DCamera[0].pos.z >= 5000.0f) {
        Hu3DCamera[0].far = 20000.0f;
    }
    fn_1_7C78(&center);
    pos.x = center.x;
    pos.y = 5000.0f + center.y;
    pos.z = 1000.0f + center.z;
    up.x = 0.0f;
    up.y = 0.2f;
    up.z = -1.0f;
    target = center;
    Hu3DShadowPosSet(&pos, &up, &target);
}

static void fn_1_16F8(HU3D_CAMERA *cameraP, HuVecF *posStart, HuVecF *targetStart, HuVecF *posEnd, HuVecF *targetEnd, float maxTime, float time)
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
