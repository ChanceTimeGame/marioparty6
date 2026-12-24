#include "REL/micquizdll/quiz.h"
#include "math.h"

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

#include "REL/micquiz/micquiz_var.inc"

/* .bss comes out in reverse definition order; the comments mark the places of variables defined elsewhere */
ANIMDATA *lbl_1_bss_314;
HUSPR_GROUPID lbl_1_bss_310;
s32 lbl_1_bss_30C;
HuVec2f lbl_1_bss_304;
HU3D_MODELID lbl_1_bss_2FC[4]; /* the players' characters */
s16 lbl_1_bss_2F4[4]; /* their character numbers */
HU3D_MOTIONID lbl_1_bss_2AC[4][9];
HU3D_MODELID lbl_1_bss_2A6[3]; /* the two hosts, and what the second one holds */
HU3D_MOTIONID lbl_1_bss_296[2][4];
HU3D_MODELID lbl_1_bss_294; /* the host of the unreasonable quiz */
HU3D_MOTIONID lbl_1_bss_28C[4];
OMOBJMAN *lbl_1_bss_288;
s32 lbl_1_bss_284; /* the light color */
s32 lbl_1_bss_280;
s32 lbl_1_bss_27C;
s32 lbl_1_bss_278;
float lbl_1_bss_274; /* its change per frame */
float lbl_1_bss_270;
float lbl_1_bss_26C;
float lbl_1_bss_268;
s32 lbl_1_bss_264;
s32 lbl_1_bss_260;
s32 lbl_1_bss_25C;
s32 lbl_1_bss_258;
HU3D_MODELID lbl_1_bss_256;
HU3D_MODELID lbl_1_bss_254;
HU3D_MODELID lbl_1_bss_252;
HU3D_MODELID lbl_1_bss_250;
HU3D_MODELID lbl_1_bss_24E;
HU3D_MODELID lbl_1_bss_24C;
HU3D_MODELID lbl_1_bss_24A;
HU3D_MODELID lbl_1_bss_248;
HU3D_MODELID lbl_1_bss_246;
HU3D_MODELID lbl_1_bss_244;
/* 0x242, 0x240 */
HU3D_MODELID lbl_1_bss_23E;
HU3D_MODELID lbl_1_bss_23C;
HU3D_MODELID lbl_1_bss_23A;
HU3D_MODELID lbl_1_bss_238;
HU3D_MODELID lbl_1_bss_236;
HU3D_MODELID lbl_1_bss_234;
HU3D_MODELID lbl_1_bss_232;
HU3D_MODELID lbl_1_bss_230;
HU3D_MODELID lbl_1_bss_224[6];
HU3D_MODELID lbl_1_bss_222;
HU3D_MODELID lbl_1_bss_220;
HU3D_MODELID lbl_1_bss_21E;
HU3D_MODELID lbl_1_bss_21C;
HU3D_MODELID lbl_1_bss_214[4]; /* the players' desks */
HU3D_MODELID lbl_1_bss_20C[4];
HU3D_MODELID lbl_1_bss_204[4];
HU3D_MODELID lbl_1_bss_202;
HU3D_MODELID lbl_1_bss_1FA[4];
HU3D_MODELID lbl_1_bss_1F8;
HU3D_MODELID lbl_1_bss_1F0[4];
HU3D_MODELID lbl_1_bss_1EC[2];
ANIMDATA *lbl_1_bss_1E8;
HU3D_PARMANID lbl_1_bss_1E4[2]; /* the effects at the pipes */
HU3D_MOTIONID lbl_1_bss_1E2;
HU3D_MOTIONID lbl_1_bss_1E0;
HU3D_MOTIONID lbl_1_bss_1DE;
HU3D_MOTIONID lbl_1_bss_1DC;
HU3D_MODELID lbl_1_bss_1DA; /* unused */
HU3D_MODELID lbl_1_bss_1D8;
HU3D_MODELID lbl_1_bss_1D6;
HU3D_MODELID lbl_1_bss_1D4;
HU3D_MODELID lbl_1_bss_1D2;
HU3D_MODELID lbl_1_bss_1D0;
HU3D_MODELID lbl_1_bss_1CA[3]; /* unused */
HU3D_MODELID lbl_1_bss_198[5][5]; /* the panels */
HU3D_ANIMID lbl_1_bss_166[5][5];
HU3D_ANIMID lbl_1_bss_134[5][5];
HU3D_ANIMID lbl_1_bss_102[5][5];
HU3D_MODELID lbl_1_bss_100;
HU3D_MODELID lbl_1_bss_FE;
HU3D_MODELID lbl_1_bss_FC; /* the panel cursor */
ANIMDATA *lbl_1_bss_CC[4][3];
HU3D_ANIMID lbl_1_bss_B4[4][3]; /* the digits of the scores */
/* 0xB2 */
HUMC_CONTEXTID lbl_1_bss_B0;
HUMC_CONTEXTID lbl_1_bss_AE;
/* 0xAC-0xA8 */
s32 lbl_1_bss_9C[3]; /* the players who can be chosen */
s32 lbl_1_bss_90[3]; /* and their characters */
s32 lbl_1_bss_8C; /* the spoken answer */
s32 lbl_1_bss_7C[4]; /* the winners */
s32 lbl_1_bss_78;
s32 lbl_1_bss_74;
/* 0x70 */
ANIMDATA *lbl_1_bss_6C;
ANIMDATA *lbl_1_bss_68;
ANIMDATA *lbl_1_bss_64;
HU3D_MODELID lbl_1_bss_62;
HU3D_MODELID lbl_1_bss_60;
s32 lbl_1_bss_5C;
ANIMDATA *lbl_1_bss_58;
ANIMDATA *lbl_1_bss_54;
/* 0x50, 0x4C */
s32 lbl_1_bss_48; /* unused */
/* 0x44-0x38 */
ANIMDATA *lbl_1_bss_34;
ANIMDATA *lbl_1_bss_30;
OMOBJ *lbl_1_bss_2C;
/* 0x28 */
OMOBJ *lbl_1_bss_24;
OMOBJ *lbl_1_bss_20;
s32 lbl_1_bss_1C; /* whether the microphone is listened to */

/* The shared code: before this overlay's functions, which inline parts of it, although retail has it behind them */
#include "REL/micquiz/micquiz.inc"

s32 lbl_1_data_384 = -1; /* unused */
s16 lbl_1_data_388[11] = { 839, 833, 869, 893, 881, 815, 887, 821, 875, 857, 827 };
s16 lbl_1_data_39E[11] = { 837, 831, 867, 891, 879, 813, 885, 819, 873, 855, 825 };
s16 lbl_1_data_3B4[11] = { 579, 555, 699, 795, 747, 483, 771, 507, 723, 651, 531 };
s16 lbl_1_data_3CA[11] = { 579, 555, 699, 795, 747, 483, 771, 507, 723, 651, 531 };
s16 lbl_1_data_3E0[11] = { 838, 832, 868, 892, 880, 814, 886, 820, 874, 856, 826 };
u32 lbl_1_data_3F8[5] = { 0x230000, 0x230001, 0x230002, 0x230003, 0x230004 };
u32 lbl_1_data_40C[5] = { 0x23000A, 0x23000B, 0x23000C, 0x23000D, 0x23000E };
unsigned int lbl_1_data_420[10] = { 0x930000, 0x930006, 0x930028, 0x93001E, 0x930017, 0x930057, 0x930015, 0x930024, 0x930025, 0 };
u32 lbl_1_data_448[2][4] = { { 0xA20003, 0xA20004, 0xA20005, 0xA20006 }, { 0xA20007, 0xA20008, 0xA20009, 0xA2000A } };
u32 lbl_1_data_468[4] = { 0xA2000C, 0xA2000D, 0xA2000E, 0xA2000F };
float lbl_1_data_478[6] = { -50.0f, -70.0f, -95.0f, 45.0f, 57.0f, 84.0f };
float lbl_1_data_490[6] = { 200.0f, 100.0f, 0.0f, 300.0f, 0.0f, 0.0f };
HuVecF lbl_1_data_4A8 = { -10000.0f, 10000.0f, 0.0f };
HuVecF lbl_1_data_4B4 = { 0.0f, 0.0f, 0.0f };
GXColor lbl_1_data_4C0 = { 255, 255, 255, 255 };
HuVecF lbl_1_data_4C4 = { 10000.0f, 10000.0f, 0.0f };
HuVecF lbl_1_data_4D0 = { 0.0f, 0.0f, 0.0f };
GXColor lbl_1_data_4DC = { 255, 255, 255, 255 };
HuVecF lbl_1_data_4E0 = { 0.0f, 10000.0f, 10000.0f };
HuVecF lbl_1_data_4EC = { 0.0f, 0.0f, 0.0f };
GXColor lbl_1_data_4F8 = { 255, 255, 255, 255 };
OM_CAMERA_VIEW lbl_1_data_4FC = { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 2265.0f };
OM_CAMERA_VIEW lbl_1_data_518 = { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 2265.0f };
OM_CAMERA_VIEW lbl_1_data_534 = { { 0.0f, 225.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 926.0f };
OM_CAMERA_VIEW lbl_1_data_550[4] = {
    { { 520.1544f, 65.0f, -315.983f }, { -10.0f, -75.0f, 0.0f }, 1277.0f },
    { { 571.9181f, 65.0f, -122.798f }, { -10.0f, -75.0f, 0.0f }, 1277.0f },
    { { 623.6814f, 65.0f, 70.3872f }, { -10.0f, -75.0f, 0.0f }, 1277.0f },
    { { 675.4457f, 65.0f, 263.5726f }, { -10.0f, -75.0f, 0.0f }, 1277.0f },
};
OM_CAMERA_VIEW lbl_1_data_5C0 = { { 390.0f, 165.0f, 30.0f }, { -10.0f, -75.0f, 0.0f }, 1869.0f };
OM_CAMERA_VIEW lbl_1_data_5DC = { { 0.0f, 100.0f, -10.0f }, { -3.7f, 0.0f, 0.0f }, 1310.0f };
OM_CAMERA_VIEW lbl_1_data_5F8 = { { -600.0f, 140.0f, -175.0f }, { -9.48f, 58.75f, 0.0f }, 1746.0f };
OM_CAMERA_VIEW lbl_1_data_614 = { { 0.0f, 500.0f, -35.0f }, { -20.5f, 0.0f, 0.0f }, 5365.0f };
OM_CAMERA_VIEW lbl_1_data_630 = { { 0.0f, 185.0f, -35.0f }, { -6.0f, 0.0f, 0.0f }, 1590.0f };
OM_CAMERA_VIEW lbl_1_data_64C = { { 0.0f, 120.0f, 0.0f }, { 0.5f, 0.0f, 0.0f }, 3113.0f };
HuVecF lbl_1_data_668[4] = { { 520.1544f, 0.0f, -315.983f }, { 571.9181f, 0.0f, -122.798f }, { 623.6814f, 0.0f, 70.3872f }, { 675.4457f, 0.0f, 263.5726f } };
HuVecF lbl_1_data_698[4][4] = { { { 0.0f, 0.0f, -400.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } }, { { -75.0f, 0.0f, -400.0f }, { 75.0f, 0.0f, -400.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } }, { { -150.0f, 0.0f, -400.0f }, { 0.0f, 0.0f, -400.0f }, { 150.0f, 0.0f, -400.0f }, { 0.0f, 0.0f, 0.0f } }, { { -225.0f, 0.0f, -400.0f }, { -75.0f, 0.0f, -400.0f }, { 75.0f, 0.0f, -400.0f }, { 225.0f, 0.0f, -400.0f } } };
HuVecF lbl_1_data_758[4] = { { 0.0f, -75.0f, 0.0f }, { 0.0f, -75.0f, 0.0f }, { 0.0f, -75.0f, 0.0f }, { 0.0f, -75.0f, 0.0f } };
float lbl_1_data_788[11] = { 50.0f, 50.0f, 0.0f, 50.0f, 50.0f, 0.0f, 25.0f, 75.0f, 50.0f, 50.0f, 75.0f }; /* unused */
HuVecF lbl_1_data_7B4[2] = { { -100.0f, 0.0f, 0.0f }, { 100.0f, 0.0f, 0.0f } };
HuVecF lbl_1_data_7CC[2] = { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } };
HuVecF lbl_1_data_7E4[2] = { { -651.8f, 30.0f, -84.6f }, { -548.2f, 30.0f, -255.4f } };
HuVecF lbl_1_data_7FC[2] = { { 0.0f, 58.75f, 0.0f }, { 0.0f, 58.75f, 0.0f } };
HuVecF lbl_1_data_814 = { -600.0f, 0.0f, -170.0f };
HuVecF lbl_1_data_820 = { 0.0f, 58.75f, 0.0f };
u32 lbl_1_data_82C[4] = { 0xA20052, 0xA20053, 0xA20054, 0xA20055 };
HuVecF lbl_1_data_83C[4] = { { 422.3543f, 0.0f, -289.778f }, { 474.1181f, 0.0f, -96.5926f }, { 525.8814f, 0.0f, 96.5926f }, { 577.6457f, 0.0f, 289.778f } };
char *lbl_1_data_888[3] = { "vq_math", "vq_math2", "vq_math3" };
u16 lbl_1_data_894[6] = { 105, 103, 103, 103, 103, 103 };
u32 lbl_1_data_8A0[4] = { 0x1C0074, 0x1C0075, 0x1C0076, 0x1C0077 };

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
    s32 k;
    u32 size;
    s32 result;
    OMOVLHIS *his;
    float height;
    HuVecF ofs;

    OSReport("******* MQ ObjectSetup *********\n");
    OSReport("          HEAP_HEAP Malloc Size %x\n", HuMemUsedMallocSizeGet(0));
    lbl_1_bss_288 = omInitObjMan(200, 0x2000);
    omGameSysInit(lbl_1_bss_288);
    Hu3DCameraCreate(7);
    Hu3DCameraPerspectiveSet(4, 20.0f, 10.0f, 20000.0f, 1.2f);
    Hu3DCameraViewportSet(4, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(4, 0, 0, 640, 480);
    his = omOvlHisGet(0);
    mqBss_1E4 = (MICQUIZ_WORK *)MgModeWork;
    if (omovlevtno == 0) {
        fn_1_38B0();
    }
    lbl_1_bss_20 = omAddOutViewMultiObj(lbl_1_bss_288);
    omOutViewMultiCntSet(lbl_1_bss_20, 3);
    lbl_1_bss_2C = omAddObj(lbl_1_bss_288, 100, 0, 0, fn_1_A348);
    lbl_1_bss_24 = omAddObj(lbl_1_bss_288, 100, 0, 0, fn_1_E824);
    lbl_1_bss_264 = Hu3DGLightCreate(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, 0);
    Hu3DGLightPosAimSetV(lbl_1_bss_264, &lbl_1_data_4A8, &lbl_1_data_4B4);
    Hu3DGLightStaticSet(lbl_1_bss_264, 1);
    Hu3DGLightInfinitytSet(lbl_1_bss_264);
    Hu3DGLightColorSet(lbl_1_bss_264, lbl_1_data_4C0.r, lbl_1_data_4C0.g, lbl_1_data_4C0.b, lbl_1_data_4C0.a);
    lbl_1_bss_260 = Hu3DGLightCreate(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, 0);
    Hu3DGLightPosAimSetV(lbl_1_bss_260, &lbl_1_data_4C4, &lbl_1_data_4D0);
    Hu3DGLightStaticSet(lbl_1_bss_260, 1);
    Hu3DGLightInfinitytSet(lbl_1_bss_260);
    Hu3DGLightColorSet(lbl_1_bss_260, lbl_1_data_4DC.r, lbl_1_data_4DC.g, lbl_1_data_4DC.b, lbl_1_data_4DC.a);
    lbl_1_bss_25C = Hu3DGLightCreate(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, 0);
    Hu3DGLightPosAimSetV(lbl_1_bss_25C, &lbl_1_data_4E0, &lbl_1_data_4EC);
    Hu3DGLightStaticSet(lbl_1_bss_25C, 1);
    Hu3DGLightInfinitytSet(lbl_1_bss_25C);
    Hu3DGLightColorSet(lbl_1_bss_25C, lbl_1_data_4F8.r, lbl_1_data_4F8.g, lbl_1_data_4F8.b, lbl_1_data_4F8.a);
    quizWork->unk58 = 1;
    quizWork->playerNum = 0;
    for (i = 0; i < 4; i++) {
        if (GwPlayerConf[i].type != 0) {
            quizWork->playerF[i] = 0;
        } else {
            quizWork->playerF[i] = 1;
            quizWork->playerNum++;
        }
    }
    HuWinInit(1);
    mqFn_13F8();
    lbl_1_bss_236 = Hu3DModelCreateData(0xA20043);
    if (quizWork->unk50 == 0) {
        Hu3DModelAttrSet(lbl_1_bss_236, HU3D_MOTATTR_PAUSE);
    } else {
        Hu3DMotionTimeSet(lbl_1_bss_236, Hu3DMotionMaxTimeGet(lbl_1_bss_236));
    }
    Hu3DModelCameraSet(lbl_1_bss_236, HU3D_CAM2);
    Hu3DModelLayerSet(lbl_1_bss_236, 0);
    for (i = 0; i < 4; i++) {
        if (quizWork->playerF[i] != 0) {
            lbl_1_bss_2F4[i] = GwPlayerConf[i].charNo;
            lbl_1_bss_2FC[i] = CharModelMotListCreate(lbl_1_bss_2F4[i], 4, lbl_1_data_420, lbl_1_bss_2AC[i]);
            if (lbl_1_bss_2F4[i] == 5) {
                Hu3DModelAmbSet(lbl_1_bss_2FC[i], 0.7142f, 0.7142f, 0.7142f);
            }
            height = CharModelHeightGet(lbl_1_bss_2F4[i]) / 2.0f;
            Hu3DModelAttrSet(lbl_1_bss_2FC[i], HU3D_MOTATTR_LOOP);
            CharMotionSet(lbl_1_bss_2F4[i], lbl_1_bss_2AC[i][0]);
            ofs.x = 100.0 * HuSin(-72.0);
            ofs.y = 0.0f;
            ofs.z = 100.0 * HuCos(-72.0);
            Hu3DModelPosSet(lbl_1_bss_2FC[i], lbl_1_data_668[i].x - ofs.x, lbl_1_data_668[i].y - ofs.y, lbl_1_data_668[i].z - ofs.z);
            Hu3DModelRotSet(lbl_1_bss_2FC[i], lbl_1_data_758[i].x, lbl_1_data_758[i].y, lbl_1_data_758[i].z);
            Hu3DModelCameraSet(lbl_1_bss_2FC[i], HU3D_CAM2);
            lbl_1_bss_1F0[i] = Hu3DModelCreateData(0xA2005D);
            Hu3DModelCameraSet(lbl_1_bss_1F0[i], HU3D_CAM2);
            Hu3DModelPosSet(lbl_1_bss_1F0[i], lbl_1_data_668[i].x - ofs.x, 0.0f, lbl_1_data_668[i].z - ofs.z);
            Hu3DModelRotSet(lbl_1_bss_1F0[i], lbl_1_data_758[i].x, lbl_1_data_758[i].y, lbl_1_data_758[i].z);
            Hu3DModelAttrSet(lbl_1_bss_1F0[i], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrSet(lbl_1_bss_1F0[i], HU3D_MOTATTR_LOOP);
            Hu3DModelLayerSet(lbl_1_bss_1F0[i], 1);
        }
    }
    CharEffectLayerSet(1);
    Hu3DZClearLayerSet(10);
    lbl_1_bss_256 = Hu3DModelCreateData(0xA20031);
    Hu3DModelAttrSet(lbl_1_bss_256, HU3D_MOTATTR_LOOP);
    Hu3DModelLayerSet(lbl_1_bss_256, 0);
    Hu3DModelPosSet(lbl_1_bss_256, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(lbl_1_bss_256, HU3D_CAM0);
    lbl_1_bss_254 = Hu3DModelCreateData(0xA20010);
    Hu3DModelCameraSet(lbl_1_bss_254, HU3D_CAM0);
    Hu3DModelAttrSet(lbl_1_bss_254, HU3D_MOTATTR_LOOP);
    Hu3DModelPosSet(lbl_1_bss_254, 0.0f, 0.0f, -10.0f);
    Hu3DModelAttrSet(lbl_1_bss_254, HU3D_ATTR_DISPOFF);
    lbl_1_bss_252 = Hu3DModelCreateData(0xA20011);
    Hu3DModelCameraSet(lbl_1_bss_252, HU3D_CAM0);
    Hu3DModelAttrSet(lbl_1_bss_252, HU3D_MOTATTR_LOOP);
    Hu3DModelPosSet(lbl_1_bss_252, 0.0f, 0.0f, -10.0f);
    Hu3DModelAttrSet(lbl_1_bss_252, HU3D_ATTR_DISPOFF);
    if (quizWork->unk50 != 0) {
        Hu3DModelAttrReset(lbl_1_bss_252, HU3D_ATTR_DISPOFF);
    } else {
        Hu3DModelAttrReset(lbl_1_bss_254, HU3D_ATTR_DISPOFF);
    }
    HuMemMemoryNumSet(lbl_1_bss_30 = HuSprAnimMake(640, 480, ANIM_BMP_RGB5A3), HU_MEMNUM_OVL);
    lbl_1_bss_30->bmp->palData = NULL;
    lbl_1_bss_30->bmp->palNum = 0;
    size = GXGetTexBufferSize(640, 480, GX_TF_RGB5A3, GX_FALSE, 0);
    lbl_1_bss_30->bmp->data = HuMemDirectMallocNum(HEAP_MODEL, size, HU_MEMNUM_OVL);
    HuMemMemoryNumSet(lbl_1_bss_34 = HuSprAnimMake(640, 480, ANIM_BMP_RGB5A3), HU_MEMNUM_OVL);
    lbl_1_bss_34->bmp->palData = NULL;
    lbl_1_bss_34->bmp->palNum = 0;
    size = GXGetTexBufferSize(640, 480, GX_TF_RGB5A3, GX_FALSE, 0);
    lbl_1_bss_34->bmp->data = HuMemDirectMallocNum(HEAP_MODEL, size, HU_MEMNUM_OVL);
    lbl_1_bss_23E = Hu3DModelCreateData(0xA2004D);
    Hu3DModelAttrSet(lbl_1_bss_23E, HU3D_MOTATTR_LOOP);
    Hu3DModelCameraSet(lbl_1_bss_23E, HU3D_CAM2);
    fn_1_19DD4(1, 1, 0);
    lbl_1_bss_23C = Hu3DModelCreateData(0xA2004E);
    Hu3DModelAttrSet(lbl_1_bss_23C, HU3D_MOTATTR_LOOP);
    Hu3DModelCameraSet(lbl_1_bss_23C, HU3D_CAM2);
    lbl_1_bss_23A = Hu3DModelCreateData(0xA2004F);
    Hu3DModelAttrSet(lbl_1_bss_23A, HU3D_MOTATTR_LOOP);
    Hu3DModelCameraSet(lbl_1_bss_23A, HU3D_CAM2);
    lbl_1_bss_21E = Hu3DModelCreateData(0xA20040);
    Hu3DModelAttrSet(lbl_1_bss_21E, HU3D_MOTATTR_LOOP);
    Hu3DModelCameraSet(lbl_1_bss_21E, HU3D_CAM2);
    lbl_1_bss_21C = Hu3DModelCreateData(0xA20042);
    if (quizWork->unk50 == 0) {
        Hu3DModelAttrSet(lbl_1_bss_21C, HU3D_MOTATTR_PAUSE);
    } else {
        Hu3DMotionTimeSet(lbl_1_bss_21C, Hu3DMotionMaxTimeGet(lbl_1_bss_21C));
    }
    Hu3DModelCameraSet(lbl_1_bss_21C, HU3D_CAM2);
    lbl_1_bss_238 = Hu3DModelCreateData(0xA20041);
    Hu3DModelAttrSet(lbl_1_bss_238, HU3D_MOTATTR_LOOP);
    Hu3DModelCameraSet(lbl_1_bss_238, HU3D_CAM2);
    lbl_1_bss_234 = Hu3DModelCreateData(0xA20044);
    if (quizWork->unk50 == 0) {
        Hu3DModelAttrSet(lbl_1_bss_234, HU3D_MOTATTR_PAUSE);
    } else {
        Hu3DMotionTimeSet(lbl_1_bss_234, Hu3DMotionMaxTimeGet(lbl_1_bss_234));
    }
    Hu3DModelCameraSet(lbl_1_bss_234, HU3D_CAM2);
    lbl_1_bss_232 = Hu3DModelCreateData(0xA20045);
    if (quizWork->unk50 == 0) {
        Hu3DModelAttrSet(lbl_1_bss_232, HU3D_MOTATTR_LOOP);
    } else {
        Hu3DModelAttrSet(lbl_1_bss_232, HU3D_ATTR_DISPOFF);
    }
    Hu3DModelCameraSet(lbl_1_bss_232, HU3D_CAM2);
    lbl_1_bss_230 = Hu3DModelCreateData(0xA20046);
    if (quizWork->unk50 == 0) {
        Hu3DModelAttrSet(lbl_1_bss_230, HU3D_MOTATTR_PAUSE);
        Hu3DModelAttrSet(lbl_1_bss_230, HU3D_ATTR_DISPOFF);
    } else {
        Hu3DMotionTimeSet(lbl_1_bss_230, Hu3DMotionMaxTimeGet(lbl_1_bss_230));
    }
    Hu3DModelCameraSet(lbl_1_bss_230, HU3D_CAM2);
    for (i = 0; i < 6; i++) {
        lbl_1_bss_224[i] = Hu3DModelCreateData(0xA20047);
        Hu3DModelAttrSet(lbl_1_bss_224[i], HU3D_MOTATTR_LOOP);
        if (quizWork->unk50 == 0) {
            Hu3DMotionStartEndSet(lbl_1_bss_224[i], 1.0f, 120.0f);
        } else {
            Hu3DMotionStartEndSet(lbl_1_bss_224[i], 161.0f, 280.0f);
            Hu3DMotionTimeSet(lbl_1_bss_224[i], Hu3DMotionMaxTimeGet(lbl_1_bss_224[i]));
        }
        Hu3DModelRotSet(lbl_1_bss_224[i], 0.0f, lbl_1_data_478[i], 0.0f);
        Hu3DModelPosSet(lbl_1_bss_224[i], 0.0f, lbl_1_data_490[i], 0.0f);
        Hu3DModelCameraSet(lbl_1_bss_224[i], HU3D_CAM2);
    }
    lbl_1_bss_222 = Hu3DModelCreateData(0xA20048);
    if (quizWork->unk50 == 0) {
        Hu3DModelAttrSet(lbl_1_bss_222, HU3D_MOTATTR_PAUSE);
    } else {
        Hu3DMotionTimeSet(lbl_1_bss_222, Hu3DMotionMaxTimeGet(lbl_1_bss_222));
    }
    Hu3DModelCameraSet(lbl_1_bss_222, HU3D_CAM2);
    lbl_1_bss_220 = Hu3DModelCreateData(0xA20049);
    if (quizWork->unk50 == 0) {
        Hu3DModelAttrSet(lbl_1_bss_220, HU3D_MOTATTR_PAUSE);
    } else {
        Hu3DMotionTimeSet(lbl_1_bss_220, Hu3DMotionMaxTimeGet(lbl_1_bss_220));
    }
    Hu3DModelCameraSet(lbl_1_bss_220, HU3D_CAM2);
    lbl_1_bss_1F8 = Hu3DModelCreateData(0xA2005C);
    Hu3DModelAttrSet(lbl_1_bss_1F8, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(lbl_1_bss_1F8, HU3D_MOTATTR_LOOP);
    Hu3DModelCameraSet(lbl_1_bss_1F8, HU3D_CAM2);
    Hu3DModelLayerSet(lbl_1_bss_1F8, 1);
    lbl_1_bss_202 = Hu3DModelCreateData(0xA2005E);
    Hu3DModelPosSet(lbl_1_bss_202, 0.0f, 0.0f, -350.0f);
    Hu3DModelAttrSet(lbl_1_bss_202, HU3D_ATTR_DISPOFF);
    Hu3DModelCameraSet(lbl_1_bss_202, HU3D_CAM2);
    fn_1_320F8();
    for (i = 0; i < 4; i++) {
        lbl_1_bss_214[i] = Hu3DModelCreateData(lbl_1_data_82C[i]);
        Hu3DModelAttrSet(lbl_1_bss_214[i], HU3D_MOTATTR_PAUSE);
        Hu3DModelCameraSet(lbl_1_bss_214[i], HU3D_CAM2);
        lbl_1_bss_20C[i] = Hu3DModelCreateData(0xA20057);
        Hu3DModelAttrSet(lbl_1_bss_20C[i], HU3D_MOTATTR_LOOP);
        Hu3DModelCameraSet(lbl_1_bss_20C[i], HU3D_CAM2);
        Hu3DModelPosSet(lbl_1_bss_20C[i], lbl_1_data_83C[i].x, lbl_1_data_83C[i].y, lbl_1_data_83C[i].z);
        lbl_1_bss_204[i] = Hu3DModelCreateData(0xA20058);
        Hu3DModelAttrSet(lbl_1_bss_204[i], HU3D_MOTATTR_LOOP);
        Hu3DModelCameraSet(lbl_1_bss_204[i], HU3D_CAM2);
        Hu3DModelPosSet(lbl_1_bss_204[i], lbl_1_data_83C[i].x, lbl_1_data_83C[i].y, lbl_1_data_83C[i].z);
        Hu3DModelLayerSet(lbl_1_bss_204[i], 1);
        if (quizWork->unk50 != 0) {
            Hu3DMotionTimeSet(lbl_1_bss_214[i], 45.0f);
        } else {
            Hu3DMotionTimeSet(lbl_1_bss_214[i], 0.0f);
            Hu3DModelAttrSet(lbl_1_bss_204[i], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrSet(lbl_1_bss_204[i], HU3D_MOTATTR_PAUSE);
        }
    }
    for (i = 0, k = 0; i < 4; i++) {
        if (quizWork->playerF[i] != 0) {
            lbl_1_bss_1FA[i] = Hu3DModelLink(lbl_1_bss_202);
            Hu3DModelPosSet(lbl_1_bss_1FA[i], lbl_1_data_698[quizWork->playerNum - 1][k].x, lbl_1_data_698[quizWork->playerNum - 1][k].y, -350.0f);
            k++;
            Hu3DModelAttrSet(lbl_1_bss_1FA[i], HU3D_ATTR_DISPOFF);
            Hu3DModelCameraSet(lbl_1_bss_1FA[i], HU3D_CAM2);
        }
    }
    lbl_1_bss_1EC[0] = Hu3DModelCreateData(0xA2004B);
    lbl_1_bss_1EC[1] = Hu3DModelLink(lbl_1_bss_1EC[0]);
    Hu3DModelAttrSet(lbl_1_bss_1EC[0], HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(lbl_1_bss_1EC[1], HU3D_ATTR_DISPOFF);
    Hu3DModelLayerSet(lbl_1_bss_1EC[0], 3);
    Hu3DModelLayerSet(lbl_1_bss_1EC[1], 3);
    lbl_1_bss_1E8 = HuSprAnimDataRead(0x210001);
    HuDataDirClose(0x210000);
    lbl_1_bss_314 = HuSprAnimDataRead(0xA20032);
    lbl_1_bss_310 = HuSprGrpCreate(1);
    HuSprGrpMemberSet(lbl_1_bss_310, 0, HuSprCreate(lbl_1_bss_314, 50, 2));
    HuSprAttrSet(lbl_1_bss_310, 0, HUSPR_ATTR_DISPOFF);
    HuPrcChildCreate(fn_1_1B7B4, 100, 0x1000, 0, lbl_1_bss_288);
    lbl_1_bss_304.x = 0.0f;
    lbl_1_bss_304.y = 0.0f;
    lbl_1_bss_30C = 2;
    lbl_1_bss_1E2 = Hu3DMotionCreateData(0xA20059);
    lbl_1_bss_1E0 = Hu3DMotionCreateData(0xA2005A);
    lbl_1_bss_1DE = Hu3DMotionCreateData(0xA2005B);
    lbl_1_bss_1DC = Hu3DJointMotionData(lbl_1_bss_23E, 0xA20050);
    mqBss_200 = HuSprAnimDataRead(0xA2001B);
    HuSprGrpMemberSet(mqBss_1F8[0], 0, HuSprCreate(mqBss_200, 49, 0));
    HuSprPosSet(mqBss_1F8[0], 0, 288.0f, 240.0f);
    HuSprScaleSet(mqBss_1F8[0], 0, 2.0f, 2.0f);
    HuSprTPLvlSet(mqBss_1F8[0], 0, 0.0f);
    HuSprColorSet(mqBss_1F8[0], 0, 255, 0, 0);
    HuSprAttrSet(mqBss_1F8[0], 0, HUSPR_ATTR_DISPOFF);
    HuSprAttrSet(mqBss_1F8[0], 0, HUSPR_ATTR_LINEAR);
    HuSprDrawNoSet(mqBss_1F8[0], 0, 0);
    lbl_1_bss_248 = Hu3DModelCreateData(0xA2002F);
    Hu3DModelCameraSet(lbl_1_bss_248, HU3D_CAM0);
    Hu3DModelAttrSet(lbl_1_bss_248, HU3D_ATTR_DISPOFF);
    lbl_1_bss_246 = Hu3DModelCreateData(0xA20030);
    Hu3DModelCameraSet(lbl_1_bss_246, HU3D_CAM0);
    Hu3DModelAttrSet(lbl_1_bss_246, HU3D_ATTR_DISPOFF);
    lbl_1_bss_244 = Hu3DModelCreateData(0xA20027);
    Hu3DModelCameraSet(lbl_1_bss_244, HU3D_CAM0);
    Hu3DModelAttrSet(lbl_1_bss_244, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(lbl_1_bss_244, HU3D_MOTATTR_PAUSE);
    lbl_1_bss_1D6 = Hu3DModelCreateData(0xA20061);
    Hu3DModelCameraSet(lbl_1_bss_1D6, HU3D_CAM1);
    Hu3DMotionSpeedSet(lbl_1_bss_1D6, 0.7f);
    Hu3DModelPosSet(lbl_1_bss_1D6, 0.0f, 0.0f, 1700.0f);
    Hu3DModelAttrSet(lbl_1_bss_1D6, HU3D_MOTATTR_LOOP);
    Hu3DModelAttrSet(lbl_1_bss_1D6, HU3D_ATTR_DISPOFF);
    lbl_1_bss_1D8 = Hu3DModelCreateData(0xA20062);
    Hu3DModelCameraSet(lbl_1_bss_1D8, HU3D_CAM1);
    Hu3DModelPosSet(lbl_1_bss_1D8, 0.0f, 0.0f, 1700.0f);
    Hu3DModelAttrSet(lbl_1_bss_1D8, HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrSet(lbl_1_bss_1D8, HU3D_ATTR_DISPOFF);
    lbl_1_bss_1D4 = Hu3DModelCreateData(0xA20060);
    Hu3DModelCameraSet(lbl_1_bss_1D4, HU3D_CAM1);
    Hu3DModelPosSet(lbl_1_bss_1D4, 0.0f, 0.0f, 200.0f);
    Hu3DModelAttrSet(lbl_1_bss_1D4, HU3D_ATTR_DISPOFF);
    lbl_1_bss_1D2 = Hu3DModelCreateData(0xA2005F);
    Hu3DModelCameraSet(lbl_1_bss_1D2, HU3D_CAM1);
    Hu3DModelAttrSet(lbl_1_bss_1D2, HU3D_ATTR_DISPOFF);
    Hu3DModelPosSet(lbl_1_bss_1D2, 0.0f, 0.0f, -10.0f);
    lbl_1_bss_1D0 = Hu3DModelLink(lbl_1_bss_1D2);
    Hu3DModelCameraSet(lbl_1_bss_1D0, HU3D_CAM1);
    Hu3DModelRotSet(lbl_1_bss_1D0, 0.0f, 180.0f, 0.0f);
    Hu3DModelAttrSet(lbl_1_bss_1D0, HU3D_ATTR_DISPOFF);
    Hu3DModelTPLvlSet(lbl_1_bss_1D0, 0.0f);
    Hu3DModelPosSet(lbl_1_bss_1D0, 0.0f, 0.0f, -10.0f);
    lbl_1_bss_250 = Hu3DModelCreateData(0xA20010);
    Hu3DModelCameraSet(lbl_1_bss_250, HU3D_CAM1);
    Hu3DModelPosSet(lbl_1_bss_250, 0.0f, 0.0f, -10.0f);
    Hu3DModelAttrSet(lbl_1_bss_250, HU3D_MOTATTR_LOOP);
    Hu3DModelAttrSet(lbl_1_bss_250, HU3D_ATTR_DISPOFF);
    lbl_1_bss_24E = Hu3DModelLink(lbl_1_bss_250);
    Hu3DModelCameraSet(lbl_1_bss_24E, HU3D_CAM1);
    Hu3DModelPosSet(lbl_1_bss_24E, 0.0f, 0.0f, -10.0f);
    Hu3DModelAttrSet(lbl_1_bss_24E, HU3D_MOTATTR_LOOP);
    Hu3DModelAttrSet(lbl_1_bss_24E, HU3D_ATTR_DISPOFF);
    if (quizWork->unk50 != 0) {
        Hu3DModelAttrReset(lbl_1_bss_24E, HU3D_ATTR_DISPOFF);
    } else {
        Hu3DModelAttrReset(lbl_1_bss_250, HU3D_ATTR_DISPOFF);
    }
    lbl_1_bss_24C = Hu3DModelCreateData(0xA20012);
    Hu3DModelCameraSet(lbl_1_bss_24C, HU3D_CAM1);
    Hu3DModelAttrSet(lbl_1_bss_24C, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(lbl_1_bss_24C, HU3D_MOTATTR_LOOP);
    lbl_1_bss_24A = Hu3DModelLink(lbl_1_bss_24C);
    Hu3DModelPosSet(lbl_1_bss_24A, 0.0f, 0.0f, 50.0f);
    Hu3DModelCameraSet(lbl_1_bss_24A, HU3D_CAM0);
    Hu3DModelAttrSet(lbl_1_bss_24A, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(lbl_1_bss_24A, HU3D_MOTATTR_LOOP);
    Hu3DModelLayerSet(lbl_1_bss_24A, 1);
    lbl_1_bss_6C = HuSprAnimDataRead(0xA20014);
    lbl_1_bss_68 = HuSprAnimDataRead(0xA20029);
    lbl_1_bss_64 = HuSprAnimDataRead(0xA20016);
    for (i = 0; i < 5; i++) {
        for (k = 0; k < 5; k++) {
            if (k == 0 && i == 0) {
                lbl_1_bss_198[k][i] = Hu3DModelCreateData(0xA20013);
            } else {
                lbl_1_bss_198[k][i] = Hu3DModelLink(lbl_1_bss_198[0][0]);
            }
            Hu3DModelPosSet(lbl_1_bss_198[k][i], 100.0f * (float)k, -300.0f + (500.0f - 100.0f * (float)i), 0.0f);
            Hu3DModelLayerSet(lbl_1_bss_198[k][i], 1);
            Hu3DModelAttrSet(lbl_1_bss_198[k][i], HU3D_MOTATTR_PAUSE);
            Hu3DModelAttrSet(lbl_1_bss_198[k][i], HU3D_MOTATTR_LOOP);
            lbl_1_bss_166[k][i] = Hu3DAnimCreate(lbl_1_bss_6C, lbl_1_bss_198[k][i], "vq_panel");
            Hu3DAnimBankSet(lbl_1_bss_166[k][i], 0);
            lbl_1_bss_134[k][i] = Hu3DAnimCreate(lbl_1_bss_68, lbl_1_bss_198[k][i], "vq_color");
            Hu3DAnimBankSet(lbl_1_bss_134[k][i], 0);
            lbl_1_bss_102[k][i] = Hu3DAnimCreate(lbl_1_bss_64, lbl_1_bss_198[k][i], "vq_ivent");
            Hu3DAnimBankSet(lbl_1_bss_102[k][i], 0);
            Hu3DModelAttrReset(lbl_1_bss_198[k][i], HU3D_ATTR_DISPOFF);
            Hu3DModelCameraSet(lbl_1_bss_198[k][i], HU3D_CAM0);
        }
    }
    lbl_1_bss_62 = Hu3DModelCreateData(0xA20019);
    Hu3DModelAttrSet(lbl_1_bss_62, HU3D_ATTR_DISPOFF);
    Hu3DModelCameraSet(lbl_1_bss_62, HU3D_CAM0);
    Hu3DModelLayerSet(lbl_1_bss_62, 1);
    lbl_1_bss_60 = Hu3DModelCreateData(0xA2001A);
    Hu3DModelAttrSet(lbl_1_bss_60, HU3D_ATTR_DISPOFF);
    Hu3DModelCameraSet(lbl_1_bss_60, HU3D_CAM0);
    Hu3DModelLayerSet(lbl_1_bss_60, 1);
    lbl_1_bss_100 = Hu3DModelCreateData(0xA20017);
    Hu3DModelAttrSet(lbl_1_bss_100, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(lbl_1_bss_100, HU3D_MOTATTR_PAUSE);
    Hu3DModelCameraSet(lbl_1_bss_100, HU3D_CAM0);
    lbl_1_bss_FE = Hu3DModelCreateData(0xA20018);
    Hu3DModelCameraSet(lbl_1_bss_FE, HU3D_CAM0);
    Hu3DModelScaleSet(lbl_1_bss_FE, 0.9f, 0.9f, 0.9f);
    Hu3DModelAttrSet(lbl_1_bss_FE, HU3D_ATTR_DISPOFF);
    for (i = 0; i < 4; i++) {
        for (k = 0; k < 3; k++) {
            lbl_1_bss_CC[i][k] = HuSprAnimDataRead(0xA20056);
            lbl_1_bss_B4[i][k] = Hu3DAnimCreate(lbl_1_bss_CC[i][k], lbl_1_bss_214[i], lbl_1_data_888[k]);
            Hu3DAnimBankSet(lbl_1_bss_B4[i][k], 0);
        }
    }
    lbl_1_bss_FC = Hu3DModelCreateData(0xA2004A);
    Hu3DModelCameraSet(lbl_1_bss_FC, HU3D_CAM0);
    Hu3DModelScaleSet(lbl_1_bss_FC, 0.5f, 0.5f, 0.5f);
    Hu3DModelLayerSet(lbl_1_bss_FC, 2);
    Hu3DModelAttrSet(lbl_1_bss_FC, HU3D_MOTATTR_LOOP);
    Hu3DModelAttrSet(lbl_1_bss_FC, HU3D_ATTR_DISPOFF);
    Hu3DModelPosSet(lbl_1_bss_FC, -425.0f, 240.0f, 10.0f);
    lbl_1_bss_5C = 0;
    omCameraViewSetMulti(HU3D_CAM0, &lbl_1_data_4FC);
    omCameraViewSetMulti(HU3D_CAM1, &lbl_1_data_518);
    if (HuMCMicGet() == 1) {
        OSReport("                                  HuMCInit(HUWIN_LANG_JAPAN)\n");
        result = HuMCInit(0);
        switch (result) {
            case MIC_RESULT_READY:
                break;
            case MIC_RESULT_NOCARD:
            case MIC_RESULT_WRONGDEVICE:
                break;
            case MIC_RESULT_FATAL_ERROR:
                break;
        }
        lbl_1_bss_B0 = HuMCContextCreate("/mic/ctx/micquiz_genre");
        lbl_1_bss_AE = HuMCContextCreate("/mic/ctx/micquiz_dokan");
    }
    mqFn_571C();
    quizWork->pauseEnableF = 1;
    if (omovlevtno == 0 || omovlevtno == 2 || omovlevtno == 3) {
        Hu3DModelAttrSet(lbl_1_bss_23C, HU3D_MOTATTR_PAUSE);
        if (omovlevtno == 2 || omovlevtno == 3) {
            omCameraViewSetMulti(HU3D_CAM2, &lbl_1_data_5DC);
        } else {
            omCameraViewSetMulti(HU3D_CAM2, &lbl_1_data_64C);
            fn_1_38B0();
        }
        for (i = 0; i < 5; i++) {
            for (k = 0; k < 5; k++) {
                if (k == 0) {
                    Hu3DAnimBankSet(lbl_1_bss_166[k][i], 0);
                    fn_1_E644(k, i, 1);
                } else {
                    Hu3DAnimBankSet(lbl_1_bss_166[k][i], 1);
                    fn_1_E670(k, i, 1);
                }
            }
        }
        if (quizWork->unk50 == 0) {
            fn_1_3BFC();
        }
        fn_1_3E7C();
        OSReport("-----------------------------First!!\n");
        lbl_1_bss_258 = 0;
    } else {
        if (mqFn_9330() == 7) {
            quizWork->type = quizWork->prevType;
        } else if (mqFn_9330() == 2 || mqFn_9330() == 5) {
            quizWork->difficulty = quizWork->prevDifficulty;
        }
        omCameraViewSetMulti(HU3D_CAM2, &lbl_1_data_534);
        fn_1_19DD4(0, 1, 0);
        OSReport("-----------------------------Not First!!\n");
        lbl_1_bss_258 = 1;
        fn_1_E6C0(quizWork->difficulty, quizWork->type, quizWork->winPlayer, quizWork->unk18);
        for (i = 0; i < 5; i++) {
            for (k = 0; k < 5; k++) {
                if (fn_1_E69C(k, i, 1) || fn_1_E69C(k, i, 2)) {
                    Hu3DAnimBankSet(lbl_1_bss_166[k][i], 0);
                } else {
                    Hu3DAnimBankSet(lbl_1_bss_166[k][i], 1);
                }
            }
        }
        fn_1_DDC4();
        fn_1_E474();
        if (quizWork->unk50 == 0) {
            fn_1_3BFC();
        }
        fn_1_3E7C();
        Hu3DModelAttrSet(lbl_1_bss_238, HU3D_ATTR_DISPOFF);
        if (quizWork->unk50 == 0) {
            for (i = 0; i < 2; i++) {
                Hu3DModelPosSet(lbl_1_bss_2A6[i], lbl_1_data_7E4[i].x, lbl_1_data_7E4[i].y, lbl_1_data_7E4[i].z);
                Hu3DModelRotSet(lbl_1_bss_2A6[i], lbl_1_data_7FC[i].x, lbl_1_data_7FC[i].y, lbl_1_data_7FC[i].z);
            }
        }
    }
    lbl_1_bss_58 = HuSprAnimRead(HuDataReadNum(0xA20033, HU_MEMNUM_OVL));
    lbl_1_bss_54 = HuSprAnimRead(HuDataReadNum(0xA20034, HU_MEMNUM_OVL));
    OSReport("**************** MQ ObjectSetup End ******************\n");
    HuPrcChildCreate(fn_1_7688, 100, 0x1800, 0, lbl_1_bss_288);
    HuPrcChildCreate(fn_1_1E448, 100, 0x1800, 0, lbl_1_bss_288);
    mqFn_261C(lbl_1_bss_288);
    mqFn_638C();
    quizWork->pauseEnableF = 1;
}

void fn_1_38B0(void)
{
    s32 i;
    s32 j;

    quizWork->quizNo = 0;
    quizWork->turnPlayer = 0;
    quizWork->winPlayer = -1;
    quizWork->unk18 = 1;
    quizWork->unk1C = 0;
    quizWork->difficulty = 0;
    quizWork->type = 0;
    quizWork->unk58 = 1;
    quizWork->pauseEnableF = 1;
    quizWork->randF = 1;
    quizWork->pauseF = 0;
    for (i = 0; i < 5; i++) {
        for (j = 0; j < 5; j++) {
            quizWork->panelF[j][i] = 0;
        }
    }
    quizWork->event = 8;
    for (i = 0; i < 4; i++) {
        quizWork->score[i] = 0;
        quizWork->charNo[i] = GwPlayerConf[i].charNo;
        quizWork->rank[i] = 1;
    }
    quizWork->unk50 = 0;
}

void fn_1_3A8C(s32 playerNo, s32 mode)
{
    if (mode == 0) {
        Hu3DModelKill(lbl_1_bss_20C[playerNo]);
        lbl_1_bss_20C[playerNo] = Hu3DModelCreateData(0xA20057);
        Hu3DModelAttrSet(lbl_1_bss_20C[playerNo], HU3D_MOTATTR_LOOP);
        Hu3DModelCameraSet(lbl_1_bss_20C[playerNo], HU3D_CAM2);
        Hu3DModelPosSet(lbl_1_bss_20C[playerNo], lbl_1_data_83C[playerNo].x, lbl_1_data_83C[playerNo].y, lbl_1_data_83C[playerNo].z);
    } else if (mode == 1) {
        Hu3DMotionSet(lbl_1_bss_20C[playerNo], lbl_1_bss_1E0);
    } else if (mode == 2) {
        Hu3DMotionSet(lbl_1_bss_20C[playerNo], lbl_1_bss_1DE);
    }
}

void fn_1_3BFC(void)
{
    s32 i;
    s32 j;

    for (i = 0; i < 2; i++) {
        if (i == 0) {
            lbl_1_bss_2A6[i] = Hu3DModelCreateData(0xA20000);
        } else {
            lbl_1_bss_2A6[i] = Hu3DModelCreateData(0xA20001);
        }
        for (j = 0; j < 4; j++) {
            lbl_1_bss_296[i][j] = Hu3DJointMotionData(lbl_1_bss_2A6[i], lbl_1_data_448[i][j]);
        }
        Hu3DModelAttrSet(lbl_1_bss_2A6[i], HU3D_MOTATTR_LOOP);
        Hu3DMotionSet(lbl_1_bss_2A6[i], lbl_1_bss_296[i][0]);
        Hu3DModelPosSet(lbl_1_bss_2A6[i], lbl_1_data_7B4[i].x, lbl_1_data_7B4[i].y, lbl_1_data_7B4[i].z);
        Hu3DModelRotSet(lbl_1_bss_2A6[i], lbl_1_data_7CC[i].x, lbl_1_data_7CC[i].y, lbl_1_data_7CC[i].z);
        Hu3DModelCameraSet(lbl_1_bss_2A6[i], HU3D_CAM2);
    }
    lbl_1_bss_2A6[2] = Hu3DModelCreateData(0xA20002);
    Hu3DModelCameraSet(lbl_1_bss_2A6[2], HU3D_CAM2);
    Hu3DModelHookSet(lbl_1_bss_2A6[1], "gN01m1-itemhook_R", lbl_1_bss_2A6[2]);
}

void fn_1_3E7C(void)
{
    s32 i;

    lbl_1_bss_294 = Hu3DModelCreateData(0xA2000B);
    for (i = 0; i < 4; i++) {
        lbl_1_bss_28C[i] = Hu3DJointMotionData(lbl_1_bss_294, lbl_1_data_468[i]);
    }
    if (quizWork->unk50 == 0) {
        Hu3DModelAttrSet(lbl_1_bss_294, HU3D_ATTR_DISPOFF);
    }
    fn_1_A4CC(0, 0.0f, HU3D_MOTATTR_LOOP);
    Hu3DModelPosSet(lbl_1_bss_294, lbl_1_data_814.x, lbl_1_data_814.y, lbl_1_data_814.z);
    Hu3DModelRotSet(lbl_1_bss_294, lbl_1_data_820.x, lbl_1_data_820.y, lbl_1_data_820.z);
    Hu3DModelCameraSet(lbl_1_bss_294, HU3D_CAM2);
}

void fn_1_3FE4(s16 layerNo)
{
    fn_1_407C(0, 0, 640, 480, 5, lbl_1_bss_30->bmp->data);
    Hu3DZClear();
}

void fn_1_4030(s16 layerNo)
{
    fn_1_407C(0, 0, 640, 480, 5, lbl_1_bss_34->bmp->data);
    Hu3DZClear();
}

void fn_1_407C(s16 x, s16 y, s32 w, s32 h, s32 format, void *buf)
{
    GXSetTexCopySrc(x, y, w, h);
    GXSetTexCopyDst(w, h, format, 0);
    GXCopyTex(buf, 1);
}

void fn_1_40FC(void)
{
    s32 i;

    HuAudSStreamFadeOut(mqBss_1F4, 1000);
    fn_1_1AFC4(30, 200);
    HuPrcSleep(30);
    fn_1_A3B4(0, 3, 8.0f, HU3D_MOTATTR_LOOP);
    fn_1_A3B4(1, 3, 8.0f, HU3D_MOTATTR_LOOP);
    for (i = 0; i < 4; i++) {
        if (quizWork->playerF[i] != 0) {
            fn_1_A678(i, 4, 8.0f, HU3D_MOTATTR_LOOP);
        }
    }
    HuPrcSleep(45);
    fn_1_A838(lbl_1_data_614, 120, HU3D_CAM2);
    mqBss_1F4 = HuAudSStreamPlay(97);
    Hu3DModelAttrReset(lbl_1_bss_234, HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrReset(lbl_1_bss_236, HU3D_MOTATTR_PAUSE);
    for (i = 0; i < 6; i++) {
        Hu3DMotionStartEndSet(lbl_1_bss_224[i], 121.0f, 160.0f);
        Hu3DModelAttrReset(lbl_1_bss_224[i], HU3D_MOTATTR_LOOP);
    }
    do {
        HuPrcVSleep();
    } while (Hu3DMotionEndCheck(lbl_1_bss_224[0]) == 0);
    for (i = 0; i < 6; i++) {
        Hu3DMotionStartEndSet(lbl_1_bss_224[i], 161.0f, 280.0f);
        Hu3DModelAttrSet(lbl_1_bss_224[i], HU3D_MOTATTR_LOOP);
    }
    HuPrcChildCreate(fn_1_48D8, 100, 0x1800, 0, lbl_1_bss_288);
    HuAudFXPlay(1295);
    Hu3DModelAttrSet(lbl_1_bss_232, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrReset(lbl_1_bss_230, HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrReset(lbl_1_bss_230, HU3D_ATTR_DISPOFF);
    HuPrcSleep(120);
    HuAudFXPlay(1298);
    Hu3DModelAttrReset(lbl_1_bss_1F8, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrReset(lbl_1_bss_24A, HU3D_ATTR_DISPOFF);
    HuPrcSleep(60);
    Hu3DModelAttrSet(lbl_1_bss_254, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrReset(lbl_1_bss_252, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(lbl_1_bss_24A, HU3D_ATTR_DISPOFF);
    HuPrcSleep(60);
    fn_1_1AED8(30);
    HuPrcSleep(30);
    fn_1_A838(lbl_1_data_5C0, 120, HU3D_CAM2);
    for (i = 0; i < 4; i++) {
        Hu3DModelAttrReset(lbl_1_bss_214[i], HU3D_MOTATTR_PAUSE);
    }
    HuPrcSleep(45);
    for (i = 0; i < 4; i++) {
        Hu3DModelAttrReset(lbl_1_bss_204[i], HU3D_MOTATTR_PAUSE);
        Hu3DModelAttrReset(lbl_1_bss_204[i], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(lbl_1_bss_214[i], HU3D_MOTATTR_PAUSE);
    }
    HuPrcChildCreate(fn_1_4868, 100, 0x1000, 0, lbl_1_bss_288);
    Hu3DModelAttrReset(lbl_1_bss_220, HU3D_MOTATTR_PAUSE);
    HuPrcSleep(120);
    fn_1_A838(lbl_1_data_5F8, 120, HU3D_CAM2);
    HuPrcChildCreate(fn_1_4808, 100, 0x1000, 0, lbl_1_bss_288);
    Hu3DModelAttrReset(lbl_1_bss_222, HU3D_MOTATTR_PAUSE);
    HuPrcSleep(150);
    Hu3DModelAttrReset(lbl_1_bss_21C, HU3D_MOTATTR_PAUSE);
    Hu3DMotionSet(lbl_1_bss_294, lbl_1_bss_28C[2]);
    Hu3DMotionTimeSet(lbl_1_bss_294, 100.0f);
    Hu3DModelAttrReset(lbl_1_bss_294, HU3D_ATTR_DISPOFF);
    HuPrcSleep(30);
    fn_1_1E3F8(60, 25.0f, 0.85f, 90.0f);
    HuAudFXPlay(1119);
    fn_1_A3B4(0, 2, 8.0f, 0);
    fn_1_A3B4(1, 2, 8.0f, 0);
    HuPrcSleep(8);
    HuPrcChildCreate(fn_1_4B00, 100, 0x1000, 0, lbl_1_bss_288);
    HuPrcChildCreate(fn_1_4CB8, 100, 0x1000, 0, lbl_1_bss_288);
    HuPrcSleep(70);
    for (i = 0; i < 4; i++) {
        if (quizWork->playerF[i] != 0) {
            fn_1_A678(i, 0, 8.0f, HU3D_MOTATTR_LOOP);
        }
    }
    fn_1_A4CC(0, 8.0f, HU3D_MOTATTR_LOOP);
    HuPrcSleep(8);
    Hu3DModelAttrSet(lbl_1_bss_1F8, HU3D_ATTR_DISPOFF);
}

void fn_1_4808(void)
{
    HuAudFXPlay(1294);
    HuPrcSleep(22);
    HuAudFXPlay(1294);
    HuPrcSleep(15);
    HuAudFXPlay(1294);
    HuPrcSleep(4);
    HuAudFXPlay(1294);
    HuPrcSleep(29);
    HuAudFXPlay(1294);
    HuPrcEnd();
    while (1) {
        HuPrcVSleep();
    }
}

void fn_1_4868(void)
{
    HuAudFXPlay(1294);
    HuPrcSleep(5);
    HuAudFXPlay(1294);
    HuPrcSleep(12);
    HuAudFXPlay(1294);
    HuPrcSleep(18);
    HuAudFXPlay(1294);
    HuPrcSleep(20);
    HuAudFXPlay(1294);
    HuPrcSleep(15);
    HuAudFXPlay(1294);
    HuPrcEnd();
    while (1) {
        HuPrcVSleep();
    }
}

void fn_1_48D8(void)
{
    s32 i;

    HuAudFXPlay(1107);
    HuSprAttrReset(mqBss_1F8[0], 0, HUSPR_ATTR_DISPOFF);
    for (i = 0; i < 360; i += 2) {
        HuSprTPLvlSet(mqBss_1F8[0], 0, HuAbs(HuSin(fn_1_4A68(i))));
        HuPrcVSleep();
    }
    HuSprAttrSet(mqBss_1F8[0], 0, HUSPR_ATTR_DISPOFF);
    HuPrcEnd();
    while (1) {
        HuPrcVSleep();
    }
}

float fn_1_4A68(float angle)
{
    angle = fmod(angle, 360.0);
    if (angle < -180.0f) {
        angle += 360.0f;
    } else if (angle > 180.0f) {
        angle -= 360.0f;
    }
    return angle;
}

void fn_1_4B00(void)
{
    s32 i;
    HuVecF pos;
    HuVecF rot;
    HuVecF posVel;
    HuVecF rotVel;

    Hu3DModelPosGet(lbl_1_bss_2A6[0], &pos);
    Hu3DModelRotGet(lbl_1_bss_2A6[0], &rot);
    posVel.x = 0.0f;
    posVel.y = 10.0f;
    posVel.z = 8.0f;
    rotVel.x = 5.0f;
    rotVel.y = 0.0f;
    rotVel.z = 10.0f;
    i = 0;
    for (i = 0; i < 120; i++) {
        HuPrcVSleep();
        if (Hu3DMotionTimeGet(lbl_1_bss_2A6[0]) > 10.0f) {
            Hu3DModelAttrSet(lbl_1_bss_2A6[0], HU3D_MOTATTR_PAUSE);
        }
        pos.x += posVel.x;
        pos.y += posVel.y;
        pos.z += posVel.z;
        rot.x += rotVel.x;
        rot.y += rotVel.y;
        rot.z += rotVel.z;
        Hu3DModelPosSet(lbl_1_bss_2A6[0], pos.x, pos.y, pos.z);
        Hu3DModelRotSet(lbl_1_bss_2A6[0], rot.x, rot.y, rot.z);
    }
    Hu3DModelAttrSet(lbl_1_bss_2A6[0], HU3D_ATTR_DISPOFF);
    HuPrcVSleep();
    HuPrcEnd();
}

void fn_1_4CB8(void)
{
    s32 i;
    HuVecF pos;
    HuVecF rot;
    HuVecF posVel;
    HuVecF rotVel;

    Hu3DModelPosGet(lbl_1_bss_2A6[1], &pos);
    Hu3DModelRotGet(lbl_1_bss_2A6[1], &rot);
    posVel.x = 0.0f;
    posVel.y = 10.0f;
    posVel.z = -8.0f;
    rotVel.x = 5.0f;
    rotVel.y = 0.0f;
    rotVel.z = -10.0f;
    i = 0;
    for (i = 0; i < 120; i++) {
        HuPrcVSleep();
        if (Hu3DMotionTimeGet(lbl_1_bss_2A6[1]) > 10.0f) {
            Hu3DModelAttrSet(lbl_1_bss_2A6[1], HU3D_MOTATTR_PAUSE);
        }
        pos.x += posVel.x;
        pos.y += posVel.y;
        pos.z += posVel.z;
        rot.x += rotVel.x;
        rot.y += rotVel.y;
        rot.z += rotVel.z;
        Hu3DModelPosSet(lbl_1_bss_2A6[1], pos.x, pos.y, pos.z);
        Hu3DModelRotSet(lbl_1_bss_2A6[1], rot.x, rot.y, rot.z);
    }
    Hu3DModelAttrSet(lbl_1_bss_2A6[1], HU3D_ATTR_DISPOFF);
    HuPrcVSleep();
    HuPrcEnd();
}

s32 fn_1_4E70(void)
{
    s32 j;
    s32 i;
    s32 lastRank;
    float angle;
    float value;
    s32 rankNum[4];
    s32 score[4];

    for (i = 0; i < 4; i++) {
        for (j = 0, rankNum[i] = 0; j < 4; j++) {
            if (quizWork->rank[j] == 1) {
                rankNum[i]++;
            }
        }
    }
    fn_1_8488();
    fn_1_A838(lbl_1_data_5F8, 120, HU3D_CAM2);
    fn_1_19DD4(1, 1, 0);
    if (quizWork->unk50 == 0) {
        Hu3DModelAttrSet(lbl_1_bss_250, HU3D_ATTR_DISPOFF);
    } else {
        Hu3DModelAttrSet(lbl_1_bss_24E, HU3D_ATTR_DISPOFF);
    }
    Hu3DModelAttrReset(lbl_1_bss_1D2, HU3D_ATTR_DISPOFF);
    for (j = 0, i = 0; j < 4; j++) {
        if (quizWork->playerF[j] != 0) {
            Hu3DModelPosSet(lbl_1_bss_2FC[j], lbl_1_data_698[quizWork->playerNum - 1][i].x, lbl_1_data_698[quizWork->playerNum - 1][i].y, lbl_1_data_698[quizWork->playerNum - 1][i].z);
            i++;
            Hu3DModelRotSet(lbl_1_bss_2FC[j], 0.0f, 0.0f, 0.0f);
        }
    }
    fn_1_1614C();
    fn_1_16620();
    fn_1_5EDC();
    lbl_1_bss_78 = HuAudFXPlay(31);
    HuAudSStreamFadeOut(mqBss_1F4, 1200);
    fn_1_5FA0();
    fn_1_A838(lbl_1_data_630, 120, HU3D_CAM2);
    fn_1_6628();
    for (j = 0; j < 4; j++) {
        score[j] = quizWork->score[j];
    }
    fn_1_A97C(score, 4);
    for (j = 0; j < 4; j++) {
        lbl_1_bss_7C[j] = -1;
    }
    for (j = 0, i = 0; j < 4; j++) {
        if (quizWork->score[j] == score[0]) {
            lbl_1_bss_7C[i] = j;
            i++;
        }
    }
    for (j = 0, i = 0; j < 4; j++) {
        if (quizWork->playerF[j] != 0) {
            Hu3DModelPosSet(lbl_1_bss_1F0[j], lbl_1_data_698[quizWork->playerNum - 1][i].x, lbl_1_data_698[quizWork->playerNum - 1][i].y, lbl_1_data_698[quizWork->playerNum - 1][i].z);
            i++;
            Hu3DModelRotSet(lbl_1_bss_1F0[j], 0.0f, 0.0f, 0.0f);
        }
    }
    if (fn_1_632C() != 0) {
        fn_1_5FA0();
        fn_1_18168();
        fn_1_5B74();
        mqBss_1F4 = HuAudSStreamPlay(49);
    } else {
        if (fn_1_632C() == 0) {
            fn_1_16A24();
            fn_1_16ECC(lbl_1_bss_7C[0]);
        }
        HuAudFXPlay(1287);
        if (quizWork->playerNum == rankNum[0]) {
            Hu3DModelAttrReset(lbl_1_bss_1FA[lbl_1_bss_7C[0]], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrReset(lbl_1_bss_1FA[lbl_1_bss_7C[1]], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrReset(lbl_1_bss_1FA[lbl_1_bss_7C[2]], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrReset(lbl_1_bss_1FA[lbl_1_bss_7C[3]], HU3D_ATTR_DISPOFF);
            fn_1_17B6C();
        } else {
            switch (rankNum[0]) {
                case 1:
                    Hu3DModelAttrReset(lbl_1_bss_1FA[lbl_1_bss_7C[0]], HU3D_ATTR_DISPOFF);
                    fn_1_171CC(lbl_1_bss_7C[0], lbl_1_bss_7C[1], lbl_1_bss_7C[2], lbl_1_bss_7C[3]);
                    break;
                case 2:
                    Hu3DModelAttrReset(lbl_1_bss_1FA[lbl_1_bss_7C[0]], HU3D_ATTR_DISPOFF);
                    Hu3DModelAttrReset(lbl_1_bss_1FA[lbl_1_bss_7C[1]], HU3D_ATTR_DISPOFF);
                    fn_1_1745C(lbl_1_bss_7C[0], lbl_1_bss_7C[1], lbl_1_bss_7C[2], lbl_1_bss_7C[3]);
                    break;
                case 3:
                    Hu3DModelAttrReset(lbl_1_bss_1FA[lbl_1_bss_7C[0]], HU3D_ATTR_DISPOFF);
                    Hu3DModelAttrReset(lbl_1_bss_1FA[lbl_1_bss_7C[1]], HU3D_ATTR_DISPOFF);
                    Hu3DModelAttrReset(lbl_1_bss_1FA[lbl_1_bss_7C[2]], HU3D_ATTR_DISPOFF);
                    fn_1_1778C(lbl_1_bss_7C[0], lbl_1_bss_7C[1], lbl_1_bss_7C[2], lbl_1_bss_7C[3]);
                    break;
            }
        }
        HuAudFXPlay(32);
        lbl_1_bss_74 = HuAudJinglePlay(93);
        do {
            HuPrcVSleep();
        } while (HuAudSStreamStatGet(lbl_1_bss_74) != 0);
        lbl_1_bss_74 = 0;
        for (j = 0; j < 4; j++) {
            Hu3DModelAttrSet(lbl_1_bss_1FA[lbl_1_bss_7C[j]], HU3D_ATTR_DISPOFF);
        }
        mqBss_1F4 = HuAudSStreamPlay(99);
        Hu3DModelTPLvlSet(lbl_1_bss_1D0, 0.0f);
        Hu3DModelAttrReset(lbl_1_bss_1D0, HU3D_ATTR_DISPOFF);
        angle = 0.0f;
        for (j = 0; j < 10; j++) {
            HuPrcVSleep();
            value = HuSin(angle);
            Hu3DModelTPLvlSet(lbl_1_bss_1D0, value);
            angle += 9.0f;
        }
        Hu3DModelAttrSet(lbl_1_bss_1D2, HU3D_ATTR_DISPOFF);
        angle = 90.0f;
        for (j = 0; j < 10; j++) {
            HuPrcVSleep();
            value = HuSin(angle);
            Hu3DModelTPLvlSet(lbl_1_bss_1D0, value);
            angle += 9.0f;
        }
        Hu3DModelTPLvlSet(lbl_1_bss_1D0, 0.0f);
        Hu3DModelAttrSet(lbl_1_bss_1D0, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(lbl_1_bss_1D6, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(lbl_1_bss_1D4, HU3D_ATTR_DISPOFF);
        HuPrcChildCreate(fn_1_62C8, 100, 0x1800, 0, lbl_1_bss_288);
        HuPrcSleep(10);
        Hu3DModelAttrReset(lbl_1_bss_1D8, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(lbl_1_bss_1D8, HU3D_MOTATTR_PAUSE);
        HuPrcSleep(45);
        fn_1_5B74();
        angle = 90.0f;
        for (j = 0; j < 20; j++) {
            HuPrcVSleep();
            value = HuSin(angle);
            Hu3DModelTPLvlSet(lbl_1_bss_1D0, value);
            angle += 4.5f;
        }
        HuPrcChildCreate(fn_1_6514, 100, 0x1000, 0, lbl_1_bss_288);
        for (j = 0; j < 4; j++) {
            if (lbl_1_bss_7C[j] != -1) {
                fn_1_A678(lbl_1_bss_7C[j], 1, 8.0f, 0);
            }
        }
        HuPrcSleep(180);
        lastRank = fn_1_6478();
        if (quizWork->unk50 != 0 && fn_1_640C() == 0) {
            fn_1_186E8();
            HuPrcSleep(120);
            fn_1_18800();
            HuPrcSleep(120);
            for (j = 0; j < 4; j++) {
                if (quizWork->playerF[j] != 0 && quizWork->rank[j] == lastRank) {
                    Hu3DModelAttrReset(lbl_1_bss_1F0[j], HU3D_ATTR_DISPOFF);
                    HuAudFXPlay(1290);
                    fn_1_A678(j, 3, 16.0f, 0);
                }
            }
            HuPrcSleep(93);
            for (j = 0; j < 4; j++) {
                if (quizWork->playerF[j] != 0 && quizWork->rank[j] == lastRank) {
                    Hu3DModelAttrSet(lbl_1_bss_1F0[j], HU3D_ATTR_DISPOFF);
                    fn_1_A678(j, 6, 8.0f, HU3D_MOTATTR_LOOP);
                }
            }
        }
    }
    fn_1_17D68();
    if (mqFn_1E30(-1) == 0) {
        return 0;
    } else {
        fn_1_17F64();
        return 1;
    }
}

void fn_1_5B74(void)
{
    s32 i;

    for (i = 0; i < 120; i++) {
        HuPrcVSleep();
        lbl_1_bss_284 = (s32)((float)lbl_1_bss_284 + 2.0f * lbl_1_bss_274);
        if (lbl_1_bss_284 > 255) {
            lbl_1_bss_284 = 255;
        }
        lbl_1_bss_280 = (s32)((float)lbl_1_bss_280 + 2.0f * lbl_1_bss_274);
        if (lbl_1_bss_280 > 255) {
            lbl_1_bss_280 = 255;
        }
        lbl_1_bss_27C = (s32)((float)lbl_1_bss_27C + 2.0f * lbl_1_bss_274);
        if (lbl_1_bss_27C > 255) {
            lbl_1_bss_27C = 255;
        }
        lbl_1_bss_278 = (s32)((float)lbl_1_bss_278 + 2.0f * lbl_1_bss_274);
        if (lbl_1_bss_278 > 255) {
            lbl_1_bss_278 = 255;
        }
        Hu3DGLightColorSet(lbl_1_bss_264, lbl_1_bss_284, lbl_1_bss_280, lbl_1_bss_27C, lbl_1_bss_278);
        Hu3DGLightColorSet(lbl_1_bss_260, lbl_1_bss_284, lbl_1_bss_280, lbl_1_bss_27C, lbl_1_bss_278);
        Hu3DGLightColorSet(lbl_1_bss_25C, lbl_1_bss_284, lbl_1_bss_280, lbl_1_bss_27C, lbl_1_bss_278);
    }
}

void fn_1_5EDC(void)
{
    lbl_1_bss_284 = lbl_1_data_4F8.r;
    lbl_1_bss_280 = lbl_1_data_4F8.g;
    lbl_1_bss_27C = lbl_1_data_4F8.b;
    lbl_1_bss_278 = lbl_1_data_4F8.a;
    lbl_1_bss_274 = 2.0f;
    lbl_1_bss_270 = 2.0f;
    lbl_1_bss_26C = 2.0f;
    lbl_1_bss_268 = 2.0f;
}

void fn_1_5FA0(void)
{
    s32 i;

    for (i = 0; i < 120; i++) {
        HuPrcVSleep();
        lbl_1_bss_284 = (s32)((float)lbl_1_bss_284 - lbl_1_bss_274);
        if (lbl_1_bss_284 < 0) {
            lbl_1_bss_284 = 0;
        }
        lbl_1_bss_280 = (s32)((float)lbl_1_bss_280 - lbl_1_bss_274);
        if (lbl_1_bss_280 < 0) {
            lbl_1_bss_280 = 0;
        }
        lbl_1_bss_27C = (s32)((float)lbl_1_bss_27C - lbl_1_bss_274);
        if (lbl_1_bss_27C < 0) {
            lbl_1_bss_27C = 0;
        }
        lbl_1_bss_278 = (s32)((float)lbl_1_bss_278 - lbl_1_bss_274);
        if (lbl_1_bss_278 < 0) {
            lbl_1_bss_278 = 0;
        }
        Hu3DGLightColorSet(lbl_1_bss_264, lbl_1_bss_284, lbl_1_bss_280, lbl_1_bss_27C, lbl_1_bss_278);
        Hu3DGLightColorSet(lbl_1_bss_260, lbl_1_bss_284, lbl_1_bss_280, lbl_1_bss_27C, lbl_1_bss_278);
        Hu3DGLightColorSet(lbl_1_bss_25C, lbl_1_bss_284, lbl_1_bss_280, lbl_1_bss_27C, lbl_1_bss_278);
    }
}

void fn_1_62C8(void)
{
    float value;

    value = 0.0f;
    while (1) {
        HuPrcVSleep();
        Hu3DModelRotSet(lbl_1_bss_1D8, 0.0f, value, 0.0f);
        value += 0.6f;
    }
}

s32 fn_1_632C(void)
{
    s32 i;

    for (i = 0; i < 4; i++) {
        if (quizWork->playerF[i] != 0 && quizWork->score[i] != 0) {
            return 0;
        }
    }
    return 1;
}

s32 fn_1_639C(void)
{
    s32 i;

    for (i = 0; i < 4; i++) {
        if (quizWork->playerF[i] != 0 && quizWork->score[i] == 0) {
            return 0;
        }
    }
    return 1;
}

s32 fn_1_640C(void)
{
    s32 i;

    for (i = 0; i < 4; i++) {
        if (quizWork->playerF[i] != 0 && quizWork->rank[i] != 1) {
            return 0;
        }
    }
    return 1;
}

s32 fn_1_6478(void)
{
    u8 i;
    u8 lastRank;

    lastRank = 1;
    for (i = 0; i < 4; i++) {
        if (quizWork->playerF[i] != 0 && quizWork->rank[i] > lastRank) {
            lastRank = quizWork->rank[i];
        }
    }
    return lastRank;
}

void fn_1_6514(void)
{
    s32 i;
    s32 no;
    HuVecF pos;

    while (1) {
        for (i = 0, no = 0; i < 4; i++) {
            if (lbl_1_bss_7C[i] != -1) {
                pos.x = lbl_1_data_698[quizWork->playerNum - 1][lbl_1_bss_7C[no]].x;
                pos.y = 480.0f;
                pos.z = 100.0f + lbl_1_data_698[quizWork->playerNum - 1][lbl_1_bss_7C[no]].z;
                no++;
                fn_1_32250(&pos, 5);
            }
        }
        HuPrcSleep(40);
    }
}

void fn_1_6628(void)
{
    float angle;
    float value;
    float posX;

    Hu3DModelPosSet(lbl_1_bss_202, 0.0f, 0.0f, -350.0f);
    Hu3DModelScaleSet(lbl_1_bss_202, 0.0f, 1.0f, 1.0f);
    Hu3DModelAttrReset(lbl_1_bss_202, HU3D_ATTR_DISPOFF);
    angle = 0.0f;
    value = 0.0f;
    do {
        HuPrcVSleep();
        value = HuSin(angle);
        Hu3DModelScaleSet(lbl_1_bss_202, value, 1.0f, 1.0f);
        angle += 3.0f;
    } while (!(angle >= 90.0f));
    Hu3DModelScaleSet(lbl_1_bss_202, 1.0f, 1.0f, 1.0f);
    angle = 0.0f;
    posX = 0.0f;
    do {
        HuPrcVSleep();
        posX = 220.0 * HuSin(angle);
        Hu3DModelPosSet(lbl_1_bss_202, posX, 0.0f, -350.0f);
        angle += 1.5f;
    } while (!(angle >= 720.0f));
    angle = 90.0f;
    value = 0.0f;
    if (fn_1_632C() != 0) {
        HuAudFXStop(lbl_1_bss_78);
        HuAudFXPlay(1280);
    }
    do {
        HuPrcVSleep();
        value = HuSin(angle);
        Hu3DModelScaleSet(lbl_1_bss_202, value, 1.0f, 1.0f);
        angle += 3.0f;
    } while (!(angle >= 180.0f));
    Hu3DModelScaleSet(lbl_1_bss_202, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrSet(lbl_1_bss_202, HU3D_ATTR_DISPOFF);
}

void fn_1_69D0(s32 no)
{
    switch (no) {
        case 0:
            fn_1_E7F4(0);
            mqFn_1CD0(0);
            mqFn_1BAC(mqData_23C[no], 1, 0);
            mqFn_1DF0();
            mqFn_1C80();
            break;
        case 1:
            fn_1_E7F4(1);
            mqFn_1CD0(1);
            mqFn_1BAC(mqData_23C[no], 1, 1);
            mqFn_1DF0();
            mqFn_1C80();
            break;
        case 2:
            fn_1_E7F4(2);
            mqFn_1CD0(0);
            mqFn_1BAC(mqData_23C[no], 1, 0);
            mqFn_1DF0();
            mqFn_1C80();
            break;
        case 3:
            fn_1_E7F4(3);
            mqFn_1CD0(1);
            mqFn_1BAC(mqData_23C[no], 1, 1);
            mqFn_1DF0();
            mqFn_1C80();
            break;
        case 4:
            fn_1_E7F4(4);
            mqFn_1CD0(3);
            mqFn_1BAC(mqData_23C[no], 1, 3);
            mqFn_1DF0();
            mqFn_1C80();
            break;
        case 5:
            fn_1_E7F4(5);
            mqFn_1CD0(3);
            mqFn_1BAC(mqData_23C[no], 1, 3);
            mqFn_1DF0();
            mqFn_1C80();
            break;
        case 6:
            fn_1_E7F4(6);
            mqFn_1CD0(3);
            mqFn_1BAC(mqData_23C[no], 1, 3);
            mqFn_1DF0();
            mqFn_1C80();
            break;
        case 7:
            fn_1_E7F4(7);
            quizWork->prevType = quizWork->type;
            quizWork->type = MICQUIZ_TYPE_UNREASONABLE;
            mqFn_1CD0(3);
            mqFn_1BAC(mqData_23C[no], 1, 3);
            mqFn_1DF0();
            mqFn_1C80();
            break;
    }
}

void fn_1_74C0(void)
{
    s32 i;

    if (quizWork->unk50 == 0) {
        Hu3DModelAttrSet(lbl_1_bss_2A6[0], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(lbl_1_bss_2A6[1], HU3D_ATTR_DISPOFF);
    } else {
        Hu3DModelAttrSet(lbl_1_bss_294, HU3D_ATTR_DISPOFF);
    }
    for (i = 0; i < 4; i++) {
        Hu3DModelAttrSet(lbl_1_bss_214[i], HU3D_ATTR_DISPOFF);
        if (quizWork->playerF[i] != 0) {
            Hu3DModelAttrSet(lbl_1_bss_2FC[i], HU3D_ATTR_DISPOFF);
        }
    }
}

void fn_1_75A4(void)
{
    s32 i;

    if (quizWork->unk50 == 0) {
        Hu3DModelAttrReset(lbl_1_bss_2A6[0], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(lbl_1_bss_2A6[1], HU3D_ATTR_DISPOFF);
    } else {
        Hu3DModelAttrReset(lbl_1_bss_294, HU3D_ATTR_DISPOFF);
    }
    for (i = 0; i < 4; i++) {
        Hu3DModelAttrReset(lbl_1_bss_214[i], HU3D_ATTR_DISPOFF);
        if (quizWork->playerF[i] != 0) {
            Hu3DModelAttrReset(lbl_1_bss_2FC[i], HU3D_ATTR_DISPOFF);
        }
    }
}

void fn_1_7688(void)
{
    s32 i;
    s32 j;
    OMOVLHIS *his;
    s32 endNo;
    s32 result;
    s32 playerNo;

    his = omOvlHisGet(0);
    if (lbl_1_bss_258 == 0) {
        mqBss_1F4 = HuAudSStreamPlay(95);
        fn_1_A790(0, 60);
        HuPrcSleep(10);
        if (omovlevtno == 0) {
            fn_1_A838(lbl_1_data_5DC, 120, HU3D_CAM2);
        }
        Hu3DModelAttrSet(lbl_1_bss_238, HU3D_ATTR_DISPOFF);
        if (omovlevtno == 0) {
            fn_1_E91C();
        }
        if (omovlevtno == 0 && fn_1_EF58() == 0) {
            fn_1_A3B4(1, 0, 8.0f, HU3D_MOTATTR_LOOP);
            quizWork->pauseEnableF = 0;
            fn_1_1B9D4();
            quizWork->pauseEnableF = 1;
            WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 60);
            fn_1_A790(0, 20);
            omOvlHisChg(0, 102, 2, his->stat);
            quizWork->type = 6;
            quizWork->turnPlayer = 0;
            quizWork->event = 3;
            quizWork->unk58 = 0;
            omOvlCall(103, 0, 0);
            while (1) {
                HuPrcVSleep();
            }
        }
        if ((omovlevtno == 2 || omovlevtno == 0) && fn_1_F084() == 0) {
            WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 60);
            fn_1_A790(0, 20);
            omOvlHisChg(0, 102, 3, his->stat);
            quizWork->type = 7;
            quizWork->turnPlayer = 0;
            quizWork->event = 8;
            omOvlCall(103, 0, 0);
            while (1) {
                HuPrcVSleep();
            }
        }
        mqFn_1C80();
        omOvlHisChg(0, 102, 1, his->stat);
        fn_1_A3B4(1, 0, 8.0f, HU3D_MOTATTR_LOOP);
        fn_1_F1B0();
        for (i = 0; i < 4; i++) {
            if (quizWork->playerF[i] != 0) {
                fn_1_A838(lbl_1_data_550[i], 45, HU3D_CAM2);
                for (j = 0; j < 2; j++) {
                    Hu3DModelPosSet(lbl_1_bss_2A6[j], lbl_1_data_7E4[j].x, lbl_1_data_7E4[j].y, lbl_1_data_7E4[j].z);
                    Hu3DModelRotSet(lbl_1_bss_2A6[j], lbl_1_data_7FC[j].x, lbl_1_data_7FC[j].y, lbl_1_data_7FC[j].z);
                }
                HuAudFXPlay(lbl_1_data_388[quizWork->charNo[i]]);
                fn_1_3A8C(i, 1);
                fn_1_A678(i, 5, 8.0f, 0);
                fn_1_F3CC(i);
                HuPrcSleep(8);
                fn_1_A748(i);
                mqFn_1C80();
                fn_1_A678(i, 0, 16.0f, HU3D_MOTATTR_LOOP);
                fn_1_3A8C(i, 0);
            }
        }
        mqFn_1C80();
        fn_1_A838(lbl_1_data_5C0, 60, HU3D_CAM2);
        Hu3DModelAttrSet(lbl_1_bss_21E, HU3D_MOTATTR_PAUSE);
        fn_1_F568();
        HuAudSStreamFadeOut(mqBss_1F4, 2000);
        fn_1_19D5C();
        quizWork->quizNo = 1;
        fn_1_3A8C(quizWork->turnPlayer, 2);
        fn_1_A838(lbl_1_data_534, 90, HU3D_CAM2);
        fn_1_8520();
        fn_1_19DD4(0, 1, 1);
        mqBss_1F4 = HuAudSStreamPlay(96);
        fn_1_F6B4();
        if (HuMCMicGet() == 1) {
            mqFn_5BB0(quizWork->turnPlayer);
        }
        do {
        } while (fn_1_C458() == -1);
        fn_1_8234();
        while (1) {
            HuPrcVSleep();
        }
    }
    fn_1_83F0();
    fn_1_A790(0, 60);
    if (quizWork->unk50 == 0) {
        mqBss_1F4 = HuAudSStreamPlay(96);
    } else {
        mqBss_1F4 = HuAudSStreamPlay(98);
    }
    HuPrcSleep(10);
    if (fn_1_8590() == 0) {
        fn_1_A838(lbl_1_data_5C0, 60, HU3D_CAM2);
    }
    fn_1_ABF4();
    fn_1_E80C();
    quizWork->quizNo++;
    do {
        quizWork->turnPlayer++;
        if (quizWork->turnPlayer == 4) {
            quizWork->turnPlayer = 0;
        }
        playerNo = quizWork->turnPlayer;
    } while (quizWork->playerF[playerNo] == 0);
    fn_1_A898();
    if (quizWork->quizNo == quizWork->playerNum * 3 + 1) {
        fn_1_129D4();
    }
    if (quizWork->quizNo == quizWork->playerNum * 5) {
        HuAudFXPlay(1284);
        fn_1_123A0();
        HuPrcSleep(120);
    }
    endNo = quizWork->playerNum * 5 + 1;
    if (quizWork->quizNo == endNo) {
        quizWork->pauseEnableF = 0;
        result = fn_1_4E70();
        WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 60);
        HuAudSStreamFadeOut(mqBss_1F4, 600);
        fn_1_A790(0, 20);
        omOvlHisChg(0, 102, 0, his->stat);
        if (result != 0) {
            HuMCSessionClose();
            HuMCClose();
            fn_1_A308();
            omOvlReturn(1);
        } else {
            if (HuMCMicGet() == 1) {
                HuMCSessionClose();
                HuMCClose();
            }
            fn_1_A308();
            omOvlReturn(0);
            OSReport("          HEAP_HEAP Malloc Size %x\n", HuMemUsedMallocSizeGet(0));
        }
        HuPrcEnd();
        while (1) {
            HuPrcVSleep();
        }
    }
    if (quizWork->quizNo != quizWork->playerNum * 5) {
        if (quizWork->quizNo == quizWork->playerNum * 3 + 1 && quizWork->unk50 != 0) {
            fn_1_119FC();
        } else {
            fn_1_1170C();
        }
    }
    fn_1_A838(lbl_1_data_534, 90, HU3D_CAM2);
    fn_1_8520();
    if (HuMCMicGet() == 1) {
        mqFn_5BB0(quizWork->turnPlayer);
    }
    do {
    } while (fn_1_C458() == -1);
    fn_1_8234();
    while (1) {
        HuPrcVSleep();
    }
}

void fn_1_8234(void)
{
    s32 i;
    OMOVLHIS *his;

    his = omOvlHisGet(0);
    quizWork->pauseEnableF = 0;
    fn_1_AAFC();
    fn_1_FE40();
    HuAudSStreamFadeOut(mqBss_1F4, 600);
    fn_1_A570();
    if (HuMCMicGet() == 1) {
        HuMCClose();
    }
    omOvlHisChg(0, 102, 1, his->stat);
    GameMesPauseEnable(0);
    _SetFlag(0x1000B);
    fn_1_A308();
    quizWork->unk58 = 0;
    for (i = 0; i < 2; i++) {
        quizWork->unk14[i] = -1;
        quizWork->unk16[i] = -1;
    }
    if (quizWork->type == 2) {
        if (!frandmod(2)) {
            OSReport("&&&&&&&&&&&&&&&&&&&&&&&&&omOvlCall( DLL_micquizmyokodll )\n");
            omOvlCall(104, 0, 0);
        } else {
            OSReport("&&&&&&&&&&&&&&&&&&&&&&&&&omOvlCall( DLL_micquizishidll )\n");
            omOvlCall(103, 0, 0);
        }
    } else {
        OSReport("&&&&&&&&&&&&&&&&&&&&&&&&&omOvlCall( QuizDll[StWork->QKind] )\n");
        omOvlCallEx(lbl_1_data_894[quizWork->type], 1, 0, 0);
    }
}

void fn_1_83F0(void)
{
    s32 i;

    if (quizWork->unk50 != 0) {
        Hu3DModelAttrSet(lbl_1_bss_294, HU3D_ATTR_DISPOFF);
    } else {
        for (i = 0; i < 2; i++) {
            Hu3DModelAttrSet(lbl_1_bss_2A6[i], HU3D_ATTR_DISPOFF);
        }
    }
    Hu3DModelAttrSet(lbl_1_bss_222, HU3D_ATTR_DISPOFF);
}

void fn_1_8488(void)
{
    s32 i;

    if (quizWork->unk50 != 0) {
        Hu3DModelAttrReset(lbl_1_bss_294, HU3D_ATTR_DISPOFF);
    } else {
        for (i = 0; i < 2; i++) {
            Hu3DModelAttrReset(lbl_1_bss_2A6[i], HU3D_ATTR_DISPOFF);
        }
    }
    Hu3DModelAttrReset(lbl_1_bss_222, HU3D_ATTR_DISPOFF);
}

void fn_1_8520(void)
{
    s32 i;

    for (i = 0; i < 4; i++) {
        if (quizWork->playerF[i] != 0) {
            Hu3DModelAttrSet(lbl_1_bss_2FC[i], HU3D_ATTR_DISPOFF);
        }
    }
}

s32 fn_1_8590(void)
{
    HUPROCESS *process;
    s32 result;

    process = NULL;
    result = 0;
    if (quizWork->unk14[0] == 1 && mqFn_9330() == 3) {
        fn_1_DF9C(0);
        HuPrcSleep(30);
        fn_1_A838(lbl_1_data_550[quizWork->unk16[0]], 60, HU3D_CAM2);
        result = 0;
        if (quizWork->unk50 != 0) {
            process = HuPrcCreate(fn_1_9860, 100, 0x1800, 0);
            process->property = (void *)quizWork->unk16[0];
            fn_1_1153C();
            HuPrcSleep(185);
            fn_1_A678(quizWork->unk16[0], 0, 16.0f, HU3D_MOTATTR_LOOP);
        } else {
            HuAudFXPlay(lbl_1_data_3E0[quizWork->charNo[quizWork->unk16[0]]]);
            fn_1_A678(quizWork->unk16[0], 8, 8.0f, 0);
            HuPrcSleep(8);
            fn_1_A748(quizWork->unk16[0]);
            fn_1_1065C(quizWork->unk16[0]);
            HuPrcSleep(120);
            fn_1_A678(quizWork->unk16[0], 0, 16.0f, HU3D_MOTATTR_LOOP);
        }
    } else if (quizWork->unk14[0] == 1 && quizWork->unk14[1] == 0) {
        fn_1_DF9C(1);
        HuPrcSleep(30);
        if (quizWork->unk50 != 0) {
            if (mqFn_9330() != 6) {
                fn_1_A838(lbl_1_data_5C0, 60, HU3D_CAM2);
                result = 1;
            } else {
                fn_1_A838(lbl_1_data_550[quizWork->unk16[1]], 60, HU3D_CAM2);
                result = 0;
            }
        } else {
            fn_1_A838(lbl_1_data_550[quizWork->unk16[1]], 60, HU3D_CAM2);
            result = 0;
        }
        fn_1_3A8C(quizWork->unk16[1], 2);
        fn_1_9284(1);
        if (quizWork->unk50 != 0) {
            if (mqFn_9330() != 6) {
                process = HuPrcCreate(fn_1_9860, 100, 0x1800, 0);
                process->property = (void *)quizWork->unk16[0];
                fn_1_112B0();
                HuPrcSleep(185);
                fn_1_A678(quizWork->unk16[0], 0, 16.0f, HU3D_MOTATTR_LOOP);
            }
        }
    } else if (quizWork->unk14[0] == 0) {
        fn_1_DF9C(1);
        HuPrcSleep(30);
        fn_1_A838(lbl_1_data_550[quizWork->unk16[0]], 60, HU3D_CAM2);
        result = 0;
        fn_1_3A8C(quizWork->unk16[0], 2);
        fn_1_9284(0);
    } else if (quizWork->unk14[0] == 2) {
        fn_1_DF9C(0);
        HuPrcSleep(30);
        fn_1_A838(lbl_1_data_550[quizWork->unk16[0]], 60, HU3D_CAM2);
        result = 0;
        if (quizWork->unk50 != 0) {
            process = HuPrcCreate(fn_1_9860, 100, 0x1800, 0);
            process->property = (void *)quizWork->unk16[0];
            fn_1_11424();
            HuPrcSleep(185);
            fn_1_A678(quizWork->unk16[0], 0, 16.0f, HU3D_MOTATTR_LOOP);
        } else {
            HuAudFXPlay(lbl_1_data_3E0[quizWork->charNo[quizWork->unk16[0]]]);
            fn_1_A678(quizWork->unk16[0], 8, 8.0f, 0);
            HuPrcSleep(8);
            fn_1_A748(quizWork->unk16[0]);
            fn_1_1042C();
            HuPrcSleep(120);
            fn_1_A678(quizWork->unk16[0], 0, 16.0f, HU3D_MOTATTR_LOOP);
        }
    } else if (quizWork->unk14[0] == 1 && quizWork->unk14[1] == 1) {
        fn_1_DF9C(0);
        HuPrcSleep(30);
        fn_1_A838(lbl_1_data_5C0, 60, HU3D_CAM2);
        result = 1;
        if (quizWork->unk50 != 0) {
            process = HuPrcCreate(fn_1_9860, 100, 0x1800, 0);
            process->property = (void *)quizWork->unk16[0];
            process = HuPrcCreate(fn_1_9860, 100, 0x1800, 0);
            process->property = (void *)quizWork->unk16[1];
            fn_1_1153C();
            HuPrcSleep(185);
            fn_1_A678(quizWork->unk16[0], 0, 16.0f, HU3D_MOTATTR_LOOP);
            fn_1_A678(quizWork->unk16[1], 0, 16.0f, HU3D_MOTATTR_LOOP);
        } else {
            HuAudFXPlay(lbl_1_data_3E0[quizWork->charNo[quizWork->unk16[0]]]);
            fn_1_A678(quizWork->unk16[0], 8, 8.0f, 0);
            HuAudFXPlay(lbl_1_data_3E0[quizWork->charNo[quizWork->unk16[1]]]);
            fn_1_A678(quizWork->unk16[1], 8, 8.0f, 0);
            HuPrcSleep(8);
            fn_1_A748(quizWork->unk16[0]);
            fn_1_1065C(quizWork->unk16[0]);
            fn_1_10934(quizWork->unk16[1]);
            fn_1_A678(quizWork->unk16[0], 0, 16.0f, HU3D_MOTATTR_LOOP);
            fn_1_A678(quizWork->unk16[1], 0, 16.0f, HU3D_MOTATTR_LOOP);
        }
    } else if (quizWork->unk14[0] == 1 && quizWork->unk14[1] == 2) {
        fn_1_DF9C(0);
        HuPrcSleep(30);
        fn_1_A838(lbl_1_data_550[quizWork->unk16[0]], 60, HU3D_CAM2);
        result = 0;
        if (quizWork->unk50 != 0) {
            process = HuPrcCreate(fn_1_9860, 100, 0x1800, 0);
            process->property = (void *)quizWork->unk16[0];
            fn_1_11424();
            HuPrcSleep(185);
            fn_1_A678(quizWork->unk16[0], 0, 16.0f, HU3D_MOTATTR_LOOP);
        } else {
            HuAudFXPlay(lbl_1_data_3E0[quizWork->charNo[quizWork->unk16[0]]]);
            fn_1_A678(quizWork->unk16[0], 8, 8.0f, 0);
            HuPrcSleep(8);
            fn_1_10E28();
            HuPrcSleep(120);
            fn_1_A678(quizWork->unk16[0], 0, 16.0f, HU3D_MOTATTR_LOOP);
        }
    }
    return result;
}

void fn_1_9284(s32 no)
{
    if (mqFn_9330() == 0) {
        fn_1_1264C(quizWork->unk1C, quizWork->unk1C * 2);
        fn_1_9934(0, quizWork->unk16[no]);
        HuAudFXPlay(lbl_1_data_3B4[quizWork->charNo[quizWork->unk16[no]]]);
        CharMotionVoiceOnSet(quizWork->charNo[quizWork->unk16[no]], lbl_1_data_420[7], 0);
        fn_1_A678(quizWork->unk16[no], 7, 8.0f, 0);
        fn_1_A748(quizWork->unk16[no]);
        fn_1_A678(quizWork->unk16[no], 0, 8.0f, HU3D_MOTATTR_LOOP);
        fn_1_A088(quizWork->winPlayer, quizWork->unk1C * 2);
    } else {
        if (mqFn_9330() == 1) {
            fn_1_12810(quizWork->unk1C, quizWork->unk1C * 3);
            fn_1_9934(1, quizWork->unk16[no]);
            HuAudFXPlay(lbl_1_data_3B4[quizWork->charNo[quizWork->unk16[no]]]);
            CharMotionVoiceOnSet(quizWork->charNo[quizWork->unk16[no]], lbl_1_data_420[7], 0);
            fn_1_A678(quizWork->unk16[no], 7, 8.0f, 0);
            fn_1_A748(quizWork->unk16[no]);
            fn_1_A678(quizWork->unk16[no], 0, 8.0f, HU3D_MOTATTR_LOOP);
            fn_1_A088(quizWork->winPlayer, quizWork->unk1C * 3);
        } else {
            if (mqFn_9330() == 6) {
                fn_1_9934(6, quizWork->unk16[no]);
                HuPrcSleep(60);
            } else {
                fn_1_100BC();
                HuAudFXPlay(lbl_1_data_3B4[quizWork->charNo[quizWork->unk16[no]]]);
                CharMotionVoiceOnSet(quizWork->charNo[quizWork->unk16[no]], lbl_1_data_420[7], 0);
                fn_1_A678(quizWork->unk16[no], 7, 8.0f, 0);
                fn_1_A748(quizWork->unk16[no]);
                fn_1_A678(quizWork->unk16[no], 0, 8.0f, HU3D_MOTATTR_LOOP);
                fn_1_A088(quizWork->winPlayer, quizWork->unk1C);
            }
        }
    }
    if (mqFn_9330() != 6) {
        fn_1_3A8C(quizWork->unk16[no], 0);
    }
}

void fn_1_9860(void)
{
    s32 playerNo;
    HUPROCESS *proc;

    proc = HuPrcCurrentGet();
    playerNo = (s32)proc->property;
    Hu3DModelAttrReset(lbl_1_bss_1F0[playerNo], HU3D_ATTR_DISPOFF);
    HuAudFXPlay(1289);
    fn_1_A678(playerNo, 3, 16.0f, 0);
    HuPrcSleep(16);
    do {
        HuPrcVSleep();
    } while (Hu3DMotionEndCheck(lbl_1_bss_2FC[playerNo]) == 0);
    Hu3DModelAttrSet(lbl_1_bss_1F0[playerNo], HU3D_ATTR_DISPOFF);
    fn_1_A678(playerNo, 6, 16.0f, HU3D_MOTATTR_LOOP);
    HuPrcEnd();
    while (1) {
        HuPrcVSleep();
    }
}

void fn_1_9934(s32 mode, s32 playerNo)
{
    s16 modelId;
    s16 animId;
    s16 animId2;
    float tpLvl;
    float angle;
    float scaleAngle;
    float scale;
    float ofsX;
    float ofsZ;
    HuVecF pos;
    HuVecF pos2;

    modelId = Hu3DModelLink(lbl_1_bss_198[0][0]);
    animId = Hu3DAnimCreate(lbl_1_bss_68, modelId, "vq_color");
    Hu3DAnimBankSet(animId, playerNo);
    animId2 = Hu3DAnimCreate(lbl_1_bss_64, modelId, "vq_ivent");
    Hu3DAnimBankSet(animId2, mode + 1);
    scale = 4.0f;
    tpLvl = 0.0f;
    scaleAngle = 0.0f;
    angle = lbl_1_data_550[playerNo].rot.y;
    ofsX = 200.0 * HuSin(angle);
    ofsZ = 200.0 * HuCos(angle);
    pos.x = ofsX + lbl_1_data_550[playerNo].center.x;
    pos.y = 50.0f + lbl_1_data_550[playerNo].center.y;
    pos.z = ofsZ + lbl_1_data_550[playerNo].center.z;
    pos2 = pos;
    Hu3DModelPosSet(modelId, pos.x, pos.y, pos.z);
    Hu3DModelRotSet(modelId, 0.0f, 180.0f + angle, 0.0f);
    Hu3DModelAttrReset(modelId, HU3D_ATTR_DISPOFF);
    Hu3DModelCameraSet(modelId, HU3D_CAM2);
    Hu3DModelLayerSet(modelId, 2);
    Hu3DModelScaleSet(modelId, 4.0f, 4.0f, 1.0f);
    Hu3DModelTPLvlSet(modelId, 0.0f);
    if (mode == 0 || mode == 1) {
        HuAudFXPlay(1299);
    } else if (mode == 6) {
        HuAudFXPlay(1299);
    }
    while (1) {
        HuPrcVSleep();
        scale = 0.5 + 3.5 * (1.0 - HuSin(scaleAngle));
        scaleAngle += 2.0f;
        Hu3DModelScaleSet(modelId, scale, scale, 1.0f);
        if (scaleAngle >= 90.0f) {
            Hu3DModelScaleSet(modelId, 0.5f, 0.5f, 0.5f);
            break;
        }
        Hu3DModelTPLvlSet(modelId, tpLvl);
        tpLvl += 0.025f;
        if (tpLvl >= 1.0f) {
            tpLvl = 1.0f;
        }
    }
    fn_1_1A2D0(4, 0);
    if (mode == 0 || mode == 1) {
        fn_1_1A724(pos2.x, pos2.y, pos2.z, 0, angle);
    } else if (mode == 6) {
        fn_1_1A724(pos2.x, pos2.y, pos2.z, 1, angle);
    }
    Hu3DAnimKill(animId);
    Hu3DAnimKill(animId2);
    Hu3DModelKill(modelId);
    HuPrcVSleep(120);
}

void fn_1_9DB8(s32 playerNo, s32 score)
{
    HUPROCESS *proc;

    proc = 0;
    proc = HuPrcChildCreate(fn_1_9E28, 100, 0x1800, 0, lbl_1_bss_288);
    proc->property = (void *)((playerNo << 16) | (u16)score);
}

void fn_1_9E28(void)
{
    u8 playerNo;
    HUPROCESS *proc;
    u32 param;
    u16 num;
    s32 score;
    s32 delay;

    proc = HuPrcCurrentGet();
    param = (u32)proc->property;
    playerNo = param >> 16;
    num = param;
    delay = 1;
    score = quizWork->score[playerNo];
    while (1) {
        HuPrcSleep(delay);
        if (quizWork->score[playerNo] == score + num) {
            break;
        }
        quizWork->score[playerNo]++;
        if (quizWork->score[playerNo] == 999) {
            break;
        }
        HuAudFXPlay(1272);
    }
    HuAudFXPlay(lbl_1_data_39E[quizWork->charNo[playerNo]]);
    HuPrcEnd();
    while (1) {
        HuPrcVSleep();
    }
}

void fn_1_9F38(s32 playerNo, s32 score)
{
    HUPROCESS *proc;

    proc = 0;
    proc = HuPrcChildCreate(fn_1_9FA8, 100, 0x1800, 0, lbl_1_bss_288);
    proc->property = (void *)((playerNo << 16) | (u16)score);
}

void fn_1_9FA8(void)
{
    u8 playerNo;
    HUPROCESS *proc;
    u32 param;
    u16 num;
    s32 score;
    s32 delay;

    proc = HuPrcCurrentGet();
    param = (u32)proc->property;
    playerNo = param >> 16;
    num = param;
    delay = 1;
    score = quizWork->score[playerNo];
    while (1) {
        HuPrcSleep(delay);
        if (quizWork->score[playerNo] == score - num) {
            break;
        }
        quizWork->score[playerNo]--;
        if (quizWork->score[playerNo] == 0) {
            break;
        }
        HuAudFXPlay(1272);
    }
    HuPrcEnd();
    while (1) {
        HuPrcVSleep();
    }
}

void fn_1_A088(s32 playerNo, s32 score)
{
    s32 delay;
    s32 score2;

    delay = 1;
    score2 = quizWork->score[playerNo];
    if (score <= 50) {
        delay = 5;
    } else if (score <= 100) {
        delay = 3;
    } else if (score <= 150) {
        delay = 1;
    }
    while (1) {
        HuPrcSleep(delay);
        if (quizWork->score[playerNo] == score2 + score) {
            break;
        }
        quizWork->score[playerNo]++;
        if (quizWork->score[playerNo] >= 999) {
            break;
        }
        HuAudFXPlay(1272);
    }
}

void fn_1_A18C(s32 playerNo, s32 score)
{
    s32 delay;
    s32 score2;

    delay = 1;
    score2 = quizWork->score[playerNo];
    if (score >= -50) {
        delay = 5;
    } else if (score >= -100) {
        delay = 3;
    } else if (score >= -150) {
        delay = 1;
    }
    while (1) {
        HuPrcSleep(delay);
        if (quizWork->score[playerNo] == score2 - score) {
            break;
        }
        quizWork->score[playerNo]--;
        if (quizWork->score[playerNo] == 0) {
            break;
        }
        HuAudFXPlay(1272);
    }
}

void fn_1_A290(OMOBJ *obj)
{
    OMOVLHIS *his;

    his = omOvlHisGet(0);
    if (!WipeCheck()) {
        omOvlHisChg(0, 102, 0, his->stat);
        HuMCSessionClose();
        if (HuMCMicGet() == 1) {
            HuMCClose();
        }
        fn_1_A308();
        omOvlReturn(1);
    }
}

void fn_1_A308(void)
{
    Hu3DAllKill();
    HuSprAnimKill(lbl_1_bss_30);
    HuSprAnimKill(lbl_1_bss_34);
}

void fn_1_A348(OMOBJ *obj)
{
    if (omSysExitReq != 0) {
        HuAudSStreamFadeOut(mqBss_1F4, 600);
        WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 60);
        obj->objFunc = fn_1_A290;
    }
}

void fn_1_A3B4(s32 no, s32 motNo, float time, u32 attr)
{
    s16 motId;

    motId = Hu3DMotionIDGet(lbl_1_bss_2A6[no]);
    if (motId != lbl_1_bss_296[no][motNo]) {
        Hu3DMotionShiftSet(lbl_1_bss_2A6[no], lbl_1_bss_296[no][motNo], 0.0f, time, attr);
    }
}

void fn_1_A484(s32 no)
{
    do {
        HuPrcVSleep();
    } while (Hu3DMotionEndCheck(lbl_1_bss_2A6[no]) == 0);
}

void fn_1_A4CC(s32 motNo, float time, u32 attr)
{
    s16 motId;

    motId = Hu3DMotionIDGet(lbl_1_bss_294);
    if (motId != lbl_1_bss_28C[motNo]) {
        Hu3DMotionShiftSet(lbl_1_bss_294, lbl_1_bss_28C[motNo], 0.0f, time, attr);
    }
}

#include "src/REL/micquizdll/quiz_part2.c"
