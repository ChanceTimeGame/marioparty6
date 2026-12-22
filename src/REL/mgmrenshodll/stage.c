/* The endless tower of stages: the models around the current win count, their motions, the fog */
#include "REL/mgmrenshodll/mgmrensho.h"
#include "game/audio.h"
#include "game/data.h"
#include "game/memory.h"

#include "datadir_enum.h"

#define STAGE_ATTR_PAUSE (HU3D_MOTATTR_PAUSE | HU3D_MOTATTR_SHIFT_PAUSE | HU3D_MOTATTR_SHAPE_PAUSE | HU3D_MOTATTR_OVL_PAUSE)

#define MOT_TIMENEXT(modelId) (Hu3DData[modelId].motWork.speed + Hu3DMotionTimeGet(modelId))
#define MOT_ENDCHECK(modelId) (MOT_TIMENEXT(modelId) >= Hu3DMotionMaxTimeGet(modelId))

/* .bss comes out in reverse definition order */
RENSHO_FOG lbl_1_bss_104;
float lbl_1_bss_100;
OMOBJ *lbl_1_bss_FC;
s16 lbl_1_bss_CE[RENSHO_STAGE_MODEL_MAX]; /* a model's motion: 0 waits, 1 runs, 2 done */
s16 lbl_1_bss_CC;
s16 lbl_1_bss_CA;
s16 lbl_1_bss_C8;

s32 lbl_1_data_1C8[RENSHO_STAGE_MODEL_MAX] = {
    DATANUM(DATA_mgmrensho, 0x00),
    DATANUM(DATA_mgmrensho, 0x01),
    DATANUM(DATA_mgmrensho, 0x02),
    DATANUM(DATA_mgmrensho, 0x03),
    DATANUM(DATA_mgmrensho, 0x04),
    DATANUM(DATA_mgmrensho, 0x05),
    DATANUM(DATA_mgmrensho, 0x06),
    DATANUM(DATA_mgmrensho, 0x06),
    DATANUM(DATA_mgmrensho, 0x07),
    DATANUM(DATA_mgmrensho, 0x08),
    DATANUM(DATA_mgmrensho, 0x09),
    DATANUM(DATA_mgmrensho, 0x0A),
    DATANUM(DATA_mgmrensho, 0x0B),
    DATANUM(DATA_mgmrensho, 0x0C),
    DATANUM(DATA_mgmrensho, 0x0D),
    DATANUM(DATA_mgmrensho, 0x0E),
    DATANUM(DATA_mgmrensho, 0x0F),
    DATANUM(DATA_mgmrensho, 0x10),
    DATANUM(DATA_mgmrensho, 0x11),
    DATANUM(DATA_mgmrensho, 0x12),
    DATANUM(DATA_mgmrensho, 0x13),
    DATANUM(DATA_mgmrensho, 0x14),
    DATANUM(DATA_mgmrensho, 0x15),
};

void fn_1_2C88(s16 no, float posZ, BOOL shadowF)
{
    lbl_1_bss_FC->mdlId[no] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_1C8[no], HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelCameraSet(lbl_1_bss_FC->mdlId[no], HU3D_CAM0);
    Hu3DModelLayerSet(lbl_1_bss_FC->mdlId[no], 2);
    Hu3DModelPosSet(lbl_1_bss_FC->mdlId[no], 0.0f, 0.0f, posZ);
    Hu3DModelAttrSet(lbl_1_bss_FC->mdlId[no], HU3D_MOTATTR_LOOP | HU3D_MOTATTR_SHAPE_LOOP);
    if (shadowF) {
        if (no == 3) {
            Hu3DModelShadowMapObjSet(lbl_1_bss_FC->mdlId[no], "f-inst16");
            Hu3DModelShadowMapObjSet(lbl_1_bss_FC->mdlId[no], "f-grid352");
            Hu3DModelShadowMapObjSet(lbl_1_bss_FC->mdlId[no], "f-grid354");
            Hu3DModelShadowMapObjSet(lbl_1_bss_FC->mdlId[no], "f-grid355");
            Hu3DModelShadowMapObjSet(lbl_1_bss_FC->mdlId[no], "f-grid356");
            Hu3DModelShadowMapObjSet(lbl_1_bss_FC->mdlId[no], "f-grid357");
            Hu3DModelShadowMapObjSet(lbl_1_bss_FC->mdlId[no], "f-grid358");
            Hu3DModelShadowMapObjSet(lbl_1_bss_FC->mdlId[no], "f-grid359");
            Hu3DModelShadowMapObjSet(lbl_1_bss_FC->mdlId[no], "f-grid360");
            Hu3DModelShadowMapObjSet(lbl_1_bss_FC->mdlId[no], "f-grid361");
            Hu3DModelShadowMapObjSet(lbl_1_bss_FC->mdlId[no], "f-grid369");
        }
        else {
            Hu3DModelShadowMapSet(lbl_1_bss_FC->mdlId[no]);
        }
    }
}

void fn_1_2F9C(void)
{
    OMOBJ *obj;
    int i;

    lbl_1_bss_104.onF = FALSE;
    lbl_1_bss_100 = 0.0f;
    for (i = 0; i < RENSHO_STAGE_MODEL_MAX; i++) {
        lbl_1_bss_CE[i] = 0;
    }
    obj = lbl_1_bss_FC = omAddObjEx(lbl_1_bss_158, 0x1000, RENSHO_STAGE_MODEL_MAX, 0, -1, fn_1_4F1C);
    obj->work[0] = obj->work[1] = obj->work[2] = obj->work[3] = 0;
    omSetStatBit(obj, OM_STAT_MODELPAUSE);
    for (i = 0; i < RENSHO_STAGE_MODEL_MAX; i++) {
        obj->mdlId[i] = HU3D_MODELID_NONE;
    }
    if (MgModePlayNum == 0) {
        fn_1_2C88(0, 0.0f, FALSE);
        fn_1_2C88(1, 0.0f, TRUE);
        lbl_1_bss_104.onF = TRUE;
        lbl_1_bss_104.start = 3000.0f;
        lbl_1_bss_104.end = 15000.0f;
        lbl_1_bss_104.r = lbl_1_bss_104.g = lbl_1_bss_104.b = 0;
    }
    else if (MgModePlayNum <= 10) {
        fn_1_2C88(1, 0.0f, TRUE);
        if (MgModePlayNum > 6) {
            fn_1_2C88(2, -30000.0f, TRUE);
        }
        lbl_1_bss_104.onF = TRUE;
        lbl_1_bss_104.start = 3000.0f;
        lbl_1_bss_104.end = 15000.0f;
        lbl_1_bss_104.r = lbl_1_bss_104.g = lbl_1_bss_104.b = 0;
    }
    else if (MgModePlayNum <= 20) {
        if (MgModePlayNum < 15) {
            fn_1_2C88(1, 30000.0f, TRUE);
        }
        fn_1_2C88(2, 0.0f, TRUE);
        if (MgModePlayNum > 16) {
            fn_1_2C88(3, -30000.0f, TRUE);
        }
        lbl_1_bss_104.onF = TRUE;
        lbl_1_bss_104.start = 2000.0f;
        lbl_1_bss_104.end = 25000.0f;
        lbl_1_bss_104.r = lbl_1_bss_104.g = lbl_1_bss_104.b = 0;
    }
    else if (MgModePlayNum <= 30) {
        if (MgModePlayNum < 25) {
            fn_1_2C88(2, 30000.0f, TRUE);
        }
        fn_1_2C88(3, 0.0f, TRUE);
        if (MgModePlayNum > 26) {
            fn_1_2C88(4, -30000.0f, TRUE);
        }
        if (MgModePlayNum == 30) {
            fn_1_2C88(19, 0.0f, FALSE);
        }
        lbl_1_bss_104.onF = TRUE;
        lbl_1_bss_104.start = 3000.0f;
        lbl_1_bss_104.end = 20000.0f;
        lbl_1_bss_104.r = lbl_1_bss_104.g = lbl_1_bss_104.b = 0;
    }
    else if (MgModePlayNum <= 40) {
        if (MgModePlayNum < 35) {
            fn_1_2C88(3, 30000.0f, TRUE);
        }
        fn_1_2C88(4, 0.0f, TRUE);
        if (MgModePlayNum > 36) {
            fn_1_2C88(5, -30000.0f, TRUE);
        }
        if (MgModePlayNum != 40) {
            fn_1_2C88(19, 0.0f, FALSE);
        }
        else {
            fn_1_2C88(20, 0.0f, FALSE);
        }
        lbl_1_bss_104.onF = TRUE;
        lbl_1_bss_104.start = 3000.0f;
        lbl_1_bss_104.end = 30000.0f;
        lbl_1_bss_104.r = 160;
        lbl_1_bss_104.g = 64;
        lbl_1_bss_104.b = 0;
    }
    else if (MgModePlayNum <= 50) {
        if (MgModePlayNum < 43) {
            fn_1_2C88(4, 30000.0f, TRUE);
        }
        fn_1_2C88(5, 0.0f, TRUE);
        fn_1_2C88(6, 0.0f, TRUE);
        fn_1_2C88(7, -2650.0f, TRUE);
        Hu3DModelAttrSet(obj->mdlId[6], STAGE_ATTR_PAUSE);
        Hu3DMotionTimeSet(obj->mdlId[6], 0.0f);
        Hu3DModelAttrSet(obj->mdlId[7], STAGE_ATTR_PAUSE);
        Hu3DMotionTimeSet(obj->mdlId[7], 0.0f);
        if (MgModePlayNum > 44) {
            fn_1_2C88(8, -30000.0f, TRUE);
            fn_1_2C88(9, -30000.0f, FALSE);
        }
        fn_1_2C88(20, 0.0f, FALSE);
    }
    else if (MgModePlayNum <= 60) {
        if (MgModePlayNum < 55) {
            fn_1_2C88(5, 30000.0f, TRUE);
        }
        fn_1_2C88(8, 0.0f, TRUE);
        fn_1_2C88(9, 0.0f, FALSE);
        if (MgModePlayNum > 56) {
            fn_1_2C88(10, -30000.0f, TRUE);
            fn_1_2C88(11, -30000.0f, FALSE);
        }
        fn_1_2C88(20, 0.0f, FALSE);
    }
    else if (MgModePlayNum <= 70) {
        if (MgModePlayNum < 65) {
            fn_1_2C88(8, 30000.0f, TRUE);
            fn_1_2C88(9, 30000.0f, FALSE);
        }
        fn_1_2C88(10, 0.0f, TRUE);
        fn_1_2C88(11, 0.0f, FALSE);
        fn_1_2C88(12, 0.0f, FALSE);
        if (MgModePlayNum == 70) {
            lbl_1_bss_CE[12] = 2;
        }
        if (MgModePlayNum > 66) {
            fn_1_2C88(13, -30000.0f, FALSE);
            fn_1_2C88(15, -30000.0f, TRUE);
        }
        if (MgModePlayNum != 70) {
            fn_1_2C88(20, 0.0f, FALSE);
        }
        if (MgModePlayNum > 61) {
            lbl_1_bss_CE[10] = 2;
        }
    }
    else if (MgModePlayNum <= 80) {
        if (MgModePlayNum < 75) {
            fn_1_2C88(10, 30000.0f, TRUE);
            fn_1_2C88(11, 30000.0f, FALSE);
            fn_1_2C88(12, 30000.0f, FALSE);
            lbl_1_bss_CE[12] = 2;
        }
        fn_1_2C88(13, 0.0f, TRUE);
        fn_1_2C88(14, 0.0f, FALSE);
        fn_1_2C88(15, 0.0f, TRUE);
        if (MgModePlayNum > 76) {
            fn_1_2C88(16, -30000.0f, TRUE);
            lbl_1_bss_CE[16] = 0;
        }
        if (MgModePlayNum == 80) {
            fn_1_2C88(21, 0.0f, FALSE);
        }
        if (MgModePlayNum > 74) {
            lbl_1_bss_CE[14] = 2;
        }
    }
    else if (MgModePlayNum <= 90) {
        if (MgModePlayNum < 85) {
            fn_1_2C88(15, 30000.0f, TRUE);
        }
        fn_1_2C88(16, 0.0f, TRUE);
        if (MgModePlayNum > 82) {
            lbl_1_bss_CE[16] = 2;
        }
        if (MgModePlayNum > 86) {
            fn_1_2C88(17, -30000.0f, FALSE);
            fn_1_2C88(18, -30000.0f, TRUE);
        }
        fn_1_2C88(21, 0.0f, FALSE);
    }
    else if (MgModePlayNum <= 100) {
        if (MgModePlayNum < 95) {
            fn_1_2C88(16, 30000.0f, TRUE);
            fn_1_2C88(18, 0.0f, TRUE);
        }
        fn_1_2C88(17, 0.0f, TRUE);
        if (MgModePlayNum > 90) {
            lbl_1_bss_CE[18] = 2;
        }
        fn_1_2C88(21, 0.0f, FALSE);
        lbl_1_bss_CE[21] = 2;
        fn_1_2C88(22, 0.0f, FALSE);
        Hu3DModelLayerSet(obj->mdlId[22], 4);
        Hu3DModelPosSet(obj->mdlId[22], 0.0f, 100.0f, 0.0f);
    }
    fn_1_3C14();
}

/* Places the models around the camera: every win moves the tower by 3000 */
void fn_1_3C14(void)
{
    OMOBJ *obj = lbl_1_bss_FC;
    float ofsZ;
    s16 no;

    no = (MgModePlayNum - 1) % 10;
    if (no < 0) {
        no = 0;
    }
    ofsZ = 3000.0f * no;
    if (MgModePlayNum == 0) {
        return;
    }
    if (MgModePlayNum <= 10) {
        if (obj->mdlId[1] >= 0) {
            Hu3DModelPosSet(obj->mdlId[1], 0.0f, 0.0f, ofsZ);
        }
        if (obj->mdlId[2] >= 0) {
            Hu3DModelPosSet(obj->mdlId[2], 0.0f, 0.0f, -30000.0f + ofsZ);
        }
    }
    else if (MgModePlayNum <= 20) {
        if (obj->mdlId[1] >= 0) {
            Hu3DModelPosSet(obj->mdlId[1], 0.0f, 0.0f, 30000.0f + ofsZ);
        }
        if (obj->mdlId[2] >= 0) {
            Hu3DModelPosSet(obj->mdlId[2], 0.0f, 0.0f, ofsZ);
        }
        if (obj->mdlId[3] >= 0) {
            Hu3DModelPosSet(obj->mdlId[3], 0.0f, 0.0f, -30000.0f + ofsZ);
        }
    }
    else if (MgModePlayNum <= 30) {
        if (obj->mdlId[2] >= 0) {
            Hu3DModelPosSet(obj->mdlId[2], 0.0f, 0.0f, 30000.0f + ofsZ);
        }
        if (obj->mdlId[3] >= 0) {
            Hu3DModelPosSet(obj->mdlId[3], 0.0f, 0.0f, ofsZ);
        }
        if (obj->mdlId[4] >= 0) {
            Hu3DModelPosSet(obj->mdlId[4], 0.0f, 0.0f, -30000.0f + ofsZ);
        }
    }
    else if (MgModePlayNum <= 40) {
        if (obj->mdlId[3] >= 0) {
            Hu3DModelPosSet(obj->mdlId[3], 0.0f, 0.0f, 30000.0f + ofsZ);
        }
        if (obj->mdlId[4] >= 0) {
            Hu3DModelPosSet(obj->mdlId[4], 0.0f, 0.0f, ofsZ);
        }
        if (obj->mdlId[5] >= 0) {
            Hu3DModelPosSet(obj->mdlId[5], 0.0f, 0.0f, -30000.0f + ofsZ);
        }
    }
    else if (MgModePlayNum <= 50) {
        if (obj->mdlId[4] >= 0) {
            Hu3DModelPosSet(obj->mdlId[4], 0.0f, 0.0f, 30000.0f + ofsZ);
        }
        if (obj->mdlId[5] >= 0) {
            Hu3DModelPosSet(obj->mdlId[5], 0.0f, 0.0f, ofsZ);
        }
        if (obj->mdlId[6] >= 0) {
            Hu3DModelPosSet(obj->mdlId[6], 0.0f, 0.0f, ofsZ);
        }
        if (obj->mdlId[7] >= 0) {
            Hu3DModelPosSet(obj->mdlId[7], 0.0f, 0.0f, -2650.0f + ofsZ);
        }
        if (obj->mdlId[8] >= 0) {
            Hu3DModelPosSet(obj->mdlId[8], 0.0f, 0.0f, -30000.0f + ofsZ);
        }
        if (obj->mdlId[9] >= 0) {
            Hu3DModelPosSet(obj->mdlId[9], 0.0f, 0.0f, -30000.0f + ofsZ);
        }
    }
    else if (MgModePlayNum <= 60) {
        if (obj->mdlId[5] >= 0) {
            Hu3DModelPosSet(obj->mdlId[5], 0.0f, 0.0f, 30000.0f + ofsZ);
        }
        if (obj->mdlId[8] >= 0) {
            Hu3DModelPosSet(obj->mdlId[8], 0.0f, 0.0f, ofsZ);
        }
        if (obj->mdlId[9] >= 0) {
            Hu3DModelPosSet(obj->mdlId[9], 0.0f, 0.0f, ofsZ);
        }
        if (obj->mdlId[10] >= 0) {
            Hu3DModelPosSet(obj->mdlId[10], 0.0f, 0.0f, -30000.0f + ofsZ);
        }
        if (obj->mdlId[11] >= 0) {
            Hu3DModelPosSet(obj->mdlId[11], 0.0f, 0.0f, -30000.0f + ofsZ);
        }
        if (obj->mdlId[12] >= 0) {
            Hu3DModelPosSet(obj->mdlId[12], 0.0f, 0.0f, -30000.0f + ofsZ);
        }
    }
    else if (MgModePlayNum <= 70) {
        if (obj->mdlId[8] >= 0) {
            Hu3DModelPosSet(obj->mdlId[8], 0.0f, 0.0f, 30000.0f + ofsZ);
        }
        if (obj->mdlId[9] >= 0) {
            Hu3DModelPosSet(obj->mdlId[9], 0.0f, 0.0f, 30000.0f + ofsZ);
        }
        if (obj->mdlId[10] >= 0) {
            Hu3DModelPosSet(obj->mdlId[10], 0.0f, 0.0f, ofsZ);
        }
        if (obj->mdlId[11] >= 0) {
            Hu3DModelPosSet(obj->mdlId[11], 0.0f, 0.0f, ofsZ);
        }
        if (obj->mdlId[12] >= 0) {
            Hu3DModelPosSet(obj->mdlId[12], 0.0f, 0.0f, ofsZ);
        }
        if (obj->mdlId[13] >= 0) {
            Hu3DModelPosSet(obj->mdlId[13], 0.0f, 0.0f, -30000.0f + ofsZ);
        }
        if (obj->mdlId[14] >= 0) {
            Hu3DModelPosSet(obj->mdlId[14], 0.0f, 0.0f, -30000.0f + ofsZ);
        }
        if (obj->mdlId[15] >= 0) {
            Hu3DModelPosSet(obj->mdlId[15], 0.0f, 0.0f, -30000.0f + ofsZ);
        }
    }
    else if (MgModePlayNum <= 80) {
        if (obj->mdlId[10] >= 0) {
            Hu3DModelPosSet(obj->mdlId[10], 0.0f, 0.0f, 30000.0f + ofsZ);
        }
        if (obj->mdlId[11] >= 0) {
            Hu3DModelPosSet(obj->mdlId[11], 0.0f, 0.0f, 30000.0f + ofsZ);
        }
        if (obj->mdlId[12] >= 0) {
            Hu3DModelPosSet(obj->mdlId[12], 0.0f, 0.0f, 30000.0f + ofsZ);
        }
        if (obj->mdlId[13] >= 0) {
            Hu3DModelPosSet(obj->mdlId[13], 0.0f, 0.0f, ofsZ);
        }
        if (obj->mdlId[14] >= 0) {
            Hu3DModelPosSet(obj->mdlId[14], 0.0f, 0.0f, ofsZ);
        }
        if (obj->mdlId[15] >= 0) {
            Hu3DModelPosSet(obj->mdlId[15], 0.0f, 0.0f, ofsZ);
        }
        if (obj->mdlId[16] >= 0) {
            Hu3DModelPosSet(obj->mdlId[16], 0.0f, 0.0f, -30000.0f + ofsZ);
        }
    }
    else if (MgModePlayNum <= 90) {
        if (obj->mdlId[13] >= 0) {
            Hu3DModelPosSet(obj->mdlId[13], 0.0f, 0.0f, 30000.0f + ofsZ);
        }
        if (obj->mdlId[14] >= 0) {
            Hu3DModelPosSet(obj->mdlId[14], 0.0f, 0.0f, 30000.0f + ofsZ);
        }
        if (obj->mdlId[15] >= 0) {
            Hu3DModelPosSet(obj->mdlId[15], 0.0f, 0.0f, 30000.0f + ofsZ);
        }
        if (obj->mdlId[16] >= 0) {
            Hu3DModelPosSet(obj->mdlId[16], 0.0f, 0.0f, ofsZ);
        }
        if (obj->mdlId[17] >= 0) {
            Hu3DModelPosSet(obj->mdlId[17], 0.0f, 0.0f, -30000.0f + ofsZ);
        }
        if (obj->mdlId[18] >= 0) {
            Hu3DModelPosSet(obj->mdlId[18], 0.0f, 0.0f, -30000.0f + ofsZ);
        }
    }
    else if (MgModePlayNum <= 100) {
        if (obj->mdlId[16] >= 0) {
            Hu3DModelPosSet(obj->mdlId[16], 0.0f, 0.0f, 30000.0f + ofsZ);
        }
        if (obj->mdlId[17] >= 0) {
            Hu3DModelPosSet(obj->mdlId[17], 0.0f, 0.0f, ofsZ);
        }
        if (obj->mdlId[18] >= 0) {
            Hu3DModelPosSet(obj->mdlId[18], 0.0f, 0.0f, ofsZ);
        }
    }
}

void fn_1_4984(s16 no, float ofsZ)
{
    HuVecF pos;

    if (lbl_1_bss_FC->mdlId[no] >= 0) {
        Hu3DModelPosGet(lbl_1_bss_FC->mdlId[no], &pos);
        pos.z += ofsZ;
        Hu3DModelPosSetV(lbl_1_bss_FC->mdlId[no], &pos);
    }
}

float fn_1_4A2C(void)
{
    s16 no = MgModePlayNum % 10;

    if (no < 0) {
        no = 0;
    }
    if (no == 0) {
        no = 10;
    }
    if (MgModePlayNum == 0) {
        no = 0;
    }
    return 3000.0f * no;
}

float fn_1_4ADC(void)
{
    HuVecF pos;
    s16 no;

    if (MgModePlayNum <= 10) {
        no = 1;
    }
    else if (MgModePlayNum <= 20) {
        no = 2;
    }
    else if (MgModePlayNum <= 30) {
        no = 3;
    }
    else if (MgModePlayNum <= 40) {
        no = 4;
    }
    else if (MgModePlayNum <= 50) {
        no = 5;
    }
    else if (MgModePlayNum <= 60) {
        no = 8;
    }
    else if (MgModePlayNum <= 70) {
        no = 10;
    }
    else if (MgModePlayNum <= 80) {
        no = 13;
    }
    else if (MgModePlayNum <= 90) {
        no = 16;
    }
    else if (MgModePlayNum <= 100) {
        no = 17;
    }
    Hu3DModelPosGet(lbl_1_bss_FC->mdlId[no], &pos);
    return pos.z;
}

float fn_1_4C3C(void)
{
    return 3000.0f;
}

void fn_1_4C4C(void)
{
    lbl_1_bss_CE[6] = 1;
    lbl_1_bss_C8 = 50;
}

void fn_1_4C70(void)
{
    lbl_1_bss_CA = 90;
}

void fn_1_4C84(void)
{
    lbl_1_bss_CE[7] = 1;
    lbl_1_bss_C8 = 40;
}

void fn_1_4CA8(void)
{
    lbl_1_bss_CA = 90;
}

void fn_1_4CBC(void)
{
    lbl_1_bss_CE[10] = 1;
    HuAudFXPlay(1254);
}

void fn_1_4CF0(void)
{
    lbl_1_bss_CE[14] = 1;
    HuAudFXPlay(1255);
}

void fn_1_4D24(void)
{
    lbl_1_bss_CE[12] = 1;
    HuAudFXPlay(1255);
}

void fn_1_4D58(void)
{
    lbl_1_bss_CE[16] = 1;
    HuAudFXPlay(1258);
}

void fn_1_4D8C(void)
{
    lbl_1_bss_CE[18] = 1;
    lbl_1_bss_CC = 50;
}

void fn_1_4DB0(void)
{
    lbl_1_bss_CE[21] = 1;
    Hu3DMotionTimeSet(lbl_1_bss_FC->mdlId[21], 301.0f);
}

BOOL fn_1_4E00(void)
{
    if (lbl_1_bss_CE[21] >= 2) {
        return TRUE;
    }
    return FALSE;
}

void fn_1_4E24(void)
{
    lbl_1_bss_CE[22] = 1;
    HuAudFXPlay(1259);
}

/* TRUE when no model's motion runs */
BOOL fn_1_4E58(void)
{
    s16 i;

    for (i = 0; i < RENSHO_STAGE_MODEL_MAX; i++) {
        if (lbl_1_bss_CE[i] == 1) {
            return FALSE;
        }
    }
    return TRUE;
}

void fn_1_4EB0(void)
{
    lbl_1_bss_CE[15] = 1;
    HuAudFXPlay(1256);
    if (fn_1_A05C(fn_1_A00C()) == 0) {
        omVibrate(fn_1_A00C(), 20, 4, 4);
    }
}

void fn_1_4F0C(float ofsZ)
{
    lbl_1_bss_100 = ofsZ;
}

void fn_1_4F1C(OMOBJ *obj)
{
    float time;
    float rate;
    float base;
    s16 playerNo;

    if (obj->mdlId[6] >= 0) {
        if (lbl_1_bss_CE[6] == 0) {
            if (MOT_ENDCHECK(obj->mdlId[6])) {
                Hu3DModelAttrSet(obj->mdlId[6], STAGE_ATTR_PAUSE);
                Hu3DMotionTimeSet(obj->mdlId[6], 0.0f);
            }
        }
        else {
            lbl_1_bss_C8--;
            if (lbl_1_bss_C8 <= 0) {
                if (lbl_1_bss_C8 == 0) {
                    HuAudFXPlay(1260);
                    playerNo = fn_1_A00C();
                    if (fn_1_A05C(playerNo) == 0) {
                        omVibrate(playerNo, lbl_1_bss_CA, 4, 4);
                    }
                }
                lbl_1_bss_C8 = 0;
                Hu3DModelAttrReset(obj->mdlId[6], STAGE_ATTR_PAUSE);
                lbl_1_bss_CE[6] = 2;
                lbl_1_bss_CA--;
                if (lbl_1_bss_CA <= 0) {
                    lbl_1_bss_CA = 0;
                    lbl_1_bss_CE[6] = 0;
                }
            }
        }
    }
    if (obj->mdlId[7] >= 0) {
        if (lbl_1_bss_CE[7] == 0) {
            if (MOT_ENDCHECK(obj->mdlId[7])) {
                Hu3DModelAttrSet(obj->mdlId[7], STAGE_ATTR_PAUSE);
                Hu3DMotionTimeSet(obj->mdlId[7], 0.0f);
            }
        }
        else {
            lbl_1_bss_C8--;
            if (lbl_1_bss_C8 <= 0) {
                if (lbl_1_bss_C8 == 0) {
                    HuAudFXPlay(1260);
                    playerNo = fn_1_A00C();
                    if (fn_1_A05C(playerNo) == 0) {
                        omVibrate(playerNo, lbl_1_bss_CA, 4, 4);
                    }
                }
                lbl_1_bss_C8 = 0;
                Hu3DModelAttrReset(obj->mdlId[7], STAGE_ATTR_PAUSE);
                lbl_1_bss_CE[7] = 2;
                lbl_1_bss_CA--;
                if (lbl_1_bss_CA <= 0) {
                    lbl_1_bss_CA = 0;
                    lbl_1_bss_CE[7] = 0;
                }
            }
        }
    }
    if (obj->mdlId[10] >= 0) {
        if (lbl_1_bss_CE[10] == 0) {
            Hu3DModelAttrSet(obj->mdlId[10], STAGE_ATTR_PAUSE);
            Hu3DMotionTimeSet(obj->mdlId[10], 0.0f);
        }
        else if (lbl_1_bss_CE[10] == 1) {
            Hu3DModelAttrReset(obj->mdlId[10], STAGE_ATTR_PAUSE);
            if (MOT_ENDCHECK(obj->mdlId[10])) {
                lbl_1_bss_CE[10] = 2;
                Hu3DModelAttrSet(obj->mdlId[10], STAGE_ATTR_PAUSE);
                Hu3DMotionTimeSet(obj->mdlId[10], Hu3DMotionMaxTimeGet(obj->mdlId[10]));
            }
        }
        else {
            Hu3DModelAttrSet(obj->mdlId[10], STAGE_ATTR_PAUSE);
            Hu3DMotionTimeSet(obj->mdlId[10], Hu3DMotionMaxTimeGet(obj->mdlId[10]));
        }
    }
    if (obj->mdlId[12] >= 0) {
        if (lbl_1_bss_CE[12] == 0) {
            Hu3DModelAttrSet(obj->mdlId[12], STAGE_ATTR_PAUSE);
            Hu3DMotionTimeSet(obj->mdlId[12], 0.0f);
        }
        else if (lbl_1_bss_CE[12] == 1) {
            Hu3DModelAttrReset(obj->mdlId[12], STAGE_ATTR_PAUSE);
            if (MOT_ENDCHECK(obj->mdlId[12])) {
                lbl_1_bss_CE[12] = 2;
                Hu3DModelAttrSet(obj->mdlId[12], STAGE_ATTR_PAUSE);
                Hu3DMotionTimeSet(obj->mdlId[12], Hu3DMotionMaxTimeGet(obj->mdlId[12]));
                playerNo = fn_1_A00C();
                if (fn_1_A05C(playerNo) == 0) {
                    omVibrate(playerNo, 20, 20, 0);
                }
            }
        }
        else {
            Hu3DModelAttrSet(obj->mdlId[12], STAGE_ATTR_PAUSE);
            Hu3DMotionTimeSet(obj->mdlId[12], Hu3DMotionMaxTimeGet(obj->mdlId[12]));
            Hu3DModelShadowMapSet(lbl_1_bss_FC->mdlId[12]);
        }
    }
    if (obj->mdlId[14] >= 0) {
        if (lbl_1_bss_CE[14] == 0) {
            Hu3DModelAttrSet(obj->mdlId[14], STAGE_ATTR_PAUSE);
            Hu3DMotionTimeSet(obj->mdlId[14], 0.0f);
        }
        else if (lbl_1_bss_CE[14] == 1) {
            Hu3DModelAttrReset(obj->mdlId[14], STAGE_ATTR_PAUSE);
            if (MOT_ENDCHECK(obj->mdlId[14])) {
                lbl_1_bss_CE[14] = 2;
                Hu3DModelAttrSet(obj->mdlId[14], STAGE_ATTR_PAUSE);
                Hu3DMotionTimeSet(obj->mdlId[14], Hu3DMotionMaxTimeGet(obj->mdlId[14]));
                playerNo = fn_1_A00C();
                if (fn_1_A05C(playerNo) == 0) {
                    omVibrate(playerNo, 20, 20, 0);
                }
            }
        }
        else {
            Hu3DModelAttrSet(obj->mdlId[14], STAGE_ATTR_PAUSE);
            Hu3DMotionTimeSet(obj->mdlId[14], Hu3DMotionMaxTimeGet(obj->mdlId[14]));
            Hu3DModelShadowMapSet(lbl_1_bss_FC->mdlId[14]);
        }
    }
    if (obj->mdlId[15] >= 0) {
        if (lbl_1_bss_CE[15] == 0) {
            Hu3DModelAttrSet(obj->mdlId[15], STAGE_ATTR_PAUSE);
            Hu3DMotionTimeSet(obj->mdlId[15], 0.0f);
        }
        else {
            lbl_1_bss_CE[15] = 2;
            Hu3DModelAttrReset(obj->mdlId[15], STAGE_ATTR_PAUSE);
            if (MOT_ENDCHECK(obj->mdlId[15])) {
                lbl_1_bss_CE[15] = 0;
                Hu3DModelAttrSet(obj->mdlId[15], STAGE_ATTR_PAUSE);
                Hu3DMotionTimeSet(obj->mdlId[15], 0.0f);
            }
        }
    }
    if (obj->mdlId[16] >= 0) {
        if (lbl_1_bss_CE[16] == 0) {
            Hu3DModelAttrSet(obj->mdlId[16], STAGE_ATTR_PAUSE);
            Hu3DMotionTimeSet(obj->mdlId[16], 0.0f);
        }
        else if (lbl_1_bss_CE[16] == 1) {
            Hu3DModelAttrReset(obj->mdlId[16], STAGE_ATTR_PAUSE);
            if (MOT_ENDCHECK(obj->mdlId[16])) {
                lbl_1_bss_CE[16] = 2;
                Hu3DModelAttrSet(obj->mdlId[16], STAGE_ATTR_PAUSE);
                Hu3DMotionTimeSet(obj->mdlId[16], Hu3DMotionMaxTimeGet(obj->mdlId[16]));
            }
        }
        else {
            Hu3DModelAttrSet(obj->mdlId[16], STAGE_ATTR_PAUSE);
            Hu3DMotionTimeSet(obj->mdlId[16], Hu3DMotionMaxTimeGet(obj->mdlId[16]));
        }
    }
    if (obj->mdlId[18] >= 0) {
        if (lbl_1_bss_CE[18] == 0) {
            Hu3DModelAttrSet(obj->mdlId[18], STAGE_ATTR_PAUSE);
            Hu3DMotionTimeSet(obj->mdlId[18], 0.0f);
        }
        else if (lbl_1_bss_CE[18] == 1) {
            lbl_1_bss_CC--;
            if (lbl_1_bss_CC <= 0) {
                if (lbl_1_bss_CC == 0) {
                    HuAudFXPlay(1257);
                }
                lbl_1_bss_CC = -1;
                Hu3DModelAttrReset(obj->mdlId[18], STAGE_ATTR_PAUSE);
                if (MOT_ENDCHECK(obj->mdlId[18])) {
                    lbl_1_bss_CE[18] = 2;
                    Hu3DModelAttrSet(obj->mdlId[18], STAGE_ATTR_PAUSE);
                    Hu3DMotionTimeSet(obj->mdlId[18], Hu3DMotionMaxTimeGet(obj->mdlId[18]));
                    fn_1_4DB0();
                }
                time = Hu3DMotionTimeGet(obj->mdlId[18]);
                if (time >= 100.0f && time < 101.0f) {
                    playerNo = fn_1_A00C();
                    if (fn_1_A05C(playerNo) == 0) {
                        omVibrate(playerNo, 20, 20, 0);
                    }
                }
            }
        }
        else {
            Hu3DModelAttrSet(obj->mdlId[18], STAGE_ATTR_PAUSE);
            Hu3DMotionTimeSet(obj->mdlId[18], Hu3DMotionMaxTimeGet(obj->mdlId[18]));
        }
    }
    if (obj->mdlId[21] >= 0) {
        if (lbl_1_bss_CE[21] == 0) {
            if (MOT_TIMENEXT(obj->mdlId[21]) >= 300.0f) {
                Hu3DMotionTimeSet(obj->mdlId[21], 0.0f);
            }
        }
        else if (lbl_1_bss_CE[21] == 1) {
            if (MOT_TIMENEXT(obj->mdlId[21]) >= 600.0f) {
                lbl_1_bss_CE[21] = 2;
            }
        }
        else {
            if (MOT_ENDCHECK(obj->mdlId[21])) {
                Hu3DMotionTimeSet(obj->mdlId[21], 601.0f);
            }
            if (Hu3DMotionTimeGet(obj->mdlId[21]) < 601.0f) {
                Hu3DMotionTimeSet(obj->mdlId[21], 601.0f);
            }
        }
    }
    if (obj->mdlId[22] >= 0) {
        if (lbl_1_bss_CE[22] == 0) {
            Hu3DModelDispOff(obj->mdlId[22]);
            Hu3DModelAttrSet(obj->mdlId[22], STAGE_ATTR_PAUSE);
            Hu3DMotionTimeSet(obj->mdlId[22], 0.0f);
        }
        else if (lbl_1_bss_CE[22] == 1) {
            Hu3DModelDispOn(obj->mdlId[22]);
            Hu3DModelAttrReset(obj->mdlId[22], STAGE_ATTR_PAUSE);
            if (MOT_TIMENEXT(obj->mdlId[22]) >= 280.0f) {
                lbl_1_bss_CE[22] = 2;
            }
            time = Hu3DMotionTimeGet(obj->mdlId[22]);
            if (time >= 80.0f && time < 275.0f) {
                playerNo = fn_1_A00C();
                if (fn_1_A05C(playerNo) == 0) {
                    omVibrate(playerNo, 20, 4, 4);
                }
            }
        }
        else {
            Hu3DModelDispOn(obj->mdlId[22]);
            Hu3DModelAttrReset(obj->mdlId[22], STAGE_ATTR_PAUSE);
            if (MOT_ENDCHECK(obj->mdlId[22])) {
                Hu3DMotionTimeSet(obj->mdlId[22], 281.0f);
            }
        }
    }
    if (obj->mdlId[0] >= 0) {
        if (MOT_ENDCHECK(obj->mdlId[0])) {
            Hu3DModelAttrSet(obj->mdlId[0], STAGE_ATTR_PAUSE);
        }
    }
    if (MgModePlayNum <= 10) {
        fn_1_4984(1, lbl_1_bss_100);
        fn_1_4984(2, lbl_1_bss_100);
    }
    else if (MgModePlayNum <= 20) {
        fn_1_4984(1, lbl_1_bss_100);
        fn_1_4984(2, lbl_1_bss_100);
        fn_1_4984(3, lbl_1_bss_100);
    }
    else if (MgModePlayNum <= 30) {
        fn_1_4984(2, lbl_1_bss_100);
        fn_1_4984(3, lbl_1_bss_100);
        fn_1_4984(4, lbl_1_bss_100);
    }
    else if (MgModePlayNum <= 40) {
        fn_1_4984(3, lbl_1_bss_100);
        fn_1_4984(4, lbl_1_bss_100);
        fn_1_4984(5, lbl_1_bss_100);
    }
    else if (MgModePlayNum <= 50) {
        fn_1_4984(4, lbl_1_bss_100);
        fn_1_4984(5, lbl_1_bss_100);
        fn_1_4984(6, lbl_1_bss_100);
        fn_1_4984(7, lbl_1_bss_100);
        fn_1_4984(8, lbl_1_bss_100);
        fn_1_4984(9, lbl_1_bss_100);
    }
    else if (MgModePlayNum <= 60) {
        fn_1_4984(5, lbl_1_bss_100);
        fn_1_4984(8, lbl_1_bss_100);
        fn_1_4984(9, lbl_1_bss_100);
        fn_1_4984(10, lbl_1_bss_100);
        fn_1_4984(11, lbl_1_bss_100);
        fn_1_4984(12, lbl_1_bss_100);
    }
    else if (MgModePlayNum <= 70) {
        fn_1_4984(8, lbl_1_bss_100);
        fn_1_4984(9, lbl_1_bss_100);
        fn_1_4984(10, lbl_1_bss_100);
        fn_1_4984(11, lbl_1_bss_100);
        fn_1_4984(12, lbl_1_bss_100);
        fn_1_4984(13, lbl_1_bss_100);
        fn_1_4984(14, lbl_1_bss_100);
        fn_1_4984(15, lbl_1_bss_100);
    }
    else if (MgModePlayNum <= 80) {
        fn_1_4984(10, lbl_1_bss_100);
        fn_1_4984(11, lbl_1_bss_100);
        fn_1_4984(12, lbl_1_bss_100);
        fn_1_4984(13, lbl_1_bss_100);
        fn_1_4984(14, lbl_1_bss_100);
        fn_1_4984(15, lbl_1_bss_100);
        fn_1_4984(16, lbl_1_bss_100);
    }
    else if (MgModePlayNum <= 90) {
        fn_1_4984(13, lbl_1_bss_100);
        fn_1_4984(14, lbl_1_bss_100);
        fn_1_4984(15, lbl_1_bss_100);
        fn_1_4984(16, lbl_1_bss_100);
        fn_1_4984(17, lbl_1_bss_100);
        fn_1_4984(18, lbl_1_bss_100);
    }
    else if (MgModePlayNum <= 100) {
        fn_1_4984(16, lbl_1_bss_100);
        fn_1_4984(17, lbl_1_bss_100);
        fn_1_4984(18, lbl_1_bss_100);
    }
    lbl_1_bss_100 = 0.0f;
    if (MgModePlayNum == 30) {
        base = fn_1_4A2C() - 3000.0f;
        rate = (fn_1_4ADC() - base) / 3000.0f;
        lbl_1_bss_104.r = 160.0f * rate;
        lbl_1_bss_104.g = 64.0f * rate;
        lbl_1_bss_104.b = 0;
    }
    if (MgModePlayNum == 39) {
        base = fn_1_4A2C() - 3000.0f;
        rate = (fn_1_4ADC() - base) / 3000.0f;
        lbl_1_bss_104.r = 160.0f + 90.0f * rate;
        lbl_1_bss_104.g = 64.0f + 186.0f * rate;
        lbl_1_bss_104.b = 250.0f * rate;
    }
    if (MgModePlayNum == 40) {
        lbl_1_bss_104.onF = FALSE;
        Hu3DFogClear();
    }
}
