/* The host character that walks between the stage's floors */
/* Retail does not carry math.h's sqrtf statics in this file's .rodata:
 * keep include/math.h out and declare what this file uses. */
#define _MATH_H
#define M_PI 3.141592653589793
double sin(double x);
#include "REL/mgmtournamentdll/mgmtournament.h"
#include "game/audio.h"
#include "humath.h"

static void fn_1_5B84(OMOBJ *obj);
static void fn_1_60F8(HuVecF *dst, HuVecF *ctrlStart, HuVecF *start, HuVecF *end, HuVecF *ctrlEnd, float maxTime, float time);

OMOBJ *lbl_1_bss_100;
u32 lbl_1_bss_FC;
HuVecF lbl_1_bss_F0;

HuVecF lbl_1_data_440[16] = {
    { 0.0f, -1350.0f, 1500.0f },
    { 0.0f, -300.0f, 1500.0f },
    { 0.0f, -300.0f, 400.0f },
    { -400.0f, 0.0f, 400.0f },
    { -400.0f, -25.0f, -200.0f },
    { -400.0f, 150.0f, -200.0f },
    { 400.0f, -25.0f, -200.0f },
    { 400.0f, 150.0f, -200.0f },
    { 0.0f, -25.0f, -200.0f },
    { 0.0f, 0.0f, -200.0f },
    { 0.0f, 450.0f, -200.0f },
    { 0.0f, 450.0f, -650.0f },
    { 0.0f, 600.0f, -650.0f },
    { 350.0f, 1000.0f, -650.0f },
    { 350.0f, 1000.0f, -1200.0f },
    { 700.0f, 1000.0f, -1000.0f },
};

void fn_1_5154(void)
{
    lbl_1_bss_100 = omAddObj(lbl_1_bss_12C, 0x1100, 2, 3, fn_1_5B84);
    lbl_1_bss_100->data = NULL;
    lbl_1_bss_100->work[0] = lbl_1_bss_100->work[1] = 0;
    lbl_1_bss_100->work[2] = 0;
    lbl_1_bss_100->work[3] = 1;
    lbl_1_bss_FC = 1;
    omSetStatBit(lbl_1_bss_100, OM_STAT_MODELPAUSE);
    lbl_1_bss_100->mdlId[0] = Hu3DModelCreateData(DATANUM(DATA_mgmtournament, 28));
    Hu3DModelCameraSet(lbl_1_bss_100->mdlId[0], HU3D_CAM0);
    Hu3DModelLayerSet(lbl_1_bss_100->mdlId[0], 2);
    Hu3DModelPosSetV(lbl_1_bss_100->mdlId[0], &lbl_1_data_440[lbl_1_bss_100->work[2]]);
    lbl_1_bss_F0 = lbl_1_data_440[lbl_1_bss_100->work[2]];
    Hu3DModelAttrSet(lbl_1_bss_100->mdlId[0], HU3D_MOTATTR_LOOP);
    Hu3DModelScaleSet(lbl_1_bss_100->mdlId[0], 1.2f, 1.2f, 1.2f);
    Hu3DLLightCreate(lbl_1_bss_100->mdlId[0], 0.0f, 1500.0f, 1500.0f, 0.0f, -0.1f, -1.0f, 204, 204, 204);
    lbl_1_bss_100->mdlId[1] = Hu3DModelCreateData(DATANUM(DATA_mgmtournament, 32));
    Hu3DModelCameraSet(lbl_1_bss_100->mdlId[1], HU3D_CAM0);
    Hu3DModelLayerSet(lbl_1_bss_100->mdlId[1], 2);
    Hu3DModelHookSet(lbl_1_bss_100->mdlId[0], "f-itemhook_R", lbl_1_bss_100->mdlId[1]);
    Hu3DModelAttrSet(lbl_1_bss_100->mdlId[1], HU3D_MOTATTR_LOOP);
    lbl_1_bss_100->mtnId[0] = Hu3DJointMotionData(lbl_1_bss_100->mdlId[0], DATANUM(DATA_mgmtournament, 29));
    Hu3DMotionSet(lbl_1_bss_100->mdlId[0], lbl_1_bss_100->mtnId[0]);
    lbl_1_bss_100->mtnId[1] = Hu3DJointMotionData(lbl_1_bss_100->mdlId[0], DATANUM(DATA_mgmtournament, 30));
    lbl_1_bss_100->mtnId[2] = Hu3DJointMotionData(lbl_1_bss_100->mdlId[0], DATANUM(DATA_mgmtournament, 31));
}

void fn_1_5590(void)
{
    s16 round = fn_1_A42C();

    if (round == 0) {
        lbl_1_bss_100->work[2] = 4;
    } else if (round == 1) {
        lbl_1_bss_100->work[2] = 6;
    } else if (round == 2) {
        lbl_1_bss_100->work[2] = 8;
    } else {
        lbl_1_bss_100->work[2] = 11;
    }
    Hu3DModelPosSetV(lbl_1_bss_100->mdlId[0], &lbl_1_data_440[lbl_1_bss_100->work[2]]);
    lbl_1_bss_F0 = lbl_1_data_440[lbl_1_bss_100->work[2]];
}

void fn_1_56B4(u16 onF)
{
    if (lbl_1_bss_100->work[1] == 0 && onF != 0) {
        lbl_1_bss_100->work[1] = 1;
    }
    if (lbl_1_bss_100->work[1] != 0 && onF == 0) {
        lbl_1_bss_100->work[1] = 2;
    }
}

void fn_1_5728(void)
{
    lbl_1_bss_100->work[0] = 1;
}

void fn_1_5740(s16 posNo, s16 time)
{
    if (lbl_1_bss_100->work[2] != posNo) {
        lbl_1_bss_100->work[2] = posNo;
        lbl_1_bss_100->work[3] = time;
        lbl_1_bss_FC = 0;
        Hu3DModelPosGet(lbl_1_bss_100->mdlId[0], &lbl_1_bss_F0);
    }
}

void fn_1_57E0(s16 time)
{
    s16 round = fn_1_A42C();

    if (round == 0 && lbl_1_bss_100->work[2] != 4) {
        fn_1_5740(3, time);
    } else if (round == 1) {
        fn_1_5740(6, time);
    } else if (round == 2) {
        fn_1_5740(8, time);
    } else if (round == 3) {
        if (lbl_1_bss_100->work[2] != 11) {
            fn_1_5740(10, time);
        }
    }
}

void fn_1_5A44(s16 time)
{
    s16 round = fn_1_A42C();

    if (round == 0) {
        fn_1_5740(4, time);
        HuPrcSleep(time);
    }
    if (round == 3) {
        fn_1_5740(11, time);
        HuPrcSleep(time);
    }
}

static void fn_1_5B84(OMOBJ *obj)
{
    HuVecF pos;
    HuVecF ctrlStart;
    HuVecF start;
    HuVecF end;
    HuVecF ctrlEnd;

    Hu3DModelPosGet(obj->mdlId[0], &pos);
    start = lbl_1_bss_F0;
    end = lbl_1_data_440[obj->work[2]];
    ctrlStart = start;
    ctrlEnd = end;
    if (obj->work[2] == 2) {
        ctrlStart.y -= 500.0f;
        ctrlStart.z -= 500.0f;
        ctrlEnd.y -= 500.0f;
        ctrlEnd.z += 500.0f;
    }
    fn_1_60F8(&pos, &ctrlStart, &start, &end, &ctrlEnd, obj->work[3], lbl_1_bss_FC);
    Hu3DModelPosSetV(obj->mdlId[0], &pos);
    lbl_1_bss_FC++;
    if (lbl_1_bss_FC >= obj->work[3]) {
        lbl_1_bss_FC = 1;
        obj->work[3] = 1;
    }
    if (obj->work[1] != 0) {
        if (obj->work[1] == 1) {
            if (Hu3DMotionShiftIDGet(obj->mdlId[0]) < 0 && obj->mtnId[2] != Hu3DMotionIDGet(obj->mdlId[0])) {
                Hu3DMotionShiftSet(obj->mdlId[0], obj->mtnId[2], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
                Hu3DMotionSpeedSet(obj->mdlId[0], 1.0f);
                obj->work[0] = 0;
            }
            if (Hu3DMotionShiftIDGet(obj->mdlId[0]) < 0 && obj->mtnId[2] == Hu3DMotionIDGet(obj->mdlId[0])) {
                if (6.0f == Hu3DMotionTimeGet(obj->mdlId[0]) || 22.0f == Hu3DMotionTimeGet(obj->mdlId[0])
                    || 38.0f == Hu3DMotionTimeGet(obj->mdlId[0]) || 54.0f == Hu3DMotionTimeGet(obj->mdlId[0])
                    || 70.0f == Hu3DMotionTimeGet(obj->mdlId[0])) {
                    HuAudFXPlay(0x3AC);
                }
            }
        } else if (Hu3DMotionShiftIDGet(obj->mdlId[0]) < 0) {
            Hu3DModelAttrSet(obj->mdlId[0], HU3D_MOTATTR_PAUSE);
            Hu3DMotionShiftSet(obj->mdlId[0], obj->mtnId[0], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
            Hu3DMotionSpeedSet(obj->mdlId[0], 1.0f);
            obj->work[1] = 0;
            obj->work[0] = 0;
        }
    } else if (obj->work[0] != 0) {
        if (Hu3DMotionShiftIDGet(obj->mdlId[0]) < 0 && obj->mtnId[1] != Hu3DMotionIDGet(obj->mdlId[0])) {
            Hu3DMotionShiftSet(obj->mdlId[0], obj->mtnId[1], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
            Hu3DMotionSpeedSet(obj->mdlId[0], 2.0f);
        } else if (Hu3DMotionShiftIDGet(obj->mdlId[0]) < 0 && obj->mtnId[1] == Hu3DMotionIDGet(obj->mdlId[0])) {
            if (Hu3DData[obj->mdlId[0]].motSpeed + Hu3DMotionTimeGet(obj->mdlId[0]) >= Hu3DMotionMaxTimeGet(obj->mdlId[0])) {
                Hu3DMotionShiftSet(obj->mdlId[0], obj->mtnId[0], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
                Hu3DMotionSpeedSet(obj->mdlId[0], 1.0f);
                obj->work[0] = 0;
            }
        }
    }
}

static void fn_1_60F8(HuVecF *dst, HuVecF *ctrlStart, HuVecF *start, HuVecF *end, HuVecF *ctrlEnd, float maxTime, float time)
{
    float timeTbl[4];
    float value[4];

    timeTbl[0] = -1.0f * maxTime;
    timeTbl[1] = 0.0f;
    timeTbl[2] = maxTime;
    timeTbl[3] = 2.0f * maxTime;
    time = maxTime * HuSin(90.0f * (time / maxTime));
    value[0] = ctrlStart->x;
    value[1] = start->x;
    value[2] = end->x;
    value[3] = ctrlEnd->x;
    dst->x = InterpolateBMLine(value, timeTbl, time);
    value[0] = ctrlStart->y;
    value[1] = start->y;
    value[2] = end->y;
    value[3] = ctrlEnd->y;
    dst->y = InterpolateBMLine(value, timeTbl, time);
    value[0] = ctrlStart->z;
    value[1] = start->z;
    value[2] = end->z;
    value[3] = ctrlEnd->z;
    dst->z = InterpolateBMLine(value, timeTbl, time);
}
