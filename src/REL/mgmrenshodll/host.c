/* The host who carries the item and talks */
#include "REL/mgmrenshodll/mgmrensho.h"
#include "game/data.h"
#include "game/memory.h"

#include "datadir_enum.h"

/* .bss comes out in reverse definition order; part 2's lbl_1_bss_11C and _118 follow */
s32 lbl_1_bss_138;
HuVecF lbl_1_bss_12C;
s16 lbl_1_bss_128;
OMOBJ *lbl_1_bss_124;

HuVecF lbl_1_data_298[5] = {
    { 0.0f, 100.0f, -150.0f },
    { 0.0f, 300.0f, -150.0f },
    { 250.0f, 100.0f, -150.0f },
    { -250.0f, 100.0f, -150.0f },
    { 450.0f, 300.0f, -1500.0f },
};

/* @@PART1@@ */
void fn_1_78FC(void)
{
    lbl_1_bss_124 = omAddObjEx(lbl_1_bss_158, 0x1200, 2, 3, -1, fn_1_7E84);
    lbl_1_bss_124->data = NULL;
    lbl_1_bss_124->work[0] = lbl_1_bss_124->work[1] = 0;
    lbl_1_bss_124->work[2] = 0;
    lbl_1_bss_124->work[3] = 1;
    lbl_1_bss_138 = 1;
    lbl_1_bss_128 = 0;
    omSetStatBit(lbl_1_bss_124, OM_STAT_MODELPAUSE);
    lbl_1_bss_124->mdlId[0] = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mgmrensho, 0x1A), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelCameraSet(lbl_1_bss_124->mdlId[0], HU3D_CAM0);
    Hu3DModelLayerSet(lbl_1_bss_124->mdlId[0], 3);
    Hu3DModelPosSetV(lbl_1_bss_124->mdlId[0], &lbl_1_data_298[lbl_1_bss_124->work[2]]);
    lbl_1_bss_12C = lbl_1_data_298[lbl_1_bss_124->work[2]];
    Hu3DModelAttrSet(lbl_1_bss_124->mdlId[0], HU3D_MOTATTR_LOOP);
    Hu3DModelScaleSet(lbl_1_bss_124->mdlId[0], 1.2f, 1.2f, 1.2f);
    Hu3DModelShadowSet(lbl_1_bss_124->mdlId[0]);
    Hu3DLLightCreate(lbl_1_bss_124->mdlId[0], 0.0f, 1500.0f, 1500.0f, 0.0f, -0.1f, -1.0f, 204, 204, 204);
    lbl_1_bss_124->mdlId[1] = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mgmrensho, 0x1E), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelHookSet(lbl_1_bss_124->mdlId[0], "f-itemhook_R", lbl_1_bss_124->mdlId[1]);
    lbl_1_bss_124->mtnId[0] = Hu3DJointMotion(lbl_1_bss_124->mdlId[0], HuDataSelHeapReadNum(DATANUM(DATA_mgmrensho, 0x1B), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DMotionSet(lbl_1_bss_124->mdlId[0], lbl_1_bss_124->mtnId[0]);
    lbl_1_bss_124->mtnId[1] = Hu3DJointMotion(lbl_1_bss_124->mdlId[0], HuDataSelHeapReadNum(DATANUM(DATA_mgmrensho, 0x1C), HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_124->mtnId[2] = Hu3DJointMotion(lbl_1_bss_124->mdlId[0], HuDataSelHeapReadNum(DATANUM(DATA_mgmrensho, 0x1D), HU_MEMNUM_OVL, HEAP_MODEL));
}
/* @@PART2@@ */
/* @@END@@ */
