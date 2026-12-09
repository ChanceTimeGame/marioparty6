/* @@HEAD@@ */
#include "REL/m637dll/m637.h"
#include "math.h"

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

/* .bss is laid out in reverse definition order */
s32 lbl_1_bss_374;
s32 lbl_1_bss_370;
s32 lbl_1_bss_36C;
s32 lbl_1_bss_368;
s32 lbl_1_bss_364;
s32 lbl_1_bss_360;
s32 lbl_1_bss_35C;
s32 lbl_1_bss_358;
s32 lbl_1_bss_354;
s32 lbl_1_bss_350;
MGTIMER *lbl_1_bss_34C;
OM_CAMERA_VIEW lbl_1_bss_330;
M637_CHAR lbl_1_bss_2A0[4];
s32 lbl_1_bss_290[4];
M637_TEAM lbl_1_bss_1D0[2];
M637_BOARD lbl_1_bss_118[2];
s32 lbl_1_bss_114;
s32 lbl_1_bss_110;
HU3D_MODELID lbl_1_bss_10E;
HU3D_MODELID lbl_1_bss_10C;
HU3D_MODELID lbl_1_bss_10A;
HU3D_MOTIONID lbl_1_bss_108;
s32 lbl_1_bss_104;
float lbl_1_bss_100;
float lbl_1_bss_F8[2];
M637_EFFECT lbl_1_bss_B8[2];
M637_PLAYER lbl_1_bss_8[4];
OMOBJMAN *lbl_1_bss_4;
s32 lbl_1_bss_0;

MGSEQ_PARAM lbl_1_data_0 = {
    0,
    1,
    fn_1_F0,
    fn_1_334,
    fn_1_3B8,
    fn_1_3DC,
    fn_1_418,
    fn_1_488,
    fn_1_50C,
    fn_1_510,
    fn_1_514,
};

u32 lbl_1_data_28[9] = {
    DATANUM(DATA_mariomot, 0x00),
    DATANUM(DATA_mariomot, 0x01),
    DATANUM(DATA_mariomot, 0x02),
    DATANUM(DATA_mario, 0x6A),
    DATANUM(DATA_mario, 0x6B),
    DATANUM(DATA_mariomot, 0x24),
    DATANUM(DATA_mariomot, 0x25),
    DATANUM(DATA_mariomot, 0x26),
    DATANUM(DATA_mariomot, 0x28),
};

s32 lbl_1_data_4C[4] = { 12, 7, 2, 0 };

s32 lbl_1_data_5C[3] = { 15, 25, 1 };

char lbl_1_data_68[] = "itemhook_sao";

/* @@PART1@@ */
int _prolog(void)
{
    const VoidFunc *ctors = _ctors;
    while (*ctors != 0) {
        (**ctors)();
        ctors++;
    }
    ObjectSetup();
    return 0;
}

void _epilog(void)
{
    const VoidFunc *dtors = _dtors;
    while (*dtors != 0) {
        (**dtors)();
        dtors++;
    }
}

void ObjectSetup(void)
{
    lbl_1_bss_4 = omInitObjMan(200, 0x2000);
    omGameSysInit(lbl_1_bss_4);
    MgSeqCreate(&lbl_1_data_0);
}

void fn_1_F0(s16 mode, s16 frameNo)
{
    HuVecF shadowPos = { 0.0f, 3000.0f, 500.0f };
    HuVecF shadowUp = { 0.0f, 1.0f, 0.0f };
    HuVecF shadowTarget = { 0.0f, 0.0f, 0.0f };
    HuVecF lightPos = { 0.0f, 1000.0f, 5000.0f };
    HuVecF lightDir = { 0.0f, -1.0f, -1.0f };
    GXColor lightColor = { 255, 255, 255, 255 };
    HU3D_LIGHTID lightId;

    Hu3DCameraCreate(HU3D_CAM0);
    Hu3DCameraViewportSet(HU3D_CAM0, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraPerspectiveSet(HU3D_CAM0, 45.0f, 20.0f, 30000.0f, 1.2f);
    omAddObjEx(lbl_1_bss_4, 0x7FDA, 0, 0, -1, omOutView);
    fn_1_1110(0);
    lightId = Hu3DGLightCreateV(&lightPos, &lightDir, &lightColor);
    Hu3DGLightStaticSet(lightId, TRUE);
    Hu3DGLightInfinitytSet(lightId);
    Hu3DShadowCreate(30.0f, 20.0f, 10000.0f);
    Hu3DShadowColSet(0, 0, 0);
    Hu3DShadowTPLvlSet(0.5f);
    Hu3DShadowPosSet(&shadowPos, &shadowUp, &shadowTarget);
    fn_1_548();
    lbl_1_bss_0 = 0;
    MgSeqModeNext();
}

void fn_1_334(s16 mode, s16 frameNo)
{
    fn_1_A54();
    lbl_1_bss_0++;
    if (lbl_1_bss_0 == 240 - fn_1_1814()) {
        fn_1_1110(1);
    }
    if (lbl_1_bss_0 >= 240 - fn_1_1814()) {
        fn_1_1464(1);
    }
}

void fn_1_3B8(s16 mode, s16 frameNo)
{
    fn_1_1464(2);
}

void fn_1_3DC(s16 mode, s16 frameNo)
{
    if (fn_1_65C()) {
        lbl_1_bss_0 = 0;
        MgSeqModeNext();
    }
}

void fn_1_418(s16 mode, s16 frameNo)
{
    fn_1_B94();
    lbl_1_bss_0++;
    if (lbl_1_bss_0 <= fn_1_1814()) {
        fn_1_1464(-1);
    } else {
        lbl_1_bss_0 = fn_1_1814();
    }
}

void fn_1_488(s16 mode, s16 frameNo)
{
    if (lbl_1_bss_0 == fn_1_1814()) {
        lbl_1_bss_0 = fn_1_1110(2);
    }
    if (--lbl_1_bss_0 <= 0) {
        lbl_1_bss_0 = 0;
        fn_1_E4C();
        MgSeqModeNext();
    }
}

void fn_1_50C(s16 mode, s16 frameNo)
{
}

void fn_1_510(s16 mode, s16 frameNo)
{
}

void fn_1_514(s16 mode, s16 frameNo)
{
    HuAudAllStop();
    Hu3DModelAllKill();
    Hu3DLightAllKill();
    omOvlReturnEx(1, 1);
}

void fn_1_548(void)
{
    fn_1_181C();
    lbl_1_bss_1D0[0].unk18[0] = lbl_1_bss_1D0[1].unk18[0] = lbl_1_bss_118[0].unk48 = frandmod(8);
    lbl_1_bss_1D0[0].unk18[1] = lbl_1_bss_1D0[1].unk18[1] = lbl_1_bss_118[1].unk48 = frandmod(8);
    fn_1_1CF0();
    fn_1_2D7C();
    fn_1_3460();
    lbl_1_bss_374 = 0;
    lbl_1_bss_370 = 0;
    lbl_1_bss_36C = -1;
    lbl_1_bss_364 = 0;
    lbl_1_bss_360 = 0;
    lbl_1_bss_35C = 0;
    lbl_1_bss_358 = 0;
    lbl_1_bss_354 = 0;
    lbl_1_bss_350 = -1;
}

s32 fn_1_65C(void)
{
    s32 i;
    s32 result = FALSE;

    switch (lbl_1_bss_374) {
        case 0:
            if (lbl_1_bss_36C == -1) {
                lbl_1_bss_36C = 1;
            }
            if (lbl_1_bss_36C != 0) {
                fn_1_5914(1);
            }
            if (fn_1_4C24(lbl_1_bss_36C * 5 + 10)) {
                lbl_1_bss_34C = MgTimerCreate(0);
                MgTimerParamSet(lbl_1_bss_34C, 900, 0, 0);
                MgTimerPosSet(lbl_1_bss_34C, 288.0f, 410.0f);
                lbl_1_bss_36C = 0;
                lbl_1_bss_374++;
                HuAudFXPlay(1881);
            }
            break;
        case 1:
            MgTimerModeOnSet(lbl_1_bss_34C, 1);
            for (i = 0; i < 4; i++) {
                lbl_1_bss_8[i].unk04 = 0;
                lbl_1_bss_8[i].unk0C = lbl_1_data_4C[lbl_1_bss_8[i].comDif];
                omVibrate(i, 20, 7, 3);
            }
            lbl_1_bss_374++;
            break;
        case 2:
            fn_1_6BD4();
            if (MgTimerDoneCheck(lbl_1_bss_34C)) {
                lbl_1_bss_368 = 0;
                lbl_1_bss_370++;
                lbl_1_bss_374 += 3;
            } else if (fn_1_36E8(1)) {
                lbl_1_bss_368 = 0;
                MgTimerModeOffSet(lbl_1_bss_34C);
                lbl_1_bss_370++;
                lbl_1_bss_374++;
            }
            break;
        case 3:
            if (fn_1_36E8(0) && fn_1_603C()) {
                lbl_1_bss_374++;
            }
            break;
        case 4:
            if (lbl_1_bss_370 == 5 || lbl_1_bss_2A0[0].unk20 == 3 || lbl_1_bss_2A0[2].unk20 == 3) {
                MgTimerKill(lbl_1_bss_34C);
                result = TRUE;
                HuAudSStreamFadeOut(lbl_1_bss_350, 100);
            } else if (fn_1_4C24(5)) {
                MgTimerKill(lbl_1_bss_34C);
                lbl_1_bss_374 = 0;
            }
            break;
        case 5:
            if (fn_1_36E8(0) && fn_1_65A0()) {
                lbl_1_bss_374--;
            }
            break;
    }
    return result;
}

void fn_1_A54(void)
{
    if (lbl_1_bss_364 == 0) {
        lbl_1_bss_354 = 1;
        if (++lbl_1_bss_360 < 60) {
            lbl_1_bss_1D0[0].unk10[0] = 4.0f;
            lbl_1_bss_1D0[0].unk10[1] = 4.0f;
        }
        if (fn_1_36E8(0)) {
            lbl_1_bss_364++;
            lbl_1_bss_360 = 0;
        }
    } else {
        lbl_1_bss_354 = 2;
        if (++lbl_1_bss_360 < 60) {
            lbl_1_bss_1D0[0].unk10[0] = -4.0f;
            lbl_1_bss_1D0[0].unk10[1] = -4.0f;
        }
        fn_1_36E8(0);
    }
}

void fn_1_B94(void)
{
    s32 playerNo1;
    s32 playerNo2;
    s32 playerNo3;
    s32 playerNo4;

    fn_1_36E8(0);
    if (lbl_1_bss_2A0[0].unk20 > lbl_1_bss_2A0[2].unk20) {
        MgSeqWinnerSet(GwPlayerConf[lbl_1_bss_290[0]].charNo, GwPlayerConf[lbl_1_bss_290[1]].charNo, -1, -1);
        playerNo1 = lbl_1_bss_290[0];
        if (!_CheckFlag(FLAG_MG_PRACTICE)) {
            GwPlayer[playerNo1].mgCoinBonus = 10;
        }
        playerNo2 = lbl_1_bss_290[1];
        if (!_CheckFlag(FLAG_MG_PRACTICE)) {
            GwPlayer[playerNo2].mgCoinBonus = 10;
        }
        CharModelVoiceFlagSet(GwPlayerConf[lbl_1_bss_290[0]].charNo, TRUE);
        CharModelVoiceFlagSet(GwPlayerConf[lbl_1_bss_290[1]].charNo, TRUE);
    } else if (lbl_1_bss_2A0[0].unk20 < lbl_1_bss_2A0[2].unk20) {
        MgSeqWinnerSet(GwPlayerConf[lbl_1_bss_290[2]].charNo, GwPlayerConf[lbl_1_bss_290[3]].charNo, -1, -1);
        playerNo3 = lbl_1_bss_290[2];
        if (!_CheckFlag(FLAG_MG_PRACTICE)) {
            GwPlayer[playerNo3].mgCoinBonus = 10;
        }
        playerNo4 = lbl_1_bss_290[3];
        if (!_CheckFlag(FLAG_MG_PRACTICE)) {
            GwPlayer[playerNo4].mgCoinBonus = 10;
        }
        CharModelVoiceFlagSet(GwPlayerConf[lbl_1_bss_290[2]].charNo, TRUE);
        CharModelVoiceFlagSet(GwPlayerConf[lbl_1_bss_290[3]].charNo, TRUE);
    } else {
        MgSeqWinnerSet(-1, -1, -1, -1);
    }
}

void fn_1_E4C(void)
{
    if (lbl_1_bss_2A0[0].unk20 > lbl_1_bss_2A0[2].unk20) {
        CharMotionShiftSet(GwPlayerConf[lbl_1_bss_290[0]].charNo, lbl_1_bss_2A0[0].motId[7], 0.0f, 8.0f, 0);
        CharMotionShiftSet(GwPlayerConf[lbl_1_bss_290[1]].charNo, lbl_1_bss_2A0[1].motId[7], 0.0f, 8.0f, 0);
    } else if (lbl_1_bss_2A0[0].unk20 < lbl_1_bss_2A0[2].unk20) {
        CharMotionShiftSet(GwPlayerConf[lbl_1_bss_290[2]].charNo, lbl_1_bss_2A0[2].motId[7], 0.0f, 8.0f, 0);
        CharMotionShiftSet(GwPlayerConf[lbl_1_bss_290[3]].charNo, lbl_1_bss_2A0[3].motId[7], 0.0f, 8.0f, 0);
    } else {
        CharMotionShiftSet(GwPlayerConf[lbl_1_bss_290[0]].charNo, lbl_1_bss_2A0[0].motId[8], 0.0f, 8.0f, 0);
        CharMotionShiftSet(GwPlayerConf[lbl_1_bss_290[1]].charNo, lbl_1_bss_2A0[1].motId[8], 0.0f, 8.0f, 0);
        CharMotionShiftSet(GwPlayerConf[lbl_1_bss_290[2]].charNo, lbl_1_bss_2A0[2].motId[8], 0.0f, 8.0f, 0);
        CharMotionShiftSet(GwPlayerConf[lbl_1_bss_290[3]].charNo, lbl_1_bss_2A0[3].motId[8], 0.0f, 8.0f, 0);
    }
}

s32 fn_1_1110(s32 mode)
{
    s32 time = 0;
    s32 moveF = FALSE;

    if (mode == 0) {
        lbl_1_bss_330.center = (HuVecF){ -400.0f, -20.0f, 0.0f };
        lbl_1_bss_330.rot = (HuVecF){ 0.0f, 40.0f, 0.0f };
        lbl_1_bss_330.zoom = 1000.0f;
        omCameraViewSet(&lbl_1_bss_330);
    } else if (mode == 1) {
        lbl_1_bss_330.center = (HuVecF){ 0.0f, 0.0f, 0.0f };
        lbl_1_bss_330.rot = (HuVecF){ -3.5511f, 0.0f, 0.0f };
        lbl_1_bss_330.zoom = 1550.0f;
        moveF = TRUE;
    } else if (mode == 2) {
        if (lbl_1_bss_2A0[0].unk20 > lbl_1_bss_2A0[2].unk20) {
            lbl_1_bss_330.center = (HuVecF){ -400.0f, -20.0f, 0.0f };
            lbl_1_bss_330.rot = (HuVecF){ -15.0f, 40.0f, 0.0f };
            lbl_1_bss_330.zoom = 800.0f;
            moveF = TRUE;
        } else if (lbl_1_bss_2A0[0].unk20 < lbl_1_bss_2A0[2].unk20) {
            lbl_1_bss_330.center = (HuVecF){ 400.0f, -20.0f, 0.0f };
            lbl_1_bss_330.rot = (HuVecF){ -15.0f, -40.0f, 0.0f };
            lbl_1_bss_330.zoom = 800.0f;
            moveF = TRUE;
        }
    }
    if (moveF) {
        omCameraViewMoveSimple(&lbl_1_bss_330, 100);
        time = 100;
    }
    return time;
}

void fn_1_1464(s32 mode)
{
    s32 i;
    s32 j;
    HuVecF pos;

    if (mode != 0) {
        if (mode == 1) {
            if (++lbl_1_bss_35C == 56) {
                HuAudFXPlay(1876);
            }
            lbl_1_bss_100 = 650.0 * sin(M_PI * lbl_1_bss_F8[0] / 180.0);
            Hu3DModelPosSet(lbl_1_bss_10C, 0.0f, 950.0f - lbl_1_bss_100, -300.0f);
            lbl_1_bss_F8[0] += 0.9f;
        } else if (mode == 2) {
            if (lbl_1_bss_F8[1] <= 90.0f) {
                lbl_1_bss_100 = 50.0 * sin(M_PI * lbl_1_bss_F8[1] / 180.0);
                Hu3DModelPosSet(lbl_1_bss_10C, 0.0f, 300.0f + lbl_1_bss_100, -300.0f);
                lbl_1_bss_F8[1] += 1.125f;
                if (lbl_1_bss_F8[1] > 90.0f) {
                    lbl_1_bss_100 = 600.0f;
                }
            }
            if (lbl_1_bss_350 == -1) {
                lbl_1_bss_350 = HuAudBGMPlay(83);
            }
        } else {
            lbl_1_bss_100 -= 6.0f;
            Hu3DModelPosSet(lbl_1_bss_10C, 0.0f, 950.0f - lbl_1_bss_100, -300.0f);
        }
    }
    Hu3DModelObjPosGet(lbl_1_bss_10C, lbl_1_data_68, &pos);
    pos.y -= 80.0f;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 8; j++) {
            Hu3DModelPosSetV(lbl_1_bss_118[i].model[j][0], &pos);
            Hu3DModelPosSetV(lbl_1_bss_118[i].model[j][1], &pos);
        }
    }
    Hu3DModelPosSetV(lbl_1_bss_10E, &pos);
    Hu3DModelPosSetV(lbl_1_bss_10A, &pos);
}

s32 fn_1_1814(void)
{
    return 100;
}

void fn_1_181C(void)
{
    s32 i;
    s32 j;
    s16 charNo;
    float rotY;
    float ofsX;
    float posX;
    s32 teamA;
    s32 teamB;
    HuVecF pos;

    teamA = 0;
    teamB = 2;
    for (i = 0; i < 4; i++) {
        if (GwPlayerConf[i].grpNo == 0) {
            lbl_1_bss_290[teamA++] = i;
        } else {
            lbl_1_bss_290[teamB++] = i;
        }
    }
    for (i = 0; i < 4; i++) {
        charNo = GwPlayerConf[lbl_1_bss_290[i]].charNo;
        posX = (i / 2) ? 400.0f : -400.0f;
        ofsX = (i % 2) ? 125.0f : -125.0f;
        pos.x = posX + ofsX;
        rotY = (i < 2) ? 40.0f : -40.0f;
        lbl_1_bss_2A0[i].model = CharModelCreate(charNo, 2);
        Hu3DModelPosSet(lbl_1_bss_2A0[i].model, posX + ofsX * cos(M_PI * -rotY / 180.0), -20.0f, ofsX * sin(M_PI * -rotY / 180.0));
        Hu3DModelRotSet(lbl_1_bss_2A0[i].model, 0.0f, rotY, 0.0f);
        Hu3DModelCameraSet(lbl_1_bss_2A0[i].model, HU3D_CAM0);
        Hu3DModelAttrSet(lbl_1_bss_2A0[i].model, HU3D_MOTATTR_LOOP);
        Hu3DModelShadowSet(lbl_1_bss_2A0[i].model);
        for (j = 0; j < 9; j++) {
            lbl_1_bss_2A0[i].motId[j] = CharMotionCreate(charNo, lbl_1_data_28[j]);
        }
        lbl_1_bss_2A0[i].curMot = lbl_1_bss_2A0[i].motId[0];
        CharMotionSet(charNo, lbl_1_bss_2A0[i].curMot);
        CharMotionDataClose(charNo);
        CharModelVoiceFlagSet(charNo, FALSE);
        lbl_1_bss_2A0[i].unk18 = 0;
        lbl_1_bss_2A0[i].unk20 = 0;
        lbl_1_bss_8[i].comDif = GwPlayerConf[lbl_1_bss_290[i]].comDif;
        lbl_1_bss_8[i].unk24 = lbl_1_data_5C[0];
        lbl_1_bss_8[i].unk14 = i % 2;
        lbl_1_bss_8[i].unk18 = i / 2;
        lbl_1_bss_8[i].unk1C = i % 2;
    }
    HuPrcChildCreate(fn_1_67C4, 100, 0x2000, 0, HuPrcCurrentGet());
}

void fn_1_1CF0(void)
{
    s32 i;
    s32 j;
    s16 fileNo;
    HU3D_MODELID modelId;
    float posX;
    float rotY;

    for (i = 0; i < 2; i++) {
        if (i == 0) {
            fileNo = 4;
            posX = -400.0f;
            rotY = 40.0f;
        } else {
            fileNo = 5;
            posX = 400.0f;
            rotY = -40.0f;
        }
        modelId = Hu3DModelCreateData(DATA_m637 + fileNo);
        Hu3DModelCameraSet(modelId, HU3D_CAM0);
        Hu3DModelPosSet(modelId, posX, -200.0f, 0.0f);
        Hu3DModelRotSet(modelId, 0.0f, rotY, 0.0f);
        Hu3DModelLayerSet(modelId, 3);
        for (j = 0; j < 2; j++) {
            fileNo = (j == 0) ? 0x15 : 0x17;
            lbl_1_bss_1D0[i].model[j][0] = Hu3DModelCreateData(DATA_m637 + fileNo);
            Hu3DModelCameraSet(lbl_1_bss_1D0[i].model[j][0], HU3D_CAM0);
            Hu3DModelPosSet(lbl_1_bss_1D0[i].model[j][0], posX, -200.0f, 0.0f);
            Hu3DModelRotSet(lbl_1_bss_1D0[i].model[j][0], 0.0f, rotY, 0.0f);
            Hu3DModelLayerSet(lbl_1_bss_1D0[i].model[j][0], 3);
            Hu3DModelShadowMapSet(lbl_1_bss_1D0[i].model[j][0]);
            fileNo = (j == 0) ? 0x14 : 0x16;
            lbl_1_bss_1D0[i].model[j][1] = Hu3DModelCreateData(DATA_m637 + fileNo);
            Hu3DModelCameraSet(lbl_1_bss_1D0[i].model[j][1], HU3D_CAM0);
            Hu3DModelPosSet(lbl_1_bss_1D0[i].model[j][1], posX, -200.0f, 0.0f);
            Hu3DModelRotSet(lbl_1_bss_1D0[i].model[j][1], 0.0f, rotY, 0.0f);
            Hu3DModelLayerSet(lbl_1_bss_1D0[i].model[j][1], 3);
            Hu3DModelShadowMapSet(lbl_1_bss_1D0[i].model[j][1]);
            if (lbl_1_bss_1D0[i].unk18[j] == 0 || lbl_1_bss_1D0[i].unk18[j] >= 5) {
                lbl_1_bss_1D0[i].unk28[j] = 0;
                Hu3DModelAttrSet(lbl_1_bss_1D0[i].model[j][1], HU3D_ATTR_DISPOFF);
            } else {
                lbl_1_bss_1D0[i].unk28[j] = 1;
                Hu3DModelAttrSet(lbl_1_bss_1D0[i].model[j][0], HU3D_ATTR_DISPOFF);
            }
            lbl_1_bss_1D0[i].unk08[j] = -60.0f * lbl_1_bss_1D0[i].unk18[j];
            if (lbl_1_bss_1D0[i].unk08[j] <= -240.0f) {
                lbl_1_bss_1D0[i].unk08[j] += 240.0f;
            }
            if (lbl_1_bss_1D0[i].unk08[j] <= -30.0f) {
                lbl_1_bss_1D0[i].unk08[j] += 240.0f;
            }
            if (lbl_1_bss_1D0[i].unk08[j] >= 210.0f) {
                lbl_1_bss_1D0[i].unk08[j] -= 240.0f;
            }
            Hu3DModelRotSet(lbl_1_bss_1D0[i].model[j][lbl_1_bss_1D0[i].unk28[j]], -lbl_1_bss_1D0[i].unk08[j], rotY, 0.0f);
            lbl_1_bss_1D0[i].unk30[j] = -60.0f * lbl_1_bss_1D0[i].unk18[j];
            lbl_1_bss_1D0[i].unk10[j] = 0.0f;
            lbl_1_bss_1D0[i].unk20[j] = 1;
        }
        lbl_1_bss_1D0[i].model38 = Hu3DModelCreateData(DATANUM(DATA_m637, 0x06));
        Hu3DModelCameraSet(lbl_1_bss_1D0[i].model38, HU3D_CAM0);
        Hu3DModelPosSet(lbl_1_bss_1D0[i].model38, posX, -200.0f, 0.0f);
        Hu3DModelRotSet(lbl_1_bss_1D0[i].model38, 0.0f, rotY, 0.0f);
        Hu3DModelLayerSet(lbl_1_bss_1D0[i].model38, 3);
        Hu3DModelAttrSet(lbl_1_bss_1D0[i].model38, HU3D_MOTATTR_LOOP);
        Hu3DMotionSpeedSet(lbl_1_bss_1D0[i].model38, 0.0f);
        fileNo = (i == 0) ? 7 : 8;
        lbl_1_bss_1D0[i].model3A = Hu3DModelCreateData(DATA_m637 + fileNo);
        Hu3DModelCameraSet(lbl_1_bss_1D0[i].model3A, HU3D_CAM0);
        Hu3DModelPosSet(lbl_1_bss_1D0[i].model3A, posX, -200.0f, 0.0f);
        Hu3DModelRotSet(lbl_1_bss_1D0[i].model3A, 0.0f, rotY, 0.0f);
        Hu3DModelLayerSet(lbl_1_bss_1D0[i].model3A, 3);
        lbl_1_bss_1D0[i].mot3C[0] = Hu3DJointMotionData(lbl_1_bss_1D0[i].model3A, DATANUM(DATA_m637, 0x09));
        lbl_1_bss_1D0[i].mot3C[1] = Hu3DJointMotionData(lbl_1_bss_1D0[i].model3A, DATANUM(DATA_m637, 0x0A));
        lbl_1_bss_1D0[i].mot3C[2] = Hu3DJointMotionData(lbl_1_bss_1D0[i].model3A, DATANUM(DATA_m637, 0x0B));
        Hu3DMotionSet(lbl_1_bss_1D0[i].model3A, lbl_1_bss_1D0[i].mot3C[0]);
        Hu3DModelAttrSet(lbl_1_bss_1D0[i].model3A, HU3D_MOTATTR_LOOP);
        lbl_1_bss_1D0[i].unk44 = 0;
        for (j = 0; j < 2; j++) {
            if (i == 0) {
                fileNo = (j == 0) ? 0x0C : 0x0D;
            } else {
                fileNo = (j == 0) ? 0x0E : 0x0F;
            }
            lbl_1_bss_1D0[i].model48[j] = Hu3DModelCreateData(DATA_m637 + fileNo);
            Hu3DModelCameraSet(lbl_1_bss_1D0[i].model48[j], HU3D_CAM0);
            Hu3DModelPosSet(lbl_1_bss_1D0[i].model48[j], posX, -200.0f, 0.0f);
            Hu3DModelRotSet(lbl_1_bss_1D0[i].model48[j], 0.0f, rotY, 0.0f);
            Hu3DModelLayerSet(lbl_1_bss_1D0[i].model48[j], 3);
            Hu3DModelAttrSet(lbl_1_bss_1D0[i].model48[j], HU3D_MOTATTR_LOOP);
            fileNo = (j == 0) ? 0x10 : 0x11;
            lbl_1_bss_1D0[i].mot4C[j][0] = Hu3DJointMotionData(lbl_1_bss_1D0[i].model48[j], DATA_m637 + fileNo);
            fileNo = (j == 0) ? 0x12 : 0x13;
            lbl_1_bss_1D0[i].mot4C[j][1] = Hu3DJointMotionData(lbl_1_bss_1D0[i].model48[j], DATA_m637 + fileNo);
            Hu3DMotionSet(lbl_1_bss_1D0[i].model48[j], lbl_1_bss_1D0[i].mot4C[j][0]);
            Hu3DModelAttrSet(lbl_1_bss_1D0[i].model48[j], HU3D_MOTATTR_LOOP);
        }
        for (j = 0; j < 2; j++) {
            fileNo = (j == 0) ? 0x3A : 0x3C;
            lbl_1_bss_1D0[i].model54[j] = Hu3DModelCreateData(DATA_m637 + fileNo);
            Hu3DModelCameraSet(lbl_1_bss_1D0[i].model54[j], HU3D_CAM0);
            Hu3DModelPosSet(lbl_1_bss_1D0[i].model54[j], posX, -200.0f, 0.0f);
            Hu3DModelRotSet(lbl_1_bss_1D0[i].model54[j], 0.0f, rotY, 0.0f);
            Hu3DModelLayerSet(lbl_1_bss_1D0[i].model54[j], 3);
            fileNo = (j == 0) ? 0x3B : 0x3D;
            lbl_1_bss_1D0[i].mot58[j] = Hu3DJointMotionData(lbl_1_bss_1D0[i].model54[j], DATA_m637 + fileNo);
            Hu3DMotionSet(lbl_1_bss_1D0[i].model54[j], lbl_1_bss_1D0[i].mot58[j]);
            Hu3DModelAttrSet(lbl_1_bss_1D0[i].model54[j], HU3D_MOTATTR_LOOP);
            Hu3DModelAttrSet(lbl_1_bss_1D0[i].model54[j], HU3D_ATTR_DISPOFF);
        }
        lbl_1_bss_1D0[i].model5C = Hu3DModelCreateData(DATANUM(DATA_m637, 0x3E));
        Hu3DModelCameraSet(lbl_1_bss_1D0[i].model5C, HU3D_CAM0);
        Hu3DModelPosSet(lbl_1_bss_1D0[i].model5C, posX, -200.0f, 0.0f);
        Hu3DModelRotSet(lbl_1_bss_1D0[i].model5C, 0.0f, rotY, 0.0f);
        Hu3DModelLayerSet(lbl_1_bss_1D0[i].model5C, 3);
        lbl_1_bss_1D0[i].mot5E = Hu3DJointMotionData(lbl_1_bss_1D0[i].model5C, DATANUM(DATA_m637, 0x3F));
        Hu3DMotionSet(lbl_1_bss_1D0[i].model5C, lbl_1_bss_1D0[i].mot5E);
        Hu3DModelAttrSet(lbl_1_bss_1D0[i].model5C, HU3D_MOTATTR_LOOP);
        Hu3DModelAttrSet(lbl_1_bss_1D0[i].model5C, HU3D_ATTR_DISPOFF);
    }
}

void fn_1_2D7C(void)
{
    s32 i;
    s32 j;
    s16 fileNo;
    HuVecF pos;

    lbl_1_bss_10C = Hu3DModelCreateData(DATANUM(DATA_m637, 0x39));
    Hu3DModelCameraSet(lbl_1_bss_10C, HU3D_CAM0);
    Hu3DModelPosSet(lbl_1_bss_10C, 0.0f, 950.0f, -300.0f);
    Hu3DModelRotSet(lbl_1_bss_10C, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrSet(lbl_1_bss_10C, HU3D_MOTATTR_LOOP);
    Hu3DModelLayerSet(lbl_1_bss_10C, 2);
    Hu3DModelScaleSet(lbl_1_bss_10C, 1.3f, 1.3f, 1.0f);
    for (i = 0; i < 2; i++) {
        lbl_1_bss_118[i].unk50 = lbl_1_bss_118[i].unk48;
        lbl_1_bss_118[i].unk54 = lbl_1_bss_118[i].unk48;
        lbl_1_bss_118[i].unk58 = lbl_1_bss_118[i].unk48;
        for (j = 0; j < 8; j++) {
            lbl_1_bss_118[i].unk20[j] = 950.0f;
            Hu3DModelObjPosGet(lbl_1_bss_10C, lbl_1_data_68, &pos);
            pos.y -= 280.0f;
            fileNo = (i == 0) ? 0x19 : 0x29;
            lbl_1_bss_118[i].model[j][0] = Hu3DModelCreateData(DATA_m637 + fileNo + j);
            Hu3DModelCameraSet(lbl_1_bss_118[i].model[j][0], HU3D_CAM0);
            Hu3DModelPosSetV(lbl_1_bss_118[i].model[j][0], &pos);
            Hu3DModelRotSet(lbl_1_bss_118[i].model[j][0], 0.0f, 0.0f, 0.0f);
            Hu3DModelLayerSet(lbl_1_bss_118[i].model[j][0], 2);
            if (j != lbl_1_bss_118[i].unk48) {
                Hu3DModelAttrSet(lbl_1_bss_118[i].model[j][0], HU3D_ATTR_DISPOFF);
            }
            fileNo = (i == 0) ? 0x21 : 0x31;
            lbl_1_bss_118[i].model[j][1] = Hu3DModelCreateData(DATA_m637 + fileNo + j);
            Hu3DModelCameraSet(lbl_1_bss_118[i].model[j][1], HU3D_CAM0);
            Hu3DModelPosSetV(lbl_1_bss_118[i].model[j][1], &pos);
            Hu3DModelRotSet(lbl_1_bss_118[i].model[j][1], 0.0f, 0.0f, 0.0f);
            Hu3DModelLayerSet(lbl_1_bss_118[i].model[j][1], 2);
            if (j != lbl_1_bss_118[i].unk48) {
                Hu3DModelAttrSet(lbl_1_bss_118[i].model[j][1], HU3D_ATTR_DISPOFF);
            }
            lbl_1_bss_118[i].unk4C = lbl_1_bss_118[i].unk48;
        }
    }
    lbl_1_bss_114 = 0;
    lbl_1_bss_110 = 0;
    lbl_1_bss_F8[0] = lbl_1_bss_F8[1] = 0.0f;
    lbl_1_bss_10E = Hu3DModelCreateData(DATANUM(DATA_m637, 0x18));
    Hu3DModelCameraSet(lbl_1_bss_10E, HU3D_CAM0);
    Hu3DModelObjPosGet(lbl_1_bss_10C, lbl_1_data_68, &pos);
    pos.y -= 80.0f;
    Hu3DModelPosSetV(lbl_1_bss_10E, &pos);
    Hu3DModelRotSet(lbl_1_bss_10E, 0.0f, 0.0f, 0.0f);
    Hu3DModelLayerSet(lbl_1_bss_10E, 2);
    lbl_1_bss_10A = Hu3DModelCreateData(DATANUM(DATA_m637, 0x40));
    Hu3DModelCameraSet(lbl_1_bss_10A, HU3D_CAM0);
    Hu3DModelPosSetV(lbl_1_bss_10A, &pos);
    Hu3DModelRotSet(lbl_1_bss_10A, 0.0f, 0.0f, 0.0f);
    Hu3DModelLayerSet(lbl_1_bss_10A, 3);
    lbl_1_bss_108 = Hu3DJointMotionData(lbl_1_bss_10A, DATANUM(DATA_m637, 0x41));
    Hu3DMotionSet(lbl_1_bss_10A, lbl_1_bss_108);
    Hu3DModelAttrSet(lbl_1_bss_10A, HU3D_MOTATTR_LOOP);
    Hu3DModelAttrSet(lbl_1_bss_10A, HU3D_ATTR_DISPOFF);
}

void fn_1_3460(void)
{
    HU3D_MODELID modelId;

    modelId = Hu3DModelCreateData(DATANUM(DATA_m637, 0x00));
    Hu3DModelCameraSet(modelId, HU3D_CAM0);
    Hu3DModelPosSet(modelId, 0.0f, -200.0f, 0.0f);
    Hu3DModelRotSet(modelId, 0.0f, 0.0f, 0.0f);
    Hu3DModelLayerSet(modelId, 1);
    modelId = Hu3DModelCreateData(DATANUM(DATA_m637, 0x01));
    Hu3DModelCameraSet(modelId, HU3D_CAM0);
    Hu3DModelPosSet(modelId, 0.0f, -200.0f, 0.0f);
    Hu3DModelRotSet(modelId, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrSet(modelId, HU3D_MOTATTR_LOOP);
    Hu3DModelLayerSet(modelId, 1);
    modelId = Hu3DModelCreateData(DATANUM(DATA_m637, 0x02));
    Hu3DModelCameraSet(modelId, HU3D_CAM0);
    Hu3DModelPosSet(modelId, 0.0f, -200.0f, 0.0f);
    Hu3DModelRotSet(modelId, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrSet(modelId, HU3D_MOTATTR_LOOP);
    Hu3DModelLayerSet(modelId, 1);
    modelId = Hu3DModelCreateData(DATANUM(DATA_m637, 0x03));
    Hu3DModelCameraSet(modelId, HU3D_CAM0);
    Hu3DModelPosSet(modelId, 0.0f, -200.0f, 0.0f);
    Hu3DModelRotSet(modelId, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrSet(modelId, HU3D_MOTATTR_LOOP);
    Hu3DModelLayerSet(modelId, 1);
    fn_1_5914(0);
}

/* @@PART2@@ */
s32 fn_1_36E8(s32 arg0)
{
    return 0;
}

s32 fn_1_4C24(s32 arg0)
{
    return 0;
}

s32 fn_1_5444(s32 boardNo, s32 mode)
{
    return 0;
}

void fn_1_55A4(s32 arg0)
{
}

void fn_1_5914(s32 arg0)
{
}

void fn_1_5C98(s32 mode)
{
}

s32 fn_1_603C(void)
{
    return 0;
}

s32 fn_1_65A0(void)
{
    return 0;
}

void fn_1_67C4(void)
{
}

void fn_1_6BD4(void)
{
}

/* @@END@@ */
