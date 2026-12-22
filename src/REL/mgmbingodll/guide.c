/* text 0x10548-0x112B8, .rodata 0x240-0x290, .data 0xA60-0xAC8, .bss 0xAE0-0xAF8: the guide character that
   leads the game. */
/* Retail does not carry math.h's sqrtf statics in this file's .rodata:
 * keep include/math.h out and declare what this file uses. */
#define _MATH_H
#define M_PI 3.141592653589793
double sin(double x);
#include "REL/mgmbingodll/mgmbingo.h"
#include "game/audio.h"
#include "game/data.h"
#include "game/hsfex.h"
#include "game/memory.h"
#include "humath.h"
#include "string.h"
#include "datadir_enum.h"

s32 lbl_1_bss_AF4;
HuVecF lbl_1_bss_AE8;
OMOBJ *lbl_1_bss_AE4;
s16 lbl_1_bss_AE0; /* the pose held while a player opens a square: 1 start, 2 held, 3 end */

HuVecF lbl_1_data_A60[7] = {
    { 0.0f, 700.0f, 400.0f },
    { 3.0f, 700.0f, 400.0f },
    { 3.0f, 700.0f, 400.0f },
    { 3.0f, 1000.0f, 400.0f },
    { 3.0f, 1000.0f, 400.0f },
    { 250.0f, 2250.0f, 280.0f },
    { 250.0f, 2250.0f, -100.0f },
};

/* close to mgmrenshodll fn_1_78FC */
void fn_1_10548(void)
{
    lbl_1_bss_AE4 = omAddObjEx(lbl_1_bss_B00, 0x1200, 2, 4, OM_GRP_NONE, fn_1_10B04);
    lbl_1_bss_AE4->data = NULL;
    lbl_1_bss_AE4->work[0] = lbl_1_bss_AE4->work[1] = 0;
    lbl_1_bss_AE4->work[2] = 0;
    lbl_1_bss_AE4->work[3] = 1;
    lbl_1_bss_AF4 = 1;
    lbl_1_bss_AE4->stat |= OM_STAT_MODELPAUSE;
    lbl_1_bss_AE4->mdlId[0] = Hu3DModelCreateData(DATANUM(DATA_mgmbingo, 43));
    Hu3DModelCameraSet(lbl_1_bss_AE4->mdlId[0], 1);
    Hu3DModelLayerSet(lbl_1_bss_AE4->mdlId[0], 1);
    Hu3DModelPosSetV(lbl_1_bss_AE4->mdlId[0], &lbl_1_data_A60[lbl_1_bss_AE4->work[2]]);
    lbl_1_bss_AE8 = lbl_1_data_A60[lbl_1_bss_AE4->work[2]];
    Hu3DModelAttrSet(lbl_1_bss_AE4->mdlId[0], HU3D_MOTATTR_LOOP);
    Hu3DModelScaleSet(lbl_1_bss_AE4->mdlId[0], 1.0f, 1.0f, 1.0f);
    Hu3DLLightCreate(lbl_1_bss_AE4->mdlId[0], 0.0f, 1500.0f, 1500.0f, 0.0f, -0.1f, -1.0f, 204, 204, 204);
    lbl_1_bss_AE4->mdlId[1] = Hu3DModelCreateData(DATANUM(DATA_mgmbingo, 48));
    Hu3DModelHookSet(lbl_1_bss_AE4->mdlId[0], "f-itemhook_R", lbl_1_bss_AE4->mdlId[1]);
    lbl_1_bss_AE4->mtnId[0] = Hu3DJointMotionData(lbl_1_bss_AE4->mdlId[0], DATANUM(DATA_mgmbingo, 44));
    Hu3DMotionSet(lbl_1_bss_AE4->mdlId[0], lbl_1_bss_AE4->mtnId[0]);
    lbl_1_bss_AE4->mtnId[1] = Hu3DJointMotionData(lbl_1_bss_AE4->mdlId[0], DATANUM(DATA_mgmbingo, 45));
    lbl_1_bss_AE4->mtnId[2] = Hu3DJointMotionData(lbl_1_bss_AE4->mdlId[0], DATANUM(DATA_mgmbingo, 46));
    lbl_1_bss_AE4->mtnId[3] = Hu3DJointMotionData(lbl_1_bss_AE4->mdlId[0], DATANUM(DATA_mgmbingo, 47));
}

void fn_1_10970(u16 dispF)
{
    if (lbl_1_bss_AE4->work[1] == 0 && dispF) {
        lbl_1_bss_AE4->work[1] = 1;
    }
    if (lbl_1_bss_AE4->work[1] != 0 && !dispF) {
        lbl_1_bss_AE4->work[1] = 2;
    }
}

void fn_1_109E4(void)
{
    lbl_1_bss_AE4->work[0] = 1;
}

void fn_1_109FC(s16 onF)
{
    if (lbl_1_bss_AE0 == 0 && onF) {
        lbl_1_bss_AE0 = 1;
    } else if (lbl_1_bss_AE0 != 0 && !onF) {
        lbl_1_bss_AE0 = 3;
    }
}

void fn_1_10A64(s16 posNo, s16 maxTime)
{
    if (lbl_1_bss_AE4->work[2] != posNo) {
        lbl_1_bss_AE4->work[2] = posNo;
        lbl_1_bss_AE4->work[3] = maxTime;
        lbl_1_bss_AF4 = 0;
        Hu3DModelPosGet(lbl_1_bss_AE4->mdlId[0], &lbl_1_bss_AE8);
    }
}

void fn_1_10B04(OMOBJ *obj)
{
    HuVecF pos;
    HuVecF p0;
    HuVecF p1;
    HuVecF p2;
    HuVecF p3;

    Hu3DModelPosGet(obj->mdlId[0], &pos);
    p1 = lbl_1_bss_AE8;
    p2 = lbl_1_data_A60[obj->work[2]];
    p0 = p1;
    p3 = p2;
    fn_1_11138(&pos, &p0, &p1, &p2, &p3, obj->work[3], (u32)lbl_1_bss_AF4);
    Hu3DModelPosSetV(obj->mdlId[0], &pos);
    lbl_1_bss_AF4++;
    if (lbl_1_bss_AF4 >= obj->work[3]) {
        lbl_1_bss_AF4 = 1;
        obj->work[3] = 1;
    }
    if (lbl_1_bss_AE0 == 0) {
        if (obj->work[1] != 0) {
            if (obj->work[1] == 1) {
                if (Hu3DMotionShiftIDGet(obj->mdlId[0]) < 0 && obj->mtnId[2] != Hu3DMotionIDGet(obj->mdlId[0])) {
                    Hu3DMotionShiftSet(obj->mdlId[0], obj->mtnId[2], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
                    Hu3DMotionSpeedSet(obj->mdlId[0], 1.0f);
                    obj->work[0] = 0;
                }
                if (Hu3DMotionShiftIDGet(obj->mdlId[0]) < 0 && obj->mtnId[2] == Hu3DMotionIDGet(obj->mdlId[0])) {
                    if (Hu3DMotionTimeGet(obj->mdlId[0]) == 6.0f || Hu3DMotionTimeGet(obj->mdlId[0]) == 22.0f
                        || Hu3DMotionTimeGet(obj->mdlId[0]) == 38.0f || Hu3DMotionTimeGet(obj->mdlId[0]) == 54.0f
                        || Hu3DMotionTimeGet(obj->mdlId[0]) == 70.0f) {
                        HuAudFXPlay(940);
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
                if (Hu3DData[obj->mdlId[0]].motWork.speed + Hu3DMotionTimeGet(obj->mdlId[0]) >= Hu3DMotionMaxTimeGet(obj->mdlId[0])) {
                    Hu3DMotionShiftSet(obj->mdlId[0], obj->mtnId[0], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
                    Hu3DMotionSpeedSet(obj->mdlId[0], 1.0f);
                    obj->work[0] = 0;
                }
            }
        }
    } else if (lbl_1_bss_AE0 == 1) {
        Hu3DMotionShiftSet(obj->mdlId[0], obj->mtnId[3], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
        Hu3DMotionSpeedSet(obj->mdlId[0], 1.0f);
        Hu3DMotionAttrSet(obj->mtnId[3], HU3D_MOTATTR_LOOP);
        lbl_1_bss_AE0 = 2;
    } else if (lbl_1_bss_AE0 == 3) {
        Hu3DMotionShiftSet(obj->mdlId[0], obj->mtnId[0], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
        Hu3DMotionSpeedSet(obj->mdlId[0], 1.0f);
        Hu3DMotionAttrReset(obj->mtnId[3], HU3D_MOTATTR_LOOP);
        lbl_1_bss_AE0 = 0;
        obj->work[1] = 0;
        obj->work[0] = 0;
    }
}

void fn_1_11138(HuVecF *out, HuVecF *p0, HuVecF *p1, HuVecF *p2, HuVecF *p3, float maxTime, float time)
{
    float timeTbl[4];
    float valTbl[4];

    timeTbl[0] = -1.0f * maxTime;
    timeTbl[1] = 0.0f;
    timeTbl[2] = maxTime;
    timeTbl[3] = 2.0f * maxTime;
    time = maxTime * HuSin(90.0f * (time / maxTime));
    valTbl[0] = p0->x;
    valTbl[1] = p1->x;
    valTbl[2] = p2->x;
    valTbl[3] = p3->x;
    out->x = InterpolateBMLine(valTbl, timeTbl, time);
    valTbl[0] = p0->y;
    valTbl[1] = p1->y;
    valTbl[2] = p2->y;
    valTbl[3] = p3->y;
    out->y = InterpolateBMLine(valTbl, timeTbl, time);
    valTbl[0] = p0->z;
    valTbl[1] = p1->z;
    valTbl[2] = p2->z;
    valTbl[3] = p3->z;
    out->z = InterpolateBMLine(valTbl, timeTbl, time);
}
