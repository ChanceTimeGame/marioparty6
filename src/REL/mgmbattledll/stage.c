/* The stage and everything on it: the host, the hooks that lift the
   players, the items, the plane, the airship and its confetti */
/* Retail does not carry math.h's sqrtf statics in this file's .rodata:
 * keep include/math.h out and declare what this file uses. */
#define _MATH_H
#define M_PI 3.141592653589793
double sin(double x);
double cos(double x);
#include "REL/mgmbattledll/mgmbattle.h"
#include "game/audio.h"
#include "game/data.h"
#include "game/frand.h"
#include "game/gamework.h"
#include "game/hsfformat.h"
#include "game/memory.h"
#include "humath.h"
#include "string.h"

#include "datadir_enum.h"

#define STAGE_MODEL_MAX 7
#define CONFETTI_MODEL_MAX 32
#define CONFETTI_MAX 20

#define STAGE_ATTR_LOOP (HU3D_MOTATTR_LOOP | HU3D_MOTATTR_SHAPE_LOOP)
#define STAGE_ATTR_PAUSE (HU3D_MOTATTR_PAUSE | HU3D_MOTATTR_SHIFT_PAUSE | HU3D_MOTATTR_SHAPE_PAUSE | HU3D_MOTATTR_OVL_PAUSE)

/* .bss comes out in reverse definition order */
HU3D_MODELID lbl_1_bss_3E0;
OMOBJ *lbl_1_bss_3DC;
s16 lbl_1_bss_3D8; /* TRUE while the host walks */
OMOBJ *lbl_1_bss_3D4;
HuVecF lbl_1_bss_3A4[4];
HuVecF lbl_1_bss_374[4];
OMOBJ *lbl_1_bss_364[4];
OMOBJ *lbl_1_bss_354[4];
s16 lbl_1_bss_34C[4];
BATTLE_ITEM_TWIST lbl_1_bss_2AC[BATTLE_ITEM_MAX];
OMOBJ *lbl_1_bss_2A8;
HU3D_PARMANID lbl_1_bss_2A4;
OMOBJ *lbl_1_bss_2A0;
HuVecF lbl_1_bss_294;
OMOBJ *lbl_1_bss_290;
s16 lbl_1_bss_268[CONFETTI_MAX];
HU3D_MODELID lbl_1_bss_240[CONFETTI_MAX];
float lbl_1_bss_1F0[CONFETTI_MAX];
HuVecF lbl_1_bss_100[CONFETTI_MAX];

s32 lbl_1_data_208[STAGE_MODEL_MAX] = {
    DATANUM(DATA_mgmbattle, 0x05),
    DATANUM(DATA_mgmbattle, 0x08),
    DATANUM(DATA_mgmbattle, 0x07),
    DATANUM(DATA_mgmbattle, 0x0A),
    DATANUM(DATA_mgmbattle, 0x0B),
    DATANUM(DATA_mgmbattle, 0x0C),
    DATANUM(DATA_mgmbattle, 0x0D),
};

HuVecF lbl_1_data_224[STAGE_MODEL_MAX] = {
    { 0.0f, 0.0f, 0.0f },
    { 2000.0f, 0.0f, 0.0f },
    { -30.0f, -15.0f, 30.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 2000.0f, 0.0f, 0.0f },
};

void fn_1_317C(void)
{
    s32 i;
    HU3D_MODELID modelId;
    HuVecF pos;

    lbl_1_bss_3DC = omAddObjEx(lbl_1_bss_674, 0x1200, STAGE_MODEL_MAX, 0, -1, fn_1_3C34);
    lbl_1_bss_3DC->work[0] = lbl_1_bss_3DC->work[1] = lbl_1_bss_3DC->work[2] = lbl_1_bss_3DC->work[3] = 0;
    lbl_1_bss_3DC->stat |= OM_STAT_MODELPAUSE;
    for (i = 0; i < STAGE_MODEL_MAX; i++) {
        lbl_1_bss_3DC->mdlId[i] = Hu3DModelCreateData(lbl_1_data_208[i]);
        Hu3DModelCameraSet(lbl_1_bss_3DC->mdlId[i], HU3D_CAM0);
        Hu3DModelLayerSet(lbl_1_bss_3DC->mdlId[i], 0);
        Hu3DModelPosSetV(lbl_1_bss_3DC->mdlId[i], &lbl_1_data_224[i]);
        Hu3DModelAttrSet(lbl_1_bss_3DC->mdlId[i], HU3D_MOTATTR_LOOP);
        if (i == 0) {
            modelId = Hu3DModelCreateData(DATANUM(DATA_mgmbattle, 0x06));
            Hu3DModelShadowMapSet(modelId);
        }
        if (i == 1) {
            lbl_1_bss_3E0 = Hu3DModelCreateData(DATANUM(DATA_mgmbattle, 0x09));
            Hu3DModelShadowMapSet(lbl_1_bss_3E0);
            pos.y = pos.z = 0.0f;
            if (MgGameNo == 3) {
                pos.x = 1950.0f;
            }
            else if (MgGameNo == 5) {
                pos.x = 2450.0f;
            }
            else {
                pos.x = 2950.0f;
            }
            Hu3DModelPosSetV(lbl_1_bss_3E0, &pos);
        }
        if (i == 3) {
            Hu3DMotionTimeSet(lbl_1_bss_3DC->mdlId[i], 120.0f);
            Hu3DModelShadowMapSet(lbl_1_bss_3DC->mdlId[i]);
            Hu3DModelAttrReset(lbl_1_bss_3DC->mdlId[i], HU3D_MOTATTR_LOOP);
            Hu3DModelAttrSet(lbl_1_bss_3DC->mdlId[i], HU3D_MOTATTR_PAUSE);
        }
        if (i == 4 || i == 5) {
            Hu3DMotionTimeSet(lbl_1_bss_3DC->mdlId[i], 120.0f);
            Hu3DModelShadowMapSet(lbl_1_bss_3DC->mdlId[i]);
            Hu3DModelAttrSet(lbl_1_bss_3DC->mdlId[i], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrReset(lbl_1_bss_3DC->mdlId[i], HU3D_MOTATTR_LOOP);
            Hu3DModelAttrSet(lbl_1_bss_3DC->mdlId[i], HU3D_MOTATTR_PAUSE);
        }
    }
    Hu3DMotionSpeedSet(lbl_1_bss_3DC->mdlId[0], 0.5f);
    fn_1_40A0();
    fn_1_5510();
    fn_1_6C48();
    fn_1_7870();
    fn_1_7F94();
}

void fn_1_35A0(void)
{
    fn_1_35EC();
    fn_1_44E0();
    fn_1_578C();
    fn_1_8244();
}

void fn_1_35CC(void)
{
    fn_1_35EC();
}

/* Places the goal for the number of wins played for */
void fn_1_35EC(void)
{
    s16 i;
    HuVecF pos;
    u8 mdlNo[3] = { 3, 4, 5 };

    for (i = 0; i < 3; i++) {
        Hu3DModelAttrReset(lbl_1_bss_3DC->mdlId[mdlNo[i]], HU3D_MOTATTR_LOOP);
        Hu3DModelAttrSet(lbl_1_bss_3DC->mdlId[mdlNo[i]], HU3D_MOTATTR_PAUSE);
        Hu3DModelAttrSet(lbl_1_bss_3DC->mdlId[mdlNo[i]], HU3D_ATTR_DISPOFF);
    }
    pos.x = pos.y = pos.z = 0.0f;
    if (MgGameNo == 3) {
        pos.x = 1950.0f;
        Hu3DModelAttrReset(lbl_1_bss_3DC->mdlId[3], HU3D_ATTR_DISPOFF);
    }
    else if (MgGameNo == 5) {
        pos.x = 2450.0f;
        Hu3DModelAttrReset(lbl_1_bss_3DC->mdlId[4], HU3D_ATTR_DISPOFF);
    }
    else if (MgGameNo == 7) {
        pos.x = 2950.0f;
        Hu3DModelAttrReset(lbl_1_bss_3DC->mdlId[5], HU3D_ATTR_DISPOFF);
    }
    Hu3DModelPosSetV(lbl_1_bss_3DC->mdlId[1], &pos);
    Hu3DModelPosSetV(lbl_1_bss_3E0, &pos);
    Hu3DModelPosSetV(lbl_1_bss_3DC->mdlId[6], &pos);
    Hu3DModelAttrReset(lbl_1_bss_3DC->mdlId[6], HU3D_MOTATTR_LOOP);
    Hu3DModelAttrSet(lbl_1_bss_3DC->mdlId[6], HU3D_MOTATTR_PAUSE);
}

void fn_1_3840(void)
{
    s16 no;
    s16 mdlNo[3] = { 3, 4, 5 };

    if (MgGameNo == 3) {
        no = 0;
    }
    else if (MgGameNo == 5) {
        no = 1;
    }
    else {
        no = 2;
    }
    Hu3DMotionTimeSet(lbl_1_bss_3DC->mdlId[mdlNo[no]], 0.0f);
    Hu3DMotionShapeTimeSet(lbl_1_bss_3DC->mdlId[mdlNo[no]], 0.0f);
    lbl_1_bss_3DC->work[0] = 1;
    HuAudFXPlay(1221);
}

s16 fn_1_394C(void)
{
    if (lbl_1_bss_3DC->work[0] == 1) {
        return TRUE;
    }
    return FALSE;
}

void fn_1_3974(void)
{
    s16 no;
    s16 mdlNo[3] = { 3, 4, 5 };

    if (MgGameNo == 3) {
        no = 0;
    }
    else if (MgGameNo == 5) {
        no = 1;
    }
    else {
        no = 2;
    }
    Hu3DMotionTimeSet(lbl_1_bss_3DC->mdlId[mdlNo[no]], 120.0f);
    Hu3DMotionShapeTimeSet(lbl_1_bss_3DC->mdlId[mdlNo[no]], 120.0f);
    lbl_1_bss_3DC->work[0] = 2;
    HuAudFXPlay(1222);
}

s16 fn_1_3A80(void)
{
    s16 no;
    s16 mdlNo[3] = { 3, 4, 5 };

    if (MgGameNo == 3) {
        no = 0;
    }
    else if (MgGameNo == 5) {
        no = 1;
    }
    else {
        no = 2;
    }
    if (lbl_1_bss_3DC->work[0] == 2 && 1.0f + Hu3DMotionTimeGet(lbl_1_bss_3DC->mdlId[mdlNo[no]]) >= 130.0f) {
        return TRUE;
    }
    return FALSE;
}

void fn_1_3B78(HuVecF *pos)
{
    Hu3DModelPosGet(lbl_1_bss_3DC->mdlId[1], pos);
}

void fn_1_3BB4(void)
{
    lbl_1_bss_3DC->work[1] = 1;
    Hu3DMotionTimeSet(lbl_1_bss_3DC->mdlId[6], 241.0f);
    Hu3DMotionShapeTimeSet(lbl_1_bss_3DC->mdlId[6], 241.0f);
    HuAudFXPlay(1223);
}

void fn_1_3C34(OMOBJ *obj)
{
    s16 no;
    s16 mdlNo[3] = { 3, 4, 5 };

    if (MgGameNo == 3) {
        no = 0;
    }
    else if (MgGameNo == 5) {
        no = 1;
    }
    else {
        no = 2;
    }
    if (obj->work[0] == 0) {
        Hu3DModelAttrReset(obj->mdlId[mdlNo[no]], STAGE_ATTR_LOOP);
        Hu3DModelAttrSet(obj->mdlId[mdlNo[no]], STAGE_ATTR_PAUSE);
        Hu3DMotionTimeSet(obj->mdlId[mdlNo[no]], 120.0f);
        Hu3DMotionShapeTimeSet(obj->mdlId[mdlNo[no]], 120.0f);
    }
    else if (obj->work[0] == 1) {
        Hu3DModelAttrReset(obj->mdlId[mdlNo[no]], STAGE_ATTR_PAUSE);
        Hu3DModelAttrSet(obj->mdlId[mdlNo[no]], STAGE_ATTR_LOOP);
        if (1.0f + Hu3DMotionTimeGet(obj->mdlId[mdlNo[no]]) >= 120.0f) {
            obj->work[0] = 0;
        }
    }
    else {
        Hu3DModelAttrReset(obj->mdlId[mdlNo[no]], STAGE_ATTR_PAUSE);
        Hu3DModelAttrSet(obj->mdlId[mdlNo[no]], STAGE_ATTR_LOOP);
        if (1.0f + Hu3DMotionTimeGet(obj->mdlId[mdlNo[no]]) >= Hu3DMotionMaxTimeGet(obj->mdlId[mdlNo[no]])) {
            Hu3DModelAttrReset(obj->mdlId[mdlNo[no]], STAGE_ATTR_LOOP);
            Hu3DModelAttrSet(obj->mdlId[mdlNo[no]], STAGE_ATTR_PAUSE);
        }
    }
    if (obj->work[1] == 0) {
        Hu3DModelAttrReset(obj->mdlId[6], STAGE_ATTR_PAUSE);
        Hu3DModelAttrSet(obj->mdlId[6], STAGE_ATTR_LOOP);
        if (1.0f + Hu3DMotionTimeGet(obj->mdlId[6]) >= 240.0f) {
            Hu3DMotionTimeSet(obj->mdlId[6], 0.0f);
            Hu3DMotionShapeTimeSet(obj->mdlId[6], 0.0f);
        }
    }
    else {
        Hu3DModelAttrReset(obj->mdlId[6], STAGE_ATTR_PAUSE);
        Hu3DModelAttrSet(obj->mdlId[6], STAGE_ATTR_LOOP);
        if (1.0f + Hu3DMotionTimeGet(obj->mdlId[6]) >= Hu3DMotionMaxTimeGet(obj->mdlId[6])) {
            Hu3DMotionTimeSet(obj->mdlId[6], 461.0f);
            Hu3DMotionShapeTimeSet(obj->mdlId[6], 461.0f);
        }
        if (1.0f + Hu3DMotionTimeGet(obj->mdlId[6]) == 380.0f) {
            HuAudFXPlay(1224);
        }
    }
}

void fn_1_409C(void)
{
}

/* The host's places, from the camera's centre */
HuVecF lbl_1_data_278 = { 0.0f, 0.0f, -600.0f };
HuVecF lbl_1_data_284 = { 425.0f, 0.0f, -600.0f };

void fn_1_40A0(void)
{
    BATTLE_HOST *work;

    lbl_1_bss_3D4 = omAddObjEx(lbl_1_bss_674, 0x1300, 2, 3, -1, fn_1_45E4);
    lbl_1_bss_3D4->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(BATTLE_HOST), HU_MEMNUM_OVL);
    lbl_1_bss_3D4->work[0] = 0;
    lbl_1_bss_3D4->work[1] = 0;
    lbl_1_bss_3D4->work[2] = 0;
    memset(lbl_1_bss_3D4->data, 0, sizeof(BATTLE_HOST));
    work = lbl_1_bss_3D4->data;
    VECAdd(&lbl_1_data_278, &Center, &work->pos);
    work->targetPos = work->pos;
    lbl_1_bss_3D4->mdlId[0] = Hu3DModelCreateData(DATANUM(DATA_mgmbattle, 0x34));
    Hu3DModelCameraSet(lbl_1_bss_3D4->mdlId[0], HU3D_CAM0);
    Hu3DModelLayerSet(lbl_1_bss_3D4->mdlId[0], 0);
    Hu3DModelPosSetV(lbl_1_bss_3D4->mdlId[0], &work->pos);
    Hu3DModelAttrSet(lbl_1_bss_3D4->mdlId[0], HU3D_MOTATTR_LOOP);
    Hu3DModelScaleSet(lbl_1_bss_3D4->mdlId[0], 1.375f, 1.375f, 1.375f);
    lbl_1_bss_3D4->stat |= OM_STAT_MODELPAUSE;
    Hu3DLLightCreate(lbl_1_bss_3D4->mdlId[0], 0.0f, 1500.0f, 1500.0f, 0.0f, -0.1f, -1.0f, 255, 255, 255);
    lbl_1_bss_3D4->mdlId[1] = Hu3DModelCreateData(DATANUM(DATA_mgmbattle, 0x38));
    Hu3DModelCameraSet(lbl_1_bss_3D4->mdlId[1], HU3D_CAM0);
    Hu3DModelLayerSet(lbl_1_bss_3D4->mdlId[1], 0);
    Hu3DModelHookSet(lbl_1_bss_3D4->mdlId[0], "f-itemhook_R", lbl_1_bss_3D4->mdlId[1]);
    Hu3DModelAttrSet(lbl_1_bss_3D4->mdlId[1], HU3D_MOTATTR_LOOP);
    lbl_1_bss_3D4->mtnId[0] = Hu3DJointMotionData(lbl_1_bss_3D4->mdlId[0], DATANUM(DATA_mgmbattle, 0x35));
    Hu3DMotionSet(lbl_1_bss_3D4->mdlId[0], lbl_1_bss_3D4->mtnId[0]);
    lbl_1_bss_3D4->mtnId[1] = Hu3DJointMotionData(lbl_1_bss_3D4->mdlId[0], DATANUM(DATA_mgmbattle, 0x36));
    lbl_1_bss_3D4->mtnId[2] = Hu3DJointMotionData(lbl_1_bss_3D4->mdlId[0], DATANUM(DATA_mgmbattle, 0x37));
    lbl_1_bss_3D8 = 0;
}

void fn_1_44E0(void)
{
    BATTLE_HOST *work = lbl_1_bss_3D4->data;

    VECAdd(&lbl_1_data_278, &Center, &work->pos);
    Hu3DModelPosSetV(lbl_1_bss_3D4->mdlId[0], &work->pos);
}

void fn_1_4548(u16 onF)
{
    if (lbl_1_bss_3D4->work[1] == 0 && onF) {
        lbl_1_bss_3D4->work[1] = 1;
    }
    if (lbl_1_bss_3D4->work[1] != 0 && !onF) {
        lbl_1_bss_3D4->work[1] = 2;
    }
}

void fn_1_45BC(void)
{
    lbl_1_bss_3D4->work[0] = 1;
}

s16 fn_1_45D4(void)
{
    return lbl_1_bss_3D8;
}

void fn_1_45E4(OMOBJ *obj)
{
    BATTLE_HOST *work;
    s16 turnF;
    float dotX;
    float dotZ;
    float rotOld;
    HuVecF dir;
    HuVecF axis;
    HuVecF rot;

    turnF = FALSE;
    work = obj->data;
    Hu3DModelRotGet(obj->mdlId[0], &rot);
    switch (lbl_1_bss_672) {
        case 0:
            work->targetPos = lbl_1_data_278;
            work->targetPos.y += 25.0f;
            break;
        case 1:
        case 2:
        case 3:
            VECAdd(&lbl_1_data_284, &Center, &work->targetPos);
            break;
        case 4:
            VECAdd(&lbl_1_data_278, &Center, &work->targetPos);
            work->targetPos.x = 975.0f;
            work->targetPos.y -= 100.0f;
            break;
        case 5:
            VECAdd(&lbl_1_data_284, &Center, &work->targetPos);
            if (CZoom <= 2800.0f) {
            }
            else if (CZoom <= 3000.0f) {
                work->targetPos.x += 100.0f;
            }
            else if (CZoom <= 3800.0f) {
                work->targetPos.x += 150.0f;
            }
            else {
                work->targetPos.x += 300.0f;
            }
            work->targetPos.y -= 100.0f;
            break;
        case 6:
            obj->objFunc = NULL;
            break;
        case 7:
        case 8:
            VECAdd(&lbl_1_data_278, &Center, &work->targetPos);
            work->targetPos.y -= 100.0f;
            break;
        case 9:
            dir.x = -50.0f;
            dir.y = -50.0f;
            dir.z = 0.0f;
            VECAdd(&lbl_1_data_284, &Center, &work->targetPos);
            VECAdd(&work->targetPos, &dir, &work->targetPos);
            break;
        case 10:
        case 11:
            VECAdd(&lbl_1_data_278, &Center, &work->targetPos);
            break;
    }
    VECSubtract(&work->targetPos, &work->pos, &dir);
    if (VECMag(&dir) > 50.0f) {
        lbl_1_bss_3D8 = 1;
        dir.y = 0.0f;
        fn_1_1AF5C(&dir, &dir);
        if (dir.x < 0.0f) {
            dir.x = dir.y = 0.0f;
            dir.z = 1.0f;
            fn_1_1B0AC(0.0f, -40.0f, 0.0f, dir, &dir);
        }
        else if (dir.x > 0.0f) {
            dir.x = dir.y = 0.0f;
            dir.z = 1.0f;
            fn_1_1B0AC(0.0f, 40.0f, 0.0f, dir, &dir);
        }
        turnF = FALSE;
        rotOld = rot.y;
        axis.x = 1.0f;
        axis.y = 0.0f;
        axis.z = 0.0f;
        fn_1_1B0AC(0.0f, rot.y, 0.0f, axis, &axis);
        dotX = VECDotProduct(&dir, &axis);
        axis.x = axis.y = 0.0f;
        axis.z = 1.0f;
        fn_1_1B0AC(0.0f, rot.y, 0.0f, axis, &axis);
        dotZ = VECDotProduct(&dir, &axis);
        if (dotZ >= 0.0f) {
            if (dotX > 0.0f) {
                rot.y += 20.0f;
            }
            else if (dotX < 0.0f) {
                rot.y -= 20.0f;
            }
            axis.x = axis.y = 0.0f;
            axis.z = 1.0f;
            fn_1_1B0AC(0.0f, rot.y, 0.0f, axis, &axis);
            dotZ = fn_1_1B16C(dir, axis);
            if (-20.0f < dotZ && dotZ < 20.0f) {
                rot.y = rotOld;
                turnF = TRUE;
            }
        }
        else if (dotX >= 0.0f) {
            rot.y += 20.0f;
        }
        else {
            rot.y -= 20.0f;
        }
        if (turnF) {
            VECSubtract(&work->targetPos, &work->pos, &dir);
            if (VECMag(&dir) > 5.0f) {
                fn_1_1AF5C(&dir, &dir);
                dotX = 5.0f;
                VECScale(&dir, &dir, dotX);
                VECAdd(&work->pos, &dir, &work->pos);
            }
            else {
                work->pos = work->targetPos;
                lbl_1_bss_3D8 = 0;
            }
        }
    }
    else {
        lbl_1_bss_3D8 = 0;
        work->pos.x += 0.1f * dir.x;
        work->pos.y += 0.1f * dir.y;
        work->pos.z += 0.1f * dir.z;
        dir.x = 0.0f;
        dir.y = 0.0f;
        dir.z = 1.0f;
        axis.x = 1.0f;
        axis.y = 0.0f;
        axis.z = 0.0f;
        fn_1_1B0AC(0.0f, rot.y, 0.0f, axis, &axis);
        dotX = VECDotProduct(&dir, &axis);
        axis.x = axis.y = 0.0f;
        axis.z = 1.0f;
        fn_1_1B0AC(0.0f, rot.y, 0.0f, axis, &axis);
        dotZ = VECDotProduct(&dir, &axis);
        if (dotZ >= 0.0f) {
            if (dotX > 0.0f) {
                rot.y += 20.0f;
            }
            else if (dotX < 0.0f) {
                rot.y -= 20.0f;
            }
            axis.x = axis.y = 0.0f;
            axis.z = 1.0f;
            fn_1_1B0AC(0.0f, rot.y, 0.0f, axis, &axis);
            dotZ = fn_1_1B16C(dir, axis);
            if (-20.0f < dotZ && dotZ < 20.0f) {
                rot.y = 0.0f;
            }
        }
        else if (dotX >= 0.0f) {
            rot.y += 20.0f;
        }
        else {
            rot.y -= 20.0f;
        }
    }
    obj->work[2] += 5;
    if (obj->work[2] >= 360) {
        obj->work[2] -= 360;
    }
    work->pos.y += 2.0 * HuSin((float)obj->work[2]);
    Hu3DModelRotSetV(obj->mdlId[0], &rot);
    Hu3DModelPosSetV(obj->mdlId[0], &work->pos);
    if (obj->work[1] != 0) {
        if (obj->work[1] == 1) {
            if (Hu3DMotionShiftIDGet(obj->mdlId[0]) < 0 && Hu3DMotionIDGet(obj->mdlId[0]) != obj->mtnId[2]) {
                Hu3DMotionShiftSet(obj->mdlId[0], obj->mtnId[2], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
                Hu3DMotionSpeedSet(obj->mdlId[0], 1.0f);
                obj->work[0] = 0;
            }
            if (Hu3DMotionShiftIDGet(obj->mdlId[0]) < 0 && Hu3DMotionIDGet(obj->mdlId[0]) == obj->mtnId[2]) {
                if (Hu3DMotionTimeGet(obj->mdlId[0]) == 6.0f || Hu3DMotionTimeGet(obj->mdlId[0]) == 22.0f
                    || Hu3DMotionTimeGet(obj->mdlId[0]) == 38.0f || Hu3DMotionTimeGet(obj->mdlId[0]) == 54.0f
                    || Hu3DMotionTimeGet(obj->mdlId[0]) == 70.0f) {
                    HuAudFXPlay(940);
                }
            }
        }
        else {
            if (Hu3DMotionShiftIDGet(obj->mdlId[0]) < 0) {
                Hu3DModelAttrSet(obj->mdlId[0], HU3D_MOTATTR_PAUSE);
                Hu3DMotionShiftSet(obj->mdlId[0], obj->mtnId[0], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
                Hu3DMotionSpeedSet(obj->mdlId[0], 1.0f);
                obj->work[1] = 0;
                obj->work[0] = 0;
            }
        }
    }
    else if (obj->work[0] != 0) {
        if (Hu3DMotionShiftIDGet(obj->mdlId[0]) < 0 && Hu3DMotionIDGet(obj->mdlId[0]) != obj->mtnId[1]) {
            Hu3DMotionShiftSet(obj->mdlId[0], obj->mtnId[1], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
            Hu3DMotionSpeedSet(obj->mdlId[0], 2.0f);
        }
        else if (Hu3DMotionShiftIDGet(obj->mdlId[0]) < 0 && Hu3DMotionIDGet(obj->mdlId[0]) == obj->mtnId[1]) {
            if (Hu3DData[obj->mdlId[0]].motWork.speed + Hu3DMotionTimeGet(obj->mdlId[0]) >= Hu3DMotionMaxTimeGet(obj->mdlId[0])) {
                Hu3DMotionShiftSet(obj->mdlId[0], obj->mtnId[0], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
                Hu3DMotionSpeedSet(obj->mdlId[0], 1.0f);
                obj->work[0] = 0;
            }
        }
    }
}

/* Where the hooks come up */
HuVecF lbl_1_data_2D0[4] = {
    { -600.0f, -600.0f, 200.0f },
    { -600.0f, -600.0f, -300.0f },
    { 600.0f, -600.0f, -200.0f },
    { 600.0f, -600.0f, 200.0f },
};

void fn_1_5510(void)
{
    s32 i;

    for (i = 0; i < 4; i++) {
        lbl_1_bss_364[i] = omAddObjEx(lbl_1_bss_674, 0x1400, 1, 1, -1, fn_1_5EAC);
        lbl_1_bss_364[i]->work[0] = i;
        lbl_1_bss_364[i]->work[1] = 0;
        lbl_1_bss_364[i]->work[2] = 0;
        lbl_1_bss_364[i]->work[3] = 0;
        lbl_1_bss_364[i]->data = NULL;
        lbl_1_bss_364[i]->mdlId[0] = Hu3DModelCreateData(DATANUM(DATA_mgmbattle, 0x39));
        Hu3DModelCameraSet(lbl_1_bss_364[i]->mdlId[0], HU3D_CAM0);
        Hu3DModelLayerSet(lbl_1_bss_364[i]->mdlId[0], 0);
        lbl_1_bss_364[i]->mtnId[0] = Hu3DJointMotionData(lbl_1_bss_364[i]->mdlId[0], DATANUM(DATA_mgmbattle, 0x3A));
        Hu3DMotionSet(lbl_1_bss_364[i]->mdlId[0], lbl_1_bss_364[i]->mtnId[0]);
        Hu3DModelAttrSet(lbl_1_bss_364[i]->mdlId[0], HU3D_MOTATTR_LOOP);
        lbl_1_bss_364[i]->stat |= OM_STAT_MODELPAUSE;
        Hu3DModelAttrSet(lbl_1_bss_364[i]->mdlId[0], HU3D_ATTR_DISPOFF);
    }
}

void fn_1_578C(void)
{
    s16 i;
    HuVecF pos;

    for (i = 0; i < 4; i++) {
        Hu3DModelPosGet(lbl_1_bss_3DC->mdlId[1], &pos);
        lbl_1_data_2D0[i].x += pos.x;
    }
}

/* Lifts a player's model with a hook */
void fn_1_5808(s16 playerNo, HU3D_MODELID modelId)
{
    HuVecF pos;
    s16 posNo = 0;
    s16 i;
    s16 num = 0;

    Hu3DModelPosGet(lbl_1_bss_3DC->mdlId[1], &pos);
    for (i = 0; i < 4; i++) {
        if (fn_1_BAEC(i) < 0) {
            if (i == playerNo) {
                posNo = num;
            }
            num++;
        }
    }
    Hu3DModelAttrReset(lbl_1_bss_364[playerNo]->mdlId[0], HU3D_ATTR_DISPOFF);
    lbl_1_bss_364[playerNo]->work[2] = modelId;
    Hu3DModelHookSet(lbl_1_bss_364[playerNo]->mdlId[0], "itemhook_C", modelId);
    lbl_1_bss_374[playerNo].x = 0.0f;
    if (GwPlayerConf[playerNo].charNo == 6) {
        lbl_1_bss_374[playerNo].y = -(0.6f * fn_1_AD8C(playerNo));
    }
    else if (GwPlayerConf[playerNo].charNo == 3) {
        lbl_1_bss_374[playerNo].y = -(0.7f * fn_1_AD8C(playerNo));
    }
    else {
        lbl_1_bss_374[playerNo].y = -(0.8f * fn_1_AD8C(playerNo));
    }
    lbl_1_bss_374[playerNo].z = 70.0f;
    Hu3DModelPosSetV(modelId, &lbl_1_bss_374[playerNo]);
    Hu3DModelRotSet(modelId, 0.0f, 0.0f, 0.0f);
    Hu3DModelPosSetV(lbl_1_bss_364[playerNo]->mdlId[0], &lbl_1_data_2D0[posNo]);
    if (num == 1) {
        lbl_1_bss_3A4[playerNo].x = pos.x - 300.0f;
        lbl_1_bss_3A4[playerNo].y = 0.0f;
        lbl_1_bss_3A4[playerNo].z = 100.0f;
    }
    else if (num == 2) {
        if (posNo == 0) {
            lbl_1_bss_3A4[playerNo].x = pos.x - 300.0f;
        }
        else {
            lbl_1_bss_3A4[playerNo].x = 300.0f + pos.x;
            Hu3DModelPosSetV(lbl_1_bss_364[playerNo]->mdlId[0], &lbl_1_data_2D0[posNo + 1]);
        }
        lbl_1_bss_3A4[playerNo].y = 0.0f;
        lbl_1_bss_3A4[playerNo].z = 100.0f;
    }
    else {
        if (posNo == 0) {
            lbl_1_bss_3A4[playerNo].x = pos.x - 300.0f;
        }
        else if (posNo == 1) {
            lbl_1_bss_3A4[playerNo].x = pos.x - 110.0f;
        }
        else {
            lbl_1_bss_3A4[playerNo].x = 150.0f + pos.x;
        }
        lbl_1_bss_3A4[playerNo].y = 0.0f;
        lbl_1_bss_3A4[playerNo].z = 100.0f;
    }
    lbl_1_bss_364[playerNo]->work[1] = 1;
    if (lbl_1_data_8FC[playerNo] < 0) {
        lbl_1_data_8FC[playerNo] = HuAudFXEmiterPlay(963, &lbl_1_bss_3A4[playerNo]);
    }
}

/* TRUE once the player is set down */
s16 fn_1_5DA8(s16 playerNo)
{
    if (lbl_1_bss_364[playerNo]->work[1] == 0 || lbl_1_bss_364[playerNo]->work[1] == 5 || lbl_1_bss_364[playerNo]->work[1] == 4) {
        return TRUE;
    }
    return FALSE;
}

/* TRUE while a hook is out */
s16 fn_1_5E24(void)
{
    s16 i;
    s16 result = FALSE;

    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_364[i]->work[1] != 0 && lbl_1_bss_364[i]->work[1] != 5) {
            result = TRUE;
        }
    }
    return result;
}

void fn_1_5EAC(OMOBJ *obj)
{
    HuVecF pos;
    HuVecF dir;
    s16 no = obj->work[0];
    HU3D_MODELID modelId = obj->work[2];
    float height = fn_1_AD8C(no);

    if (obj->work[1] == 0) {
        return;
    }
    switch (obj->work[1]) {
        case 1:
            Hu3DModelPosGet(obj->mdlId[0], &dir);
            dir.y += 7.0f;
            Hu3DModelPosSetV(obj->mdlId[0], &dir);
            if (dir.y >= height) {
                obj->work[1] = 2;
                obj->work[3] = 0;
            }
            if (lbl_1_data_8FC[no] >= 0) {
                HuAudFXEmiterUpDate(lbl_1_data_8FC[no], &dir);
            }
            break;
        case 2:
            obj->work[3]++;
            Hu3DModelPosGet(obj->mdlId[0], &pos);
            VECSubtract(&lbl_1_bss_3A4[no], &pos, &dir);
            dir.y = 0.0f;
            if (VECMag(&dir) > 7.0f) {
                fn_1_1AF5C(&dir, &dir);
                VECScale(&dir, &dir, 7.0f);
                pos.x += dir.x * HuSin(obj->work[3]);
                pos.y += 4.0 * HuCos(obj->work[3]);
                pos.z += dir.z * HuSin(obj->work[3]);
            }
            else {
                pos.x = lbl_1_bss_3A4[no].x;
                pos.z = lbl_1_bss_3A4[no].z;
                obj->work[1] = 3;
                obj->work[3] = 0;
            }
            Hu3DModelPosSetV(obj->mdlId[0], &pos);
            if (lbl_1_data_8FC[no] >= 0) {
                HuAudFXEmiterUpDate(lbl_1_data_8FC[no], &pos);
            }
            break;
        case 3:
            Hu3DModelHookReset(obj->mdlId[0]);
            Hu3DModelPosGet(obj->mdlId[0], &dir);
            VECAdd(&dir, &lbl_1_bss_374[no], &dir);
            Hu3DModelPosSetV(modelId, &dir);
            Hu3DModelRotSet(modelId, 0.0f, 0.0f, 0.0f);
            obj->work[1] = 4;
            if (lbl_1_data_8FC[no] >= 0) {
                HuAudFXFadeOut(lbl_1_data_8FC[no], 500);
            }
            lbl_1_data_8FC[no] = -1;
            break;
        case 4:
            Hu3DModelPosGet(obj->mdlId[0], &dir);
            dir.y += 7.0f;
            Hu3DModelPosSetV(obj->mdlId[0], &dir);
            if (dir.y >= 1000.0f) {
                Hu3DModelAttrSet(obj->mdlId[0], HU3D_ATTR_DISPOFF);
                obj->work[1] = 5;
            }
            break;
    }
}

float fn_1_6380(float start, float end, float time, float maxTime)
{
    if (time <= 0.0f) {
        return start;
    }
    if (time >= maxTime) {
        return end;
    }
    return start + (end - start) * HuSin((90.0f / maxTime) * time);
}

/* There and back */
float fn_1_6468(float start, float end, float time, float maxTime)
{
    if (time <= 0.0f || time >= maxTime) {
        return start;
    }
    return start + (end - start) * HuSin((180.0f / maxTime) * time);
}

/* Copies the vertices of the items' models, with their height from 0 to 1 */
void fn_1_653C(OMOBJ *obj)
{
    BATTLE_VTX *vtx;
    HuVecF *src;
    HU3D_MODEL *modelP = NULL;
    HSF_DATA *hsf = NULL;
    HSF_OBJECT *objP = NULL;
    BATTLE_VTX *vtxBuf;
    s16 i;
    s16 j;
    s16 k;
    s16 size;
    float max;
    float min;
    float height;

    for (i = 0; i < BATTLE_ITEM_MAX; i++) {
        modelP = &Hu3DData[obj->mdlId[i]];
        hsf = modelP->hsf;
        objP = hsf->object;
        min = 9999.0f;
        max = 0.0f;
        for (j = 0; j < hsf->objectNum; j++) {
            if (objP->type == HSF_OBJ_MESH) {
                size = objP->mesh.vertex->count * sizeof(BATTLE_VTX);
                for (src = objP->mesh.vertex->data, k = 0; k < objP->mesh.vertex->count; k++, src++) {
                    if (src->y > max) {
                        max = src->y;
                    }
                    if (src->y < min) {
                        min = src->y;
                    }
                }
                height = max - min;
                vtxBuf = HuMemDirectMallocNum(HEAP_MODEL, size, HU_MEMNUM_OVL);
                vtx = vtxBuf;
                for (src = objP->mesh.vertex->data, k = 0; k < objP->mesh.vertex->count; k++, src++, vtx++) {
                    vtx->pos = *src;
                    vtx->weight = (src->y - min) / height;
                }
                lbl_1_bss_2AC[i].vtx = vtxBuf;
                break;
            }
        }
    }
}

/* Twists the item shown: its top turns before its foot */
void fn_1_6718(OMOBJ *obj)
{
    BATTLE_VTX *vtx;
    HuVecF *dst;
    HU3D_MODEL *modelP = NULL;
    HSF_DATA *hsf = NULL;
    HSF_OBJECT *objP = NULL;
    s16 i;
    s16 j;
    s16 k;
    float angle;
    float time;
    Mtx mtxFoot;
    Mtx mtxTop;
    HuVecF posFoot;
    HuVecF posTop;
    HuVecF pos;

    for (i = 0; i < BATTLE_ITEM_MAX; i++) {
        if (lbl_1_bss_2AC[i].onF == 1 && i == obj->work[2]) {
            modelP = &Hu3DData[obj->mdlId[i]];
            hsf = modelP->hsf;
            objP = hsf->object;
            Hu3DModelAttrReset(obj->mdlId[i], HU3D_ATTR_DISPOFF);
            time = fn_1_6380(0.0f, 1.0f, lbl_1_bss_2AC[i].time, lbl_1_bss_2AC[i].maxTime);
            if ((lbl_1_bss_2AC[i].time += 1.0f) > lbl_1_bss_2AC[i].maxTime) {
                lbl_1_bss_2AC[i].onF = 0;
            }
            angle = 450.0f * time;
            if (angle > 360.0f) {
                angle = 360.0f;
            }
            MTXRotRad(mtxTop, 'y', MTXDegToRad(angle));
            angle = 450.0f * time - 90.0f;
            if (angle < 0.0f) {
                angle = 0.0f;
            }
            MTXRotRad(mtxFoot, 'y', MTXDegToRad(angle));
            time = fn_1_6468(350.0f, 500.0f, lbl_1_bss_2AC[i].time, lbl_1_bss_2AC[i].maxTime);
            Hu3DModelPosGet(obj->mdlId[i], &pos);
            pos.y = time;
            Hu3DModelPosSetV(obj->mdlId[i], &pos);
            for (j = 0; j < hsf->objectNum; j++) {
                if (objP->type == HSF_OBJ_MESH) {
                    vtx = lbl_1_bss_2AC[i].vtx;
                    dst = objP->mesh.vertex->data;
                    for (k = 0; k < objP->mesh.vertex->count; k++, dst++, vtx++) {
                        MTXMultVec(mtxFoot, &vtx->pos, &posFoot);
                        MTXMultVec(mtxTop, &vtx->pos, &posTop);
                        dst->x = posFoot.x + vtx->weight * (posTop.x - posFoot.x);
                        dst->y = posFoot.y + vtx->weight * (posTop.y - posFoot.y);
                        dst->z = posFoot.z + vtx->weight * (posTop.z - posFoot.z);
                    }
                    DCStoreRangeNoSync(objP->mesh.vertex->data, objP->mesh.vertex->count * sizeof(HuVecF));
                    break;
                }
            }
        }
    }
}

s32 lbl_1_data_30C[BATTLE_ITEM_MAX] = {
    DATANUM(DATA_mgmbattle, 0x40),
    DATANUM(DATA_mgmbattle, 0x41),
    DATANUM(DATA_mgmbattle, 0x42),
    DATANUM(DATA_mgmbattle, 0x43),
    DATANUM(DATA_mgmbattle, 0x44),
    DATANUM(DATA_mgmbattle, 0x45),
    DATANUM(DATA_mgmbattle, 0x46),
    DATANUM(DATA_mgmbattle, 0x47),
    DATANUM(DATA_mgmbattle, 0x48),
    DATANUM(DATA_mgmbattle, 0x49),
};

void fn_1_6C48(void)
{
    s32 i;
    s32 j;
    s32 dupF; /* not initialised before its first test */

    for (j = 0; j < BATTLE_ITEM_MAX; j++) {
        lbl_1_bss_2AC[j].onF = 0;
        lbl_1_bss_2AC[j].time = 0.0f;
        lbl_1_bss_2AC[j].maxTime = 30.0f;
        lbl_1_bss_2AC[j].vtx = NULL;
    }
    for (i = 0; i < 4; i++) {
        lbl_1_bss_34C[i] = 64;
        lbl_1_bss_354[i] = omAddObjEx(lbl_1_bss_674, 0x1500, BATTLE_ITEM_MAX + 1, 0, -1, fn_1_73B8);
        lbl_1_bss_354[i]->work[0] = i;
        lbl_1_bss_354[i]->work[1] = 0;
        lbl_1_bss_354[i]->work[2] = frandmod(9) + 1;
        if (lbl_1_bss_354[i]->work[2] >= BATTLE_ITEM_MAX) {
            lbl_1_bss_354[i]->work[2] = 1;
        }
        lbl_1_bss_354[i]->data = NULL;
        lbl_1_bss_354[i]->stat |= OM_STAT_MODELPAUSE;
        for (j = 0; j < BATTLE_ITEM_MAX; j++) {
            lbl_1_bss_354[i]->mdlId[j] = Hu3DModelCreateData(lbl_1_data_30C[j]);
            Hu3DModelCameraSet(lbl_1_bss_354[i]->mdlId[j], HU3D_CAM0);
            Hu3DModelLayerSet(lbl_1_bss_354[i]->mdlId[j], 0);
            Hu3DModelAttrSet(lbl_1_bss_354[i]->mdlId[j], HU3D_MOTATTR_LOOP);
            Hu3DModelAttrSet(lbl_1_bss_354[i]->mdlId[j], HU3D_ATTR_DISPOFF);
        }
        lbl_1_bss_354[i]->mdlId[10] = Hu3DModelCreateData(DATANUM(DATA_mgmbattle, 0x3F));
        Hu3DModelCameraSet(lbl_1_bss_354[i]->mdlId[10], HU3D_CAM0);
        Hu3DModelLayerSet(lbl_1_bss_354[i]->mdlId[10], 0);
        Hu3DModelAttrSet(lbl_1_bss_354[i]->mdlId[10], HU3D_MOTATTR_LOOP);
        Hu3DModelAttrSet(lbl_1_bss_354[i]->mdlId[10], HU3D_ATTR_DISPOFF);
        Hu3DLLightCreate(lbl_1_bss_354[i]->mdlId[10], 0.0f, 10.0f, 5000.0f, 0.0f, 0.0f, -1.0f, 255, 255, 255);
    }
    while (dupF) {
        dupF = FALSE;
        for (i = 0; i < 4; i++) {
            for (j = i + 1; j < 4; j++) {
                if (lbl_1_bss_354[i]->work[2] == lbl_1_bss_354[j]->work[2]) {
                    lbl_1_bss_354[j]->work[2]++;
                    if (lbl_1_bss_354[j]->work[2] >= BATTLE_ITEM_MAX) {
                        lbl_1_bss_354[j]->work[2] = lbl_1_bss_354[j]->work[2] - BATTLE_ITEM_MAX;
                    }
                    if (lbl_1_bss_354[j]->work[2] == 0) {
                        lbl_1_bss_354[j]->work[2] = 1;
                    }
                    dupF = TRUE;
                }
            }
        }
    }
    fn_1_653C(lbl_1_bss_354[0]);
}

void fn_1_71AC(s16 no, HuVecF *pos)
{
    HuVecF stagePos;
    float pan;

    lbl_1_bss_354[no]->work[1] = 1;
    Hu3DModelPosSetV(lbl_1_bss_354[no]->mdlId[10], pos);
    Hu3DModelPosGet(lbl_1_bss_3DC->mdlId[1], &stagePos);
    pan = 500.0f + (stagePos.x - pos->x);
    pan /= 1000.0f;
    lbl_1_bss_34C[no] = 32.0f + 64.0f * pan;
    HuAudFXPlayPan(1007, lbl_1_bss_34C[no]);
}

void fn_1_72E4(s16 no, HuVecF *pos, float *radius)
{
    Hu3DModelPosGet(lbl_1_bss_354[no]->mdlId[10], pos);
    *radius = 40.0f;
}

void fn_1_734C(s16 no)
{
    lbl_1_bss_354[no]->work[1] = 3;
}

void fn_1_7370(s16 no)
{
    lbl_1_bss_354[no]->work[1] = 7;
}

s16 fn_1_7394(s16 no)
{
    return lbl_1_bss_354[no]->work[2];
}

void fn_1_73B8(OMOBJ *obj)
{
    float scale;
    float scaleXZ;
    HuVecF pos;

    switch (obj->work[1]) {
        case 0:
            break;
        case 1:
            Hu3DModelAttrReset(obj->mdlId[10], HU3D_ATTR_DISPOFF);
            Hu3DModelScaleSet(obj->mdlId[10], 1.0f, 1.0f, 1.0f);
            obj->work[1] = 2;
            break;
        case 2:
            obj->work[3] = 0;
            if (lbl_1_data_8EC[obj->work[0]] < 0) {
                lbl_1_data_8EC[obj->work[0]] = HuAudFXPlayPan(1005, lbl_1_bss_34C[obj->work[0]]);
            }
            break;
        case 3:
            if (lbl_1_data_8EC[obj->work[0]] >= 0) {
                HuAudFXStop(lbl_1_data_8EC[obj->work[0]]);
            }
            lbl_1_data_8EC[obj->work[0]] = -1;
            HuAudFXPlayPan(1008, lbl_1_bss_34C[obj->work[0]]);
            obj->work[3]++;
            scale = 1.0f - 0.12f * obj->work[3];
            scaleXZ = 1.0f + 0.1f * obj->work[3];
            Hu3DModelScaleSet(obj->mdlId[10], scaleXZ, scale, scaleXZ);
            if (obj->work[3] > 5) {
                obj->work[3] = 0;
                obj->work[1] = 4;
            }
            break;
        case 4:
            Hu3DModelAttrSet(obj->mdlId[10], HU3D_ATTR_DISPOFF);
            obj->work[3] = 0;
            obj->work[1] = 5;
            Hu3DModelPosGet(obj->mdlId[10], &pos);
            Hu3DModelPosSetV(obj->mdlId[obj->work[2]], &pos);
        case 5:
            obj->work[3]++;
            Hu3DModelAttrReset(obj->mdlId[obj->work[2]], HU3D_ATTR_DISPOFF);
            lbl_1_bss_2AC[obj->work[2]].onF = 1;
            scale = 0.2f * obj->work[3];
            if (scale > 1.0f) {
                scale = 1.0f;
            }
            Hu3DModelScaleSet(obj->mdlId[obj->work[2]], scale, scale, scale);
            fn_1_6718(obj);
            if (obj->work[3] > 30) {
                obj->work[3] = 0;
                obj->work[1] = 6;
                Hu3DModelScaleSet(obj->mdlId[obj->work[2]], 1.0f, 1.0f, 1.0f);
                obj->work[3] = 0;
            }
            break;
        case 6:
            Hu3DModelPosGet(obj->mdlId[10], &pos);
            scale = pos.y;
            obj->work[3] = 0;
            break;
        case 7:
            obj->work[3]++;
            scale = 1.0f - 0.1f * obj->work[3];
            Hu3DModelScaleSet(obj->mdlId[obj->work[2]], scale, scale, scale);
            if (obj->work[3] > 10) {
                obj->work[3] = 0;
                obj->work[1] = 0;
                Hu3DModelAttrSet(obj->mdlId[10], HU3D_ATTR_DISPOFF);
                Hu3DModelAttrSet(obj->mdlId[obj->work[2]], HU3D_ATTR_DISPOFF);
            }
            break;
    }
    Hu3DMotionTimeSet(obj->mdlId[obj->work[2]], 1.0f);
}

HU3D_PARMAN_PARAM lbl_1_data_354 = {
    50,
    0,
    2.0f,
    50.0f,
    45.0f,
    { 0.0f, -0.08f, 0.0f },
    2.0f,
    1.02f,
    20.0f,
    0.99f,
    2,
    { { 255, 255, 192, 255 }, { 255, 255, 64, 255 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
    { { 255, 128, 128, 16 }, { 255, 64, 32, 16 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
};

void fn_1_7870(void)
{
    lbl_1_bss_2A8 = omAddObjEx(lbl_1_bss_674, 0x1600, 1, 1, -1, fn_1_7C38);
    lbl_1_bss_2A8->work[0] = 0;
    lbl_1_bss_2A8->work[1] = 0;
    lbl_1_bss_2A8->work[2] = 0;
    lbl_1_bss_2A8->data = NULL;
    lbl_1_bss_2A8->mdlId[0] = Hu3DModelCreateData(DATANUM(DATA_mgmbattle, 0x3B));
    Hu3DModelCameraSet(lbl_1_bss_2A8->mdlId[0], HU3D_CAM0);
    Hu3DModelLayerSet(lbl_1_bss_2A8->mdlId[0], 0);
    lbl_1_bss_2A8->mtnId[0] = Hu3DJointMotionData(lbl_1_bss_2A8->mdlId[0], DATANUM(DATA_mgmbattle, 0x3C));
    Hu3DMotionSet(lbl_1_bss_2A8->mdlId[0], lbl_1_bss_2A8->mtnId[0]);
    Hu3DModelAttrSet(lbl_1_bss_2A8->mdlId[0], HU3D_MOTATTR_LOOP);
    lbl_1_bss_2A8->stat |= OM_STAT_MODELPAUSE;
    Hu3DModelAttrSet(lbl_1_bss_2A8->mdlId[0], HU3D_ATTR_DISPOFF);
    lbl_1_bss_2A4 = Hu3DParManCreate(HuSprAnimRead(HuDataSelHeapReadNum(DATANUM(DATA_effect, 0x01), HU_MEMNUM_OVL, HEAP_MODEL)), 100, &lbl_1_data_354);
    Hu3DParManAttrSet(lbl_1_bss_2A4, HU3D_PARMAN_ATTR_RANDSPEED70 | HU3D_PARMAN_ATTR_RANDSCALE70 | HU3D_PARMAN_ATTR_SCALEJITTER);
    Hu3DParticleBlendModeSet(Hu3DParManModelIDGet(lbl_1_bss_2A4), HU3D_PARTICLE_BLEND_ADDCOL);
    Hu3DParManRotSet(lbl_1_bss_2A4, 90.0f, 0.0f, 0.0f);
    Hu3DParManAttrSet(lbl_1_bss_2A4, HU3D_PARMAN_ATTR_TIMEUP);
}

void fn_1_7AF0(void)
{
    HuVecF pos = { 800.0f, 150.0f, -800.0f };
    HuVecF rot = { 0.0f, 270.0f, 0.0f };

    VECAdd(&pos, &Center, &pos);
    Hu3DModelPosSetV(lbl_1_bss_2A8->mdlId[0], &pos);
    Hu3DModelRotSetV(lbl_1_bss_2A8->mdlId[0], &rot);
    Hu3DParManPosSet(lbl_1_bss_2A4, pos.x, pos.y, pos.z);
    Hu3DModelAttrReset(lbl_1_bss_2A8->mdlId[0], HU3D_ATTR_DISPOFF);
    Hu3DParManAttrReset(lbl_1_bss_2A4, HU3D_PARMAN_ATTR_TIMEUP);
    lbl_1_bss_2A8->work[0] = 1;
    lbl_1_bss_2A8->work[1] = 0;
    lbl_1_bss_2A8->work[2] = 0;
    lbl_1_data_8E0 = HuAudFXPlayVol(1052, 72);
}

void fn_1_7C38(OMOBJ *obj)
{
    s16 pan;
    HuVecF pos;
    HuVecF rot;
    HuVecF dir;

    Hu3DModelPosGet(obj->mdlId[0], &pos);
    switch (obj->work[0]) {
        case 0:
            Hu3DModelAttrSet(obj->mdlId[0], HU3D_ATTR_DISPOFF);
            break;
        case 1:
            obj->work[1]++;
            if (obj->work[1] >= 0x1FFFF) {
                obj->work[1] = 0x1FFFF;
            }
            Hu3DModelAttrReset(obj->mdlId[0], HU3D_ATTR_DISPOFF);
            Hu3DModelRotGet(obj->mdlId[0], &rot);
            obj->work[2] += 4;
            if (obj->work[2] >= 360) {
                obj->work[2] -= 360;
            }
            pos.y += 1.2000000476837158 * HuSin(obj->work[2]);
            if (obj->work[1] <= 80) {
                pos.x -= 10.0f;
            }
            else {
                rot.y += 0.5f;
                if (rot.y >= 360.0f) {
                    rot.y -= 360.0f;
                }
                dir.x = dir.y = 0.0f;
                dir.z = 5.0f;
                fn_1_1B0AC(rot.x, rot.y, rot.z, dir, &dir);
                VECAdd(&pos, &dir, &pos);
            }
            Hu3DModelRotSetV(obj->mdlId[0], &rot);
            if (rot.y <= 180.0f) {
                pan = 48.0f + 32.0f * (rot.y / 180.0f);
            }
            else {
                pan = 48.0f + 32.0f * (1.0f - (rot.y - 180.0f) / 180.0f);
            }
            if (lbl_1_data_8E0 >= 0) {
                HuAudFXPanning(lbl_1_data_8E0, pan);
            }
            break;
        default:
            obj->work[0] = 0;
            break;
    }
    Hu3DModelPosSetV(obj->mdlId[0], &pos);
    Hu3DParManPosSet(lbl_1_bss_2A4, pos.x, pos.y, pos.z);
}

void fn_1_7F94(void)
{
    lbl_1_bss_2A0 = omAddObjEx(lbl_1_bss_674, 0x1700, 2, 1, -1, fn_1_88D8);
    lbl_1_bss_2A0->work[0] = 0;
    lbl_1_bss_2A0->work[1] = 0;
    lbl_1_bss_2A0->work[2] = 0;
    lbl_1_bss_2A0->data = NULL;
    lbl_1_bss_2A0->mdlId[0] = Hu3DModelCreateData(DATANUM(DATA_mgmbattle, 0x00));
    Hu3DModelCameraSet(lbl_1_bss_2A0->mdlId[0], HU3D_CAM0);
    Hu3DModelLayerSet(lbl_1_bss_2A0->mdlId[0], 0);
    lbl_1_bss_2A0->mdlId[1] = Hu3DModelCreateData(DATANUM(DATA_mgmbattle, 0x3D));
    Hu3DModelCameraSet(lbl_1_bss_2A0->mdlId[1], HU3D_CAM0);
    Hu3DModelLayerSet(lbl_1_bss_2A0->mdlId[1], 0);
    Hu3DModelScaleSet(lbl_1_bss_2A0->mdlId[1], 0.7f, 0.7f, 0.7f);
    lbl_1_bss_2A0->mtnId[1] = Hu3DJointMotionData(lbl_1_bss_2A0->mdlId[1], DATANUM(DATA_mgmbattle, 0x3E));
    Hu3DMotionSet(lbl_1_bss_2A0->mdlId[1], lbl_1_bss_2A0->mtnId[1]);
    lbl_1_bss_2A0->stat |= OM_STAT_MODELPAUSE;
    Hu3DModelAttrSet(lbl_1_bss_2A0->mdlId[0], HU3D_MOTATTR_LOOP);
    Hu3DModelAttrSet(lbl_1_bss_2A0->mdlId[1], HU3D_MOTATTR_LOOP);
    Hu3DModelAttrSet(lbl_1_bss_2A0->mdlId[0], HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(lbl_1_bss_2A0->mdlId[1], HU3D_ATTR_DISPOFF);
}

/* The airship brings the confetti once a team is one win away */
void fn_1_8244(void)
{
    if (MgGameNo >= MgModeScore[0] + 1 || MgGameNo >= MgModeScore[1] + 1 || MgGameNo >= MgModeScore[2] + 1 || MgGameNo >= MgModeScore[3] + 1) {
        lbl_1_bss_2A0->objFunc = fn_1_8558;
        lbl_1_bss_2A0->work[0] = 0;
        lbl_1_bss_2A0->work[1] = 0;
        lbl_1_bss_2A0->work[2] = 0;
        Hu3DModelScaleSet(lbl_1_bss_2A0->mdlId[1], 0.7f, 0.7f, 0.7f);
        Hu3DMotionSet(lbl_1_bss_2A0->mdlId[1], lbl_1_bss_2A0->mtnId[1]);
        Hu3DModelAttrSet(lbl_1_bss_2A0->mdlId[0], HU3D_MOTATTR_LOOP);
        Hu3DModelAttrSet(lbl_1_bss_2A0->mdlId[1], HU3D_MOTATTR_LOOP);
        Hu3DModelAttrSet(lbl_1_bss_2A0->mdlId[0], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(lbl_1_bss_2A0->mdlId[1], HU3D_ATTR_DISPOFF);
        fn_1_9808();
    }
}

HuVecF lbl_1_data_3A4 = { 0.0f, 25.0f, -100.0f };
HuVecF lbl_1_data_3B0 = { -400.0f, 100.0f, -700.0f };
HuVecF lbl_1_data_3BC = { -400.0f, -1000.0f, -700.0f };

void fn_1_8428(void)
{
    HuVecF pos;

    Hu3DModelPosGet(lbl_1_bss_3DC->mdlId[1], &pos);
    VECAdd(&pos, &lbl_1_data_3B0, &lbl_1_data_3B0);
    VECAdd(&pos, &lbl_1_data_3BC, &lbl_1_data_3BC);
    Hu3DModelAttrReset(lbl_1_bss_2A0->mdlId[0], HU3D_ATTR_DISPOFF);
    Hu3DModelAttrReset(lbl_1_bss_2A0->mdlId[1], HU3D_ATTR_DISPOFF);
    Hu3DModelPosSetV(lbl_1_bss_2A0->mdlId[0], &lbl_1_data_3BC);
    VECAdd(&lbl_1_data_3BC, &lbl_1_data_3A4, &pos);
    Hu3DModelPosSetV(lbl_1_bss_2A0->mdlId[1], &pos);
    lbl_1_bss_2A0->work[0] = 1;
    lbl_1_bss_2A0->work[1] = 0;
    lbl_1_bss_2A0->work[2] = 0;
}

void fn_1_8558(OMOBJ *obj)
{
    HuVecF pos;
    HuVecF dir;

    Hu3DModelPosGet(obj->mdlId[0], &pos);
    switch (obj->work[0]) {
        case 0:
            Hu3DModelAttrSet(obj->mdlId[0], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrSet(obj->mdlId[1], HU3D_ATTR_DISPOFF);
            break;
        case 1:
            Hu3DModelAttrReset(obj->mdlId[0], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrReset(obj->mdlId[1], HU3D_ATTR_DISPOFF);
            VECSubtract(&lbl_1_data_3B0, &pos, &dir);
            if (fn_1_1AF5C(&dir, &dir)) {
                VECScale(&dir, &dir, 5.0f);
            }
            else {
                dir.x = dir.y = dir.z = 0.0f;
            }
            VECAdd(&pos, &dir, &pos);
            VECSubtract(&lbl_1_data_3B0, &pos, &dir);
            if (VECSquareMag(&dir) <= 25.0f) {
                obj->work[0] = 2;
                obj->work[1] = 0;
                obj->work[2] = 0;
                dir = pos;
                dir.y += 100.0f;
                fn_1_9E10(dir);
            }
            break;
        case 2:
            Hu3DModelAttrReset(obj->mdlId[0], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrReset(obj->mdlId[1], HU3D_ATTR_DISPOFF);
            obj->work[1] += 3;
            if (obj->work[1] >= 360) {
                obj->work[1] -= 360;
            }
            pos.y += HuSin(obj->work[1]);
            obj->work[2]++;
            if (obj->work[2] >= 360) {
                obj->work[2] -= 360;
            }
            pos.x += 7.0 * HuSin(obj->work[2]);
            dir = pos;
            dir.y += 100.0f;
            fn_1_A0C0(dir);
            break;
        default:
            obj->work[0] = 0;
            break;
    }
    Hu3DModelPosSetV(obj->mdlId[0], &pos);
    VECAdd(&pos, &lbl_1_data_3A4, &pos);
    Hu3DModelPosSetV(obj->mdlId[1], &pos);
}

/* The airship passes behind the stage, in one of eight ways */
void fn_1_88D8(OMOBJ *obj)
{
    HuVecF pos;
    HuVecF scale;
    HuVecF ofs;
    s16 no;

    Hu3DModelScaleGet(obj->mdlId[0], &scale);
    Hu3DModelPosGet(obj->mdlId[0], &pos);
    switch (obj->work[0]) {
        case 0:
            Hu3DModelAttrSet(obj->mdlId[0], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrSet(obj->mdlId[1], HU3D_ATTR_DISPOFF);
            no = frandmod(8);
            no += 4;
            obj->work[0] = no;
            obj->work[1] = 0;
            obj->work[2] = 0;
            break;
        case 4:
            Hu3DModelAttrReset(obj->mdlId[0], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrReset(obj->mdlId[1], HU3D_ATTR_DISPOFF);
            scale.x = scale.y = scale.z = 0.4f;
            if (obj->work[2] == 0) {
                pos.x = -1500.0f;
                pos.y = 0.0f;
                pos.z = -1000.0f;
            }
            pos.x += 5.0f * scale.x;
            if (pos.x >= 4500.0f) {
                obj->work[0] = 0;
            }
            obj->work[1] += 3;
            if (obj->work[1] >= 360) {
                obj->work[1] -= 360;
            }
            pos.y += scale.x * HuSin(obj->work[1]);
            obj->work[2]++;
            if (obj->work[2] >= 0x7FFFFFFF) {
                obj->work[2] = 0x7FFFFFFF;
            }
            break;
        case 5:
            Hu3DModelAttrReset(obj->mdlId[0], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrReset(obj->mdlId[1], HU3D_ATTR_DISPOFF);
            if (obj->work[2] == 0) {
                scale.x = scale.y = scale.z = 0.6f;
                pos.x = -1500.0f;
                pos.y = 0.0f;
                pos.z = -1000.0f;
            }
            scale.x -= 0.001f * scale.x;
            if (scale.x <= 0.1f) {
                scale.x = 0.1f;
            }
            scale.y = scale.z = scale.x;
            pos.x += 5.0f * scale.x;
            if (pos.x >= 4500.0f) {
                obj->work[0] = 0;
            }
            obj->work[1] += 3;
            if (obj->work[1] >= 360) {
                obj->work[1] -= 360;
            }
            pos.y += scale.x * HuSin(obj->work[1]);
            obj->work[2]++;
            if (obj->work[2] >= 0x7FFFFFFF) {
                obj->work[2] = 0x7FFFFFFF;
            }
            break;
        case 6:
            Hu3DModelAttrReset(obj->mdlId[0], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrReset(obj->mdlId[1], HU3D_ATTR_DISPOFF);
            if (obj->work[2] == 0) {
                scale.x = scale.y = scale.z = 0.1f;
                pos.x = -1500.0f;
                pos.y = 0.0f;
                pos.z = -1000.0f;
            }
            scale.x += 0.001f * scale.x;
            if (scale.x >= 0.6f) {
                scale.x = 0.6f;
            }
            scale.y = scale.z = scale.x;
            pos.x += 5.0f * scale.x;
            if (pos.x >= 4500.0f) {
                obj->work[0] = 0;
            }
            obj->work[1] += 3;
            if (obj->work[1] >= 360) {
                obj->work[1] -= 360;
            }
            pos.y += scale.x * HuSin(obj->work[1]);
            obj->work[2]++;
            if (obj->work[2] >= 0x7FFFFFFF) {
                obj->work[2] = 0x7FFFFFFF;
            }
            break;
        case 7:
            Hu3DModelAttrReset(obj->mdlId[0], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrReset(obj->mdlId[1], HU3D_ATTR_DISPOFF);
            if (obj->work[2] == 0) {
                scale.x = scale.y = scale.z = 0.6f;
                pos.x = -1500.0f;
                pos.y = -1000.0f;
                pos.z = -1000.0f;
            }
            scale.x -= 0.001f * scale.x;
            if (scale.x <= 0.2f) {
                scale.x = 0.2f;
            }
            scale.y = scale.z = scale.x;
            pos.x += 5.0f * scale.x;
            pos.y += scale.x;
            if (pos.x >= 4500.0f || pos.y >= 1000.0f) {
                obj->work[0] = 0;
            }
            obj->work[1] += 3;
            if (obj->work[1] >= 360) {
                obj->work[1] -= 360;
            }
            pos.y += scale.x * HuSin(obj->work[1]);
            obj->work[2]++;
            if (obj->work[2] >= 0x7FFFFFFF) {
                obj->work[2] = 0x7FFFFFFF;
            }
            break;
        case 8:
            Hu3DModelAttrReset(obj->mdlId[0], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrReset(obj->mdlId[1], HU3D_ATTR_DISPOFF);
            if (obj->work[2] == 0) {
                scale.x = scale.y = scale.z = 0.2f;
                pos.x = -1500.0f;
                pos.y = 1000.0f;
                pos.z = -1000.0f;
            }
            scale.x += 0.001f * scale.x;
            if (scale.x >= 0.4f) {
                scale.x = 0.4f;
            }
            scale.y = scale.z = scale.x;
            pos.x += 5.0f * scale.x;
            pos.y -= scale.x;
            if (pos.x >= 4500.0f || pos.y <= -1500.0f) {
                obj->work[0] = 0;
            }
            obj->work[1] += 3;
            if (obj->work[1] >= 360) {
                obj->work[1] -= 360;
            }
            pos.y += scale.x * HuSin(obj->work[1]);
            obj->work[2]++;
            if (obj->work[2] >= 0x7FFFFFFF) {
                obj->work[2] = 0x7FFFFFFF;
            }
            break;
        case 9:
            Hu3DModelAttrReset(obj->mdlId[0], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrReset(obj->mdlId[1], HU3D_ATTR_DISPOFF);
            scale.x = scale.y = scale.z = 0.4f;
            if (obj->work[2] == 0) {
                pos.x = 4500.0f;
                pos.y = 0.0f;
                pos.z = -1000.0f;
            }
            pos.x -= 5.0f * scale.x;
            if (pos.x <= -1500.0f) {
                obj->work[0] = 0;
            }
            obj->work[1] += 3;
            if (obj->work[1] >= 360) {
                obj->work[1] -= 360;
            }
            pos.y += scale.x * HuSin(obj->work[1]);
            obj->work[2]++;
            if (obj->work[2] >= 0x7FFFFFFF) {
                obj->work[2] = 0x7FFFFFFF;
            }
            break;
        case 10:
            Hu3DModelAttrReset(obj->mdlId[0], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrReset(obj->mdlId[1], HU3D_ATTR_DISPOFF);
            if (obj->work[2] == 0) {
                scale.x = scale.y = scale.z = 0.6f;
                pos.x = 4500.0f;
                pos.y = 0.0f;
                pos.z = -1000.0f;
            }
            scale.x -= 0.001f * scale.x;
            if (scale.x <= 0.1f) {
                scale.x = 0.1f;
            }
            scale.y = scale.z = scale.x;
            pos.x -= 5.0f * scale.x;
            if (pos.x <= -1500.0f) {
                obj->work[0] = 0;
            }
            obj->work[1] += 3;
            if (obj->work[1] >= 360) {
                obj->work[1] -= 360;
            }
            pos.y += scale.x * HuSin(obj->work[1]);
            obj->work[2]++;
            if (obj->work[2] >= 0x7FFFFFFF) {
                obj->work[2] = 0x7FFFFFFF;
            }
            break;
        case 11:
            Hu3DModelAttrReset(obj->mdlId[0], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrReset(obj->mdlId[1], HU3D_ATTR_DISPOFF);
            obj->work[0] = 0;
            if (obj->work[2] == 0) {
                scale.x = scale.y = scale.z = 0.1f;
                pos.x = 4500.0f;
                pos.y = 0.0f;
                pos.z = -1000.0f;
            }
            scale.x += 0.001f * scale.x;
            if (scale.x >= 0.6f) {
                scale.x = 0.6f;
            }
            scale.y = scale.z = scale.x;
            pos.x -= 5.0f * scale.x;
            if (pos.x <= -1500.0f) {
                obj->work[0] = 0;
            }
            obj->work[1] += 3;
            if (obj->work[1] >= 360) {
                obj->work[1] -= 360;
            }
            pos.y += scale.x * HuSin(obj->work[1]);
            obj->work[2]++;
            if (obj->work[2] >= 0x7FFFFFFF) {
                obj->work[2] = 0x7FFFFFFF;
            }
            break;
        default:
            obj->work[0] = 0;
            break;
    }
    Hu3DModelScaleSetV(obj->mdlId[0], &scale);
    Hu3DModelPosSetV(obj->mdlId[0], &pos);
    ofs = lbl_1_data_3A4;
    VECScale(&ofs, &ofs, scale.x);
    VECAdd(&pos, &ofs, &pos);
    VECScale(&scale, &scale, 0.7f);
    Hu3DModelPosSetV(obj->mdlId[1], &pos);
    Hu3DModelScaleSetV(obj->mdlId[1], &scale);
}

void fn_1_9808(void)
{
    s16 i;
    s16 no;

    lbl_1_bss_290 = omAddObjEx(lbl_1_bss_674, 0x1800, CONFETTI_MODEL_MAX, 0, -1, fn_1_A0E4);
    lbl_1_bss_290->work[0] = 0;
    lbl_1_bss_290->data = HuMemDirectMallocNum(HEAP_HEAP, CONFETTI_MODEL_MAX * sizeof(BATTLE_CONFETTI), HU_MEMNUM_OVL);
    memset(lbl_1_bss_290->data, 0, CONFETTI_MODEL_MAX * sizeof(BATTLE_CONFETTI));
    lbl_1_bss_290->mdlId[0] = Hu3DModelCreateData(DATANUM(DATA_mgmbattle, 0x01));
    lbl_1_bss_290->mdlId[1] = Hu3DModelCreateData(DATANUM(DATA_mgmbattle, 0x02));
    lbl_1_bss_290->mdlId[2] = Hu3DModelCreateData(DATANUM(DATA_mgmbattle, 0x03));
    lbl_1_bss_290->mdlId[3] = Hu3DModelCreateData(DATANUM(DATA_mgmbattle, 0x04));
    Hu3DModelCameraSet(lbl_1_bss_290->mdlId[0], HU3D_CAM0);
    Hu3DModelCameraSet(lbl_1_bss_290->mdlId[1], HU3D_CAM0);
    Hu3DModelCameraSet(lbl_1_bss_290->mdlId[2], HU3D_CAM0);
    Hu3DModelCameraSet(lbl_1_bss_290->mdlId[3], HU3D_CAM0);
    Hu3DModelLayerSet(lbl_1_bss_290->mdlId[0], 0);
    Hu3DModelLayerSet(lbl_1_bss_290->mdlId[1], 0);
    Hu3DModelLayerSet(lbl_1_bss_290->mdlId[2], 0);
    Hu3DModelLayerSet(lbl_1_bss_290->mdlId[3], 0);
    Hu3DModelScaleSet(lbl_1_bss_290->mdlId[0], 0.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(lbl_1_bss_290->mdlId[1], 0.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(lbl_1_bss_290->mdlId[2], 0.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(lbl_1_bss_290->mdlId[3], 0.0f, 0.0f, 0.0f);
    for (i = 0; i < CONFETTI_MODEL_MAX - 4; i++) {
        no = i / 4;
        lbl_1_bss_290->mdlId[i + 4] = Hu3DModelLink(lbl_1_bss_290->mdlId[no]);
        Hu3DModelCameraSet(lbl_1_bss_290->mdlId[i + 4], HU3D_CAM0);
        Hu3DModelLayerSet(lbl_1_bss_290->mdlId[i + 4], 0);
        Hu3DModelScaleSet(lbl_1_bss_290->mdlId[i + 4], 0.0f, 0.0f, 0.0f);
    }
    lbl_1_bss_2A0->stat |= OM_STAT_MODELPAUSE;
    lbl_1_bss_294.x = lbl_1_bss_294.y = lbl_1_bss_294.z = 0.0f;
    for (i = 0; i < CONFETTI_MAX; i++) {
        no = i % 4;
        lbl_1_bss_240[i] = Hu3DModelLink(lbl_1_bss_290->mdlId[no]);
        Hu3DModelCameraSet(lbl_1_bss_240[i], HU3D_CAM0);
        Hu3DModelLayerSet(lbl_1_bss_240[i], 0);
        Hu3DModelScaleSet(lbl_1_bss_240[i], 0.0f, 0.0f, 0.0f);
        lbl_1_bss_268[i] = 0;
        lbl_1_bss_1F0[i] = 0.0f;
        lbl_1_bss_100[i].x = lbl_1_bss_100[i].y = lbl_1_bss_100[i].z = 0.0f;
    }
}

void fn_1_9E10(HuVecF pos)
{
    s16 i;
    BATTLE_CONFETTI *work;
    HuVecF scale;

    lbl_1_bss_290->work[0] = 1;
    lbl_1_bss_294 = pos;
    for (i = 0; i < CONFETTI_MODEL_MAX; i++) {
        work = &((BATTLE_CONFETTI *)lbl_1_bss_290->data)[i];
        scale.x = scale.y = scale.z = 0.0f;
        work->time = frandmod(20) + 1;
        work->time = -12.5f * work->time;
        Hu3DModelScaleSetV(lbl_1_bss_290->mdlId[i], &scale);
        Hu3DModelPosSetV(lbl_1_bss_290->mdlId[i], &pos);
        Hu3DModelRotSetV(lbl_1_bss_290->mdlId[i], &CRot);
    }
    for (i = 0; i < CONFETTI_MAX; i++) {
        scale.x = scale.y = scale.z = 0.0f;
        lbl_1_bss_268[i] = frandmod(20) + 1;
        lbl_1_bss_268[i] = -12.5f * lbl_1_bss_268[i];
        Hu3DModelScaleSetV(lbl_1_bss_240[i], &scale);
        Hu3DModelPosSetV(lbl_1_bss_240[i], &pos);
        Hu3DModelRotSetV(lbl_1_bss_240[i], &CRot);
    }
}

void fn_1_A0C0(HuVecF pos)
{
    lbl_1_bss_294 = pos;
}

void fn_1_A0E4(OMOBJ *obj)
{
    Mtx mtx;
    HuVecF scale;
    HuVecF pos;
    BATTLE_CONFETTI *work;
    s16 i;

    switch (obj->work[0]) {
        case 0:
            break;
        case 1:
            for (i = 0; i < CONFETTI_MODEL_MAX; i++) {
                work = &((BATTLE_CONFETTI *)obj->data)[i];
                Hu3DModelScaleGet(obj->mdlId[i], &scale);
                Hu3DModelPosGet(obj->mdlId[i], &pos);
                work->rot += 12.0f;
                if (work->rot >= 360.0f) {
                    work->rot -= 360.0f;
                }
                MTXRotRad(mtx, 'z', MTXDegToRad(work->rot));
                Hu3DModelMtxSet(obj->mdlId[i], &mtx);
                work->time++;
                if (work->time == 0) {
                    scale.x = scale.y = scale.z = 0.1f;
                    pos = lbl_1_bss_294;
                    work->vel.x = 0.06f * (frandmod(100) - 50.0f);
                    work->vel.y = 10.0f + frandmod(6);
                    work->vel.z = 1.0f;
                }
                else if (work->time > 0) {
                    scale.x = scale.y = scale.z += 0.1f;
                    if (scale.x >= 1.0f) {
                        scale.x = scale.y = scale.z = 1.0f;
                    }
                    work->vel.x = work->vel.x - 0.015f * work->vel.x;
                    work->vel.y -= 1.0f;
                    if (work->vel.y <= -4.0f) {
                        work->vel.y = -4.0f;
                    }
                    pos.x += work->vel.x;
                    pos.y += work->vel.y;
                    pos.z += work->vel.z;
                    if (work->time >= 250) {
                        scale.x = scale.y = scale.z = 0.0f;
                        work->time = frandmod(20) + 1;
                        work->time = -12.5f * work->time;
                        pos = lbl_1_bss_294;
                    }
                }
                Hu3DModelScaleSetV(obj->mdlId[i], &scale);
                Hu3DModelPosSetV(obj->mdlId[i], &pos);
                Hu3DModelRotSet(obj->mdlId[i], CRot.x, CRot.y, CRot.z);
            }
            for (i = 0; i < CONFETTI_MAX; i++) {
                Hu3DModelScaleGet(lbl_1_bss_240[i], &scale);
                Hu3DModelPosGet(lbl_1_bss_240[i], &pos);
                lbl_1_bss_1F0[i] += 12.0f;
                if (lbl_1_bss_1F0[i] >= 360.0f) {
                    lbl_1_bss_1F0[i] -= 360.0f;
                }
                MTXRotRad(mtx, 'z', MTXDegToRad(lbl_1_bss_1F0[i]));
                Hu3DModelMtxSet(lbl_1_bss_240[i], &mtx);
                lbl_1_bss_268[i]++;
                if (lbl_1_bss_268[i] == 0) {
                    scale.x = scale.y = scale.z = 0.1f;
                    Hu3DModelPosGet(lbl_1_bss_3DC->mdlId[1], &pos);
                    pos.x += 10.0f * (frandmod(100) - 50.0f);
                    pos.y += 900.0f;
                    pos.z += 800.0f;
                    lbl_1_bss_100[i].x = 0.03f * (frandmod(100) - 50.0f);
                    lbl_1_bss_100[i].y = 0.0f;
                    lbl_1_bss_100[i].z = 0.0f;
                }
                else if (lbl_1_bss_268[i] > 0) {
                    scale.x = scale.y = scale.z += 0.1f;
                    if (scale.x >= 1.0f) {
                        scale.x = scale.y = scale.z = 1.0f;
                    }
                    lbl_1_bss_100[i].x = lbl_1_bss_100[i].x - 0.015f * lbl_1_bss_100[i].x;
                    lbl_1_bss_100[i].y -= 1.0f;
                    if (lbl_1_bss_100[i].y <= -4.5f) {
                        lbl_1_bss_100[i].y = -4.5f;
                    }
                    pos.x += lbl_1_bss_100[i].x;
                    pos.y += lbl_1_bss_100[i].y;
                    pos.z += lbl_1_bss_100[i].z;
                    if (lbl_1_bss_268[i] >= 250) {
                        scale.x = scale.y = scale.z = 0.0f;
                        lbl_1_bss_268[i] = frandmod(20) + 1;
                        lbl_1_bss_268[i] = -12.5f * lbl_1_bss_268[i];
                        pos = lbl_1_bss_294;
                    }
                }
                Hu3DModelScaleSetV(lbl_1_bss_240[i], &scale);
                Hu3DModelPosSetV(lbl_1_bss_240[i], &pos);
                Hu3DModelRotSet(lbl_1_bss_240[i], CRot.x, CRot.y, CRot.z);
            }
            break;
        case 2:
            break;
    }
}
