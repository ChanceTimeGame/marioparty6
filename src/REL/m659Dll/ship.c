/* Retail keeps include/math.h out of this file (no sqrtf statics in its .rodata). */
#define _MATH_H
#include "REL/m659Dll/m659.h"

s32 lbl_1_bss_5C;
OMOBJ *lbl_1_bss_58;

void fn_1_4E68(OMOBJMAN *objman)
{
    OMOBJ *obj;
    M659_SHIPWORK *work;

    obj = omAddObjEx(objman, 30, 5, 3, -1, fn_1_530C);
    lbl_1_bss_58 = obj;
    obj->stat |= OM_STAT_MODELPAUSE;
    work = obj->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M659_SHIPWORK), HU_MEMNUM_OVL);
    memset(work, 0, sizeof(M659_SHIPWORK));
    work->scale = 0.6f;
    work->z = 7500.0f;
    work->zSpeed = work->z / 2040.0f;
    fn_1_329C(objman);
}

void fn_1_4F48(void)
{
}

void fn_1_4F4C(HuVecF *pos)
{
    M659_SHIPWORK *work = lbl_1_bss_58->data;
    pos->x = work->pos.x;
    pos->y = work->pos.y;
    pos->z = work->pos.z;
}

void fn_1_4F88(OMOBJ *obj)
{
    M659_SHIPWORK *work = obj->data;
    HU3D_MODELID mdlId = 0;
    HU3D_MOTIONID motId = 0;

    mdlId = obj->mdlId[0] = Hu3DModelCreateData(DATANUM(DATA_m659, 0x00));
    motId = obj->mtnId[0] = Hu3DJointMotionData(mdlId, DATANUM(DATA_m659, 0x01));
    Hu3DMotionSet(mdlId, motId);
    Hu3DMotionSpeedSet(mdlId, 1.0f);
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
    Hu3DModelLayerSet(mdlId, 3);
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 17000.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 5.0f);
    Hu3DModelScaleSet(mdlId, work->scale, work->scale, work->scale);
    Hu3DModelCameraSet(mdlId, 3);
    mdlId = obj->mdlId[1] = Hu3DModelCreateData(DATANUM(DATA_m659, 0x02));
    motId = obj->mtnId[1] = Hu3DJointMotionData(mdlId, DATANUM(DATA_m659, 0x03));
    Hu3DMotionSet(mdlId, motId);
    Hu3DMotionSpeedSet(mdlId, 1.0f);
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
    Hu3DModelLayerSet(mdlId, 5);
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 17000.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 5.0f);
    Hu3DModelScaleSet(mdlId, work->scale, work->scale, work->scale);
    Hu3DModelCameraSet(mdlId, 3);
    Hu3DZClearLayerSet(1);
    Hu3DBGColorSet(0, 0, 50);
}

void fn_1_51F0(OMOBJ *obj)
{
    M659_SHIPWORK *work = obj->data;
    HU3D_MODELID mdlId;
    HU3D_MOTIONID motId;

    mdlId = obj->mdlId[3] = Hu3DModelCreateData(DATANUM(DATA_m659, 0x04));
    motId = obj->mtnId[2] = Hu3DJointMotionData(mdlId, DATANUM(DATA_m659, 0x05));
    Hu3DMotionSet(mdlId, motId);
    Hu3DMotionSpeedSet(mdlId, 1.0f);
    Hu3DModelLayerSet(mdlId, 1);
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, work->z);
    Hu3DModelRotSet(mdlId, 0.0f, 180.0f, 0.0f);
    Hu3DModelCameraSet(mdlId, 3);
}

void fn_1_530C(OMOBJ *obj)
{
    fn_1_4F88(obj);
    fn_1_51F0(obj);
    obj->objFunc = fn_1_564C;
}

void fn_1_564C(OMOBJ *obj)
{
    M659_SHIPWORK *work = obj->data;
    float scale = work->scale;
    HU3D_MODELID mdlId;

    if (MgSeqModeGet() == 5 || MgSeqModeGet() == 3 || (MgSeqModeGet() == 6 && !fn_1_1840(0) && !fn_1_1840(1))) {
        mdlId = obj->mdlId[0];
        Hu3DModelScaleSet(mdlId, scale, scale, scale);
        mdlId = obj->mdlId[1];
        Hu3DModelScaleSet(mdlId, scale, scale, scale);
        work->scale += 0.0002f;
        if (work->scale > 1.0f) {
            work->scale = 1.0f;
        }
        mdlId = obj->mdlId[3];
        Hu3DModelPosSet(mdlId, 0.0f, 0.0f, work->z);
        work->z -= work->zSpeed;
        if (work->z < 0.0f) {
            work->z = 0.0f;
        }
    }
}

void fn_1_57BC(void)
{
    M659_SHIPWORK *work = lbl_1_bss_58->data;
    float scale = work->scale;
    HU3D_MODELID mdlId;

    mdlId = lbl_1_bss_58->mdlId[0];
    Hu3DModelScaleSet(mdlId, 1.0f, 1.0f, 1.0f);
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 12000.0f);
    mdlId = lbl_1_bss_58->mdlId[1];
    Hu3DModelScaleSet(mdlId, 1.0f, 1.0f, 1.0f);
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 12000.0f);
    mdlId = lbl_1_bss_58->mdlId[3];
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(mdlId, 0.7f, 0.7f, 1.0f);
}
