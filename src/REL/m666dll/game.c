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
u32 lbl_1_data_6B0[16] = {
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
s16 lbl_1_data_7DC[11] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 100 };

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
    s16 playerNo;

    MgSeqWinnerSet(lbl_1_bss_98.charNo, CHARNO_NONE, CHARNO_NONE, CHARNO_NONE);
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

    MgSeqWinnerSet(lbl_1_bss_8[0].charNo, lbl_1_bss_8[1].charNo, lbl_1_bss_8[2].charNo, CHARNO_NONE);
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
    param.narrowHook = fn_1_4378;
    param.correctHookParam = 0;
    param.correctHook = NULL;
    for (i = no = 0; i < 4; i++) {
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
    MGACTOR *actor;
    M666_OBJE3C *obj;
    s32 i;
    s32 j;
    s32 col;
    s32 row;
    float rotY;

    if (MgSeqModeGet() != MGSEQ_MODE_MAIN) {
        return;
    }
    actor = lbl_1_bss_8[no].player->actor;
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
                Hu3DModelPosGet(lbl_1_bss_148[i][j].mdlId, &objPos);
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
        obj = &lbl_1_bss_E3C[i];
        Hu3DModelPosGet(obj->mdlId, &objPos);
        if (objPos.y >= 150.0f) {
            continue;
        }
        if (obj->unk08 != 1) {
            continue;
        }
        if (pos.x + 40.0f > objPos.x - 100.0f && pos.x - 40.0f < objPos.x + 100.0f && pos.z + 40.0f > objPos.z - 100.0f
            && pos.z - 40.0f < objPos.z + 100.0f) {
            fn_1_40F8(no, 1);
            obj->unk10 = 1;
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

/* @@PART2@@ */
/* @@END@@ */
