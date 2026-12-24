#define _MATH_H
#include "REL/m660dll/m660.h"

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

s32 lbl_1_data_480[36] = {
    DATANUM(DATA_m660, 0x00), DATANUM(DATA_m660, 0x01), DATANUM(DATA_m660, 0x02), DATANUM(DATA_m660, 0x03), DATANUM(DATA_m660, 0x04), DATANUM(DATA_m660, 0x05),
    DATANUM(DATA_m660, 0x06), DATANUM(DATA_m660, 0x07), DATANUM(DATA_m660, 0x08), DATANUM(DATA_m660, 0x09), DATANUM(DATA_m660, 0x0A), DATANUM(DATA_m660, 0x0B),
    DATANUM(DATA_m660, 0x0C), DATANUM(DATA_m660, 0x0D), DATANUM(DATA_m660, 0x0E), DATANUM(DATA_m660, 0x0F), DATANUM(DATA_m660, 0x10), DATANUM(DATA_m660, 0x11),
    DATANUM(DATA_m660, 0x12), DATANUM(DATA_m660, 0x13), DATANUM(DATA_m660, 0x14), DATANUM(DATA_m660, 0x15), DATANUM(DATA_m660, 0x16), DATANUM(DATA_m660, 0x17),
    DATANUM(DATA_m660, 0x18), DATANUM(DATA_m660, 0x19), DATANUM(DATA_m660, 0x1A), DATANUM(DATA_m660, 0x1B), DATANUM(DATA_m660, 0x1C), DATANUM(DATA_m660, 0x1D),
    DATANUM(DATA_m660, 0x1E), DATANUM(DATA_m660, 0x1F), DATANUM(DATA_m660, 0x20), DATANUM(DATA_m660, 0x21), DATANUM(DATA_m660, 0x22), DATANUM(DATA_m660, 0x23),
};

s32 fn_1_A3E4(void)
{
    MGACTOR_PARAM param;
    s32 i;

    for (i = 0; i < 10; i++) {
        lbl_1_bss_1F4.unk88[i] = -1;
    }
    lbl_1_bss_1F4.unk9C = -1;
    lbl_1_bss_1F4.unk7C = 300.0f;
    lbl_1_bss_1F4.unk80 = 1.0f;
    lbl_1_bss_0[0].side[0] = -1;
    lbl_1_bss_0[1].side[1] = -1;
    lbl_1_bss_0[2].side[0] = -1;
    lbl_1_bss_0[4].side[2] = -1;
    lbl_1_bss_0[6].side[3] = -1;
    lbl_1_bss_0[7].side[0] = -1;
    lbl_1_bss_0[8].side[1] = -1;
    lbl_1_bss_0[9].side[2] = -1;
    lbl_1_bss_0[12].side[1] = -1;
    fn_1_3D0();
    fn_1_3CCC();
    fn_1_AA2C();
    fn_1_B050();
    fn_1_B9D4();
    lbl_1_bss_60C[2].mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_480[0], HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelAttrSet(lbl_1_bss_60C[2].mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelCameraSet(lbl_1_bss_60C[2].mdlId, HU3D_CAM0);
    Hu3DModelLayerSet(lbl_1_bss_60C[2].mdlId, 0);
    lbl_1_bss_60C[2].pos.x = 0.0f;
    lbl_1_bss_60C[2].pos.y = 0.0f;
    lbl_1_bss_60C[2].pos.z = 0.0f;
    lbl_1_bss_60C[2].rot.x = 0.0f;
    lbl_1_bss_60C[2].rot.y = 0.0f;
    lbl_1_bss_60C[2].rot.z = 0.0f;
    lbl_1_bss_1E8.colMdlId = lbl_1_bss_60C[2].mdlId;
    MgActorColMapInit(&lbl_1_bss_1E8.colMdlId, 1, 10);
    param.height = 150.0f;
    param.radius = 50.0f;
    param.type = 0;
    param.attr = 0;
    param.narrowHook = fn_1_90A8;
    param.correctHookParam = 0;
    param.correctHook = fn_1_9128;
    for (i = 0; i < 2; i++) {
        param.param = i;
        lbl_1_bss_1E8.player[i] = MgPlayerCreate(lbl_1_bss_2DC[i].playerNo, &param, 2, HU3D_CAM0,
            ~(MGPLAYER_ACTFLAG_JUMP | MGPLAYER_ACTFLAG_PUNCH | MGPLAYER_ACTFLAG_KICK | MGPLAYER_ACTFLAG_HIPDROP | MGPLAYER_ACTFLAG_STUN), NULL);
        lbl_1_bss_60C[i].mdlId = lbl_1_bss_1E8.player[i]->actor->mdlId;
        lbl_1_bss_1E8.player[i]->actor->pos.x = lbl_1_bss_2DC[i].pos.x;
        lbl_1_bss_1E8.player[i]->actor->pos.y = lbl_1_bss_2DC[i].pos.y;
        lbl_1_bss_1E8.player[i]->actor->pos.z = lbl_1_bss_2DC[i].pos.z;
        lbl_1_bss_1E8.player[i]->actor->rotY = lbl_1_bss_2DC[i].rot.y;
        Hu3DModelShadowSet(lbl_1_bss_60C[i].mdlId);
        Hu3DModelShadowDispOn(lbl_1_bss_1E8.player[i]->actor->mdlId);
        Hu3DModelLayerSet(lbl_1_bss_1E8.player[i]->actor->mdlId, 1);
        Hu3DMotionTimeSet(lbl_1_bss_60C[i].mdlId, 20.0f);
        CharModelStepSet(lbl_1_bss_2DC[i].charNo, 0);
        lbl_1_bss_2DC[i].unk58 = 1;
        lbl_1_bss_2DC[i].unk31 = 1;
        lbl_1_bss_2DC[i].unk1B = 1;
        lbl_1_bss_2DC[i].hitNo[1] = lbl_1_bss_2DC[i].hitNo[0] = -1;
        lbl_1_bss_2DC[i].hitSide[1] = lbl_1_bss_2DC[i].hitSide[0] = -1;
    }
    CharEffectLayerSet(2);
    fn_1_2B34();
    fn_1_EB8();
    CharMotionUpdateSet(lbl_1_bss_2DC[0].charNo, DATANUM(DATA_mariomot, 0x22), 0);
    CharMotionUpdateSet(lbl_1_bss_2DC[1].charNo, DATANUM(DATA_mariomot, 0x22), 0);
    fn_1_C594();
    fn_1_E6F4();
    lbl_1_bss_1F4.timer = fn_1_2FA0(0, 30, 0, 288.0f, 64.0f);
    return 0;
}

s32 fn_1_A9B0(void)
{
    s32 result;

    result = 0;
    result = fn_1_C754();
    fn_1_71C();
    fn_1_2B34();
    fn_1_24C4();
    return result;
}

s32 fn_1_A9F0(void)
{
    s32 result;

    result = 0;
    fn_1_C754();
    fn_1_71C();
    fn_1_2B34();
    fn_1_24C4();
    return result;
}

void fn_1_AA2C(void)
{
    HuVecF pos[16] = {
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
    s16 fileNo;
    s16 no;

    for (i = 3, fileNo = 1, no = 0; i <= 21; i++, fileNo++, no++) {
        lbl_1_bss_60C[i].mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_480[fileNo], HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelAttrSet(lbl_1_bss_60C[i].mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(lbl_1_bss_60C[i].mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelCameraSet(lbl_1_bss_60C[i].mdlId, HU3D_CAM0);
        Hu3DModelLayerSet(lbl_1_bss_60C[i].mdlId, 0);
        if (i == 14 || i == 15 || i == 16 || i == 17) {
            Hu3DModelLayerSet(lbl_1_bss_60C[i].mdlId, 7);
        }
        if (i == 3) {
            Hu3DModelShadowMapSet(lbl_1_bss_60C[i].mdlId);
            lbl_1_bss_60C[i].unk14.x = pos[no].x;
            lbl_1_bss_60C[i].unk14.y = pos[no].y;
            lbl_1_bss_60C[i].unk14.z = pos[no].z;
        }
        Hu3DMotionTimeSet(lbl_1_bss_60C[i].mdlId, 0.0f);
        if (i == 18 || i == 19 || i == 21) {
            Hu3DModelAttrSet(lbl_1_bss_60C[i].mdlId, HU3D_MOTATTR_LOOP);
            Hu3DMotionSpeedSet(lbl_1_bss_60C[i].mdlId, 1.0f);
            if (i == 21) {
                Hu3DMotionTimeSet(lbl_1_bss_60C[i].mdlId, 1100.0f);
            }
        } else {
            Hu3DModelAttrReset(lbl_1_bss_60C[i].mdlId, HU3D_MOTATTR_LOOP);
            Hu3DMotionSpeedSet(lbl_1_bss_60C[i].mdlId, 0.0f);
        }
        lbl_1_bss_60C[i].pos.x = 0.0f;
        lbl_1_bss_60C[i].pos.y = 0.0f;
        lbl_1_bss_60C[i].pos.z = 0.0f;
        lbl_1_bss_60C[i].rot.x = 0.0f;
        lbl_1_bss_60C[i].rot.y = 0.0f;
        lbl_1_bss_60C[i].rot.z = 0.0f;
    }
    for (i = 22, fileNo = 20; i <= 30; i++, fileNo++) {
        lbl_1_bss_60C[i].mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_480[fileNo], HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelAttrSet(lbl_1_bss_60C[i].mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelCameraSet(lbl_1_bss_60C[i].mdlId, HU3D_CAM0);
        Hu3DModelLayerSet(lbl_1_bss_60C[i].mdlId, 0);
        Hu3DMotionTimeSet(lbl_1_bss_60C[i].mdlId, 0.0f);
        Hu3DModelAttrReset(lbl_1_bss_60C[i].mdlId, HU3D_MOTATTR_LOOP);
        Hu3DMotionSpeedSet(lbl_1_bss_60C[i].mdlId, 0.0f);
        if (i == 22) {
            Hu3DModelShadowMapSet(lbl_1_bss_60C[i].mdlId);
        }
        lbl_1_bss_60C[i].pos.x = 0.0f;
        lbl_1_bss_60C[i].pos.y = 0.0f;
        lbl_1_bss_60C[i].pos.z = 0.0f;
        lbl_1_bss_60C[i].rot.x = 0.0f;
        lbl_1_bss_60C[i].rot.y = 0.0f;
        lbl_1_bss_60C[i].rot.z = 0.0f;
    }
}

void fn_1_B050(void)
{
    HuVecF place[M660_WALL_MAX][2] = {
        { { -625.0f, 0.0f, -350.0f }, { 0.0f, 90.0f, 0.0f } },
        { { -625.0f, 0.0f, -150.0f }, { 0.0f, 90.0f, 0.0f } },
        { { -125.0f, 0.0f, -750.0f }, { 0.0f, 90.0f, 0.0f } },
        { { -50.0f, 0.0f, -625.0f }, { 0.0f, 0.0f, 0.0f } },
        { { 200.0f, 0.0f, -325.0f }, { 0.0f, 0.0f, 0.0f } },
        { { 325.0f, 0.0f, -250.0f }, { 0.0f, 90.0f, 0.0f } },
        { { 750.0f, 0.0f, -25.0f }, { 0.0f, 0.0f, 0.0f } },
        { { 625.0f, 0.0f, 50.0f }, { 0.0f, 90.0f, 0.0f } },
        { { 625.0f, 0.0f, 250.0f }, { 0.0f, 90.0f, 0.0f } },
        { { -450.0f, 0.0f, 325.0f }, { 0.0f, 0.0f, 0.0f } },
        { { -325.0f, 0.0f, 250.0f }, { 0.0f, 90.0f, 0.0f } },
        { { -425.0f, 0.0f, 750.0f }, { 0.0f, 90.0f, 0.0f } },
        { { 375.0f, 0.0f, 750.0f }, { 0.0f, 90.0f, 0.0f } },
        { { 300.0f, 0.0f, 625.0f }, { 0.0f, 0.0f, 0.0f } },
    };
    HuVecF size[3] = { { 100.0f, 0.0f, 25.0f }, { 125.0f, 0.0f, 25.0f }, { 150.0f, 0.0f, 25.0f } };
    HuVecF normal[4] = { { 0.0f, 0.0f, 1.0f }, { 0.0f, 0.0f, -1.0f }, { 1.0f, 0.0f, 0.0f }, { -1.0f, 0.0f, 0.0f } };
    s16 i;
    s16 j;
    s16 no;
    s16 turn;
    s8 side;
    float dist;
    float angle;
    float angleWall;

    turn = frandmod(4);
    angle = 90.0f * turn;
    lbl_1_bss_1F4.unk78 = angle;
    for (i = 0; i < turn; i++) {
        for (j = 0; j < M660_WALL_MAX; j++) {
            side = lbl_1_bss_0[j].side[2];
            lbl_1_bss_0[j].side[2] = lbl_1_bss_0[j].side[0];
            lbl_1_bss_0[j].side[0] = lbl_1_bss_0[j].side[3];
            lbl_1_bss_0[j].side[3] = lbl_1_bss_0[j].side[1];
            lbl_1_bss_0[j].side[1] = side;
        }
    }
    for (i = 31, no = 0; i < 45; i++, no++) {
        lbl_1_bss_60C[i].mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_480[30], HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelAttrSet(lbl_1_bss_60C[i].mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(lbl_1_bss_60C[i].mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelCameraSet(lbl_1_bss_60C[i].mdlId, HU3D_CAM0);
        Hu3DModelLayerSet(lbl_1_bss_60C[i].mdlId, 0);
        Hu3DModelAttrReset(lbl_1_bss_60C[i].mdlId, HU3D_MOTATTR_LOOP);
        Hu3DMotionTimeSet(lbl_1_bss_60C[i].mdlId, 0.0f);
        Hu3DMotionSpeedSet(lbl_1_bss_60C[i].mdlId, 0.0f);
        Hu3DModelShadowMapSet(lbl_1_bss_60C[i].mdlId);
        lbl_1_bss_60C[i].pos.x = place[no][0].x;
        lbl_1_bss_60C[i].pos.y = place[no][0].y;
        lbl_1_bss_60C[i].pos.z = place[no][0].z;
        lbl_1_bss_60C[i].rot.x = place[no][1].x;
        lbl_1_bss_60C[i].rot.y = place[no][1].y;
        lbl_1_bss_60C[i].rot.z = place[no][1].z;
        lbl_1_bss_60C[i].size = size[0];
        lbl_1_bss_60C[i].normal[0] = normal[0];
        lbl_1_bss_60C[i].normal[1] = normal[1];
        lbl_1_bss_60C[i].normal[2] = normal[2];
        lbl_1_bss_60C[i].normal[3] = normal[3];
    }
    for (i = 31; i < 45; i++) {
        angleWall = 180.0 * (atan2(lbl_1_bss_60C[i].pos.x, lbl_1_bss_60C[i].pos.z) / M_PI);
        dist = sqrt((lbl_1_bss_60C[i].pos.x * lbl_1_bss_60C[i].pos.x) + (lbl_1_bss_60C[i].pos.z * lbl_1_bss_60C[i].pos.z));
        lbl_1_bss_60C[i].pos.x = dist * sin((M_PI * (angle + angleWall)) / 180.0);
        lbl_1_bss_60C[i].pos.z = dist * cos((M_PI * (angle + angleWall)) / 180.0);
        if ((s16)angle % 180 != 0) {
            lbl_1_bss_60C[i].rot.y = (lbl_1_bss_60C[i].rot.y >= 90.0f) ? 0.0f : 90.0f;
        }
        lbl_1_bss_60C[i].size.x = (lbl_1_bss_60C[i].rot.y >= 89.0f) ? size[0].z : size[0].x;
        lbl_1_bss_60C[i].size.z = (lbl_1_bss_60C[i].rot.y >= 89.0f) ? size[0].x : size[0].z;
    }
}

void fn_1_B9D4(void)
{
    HuVecF scale[9] = {
        { 0.3f, 0.3f, 0.3f },
        { 0.3f, 0.3f, 0.3f },
        { 0.3f, 0.3f, 0.3f },
        { 0.3f, 0.3f, 0.3f },
        { 0.3f, 0.3f, 0.3f },
        { 0.6f, 0.6f, 0.6f },
        { 0.6f, 0.6f, 0.6f },
        { 0.6f, 0.6f, 0.6f },
        { 1.0f, 1.0f, 1.0f },
    };
    float size[9] = { 150.0f, 150.0f, 150.0f, 150.0f, 150.0f, 280.0f, 280.0f, 280.0f, 460.0f };
    s16 i;
    s16 no;

    for (i = 45, no = 0; i <= 53; i++, no++) {
        lbl_1_bss_60C[i].mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_480[31], HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelAttrSet(lbl_1_bss_60C[i].mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelCameraSet(lbl_1_bss_60C[i].mdlId, HU3D_CAM0);
        Hu3DModelLayerSet(lbl_1_bss_60C[i].mdlId, 0);
        Hu3DModelScaleSet(lbl_1_bss_60C[i].mdlId, scale[no].x, scale[no].y, scale[no].z);
        Hu3DModelAttrReset(lbl_1_bss_60C[i].mdlId, HU3D_MOTATTR_LOOP);
        Hu3DMotionTimeSet(lbl_1_bss_60C[i].mdlId, 0.0f);
        Hu3DMotionSpeedSet(lbl_1_bss_60C[i].mdlId, 0.0f);
        lbl_1_bss_60C[i].pos.x = 0.0f;
        lbl_1_bss_60C[i].pos.y = 0.0f;
        lbl_1_bss_60C[i].pos.z = 0.0f;
        lbl_1_bss_60C[i].rot.x = 0.0f;
        lbl_1_bss_60C[i].rot.y = 0.0f;
        lbl_1_bss_60C[i].rot.z = 0.0f;
        lbl_1_bss_60C[i].size.x = size[no];
        lbl_1_bss_80[no].mdlB = no + 54;
        lbl_1_bss_80[no].mdlC = no + 63;
    }
    for (i = 54, no = 0; i <= 62; i++, no++) {
        lbl_1_bss_60C[i].mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_480[32], HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelAttrSet(lbl_1_bss_60C[i].mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelCameraSet(lbl_1_bss_60C[i].mdlId, HU3D_CAM0);
        Hu3DModelLayerSet(lbl_1_bss_60C[i].mdlId, 7);
        Hu3DModelScaleSet(lbl_1_bss_60C[i].mdlId, scale[no].x, scale[no].y, scale[no].z);
        Hu3DModelAttrReset(lbl_1_bss_60C[i].mdlId, HU3D_MOTATTR_LOOP);
        Hu3DMotionTimeSet(lbl_1_bss_60C[i].mdlId, 0.0f);
        Hu3DMotionSpeedSet(lbl_1_bss_60C[i].mdlId, 0.0f);
        lbl_1_bss_60C[i].pos.x = 0.0f;
        lbl_1_bss_60C[i].pos.y = no / 10.0f;
        lbl_1_bss_60C[i].pos.z = 0.0f;
        lbl_1_bss_60C[i].rot.x = 0.0f;
        lbl_1_bss_60C[i].rot.y = 0.0f;
        lbl_1_bss_60C[i].rot.z = 0.0f;
    }
    for (i = 63, no = 0; i <= 71; i++, no++) {
        lbl_1_bss_60C[i].mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_480[31], HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelAttrSet(lbl_1_bss_60C[i].mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelCameraSet(lbl_1_bss_60C[i].mdlId, HU3D_CAM0);
        Hu3DModelLayerSet(lbl_1_bss_60C[i].mdlId, 0);
        Hu3DModelScaleSet(lbl_1_bss_60C[i].mdlId, scale[no].x, 1.0f, scale[no].z);
        Hu3DModelAttrReset(lbl_1_bss_60C[i].mdlId, HU3D_MOTATTR_LOOP);
        Hu3DMotionTimeSet(lbl_1_bss_60C[i].mdlId, 0.0f);
        Hu3DMotionSpeedSet(lbl_1_bss_60C[i].mdlId, 0.0f);
        Hu3DModelAttrSet(lbl_1_bss_60C[i].mdlId, 8);
        Hu3DModelShadowSet(lbl_1_bss_60C[i].mdlId);
        Hu3DModelShadowDispOn(lbl_1_bss_60C[i].mdlId);
        lbl_1_bss_60C[i].size.x = size[no];
        lbl_1_bss_60C[i].pos.x = 0.0f;
        lbl_1_bss_60C[i].pos.y = -440.0f;
        lbl_1_bss_60C[i].pos.z = 0.0f;
        lbl_1_bss_60C[i].rot.x = 0.0f;
        lbl_1_bss_60C[i].rot.y = 0.0f;
        lbl_1_bss_60C[i].rot.z = 0.0f;
    }
    Hu3DModelLayerSet(lbl_1_bss_60C[45].mdlId, 3);
    Hu3DModelLayerSet(lbl_1_bss_60C[46].mdlId, 4);
    Hu3DModelLayerSet(lbl_1_bss_60C[47].mdlId, 5);
    Hu3DModelLayerSet(lbl_1_bss_60C[48].mdlId, 6);
    Hu3DModelLayerSet(lbl_1_bss_60C[49].mdlId, 7);
    Hu3DModelLayerSet(lbl_1_bss_60C[50].mdlId, 3);
    Hu3DModelLayerSet(lbl_1_bss_60C[51].mdlId, 4);
    Hu3DModelLayerSet(lbl_1_bss_60C[52].mdlId, 5);
    Hu3DModelLayerSet(lbl_1_bss_60C[53].mdlId, 3);
    for (i = 72, no = 33; i <= 74; i++, no++) {
        lbl_1_bss_60C[i].mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_480[no], HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelAttrSet(lbl_1_bss_60C[i].mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelCameraSet(lbl_1_bss_60C[i].mdlId, HU3D_CAM0);
        Hu3DModelLayerSet(lbl_1_bss_60C[i].mdlId, 1);
        Hu3DModelAttrReset(lbl_1_bss_60C[i].mdlId, HU3D_MOTATTR_LOOP);
        Hu3DMotionTimeSet(lbl_1_bss_60C[i].mdlId, 0.0f);
        Hu3DMotionSpeedSet(lbl_1_bss_60C[i].mdlId, 0.0f);
        Hu3DModelShadowSet(lbl_1_bss_60C[i].mdlId);
        Hu3DModelShadowDispOn(lbl_1_bss_60C[i].mdlId);
        lbl_1_bss_60C[i].pos.x = 0.0f;
        lbl_1_bss_60C[i].pos.y = 100.0f;
        lbl_1_bss_60C[i].pos.z = 0.0f;
        lbl_1_bss_60C[i].rot.x = 0.0f;
        lbl_1_bss_60C[i].rot.y = 0.0f;
        lbl_1_bss_60C[i].rot.z = 0.0f;
    }
}

void fn_1_C594(void)
{
    s16 i;
    M660_POINTLIGHT *light = &lbl_1_bss_38;
    HU3D_MODEL *model;

    light->mdlId = lbl_1_bss_60C[3].mdlId;
    light->unk08 = 0;
    light->pos.x = 0.0f;
    light->pos.y = 573.0f;
    light->pos.z = 0.0f;
    light->rot.x = -60.0f;
    light->rot.y = 0.0f;
    light->rot.z = 0.0f;
    light->dir.x = 0.0f;
    light->dir.y = -0.5f;
    light->dir.z = -0.5f;
    light->color.r = 153;
    light->color.g = 153;
    light->color.b = 112;
    light->color.a = 255;
    light->dist = light->pos.y;
    light->unk44 = 1.0f;
    model = &Hu3DData[light->mdlId];
    light->id = Hu3DLLightCreateV(light->mdlId, &light->pos, &light->dir, &light->color);
    light->lightId = model->LLightId[light->id];
    Hu3DLLightStaticSet(light->mdlId, light->id, TRUE);
    Hu3DLLightPointSet(light->mdlId, light->id, light->dist, light->unk44, GX_DA_STEEP);
    for (i = 0; i < 75; i++) {
        fn_1_3AA4(lbl_1_bss_60C[i].mdlId, light->lightId);
    }
}

s16 fn_1_C754(void)
{
    s16 i;
    s16 result = 0;
    s16 done = 0;
    HuVecF posTbl[2] = { { -788.0f, 60.0f, -788.0f }, { 788.0f, 60.0f, -788.0f } };
    M660_MODEL *model[3];
    float speed;
    float time;

    model[0] = &lbl_1_bss_60C[45];
    model[1] = &lbl_1_bss_60C[54];
    model[2] = &lbl_1_bss_60C[63];
    speed = 15.0f;
    fn_1_4004(&posTbl[0]);
    fn_1_4004(&posTbl[1]);
    switch (lbl_1_bss_1F4.unk08) {
        case 0:
            for (i = 0; i < 2; i++) {
                lbl_1_bss_544[i].curNo = lbl_1_bss_544[i].curAttr = -1;
                lbl_1_bss_544[i].no = 4;
                lbl_1_bss_544[i].speed = 1.0f;
                lbl_1_bss_544[i].time = fn_1_3C54(110.0f);
                lbl_1_bss_544[i].attr = HU3D_MOTATTR_LOOP;
                lbl_1_bss_544[i].attrReset = 0;
            }
            for (i = 0; i < 3; i++) {
                Hu3DModelAttrReset(model[i]->mdlId, HU3D_ATTR_DISPOFF);
                model[i]->pos.x = 0.0f;
                model[i]->pos.y = 0.0f;
                model[i]->pos.z = -850.0f;
                model[i]->rot.x = 0.0f;
                model[i]->rot.y = 0.0f;
                model[i]->rot.z = 0.0f;
            }
            fn_1_6678();
            lbl_1_bss_1F4.unk08++;
        case 1:
            if (lbl_1_bss_1F4.unk0A++ > 140) {
                for (i = 0; i < 2; i++) {
                    M660_MOTSET(i, 5, 0.0f, 5.0f, 0, HU3D_MOTATTR_LOOP);
                }
                model[0]->pos.y = 250.0f;
                model[1]->pos.y = 250.0f;
                model[2]->pos.y = -440.0f;
                lbl_1_bss_1F4.unk0A = 0;
                lbl_1_bss_1F4.unk08++;
            }
            break;
        case 2:
            model[0]->pos.z += speed;
            model[1]->pos.z += speed;
            model[2]->pos.z = model[1]->pos.z + model[1]->pos.z / 10.0f;
            fn_1_42E0(model[0], 0);
            if (lbl_1_bss_544[0].endF != 0) {
                lbl_1_bss_2DC[0].comPos.x = -350.0f;
                lbl_1_bss_2DC[1].comPos.x = 350.0f;
                for (i = 0; i < 2; i++) {
                    lbl_1_bss_2DC[i].comPos.z = 0.0f;
                    lbl_1_bss_2DC[i].comSpeed = 10.0f;
                    lbl_1_bss_2DC[i].comRadius = 10.1f;
                }
                fn_1_67D4(0, 5, NULL);
                lbl_1_bss_1F4.unk08++;
            }
            break;
        case 3:
            model[0]->pos.z += speed;
            model[1]->pos.z += speed;
            model[2]->pos.z = model[1]->pos.z + model[1]->pos.z / 10.0f;
            fn_1_42E0(model[0], 0);
            for (i = 0; i < 2; i++) {
                done = fn_1_12030(&lbl_1_bss_2DC[i], 0);
            }
            if (done != 0) {
                for (i = 0; i < 2; i++) {
                    MgPlayerComStkOff(lbl_1_bss_1E8.player[i]);
                    lbl_1_bss_2DC[i].comMoveMode = 0;
                    lbl_1_bss_544[i].no = 1;
                    lbl_1_bss_544[i].curNo = -1;
                    lbl_1_bss_544[i].time = Hu3DMotionTimeGet(lbl_1_bss_60C[i].mdlId);
                    lbl_1_bss_544[i].curTime = -1.0f;
                }
                lbl_1_bss_1F4.unk08++;
            }
            break;
        case 4:
            model[0]->pos.z += speed;
            model[1]->pos.z += speed;
            model[2]->pos.z = model[1]->pos.z + model[1]->pos.z / 10.0f;
            fn_1_42E0(model[0], 0);
            time = 20.0f;
            done = fn_1_2E80(&lbl_1_bss_1E8.player[0]->actor->rotY, time, -90.0f, 0.0f);
            done += fn_1_2E80(&lbl_1_bss_1E8.player[1]->actor->rotY, time, 90.0f, 0.0f);
            if (done == 0) {
                if (lbl_1_bss_1F4.unk0A == 0) {
                    M660_MOTSET(0, 0, 0.0f, 5.0f, HU3D_MOTATTR_LOOP, 0);
                    M660_MOTSET(1, 0, 0.0f, 5.0f, HU3D_MOTATTR_LOOP, 0);
                }
                lbl_1_bss_1F4.unk0A = 1;
            }
            time = 40.0f;
            done += fn_1_2E80(&Center.x, time, 0.0f, 0.0f);
            done += fn_1_2E80(&Center.y, time, 101.0f, 132.0f);
            done += fn_1_2E80(&Center.z, time, 61.0f, 1.6f);
            done += fn_1_2E80(&CRot.x, time, -78.0f, -89.9f);
            done += fn_1_2E80(&CRot.y, time, 0.0f, 0.0f);
            done += fn_1_2E80(&CRot.z, time, 0.0f, 0.0f);
            done += fn_1_2E80(&CZoom, time, 1039.1f, 2342.1f);
            if (done == 0) {
                lbl_1_bss_1F4.unk0A = 0;
                lbl_1_bss_1F4.unk08++;
            }
            break;
        case 5:
            model[0]->pos.z += speed;
            model[1]->pos.z += speed;
            model[2]->pos.z = model[1]->pos.z + model[1]->pos.z / 10.0f;
            fn_1_42E0(model[0], 0);
            if (model[0]->pos.z > 1400.0f) {
                lbl_1_bss_1F4.unk08++;
            }
            break;
        case 6:
            result = 1;
            break;
    }
    return result;
}
