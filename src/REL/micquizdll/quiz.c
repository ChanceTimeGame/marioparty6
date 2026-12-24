#include "REL/micquizdll/quiz.h"
#include "math.h"

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

#include "REL/micquiz/micquiz_var.inc"

/* .bss comes out in reverse definition order */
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
HU3D_ANIMID lbl_1_bss_242;
HU3D_ANIMID lbl_1_bss_240;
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
s16 lbl_1_bss_B2; /* the picture on the screen */
HUMC_CONTEXTID lbl_1_bss_B0;
HUMC_CONTEXTID lbl_1_bss_AE;
HU3D_MODELID lbl_1_bss_AC;
HU3D_MODELID lbl_1_bss_AA;
HU3D_MODELID lbl_1_bss_A8;
s32 lbl_1_bss_9C[3]; /* the players who can be chosen */
s32 lbl_1_bss_90[3]; /* and their characters */
s32 lbl_1_bss_8C; /* the spoken answer */
s32 lbl_1_bss_7C[4]; /* the winners */
s32 lbl_1_bss_78;
s32 lbl_1_bss_74;
HUPROCESS *lbl_1_bss_70;
ANIMDATA *lbl_1_bss_6C;
ANIMDATA *lbl_1_bss_68;
ANIMDATA *lbl_1_bss_64;
HU3D_MODELID lbl_1_bss_62;
HU3D_MODELID lbl_1_bss_60;
s32 lbl_1_bss_5C;
ANIMDATA *lbl_1_bss_58;
ANIMDATA *lbl_1_bss_54;
float lbl_1_bss_50; /* the camera shake */
s32 lbl_1_bss_4C;
s32 lbl_1_bss_48; /* unused */
float lbl_1_bss_44;
float lbl_1_bss_40;
float lbl_1_bss_3C;
float lbl_1_bss_38;
ANIMDATA *lbl_1_bss_34;
ANIMDATA *lbl_1_bss_30;
OMOBJ *lbl_1_bss_2C;
OMOBJ *lbl_1_bss_28; /* the colour fade */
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
    mqBss_1E4->unk58 = 1;
    mqBss_1E4->playerNum = 0;
    for (i = 0; i < 4; i++) {
        if (GwPlayerConf[i].type != 0) {
            mqBss_1E4->playerF[i] = 0;
        } else {
            mqBss_1E4->playerF[i] = 1;
            mqBss_1E4->playerNum++;
        }
    }
    HuWinInit(1);
    mqFn_13F8();
    lbl_1_bss_236 = Hu3DModelCreateData(0xA20043);
    if (mqBss_1E4->unk50 == 0) {
        Hu3DModelAttrSet(lbl_1_bss_236, HU3D_MOTATTR_PAUSE);
    } else {
        Hu3DMotionTimeSet(lbl_1_bss_236, Hu3DMotionMaxTimeGet(lbl_1_bss_236));
    }
    Hu3DModelCameraSet(lbl_1_bss_236, HU3D_CAM2);
    Hu3DModelLayerSet(lbl_1_bss_236, 0);
    for (i = 0; i < 4; i++) {
        if (mqBss_1E4->playerF[i] != 0) {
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
    if (mqBss_1E4->unk50 != 0) {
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
    if (mqBss_1E4->unk50 == 0) {
        Hu3DModelAttrSet(lbl_1_bss_21C, HU3D_MOTATTR_PAUSE);
    } else {
        Hu3DMotionTimeSet(lbl_1_bss_21C, Hu3DMotionMaxTimeGet(lbl_1_bss_21C));
    }
    Hu3DModelCameraSet(lbl_1_bss_21C, HU3D_CAM2);
    lbl_1_bss_238 = Hu3DModelCreateData(0xA20041);
    Hu3DModelAttrSet(lbl_1_bss_238, HU3D_MOTATTR_LOOP);
    Hu3DModelCameraSet(lbl_1_bss_238, HU3D_CAM2);
    lbl_1_bss_234 = Hu3DModelCreateData(0xA20044);
    if (mqBss_1E4->unk50 == 0) {
        Hu3DModelAttrSet(lbl_1_bss_234, HU3D_MOTATTR_PAUSE);
    } else {
        Hu3DMotionTimeSet(lbl_1_bss_234, Hu3DMotionMaxTimeGet(lbl_1_bss_234));
    }
    Hu3DModelCameraSet(lbl_1_bss_234, HU3D_CAM2);
    lbl_1_bss_232 = Hu3DModelCreateData(0xA20045);
    if (mqBss_1E4->unk50 == 0) {
        Hu3DModelAttrSet(lbl_1_bss_232, HU3D_MOTATTR_LOOP);
    } else {
        Hu3DModelAttrSet(lbl_1_bss_232, HU3D_ATTR_DISPOFF);
    }
    Hu3DModelCameraSet(lbl_1_bss_232, HU3D_CAM2);
    lbl_1_bss_230 = Hu3DModelCreateData(0xA20046);
    if (mqBss_1E4->unk50 == 0) {
        Hu3DModelAttrSet(lbl_1_bss_230, HU3D_MOTATTR_PAUSE);
        Hu3DModelAttrSet(lbl_1_bss_230, HU3D_ATTR_DISPOFF);
    } else {
        Hu3DMotionTimeSet(lbl_1_bss_230, Hu3DMotionMaxTimeGet(lbl_1_bss_230));
    }
    Hu3DModelCameraSet(lbl_1_bss_230, HU3D_CAM2);
    for (i = 0; i < 6; i++) {
        lbl_1_bss_224[i] = Hu3DModelCreateData(0xA20047);
        Hu3DModelAttrSet(lbl_1_bss_224[i], HU3D_MOTATTR_LOOP);
        if (mqBss_1E4->unk50 == 0) {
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
    if (mqBss_1E4->unk50 == 0) {
        Hu3DModelAttrSet(lbl_1_bss_222, HU3D_MOTATTR_PAUSE);
    } else {
        Hu3DMotionTimeSet(lbl_1_bss_222, Hu3DMotionMaxTimeGet(lbl_1_bss_222));
    }
    Hu3DModelCameraSet(lbl_1_bss_222, HU3D_CAM2);
    lbl_1_bss_220 = Hu3DModelCreateData(0xA20049);
    if (mqBss_1E4->unk50 == 0) {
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
        if (mqBss_1E4->unk50 != 0) {
            Hu3DMotionTimeSet(lbl_1_bss_214[i], 45.0f);
        } else {
            Hu3DMotionTimeSet(lbl_1_bss_214[i], 0.0f);
            Hu3DModelAttrSet(lbl_1_bss_204[i], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrSet(lbl_1_bss_204[i], HU3D_MOTATTR_PAUSE);
        }
    }
    for (i = 0, k = 0; i < 4; i++) {
        if (mqBss_1E4->playerF[i] != 0) {
            lbl_1_bss_1FA[i] = Hu3DModelLink(lbl_1_bss_202);
            Hu3DModelPosSet(lbl_1_bss_1FA[i], lbl_1_data_698[mqBss_1E4->playerNum - 1][k].x, lbl_1_data_698[mqBss_1E4->playerNum - 1][k].y, -350.0f);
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
    if (mqBss_1E4->unk50 != 0) {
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
    mqBss_1E4->pauseEnableF = 1;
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
        if (mqBss_1E4->unk50 == 0) {
            fn_1_3BFC();
        }
        fn_1_3E7C();
        OSReport("-----------------------------First!!\n");
        lbl_1_bss_258 = 0;
    } else {
        if (mqFn_9330() == 7) {
            mqBss_1E4->type = mqBss_1E4->prevType;
        } else if (mqFn_9330() == 2 || mqFn_9330() == 5) {
            mqBss_1E4->difficulty = mqBss_1E4->prevDifficulty;
        }
        omCameraViewSetMulti(HU3D_CAM2, &lbl_1_data_534);
        fn_1_19DD4(0, 1, 0);
        OSReport("-----------------------------Not First!!\n");
        lbl_1_bss_258 = 1;
        fn_1_E6C0(mqBss_1E4->difficulty, mqBss_1E4->type, mqBss_1E4->winPlayer, mqBss_1E4->unk18);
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
        if (mqBss_1E4->unk50 == 0) {
            fn_1_3BFC();
        }
        fn_1_3E7C();
        Hu3DModelAttrSet(lbl_1_bss_238, HU3D_ATTR_DISPOFF);
        if (mqBss_1E4->unk50 == 0) {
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
    mqBss_1E4->pauseEnableF = 1;
}

void fn_1_38B0(void)
{
    s32 i;
    s32 j;

    mqBss_1E4->quizNo = 0;
    mqBss_1E4->turnPlayer = 0;
    mqBss_1E4->winPlayer = -1;
    mqBss_1E4->unk18 = 1;
    mqBss_1E4->unk1C = 0;
    mqBss_1E4->difficulty = 0;
    mqBss_1E4->type = 0;
    mqBss_1E4->unk58 = 1;
    mqBss_1E4->pauseEnableF = 1;
    mqBss_1E4->randF = 1;
    mqBss_1E4->pauseF = 0;
    for (i = 0; i < 5; i++) {
        for (j = 0; j < 5; j++) {
            mqBss_1E4->panelF[j][i] = 0;
        }
    }
    mqBss_1E4->event = 8;
    for (i = 0; i < 4; i++) {
        mqBss_1E4->score[i] = 0;
        mqBss_1E4->charNo[i] = GwPlayerConf[i].charNo;
        mqBss_1E4->rank[i] = 1;
    }
    mqBss_1E4->unk50 = 0;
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
    if (mqBss_1E4->unk50 == 0) {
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
        if (mqBss_1E4->playerF[i] != 0) {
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
        if (mqBss_1E4->playerF[i] != 0) {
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
            if (mqBss_1E4->rank[j] == 1) {
                rankNum[i]++;
            }
        }
    }
    fn_1_8488();
    fn_1_A838(lbl_1_data_5F8, 120, HU3D_CAM2);
    fn_1_19DD4(1, 1, 0);
    if (mqBss_1E4->unk50 == 0) {
        Hu3DModelAttrSet(lbl_1_bss_250, HU3D_ATTR_DISPOFF);
    } else {
        Hu3DModelAttrSet(lbl_1_bss_24E, HU3D_ATTR_DISPOFF);
    }
    Hu3DModelAttrReset(lbl_1_bss_1D2, HU3D_ATTR_DISPOFF);
    for (j = 0, i = 0; j < 4; j++) {
        if (mqBss_1E4->playerF[j] != 0) {
            Hu3DModelPosSet(lbl_1_bss_2FC[j], lbl_1_data_698[mqBss_1E4->playerNum - 1][i].x, lbl_1_data_698[mqBss_1E4->playerNum - 1][i].y, lbl_1_data_698[mqBss_1E4->playerNum - 1][i].z);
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
        score[j] = mqBss_1E4->score[j];
    }
    fn_1_A97C(score, 4);
    for (j = 0; j < 4; j++) {
        lbl_1_bss_7C[j] = -1;
    }
    for (j = 0, i = 0; j < 4; j++) {
        if (mqBss_1E4->score[j] == score[0]) {
            lbl_1_bss_7C[i] = j;
            i++;
        }
    }
    for (j = 0, i = 0; j < 4; j++) {
        if (mqBss_1E4->playerF[j] != 0) {
            Hu3DModelPosSet(lbl_1_bss_1F0[j], lbl_1_data_698[mqBss_1E4->playerNum - 1][i].x, lbl_1_data_698[mqBss_1E4->playerNum - 1][i].y, lbl_1_data_698[mqBss_1E4->playerNum - 1][i].z);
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
        if (mqBss_1E4->playerNum == rankNum[0]) {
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
        if (mqBss_1E4->unk50 != 0 && fn_1_640C() == 0) {
            fn_1_186E8();
            HuPrcSleep(120);
            fn_1_18800();
            HuPrcSleep(120);
            for (j = 0; j < 4; j++) {
                if (mqBss_1E4->playerF[j] != 0 && mqBss_1E4->rank[j] == lastRank) {
                    Hu3DModelAttrReset(lbl_1_bss_1F0[j], HU3D_ATTR_DISPOFF);
                    HuAudFXPlay(1290);
                    fn_1_A678(j, 3, 16.0f, 0);
                }
            }
            HuPrcSleep(93);
            for (j = 0; j < 4; j++) {
                if (mqBss_1E4->playerF[j] != 0 && mqBss_1E4->rank[j] == lastRank) {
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
        if (mqBss_1E4->playerF[i] != 0 && mqBss_1E4->score[i] != 0) {
            return 0;
        }
    }
    return 1;
}

s32 fn_1_639C(void)
{
    s32 i;

    for (i = 0; i < 4; i++) {
        if (mqBss_1E4->playerF[i] != 0 && mqBss_1E4->score[i] == 0) {
            return 0;
        }
    }
    return 1;
}

s32 fn_1_640C(void)
{
    s32 i;

    for (i = 0; i < 4; i++) {
        if (mqBss_1E4->playerF[i] != 0 && mqBss_1E4->rank[i] != 1) {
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
        if (mqBss_1E4->playerF[i] != 0 && mqBss_1E4->rank[i] > lastRank) {
            lastRank = mqBss_1E4->rank[i];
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
                pos.x = lbl_1_data_698[mqBss_1E4->playerNum - 1][lbl_1_bss_7C[no]].x;
                pos.y = 480.0f;
                pos.z = 100.0f + lbl_1_data_698[mqBss_1E4->playerNum - 1][lbl_1_bss_7C[no]].z;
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
            mqBss_1E4->prevType = mqBss_1E4->type;
            mqBss_1E4->type = MICQUIZ_TYPE_UNREASONABLE;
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

    if (mqBss_1E4->unk50 == 0) {
        Hu3DModelAttrSet(lbl_1_bss_2A6[0], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(lbl_1_bss_2A6[1], HU3D_ATTR_DISPOFF);
    } else {
        Hu3DModelAttrSet(lbl_1_bss_294, HU3D_ATTR_DISPOFF);
    }
    for (i = 0; i < 4; i++) {
        Hu3DModelAttrSet(lbl_1_bss_214[i], HU3D_ATTR_DISPOFF);
        if (mqBss_1E4->playerF[i] != 0) {
            Hu3DModelAttrSet(lbl_1_bss_2FC[i], HU3D_ATTR_DISPOFF);
        }
    }
}

void fn_1_75A4(void)
{
    s32 i;

    if (mqBss_1E4->unk50 == 0) {
        Hu3DModelAttrReset(lbl_1_bss_2A6[0], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(lbl_1_bss_2A6[1], HU3D_ATTR_DISPOFF);
    } else {
        Hu3DModelAttrReset(lbl_1_bss_294, HU3D_ATTR_DISPOFF);
    }
    for (i = 0; i < 4; i++) {
        Hu3DModelAttrReset(lbl_1_bss_214[i], HU3D_ATTR_DISPOFF);
        if (mqBss_1E4->playerF[i] != 0) {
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
            mqBss_1E4->pauseEnableF = 0;
            fn_1_1B9D4();
            mqBss_1E4->pauseEnableF = 1;
            WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 60);
            fn_1_A790(0, 20);
            omOvlHisChg(0, 102, 2, his->stat);
            mqBss_1E4->type = 6;
            mqBss_1E4->turnPlayer = 0;
            mqBss_1E4->event = 3;
            mqBss_1E4->unk58 = 0;
            omOvlCall(103, 0, 0);
            while (1) {
                HuPrcVSleep();
            }
        }
        if ((omovlevtno == 2 || omovlevtno == 0) && fn_1_F084() == 0) {
            WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 60);
            fn_1_A790(0, 20);
            omOvlHisChg(0, 102, 3, his->stat);
            mqBss_1E4->type = 7;
            mqBss_1E4->turnPlayer = 0;
            mqBss_1E4->event = 8;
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
            if (mqBss_1E4->playerF[i] != 0) {
                fn_1_A838(lbl_1_data_550[i], 45, HU3D_CAM2);
                for (j = 0; j < 2; j++) {
                    Hu3DModelPosSet(lbl_1_bss_2A6[j], lbl_1_data_7E4[j].x, lbl_1_data_7E4[j].y, lbl_1_data_7E4[j].z);
                    Hu3DModelRotSet(lbl_1_bss_2A6[j], lbl_1_data_7FC[j].x, lbl_1_data_7FC[j].y, lbl_1_data_7FC[j].z);
                }
                HuAudFXPlay(lbl_1_data_388[mqBss_1E4->charNo[i]]);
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
        mqBss_1E4->quizNo = 1;
        fn_1_3A8C(mqBss_1E4->turnPlayer, 2);
        fn_1_A838(lbl_1_data_534, 90, HU3D_CAM2);
        fn_1_8520();
        fn_1_19DD4(0, 1, 1);
        mqBss_1F4 = HuAudSStreamPlay(96);
        fn_1_F6B4();
        if (HuMCMicGet() == 1) {
            mqFn_5BB0(mqBss_1E4->turnPlayer);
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
    if (mqBss_1E4->unk50 == 0) {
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
    mqBss_1E4->quizNo++;
    do {
        mqBss_1E4->turnPlayer++;
        if (mqBss_1E4->turnPlayer == 4) {
            mqBss_1E4->turnPlayer = 0;
        }
        playerNo = mqBss_1E4->turnPlayer;
    } while (mqBss_1E4->playerF[playerNo] == 0);
    fn_1_A898();
    if (mqBss_1E4->quizNo == mqBss_1E4->playerNum * 3 + 1) {
        fn_1_129D4();
    }
    if (mqBss_1E4->quizNo == mqBss_1E4->playerNum * 5) {
        HuAudFXPlay(1284);
        fn_1_123A0();
        HuPrcSleep(120);
    }
    endNo = mqBss_1E4->playerNum * 5 + 1;
    if (mqBss_1E4->quizNo == endNo) {
        mqBss_1E4->pauseEnableF = 0;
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
    if (mqBss_1E4->quizNo != mqBss_1E4->playerNum * 5) {
        if (mqBss_1E4->quizNo == mqBss_1E4->playerNum * 3 + 1 && mqBss_1E4->unk50 != 0) {
            fn_1_119FC();
        } else {
            fn_1_1170C();
        }
    }
    fn_1_A838(lbl_1_data_534, 90, HU3D_CAM2);
    fn_1_8520();
    if (HuMCMicGet() == 1) {
        mqFn_5BB0(mqBss_1E4->turnPlayer);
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
    mqBss_1E4->pauseEnableF = 0;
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
    mqBss_1E4->unk58 = 0;
    for (i = 0; i < 2; i++) {
        mqBss_1E4->unk14[i] = -1;
        mqBss_1E4->unk16[i] = -1;
    }
    if (mqBss_1E4->type == 2) {
        if (!frandmod(2)) {
            OSReport("&&&&&&&&&&&&&&&&&&&&&&&&&omOvlCall( DLL_micquizmyokodll )\n");
            omOvlCall(104, 0, 0);
        } else {
            OSReport("&&&&&&&&&&&&&&&&&&&&&&&&&omOvlCall( DLL_micquizishidll )\n");
            omOvlCall(103, 0, 0);
        }
    } else {
        OSReport("&&&&&&&&&&&&&&&&&&&&&&&&&omOvlCall( QuizDll[StWork->QKind] )\n");
        omOvlCallEx(lbl_1_data_894[mqBss_1E4->type], 1, 0, 0);
    }
}

void fn_1_83F0(void)
{
    s32 i;

    if (mqBss_1E4->unk50 != 0) {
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

    if (mqBss_1E4->unk50 != 0) {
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
        if (mqBss_1E4->playerF[i] != 0) {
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
    if (mqBss_1E4->unk14[0] == 1 && mqFn_9330() == 3) {
        fn_1_DF9C(0);
        HuPrcSleep(30);
        fn_1_A838(lbl_1_data_550[mqBss_1E4->unk16[0]], 60, HU3D_CAM2);
        result = 0;
        if (mqBss_1E4->unk50 != 0) {
            process = HuPrcCreate(fn_1_9860, 100, 0x1800, 0);
            process->property = (void *)mqBss_1E4->unk16[0];
            fn_1_1153C();
            HuPrcSleep(185);
            fn_1_A678(mqBss_1E4->unk16[0], 0, 16.0f, HU3D_MOTATTR_LOOP);
        } else {
            HuAudFXPlay(lbl_1_data_3E0[mqBss_1E4->charNo[mqBss_1E4->unk16[0]]]);
            fn_1_A678(mqBss_1E4->unk16[0], 8, 8.0f, 0);
            HuPrcSleep(8);
            fn_1_A748(mqBss_1E4->unk16[0]);
            fn_1_1065C(mqBss_1E4->unk16[0]);
            HuPrcSleep(120);
            fn_1_A678(mqBss_1E4->unk16[0], 0, 16.0f, HU3D_MOTATTR_LOOP);
        }
    } else if (mqBss_1E4->unk14[0] == 1 && mqBss_1E4->unk14[1] == 0) {
        fn_1_DF9C(1);
        HuPrcSleep(30);
        if (mqBss_1E4->unk50 != 0) {
            if (mqFn_9330() != 6) {
                fn_1_A838(lbl_1_data_5C0, 60, HU3D_CAM2);
                result = 1;
            } else {
                fn_1_A838(lbl_1_data_550[mqBss_1E4->unk16[1]], 60, HU3D_CAM2);
                result = 0;
            }
        } else {
            fn_1_A838(lbl_1_data_550[mqBss_1E4->unk16[1]], 60, HU3D_CAM2);
            result = 0;
        }
        fn_1_3A8C(mqBss_1E4->unk16[1], 2);
        fn_1_9284(1);
        if (mqBss_1E4->unk50 != 0) {
            if (mqFn_9330() != 6) {
                process = HuPrcCreate(fn_1_9860, 100, 0x1800, 0);
                process->property = (void *)mqBss_1E4->unk16[0];
                fn_1_112B0();
                HuPrcSleep(185);
                fn_1_A678(mqBss_1E4->unk16[0], 0, 16.0f, HU3D_MOTATTR_LOOP);
            }
        }
    } else if (mqBss_1E4->unk14[0] == 0) {
        fn_1_DF9C(1);
        HuPrcSleep(30);
        fn_1_A838(lbl_1_data_550[mqBss_1E4->unk16[0]], 60, HU3D_CAM2);
        result = 0;
        fn_1_3A8C(mqBss_1E4->unk16[0], 2);
        fn_1_9284(0);
    } else if (mqBss_1E4->unk14[0] == 2) {
        fn_1_DF9C(0);
        HuPrcSleep(30);
        fn_1_A838(lbl_1_data_550[mqBss_1E4->unk16[0]], 60, HU3D_CAM2);
        result = 0;
        if (mqBss_1E4->unk50 != 0) {
            process = HuPrcCreate(fn_1_9860, 100, 0x1800, 0);
            process->property = (void *)mqBss_1E4->unk16[0];
            fn_1_11424();
            HuPrcSleep(185);
            fn_1_A678(mqBss_1E4->unk16[0], 0, 16.0f, HU3D_MOTATTR_LOOP);
        } else {
            HuAudFXPlay(lbl_1_data_3E0[mqBss_1E4->charNo[mqBss_1E4->unk16[0]]]);
            fn_1_A678(mqBss_1E4->unk16[0], 8, 8.0f, 0);
            HuPrcSleep(8);
            fn_1_A748(mqBss_1E4->unk16[0]);
            fn_1_1042C();
            HuPrcSleep(120);
            fn_1_A678(mqBss_1E4->unk16[0], 0, 16.0f, HU3D_MOTATTR_LOOP);
        }
    } else if (mqBss_1E4->unk14[0] == 1 && mqBss_1E4->unk14[1] == 1) {
        fn_1_DF9C(0);
        HuPrcSleep(30);
        fn_1_A838(lbl_1_data_5C0, 60, HU3D_CAM2);
        result = 1;
        if (mqBss_1E4->unk50 != 0) {
            process = HuPrcCreate(fn_1_9860, 100, 0x1800, 0);
            process->property = (void *)mqBss_1E4->unk16[0];
            process = HuPrcCreate(fn_1_9860, 100, 0x1800, 0);
            process->property = (void *)mqBss_1E4->unk16[1];
            fn_1_1153C();
            HuPrcSleep(185);
            fn_1_A678(mqBss_1E4->unk16[0], 0, 16.0f, HU3D_MOTATTR_LOOP);
            fn_1_A678(mqBss_1E4->unk16[1], 0, 16.0f, HU3D_MOTATTR_LOOP);
        } else {
            HuAudFXPlay(lbl_1_data_3E0[mqBss_1E4->charNo[mqBss_1E4->unk16[0]]]);
            fn_1_A678(mqBss_1E4->unk16[0], 8, 8.0f, 0);
            HuAudFXPlay(lbl_1_data_3E0[mqBss_1E4->charNo[mqBss_1E4->unk16[1]]]);
            fn_1_A678(mqBss_1E4->unk16[1], 8, 8.0f, 0);
            HuPrcSleep(8);
            fn_1_A748(mqBss_1E4->unk16[0]);
            fn_1_1065C(mqBss_1E4->unk16[0]);
            fn_1_10934(mqBss_1E4->unk16[1]);
            fn_1_A678(mqBss_1E4->unk16[0], 0, 16.0f, HU3D_MOTATTR_LOOP);
            fn_1_A678(mqBss_1E4->unk16[1], 0, 16.0f, HU3D_MOTATTR_LOOP);
        }
    } else if (mqBss_1E4->unk14[0] == 1 && mqBss_1E4->unk14[1] == 2) {
        fn_1_DF9C(0);
        HuPrcSleep(30);
        fn_1_A838(lbl_1_data_550[mqBss_1E4->unk16[0]], 60, HU3D_CAM2);
        result = 0;
        if (mqBss_1E4->unk50 != 0) {
            process = HuPrcCreate(fn_1_9860, 100, 0x1800, 0);
            process->property = (void *)mqBss_1E4->unk16[0];
            fn_1_11424();
            HuPrcSleep(185);
            fn_1_A678(mqBss_1E4->unk16[0], 0, 16.0f, HU3D_MOTATTR_LOOP);
        } else {
            HuAudFXPlay(lbl_1_data_3E0[mqBss_1E4->charNo[mqBss_1E4->unk16[0]]]);
            fn_1_A678(mqBss_1E4->unk16[0], 8, 8.0f, 0);
            HuPrcSleep(8);
            fn_1_10E28();
            HuPrcSleep(120);
            fn_1_A678(mqBss_1E4->unk16[0], 0, 16.0f, HU3D_MOTATTR_LOOP);
        }
    }
    return result;
}

void fn_1_9284(s32 no)
{
    if (mqFn_9330() == 0) {
        fn_1_1264C(mqBss_1E4->unk1C, mqBss_1E4->unk1C * 2);
        fn_1_9934(0, mqBss_1E4->unk16[no]);
        HuAudFXPlay(lbl_1_data_3B4[mqBss_1E4->charNo[mqBss_1E4->unk16[no]]]);
        CharMotionVoiceOnSet(mqBss_1E4->charNo[mqBss_1E4->unk16[no]], lbl_1_data_420[7], 0);
        fn_1_A678(mqBss_1E4->unk16[no], 7, 8.0f, 0);
        fn_1_A748(mqBss_1E4->unk16[no]);
        fn_1_A678(mqBss_1E4->unk16[no], 0, 8.0f, HU3D_MOTATTR_LOOP);
        fn_1_A088(mqBss_1E4->winPlayer, mqBss_1E4->unk1C * 2);
    } else {
        if (mqFn_9330() == 1) {
            fn_1_12810(mqBss_1E4->unk1C, mqBss_1E4->unk1C * 3);
            fn_1_9934(1, mqBss_1E4->unk16[no]);
            HuAudFXPlay(lbl_1_data_3B4[mqBss_1E4->charNo[mqBss_1E4->unk16[no]]]);
            CharMotionVoiceOnSet(mqBss_1E4->charNo[mqBss_1E4->unk16[no]], lbl_1_data_420[7], 0);
            fn_1_A678(mqBss_1E4->unk16[no], 7, 8.0f, 0);
            fn_1_A748(mqBss_1E4->unk16[no]);
            fn_1_A678(mqBss_1E4->unk16[no], 0, 8.0f, HU3D_MOTATTR_LOOP);
            fn_1_A088(mqBss_1E4->winPlayer, mqBss_1E4->unk1C * 3);
        } else {
            if (mqFn_9330() == 6) {
                fn_1_9934(6, mqBss_1E4->unk16[no]);
                HuPrcSleep(60);
            } else {
                fn_1_100BC();
                HuAudFXPlay(lbl_1_data_3B4[mqBss_1E4->charNo[mqBss_1E4->unk16[no]]]);
                CharMotionVoiceOnSet(mqBss_1E4->charNo[mqBss_1E4->unk16[no]], lbl_1_data_420[7], 0);
                fn_1_A678(mqBss_1E4->unk16[no], 7, 8.0f, 0);
                fn_1_A748(mqBss_1E4->unk16[no]);
                fn_1_A678(mqBss_1E4->unk16[no], 0, 8.0f, HU3D_MOTATTR_LOOP);
                fn_1_A088(mqBss_1E4->winPlayer, mqBss_1E4->unk1C);
            }
        }
    }
    if (mqFn_9330() != 6) {
        fn_1_3A8C(mqBss_1E4->unk16[no], 0);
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
    score = mqBss_1E4->score[playerNo];
    while (1) {
        HuPrcSleep(delay);
        if (mqBss_1E4->score[playerNo] == score + num) {
            break;
        }
        mqBss_1E4->score[playerNo]++;
        if (mqBss_1E4->score[playerNo] == 999) {
            break;
        }
        HuAudFXPlay(1272);
    }
    HuAudFXPlay(lbl_1_data_39E[mqBss_1E4->charNo[playerNo]]);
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
    score = mqBss_1E4->score[playerNo];
    while (1) {
        HuPrcSleep(delay);
        if (mqBss_1E4->score[playerNo] == score - num) {
            break;
        }
        mqBss_1E4->score[playerNo]--;
        if (mqBss_1E4->score[playerNo] == 0) {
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
    score2 = mqBss_1E4->score[playerNo];
    if (score <= 50) {
        delay = 5;
    } else if (score <= 100) {
        delay = 3;
    } else if (score <= 150) {
        delay = 1;
    }
    while (1) {
        HuPrcSleep(delay);
        if (mqBss_1E4->score[playerNo] == score2 + score) {
            break;
        }
        mqBss_1E4->score[playerNo]++;
        if (mqBss_1E4->score[playerNo] >= 999) {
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
    score2 = mqBss_1E4->score[playerNo];
    if (score >= -50) {
        delay = 5;
    } else if (score >= -100) {
        delay = 3;
    } else if (score >= -150) {
        delay = 1;
    }
    while (1) {
        HuPrcSleep(delay);
        if (mqBss_1E4->score[playerNo] == score2 - score) {
            break;
        }
        mqBss_1E4->score[playerNo]--;
        if (mqBss_1E4->score[playerNo] == 0) {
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

/* The quiz board: player motions, scores, choosing a panel, the panel events and the host's messages */

/* The effects at the pipes when stars are taken: [the taker, the victim] */
HU3D_PARMAN_PARAM lbl_1_data_AEC = {
    60, 0, 1.6f, 50.0f, 7.0f, { 0.0f, -0.05f, 0.0f }, 2.0f, 1.0f, 5.0f, 1.035f, 2,
    { { 255, 128, 128, 0 }, { 255, 64, 32, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
    { { 255, 255, 255, 255 }, { 255, 255, 64, 255 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }
};
HU3D_PARMAN_PARAM lbl_1_data_B3C = {
    60, 0, 1.6f, 50.0f, 7.0f, { 0.0f, 0.05f, 0.0f }, 2.0f, 1.0f, 30.0f, 0.98f, 2,
    { { 255, 255, 255, 255 }, { 255, 255, 64, 255 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
    { { 255, 128, 128, 0 }, { 255, 64, 32, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }
};
/* The chance of an event: [players - 2][rank - 1][round - 1] */
s32 lbl_1_data_B8C[3][4][5] = {
    { { 10, 15, 20, 30, 40 }, { 10, 25, 40, 50, 60 }, { 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0 } },
    { { 10, 10, 10, 20, 30 }, { 10, 20, 30, 40, 50 }, { 10, 25, 40, 50, 60 }, { 0, 0, 0, 0, 0 } },
    { { 10, 10, 10, 20, 30 }, { 10, 15, 20, 30, 40 }, { 10, 20, 30, 40, 50 }, { 10, 25, 40, 50, 60 } }
};
s32 lbl_1_data_C7C[3][4][5] = {
    { { 0, 0, 0, 50, 50 }, { 0, 0, 0, 50, 50 }, { 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0 } },
    { { 0, 0, 0, 50, 50 }, { 0, 0, 0, 50, 50 }, { 0, 0, 0, 50, 50 }, { 0, 0, 0, 0, 0 } },
    { { 0, 0, 0, 50, 50 }, { 0, 0, 0, 50, 50 }, { 0, 0, 0, 50, 50 }, { 0, 0, 0, 50, 50 } }
};
/* Which event, by rank: the highest number out of 100 for each */
s32 lbl_1_data_D6C[4][4] = { { 29, 39, 70, 99 }, { 24, 49, 74, 99 }, { 29, 59, 89, 99 }, { 19, 59, 89, 99 } };
s32 lbl_1_data_DAC[4][4] = { { 29, 59, 79, 99 }, { 24, 49, 74, 99 }, { 19, 39, 79, 99 }, { 14, 29, 79, 99 } };

/* Unused: a position over the board, and a wipe */
void fn_1_A570(void)
{
    HuVecF pos;

    pos.x = -130.0f;
    pos.y = 920.0f;
    pos.z = -600.0f;
    pos.x += 108.0f * (float)mqBss_1E4->difficulty;
    pos.y -= 108.0f * (float)mqBss_1E4->type;
    while (WipeCheck()) {
        HuPrcVSleep();
    }
    fn_1_A7E4(0, 20);
}

/* Changes the motion of a player */
void fn_1_A678(s32 playerNo, s32 motNo, float time, u32 attr)
{
    HU3D_MOTIONID motId;

    motId = Hu3DMotionIDGet(lbl_1_bss_2FC[playerNo]);
    if (motId != lbl_1_bss_2AC[playerNo][motNo]) {
        CharMotionShiftSet(lbl_1_bss_2F4[playerNo], lbl_1_bss_2AC[playerNo][motNo], 0.0f, time, attr);
    }
}

/* Waits for a player's motion to end */
void fn_1_A748(s32 playerNo)
{
    do {
        HuPrcVSleep();
    } while (!CharMotionEndCheck(lbl_1_bss_2F4[playerNo]));
}

void fn_1_A790(s32 type, s32 time)
{
    WipeCreate(1, type, time);
    while (WipeCheck()) {
        HuPrcVSleep();
    }
}

void fn_1_A7E4(s32 type, s32 time)
{
    WipeCreate(2, type, time);
    while (WipeCheck()) {
        HuPrcVSleep();
    }
}

void fn_1_A838(OM_CAMERA_VIEW view, s32 time, s32 cameraBit)
{
    s32 i;

    omCameraViewMoveSimpleMulti(cameraBit, &view, time);
    for (i = 0; i < time; i++) {
        HuPrcVSleep();
    }
}

/* Ranks the players by score */
void fn_1_A898(void)
{
    s32 i;
    s32 j;
    s32 score[4];

    for (i = 0; i < 4; i++) {
        score[i] = mqBss_1E4->score[i];
    }
    fn_1_A97C(score, 4);
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            if (mqBss_1E4->score[i] == score[j]) {
                mqBss_1E4->rank[i] = j + 1;
                break;
            }
        }
    }
}

/* Sorts in descending order */
void fn_1_A97C(s32 *value, s32 num)
{
    s32 i;
    s32 j;
    s32 maxNo;
    s32 max;
    s32 tmp;

    for (i = 0; i < num - 1; i++) {
        max = value[i];
        maxNo = i;
        for (j = i + 1; j < num; j++) {
            if (value[j] > max) {
                max = value[j];
                maxNo = j;
            }
        }
        tmp = value[i];
        value[i] = value[maxNo];
        value[maxNo] = tmp;
    }
}

/* The same, moving two more arrays with the first */
void fn_1_AA1C(s32 *value, s32 *value2, s32 *value3, s32 num)
{
    s32 i;
    s32 maxNo;
    s32 j;
    s32 max;
    s32 tmp;
    s32 tmp2;
    s32 tmp3;

    for (i = 0; i < num - 1; i++) {
        max = value[i];
        maxNo = i;
        for (j = i + 1; j < num; j++) {
            if (value[j] > max) {
                max = value[j];
                maxNo = j;
            }
        }
        tmp = value[i];
        tmp2 = value2[i];
        tmp3 = value3[i];
        value[i] = value[maxNo];
        value2[i] = value2[maxNo];
        value3[i] = value3[maxNo];
        value[maxNo] = tmp;
        value2[maxNo] = tmp2;
        value3[maxNo] = tmp3;
    }
}

/* Moves the difficulty one step after an event */
void fn_1_AAFC(void)
{
    switch (mqBss_1E4->event) {
        case 2:
            mqBss_1E4->prevDifficulty = mqBss_1E4->difficulty;
            mqBss_1E4->difficulty--;
            if (!mqBss_1E4->difficulty) {
                mqBss_1E4->difficulty = 0;
            }
            break;
        case 5:
            mqBss_1E4->prevDifficulty = mqBss_1E4->difficulty;
            mqBss_1E4->difficulty++;
            if (mqBss_1E4->difficulty >= 4) {
                mqBss_1E4->difficulty = 4;
            }
            break;
    }
}

/* Event 6: a player takes stars from another */
void fn_1_ABF4(void)
{
    s32 playerNo;
    s32 dstPlayer;
    s32 i;
    s32 num;
    s32 playerNo2;
    s32 score;
    s32 no;
    s16 choice;
    HUPROCESS *proc;
    float angle;
    float ofs;
    HuVecF srcPos;
    HuVecF dstPos;
    HuVecF srcEffPos;
    HuVecF dstEffPos;

    proc = NULL;
    playerNo = mqBss_1E4->winPlayer;
    if (mqFn_9330() == 6 && (mqBss_1E4->unk14[0] != 1 || mqBss_1E4->unk14[1] != 1)) {
        if (mqBss_1E4->unk14[0] == 2 || mqBss_1E4->unk14[1] == 2) {
            return;
        }
        fn_1_18B50();
        HuPrcSleep(120);
        if (HuMCMicGet() == 1) {
            mqFn_5BB0(playerNo);
            while (1) {
                if (fn_1_BE70() != -1) {
                    mqFn_E8A4(0);
                    if (lbl_1_bss_8C == 0) {
                        for (i = 0; i < 4; i++) {
                            lbl_1_bss_9C[i] = -1;
                            lbl_1_bss_90[i] = -1;
                        }
                        for (i = 0, num = 0; i < 4; i++) {
                            if (i != playerNo && mqBss_1E4->playerF[i] != 0) {
                                lbl_1_bss_9C[num] = i;
                                lbl_1_bss_90[num] = mqBss_1E4->charNo[i];
                                num++;
                            }
                        }
                        if (mqBss_1E4->playerNum == 2) {
                            dstPlayer = lbl_1_bss_9C[0];
                        } else {
                            no = frandmod(mqBss_1E4->playerNum - 1);
                            dstPlayer = lbl_1_bss_9C[no];
                        }
                        mqFn_5EF0();
                        fn_1_19294(dstPlayer);
                        HuPrcSleep(120);
                        break;
                    } else if (lbl_1_bss_8C - 1 == mqBss_1E4->charNo[playerNo]) {
                        mqFn_E8A4(0);
                        fn_1_18E98(lbl_1_bss_8C - 1);
                        HuPrcSleep(120);
                        fn_1_18B50();
                        mqFn_E8A4(1);
                    } else if (fn_1_BE04(lbl_1_bss_8C - 1) == 0) {
                        mqFn_E8A4(0);
                        fn_1_18FEC(lbl_1_bss_8C - 1);
                        HuPrcSleep(120);
                        fn_1_18B50();
                        mqFn_E8A4(1);
                    } else {
                        mqFn_5EF0();
                        fn_1_19140(lbl_1_bss_8C - 1);
                        dstPlayer = fn_1_BD9C(lbl_1_bss_8C - 1);
                        mqFn_5EF0();
                        break;
                    }
                }
            }
        } else {
            choice = fn_1_196BC(mqBss_1E4->winPlayer);
            if (choice == mqBss_1E4->playerNum - 1) {
                if (mqBss_1E4->playerNum == 2) {
                    dstPlayer = lbl_1_bss_9C[0];
                } else {
                    no = frandmod(mqBss_1E4->playerNum - 1);
                    dstPlayer = lbl_1_bss_9C[no];
                }
                fn_1_19294(dstPlayer);
                HuPrcSleep(120);
            } else {
                dstPlayer = lbl_1_bss_9C[choice];
            }
            fn_1_19C84(dstPlayer);
        }
        Hu3DMotionSet(lbl_1_bss_20C[playerNo], lbl_1_bss_1E0);
        srcPos.x = lbl_1_data_668[playerNo].x;
        srcPos.y = 450.0f + lbl_1_data_668[playerNo].y;
        srcPos.z = lbl_1_data_668[playerNo].z;
        dstPos.x = lbl_1_data_668[dstPlayer].x;
        dstPos.y = 450.0f + lbl_1_data_668[dstPlayer].y;
        dstPos.z = lbl_1_data_668[dstPlayer].z;
        Hu3DModelPosSet(lbl_1_bss_1EC[0], srcPos.x, srcPos.y, srcPos.z);
        Hu3DModelPosSet(lbl_1_bss_1EC[1], dstPos.x, dstPos.y, dstPos.z);
        Hu3DModelRotSet(lbl_1_bss_1EC[0], 0.0f, -75.0f, 0.0f);
        Hu3DModelRotSet(lbl_1_bss_1EC[1], 0.0f, -75.0f, 0.0f);
        Hu3DModelAttrReset(lbl_1_bss_1EC[0], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(lbl_1_bss_1EC[1], HU3D_ATTR_DISPOFF);
        angle = 0.0f;
        HuAudFXPlay(1291);
        while (1) {
            HuPrcVSleep();
            ofs = 200.0 * HuSin(angle);
            Hu3DModelPosSet(lbl_1_bss_1EC[0], srcPos.x, srcPos.y - ofs, srcPos.z);
            Hu3DModelPosSet(lbl_1_bss_1EC[1], dstPos.x, dstPos.y - ofs, dstPos.z);
            angle += 2.25f;
            if (angle >= 90.0f) {
                break;
            }
        }
        srcPos.y -= ofs;
        dstPos.y -= ofs;
        Hu3DModelPosSet(lbl_1_bss_1EC[0], srcPos.x, srcPos.y, srcPos.z);
        Hu3DModelPosSet(lbl_1_bss_1EC[1], dstPos.x, dstPos.y, dstPos.z);
        HuPrcSleep(30);
        srcEffPos = srcPos;
        dstEffPos = dstPos;
        srcEffPos.y += 20.0f;
        dstEffPos.y -= 120.0f;
        lbl_1_bss_1E4[0] = fn_1_C1DC(lbl_1_bss_1E8, 0, &srcEffPos);
        lbl_1_bss_1E4[1] = fn_1_C1DC(lbl_1_bss_1E8, 1, &dstEffPos);
        Hu3DParManAttrSet(lbl_1_bss_1E4[0], HU3D_PARMAN_ATTR_TIMEUP);
        Hu3DParManAttrSet(lbl_1_bss_1E4[1], HU3D_PARMAN_ATTR_TIMEUP);
        if (mqBss_1E4->score[dstPlayer] < mqBss_1E4->unk1C) {
            score = mqBss_1E4->score[dstPlayer];
        } else {
            score = mqBss_1E4->unk1C;
        }
        HuAudFXPlay(1293);
        Hu3DParManAttrReset(lbl_1_bss_1E4[1], HU3D_PARMAN_ATTR_TIMEUP);
        HuAudFXPlay(lbl_1_data_3E0[mqBss_1E4->charNo[dstPlayer]]);
        fn_1_A678(dstPlayer, 8, 8.0f, 0);
        fn_1_9F38(dstPlayer, score);
        HuPrcSleep(80);
        Hu3DParManAttrSet(lbl_1_bss_1E4[1], HU3D_PARMAN_ATTR_TIMEUP);
        HuPrcSleep(40);
        HuAudFXPlay(1293);
        Hu3DParManAttrReset(lbl_1_bss_1E4[0], HU3D_PARMAN_ATTR_TIMEUP);
        HuPrcSleep(20);
        CharMotionVoiceOnSet(mqBss_1E4->charNo[playerNo], lbl_1_data_420[5], FALSE);
        fn_1_A678(playerNo, 5, 8.0f, 0);
        fn_1_9DB8(playerNo, score);
        HuPrcSleep(60);
        Hu3DParManAttrSet(lbl_1_bss_1E4[0], HU3D_PARMAN_ATTR_TIMEUP);
        HuPrcSleep(100);
        angle = 0.0f;
        HuAudFXPlay(1291);
        while (1) {
            HuPrcVSleep();
            ofs = 250.0 * HuSin(angle);
            Hu3DModelPosSet(lbl_1_bss_1EC[0], srcPos.x, srcPos.y + ofs, srcPos.z);
            Hu3DModelPosSet(lbl_1_bss_1EC[1], dstPos.x, dstPos.y + ofs, dstPos.z);
            angle += 2.25f;
            if (angle >= 90.0f) {
                break;
            }
        }
        Hu3DModelAttrSet(lbl_1_bss_1EC[0], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(lbl_1_bss_1EC[1], HU3D_ATTR_DISPOFF);
        Hu3DModelKill(lbl_1_bss_20C[playerNo]);
        lbl_1_bss_20C[playerNo] = Hu3DModelCreateData(0xA20057);
        Hu3DModelAttrSet(lbl_1_bss_20C[playerNo], HU3D_MOTATTR_LOOP);
        Hu3DModelCameraSet(lbl_1_bss_20C[playerNo], 4);
        Hu3DModelPosSet(lbl_1_bss_20C[playerNo], lbl_1_data_83C[playerNo].x, lbl_1_data_83C[playerNo].y, lbl_1_data_83C[playerNo].z);
        fn_1_1959C();
        fn_1_A678(playerNo, 0, 8.0f, HU3D_MOTATTR_LOOP);
        fn_1_A678(dstPlayer, 0, 8.0f, HU3D_MOTATTR_LOOP);
        mqFn_1C80();
        if (mqBss_1E4->unk14[0] == 1) {
            proc = HuPrcCreate(fn_1_9860, 100, 0x1800, 0);
            proc->property = (void *)mqBss_1E4->unk16[0];
            fn_1_112B0();
            HuPrcSleep(185);
            playerNo2 = mqBss_1E4->unk16[0];
            fn_1_A678(playerNo2, 0, 16.0f, HU3D_MOTATTR_LOOP);
        }
    }
}

/* The player with a character */
s32 fn_1_BD9C(s32 charNo)
{
    s32 i;

    for (i = 0; i < 4; i++) {
        if (mqBss_1E4->playerF[i] != 0 && mqBss_1E4->charNo[i] == charNo) {
            return i;
        }
    }
}

/* Whether somebody plays a character */
s32 fn_1_BE04(s32 charNo)
{
    s32 i;

    for (i = 0; i < 4; i++) {
        if (mqBss_1E4->playerF[i] != 0 && mqBss_1E4->charNo[i] == charNo) {
            return 1;
        }
    }
    return 0;
}

/* Listens for the name of the victim: 0 when there is an answer */
s32 fn_1_BE70(void)
{
    HUPROCESS *proc;
    s32 result;
    s32 playerNo;

    proc = NULL;
    playerNo = mqFn_9134();
    lbl_1_bss_1C = 1;
    mqFn_E8A4(1);
    proc = HuPrcChildCreate(fn_1_C9B4, 100, 0x1800, 0, lbl_1_bss_288);
    HuMCSessionSet(playerNo);
    HuMCListenerMQCreate(lbl_1_bss_AE, 0, mqBss_1E4->turnPlayer);
    HuMCListenerMQWait();
    mqBss_1E4->pauseEnableF = 1;
    HuPrcKill(proc);
    mqFn_E8A4(0);
    mqBss_8 = HuMCCurResponseGet();
    HuMCListenerMQKill();
    lbl_1_bss_8C = mqBss_8->val;
    lbl_1_bss_1C = 0;
    mqFn_10DFC(lbl_1_bss_288);
    if (mqBss_8->result == HUMC_RESPONSE_DROPPED || mqBss_8->result == HUMC_RESPONSE_ABNORMCOND) {
        mqFn_E8A4(0);
        fn_1_18C68();
        HuPrcSleep(120);
        mqFn_E8A4(1);
        return -1;
    } else if (mqBss_8->result == HUMC_RESPONSE_OVERLOAD) {
        mqFn_E8A4(0);
        fn_1_18D80();
        HuPrcSleep(120);
        mqFn_E8A4(1);
        return -1;
    } else {
        if (HuMCRetypeResponseCheck()) {
            mqBss_1E4->pauseEnableF = 0;
            mqFn_E8A4(1);
            proc = HuPrcChildCreate(fn_1_C9B4, 100, 0x1800, 0, lbl_1_bss_288);
            lbl_1_bss_1C = 1;
            HuPrcVSleep();
            mqFn_E8A4(1);
            mqFn_10DFC(lbl_1_bss_288);
            result = HuMCRetypeResponse(0x49006A);
            if (result == -1) {
                mqFn_E8A4(0);
                mqFn_10DBC();
                mqBss_1E4->pauseEnableF = 1;
                return -1;
            }
            lbl_1_bss_8C = result;
            lbl_1_bss_1C = 1;
            HuPrcKill(proc);
            mqBss_1E4->pauseEnableF = 1;
            mqFn_E8A4(0);
        }
        mqFn_10DFC(lbl_1_bss_288);
        return 0;
    }
}

/* Creates the effect at a pipe */
HU3D_PARMANID fn_1_C1DC(ANIMDATA *anim, s32 no, HuVecF *pos)
{
    HU3D_PARMANID parManId;
    HU3D_MODELID modelId;

    if (no == 0) {
        parManId = Hu3DParManCreate(anim, 100, &lbl_1_data_AEC);
    } else {
        parManId = Hu3DParManCreate(anim, 100, &lbl_1_data_B3C);
    }
    Hu3DParManAttrSet(parManId, 100);
    if (no == 0) {
        Hu3DParManRotSet(parManId, 90.0f, 0.0f, 0.0f);
    } else {
        Hu3DParManRotSet(parManId, -90.0f, 0.0f, 0.0f);
    }
    modelId = Hu3DParManModelIDGet(parManId);
    if (no == 0) {
        Hu3DParticleBlendModeSet(modelId, 1);
    } else {
        Hu3DParticleBlendModeSet(modelId, 1);
    }
    Hu3DModelLayerSet(modelId, 2);
    Hu3DModelCameraSet(modelId, 4);
    Hu3DParManPosSet(parManId, pos->x, pos->y, pos->z);
    return parManId;
}

/* Moves score from one player to another */
void fn_1_C320(s32 dstPlayer, s32 srcPlayer, s32 num)
{
    s32 delay;
    s32 score;

    delay = 1;
    score = mqBss_1E4->score[dstPlayer];
    if (num <= 50) {
        delay = 5;
    } else if (num <= 100) {
        delay = 3;
    } else if (num <= 150) {
        delay = 1;
    }
    while (1) {
        HuPrcSleep(delay);
        if (mqBss_1E4->score[dstPlayer] == score + num || mqBss_1E4->score[srcPlayer] == 0) {
            break;
        }
        mqBss_1E4->score[srcPlayer]--;
        mqBss_1E4->score[dstPlayer]++;
        if (mqBss_1E4->score[srcPlayer] == 0) {
            break;
        }
        HuAudFXPlay(1272);
    }
}

/* Chooses a panel, by voice or with the pad */
s32 fn_1_C458(void)
{
    s32 playerNo;
    HUPROCESS *proc;
    s32 y;
    s32 result;

    proc = NULL;
    playerNo = mqFn_9134();
    if (HuMCMicGet() == 1) {
        while (1) {
            lbl_1_bss_1C = 1;
            mqFn_E8A4(1);
            proc = HuPrcChildCreate(fn_1_C9B4, 100, 0x1800, 0, lbl_1_bss_288);
            HuMCSessionSet(HUMC_SESSION_RESET);
            HuMCListenerMQCreate(lbl_1_bss_B0, 0, mqBss_1E4->turnPlayer);
            HuMCListenerMQWait();
            mqBss_1E4->pauseEnableF = 1;
            HuPrcKill(proc);
            mqFn_E8A4(0);
            mqBss_8 = HuMCCurResponseGet();
            HuMCListenerMQKill();
            y = mqBss_8->val;
            lbl_1_bss_1C = 0;
            mqFn_10DFC(lbl_1_bss_288);
            if (mqBss_8->result == HUMC_RESPONSE_DROPPED) {
                mqFn_E8A4(1);
                fn_1_11FA8();
            } else if (mqBss_8->result == HUMC_RESPONSE_ABNORMCOND) {
                mqFn_E8A4(1);
                fn_1_11FA8();
            } else if (mqBss_8->result == HUMC_RESPONSE_OVERLOAD) {
                mqFn_E8A4(1);
                fn_1_121A4();
            } else {
                if (HuMCRetypeResponseCheck()) {
                    mqBss_1E4->pauseEnableF = 0;
                    mqFn_E8A4(1);
                    proc = HuPrcChildCreate(fn_1_C9B4, 100, 0x1800, 0, lbl_1_bss_288);
                    lbl_1_bss_1C = 1;
                    HuPrcVSleep();
                    mqFn_E8A4(1);
                    mqFn_10DFC(lbl_1_bss_288);
                    result = HuMCRetypeResponse(0x490000);
                    if (result == -1) {
                        mqFn_E8A4(0);
                        mqFn_10DBC();
                        mqBss_1E4->pauseEnableF = 1;
                        return -1;
                    }
                    y = result;
                    lbl_1_bss_1C = 0;
                    HuPrcKill(proc);
                    mqBss_1E4->pauseEnableF = 1;
                    mqFn_E8A4(0);
                }
                mqFn_10DFC(lbl_1_bss_288);
                if (fn_1_CBAC(0, y) != 0) {
                    break;
                }
                mqFn_E8A4(1);
            }
        }
    } else {
        Hu3DModelAttrReset(lbl_1_bss_FC, HU3D_ATTR_DISPOFF);
        HuPrcSleep(5);
        while (1) {
            HuPrcVSleep();
            if (HuPadDStkRep[playerNo] & PAD_BUTTON_UP) {
                HuAudFXPlay(0);
                lbl_1_bss_5C--;
                if (lbl_1_bss_5C < 0) {
                    lbl_1_bss_5C = 4;
                }
            } else if (HuPadDStkRep[playerNo] & PAD_BUTTON_DOWN) {
                HuAudFXPlay(0);
                lbl_1_bss_5C++;
                if (lbl_1_bss_5C > 4) {
                    lbl_1_bss_5C = 0;
                }
            }
            if (HuPadBtnDown[playerNo] & PAD_BUTTON_A) {
                HuAudFXPlay(2);
                Hu3DModelAttrSet(lbl_1_bss_FC, HU3D_ATTR_DISPOFF);
                if (fn_1_CBAC(0, lbl_1_bss_5C) != 0) {
                    break;
                }
                Hu3DModelAttrReset(lbl_1_bss_FC, HU3D_ATTR_DISPOFF);
            }
            Hu3DModelPosSet(lbl_1_bss_FC, -425.0f, 40.0f + (-300.0f + (500.0f - 100.0f * (float)lbl_1_bss_5C)), 10.0f);
        }
    }
    return 0;
}

/* Shows the marks of the microphone window while the button is held */
void fn_1_C9B4(void)
{
    s32 selF;

    selF = 0;
    while (1) {
        HuPrcVSleep();
        if (lbl_1_bss_1C != 0) {
            if (HuMCSelWinCheck()) {
                if (HuMCSelModeGet() == 1) {
                    if (selF == 0) {
                        mqBss_1E4->pauseEnableF = 0;
                        if (!mqBss_0) {
                            mqBss_0 = HuPrcChildCreate(mqFn_8464, 100, 0x2000, 0, mqBss_254);
                        }
                        mqFn_E8A4(3);
                        selF = 1;
                    }
                } else {
                    selF = 0;
                }
            } else {
                if (HuMCButtonGet()) {
                    mqBss_1E4->pauseEnableF = 0;
                    if (lbl_1_bss_1C != 0 && !mqBss_0) {
                        mqBss_0 = HuPrcChildCreate(mqFn_8464, 100, 0x2000, 0, mqBss_254);
                    }
                    mqFn_E8A4(3);
                } else if (mqBss_0) {
                    HuPrcKill(mqBss_0);
                    mqBss_0 = NULL;
                }
                if (HuMCButtonDownGet()) {
                    if (selF == 0) {
                        mqBss_1E4->pauseEnableF = 0;
                        if (!mqBss_0) {
                            mqBss_0 = HuPrcChildCreate(mqFn_8464, 100, 0x2000, 0, mqBss_254);
                        }
                        mqFn_E8A4(3);
                    }
                } else {
                    selF = 0;
                }
            }
        }
    }
}

/* Opens the next panel of a genre: FALSE if there is none */
s32 fn_1_CBAC(s32 x, s32 y)
{
    s32 level;
    s32 event;

    level = fn_1_D94C(x, y);
    if (level == -1) {
        HuAudFXPlay(4);
        fn_1_11BB0();
        HuPrcSleep(120);
        return 0;
    } else {
        x = level;
        if (fn_1_E69C(x, y, 1)) {
            fn_1_E670(x, y, 1);
            fn_1_E644(x, y, 2);
            if (x + 1 < 5) {
                fn_1_E644(x + 1, y, 1);
            }
            mqBss_1E4->type = y;
            mqBss_1E4->difficulty = x;
            fn_1_FAF4();
            mqFn_5EF0();
        } else {
            if (fn_1_E69C(x, y, 2)) {
                HuAudFXPlay(4);
                fn_1_11BB0();
                HuPrcSleep(120);
            } else {
                HuAudFXPlay(4);
                fn_1_11DAC();
            }
            return 0;
        }
        event = fn_1_DA48();
        fn_1_CE28(x, y, event, 0);
        return 1;
    }
}

/* Turns a panel over, flies it to the front, plays its event and flies it back */
void fn_1_CE28(s32 x, s32 y, s32 event, s32 mode)
{
    s32 playerNo;
    float angle;
    float time;
    float angle2;
    float speedRot;
    float rotY;
    float tpLvl;
    HuVecF pos;
    HuVecF posOrg;
    HuVecF speed;
    HuVecF posEnd;
    HuVecF posLight;

    angle = 0.0f;
    if (event != 8) {
        fn_1_DD68(x, y, event);
    }
    playerNo = mqBss_1E4->turnPlayer;
    fn_1_DD10(x, y, playerNo);
    HuAudFXPlay(1276);
    angle = 0.0f;
    rotY = 0.0f;
    while (1) {
        HuPrcVSleep();
        rotY = 180.0 * HuSin(angle);
        Hu3DModelRotSet(lbl_1_bss_198[x][y], 0.0f, rotY, 0.0f);
        angle += 7.5f;
        if (angle >= 90.0f) {
            break;
        }
    }
    Hu3DModelRotSet(lbl_1_bss_198[x][y], 0.0f, 180.0f, 0.0f);
    Hu3DModelPosGet(lbl_1_bss_198[x][y], &posLight);
    Hu3DModelLayerSet(lbl_1_bss_198[x][y], 2);
    Hu3DModelPosSet(lbl_1_bss_100, posLight.x, posLight.y, 10.0f + posLight.z);
    Hu3DModelLayerSet(lbl_1_bss_100, 1);
    Hu3DModelAttrReset(lbl_1_bss_100, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrReset(lbl_1_bss_100, HU3D_MOTATTR_PAUSE);
    if (event == 8) {
        fn_1_E7F4(8);
    } else {
        Hu3DModelPosGet(lbl_1_bss_198[x][y], &pos);
        posOrg = pos;
        time = 0.0f;
        posEnd.x = 0.0f;
        posEnd.y = 0.0f;
        posEnd.z = 1500.0f;
        angle = 180.0f;
        speedRot = 30.0f;
        HuAudFXPlay(1277);
        while (1) {
            HuPrcVSleep();
            speed.x = (posEnd.x - pos.x) / (60.0f - time);
            speed.y = (posEnd.y - pos.y) / (60.0f - time);
            speed.z = (posEnd.z - pos.z) / (60.0f - time);
            pos.x += speed.x;
            pos.y += speed.y;
            pos.z += speed.z;
            time += 1.0f;
            if (time > 60.0f) {
                pos.x = posEnd.x;
                pos.y = posEnd.y;
                pos.z = posEnd.z;
                break;
            }
            Hu3DModelPosSetV(lbl_1_bss_198[x][y], &pos);
            angle += speedRot;
            Hu3DModelRotSet(lbl_1_bss_198[x][y], 0.0f, angle, 0.0f);
        }
        if (event != 8) {
            if (event == 0 || event == 1) {
                HuPrcSleep(3);
                fn_1_1A524(1, 0, 0);
                fn_1_1A854(pos.x, pos.y, 10.0f + pos.z, 0.0f);
            } else if (event == 3) {
                fn_1_1A524(1, 1, 0);
                fn_1_1A854(pos.x, pos.y, 10.0f + pos.z, 0.0f);
                HuPrcSleep(15);
                Hu3DModelPosSet(lbl_1_bss_FE, pos.x, pos.y, 5.0f + pos.z);
                Hu3DModelLayerSet(lbl_1_bss_FE, 6);
                Hu3DModelAttrReset(lbl_1_bss_FE, HU3D_ATTR_DISPOFF);
                Hu3DModelTPLvlSet(lbl_1_bss_FE, 0.0f);
                angle2 = 0.0f;
                while (1) {
                    HuPrcVSleep();
                    tpLvl = HuSin(angle2);
                    Hu3DModelTPLvlSet(lbl_1_bss_FE, tpLvl);
                    angle2 += 9.0f;
                    if (angle2 >= 180.0f) {
                        break;
                    }
                }
                Hu3DModelTPLvlSet(lbl_1_bss_FE, 0.0f);
                Hu3DModelAttrSet(lbl_1_bss_FE, HU3D_ATTR_DISPOFF);
            } else if (event == 2) {
                fn_1_D6EC(lbl_1_bss_62, pos.x, pos.y, pos.z);
            } else if (event == 4 || event == 7 || event == 5) {
                fn_1_D6EC(lbl_1_bss_60, pos.x, pos.y, pos.z);
            } else if (event == 6) {
                fn_1_1A524(1, 0, 1);
                fn_1_1A854(pos.x, pos.y, 10.0f + pos.z, 0.0f);
            }
            if (mode == 0) {
                fn_1_69D0(event);
            }
        } else if (mode == 0) {
            fn_1_E7F4(8);
        }
        if (mode != 0) {
            fn_1_1C300(x, y);
        } else {
            HuPrcSleep(30);
        }
        time = 0.0f;
        posEnd = posOrg;
        angle = 180.0f;
        speedRot = 30.0f;
        HuAudFXPlay(1297);
        while (1) {
            HuPrcVSleep();
            speed.x = (posEnd.x - pos.x) / (60.0f - time);
            speed.y = (posEnd.y - pos.y) / (60.0f - time);
            speed.z = (posEnd.z - pos.z) / (60.0f - time);
            pos.x += speed.x;
            pos.y += speed.y;
            pos.z += speed.z;
            time += 1.0f;
            if (time > 60.0f) {
                pos.x = posEnd.x;
                pos.y = posEnd.y;
                pos.z = posEnd.z;
                break;
            }
            Hu3DModelPosSetV(lbl_1_bss_198[x][y], &pos);
            angle += speedRot;
            Hu3DModelRotSet(lbl_1_bss_198[x][y], 0.0f, angle, 0.0f);
        }
    }
}

/* Enlarges a model while it fades out */
void fn_1_D6EC(HU3D_MODELID modelId, float x, float y, float z)
{
    float angle;
    float scale;
    float tpLvl;

    Hu3DModelAttrReset(modelId, HU3D_ATTR_DISPOFF);
    Hu3DModelPosSet(modelId, x, y, z - 5.0f);
    Hu3DModelLayerSet(modelId, 6);
    angle = 0.0f;
    scale = 1.0f;
    while (1) {
        HuPrcVSleep();
        scale = 1.0 + 0.5 * HuSin(angle);
        tpLvl = 1.0 - HuSin(angle);
        Hu3DModelTPLvlSet(modelId, tpLvl);
        Hu3DModelScaleSet(modelId, scale, scale, scale);
        angle += 2.0f;
        if (angle >= 90.0f) {
            break;
        }
    }
}

void fn_1_D870(s32 x, s32 y)
{
    Hu3DModelAttrReset(lbl_1_bss_198[x][y], HU3D_MOTATTR_PAUSE);
}

void fn_1_D8C4(s32 x, s32 y)
{
    Hu3DModelAttrSet(lbl_1_bss_198[x][y], HU3D_MOTATTR_PAUSE);
    Hu3DMotionTimeSet(lbl_1_bss_198[x][y], 0.0f);
}

/* The first difficulty of a genre that has not been taken */
s32 fn_1_D94C(s32 x, s32 y)
{
    s32 i;

    for (i = 0; i < 5; i++) {
        if (!fn_1_E69C(i, y, 2)) {
            return i;
        }
    }
    return -1;
}

/* Draws an event by rank */
s32 fn_1_D9AC(s32 value, s32 rank)
{
    s32 i;
    s32 max;

    for (i = 0; i < 4; i++) {
        if (mqBss_1E4->unk50 == 0) {
            max = lbl_1_data_D6C[rank - 1][i];
        } else {
            max = lbl_1_data_DAC[rank - 1][i];
        }
        if (value <= max) {
            return i;
        }
    }
}

/* The event of the chosen panel, 8: none */
s32 fn_1_DA48(void)
{
    s32 event;
    s32 rank;
    s32 value;
    s32 eventF;
    s32 per;
    s32 round;
    s32 playerNum;
    s32 playerNo;

    round = mqBss_1E4->quizNo / mqBss_1E4->playerNum + 1;
    playerNum = mqBss_1E4->playerNum;
    playerNo = mqBss_1E4->turnPlayer;
    rank = mqBss_1E4->rank[playerNo];
    if (mqBss_1E4->unk50 == 0) {
        per = lbl_1_data_B8C[playerNum - 2][rank - 1][round - 1];
    } else {
        per = lbl_1_data_C7C[playerNum - 2][rank - 1][round - 1];
    }
    eventF = mqFn_11344(per);
    if (eventF != 0) {
        while (1) {
            value = frandmod(100);
            event = fn_1_D9AC(value, rank);
            if (mqBss_1E4->unk50 != 0) {
                if (event + 4 == 5 && mqBss_1E4->difficulty == 4) {
                    continue;
                }
                if (event + 4 == 6) {
                    if (fn_1_639C()) {
                        break;
                    }
                    continue;
                }
            } else if (event == 2 && mqBss_1E4->difficulty == 0) {
                continue;
            }
            break;
        }
        if (mqBss_1E4->unk50 != 0) {
            event += 4;
        }
        return event;
    } else {
        return 8;
    }
}

void fn_1_DD10(s32 x, s32 y, s32 bank)
{
    Hu3DAnimBankSet(lbl_1_bss_134[x][y], bank);
}

void fn_1_DD68(s32 x, s32 y, s32 event)
{
    Hu3DAnimBankSet(lbl_1_bss_102[x][y], event + 1);
}

/* Turns the panels that are taken */
void fn_1_DDC4(void)
{
    s32 i;
    s32 j;
    s32 playerNo;

    for (i = 0; i < 5; i++) {
        for (j = 0; j < 5; j++) {
            if (fn_1_E69C(j, i, 2)) {
                if (fn_1_E69C(j, i, 4)) {
                    playerNo = 0;
                } else if (fn_1_E69C(j, i, 8)) {
                    playerNo = 1;
                } else if (fn_1_E69C(j, i, 16)) {
                    playerNo = 2;
                } else if (fn_1_E69C(j, i, 32)) {
                    playerNo = 3;
                } else {
                    playerNo = -1;
                }
                if (playerNo != -1) {
                    Hu3DAnimBankSet(lbl_1_bss_134[j][i], playerNo);
                    Hu3DModelRotSet(lbl_1_bss_198[j][i], 0.0f, 180.0f, 0.0f);
                }
                if (playerNo == -1) {
                    Hu3DAnimBankSet(lbl_1_bss_134[j][i], 4);
                    Hu3DModelRotSet(lbl_1_bss_198[j][i], 0.0f, 180.0f, 0.0f);
                }
            }
        }
    }
}

/* Shows the right or wrong mark on the panel */
void fn_1_DF9C(s32 correctF)
{
    s16 modelId;
    float angle;
    float scale;
    float tpLvl;
    HuVecF pos;
    float startX;

    startX = 700.0f;
    if (correctF != 0) {
        modelId = Hu3DModelLink(lbl_1_bss_248);
    } else {
        modelId = Hu3DModelLink(lbl_1_bss_246);
    }
    scale = 3.0f;
    tpLvl = 0.0f;
    pos.x = 100.0f * (float)mqBss_1E4->difficulty;
    pos.y = -300.0f + (500.0f - 100.0f * (float)mqBss_1E4->type);
    pos.z = 10.0f;
    Hu3DModelPosSet(modelId, pos.x, pos.y, pos.z);
    Hu3DModelAttrReset(modelId, HU3D_ATTR_DISPOFF);
    Hu3DModelCameraSet(modelId, 1);
    Hu3DModelLayerSet(modelId, 2);
    Hu3DModelScaleSet(modelId, 3.0f, 3.0f, 1.0f);
    Hu3DModelTPLvlSet(modelId, 0.0f);
    Hu3DModelPosSet(lbl_1_bss_244, pos.x, pos.y, pos.z);
    Hu3DModelCameraSet(lbl_1_bss_244, 1);
    Hu3DModelLayerSet(lbl_1_bss_244, 1);
    angle = 90.0f;
    scale = 3.0f;
    if (correctF != 0) {
        HuAudFXPlay(1279);
    } else {
        HuAudFXPlay(1280);
    }
    while (1) {
        HuPrcVSleep();
        scale = 1.0 + 2.0 * HuSin(angle);
        tpLvl = 1.0 - HuSin(angle);
        Hu3DModelScaleSet(modelId, scale, scale, 1.0f);
        Hu3DModelTPLvlSet(modelId, tpLvl);
        angle += 3.0f;
        if (angle >= 180.0f) {
            break;
        }
    }
    Hu3DModelScaleSet(modelId, 1.0f, 1.0f, 1.0f);
    Hu3DModelTPLvlSet(modelId, 1.0f);
    Hu3DModelScaleSet(lbl_1_bss_244, 0.0f, 0.0f, 1.0f);
    Hu3DModelAttrReset(lbl_1_bss_244, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrReset(lbl_1_bss_244, HU3D_MOTATTR_PAUSE);
    scale = 0.0f;
    tpLvl = 1.0f;
    angle = 0.0f;
    while (1) {
        HuPrcVSleep();
        scale = 4.0 * HuSin(angle);
        tpLvl = 1.0 - HuSin(angle);
        Hu3DModelScaleSet(lbl_1_bss_244, scale, scale, 1.0f);
        Hu3DModelTPLvlSet(lbl_1_bss_244, tpLvl);
        angle += 6.0f;
        if (angle >= 90.0f) {
            break;
        }
    }
    HuPrcSleep(30);
}

/* Puts the marks on the panels taken before */
void fn_1_E474(void)
{
    s32 i;
    s32 j;
    s16 modelId;

    for (i = 0; i < 5; i++) {
        for (j = 0; j < 5; j++) {
            if (fn_1_E69C(j, i, 2) && (i != mqBss_1E4->type || j != mqBss_1E4->difficulty)) {
                if (fn_1_E69C(j, i, 64)) {
                    modelId = Hu3DModelLink(lbl_1_bss_248);
                } else if (fn_1_E69C(j, i, 128)) {
                    modelId = Hu3DModelLink(lbl_1_bss_246);
                }
                Hu3DModelPosSet(modelId, 100.0f * (float)j, -300.0f + (500.0f - 100.0f * (float)i), 10.0f);
                Hu3DModelAttrReset(modelId, HU3D_ATTR_DISPOFF);
                Hu3DModelCameraSet(modelId, 1);
                Hu3DModelLayerSet(modelId, 2);
            }
        }
    }
}

void fn_1_E634(HuVecF *vec, float x, float y, float z)
{
    vec->x = x;
    vec->y = y;
    vec->z = z;
}

void fn_1_E644(s32 x, s32 y, s32 flag)
{
    mqBss_1E4->panelF[x][y] |= flag;
}

void fn_1_E670(s32 x, s32 y, s32 flag)
{
    mqBss_1E4->panelF[x][y] &= ~flag;
}

/* Panel flags. 1: can be chosen, 2: taken, 4-0x20: by player 1-4, 0x40: right, 0x80: wrong */
u32 fn_1_E69C(s32 x, s32 y, s32 flag)
{
    return mqBss_1E4->panelF[x][y] & flag;
}

void fn_1_E6C0(s32 x, s32 y, s32 playerNo, s32 correctF)
{
    s32 flag;

    if (correctF != 0) {
        switch (playerNo) {
            case 0:
                flag = 4;
                break;
            case 1:
                flag = 8;
                break;
            case 2:
                flag = 0x10;
                break;
            case 3:
                flag = 0x20;
                break;
        }
        mqBss_1E4->panelF[x][y] |= flag;
    }
    if (correctF != 0) {
        mqBss_1E4->panelF[x][y] |= 0x40;
        mqBss_1E4->panelF[x][y] &= ~0x80;
    } else {
        mqBss_1E4->panelF[x][y] |= 0x80;
        mqBss_1E4->panelF[x][y] &= ~0x40;
    }
}

void fn_1_E7F4(s32 event)
{
    mqBss_1E4->event = event;
}

void fn_1_E80C(void)
{
    mqBss_1E4->event = 8;
}

/* Shows the scores */
void fn_1_E824(OMOBJ *obj)
{
    s32 i;
    s32 score;
    s32 digit100;
    s32 digit10;
    s32 digit1;

    for (i = 0; i < 4; i++) {
        score = mqBss_1E4->score[i];
        digit100 = score / 100;
        digit10 = (score - digit100 * 100) / 10;
        digit1 = score - digit100 * 100 - digit10 * 10;
        Hu3DAnimBankSet(lbl_1_bss_B4[i][0], digit100);
        Hu3DAnimBankSet(lbl_1_bss_B4[i][1], digit10);
        Hu3DAnimBankSet(lbl_1_bss_B4[i][2], digit1);
    }
    fn_1_31FCC();
}

void fn_1_E91C(void)
{
    mqFn_1CD0(2);
    fn_1_A3B4(0, 1, 8.0f, HU3D_MOTATTR_LOOP);
    fn_1_A3B4(1, 1, 8.0f, HU3D_MOTATTR_LOOP);
    mqFn_1BAC(0x1C0000, 1, 2);
    mqFn_1DF0();
    mqFn_1C80();
    fn_1_A3B4(0, 0, 8.0f, HU3D_MOTATTR_LOOP);
    fn_1_A3B4(1, 0, 8.0f, HU3D_MOTATTR_LOOP);
    mqFn_1CD0(0);
    fn_1_A3B4(0, 1, 8.0f, HU3D_MOTATTR_LOOP);
    mqFn_1BAC(0x1C0001, 1, 0);
    mqFn_1DF0();
    mqFn_1C80();
    fn_1_A3B4(0, 0, 8.0f, HU3D_MOTATTR_LOOP);
    mqFn_1CD0(1);
    fn_1_A3B4(1, 1, 8.0f, HU3D_MOTATTR_LOOP);
    mqFn_1BAC(0x1C0002, 1, 1);
    mqFn_1DF0();
}

s16 fn_1_EF58(void)
{
    mqFn_1CD0(1);
    mqFn_1BAC(0x1C0003, 1, 1);
    mqFn_1DF0();
    return mqFn_1E30(-1);
}

s16 fn_1_F084(void)
{
    mqFn_1CD0(1);
    mqFn_1BAC(0x1C003B, 1, 1);
    mqFn_1DF0();
    return mqFn_1E30(-1);
}

void fn_1_F1B0(void)
{
    mqFn_1CD0(0);
    fn_1_A3B4(0, 1, 8.0f, HU3D_MOTATTR_LOOP);
    mqFn_1BAC(0x1C0004, 1, 0);
    mqFn_1DF0();
    mqFn_1C80();
    fn_1_A3B4(0, 0, 8.0f, HU3D_MOTATTR_LOOP);
}

void fn_1_F3CC(s32 playerNo)
{
    char str[20];

    mqFn_1CD0(0);
    sprintf(str, "%d", playerNo + 1);
    mqFn_1E64(0, (u32)str, 0);
    mqFn_1E64(0, mqData_A0[mqBss_1E4->charNo[playerNo]], 1);
    mqFn_1BAC(0x1C0005, 1, 0);
    mqFn_1DF0();
}

void fn_1_F568(void)
{
    mqFn_1CD0(2);
    mqFn_1BAC(0x1C0006, 1, 2);
    mqFn_1DF0();
    mqFn_1C80();
}

void fn_1_F6B4(void)
{
    mqFn_1CD0(0);
    mqFn_1E64(0, mqData_A0[mqBss_1E4->charNo[mqBss_1E4->turnPlayer]], 0);
    mqFn_1BAC(0x1C0007, 1, 0);
    mqFn_1DF0();
}

void fn_1_F824(void)
{
    if (mqBss_1E4->unk50 == 0) {
        mqFn_1CD0(0);
        mqFn_1E64(0, mqData_A0[mqBss_1E4->charNo[mqBss_1E4->turnPlayer]], 0);
        mqFn_1BAC(0x1C0008, 1, 0);
        mqFn_1DF0();
    } else {
        mqFn_1CD0(3);
        mqFn_1E64(3, mqData_A0[mqBss_1E4->charNo[mqBss_1E4->turnPlayer]], 0);
        mqFn_1BAC(0x1C0064, 1, 3);
        mqFn_1DF0();
    }
}

void fn_1_FAF4(void)
{
    if (mqBss_1E4->unk50 == 0) {
        mqFn_1CD0(1);
        mqFn_1E64(1, lbl_1_data_40C[mqBss_1E4->type], 0);
        mqFn_1E64(1, lbl_1_data_3F8[mqBss_1E4->difficulty], 1);
        mqFn_1BAC(0x1C000B, 1, 1);
    } else {
        mqFn_1CD0(3);
        mqFn_1E64(3, lbl_1_data_40C[mqBss_1E4->type], 0);
        mqFn_1E64(3, lbl_1_data_3F8[mqBss_1E4->difficulty], 1);
        mqFn_1BAC(0x1C004A, 1, 3);
    }
    mqFn_1DF0();
    HuPrcSleep(30);
    mqFn_1C80();
}

void fn_1_FE40(void)
{
    char str[20];

    if (mqBss_1E4->unk50 == 0) {
        mqFn_1CD0(2);
        sprintf(str, "%d", mqBss_1E4->quizNo);
        mqFn_1E64(2, (u32)str, 0);
        mqFn_1BAC(0x1C000C, 1, 2);
    } else {
        mqFn_1CD0(3);
        mqFn_1BAC(0x1C004B, 1, 3);
    }
    mqFn_1DF0();
    HuPrcSleep(120);
    mqFn_1C80();
}

void fn_1_100BC(void)
{
    char str[20];

    if (mqBss_1E4->unk50 == 0) {
        mqFn_1CD0(1);
        mqFn_1E64(1, mqData_A0[mqBss_1E4->charNo[mqBss_1E4->winPlayer]], 0);
        sprintf(str, "%d", mqBss_1E4->unk1C);
        mqFn_1E64(1, (u32)str, 1);
        mqFn_1BAC(0x1C000E, 1, 1);
    } else {
        mqFn_1CD0(3);
        mqFn_1E64(3, mqData_A0[mqBss_1E4->charNo[mqBss_1E4->winPlayer]], 0);
        sprintf(str, "%d", mqBss_1E4->unk1C);
        mqFn_1E64(3, (u32)str, 1);
        mqFn_1BAC(0x1C004D, 1, 3);
    }
    mqFn_1DF0();
    mqFn_1C80();
}

void fn_1_1042C(void)
{
    if (mqBss_1E4->unk50 == 0) {
        mqFn_1CD0(1);
        mqFn_1BAC(0x1C0033, 1, 1);
    } else {
        mqFn_1CD0(3);
        mqFn_1BAC(0x1C006B, 1, 3);
    }
    mqFn_1DF0();
    mqFn_1C80();
}

void fn_1_1065C(s32 playerNo)
{
    if (mqBss_1E4->unk50 == 0) {
        mqFn_1CD0(0);
        mqFn_1E64(0, mqData_A0[mqBss_1E4->charNo[playerNo]], 0);
        mqFn_1BAC(0x1C0029, 1, 0);
        mqFn_1DF0();
        mqFn_1C80();
    } else {
        mqFn_1CD0(3);
        mqFn_1BAC(0x1C0061, 1, 3);
        mqFn_1DF0();
        mqFn_1C80();
    }
}

void fn_1_10934(s32 playerNo)
{
    if (mqBss_1E4->unk50 == 0) {
        mqFn_1CD0(1);
        mqFn_1E64(1, mqData_A0[mqBss_1E4->charNo[playerNo]], 0);
        mqFn_1BAC(0x1C002A, 1, 1);
        mqFn_1DF0();
        mqFn_1C80();
    }
}

void fn_1_10AE4(void)
{
    mqFn_1CD0(3);
    mqFn_1E64(3, mqData_A0[mqBss_1E4->charNo[mqBss_1E4->unk16[0]]], 0);
    mqFn_1BAC(0x1C006A, 1, 3);
    mqFn_1DF0();
}

void fn_1_10C58(void)
{
    mqFn_1CD0(3);
    mqFn_1E64(3, mqData_A0[mqBss_1E4->charNo[mqBss_1E4->unk16[0]]], 0);
    mqFn_1E64(3, mqData_A0[mqBss_1E4->charNo[mqBss_1E4->unk16[1]]], 1);
    mqFn_1BAC(0x1C006C, 1, 3);
    mqFn_1DF0();
}

void fn_1_10E28(void)
{
    s32 messNo;

    messNo = frandmod(2);
    if (mqBss_1E4->unk50 == 0) {
        if (messNo != 0) {
            mqFn_1CD0(0);
            mqFn_1E64(0, mqData_A0[mqBss_1E4->charNo[mqBss_1E4->winPlayer]], 0);
            mqFn_1BAC(0x1C0029, 1, 0);
        } else {
            mqFn_1CD0(1);
            mqFn_1E64(1, mqData_A0[mqBss_1E4->charNo[mqBss_1E4->winPlayer]], 0);
            mqFn_1BAC(0x1C002A, 1, 1);
        }
    } else {
        mqFn_1CD0(3);
        mqFn_1E64(3, mqData_A0[mqBss_1E4->charNo[mqBss_1E4->winPlayer]], 0);
        if (messNo != 0) {
            mqFn_1BAC(0x1C0061, 1, 3);
        } else {
            mqFn_1BAC(0x1C0062, 1, 3);
        }
    }
    mqFn_1DF0();
    mqFn_1C80();
}

void fn_1_112B0(void)
{
    mqFn_1CD0(3);
    mqFn_1E64(3, mqData_A0[mqBss_1E4->charNo[mqBss_1E4->unk16[0]]], 0);
    mqFn_1BAC(0x1C006A, 1, 3);
    mqFn_1DF0();
}

void fn_1_11424(void)
{
    mqFn_1CD0(3);
    mqFn_1BAC(0x1C006B, 1, 3);
    mqFn_1DF0();
}

void fn_1_1153C(void)
{
    mqFn_1CD0(3);
    mqFn_1E64(3, mqData_A0[mqBss_1E4->charNo[mqBss_1E4->unk16[0]]], 0);
    mqFn_1E64(3, mqData_A0[mqBss_1E4->charNo[mqBss_1E4->unk16[1]]], 1);
    mqFn_1BAC(0x1C006C, 1, 3);
    mqFn_1DF0();
}

void fn_1_1170C(void)
{
    char str[20];

    if (mqBss_1E4->unk50 == 0) {
        mqFn_1CD0(0);
        sprintf(str, "%d", mqBss_1E4->quizNo);
        mqFn_1E64(0, (u32)str, 0);
        mqFn_1E64(0, mqData_A0[mqBss_1E4->charNo[mqBss_1E4->turnPlayer]], 1);
        mqFn_1BAC(0x1C000F, 1, 0);
    } else {
        mqFn_1CD0(3);
        mqFn_1E64(3, mqData_A0[mqBss_1E4->charNo[mqBss_1E4->turnPlayer]], 0);
        mqFn_1BAC(0x1C004E, 1, 3);
    }
    mqFn_1DF0();
}

void fn_1_119FC(void)
{
    char str[20];

    mqFn_1CD0(3);
    sprintf(str, "%d", mqBss_1E4->quizNo);
    mqFn_1E64(3, (u32)str, 0);
    mqFn_1E64(3, mqData_A0[mqBss_1E4->charNo[mqBss_1E4->turnPlayer]], 1);
    mqFn_1BAC(0x1C0046, 1, 3);
    mqFn_1DF0();
}

void fn_1_11BB0(void)
{
    if (mqBss_1E4->unk50 == 0) {
        mqFn_1CD0(0);
        mqFn_1BAC(0x1C000A, 1, 0);
    } else {
        mqFn_1CD0(3);
        mqFn_1BAC(0x1C0049, 1, 3);
    }
    mqFn_1DF0();
}

void fn_1_11DAC(void)
{
    if (mqBss_1E4->unk50 == 0) {
        mqFn_1CD0(0);
        mqFn_1BAC(0x1C0008, 1, 0);
    } else {
        mqFn_1CD0(3);
        mqFn_1BAC(0x1C0047, 1, 3);
    }
    mqFn_1DF0();
}

void fn_1_11FA8(void)
{
    if (mqBss_1E4->unk50 == 0) {
        mqFn_1CD0(0);
        mqFn_1BAC(0x1C0009, 1, 0);
    } else {
        mqFn_1CD0(3);
        mqFn_1BAC(0x1C0048, 1, 3);
    }
    mqFn_1DF0();
}

void fn_1_121A4(void)
{
    if (mqBss_1E4->unk50 == 0) {
        mqFn_1CD0(0);
        mqFn_1BAC(0x1C0037, 1, 0);
    } else {
        mqFn_1CD0(3);
        mqFn_1BAC(0x1C0072, 1, 3);
    }
    mqFn_1DF0();
}

void fn_1_123A0(void)
{
    s32 playerNo;
    s32 playerNo2;

    if (mqBss_1E4->unk50 == 0) {
        mqFn_1CD0(1);
        playerNo = mqBss_1E4->turnPlayer;
        mqFn_1E64(1, mqData_A0[mqBss_1E4->charNo[playerNo]], 0);
        mqFn_1BAC(0x1C002B, 1, 1);
    } else {
        mqFn_1CD0(3);
        playerNo2 = mqBss_1E4->turnPlayer;
        mqFn_1E64(3, mqData_A0[mqBss_1E4->charNo[playerNo2]], 0);
        mqFn_1BAC(0x1C0063, 1, 3);
    }
    mqFn_1DF0();
}

void fn_1_1264C(s32 num1, s32 num2)
{
    char str2[20];
    char str[20];

    mqFn_1CD0(0);
    sprintf(str2, "%d", num1);
    sprintf(str, "%d", num2);
    mqFn_1E64(0, (u32)str2, 0);
    mqFn_1E64(0, (u32)str, 1);
    mqFn_1BAC(0x1C002D, 1, 0);
    mqFn_1DF0();
    mqFn_1C80();
}

void fn_1_12810(s32 num1, s32 num2)
{
    char str2[20];
    char str[20];

    mqFn_1CD0(0);
    sprintf(str2, "%d", num1);
    sprintf(str, "%d", num2);
    mqFn_1E64(0, (u32)str2, 0);
    mqFn_1E64(0, (u32)str, 1);
    mqFn_1BAC(0x1C002E, 1, 0);
    mqFn_1DF0();
    mqFn_1C80();
}

/* The final result */
void fn_1_129D4(void)
{
    s32 i;
    s32 j;
    s32 rank;
    s32 k;
    s32 playerNo;
    s32 tieF;
    s32 mode;
    s32 rankNum[4];
    s32 score[4];

    mode = frandmod(2);
    if (mqBss_1E4->unk50 != 0) {
        Hu3DModelAttrReset(lbl_1_bss_294, HU3D_ATTR_DISPOFF);
    } else {
        for (k = 0; k < 2; k++) {
            Hu3DModelAttrReset(lbl_1_bss_2A6[k], HU3D_ATTR_DISPOFF);
        }
    }
    Hu3DModelAttrReset(lbl_1_bss_222, HU3D_ATTR_DISPOFF);
    fn_1_A838(lbl_1_data_5F8, 120, 4);
    HuAudFXPlay(1281);
    fn_1_13B54();
    if (mode == 0) {
        mqBss_1E4->unk50 = 1;
        mqBss_1E4->pauseEnableF = 0;
        fn_1_40FC();
        mqBss_1E4->pauseEnableF = 1;
        fn_1_13878();
    }
    fn_1_A838(lbl_1_data_5C0, 120, 4);
    if (fn_1_632C()) {
        playerNo = -1;
        for (i = 0; i < 4; i++) {
            if (mqBss_1E4->playerF[i] != 0) {
                if (playerNo == -1) {
                    playerNo = i;
                }
                HuAudFXPlay(lbl_1_data_3E0[mqBss_1E4->charNo[i]]);
                fn_1_A678(i, 2, 8.0f, 0);
            }
        }
        fn_1_15EF8();
        HuPrcSleep(8);
        fn_1_A748(playerNo);
        HuPrcSleep(60);
        for (i = 0; i < 4; i++) {
            if (mqBss_1E4->playerF[i] != 0) {
                fn_1_A678(i, 0, 8.0f, HU3D_MOTATTR_LOOP);
            }
        }
        return;
    }
    for (j = 0; j < 4; j++) {
        for (i = 0, rankNum[j] = 0; i < 4; i++) {
            if (mqBss_1E4->rank[i] == 1) {
                rankNum[j]++;
            }
        }
    }
    for (j = 0, rank = 4; j < 3; j++, rank--) {
        tieF = 0;
        for (i = 0; i < 4; i++) {
            if (mqBss_1E4->rank[i] == rank) {
                if (tieF == 0) {
                    if (mqBss_1E4->playerF[i] != 0) {
                        fn_1_13D70(rank, i);
                        HuAudFXPlay(lbl_1_data_3E0[mqBss_1E4->charNo[i]]);
                        fn_1_A678(i, 2, 8.0f, 0);
                        HuPrcSleep(8);
                        fn_1_A748(i);
                        HuPrcSleep(60);
                        fn_1_A678(i, 0, 16.0f, HU3D_MOTATTR_LOOP);
                    }
                } else if (mqBss_1E4->playerF[i] != 0) {
                    fn_1_142F4(rank, i);
                    HuAudFXPlay(lbl_1_data_3E0[mqBss_1E4->charNo[i]]);
                    fn_1_A678(i, 2, 8.0f, 0);
                    HuPrcSleep(8);
                    fn_1_A748(i);
                    HuPrcSleep(60);
                    fn_1_A678(i, 0, 16.0f, HU3D_MOTATTR_LOOP);
                }
                tieF = 1;
            }
        }
    }
    HuPrcSleep(30);
    for (i = 0; i < 4; i++) {
        score[i] = mqBss_1E4->score[i];
    }
    fn_1_A97C(score, 4);
    for (i = 0; i < 4; i++) {
        lbl_1_bss_7C[i] = -1;
    }
    for (i = 0, j = 0; i < 4; i++) {
        if (mqBss_1E4->score[i] == score[0]) {
            lbl_1_bss_7C[j] = i;
            j++;
        }
    }
    if (mqBss_1E4->playerNum == rankNum[0]) {
        fn_1_15AB0(lbl_1_bss_7C[0]);
    } else {
        switch (rankNum[0]) {
            case 1:
                fn_1_148E4(lbl_1_bss_7C[0]);
                HuAudFXPlay(lbl_1_data_3CA[mqBss_1E4->charNo[lbl_1_bss_7C[0]]]);
                fn_1_13740(lbl_1_bss_7C[0], -1, -1, -1, 7);
                HuPrcSleep(8);
                fn_1_A748(lbl_1_bss_7C[0]);
                fn_1_13740(lbl_1_bss_7C[0], -1, -1, -1, 0);
                break;
            case 2:
                fn_1_14E48(lbl_1_bss_7C[0], lbl_1_bss_7C[1]);
                HuAudFXPlay(lbl_1_data_3CA[mqBss_1E4->charNo[lbl_1_bss_7C[0]]]);
                HuAudFXPlay(lbl_1_data_3CA[mqBss_1E4->charNo[lbl_1_bss_7C[1]]]);
                fn_1_13740(lbl_1_bss_7C[0], lbl_1_bss_7C[1], -1, -1, 7);
                HuPrcSleep(8);
                fn_1_A748(lbl_1_bss_7C[0]);
                fn_1_13740(lbl_1_bss_7C[0], lbl_1_bss_7C[1], -1, -1, 0);
                break;
            case 3:
                fn_1_15424(lbl_1_bss_7C[0], lbl_1_bss_7C[1], lbl_1_bss_7C[2]);
                HuAudFXPlay(lbl_1_data_3CA[mqBss_1E4->charNo[lbl_1_bss_7C[0]]]);
                HuAudFXPlay(lbl_1_data_3CA[mqBss_1E4->charNo[lbl_1_bss_7C[1]]]);
                HuAudFXPlay(lbl_1_data_3CA[mqBss_1E4->charNo[lbl_1_bss_7C[2]]]);
                fn_1_13740(lbl_1_bss_7C[0], lbl_1_bss_7C[1], lbl_1_bss_7C[2], -1, 7);
                HuPrcSleep(8);
                fn_1_A748(lbl_1_bss_7C[0]);
                fn_1_13740(lbl_1_bss_7C[0], lbl_1_bss_7C[1], lbl_1_bss_7C[2], -1, 0);
                break;
        }
    }
    if (mqBss_1E4->unk50 == 0) {
        fn_1_1E56C();
    } else {
        fn_1_1E944();
    }
}

/* Changes the motion of up to four players */
void fn_1_13740(s32 player1, s32 player2, s32 player3, s32 player4, s32 motNo)
{
    s32 i;
    s32 playerNo;
    s32 player[4];

    player[0] = player1;
    player[1] = player2;
    player[2] = player3;
    player[3] = player4;
    for (i = 0; i < 4; i++) {
        if (player[i] != -1) {
            playerNo = player[i];
            fn_1_A678(playerNo, motNo, 8.0f, 0);
        }
    }
}

void fn_1_13878(void)
{
    mqFn_1CD0(3);
    fn_1_A4CC(3, 8.0f, HU3D_MOTATTR_LOOP);
    mqFn_1BAC(0x1C003C, 1, 3);
    mqFn_1DF0();
    mqFn_1BAC(0x1C003D, 1, 3);
    fn_1_A4CC(1, 8.0f, HU3D_MOTATTR_LOOP);
    mqFn_1DF0();
    mqFn_1BAC(0x1C003E, 1, 3);
    mqFn_1DF0();
    mqFn_1C80();
}

void fn_1_13B54(void)
{
    mqFn_1CD0(0);
    fn_1_A3B4(0, 1, 8.0f, HU3D_MOTATTR_LOOP);
    mqFn_1BAC(0x1C0012, 1, 0);
    mqFn_1DF0();
    fn_1_A3B4(0, 0, 8.0f, HU3D_MOTATTR_LOOP);
    mqFn_1C80();
}

void fn_1_13D70(s32 rank, s32 playerNo)
{
    char str[20];

    if (mqBss_1E4->unk50 == 0) {
        mqFn_1CD0(0);
        fn_1_A3B4(0, 1, 8.0f, HU3D_MOTATTR_LOOP);
        mqFn_1E64(0, lbl_1_data_8A0[rank - 1], 0);
        mqFn_1E64(0, mqData_A0[mqBss_1E4->charNo[playerNo]], 1);
        sprintf(str, "%d", mqBss_1E4->score[playerNo]);
        mqFn_1E64(0, (u32)str, 2);
        mqFn_1BAC(0x1C0013, 1, 0);
        mqFn_1DF0();
        fn_1_A3B4(0, 0, 8.0f, HU3D_MOTATTR_LOOP);
        mqFn_1C80();
    } else {
        mqFn_1CD0(3);
        fn_1_A4CC(1, 8.0f, HU3D_MOTATTR_LOOP);
        mqFn_1E64(3, lbl_1_data_8A0[rank - 1], 0);
        mqFn_1E64(3, mqData_A0[mqBss_1E4->charNo[playerNo]], 1);
        sprintf(str, "%d", mqBss_1E4->score[playerNo]);
        mqFn_1E64(3, (u32)str, 2);
        mqFn_1BAC(0x1C003F, 1, 3);
        mqFn_1DF0();
        mqFn_1C80();
    }
}

void fn_1_142F4(s32 rank, s32 playerNo)
{
    char str[20];

    if (mqBss_1E4->unk50 == 0) {
        mqFn_1CD0(1);
        fn_1_A3B4(1, 1, 8.0f, HU3D_MOTATTR_LOOP);
        mqFn_1E64(1, lbl_1_data_8A0[rank - 1], 0);
        mqFn_1E64(1, mqData_A0[mqBss_1E4->charNo[playerNo]], 1);
        sprintf(str, "%d", mqBss_1E4->score[playerNo]);
        mqFn_1E64(1, (u32)str, 2);
        mqFn_1BAC(0x1C0014, 1, 1);
        mqFn_1DF0();
        fn_1_A3B4(1, 0, 8.0f, HU3D_MOTATTR_LOOP);
        mqFn_1C80();
    } else {
        mqFn_1CD0(3);
        fn_1_A4CC(1, 8.0f, HU3D_MOTATTR_LOOP);
        mqFn_1E64(3, lbl_1_data_8A0[rank - 1], 0);
        mqFn_1E64(3, mqData_A0[mqBss_1E4->charNo[playerNo]], 1);
        sprintf(str, "%d", mqBss_1E4->score[playerNo]);
        mqFn_1E64(3, (u32)str, 2);
        mqFn_1BAC(0x1C0040, 1, 3);
        mqFn_1DF0();
        fn_1_A4CC(0, 8.0f, HU3D_MOTATTR_LOOP);
        mqFn_1C80();
    }
}

void fn_1_148E4(s32 playerNo)
{
    char str[20];

    if (mqBss_1E4->unk50 == 0) {
        mqFn_1CD0(1);
        fn_1_A3B4(1, 1, 8.0f, HU3D_MOTATTR_LOOP);
        mqFn_1E64(1, mqData_A0[mqBss_1E4->charNo[playerNo]], 0);
        sprintf(str, "%d", mqBss_1E4->score[playerNo]);
        mqFn_1E64(1, (u32)str, 1);
        mqFn_1BAC(0x1C0015, 1, 1);
        mqFn_1DF0();
        fn_1_A3B4(1, 0, 8.0f, HU3D_MOTATTR_LOOP);
        mqFn_1C80();
    } else {
        mqFn_1CD0(3);
        fn_1_A4CC(1, 8.0f, HU3D_MOTATTR_LOOP);
        mqFn_1E64(3, mqData_A0[mqBss_1E4->charNo[playerNo]], 0);
        sprintf(str, "%d", mqBss_1E4->score[playerNo]);
        mqFn_1E64(3, (u32)str, 1);
        mqFn_1BAC(0x1C0041, 1, 3);
        mqFn_1DF0();
        fn_1_A4CC(0, 8.0f, HU3D_MOTATTR_LOOP);
        mqFn_1C80();
    }
}

void fn_1_14E48(s32 player1, s32 player2)
{
    char str[20];

    if (mqBss_1E4->unk50 == 0) {
        mqFn_1CD0(0);
        fn_1_A3B4(0, 1, 8.0f, HU3D_MOTATTR_LOOP);
        mqFn_1E64(0, mqData_A0[mqBss_1E4->charNo[player1]], 0);
        mqFn_1E64(0, mqData_A0[mqBss_1E4->charNo[player2]], 1);
        sprintf(str, "%d", mqBss_1E4->score[player1]);
        mqFn_1E64(0, (u32)str, 2);
        mqFn_1BAC(0x1C0016, 1, 0);
        mqFn_1DF0();
        fn_1_A3B4(0, 1, 8.0f, HU3D_MOTATTR_LOOP);
    } else {
        mqFn_1CD0(3);
        fn_1_A4CC(1, 8.0f, HU3D_MOTATTR_LOOP);
        mqFn_1E64(3, mqData_A0[mqBss_1E4->charNo[player1]], 0);
        mqFn_1E64(3, mqData_A0[mqBss_1E4->charNo[player2]], 1);
        sprintf(str, "%d", mqBss_1E4->score[player1]);
        mqFn_1E64(3, (u32)str, 2);
        mqFn_1BAC(0x1C0042, 1, 3);
        mqFn_1DF0();
        fn_1_A4CC(0, 8.0f, HU3D_MOTATTR_LOOP);
    }
    mqFn_1C80();
}

void fn_1_15424(s32 player1, s32 player2, s32 player3)
{
    char str[20];

    if (mqBss_1E4->unk50 == 0) {
        mqFn_1CD0(0);
        fn_1_A3B4(0, 1, 8.0f, HU3D_MOTATTR_LOOP);
        mqFn_1E64(0, mqData_A0[mqBss_1E4->charNo[player1]], 0);
        mqFn_1E64(0, mqData_A0[mqBss_1E4->charNo[player2]], 1);
        mqFn_1E64(0, mqData_A0[mqBss_1E4->charNo[player3]], 2);
        sprintf(str, "%d", mqBss_1E4->score[player1]);
        mqFn_1E64(0, (u32)str, 3);
        mqFn_1BAC(0x1C0017, 1, 0);
        mqFn_1DF0();
        fn_1_A3B4(0, 0, 8.0f, HU3D_MOTATTR_LOOP);
    } else {
        mqFn_1CD0(3);
        fn_1_A4CC(1, 8.0f, HU3D_MOTATTR_LOOP);
        mqFn_1E64(3, mqData_A0[mqBss_1E4->charNo[player1]], 0);
        mqFn_1E64(3, mqData_A0[mqBss_1E4->charNo[player2]], 1);
        mqFn_1E64(3, mqData_A0[mqBss_1E4->charNo[player3]], 2);
        sprintf(str, "%d", mqBss_1E4->score[player1]);
        mqFn_1E64(3, (u32)str, 3);
        mqFn_1BAC(0x1C0043, 1, 3);
        mqFn_1DF0();
        fn_1_A4CC(0, 8.0f, HU3D_MOTATTR_LOOP);
    }
    mqFn_1C80();
}

/* The hosts' lines, the camera switch, the particles, the colour fade, the tutorial and the last words */

void fn_1_15AB0(s32 playerNo)
{
    char str[16];

    if (mqBss_1E4->unk50 == 0) {
        mqFn_1CD0(0);
        fn_1_A3B4(0, 1, 8.0f, HU3D_MOTATTR_LOOP);
        sprintf(str, "%d", mqBss_1E4->score[playerNo]);
        mqFn_1E64(0, (u32)str, 0);
        mqFn_1BAC(0x1C0018, 1, 0);
        mqFn_1DF0();
        fn_1_A3B4(0, 0, 8.0f, HU3D_MOTATTR_LOOP);
    } else {
        mqFn_1CD0(3);
        fn_1_A4CC(1, 8.0f, HU3D_MOTATTR_LOOP);
        mqFn_1BAC(0x1C0044, 1, 3);
        mqFn_1DF0();
        fn_1_A4CC(0, 8.0f, HU3D_MOTATTR_LOOP);
    }
    mqFn_1C80();
}

void fn_1_15EF8(void)
{
    if (mqBss_1E4->unk50 == 0) {
        mqFn_1CD0(1);
        mqFn_1BAC(0x1C0034, 1, 1);
        mqFn_1DF0();
    } else {
        mqFn_1CD0(3);
        mqFn_1BAC(0x1C0069, 1, 3);
        mqFn_1DF0();
    }
    mqFn_1C80();
}

void fn_1_1614C(void)
{
    if (mqBss_1E4->unk50 == 0) {
        mqFn_1CD0(2);
        fn_1_A3B4(0, 1, 8.0f, HU3D_MOTATTR_LOOP);
        fn_1_A3B4(1, 1, 8.0f, HU3D_MOTATTR_LOOP);
        mqFn_1BAC(0x1C001E, 1, 2);
        mqFn_1DF0();
        HuPrcSleep(120);
        fn_1_A3B4(0, 0, 8.0f, HU3D_MOTATTR_LOOP);
        fn_1_A3B4(1, 0, 8.0f, HU3D_MOTATTR_LOOP);
    } else {
        mqFn_1CD0(3);
        fn_1_A4CC(1, 8.0f, HU3D_MOTATTR_LOOP);
        mqFn_1BAC(0x1C0056, 1, 3);
        mqFn_1DF0();
        HuPrcSleep(120);
        fn_1_A4CC(0, 8.0f, HU3D_MOTATTR_LOOP);
    }
    mqFn_1C80();
}

void fn_1_16620(void)
{
    if (mqBss_1E4->unk50 == 0) {
        mqFn_1CD0(1);
        fn_1_A3B4(1, 1, 8.0f, HU3D_MOTATTR_LOOP);
        mqFn_1BAC(0x1C001F, 1, 1);
        mqFn_1DF0();
        HuPrcSleep(120);
        fn_1_A3B4(1, 0, 8.0f, HU3D_MOTATTR_LOOP);
    } else {
        mqFn_1CD0(3);
        fn_1_A4CC(1, 8.0f, HU3D_MOTATTR_LOOP);
        mqFn_1BAC(0x1C0057, 1, 3);
        mqFn_1DF0();
        HuPrcSleep(120);
        fn_1_A4CC(0, 8.0f, HU3D_MOTATTR_LOOP);
    }
    mqFn_1C80();
}

void fn_1_16A24(void)
{
    s16 score;

    score = fn_1_16E30();
    if (mqBss_1E4->unk50 == 0) {
        mqFn_1CD0(0);
        fn_1_A3B4(0, 1, 8.0f, HU3D_MOTATTR_LOOP);
        mqFn_1BAC(0x1C0020, 1, 0);
        mqFn_1DF0();
        HuPrcSleep(120);
        fn_1_A3B4(0, 0, 8.0f, HU3D_MOTATTR_LOOP);
    } else {
        mqFn_1CD0(3);
        fn_1_A4CC(1, 8.0f, HU3D_MOTATTR_LOOP);
        mqFn_1BAC(0x1C0058, 1, 3);
        mqFn_1DF0();
        HuPrcSleep(120);
        fn_1_A4CC(0, 8.0f, HU3D_MOTATTR_LOOP);
    }
    mqFn_1C80();
}

s16 fn_1_16E30(void)
{
    s16 score;
    s16 i;

    score = 0;
    for (i = 0; i < 4; i++) {
        if (mqBss_1E4->playerF[i] != 0 && mqBss_1E4->score[i] > 0) {
            score = mqBss_1E4->score[i];
        }
    }
    return score;
}

void fn_1_16ECC(s32 playerNo)
{
    char str[32];

    if (mqBss_1E4->unk50 == 0) {
        mqFn_1CD0(1);
        sprintf(str, "%d", mqBss_1E4->score[playerNo]);
        mqFn_1E64(1, (u32)str, 0);
        mqFn_1BAC(0x1C0021, 1, 1);
        mqFn_1DF0();
    } else {
        mqFn_1CD0(3);
        sprintf(str, "%d", mqBss_1E4->score[playerNo]);
        mqFn_1E64(3, (u32)str, 0);
        mqFn_1BAC(0x1C0059, 1, 3);
        mqFn_1DF0();
    }
    HuPrcSleep(120);
    mqFn_1C80();
}

void fn_1_171CC(s32 playerNo1, s32 playerNo2, s32 playerNo3, s32 playerNo4)
{
    if (mqBss_1E4->unk50 == 0) {
        mqFn_1CD0(2);
        mqFn_1E64(2, mqData_A0[mqBss_1E4->charNo[playerNo1]], 0);
        mqFn_1BAC(0x1C0022, 1, 2);
    } else {
        mqFn_1CD0(3);
        mqFn_1E64(3, mqData_A0[mqBss_1E4->charNo[playerNo1]], 0);
        mqFn_1BAC(0x1C005A, 1, 3);
    }
    mqFn_1DF0();
}

void fn_1_1745C(s32 playerNo1, s32 playerNo2, s32 playerNo3, s32 playerNo4)
{
    if (mqBss_1E4->unk50 == 0) {
        mqFn_1CD0(2);
        mqFn_1E64(2, mqData_A0[mqBss_1E4->charNo[playerNo1]], 0);
        mqFn_1E64(2, mqData_A0[mqBss_1E4->charNo[playerNo2]], 1);
        mqFn_1BAC(0x1C0023, 1, 2);
    } else {
        mqFn_1CD0(3);
        mqFn_1E64(3, mqData_A0[mqBss_1E4->charNo[playerNo1]], 0);
        mqFn_1E64(3, mqData_A0[mqBss_1E4->charNo[playerNo2]], 1);
        mqFn_1BAC(0x1C005B, 1, 3);
    }
    mqFn_1DF0();
}

void fn_1_1778C(s32 playerNo1, s32 playerNo2, s32 playerNo3, s32 playerNo4)
{
    if (mqBss_1E4->unk50 == 0) {
        mqFn_1CD0(2);
        mqFn_1E64(2, mqData_A0[mqBss_1E4->charNo[playerNo1]], 0);
        mqFn_1E64(2, mqData_A0[mqBss_1E4->charNo[playerNo2]], 1);
        mqFn_1E64(2, mqData_A0[mqBss_1E4->charNo[playerNo3]], 2);
        mqFn_1BAC(0x1C0024, 1, 2);
    } else {
        mqFn_1CD0(3);
        mqFn_1E64(3, mqData_A0[mqBss_1E4->charNo[playerNo1]], 0);
        mqFn_1E64(3, mqData_A0[mqBss_1E4->charNo[playerNo2]], 1);
        mqFn_1E64(3, mqData_A0[mqBss_1E4->charNo[playerNo3]], 2);
        mqFn_1BAC(0x1C005C, 1, 3);
    }
    mqFn_1DF0();
}

void fn_1_17B6C(void)
{
    if (mqBss_1E4->unk50 == 0) {
        mqFn_1CD0(2);
        mqFn_1BAC(0x1C0025, 1, 2);
    } else {
        mqFn_1CD0(3);
        mqFn_1BAC(0x1C005D, 1, 3);
    }
    mqFn_1DF0();
}

void fn_1_17D68(void)
{
    if (mqBss_1E4->unk50 == 0) {
        mqFn_1CD0(0);
        mqFn_1BAC(0x1C0026, 1, 0);
    } else {
        mqFn_1CD0(3);
        mqFn_1BAC(0x1C005E, 1, 3);
    }
    mqFn_1DF0();
}

void fn_1_17F64(void)
{
    if (mqBss_1E4->unk50 == 0) {
        mqFn_1CD0(2);
        mqFn_1BAC(0x1C0027, 1, 2);
    } else {
        mqFn_1CD0(3);
        mqFn_1BAC(0x1C005F, 1, 3);
    }
    mqFn_1DF0();
    HuPrcSleep(120);
}

void fn_1_18168(void)
{
    s32 i;

    if (mqBss_1E4->unk50 == 0) {
        mqFn_1CD0(1);
        mqFn_1BAC(0x1C0035, 1, 1);
        mqFn_1DF0();
        mqFn_1CD0(2);
        mqFn_1BAC(0x1C0036, 1, 2);
        mqFn_1DF0();
        for (i = 0; i < 4; i++) {
            if (mqBss_1E4->playerF[i] != 0) {
                fn_1_A678(i, 2, 8.0f, 0);
            }
        }
    } else {
        mqFn_1CD0(3);
        mqFn_1BAC(0x1C0071, 1, 3);
        mqFn_1DF0();
        HuPrcSleep(120);
        for (i = 0; i < 4; i++) {
            if (mqBss_1E4->playerF[i] != 0) {
                Hu3DModelAttrReset(lbl_1_bss_1F0[i], HU3D_ATTR_DISPOFF);
                HuAudFXPlay(1290);
                fn_1_A678(i, 3, 8.0f, 0);
            }
        }
        HuPrcSleep(93);
        for (i = 0; i < 4; i++) {
            if (mqBss_1E4->playerF[i] != 0) {
                Hu3DModelAttrSet(lbl_1_bss_1F0[i], HU3D_ATTR_DISPOFF);
                fn_1_A678(i, 6, 8.0f, HU3D_MOTATTR_LOOP);
            }
        }
    }
}

void fn_1_186E8(void)
{
    mqFn_1CD0(3);
    mqFn_1BAC(0x1C006D, 1, 3);
    mqFn_1DF0();
}

void fn_1_18800(void)
{
    s32 playerNo[4];
    u32 name[4];
    s32 rank;
    s32 i;
    s32 num;
    s32 playerNum;
    u32 mess;

    rank = fn_1_6478();
    for (i = 0, num = 0; i < 4; i++) {
        if (mqBss_1E4->playerF[i] != 0 && mqBss_1E4->rank[i] == rank) {
            playerNo[num] = i;
            name[num] = mqData_A0[mqBss_1E4->charNo[i]];
            num++;
        }
    }
    playerNum = num;
    if (playerNum == 1) {
        mess = 0x1C006E;
        mqFn_1E64(3, name[0], 0);
    } else if (playerNum == 2) {
        mess = 0x1C006F;
        mqFn_1E64(3, name[0], 0);
        mqFn_1E64(3, name[1], 1);
    } else if (playerNum == 3) {
        mess = 0x1C0070;
        mqFn_1E64(3, name[0], 0);
        mqFn_1E64(3, name[1], 1);
        mqFn_1E64(3, name[2], 2);
    }
    mqFn_1CD0(3);
    mqFn_1BAC(mess, 1, 3);
    mqFn_1DF0();
}

void fn_1_18B50(void)
{
    mqFn_1CD0(3);
    mqFn_1BAC(0x1D0009, 1, 3);
    mqFn_1DF0();
}

void fn_1_18C68(void)
{
    mqFn_1CD0(3);
    mqFn_1BAC(0x1C0066, 1, 3);
    mqFn_1DF0();
}

void fn_1_18D80(void)
{
    mqFn_1CD0(3);
    mqFn_1BAC(0x1C0072, 1, 3);
    mqFn_1DF0();
}

void fn_1_18E98(s32 charNo)
{
    mqFn_1CD0(3);
    mqFn_1E64(3, mqData_A0[charNo], 0);
    mqFn_1BAC(0x1D0015, 1, 3);
    mqFn_1DF0();
}

void fn_1_18FEC(s32 charNo)
{
    mqFn_1CD0(3);
    mqFn_1E64(3, mqData_A0[charNo], 0);
    mqFn_1BAC(0x1D0016, 1, 3);
    mqFn_1DF0();
}

void fn_1_19140(s32 charNo)
{
    mqFn_1CD0(3);
    mqFn_1E64(3, mqData_A0[charNo], 0);
    mqFn_1BAC(0x1D000A, 1, 3);
    mqFn_1DF0();
}

void fn_1_19294(s32 playerNo)
{
    mqFn_1CD0(3);
    mqFn_1BAC(0x1D0017, 1, 3);
    mqFn_1DF0();
    HuPrcSleep(120);
    mqFn_1BAC(0x1D001D, 1, 3);
    mqFn_1DF0();
    HuPrcSleep(120);
    mqFn_1BAC(0x1D001E, 1, 3);
    mqFn_1DF0();
    HuPrcSleep(120);
    mqFn_1BAC(0x1D001F, 1, 3);
    mqFn_1DF0();
    HuPrcSleep(120);
    mqFn_1E64(3, mqData_A0[mqBss_1E4->charNo[playerNo]], 0);
    mqFn_1BAC(0x1D0019, 1, 3);
    mqFn_1DF0();
}

void fn_1_1959C(void)
{
    mqFn_1CD0(3);
    mqFn_1BAC(0x1D0020, 1, 3);
    mqFn_1DF0();
    HuPrcSleep(120);
}

/* Asks the player to name an opponent; returns the choice */
s16 fn_1_196BC(s32 playerNo)
{
    s32 i;
    s32 num;
    s32 playerNum;
    u8 mask;
    s16 choice;

    mask = 0;
    playerNum = mqBss_1E4->playerNum;
    for (i = 0; i < 4; i++) {
        lbl_1_bss_9C[i] = -1;
        lbl_1_bss_90[i] = -1;
    }
    for (i = 0, num = 0; i < 4; i++) {
        if (i != playerNo && mqBss_1E4->playerF[i] != 0) {
            lbl_1_bss_9C[num] = i;
            lbl_1_bss_90[num] = mqBss_1E4->charNo[i];
            mask |= 1 << i;
            num++;
        }
    }
    mqFn_1CD0(3);
    if (playerNum == 2) {
        mqFn_1E64(3, mqData_A0[lbl_1_bss_90[0]], 0);
        mqFn_1BAC(0x1D001A, 1, 3);
    } else if (playerNum == 3) {
        mqFn_1E64(3, mqData_A0[lbl_1_bss_90[0]], 0);
        mqFn_1E64(3, mqData_A0[lbl_1_bss_90[1]], 1);
        mqFn_1BAC(0x1D001B, 1, 3);
    } else if (playerNum == 4) {
        mqFn_1E64(3, mqData_A0[lbl_1_bss_90[0]], 0);
        mqFn_1E64(3, mqData_A0[lbl_1_bss_90[1]], 1);
        mqFn_1E64(3, mqData_A0[lbl_1_bss_90[2]], 2);
        mqFn_1BAC(0x1D001C, 1, 3);
    }
    mqFn_1DF0();
    HuWinDisablePlayerSet(mqBss_8C, mask);
    choice = mqFn_1E30(-1);
    mqFn_12A4();
    return choice;
}

void fn_1_19C84(s32 playerNo)
{
    mqFn_1E64(3, mqData_A0[mqBss_1E4->charNo[playerNo]], 0);
    mqFn_1BAC(0x1D000A, 1, 3);
    mqFn_1DF0();
}

void fn_1_19D5C(void)
{
    Hu3DMotionSet(lbl_1_bss_23E, lbl_1_bss_1DC);
    Hu3DModelAttrReset(lbl_1_bss_23E, HU3D_MOTATTR_PAUSE);
    HuPrcSleep(frandmod(10) + 5);
    Hu3DModelAttrSet(lbl_1_bss_23E, HU3D_MOTATTR_PAUSE);
}

/* Switches the picture on the screen and the camera that is drawn: 0 the stage, 1 the panels */
void fn_1_19DD4(s32 no, s32 firstF, s32 flashF)
{
    switch (no) {
        case 0:
            if (firstF == 0) {
                Hu3DAnimKill(lbl_1_bss_242);
                Hu3DCameraLayerHookReset(4, 0);
            }
            lbl_1_bss_242 = Hu3DAnimCreate(lbl_1_bss_30, lbl_1_bss_23E, "vq_test");
            Hu3DCameraLayerHookSet(4, 0, fn_1_3FE4);
            fn_1_1A210();
            if (flashF != 0) {
                Hu3DModelAttrReset(lbl_1_bss_24C, HU3D_ATTR_DISPOFF);
                HuPrcSleep(10);
                Hu3DModelAttrSet(lbl_1_bss_24C, HU3D_ATTR_DISPOFF);
            }
            fn_1_1A270();
            Hu3DCameraPerspectiveSet(1, 20.0f, 10.0f, 20000.0f, 1.2f);
            Hu3DCameraViewportSet(1, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
            Hu3DCameraScissorSet(1, 0, 0, 640, 480);
            Hu3DCameraPerspectiveSet(2, 20.0f, 10.0f, 20000.0f, 1.2f);
            Hu3DCameraViewportSet(2, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
            Hu3DCameraScissorSet(2, 0, 0, 0, 0);
            break;
        case 1:
            if (firstF == 0) {
                Hu3DAnimKill(lbl_1_bss_240);
                Hu3DCameraLayerHookReset(4, 0);
            }
            lbl_1_bss_240 = Hu3DAnimCreate(lbl_1_bss_34, lbl_1_bss_23E, "vq_test");
            Hu3DCameraLayerHookSet(4, 0, fn_1_4030);
            Hu3DCameraPerspectiveSet(1, 20.0f, 10.0f, 20000.0f, 1.2f);
            Hu3DCameraViewportSet(1, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
            Hu3DCameraScissorSet(1, 0, 0, 0, 0);
            Hu3DCameraPerspectiveSet(2, 20.0f, 10.0f, 20000.0f, 1.2f);
            Hu3DCameraViewportSet(2, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
            Hu3DCameraScissorSet(2, 0, 0, 640, 480);
            fn_1_1A210();
            if (flashF != 0) {
                Hu3DModelAttrReset(lbl_1_bss_24C, HU3D_ATTR_DISPOFF);
                HuPrcSleep(10);
                Hu3DModelAttrSet(lbl_1_bss_24C, HU3D_ATTR_DISPOFF);
            }
            fn_1_1A270();
            break;
    }
    lbl_1_bss_B2 = no;
}

void fn_1_1A210(void)
{
    if (mqBss_1E4->unk50 != 0) {
        Hu3DModelAttrSet(lbl_1_bss_252, HU3D_ATTR_DISPOFF);
    } else {
        Hu3DModelAttrSet(lbl_1_bss_254, HU3D_ATTR_DISPOFF);
    }
}

void fn_1_1A270(void)
{
    if (mqBss_1E4->unk50 != 0) {
        Hu3DModelAttrReset(lbl_1_bss_252, HU3D_ATTR_DISPOFF);
    } else {
        Hu3DModelAttrReset(lbl_1_bss_254, HU3D_ATTR_DISPOFF);
    }
}

/* Creates the two spark particles; has no return value in retail either */
s32 fn_1_1A2D0(s16 cameraBit, s32 backF)
{
    HU3D_MODELID mdlId;
    HU3D_PARTICLE *particleP;
    s32 i;

    lbl_1_bss_AC = Hu3DParticleCreate(lbl_1_bss_58, 100);
    mdlId = lbl_1_bss_AC;
    particleP = Hu3DData[mdlId].hookData;
    Hu3DParticleBlendModeSet(mdlId, HU3D_PARTICLE_BLEND_ADDCOL);
    Hu3DModelLayerSet(mdlId, 6);
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DParticleAttrSet(mdlId, 100);
    if (backF == 0) {
        Hu3DParticleHookSet(mdlId, fn_1_1A968);
    } else {
        Hu3DParticleHookSet(mdlId, fn_1_1AC20);
    }
    for (i = 0; i < particleP->maxCnt; i++) {
        memset(&particleP->data[i], 0, sizeof(HU3D_PARTICLE_DATA));
        particleP->data[i].time = -1;
        particleP->data[i].cameraBit = cameraBit;
    }
    lbl_1_bss_AA = Hu3DParticleCreate(lbl_1_bss_54, 100);
    mdlId = lbl_1_bss_AA;
    particleP = Hu3DData[mdlId].hookData;
    Hu3DParticleBlendModeSet(mdlId, HU3D_PARTICLE_BLEND_ADDCOL);
    Hu3DModelLayerSet(mdlId, 6);
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DParticleAttrSet(mdlId, 100);
    Hu3DParticleHookSet(mdlId, fn_1_1A968);
    for (i = 0; i < particleP->maxCnt; i++) {
        memset(&particleP->data[i], 0, sizeof(HU3D_PARTICLE_DATA));
        particleP->data[i].time = -1;
        particleP->data[i].cameraBit = 4;
    }
}

/* Has no return value in retail either */
s32 fn_1_1A524(s16 cameraBit, s32 backF, s32 no)
{
    HU3D_PARTICLE *particleP;
    s32 i;

    if (no == 0) {
        lbl_1_bss_A8 = Hu3DParticleCreate(lbl_1_bss_58, 100);
        Hu3DParticleBlendModeSet(lbl_1_bss_A8, HU3D_PARTICLE_BLEND_ADDCOL);
    } else {
        lbl_1_bss_A8 = Hu3DParticleCreate(lbl_1_bss_54, 100);
        Hu3DParticleBlendModeSet(lbl_1_bss_A8, HU3D_PARTICLE_BLEND_ADDCOL);
    }
    particleP = Hu3DData[lbl_1_bss_A8].hookData;
    Hu3DModelLayerSet(lbl_1_bss_A8, 6);
    Hu3DModelPosSet(lbl_1_bss_A8, 0.0f, 0.0f, 0.0f);
    Hu3DParticleAttrSet(lbl_1_bss_A8, 100);
    if (backF == 0) {
        Hu3DParticleHookSet(lbl_1_bss_A8, fn_1_1A968);
    } else {
        Hu3DParticleHookSet(lbl_1_bss_A8, fn_1_1AC20);
    }
    for (i = 0; i < particleP->maxCnt; i++) {
        memset(&particleP->data[i], 0, sizeof(HU3D_PARTICLE_DATA));
        particleP->data[i].time = -1;
        particleP->data[i].cameraBit = cameraBit;
    }
}

void fn_1_1A6E8(void)
{
    Hu3DModelKill(lbl_1_bss_AC);
    Hu3DModelKill(lbl_1_bss_AA);
}

void fn_1_1A724(float x, float y, float z, s32 no, float rotY)
{
    HU3D_PARTICLE_DATA *data;
    HU3D_MODELID mdlId;
    HU3D_PARTICLE *particleP;
    s32 i;
    HuVecF pos;

    if (no == 0) {
        mdlId = lbl_1_bss_AC;
    } else {
        mdlId = lbl_1_bss_AA;
    }
    Hu3DModelRotSet(mdlId, 0.0f, rotY, 0.0f);
    Hu3DModelPosSet(mdlId, x, y, z);
    particleP = Hu3DData[mdlId].hookData;
    data = particleP->data;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    for (i = 0; i < particleP->maxCnt; i++, data++) {
        if (data->time < 0) {
            data->time = 0;
        }
    }
}

void fn_1_1A854(float x, float y, float z, float rotY)
{
    HU3D_PARTICLE *particleP;
    HU3D_PARTICLE_DATA *data;
    s32 i;
    HuVecF pos;

    Hu3DModelRotSet(lbl_1_bss_A8, 0.0f, rotY, 0.0f);
    Hu3DModelPosSet(lbl_1_bss_A8, x, y, z);
    particleP = Hu3DData[lbl_1_bss_A8].hookData;
    data = particleP->data;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    for (i = 0; i < particleP->maxCnt; i++, data++) {
        if (data->time < 0) {
            data->time = 0;
        }
    }
}

/* The sparks fly outwards */
void fn_1_1A968(HU3D_MODEL *modelP, HU3D_PARTICLE *particleP, Mtx mtx)
{
    HU3D_PARTICLE_DATA *data;
    s32 i;
    s32 alpha;
    float angle;
    float speed;
    s32 colorNo;

    data = particleP->data;
    for (i = 0; i < particleP->maxCnt; i++, data++) {
        if (data->time == 0) {
            angle = 2.0f * frandf();
            speed = frandf();
            colorNo = rand8() % 14;
            data->time++;
            data->parManId = rand8() % 32;
            data->vel.x = 3.0 * (speed * sin(M_PI * angle));
            data->vel.y = 3.0 * (speed * cos(M_PI * angle));
            data->vel.z = 0.0f;
            data->pos.x += 20.0 * (speed * sin(M_PI * angle));
            data->pos.y += 20.0 * (speed * cos(M_PI * angle));
            data->color.r = 255;
            data->color.g = 255;
            data->color.b = 255;
            data->color.a = 255;
            data->scale = rand8() % 20;
        }
        if (data->time == 1) {
            alpha = data->color.a - 10;
            data->pos.y += data->vel.y;
            data->parManId++;
            data->pos.x += data->vel.x;
            if (alpha <= 0) {
                alpha = 0;
                data->scale = 0.0f;
                data->time = -1;
            }
            data->color.a = alpha;
        }
    }
}

/* The sparks fly inwards */
void fn_1_1AC20(HU3D_MODEL *modelP, HU3D_PARTICLE *particleP, Mtx mtx)
{
    HU3D_PARTICLE_DATA *data;
    s32 i;
    s32 alpha;
    float angle;
    float speed;
    s32 colorNo;

    data = particleP->data;
    for (i = 0; i < particleP->maxCnt; i++, data++) {
        if (data->time == 0) {
            angle = 2.0f * frandf();
            speed = frandf();
            colorNo = rand8() % 14;
            data->time++;
            data->parManId = rand8() % 32;
            data->vel.x = 3.0 * (speed * sin(M_PI * angle));
            data->vel.y = 3.0 * (speed * cos(M_PI * angle));
            data->vel.z = 0.0f;
            data->pos.x += 80.0 * (speed * sin(M_PI * angle));
            data->pos.y += 80.0 * (speed * cos(M_PI * angle));
            data->color.r = 255;
            data->color.g = 255;
            data->color.b = 255;
            data->color.a = 255;
            data->scale = rand8() % 20;
        }
        if (data->time == 1) {
            alpha = data->color.a - 8;
            data->pos.y -= data->vel.y;
            data->parManId++;
            data->pos.x -= data->vel.x;
            if (alpha <= 0) {
                alpha = 0;
                data->scale = 0.0f;
                data->time = -1;
            }
            data->color.a = alpha;
        }
    }
}

GXColor lbl_1_data_DF7 = { 255, 255, 255, 255 };

/* Fades the colour out */
void fn_1_1AED8(s16 time)
{
    QUIZ_FADE *fade;
    float timeF;

    if (lbl_1_bss_28) {
        if (time <= 0) {
            time = 1;
        }
        fade = omObjGetWork(lbl_1_bss_28, QUIZ_FADE);
        fade->timeMax = time;
        OSs16tof32(&time, &timeF);
        fade->speed = (float)-fade->color.a / timeF;
        fade->stopF = 0;
        fade->time = fade->timeMax;
    }
}

/* Fades the display to black up to an alpha */
void fn_1_1AFC4(s16 time, u8 alpha)
{
    QUIZ_FADE *fade;

    if (lbl_1_bss_28) {
        fade = omObjGetWork(lbl_1_bss_28, QUIZ_FADE);
        fade->killF = 1;
        while (lbl_1_bss_28) {
            HuPrcVSleep();
        }
    }
    lbl_1_bss_28 = omAddObjEx(lbl_1_bss_288, 101, 0, 0, OM_GRP_NONE, fn_1_1B28C);
    omSetStatBit(lbl_1_bss_28, OM_STAT_SPRPAUSE | OM_STAT_NOPAUSE);
    if (time <= 0) {
        time = 1;
    }
    fade = omObjGetWork(lbl_1_bss_28, QUIZ_FADE);
    fade->killF = 0;
    fade->stopF = 0;
    fade->color.r = 0;
    fade->color.g = 0;
    fade->color.b = 0;
    fade->color.a = 0;
    fade->alphaMax = alpha;
    fade->speed = (float)(alpha - fade->color.a) / (float)time;
    fade->time = time;
    fade->timeMax = time;
    fade->mdlId = Hu3DHookFuncCreate(fn_1_1B3EC);
    Hu3DModelCameraSet(fade->mdlId, HU3D_CAM2);
    Hu3DModelLayerSet(fade->mdlId, 1);
}

/* Whether the fade has reached its end */
s32 fn_1_1B18C(void)
{
    QUIZ_FADE *fade;

    if (!lbl_1_bss_28) {
        return TRUE;
    } else {
        fade = omObjGetWork(lbl_1_bss_28, QUIZ_FADE);
        return (fade->stopF != 0) ? TRUE : FALSE;
    }
}

void fn_1_1B1F8(u16 cameraBit)
{
    QUIZ_FADE *fade;

    if (lbl_1_bss_28) {
        fade = omObjGetWork(lbl_1_bss_28, QUIZ_FADE);
        Hu3DModelCameraSet(fade->mdlId, cameraBit);
    }
}

s32 fn_1_1B250(void)
{
    return (lbl_1_bss_28 != NULL) ? FALSE : TRUE;
}

void fn_1_1B28C(OMOBJ *obj)
{
    QUIZ_FADE *fade;
    float alpha;

    fade = omObjGetWork(obj, QUIZ_FADE);
    if (fade->killF != 0) {
        if (fade->mdlId != HU3D_MODELID_NONE) {
            Hu3DModelKill(fade->mdlId);
        }
        lbl_1_bss_28 = NULL;
        omDelObjEx(HuPrcCurrentGet(), obj);
    } else if (fade->stopF == 0) {
        OSu8tof32(&fade->color.a, &alpha);
        alpha += fade->speed;
        OSf32tou8(&alpha, &fade->color.a);
        if (fade->time > 0) {
            fade->time--;
        } else if (fade->speed > 0.0f) {
            fade->stopF = 1;
            fade->color.a = fade->alphaMax;
        } else {
            fade->killF = 1;
        }
    }
}

void fn_1_1B3EC(HU3D_MODEL *modelP, Mtx *mtx)
{
    QUIZ_FADE *fade;
    float left;
    float right;
    float top;
    float bottom;
    Mtx44 proj;
    Mtx modelView;

    if (lbl_1_bss_28) {
        fade = omObjGetWork(lbl_1_bss_28, QUIZ_FADE);
        left = 0.0f;
        right = 640.0f;
        top = 0.0f;
        bottom = 480.0f;
        C_MTXOrtho(proj, top, bottom, left, right, 0.0f, 10.0f);
        GXSetProjection(proj, GX_ORTHOGRAPHIC);
        PSMTXIdentity(modelView);
        GXLoadPosMtxImm(modelView, GX_PNMTX0);
        GXSetCurrentMtx(GX_PNMTX0);
        GXSetViewport(0.0f, 0.0f, right, 1.0f + bottom, 0.0f, 1.0f);
        GXSetScissor(0, 0, right, 1.0f + bottom);
        GXClearVtxDesc();
        GXSetChanMatColor(GX_COLOR0A0, fade->color);
        GXSetNumChans(1);
        GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_REG, 0, GX_DF_NONE, GX_AF_NONE);
        GXSetChanCtrl(GX_COLOR1A1, GX_FALSE, GX_SRC_REG, GX_SRC_REG, 0, GX_DF_NONE, GX_AF_NONE);
        GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
        GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
        GXSetNumTexGens(0);
        GXSetNumTevStages(1);
        GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XY, GX_U16, 0);
        GXSetZMode(GX_TRUE, GX_ALWAYS, GX_FALSE);
        GXSetAlphaUpdate(GX_FALSE);
        GXSetColorUpdate(GX_TRUE);
        GXSetAlphaCompare(GX_GEQUAL, 1, GX_AOP_AND, GX_GEQUAL, 1);
        GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
        GXBegin(GX_QUADS, GX_VTXFMT0, 4);
        GXPosition2u16(left, top);
        GXPosition2u16(right, top);
        GXPosition2u16(right, bottom);
        GXPosition2u16(left, bottom);
        GXSetChanMatColor(GX_COLOR0A0, lbl_1_data_DF7);
    }
}

/* The tutorial: the places the pointer points at */
HuVec2f lbl_1_data_DFC[5] = { { 252.0f, 99.0f }, { 252.0f, 144.0f }, { 252.0f, 189.0f }, { 252.0f, 234.0f }, { 252.0f, 279.0f } };
HuVec2f lbl_1_data_E24[5] = { { 279.0f, 108.0f }, { 330.0f, 108.0f }, { 379.0f, 108.0f }, { 428.0f, 108.0f }, { 477.0f, 108.0f } };
HuVec2f lbl_1_data_E4C[3] = { { 327.0f, 97.0f }, { 372.0f, 97.0f }, { 327.0f, 142.0f } };

/* The pointer: swings up, down or to the upper right */
void fn_1_1B7B4(void)
{
    float angle;
    float ofs;

    angle = 0.0f;
    while (1) {
        HuPrcVSleep();
        ofs = 5.0 * sin(M_PI * angle / 180.0);
        if (lbl_1_bss_30C == 0) {
            HuSprBankSet(lbl_1_bss_310, 0, 0);
            HuSprPosSet(lbl_1_bss_310, 0, lbl_1_bss_304.x, lbl_1_bss_304.y - ofs);
        } else if (lbl_1_bss_30C == 1) {
            HuSprBankSet(lbl_1_bss_310, 0, 1);
            HuSprPosSet(lbl_1_bss_310, 0, lbl_1_bss_304.x, lbl_1_bss_304.y + ofs);
        } else if (lbl_1_bss_30C == 2) {
            HuSprBankSet(lbl_1_bss_310, 0, 2);
            HuSprPosSet(lbl_1_bss_310, 0, lbl_1_bss_304.x + ofs, lbl_1_bss_304.y - ofs);
        }
        angle += 18.0f;
    }
}

void fn_1_1B94C(void)
{
    s32 i;

    lbl_1_bss_30C = 0;
    for (i = 0; i < 5; i++) {
        lbl_1_bss_304.x = lbl_1_data_E24[i].x;
        lbl_1_bss_304.y = lbl_1_data_E24[i].y;
        HuPrcSleep(120);
    }
    HuPrcEnd();
    while (1) {
        HuPrcVSleep();
    }
}

/* The tutorial */
void fn_1_1B9D4(void)
{
    HuPrcChildCreate(fn_1_1BBD8, 100, 0x1000, 0, lbl_1_bss_288);
    mqFn_1FC0(7);
    fn_1_1DFDC();
    HuPrcChildCreate(fn_1_1BB18, 100, 0x1000, 0, lbl_1_bss_288);
    fn_1_A838(lbl_1_data_534, 90, HU3D_CAM2);
    fn_1_19DD4(0, 1, 1);
    fn_1_1D994();
    fn_1_1D580();
    fn_1_1CD58();
    fn_1_1CAE4();
    fn_1_1BE00();
}

/* The hosts step aside */
void fn_1_1BB18(void)
{
    HuVecF pos2;
    HuVecF pos1;
    float ofs;
    s32 i;

    Hu3DModelPosGet(lbl_1_bss_2A6[0], &pos1);
    Hu3DModelPosGet(lbl_1_bss_2A6[1], &pos2);
    ofs = 0.0f;
    for (i = 0; i < 60; i++) {
        HuPrcVSleep();
        ofs += 5.0f;
        Hu3DModelPosSet(lbl_1_bss_2A6[0], pos1.x - ofs, pos1.y, pos1.z);
        Hu3DModelPosSet(lbl_1_bss_2A6[1], pos2.x + ofs, pos2.y, pos2.z);
    }
    HuPrcEnd();
    while (1) {
        HuPrcVSleep();
    }
}

/* Start leaves the tutorial */
void fn_1_1BBD8(void)
{
    OMOVLHIS *his;

    his = omOvlHisGet(0);
    do {
        HuPrcVSleep();
    } while (!(HuPadBtnDown[0] & PAD_BUTTON_START));
    WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 20);
    fn_1_A790(0, 20);
    omOvlHisChg(0, 102, 2, his->stat);
    omOvlReturnEx(0, 1);
    HuPrcEnd();
    while (1) {
        HuPrcVSleep();
    }
}

/* Turns a panel over and shows another picture on it */
void fn_1_1BC74(s32 row, s32 col, s32 bank)
{
    float angle;
    s32 changeF;
    HU3D_MODELID mdlId;
    float ofs;

    changeF = FALSE;
    mdlId = lbl_1_bss_198[row][col];
    angle = 0.0f;
    while (1) {
        HuPrcVSleep();
        ofs = 360.0 * sin(M_PI * angle / 180.0);
        angle += 1.5f;
        Hu3DModelRotSet(lbl_1_bss_198[row][col], 0.0f, 180.0f + ofs, 0.0f);
        if (angle >= 45.0f && !changeF) {
            changeF = TRUE;
            fn_1_DD68(row, col, bank);
        }
        if (angle >= 90.0f) {
            break;
        }
    }
}

void fn_1_1BE00(void)
{
    mqFn_1CD0(1);
    fn_1_A3B4(1, 1, 8.0f, HU3D_MOTATTR_LOOP);
    mqFn_1BAC(0x1F001B, 1, 1);
    mqFn_1DF0();
    fn_1_A3B4(1, 0, 8.0f, HU3D_MOTATTR_LOOP);
    mqFn_1CD0(0);
    fn_1_A3B4(0, 1, 8.0f, HU3D_MOTATTR_LOOP);
    mqFn_1BAC(0x1F001C, 1, 0);
    mqFn_1DF0();
    fn_1_A3B4(0, 0, 8.0f, HU3D_MOTATTR_LOOP);
    mqFn_1CD0(1);
    fn_1_A3B4(1, 1, 8.0f, HU3D_MOTATTR_LOOP);
    mqFn_1BAC(0x1F001D, 1, 1);
    mqFn_1DF0();
}

void fn_1_1C300(s32 row, s32 col)
{
    mqFn_1CD0(1);
    mqFn_1BAC(0x1F0017, 1, 1);
    mqFn_1DF0();
    fn_1_1BC74(row, col, 1);
    mqFn_1CD0(0);
    mqFn_1BAC(0x1F0018, 1, 0);
    mqFn_1DF0();
    fn_1_1BC74(row, col, 2);
    mqFn_1CD0(1);
    mqFn_1BAC(0x1F0019, 1, 1);
    mqFn_1DF0();
    fn_1_1BC74(row, col, 3);
    mqFn_1CD0(0);
    mqFn_1BAC(0x1F001A, 1, 0);
    mqFn_1DF0();
}

void fn_1_1CAE4(void)
{
    HuSprAttrReset(lbl_1_bss_310, 0, HUSPR_ATTR_DISPOFF);
    lbl_1_bss_304.x = lbl_1_data_E4C[2].x;
    lbl_1_bss_304.y = lbl_1_data_E4C[2].y;
    mqFn_1CD0(0);
    fn_1_A3B4(0, 1, 8.0f, HU3D_MOTATTR_LOOP);
    mqFn_1BAC(0x1F0016, 1, 0);
    mqFn_1DF0();
    fn_1_A3B4(0, 0, 8.0f, HU3D_MOTATTR_LOOP);
    HuSprAttrSet(lbl_1_bss_310, 0, HUSPR_ATTR_DISPOFF);
    fn_1_CE28(0, 1, 0, 1);
    HuSprAttrSet(lbl_1_bss_310, 0, HUSPR_ATTR_DISPOFF);
}

void fn_1_1CD58(void)
{
    HuSprAttrReset(lbl_1_bss_310, 0, HUSPR_ATTR_DISPOFF);
    lbl_1_bss_30C = 2;
    lbl_1_bss_304.x = lbl_1_data_E4C[0].x;
    lbl_1_bss_304.y = lbl_1_data_E4C[0].y;
    mqFn_1CD0(0);
    fn_1_A3B4(0, 1, 8.0f, HU3D_MOTATTR_LOOP);
    mqFn_1BAC(0x1F0012, 1, 0);
    mqFn_1DF0();
    fn_1_A3B4(0, 0, 8.0f, HU3D_MOTATTR_LOOP);
    lbl_1_bss_304.x = lbl_1_data_E4C[1].x;
    lbl_1_bss_304.y = lbl_1_data_E4C[1].y;
    mqFn_1CD0(1);
    fn_1_A3B4(1, 1, 8.0f, HU3D_MOTATTR_LOOP);
    mqFn_1BAC(0x1F0013, 1, 1);
    mqFn_1DF0();
    fn_1_A3B4(1, 0, 8.0f, HU3D_MOTATTR_LOOP);
    lbl_1_bss_304.x = lbl_1_data_E4C[0].x;
    lbl_1_bss_304.y = lbl_1_data_E4C[0].y;
    mqFn_1CD0(0);
    fn_1_A3B4(0, 1, 8.0f, HU3D_MOTATTR_LOOP);
    mqFn_1BAC(0x1F0014, 1, 0);
    mqFn_1DF0();
    fn_1_A3B4(0, 0, 8.0f, HU3D_MOTATTR_LOOP);
    fn_1_CE28(0, 0, 8, 0);
    mqFn_1CD0(1);
    fn_1_A3B4(1, 1, 8.0f, HU3D_MOTATTR_LOOP);
    mqFn_1BAC(0x1F0015, 1, 1);
    mqFn_1DF0();
    fn_1_A3B4(1, 0, 8.0f, HU3D_MOTATTR_LOOP);
    HuSprAttrSet(lbl_1_bss_310, 0, HUSPR_ATTR_DISPOFF);
}

void fn_1_1D580(void)
{
    lbl_1_bss_70 = HuPrcChildCreate(fn_1_1B94C, 100, 0x1000, 0, lbl_1_bss_288);
    HuSprAttrReset(lbl_1_bss_310, 0, HUSPR_ATTR_DISPOFF);
    mqFn_1CD0(0);
    fn_1_A3B4(0, 1, 8.0f, HU3D_MOTATTR_LOOP);
    mqFn_1BAC(0x1F0010, 1, 0);
    mqFn_1DF0();
    fn_1_A3B4(0, 0, 8.0f, HU3D_MOTATTR_LOOP);
    mqFn_1CD0(1);
    fn_1_A3B4(1, 1, 8.0f, HU3D_MOTATTR_LOOP);
    mqFn_1BAC(0x1F0011, 1, 1);
    mqFn_1DF0();
    fn_1_A3B4(1, 0, 8.0f, HU3D_MOTATTR_LOOP);
    HuPrcKill(lbl_1_bss_70);
    HuSprAttrSet(lbl_1_bss_310, 0, HUSPR_ATTR_DISPOFF);
}

void fn_1_1D994(void)
{
    s32 i;

    mqFn_1CD0(0);
    fn_1_A3B4(0, 1, 8.0f, HU3D_MOTATTR_LOOP);
    mqFn_1BAC(0x1F000A, 1, 0);
    mqFn_1DF0();
    fn_1_A3B4(0, 0, 8.0f, HU3D_MOTATTR_LOOP);
    HuSprAttrReset(lbl_1_bss_310, 0, HUSPR_ATTR_DISPOFF);
    for (i = 0; i < 5;) {
        lbl_1_bss_304.x = lbl_1_data_DFC[i].x;
        lbl_1_bss_304.y = lbl_1_data_DFC[i].y;
        mqFn_1CD0(1);
        fn_1_A3B4(1, 1, 8.0f, HU3D_MOTATTR_LOOP);
        mqFn_1BAC(i + 0x1F000B, 1, 1);
        mqFn_1DF0();
        fn_1_A3B4(1, 0, 8.0f, HU3D_MOTATTR_LOOP);
        i++;
        if (i >= 5) {
            break;
        }
        lbl_1_bss_304.x = lbl_1_data_DFC[i].x;
        lbl_1_bss_304.y = lbl_1_data_DFC[i].y;
        mqFn_1CD0(0);
        fn_1_A3B4(0, 1, 8.0f, HU3D_MOTATTR_LOOP);
        mqFn_1BAC(i + 0x1F000B, 1, 0);
        mqFn_1DF0();
        fn_1_A3B4(0, 0, 8.0f, HU3D_MOTATTR_LOOP);
        i++;
        if (i >= 5) {
            break;
        }
    }
    HuSprAttrSet(lbl_1_bss_310, 0, HUSPR_ATTR_DISPOFF);
}

void fn_1_1DFDC(void)
{
    s32 i;

    for (i = 0; i < 10; i++) {
        mqFn_1CD0(0);
        fn_1_A3B4(0, 1, 8.0f, HU3D_MOTATTR_LOOP);
        mqFn_1BAC(i + 0x1F0000, 1, 0);
        mqFn_1DF0();
        fn_1_A3B4(0, 0, 8.0f, HU3D_MOTATTR_LOOP);
        i++;
        mqFn_1CD0(1);
        fn_1_A3B4(1, 1, 8.0f, HU3D_MOTATTR_LOOP);
        mqFn_1BAC(i + 0x1F0000, 1, 1);
        mqFn_1DF0();
        fn_1_A3B4(1, 0, 8.0f, HU3D_MOTATTR_LOOP);
    }
    fn_1_A3B4(1, 0, 8.0f, HU3D_MOTATTR_LOOP);
}

/* Shakes the camera */
void fn_1_1E3F8(u16 time, float power, float decay, float speed)
{
    lbl_1_bss_4C = time;
    lbl_1_bss_44 = power;
    lbl_1_bss_40 = decay;
    lbl_1_bss_38 = speed;
    lbl_1_bss_3C = 90.0f;
}

void fn_1_1E448(void)
{
    while (1) {
        HuPrcVSleep();
        lbl_1_bss_50 = 0.0f;
        if (lbl_1_bss_4C > 0) {
            lbl_1_bss_50 = lbl_1_bss_44 * sin(M_PI * lbl_1_bss_3C / 180.0);
            lbl_1_bss_3C += lbl_1_bss_38;
            lbl_1_bss_44 *= lbl_1_bss_40;
            lbl_1_bss_4C--;
            CenterM[2].y = lbl_1_data_5F8.center.y + lbl_1_bss_50;
        }
    }
}

/* The hosts' last words, by the result; has no return value in retail either */
s32 fn_1_1E56C(void)
{
    s32 i;
    s32 lowF;
    s32 diff;
    s32 num;
    s32 sorted[4];
    s32 charNo[4];
    s32 score[4];
    s32 order[4];

    for (i = 0; i < 4; i++) {
        sorted[i] = mqBss_1E4->score[i];
        order[i] = mqBss_1E4->score[i];
    }
    fn_1_A97C(sorted, 4);
    for (i = 0; i < 4; i++) {
        charNo[i] = mqBss_1E4->charNo[i];
        score[i] = mqBss_1E4->score[i];
    }
    fn_1_AA1C(order, charNo, score, 4);
    if (score[0] <= 19) {
        lowF = TRUE;
    } else {
        lowF = FALSE;
    }
    if (lowF) {
        if (fn_1_632C()) {
            fn_1_1EC38();
        } else {
            fn_1_1EE70();
        }
    } else if (fn_1_1EA90()) {
        fn_1_1FE98();
    } else {
        num = fn_1_1EAFC();
        switch (num) {
            case 1:
                diff = fn_1_1EB70();
                if (diff >= 150) {
                    fn_1_1F0A8(charNo[0]);
                } else if (diff >= 100) {
                    fn_1_1F318(charNo[0]);
                } else if (diff >= 50) {
                    fn_1_1F4A0(charNo[0]);
                } else if (diff >= 20) {
                    fn_1_1F628(charNo[0]);
                } else {
                    fn_1_1F7B0(diff);
                }
                break;
            case 2:
                fn_1_1F938(charNo[0], charNo[1]);
                break;
            case 3:
                if (mqBss_1E4->playerNum == 4) {
                    fn_1_1FC10(charNo[3]);
                }
                break;
        }
    }
}

/* Has no return value in retail either */
s32 fn_1_1E944(void)
{
    mqFn_1CD0(3);
    mqFn_1BAC(0x1C0045, 1, 3);
    mqFn_1DF0();
    mqFn_1C80();
}

s32 fn_1_1EA90(void)
{
    s32 i;

    for (i = 0; i < 4; i++) {
        if (mqBss_1E4->playerF[i] != 0 && mqBss_1E4->rank[i] != 1) {
            return FALSE;
        }
    }
    return TRUE;
}

/* The number of winners */
s32 fn_1_1EAFC(void)
{
    s32 i;
    s32 num;

    num = 0;
    for (i = 0; i < 4; i++) {
        if (mqBss_1E4->playerF[i] != 0 && mqBss_1E4->rank[i] == 1) {
            num++;
        }
    }
    return num;
}

/* How far the winner is ahead of the second */
s32 fn_1_1EB70(void)
{
    s32 i;
    s32 first;
    s32 second;

    first = 0;
    second = 0;
    for (i = 0; i < 4; i++) {
        if (mqBss_1E4->playerF[i] != 0) {
            if (mqBss_1E4->rank[i] == 1) {
                first = mqBss_1E4->score[i];
            }
            if (mqBss_1E4->rank[i] == 2) {
                second = mqBss_1E4->score[i];
            }
        }
    }
    return first - second;
}

void fn_1_1EC38(void)
{
    mqFn_1CD0(1);
    mqFn_1BAC(0x20000E, 1, 1);
    mqFn_1DF0();
    mqFn_1CD0(0);
    mqFn_1BAC(0x20000F, 1, 0);
    mqFn_1DF0();
    mqFn_1C80();
}

void fn_1_1EE70(void)
{
    mqFn_1CD0(1);
    mqFn_1BAC(0x20000C, 1, 1);
    mqFn_1DF0();
    mqFn_1CD0(0);
    mqFn_1BAC(0x20000D, 1, 0);
    mqFn_1DF0();
    mqFn_1C80();
}

void fn_1_1F0A8(s32 charNo)
{
    mqFn_1CD0(1);
    mqFn_1E64(1, mqData_A0[charNo], 0);
    mqFn_1BAC(0x200000, 1, 1);
    mqFn_1DF0();
    mqFn_1CD0(0);
    mqFn_1BAC(0x200001, 1, 0);
    mqFn_1DF0();
    mqFn_1C80();
}

void fn_1_1F318(s32 charNo)
{
    mqFn_1CD0(1);
    mqFn_1E64(1, mqData_A0[charNo], 0);
    mqFn_1BAC(0x200002, 1, 1);
    mqFn_1DF0();
    mqFn_1C80();
}

void fn_1_1F4A0(s32 charNo)
{
    mqFn_1CD0(1);
    mqFn_1E64(1, mqData_A0[charNo], 0);
    mqFn_1BAC(0x200003, 1, 1);
    mqFn_1DF0();
    mqFn_1C80();
}

void fn_1_1F628(s32 charNo)
{
    mqFn_1CD0(1);
    mqFn_1E64(1, mqData_A0[charNo], 0);
    mqFn_1BAC(0x200004, 1, 1);
    mqFn_1DF0();
    mqFn_1C80();
}

void fn_1_1F7B0(s32 num)
{
    char str[16];

    mqFn_1CD0(1);
    sprintf(str, "%d", num);
    mqFn_1E64(1, (u32)str, 0);
    mqFn_1BAC(0x200005, 1, 1);
    mqFn_1DF0();
    mqFn_1C80();
}

void fn_1_1F938(s32 playerNo1, s32 playerNo2)
{
    mqFn_1CD0(1);
    mqFn_1E64(1, mqData_A0[mqBss_1E4->charNo[playerNo1]], 0);
    mqFn_1E64(1, mqData_A0[mqBss_1E4->charNo[playerNo2]], 1);
    mqFn_1BAC(0x200006, 1, 1);
    mqFn_1DF0();
    mqFn_1CD0(0);
    mqFn_1BAC(0x200007, 1, 0);
    mqFn_1DF0();
    mqFn_1C80();
}

void fn_1_1FC10(s32 playerNo)
{
    mqFn_1CD0(1);
    mqFn_1BAC(0x200008, 1, 1);
    mqFn_1DF0();
    mqFn_1CD0(0);
    mqFn_1E64(0, mqData_A0[mqBss_1E4->charNo[playerNo]], 0);
    mqFn_1BAC(0x200009, 1, 0);
    mqFn_1DF0();
    mqFn_1C80();
}

void fn_1_1FE98(void)
{
    mqFn_1CD0(1);
    mqFn_1BAC(0x20000A, 1, 1);
    mqFn_1DF0();
    mqFn_1CD0(0);
    mqFn_1BAC(0x20000B, 1, 0);
    mqFn_1DF0();
    mqFn_1C80();
}
