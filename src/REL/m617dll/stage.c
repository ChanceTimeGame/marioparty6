#define _MATH_H
#include "REL/m617dll/m617.h"

#define M_PI 3.141592653589793

double cos(double x);
double sin(double x);
double atan2(double y, double x);

extern int __float_nan[];
extern int __float_huge[];

#define INFINITY (*(float *)__float_huge)
#define NAN (*(float *)__float_nan)

#pragma cplusplus on
extern inline double sqrt(double x)
{
    if (x > 0.0) {
        double guess = __frsqrte(x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        return x * guess;
    } else if (x == 0) {
        return 0;
    } else if (x) {
        return NAN;
    }
    return INFINITY;
}
#pragma cplusplus reset

s32 lbl_1_data_118[51] = {
    DATANUM(DATA_m617, 0x00), DATANUM(DATA_m617, 0x01), DATANUM(DATA_m617, 0x02), DATANUM(DATA_m617, 0x03), DATANUM(DATA_m617, 0x04),
    DATANUM(DATA_m617, 0x05), DATANUM(DATA_m617, 0x06), DATANUM(DATA_m617, 0x07), DATANUM(DATA_m617, 0x08), DATANUM(DATA_m617, 0x09),
    DATANUM(DATA_m617, 0x0A), DATANUM(DATA_m617, 0x0B), DATANUM(DATA_m617, 0x0C), DATANUM(DATA_m617, 0x0D), DATANUM(DATA_m617, 0x0E),
    DATANUM(DATA_m617, 0x0F), DATANUM(DATA_m617, 0x10), DATANUM(DATA_m617, 0x11), DATANUM(DATA_m617, 0x12), DATANUM(DATA_m617, 0x13),
    DATANUM(DATA_m617, 0x14), DATANUM(DATA_m617, 0x15), DATANUM(DATA_m617, 0x16), DATANUM(DATA_m617, 0x17), DATANUM(DATA_m617, 0x18),
    DATANUM(DATA_m617, 0x19), DATANUM(DATA_m617, 0x1A), DATANUM(DATA_m617, 0x1B), DATANUM(DATA_m617, 0x1C), DATANUM(DATA_m617, 0x1D),
    DATANUM(DATA_m617, 0x1E), DATANUM(DATA_m617, 0x1F), DATANUM(DATA_m617, 0x20), DATANUM(DATA_m617, 0x21), DATANUM(DATA_m617, 0x22),
    DATANUM(DATA_m617, 0x23), DATANUM(DATA_m617, 0x24), DATANUM(DATA_m617, 0x25), DATANUM(DATA_m617, 0x26), DATANUM(DATA_m617, 0x27),
    DATANUM(DATA_m617, 0x28), DATANUM(DATA_m617, 0x29), DATANUM(DATA_m617, 0x2A), DATANUM(DATA_m617, 0x2B), DATANUM(DATA_m617, 0x2C),
    DATANUM(DATA_m617, 0x2D), DATANUM(DATA_m617, 0x2E), DATANUM(DATA_m617, 0x2F), DATANUM(DATA_m617, 0x30), DATANUM(DATA_m617, 0x31),
    DATANUM(DATA_m617, 0x32),
};

s32 fn_1_93D0(void)
{
    MGACTOR_PARAM param;
    unsigned int motTbl[17] = {
        DATANUM(DATA_mariomot, 0x5F), DATANUM(DATA_mariomot, 0x60), DATANUM(DATA_mariomot, 0x61), DATANUM(DATA_mariomot, 0x03),
        DATANUM(DATA_mariomot, 0x04), DATANUM(DATA_mariomot, 0x05), DATANUM(DATA_mariomot, 0x38), DATANUM(DATA_mariomot, 0x08),
        DATANUM(DATA_mariomot, 0x0A), DATANUM(DATA_mariomot, 0x09), DATANUM(DATA_mariomot, 0x0F), DATANUM(DATA_mariomot, 0x10),
        DATANUM(DATA_mariomot, 0x11), DATANUM(DATA_mariomot, 0x12), DATANUM(DATA_mariomot, 0x16), DATANUM(DATA_mariomot, 0x16),
        0,
    };
    s32 i;
    s32 j;

    lbl_1_bss_398[0][0].side[0] = -1;
    lbl_1_bss_398[1][0].side[1] = -1;
    lbl_1_bss_398[4][0].side[2] = -1;
    lbl_1_bss_398[6][0].side[2] = -1;
    lbl_1_bss_398[7][0].side[2] = -1;
    lbl_1_bss_398[7][0].side[3] = -1;
    lbl_1_bss_398[9][0].side[2] = -1;
    lbl_1_bss_398[10][0].side[3] = -1;
    lbl_1_bss_398[12][0].side[3] = -1;
    lbl_1_bss_398[14][0].side[3] = -1;
    lbl_1_bss_398[15][0].side[0] = -1;
    lbl_1_bss_398[18][0].side[1] = -1;
    lbl_1_bss_398[19][0].side[2] = -1;
    lbl_1_bss_398[20][0].side[3] = -1;
    lbl_1_bss_398[0][1].side[0] = -1;
    lbl_1_bss_398[1][1].side[1] = -1;
    lbl_1_bss_398[3][1].side[0] = -1;
    lbl_1_bss_398[4][1].side[1] = -1;
    lbl_1_bss_398[5][1].side[2] = -1;
    lbl_1_bss_398[5][1].side[3] = -1;
    lbl_1_bss_398[6][1].side[3] = -1;
    lbl_1_bss_398[8][1].side[2] = -1;
    lbl_1_bss_398[9][1].side[3] = -1;
    lbl_1_bss_398[11][1].side[2] = -1;
    lbl_1_bss_398[12][1].side[3] = -1;
    lbl_1_bss_398[14][1].side[3] = -1;
    lbl_1_bss_398[15][1].side[1] = -1;
    lbl_1_bss_398[15][1].side[0] = -1;
    lbl_1_bss_398[16][1].side[2] = -1;
    lbl_1_bss_398[17][1].side[1] = -1;
    lbl_1_bss_398[18][1].side[2] = -1;
    lbl_1_bss_398[19][1].side[2] = -1;
    lbl_1_bss_398[19][1].side[3] = -1;
    lbl_1_bss_398[21][1].side[3] = -1;
    fn_1_3E4();
    fn_1_3DE0();
    fn_1_A438();
    fn_1_AA84();
    lbl_1_bss_E88[2].mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_118[0], HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelAttrSet(lbl_1_bss_E88[2].mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelCameraSet(lbl_1_bss_E88[2].mdlId, HU3D_CAM0);
    Hu3DModelLayerSet(lbl_1_bss_E88[2].mdlId, 0);
    lbl_1_bss_E88[2].pos.x = 0.0f;
    lbl_1_bss_E88[2].pos.y = 0.0f;
    lbl_1_bss_E88[2].pos.z = 0.0f;
    lbl_1_bss_E88[2].rot.x = 0.0f;
    lbl_1_bss_E88[2].rot.y = 0.0f;
    lbl_1_bss_E88[2].rot.z = 0.0f;
    for (i = 83; i <= 91; i++) {
        lbl_1_bss_E88[i].mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_118[47], HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelAttrSet(lbl_1_bss_E88[i].mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelCameraSet(lbl_1_bss_E88[i].mdlId, HU3D_CAM0);
        Hu3DModelLayerSet(lbl_1_bss_E88[i].mdlId, 7);
        lbl_1_bss_E88[i].pos.x = 0.0f;
        lbl_1_bss_E88[i].pos.y = 0.0f;
        lbl_1_bss_E88[i].pos.z = 0.0f;
        lbl_1_bss_E88[i].rot.x = 0.0f;
        lbl_1_bss_E88[i].rot.y = 0.0f;
        lbl_1_bss_E88[i].rot.z = 0.0f;
        Hu3DModelScaleSet(lbl_1_bss_E88[i].mdlId, 0.0f, 0.0f, 0.0f);
    }
    for (i = 81; i <= 82; i++) {
        lbl_1_bss_E88[i].mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_118[48], HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelAttrSet(lbl_1_bss_E88[i].mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(lbl_1_bss_E88[i].mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelCameraSet(lbl_1_bss_E88[i].mdlId, HU3D_CAM0);
        Hu3DModelLayerSet(lbl_1_bss_E88[i].mdlId, 6);
        Hu3DModelShadowMapSet(lbl_1_bss_E88[i].mdlId);
        lbl_1_bss_E88[i].pos.x = 0.0f;
        lbl_1_bss_E88[i].pos.y = 0.0f;
        lbl_1_bss_E88[i].pos.z = 0.0f;
        lbl_1_bss_E88[i].rot.x = 0.0f;
        lbl_1_bss_E88[i].rot.y = 0.0f;
        lbl_1_bss_E88[i].rot.z = 0.0f;
        Hu3DModelScaleSet(lbl_1_bss_E88[i].mdlId, 0.0f, 0.0f, 0.0f);
        lbl_1_bss_E88[i].mode = 1;
    }
    Hu3DModelLayerSet(lbl_1_bss_E88[81].mdlId, 5);
    lbl_1_bss_E88[81].mode = 0;
    for (i = 92; i <= 93; i++) {
        lbl_1_bss_E88[i].mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_118[49], HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelAttrSet(lbl_1_bss_E88[i].mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(lbl_1_bss_E88[i].mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelCameraSet(lbl_1_bss_E88[i].mdlId, HU3D_CAM0);
        Hu3DModelLayerSet(lbl_1_bss_E88[i].mdlId, 0);
        Hu3DModelShadowSet(lbl_1_bss_E88[i].mdlId);
        Hu3DModelShadowDispOn(lbl_1_bss_E88[i].mdlId);
        lbl_1_bss_E88[i].pos.x = 0.0f;
        lbl_1_bss_E88[i].pos.y = 0.0f;
        lbl_1_bss_E88[i].pos.z = 0.0f;
        lbl_1_bss_E88[i].rot.x = 0.0f;
        lbl_1_bss_E88[i].rot.y = 0.0f;
        lbl_1_bss_E88[i].rot.z = 0.0f;
    }
    for (i = 94; i <= 95; i++) {
        lbl_1_bss_E88[i].mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_118[50], HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelAttrSet(lbl_1_bss_E88[i].mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelCameraSet(lbl_1_bss_E88[i].mdlId, HU3D_CAM0);
        Hu3DModelLayerSet(lbl_1_bss_E88[i].mdlId, 2);
        Hu3DModelAttrReset(lbl_1_bss_E88[i].mdlId, HU3D_MOTATTR_LOOP);
        Hu3DMotionTimeSet(lbl_1_bss_E88[i].mdlId, 0.0f);
        Hu3DMotionSpeedSet(lbl_1_bss_E88[i].mdlId, 0.0f);
        lbl_1_bss_E88[i].pos.x = 0.0f;
        lbl_1_bss_E88[i].pos.y = 0.0f;
        lbl_1_bss_E88[i].pos.z = 0.0f;
        lbl_1_bss_E88[i].rot.x = 0.0f;
        lbl_1_bss_E88[i].rot.y = 0.0f;
        lbl_1_bss_E88[i].rot.z = 0.0f;
    }
    lbl_1_bss_9BC.colMdlId = lbl_1_bss_E88[2].mdlId;
    MgActorColMapInit(&lbl_1_bss_9BC.colMdlId, 1, 10);
    param.height = 150.0f;
    param.radius = 50.0f;
    param.type = 0;
    param.attr = 0;
    param.narrowHook = fn_1_780C;
    param.correctHookParam = 0;
    param.correctHook = fn_1_788C;
    for (i = 0, j = 92; i < 2; i++, j++) {
        param.param = i;
        lbl_1_bss_9BC.player[i] = MgPlayerCreate(lbl_1_bss_AB0[i].playerNo, &param, 1, HU3D_CAM0,
            ~(MGPLAYER_ACTFLAG_JUMP | MGPLAYER_ACTFLAG_PUNCH | MGPLAYER_ACTFLAG_KICK | MGPLAYER_ACTFLAG_HIPDROP | MGPLAYER_ACTFLAG_STUN), motTbl);
        lbl_1_bss_E88[i].mdlId = lbl_1_bss_9BC.player[i]->actor->mdlId;
        lbl_1_bss_9BC.player[i]->actor->pos.x = lbl_1_bss_AB0[i].pos.x;
        lbl_1_bss_9BC.player[i]->actor->pos.y = lbl_1_bss_AB0[i].pos.y;
        lbl_1_bss_9BC.player[i]->actor->pos.z = lbl_1_bss_AB0[i].pos.z;
        lbl_1_bss_9BC.player[i]->actor->rotY = lbl_1_bss_AB0[i].rot.y;
        Hu3DModelShadowSet(lbl_1_bss_E88[i].mdlId);
        Hu3DModelShadowDispOn(lbl_1_bss_9BC.player[i]->actor->mdlId);
        Hu3DModelLayerSet(lbl_1_bss_9BC.player[i]->actor->mdlId, 0);
        Hu3DMotionTimeSet(lbl_1_bss_E88[i].mdlId, 20.0f);
        CharModelStepSet(lbl_1_bss_AB0[i].charNo, 0);
        lbl_1_bss_AB0[i].unk58 = 1;
        lbl_1_bss_AB0[i].unk30 = 1;
        lbl_1_bss_AB0[i].unk1B = 1;
        lbl_1_bss_AB0[i].hitNo[1] = lbl_1_bss_AB0[i].hitNo[0] = -1;
        lbl_1_bss_AB0[i].hitSide[1] = lbl_1_bss_AB0[i].hitSide[0] = -1;
        lbl_1_bss_458[i].onF = i;
        lbl_1_bss_AB0[i].itemHook = CharModelItemHookGet(lbl_1_bss_AB0[i].charNo, 1, 0);
        Hu3DModelHookSet(lbl_1_bss_E88[i].mdlId, lbl_1_bss_AB0[i].itemHook, lbl_1_bss_E88[j].mdlId);
        CharModelVoiceFlagSet(lbl_1_bss_AB0[i].charNo, TRUE);
    }
    CharEffectLayerSet(7);
    for (i = 2; i < M617_MODEL_MAX; i++) {
        Hu3DModelAmbSet(lbl_1_bss_E88[i].mdlId, 0.0f, 0.0f, 0.0f);
    }
    lbl_1_bss_AB0[0].unkC4 = 0.1f;
    Hu3DModelAmbSet(lbl_1_bss_E88[0].mdlId, lbl_1_bss_AB0[0].unkC4, lbl_1_bss_AB0[0].unkC4, lbl_1_bss_AB0[0].unkC4);
    Hu3DModelAmbSet(lbl_1_bss_E88[1].mdlId, 0.5f, 0.5f, 0.5f);
    Hu3DModelAmbSet(lbl_1_bss_E88[92].mdlId, 0.5f, 0.5f, 0.5f);
    Hu3DModelAmbSet(lbl_1_bss_E88[93].mdlId, 0.5f, 0.5f, 0.5f);
    fn_1_2B48();
    fn_1_ECC();
    fn_1_BA64();
    fn_1_187C8();
    fn_1_E1F0();
    lbl_1_bss_9C8.timer = fn_1_2FB4(0, 30, 0, 288.0f, 64.0f);
    return 0;
}

s16 fn_1_A3BC(void)
{
    s16 result;

    result = 0;
    result = fn_1_CCB4();
    fn_1_5DB4();
    fn_1_2B48();
    fn_1_24D8();
    return result;
}

s16 fn_1_A3FC(void)
{
    s16 result;

    result = 0;
    fn_1_CCB4();
    fn_1_5DB4();
    fn_1_2B48();
    fn_1_24D8();
    return result;
}

void fn_1_A438(void)
{
    HuVecF posTbl[16] = {
        { -650.0f, 0.0f, -650.0f },
        { -225.0f, 0.0f, -650.0f },
        { 225.0f, 0.0f, -650.0f },
        { 650.0f, 0.0f, -650.0f },
        { -650.0f, 0.0f, -225.0f },
        { -225.0f, 0.0f, -225.0f },
        { 225.0f, 0.0f, -225.0f },
        { 650.0f, 0.0f, -225.0f },
        { -650.0f, 0.0f, 225.0f },
        { -225.0f, 0.0f, 225.0f },
        { 225.0f, 0.0f, 225.0f },
        { 650.0f, 0.0f, 225.0f },
        { -650.0f, 0.0f, 650.0f },
        { -225.0f, 0.0f, 650.0f },
        { 225.0f, 0.0f, 650.0f },
        { 650.0f, 0.0f, 650.0f },
    };
    s16 i;
    s16 no;
    s16 posNo;

    for (i = 3, no = 1, posNo = 0; i <= 36; i++, no++, posNo++) {
        lbl_1_bss_E88[i].mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_118[no], HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelAttrSet(lbl_1_bss_E88[i].mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(lbl_1_bss_E88[i].mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelCameraSet(lbl_1_bss_E88[i].mdlId, HU3D_CAM0);
        if (i >= 33 && i <= 36) {
            Hu3DModelLayerSet(lbl_1_bss_E88[i].mdlId, 1);
            Hu3DModelTPLvlSet(lbl_1_bss_E88[i].mdlId, 0.5f);
        } else {
            Hu3DModelLayerSet(lbl_1_bss_E88[i].mdlId, 0);
        }
        if (i >= 3 && i <= 18) {
            Hu3DModelShadowMapSet(lbl_1_bss_E88[i].mdlId);
            lbl_1_bss_E88[i].unk14 = posTbl[posNo];
        }
        Hu3DMotionTimeSet(lbl_1_bss_E88[i].mdlId, 0.0f);
        if (i == 29 || i == 30 || i == 32) {
            Hu3DModelAttrSet(lbl_1_bss_E88[i].mdlId, HU3D_MOTATTR_LOOP);
            Hu3DMotionSpeedSet(lbl_1_bss_E88[i].mdlId, 1.0f);
            if (i == 32) {
                Hu3DMotionTimeSet(lbl_1_bss_E88[i].mdlId, 1100.0f);
            }
        } else {
            Hu3DModelAttrReset(lbl_1_bss_E88[i].mdlId, HU3D_MOTATTR_LOOP);
            Hu3DMotionSpeedSet(lbl_1_bss_E88[i].mdlId, 0.0f);
        }
        lbl_1_bss_E88[i].pos.x = 0.0f;
        lbl_1_bss_E88[i].pos.y = 0.0f;
        lbl_1_bss_E88[i].pos.z = 0.0f;
        lbl_1_bss_E88[i].rot.x = 0.0f;
        lbl_1_bss_E88[i].rot.y = 0.0f;
        lbl_1_bss_E88[i].rot.z = 0.0f;
    }
    Hu3DModelAttrSet(lbl_1_bss_E88[24].mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelTPLvlSet(lbl_1_bss_E88[24].mdlId, 0.5f);
    for (i = 37, no = 35; i <= 45; i++, no++) {
        lbl_1_bss_E88[i].mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_118[no], HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelAttrSet(lbl_1_bss_E88[i].mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelCameraSet(lbl_1_bss_E88[i].mdlId, HU3D_CAM0);
        Hu3DModelLayerSet(lbl_1_bss_E88[i].mdlId, 0);
        Hu3DMotionTimeSet(lbl_1_bss_E88[i].mdlId, 0.0f);
        Hu3DModelAttrReset(lbl_1_bss_E88[i].mdlId, HU3D_MOTATTR_LOOP);
        Hu3DMotionSpeedSet(lbl_1_bss_E88[i].mdlId, 0.0f);
        lbl_1_bss_E88[i].pos.x = 0.0f;
        lbl_1_bss_E88[i].pos.y = 0.0f;
        lbl_1_bss_E88[i].pos.z = 0.0f;
        lbl_1_bss_E88[i].rot.x = 0.0f;
        lbl_1_bss_E88[i].rot.y = 0.0f;
        lbl_1_bss_E88[i].rot.z = 0.0f;
    }
}

void fn_1_AA84(void)
{
    s16 spotTbl[9][4] = {
        { 0, 4, 0, -1 },
        { 0, 4, 1, 2 },
        { 0, 4, 3, 4 },
        { 5, -1, 5, 6 },
        { 6, -1, 7, 8 },
        { 7, 8, 9, -1 },
        { 9, 10, 10, -1 },
        { 11, -1, 11, -1 },
        { 12, -1, 12, -1 },
    };
    HuVecF size[3] = { { 100.0f, 0.0f, 25.0f }, { 125.0f, 0.0f, 25.0f }, { 150.0f, 0.0f, 25.0f } };
    HuVecF normal[4] = { { 0.0f, 0.0f, 1.0f }, { 0.0f, 0.0f, -1.0f }, { 1.0f, 0.0f, 0.0f }, { -1.0f, 0.0f, 0.0f } };
    HuVecF posTbl[13][2] = {
        { { -520.0f, 0.0f, -315.0f }, { -530.0f, 0.0f, -335.0f } },
        { { -80.0f, 0.0f, -775.0f }, { -95.0f, 0.0f, -645.0f } },
        { { 405.0f, 0.0f, -535.0f }, { -110.0f, 0.0f, -500.0f } },
        { { -165.0f, 0.0f, -430.0f }, { -670.0f, 0.0f, 140.0f } },
        { { -25.0f, 0.0f, -190.0f }, { -520.0f, 0.0f, 140.0f } },
        { { 630.0f, 0.0f, -260.0f }, { -150.0f, 0.0f, -100.0f } },
        { { -775.0f, 0.0f, 220.0f }, { 0.0f, 0.0f, -95.0f } },
        { { -170.0f, 0.0f, 320.0f }, { 500.0f, 0.0f, 10.0f } },
        { { -10.0f, 0.0f, 225.0f }, { 780.0f, 0.0f, -140.0f } },
        { { 510.0f, 0.0f, 195.0f }, { 200.0f, 0.0f, 405.0f } },
        { { 665.0f, 0.0f, 140.0f }, { -45.0f, 0.0f, 605.0f } },
        { { -340.0f, 0.0f, 665.0f }, { -440.0f, 0.0f, 540.0f } },
        { { 210.0f, 0.0f, 780.0f }, { 385.0f, 0.0f, 780.0f } },
    };
    HuVecF wallTbl[26][4] = { /* position and rotation in each layout */
        { { -445.0f, 0.0f, -520.0f }, { 0.0f, 90.0f, 0.0f }, { -455.0f, 0.0f, -535.0f }, { 0.0f, 90.0f, 0.0f } },
        { { -445.0f, 0.0f, -270.0f }, { 0.0f, 90.0f, 0.0f }, { -605.0f, 0.0f, -285.0f }, { 0.0f, 90.0f, 0.0f } },
        { { -520.0f, 0.0f, -395.0f }, { 0.0f, 0.0f, 0.0f }, { -530.0f, 0.0f, -410.0f }, { 0.0f, 0.0f, 0.0f } },
        { { -150.0f, 0.0f, -750.0f }, { 0.0f, 90.0f, 0.0f }, { -175.0f, 0.0f, -750.0f }, { 0.0f, 90.0f, 0.0f } },
        { { 360.0f, 0.0f, -460.0f }, { 0.0f, 0.0f, 0.0f }, { -175.0f, 0.0f, -550.0f }, { 0.0f, 90.0f, 0.0f } },
        { { 485.0f, 0.0f, -535.0f }, { 0.0f, 90.0f, 0.0f }, { -50.0f, 0.0f, -575.0f }, { 0.0f, 0.0f, 0.0f } },
        { { -750.0f, 0.0f, 295.0f }, { 0.0f, 0.0f, 0.0f }, { 150.0f, 0.0f, -575.0f }, { 0.0f, 0.0f, 0.0f } },
        { { -550.0f, 0.0f, 295.0f }, { 0.0f, 0.0f, 0.0f }, { 500.0f, 0.0f, -445.0f }, { 0.0f, 90.0f, 0.0f } },
        { { -425.0f, 0.0f, 220.0f }, { 0.0f, 90.0f, 0.0f }, { -200.0f, 0.0f, -175.0f }, { 0.0f, 0.0f, 0.0f } },
        { { -70.0f, 0.0f, -115.0f }, { 0.0f, 0.0f, 0.0f }, { 50.0f, 0.0f, -175.0f }, { 0.0f, 0.0f, 0.0f } },
        { { 180.0f, 0.0f, -115.0f }, { 0.0f, 0.0f, 0.0f }, { -75.0f, 0.0f, -100.0f }, { 0.0f, 90.0f, 0.0f } },
        { { 55.0f, 0.0f, -190.0f }, { 0.0f, 90.0f, 0.0f }, { -720.0f, 0.0f, 215.0f }, { 0.0f, 0.0f, 0.0f } },
        { { 40.0f, 0.0f, 325.0f }, { 0.0f, 0.0f, 0.0f }, { -470.0f, 0.0f, 215.0f }, { 0.0f, 0.0f, 0.0f } },
        { { -85.0f, 0.0f, 250.0f }, { 0.0f, 90.0f, 0.0f }, { -595.0f, 0.0f, 140.0f }, { 0.0f, 90.0f, 0.0f } },
        { { 710.0f, 0.0f, 65.0f }, { 0.0f, 0.0f, 0.0f }, { 705.0f, 0.0f, -65.0f }, { 0.0f, 0.0f, 0.0f } },
        { { 585.0f, 0.0f, 140.0f }, { 0.0f, 90.0f, 0.0f }, { 580.0f, 0.0f, 60.0f }, { 0.0f, 90.0f, 0.0f } },
        { { 510.0f, 0.0f, 265.0f }, { 0.0f, 0.0f, 0.0f }, { 505.0f, 0.0f, -65.0f }, { 0.0f, 0.0f, 0.0f } },
        { { 285.0f, 0.0f, 750.0f }, { 0.0f, 90.0f, 0.0f }, { 580.0f, 0.0f, 260.0f }, { 0.0f, 90.0f, 0.0f } },
        { { -420.0f, 0.0f, 700.0f }, { 0.0f, 90.0f, 0.0f }, { -50.0f, 0.0f, 330.0f }, { 0.0f, 0.0f, 0.0f } },
        { { -345.0f, 0.0f, 575.0f }, { 0.0f, 0.0f, 0.0f }, { 150.0f, 0.0f, 330.0f }, { 0.0f, 0.0f, 0.0f } },
        { { -145.0f, 0.0f, 575.0f }, { 0.0f, 0.0f, 0.0f }, { 275.0f, 0.0f, 405.0f }, { 0.0f, 90.0f, 0.0f } },
        { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { -390.0f, 0.0f, 610.0f }, { 0.0f, 0.0f, 0.0f } },
        { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { -515.0f, 0.0f, 535.0f }, { 0.0f, 90.0f, 0.0f } },
        { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 460.0f, 0.0f, 750.0f }, { 0.0f, 90.0f, 0.0f } },
        { { 835.0f, 0.0f, 65.0f }, { 0.0f, 0.0f, 0.0f }, { 830.0f, 0.0f, -65.0f }, { 0.0f, 0.0f, 0.0f } },
        { { -419.0f, 0.0f, 825.0f }, { 0.0f, 0.0f, 0.0f }, { -455.0f, 0.0f, -535.0f }, { 0.0f, 0.0f, 0.0f } },
    };
    s16 spot[9];
    s16 i;
    s16 j;
    s16 pattern;
    s16 no;
    s32 spotNo;
    s16 turn;
    s16 side;
    float dist;
    float angle;
    float angleWall;

    lbl_1_bss_9C8.unk78 = pattern = frandmod(2);
    turn = frandmod(4);
    lbl_1_bss_9C8.unk7C = angle = 90.0f * turn;
    printf("pattern %d rot%d\n", pattern, (s16)angle);
    for (i = 0; i < turn; i++) {
        for (j = 0; j < M617_WALL_MAX; j++) {
            side = lbl_1_bss_398[j][pattern].side[2];
            lbl_1_bss_398[j][pattern].side[2] = lbl_1_bss_398[j][pattern].side[0];
            lbl_1_bss_398[j][pattern].side[0] = lbl_1_bss_398[j][pattern].side[3];
            lbl_1_bss_398[j][pattern].side[3] = lbl_1_bss_398[j][pattern].side[1];
            lbl_1_bss_398[j][pattern].side[1] = side;
        }
    }
    for (i = 0; i < 9; i++) {
        spot[i] = -1;
    }
    for (i = 0; i < 9; i++) {
        if (spotTbl[i][pattern * 2 + 1] != -1) {
            while (TRUE) {
                spotNo = spotTbl[i][pattern * 2 + 1] - spotTbl[i][pattern * 2] + 1;
                spotNo = spotTbl[i][pattern * 2] + frandmod(spotNo);
                for (j = 0; j < 9; j++) {
                    if ((s16)spotNo == spot[j]) {
                        break;
                    }
                }
                if (j >= 9) {
                    break;
                }
            }
        } else {
            spotNo = spotTbl[i][pattern * 2];
        }
        lbl_1_bss_9C8.stand[i].spotNo = spot[i] = spotNo;
    }
    for (i = 0; i < 9; i++) {
        printf("%d ", spot[i]);
    }
    printf("\n");
    for (i = 46, j = 0; i <= 54; i++, j++) {
        lbl_1_bss_E88[i].mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_118[44], HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelAttrSet(lbl_1_bss_E88[i].mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(lbl_1_bss_E88[i].mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelCameraSet(lbl_1_bss_E88[i].mdlId, HU3D_CAM0);
        Hu3DModelLayerSet(lbl_1_bss_E88[i].mdlId, 0);
        Hu3DModelShadowSet(lbl_1_bss_E88[i].mdlId);
        Hu3DModelShadowDispOn(lbl_1_bss_E88[i].mdlId);
        Hu3DModelAttrReset(lbl_1_bss_E88[i].mdlId, HU3D_MOTATTR_LOOP);
        Hu3DMotionTimeSet(lbl_1_bss_E88[i].mdlId, 0.0f);
        Hu3DMotionSpeedSet(lbl_1_bss_E88[i].mdlId, 0.0f);
        lbl_1_bss_E88[i].pos = posTbl[spot[j]][pattern];
        lbl_1_bss_E88[i].rot.x = 0.0f;
        lbl_1_bss_E88[i].rot.y = 0.0f;
        lbl_1_bss_E88[i].rot.z = 0.0f;
        lbl_1_bss_9C8.stand[j].mdlNo = i;
    }
    for (i = 55, no = 0; i <= 78; i++, no++) {
        lbl_1_bss_E88[i].mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_118[45], HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelAttrSet(lbl_1_bss_E88[i].mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelCameraSet(lbl_1_bss_E88[i].mdlId, HU3D_CAM0);
        Hu3DModelLayerSet(lbl_1_bss_E88[i].mdlId, 1);
        Hu3DModelAttrReset(lbl_1_bss_E88[i].mdlId, HU3D_MOTATTR_LOOP);
        Hu3DMotionTimeSet(lbl_1_bss_E88[i].mdlId, 0.0f);
        Hu3DMotionSpeedSet(lbl_1_bss_E88[i].mdlId, 0.0f);
        lbl_1_bss_E88[i].pos = wallTbl[no][pattern * 2];
        lbl_1_bss_E88[i].rot = wallTbl[no][pattern * 2 + 1];
        lbl_1_bss_E88[i].size = size[0];
        lbl_1_bss_E88[i].normal[0] = normal[0];
        lbl_1_bss_E88[i].normal[1] = normal[1];
        lbl_1_bss_E88[i].normal[2] = normal[2];
        lbl_1_bss_E88[i].normal[3] = normal[3];
    }
    for (i = 79; i <= 80; i++, no++) {
        lbl_1_bss_E88[i].mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_118[46], HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelAttrSet(lbl_1_bss_E88[i].mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelCameraSet(lbl_1_bss_E88[i].mdlId, HU3D_CAM0);
        Hu3DModelLayerSet(lbl_1_bss_E88[i].mdlId, 1);
        Hu3DModelAttrReset(lbl_1_bss_E88[i].mdlId, HU3D_MOTATTR_LOOP);
        Hu3DMotionTimeSet(lbl_1_bss_E88[i].mdlId, 0.0f);
        Hu3DMotionSpeedSet(lbl_1_bss_E88[i].mdlId, 0.0f);
        lbl_1_bss_E88[i].pos = wallTbl[no][pattern * 2];
        lbl_1_bss_E88[i].rot = wallTbl[no][pattern * 2 + 1];
    }
    for (i = 55; i <= 80; i++) {
        if (lbl_1_bss_E88[i].pos.x != 0.0f) {
            Hu3DModelAttrReset(lbl_1_bss_E88[i].mdlId, HU3D_ATTR_DISPOFF);
        }
    }
    for (i = 46; i <= 80; i++) {
        angleWall = 180.0 * (atan2(lbl_1_bss_E88[i].pos.x, lbl_1_bss_E88[i].pos.z) / M_PI);
        dist = sqrt((lbl_1_bss_E88[i].pos.x * lbl_1_bss_E88[i].pos.x) + (lbl_1_bss_E88[i].pos.z * lbl_1_bss_E88[i].pos.z));
        lbl_1_bss_E88[i].pos.x = dist * sin(M_PI * (angle + angleWall) / 180.0);
        lbl_1_bss_E88[i].pos.z = dist * cos(M_PI * (angle + angleWall) / 180.0);
        if ((s16)angle % 180) {
            lbl_1_bss_E88[i].rot.y = (lbl_1_bss_E88[i].rot.y >= 90.0f) ? 0.0f : 90.0f;
        }
    }
}

void fn_1_BA64(void)
{
    GXColor color = { 0xF7, 0x94, 0x1D, 0xFF };
    HuVecF cornerPos[4] = { { -740.0f, 0.0f, -740.0f }, { 740.0f, 0.0f, -740.0f }, { -740.0f, 0.0f, 740.0f }, { 740.0f, 0.0f, 740.0f } };
    HuVecF edgeTbl[4][2] = {
        { { -850.0f, 0.0f, -425.0f }, { -425.0f, 0.0f, -850.0f } },
        { { 850.0f, 0.0f, -425.0f }, { 425.0f, 0.0f, -850.0f } },
        { { -850.0f, 0.0f, 425.0f }, { -425.0f, 0.0f, 850.0f } },
        { { 850.0f, 0.0f, 425.0f }, { 425.0f, 0.0f, 850.0f } },
    };
    HuVecF box[2];
    HuVecF pos;
    HuVecF rot;
    HuVecF diff;
    HuVecF dir;
    M617_TORCH *torch;
    s16 j;
    s16 i;
    M617_MODEL *obj;
    M617_PLAYER *player;
    s16 no;
    HU3D_MODEL *model;
    float power;
    float dist;

    for (i = 0; i < M617_TORCH_MAX; i++) {
        lbl_1_bss_458[i].mdlId = -1;
    }
    pos.x = 0.0f;
    pos.y = 120.0f;
    pos.z = 100.0f;
    rot.x = -60.0f;
    rot.y = 0.0f;
    rot.z = 0.0f;
    dir.x = 0.0f;
    dir.y = -0.5f;
    dir.z = -0.5f;
    power = 0.6f;
    for (i = 0, no = 0; i < 2; i++, no++) {
        player = &lbl_1_bss_AB0[i];
        torch = &lbl_1_bss_458[no];
        torch->mdlId = lbl_1_bss_E88[i].mdlId;
        torch->mdlNo = i;
        torch->pos = pos;
        torch->unk24 = rot;
        torch->dir = dir;
        torch->color = color;
        torch->dist = pos.y;
        if (i == 0) {
            torch->power = 0.001f;
        } else {
            torch->power = power;
        }
        torch->powerSpeed = 0.005f;
        model = &Hu3DData[torch->mdlId];
        torch->lightId = Hu3DLLightCreateV(torch->mdlId, &torch->pos, &torch->dir, &torch->color);
        torch->lightNo = model->LLightId[torch->lightId];
        Hu3DLLightStaticSet(torch->mdlId, torch->lightId, 1);
        Hu3DLLightPointSet(torch->mdlId, torch->lightId, torch->dist, torch->power, 3);
        player->powerMax[0] = 0.56f;
        player->powerMin[0] = 0.52f;
        player->powerMax[1] = 0.56f;
        player->powerMin[1] = 0.52f;
        player->powerMax[2] = 0.42f;
        player->powerMin[2] = 0.38f;
        player->scaleMax[0] = 1.05f;
        player->scaleMin[0] = 0.95f;
        player->scaleMax[1] = 1.05f;
        player->scaleMin[1] = 0.95f;
        player->scaleMax[2] = 0.95f;
        player->scaleMin[2] = 0.85f;
        for (j = 0; j < 2; j++) {
            if (i != j) {
                fn_1_3BB8(lbl_1_bss_E88[j].mdlId, torch->lightNo);
            }
        }
        for (j = 3; j <= 18; j++) {
            fn_1_3BB8(lbl_1_bss_E88[j].mdlId, torch->lightNo);
        }
        for (j = 20; j <= 23; j++) {
            fn_1_3BB8(lbl_1_bss_E88[j].mdlId, torch->lightNo);
        }
        for (j = 46; j <= 54; j++) {
            fn_1_3BB8(lbl_1_bss_E88[j].mdlId, torch->lightNo);
        }
        for (j = 92; j <= 93; j++) {
            fn_1_3BB8(lbl_1_bss_E88[j].mdlId, torch->lightNo);
        }
    }
    pos.x = 0.0f;
    pos.y = 100.0f;
    pos.z = 0.0f;
    rot.x = 90.0f;
    rot.y = 0.0f;
    rot.z = 0.0f;
    dir.x = 0.0f;
    dir.y = -0.5f;
    dir.z = -0.5f;
    power = 0.5f;
    for (i = 46, no = 2; i <= 54; i++, no++) {
        torch = &lbl_1_bss_458[no];
        torch->mdlId = lbl_1_bss_E88[i].mdlId;
        torch->mdlNo = i;
        torch->pos = pos;
        torch->ofs.z = 0.0f;
        torch->unk24 = rot;
        torch->dir = dir;
        torch->color = color;
        torch->dist = pos.y;
        torch->power = power;
        torch->powerSpeed = 0.005f;
        model = &Hu3DData[torch->mdlId];
        torch->lightId = Hu3DLLightCreateV(torch->mdlId, &torch->pos, &torch->dir, &torch->color);
        torch->lightNo = model->LLightId[torch->lightId];
        Hu3DLLightStaticSet(torch->mdlId, torch->lightId, 1);
        Hu3DLLightPointSet(torch->mdlId, torch->lightId, torch->dist, torch->power, 3);
    }
    pos.x = 0.0f;
    pos.y = 100.0f;
    pos.z = 0.0f;
    rot.x = 90.0f;
    rot.y = 0.0f;
    rot.z = 0.0f;
    dir.x = 0.0f;
    dir.y = -0.5f;
    dir.z = -0.5f;
    power = 0.4f;
    for (i = 20, j = 0, no = 11; i <= 23; i++, j++, no++) {
        torch = &lbl_1_bss_458[no];
        torch->mdlId = lbl_1_bss_E88[i].mdlId;
        torch->mdlNo = i;
        torch->pos = pos;
        torch->ofs = cornerPos[j];
        torch->unk24 = rot;
        torch->dir = dir;
        torch->color = color;
        torch->dist = pos.y;
        torch->power = power;
        torch->powerSpeed = 0.005f;
        model = &Hu3DData[torch->mdlId];
        torch->lightId = Hu3DLLightCreateV(torch->mdlId, &torch->pos, &torch->dir, &torch->color);
        torch->lightNo = model->LLightId[torch->lightId];
        Hu3DLLightStaticSet(torch->mdlId, torch->lightId, 1);
        Hu3DLLightPointSet(torch->mdlId, torch->lightId, torch->dist, torch->power, 3);
    }
    fn_1_7048();
    for (i = 3; i <= 18; i++) {
        obj = &lbl_1_bss_E88[i];
        for (j = 46, no = 0; j <= 54; j++, no++) {
            diff.x = lbl_1_bss_E88[j].pos.x - obj->unk14.x;
            diff.z = lbl_1_bss_E88[j].pos.z - obj->unk14.z;
            dist = sqrt((diff.x * diff.x) + (diff.z * diff.z));
            if (dist < 500.0f) {
                torch = &lbl_1_bss_458[j - 44];
                fn_1_3BB8(obj->mdlId, torch->lightNo);
            }
        }
        for (j = 0; j < 4; j++) {
            diff.x = cornerPos[j].x - obj->unk14.x;
            diff.z = cornerPos[j].z - obj->unk14.z;
            dist = sqrt((diff.x * diff.x) + (diff.z * diff.z));
            if (dist < 500.0f) {
                torch = &lbl_1_bss_458[j + 11];
                fn_1_3BB8(obj->mdlId, torch->lightNo);
            }
        }
    }
    for (i = 55; i <= 80; i++) {
        obj = &lbl_1_bss_E88[i];
        for (j = 0; j <= 1; j++) {
            torch = &lbl_1_bss_458[j];
            fn_1_3BB8(obj->mdlId, torch->lightNo);
        }
        for (j = 46; j <= 54; j++) {
            diff.x = lbl_1_bss_E88[j].pos.x - obj->pos.x;
            diff.z = lbl_1_bss_E88[j].pos.z - obj->pos.z;
            dist = sqrt((diff.x * diff.x) + (diff.z * diff.z));
            if (dist < 300.0f) {
                torch = &lbl_1_bss_458[j - 44];
                fn_1_3BB8(obj->mdlId, torch->lightNo);
            }
        }
    }
    for (i = 0; i < 4; i++) {
        for (j = 46, no = 0; j <= 54; j++, no++) {
            obj = &lbl_1_bss_E88[j];
            torch = &lbl_1_bss_458[no + 2];
            box[0].x = edgeTbl[i][0].x - 300.0f;
            box[1].x = 300.0f + edgeTbl[i][0].x;
            box[0].z = edgeTbl[i][0].z - 400.0f;
            box[1].z = 400.0f + edgeTbl[i][0].z;
            if (box[0].x < obj->pos.x && box[1].x > obj->pos.x && box[0].z < obj->pos.z && box[1].z > obj->pos.z) {
                fn_1_3BB8(lbl_1_bss_E88[i + 20].mdlId, torch->lightNo);
            }
            box[0].x = edgeTbl[i][1].x - 400.0f;
            box[1].x = 400.0f + edgeTbl[i][1].x;
            box[0].z = edgeTbl[i][1].z - 300.0f;
            box[1].z = 300.0f + edgeTbl[i][1].z;
            if (box[0].x < obj->pos.x && box[1].x > obj->pos.x && box[0].z < obj->pos.z && box[1].z > obj->pos.z) {
                fn_1_3BB8(lbl_1_bss_E88[i + 20].mdlId, torch->lightNo);
            }
        }
    }
}

s32 fn_1_CCB4(void)
{
    M617_PLAYER *player;
    M617_MODEL *fire;
    M617_MOTION *motion;
    M617_TORCH *torch;
    s32 result;
    s16 count;
    float speed;

    player = &lbl_1_bss_AB0[0];
    fire = &lbl_1_bss_E88[81];
    motion = &lbl_1_bss_DC0[0];
    torch = &lbl_1_bss_458[0];
    result = 0;
    count = 0;
    switch (lbl_1_bss_9C8.unk08) {
        case 0:
            fn_1_535C();
            if (lbl_1_bss_9C8.unk0A++ > 100) {
                motion->curNo = -1;
                motion->curAttr = -1;
                motion->no = 6;
                motion->speed = 1.0f;
                motion->time = 0.0f;
                motion->attr = 0;
                motion->attrReset = HU3D_MOTATTR_LOOP;
                lbl_1_bss_9C8.unk0A = 0;
                lbl_1_bss_9C8.unk08++;
            }
            break;
        case 1:
            if (motion->time >= 14.0f) {
                motion->speed = 0.0f;
                lbl_1_bss_9C8.unk08++;
            }
            break;
        case 2:
            if (lbl_1_bss_9C8.unk0A++ >= 20) {
                torch->onF = 1;
                fire->mode = 1;
                omVibrate(lbl_1_bss_AB0[0].playerNo, 12, 7, 3);
                omVibrate(lbl_1_bss_AB0[1].playerNo, 12, 7, 3);
                fn_1_54B8(0, 5, NULL);
                lbl_1_bss_9C8.unk0A = 0;
                lbl_1_bss_9C8.unk08++;
            }
            break;
        case 3:
            if ((player->unkC4 += 0.05f) >= 0.5f) {
                player->unkC4 = 0.5f;
            }
            Hu3DModelAmbSet(lbl_1_bss_E88[0].mdlId, player->unkC4, player->unkC4, player->unkC4);
            if (lbl_1_bss_9C8.unk0A++ >= 30) {
                motion->speed = 1.0f;
                lbl_1_bss_9C8.unk0A = 0;
                lbl_1_bss_9C8.unk08++;
            }
            break;
        case 4:
            if (motion->time >= 32.9f) {
                motion->no = motion->curNo = 3;
                motion->shiftMode = 1;
                motion->shiftNo = 4;
                motion->shiftStart = 0.0f;
                motion->shiftEnd = 10.0f;
                motion->shiftAttr = HU3D_MOTATTR_LOOP;
                motion->attrReset = 0;
                lbl_1_bss_9C8.unk08++;
            }
            break;
        case 5:
            speed = 60.0f;
            fn_1_2E94(&Center.x, speed, -737.0f, 0.0f);
            fn_1_2E94(&Center.y, speed, 456.0f, 181.0f);
            fn_1_2E94(&Center.z, speed, 55.0f, 55.0f);
            fn_1_2E94(&CRot.x, speed, -24.0f, -35.0f);
            fn_1_2E94(&CRot.y, speed, 0.0f, 0.0f);
            fn_1_2E94(&CRot.z, speed, 0.0f, 0.0f);
            fn_1_2E94(&CZoom, speed, 197.0f, 4590.0f);
            speed = 30.0f;
            count = fn_1_2E94(&player->rot.y, speed, -135.0f, 45.0f);
            lbl_1_bss_9BC.player[0]->actor->rotY = player->rot.y;
            if (count == 0) {
                player->comPos.x = -650.0f;
                player->comPos.y = 0.0f;
                player->comPos.z = -650.0f;
                player->comRadius = 7.1f;
                player->comSpeed = 5.0f;
                fn_1_16990(player, 0);
                lbl_1_bss_9C8.unk08++;
            }
            break;
        case 6:
            speed = 60.0f;
            count += fn_1_2E94(&Center.x, speed, -737.0f, 0.0f);
            count += fn_1_2E94(&Center.y, speed, 456.0f, 181.0f);
            count += fn_1_2E94(&Center.z, speed, 55.0f, 55.0f);
            count += fn_1_2E94(&CRot.x, speed, -24.0f, -35.0f);
            count += fn_1_2E94(&CRot.y, speed, 0.0f, 0.0f);
            count += fn_1_2E94(&CRot.z, speed, 0.0f, 0.0f);
            count += fn_1_2E94(&CZoom, speed, 197.0f, 4590.0f);
            if (count == 0) {
                lbl_1_bss_9C8.unk08++;
            }
            fn_1_16990(player, 0);
            break;
        case 7:
            count = fn_1_16990(player, 1);
            if (count != 0) {
                lbl_1_bss_9C8.unk08++;
                result = 1;
            }
            break;
        case 8:
            result = 1;
            break;
    }
    return result;
}
