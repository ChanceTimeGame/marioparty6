/* @@HEAD@@ */
/* called without a prototype in this file */
#define HuAudFXStop HuAudFXStop_proto
#include "REL/miraclebookdll/miraclebook.h"
#include "math.h"
#include "humath.h"
#include "messdir_enum.h"
#undef HuAudFXStop
int HuAudFXStop();

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

typedef struct MbookWork18_s {
    float indMtx[2][3]; /* 0x00 */
    GXColor color; /* 0x18 */
    float scroll; /* 0x1C */
    float scrollSpeed; /* 0x20 */
    float time; /* 0x24 */
} MBOOK_WORK18;

s32 lbl_1_bss_224;
s32 lbl_1_bss_220;
s16 lbl_1_bss_21C;
s16 lbl_1_bss_21A;
s16 lbl_1_bss_218;
s16 lbl_1_bss_1FC[2][7];
u8 lbl_1_bss_1E8[20];
s32 lbl_1_bss_1E4;
s32 lbl_1_bss_1E0;
s32 lbl_1_bss_1DC;
s32 lbl_1_bss_1D8;
s32 lbl_1_bss_1D4;
float lbl_1_bss_1C8[3];
s32 lbl_1_bss_1C4;
s16 lbl_1_bss_1C0[2];
OM_CAMERA_VIEW lbl_1_bss_1A4;
s32 lbl_1_bss_1A0;
float lbl_1_bss_19C;
float lbl_1_bss_184[6];
s32 lbl_1_bss_180;
s32 lbl_1_bss_17C;
s16 lbl_1_bss_17A;
s16 lbl_1_bss_178;
s16 lbl_1_bss_174[2];
s16 lbl_1_bss_16C[2][2];
s16 lbl_1_bss_144[20];
s32 lbl_1_bss_140;
s32 lbl_1_bss_13C;
s32 lbl_1_bss_138;
s32 lbl_1_bss_134;
s32 lbl_1_bss_130;
float lbl_1_bss_120[4];
float lbl_1_bss_11C;
float lbl_1_bss_118;
s32 lbl_1_bss_114;
s32 lbl_1_bss_110;
s32 lbl_1_bss_10C;
s32 lbl_1_bss_B4[22];
s32 lbl_1_bss_B0;
s32 lbl_1_bss_AC;
s32 lbl_1_bss_A4[2];
s32 lbl_1_bss_A0;
s32 lbl_1_bss_98[2];
s16 lbl_1_bss_90[3];
s32 lbl_1_bss_8C;
float lbl_1_bss_88;
float lbl_1_bss_84;
HuVecF lbl_1_bss_78;
OMOBJMAN *lbl_1_bss_74;
s16 lbl_1_bss_68[6];
MBOOK_WORK18 lbl_1_bss_18[2];
ANIMDATA *lbl_1_bss_14;
ANIMDATA *lbl_1_bss_10;
void *lbl_1_bss_C;
OMOBJ *lbl_1_bss_8;
OMOBJMAN *lbl_1_bss_4;
s32 lbl_1_bss_0;

s32 lbl_1_data_0[20] = { 4, 4, 7, 1, 5, 1, 4, 1, 2, 4, 1, 3, 3, 5, 5, 3, 1, 5, 6, 7 };
s32 lbl_1_data_50[20][7] = {
    { 1, 2, 1, 2, 0, 0, 0 },
    { 1, 1, 2, 2, 0, 0, 0 },
    { 1, 1, 2, 1, 1, 1, 1 },
    { 1, 0, 0, 0, 0, 0, 0 },
    { 1, 1, 1, 1, 1, 0, 0 },
    { 1, 0, 0, 0, 0, 0, 0 },
    { 1, 2, 2, 1, 0, 0, 0 },
    { 1, 0, 0, 0, 0, 0, 0 },
    { 1, 1, 0, 0, 0, 0, 0 },
    { 1, 1, 2, 1, 0, 0, 0 },
    { 1, 0, 0, 0, 0, 0, 0 },
    { 1, 2, 2, 0, 0, 0, 0 },
    { 1, 2, 1, 0, 0, 0, 0 },
    { 1, 2, 2, 1, 1, 0, 0 },
    { 1, 1, 2, 2, 1, 0, 0 },
    { 1, 1, 2, 0, 0, 0, 0 },
    { 1, 0, 0, 0, 0, 0, 0 },
    { 1, 1, 2, 2, 1, 0, 0 },
    { 1, 1, 2, 2, 1, 1, 0 },
    { 1, 2, 2, 2, 1, 1, 1 },
};
s16 lbl_1_data_280[20][7] = {
    { 1, 4, 5, 5, 0, 0, 0 },
    { 1, 4, 2, 3, 0, 0, 0 },
    { 1, 7, 2, 5, 4, 3, 6 },
    { 1, 0, 0, 0, 0, 0, 0 },
    { 1, 4, 3, 6, 5, 0, 0 },
    { 1, 0, 0, 0, 0, 0, 0 },
    { 1, 4, 2, 3, 0, 0, 0 },
    { 1, 0, 0, 0, 0, 0, 0 },
    { 1, 5, 0, 0, 0, 0, 0 },
    { 1, 4, 2, 3, 0, 0, 0 },
    { 1, 0, 0, 0, 0, 0, 0 },
    { 1, 4, 2, 0, 0, 0, 0 },
    { 1, 4, 5, 0, 0, 0, 0 },
    { 1, 4, 2, 5, 3, 0, 0 },
    { 2, 5, 4, 3, 1, 0, 0 },
    { 1, 4, 2, 0, 0, 0, 0 },
    { 1, 0, 0, 0, 0, 0, 0 },
    { 1, 4, 2, 3, 5, 0, 0 },
    { 1, 4, 2, 3, 3, 3, 0 },
    { 1, 4, 2, 3, 5, 5, 5 },
};
s32 lbl_1_data_398[20] = { 14, 0, 2, 4, 11, 6, 9, 13, 3, 10, 16, 15, 18, 8, 1, 7, 19, 17, 12, 5 };
float lbl_1_data_3E8[120] = {
    0.0f, 0.0189f, 0.0751f, 0.1679f, 0.2969f, 0.4613f, 0.6606f, 0.894f,
    1.1611f, 1.4611f, 1.7935f, 2.1577f, 2.5529f, 2.9787f, 3.4343f, 3.9192f,
    4.4327f, 4.9743f, 5.5432f, 6.1389f, 6.7608f, 7.4082f, 8.0806f, 8.7772f,
    9.4976f, 10.241f, 11.0068f, 11.7944f, 12.6033f, 13.4296f, 14.2753f, 15.1396f,
    16.0221f, 16.922f, 17.8388f, 18.7719f, 19.7207f, 20.6846f, 21.6629f, 22.6552f,
    23.6607f, 24.6789f, 25.7092f, 26.751f, 27.8036f, 28.8666f, 29.9392f, 31.0208f,
    32.111f, 33.209f, 34.3143f, 35.4227f, 36.5365f, 37.6549f, 38.7775f, 39.9034f,
    41.0322f, 42.1632f, 43.2957f, 44.4291f, 45.5629f, 46.6962f, 47.8286f, 48.9594f,
    50.088f, 51.2137f, 52.336f, 53.454f, 54.5674f, 55.6753f, 56.7772f, 57.8725f,
    58.9605f, 60.0406f, 61.1122f, 62.1746f, 63.2272f, 64.2693f, 65.3004f, 66.3198f,
    67.3269f, 68.321f, 69.3016f, 70.2679f, 71.2194f, 72.1554f, 73.0753f, 73.9762f,
    74.8598f, 75.7253f, 76.5721f, 77.3995f, 78.2067f, 78.9932f, 79.7583f, 80.5012f,
    81.2214f, 81.918f, 82.5905f, 83.2382f, 83.8604f, 84.4563f, 85.0254f, 85.567f,
    86.0804f, 86.5648f, 87.0197f, 87.4444f, 87.8381f, 88.2002f, 88.5339f, 88.836f,
    89.1056f, 89.342f, 89.5444f, 89.712f, 89.844f, 89.9396f, 89.998f, 90.0f,
};
HU3D_PARMAN_PARAM lbl_1_data_5C8 = {
    50, 0, 1.0f, 10.0f, 0.0f, { 0.0f, -0.02f, 0.0f }, 2.0f, 1.0f, 20.0f, 0.98f, 2,
    { { 0xF0, 0xE0, 0x20, 0xFF }, { 0xFF, 0xFF, 0x40, 0xFF }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
    { { 0xC0, 0x80, 0x10, 0x00 }, { 0xC0, 0x40, 0x10, 0x00 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
};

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
    HuVecF pos = { 0.0f, 1000.0f, 5000.0f };
    HuVecF dir = { 0.0f, -1.0f, -1.0f };
    GXColor color = { 255, 255, 255, 255 };
    HU3D_LIGHTID lightId;

    lbl_1_bss_4 = omInitObjMan(200, 0x2000);
    omGameSysInit(lbl_1_bss_4);
    lightId = Hu3DGLightCreateV(&pos, &dir, &color);
    Hu3DGLightStaticSet(lightId, TRUE);
    Hu3DGLightInfinitytSet(lightId);
    fn_1_2AC(lbl_1_bss_4);
    HuPrcChildCreate(fn_1_1CC, 0x100, 0x3000, 0, HuPrcCurrentGet());
    lbl_1_bss_0 = -1;
    WipeCreate(WIPE_MODE_IN, WIPE_TYPE_NORMAL, 60);
}

void fn_1_1CC(void)
{
    switch (lbl_1_bss_0) {
        case -1:
        case 0:
            if (!WipeCheck()) {
                lbl_1_bss_0 += 2;
            }
            break;
        case 1:
            if (fn_1_394() || omSysExitReq) {
                WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 60);
                lbl_1_bss_0 = 0;
            }
            break;
        case 2:
            fn_1_434();
            HuAudAllStop();
            Hu3DModelAllKill();
            Hu3DLightAllKill();
            omOvlReturnEx(1, TRUE);
            break;
    }
    HuPrcVSleep();
}

void fn_1_2AC(OMOBJMAN *objman)
{
    lbl_1_bss_74 = objman;
    fn_1_34C4();
    HuWinInit(1);
    fn_1_4CC();
    fn_1_479C();
    fn_1_69A8();
    fn_1_7560();
    HuPrcChildCreate(fn_1_60A4, 100, 0x2000, 0, HuPrcCurrentGet());
    if (MBookEvtNo != 0) {
        lbl_1_bss_224 = 1;
    }
    lbl_1_bss_AC = -1;
    lbl_1_bss_A4[0] = lbl_1_bss_A4[1] = -1;
    lbl_1_bss_A0 = 0;
    lbl_1_bss_98[0] = lbl_1_bss_98[1] = 0;
}

s32 fn_1_394(void)
{
    s32 result = 0;
    if (lbl_1_bss_AC == -1) {
        lbl_1_bss_AC = HuAudBGMPlay(94);
    }
    fn_1_A30();
    fn_1_4E94();
    if (fn_1_7354() == 0) {
        result = 1;
    }
    if (lbl_1_bss_17C != 0) {
        result = 1;
    }
    if (result == 1) {
        HuAudSStreamFadeOut(lbl_1_bss_AC, 100);
    }
    return result;
}

void fn_1_434(void)
{
    s32 ovl;
    if (lbl_1_bss_134 > 0) {
        omOvlHisChg(0, 108, 0, 0);
        if (lbl_1_bss_134 == 1) {
            ovl = 110;
        }
        else {
            ovl = 2;
        }
        omOvlCallEx(ovl, 1, 0, 0);
        MBookEvtNo = lbl_1_bss_134;
    }
}

void fn_1_4CC(void)
{
    s32 i;

    lbl_1_bss_21C = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_miraclebook, 0), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelCameraSet(lbl_1_bss_21C, HU3D_CAM0);
    Hu3DModelPosSet(lbl_1_bss_21C, 0.0f, 2000.0 * HuSin(-25), -2000.0f);
    Hu3DModelRotSet(lbl_1_bss_21C, -25.0f, 0.0f, 0.0f);
    Hu3DModelLayerSet(lbl_1_bss_21C, 0);
    Hu3DModelAttrSet(lbl_1_bss_21C, HU3D_MOTATTR_LOOP);
    Hu3DMotionSpeedSet(lbl_1_bss_21C, 0.04f);
    lbl_1_bss_21A = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_miraclebook, 1), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelCameraSet(lbl_1_bss_21A, HU3D_CAM0);
    Hu3DModelPosSet(lbl_1_bss_21A, 100.0f, -229.0f, -500.0f);
    Hu3DModelRotSet(lbl_1_bss_21A, 125.0f, -130.0f, -45.0f);
    Hu3DModelLayerSet(lbl_1_bss_21A, 0);
    Hu3DModelAttrSet(lbl_1_bss_21A, HU3D_MOTATTR_PAUSE);
    Hu3DModelClusterAttrSet(lbl_1_bss_21A, 0, HU3D_CLUSTER_ATTR_PAUSE);
    lbl_1_bss_218 = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_miraclebook, 2), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelCameraSet(lbl_1_bss_218, HU3D_CAM0);
    Hu3DModelPosSet(lbl_1_bss_218, 100.0f, -229.0f, -500.0f);
    Hu3DModelRotSet(lbl_1_bss_218, 125.0f, -130.0f, -45.0f);
    Hu3DModelLayerSet(lbl_1_bss_218, 5);
    Hu3DModelAttrSet(lbl_1_bss_218, HU3D_MOTATTR_PAUSE);
    for (i = 0; i < 2; i++) {
        lbl_1_bss_1C0[i] = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_miraclebook, 6) + i, HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelCameraSet(lbl_1_bss_1C0[i], HU3D_CAM0);
        Hu3DModelPosSet(lbl_1_bss_1C0[i], 0.0f, -65.0f, 0.0f);
        Hu3DModelRotSet(lbl_1_bss_1C0[i], 0.0f, 0.0f, 0.0f);
        Hu3DModelLayerSet(lbl_1_bss_1C0[i], 0);
        Hu3DModelAttrSet(lbl_1_bss_1C0[i], HU3D_ATTR_DISPOFF);
    }
    for (i = 0; i < 7; i++) {
        lbl_1_bss_1FC[0][i] = -1;
        lbl_1_bss_1FC[1][i] = -1;
    }
    lbl_1_bss_1D8 = 0;
    lbl_1_bss_1D4 = 19;
    lbl_1_bss_224 = 0;
    lbl_1_bss_220 = -1;
    lbl_1_bss_1E0 = 0;
    lbl_1_bss_1E8[0] = GWMiracleBookFlagGet(0) ? 1 : 0;
    lbl_1_bss_130 = lbl_1_bss_1E8[0];
    for (i = 1; i < 20; i++) {
        lbl_1_bss_1E8[i] = !GWBankFlagGet(i + 10) ? 0xFF : (GWMiracleBookFlagGet(i) ? 1 : 0);
        if (lbl_1_bss_1E8[i] == 1) {
            lbl_1_bss_130++;
        }
    }
}

void fn_1_A30(void)
{
    s32 i;
    float time;
    float sign;

    switch (lbl_1_bss_224) {
        case 0:
            fn_1_69F8();
            lbl_1_bss_224 = 1;
            break;
        case 1:
            if (0.0f == lbl_1_bss_19C) {
                HuAudFXPlay(1408);
            }
            Hu3DModelAttrReset(lbl_1_bss_21A, HU3D_MOTATTR_PAUSE);
            Hu3DModelClusterAttrReset(lbl_1_bss_21A, 0, HU3D_CLUSTER_ATTR_PAUSE);
            Hu3DModelAttrReset(lbl_1_bss_218, HU3D_MOTATTR_PAUSE);
            fn_1_3E40();
            if (Hu3DMotionEndCheck(lbl_1_bss_218)) {
                lbl_1_bss_224 = 2;
                fn_1_71E0(0);
                fn_1_6B8C();
                lbl_1_bss_19C = 0.0f;
                lbl_1_bss_11C = 0.0f;
                lbl_1_bss_120[2] = lbl_1_bss_120[3] = 0.0f;
                if (MBookEvtNo != 0) {
                    if (MBookEvtNo == 1) {
                        espDispOff(lbl_1_bss_178);
                        Hu3DModelPosSet(lbl_1_bss_90[2], 0.0f, 86.0f, 5.0f);
                        Hu3DModelAttrReset(lbl_1_bss_90[2], HU3D_ATTR_DISPOFF);
                        lbl_1_bss_180 = 0;
                    }
                    else if (MBookEvtNo == 2) {
                        espDispOff(lbl_1_bss_178);
                        Hu3DModelPosSet(lbl_1_bss_90[2], 0.0f, -54.0f, 60.0f);
                        Hu3DModelAttrReset(lbl_1_bss_90[2], HU3D_ATTR_DISPOFF);
                        lbl_1_bss_180 = 2;
                    }
                    lbl_1_bss_134 = MBookEvtNo * -1;
                    lbl_1_bss_138 = -1;
                    MBookEvtNo = 0;
                }
            }
            break;
        case 2:
            if (lbl_1_bss_1A0 == 0) {
                if (lbl_1_bss_13C == 0 && (HuPadBtnDown[0] & PAD_BUTTON_A)) {
                    if (lbl_1_bss_134 != 0) {
                        lbl_1_bss_134 = lbl_1_bss_134 * -1;
                        lbl_1_bss_224 = 9;
                        lbl_1_bss_19C = 0.0f;
                    }
                    else {
                        if (lbl_1_bss_1E8[lbl_1_bss_1E4] == 0xFF) {
                            HuAudFXPlay(4);
                            break;
                        }
                        fn_1_7324();
                        fn_1_3734(1);
                    }
                    HuAudFXPlay(2);
                }
            }
            else {
                lbl_1_bss_1A0 = 0;
                if (lbl_1_bss_1E8[lbl_1_bss_1E4] == 0) {
                    lbl_1_bss_1E8[lbl_1_bss_1E4] = 1;
                    GWMiracleBookFlagSet(lbl_1_bss_1E4);
                    lbl_1_bss_130++;
                }
                fn_1_3154(0);
                Hu3DModelAttrSet(lbl_1_bss_218, HU3D_MOTATTR_REV);
                for (i = 0; i < lbl_1_data_0[lbl_1_bss_1E4]; i++) {
                    if (lbl_1_data_50[lbl_1_bss_1E4][i] == 1) {
                        Hu3DMotionStartEndSet(lbl_1_bss_1FC[0][i], 0.0f, 139.0f);
                        Hu3DModelAttrReset(lbl_1_bss_1FC[0][i], HU3D_MOTATTR_PAUSE);
                    }
                    else if (lbl_1_data_50[lbl_1_bss_1E4][i] == 2) {
                        Hu3DMotionShapeStartEndSet(lbl_1_bss_1FC[0][i], 0.0f, 139.0f);
                        Hu3DModelAttrReset(lbl_1_bss_1FC[0][i], HU3D_MOTATTR_SHAPE_PAUSE);
                    }
                    Hu3DModelAttrReset(lbl_1_bss_1C0[0], HU3D_ATTR_DISPOFF);
                }
                lbl_1_bss_224 = 3;
                lbl_1_bss_1E0 = 0;
                lbl_1_bss_1DC = 0;
            }
            break;
        case 3:
            if (lbl_1_bss_1E0 == 0) {
                HuAudFXPlay(1409);
            }
            if (++lbl_1_bss_1E0 <= 119) {
                Hu3DModelRotSet(lbl_1_bss_218, 0.0f, 0.0f, lbl_1_data_3E8[lbl_1_bss_1E0]);
                if (lbl_1_bss_1E0 == 109) {
                    Hu3DModelAttrSet(lbl_1_bss_218, HU3D_ATTR_DISPOFF);
                    Hu3DModelAttrReset(lbl_1_bss_1C0[1], HU3D_ATTR_DISPOFF);
                }
                for (i = 0; i < lbl_1_data_0[lbl_1_bss_1E4]; i++) {
                    Hu3DModelRotSet(lbl_1_bss_1FC[0][i], 0.0f, 0.0f, -90.0f + lbl_1_data_3E8[lbl_1_bss_1E0]);
                    if (lbl_1_bss_1E0 == 10) {
                        Hu3DModelAttrReset(lbl_1_bss_1FC[0][i], HU3D_ATTR_DISPOFF);
                        Hu3DModelAttrSet(lbl_1_bss_1C0[0], HU3D_ATTR_DISPOFF);
                    }
                    switch (lbl_1_data_398[lbl_1_bss_1E4]) {
                        case 3:
                            if (i == 1) {
                                Hu3DModelAttrSet(lbl_1_bss_1FC[0][i], HU3D_ATTR_DISPOFF);
                            }
                            break;
                        case 5:
                            if (i > 3) {
                                Hu3DModelAttrSet(lbl_1_bss_1FC[0][i], HU3D_ATTR_DISPOFF);
                            }
                            break;
                        case 8:
                        case 11:
                            if (i == 3) {
                                Hu3DModelAttrSet(lbl_1_bss_1FC[0][i], HU3D_ATTR_DISPOFF);
                            }
                            break;
                        case 12:
                            if (i > 3) {
                                Hu3DModelAttrSet(lbl_1_bss_1FC[0][i], HU3D_ATTR_DISPOFF);
                            }
                            break;
                        case 17:
                            if (i == 4) {
                                Hu3DModelAttrSet(lbl_1_bss_1FC[0][i], HU3D_ATTR_DISPOFF);
                            }
                            break;
                    }
                }
                if (lbl_1_data_398[lbl_1_bss_1E4] == 8) {
                    if (lbl_1_bss_1E0 < 80) {
                        Hu3DModelLayerSet(lbl_1_bss_1FC[0][1], 3);
                        Hu3DModelLayerSet(lbl_1_bss_1FC[0][4], 4);
                    }
                    else {
                        Hu3DModelLayerSet(lbl_1_bss_1FC[0][1], 4);
                        Hu3DModelLayerSet(lbl_1_bss_1FC[0][4], 3);
                    }
                }
            }
            if (Hu3DMotionEndCheck(lbl_1_bss_1FC[0][0])) {
                lbl_1_bss_224 = 4;
                fn_1_71E0(1);
                Hu3DModelAttrSet(lbl_1_bss_1C0[1], HU3D_ATTR_DISPOFF);
            }
            break;
        case 4:
            if (lbl_1_bss_B0 != 0) {
                if (!(HuPadBtn[0] & PAD_BUTTON_A)) {
                    lbl_1_bss_B0 = 0;
                }
                break;
            }
            if (lbl_1_bss_1E8[lbl_1_bss_1E4] == 0) {
                lbl_1_bss_1E8[lbl_1_bss_1E4] = 1;
                GWMiracleBookFlagSet(lbl_1_bss_1E4);
                lbl_1_bss_130++;
            }
            if (HuPadBtn[0] & PAD_BUTTON_A) {
                if (lbl_1_bss_A0 == 0) {
                    lbl_1_bss_A4[0] = HuAudFXPlay(1411);
                    if (lbl_1_bss_A4[1] != -1) {
                        HuAudFXStop(lbl_1_bss_A4[1]);
                        lbl_1_bss_A4[1] = -1;
                    }
                    lbl_1_bss_A0 = -1;
                }
                if (++lbl_1_bss_98[0] >= 25) {
                    lbl_1_bss_A0 = 1;
                }
                if (++lbl_1_bss_98[1] > 59) {
                    lbl_1_bss_98[1] = 59;
                }
                if (lbl_1_bss_1DC <= 0) {
                    for (i = 0; i < lbl_1_data_0[lbl_1_bss_1E4]; i++) {
                        if (lbl_1_data_50[lbl_1_bss_1E4][i] == 1) {
                            Hu3DMotionStartEndSet(lbl_1_bss_1FC[0][i], 149.0f, 209.0f);
                            Hu3DModelAttrReset(lbl_1_bss_1FC[0][i], HU3D_MOTATTR_REV);
                            Hu3DMotionTimeSet(lbl_1_bss_1FC[0][i], 149.0f);
                        }
                        else if (lbl_1_data_50[lbl_1_bss_1E4][i] == 2) {
                            Hu3DMotionShapeStartEndSet(lbl_1_bss_1FC[0][i], 149.0f, 209.0f);
                            Hu3DModelAttrReset(lbl_1_bss_1FC[0][i], HU3D_MOTATTR_SHAPE_REV);
                            Hu3DMotionShapeTimeSet(lbl_1_bss_1FC[0][i], 149.0f);
                        }
                    }
                    lbl_1_bss_1DC = 1;
                    fn_1_7324();
                    switch (lbl_1_data_398[lbl_1_bss_1E4]) {
                        case 3:
                            Hu3DModelAttrReset(lbl_1_bss_1FC[0][1], HU3D_ATTR_DISPOFF);
                            break;
                        case 5:
                            lbl_1_bss_1C8[0] = Hu3DMotionMaxTimeGet(lbl_1_bss_1FC[0][4]);
                            Hu3DMotionStartEndSet(lbl_1_bss_1FC[0][4], 0.0f, lbl_1_bss_1C8[0]);
                            Hu3DModelAttrReset(lbl_1_bss_1FC[0][4], HU3D_ATTR_DISPOFF);
                            Hu3DMotionTimeSet(lbl_1_bss_1FC[0][4], 0.0f);
                            lbl_1_bss_1C8[1] = Hu3DMotionMaxTimeGet(lbl_1_bss_1FC[0][5]);
                            lbl_1_bss_1C8[2] = Hu3DMotionMaxTimeGet(lbl_1_bss_1FC[0][6]);
                            Hu3DMotionStartEndSet(lbl_1_bss_1FC[0][6], 0.0f, lbl_1_bss_1C8[2]);
                            Hu3DModelAttrReset(lbl_1_bss_1FC[0][6], HU3D_ATTR_DISPOFF);
                            Hu3DModelAttrSet(lbl_1_bss_1FC[0][6], HU3D_MOTATTR_LOOP);
                            Hu3DMotionTimeSet(lbl_1_bss_1FC[0][6], 0.0f);
                            break;
                        case 8:
                        case 11:
                            Hu3DModelAttrReset(lbl_1_bss_1FC[0][3], HU3D_ATTR_DISPOFF);
                            break;
                        case 12:
                            lbl_1_bss_1C8[0] = Hu3DMotionMaxTimeGet(lbl_1_bss_1FC[0][4]);
                            Hu3DMotionStartEndSet(lbl_1_bss_1FC[0][4], 0.0f, lbl_1_bss_1C8[0]);
                            Hu3DModelAttrReset(lbl_1_bss_1FC[0][4], HU3D_ATTR_DISPOFF);
                            Hu3DMotionTimeSet(lbl_1_bss_1FC[0][4], 0.0f);
                            lbl_1_bss_1C8[1] = Hu3DMotionMaxTimeGet(lbl_1_bss_1FC[0][5]);
                            break;
                        case 17:
                            Hu3DModelAttrReset(lbl_1_bss_1FC[0][4], HU3D_ATTR_DISPOFF);
                            break;
                    }
                }
                switch (lbl_1_data_398[lbl_1_bss_1E4]) {
                    case 5:
                        if ((s32)lbl_1_bss_1C8[0] != 0 && Hu3DMotionEndCheck(lbl_1_bss_1FC[0][4])) {
                            lbl_1_bss_1C8[0] = 0.0f;
                            Hu3DModelAttrSet(lbl_1_bss_1FC[0][4], HU3D_ATTR_DISPOFF);
                            Hu3DMotionStartEndSet(lbl_1_bss_1FC[0][5], 0.0f, lbl_1_bss_1C8[1]);
                            Hu3DModelAttrReset(lbl_1_bss_1FC[0][5], HU3D_ATTR_DISPOFF);
                            Hu3DModelAttrSet(lbl_1_bss_1FC[0][5], HU3D_MOTATTR_LOOP);
                            Hu3DMotionTimeSet(lbl_1_bss_1FC[0][5], 0.0f);
                        }
                        break;
                    case 12:
                        if ((s32)lbl_1_bss_1C8[0] != 0 && Hu3DMotionEndCheck(lbl_1_bss_1FC[0][4])) {
                            lbl_1_bss_1C8[0] = 0.0f;
                            Hu3DModelAttrSet(lbl_1_bss_1FC[0][4], HU3D_ATTR_DISPOFF);
                            Hu3DMotionStartEndSet(lbl_1_bss_1FC[0][5], 0.0f, lbl_1_bss_1C8[1]);
                            Hu3DModelAttrReset(lbl_1_bss_1FC[0][5], HU3D_ATTR_DISPOFF);
                            Hu3DModelAttrSet(lbl_1_bss_1FC[0][5], HU3D_MOTATTR_LOOP);
                            Hu3DMotionTimeSet(lbl_1_bss_1FC[0][5], 0.0f);
                        }
                        break;
                }
                break;
            }
            if (lbl_1_bss_A0 != 0) {
                if (lbl_1_bss_A0 > 0 || lbl_1_bss_98[1] == 59) {
                    lbl_1_bss_A4[1] = HuAudFXPlay(1412);
                    if (lbl_1_bss_A4[0] != -1) {
                        HuAudFXStop(lbl_1_bss_A4[0]);
                        lbl_1_bss_A4[0] = -1;
                    }
                }
                lbl_1_bss_A0 = 0;
                lbl_1_bss_98[0] = 0;
            }
            if (--lbl_1_bss_98[1] < 0) {
                lbl_1_bss_98[1] = 0;
            }
            if (lbl_1_bss_1DC == 1) {
                for (i = 0; i < lbl_1_data_0[lbl_1_bss_1E4]; i++) {
                    if (lbl_1_data_50[lbl_1_bss_1E4][i] == 1) {
                        time = Hu3DMotionTimeGet(lbl_1_bss_1FC[0][i]);
                        Hu3DMotionStartEndSet(lbl_1_bss_1FC[0][i], 149.0f, time);
                        Hu3DModelAttrSet(lbl_1_bss_1FC[0][i], HU3D_MOTATTR_REV);
                        Hu3DMotionTimeSet(lbl_1_bss_1FC[0][i], time);
                    }
                    else if (lbl_1_data_50[lbl_1_bss_1E4][i] == 2) {
                        time = Hu3DMotionShapeTimeGet(lbl_1_bss_1FC[0][i]);
                        Hu3DMotionShapeStartEndSet(lbl_1_bss_1FC[0][i], 149.0f, time);
                        Hu3DModelAttrSet(lbl_1_bss_1FC[0][i], HU3D_MOTATTR_SHAPE_REV);
                        Hu3DMotionShapeTimeSet(lbl_1_bss_1FC[0][i], time);
                    }
                }
                lbl_1_bss_1DC = -1;
                switch (lbl_1_data_398[lbl_1_bss_1E4]) {
                    case 3:
                        Hu3DModelAttrSet(lbl_1_bss_1FC[0][1], HU3D_ATTR_DISPOFF);
                        break;
                    case 5:
                        Hu3DModelAttrSet(lbl_1_bss_1FC[0][4], HU3D_ATTR_DISPOFF);
                        Hu3DModelAttrSet(lbl_1_bss_1FC[0][5], HU3D_ATTR_DISPOFF);
                        Hu3DModelAttrSet(lbl_1_bss_1FC[0][6], HU3D_ATTR_DISPOFF);
                        break;
                    case 8:
                    case 11:
                        Hu3DModelAttrSet(lbl_1_bss_1FC[0][3], HU3D_ATTR_DISPOFF);
                        break;
                    case 12:
                        Hu3DModelAttrSet(lbl_1_bss_1FC[0][4], HU3D_ATTR_DISPOFF);
                        Hu3DModelAttrSet(lbl_1_bss_1FC[0][5], HU3D_ATTR_DISPOFF);
                        break;
                    case 17:
                        Hu3DModelAttrSet(lbl_1_bss_1FC[0][4], HU3D_ATTR_DISPOFF);
                        break;
                }
            }
            else if (lbl_1_bss_1DC == -1) {
                if (Hu3DMotionEndCheck(lbl_1_bss_1FC[0][0])) {
                    lbl_1_bss_1DC = 0;
                    fn_1_71E0(1);
                }
            }
            else if (HuPadBtnDown[0] & PAD_BUTTON_B) {
                for (i = 0; i < lbl_1_data_0[lbl_1_bss_1E4]; i++) {
                    if (lbl_1_data_50[lbl_1_bss_1E4][i] == 1) {
                        Hu3DMotionStartEndSet(lbl_1_bss_1FC[0][i], 0.0f, 139.0f);
                        Hu3DModelAttrSet(lbl_1_bss_1FC[0][i], HU3D_MOTATTR_REV);
                        Hu3DMotionTimeSet(lbl_1_bss_1FC[0][i], 139.0f);
                    }
                    else if (lbl_1_data_50[lbl_1_bss_1E4][i] == 2) {
                        Hu3DMotionShapeStartEndSet(lbl_1_bss_1FC[0][i], 0.0f, 139.0f);
                        Hu3DModelAttrSet(lbl_1_bss_1FC[0][i], HU3D_MOTATTR_SHAPE_REV);
                        Hu3DMotionShapeTimeSet(lbl_1_bss_1FC[0][i], 139.0f);
                    }
                }
                lbl_1_bss_224 = 5;
                lbl_1_bss_1E0 = 139;
                fn_1_7324();
                HuAudFXPlay(1162);
            }
            else {
                if (lbl_1_bss_220 == -1) {
                    if (HuPadBtnDown[0] & PAD_TRIGGER_R) {
                        if (lbl_1_bss_1E4 != lbl_1_bss_1D4) {
                            lbl_1_bss_1C4 = fn_1_2FCC(1);
                            if (lbl_1_bss_1C4 != 0) {
                                lbl_1_bss_220 = 6;
                                fn_1_7324();
                                fn_1_3154(lbl_1_bss_1C4);
                            }
                        }
                    }
                    else if (HuPadBtnDown[0] & PAD_TRIGGER_L) {
                        if (lbl_1_bss_1E4 != lbl_1_bss_1D8) {
                            lbl_1_bss_1C4 = fn_1_2FCC(-1);
                            if (lbl_1_bss_1C4 != 0) {
                                lbl_1_bss_220 = 7;
                                fn_1_7324();
                                fn_1_3154(lbl_1_bss_1C4);
                            }
                        }
                    }
                }
                if (lbl_1_bss_220 != -1) {
                    for (i = 0; i < lbl_1_data_0[lbl_1_bss_1E4]; i++) {
                        if (lbl_1_data_50[lbl_1_bss_1E4][i] == 1) {
                            Hu3DMotionStartEndSet(lbl_1_bss_1FC[0][i], 0.0f, 139.0f);
                            Hu3DModelAttrSet(lbl_1_bss_1FC[0][i], HU3D_MOTATTR_REV);
                            Hu3DMotionTimeSet(lbl_1_bss_1FC[0][i], 139.0f);
                        }
                        else if (lbl_1_data_50[lbl_1_bss_1E4][i] == 2) {
                            Hu3DMotionShapeStartEndSet(lbl_1_bss_1FC[0][i], 0.0f, 139.0f);
                            Hu3DModelAttrSet(lbl_1_bss_1FC[0][i], HU3D_MOTATTR_SHAPE_REV);
                            Hu3DMotionShapeTimeSet(lbl_1_bss_1FC[0][i], 139.0f);
                        }
                    }
                    for (i = 0; i < lbl_1_data_0[lbl_1_bss_1E4 + lbl_1_bss_1C4]; i++) {
                        if (lbl_1_data_50[lbl_1_bss_1E4 + lbl_1_bss_1C4][i] == 1) {
                            Hu3DMotionStartEndSet(lbl_1_bss_1FC[1][i], 0.0f, 139.0f);
                            Hu3DMotionTimeSet(lbl_1_bss_1FC[1][i], 0.0f);
                        }
                        else if (lbl_1_data_50[lbl_1_bss_1E4 + lbl_1_bss_1C4][i] == 2) {
                            Hu3DMotionShapeStartEndSet(lbl_1_bss_1FC[1][i], 0.0f, 139.0f);
                            Hu3DMotionShapeTimeSet(lbl_1_bss_1FC[1][i], 0.0f);
                        }
                    }
                    lbl_1_bss_224 = lbl_1_bss_220;
                    lbl_1_bss_220 = -1;
                    lbl_1_bss_1E0 = 139;
                    HuAudFXPlay(1162);
                }
            }
            break;
        case 5:
        case 6:
        case 7:
            if (--lbl_1_bss_1E0 < 0) {
                lbl_1_bss_1E0 = 0;
            }
            if (lbl_1_bss_1E0 > 119) {
                break;
            }
            if (lbl_1_bss_1E0 == 119) {
                HuAudFXPlay((lbl_1_bss_224 == 5) ? 1410 : 1409);
            }
            if (lbl_1_bss_224 == 5) {
                if (lbl_1_bss_1E0 == 119) {
                    Hu3DModelAttrReset(lbl_1_bss_218, HU3D_MOTATTR_REV);
                    Hu3DModelAttrReset(lbl_1_bss_1C0[1], HU3D_ATTR_DISPOFF);
                }
                if (lbl_1_bss_1E0 == 109) {
                    Hu3DModelAttrReset(lbl_1_bss_218, HU3D_ATTR_DISPOFF);
                    Hu3DModelAttrSet(lbl_1_bss_1C0[1], HU3D_ATTR_DISPOFF);
                }
                Hu3DModelRotSet(lbl_1_bss_218, 0.0f, 0.0f, lbl_1_data_3E8[lbl_1_bss_1E0]);
            }
            else {
                for (i = 0; i < lbl_1_data_0[lbl_1_bss_1E4 + lbl_1_bss_1C4]; i++) {
                    if (lbl_1_bss_1E0 == 119) {
                        if (lbl_1_data_50[lbl_1_bss_1E4 + lbl_1_bss_1C4][i] == 1) {
                            Hu3DModelAttrReset(lbl_1_bss_1FC[1][i], HU3D_MOTATTR_PAUSE);
                        }
                        else if (lbl_1_data_50[lbl_1_bss_1E4 + lbl_1_bss_1C4][i] == 2) {
                            Hu3DModelAttrReset(lbl_1_bss_1FC[1][i], HU3D_MOTATTR_SHAPE_PAUSE);
                        }
                        Hu3DModelAttrReset(lbl_1_bss_1C0[0], HU3D_ATTR_DISPOFF);
                    }
                    if (lbl_1_bss_1E0 == 109) {
                        Hu3DModelAttrReset(lbl_1_bss_1FC[1][i], HU3D_ATTR_DISPOFF);
                        Hu3DModelAttrSet(lbl_1_bss_1C0[0], HU3D_ATTR_DISPOFF);
                        switch (lbl_1_data_398[lbl_1_bss_1E4 + lbl_1_bss_1C4]) {
                            case 5:
                                if (i > 3) {
                                    Hu3DModelAttrSet(lbl_1_bss_1FC[1][i], HU3D_ATTR_DISPOFF);
                                }
                                break;
                            case 12:
                                if (i > 3) {
                                    Hu3DModelAttrSet(lbl_1_bss_1FC[1][i], HU3D_ATTR_DISPOFF);
                                }
                                break;
                        }
                    }
                    if (lbl_1_bss_224 == 6) {
                        Hu3DModelRotSet(lbl_1_bss_1FC[1][i], 0.0f, 0.0f, -lbl_1_data_3E8[lbl_1_bss_1E0]);
                    }
                    else if (lbl_1_bss_224 == 7) {
                        Hu3DModelRotSet(lbl_1_bss_1FC[1][i], 0.0f, 0.0f, lbl_1_data_3E8[lbl_1_bss_1E0]);
                    }
                }
                if (lbl_1_data_398[lbl_1_bss_1E4 + lbl_1_bss_1C4] == 2) {
                    if (lbl_1_bss_1E0 <= 33) {
                        Hu3DModelLayerSet(lbl_1_bss_1FC[1][1], 7);
                    }
                    else {
                        Hu3DModelLayerSet(lbl_1_bss_1FC[1][1], 2);
                    }
                    if (lbl_1_bss_1E0 < 45) {
                        Hu3DModelLayerSet(lbl_1_bss_1FC[1][3], 5);
                        Hu3DModelLayerSet(lbl_1_bss_1FC[1][4], 4);
                    }
                    else {
                        Hu3DModelLayerSet(lbl_1_bss_1FC[1][3], 4);
                        Hu3DModelLayerSet(lbl_1_bss_1FC[1][4], 5);
                    }
                    if (lbl_1_bss_1E0 < 70) {
                        Hu3DModelLayerSet(lbl_1_bss_1FC[1][5], 6);
                    }
                    else {
                        Hu3DModelLayerSet(lbl_1_bss_1FC[1][5], 3);
                    }
                }
                if (lbl_1_data_398[lbl_1_bss_1E4 + lbl_1_bss_1C4] == 8) {
                    if (lbl_1_bss_1E0 < 35) {
                        Hu3DModelLayerSet(lbl_1_bss_1FC[1][1], 4);
                        Hu3DModelLayerSet(lbl_1_bss_1FC[1][4], 3);
                    }
                    else {
                        Hu3DModelLayerSet(lbl_1_bss_1FC[1][1], 3);
                        Hu3DModelLayerSet(lbl_1_bss_1FC[1][4], 4);
                    }
                }
            }
            sign = (lbl_1_bss_224 == 6) ? 1 : -1;
            for (i = 0; i < lbl_1_data_0[lbl_1_bss_1E4]; i++) {
                Hu3DModelRotSet(lbl_1_bss_1FC[0][i], 0.0f, 0.0f, sign * (90.0f - lbl_1_data_3E8[lbl_1_bss_1E0]));
                if (lbl_1_bss_1E0 == 10) {
                    Hu3DModelAttrSet(lbl_1_bss_1FC[0][i], HU3D_ATTR_DISPOFF);
                    Hu3DModelAttrReset(lbl_1_bss_1C0[0], HU3D_ATTR_DISPOFF);
                }
                if (lbl_1_bss_1E0 == 0) {
                    Hu3DModelAttrSet(lbl_1_bss_1C0[0], HU3D_ATTR_DISPOFF);
                    if (lbl_1_data_50[lbl_1_bss_1E4][i] == 1) {
                        Hu3DModelAttrReset(lbl_1_bss_1FC[0][i], HU3D_MOTATTR_REV);
                        Hu3DModelAttrSet(lbl_1_bss_1FC[0][i], HU3D_MOTATTR_PAUSE);
                    }
                    else if (lbl_1_data_50[lbl_1_bss_1E4][i] == 2) {
                        Hu3DModelAttrReset(lbl_1_bss_1FC[0][i], HU3D_MOTATTR_SHAPE_REV);
                        Hu3DModelAttrSet(lbl_1_bss_1FC[0][i], HU3D_MOTATTR_SHAPE_PAUSE);
                    }
                }
            }
            if (lbl_1_data_398[lbl_1_bss_1E4] == 2) {
                if (lbl_1_bss_1E0 == 90) {
                    Hu3DModelLayerSet(lbl_1_bss_1FC[0][1], 2);
                }
                if (lbl_1_bss_1E0 == 70) {
                    Hu3DModelLayerSet(lbl_1_bss_1FC[0][3], 4);
                    Hu3DModelLayerSet(lbl_1_bss_1FC[0][4], 5);
                }
                if (lbl_1_bss_1E0 == 47) {
                    Hu3DModelLayerSet(lbl_1_bss_1FC[0][5], 3);
                }
            }
            if (lbl_1_data_398[lbl_1_bss_1E4] == 8 && lbl_1_bss_1E0 == 87) {
                Hu3DModelLayerSet(lbl_1_bss_1FC[0][1], 3);
                Hu3DModelLayerSet(lbl_1_bss_1FC[0][4], 4);
            }
            if (lbl_1_bss_1E0 == 0) {
                if (lbl_1_bss_224 == 5) {
                    if (lbl_1_bss_1E4 < 5) {
                        lbl_1_bss_180 = 0;
                        lbl_1_bss_138 = lbl_1_bss_1E4;
                    }
                    else if (lbl_1_bss_1E4 < 15) {
                        lbl_1_bss_180 = 1;
                        lbl_1_bss_138 = lbl_1_bss_1E4 - 5;
                    }
                    else {
                        lbl_1_bss_180 = 2;
                        lbl_1_bss_138 = lbl_1_bss_1E4 - 15;
                    }
                    lbl_1_bss_1E4 = 0;
                    fn_1_3418();
                    fn_1_3734(-1);
                }
                else if (Hu3DMotionEndCheck(lbl_1_bss_1FC[1][0])) {
                    lbl_1_bss_224 = 4;
                    lbl_1_bss_1E4 = lbl_1_bss_1E4 + lbl_1_bss_1C4;
                    fn_1_71E0(1);
                    fn_1_3418();
                }
            }
            break;
        case 8:
            fn_1_3734(0);
            break;
        case 9:
            fn_1_7998();
            break;
    }
}

s32 fn_1_2FCC(s32 dir)
{
    s32 i;
    s32 result = 0;

    if (dir > 0) {
        if (lbl_1_bss_1E4 + 1 == lbl_1_bss_1D4) {
            if (lbl_1_bss_1E8[lbl_1_bss_1E4 + 1] != 0xFF) {
                result = 1;
            }
        }
        else {
            for (i = lbl_1_bss_1E4 + 1; i <= lbl_1_bss_1D4; i++) {
                if (lbl_1_bss_1E8[i] != 0xFF) {
                    result = i - lbl_1_bss_1E4;
                    break;
                }
            }
        }
    }
    else if (dir < 0) {
        if (lbl_1_bss_1E4 - 1 == lbl_1_bss_1D8) {
            if (lbl_1_bss_1E8[lbl_1_bss_1E4 - 1] != 0xFF) {
                result = -1;
            }
        }
        else {
            for (i = lbl_1_bss_1E4 - 1; i >= lbl_1_bss_1D8; i--) {
                if (lbl_1_bss_1E8[i] != 0xFF) {
                    result = i - lbl_1_bss_1E4;
                    break;
                }
            }
        }
    }
    return result;
}

void fn_1_3154(s32 ofs)
{
    s32 i;
    s32 j;
    s32 page;
    s32 side;
    s32 fileOfs = 0;

    side = (ofs == 0) ? 0 : 1;
    page = lbl_1_bss_1E4 + ofs;
    if (page > 0) {
        for (j = 0; j < page; j++) {
            fileOfs += lbl_1_data_0[j];
        }
    }
    for (i = 0; i < 7; i++) {
        if (i >= lbl_1_data_0[page]) {
            lbl_1_bss_1FC[side][i] = -1;
            continue;
        }
        lbl_1_bss_1FC[side][i] = Hu3DModelCreate(HuDataSelHeapReadNum(DATA_miraclebook + fileOfs + i + 8, HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelCameraSet(lbl_1_bss_1FC[side][i], HU3D_CAM0);
        Hu3DModelPosSet(lbl_1_bss_1FC[side][i], 0.0f, -65.0f, 0.0f);
        Hu3DModelRotSet(lbl_1_bss_1FC[side][i], 0.0f, 0.0f, -90.0f);
        if (lbl_1_data_50[page][i] == 1) {
            Hu3DModelAttrSet(lbl_1_bss_1FC[side][i], HU3D_MOTATTR_PAUSE);
        }
        else if (lbl_1_data_50[page][i] == 2) {
            Hu3DModelAttrSet(lbl_1_bss_1FC[side][i], HU3D_MOTATTR_SHAPE_PAUSE);
        }
        Hu3DModelLayerSet(lbl_1_bss_1FC[side][i], lbl_1_data_280[page][i]);
        Hu3DModelAttrSet(lbl_1_bss_1FC[side][i], HU3D_ATTR_DISPOFF);
    }
}

void fn_1_3418(void)
{
    s32 i;
    for (i = 0; i < 7; i++) {
        if (lbl_1_bss_1FC[0][i] != -1) {
            Hu3DModelKill(lbl_1_bss_1FC[0][i]);
        }
        lbl_1_bss_1FC[0][i] = lbl_1_bss_1FC[1][i];
        lbl_1_bss_1FC[1][i] = -1;
    }
}

void fn_1_34C4(void)
{
    OMOBJ *obj;

    obj = omAddObjEx(lbl_1_bss_74, OM_OUTVIEW_PRIO, 0, 0, -1, omOutViewMulti);
    omOutViewMultiCntSet(obj, 2);
    Hu3DCameraCreate(HU3D_CAM0);
    Hu3DCameraViewportSet(HU3D_CAM0, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraPerspectiveSet(HU3D_CAM0, 35.259f, 20.0f, 30000.0f, 1.2f);
    Hu3DCameraCreate(HU3D_CAM1);
    Hu3DCameraViewportSet(HU3D_CAM1, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraPerspectiveSet(HU3D_CAM1, 35.259f, 20.0f, 30000.0f, 1.2f);
    lbl_1_bss_1A4.center = (HuVecF) { 0.0f, 0.0f, 0.0f };
    lbl_1_bss_1A4.rot = (HuVecF) { -25.0f, 0.0f, 0.0f };
    lbl_1_bss_1A4.zoom = 701.8f;
    omCameraViewSetMulti(HU3D_CAM0, &lbl_1_bss_1A4);
    omCameraViewSetMulti(HU3D_CAM1, &lbl_1_bss_1A4);
    lbl_1_bss_1A0 = 0;
    lbl_1_bss_19C = 0.0f;
}

void fn_1_3734(s32 dir)
{
    if (lbl_1_bss_1A0 == 0) {
        lbl_1_bss_1A0 = dir;
        lbl_1_bss_224 = 8;
        return;
    }
    if (0.0f == lbl_1_bss_19C) {
        if (lbl_1_bss_1A0 == 1) {
            lbl_1_bss_1A4.zoom = 745.9f;
            omCameraViewMoveSimpleMulti(HU3D_CAM0 | HU3D_CAM1, &lbl_1_bss_1A4, 50);
        }
        else if (lbl_1_bss_1A0 == -1) {
            lbl_1_bss_1A4.zoom = 701.8f;
            omCameraViewMoveSimpleMulti(HU3D_CAM0 | HU3D_CAM1, &lbl_1_bss_1A4, 50);
        }
    }
    lbl_1_bss_19C += 1.8f;
    if (lbl_1_bss_19C > 90.0f) {
        lbl_1_bss_19C = 90.0f;
    }
    if (lbl_1_bss_1A0 == 1) {
        lbl_1_bss_184[1] = (86.0f + lbl_1_bss_11C) * HuSin(lbl_1_bss_19C);
        lbl_1_bss_184[2] = 0.0 * HuSin(lbl_1_bss_19C);
        lbl_1_bss_184[3] = 55.0 * HuSin(lbl_1_bss_19C);
        lbl_1_bss_184[5] = lbl_1_bss_118 * HuSin(lbl_1_bss_19C);
        Hu3DModelPosSet(lbl_1_bss_21A, 0.0f, 21.0f + lbl_1_bss_11C - lbl_1_bss_184[1], -lbl_1_bss_184[2]);
        Hu3DModelRotSet(lbl_1_bss_21A, 55.0f - lbl_1_bss_184[3], 0.0f, lbl_1_bss_118 - lbl_1_bss_184[5]);
        Hu3DModelPosSet(lbl_1_bss_218, 0.0f, 21.0f + lbl_1_bss_11C - lbl_1_bss_184[1], -lbl_1_bss_184[2]);
        Hu3DModelRotSet(lbl_1_bss_218, 55.0f - lbl_1_bss_184[3], 0.0f, lbl_1_bss_118 - lbl_1_bss_184[5]);
        if (90.0f == lbl_1_bss_19C) {
            lbl_1_bss_224 = 2;
            lbl_1_bss_19C = 0.0f;
        }
    }
    else if (lbl_1_bss_1A0 == -1) {
        lbl_1_bss_184[1] = 86.0 * HuSin(lbl_1_bss_19C);
        lbl_1_bss_184[2] = 0.0 * HuSin(lbl_1_bss_19C);
        lbl_1_bss_184[3] = 55.0 * HuSin(lbl_1_bss_19C);
        Hu3DModelPosSet(lbl_1_bss_21A, 0.0f, -65.0f + lbl_1_bss_184[1], lbl_1_bss_184[2]);
        Hu3DModelRotSet(lbl_1_bss_21A, lbl_1_bss_184[3], 0.0f, 0.0f);
        Hu3DModelPosSet(lbl_1_bss_218, 0.0f, -65.0f + lbl_1_bss_184[1], lbl_1_bss_184[2]);
        Hu3DModelRotSet(lbl_1_bss_218, lbl_1_bss_184[3], 0.0f, 0.0f);
        if (90.0f == lbl_1_bss_19C) {
            lbl_1_bss_224 = 2;
            lbl_1_bss_1A0 = 0;
            lbl_1_bss_19C = 0.0f;
            fn_1_71E0(0);
            lbl_1_bss_11C = 0.0f;
            lbl_1_bss_120[2] = lbl_1_bss_120[3] = 0.0f;
        }
    }
}

void fn_1_3E40(void)
{
    lbl_1_bss_19C += 1.5f;
    if (lbl_1_bss_19C > 90.0f) {
        lbl_1_bss_19C = 90.0f;
    }
    lbl_1_bss_184[0] = 100.0 * HuSin(lbl_1_bss_19C);
    lbl_1_bss_184[1] = (-250.0f + lbl_1_bss_11C) * HuSin(lbl_1_bss_19C);
    lbl_1_bss_184[2] = -500.0 * HuSin(lbl_1_bss_19C);
    lbl_1_bss_184[3] = 70.0 * HuSin(lbl_1_bss_19C);
    lbl_1_bss_184[4] = -130.0 * HuSin(lbl_1_bss_19C);
    lbl_1_bss_184[5] = -45.0 * HuSin(lbl_1_bss_19C);
    Hu3DModelPosSet(lbl_1_bss_21A, 100.0f - lbl_1_bss_184[0], 21.0f + (-250.0f + lbl_1_bss_11C) - lbl_1_bss_184[1], -500.0f - lbl_1_bss_184[2]);
    Hu3DModelRotSet(lbl_1_bss_21A, 125.0f - lbl_1_bss_184[3], -130.0f - lbl_1_bss_184[4], -45.0f - lbl_1_bss_184[5]);
    Hu3DModelPosSet(lbl_1_bss_218, 100.0f - lbl_1_bss_184[0], 21.0f + (-250.0f + lbl_1_bss_11C) - lbl_1_bss_184[1], -500.0f - lbl_1_bss_184[2]);
    Hu3DModelRotSet(lbl_1_bss_218, 125.0f - lbl_1_bss_184[3], -130.0f - lbl_1_bss_184[4], -45.0f - lbl_1_bss_184[5]);
}

s32 fn_1_427C(void)
{
    s32 result = 0;

    lbl_1_bss_19C += 1.5f;
    if (lbl_1_bss_19C > 90.0f) {
        lbl_1_bss_19C = 90.0f;
    }
    lbl_1_bss_184[1] = lbl_1_bss_11C * (1.0 - HuSin(lbl_1_bss_19C));
    lbl_1_bss_184[2] = lbl_1_bss_118 * (1.0 - HuSin(lbl_1_bss_19C));
    lbl_1_bss_184[5] = 100.0 * HuSin(lbl_1_bss_19C);
    Hu3DModelPosSet(lbl_1_bss_21A, 0.0f, 21.0f + lbl_1_bss_184[1], 0.0f);
    Hu3DModelRotSet(lbl_1_bss_21A, 55.0f, 0.0f, lbl_1_bss_184[2]);
    Hu3DModelPosSet(lbl_1_bss_218, 0.0f, 21.0f + lbl_1_bss_184[1], 0.0f);
    Hu3DModelRotSet(lbl_1_bss_218, 55.0f, 0.0f, lbl_1_bss_184[2]);
    lbl_1_bss_184[0] = 35.0 * HuSin(lbl_1_bss_19C);
    if (lbl_1_bss_134 == 1) {
        Hu3DModelPosSet(lbl_1_bss_90[0], 0.0f, 86.0f, 5.0f + lbl_1_bss_184[5]);
        Hu3DModelPosSet(lbl_1_bss_90[2], 0.0f, 86.0f, 5.0f + lbl_1_bss_184[5]);
    }
    else if (lbl_1_bss_134 == 2) {
        Hu3DModelPosSet(lbl_1_bss_90[1], 0.0f, -54.0f, 60.0f + lbl_1_bss_184[5]);
        Hu3DModelPosSet(lbl_1_bss_90[2], 0.0f, -54.0f, 60.0f + lbl_1_bss_184[5]);
    }
    Hu3DModelRotSet(lbl_1_bss_90[0], -35.0f + lbl_1_bss_184[0], 0.0f, 0.0f);
    Hu3DModelRotSet(lbl_1_bss_90[1], -35.0f + lbl_1_bss_184[0], 0.0f, 0.0f);
    Hu3DModelRotSet(lbl_1_bss_90[2], -35.0f + lbl_1_bss_184[0], 0.0f, 0.0f);
    if (90.0f == lbl_1_bss_19C) {
        lbl_1_bss_19C = 0.0f;
        result = 1;
    }
    return result;
}

/* @@PART2@@ */

u32 lbl_1_data_6F4[21] = {
    MESSNUM(8, 0x14), MESSNUM(8, 0x00), MESSNUM(8, 0x01), MESSNUM(8, 0x02), MESSNUM(8, 0x03), MESSNUM(8, 0x04),
    MESSNUM(8, 0x05), MESSNUM(8, 0x06), MESSNUM(8, 0x07), MESSNUM(8, 0x08), MESSNUM(8, 0x09), MESSNUM(8, 0x0A),
    MESSNUM(8, 0x0B), MESSNUM(8, 0x0C), MESSNUM(8, 0x0D), MESSNUM(8, 0x0E), MESSNUM(8, 0x0F), MESSNUM(8, 0x10),
    MESSNUM(8, 0x11), MESSNUM(8, 0x12), MESSNUM(8, 0x13)
};
u32 lbl_1_data_748[2] = { MESSNUM(8, 0x15), MESSNUM(8, 0x16) };
u32 lbl_1_data_750[2] = { MESSNUM(1, 0x0E), MESSNUM(1, 0x0F) };


void fn_1_479C(void)
{
    s32 i;
    s32 j;
    float y;

    lbl_1_bss_17A = espEntry(DATANUM(DATA_miraclebook, 0x53), 0, 0);
    espDrawNoSet(lbl_1_bss_17A, 0);
    espPosSet(lbl_1_bss_17A, 288.0f, 220.0f);
    espDispOff(lbl_1_bss_17A);
    espPriSet(lbl_1_bss_17A, 0x200);
    espScaleSet(lbl_1_bss_17A, 60.0f, 37.0f);
    espTPLvlSet(lbl_1_bss_17A, 0.2f);
    lbl_1_bss_178 = espEntry(DATANUM(DATA_miraclebook, 0x54), 0, 0);
    espDrawNoSet(lbl_1_bss_178, 0);
    espPosSet(lbl_1_bss_178, 306.2f, 246.0f);
    espScaleSet(lbl_1_bss_178, 12.4f, 1.0f);
    espTPLvlSet(lbl_1_bss_178, 0.4f);
    espDispOff(lbl_1_bss_178);
    espPriSet(lbl_1_bss_178, 0x100);
    for (i = 0; i < 2; i++) {
        lbl_1_bss_174[i] = espEntry(DATANUM(DATA_miraclebook, 0x51), 0, 0);
        espDrawNoSet(lbl_1_bss_174[i], 0);
        espBankSet(lbl_1_bss_174[i], i);
        espPosSet(lbl_1_bss_174[i], 20.0f + (20.0f + ((i == 0) ? 74.0f : 422.0f)), 95.0f);
        espDispOff(lbl_1_bss_174[i]);
        espPriSet(lbl_1_bss_174[i], 0x100);
        for (j = 0; j < 2; j++) {
            lbl_1_bss_16C[i][j] = espEntry(DATANUM(DATA_miraclebook, 0x52), 0, 0);
            espDrawNoSet(lbl_1_bss_16C[i][j], 0);
            espBankSet(lbl_1_bss_16C[i][j], j + i * 2);
            espPosSet(lbl_1_bss_16C[i][j], 22.0f + (20.0f + ((i == 0) ? 30.0f : 462.0f)), 92.0f);
            espDispOff(lbl_1_bss_16C[i][j]);
            espPriSet(lbl_1_bss_16C[i][j], 0x100);
            if (j == 1) {
                espTPLvlSet(lbl_1_bss_16C[i][j], 0.0f);
            }
        }
    }
    for (i = 0; i < 20; i++) {
        lbl_1_bss_144[i] = espEntry(DATANUM(DATA_miraclebook, 0x50), 0, 0);
        espDrawNoSet(lbl_1_bss_144[i], 0);
        y = (i < 5) ? 266.0f + 24.0f * i : ((i < 15) ? 146.0f + 24.0f * (i - 5) : 146.0f + 24.0f * (i - 15));
        espPosSet(lbl_1_bss_144[i], 118.0f, y - 20.0f);
        espDispOff(lbl_1_bss_144[i]);
        espPriSet(lbl_1_bss_144[i], 0x100);
    }
    lbl_1_bss_180 = 0;
    lbl_1_bss_140 = 0;
    lbl_1_bss_13C = 0;
    lbl_1_bss_138 = 0;
    lbl_1_bss_134 = 0;
    lbl_1_bss_120[0] = lbl_1_bss_120[1] = lbl_1_bss_120[2] = lbl_1_bss_120[3] = 0.0f;
    lbl_1_bss_11C = 0.0f;
    lbl_1_bss_17C = 0;
}

void fn_1_4E94(void)
{
    if (lbl_1_bss_224 == 2) {
        if (lbl_1_bss_1A0 == 0) {
            fn_1_5ED0(1);
            fn_1_4FD4();
            fn_1_5904();
            fn_1_6B8C();
        }
    }
    else {
        fn_1_5ED0(0);
        fn_1_7158();
    }
}

void fn_1_4EFC(void)
{
    s32 i;
    s32 j;

    espKill(lbl_1_bss_17A);
    espKill(lbl_1_bss_178);
    for (i = 0; i < 2; i++) {
        espKill(lbl_1_bss_174[i]);
        for (j = 0; j < 2; j++) {
            espKill(lbl_1_bss_16C[i][j]);
        }
    }
    for (i = 0; i < 20; i++) {
        espKill(lbl_1_bss_144[i]);
    }
}

void fn_1_4FD4(void)
{
    s32 i;
    s32 start;
    s32 end;
    s32 limit;
    float y;

    if (lbl_1_bss_180 == 0) {
        Hu3DModelAttrReset(lbl_1_bss_90[0], HU3D_ATTR_DISPOFF);
        if (lbl_1_bss_138 == -1 || lbl_1_bss_138 == 5) {
            espDispOff(lbl_1_bss_178);
        }
        lbl_1_bss_1E4 = 0;
        if (HuPadDStkRep[0] & PAD_BUTTON_UP) {
            HuAudFXPlay(0x483);
            lbl_1_bss_138--;
            if (lbl_1_bss_138 < -1) {
                lbl_1_bss_138 = 4;
            }
            if (lbl_1_bss_138 == -1) {
                espDispOff(lbl_1_bss_178);
                Hu3DModelPosSet(lbl_1_bss_90[2], 0.0f, 86.0f, 5.0f);
                Hu3DModelAttrReset(lbl_1_bss_90[2], HU3D_ATTR_DISPOFF);
                lbl_1_bss_134 = -1;
            }
            else {
                espDispOn(lbl_1_bss_178);
                Hu3DModelAttrSet(lbl_1_bss_90[2], HU3D_ATTR_DISPOFF);
                lbl_1_bss_134 = 0;
            }
        }
        else if (HuPadDStkRep[0] & PAD_BUTTON_DOWN) {
            HuAudFXPlay(0x483);
            lbl_1_bss_138++;
            if (lbl_1_bss_138 > 5) {
                lbl_1_bss_138 = 0;
            }
            if (lbl_1_bss_138 == 5) {
                espDispOff(lbl_1_bss_178);
                Hu3DModelPosSet(lbl_1_bss_90[2], 0.0f, 86.0f, 5.0f);
                Hu3DModelAttrReset(lbl_1_bss_90[2], HU3D_ATTR_DISPOFF);
                lbl_1_bss_134 = -1;
            }
            else {
                espDispOn(lbl_1_bss_178);
                Hu3DModelAttrSet(lbl_1_bss_90[2], HU3D_ATTR_DISPOFF);
                lbl_1_bss_134 = 0;
            }
        }
        y = (267.0f + 24.0f * lbl_1_bss_138) - 1.0f;
        start = 0;
        end = 5;
        lbl_1_bss_1E4 += lbl_1_bss_138;
    }
    else if (lbl_1_bss_180 == 1) {
        lbl_1_bss_1E4 = 5;
        if (HuPadDStkRep[0] & PAD_BUTTON_UP) {
            HuAudFXPlay(0x483);
            lbl_1_bss_138--;
            if (lbl_1_bss_138 < 0) {
                lbl_1_bss_138 = 9;
            }
        }
        else if (HuPadDStkRep[0] & PAD_BUTTON_DOWN) {
            HuAudFXPlay(0x483);
            lbl_1_bss_138++;
            if (lbl_1_bss_138 > 9) {
                lbl_1_bss_138 = 0;
            }
        }
        y = (147.0f + 24.0f * lbl_1_bss_138) - 1.0f;
        start = 5;
        end = 15;
        lbl_1_bss_1E4 += lbl_1_bss_138;
        Hu3DModelAttrSet(lbl_1_bss_90[0], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(lbl_1_bss_90[1], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(lbl_1_bss_90[2], HU3D_ATTR_DISPOFF);
        lbl_1_bss_134 = 0;
    }
    else {
        Hu3DModelAttrReset(lbl_1_bss_90[1], HU3D_ATTR_DISPOFF);
        if (lbl_1_bss_138 == -1 || lbl_1_bss_138 == 5) {
            espDispOff(lbl_1_bss_178);
        }
        lbl_1_bss_1E4 = 15;
        if (HuPadDStkRep[0] & PAD_BUTTON_UP) {
            HuAudFXPlay(0x483);
            limit = (lbl_1_bss_130 == 20) ? -1 : 0;
            lbl_1_bss_138--;
            if (lbl_1_bss_138 < limit) {
                lbl_1_bss_138 = 4;
            }
            if (lbl_1_bss_138 == -1) {
                espDispOff(lbl_1_bss_178);
                Hu3DModelPosSet(lbl_1_bss_90[2], 0.0f, -54.0f, 60.0f);
                Hu3DModelAttrReset(lbl_1_bss_90[2], HU3D_ATTR_DISPOFF);
                lbl_1_bss_134 = -2;
            }
            else {
                espDispOn(lbl_1_bss_178);
                Hu3DModelAttrSet(lbl_1_bss_90[2], HU3D_ATTR_DISPOFF);
                lbl_1_bss_134 = 0;
            }
        }
        else if (HuPadDStkRep[0] & PAD_BUTTON_DOWN) {
            HuAudFXPlay(0x483);
            limit = (lbl_1_bss_130 == 20) ? 5 : 4;
            lbl_1_bss_138++;
            if (lbl_1_bss_138 > limit) {
                lbl_1_bss_138 = 0;
            }
            if (lbl_1_bss_138 == 5) {
                espDispOff(lbl_1_bss_178);
                Hu3DModelPosSet(lbl_1_bss_90[2], 0.0f, -54.0f, 60.0f);
                Hu3DModelAttrReset(lbl_1_bss_90[2], HU3D_ATTR_DISPOFF);
                lbl_1_bss_134 = -2;
            }
            else {
                espDispOn(lbl_1_bss_178);
                Hu3DModelAttrSet(lbl_1_bss_90[2], HU3D_ATTR_DISPOFF);
                lbl_1_bss_134 = 0;
            }
        }
        y = (147.0f + 24.0f * lbl_1_bss_138) - 1.0f;
        start = 15;
        end = 20;
        lbl_1_bss_1E4 += lbl_1_bss_138;
    }
    espPosSet(lbl_1_bss_178, 306.2f, y - 20.0f);
    for (i = 0; i < 20; i++) {
        if (i >= start && i < end && lbl_1_bss_1E8[i] == 0) {
            espDispOn(lbl_1_bss_144[i]);
        }
        else {
            espDispOff(lbl_1_bss_144[i]);
        }
    }
}

void fn_1_5904(void)
{
    s32 time = 30;

    if (lbl_1_bss_13C == 0) {
        if ((HuPadBtnDown[0] & PAD_TRIGGER_R) && lbl_1_bss_180 != 2) {
            lbl_1_bss_140 = time;
            lbl_1_bss_13C = 1;
        }
        else if ((HuPadBtnDown[0] & PAD_TRIGGER_L) && lbl_1_bss_180 != 0) {
            lbl_1_bss_140 = time;
            lbl_1_bss_13C = -1;
        }
        if (lbl_1_bss_13C == 1) {
            espTPLvlSet(lbl_1_bss_16C[1][0], 0.0f);
            espTPLvlSet(lbl_1_bss_16C[1][1], 1.0f);
        }
        else if (lbl_1_bss_13C == -1) {
            espTPLvlSet(lbl_1_bss_16C[0][0], 0.0f);
            espTPLvlSet(lbl_1_bss_16C[0][1], 1.0f);
        }
        if (lbl_1_bss_13C != 0) {
            HuAudFXPlay(0x48A);
        }
    }
    else {
        if (lbl_1_bss_140 == time / 2) {
            if (lbl_1_bss_13C == 1) {
                espTPLvlSet(lbl_1_bss_16C[1][0], 1.0f);
                espTPLvlSet(lbl_1_bss_16C[1][1], 0.0f);
            }
            else if (lbl_1_bss_13C == -1) {
                espTPLvlSet(lbl_1_bss_16C[0][0], 1.0f);
                espTPLvlSet(lbl_1_bss_16C[0][1], 0.0f);
            }
        }
        if (--lbl_1_bss_140 == 0) {
            if (lbl_1_bss_13C == 1) {
                lbl_1_bss_180++;
                if (lbl_1_bss_180 > 2) {
                    lbl_1_bss_180 = 2;
                }
            }
            else if (lbl_1_bss_13C == -1) {
                lbl_1_bss_180--;
                if (lbl_1_bss_180 < 0) {
                    lbl_1_bss_180 = 0;
                }
            }
            lbl_1_bss_13C = 0;
            espPosSet(lbl_1_bss_178, 306.2f, ((lbl_1_bss_180 == 0) ? 266.0f : 146.0f) - 20.0f);
            lbl_1_bss_138 = 0;
        }
    }
    if (lbl_1_bss_180 == 0) {
        espColorSet(lbl_1_bss_174[0], 0x80, 0x80, 0x80);
        espColorSet(lbl_1_bss_174[1], 0xFF, 0xFF, 0xFF);
        espColorSet(lbl_1_bss_16C[0][0], 0x80, 0x80, 0x80);
        espColorSet(lbl_1_bss_16C[0][1], 0x80, 0x80, 0x80);
        espColorSet(lbl_1_bss_16C[1][0], 0xFF, 0xFF, 0xFF);
        espColorSet(lbl_1_bss_16C[1][1], 0xFF, 0xFF, 0xFF);
    }
    else if (lbl_1_bss_180 == 1) {
        espColorSet(lbl_1_bss_174[0], 0xFF, 0xFF, 0xFF);
        espColorSet(lbl_1_bss_174[1], 0xFF, 0xFF, 0xFF);
        espColorSet(lbl_1_bss_16C[0][0], 0xFF, 0xFF, 0xFF);
        espColorSet(lbl_1_bss_16C[0][1], 0xFF, 0xFF, 0xFF);
        espColorSet(lbl_1_bss_16C[1][0], 0xFF, 0xFF, 0xFF);
        espColorSet(lbl_1_bss_16C[1][1], 0xFF, 0xFF, 0xFF);
    }
    else {
        espColorSet(lbl_1_bss_174[0], 0xFF, 0xFF, 0xFF);
        espColorSet(lbl_1_bss_174[1], 0x80, 0x80, 0x80);
        espColorSet(lbl_1_bss_16C[0][0], 0xFF, 0xFF, 0xFF);
        espColorSet(lbl_1_bss_16C[0][1], 0xFF, 0xFF, 0xFF);
        espColorSet(lbl_1_bss_16C[1][0], 0x80, 0x80, 0x80);
        espColorSet(lbl_1_bss_16C[1][1], 0x80, 0x80, 0x80);
    }
}

void fn_1_5ED0(s32 dispF)
{
    s32 i;
    s32 j;

    if (dispF) {
        espDispOn(lbl_1_bss_17A);
        espDispOn(lbl_1_bss_178);
        for (i = 0; i < 2; i++) {
            espDispOn(lbl_1_bss_174[i]);
            for (j = 0; j < 2; j++) {
                espDispOn(lbl_1_bss_16C[i][j]);
            }
        }
        for (i = 0; i < 20; i++) {
            espDispOn(lbl_1_bss_144[i]);
        }
    }
    else {
        espDispOff(lbl_1_bss_17A);
        espDispOff(lbl_1_bss_178);
        for (i = 0; i < 2; i++) {
            espDispOff(lbl_1_bss_174[i]);
            for (j = 0; j < 2; j++) {
                espDispOff(lbl_1_bss_16C[i][j]);
            }
        }
        for (i = 0; i < 20; i++) {
            espDispOff(lbl_1_bss_144[i]);
        }
        if (lbl_1_bss_224 != 9) {
            Hu3DModelAttrSet(lbl_1_bss_90[0], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrSet(lbl_1_bss_90[1], HU3D_ATTR_DISPOFF);
        }
    }
}

void fn_1_60A4(void)
{
    s32 i;

    if (lbl_1_bss_224 == 0) {
        lbl_1_bss_120[2] += 2.0f;
        if (lbl_1_bss_120[2] > 360.0f) {
            lbl_1_bss_120[2] -= 360.0f;
        }
        lbl_1_bss_11C = 10.0 * sin(M_PI * lbl_1_bss_120[2] / 180.0);
        Hu3DModelPosSet(lbl_1_bss_21A, 100.0f, 21.0f + (-250.0f + lbl_1_bss_11C), -500.0f);
        Hu3DModelPosSet(lbl_1_bss_218, 100.0f, 21.0f + (-250.0f + lbl_1_bss_11C), -500.0f);
    }
    if (lbl_1_bss_224 == 2 && lbl_1_bss_1A0 == 0) {
        lbl_1_bss_120[0] += 5.0f;
        if (lbl_1_bss_120[0] > 360.0f) {
            lbl_1_bss_120[0] -= 360.0f;
        }
        for (i = 0; i < 20; i++) {
            espZRotSet(lbl_1_bss_144[i], 10.0 * sin(M_PI * lbl_1_bss_120[0] / 180.0));
        }
        if (lbl_1_bss_134 == 0) {
            lbl_1_bss_120[1] += 2.0f;
            if (lbl_1_bss_120[1] > 360.0f) {
                lbl_1_bss_120[1] -= 360.0f;
            }
            if (lbl_1_bss_180 == 2 && lbl_1_bss_130 < 20) {
                lbl_1_bss_120[1] = 0.0f;
            }
            Hu3DModelRotSet(lbl_1_bss_90[0], -35.0f, 0.0f, 3.0 * sin(M_PI * lbl_1_bss_120[1] / 180.0));
            Hu3DModelRotSet(lbl_1_bss_90[1], -35.0f, 0.0f, 3.0 * sin(M_PI * lbl_1_bss_120[1] / 180.0));
            Hu3DModelRotSet(lbl_1_bss_90[2], -35.0f, 0.0f, 3.0 * sin(M_PI * lbl_1_bss_120[1] / 180.0));
            lbl_1_bss_84 = 1.0f;
            Hu3DModelScaleSet(lbl_1_bss_90[0], lbl_1_bss_84, lbl_1_bss_84, 1.0f);
            Hu3DModelScaleSet(lbl_1_bss_90[1], lbl_1_bss_84, lbl_1_bss_84, 1.0f);
            Hu3DModelScaleSet(lbl_1_bss_90[2], lbl_1_bss_84, lbl_1_bss_84, 1.0f);
        }
        else {
            lbl_1_bss_120[1] = 0.0f;
            Hu3DModelRotSet(lbl_1_bss_90[0], -35.0f, 0.0f, 0.0f);
            Hu3DModelRotSet(lbl_1_bss_90[1], -35.0f, 0.0f, 0.0f);
            Hu3DModelRotSet(lbl_1_bss_90[2], -35.0f, 0.0f, 0.0f);
            lbl_1_bss_84 = 1.2f;
            Hu3DModelScaleSet(lbl_1_bss_90[0], lbl_1_bss_84, lbl_1_bss_84, 1.0f);
            Hu3DModelScaleSet(lbl_1_bss_90[1], lbl_1_bss_84, lbl_1_bss_84, 1.0f);
            Hu3DModelScaleSet(lbl_1_bss_90[2], lbl_1_bss_84, lbl_1_bss_84, 1.0f);
        }
        lbl_1_bss_120[2] += 2.0f;
        if (lbl_1_bss_120[2] > 360.0f) {
            lbl_1_bss_120[2] -= 360.0f;
        }
        lbl_1_bss_11C = 2.0 * sin(M_PI * lbl_1_bss_120[2] / 180.0);
        Hu3DModelPosSet(lbl_1_bss_21A, 0.0f, 21.0f + lbl_1_bss_11C, 0.0f);
        Hu3DModelPosSet(lbl_1_bss_218, 0.0f, 21.0f + lbl_1_bss_11C, 0.0f);
        lbl_1_bss_120[3] += 1.0f;
        if (lbl_1_bss_120[3] > 360.0f) {
            lbl_1_bss_120[3] -= 360.0f;
        }
        lbl_1_bss_118 = 1.5 * sin(M_PI * lbl_1_bss_120[3] / 180.0);
        Hu3DModelRotSet(lbl_1_bss_21A, 55.0f, 0.0f, lbl_1_bss_118);
        Hu3DModelRotSet(lbl_1_bss_218, 55.0f, 0.0f, lbl_1_bss_118);
    }
    HuPrcVSleep();
}

void fn_1_69A8(void)
{
    s32 i;

    for (i = 0; i < 20; i++) {
        lbl_1_bss_B4[i] = -1;
    }
    lbl_1_bss_B0 = 0;
}

void fn_1_69F8(void)
{
    HuVec2f size;
    float y;
    HUWIN *winP;

    HuWinMesMaxSizeGet(1, &size, MESSNUM(8, 0x17));
    size.x = 544.0f;
    y = 360.0f;
    lbl_1_bss_114 = HuWinExCreateFrame(-10000.0f, y, size.x, size.y, -1, 0);
    HuWinAttrSet(lbl_1_bss_114, HUWIN_ATTR_ALIGN_CENTER);
    HuWinExOpen(lbl_1_bss_114);
    HuWinPriSet(lbl_1_bss_114, 0);
    HuWinMesSpeedSet(lbl_1_bss_114, 1);
    HuWinMesSet(lbl_1_bss_114, MESSNUM(8, 0x17));
    winP = &winData[lbl_1_bss_114];
    winP->padMask = HUWIN_PLAYER_1;
    winP->disablePlayer = 14;
    HuWinMesWait(lbl_1_bss_114);
    HuWinExClose(lbl_1_bss_114);
    HuWinExKill(lbl_1_bss_114);
}

void fn_1_6B8C(void)
{
    s32 i;
    u32 mes;
    s32 start;
    s32 end;
    float x;
    float y;
    HuVec2f size;

    fn_1_7158();
    if (lbl_1_bss_180 == 0) {
        start = 0;
        end = 5;
        for (i = start; i < end; i++) {
            mes = (lbl_1_bss_1E8[i] == 0xFF) ? lbl_1_data_6F4[0] : lbl_1_data_6F4[i + 1];
            HuWinMesMaxSizeGet(1, &size, mes);
            x = 140.0f;
            y = 254.0f + 24.0f * (i - start) - 8.0f - 20.0f;
            lbl_1_bss_B4[i] = HuWinCreate(x, y, size.x, size.y, 0);
            HuWinPriSet(lbl_1_bss_B4[i], 0);
            HuWinBGTPLvlSet(lbl_1_bss_B4[i], 0.0f);
            HuWinMesSpeedSet(lbl_1_bss_B4[i], 0);
            HuWinMesSet(lbl_1_bss_B4[i], mes);
        }
        mes = lbl_1_data_748[0];
        HuWinMesMaxSizeGet(1, &size, mes);
        x = 240.0f;
        y = 127.0f;
        lbl_1_bss_B4[20] = HuWinCreate(x, y, size.x, size.y, 0);
        HuWinPriSet(lbl_1_bss_B4[20], 0);
        HuWinBGTPLvlSet(lbl_1_bss_B4[20], 0.0f);
        HuWinMesSpeedSet(lbl_1_bss_B4[20], 0);
        HuWinMesSet(lbl_1_bss_B4[20], mes);
    }
    else {
        if (lbl_1_bss_180 == 1) {
            start = 5;
            end = 15;
        }
        else {
            start = 15;
            end = 20;
        }
        for (i = start; i < end; i++) {
            mes = (lbl_1_bss_1E8[i] == 0xFF) ? lbl_1_data_6F4[0] : lbl_1_data_6F4[i + 1];
            HuWinMesMaxSizeGet(1, &size, mes);
            x = 140.0f;
            y = 134.0f + 24.0f * (i - start) - 8.0f - 20.0f;
            lbl_1_bss_B4[i] = HuWinCreate(x, y, size.x, size.y, 0);
            HuWinPriSet(lbl_1_bss_B4[i], 0);
            HuWinBGTPLvlSet(lbl_1_bss_B4[i], 0.0f);
            HuWinMesSpeedSet(lbl_1_bss_B4[i], 0);
            HuWinMesSet(lbl_1_bss_B4[i], mes);
        }
        if (lbl_1_bss_180 == 2) {
            mes = lbl_1_data_748[1];
            HuWinMesMaxSizeGet(1, &size, mes);
            x = 240.0f;
            y = 297.0f;
            lbl_1_bss_B4[21] = HuWinCreate(x, y, size.x, size.y, 0);
            HuWinPriSet(lbl_1_bss_B4[21], 0);
            HuWinBGTPLvlSet(lbl_1_bss_B4[21], 0.0f);
            HuWinMesSpeedSet(lbl_1_bss_B4[21], 0);
            HuWinMesSet(lbl_1_bss_B4[21], mes);
        }
    }
}

void fn_1_7158(void)
{
    s32 i;

    for (i = 0; i < 22; i++) {
        if (lbl_1_bss_B4[i] != -1) {
            HuWinKill(lbl_1_bss_B4[i]);
            lbl_1_bss_B4[i] = -1;
        }
    }
}

void fn_1_71E0(s32 no)
{
    HuVec2f size;
    float x;
    float y;

    HuWinMesMaxSizeGet(1, &size, lbl_1_data_750[no]);
    x = -10000.0f;
    y = 440.0f - size.y;
    lbl_1_bss_110 = HuWinCreate(x, y, size.x, size.y, 0);
    HuWinPriSet(lbl_1_bss_110, 0);
    HuWinBGTPLvlSet(lbl_1_bss_110, 0.0f);
    HuWinMesSpeedSet(lbl_1_bss_110, 0);
    HuWinMesSet(lbl_1_bss_110, lbl_1_data_750[no]);
}

void fn_1_7324(void)
{
    HuWinKill(lbl_1_bss_110);
}

s32 fn_1_7354(void)
{
    HUWIN *winP;
    s32 choice = -1;
    HuVec2f size;
    float x;
    float y;

    if (((lbl_1_bss_224 == 2 && lbl_1_bss_13C == 0) || (lbl_1_bss_224 == 4 && lbl_1_bss_1DC == 0)) && (HuPadBtnDown[0] & PAD_BUTTON_X)) {
        HuAudFXPlay(3);
        HuWinMesMaxSizeGet(1, &size, MESSNUM(8, 0x18));
        x = -10000.0f;
        y = 240.0f - size.y;
        lbl_1_bss_10C = HuWinCreate(x, y, size.x, size.y, 0);
        HuWinAttrSet(lbl_1_bss_10C, HUWIN_ATTR_ALIGN_CENTER);
        HuWinPriSet(lbl_1_bss_10C, 0);
        HuWinMesSpeedSet(lbl_1_bss_10C, 0);
        HuWinMesSet(lbl_1_bss_10C, MESSNUM(8, 0x18));
        winP = &winData[lbl_1_bss_10C];
        winP->padMask = HUWIN_PLAYER_1;
        winP->disablePlayer = 14;
        choice = HuWinChoiceGet(lbl_1_bss_10C, -1);
        HuWinKill(lbl_1_bss_10C);
        lbl_1_bss_B0 = 1;
    }
    return choice;
}

void fn_1_7560(void)
{
    s16 i;
    ANIMDATA *anim;

    omAddObjEx(lbl_1_bss_74, 4096, 16, 16, -1, fn_1_92B4);
    Hu3DParManInit();
    lbl_1_bss_90[0] = Hu3DModelCreateData(DATANUM(DATA_miraclebook, 0x03));
    Hu3DModelCameraSet(lbl_1_bss_90[0], HU3D_CAM0);
    Hu3DModelPosSet(lbl_1_bss_90[0], 0.0f, 86.0f, 5.0f);
    Hu3DModelRotSet(lbl_1_bss_90[0], -35.0f, 0.0f, 0.0f);
    Hu3DModelLayerSet(lbl_1_bss_90[0], 5);
    Hu3DModelAttrSet(lbl_1_bss_90[0], HU3D_MOTATTR_LOOP);
    Hu3DModelAttrSet(lbl_1_bss_90[0], HU3D_ATTR_DISPOFF);
    lbl_1_bss_90[1] = Hu3DModelCreateData(DATANUM(DATA_miraclebook, 0x04));
    Hu3DModelCameraSet(lbl_1_bss_90[1], HU3D_CAM0);
    Hu3DModelPosSet(lbl_1_bss_90[1], 0.0f, -54.0f, 60.0f);
    Hu3DModelRotSet(lbl_1_bss_90[1], -35.0f, 0.0f, 0.0f);
    Hu3DModelLayerSet(lbl_1_bss_90[1], 5);
    Hu3DModelAttrSet(lbl_1_bss_90[1], HU3D_MOTATTR_LOOP);
    Hu3DModelAttrSet(lbl_1_bss_90[1], HU3D_ATTR_DISPOFF);
    lbl_1_bss_90[2] = Hu3DModelCreateData(DATANUM(DATA_miraclebook, 0x05));
    Hu3DModelCameraSet(lbl_1_bss_90[2], HU3D_CAM0);
    Hu3DModelPosSet(lbl_1_bss_90[2], 0.0f, 86.0f, 5.0f);
    Hu3DModelRotSet(lbl_1_bss_90[2], -35.0f, 0.0f, 0.0f);
    Hu3DModelLayerSet(lbl_1_bss_90[2], 5);
    Hu3DModelAttrSet(lbl_1_bss_90[2], HU3D_ATTR_DISPOFF);
    lbl_1_bss_8C = 0;
    anim = HuSprAnimDataRead(DATANUM(DATA_effect, 0));
    for (i = 0; i < 5; i++) {
        lbl_1_bss_68[i] = Hu3DParManCreate(anim, 100, &lbl_1_data_5C8);
        Hu3DParManAttrSet(lbl_1_bss_68[i], 100);
        Hu3DParticleBlendModeSet(Hu3DParManModelIDGet(lbl_1_bss_68[i]), 1);
        Hu3DParManRotSet(lbl_1_bss_68[i], 90.0f, 0.0f, 0.0f);
        Hu3DModelCameraSet(Hu3DParManModelIDGet(lbl_1_bss_68[i]), HU3D_CAM1);
        Hu3DModelLayerSet(Hu3DParManModelIDGet(lbl_1_bss_68[i]), 4);
        Hu3DParManAttrSet(lbl_1_bss_68[i], 1);
    }
}

void fn_1_7998(void)
{
    float r;
    s32 done;
    s32 result;

    switch (lbl_1_bss_8C) {
        case 0:
            fn_1_5ED0(0);
            fn_1_7158();
            fn_1_7324();
            done = 0;
            lbl_1_bss_19C += 1.5f;
            if (lbl_1_bss_19C > 90.0f) {
                lbl_1_bss_19C = 90.0f;
            }
            lbl_1_bss_184[1] = lbl_1_bss_11C * (1.0 - sin(M_PI * lbl_1_bss_19C / 180.0));
            lbl_1_bss_184[2] = lbl_1_bss_118 * (1.0 - sin(M_PI * lbl_1_bss_19C / 180.0));
            lbl_1_bss_184[5] = 100.0 * sin(M_PI * lbl_1_bss_19C / 180.0);
            Hu3DModelPosSet(lbl_1_bss_21A, 0.0f, 21.0f + lbl_1_bss_184[1], 0.0f);
            Hu3DModelRotSet(lbl_1_bss_21A, 55.0f, 0.0f, lbl_1_bss_184[2]);
            Hu3DModelPosSet(lbl_1_bss_218, 0.0f, 21.0f + lbl_1_bss_184[1], 0.0f);
            Hu3DModelRotSet(lbl_1_bss_218, 55.0f, 0.0f, lbl_1_bss_184[2]);
            lbl_1_bss_184[0] = 35.0 * sin(M_PI * lbl_1_bss_19C / 180.0);
            if (lbl_1_bss_134 == 1) {
                Hu3DModelPosSet(lbl_1_bss_90[0], 0.0f, 86.0f, 5.0f + lbl_1_bss_184[5]);
                Hu3DModelPosSet(lbl_1_bss_90[2], 0.0f, 86.0f, 5.0f + lbl_1_bss_184[5]);
            }
            else if (lbl_1_bss_134 == 2) {
                Hu3DModelPosSet(lbl_1_bss_90[1], 0.0f, -54.0f, 60.0f + lbl_1_bss_184[5]);
                Hu3DModelPosSet(lbl_1_bss_90[2], 0.0f, -54.0f, 60.0f + lbl_1_bss_184[5]);
            }
            Hu3DModelRotSet(lbl_1_bss_90[0], -35.0f + lbl_1_bss_184[0], 0.0f, 0.0f);
            Hu3DModelRotSet(lbl_1_bss_90[1], -35.0f + lbl_1_bss_184[0], 0.0f, 0.0f);
            Hu3DModelRotSet(lbl_1_bss_90[2], -35.0f + lbl_1_bss_184[0], 0.0f, 0.0f);
            if (90.0f == lbl_1_bss_19C) {
                lbl_1_bss_19C = 0.0f;
                done = 1;
            }
            result = done;
            if (!result) {
                return;
            }
            lbl_1_bss_8C++;
            lbl_1_bss_78.x = lbl_1_bss_78.y = lbl_1_bss_78.z = 0.0f;
            lbl_1_bss_88 = 1.0f;
            HuAudFXPlay(0x48B);
            break;
        case 1:
            lbl_1_bss_78.x += 2.0f;
            if (lbl_1_bss_78.x > 180.1f) {
                lbl_1_bss_78.x = 180.1f;
            }
            lbl_1_bss_78.y += 1.0f;
            if (lbl_1_bss_78.y > 90.0f) {
                lbl_1_bss_78.y = 90.0f;
            }
            if (lbl_1_bss_78.x >= 90.0f) {
                lbl_1_bss_78.z += 1.5f;
                if (lbl_1_bss_78.z > 90.0f) {
                    lbl_1_bss_78.z = 90.0f;
                }
            }
            if (lbl_1_bss_134 == 1) {
                r = 35.0f;
                Hu3DModelPosSet(lbl_1_bss_90[0], 0.0f, 86.0 - r * sin(M_PI * lbl_1_bss_78.y / 180.0), 105.0 + 100.0 * sin(M_PI * lbl_1_bss_78.x / 180.0));
                Hu3DModelRotSet(lbl_1_bss_90[0], 0.0f, 0.0f, 360.0 * sin(M_PI * lbl_1_bss_78.y / 180.0) + 360.0 * (1.0 - sin(M_PI * (90.0f - lbl_1_bss_78.z) / 180.0)));
                Hu3DModelPosSet(lbl_1_bss_90[2], 0.0f, 86.0 - r * sin(M_PI * lbl_1_bss_78.y / 180.0), 105.0 + 100.0 * sin(M_PI * lbl_1_bss_78.x / 180.0));
                Hu3DModelRotSet(lbl_1_bss_90[2], 0.0f, 0.0f, 360.0 * sin(M_PI * lbl_1_bss_78.y / 180.0) + 360.0 * (1.0 - sin(M_PI * (90.0f - lbl_1_bss_78.z) / 180.0)));
            }
            else if (lbl_1_bss_134 == 2) {
                r = 105.0f;
                Hu3DModelPosSet(lbl_1_bss_90[1], 0.0f, -54.0 + r * sin(M_PI * lbl_1_bss_78.y / 180.0), 160.0 + 40.0 * sin(M_PI * lbl_1_bss_78.x / 180.0));
                Hu3DModelRotSet(lbl_1_bss_90[1], 0.0f, 0.0f, 360.0 * sin(M_PI * lbl_1_bss_78.y / 180.0) + 360.0 * (1.0 - sin(M_PI * (90.0f - lbl_1_bss_78.z) / 180.0)));
                Hu3DModelPosSet(lbl_1_bss_90[2], 0.0f, -54.0 + r * sin(M_PI * lbl_1_bss_78.y / 180.0), 160.0 + 40.0 * sin(M_PI * lbl_1_bss_78.x / 180.0));
                Hu3DModelRotSet(lbl_1_bss_90[2], 0.0f, 0.0f, 360.0 * sin(M_PI * lbl_1_bss_78.y / 180.0) + 360.0 * (1.0 - sin(M_PI * (90.0f - lbl_1_bss_78.z) / 180.0)));
            }
            if (lbl_1_bss_78.x >= 160.0f) {
                lbl_1_bss_88 -= 0.03f;
                if (lbl_1_bss_88 < 0.0f) {
                    lbl_1_bss_88 = 0.0f;
                }
                if (lbl_1_bss_134 == 1) {
                    Hu3DModelTPLvlSet(lbl_1_bss_90[0], lbl_1_bss_88);
                }
                else if (lbl_1_bss_134 == 2) {
                    Hu3DModelTPLvlSet(lbl_1_bss_90[1], lbl_1_bss_88);
                }
                Hu3DModelTPLvlSet(lbl_1_bss_90[2], lbl_1_bss_88);
            }
            fn_1_9718();
            if (lbl_1_bss_78.x > 180.0f) {
                Hu3DParManAttrSet(lbl_1_bss_68[0], 1);
                Hu3DParManAttrSet(lbl_1_bss_68[1], 1);
                Hu3DParManAttrSet(lbl_1_bss_68[2], 1);
                Hu3DParManAttrSet(lbl_1_bss_68[3], 1);
                Hu3DParManAttrSet(lbl_1_bss_68[4], 1);
            }
            if (180.0f == lbl_1_bss_78.x) {
                HuVecF pos = { 0.0f, 0.0f, 0.0f };
                fn_1_9130(0, &pos);
                HuAudFXPlay(0x48C);
            }
            if (90.0f == lbl_1_bss_78.x) {
                lbl_1_bss_1A4.zoom = 100.0f;
                omCameraViewMoveMulti(3, &lbl_1_bss_1A4, 90, 1);
            }
            break;
    }
    if (0.0f == lbl_1_bss_88) {
        lbl_1_bss_17C = 1;
    }
}

void fn_1_8A0C(s16 layerNo)
{
    if (lbl_1_bss_C) {
        GXSetTexCopySrc(0, 0, 640, 480);
        GXSetTexCopyDst(640, 480, GX_TF_RGB565, GX_FALSE);
        GXCopyTex(lbl_1_bss_C, GX_FALSE);
    }
}

void fn_1_8A78(HU3D_DRAW_OBJ *drawObj, HSF_MATERIAL *material)
{
    MBOOK_WORK18 *work;
    HU3D_CAMERA *cameraP;
    Mtx modelMtx;
    Mtx scaleMtx;
    Mtx texMtx;
    Mtx lightMtx;
    Mtx invCamera;
    GXTexObj texObj;
    float transS;

    cameraP = &Hu3DCamera[Hu3DCameraNo];
    work = drawObj->model->hookData;
    work->scroll += work->scrollSpeed;
    GXInitTexObj(&texObj, lbl_1_bss_C, 640, 480, GX_TF_RGB565, GX_CLAMP, GX_CLAMP, GX_FALSE);
    GXInitTexObjLOD(&texObj, GX_LINEAR, GX_LINEAR, 0, 0, 0, GX_FALSE, GX_FALSE, GX_ANISO_1);
    GXLoadTexObj(&texObj, GX_TEXMAP1);
    HuSprTexLoad(lbl_1_bss_10, 0, GX_TEXMAP2, GX_REPEAT, GX_REPEAT, GX_LINEAR);
    HuSprTexLoad(lbl_1_bss_14, 0, GX_TEXMAP3, GX_REPEAT, GX_REPEAT, GX_LINEAR);
    GXSetNumTexGens(3);
    GXSetNumTevStages(2);
    transS = (cameraP->scissorX + cameraP->scissorW / 2.0f) / 640.0f;
    MTXLightPerspective(lightMtx, cameraP->fov, 1.2f, 0.5f, -0.5f, transS, 0.5f);
    MTXInverse(Hu3DCameraMtx, invCamera);
    MTXConcat(invCamera, drawObj->matrix, modelMtx);
    MTXConcat(lightMtx, Hu3DCameraMtx, texMtx);
    MTXConcat(texMtx, modelMtx, texMtx);
    GXLoadTexMtxImm(texMtx, GX_TEXMTX1, GX_MTX3x4);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX3x4, GX_TG_POS, GX_TEXMTX1, GX_FALSE, GX_PTIDENTITY);
    MTXTrans(modelMtx, 0.0f, work->scroll, 0.0f);
    MTXScale(scaleMtx, 0.8f, 0.8f, 1.0f);
    MTXConcat(scaleMtx, modelMtx, texMtx);
    GXLoadTexMtxImm(texMtx, GX_TEXMTX0, GX_MTX2x4);
    GXSetTexCoordGen2(GX_TEXCOORD1, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX0, GX_FALSE, GX_PTIDENTITY);
    GXSetTexCoordGen2(GX_TEXCOORD2, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXSetTevColor(GX_TEVREG0, work->color);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP1, GX_COLOR0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_TEXC);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_KONST);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevOrder(GX_TEVSTAGE1, GX_TEXCOORD1, GX_TEXMAP0, GX_COLOR0);
    GXSetTevColorIn(GX_TEVSTAGE1, GX_CC_ZERO, GX_CC_TEXC, GX_CC_C0, GX_CC_CPREV);
    GXSetTevColorOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE1, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_KONST);
    GXSetTevAlphaOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetNumIndStages(1);
    GXSetIndTexOrder(GX_INDTEXSTAGE0, GX_TEXCOORD1, GX_TEXMAP2);
    GXSetIndTexCoordScale(GX_INDTEXSTAGE0, GX_ITS_1, GX_ITS_1);
    GXSetTevIndWarp(GX_TEVSTAGE0, GX_INDTEXSTAGE0, GX_TRUE, GX_FALSE, GX_ITM_0);
    GXSetIndTexMtx(GX_ITM_0, work->indMtx, -1);
}

void fn_1_8F10(OMOBJ *obj)
{
    MBOOK_WORK18 *work;
    s16 i;
    float t;

    for (i = 0, work = lbl_1_bss_18; i < 2; i++, work++) {
        if (work->time <= 0.0f) {
            continue;
        }
        work->indMtx[0][0] = 0.0f;
        work->indMtx[0][1] = 0.0f;
        work->indMtx[0][2] = (0.09f * work->time) / 120.0f;
        work->indMtx[1][0] = 0.0f;
        work->indMtx[1][1] = 0.0f;
        work->indMtx[1][2] = (0.09f * work->time) / 120.0f;
        work->scrollSpeed = (-0.02f * work->time) / 120.0f;
        t = (work->time - 80.0f) / 40.0f;
        if (t >= 0.0f) {
            work->color.r = 0;
            work->color.g = 16.0f * t;
            work->color.b = 64.0f * t;
        }
        work->time -= 1.0f;
        if (work->time <= 0.0f) {
            Hu3DLayerHookReset(10);
            Hu3DModelAttrSet(obj->mdlId[i], HU3D_ATTR_DISPOFF);
            obj->objFunc = NULL;
        }
    }
}

void fn_1_9130(s16 no, HuVecF *pos)
{
    OMOBJ *obj = lbl_1_bss_8;
    if (obj) {
        if (no >= 2 || no < 0) {
            return;
        }
        lbl_1_bss_18[no].scroll = 0.0f;
        lbl_1_bss_18[no].time = 120.0f;
        Hu3DModelAttrReset(obj->mdlId[no], HU3D_ATTR_DISPOFF);
        Hu3DModelPosSet(obj->mdlId[no], 0.0f, 21.0f, 10.0f);
        Hu3DModelRotSet(obj->mdlId[no], 55.0f, 0.0f, 0.0f);
        Hu3DModelScaleSet(obj->mdlId[no], 1.0f, 1.0f, 1.0f);
        Hu3DLayerHookSet(10, fn_1_8A0C);
        obj->objFunc = fn_1_8F10;
    }
}

void fn_1_92B4(OMOBJ *obj)
{
    s16 i;
    HU3D_MODEL *modelP = NULL;
    omSetStatBit(obj, OM_STAT_MODELPAUSE);
    lbl_1_bss_10 = HuSprAnimDataRead(DATANUM(DATA_miraclebook, 0x56));
    lbl_1_bss_14 = HuSprAnimDataRead(DATANUM(DATA_miraclebook, 0x56));
    lbl_1_bss_C = HuMemDirectMallocNum(HEAP_MODEL, GXGetTexBufferSize(640, 480, GX_TF_RGB565, GX_FALSE, 0), HU_MEMNUM_OVL);
    for (i = 0; i < 2; i++) {
        obj->mdlId[i] = Hu3DModelCreateData(DATANUM(DATA_miraclebook, 0x55));
        Hu3DModelCameraSet(obj->mdlId[i], HU3D_CAM1);
        Hu3DModelLayerSet(obj->mdlId[i], 3);
        Hu3DModelAttrSet(obj->mdlId[i], HU3D_ATTR_DISPOFF);
        Hu3DModelMatHookSet(obj->mdlId[i], fn_1_8A78);
        lbl_1_bss_18[i].indMtx[0][0] = lbl_1_bss_18[i].indMtx[0][1] = lbl_1_bss_18[i].indMtx[0][2] = lbl_1_bss_18[i].indMtx[1][0] = lbl_1_bss_18[i].indMtx[1][1] = lbl_1_bss_18[i].indMtx[1][2] = 0.0f;
        lbl_1_bss_18[i].color = (GXColor) { 0, 16, 64, 16 };
        lbl_1_bss_18[i].scroll = 0.0f;
        lbl_1_bss_18[i].scrollSpeed = 0.0f;
        modelP = &Hu3DData[obj->mdlId[i]];
        modelP->hookData = &lbl_1_bss_18[i];
    }
    obj->objFunc = NULL;
    lbl_1_bss_8 = obj;
}

void fn_1_95B8(void)
{
    OMOBJ *obj = lbl_1_bss_8;
    HU3D_MODEL *modelP = NULL;
    s16 i;
    if (obj) {
        Hu3DLayerHookReset(10);
        for (i = 0; i < 2; i++) {
            modelP = &Hu3DData[obj->mdlId[i]];
            modelP->hookData = NULL;
            Hu3DModelKill(obj->mdlId[i]);
        }
        omDelObjEx(lbl_1_bss_74, obj);
    }
    obj = NULL;
    if (lbl_1_bss_10) {
        HuSprAnimKill(lbl_1_bss_10);
    }
    lbl_1_bss_10 = NULL;
    if (lbl_1_bss_14) {
        HuSprAnimKill(lbl_1_bss_14);
    }
    lbl_1_bss_14 = NULL;
    if (lbl_1_bss_C) {
        HuMemDirectFree(lbl_1_bss_C);
    }
    lbl_1_bss_C = NULL;
}

void fn_1_9718(void)
{
    Mtx mtx;
    Mtx parMtx;
    HuVecF parOfs[5] = { { 0.0f, 0.0f, 0.0f }, { 40.0f, 10.0f, 0.0f }, { -40.0f, 10.0f, 0.0f }, { 20.0f, -40.0f, 0.0f }, { -20.0f, -40.0f, 0.0f } };
    HuVecF parPos;
    HuVecF pos;
    s32 i;

    for (i = 0; i < 5; i++) {
        Hu3DParManAttrReset(lbl_1_bss_68[i], 1);
    }
    if (lbl_1_bss_134 == 1) {
        Hu3DModelObjMtxGet(lbl_1_bss_90[0], "mgbook_siori005-end_shiori_root", mtx);
    }
    else if (lbl_1_bss_134 == 2) {
        Hu3DModelObjMtxGet(lbl_1_bss_90[1], "mgbook_siori6-end_siori_hirahira", mtx);
    }
    Hu3DMtxTransGet(mtx, &pos);
    if (pos.z > 0.0f) {
        for (i = 0; i < 5; i++) {
            MTXTrans(parMtx, parOfs[i].x, parOfs[i].y, parOfs[i].z);
            MTXConcat(mtx, parMtx, parMtx);
            Hu3DMtxTransGet(parMtx, &parPos);
            Hu3DParManPosSet(lbl_1_bss_68[i], parPos.x, parPos.y, parPos.z);
            VECSubtract(&parPos, &pos, &parPos);
            if (parPos.x * parPos.x + parPos.y * parPos.y + parPos.z * parPos.z <= 0.0) {
                parPos.x = parPos.y = parPos.z = 0.0f;
            }
            else {
                VECNormalize(&parPos, &parPos);
            }
            Hu3DParManVecSet(lbl_1_bss_68[i], parPos.x, -0.5f, parPos.z);
        }
    }
    else {
        for (i = 0; i < 5; i++) {
            Hu3DParManAttrSet(lbl_1_bss_68[i], 1);
        }
    }
}

/* @@END@@ */
