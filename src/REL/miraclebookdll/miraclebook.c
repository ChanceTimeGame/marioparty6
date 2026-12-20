/* @@HEAD@@ */
#include "REL/miraclebookdll/miraclebook.h"
#include "math.h"
#include "humath.h"

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

typedef struct MbookWork18_s {
    HuVecF pos; /* 0x00 */
    HuVecF rot; /* 0x0C */
    GXColor color; /* 0x18 */
    float unk1C; /* 0x1C */
    float unk20; /* 0x20 */
    float unk24; /* 0x24 */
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
s16 lbl_1_bss_16C[4];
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
OMOBJ *lbl_1_bss_8C;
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
    s32 seNo;

    switch (lbl_1_bss_224) {
        case 0:
            fn_1_69F8();
            lbl_1_bss_224 = 1;
            break;
        case 1:
            if (0.0f == lbl_1_bss_19C) {
                seNo = HuAudFXPlay(1408);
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
                lbl_1_bss_120[3] = lbl_1_bss_120[2] = 0.0f;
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
                            seNo = HuAudFXPlay(4);
                            break;
                        }
                        fn_1_7324();
                        fn_1_3734(1);
                    }
                    seNo = HuAudFXPlay(2);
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
                seNo = HuAudFXPlay((lbl_1_bss_224 == 5) ? 1410 : 1409);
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
    HuVecF center = { 0.0f, 0.0f, 0.0f };
    HuVecF rot = { -25.0f, 0.0f, 0.0f };

    obj = omAddObjEx(lbl_1_bss_74, OM_OUTVIEW_PRIO, 0, 0, -1, omOutViewMulti);
    omOutViewMultiCntSet(obj, 2);
    Hu3DCameraCreate(HU3D_CAM0);
    Hu3DCameraViewportSet(HU3D_CAM0, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraPerspectiveSet(HU3D_CAM0, 35.259f, 20.0f, 30000.0f, 1.2f);
    Hu3DCameraCreate(HU3D_CAM1);
    Hu3DCameraViewportSet(HU3D_CAM1, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraPerspectiveSet(HU3D_CAM1, 35.259f, 20.0f, 30000.0f, 1.2f);
    lbl_1_bss_1A4.center = center;
    lbl_1_bss_1A4.rot = rot;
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
            lbl_1_bss_120[3] = lbl_1_bss_120[2] = 0.0f;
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
/* @@END@@ */
