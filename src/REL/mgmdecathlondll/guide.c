/* The host, the sign with the event's number and the spectators */
#include "REL/mgmdecathlondll/mgmdecathlon.h"
#include "game/audio.h"
#include "game/data.h"
#include "game/memory.h"
#include "string.h"

#include "datadir_enum.h"

#define MOT_ENDCHECK(modelId) \
    (Hu3DData[modelId].motWork.speed + Hu3DMotionTimeGet(modelId) >= Hu3DMotionMaxTimeGet(modelId))

/* .bss comes out in reverse definition order */
OMOBJ *lbl_1_bss_A0;
OMOBJ *lbl_1_bss_9C;
HU3D_MODELID lbl_1_bss_98;
HU3D_MOTIONID lbl_1_bss_96;
HU3D_MOTIONID lbl_1_bss_94;
OMOBJ *lbl_1_bss_90;

HuVecF lbl_1_data_358 = { 0.0f, 0.0f, 185.0f };

/* work: [0] talk, [1] applause (1 on, 2 stop), [2] frames of the jump away, [3] turned to the sign */
void fn_1_6960(void)
{
    lbl_1_bss_A0 = omAddObjEx(lbl_1_bss_C0, 0x1200, 2, 6, OM_GRP_NONE, fn_1_6E80);
    lbl_1_bss_A0->data = NULL;
    lbl_1_bss_A0->work[0] = 0;
    lbl_1_bss_A0->work[1] = 0;
    lbl_1_bss_A0->work[2] = 0;
    lbl_1_bss_A0->work[3] = 0;
    lbl_1_bss_A0->stat |= OM_STAT_MODELPAUSE;
    lbl_1_bss_A0->mdlId[0] = Hu3DModelCreateData(DATANUM(DATA_mgmdecathlon, 0x2D));
    Hu3DModelCameraSet(lbl_1_bss_A0->mdlId[0], HU3D_CAM0);
    Hu3DModelLayerSet(lbl_1_bss_A0->mdlId[0], 5);
    Hu3DModelPosSetV(lbl_1_bss_A0->mdlId[0], &lbl_1_data_358);
    Hu3DModelAttrSet(lbl_1_bss_A0->mdlId[0], HU3D_MOTATTR_LOOP);
    Hu3DModelScaleSet(lbl_1_bss_A0->mdlId[0], 1.0f, 1.0f, 1.0f);
    Hu3DModelShadowSet(lbl_1_bss_A0->mdlId[0]);
    Hu3DLLightCreate(lbl_1_bss_A0->mdlId[0], 0.0f, 1500.0f, 1500.0f, 0.0f, -0.1f, -1.0f, 204, 204, 204);
    lbl_1_bss_A0->mdlId[1] = Hu3DModelCreateData(DATANUM(DATA_mgmdecathlon, 0x34));
    Hu3DModelHookSet(lbl_1_bss_A0->mdlId[0], "f-itemhook_R", lbl_1_bss_A0->mdlId[1]);
    lbl_1_bss_A0->mtnId[0] = Hu3DJointMotionData(lbl_1_bss_A0->mdlId[0], DATANUM(DATA_mgmdecathlon, 0x2E));
    Hu3DMotionSet(lbl_1_bss_A0->mdlId[0], lbl_1_bss_A0->mtnId[0]);
    lbl_1_bss_A0->mtnId[1] = Hu3DJointMotionData(lbl_1_bss_A0->mdlId[0], DATANUM(DATA_mgmdecathlon, 0x2F));
    lbl_1_bss_A0->mtnId[2] = Hu3DJointMotionData(lbl_1_bss_A0->mdlId[0], DATANUM(DATA_mgmdecathlon, 0x30));
    lbl_1_bss_A0->mtnId[3] = Hu3DJointMotionData(lbl_1_bss_A0->mdlId[0], DATANUM(DATA_mgmdecathlon, 0x31));
    lbl_1_bss_A0->mtnId[4] = Hu3DJointMotionData(lbl_1_bss_A0->mdlId[0], DATANUM(DATA_mgmdecathlon, 0x32));
    lbl_1_bss_A0->mtnId[5] = Hu3DJointMotionData(lbl_1_bss_A0->mdlId[0], DATANUM(DATA_mgmdecathlon, 0x33));
}

void fn_1_6DC4(u16 dispF)
{
    if (lbl_1_bss_A0->work[1] == 0 && dispF) {
        lbl_1_bss_A0->work[1] = 1;
    }
    if (lbl_1_bss_A0->work[1] != 0 && !dispF) {
        lbl_1_bss_A0->work[1] = 2;
    }
}

void fn_1_6E38(void)
{
    lbl_1_bss_A0->work[0] = 1;
}

void fn_1_6E50(void)
{
    lbl_1_bss_A0->work[2] = 25;
}

void fn_1_6E68(void)
{
    lbl_1_bss_A0->work[3] = 1;
}

void fn_1_6E80(OMOBJ *obj)
{
    float t;
    float tInv;
    HuVecF vec;

    if (obj->work[2] != 0) {
        Hu3DModelPosGet(obj->mdlId[0], &vec);
        t = obj->work[2] / 25.0f;
        tInv = 1.0f - t;
        vec.x += 17.0f * tInv;
        vec.y += 23.0f * t;
        Hu3DModelPosSetV(obj->mdlId[0], &vec);
        obj->work[2]--;
        if (obj->work[2] == 0) {
            Hu3DModelAttrSet(obj->mdlId[0], HU3D_MOTATTR_PAUSE);
            Hu3DMotionShiftSet(obj->mdlId[0], obj->mtnId[0], 0.0f, 4.0f, HU3D_MOTATTR_LOOP);
            Hu3DMotionSpeedSet(obj->mdlId[0], 1.0f);
            obj->work[0] = 0;
            obj->work[1] = 0;
            obj->work[2] = 0;
        }
        else if (Hu3DMotionShiftIDGet(obj->mdlId[0]) < 0 && obj->mtnId[3] != Hu3DMotionIDGet(obj->mdlId[0])) {
            Hu3DModelAttrSet(obj->mdlId[0], HU3D_MOTATTR_PAUSE);
            Hu3DMotionShiftSet(obj->mdlId[0], obj->mtnId[3], 0.0f, 4.0f, HU3D_MOTATTR_LOOP);
            Hu3DMotionSpeedSet(obj->mdlId[0], 1.0f);
        }
        else if (Hu3DMotionShiftIDGet(obj->mdlId[0]) < 0 && obj->mtnId[3] == Hu3DMotionIDGet(obj->mdlId[0])) {
            if (MOT_ENDCHECK(obj->mdlId[0])) {
                Hu3DModelAttrSet(obj->mdlId[0], HU3D_MOTATTR_PAUSE);
            }
        }
    }
    else if (obj->work[3] != 0) {
        Hu3DModelRotGet(obj->mdlId[0], &vec);
        vec.y -= 1.0f;
        if (vec.y <= -40.0f) {
            vec.y = -40.0f;
        }
        Hu3DModelRotSetV(obj->mdlId[0], &vec);
        if (Hu3DMotionShiftIDGet(obj->mdlId[0]) < 0 && obj->mtnId[5] != Hu3DMotionIDGet(obj->mdlId[0])) {
            Hu3DMotionShiftSet(obj->mdlId[0], obj->mtnId[5], 0.0f, 6.0f, HU3D_MOTATTR_LOOP);
            Hu3DMotionSpeedSet(obj->mdlId[0], 1.0f);
        }
    }
    else if (obj->work[1] != 0) {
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
        }
        else if (Hu3DMotionShiftIDGet(obj->mdlId[0]) < 0) {
            Hu3DModelAttrSet(obj->mdlId[0], HU3D_MOTATTR_PAUSE);
            Hu3DMotionShiftSet(obj->mdlId[0], obj->mtnId[0], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
            Hu3DMotionSpeedSet(obj->mdlId[0], 1.0f);
            obj->work[1] = 0;
            obj->work[0] = 0;
        }
    }
    else if (obj->work[0] != 0) {
        if (Hu3DMotionShiftIDGet(obj->mdlId[0]) < 0 && obj->mtnId[1] != Hu3DMotionIDGet(obj->mdlId[0])) {
            Hu3DMotionShiftSet(obj->mdlId[0], obj->mtnId[1], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
            Hu3DMotionSpeedSet(obj->mdlId[0], 2.0f);
        }
        else if (Hu3DMotionShiftIDGet(obj->mdlId[0]) < 0 && obj->mtnId[1] == Hu3DMotionIDGet(obj->mdlId[0])) {
            if (MOT_ENDCHECK(obj->mdlId[0])) {
                Hu3DMotionShiftSet(obj->mdlId[0], obj->mtnId[0], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
                Hu3DMotionSpeedSet(obj->mdlId[0], 1.0f);
                obj->work[0] = 0;
            }
        }
    }
}

s32 lbl_1_data_374[DECA_MG_MAX] = {
    DATANUM(DATA_mgmdecathlon, 0x23),
    DATANUM(DATA_mgmdecathlon, 0x24),
    DATANUM(DATA_mgmdecathlon, 0x25),
    DATANUM(DATA_mgmdecathlon, 0x26),
    DATANUM(DATA_mgmdecathlon, 0x27),
    DATANUM(DATA_mgmdecathlon, 0x28),
    DATANUM(DATA_mgmdecathlon, 0x29),
    DATANUM(DATA_mgmdecathlon, 0x2A),
    DATANUM(DATA_mgmdecathlon, 0x2B),
    DATANUM(DATA_mgmdecathlon, 0x2C),
};

HuVecF lbl_1_data_39C = { -60.0f, -110.0f, 310.0f };

/* The sign with the event's picture; work[0]: 0 hidden, 1 rises, 2 up */
void fn_1_75C4(void)
{
    s32 i;
    DECA_SIGN *sign;

    lbl_1_bss_9C = omAddObjEx(lbl_1_bss_C0, 0x1400, 2, 1, OM_GRP_NONE, fn_1_7A94);
    lbl_1_bss_9C->stat |= OM_STAT_MODELPAUSE;
    lbl_1_bss_9C->work[0] = 0;
    lbl_1_bss_9C->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(DECA_SIGN), HU_MEMNUM_OVL);
    memset(lbl_1_bss_9C->data, 0, sizeof(DECA_SIGN));
    sign = lbl_1_bss_9C->data;
    sign->animId = HU3D_ANIMID_NONE;
    for (i = 0; i < DECA_MG_MAX; i++) {
        sign->anim[i] = HuSprAnimRead(HuDataSelHeapReadNum(lbl_1_data_374[i], HU_MEMNUM_OVL, HEAP_MODEL));
    }
    lbl_1_bss_9C->mdlId[0] = Hu3DModelCreateData(DATANUM(DATA_mgmdecathlon, 0x35));
    Hu3DModelCameraSet(lbl_1_bss_9C->mdlId[0], HU3D_CAM0);
    Hu3DModelLayerSet(lbl_1_bss_9C->mdlId[0], 1);
    Hu3DModelPosSetV(lbl_1_bss_9C->mdlId[0], &lbl_1_data_39C);
    lbl_1_bss_9C->mdlId[1] = Hu3DModelCreateData(DATANUM(DATA_mgmdecathlon, 0x03));
    Hu3DModelCameraSet(lbl_1_bss_9C->mdlId[1], HU3D_CAM0);
    Hu3DModelLayerSet(lbl_1_bss_9C->mdlId[1], 1);
    Hu3DModelHookSet(lbl_1_bss_9C->mdlId[0], "f-itemhook_L", lbl_1_bss_9C->mdlId[1]);
    lbl_1_bss_9C->mtnId[0] = Hu3DJointMotionData(lbl_1_bss_9C->mdlId[0], DATANUM(DATA_mgmdecathlon, 0x36));
    Hu3DMotionSet(lbl_1_bss_9C->mdlId[0], lbl_1_bss_9C->mtnId[0]);
    Hu3DModelAttrSet(lbl_1_bss_9C->mdlId[0], HU3D_MOTATTR_LOOP);
    Hu3DModelAttrSet(lbl_1_bss_9C->mdlId[0], DECA_MOTATTR_PAUSE_ALL);
    Hu3DModelAttrSet(lbl_1_bss_9C->mdlId[0], HU3D_ATTR_DISPOFF);
}

void fn_1_78DC(void)
{
    DECA_SIGN *sign;
    s16 i;

    if (MgModePlayNum < DECA_MG_MAX && lbl_1_bss_9C->work[0] == 0) {
        sign = lbl_1_bss_9C->data;
        if (sign->animId >= 0) {
            Hu3DAnimKill(sign->animId);
        }
        sign->animId = Hu3DAnimCreate(sign->anim[MgModePlayNum], lbl_1_bss_9C->mdlId[1], "symbol01");
        Hu3DModelPosSetV(lbl_1_bss_9C->mdlId[0], &lbl_1_data_39C);
        Hu3DModelAttrReset(lbl_1_bss_9C->mdlId[0], DECA_MOTATTR_PAUSE_ALL);
        Hu3DModelAttrReset(lbl_1_bss_9C->mdlId[0], HU3D_ATTR_DISPOFF);
        Hu3DMotionTimeSet(lbl_1_bss_9C->mdlId[0], 0.0f);
        lbl_1_bss_9C->work[0] = 1;
        HuAudFXPlay(1239);
        for (i = 0; i < 4; i++) {
            if (fn_1_9784(i) == 0) {
                omVibrate(i, 20, 4, 4);
            }
        }
    }
}

s16 fn_1_7A6C(void)
{
    if (lbl_1_bss_9C->work[0] == 2) {
        return TRUE;
    }
    return FALSE;
}

void fn_1_7A94(OMOBJ *obj)
{
    HuVecF pos;

    switch (obj->work[0]) {
        case 0:
            Hu3DModelAttrSet(obj->mdlId[0], HU3D_ATTR_DISPOFF);
            break;
        case 1:
            if (Hu3DMotionTimeGet(obj->mdlId[0]) < 15.0f) {
                Hu3DModelPosGet(obj->mdlId[0], &pos);
                pos.y += 100.0f / 15.0f;
                Hu3DModelPosSetV(obj->mdlId[0], &pos);
            }
            if (MOT_ENDCHECK(obj->mdlId[0])) {
                obj->work[0] = 2;
                Hu3DModelAttrSet(obj->mdlId[0], DECA_MOTATTR_PAUSE_ALL);
                HuAudFXPlay(1240);
            }
            break;
        case 2:
            Hu3DModelAttrReset(obj->mdlId[0], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrSet(obj->mdlId[0], DECA_MOTATTR_PAUSE_ALL);
            break;
    }
}

s32 lbl_1_data_3C0[8] = {
    DATANUM(DATA_mgmdecathlon, 0x37), DATANUM(DATA_mgmdecathlon, 0x3A), DATANUM(DATA_mgmdecathlon, 0x3D), DATANUM(DATA_mgmdecathlon, 0x40), DATANUM(DATA_mgmdecathlon, 0x4A), DATANUM(DATA_mgmdecathlon, 0x43), DATANUM(DATA_mgmdecathlon, 0x50), DATANUM(DATA_mgmdecathlon, 0x4D),
};
s32 lbl_1_data_3E0[16] = {
    DATANUM(DATA_mgmdecathlon, 0x38), DATANUM(DATA_mgmdecathlon, 0x39),
    DATANUM(DATA_mgmdecathlon, 0x3B), DATANUM(DATA_mgmdecathlon, 0x3C),
    DATANUM(DATA_mgmdecathlon, 0x3E), DATANUM(DATA_mgmdecathlon, 0x3F),
    DATANUM(DATA_mgmdecathlon, 0x41), DATANUM(DATA_mgmdecathlon, 0x42),
    DATANUM(DATA_mgmdecathlon, 0x4B), DATANUM(DATA_mgmdecathlon, 0x4C),
    DATANUM(DATA_mgmdecathlon, 0x44), DATANUM(DATA_mgmdecathlon, 0x45),
    DATANUM(DATA_mgmdecathlon, 0x51), DATANUM(DATA_mgmdecathlon, 0x52),
    DATANUM(DATA_mgmdecathlon, 0x4E), DATANUM(DATA_mgmdecathlon, 0x4F),
};
HuVecF lbl_1_data_420[8] = {
    { 500.0f, 0.0f, -600.0f },
    { -500.0f, 0.0f, -600.0f },
    { 600.0f, 0.0f, -600.0f },
    { -630.0f, 0.0f, -600.0f },
    { 550.0f, 0.0f, -900.0f },
    { -520.0f, 0.0f, -650.0f },
    { 500.0f, 300.0f, -600.0f },
    { -520.0f, 400.0f, -800.0f },
};

/* the spectators: one more model joins after each event.
   work: [0] applause (1 on, 2 stop), [1] the passer-by's state, [2] the sixth one walks off */
void fn_1_7BF8(void)
{
    HuVecF pos;
    OMOBJ *obj;
    s16 i;
    s16 j;

    lbl_1_bss_90 = obj = omAddObjEx(lbl_1_bss_C0, 0x10C0, 8, 16, OM_GRP_NONE, fn_1_8818);
    obj->stat |= OM_STAT_MODELPAUSE;
    obj->data = NULL;
    for (i = 0; i < 4; i++) {
        obj->work[i] = 0;
    }
    for (i = 0; i < 8; i++) {
        obj->mdlId[i] = Hu3DModelCreateData(lbl_1_data_3C0[i]);
        Hu3DModelCameraSet(obj->mdlId[i], HU3D_CAM0);
        Hu3DModelLayerSet(obj->mdlId[i], 1);
        Hu3DModelPosSetV(obj->mdlId[i], &lbl_1_data_420[i]);
        for (j = 0; j < 2; j++) {
            obj->mtnId[i * 2 + j] = Hu3DJointMotionData(obj->mdlId[i], lbl_1_data_3E0[j + i * 2]);
        }
        Hu3DMotionSet(obj->mdlId[i], obj->mtnId[i * 2]);
        Hu3DModelAttrSet(obj->mdlId[i], HU3D_MOTATTR_LOOP);
        Hu3DModelAttrSet(obj->mdlId[i], HU3D_ATTR_DISPOFF);
    }
    lbl_1_bss_98 = Hu3DModelCreateData(DATANUM(DATA_mgmdecathlon, 0x47));
    Hu3DModelCameraSet(lbl_1_bss_98, HU3D_CAM0);
    Hu3DModelLayerSet(lbl_1_bss_98, 1);
    lbl_1_bss_96 = Hu3DJointMotionData(lbl_1_bss_98, DATANUM(DATA_mgmdecathlon, 0x49));
    Hu3DMotionSet(lbl_1_bss_98, lbl_1_bss_96);
    Hu3DModelAttrSet(lbl_1_bss_98, HU3D_MOTATTR_LOOP);
    Hu3DModelAttrSet(lbl_1_bss_98, HU3D_ATTR_DISPOFF);
    Hu3DModelScaleSet(obj->mdlId[4], 1.2f, 1.2f, 1.2f);
    Hu3DModelScaleSet(lbl_1_bss_98, 1.2f, 1.2f, 1.2f);
    lbl_1_bss_94 = Hu3DJointMotionData(obj->mdlId[5], DATANUM(DATA_mgmdecathlon, 0x46));
    switch (MgModePlayNum) {
        case 0:
            Hu3DModelAttrReset(obj->mdlId[0], HU3D_ATTR_DISPOFF);
            Hu3DModelPosSetV(obj->mdlId[0], &lbl_1_data_420[1]);
            break;
        case 1:
            Hu3DModelAttrReset(obj->mdlId[0], HU3D_ATTR_DISPOFF);
            Hu3DModelPosSetV(obj->mdlId[0], &lbl_1_data_420[1]);
            Hu3DModelAttrReset(obj->mdlId[1], HU3D_ATTR_DISPOFF);
            Hu3DModelPosSetV(obj->mdlId[1], &lbl_1_data_420[0]);
            break;
        case 2:
            Hu3DModelAttrReset(obj->mdlId[0], HU3D_ATTR_DISPOFF);
            Hu3DModelPosSetV(obj->mdlId[0], &lbl_1_data_420[1]);
            Hu3DModelAttrReset(obj->mdlId[1], HU3D_ATTR_DISPOFF);
            Hu3DModelPosSetV(obj->mdlId[1], &lbl_1_data_420[0]);
            Hu3DModelAttrReset(obj->mdlId[7], HU3D_ATTR_DISPOFF);
            Hu3DModelPosSetV(obj->mdlId[7], &lbl_1_data_420[6]);
            break;
        case 3:
            Hu3DModelAttrReset(obj->mdlId[0], HU3D_ATTR_DISPOFF);
            Hu3DModelPosSetV(obj->mdlId[0], &lbl_1_data_420[1]);
            Hu3DModelAttrReset(obj->mdlId[1], HU3D_ATTR_DISPOFF);
            Hu3DModelPosSetV(obj->mdlId[1], &lbl_1_data_420[0]);
            Hu3DModelAttrReset(obj->mdlId[7], HU3D_ATTR_DISPOFF);
            Hu3DModelPosSetV(obj->mdlId[7], &lbl_1_data_420[6]);
            Hu3DModelAttrReset(obj->mdlId[6], HU3D_ATTR_DISPOFF);
            Hu3DModelPosSetV(obj->mdlId[6], &lbl_1_data_420[7]);
            break;
        case 4:
            Hu3DModelAttrReset(obj->mdlId[0], HU3D_ATTR_DISPOFF);
            Hu3DModelPosSetV(obj->mdlId[0], &lbl_1_data_420[1]);
            Hu3DModelAttrReset(obj->mdlId[1], HU3D_ATTR_DISPOFF);
            Hu3DModelPosSetV(obj->mdlId[1], &lbl_1_data_420[0]);
            Hu3DModelAttrReset(obj->mdlId[7], HU3D_ATTR_DISPOFF);
            Hu3DModelPosSetV(obj->mdlId[7], &lbl_1_data_420[6]);
            Hu3DModelAttrReset(obj->mdlId[6], HU3D_ATTR_DISPOFF);
            Hu3DModelPosSetV(obj->mdlId[6], &lbl_1_data_420[7]);
            Hu3DModelAttrReset(obj->mdlId[5], HU3D_ATTR_DISPOFF);
            Hu3DModelPosSetV(obj->mdlId[5], &lbl_1_data_420[4]);
            break;
        case 5:
            Hu3DModelAttrReset(obj->mdlId[2], HU3D_ATTR_DISPOFF);
            Hu3DModelPosSetV(obj->mdlId[2], &lbl_1_data_420[1]);
            Hu3DModelAttrReset(obj->mdlId[1], HU3D_ATTR_DISPOFF);
            Hu3DModelPosSetV(obj->mdlId[1], &lbl_1_data_420[0]);
            Hu3DModelAttrReset(obj->mdlId[7], HU3D_ATTR_DISPOFF);
            Hu3DModelPosSetV(obj->mdlId[7], &lbl_1_data_420[6]);
            Hu3DModelAttrReset(obj->mdlId[6], HU3D_ATTR_DISPOFF);
            Hu3DModelPosSetV(obj->mdlId[6], &lbl_1_data_420[7]);
            Hu3DModelAttrReset(obj->mdlId[5], HU3D_ATTR_DISPOFF);
            Hu3DModelPosSetV(obj->mdlId[5], &lbl_1_data_420[4]);
            break;
        case 6:
            Hu3DModelAttrReset(obj->mdlId[2], HU3D_ATTR_DISPOFF);
            Hu3DModelPosSetV(obj->mdlId[2], &lbl_1_data_420[1]);
            Hu3DModelAttrReset(obj->mdlId[3], HU3D_ATTR_DISPOFF);
            Hu3DModelPosSetV(obj->mdlId[3], &lbl_1_data_420[0]);
            Hu3DModelAttrReset(obj->mdlId[7], HU3D_ATTR_DISPOFF);
            Hu3DModelPosSetV(obj->mdlId[7], &lbl_1_data_420[6]);
            Hu3DModelAttrReset(obj->mdlId[6], HU3D_ATTR_DISPOFF);
            Hu3DModelPosSetV(obj->mdlId[6], &lbl_1_data_420[7]);
            Hu3DModelAttrReset(obj->mdlId[5], HU3D_ATTR_DISPOFF);
            Hu3DModelPosSetV(obj->mdlId[5], &lbl_1_data_420[4]);
            break;
        case 7:
            obj->work[1] = 1;
            Hu3DModelAttrReset(obj->mdlId[2], HU3D_ATTR_DISPOFF);
            Hu3DModelPosSetV(obj->mdlId[2], &lbl_1_data_420[1]);
            Hu3DModelAttrReset(obj->mdlId[3], HU3D_ATTR_DISPOFF);
            Hu3DModelPosSetV(obj->mdlId[3], &lbl_1_data_420[0]);
            Hu3DModelAttrReset(obj->mdlId[7], HU3D_ATTR_DISPOFF);
            Hu3DModelPosSetV(obj->mdlId[7], &lbl_1_data_420[6]);
            Hu3DModelAttrReset(obj->mdlId[6], HU3D_ATTR_DISPOFF);
            Hu3DModelPosSetV(obj->mdlId[6], &lbl_1_data_420[7]);
            Hu3DModelAttrReset(obj->mdlId[5], HU3D_ATTR_DISPOFF);
            Hu3DModelPosSetV(obj->mdlId[5], &lbl_1_data_420[4]);
            break;
        case 8:
            Hu3DModelAttrReset(obj->mdlId[2], HU3D_ATTR_DISPOFF);
            Hu3DModelPosSetV(obj->mdlId[2], &lbl_1_data_420[1]);
            Hu3DModelAttrReset(obj->mdlId[3], HU3D_ATTR_DISPOFF);
            Hu3DModelPosSetV(obj->mdlId[3], &lbl_1_data_420[0]);
            Hu3DModelAttrReset(obj->mdlId[7], HU3D_ATTR_DISPOFF);
            Hu3DModelPosSetV(obj->mdlId[7], &lbl_1_data_420[6]);
            Hu3DModelAttrReset(obj->mdlId[6], HU3D_ATTR_DISPOFF);
            Hu3DModelPosSetV(obj->mdlId[6], &lbl_1_data_420[7]);
            Hu3DModelAttrReset(obj->mdlId[5], HU3D_ATTR_DISPOFF);
            Hu3DModelPosSetV(obj->mdlId[5], &lbl_1_data_420[4]);
            Hu3DModelAttrReset(obj->mdlId[4], HU3D_ATTR_DISPOFF);
            pos = lbl_1_data_420[5];
            pos.y += 100.0f;
            Hu3DModelPosSetV(obj->mdlId[4], &pos);
            break;
        case 9:
        default:
            Hu3DModelAttrReset(obj->mdlId[2], HU3D_ATTR_DISPOFF);
            Hu3DModelPosSetV(obj->mdlId[2], &lbl_1_data_420[1]);
            Hu3DModelAttrReset(obj->mdlId[3], HU3D_ATTR_DISPOFF);
            Hu3DModelPosSetV(obj->mdlId[3], &lbl_1_data_420[0]);
            Hu3DModelAttrReset(obj->mdlId[7], HU3D_ATTR_DISPOFF);
            Hu3DModelPosSetV(obj->mdlId[7], &lbl_1_data_420[6]);
            Hu3DModelAttrReset(obj->mdlId[6], HU3D_ATTR_DISPOFF);
            Hu3DModelPosSetV(obj->mdlId[6], &lbl_1_data_420[7]);
            Hu3DModelAttrReset(obj->mdlId[5], HU3D_ATTR_DISPOFF);
            Hu3DModelPosSetV(obj->mdlId[5], &lbl_1_data_420[4]);
            Hu3DModelAttrReset(obj->mdlId[4], HU3D_ATTR_DISPOFF);
            pos = lbl_1_data_420[5];
            pos.y += 100.0f;
            Hu3DModelPosSetV(obj->mdlId[4], &pos);
            Hu3DModelAttrReset(obj->mdlId[0], HU3D_ATTR_DISPOFF);
            Hu3DModelPosSetV(obj->mdlId[0], &lbl_1_data_420[2]);
            Hu3DModelAttrReset(obj->mdlId[1], HU3D_ATTR_DISPOFF);
            Hu3DModelPosSetV(obj->mdlId[1], &lbl_1_data_420[3]);
            break;
    }
    fn_1_8708();
}

void fn_1_8708(void)
{
    if (!(Hu3DModelAttrGet(lbl_1_bss_90->mdlId[6]) & HU3D_ATTR_DISPOFF) && lbl_1_data_C90 < 0) {
        lbl_1_data_C90 = HuAudFXPlayVolPan(963, 100, 32);
    }
}

void fn_1_8778(u16 dispF)
{
    if (lbl_1_bss_90->work[0] == 0 && dispF) {
        lbl_1_bss_90->work[0] = 1;
    }
    if (lbl_1_bss_90->work[0] != 0 && !dispF) {
        lbl_1_bss_90->work[0] = 2;
    }
}

void fn_1_87EC(void)
{
    if (MgModePlayNum == 7) {
        lbl_1_bss_90->work[2] = 1;
    }
}

void fn_1_8818(OMOBJ *obj)
{
    HuVecF center;
    HuVecF pos;
    HuVecF front;
    s16 i;
    s16 waitF;
    float angle;

    fn_1_9E50(&center);
    front.x = front.y = 0.0f;
    front.z = 1.0f;
    for (i = 0; i < 8; i++) {
        if (i == 5 && obj->work[2] != 0) {
            continue;
        }
        Hu3DModelPosGet(obj->mdlId[i], &pos);
        VECSubtract(&center, &pos, &pos);
        pos.y = 0.0f;
        if (!fn_1_FB2C(&pos, &pos)) {
            pos.x = pos.y = 0.0f;
            pos.z = 1.0f;
        }
        angle = fn_1_FD44(front, pos);
        if (pos.x >= 0.0f) {
            pos.x = pos.z = 0.0f;
            pos.y = 0.6f * angle;
        } else {
            pos.x = pos.z = 0.0f;
            pos.y = -0.6f * angle;
        }
        Hu3DModelRotSetV(obj->mdlId[i], &pos);
    }
    if (obj->work[0] == 1) {
        for (i = 0; i < 8; i++) {
            if (i == 5 && obj->work[2] != 0) {
                continue;
            }
            if (Hu3DMotionShiftIDGet(obj->mdlId[i]) < 0 && obj->mtnId[i * 2 + 1] != Hu3DMotionIDGet(obj->mdlId[i])) {
                Hu3DMotionShiftSet(obj->mdlId[i], obj->mtnId[i * 2 + 1], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
                if (!(Hu3DModelAttrGet(obj->mdlId[i]) & HU3D_ATTR_DISPOFF)) {
                    if (i == 0) {
                        HuAudFXPlayPan(981, 32);
                    }
                    if (i == 1) {
                        HuAudFXPlayPan(960, 96);
                    }
                    if (i == 2) {
                        HuAudFXPlayPan(929, 32);
                    }
                    if (i == 3) {
                        HuAudFXPlayPan(986, 96);
                    }
                    if (i == 4) {
                        HuAudFXPlayPan(956, 32);
                    }
                    if (i == 7) {
                        HuAudFXPlayPan(965, 96);
                    }
                }
            }
        }
        if (MgModePlayNum > 9) {
            if (lbl_1_data_C8C < 0) {
            }
        }
    } else if (obj->work[0] != 0) {
        for (i = 0, waitF = FALSE; i < 8; i++) {
            if (i == 5 && obj->work[2] != 0) {
                continue;
            }
            if (Hu3DMotionShiftIDGet(obj->mdlId[i]) < 0 && obj->mtnId[i * 2] != Hu3DMotionIDGet(obj->mdlId[i])) {
                Hu3DMotionShiftSet(obj->mdlId[i], obj->mtnId[i * 2], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
            }
            if (obj->mtnId[i * 2] != Hu3DMotionIDGet(obj->mdlId[i])) {
                waitF = TRUE;
            }
        }
        if (!waitF) {
            obj->work[0] = 0;
        }
        if (lbl_1_data_C8C >= 0) {
            HuAudFXStop(lbl_1_data_C8C);
        }
        lbl_1_data_C8C = -1;
    }
    if (obj->work[1] == 1) {
        Hu3DModelAttrReset(lbl_1_bss_98, HU3D_ATTR_DISPOFF);
        Hu3DModelRotSet(lbl_1_bss_98, 0.0f, 90.0f, 0.0f);
        Hu3DModelPosSet(lbl_1_bss_98, -700.0f, 0.0f, -350.0f);
        obj->work[1] = 2;
    } else if (obj->work[1] == 2) {
        Hu3DModelAttrReset(lbl_1_bss_98, HU3D_ATTR_DISPOFF);
        Hu3DModelRotSet(lbl_1_bss_98, 0.0f, 90.0f, 0.0f);
        Hu3DModelPosGet(lbl_1_bss_98, &pos);
        pos.x += 1.5f;
        if (pos.x > 700.0f) {
            obj->work[1] = 3;
        }
        Hu3DModelPosSetV(lbl_1_bss_98, &pos);
    } else if (obj->work[1] == 3) {
        Hu3DModelAttrReset(lbl_1_bss_98, HU3D_ATTR_DISPOFF);
        Hu3DModelRotSet(lbl_1_bss_98, 0.0f, 270.0f, 0.0f);
        Hu3DModelPosSet(lbl_1_bss_98, 700.0f, 0.0f, -350.0f);
        obj->work[1] = 4;
    } else if (obj->work[1] == 4) {
        Hu3DModelAttrReset(lbl_1_bss_98, HU3D_ATTR_DISPOFF);
        Hu3DModelRotSet(lbl_1_bss_98, 0.0f, 270.0f, 0.0f);
        Hu3DModelPosGet(lbl_1_bss_98, &pos);
        pos.x -= 1.5f;
        if (pos.x < -700.0f) {
            obj->work[1] = 1;
        }
        Hu3DModelPosSetV(lbl_1_bss_98, &pos);
    } else {
        Hu3DModelAttrSet(lbl_1_bss_98, HU3D_ATTR_DISPOFF);
        obj->work[1] = 0;
    }
    if (obj->work[2] == 1) {
        Hu3DMotionShiftSet(obj->mdlId[5], lbl_1_bss_94, 0.0f, 4.0f, HU3D_MOTATTR_LOOP);
        HuAudFXPlayPan(1001, 96);
        obj->work[2] = 2;
    } else if (obj->work[2] != 0) {
        Hu3DModelRotGet(obj->mdlId[5], &pos);
        pos.y -= 15.0f;
        if (pos.y <= -90.0f) {
            pos.y = -90.0f;
        }
        Hu3DModelRotSetV(obj->mdlId[5], &pos);
        if (pos.y <= -85.0f) {
            Hu3DModelPosGet(obj->mdlId[5], &pos);
            pos.x -= 6.0f;
            Hu3DModelPosSetV(obj->mdlId[5], &pos);
        }
    }
}
