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
