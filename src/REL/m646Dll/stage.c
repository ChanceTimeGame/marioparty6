/* Retail keeps include/math.h out of this file (no sqrtf statics in its .rodata). */
#define _MATH_H
#include "REL/m646Dll/m646.h"

#define M_PI 3.141592653589793

double atan2(double y, double x);

/* Stage setup table (lbl_1_data_140, fn_1_4ED4). */
typedef struct M646StageData_s {
    s32 dataNum[2]; /* 0x00 */
    char objName[5][10]; /* 0x08 */
    s32 unk3C[5]; /* 0x3C */
} M646STAGEDATA; /* size 0x50 */


OMOBJ *lbl_1_bss_68;

M646STAGEDATA lbl_1_data_140 = {
    { DATANUM(DATA_m646, 0x03), DATANUM(DATA_m646, 0x05) },
    { "col", "post_R", "post_L", "post_R_C", "post_L_C" },
    { 12, 8, 8, 4, 4 },
};


void fn_1_4E28(OMOBJMAN *objman)
{
    OMOBJ *obj;
    M646FIELDWORK *work;

    obj = omAddObjEx(objman, 30, 6, 2, -1, fn_1_52B4);
    lbl_1_bss_68 = obj;
    obj->stat |= OM_STAT_MODELPAUSE;
    work = obj->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M646FIELDWORK), HU_MEMNUM_OVL);
    memset(work, 0, sizeof(M646FIELDWORK));
    fn_1_8158(objman);
}

void fn_1_4ED0(void) { }

void fn_1_4ED4(OMOBJ *obj)
{
    M646FIELDWORK *work = obj->data;
    HU3D_MODELID mdlId;
    HU3D_MOTIONID motId;

    mdlId = obj->mdlId[0] = Hu3DModelCreateData(DATANUM(DATA_m646, 0x06));
    Hu3DModelLayerSet(mdlId, 1);
    mdlId = obj->mdlId[5] = Hu3DModelCreateData(DATANUM(DATA_m646, 0x09));
    Hu3DModelLayerSet(mdlId, 6);
    mdlId = obj->mdlId[1] = Hu3DModelCreateData(DATANUM(DATA_m646, 0x08));
    Hu3DModelLayerSet(mdlId, 6);
    work->shadowPos.x = 0.0f;
    work->shadowPos.y = 10000.0f;
    work->shadowPos.z = 0.0f;
    work->shadowUp.x = 0.0f;
    work->shadowUp.y = 0.0f;
    work->shadowUp.z = 1.0f;
    work->shadowTarget.x = 0.0f;
    work->shadowTarget.y = -100.0f;
    work->shadowTarget.z = 0.0f;
    Hu3DShadowCreate(30.0f, 1.0f, 13000.0f);
    Hu3DShadowPosSet(&work->shadowPos, &work->shadowUp, &work->shadowTarget);
    Hu3DShadowColSet(50, 50, 50);
    Hu3DShadowSizeSet(192);
    Hu3DShadowTPLvlSet(0.7f);
    Hu3DShadowColSet(50, 50, 50);
    Hu3DShadowSizeSet(240);
    Hu3DModelShadowMapSet(mdlId);
    mdlId = obj->mdlId[2] = Hu3DModelCreateData(DATANUM(DATA_m646, 0x02));
    motId = obj->mtnId[0] = Hu3DJointMotion(mdlId, HuDataSelHeapReadNum(lbl_1_data_140.dataNum[0], HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DMotionSet(mdlId, motId);
    Hu3DMotionSpeedSet(mdlId, 0.0f);
    Hu3DModelLayerSet(mdlId, 1);
    mdlId = obj->mdlId[3] = Hu3DModelCreateData(DATANUM(DATA_m646, 0x04));
    motId = obj->mtnId[1] = Hu3DJointMotion(mdlId, HuDataSelHeapReadNum(lbl_1_data_140.dataNum[1], HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DMotionSet(mdlId, motId);
    Hu3DMotionSpeedSet(mdlId, 0.0f);
    Hu3DModelLayerSet(mdlId, 1);
    Hu3DZClearLayerSet(1);
    Hu3DBGColorSet(178, 178, 178);
}

void fn_1_51D0(void)
{
    HU3D_MODELID mdlId = lbl_1_bss_68->mdlId[2];

    Hu3DMotionSpeedSet(mdlId, 1.0f);
}

void fn_1_521C(void)
{
    HU3D_MODELID mdlId = lbl_1_bss_68->mdlId[3];

    Hu3DMotionSpeedSet(mdlId, 1.0f);
}

void fn_1_5268(void)
{
    HU3D_MODELID mdlId = lbl_1_bss_68->mdlId[3];

    Hu3DMotionSpeedSet(mdlId, 0.0f);
}

void fn_1_52B4(OMOBJ *obj)
{
    fn_1_4ED4(obj);
    obj->objFunc = fn_1_52F0;
}

void fn_1_52F0(OMOBJ *obj)
{
    M646FIELDWORK *work = obj->data;
    HU3D_MODELID mdlId;

    switch (work->mode) {
        case 0:
            fn_1_51D0();
            work->mode++;
            break;
        case 1:
            mdlId = obj->mdlId[2];
            if (Hu3DMotionTimeGet(mdlId) == 30.0f) {
                fn_1_B4BC(0x7C7);
            }
            if (Hu3DMotionEndCheck(mdlId)) {
                work->mode++;
            }
            break;
        case 2:
            if (MgSeqModeGet() == 3) {
                fn_1_8980();
                fn_1_521C();
                work->mode++;
            }
            break;
        case 3:
            if (MgSeqModeGet() == 6) {
                fn_1_B4BC(0x7C6);
                work->mode++;
            }
            break;
    }
}
