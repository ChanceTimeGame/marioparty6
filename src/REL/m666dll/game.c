/* @@HEAD@@ */
#define _MATH_H
#include "REL/m666dll/m666.h"
#include "string.h"

#define M_PI 3.141592653589793

double cos(double x);
double sin(double x);
double atan2(double y, double x);

#pragma cplusplus on
extern inline float sqrtf(float x)
{
    volatile float y;
    if (x > 0.0f) {
        double guess = __frsqrte((double)x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        y = (float)(x * guess);
        return y;
    }
    return x;
}
#pragma cplusplus reset

/* .bss comes out in reverse definition order */
s16 lbl_1_bss_EA0[9];
HuVecF lbl_1_bss_E94;
MGPLAYER *lbl_1_bss_E90;
M666_OBJE3C lbl_1_bss_E3C[3];
s16 lbl_1_bss_E38;
float lbl_1_bss_E14[9];
M666_WORK lbl_1_bss_DF0;
M666_OBJD84 lbl_1_bss_D84[3];
M666_ENEMY lbl_1_bss_604[6][8];
M666_GROUP lbl_1_bss_580[6];
M666_OBJ148 lbl_1_bss_148[3][3];
M666_OBJDC lbl_1_bss_DC[9];
M666_BOSS lbl_1_bss_98;
M666_PLAYER lbl_1_bss_8[3];

HuVecF lbl_1_data_70 = { -2000.0f, 10000.0f, -400.0f };
HuVecF lbl_1_data_7C = { -0.4f, -0.8f, -0.8f };
GXColor lbl_1_data_88[2] = { { 0xC0, 0xC0, 0xC0, 0xC0 }, { 0x90, 0x90, 0x90, 0x90 } };
s32 lbl_1_data_90[2] = { DATANUM(DATA_m666, 0x00), DATANUM(DATA_m666, 0x0C) };
s32 lbl_1_data_98[2] = { DATANUM(DATA_m666, 0x01), DATANUM(DATA_m666, 0x0D) };
s32 lbl_1_data_A0[2] = { DATANUM(DATA_m666, 0x02), DATANUM(DATA_m666, 0x0E) };
s32 lbl_1_data_A8[9][2] = {
    { DATANUM(DATA_m666, 0x03), DATANUM(DATA_m666, 0x0F) },
    { DATANUM(DATA_m666, 0x04), DATANUM(DATA_m666, 0x10) },
    { DATANUM(DATA_m666, 0x05), DATANUM(DATA_m666, 0x11) },
    { DATANUM(DATA_m666, 0x06), DATANUM(DATA_m666, 0x12) },
    { DATANUM(DATA_m666, 0x07), DATANUM(DATA_m666, 0x13) },
    { DATANUM(DATA_m666, 0x08), DATANUM(DATA_m666, 0x14) },
    { DATANUM(DATA_m666, 0x09), DATANUM(DATA_m666, 0x15) },
    { DATANUM(DATA_m666, 0x0A), DATANUM(DATA_m666, 0x16) },
    { DATANUM(DATA_m666, 0x0B), DATANUM(DATA_m666, 0x17) },
};
HuVecF lbl_1_data_F0[9] = {
    { -160.0f, 7.0f, -830.0f },
    { 140.0f, 7.0f, -830.0f },
    { 440.0f, 7.0f, -830.0f },
    { 830.0f, 7.0f, 140.0f },
    { 440.0f, 7.0f, 830.0f },
    { 140.0f, 7.0f, 830.0f },
    { -160.0f, 7.0f, 830.0f },
    { -830.0f, 7.0f, 440.0f },
    { -830.0f, 7.0f, -160.0f },
};
HuVecF lbl_1_data_15C[3] = {
    { 280.0f, 0.0f, 280.0f },
    { -280.0f, 0.0f, 280.0f },
    { 280.0f, 0.0f, -280.0f },
};
float lbl_1_data_180[3] = { -135.0f, 135.0f, -45.0f };
HuVecF lbl_1_data_18C = { 960.0f, 0.0f, 460.0f }; /* unused */
float lbl_1_data_198[4] = { 30.0f, 35.0f, 40.0f, 50.0f };
HuVecF lbl_1_data_1A8[3] = {
    { -600.0f, -100.0f, -600.0f },
    { 600.0f, -100.0f, -600.0f },
    { -600.0f, -100.0f, 600.0f },
};
float lbl_1_data_1CC[3] = { 45.0f, -45.0f, 135.0f };
M666_FILE lbl_1_data_1D8[7] = {
    { DATANUM(DATA_m666, 0x1B), HU3D_MOTATTR_LOOP },
    { DATANUM(DATA_m666, 0x1C), HU3D_MOTATTR_LOOP },
    { DATANUM(DATA_m666, 0x1D), HU3D_MOTATTR_LOOP },
    { DATANUM(DATA_m666, 0x1E), 0 },
    { DATANUM(DATA_m666, 0x1F), 0 },
    { DATANUM(DATA_m666, 0x20), 0 },
    { DATANUM(DATA_m666, 0x21), 0 },
};
HuVecF lbl_1_data_210[9] = {
    { 1500.0f, 200.0f, 0.0f },
    { 2080.0f, 200.0f, 0.0f },
    { 2350.0f, 200.0f, 0.0f },
    { -1500.0f, 200.0f, 300.0f },
    { -2080.0f, 200.0f, 300.0f },
    { -2350.0f, 200.0f, 300.0f },
    { -1500.0f, 200.0f, -300.0f },
    { -2080.0f, 200.0f, -300.0f },
    { -2350.0f, 200.0f, -300.0f },
};
float lbl_1_data_27C[9] = { -90.0f, -90.0f, -90.0f, 90.0f, 90.0f, 90.0f, 90.0f, 90.0f, 90.0f };
M666_ENEMYDEF lbl_1_data_2A0[6][8] = {
    {
        { { -300.0f, 60.0f, -1820.0f }, 0.0f, 1 },
        { { -300.0f, 60.0f, -2040.0f }, 0.0f, 1 },
        { { -300.0f, 60.0f, -2260.0f }, 0.0f, 1 },
        { { -300.0f, 60.0f, -2480.0f }, 0.0f, 1 },
        { { -300.0f, 60.0f, -2700.0f }, 0.0f, 1 },
        { { -300.0f, 60.0f, -2920.0f }, 0.0f, 1 },
        { { -300.0f, 60.0f, -3140.0f }, 0.0f, 1 },
        { { -300.0f, 60.0f, -3360.0f }, 0.0f, 1 },
    },
    {
        { { 0.0f, 60.0f, -1820.0f }, 0.0f, 2 },
        { { 0.0f, 60.0f, -2040.0f }, 0.0f, 2 },
        { { 0.0f, 60.0f, -2260.0f }, 0.0f, 2 },
        { { 0.0f, 60.0f, -2480.0f }, 0.0f, 2 },
        { { 0.0f, 60.0f, -2700.0f }, 0.0f, 2 },
        { { 0.0f, 60.0f, -2920.0f }, 0.0f, 2 },
        { { 0.0f, 60.0f, -3140.0f }, 0.0f, 2 },
        { { 0.0f, 60.0f, -3360.0f }, 0.0f, 2 },
    },
    {
        { { 300.0f, 60.0f, -1820.0f }, 0.0f, 3 },
        { { 300.0f, 60.0f, -2040.0f }, 0.0f, 3 },
        { { 300.0f, 60.0f, -2260.0f }, 0.0f, 3 },
        { { 300.0f, 60.0f, -2480.0f }, 0.0f, 3 },
        { { 300.0f, 60.0f, -2700.0f }, 0.0f, 3 },
        { { 300.0f, 60.0f, -2920.0f }, 0.0f, 3 },
        { { 300.0f, 60.0f, -3140.0f }, 0.0f, 3 },
        { { 300.0f, 60.0f, -3360.0f }, 0.0f, 3 },
    },
    {
        { { 300.0f, 60.0f, 1820.0f }, 180.0f, 5 },
        { { 300.0f, 60.0f, 2040.0f }, 180.0f, 5 },
        { { 300.0f, 60.0f, 2260.0f }, 180.0f, 5 },
        { { 300.0f, 60.0f, 2480.0f }, 180.0f, 5 },
        { { 300.0f, 60.0f, 2700.0f }, 180.0f, 5 },
        { { 300.0f, 60.0f, 2920.0f }, 180.0f, 5 },
        { { 300.0f, 60.0f, 3140.0f }, 180.0f, 5 },
        { { 300.0f, 60.0f, 3360.0f }, 180.0f, 5 },
    },
    {
        { { 0.0f, 60.0f, 1820.0f }, 180.0f, 6 },
        { { 0.0f, 60.0f, 2040.0f }, 180.0f, 6 },
        { { 0.0f, 60.0f, 2260.0f }, 180.0f, 6 },
        { { 0.0f, 60.0f, 2480.0f }, 180.0f, 6 },
        { { 0.0f, 60.0f, 2700.0f }, 180.0f, 6 },
        { { 0.0f, 60.0f, 2920.0f }, 180.0f, 6 },
        { { 0.0f, 60.0f, 3140.0f }, 180.0f, 6 },
        { { 0.0f, 60.0f, 3360.0f }, 180.0f, 6 },
    },
    {
        { { -300.0f, 60.0f, 1820.0f }, 180.0f, 7 },
        { { -300.0f, 60.0f, 2040.0f }, 180.0f, 7 },
        { { -300.0f, 60.0f, 2260.0f }, 180.0f, 7 },
        { { -300.0f, 60.0f, 2480.0f }, 180.0f, 7 },
        { { -300.0f, 60.0f, 2700.0f }, 180.0f, 7 },
        { { -300.0f, 60.0f, 2920.0f }, 180.0f, 7 },
        { { -300.0f, 60.0f, 3140.0f }, 180.0f, 7 },
        { { -300.0f, 60.0f, 3360.0f }, 180.0f, 7 },
    },
};
M666_FILE lbl_1_data_660[4] = {
    { DATANUM(DATA_m666, 0x23), HU3D_MOTATTR_LOOP },
    { DATANUM(DATA_m666, 0x24), HU3D_MOTATTR_LOOP },
    { DATANUM(DATA_m666, 0x25), HU3D_MOTATTR_LOOP },
    { DATANUM(DATA_m666, 0x26), HU3D_MOTATTR_LOOP },
};
M666_FILE lbl_1_data_680[6] = {
    { DATANUM(DATA_mariomot, 0x00), HU3D_MOTATTR_LOOP },
    { DATANUM(DATA_mariomot, 0x01), HU3D_MOTATTR_LOOP },
    { DATANUM(DATA_mariomot, 0x5E), 0 },
    { DATANUM(DATA_mariomot, 0x40), 0 },
    { DATANUM(DATA_mariomot, 0x06), 0 },
    { DATANUM(DATA_mariomot, 0x07), 0 },
};
unsigned int lbl_1_data_6B0[16] = {
    DATANUM(DATA_mariomot, 0x00), DATANUM(DATA_mariomot, 0x01), DATANUM(DATA_mariomot, 0x02),
    DATANUM(DATA_mariomot, 0x03), DATANUM(DATA_mariomot, 0x04), DATANUM(DATA_mariomot, 0x06),
    DATANUM(DATA_mariomot, 0x28), DATANUM(DATA_mariomot, 0x08), DATANUM(DATA_mariomot, 0x0A),
    DATANUM(DATA_mariomot, 0x09), DATANUM(DATA_mariomot, 0x18), DATANUM(DATA_mariomot, 0x17),
    DATANUM(DATA_mariomot, 0x11), DATANUM(DATA_mariomot, 0x12), DATANUM(DATA_mariomot, 0x22),
    0,
};
s32 lbl_1_data_6F0[14] = {
    DATANUM(DATA_m666, 0x2E), DATANUM(DATA_m666, 0x2F), DATANUM(DATA_m666, 0x30),
    DATANUM(DATA_m666, 0x31), DATANUM(DATA_m666, 0x32), DATANUM(DATA_m666, 0x33),
    DATANUM(DATA_m666, 0x34), DATANUM(DATA_m666, 0x35), DATANUM(DATA_m666, 0x36),
    DATANUM(DATA_m666, 0x37), DATANUM(DATA_m666, 0x38), DATANUM(DATA_m666, 0x39),
    DATANUM(DATA_m666, 0x3A), DATANUM(DATA_m666, 0x3B),
};
M666_PLACE lbl_1_data_728[9] = {
    { { -300.0f, -100.0f, -680.0f }, 180.0f, 0 },
    { { 0.0f, -100.0f, -680.0f }, 180.0f, 0 },
    { { 300.0f, -100.0f, -680.0f }, 180.0f, 0 },
    { { 680.0f, -100.0f, 0.0f }, 90.0f, 1 },
    { { 300.0f, -100.0f, 680.0f }, 0.0f, 2 },
    { { 0.0f, -100.0f, 680.0f }, 0.0f, 2 },
    { { -300.0f, -100.0f, 680.0f }, 0.0f, 2 },
    { { -680.0f, -100.0f, 300.0f }, -90.0f, 3 },
    { { -680.0f, -100.0f, -300.0f }, -90.0f, 3 },
};
u16 lbl_1_data_7DC[11] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 100 };

/* @@PART1@@ */
void fn_1_8BC(void)
{
    s16 timeNo;

    memset(&lbl_1_bss_DF0, 0, sizeof(lbl_1_bss_DF0));
    timeNo = GwMgTime;
    lbl_1_bss_DF0.timeNo = timeNo;
    fn_1_9D4();
    fn_1_B54();
    fn_1_4A40();
    fn_1_4F24();
    fn_1_81E4();
    fn_1_A1CC();
    fn_1_B55C();
    fn_1_D794();
}

void fn_1_92C(void)
{
    s32 i;

    fn_1_15F0();
    fn_1_7DA8();
    fn_1_84C4();
    for (i = 0; i < 9; i++) {
        lbl_1_bss_DC[i].unk02 = 0;
        if (lbl_1_bss_DC[i].unk08 != -1) {
            HuAudFXStop(lbl_1_bss_DC[i].unk08);
            lbl_1_bss_DC[i].unk08 = -1;
        }
    }
}

void fn_1_9D4(void)
{
    OMOBJ *obj;

    Hu3DCameraCreate(HU3D_CAM0);
    Hu3DCameraViewportSet(HU3D_CAM0, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraPerspectiveSet(HU3D_CAM0, 10.0f, 60.0f, 25000.0f, 1.2f);
    obj = omAddObjEx(lbl_1_bss_4, 32730, 0, 0, -1, omOutView);
    Center.x = 350.0f;
    Center.y = 250.0f;
    Center.z = 350.0f;
    CRot.x = -36.0f;
    CRot.y = 45.0f;
    CRot.z = 0.0f;
    CZoom = 9100.0f;
}

void fn_1_B54(void)
{
    HuVecF groupPos[6] = {
        { -300.0f, 60.0f, -820.0f },
        { 0.0f, 60.0f, -820.0f },
        { 300.0f, 60.0f, -820.0f },
        { 300.0f, 60.0f, 820.0f },
        { 0.0f, 60.0f, 820.0f },
        { -300.0f, 60.0f, 820.0f },
    };
    HuVecF shadowPos = { 0.0f, 10000.0f, -100.0f };
    HuVecF shadowUp = { 0.0f, 1.0f, 0.0f };
    HuVecF shadowTarget = { 0.0f, 0.0f, -1000.0f };
    float shadowLvl[2] = { 0.8f, 0.3f };
    s16 colMdlId;
    s16 lightId;
    s16 mdlId;
    s32 i;

    lightId = Hu3DGLightCreateV(&lbl_1_data_70, &lbl_1_data_7C, &lbl_1_data_88[lbl_1_bss_DF0.timeNo]);
    Hu3DGLightStaticSet(lightId, TRUE);
    Hu3DGLightInfinitytSet(lightId);
    Hu3DShadowCreate(30.0f, 20.0f, 20000.0f);
    Hu3DShadowPosSet(&shadowPos, &shadowUp, &shadowTarget);
    mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_90[lbl_1_bss_DF0.timeNo], HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_DF0.unk00[0] = mdlId;
    Hu3DModelShadowMapSet(mdlId);
    mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_98[lbl_1_bss_DF0.timeNo], HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_DF0.unk00[1] = mdlId;
    for (i = 0; i < 6; i++) {
        mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_A0[lbl_1_bss_DF0.timeNo], HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelPosSetV(mdlId, &groupPos[i]);
        if (i >= 3) {
            Hu3DModelRotSet(mdlId, 0.0f, 180.0f, 0.0f);
        }
        lbl_1_bss_580[i].mdlId = mdlId;
        lbl_1_bss_580[i].unk12 = 8;
        Hu3DMotionSpeedSet(mdlId, 0.0f);
    }
    for (i = 0; i < 9; i++) {
        mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_A8[i][lbl_1_bss_DF0.timeNo], HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelPosSetV(mdlId, &lbl_1_data_F0[i]);
        Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
        lbl_1_bss_DC[i].mdlId = mdlId;
        lbl_1_bss_DC[i].unk02 = 0;
        lbl_1_bss_DC[i].unk04 = -1;
        lbl_1_bss_DC[i].unk08 = -1;
    }
    for (i = 0; i < 9; i++) {
        lbl_1_bss_E14[i] = HuAtan(lbl_1_data_728[i].pos.z, lbl_1_data_728[i].pos.x);
    }
    mdlId = colMdlId = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_m666, 0x19), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
    MgActorColMapInit(&colMdlId, 1, 40);
}

void fn_1_F8C(void)
{
    s32 playerNo;

    MgSeqWinnerSet(lbl_1_bss_98.charNo, -1, -1, -1);
    playerNo = lbl_1_bss_98.playerNo;
    if (!_CheckFlag(FLAG_MG_PRACTICE)) {
        GwPlayer[playerNo].mgCoinBonus = 10;
    }
}

void fn_1_1004(s16 motNo, float shift)
{
    CharMotionShiftSet(lbl_1_bss_98.charNo, lbl_1_bss_98.motId[motNo], 0.0f, shift, lbl_1_data_680[motNo].attr);
}

s16 fn_1_1080(void)
{
    HuVecF rot;

    Hu3DModelRotGet(lbl_1_bss_98.mdlId, &rot);
    if (rot.y == -135.0f) {
        CharMotionShiftSet(lbl_1_bss_98.charNo, lbl_1_bss_98.motId[1], 0.0f, 8.0f, lbl_1_data_680[1].attr);
    }
    rot.y += 5.0f;
    Hu3DModelRotSetV(lbl_1_bss_98.mdlId, &rot);
    if (rot.y == 45.0f) {
        CharMotionShiftSet(lbl_1_bss_98.charNo, lbl_1_bss_98.motId[0], 0.0f, 8.0f, lbl_1_data_680[0].attr);
        return 1;
    }
    return 0;
}

void fn_1_1198(s16 type)
{
    if (HuMCProbe(0) && HuMCProbe(1)) {
        switch (type) {
            case 0:
                omVibrate(lbl_1_bss_98.playerNo, 20, 4, 4);
                break;
            case 1:
                omVibrate(lbl_1_bss_98.playerNo, 20, 7, 3);
                break;
            case 2:
                omVibrate(lbl_1_bss_98.playerNo, 20, 20, 0);
                break;
        }
    }
}

void fn_1_125C(s16 playerNo)
{
    s32 i;
    s16 mdlId;
    s16 charNo;
    s16 motId;

    lbl_1_bss_98.playerNo = playerNo;
    lbl_1_bss_98.padNo = GwPlayerConf[playerNo].padNo;
    lbl_1_bss_98.charNo = charNo = GwPlayerConf[playerNo].charNo;
    if (GwPlayerConf[playerNo].type == 0) {
        lbl_1_bss_98.comDif = -1;
    } else {
        lbl_1_bss_98.comDif = GwPlayerConf[playerNo].comDif;
    }
    mdlId = CharModelCreate(charNo, CHAR_MODEL2);
    Hu3DModelPosSet(mdlId, 960.0f, 0.0f, 460.0f);
    Hu3DModelRotSet(mdlId, 0.0f, -135.0f, 0.0f);
    Hu3DModelShadowSet(mdlId);
    lbl_1_bss_98.mdlId = mdlId;
    for (i = 0; i < 6; i++) {
        motId = CharMotionCreate(charNo, lbl_1_data_680[i].dataNum);
        lbl_1_bss_98.motId[i] = motId;
    }
    CharMotionShiftSet(lbl_1_bss_98.charNo, lbl_1_bss_98.motId[0], 0.0f, 0.0f, lbl_1_data_680[0].attr);
}

void fn_1_143C(void)
{
    s32 i;
    MGPLAYER *player;
    MGACTOR *actor;
    float rotY;

    for (i = 0; i < 3; i++) {
        if (lbl_1_bss_8[i].unk10 == 0) {
            player = lbl_1_bss_8[i].player;
            actor = player->actor;
            MgActorRotYGet(actor, &rotY);
            while (rotY > 180.0f) {
                rotY -= 360.0f;
            }
            while (rotY <= -180.0f) {
                rotY += 360.0f;
            }
            if (rotY < 45.0f && rotY > -135.0f) {
                rotY += 5.0f;
                if (rotY > 45.0f) {
                    rotY = 45.0f;
                }
            } else {
                rotY -= 5.0f;
                if (rotY < 45.0f) {
                    rotY = 45.0f;
                }
            }
            MgActorRotYSet(actor, rotY);
        }
    }
}

void fn_1_15F0(void)
{
    MGPLAYER *player;
    s32 i;

    for (i = 0; i < 3; i++) {
        player = lbl_1_bss_8[i].player;
        MgPlayerAttrSet(player, MGPLAYER_ATTR_COMSTK);
        CharMotionShiftSet(player->charNo, player->omObj->mtnId[0], 0.0f, 8.0f, HU3D_MOTATTR_NONE);
    }
}

void fn_1_1680(void)
{
    MGPLAYER *player;
    s32 i;
    s32 playerNo;

    MgSeqWinnerSet(lbl_1_bss_8[0].charNo, lbl_1_bss_8[1].charNo, lbl_1_bss_8[2].charNo, -1);
    for (i = 0; i < 3; i++) {
        player = lbl_1_bss_8[i].player;
        if (lbl_1_bss_8[i].unk10 == 0) {
            CharMotionShiftSet(player->charNo, player->omObj->mtnId[5], 0.0f, 8.0f, HU3D_MOTATTR_NONE);
        } else {
            CharMotionShiftSet(player->charNo, player->omObj->mtnId[0], 0.0f, 8.0f, HU3D_MOTATTR_NONE);
        }
        playerNo = lbl_1_bss_8[i].playerNo;
        if (!_CheckFlag(FLAG_MG_PRACTICE)) {
            GwPlayer[playerNo].mgCoinBonus = 10;
        }
    }
}

void fn_1_17C8(s16 motNo, float shift, u32 attr)
{
    s32 i;
    MGPLAYER *player;

    for (i = 0; i < 3; i++) {
        player = lbl_1_bss_8[i].player;
        CharMotionShiftSet(player->charNo, player->omObj->mtnId[motNo], 0.0f, shift, attr);
    }
}

void fn_1_1858(s16 type)
{
    s32 i;

    for (i = 0; i < 3; i++) {
        if (lbl_1_bss_8[i].unk10 == 0) {
            switch (type) {
                case 0:
                    omVibrate(lbl_1_bss_8[i].playerNo, 20, 4, 4);
                    break;
                case 1:
                    omVibrate(lbl_1_bss_8[i].playerNo, 20, 7, 3);
                    break;
                case 2:
                    omVibrate(lbl_1_bss_8[i].playerNo, 20, 20, 0);
                    break;
            }
        }
    }
}

void fn_1_194C(s16 playerNo)
{
    MGACTOR_PARAM param;
    s32 no;
    s32 i;
    s16 mdlId;
    s16 charNo;

    param.height = 150.0f;
    param.radius = 40.0f;
    param.type = 0;
    param.attr = 0;
    param.narrowHook = (COL_NARROW_HOOK)fn_1_4378;
    param.correctHookParam = 0;
    param.correctHook = NULL;
    for (i = 0, no = 0; i < 4; i++) {
        if (i != playerNo) {
            lbl_1_bss_8[no].unk24_3 = 0;
            lbl_1_bss_8[no].unk24_4 = 0;
            lbl_1_bss_8[no].playerNo = i;
            param.param = no;
            lbl_1_bss_8[no].charNo = charNo = GwPlayerConf[i].charNo;
            lbl_1_bss_8[no].padNo = GwPlayerConf[i].padNo;
            if (GwPlayerConf[i].type == 1) {
                lbl_1_bss_8[no].comDif = GwPlayerConf[i].comDif;
            } else {
                lbl_1_bss_8[no].comDif = -1;
            }
            lbl_1_bss_8[no].player = MgPlayerCreate(i, &param, CHAR_MODEL2, HU3D_CAM0, MGPLAYER_ACTFLAG_WALK, lbl_1_data_6B0);
            lbl_1_bss_8[no].player->actor->pos.x = lbl_1_data_15C[no].x;
            lbl_1_bss_8[no].player->actor->pos.y = lbl_1_data_15C[no].y;
            lbl_1_bss_8[no].player->actor->pos.z = lbl_1_data_15C[no].z;
            lbl_1_bss_8[no].player->actor->rotY = lbl_1_data_180[no];
            Hu3DModelShadowSet(lbl_1_bss_8[no].player->actor->mdlId);
            mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_6F0[charNo], HU_MEMNUM_OVL, HEAP_MODEL));
            Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
            Hu3DModelScaleSet(mdlId, 1.0f, 0.0f, 1.0f);
            lbl_1_bss_8[no].unk0A = mdlId;
            lbl_1_bss_8[no].unk14 = -500.0f;
            no++;
        }
    }
}

void fn_1_1CBC(s16 no)
{
    HuVecF pos;
    HuVecF objPos;
    HuVecF dir;
    MGPLAYER *player;
    MGACTOR *actor;
    M666_OBJ148 *obj;
    M666_OBJE3C *box;
    s32 i;
    s32 j;
    s32 col;
    s32 row;
    float rotY;

    if (MgSeqModeGet() != MGSEQ_MODE_MAIN) {
        return;
    }
    player = lbl_1_bss_8[no].player;
    actor = player->actor;
    MgActorPosGet(actor, &pos);
    if (pos.x <= -150.0f) {
        col = 0;
    } else if (pos.x >= 150.0f) {
        col = 2;
    } else {
        col = 1;
    }
    if (pos.z <= -150.0f) {
        row = 0;
    } else if (pos.z >= 150.0f) {
        row = 2;
    } else {
        row = 1;
    }
    lbl_1_bss_8[no].unk0E = col + row * 3;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            if (lbl_1_bss_148[i][j].unk68 == 4) {
                obj = &lbl_1_bss_148[i][j];
                Hu3DModelPosGet(obj->mdlId, &objPos);
                objPos.y = 0.0f;
                if (i == 0) {
                    objPos.x += 100.0f;
                } else {
                    objPos.x -= 100.0f;
                }
                if (sqrtf(VECSquareDistance(&objPos, &pos)) < 140.0f) {
                    fn_1_40F8(no, 4);
                    dir.x = pos.x - objPos.x;
                    dir.y = 0.0f;
                    dir.z = pos.z - objPos.z;
                    if (i == 0) {
                        rotY = 180.0f;
                    } else {
                        rotY = 0.0f;
                    }
                    MgActorRotYSet(actor, rotY);
                }
            }
        }
    }
    for (i = 0; i < 3; i++) {
        box = &lbl_1_bss_E3C[i];
        Hu3DModelPosGet(box->mdlId, &objPos);
        if (objPos.y >= 150.0f) {
            continue;
        }
        switch (box->unk08) {
            case 1:
                if (pos.x + 40.0f > objPos.x - 100.0f && pos.x - 40.0f < objPos.x + 100.0f && pos.z + 40.0f > objPos.z - 100.0f
                    && pos.z - 40.0f < objPos.z + 100.0f) {
                    fn_1_40F8(no, 1);
                    box->unk10 = 1;
                }
                break;
        }
    }
    for (i = 0; i < 6; i++) {
        for (j = 0; j < 8; j++) {
            if (lbl_1_bss_604[i][j].unk18 == 6) {
                Hu3DModelPosGet(lbl_1_bss_604[i][j].unk14, &objPos);
                objPos.y = 0.0f;
                if (sqrtf(VECSquareDistance(&objPos, &pos)) < 120.0f) {
                    fn_1_40F8(no, 3);
                    dir.x = pos.x - objPos.x;
                    dir.y = 0.0f;
                    dir.z = pos.z - objPos.z;
                    rotY = HuAtan(dir.z, dir.x);
                    MgActorRotYSet(lbl_1_bss_8[no].player->actor, 360.0f - rotY);
                    lbl_1_bss_8[no].unk2C = rotY;
                }
            }
        }
    }
}

void fn_1_2388(s16 no, s16 dir)
{
    M666_PLAYER *player = &lbl_1_bss_8[no];
    s16 rot[4] = { 45, 315, 225, 135 };

    player->unk14 = rot[dir] + 10 - frandmod(20);
    player->unk1C = frandmod(15) + 15;
    player->unk1E = dir;
}

void fn_1_2458(s16 no)
{
    M666_PLAYER *player = &lbl_1_bss_8[no];
    HuVecF objPos;
    HuVecF pos;
    HuVecF dir;
    HuVecF minPos;
    s16 rate[4] = { 90, 50, 10, 0 };
    float range[4] = { 250.0f, 300.0f, 350.0f, 400.0f };
    s16 near[4];
    MGPLAYER *mgPlayer;
    MGACTOR *actor;
    s16 enemyF;
    s16 boxF;
    s16 blockF;
    s16 edgeF;
    s32 i;
    s32 j;
    s32 minI;
    s32 minJ;
    s32 stkX;
    s32 stkY;
    float angle;
    float rot;
    float dist;
    float minDist;

    mgPlayer = lbl_1_bss_8[no].player;
    actor = mgPlayer->actor;
    if (player->comDif == -1) {
        return;
    }
    angle = -500.0f;
    edgeF = 0;
    boxF = 0;
    blockF = 0;
    enemyF = 0;
    if (player->unk0E - 3 < 0) {
        near[0] = -1;
    } else if (lbl_1_bss_EA0[player->unk0E - 3]) {
        near[0] = 1;
    } else {
        near[0] = 0;
    }
    if (player->unk0E % 3 < 1) {
        near[1] = -1;
    } else if (lbl_1_bss_EA0[player->unk0E - 1]) {
        near[1] = 1;
    } else {
        near[1] = 0;
    }
    if (player->unk0E + 3 >= 9) {
        near[2] = -1;
    } else if (lbl_1_bss_EA0[player->unk0E + 3]) {
        near[2] = 1;
    } else {
        near[2] = 0;
    }
    if (player->unk0E % 3 > 1) {
        near[3] = -1;
    } else if (lbl_1_bss_EA0[player->unk0E + 1]) {
        near[3] = 1;
    } else {
        near[3] = 0;
    }
    if (lbl_1_bss_EA0[player->unk0E]) {
        blockF = 1;
    }
    MgActorPosGet(player->player->actor, &pos);
    if (HuMagXZVecF(&pos) > 510.0f) {
        edgeF = 1;
        player->unk24_0 = 1;
    } else {
        player->unk24_0 = 0;
    }
    minDist = 1000.0f;
    minJ = -1;
    minI = -1;
    for (i = 0; i < 6; i++) {
        for (j = 0; j < 8; j++) {
            if (lbl_1_bss_604[i][j].unk18 == 6) {
                Hu3DModelPosGet(lbl_1_bss_604[i][j].unk14, &objPos);
            } else if (lbl_1_bss_604[i][j].actor != NULL) {
                MgActorPosGet(lbl_1_bss_604[i][j].actor, &objPos);
            } else if (lbl_1_bss_604[i][j].unk18 == 3) {
                Hu3DModelPosGet(lbl_1_bss_604[i][j].mdlId, &objPos);
            } else if (lbl_1_bss_604[i][j].unk18 == 2) {
                Hu3DModelObjPosGet(lbl_1_bss_580[i].mdlId, "itemhook_bom", &objPos);
            } else {
                continue;
            }
            dist = sqrtf(VECSquareDistance(&objPos, &pos));
            if (dist >= range[player->comDif]) {
                continue;
            }
            if (dist < minDist) {
                minDist = dist;
                minPos.x = objPos.x;
                minPos.y = objPos.y;
                minPos.z = objPos.z;
                minI = i;
                minJ = j;
            }
            enemyF = 1;
        }
    }
    if (lbl_1_bss_E38) {
        for (i = 0; i < 3; i++) {
            if (lbl_1_bss_E3C[i].unk08) {
                if (player->unk0E == lbl_1_bss_E3C[i].unk0A) {
                    boxF = 1;
                }
                if (player->unk0E - 3 == lbl_1_bss_E3C[i].unk0A) {
                    near[0] = 1;
                }
                if (player->unk0E - 1 == lbl_1_bss_E3C[i].unk0A) {
                    near[1] = 1;
                }
                if (player->unk0E + 3 == lbl_1_bss_E3C[i].unk0A) {
                    near[2] = 1;
                }
                if (player->unk0E + 1 == lbl_1_bss_E3C[i].unk0A) {
                    near[3] = 1;
                }
            }
        }
    }
    if (minI != -1 && minJ != -1) {
        dir.x = pos.x - minPos.x;
        dir.y = 0.0f;
        dir.z = pos.z - minPos.z;
        angle = 180.0 + (HuAtan(dir.z, dir.x) - 45.0);
        while (angle < 0.0f) {
            angle += 360.0f;
        }
        while (angle >= 360.0f) {
            angle -= 360.0f;
        }
    }
    if (boxF || blockF) {
        /* retail reads lbl_1_bss_604[minI][j], and j is 8 after the loops above */
        if (minI != -1 && minJ != -1 && dist < 140.0f
            && (lbl_1_bss_604[minI][minJ].unk18 == 6
                || (lbl_1_bss_604[minI][minJ].unk18 >= 4 && lbl_1_bss_604[minI][minJ].unk1A > 120))) {
            if (player->unk14 == -500.0f || (lbl_1_bss_604[minI][j].unk18 == 6 && dist < 190.0f)) {
                if (frandmod(100) < rate[player->comDif]) {
                    player->unk24_2 = 1;
                }
                player->unk14 = angle;
                player->unk1C = 40;
            } else if (edgeF) {
                player->unk14 += 5.0f;
            }
        } else if (near[0] == 0) {
            fn_1_2388(no, 0);
        } else if (near[1] == 0) {
            fn_1_2388(no, 1);
        } else if (near[2] == 0) {
            fn_1_2388(no, 2);
        } else if (near[3] == 0) {
            fn_1_2388(no, 3);
        } else if (near[0] != -1) {
            fn_1_2388(no, 0);
        } else if (near[1] != -1) {
            fn_1_2388(no, 1);
        } else if (near[2] != -1) {
            fn_1_2388(no, 2);
        } else if (near[3] != -1) {
            fn_1_2388(no, 3);
        }
    } else if (enemyF) {
        if (player->unk14 == -500.0f) {
            if (frandmod(100) < rate[player->comDif]) {
                player->unk24_2 = 1;
            }
            player->unk14 = angle;
            player->unk1C = 40;
        } else if (edgeF) {
            while (player->unk14 < 0.0f) {
                player->unk14 += 360.0f;
            }
            while (player->unk14 >= 360.0f) {
                player->unk14 -= 360.0f;
            }
            player->unk14 += 5.0f;
        }
    } else {
        player->unk24_1 = 0;
        if (player->unk1C-- <= 0) {
            player->unk1C = 0;
            player->unk14 = -500.0f;
            player->unk24_2 = 0;
        }
    }
    if (minI != -1 && minJ != -1 && lbl_1_bss_604[minI][minJ].unk18 >= 5 && dist < 240.0f && edgeF == 0) {
        player->unk14 = angle;
    }
    if ((actor->colGroundAttr & 0x80) && actor->colNorm.y == 0.0f && player->unk14 != -500.0f) {
        player->unk24_4 = 1;
        player->unk24_1 = 1;
        if (edgeF == 0) {
            if (actor->colNorm.x > 0.0f) {
                if (dist > 250.0f && player->unk14 > 90.0f && player->unk14 < 180.0f) {
                    if (pos.z > 0.0f) {
                        player->unk14 = 50.0f;
                    } else {
                        player->unk14 = 220.0f;
                    }
                } else if (pos.z <= minPos.z) {
                    player->unk14 += 10.0f;
                } else {
                    player->unk14 -= 10.0f;
                }
            } else if (actor->colNorm.x < 0.0f) {
                if (dist > 250.0f && player->unk14 > 270.0f) {
                    if (pos.z > 0.0f) {
                        player->unk14 = 40.0f;
                    } else {
                        player->unk14 = 230.0f;
                    }
                } else if (pos.z <= minPos.z) {
                    player->unk14 -= 10.0f;
                } else {
                    player->unk14 += 10.0f;
                }
            } else if (actor->colNorm.z > 0.0f) {
                if (dist > 250.0f && player->unk14 < 90.0f) {
                    if (pos.x > 0.0f) {
                        player->unk14 = 310.0f;
                    } else {
                        player->unk14 = 140.0f;
                    }
                } else if (pos.x <= minPos.x) {
                    player->unk14 -= 10.0f;
                } else {
                    player->unk14 += 10.0f;
                }
            } else if (actor->colNorm.z < 0.0f) {
                if (dist > 250.0f && player->unk14 > 180.0f && player->unk14 < 270.0f) {
                    if (pos.x > 0.0f) {
                        player->unk14 = 320.0f;
                    } else {
                        player->unk14 = 130.0f;
                    }
                } else if (pos.x <= minPos.x) {
                    player->unk14 += 10.0f;
                } else {
                    player->unk14 -= 10.0f;
                }
            }
        }
    }
    if (player->unk14 != -500.0f) {
        while (player->unk14 >= 360.0f) {
            player->unk14 -= 360.0f;
        }
        while (player->unk14 < 0.0f) {
            player->unk14 += 360.0f;
        }
        if (angle != -500.0f && !player->unk24_1) {
            rot = angle - (player->unk14 - 45.0f);
            while (rot >= 180.0f) {
                rot -= 360.0f;
            }
            while (rot < -180.0f) {
                rot += 360.0f;
            }
            player->unk14 += rot / 5.0f;
        }
        rot = player->unk14;
        if (player->unk24_2) {
            rot += 60.0f;
        }
        MgPlayerPadSet(player->player, lbl_1_data_198[player->comDif] * HuSin(rot),
            lbl_1_data_198[player->comDif] * HuCos(rot), 0, 0);
    } else if (player->unk22) {
        MgPlayerPadSet(player->player, lbl_1_data_198[player->comDif] * HuSin(player->unk20),
            lbl_1_data_198[player->comDif] * HuCos(player->unk20), 0, 0);
        player->unk22--;
    } else if (frandmod(1000) < 30) {
        player->unk22 = frandmod(15) + 10;
        player->unk20 = frandmod(360);
    }
    player->unk24_3 = 0;
}

void fn_1_3C9C(void)
{
    s32 i;
    MGACTOR *actor;
    MGPLAYER *player;
    HuVecF vel;
    HuVecF pos;
    HuVecF scale;

    for (i = 0; i < 3; i++) {
        player = lbl_1_bss_8[i].player;
        actor = player->actor;
        switch (lbl_1_bss_8[i].unk10) {
            case 0:
                fn_1_1CBC(i);
                fn_1_2458(i);
                break;
            case 1:
                pos.x = pos.z = 2000.0f;
                pos.y = 0.0f;
                MgActorPosSetRaw(actor, &pos);
                Hu3DModelPosSetV(actor->mdlId, &pos);
                break;
            case 2:
                Hu3DModelPosGet(lbl_1_bss_8[i].unk0A, &pos);
                vel.x = pos.x;
                vel.y = 0.0f;
                vel.z = pos.z;
                VECNormalize(&vel, &vel);
                vel.x *= 10.0f;
                vel.z *= 10.0f;
                vel.y = 5.0f;
                pos.x += vel.x;
                pos.y += vel.y + 8.0 * HuSin(lbl_1_bss_8[i].unk12++ * 8);
                pos.z += vel.z;
                Hu3DModelPosSetV(lbl_1_bss_8[i].unk0A, &pos);
                Hu3DModelScaleGet(lbl_1_bss_8[i].unk0A, &scale);
                if (scale.y < 1.0f) {
                    scale.y += 0.1f;
                }
                Hu3DModelScaleSetV(lbl_1_bss_8[i].unk0A, &scale);
                break;
            case 3:
            case 4:
                vel.x = 40.0f;
                vel.y = 60.0f - lbl_1_bss_8[i].unk28;
                vel.z = 0.0f;
                MgActorPushSet(actor, &vel);
                Hu3DModelPosGet(actor->mdlId, &pos);
                vel.x = 40.0 * HuCos(lbl_1_bss_8[i].unk2C);
                vel.z = 40.0 * HuSin(lbl_1_bss_8[i].unk2C);
                pos.x += vel.x;
                pos.y += vel.y;
                pos.z += vel.z;
                Hu3DModelPosSetV(actor->mdlId, &pos);
                Hu3DModelRotSet(actor->mdlId, 0.0f, lbl_1_bss_8[i].unk2C, 0.0f);
                lbl_1_bss_8[i].unk28 += 2.0f;
                break;
        }
    }
}

void fn_1_40F8(s16 no, s16 type)
{
    MGPLAYER *player = lbl_1_bss_8[no].player;
    MGACTOR *actor = player->actor;
    HuVecF pos;

    if (lbl_1_bss_8[no].unk10 == 0 && MgSeqModeGet() == MGSEQ_MODE_MAIN) {
        omVibrate(lbl_1_bss_8[no].playerNo, 20, 20, 0);
        MgPlayerAttrSet(player, MGPLAYER_ATTR_COMSTK);
        lbl_1_bss_8[no].unk10 = type;
        MgPlayerDespawn(player);
        MgActorColAttrSet(actor, 2);
        MgActorGravitySet(actor, 0.0f);
        CharMotionShiftSet(player->charNo, player->omObj->mtnId[14], 0.0f, 0.0f, HU3D_MOTATTR_LOOP);
        if (type == 1) {
            Hu3DModelAttrReset(lbl_1_bss_8[no].unk0A, HU3D_ATTR_DISPOFF);
            MgActorPosGet(actor, &pos);
            Hu3DModelPosSetV(lbl_1_bss_8[no].unk0A, &pos);
            Hu3DMotionClusterSpeedSet(lbl_1_bss_8[no].unk0A, 0, 2.0f);
            Hu3DModelClusterAttrSet(lbl_1_bss_8[no].unk0A, 0, HU3D_CLUSTER_ATTR_LOOP);
            Hu3DModelRotSet(lbl_1_bss_8[no].unk0A, 0.0f, HuAtan(pos.x, pos.z), 0.0f);
            pos.x = 2000.0f;
            pos.z = 2000.0f;
            MgActorPosSetRaw(actor, &pos);
            Hu3DModelPosSetV(actor->mdlId, &pos);
        }
    }
}

/* the players' narrow hook: it returns no value, though the hook type is int */
void fn_1_4378(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b)
{
    HuVecF pos;
    HuVecF pos2;
    HuVecF dir;
    HuVecF vel;
    HuVecF vel2; /* never set */
    MGPLAYER *player;
    s16 no;
    s16 no2;
    s32 idx;
    float rotY;

    no = a->paramB;
    player = lbl_1_bss_8[no].player;
    if (a->paramB < 4) {
        if (b->paramB >= 52 && b->paramB < 100) {
            if (lbl_1_bss_8[no].unk10 != 0) {
                return;
            }
            MgActorPosGet(lbl_1_bss_8[no].player->actor, &pos);
            idx = b->paramB - 52;
            MgActorPosGet(lbl_1_bss_604[idx / 8][idx % 8].blastActor, &pos2);
            fn_1_40F8(no, 3);
            dir.x = pos.x - pos2.x;
            dir.y = 0.0f;
            dir.z = pos.z - pos2.z;
            rotY = HuAtan(dir.z, dir.x);
            MgActorRotYSet(lbl_1_bss_8[no].player->actor, 360.0f - rotY);
            lbl_1_bss_8[no].unk2C = rotY;
        } else if (b->paramB < 4) {
            no2 = b->paramB;
            if (lbl_1_bss_8[no].unk14 != -500.0f) {
                MgActorPosGet(lbl_1_bss_8[no].player->actor, &pos);
                MgActorPosGet(lbl_1_bss_8[no2].player->actor, &pos2);
                dir.x = pos2.x - pos.x;
                dir.y = 0.0f;
                dir.z = pos2.z - pos.z;
                vel.x = HuSin(lbl_1_bss_8[no].unk14 - 45.0f);
                vel.y = 0.0f;
                vel.z = -HuCos(lbl_1_bss_8[no].unk14 - 45.0f);
                if (VECDotProduct(&dir, &vel) > 0.0f) {
                    lbl_1_bss_8[no].unk14 += 5.0f;
                }
                if (VECDotProduct(&dir, &vel2) > 0.0f) {
                    lbl_1_bss_8[no].unk18 += 5.0f;
                }
            }
        } else if (b->paramB >= 4 && b->paramB < 52) {
            MgActorPosGet(lbl_1_bss_8[no].player->actor, &pos);
            idx = b->paramB - 4;
            MgActorPosGet(lbl_1_bss_604[idx / 8][idx % 8].actor, &pos2);
            dir.x = pos2.x - pos.x;
            dir.y = 0.0f;
            dir.z = pos2.z - pos.z;
            vel.x = HuSin(lbl_1_bss_8[no].unk14 - 45.0f);
            vel.y = 0.0f;
            vel.z = -HuCos(lbl_1_bss_8[no].unk14 - 45.0f);
            lbl_1_bss_8[no].unk24_3 = 1;
            if (VECDotProduct(&dir, &vel) > 0.0f) {
                lbl_1_bss_8[no].unk14 += 30.0f;
            }
        }
    }
    lbl_1_bss_8[no].unk24_4 = 0;
}

void fn_1_4A40(void)
{
    s16 playerNo;
    s32 i;

    playerNo = 0;
    for (i = 0; i < 4; i++) {
        if (GwPlayerConf[i].grpNo == 0) {
            playerNo = i;
            break;
        }
    }
    fn_1_125C(playerNo);
    fn_1_194C(playerNo);
}

u16 fn_1_4C60(void)
{
    M666_BOSS *boss = &lbl_1_bss_98;
    s16 delay[4] = { 180, 120, 60, 30 };

    if (boss->unk1A) {
        boss->unk1A--;
        return 0;
    }
    boss->unk1A = delay[boss->comDif] + frandmod(delay[boss->comDif]);
    return lbl_1_data_7DC[frandmod(11)];
}

void fn_1_4D20(void)
{
    M666_BOSS *boss = &lbl_1_bss_98;
    u16 word = 0;
    float maxTime;
    s16 no;

    if (boss->unk16 == 0) {
        if (lbl_1_bss_E38 == 0) {
            if (boss->comDif == -1) {
                word = lbl_1_bss_2;
            } else {
                word = fn_1_4C60();
            }
        }
    } else {
        maxTime = CharMotionMaxTimeGet(boss->charNo);
        if (CharMotionTimeGet(boss->charNo) >= maxTime) {
            boss->unk16 = 0;
            fn_1_1004(0, 8.0f);
            fn_1_5654(boss->unk18);
        }
    }
    no = -1;
    if (word != 0) {
        switch (word) {
            case 1:
            case 2:
            case 3:
            case 4:
            case 5:
            case 6:
            case 7:
            case 8:
            case 9:
                fn_1_5580(word);
                break;
            case 10:
                fn_1_C630();
                break;
            default:
                fn_1_5580(100);
                break;
        }
        lbl_1_bss_2 = 0;
    }
}

void fn_1_4F24(void)
{
    s16 sideTbl[3] = { 0, 1, 3 };
    s32 sprFile[10] = {
        DATANUM(DATA_m666, 0x3C), DATANUM(DATA_m666, 0x3D), DATANUM(DATA_m666, 0x3E), DATANUM(DATA_m666, 0x3F),
        DATANUM(DATA_m666, 0x40), DATANUM(DATA_m666, 0x41), DATANUM(DATA_m666, 0x42), DATANUM(DATA_m666, 0x43),
        DATANUM(DATA_m666, 0x44), DATANUM(DATA_m666, 0x45),
    };
    ANIMDATA *anim[10];
    s32 i;
    s32 j;
    s16 mdlId;
    s16 grpId;
    s16 motId;

    for (i = 0; i < 10; i++) {
        anim[i] = HuSprAnimDataRead(sprFile[i]);
    }
    for (i = 0; i < 3; i++) {
        mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_m666, 0x1A), HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelPosSetV(mdlId, &lbl_1_data_1A8[i]);
        Hu3DModelShadowSet(mdlId);
        Hu3DModelRotSet(mdlId, 0.0f, lbl_1_data_1CC[i], 0.0f);
        for (j = 0; j < 7; j++) {
            motId = Hu3DJointMotionData(mdlId, lbl_1_data_1D8[j].dataNum);
            lbl_1_bss_D84[i].motId[j] = motId;
        }
        Hu3DMotionSet(mdlId, lbl_1_bss_D84[i].motId[0]);
        Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
        lbl_1_bss_D84[i].mdlId = mdlId;
        lbl_1_bss_D84[i].unk16 = sideTbl[i];
        lbl_1_bss_D84[i].unk20 = lbl_1_data_1CC[i];
        lbl_1_bss_D84[i].unk14 = -1;
        grpId = HuSprGrpCreate(10);
        lbl_1_bss_D84[i].unk10 = grpId;
        for (j = 0; j < 10; j++) {
            HuSprGrpMemberSet(grpId, j, HuSprCreate(anim[j], 10000, 0));
            HuSprAttrSet(grpId, j, HUSPR_ATTR_DISPOFF);
        }
    }
}

void fn_1_51F4(s16 no)
{
    M666_OBJD84 *obj = &lbl_1_bss_D84[no];

    Hu3DMotionShiftSet(obj->mdlId, obj->motId[0], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
    obj->unk12 = 0;
}

void fn_1_5264(s16 no)
{
    M666_OBJD84 *obj = &lbl_1_bss_D84[no];

    Hu3DMotionShiftSet(obj->mdlId, obj->motId[4], 0.0f, 8.0f, HU3D_MOTATTR_NONE);
    obj->unk12 = 3;
    lbl_1_bss_DC[obj->unk14].unk02 = 2;
}

void fn_1_52EC(s16 no)
{
    M666_OBJD84 *obj = &lbl_1_bss_D84[no];

    Hu3DMotionShiftSet(obj->mdlId, obj->motId[1], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
    obj->unk12 = 2;
}

s16 fn_1_535C(s16 placeNo)
{
    HuVecF pos;
    M666_OBJD84 *obj;
    s32 i;
    s16 side;
    s16 no;
    float angle;
    float maxCos;

    if (placeNo == 0) {
        return -1;
    }
    side = 0;
    maxCos = -1.0f;
    no = -1;
    for (i = 0; i < 3; i++) {
        obj = &lbl_1_bss_D84[i];
        if (obj->unk12 == 0) {
            Hu3DModelPosGet(lbl_1_bss_D84[i].mdlId, &pos);
            angle = HuAtan(pos.z, pos.x);
            obj->unk1C = angle - 45.0f;
            angle -= lbl_1_bss_E14[placeNo - 1];
            if (HuCos(angle) >= maxCos) {
                maxCos = HuCos(angle);
                no = i;
                while (angle >= 180.0f) {
                    angle -= 360.0f;
                }
                while (angle < -180.0f) {
                    angle += 360.0f;
                }
                if (angle >= 0.0f) {
                    side = 1;
                } else {
                    side = 0;
                }
            }
        }
    }
    if (no != -1) {
        lbl_1_bss_D84[no].unk18 = side;
    }
    return no;
}

void fn_1_5580(s16 word)
{
    if (word <= 9) {
        fn_1_1004(2, 8.0f);
    } else {
        fn_1_1004(3, 8.0f);
    }
    lbl_1_bss_98.unk16 = 1;
    lbl_1_bss_98.unk18 = word;
}

void fn_1_5654(s16 word)
{
    s32 i;
    s16 no;

    if (word <= 9) {
        no = fn_1_535C(word);
        if (no != -1) {
            OSReport("near heiho:%d\n", no);
            if (!fn_1_CB8C(word - 1, no)) {
                HuAudFXPlayPan(0x87D, 64.0 - 32.0 * HuSin(lbl_1_bss_D84[no].unk1C));
                lbl_1_bss_D84[no].unk12 = 1;
                lbl_1_bss_DC[lbl_1_bss_D84[no].unk14].unk02 = 0;
                lbl_1_bss_DC[lbl_1_bss_D84[no].unk14].unk04 = -1;
                lbl_1_bss_D84[no].unk14 = word - 1;
                Hu3DMotionShiftSet(lbl_1_bss_D84[no].mdlId, lbl_1_bss_D84[no].motId[2], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
                HuSprAttrReset(lbl_1_bss_D84[no].unk10, word - 1, HUSPR_ATTR_DISPOFF);
                lbl_1_bss_DC[word - 1].unk02 = 1;
                lbl_1_bss_DC[word - 1].unk08 = HuAudFXPlay(0x881);
                lbl_1_bss_DC[word - 1].unk04 = no;
            } else {
                for (i = 0; i < 3; i++) {
                    if (lbl_1_bss_D84[i].unk12 == 0) {
                        lbl_1_bss_D84[i].unk12 = 6;
                        lbl_1_bss_D84[i].unk1A = 60;
                        HuSprAttrReset(lbl_1_bss_D84[i].unk10, 9, HUSPR_ATTR_DISPOFF);
                        Hu3DMotionShiftSet(lbl_1_bss_D84[i].mdlId, lbl_1_bss_D84[i].motId[6], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
                        HuAudFXPlay(0x885);
                    }
                }
            }
        }
    } else {
        for (i = 0; i < 3; i++) {
            if (lbl_1_bss_D84[i].unk12 == 0) {
                lbl_1_bss_D84[i].unk12 = 6;
                lbl_1_bss_D84[i].unk1A = 60;
                HuSprAttrReset(lbl_1_bss_D84[i].unk10, 9, HUSPR_ATTR_DISPOFF);
                Hu3DMotionShiftSet(lbl_1_bss_D84[i].mdlId, lbl_1_bss_D84[i].motId[6], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
                HuAudFXPlay(0x885);
            }
        }
    }
}

void fn_1_5A78(void)
{
    s32 i;
    s32 j;
    HuVecF pos;
    HuVecF pos2;

    for (i = 0; i < 3; i++) {
        Hu3DModelPosGet(lbl_1_bss_D84[i].mdlId, &pos);
        for (j = 0; j < 3; j++) {
            if (i != j) {
                Hu3DModelPosGet(lbl_1_bss_D84[j].mdlId, &pos2);
                if (sqrtf(VECSquareDistance(&pos, &pos2)) > 100.0f) {
                    continue;
                }
                if (lbl_1_bss_D84[j].unk12 == 3) {
                    continue;
                }
                switch (lbl_1_bss_D84[j].unk16) {
                    case 0:
                        if (pos2.z > pos.z) {
                            pos2.z += 5.0f;
                        } else if (pos2.z == -680.0f && pos.z == -680.0f) {
                            pos2.z += 5.0f;
                        } else {
                            pos2.z -= 5.0f;
                        }
                        if (pos2.z < -680.0f) {
                            pos2.z = -680.0f;
                        }
                        if (pos2.z > -550.0f) {
                            pos2.z = -550.0f;
                        }
                        break;
                    case 2:
                        if (pos2.z < pos.z) {
                            pos2.z -= 5.0f;
                        } else if (pos2.z == 680.0f && pos.z == 680.0f) {
                            pos2.z -= 5.0f;
                        } else {
                            pos2.z += 5.0f;
                        }
                        if (pos2.z > 680.0f) {
                            pos2.z = 680.0f;
                        }
                        if (pos2.z < 550.0f) {
                            pos2.z = 550.0f;
                        }
                        break;
                    case 1:
                        if (pos2.x < pos.x) {
                            pos2.x -= 5.0f;
                        } else if (pos2.x == 680.0f && pos.x == 680.0f) {
                            pos2.x -= 5.0f;
                        } else {
                            pos2.x += 5.0f;
                        }
                        if (pos2.x > 680.0f) {
                            pos2.x = 680.0f;
                        }
                        if (pos2.x < 550.0f) {
                            pos2.x = 550.0f;
                        }
                        break;
                    case 3:
                        if (pos2.x > pos.x) {
                            pos2.x += 5.0f;
                        } else if (pos2.x == -680.0f && pos.x == -680.0f) {
                            pos2.x += 5.0f;
                        } else {
                            pos2.x -= 5.0f;
                        }
                        if (pos2.x < -680.0f) {
                            pos2.x = -680.0f;
                        }
                        if (pos2.x > -550.0f) {
                            pos2.x = -550.0f;
                        }
                        break;
                }
                Hu3DModelPosSetV(lbl_1_bss_D84[j].mdlId, &pos2);
            }
        }
        Hu3DModelPosSetV(lbl_1_bss_D84[i].mdlId, &pos);
    }
}

void fn_1_6030(int no)
{
    M666_OBJD84 *obj = &lbl_1_bss_D84[no];
    s16 side = lbl_1_data_728[obj->unk14].side;
    HuVecF pos;

    Hu3DModelPosGet(obj->mdlId, &pos);
    if (obj->unk18 == 0) {
        switch (obj->unk16) {
            case 0:
                if (obj->unk20 == 90.0f) {
                    pos.x += 5.0f;
                } else if (obj->unk20 <= 90.0f && obj->unk20 >= -90.0f) {
                    obj->unk20 += 5.0f;
                } else {
                    obj->unk20 -= 5.0f;
                }
                if (obj->unk16 == side) {
                    if (pos.x >= lbl_1_data_728[obj->unk14].pos.x) {
                        pos.x = lbl_1_data_728[obj->unk14].pos.x;
                        fn_1_52EC(no);
                    }
                } else if (pos.x >= 600.0f) {
                    pos.x = 600.0f;
                    obj->unk16 = 1;
                }
                break;
            case 1:
                if (obj->unk20 == 0.0f) {
                    pos.z += 5.0f;
                } else if (obj->unk20 >= 0.0f && obj->unk20 <= 180.0f) {
                    obj->unk20 -= 5.0f;
                } else {
                    obj->unk20 += 5.0f;
                }
                if (obj->unk16 == side) {
                    if (pos.z >= lbl_1_data_728[obj->unk14].pos.z) {
                        pos.z = lbl_1_data_728[obj->unk14].pos.z;
                        fn_1_52EC(no);
                    }
                } else if (pos.z >= 600.0f) {
                    pos.z = 600.0f;
                    obj->unk16 = 2;
                }
                break;
            case 2:
                if (obj->unk20 == -90.0f) {
                    pos.x -= 5.0f;
                } else if (obj->unk20 <= 90.0f && obj->unk20 >= -90.0f) {
                    obj->unk20 -= 5.0f;
                } else {
                    obj->unk20 += 5.0f;
                }
                if (obj->unk16 == side) {
                    if (pos.x <= lbl_1_data_728[obj->unk14].pos.x) {
                        pos.x = lbl_1_data_728[obj->unk14].pos.x;
                        fn_1_52EC(no);
                    }
                } else if (pos.x <= -600.0f) {
                    pos.x = -600.0f;
                    obj->unk16 = 3;
                }
                break;
            case 3:
                if (obj->unk20 == 180.0f) {
                    pos.z -= 5.0f;
                } else if (obj->unk20 >= 0.0f && obj->unk20 <= 180.0f) {
                    obj->unk20 += 5.0f;
                } else {
                    obj->unk20 -= 5.0f;
                }
                if (obj->unk16 == side) {
                    if (pos.z <= lbl_1_data_728[obj->unk14].pos.z) {
                        pos.z = lbl_1_data_728[obj->unk14].pos.z;
                        fn_1_52EC(no);
                    }
                } else if (pos.z <= -600.0f) {
                    pos.z = -600.0f;
                    obj->unk16 = 0;
                }
                break;
        }
    } else {
        switch (obj->unk16) {
            case 0:
                if (obj->unk20 == -90.0f) {
                    pos.x -= 5.0f;
                } else if (obj->unk20 <= 90.0f && obj->unk20 >= -90.0f) {
                    obj->unk20 -= 5.0f;
                } else {
                    obj->unk20 += 5.0f;
                }
                if (obj->unk16 == side) {
                    if (pos.x <= lbl_1_data_728[obj->unk14].pos.x) {
                        pos.x = lbl_1_data_728[obj->unk14].pos.x;
                        fn_1_52EC(no);
                    }
                } else if (pos.x <= -600.0f) {
                    pos.x = -600.0f;
                    obj->unk16 = 3;
                }
                break;
            case 1:
                if (obj->unk20 == 180.0f) {
                    pos.z -= 5.0f;
                } else if (obj->unk20 >= 0.0f && obj->unk20 <= 180.0f) {
                    obj->unk20 += 5.0f;
                } else {
                    obj->unk20 -= 5.0f;
                }
                if (obj->unk16 == side) {
                    if (pos.z <= lbl_1_data_728[obj->unk14].pos.z) {
                        pos.z = lbl_1_data_728[obj->unk14].pos.z;
                        fn_1_52EC(no);
                    }
                } else if (pos.z <= -600.0f) {
                    pos.z = -600.0f;
                    obj->unk16 = 0;
                }
                break;
            case 2:
                if (obj->unk20 == 90.0f) {
                    pos.x += 5.0f;
                } else if (obj->unk20 <= 90.0f && obj->unk20 >= -90.0f) {
                    obj->unk20 += 5.0f;
                } else {
                    obj->unk20 -= 5.0f;
                }
                if (obj->unk16 == side) {
                    if (pos.x >= lbl_1_data_728[obj->unk14].pos.x) {
                        pos.x = lbl_1_data_728[obj->unk14].pos.x;
                        fn_1_52EC(no);
                    }
                } else if (pos.x >= 600.0f) {
                    pos.x = 600.0f;
                    obj->unk16 = 1;
                }
                break;
            case 3:
                if (obj->unk20 == 0.0f) {
                    pos.z += 5.0f;
                } else if (obj->unk20 >= 0.0f && obj->unk20 <= 180.0f) {
                    obj->unk20 -= 5.0f;
                } else {
                    obj->unk20 += 5.0f;
                }
                if (obj->unk16 == side) {
                    if (pos.z >= lbl_1_data_728[obj->unk14].pos.z) {
                        pos.z = lbl_1_data_728[obj->unk14].pos.z;
                        fn_1_52EC(no);
                    }
                } else if (pos.z >= 600.0f) {
                    pos.z = 600.0f;
                    obj->unk16 = 2;
                }
                break;
        }
    }
    while (obj->unk20 > 180.0f) {
        obj->unk20 -= 360.0f;
    }
    while (obj->unk20 <= -180.0f) {
        obj->unk20 += 360.0f;
    }
    Hu3DModelPosSetV(obj->mdlId, &pos);
    Hu3DModelRotSet(obj->mdlId, 0.0f, obj->unk20, 0.0f);
}

/* @@PART2@@ */
/* @@END@@ */
