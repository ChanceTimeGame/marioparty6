#include "REL/m657Dll/m657.h"

typedef struct M657Name_s {
    s16 no;
    char name[8];
} M657NAME;

/* unreferenced: hook names, then one more zero halfword (0x3E bytes of .data) */
struct {
    M657NAME names[6];
    s16 end;
} lbl_1_data_80 = { { { 0, "" }, { 0, "col" }, { 0, "post_R" }, { 0, "post_L" }, { 0, "post_R_C" }, { 0, "post_L_C" } }, 0 };
OMOBJ *lbl_1_bss_28;

void fn_1_15C0(OMOBJMAN *objman)
{
    OMOBJ *obj;
    M657STAGEWORK *work;

    obj = omAddObjEx(objman, 30, 6, 3, -1, fn_1_1B84);
    lbl_1_bss_28 = obj;
    obj->stat |= 0x100;
    work = obj->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M657STAGEWORK), HU_MEMNUM_OVL);
    memset(work, 0, sizeof(M657STAGEWORK));
}

void fn_1_1658(void) { }

void fn_1_165C(OMOBJ *obj)
{
    M657STAGEWORK *work = obj->data;
    HU3D_MODELID modelId = 0;
    s16 unused = 0;

    modelId = obj->mdlId[0] = Hu3DModelCreateData(DATANUM(DATA_m657, 0x06));
    Hu3DModelLayerSet(modelId, 1);
    Hu3DModelPosSet(modelId, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(modelId, 3);
    Hu3DZClearLayerSet(1);
    Hu3DBGColorSet(0, 0, 50);
}

void fn_1_1720(void)
{
    OMOBJ *obj = lbl_1_bss_28;
    M657STAGEWORK *data = obj->data;
    M657STAGEWORK *work = data;
    HU3D_MODELID modelId;
    HU3D_MOTIONID motId;

    work->pos.x = 0.0f;
    work->pos.y = 2573.0f;
    work->pos.z = 0.0f;
    work->unkC = 0;
    modelId = obj->mdlId[1] = Hu3DModelCreateData(DATANUM(DATA_m657, 0x00));
    Hu3DModelPosSet(modelId, work->pos.x, work->pos.y, work->pos.z);
    Hu3DModelLayerSet(modelId, 1);
    Hu3DModelCameraSet(modelId, 3);
    modelId = obj->mdlId[2] = Hu3DModelCreateData(DATANUM(DATA_m657, 0x02));
    motId = obj->mtnId[0] = Hu3DJointMotionData(modelId, DATANUM(DATA_m657, 0x03));
    Hu3DMotionSet(modelId, motId);
    Hu3DMotionSpeedSet(modelId, 0.0f);
    Hu3DModelLayerSet(modelId, 1);
    Hu3DModelCameraSet(modelId, 3);
    Hu3DModelHookSet(obj->mdlId[1], "spaceship00-door_target", modelId);
}

void fn_1_1884(OMOBJ *obj)
{
    HU3D_MODELID modelId = 0;
    HU3D_MOTIONID motId = 0;

    modelId = obj->mdlId[4] = Hu3DModelCreateData(DATANUM(DATA_m657, 0x07));
    motId = obj->mtnId[1] = Hu3DJointMotionData(modelId, DATANUM(DATA_m657, 0x08));
    Hu3DMotionSet(modelId, motId);
    Hu3DMotionSpeedSet(modelId, 1.0f);
    Hu3DModelAttrSet(modelId, HU3D_MOTATTR_LOOP);
    Hu3DModelPosSet(modelId, 0.0f, 500.0f, 0.0f);
    Hu3DModelScaleSet(modelId, 1.0f, 1.0f, 1.0f);
    Hu3DModelLayerSet(modelId, 1);
    Hu3DModelCameraSet(modelId, 3);
}

void fn_1_19B4(OMOBJ *obj)
{
    HU3D_MODELID modelId = 0;
    HU3D_MOTIONID motId = 0;

    modelId = obj->mdlId[5] = Hu3DModelCreateData(DATANUM(DATA_m657, 0x14));
    motId = obj->mtnId[2] = Hu3DJointMotionData(modelId, DATANUM(DATA_m657, 0x15));
    Hu3DMotionSet(modelId, motId);
    Hu3DMotionSpeedSet(modelId, 1.0f);
    Hu3DModelPosSet(modelId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(modelId, 0.0f, 0.0f, 0.0f);
    Hu3DModelLayerSet(modelId, 1);
    Hu3DModelCameraSet(modelId, 3);
}

void fn_1_1AD4(void)
{
    HU3D_MODELID modelId = lbl_1_bss_28->mdlId[2];
    Hu3DMotionSpeedSet(modelId, 1.0f);
}

s32 fn_1_1B20(void)
{
    OMOBJ *obj = lbl_1_bss_28;
    M657STAGEWORK *work = obj->data;
    HU3D_MODELID modelId = obj->mdlId[2];

    if (Hu3DMotionEndCheck(modelId)) {
        return TRUE;
    } else {
        return FALSE;
    }
}

void fn_1_1B84(OMOBJ *obj)
{
    fn_1_165C(obj);
    fn_1_1720();
    fn_1_1884(obj);
    fn_1_19B4(obj);
    obj->objFunc = fn_1_1F6C;
}

void fn_1_1F6C(OMOBJ *obj)
{
    M657STAGEWORK *work = obj->data;

    switch (work->state) {
        case 0:
            work->state++;
            break;
        case 1:
            work->state++;
            break;
        case 2:
            if (MgSeqModeGet() == 3) {
                work->state++;
                HuAudFXPlayPan(0x827, 0x30);
                HuAudFXPlayPan(0x828, 0x50);
            }
            break;
        case 3:
            break;
    }
}
