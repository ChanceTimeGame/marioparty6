#define _MATH_H
#include "REL/m663dll/m663.h"

#define M_PI 3.141592653589793

double cos(double x);
double sin(double x);
double atan2(double y, double x);

s32 lbl_1_data_160[33] = {
    DATANUM(DATA_m663, 0x00), DATANUM(DATA_m663, 0x01), DATANUM(DATA_m663, 0x02), DATANUM(DATA_m663, 0x03), DATANUM(DATA_m663, 0x04), DATANUM(DATA_m663, 0x05), DATANUM(DATA_m663, 0x06), DATANUM(DATA_m663, 0x07),
    DATANUM(DATA_m663, 0x08), DATANUM(DATA_m663, 0x09), DATANUM(DATA_m663, 0x0A), DATANUM(DATA_m663, 0x0B), DATANUM(DATA_m663, 0x0C), DATANUM(DATA_m663, 0x0D), DATANUM(DATA_m663, 0x0E), DATANUM(DATA_m663, 0x0F),
    DATANUM(DATA_m663, 0x10), DATANUM(DATA_m663, 0x11), DATANUM(DATA_m663, 0x12), DATANUM(DATA_m663, 0x13), DATANUM(DATA_m663, 0x14), DATANUM(DATA_m663, 0x15), DATANUM(DATA_m663, 0x16), DATANUM(DATA_m663, 0x17),
    DATANUM(DATA_m663, 0x18), DATANUM(DATA_m663, 0x19), DATANUM(DATA_m663, 0x1A), DATANUM(DATA_m663, 0x1B), DATANUM(DATA_m663, 0x1C), DATANUM(DATA_m663, 0x1D), DATANUM(DATA_m663, 0x1E), DATANUM(DATA_m663, 0x1F),
    DATANUM(DATA_m663, 0x20),
};

char lbl_1_data_1E4[5][0x20] = { "nop_A_body", "nop_B_body", "nop_C_body", "nop_D_body", "nop_E_body" };

s32 fn_1_9EC8(void)
{
    u32 padTbl[4] = { PAD_CHAN0_BIT, PAD_CHAN1_BIT, PAD_CHAN2_BIT, PAD_CHAN3_BIT };
    MGACTOR_PARAM param;
    int i;

    fn_1_408();
    fn_1_4720();
    lbl_1_bss_424.unk78 = (GWVibrateGet() == TRUE) ? 1 : 0;
    if (((padTbl[lbl_1_bss_4F0[0].padNo] & HuPadRumbleGet()) == 0 && lbl_1_bss_4F0[0].comF == 0)
        || ((padTbl[lbl_1_bss_4F0[1].padNo] & HuPadRumbleGet()) == 0 && lbl_1_bss_4F0[1].comF == 0)) {
        lbl_1_bss_424.unk78 = 0;
    }
    if (lbl_1_bss_424.unk78 == 0) {
        fn_1_4FA8();
    }
    fn_1_A4E8();
    fn_1_A85C();
    fn_1_ABF0();
    fn_1_AEAC();
    lbl_1_bss_750[2].mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_160[0], HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelAttrSet(lbl_1_bss_750[2].mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelCameraSet(lbl_1_bss_750[2].mdlId, HU3D_CAM0);
    Hu3DModelLayerSet(lbl_1_bss_750[2].mdlId, 0);
    lbl_1_bss_750[2].pos.x = 0.0f;
    lbl_1_bss_750[2].pos.y = 0.0f;
    lbl_1_bss_750[2].pos.z = 0.0f;
    lbl_1_bss_750[2].rot.x = 0.0f;
    lbl_1_bss_750[2].rot.y = 0.0f;
    lbl_1_bss_750[2].rot.z = 0.0f;
    lbl_1_bss_418.colMdlId = lbl_1_bss_750[2].mdlId;
    MgActorColMapInit(&lbl_1_bss_418.colMdlId, 1, 10);
    param.height = 150.0f;
    param.radius = 50.0f;
    param.type = 0;
    param.attr = 0;
    param.narrowHook = fn_1_94E0;
    param.correctHookParam = 0;
    param.correctHook = fn_1_959C;
    for (i = 0; i < 2; i++) {
        param.param = i;
        lbl_1_bss_418.player[i] = MgPlayerCreate(lbl_1_bss_4F0[i].playerNo, &param, 4, HU3D_CAM0,
            ~(MGPLAYER_ACTFLAG_JUMP | MGPLAYER_ACTFLAG_PUNCH | MGPLAYER_ACTFLAG_KICK | MGPLAYER_ACTFLAG_HIPDROP | MGPLAYER_ACTFLAG_STUN), NULL);
        lbl_1_bss_750[i].mdlId = lbl_1_bss_418.player[i]->actor->mdlId;
        lbl_1_bss_418.player[i]->actor->pos.x = lbl_1_bss_4F0[i].pos.x;
        lbl_1_bss_418.player[i]->actor->pos.y = lbl_1_bss_4F0[i].pos.y;
        lbl_1_bss_418.player[i]->actor->pos.z = lbl_1_bss_4F0[i].pos.z;
        lbl_1_bss_418.player[i]->actor->rotY = lbl_1_bss_4F0[i].rot.y;
        Hu3DModelShadowSet(lbl_1_bss_750[i].mdlId);
        Hu3DModelShadowDispOff(lbl_1_bss_418.player[i]->actor->mdlId);
        Hu3DModelLayerSet(lbl_1_bss_418.player[i]->actor->mdlId, 1);
        Hu3DMotionTimeSet(lbl_1_bss_750[i].mdlId, 20.0f);
        CharModelStepSet(lbl_1_bss_4F0[i].charNo, 0);
        lbl_1_bss_4F0[i].unk58 = 1;
        lbl_1_bss_4F0[i].unk1B = 1;
        lbl_1_bss_4F0[i].unk64 = CharModelItemHookGet(lbl_1_bss_4F0[i].charNo, 4, 0);
        CharModelVoiceFlagSet(lbl_1_bss_4F0[i].charNo, FALSE);
    }
    fn_1_3588();
    fn_1_EF0();
    fn_1_C4F8();
    fn_1_2538();
    fn_1_D83C();
    lbl_1_bss_424.timer = fn_1_39F4(0, 30, 0, 44.0f, 420.0f);
    fn_1_8528(0);
    return 0;
}

s16 fn_1_A464(void)
{
    s16 result = 0;

    result = fn_1_B590();
    fn_1_754();
    fn_1_69E8();
    fn_1_3588();
    fn_1_2A00();
    return result;
}

s32 fn_1_A4A8(void)
{
    s32 result = 0;

    fn_1_B590();
    fn_1_754();
    fn_1_69E8();
    fn_1_3588();
    fn_1_2A00();
    return result;
}

void fn_1_A4E8(void)
{
    s16 i;
    s16 fileNo;

    for (i = 3, fileNo = 1; i <= 12; i++, fileNo++) {
        lbl_1_bss_750[i].mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_160[fileNo], HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelAttrSet(lbl_1_bss_750[i].mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(lbl_1_bss_750[i].mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelCameraSet(lbl_1_bss_750[i].mdlId, HU3D_CAM0);
        Hu3DModelLayerSet(lbl_1_bss_750[i].mdlId, 0);
        if (i == 6) {
            Hu3DModelLayerSet(lbl_1_bss_750[i].mdlId, 7);
        }
        if (i == 10 || i == 11 || i == 12) {
            Hu3DModelLayerSet(lbl_1_bss_750[i].mdlId, 1);
        }
        if (i == 12) {
            Hu3DModelAttrSet(lbl_1_bss_750[i].mdlId, HU3D_ATTR_DISPOFF);
            Hu3DModelShadowMapSet(lbl_1_bss_750[i].mdlId);
        }
        Hu3DModelAttrReset(lbl_1_bss_750[i].mdlId, HU3D_MOTATTR_LOOP);
        Hu3DMotionSpeedSet(lbl_1_bss_750[i].mdlId, 0.0f);
        Hu3DMotionTimeSet(lbl_1_bss_750[i].mdlId, 0.0f);
        if (i == 7 || i == 11) {
            Hu3DModelAttrSet(lbl_1_bss_750[i].mdlId, HU3D_MOTATTR_LOOP);
            Hu3DMotionSpeedSet(lbl_1_bss_750[i].mdlId, 1.0f);
        }
        lbl_1_bss_750[i].pos.x = 0.0f;
        lbl_1_bss_750[i].pos.y = 0.0f;
        lbl_1_bss_750[i].pos.z = 0.0f;
        lbl_1_bss_750[i].rot.x = 0.0f;
        lbl_1_bss_750[i].rot.y = 0.0f;
        lbl_1_bss_750[i].rot.z = 0.0f;
    }
}

void fn_1_A85C(void)
{
    HuVecF posTbl[5] = {
        { -651.0f, 0.0f, -211.0f },
        { -403.0f, 0.0f, -554.0f },
        { 0.0f, 0.0f, -686.0f },
        { 403.0f, 0.0f, -554.0f },
        { 651.0f, 0.0f, -211.0f },
    };
    s16 i;
    s16 fileNo;
    M663_BIRD *bird;

    for (i = 13, fileNo = 11; i <= 22; i++, fileNo++) {
        lbl_1_bss_750[i].mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_160[fileNo], HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelAttrSet(lbl_1_bss_750[i].mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(lbl_1_bss_750[i].mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelCameraSet(lbl_1_bss_750[i].mdlId, HU3D_CAM0);
        Hu3DModelLayerSet(lbl_1_bss_750[i].mdlId, 0);
        Hu3DModelAttrReset(lbl_1_bss_750[i].mdlId, HU3D_MOTATTR_LOOP);
        Hu3DMotionSpeedSet(lbl_1_bss_750[i].mdlId, 0.0f);
        Hu3DMotionTimeSet(lbl_1_bss_750[i].mdlId, 0.0f);
        lbl_1_bss_750[i].pos.x = 0.0f;
        lbl_1_bss_750[i].pos.y = 0.0f;
        lbl_1_bss_750[i].pos.z = 0.0f;
        lbl_1_bss_750[i].rot.x = 0.0f;
        lbl_1_bss_750[i].rot.y = 0.0f;
        lbl_1_bss_750[i].rot.z = 0.0f;
    }
    for (i = 0; i < 5; i++) {
        bird = &lbl_1_bss_378[i];
        bird->unk00 = 2;
        bird->unk08 = i + 13;
        bird->unk06 = i + 18;
        bird->objName = lbl_1_data_1E4[i];
        bird->unk10 = frandmod(250) + 50;
        lbl_1_bss_750[bird->unk06].pos = posTbl[i];
    }
}

void fn_1_ABF0(void)
{
    s16 i;
    s16 fileNo;

    for (i = 23, fileNo = 21; i <= 25; i++, fileNo++) {
        lbl_1_bss_750[i].mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_160[fileNo], HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelAttrSet(lbl_1_bss_750[i].mdlId, HU3D_ATTR_DISPOFF);
        if (i == 23) {
            Hu3DModelAttrReset(lbl_1_bss_750[i].mdlId, HU3D_ATTR_DISPOFF);
        }
        Hu3DModelCameraSet(lbl_1_bss_750[i].mdlId, HU3D_CAM0);
        Hu3DModelLayerSet(lbl_1_bss_750[i].mdlId, 3);
        if (i == 25) {
            Hu3DModelLayerSet(lbl_1_bss_750[i].mdlId, 1);
        }
        if (i == 24) {
            Hu3DModelLayerSet(lbl_1_bss_750[i].mdlId, 2);
        }
        Hu3DModelAttrReset(lbl_1_bss_750[i].mdlId, HU3D_MOTATTR_LOOP);
        Hu3DMotionSpeedSet(lbl_1_bss_750[i].mdlId, 0.0f);
        Hu3DMotionTimeSet(lbl_1_bss_750[i].mdlId, 0.0f);
        lbl_1_bss_750[i].pos.x = 0.0f;
        lbl_1_bss_750[i].pos.y = 300.0f;
        lbl_1_bss_750[i].pos.z = 0.0f;
        lbl_1_bss_750[i].rot.x = 0.0f;
        lbl_1_bss_750[i].rot.y = 0.0f;
        lbl_1_bss_750[i].rot.z = 0.0f;
    }
}

void fn_1_AEAC(void)
{
    HuVecF posTbl[6] = {
        { 170.0f, 636.0f, 480.0f },
        { 62.0f, 833.0f, 354.0f },
        { 1184.0f, 643.0f, 546.0f },
        { 19.0f, 685.0f, 538.0f },
        { -1817.0f, 739.0f, 523.0f },
        { 136.0f, 888.0f, 436.0f },
    };
    float scaleTbl[6] = { 0.7f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f };
    s16 i;
    s16 fileNo;
    s16 no;

    for (i = 26, fileNo = 24; i <= 78; i++) {
        if (i >= 28) {
            fileNo = 25;
        }
        if (i >= 78) {
            fileNo = 26;
        }
        lbl_1_bss_750[i].mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_160[fileNo], HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelAttrSet(lbl_1_bss_750[i].mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelCameraSet(lbl_1_bss_750[i].mdlId, HU3D_CAM0);
        Hu3DModelLayerSet(lbl_1_bss_750[i].mdlId, 4);
        if (i == 26 || i == 27 || i == 78) {
            Hu3DModelAttrReset(lbl_1_bss_750[i].mdlId, HU3D_MOTATTR_LOOP);
            Hu3DMotionSpeedSet(lbl_1_bss_750[i].mdlId, 0.0f);
            Hu3DMotionTimeSet(lbl_1_bss_750[i].mdlId, 0.0f);
        } else {
            Hu3DModelAttrReset(lbl_1_bss_750[i].mdlId, HU3D_MOTATTR_SHAPE_LOOP);
            Hu3DMotionShapeSpeedSet(lbl_1_bss_750[i].mdlId, 0.0f);
            Hu3DMotionShapeTimeSet(lbl_1_bss_750[i].mdlId, 0.0f);
        }
        lbl_1_bss_750[i].pos.x = 0.0f;
        lbl_1_bss_750[i].pos.y = 0.0f;
        lbl_1_bss_750[i].pos.z = 0.0f;
        lbl_1_bss_750[i].rot.x = 0.0f;
        lbl_1_bss_750[i].rot.y = 0.0f;
        lbl_1_bss_750[i].rot.z = 0.0f;
    }
    for (i = 80, fileNo = 27, no = 0; i <= 85; i++, fileNo++, no++) {
        lbl_1_bss_750[i].mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_160[fileNo], HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelAttrSet(lbl_1_bss_750[i].mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelCameraSet(lbl_1_bss_750[i].mdlId, HU3D_CAM0);
        Hu3DModelLayerSet(lbl_1_bss_750[i].mdlId, 6);
        Hu3DModelAttrReset(lbl_1_bss_750[i].mdlId, HU3D_MOTATTR_LOOP);
        Hu3DMotionSpeedSet(lbl_1_bss_750[i].mdlId, 0.0f);
        Hu3DMotionTimeSet(lbl_1_bss_750[i].mdlId, 0.0f);
        lbl_1_bss_750[i].pos = posTbl[no];
        lbl_1_bss_750[i].scale = scaleTbl[no];
        lbl_1_bss_750[i].rot.x = -19.0f;
        lbl_1_bss_750[i].rot.y = 0.0f;
        lbl_1_bss_750[i].rot.z = 0.0f;
        lbl_1_bss_0[no].unk00 = no;
        lbl_1_bss_0[no].unk24 = posTbl[no];
    }
    i = 79;
    lbl_1_bss_750[i].mdlId = Hu3DHookFuncCreate(fn_1_56E8);
    Hu3DModelPosSet(lbl_1_bss_750[i].mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(lbl_1_bss_750[i].mdlId, 1.0f, 1.0f, 1.0f);
    Hu3DModelRotSet(lbl_1_bss_750[i].mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelLayerSet(lbl_1_bss_750[i].mdlId, 6);
    Hu3DModelCameraSet(lbl_1_bss_750[i].mdlId, HU3D_CAM0);
}

s32 fn_1_B590(void)
{
    s32 result = 0;
    s16 done = 0;
    s16 i;
    s16 no;
    float speed;

    switch (lbl_1_bss_424.unk08) {
        case 0:
            fn_1_5EBC();
            lbl_1_bss_424.unk74 = 250.0f;
            Center.x = 200.0 * cos((M_PI * lbl_1_bss_424.unk74) / 180.0);
            Center.y = 600.0f;
            Center.z = 800.0 + (200.0 * sin((M_PI * lbl_1_bss_424.unk74) / 180.0));
            CZoom = 700.0f;
            CRot.x = -25.0f;
            CRot.y = -90.0f - lbl_1_bss_424.unk74;
            for (i = 80, no = 0; i <= 85; i++, no++) {
                lbl_1_bss_750[i].pos.y = lbl_1_bss_0[no].unk24.y - 200.0f;
                lbl_1_bss_750[i].pos.z = lbl_1_bss_0[no].unk24.z - 450.0f;
                lbl_1_bss_750[i].rot.x = -9.0f;
            }
            fn_1_6018(0, 5, NULL);
            lbl_1_bss_424.unk08++;
        case 1:
            if (lbl_1_bss_424.unk0A++ > 60) {
                lbl_1_bss_424.unk0A = 0;
                lbl_1_bss_424.unk08++;
            }
            break;
        case 2:
            Center.x = 200.0 * cos((M_PI * lbl_1_bss_424.unk74) / 180.0);
            Center.z = 800.0 + (200.0 * sin((M_PI * lbl_1_bss_424.unk74) / 180.0));
            CRot.y = -90.0f - lbl_1_bss_424.unk74;
            lbl_1_bss_424.unk74 += 0.4f;
            if (lbl_1_bss_424.unk74 > 290.0f) {
                CRot.y += 360.0f;
                lbl_1_bss_424.unk08++;
            }
            break;
        case 3:
            if (lbl_1_bss_424.unk0A++ > 10) {
                lbl_1_bss_424.unk0A = 0;
                lbl_1_bss_424.unk08++;
            }
            break;
        case 4:
            speed = 40.0f;
            done = fn_1_38D4(&Center.x, speed, 68.0f, 0.0f);
            done += fn_1_38D4(&Center.y, speed, 600.0f, 166.0f);
            done += fn_1_38D4(&Center.z, speed, 612.0f, 25.0f);
            done += fn_1_38D4(&CRot.x, speed, -25.0f, -31.7f);
            done += fn_1_38D4(&CRot.y, speed, -20.0f, 0.0f);
            done += fn_1_38D4(&CRot.z, speed, 0.0f, 0.0f);
            done += fn_1_38D4(&CZoom, speed, 700.0f, 2483.3f);
            for (i = 80, no = 0; i <= 85; i++, no++) {
                done += fn_1_38D4(&lbl_1_bss_750[i].pos.y, speed, lbl_1_bss_0[no].unk24.y - 200.0f, lbl_1_bss_0[no].unk24.y);
                done += fn_1_38D4(&lbl_1_bss_750[i].pos.z, speed, lbl_1_bss_0[no].unk24.z - 450.0f, lbl_1_bss_0[no].unk24.z);
                done += fn_1_38D4(&lbl_1_bss_750[i].rot.x, speed, -9.0f, -19.0f);
            }
            if (done == 0) {
                lbl_1_bss_424.unk08++;
            }
            break;
        case 5:
            result = 1;
            break;
    }
    return result;
}
