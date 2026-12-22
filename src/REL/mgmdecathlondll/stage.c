/* The stage, its fireworks and the players' spotlights */
/* frandmod is called unprototyped: game/frand.h stays out of this file */
#include "REL/mgmdecathlondll/mgmdecathlon.h"
#include "game/audio.h"
#include "game/data.h"
#include "game/memory.h"
#include "string.h"

#include "datadir_enum.h"

/* .bss comes out in reverse definition order */
OMOBJ *lbl_1_bss_8C;
OMOBJ *lbl_1_bss_88;
OMOBJ *lbl_1_bss_78[4];

s32 lbl_1_data_2B0[3] = {
    DATANUM(DATA_mgmdecathlon, 0x01),
    DATANUM(DATA_mgmdecathlon, 0x02),
    DATANUM(DATA_mgmdecathlon, 0x00),
};

HuVecF lbl_1_data_2BC[4] = {
    { -280.0f, -77.0f, 0.0f },
    { -120.0f, -77.0f, 0.0f },
    { 120.0f, -77.0f, 0.0f },
    { 280.0f, -77.0f, 0.0f },
};

void fn_1_5900(void)
{
    s32 i;

    lbl_1_bss_8C = omAddObjEx(lbl_1_bss_C0, 0x1000, 3, 0, OM_GRP_NONE, fn_1_5BCC);
    lbl_1_bss_8C->work[0] = lbl_1_bss_8C->work[1] = lbl_1_bss_8C->work[2] = lbl_1_bss_8C->work[3] = 0;
    lbl_1_bss_8C->stat |= OM_STAT_MODELPAUSE;
    for (i = 0; i < 3; i++) {
        lbl_1_bss_8C->mdlId[i] = Hu3DModelCreateData(lbl_1_data_2B0[i]);
        Hu3DModelCameraSet(lbl_1_bss_8C->mdlId[i], HU3D_CAM0);
        Hu3DModelLayerSet(lbl_1_bss_8C->mdlId[i], 1);
        Hu3DModelAttrSet(lbl_1_bss_8C->mdlId[i], HU3D_MOTATTR_LOOP);
    }
    Hu3DModelShadowMapSet(lbl_1_bss_8C->mdlId[1]);
    Hu3DMotionSpeedSet(lbl_1_bss_8C->mdlId[0], 0.5f);
    Hu3DModelAttrSet(lbl_1_bss_8C->mdlId[1], DECA_MOTATTR_PAUSE_ALL);
    Hu3DMotionTimeSet(lbl_1_bss_8C->mdlId[1], 0.0f);
    fn_1_5C50();
}

void fn_1_5AFC(void)
{
    if (lbl_1_bss_8C->work[0] == 0) {
        Hu3DModelAttrReset(lbl_1_bss_8C->mdlId[1], DECA_MOTATTR_PAUSE_ALL);
        Hu3DModelAttrSet(lbl_1_bss_8C->mdlId[1], HU3D_MOTATTR_LOOP);
        Hu3DMotionTimeSet(lbl_1_bss_8C->mdlId[1], 0.0f);
        Hu3DMotionShapeTimeSet(lbl_1_bss_8C->mdlId[1], 0.0f);
        lbl_1_bss_8C->work[0] = 1;
    }
}

void fn_1_5BCC(OMOBJ *obj)
{
    if (Hu3DMotionTimeGet(obj->mdlId[1]) >= Hu3DMotionMaxTimeGet(obj->mdlId[1])) {
        Hu3DModelAttrSet(obj->mdlId[1], DECA_MOTATTR_PAUSE_ALL);
        Hu3DMotionTimeSet(obj->mdlId[1], Hu3DMotionMaxTimeGet(obj->mdlId[1]));
    }
}

void fn_1_5C50(void)
{
    OMOBJ *obj;
    s16 i;

    lbl_1_bss_88 = obj = omAddObjEx(lbl_1_bss_C0, 0x1080, DECA_FIREWORK_MAX, 0, OM_GRP_NONE, fn_1_6224);
    obj->stat |= OM_STAT_MODELPAUSE;
    obj->work[0] = obj->work[1] = obj->work[2] = obj->work[3] = 0;
    obj->data = NULL;
    for (i = 0; i < DECA_FIREWORK_MAX; i++) {
        obj->mdlId[i] = Hu3DModelCreateData(DATANUM(DATA_mgmdecathlon, 0x04));
        Hu3DModelCameraSet(obj->mdlId[i], HU3D_CAM0);
        Hu3DModelLayerSet(obj->mdlId[i], 1);
        Hu3DModelScaleSet(obj->mdlId[i], 1.5f, 1.5f, 1.5f);
        Hu3DModelAttrSet(obj->mdlId[i], HU3D_MOTATTR_LOOP);
        Hu3DModelAttrSet(obj->mdlId[i], DECA_MOTATTR_PAUSE_ALL);
        Hu3DMotionTimeSet(obj->mdlId[i], 0.0f);
        Hu3DModelAttrSet(obj->mdlId[i], HU3D_ATTR_DISPOFF);
    }
}

/* Starts one firework per 1000 points of the best total */
void fn_1_5DF8(void)
{
    s16 i;
    DECA_FIREWORK *work;
    s16 max;
    s16 j;
    float temp;
    float posX[DECA_FIREWORK_MAX];

    max = 0;
    for (i = 0; i < 4; i++) {
        if (max < MgModeScore[i]) {
            max = MgModeScore[i];
        }
    }
    max = max / 1000 + 1;
    if (max > DECA_FIREWORK_MAX) {
        max = DECA_FIREWORK_MAX;
    }
    lbl_1_bss_88->work[0] = max;
    if (lbl_1_bss_88->data) {
        HuMemDirectFree(lbl_1_bss_88->data);
        lbl_1_bss_88->data = NULL;
    }
    lbl_1_bss_88->data = HuMemDirectMallocNum(HEAP_HEAP, DECA_FIREWORK_MAX * sizeof(DECA_FIREWORK), HU_MEMNUM_OVL);
    memset(lbl_1_bss_88->data, 0, DECA_FIREWORK_MAX * sizeof(DECA_FIREWORK));
    work = lbl_1_bss_88->data;
    for (i = 0; i < DECA_FIREWORK_MAX; i++) {
        posX[i] = i * 120 - 540;
    }
    for (i = 0; i < DECA_FIREWORK_MAX; i++) {
        for (j = 0; j < DECA_FIREWORK_MAX; j++) {
            if (frandmod(2)) {
                temp = posX[i];
                posX[i] = posX[j];
                posX[j] = temp;
            }
        }
    }
    for (i = 0; i < DECA_FIREWORK_MAX; i++) {
        work[i].pos.x = posX[i];
        work[i].pos.y = frandmod(12) * 10 + 800;
        work[i].pos.z = -900.0f;
        work[i].rot.x = 0.0f;
        work[i].rot.y = 10.0f * (1.0f + frandmod(36));
        work[i].rot.z = 0.0f;
        work[i].time = i * 60 + 60;
    }
}

/* TRUE once every firework is done */
s16 fn_1_6188(void)
{
    s16 i;
    DECA_FIREWORK *work = lbl_1_bss_88->data;
    s16 endF;

    if (!work) {
        return TRUE;
    }
    for (i = 0, endF = TRUE; i < DECA_FIREWORK_MAX; i++) {
        if (lbl_1_bss_88->work[0] > i && work[i].time >= -1) {
            endF = FALSE;
        }
    }
    return endF;
}

void fn_1_6224(OMOBJ *obj)
{
    s16 i;
    DECA_FIREWORK *work = obj->data;
    s16 j;

    if (!work) {
        return;
    }
    for (i = 0; i < DECA_FIREWORK_MAX; i++) {
        if (obj->work[0] > i && work[i].time >= -1) {
            work[i].time--;
            if (work[i].time < -1) {
                work[i].time = -1;
            }
            if (work[i].time == 0) {
                Hu3DModelPosSetV(obj->mdlId[i], &work[i].pos);
                Hu3DModelRotSetV(obj->mdlId[i], &work[i].rot);
                Hu3DModelAttrReset(obj->mdlId[i], DECA_MOTATTR_PAUSE_ALL);
                Hu3DModelAttrSet(obj->mdlId[i], HU3D_MOTATTR_LOOP | HU3D_MOTATTR_SHAPE_LOOP);
                Hu3DMotionTimeSet(obj->mdlId[i], 0.0f);
                Hu3DMotionShapeTimeSet(obj->mdlId[i], 0.0f);
                Hu3DModelAttrReset(obj->mdlId[i], HU3D_ATTR_DISPOFF);
                if (obj->work[0] - 1 == i) {
                    Hu3DModelScaleSet(obj->mdlId[i], 2.5f, 2.5f, 2.5f);
                    HuAudFXPlay(1247);
                    for (j = 0; j < 4; j++) {
                        if (fn_1_9784(j) == 0) {
                            omVibrate(j, 20, 20, 0);
                        }
                    }
                }
                else {
                    HuAudFXPlay(1246);
                    for (j = 0; j < 4; j++) {
                        if (fn_1_9784(j) == 0) {
                            omVibrate(j, 20, 4, 4);
                        }
                    }
                }
            }
            if (1.0f + Hu3DMotionTimeGet(obj->mdlId[i]) >= Hu3DMotionMaxTimeGet(obj->mdlId[i])) {
                Hu3DModelAttrSet(obj->mdlId[i], HU3D_ATTR_DISPOFF);
                Hu3DModelAttrSet(obj->mdlId[i], DECA_MOTATTR_PAUSE_ALL);
                Hu3DMotionTimeSet(obj->mdlId[i], 0.0f);
                Hu3DMotionShapeTimeSet(obj->mdlId[i], 0.0f);
                work[i].time = -1000;
            }
        }
    }
}

#define SPOT_OBJ_SET(name) \
    objP = Hu3DModelObjPtrGet(obj->mdlId[0], name); \
    objP->flags |= HSF_MATERIAL_DISPOFF; \
    constData = objP->constData; \
    if (constData) { \
        constData->attr |= HU3D_CONST_DISPOFF; \
    }

/* A player's spotlight */
void fn_1_65A0(s16 playerNo)
{
    OMOBJ *obj;
    HSF_OBJECT *objP;
    HSF_CONSTDATA *constData;
    s16 no = playerNo;

    lbl_1_bss_78[no] = obj = omAddObjEx(lbl_1_bss_C0, 0x1080, 1, 0, OM_GRP_NONE, fn_1_68C0);
    obj->stat |= OM_STAT_MODELPAUSE;
    obj->work[0] = obj->work[1] = obj->work[2] = obj->work[3] = 0;
    obj->data = NULL;
    obj->mdlId[0] = Hu3DModelCreateData(DATANUM(DATA_mgmdecathlon, 0x53));
    Hu3DModelCameraSet(obj->mdlId[0], HU3D_CAM0);
    Hu3DModelLayerSet(obj->mdlId[0], 1);
    Hu3DModelPosSetV(obj->mdlId[0], &lbl_1_data_2BC[no]);
    Hu3DModelScaleSet(obj->mdlId[0], 0.6f, 0.9f, 0.6f);
    Hu3DModelRotSet(obj->mdlId[0], 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrSet(obj->mdlId[0], HU3D_MOTATTR_LOOP);
    Hu3DMotionTimeSet(obj->mdlId[0], 0.0f);
    Hu3DMotionSpeedSet(obj->mdlId[0], 2.5f);
    SPOT_OBJ_SET("obiTEST-paperAKA");
    SPOT_OBJ_SET("obiTEST-spot_root");
    SPOT_OBJ_SET("obiTEST-spothokori");
    SPOT_OBJ_SET("obiTEST-spot");
    SPOT_OBJ_SET("obiTEST-spot_efA");
    SPOT_OBJ_SET("obiTEST-spot_efB");
}

void fn_1_68C0(OMOBJ *obj)
{
    if (Hu3DData[obj->mdlId[0]].motWork.speed + Hu3DMotionTimeGet(obj->mdlId[0]) >= Hu3DMotionMaxTimeGet(obj->mdlId[0])) {
        Hu3DModelAttrSet(obj->mdlId[0], DECA_MOTATTR_PAUSE_ALL);
        obj->work[0] = 100;
    }
}
