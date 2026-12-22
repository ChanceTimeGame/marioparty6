#include "REL/optionDll/option.h"
#include "math.h"

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

/* .bss comes out in reverse definition order */
OMOBJ *lbl_1_bss_840[2];
OMOBJMAN *lbl_1_bss_83C;
HUPROCESS *lbl_1_bss_838; /* fn_1_19E0, which animates the host */
s32 lbl_1_bss_6A4[101];
HUWINID lbl_1_bss_6A2; /* the messages */
HUWINID lbl_1_bss_6A0; /* the key guide */
HU3D_MODELID lbl_1_bss_66E[OPT_MODEL_MAX];
HU3D_MOTIONID lbl_1_bss_63C[OPT_MODEL_MAX];
OPT_PANEL lbl_1_bss_5D6[17];
HUSPR_GROUPID lbl_1_bss_5D4;
OPT_WORK lbl_1_bss_8;
s16 lbl_1_bss_6;
s16 lbl_1_bss_4;
s32 lbl_1_bss_0; /* 1: the pad moves the second camera (debug) */

OPT_PRIZE_DATA lbl_1_data_0[50] = {
    { -1, 10, 0x190074, -1, 10 },
    { -1, 11, 0x190073, -1, 0 },
    { -1, 1, 0x190068, -1, -1 },
    { 1, 12, 0x190000, 0x190033, 10 },
    { 2, 13, 0x190001, 0x190034, 15 },
    { 3, 14, 0x190002, 0x190035, 20 },
    { 4, 15, 0x190003, 0x190036, 25 },
    { 5, 18, 0x190004, 0x190037, 30 },
    { 7, 0, 0x190006, 0x190039, 50 },
    { 8, 0, 0x190007, 0x19003A, 100 },
    { 9, 0, 0x190008, 0x19003B, 100 },
    { 10, 0, 0x190009, 0x19003C, 100 },
    { -1, 1, 0x190069, -1, -1 },
    { 11, 0, 0x19000A, 0x19003D, 20 },
    { 12, 0, 0x19000B, 0x19003E, 30 },
    { 13, 0, 0x19000C, 0x19003F, 10 },
    { 14, 0, 0x19000D, 0x190040, 10 },
    { 15, 0, 0x19000E, 0x190041, 30 },
    { 16, 0, 0x19000F, 0x190042, 30 },
    { 17, 0, 0x190010, 0x190043, 10 },
    { 18, 0, 0x190011, 0x190044, 5 },
    { 19, 0, 0x190012, 0x190045, 50 },
    { 20, 0, 0x190013, 0x190046, 100 },
    { -1, 1, 0x19006A, -1, -1 },
    { 21, 0, 0x190014, 0x190047, 10 },
    { 22, 0, 0x190015, 0x190048, 30 },
    { 23, 0, 0x190016, 0x190049, 10 },
    { 24, 0, 0x190017, 0x19004A, 30 },
    { 25, 0, 0x190018, 0x19004B, 20 },
    { 26, 0, 0x190019, 0x19004C, 30 },
    { 27, 0, 0x19001A, 0x19004D, 20 },
    { 28, 0, 0x19001B, 0x19004E, 10 },
    { 29, 0, 0x19001C, 0x19004F, 20 },
    { 30, 0, 0x19001D, 0x190050, 20 },
    { -1, 1, 0x19006B, -1, -1 },
    { 31, 16, 0x19001E, 0x190051, 10 },
    { 32, 17, 0x19001F, 0x190052, 10 },
    { 33, 0, 0x190020, 0x190053, 15 },
    { 34, 0, 0x190021, 0x190054, 15 },
    { 35, 0, 0x190022, 0x190055, 15 },
    { 36, 0, 0x190023, 0x190056, 30 },
    { 37, 0, 0x190024, 0x190057, 30 },
    { 38, 0, 0x190025, 0x190058, 50 },
    { 39, 0, 0x190026, 0x190059, 50 },
    { 40, 0, 0x190027, 0x19005A, 300 },
    { -1, 1, 0x19006C, -1, -1 },
    { 48, 0, 0x19002F, 0x190062, 50 },
    { 49, 0, 0x190030, 0x190063, 100 },
    { 50, 0, 0x190031, 0x190064, 300 },
    { -1, -1, -1, -1, -1 },
};

OM_CAMERA_VIEW lbl_1_data_320 = { { 0, 0, 0 }, { 0, 0, 0 }, 7000 };
OM_CAMERA_VIEW lbl_1_data_33C = { { 0, 65, -800 }, { -7.25f, 0, 0 }, 2650 };
OM_CAMERA_VIEW lbl_1_data_358 = { { 0, 65, -800 }, { -7.25f, 0, 0 }, 2150 };
OM_CAMERA_VIEW lbl_1_data_374 = { { 170, 105, 0 }, { 0, 0, 0 }, 100 };

char lbl_1_data_390[] = "";

/* The guide's lines: the main menu, then the submenus */
u32 lbl_1_data_394[OPT_PANEL_MAX] = { 0x430018, 0x430003, 0x43000B, 0x430006, 0x430005, 0x43000C, 0x430040 };
u32 lbl_1_data_3B0[2] = { 0x430008, 0x430007 };
u32 lbl_1_data_3B8[5] = { 0x430025, 0x430026, 0x430027, 0x430028, 0x430029 };
u32 lbl_1_data_3CC[3] = { 0x43001A, 0x430019, 0x43001B };
u32 lbl_1_data_3D8[3] = { 0x43001D, 0x43001C, 0x43001E };
u32 lbl_1_data_3E4[2] = { 0x43000B, 0x43000C };
u32 lbl_1_data_3EC[3] = { 0x43000D, 0x43000E, 0x43000F };
u32 lbl_1_data_3F8[5] = { 0x43002E, 0x43002F, 0x430031, 0x430030, 0x43003E };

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
    s32 i;
    s32 j;
    s32 lightId;

    OSReport("******* Option ObjectSetup *********\n");
    lbl_1_bss_83C = omInitObjMan(50, 0x2000);
    omSysPauseEnable(FALSE);
    Hu3DCameraCreate(HU3D_CAM0 | HU3D_CAM1);
    Hu3DCameraPerspectiveSet(HU3D_CAM0, 5, 20, 15000, 1.2f);
    Hu3DCameraViewportSet(HU3D_CAM0, 0, 0, 640, 480, 0, 1);
    Hu3DCameraPerspectiveSet(HU3D_CAM1, 30, 20, 15000, 1.2f);
    Hu3DCameraViewportSet(HU3D_CAM1, 0, 0, 640, 480, 0, 1);
    omCameraViewSetMulti(HU3D_CAM0, &lbl_1_data_320);
    omCameraViewSetMulti(HU3D_CAM1, &lbl_1_data_33C);
    lightId = Hu3DGLightCreate(0, 100, 1000, 0, -0.5f, -1, 255, 255, 255);
    Hu3DGLightInfinitytSet(lightId);
    lbl_1_bss_840[0] = omAddObjEx(lbl_1_bss_83C, 32730, 0, 0, -1, omOutViewMulti);
    lbl_1_bss_840[0]->work[0] = 2;
    omAddObjEx(lbl_1_bss_83C, 0, 32, 32, -1, fn_1_3BD8);
    HuWinInit(0);
    HuPrcChildCreate(fn_1_804, 1000, 0x3000, 0, lbl_1_bss_83C);
    Hu3DShadowCreate(15, 20, 5000);
    {
        HuVecF pos;
        HuVecF target;
        HuVecF up;
        pos.x = 0;
        pos.y = 1000;
        pos.z = 500;
        up.y = 1;
        up.x = up.z = 0;
        target.x = target.y = target.z = 0;
        Hu3DShadowPosSet(&pos, &up, &target);
    }
    Hu3DShadowTPLvlSet(0.3f);
    lbl_1_bss_8.vibrate = GwCommon.vibrateF ? TRUE : FALSE;
    lbl_1_bss_8.mic = HuMCMicGet();
    if (OSGetSoundMode() == OS_SOUND_MODE_MONO) {
        lbl_1_bss_8.sound = GwCommon.outputMode = 0;
    }
    else if (GwCommon.outputMode) {
        lbl_1_bss_8.sound = GwCommon.outputMode;
    }
    else {
        lbl_1_bss_8.sound = GwCommon.outputMode = 1;
    }
    for (j = 0; j < 6; j++) {
        for (i = 0; i < 11; i++) {
            lbl_1_bss_8.charPlayNum[j][i] = GwCommon.charPlayNum[j][i];
        }
        lbl_1_bss_8.boardPlayNum[j] = GwCommon.boardPlayNum[j];
    }
    for (j = 0; j < 10; j++) {
        lbl_1_bss_8.deca[j].charNo = GwCommon.decaScore[j].charNo;
        for (i = 0; i < 10; i++) {
            lbl_1_bss_8.deca[j].mgScore[i] = GwCommon.decaScore[j].mgScore[i];
        }
        lbl_1_bss_8.deca[j].finalScore = GwCommon.decaScore[j].finalScore;
    }
    for (i = 2, lbl_1_bss_6 = 0; lbl_1_data_0[i].type != -1; i++) {
        if (lbl_1_data_0[i].no != -1) {
            lbl_1_bss_8.prizeNum[lbl_1_bss_6] = lbl_1_data_0[i].num;
            lbl_1_bss_8.prizeF[lbl_1_bss_6] = GWSinglePrizeSaveFlagGet(lbl_1_data_0[i].no);
            lbl_1_bss_8.prizeName[lbl_1_bss_6] = lbl_1_data_0[i].name;
            lbl_1_bss_8.prizeMess[lbl_1_bss_6] = lbl_1_data_0[i].mess;
            lbl_1_bss_6++;
        }
    }
    for (i = 0; i < 81; i++) {
        lbl_1_bss_8.mgUnlock[i] = GWMgUnlockGet(i + 601);
    }
    lbl_1_bss_8.renshoNum = GwCommon.renshoMgRecordNum;
    for (i = 0; i < 100; i++) {
        lbl_1_bss_8.rensho[i] = GwCommon.renshoMgRecord[i];
    }
    HuAudBGMPlay(7);
}

void fn_1_804(void)
{
    OPT_SELECT select;
    s16 i;
    s16 result;
    s16 sound;
    s32 type;
    s16 no;

    fn_1_1084();
    WipeCreate(WIPE_MODE_IN, WIPE_TYPE_NORMAL, 60);
    omCameraViewMoveMulti(HU3D_CAM1, &lbl_1_data_358, 60, 0);
    while (WipeCheck()) {
        HuPrcVSleep();
    }
    HuWinExOpen(lbl_1_bss_6A2);
    HuWinDispOff(lbl_1_bss_6A0);
    HuWinMesSet(lbl_1_bss_6A2, 0x430000);
    HuAudFXPlay(941);
    fn_1_19B8(1);
    HuWinMesWait(lbl_1_bss_6A2);
    fn_1_19B8(2);
    HuPrcSleep(40);
    no = -1;
    while (1) {
        no = fn_1_1DF0(no);
        if (no < 0) {
            break;
        }
        switch (no) {
            case 1:
                select.num = 2;
                select.no = lbl_1_bss_8.vibrate;
                select.anim[0] = 1;
                select.anim[1] = 0;
                select.bank[0] = select.bank[1] = 0;
                result = fn_1_3318(lbl_1_bss_66E[8], &select, lbl_1_data_3B0);
                if (result != -1) {
                    lbl_1_bss_8.vibrate = result;
                    GwCommon.vibrateF = lbl_1_bss_8.vibrate ? TRUE : FALSE;
                    if (lbl_1_bss_8.vibrate) {
                        HuPadRumbleSet(0, 20, 20, 0);
                    }
                    HuWinMesSet(lbl_1_bss_6A2, result ? 0x430009 : 0x43000A);
                    fn_1_19B8(1);
                    HuWinMesWait(lbl_1_bss_6A2);
                }
                fn_1_3AE0(lbl_1_bss_66E[8], 0, 0, 0, 1);
                break;
            case 3:
                result = 0;
                while (1) {
                    select.num = 5;
                    select.no = result;
                    for (i = 0; i < 5; i++) {
                        select.anim[i] = 3;
                        select.bank[i] = i;
                    }
                    result = fn_1_3318(lbl_1_bss_66E[10], &select, lbl_1_data_3B8);
                    if (result == -1) {
                        break;
                    }
                    switch (result) {
                        case 0:
                            type = MG_FLAG_PACK_ALL;
                            break;
                        case 1:
                            type = MG_FLAG_PACK_EASY;
                            break;
                        case 2:
                            type = MG_FLAG_PACK_ACTION;
                            break;
                        case 3:
                            type = MG_FLAG_PACK_SKILL;
                            break;
                        case 4:
                            type = MG_FLAG_PACK_WEIRD;
                            break;
                    }
                    fn_1_B1A0(type, 0);
                }
                fn_1_3AE0(lbl_1_bss_66E[10], 2, 0, 2, 1);
                break;
            case 0:
                select.num = 3;
                select.no = lbl_1_bss_8.mic;
                select.anim[0] = 6;
                select.bank[0] = 0;
                select.anim[1] = 4;
                select.bank[1] = 0;
                select.anim[2] = 5;
                select.bank[2] = 0;
                result = fn_1_3318(lbl_1_bss_66E[7], &select, lbl_1_data_3CC);
                if (result != -1) {
                    lbl_1_bss_8.mic = result;
                    HuWinMesSet(lbl_1_bss_6A2, lbl_1_data_3D8[result]);
                    fn_1_19B8(1);
                    HuWinMesWait(lbl_1_bss_6A2);
                    HuMCMicSet(lbl_1_bss_8.mic);
                }
                if (lbl_1_bss_8.mic == 0) {
                    fn_1_3AE0(lbl_1_bss_66E[7], 6, 0, 6, 1);
                }
                else if (lbl_1_bss_8.mic == 1) {
                    fn_1_3AE0(lbl_1_bss_66E[7], 4, 0, 4, 1);
                }
                else {
                    fn_1_3AE0(lbl_1_bss_66E[7], 5, 0, 5, 1);
                }
                break;
            case 2:
                select.num = 3;
                select.no = lbl_1_bss_8.sound;
                for (i = 0; i < 3; i++) {
                    select.anim[i] = i + 10;
                    select.bank[i] = 0;
                }
                sound = fn_1_3318(lbl_1_bss_66E[9], &select, lbl_1_data_3EC);
                if (sound != -1) {
                    if (sound == 0) {
                        sound = 0;
                        OSSetSoundMode(OS_SOUND_MODE_MONO);
                    }
                    else if (sound == 1) {
                        sound = 1;
                        OSSetSoundMode(OS_SOUND_MODE_STEREO);
                    }
                    else {
                        sound = 2;
                        OSSetSoundMode(OS_SOUND_MODE_STEREO);
                    }
                    lbl_1_bss_8.sound = sound;
                    GwCommon.outputMode = sound;
                    msmSysSetOutputMode(GwCommon.outputMode);
                    HuAudFXPlay(39);
                    HuWinMesSet(lbl_1_bss_6A2, sound + 0x430010);
                    fn_1_19B8(1);
                    HuWinMesWait(lbl_1_bss_6A2);
                }
                if (lbl_1_bss_8.sound == 0) {
                    fn_1_3AE0(lbl_1_bss_66E[9], 10, 0, 10, 1);
                }
                else if (lbl_1_bss_8.sound == 1) {
                    fn_1_3AE0(lbl_1_bss_66E[9], 11, 0, 11, 1);
                }
                else {
                    fn_1_3AE0(lbl_1_bss_66E[9], 12, 0, 12, 1);
                }
                break;
            case 4:
                result = 0;
                while (1) {
                    if (GWBankFlagGet(7)) {
                        select.num = 5;
                    }
                    else {
                        select.num = 4;
                    }
                    select.no = result;
                    for (i = 0; i < select.num; i++) {
                        select.anim[i] = 14;
                        select.bank[i] = i;
                    }
                    result = fn_1_3318(lbl_1_bss_66E[11], &select, lbl_1_data_3F8);
                    if (result == -1) {
                        break;
                    }
                    switch (result) {
                        case 0:
                            fn_1_4738();
                            break;
                        case 1:
                            fn_1_6898();
                            break;
                        case 2:
                            fn_1_5620();
                            break;
                        case 3:
                            fn_1_7A74();
                            break;
                        case 4:
                            fn_1_9F74();
                            break;
                    }
                }
                fn_1_3AE0(lbl_1_bss_66E[11], 13, 0, 13, 1);
                break;
            case 5:
                fn_1_C484();
                fn_1_3AE0(lbl_1_bss_66E[9], 8, 0, 8, 1);
                break;
            case 6:
                fn_1_EA6C();
                break;
        }
    }
    fn_1_1044();
    while (1) {
        HuPrcVSleep();
    }
}

void fn_1_FDC(void)
{
    HuAudSStreamAllFadeOut(1000);
    WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 40);
    while (WipeCheck()) {
        HuPrcVSleep();
    }
    Hu3DAllKill();
    HuSprClose();
    HuSprInit();
    espInit();
    SLSaveModeExec(0);
    omOvlReturnEx(1, 1);
    while (1) {
        HuPrcVSleep();
    }
}

void fn_1_1044(void)
{
    HuPrcChildCreate(fn_1_FDC, 1000, 0x1000, 0, lbl_1_bss_83C);
}

void fn_1_1084(void)
{
    s16 i;
    HUSPRID sprId;

    fn_1_F1D8();
    Hu3DModelShadowMapSet(lbl_1_bss_66E[0]);
    Hu3DModelShadowSet(lbl_1_bss_66E[2]);
    Hu3DModelShadowSet(lbl_1_bss_66E[6]);
    Hu3DModelHookSet(lbl_1_bss_66E[2], "gN01m1-itemhook_R", lbl_1_bss_66E[6]);
    Hu3DMotionSet(lbl_1_bss_66E[2], lbl_1_bss_63C[3]);
    Hu3DModelAttrSet(lbl_1_bss_66E[2], HU3D_MOTATTR_LOOP);
    lbl_1_bss_838 = HuPrcChildCreate(fn_1_19E0, 1000, 0x1000, 0, lbl_1_bss_83C);
    fn_1_19B8(0);
    HuPrcChildCreate(fn_1_18D8, 1000, 0x1000, 0, lbl_1_bss_83C);
    fn_1_F394();
    for (i = 0; i < 17; i++) {
        Hu3DModelScaleSet(lbl_1_bss_66E[i + 7], 0, 0, 0);
        lbl_1_bss_5D6[i].animFront = Hu3DAnimCreate(lbl_1_bss_BF8[0], lbl_1_bss_66E[i + 7], "ys77060");
        lbl_1_bss_5D6[i].animBack = Hu3DAnimCreate(lbl_1_bss_BF8[0], lbl_1_bss_66E[i + 7], "ys77061");
        lbl_1_bss_5D6[i].modelId = lbl_1_bss_66E[i + 7];
        if (i >= 7) {
            Hu3DModelLayerSet(lbl_1_bss_66E[i + 7], 3);
        }
    }
    for (i = 14; i <= 23; i++) {
        Hu3DModelLayerSet(lbl_1_bss_66E[i], 4);
    }
    Hu3DModelLayerSet(lbl_1_bss_66E[24], 4);
    HuSprExecLayerCameraSet(64, HU3D_CAM1, 2);
    lbl_1_bss_5D4 = HuSprGrpCreate(OPT_SPR_MAX);
    sprId = HuSprCreate(lbl_1_bss_BF8[23], 100, 0);
    HuSprGrpMemberSet(lbl_1_bss_5D4, 0, sprId);
    sprId = HuSprCreate(lbl_1_bss_BF8[23], 100, 2);
    HuSprGrpMemberSet(lbl_1_bss_5D4, 1, sprId);
    sprId = HuSprCreate(lbl_1_bss_BF8[23], 100, 5);
    HuSprGrpMemberSet(lbl_1_bss_5D4, 2, sprId);
    sprId = HuSprCreate(lbl_1_bss_BF8[23], 100, 7);
    HuSprGrpMemberSet(lbl_1_bss_5D4, 3, sprId);
    sprId = HuSprCreate(lbl_1_bss_BF8[16], 110, 0);
    HuSprGrpMemberSet(lbl_1_bss_5D4, 4, sprId);
    HuSprDrawNoSet(lbl_1_bss_5D4, 4, 64);
    sprId = HuSprCreate(lbl_1_bss_BF8[21], 100, 0);
    HuSprGrpMemberSet(lbl_1_bss_5D4, 5, sprId);
    sprId = HuSprCreate(lbl_1_bss_BF8[22], 100, 0);
    HuSprGrpMemberSet(lbl_1_bss_5D4, 6, sprId);
    sprId = HuSprCreate(lbl_1_bss_BF8[24], 100, 0);
    HuSprGrpMemberSet(lbl_1_bss_5D4, 7, sprId);
    HuSprScaleSet(lbl_1_bss_5D4, 7, 8.7f, 1);
    for (i = 0; i < 11; i++) {
        sprId = HuSprCreate(lbl_1_bss_BF8[15], 100, 0);
        HuSprGrpMemberSet(lbl_1_bss_5D4, i + 8, sprId);
    }
    for (i = 0; i < 50; i++) {
        sprId = HuSprCreate(lbl_1_bss_BF8[19], 100, 0);
        HuSprGrpMemberSet(lbl_1_bss_5D4, i + 19, sprId);
    }
    for (i = 0; i < 10; i++) {
        sprId = HuSprCreate(lbl_1_bss_BF8[18], 100, 0);
        HuSprGrpMemberSet(lbl_1_bss_5D4, i + 69, sprId);
    }
    for (i = 0; i < 10; i++) {
        sprId = HuSprCreate(lbl_1_bss_BF8[17], 100, 0);
        HuSprGrpMemberSet(lbl_1_bss_5D4, i + 79, sprId);
    }
    for (i = 0; i < 5; i++) {
        sprId = HuSprCreate(lbl_1_bss_BF8[20], 100, 0);
        HuSprGrpMemberSet(lbl_1_bss_5D4, i + 89, sprId);
    }
    for (i = 0; i < 11; i++) {
        sprId = HuSprCreate(lbl_1_bss_BF8[i + 37], 100, 0);
        HuSprGrpMemberSet(lbl_1_bss_5D4, i + 94, sprId);
    }
    HuSprGrpPosSet(lbl_1_bss_5D4, 288, 240);
    for (i = 0; i < OPT_SPR_MAX; i++) {
        HuSprAttrSet(lbl_1_bss_5D4, i, HUSPR_ATTR_DISPOFF);
    }
    fn_1_E6F8();
    lbl_1_bss_6A2 = HuWinExCreateFrame(-10000, 376, 544, 80, -1, 3);
    HuWinAttrSet(lbl_1_bss_6A2, HUWIN_ATTR_ALIGN_CENTER);
    HuWinMesSpeedSet(lbl_1_bss_6A2, 0);
    HuWinPadMaskSet(lbl_1_bss_6A2, 1);
    lbl_1_bss_6A0 = HuWinCreate(-10000, 344, 544, 40, 0);
    HuWinBGTPLvlSet(lbl_1_bss_6A0, 0);
    HuWinAttrSet(lbl_1_bss_6A0, HUWIN_ATTR_ALIGN_CENTER);
    HuWinMesSpeedSet(lbl_1_bss_6A0, 0);
    HuWinDispOff(lbl_1_bss_6A0);
    HuWinPriSet(lbl_1_bss_6A0, 10);
    Hu3DCameraLayerHookSet(HU3D_CAM1, 4, fn_1_18B8);
}

void fn_1_18B8(s16 layerNo)
{
    Hu3DZClear();
}

void fn_1_18D8(void)
{
    float rot;

    Hu3DAnimCreate(HuDataSelHeapReadNum(DATANUM(DATA_option, 34), HU_MEMNUM_OVL, HEAP_MODEL), lbl_1_bss_66E[1], "dpic00");
    Hu3DAnimCreate(HuDataSelHeapReadNum(DATANUM(DATA_option, 35), HU_MEMNUM_OVL, HEAP_MODEL), lbl_1_bss_66E[1], "dpic01");
    rot = 0;
    while (1) {
        Hu3DModelRotSet(lbl_1_bss_66E[1], 0, 0, rot);
        rot -= 0.1f;
        if (rot < 0.0f) {
            rot += 360.0f;
        }
        HuPrcVSleep();
    }
}

/* Asks the host for a motion: 1 talks, 2 walks off */
void fn_1_19B8(s32 mode)
{
    s32 *modeP = (s32 *)&lbl_1_bss_838->property;

    *modeP = mode;
}

void fn_1_19E0(void)
{
    HUPROCESS *process = HuPrcCurrentGet();
    u32 *modeP = (u32 *)&process->property;
    s16 i;
    HuVecF dir;
    HuVecF pos;
    HuVecF end;
    float t;
    float rotY;

    while (1) {
        switch (*modeP) {
            case 0:
                break;
            case 1:
                Hu3DMotionShiftSet(lbl_1_bss_66E[2], lbl_1_bss_63C[4], 0, 8, HU3D_MOTATTR_LOOP);
                for (i = 0; i < 40 && *modeP == 1; i++) {
                    HuPrcVSleep();
                }
                if (i == 40) {
                    Hu3DMotionShiftSet(lbl_1_bss_66E[2], lbl_1_bss_63C[3], 0, 10, HU3D_MOTATTR_LOOP);
                    for (i = 0; i < 10 && *modeP == 1; i++) {
                        HuPrcVSleep();
                    }
                    if (i == 10 && *modeP == 1) {
                        *modeP = 0;
                    }
                }
                break;
            case 2:
                Hu3DModelPosGet(lbl_1_bss_66E[2], &pos);
                Hu3DMotionShiftSet(lbl_1_bss_66E[2], lbl_1_bss_63C[5], 0, 8, HU3D_MOTATTR_LOOP);
                end = pos;
                end.x += 300.0f;
                end.z += 50.0f;
                rotY = HuAtan(end.x - pos.x, end.z - pos.z);
                for (i = 1; i <= 40; i++) {
                    t = i / 40.0f;
                    VECSubtract(&end, &pos, &dir);
                    VECScale(&dir, &dir, t);
                    VECAdd(&pos, &dir, &dir);
                    Hu3DModelPosSetV(lbl_1_bss_66E[2], &dir);
                    if (i <= 10) {
                        t = i / 10.0f;
                        Hu3DModelRotSet(lbl_1_bss_66E[2], 0, rotY * t, 0);
                    }
                    if (i > 30) {
                        t = 1.0 - (i - 30) / 10.0f;
                        Hu3DModelRotSet(lbl_1_bss_66E[2], 0, rotY * t, 0);
                    }
                    HuPrcVSleep();
                }
                if (*modeP == 2) {
                    *modeP = 0;
                    Hu3DMotionShiftSet(lbl_1_bss_66E[2], lbl_1_bss_63C[3], 0, 8, HU3D_MOTATTR_LOOP);
                }
                break;
        }
        HuPrcVSleep();
    }
}

s16 fn_1_1DF0(s16 no)
{
    HuVecF panelPos[OPT_PANEL_MAX];
    HuVecF pos2D;
    HuVecF pos;
    HUWIN *winP;
    float t;
    float scale;
    float rotY;
    float speed;
    float rotY2;
    s16 i;
    s16 j;
    s16 oldNo;
    s16 dir;
    BOOL exitF;

    rotY = 0.0f;
    speed = 0.0f;
    exitF = FALSE;
    winP = &winData[lbl_1_bss_6A2];
    for (i = 0; i < OPT_PANEL_MAX; i++) {
        panelPos[i].x = 123.0f + i * 55;
        panelPos[i].y = 150.0f + ((i & 1) ? 48 : -48);
        panelPos[i].z = 1000.0f;
        Hu3D2Dto3D(&panelPos[i], HU3D_CAM1, &pos2D);
        if (no != i) {
            Hu3DModelPosSetV(lbl_1_bss_66E[i + 7], &pos2D);
            Hu3DModelScaleSet(lbl_1_bss_66E[i + 7], 1.2f, 1.2f, 0.5f);
        }
    }
    if (lbl_1_bss_8.vibrate == 0) {
        fn_1_F410(lbl_1_bss_66E[8], 1, 0, 1, 1);
    }
    else {
        fn_1_F410(lbl_1_bss_66E[8], 0, 0, 0, 1);
    }
    fn_1_F410(lbl_1_bss_66E[10], 2, 0, 2, 1);
    if (lbl_1_bss_8.mic == 0) {
        fn_1_F410(lbl_1_bss_66E[7], 6, 0, 6, 1);
    }
    else if (lbl_1_bss_8.mic == 1) {
        fn_1_F410(lbl_1_bss_66E[7], 4, 0, 4, 1);
    }
    else {
        fn_1_F410(lbl_1_bss_66E[7], 5, 0, 5, 1);
    }
    if (lbl_1_bss_8.sound == 0) {
        fn_1_F410(lbl_1_bss_66E[9], 10, 0, 10, 1);
    }
    else if (lbl_1_bss_8.sound == 1) {
        fn_1_F410(lbl_1_bss_66E[9], 11, 0, 11, 1);
    }
    else {
        fn_1_F410(lbl_1_bss_66E[9], 12, 0, 12, 1);
    }
    fn_1_F410(lbl_1_bss_66E[11], 13, 0, 13, 1);
    fn_1_F410(lbl_1_bss_66E[12], 8, 0, 8, 1);
    fn_1_F410(lbl_1_bss_66E[13], 7, 0, 7, 1);
    HuSprAttrReset(lbl_1_bss_5D4, 0, HUSPR_ATTR_DISPOFF);
    pos2D.x = -256.0f;
    pos2D.y = -90.0f;
    HuSprPosSet(lbl_1_bss_5D4, 0, pos2D.x, pos2D.y);
    HuSprScaleSet(lbl_1_bss_5D4, 0, 0, 0);
    HuSprAttrReset(lbl_1_bss_5D4, 1, HUSPR_ATTR_DISPOFF);
    pos2D.x = 256.0f;
    HuSprPosSet(lbl_1_bss_5D4, 1, pos2D.x, pos2D.y);
    HuSprScaleSet(lbl_1_bss_5D4, 1, 0, 0);
    HuWinMesSet(lbl_1_bss_6A2, (u32)lbl_1_data_390);
    HuAudFXPlay(52);
    for (i = 1; i <= 10; i++) {
        t = i / 10.0f;
        scale = 1.2f * HuSin(90.0 * t);
        for (j = 0; j < OPT_PANEL_MAX; j++) {
            if (no != j) {
                Hu3DModelScaleSet(lbl_1_bss_66E[j + 7], scale, scale, scale);
                Hu3DModelRotSet(lbl_1_bss_66E[j + 7], 0, 720.0f * t, 0);
            }
        }
        HuPrcVSleep();
    }
    if (no == -1) {
        HuWinMesSet(lbl_1_bss_6A2, 0x430001);
        HuAudFXPlay(942);
        fn_1_19B8(1);
        HuWinMesWait(lbl_1_bss_6A2);
        no = 0;
        for (i = 1; i <= 10; i++) {
            t = i / 10.0f;
            scale = HuSin(90.0 * t);
            pos2D = panelPos[no];
            pos2D.y += t * ((no & 1) ? -48 : 48);
            pos2D.z += -200.0f * HuSin(90.0 * t);
            Hu3D2Dto3D(&pos2D, HU3D_CAM1, &pos);
            Hu3DModelPosSetV(lbl_1_bss_66E[no + 7], &pos);
            scale = 0.3f * t;
            Hu3DModelScaleSet(lbl_1_bss_66E[no + 7], 1.2f + scale, 1.2f + scale, 0.5f + scale);
            HuSprScaleSet(lbl_1_bss_5D4, 0, t, t);
            HuSprScaleSet(lbl_1_bss_5D4, 1, t, t);
            HuPrcVSleep();
        }
    }
    else {
        for (i = 1; i <= 10; i++) {
            t = i / 10.0f;
            pos2D = panelPos[no];
            pos2D.x += (1.0f - t) * (288.0f - panelPos[no].x);
            pos2D.y += (no & 1) ? -48 : 48;
            pos2D.z += -200.0f;
            Hu3D2Dto3D(&pos2D, HU3D_CAM1, &pos);
            Hu3DModelPosSetV(lbl_1_bss_66E[no + 7], &pos);
            HuSprScaleSet(lbl_1_bss_5D4, 0, t, t);
            HuSprScaleSet(lbl_1_bss_5D4, 1, t, t);
            HuPrcVSleep();
        }
    }
    HuWinMesSet(lbl_1_bss_6A2, lbl_1_data_394[no]);
    fn_1_19B8(1);
    HuWinDispOn(lbl_1_bss_6A0);
    HuWinMesSet(lbl_1_bss_6A0, 0x1000A);
    oldNo = no;
    while (1) {
        if (!exitF) {
            dir = 0;
            if (HuPadDStkRep[0] & PAD_BUTTON_LEFT) {
                dir = -1;
            }
            if (HuPadDStkRep[0] & PAD_BUTTON_RIGHT) {
                dir = 1;
            }
            if (dir != 0) {
                no += dir;
                if (no < 0) {
                    no = OPT_PANEL_MAX - 1;
                }
                if (no >= OPT_PANEL_MAX) {
                    no = 0;
                }
                HuAudFXPlay(0);
                pos2D = panelPos[oldNo];
                Hu3D2Dto3D(&pos2D, HU3D_CAM1, &pos);
                Hu3DModelPosSetV(lbl_1_bss_66E[oldNo + 7], &pos);
                Hu3DModelScaleSet(lbl_1_bss_66E[oldNo + 7], 1.2f, 1.2f, 0.5f);
                Hu3DModelRotSet(lbl_1_bss_66E[oldNo + 7], 0, 0, 0);
                for (i = 1; i <= 10; i++) {
                    t = i / 10.0f;
                    pos2D = panelPos[no];
                    pos2D.y += ((no & 1) ? -48 : 48) * HuSin(90.0 * t);
                    pos2D.z += -200.0f * HuSin(90.0 * t);
                    Hu3D2Dto3D(&pos2D, HU3D_CAM1, &pos);
                    Hu3DModelPosSetV(lbl_1_bss_66E[no + 7], &pos);
                    scale = 0.3f * t;
                    Hu3DModelScaleSet(lbl_1_bss_66E[no + 7], 1.2f + scale, 1.2f + scale, 0.5f + scale);
                    scale = 1.0 + 0.3f * HuSin(180.0f * t);
                    if (dir < 0) {
                        HuSprScaleSet(lbl_1_bss_5D4, 0, scale, scale);
                    }
                    else {
                        HuSprScaleSet(lbl_1_bss_5D4, 1, scale, scale);
                    }
                    HuPrcVSleep();
                }
                HuWinMesSet(lbl_1_bss_6A2, lbl_1_data_394[no]);
                fn_1_19B8(1);
                rotY = 0.0f;
                oldNo = no;
            }
            if (HuPadBtnDown[0] & PAD_BUTTON_A) {
                HuAudFXPlay(1);
                break;
            }
            if ((HuPadBtnDown[0] & PAD_BUTTON_B) || (HuPadBtnDown[0] & PAD_BUTTON_X)) {
                HuAudFXPlay(3);
                HuWinMesSet(lbl_1_bss_6A2, 0x430032);
                HuAudFXPlay(941);
                HuWinMesWait(lbl_1_bss_6A2);
                HuWinChoiceSet(lbl_1_bss_6A2, -1);
                while (winP->stat != 0) {
                    Hu3DModelRotSet(lbl_1_bss_66E[no + 7], 0, rotY, 0);
                    speed += 0.05f;
                    if (speed > 3.0f) {
                        speed = 3.0f;
                    }
                    rotY += speed;
                    if (rotY > 360.0f) {
                        rotY -= 360.0f;
                    }
                    HuPrcVSleep();
                }
                if (winP->choice != 0) {
                    HuWinMesSet(lbl_1_bss_6A2, lbl_1_data_394[no]);
                }
                else {
                    HuPrcChildCreate(fn_1_FDC, 1000, 0x1000, 0, lbl_1_bss_83C);
                    exitF = TRUE;
                }
            }
        }
        Hu3DModelRotSet(lbl_1_bss_66E[no + 7], 0, rotY, 0);
        speed += 0.05f;
        if (speed > 3.0f) {
            speed = 3.0f;
        }
        rotY += speed;
        if (rotY > 360.0f) {
            rotY -= 360.0f;
        }
        HuPrcVSleep();
    }
    HuWinMesSet(lbl_1_bss_6A2, (u32)lbl_1_data_390);
    rotY2 = 0.0f;
    HuAudFXPlay(53);
    for (i = 1; i <= 10; i++) {
        t = i / 10.0f;
        for (j = 0; j < OPT_PANEL_MAX; j++) {
            if (j == no) {
                if (0.0f != rotY) {
                    rotY += (rotY > 180.0f) ? 20.0f : -20.0f;
                }
                if (rotY < 0.0f || rotY > 360.0f) {
                    rotY = 0.0f;
                }
                Hu3DModelRotSet(lbl_1_bss_66E[j + 7], 0, rotY, 0);
                pos2D = panelPos[j];
                pos2D.x += t * (288.0f - panelPos[j].x);
                pos2D.y += (j & 1) ? -48 : 48;
                pos2D.z += -200.0f;
                Hu3D2Dto3D(&pos2D, HU3D_CAM1, &pos);
                Hu3DModelPosSetV(lbl_1_bss_66E[j + 7], &pos);
            }
            else {
                rotY2 += 72.0f;
                Hu3DModelRotSet(lbl_1_bss_66E[j + 7], 0, rotY2, 0);
                scale = HuCos(90.0f * t);
                Hu3DModelScaleSet(lbl_1_bss_66E[j + 7], 1.2f * scale, 1.2f * scale, 0.5f * scale);
            }
        }
        scale = 1.0f - t;
        HuSprScaleSet(lbl_1_bss_5D4, 0, scale, scale);
        HuSprScaleSet(lbl_1_bss_5D4, 1, scale, scale);
        HuPrcVSleep();
    }
    for (i = 0; i < OPT_SPR_MAX; i++) {
        HuSprAttrSet(lbl_1_bss_5D4, i, HUSPR_ATTR_DISPOFF);
    }
    return no;
}

s16 fn_1_3318(HU3D_MODELID modelId, OPT_SELECT *select, u32 *messTbl)
{
    HuVecF pos;
    float t;
    float scale;
    s16 no;
    s16 i;
    s16 dir;
    s16 oldNo;
    s32 sameF;

    HuSprAttrReset(lbl_1_bss_5D4, 0, HUSPR_ATTR_DISPOFF);
    pos.x = -93.0f;
    pos.y = -90.0f;
    HuSprPosSet(lbl_1_bss_5D4, 0, pos.x, pos.y);
    HuSprScaleSet(lbl_1_bss_5D4, 0, 0, 0);
    HuSprAttrReset(lbl_1_bss_5D4, 1, HUSPR_ATTR_DISPOFF);
    pos.x = 93.0f;
    HuSprPosSet(lbl_1_bss_5D4, 1, pos.x, pos.y);
    HuSprScaleSet(lbl_1_bss_5D4, 1, 0, 0);
    HuWinDispOff(lbl_1_bss_6A0);
    no = oldNo = select->no;
    sameF = fn_1_F544(modelId, select->anim[no], select->bank[no], select->anim[no], select->bank[no]);
    for (i = 1; i <= 10; i++) {
        t = i / 10.0f;
        if (!sameF) {
            Hu3DModelRotSet(modelId, 0, 180.0f * t, 0);
            if (i == 5) {
                fn_1_F410(modelId, select->anim[no], select->bank[no], select->anim[no], select->bank[no]);
            }
        }
        HuSprScaleSet(lbl_1_bss_5D4, 0, t, t);
        HuSprScaleSet(lbl_1_bss_5D4, 1, t, t);
        HuPrcVSleep();
    }
    HuWinMesSet(lbl_1_bss_6A2, messTbl[no]);
    fn_1_19B8(1);
    HuWinMesSet(lbl_1_bss_6A0, 0x1000A);
    HuWinDispOn(lbl_1_bss_6A0);
    while (1) {
        dir = 0;
        if (HuPadDStkRep[0] & PAD_BUTTON_LEFT) {
            dir = -1;
        }
        if (HuPadDStkRep[0] & PAD_BUTTON_RIGHT) {
            dir = 1;
        }
        if (dir != 0) {
            no += dir;
            if (no < 0) {
                no = select->num - 1;
            }
            if (no >= select->num) {
                no = 0;
            }
            HuAudFXPlay(0);
            for (i = 1; i <= 10; i++) {
                t = i / 10.0f;
                Hu3DModelRotSet(modelId, 0, 180.0f * t * ((dir < 0) ? -1 : 1), 0);
                if (i == 5) {
                    fn_1_F410(modelId, select->anim[no], select->bank[no], select->anim[no], select->bank[no]);
                }
                scale = 1.0 + 0.3f * HuSin(180.0f * t);
                if (dir < 0) {
                    HuSprScaleSet(lbl_1_bss_5D4, 0, scale, scale);
                }
                else {
                    HuSprScaleSet(lbl_1_bss_5D4, 1, scale, scale);
                }
                HuPrcVSleep();
            }
            Hu3DModelRotSet(modelId, 0, 0, 0);
            HuWinMesSet(lbl_1_bss_6A2, messTbl[no]);
            fn_1_19B8(1);
            oldNo = no;
        }
        if (HuPadBtnDown[0] & PAD_BUTTON_A) {
            HuAudFXPlay(2);
            break;
        }
        if (HuPadBtnDown[0] & PAD_BUTTON_B) {
            HuAudFXPlay(3);
            no = -1;
            break;
        }
        if (HuPadBtnDown[0] & PAD_BUTTON_X) {
            HuWinMesSet(lbl_1_bss_6A2, 0x430032);
            HuWinMesWait(lbl_1_bss_6A2);
            i = HuWinChoiceGet(lbl_1_bss_6A2, -1);
            if (i == 0) {
                HuPrcChildCreate(fn_1_FDC, 1000, 0x1000, 0, lbl_1_bss_83C);
                while (1) {
                    HuPrcVSleep();
                }
            }
            HuWinMesSet(lbl_1_bss_6A2, messTbl[no]);
        }
        HuPrcVSleep();
    }
    HuWinDispOff(lbl_1_bss_6A0);
    for (i = 1; i <= 10; i++) {
        t = i / 10.0f;
        scale = 1.0f - t;
        HuSprScaleSet(lbl_1_bss_5D4, 0, scale, scale);
        HuSprScaleSet(lbl_1_bss_5D4, 1, scale, scale);
        HuPrcVSleep();
    }
    Hu3DModelRotSet(modelId, 0, 0, 0);
    for (i = 0; i < OPT_SPR_MAX; i++) {
        HuSprAttrSet(lbl_1_bss_5D4, i, HUSPR_ATTR_DISPOFF);
    }
    return no;
}

void fn_1_3AE0(HU3D_MODELID modelId, s16 animFront, s16 bankFront, s16 animBack, s16 bankBack)
{
    s16 i;
    float t;

    for (i = 1; i <= 10; i++) {
        t = i / 10.0f;
        Hu3DModelRotSet(modelId, 0, 360.0f * t, 0);
        if (i == 8) {
            fn_1_F410(modelId, animFront, bankFront, animBack, bankBack);
        }
        HuPrcVSleep();
    }
}

void fn_1_3BD8(OMOBJ *obj)
{
    HuVecF pos;
    HuVecF offset;
    HuVecF dir;
    HuVecF yOffset;
    float rotZ;
    s8 stickPos;

    if (lbl_1_bss_0 != 0) {
        CRotM[1].y += 0.1f * HuPadStkX[0];
        CRotM[1].x += 0.1f * HuPadStkY[0];
        CZoomM[1] += HuPadTrigL[0] / 2;
        CZoomM[1] -= HuPadTrigR[0] / 2;
        if (CZoomM[1] < 100.0f) {
            CZoomM[1] = 100.0f;
        }
        pos.x = CenterM[1].x + (CZoomM[1] * (HuSin(CRotM[1].y) * HuCos(CRotM[1].x)));
        pos.y = (CenterM[1].y + (CZoomM[1] * -HuSin(CRotM[1].x)));
        pos.z = (CenterM[1].z + (CZoomM[1] * (HuCos(CRotM[1].y) * HuCos(CRotM[1].x))));
        offset.x = CenterM[1].x - pos.x;
        offset.y = CenterM[1].y - pos.y;
        offset.z = CenterM[1].z - pos.z;
        dir.x = (HuSin(CRotM[1].y) * HuSin(CRotM[1].x));
        dir.y = HuCos(CRotM[1].x);
        dir.z = (HuCos(CRotM[1].y) * HuSin(CRotM[1].x));
        rotZ = CRotM[1].z;
        yOffset.x = dir.x * (offset.x * offset.x + (1.0f - offset.x * offset.x) * HuCos(rotZ))
            + dir.y * (offset.x * offset.y * (1.0f - HuCos(rotZ)) - offset.z * HuSin(rotZ))
            + dir.z * (offset.x * offset.z * (1.0f - HuCos(rotZ)) + offset.y * HuSin(rotZ));

        yOffset.y = dir.y * (offset.y * offset.y + (1.0f - offset.y * offset.y) * HuCos(rotZ))
            + dir.x * (offset.x * offset.y * (1.0f - HuCos(rotZ)) + offset.z * HuSin(rotZ))
            + dir.z * (offset.y * offset.z * (1.0f - HuCos(rotZ)) - offset.x * HuSin(rotZ));

        yOffset.z = dir.z * (offset.z * offset.z + (1.0f - offset.z * offset.z) * HuCos(rotZ))
            + (dir.x * (offset.x * offset.z * (1.0 - HuCos(rotZ)) - offset.y * HuSin(rotZ))
                + dir.y * (offset.y * offset.z * (1.0 - HuCos(rotZ)) + offset.x * HuSin(rotZ)));

        VECCrossProduct(&dir, &offset, &offset);
        VECNormalize(&offset, &offset);
        stickPos = (HuPadSubStkX[0] & 0xF8);
        if (stickPos != 0) {
            CenterM[1].x += 0.05f * (offset.x * stickPos);
            CenterM[1].y += 0.05f * (offset.y * stickPos);
            CenterM[1].z += 0.05f * (offset.z * stickPos);
        }
        VECNormalize(&yOffset, &offset);
        stickPos = -(HuPadSubStkY[0] & 0xF8);
        if (stickPos != 0) {
            CenterM[1].x += 0.05f * (offset.x * stickPos);
            CenterM[1].y += 0.05f * (offset.y * stickPos);
            CenterM[1].z += 0.05f * (offset.z * stickPos);
        }
    }
}
