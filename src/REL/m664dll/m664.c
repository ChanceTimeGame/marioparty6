/* @@HEAD@@ */
/* Retail calls Hu3DGLightSpotSet(lightId, cutoff, spotFunc) through an old-style declaration */
#define Hu3DGLightSpotSet Hu3DGLightSpotSet_proto
#include "REL/m664dll/m664.h"
#include "math.h"
#undef Hu3DGLightSpotSet
void Hu3DGLightSpotSet();

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

/* .bss comes out in reverse definition order */
s16 lbl_1_bss_94C;
HuVecF lbl_1_bss_940;
HuVecF lbl_1_bss_934;
GXColor lbl_1_bss_930;
s32 lbl_1_bss_924[3];
s16 lbl_1_bss_920;
HuVecF lbl_1_bss_914;
HuVecF lbl_1_bss_908;
GXColor lbl_1_bss_904;
s32 lbl_1_bss_8F8[3];
float lbl_1_bss_8F4;
HuVecF lbl_1_bss_8E8;
s32 lbl_1_bss_8E4;
OM_CAMERA_VIEW lbl_1_bss_8C8;
s32 lbl_1_bss_8C4;
s32 lbl_1_bss_8C0;
s32 lbl_1_bss_8BC;
s32 lbl_1_bss_8AC[4];
s32 lbl_1_bss_8A8;
s16 lbl_1_bss_8A0[4];
s16 lbl_1_bss_89E;
s16 lbl_1_bss_89C;
s16 lbl_1_bss_894[4];
s16 lbl_1_bss_874[16];
s16 lbl_1_bss_870[2];
s16 lbl_1_bss_86E;
s16 lbl_1_bss_86C;
s16 lbl_1_bss_85C[4][2];
s16 lbl_1_bss_85A;
s16 lbl_1_bss_858;
float lbl_1_bss_850[2];
s16 lbl_1_bss_84E;
s16 lbl_1_bss_844[5];
s16 lbl_1_bss_81C[5][4];
s16 lbl_1_bss_7CC[5][4][2];
s16 lbl_1_bss_7CA;
char lbl_1_bss_798[5][10];
float lbl_1_bss_794;
s32 lbl_1_bss_744[5][4];
s32 lbl_1_bss_6F4[5][4];
float lbl_1_bss_6A4[5][4];
s16 lbl_1_bss_69E[3];
s16 lbl_1_bss_674[3][7];
HuVecF lbl_1_bss_578[3][7];
HuVecF lbl_1_bss_47C[3][7];
s16 lbl_1_bss_46C[8];
s16 lbl_1_bss_468[2];
s32 lbl_1_bss_464;
float lbl_1_bss_460;
s16 lbl_1_bss_458[4];
s16 lbl_1_bss_454[2];
M664_OBJ41C lbl_1_bss_41C[1];
s16 lbl_1_bss_418;
HuVecF lbl_1_bss_40C;
float lbl_1_bss_404[2];
s32 lbl_1_bss_3FC[2];
s32 lbl_1_bss_3F8;
M664_OBJ248 lbl_1_bss_248[2][3];
M664_PLAYER lbl_1_bss_C8[4];
M664_COM lbl_1_bss_18[4];
s32 lbl_1_bss_10[2];
s32 lbl_1_bss_C;
s32 lbl_1_bss_8;
OMOBJMAN *lbl_1_bss_4;
s32 lbl_1_bss_0;

MGSEQ_PARAM lbl_1_data_0 = {
    0,
    0,
    fn_1_D8,
    fn_1_27C,
    fn_1_29C,
    fn_1_2BC,
    fn_1_2F8,
    fn_1_318,
    fn_1_34C,
    fn_1_36C,
    fn_1_38C,
};

s32 lbl_1_data_28[7] = {
    0x930000,
    0x930015,
    0x8E00B8,
    0x930022,
    0x8E0078,
    0x930026,
    0x930028,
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
    lbl_1_bss_4 = MgActorObjectSetup();
    MgSeqCreate(&lbl_1_data_0);
}

void fn_1_D8(s16 mode, s16 frameNo)
{
    HuVecF pos = { 0.0f, 5000.0f, 1.0f };
    HuVecF up = { 0.0f, 1.0f, 0.0f };
    HuVecF target = { 0.0f, 0.0f, 0.0f };

    Hu3DCameraCreate(1);
    Hu3DCameraViewportSet(1, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraPerspectiveSet(1, 50.0f, 20.0f, 30000.0f, 1.2f);
    omAddObjEx(lbl_1_bss_4, 32730, 0, 0, -1, omOutView);
    Hu3DShadowCreate(30.0f, 20.0f, 10000.0f);
    Hu3DShadowColSet(0, 0, 0);
    Hu3DShadowTPLvlSet(0.4f);
    Hu3DShadowPosSet(&pos, &up, &target);
    fn_1_3C0();
    lbl_1_bss_0 = 0;
    MgSeqModeNext();
}

void fn_1_27C(s16 mode, s16 frameNo)
{
    fn_1_560();
}

void fn_1_29C(s16 mode, s16 frameNo)
{
    fn_1_8DC();
}

void fn_1_2BC(s16 mode, s16 frameNo)
{
    if (fn_1_4C0()) {
        lbl_1_bss_0 = 0;
        MgSeqModeNext();
    }
}

void fn_1_2F8(s16 mode, s16 frameNo)
{
    fn_1_A08();
}

void fn_1_318(s16 mode, s16 frameNo)
{
    if (fn_1_B74()) {
        MgSeqModeNext();
    } else {
        MgSeqModeChangeOff();
    }
}

void fn_1_34C(s16 mode, s16 frameNo)
{
    fn_1_13DC();
}

void fn_1_36C(s16 mode, s16 frameNo)
{
    fn_1_14C4();
}

void fn_1_38C(s16 mode, s16 frameNo)
{
    HuAudAllStop();
    Hu3DModelAllKill();
    Hu3DLightAllKill();
    omOvlReturnEx(1, 1);
}

const u8 lbl_1_rodata_60[2][3] = { { 5, 4, 5 }, { 5, 4, 5 } };
const u8 lbl_1_rodata_66[2][3] = { { 255, 255, 255 }, { 255, 255, 255 } };
const float lbl_1_rodata_6C[2][3] = { { 0.85f, 0.8f, 0.9f }, { 0.85f, 0.8f, 0.9f } };

void fn_1_3C0(void)
{
    lbl_1_bss_8E4 = (GWMgTimeGet() == 0) ? 0 : 1;
    fn_1_1584();
    fn_1_20B0();
    fn_1_3E74();
    fn_1_2848();
    lbl_1_bss_8C4 = lbl_1_bss_8C0 = 0;
    lbl_1_bss_8BC = 4;
    lbl_1_bss_8AC[0] = lbl_1_bss_8AC[1] = lbl_1_bss_8AC[2] = lbl_1_bss_8AC[3] = 0;
    lbl_1_bss_10[0] = lbl_1_bss_10[1] = -1;
    lbl_1_bss_C = -1;
    HuDataDirClose(DATA_m664);
}

s32 fn_1_4C0(void)
{
    s32 result = 0;

    fn_1_2E08();
    fn_1_4060();
    fn_1_2188();
    MgActorExec();
    fn_1_A428();
    if (!Hu3DMotionEndCheck(lbl_1_bss_86E)) {
        lbl_1_bss_8C0++;
    }
    if (lbl_1_bss_8BC < 2 || lbl_1_bss_8C0 > 4888) {
        result = 1;
    }
    return result;
}

void fn_1_560(void)
{
    s32 i;
    s32 stkX;
    s32 stkY;
    HuVecF pos;

    lbl_1_bss_8C4++;
    if (lbl_1_bss_8C4 > 10) {
        if (lbl_1_bss_8C4 == 11) {
            lbl_1_bss_10[0] = HuAudFXPlay(0x858);
            HuAudFXPlay(0x84E);
        }
        if (lbl_1_bss_8C4 == 110) {
            HuAudFXPlay(0x84F);
        }
        for (i = 0; i < 4; i++) {
            Hu3DMotionSpeedSet(lbl_1_bss_85C[i][0], 1.0f);
            Hu3DModelObjPosGet(lbl_1_bss_85C[i][0], "fook00", &pos);
            Hu3DModelPosSetV(lbl_1_bss_85C[i][1], &pos);
            if (lbl_1_bss_8C4 == 65) {
                Hu3DModelShadowMapSet(lbl_1_bss_85C[i][0]);
            }
            MgPlayerAttrSet(lbl_1_bss_C8[i].player, 1);
            if (lbl_1_bss_8C4 >= 125) {
                if (lbl_1_bss_8C4 == 125) {
                    MgPlayerAttrReset(lbl_1_bss_C8[i].player, 1);
                    MgPlayerPadSet(lbl_1_bss_C8[i].player, 0, 0, 0x100, 0);
                } else {
                    if (!(lbl_1_bss_C8[i].player->actor->colGroundAttr & 0x407F)) {
                        MgPlayerAttrReset(lbl_1_bss_C8[i].player, 1);
                        stkX = (i % 2) ? -50 : 50;
                        stkY = (i / 2) ? 50 : -50;
                        MgPlayerPadSet(lbl_1_bss_C8[i].player, stkX, stkY, 0, 0x100);
                    }
                    if (lbl_1_bss_8AC[i] == 185) {
                        CharMotionShiftSet(lbl_1_bss_C8[i].charNo, lbl_1_bss_C8[i].motId[4], 0.0f, 8.0f, 0);
                        Hu3DModelAttrSet(lbl_1_bss_85C[i][0], HU3D_MOTATTR_REV);
                        if (i == 0) {
                            HuAudFXPlay(0x84E);
                        }
                    }
                }
            }
            lbl_1_bss_8AC[i]++;
        }
    }
    if (lbl_1_bss_8C4 > 135) {
        lbl_1_bss_8C4 = 135;
    }
    lbl_1_bss_8A8 = 118;
    fn_1_640C();
    MgActorExec();
}

void fn_1_8DC(void)
{
    s32 i;

    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_8A8 == 90) {
            CharMotionShiftSet(lbl_1_bss_C8[i].charNo, lbl_1_bss_C8[i].motId[0], 0.0f, 8.0f, 0);
        } else if (lbl_1_bss_8A8 == 0) {
            MgPlayerAttrReset(lbl_1_bss_C8[i].player, 1);
        }
    }
    if (--lbl_1_bss_8A8 < 0) {
        lbl_1_bss_8A8 = 0;
    }
    fn_1_640C();
    MgActorExec();
    if (lbl_1_bss_C == -1) {
        lbl_1_bss_C = HuAudBGMPlay(84);
    }
}

void fn_1_A08(void)
{
    s32 i;

    for (i = 0; i < 4; i++) {
        MgPlayerAttrSet(lbl_1_bss_C8[i].player, 1);
        lbl_1_bss_18[i].type = 0;
    }
    fn_1_2E08();
    fn_1_4060();
    fn_1_2188();
    MgActorExec();
    fn_1_A428();
    if (!Hu3DMotionEndCheck(lbl_1_bss_86E)) {
        lbl_1_bss_8C0++;
    }
    lbl_1_bss_8C4 = 0;
    if (lbl_1_bss_C != -1) {
        HuAudSStreamFadeOut(lbl_1_bss_C, 100);
        lbl_1_bss_C = -1;
    }
    if (lbl_1_bss_10[1] > -1) {
        HuAudFXFadeOut(lbl_1_bss_10[1], 300);
        lbl_1_bss_10[1] = -2;
    }
    if (lbl_1_bss_10[0] != -1) {
        HuAudFXFadeOut(lbl_1_bss_10[0], 300);
        lbl_1_bss_10[0] = -1;
    }
}

s32 fn_1_B74(void)
{
    s32 i;
    s32 result;
    s32 coin;

    result = 0;
    if (lbl_1_bss_10[1] > -1) {
        HuAudFXFadeOut(lbl_1_bss_10[1], 300);
        lbl_1_bss_10[1] = -2;
    }
    if (lbl_1_bss_8C4 == 0) {
        WipeColorSet(255, 255, 255);
        WipeCreate(2, 0, 60);
        lbl_1_bss_8C4 = 1;
    }
    if (WipeCheck() == 0) {
        if (lbl_1_bss_8C4 == 1) {
            WipeColorSet(255, 255, 255);
            WipeCreate(1, 0, 60);
            lbl_1_bss_8C4 = 2;
            fn_1_A8F0();
            for (i = 0; i < 1; i++) {
                lbl_1_bss_41C[i].unk04 = (HuVecF) { 0.0f, 0.0f, 0.0f };
                Hu3DModelPosSetV(lbl_1_bss_41C[i].unk00, &lbl_1_bss_41C[i].unk04);
                Hu3DModelPosSetV(lbl_1_bss_41C[i].unk02, &lbl_1_bss_41C[i].unk04);
                lbl_1_bss_41C[i].unk10 = (HuVecF) { 0.0f, 0.0f, 0.0f };
                Hu3DModelRotSetV(lbl_1_bss_41C[i].unk00, &lbl_1_bss_41C[i].unk10);
                Hu3DModelRotSetV(lbl_1_bss_41C[i].unk02, &lbl_1_bss_41C[i].unk10);
            }
            Hu3DModelPosSet(lbl_1_bss_418, 0.0f, 5.0f, 0.0f);
            Hu3DModelRotSet(lbl_1_bss_418, 0.0f, 0.0f, 0.0f);
            Hu3DModelAttrReset(lbl_1_bss_858, HU3D_ATTR_DISPOFF);
            for (i = 0; i < 4; i++) {
                Hu3DModelShadowSet(lbl_1_bss_C8[i].mdlId);
                Hu3DModelPosSet(lbl_1_bss_C8[i].mdlId, -300.0f + 200.0f * i, 232.0f + lbl_1_bss_41C[0].unk04.y, 0.0f);
                Hu3DModelRotSet(lbl_1_bss_C8[i].mdlId, 0.0f, 0.0f, 0.0f);
                CharMotionSet(lbl_1_bss_C8[i].charNo, lbl_1_bss_C8[i].motId[0]);
                Hu3DModelAttrReset(lbl_1_bss_C8[i].mdlId, HU3D_ATTR_DISPOFF);
                Hu3DModelScaleSet(lbl_1_bss_C8[i].mdlId, 1.0f, 1.0f, 1.0f);
            }
            lbl_1_bss_8C8.center = (HuVecF) { 0.0f, 100.0f, -100.0f };
            lbl_1_bss_8C8.rot = (HuVecF) { -30.0f, 0.0f, 0.0f };
            lbl_1_bss_8C8.zoom = 2250.0f;
            omCameraViewSet(&lbl_1_bss_8C8);
            Hu3DGLightColorSet(lbl_1_bss_94C, 255, 255, 255, 255);
            if (lbl_1_bss_8E4 == 0) {
                Hu3DGLightColorSet(lbl_1_bss_920, 0, 0, 0, 255);
            } else {
                lbl_1_bss_914.y = 1000.0f;
                Hu3DGLightPosSetV(lbl_1_bss_920, &lbl_1_bss_914, &lbl_1_bss_908);
            }
            Hu3DAmbColorSet(1.0f, 1.0f, 1.0f);
            if (lbl_1_bss_8E4 == 0) {
                Hu3DFogClear();
            }
        } else if (lbl_1_bss_8C4 == 2) {
            for (i = 0; i < 4; i++) {
                if (lbl_1_bss_C8[i].unk20 < 2) {
                    CharMotionShiftSet(lbl_1_bss_C8[i].charNo, lbl_1_bss_C8[i].motId[5], 0.0f, 8.0f, 0);
                    coin = 0;
                } else {
                    CharMotionShiftSet(lbl_1_bss_C8[i].charNo, lbl_1_bss_C8[i].motId[6], 0.0f, 8.0f, 0);
                    coin = lbl_1_bss_C8[i].unk20 - 1;
                }
                GWMgCoinBonusSet(i, coin);
            }
            result = 1;
            lbl_1_bss_8C8.zoom = 1500.0f;
            omCameraViewMove(&lbl_1_bss_8C8, 100, 0);
        }
    } else if (lbl_1_bss_8C4 == 1) {
        for (i = 0; i < 4; i++) {
            MgPlayerAttrSet(lbl_1_bss_C8[i].player, 1);
        }
        fn_1_2E08();
        fn_1_4060();
        fn_1_2188();
        MgActorExec();
        fn_1_A428();
        if (!Hu3DMotionEndCheck(lbl_1_bss_86E)) {
            lbl_1_bss_8C0++;
        }
    }
    if (lbl_1_bss_8C4 < 2) {
        return 0;
    }
    fn_1_640C();
    for (i = 0; i < 4; i++) {
        Hu3DModelPosSet(lbl_1_bss_C8[i].mdlId, -300.0f + 200.0f * i, 232.0f + lbl_1_bss_41C[0].unk04.y, 0.0f);
    }
    return result;
}

void fn_1_13DC(void)
{
    s32 i;

    fn_1_640C();
    for (i = 0; i < 4; i++) {
        Hu3DModelPosSet(lbl_1_bss_C8[i].mdlId, -300.0f + 200.0f * i, 232.0f + lbl_1_bss_41C[0].unk04.y, 0.0f);
    }
    if (lbl_1_bss_C == -1) {
        lbl_1_bss_C = HuAudJinglePlay(67);
    }
}

void fn_1_14C4(void)
{
    s32 i;

    fn_1_640C();
    for (i = 0; i < 4; i++) {
        Hu3DModelPosSet(lbl_1_bss_C8[i].mdlId, -300.0f + 200.0f * i, 232.0f + lbl_1_bss_41C[0].unk04.y, 0.0f);
    }
}

void fn_1_1584(void)
{
    lbl_1_bss_8E8.x = lbl_1_rodata_6C[lbl_1_bss_8E4][0];
    lbl_1_bss_8E8.y = lbl_1_rodata_6C[lbl_1_bss_8E4][1];
    lbl_1_bss_8E8.z = lbl_1_rodata_6C[lbl_1_bss_8E4][2];
    Hu3DAmbColorSet(lbl_1_rodata_6C[lbl_1_bss_8E4][0], lbl_1_rodata_6C[lbl_1_bss_8E4][1], lbl_1_rodata_6C[lbl_1_bss_8E4][2]);
    Hu3DFogSet(500.0f, 30000.0f, 5, 0, 10);
    lbl_1_bss_940 = (HuVecF) { 1000.0f, 1000.0f, 5000.0f };
    lbl_1_bss_934 = (HuVecF) { -1.0f, -1.0f, -1.0f };
    lbl_1_bss_930.r = lbl_1_rodata_60[lbl_1_bss_8E4][0];
    lbl_1_bss_930.g = lbl_1_rodata_60[lbl_1_bss_8E4][1];
    lbl_1_bss_930.b = lbl_1_rodata_60[lbl_1_bss_8E4][2];
    lbl_1_bss_930.a = 255;
    lbl_1_bss_94C = Hu3DGLightCreateV(&lbl_1_bss_940, &lbl_1_bss_934, &lbl_1_bss_930);
    lbl_1_bss_924[0] = lbl_1_bss_930.r;
    lbl_1_bss_924[1] = lbl_1_bss_930.g;
    lbl_1_bss_924[2] = lbl_1_bss_930.b;
    Hu3DGLightStaticSet(lbl_1_bss_94C, TRUE);
    Hu3DGLightInfinitytSet(lbl_1_bss_94C);
    lbl_1_bss_914 = (HuVecF) { 0.0f, 700.0f, 0.0f };
    lbl_1_bss_908 = (HuVecF) { 0.0f, -1.0f, 0.0f };
    lbl_1_bss_904.r = lbl_1_rodata_66[lbl_1_bss_8E4][0];
    lbl_1_bss_904.g = lbl_1_rodata_66[lbl_1_bss_8E4][1];
    lbl_1_bss_904.b = lbl_1_rodata_66[lbl_1_bss_8E4][2];
    lbl_1_bss_904.a = 255;
    lbl_1_bss_920 = Hu3DGLightCreateV(&lbl_1_bss_914, &lbl_1_bss_908, &lbl_1_bss_904);
    lbl_1_bss_8F8[0] = lbl_1_bss_904.r;
    lbl_1_bss_8F8[1] = lbl_1_bss_904.g;
    lbl_1_bss_8F8[2] = lbl_1_bss_904.b;
    Hu3DGLightStaticSet(lbl_1_bss_920, TRUE);
    lbl_1_bss_8F4 = 120.0f;
    Hu3DGLightSpotSet(lbl_1_bss_920, lbl_1_bss_8F4, GX_SP_COS);
}

void fn_1_1A70(void)
{
    s32 time = 150;

    lbl_1_bss_924[0] += (255 - lbl_1_rodata_60[lbl_1_bss_8E4][0]) / time;
    if (lbl_1_bss_924[0] > 255) {
        lbl_1_bss_924[0] = 255;
    }
    lbl_1_bss_924[1] += (255 - lbl_1_rodata_60[lbl_1_bss_8E4][1]) / time;
    if (lbl_1_bss_924[1] > 255) {
        lbl_1_bss_924[1] = 255;
    }
    lbl_1_bss_924[2] += (255 - lbl_1_rodata_60[lbl_1_bss_8E4][2]) / time;
    if (lbl_1_bss_924[2] > 255) {
        lbl_1_bss_924[2] = 255;
    }
    lbl_1_bss_930.r = lbl_1_bss_924[0];
    lbl_1_bss_930.g = lbl_1_bss_924[1];
    lbl_1_bss_930.b = lbl_1_bss_924[2];
    Hu3DGLightColorSet(lbl_1_bss_94C, lbl_1_bss_930.r, lbl_1_bss_930.g, lbl_1_bss_930.b, lbl_1_bss_930.a);
    if (lbl_1_bss_8E4 == 0) {
        lbl_1_bss_8F8[0] -= lbl_1_rodata_66[lbl_1_bss_8E4][0] / time;
        if (lbl_1_bss_8F8[0] < 0) {
            lbl_1_bss_8F8[0] = 0;
        }
        lbl_1_bss_8F8[1] -= lbl_1_rodata_66[lbl_1_bss_8E4][1] / time;
        if (lbl_1_bss_8F8[1] < 0) {
            lbl_1_bss_8F8[1] = 0;
        }
        lbl_1_bss_8F8[2] -= lbl_1_rodata_66[lbl_1_bss_8E4][2] / time;
        if (lbl_1_bss_8F8[2] < 0) {
            lbl_1_bss_8F8[2] = 0;
        }
        lbl_1_bss_904.r = lbl_1_bss_8F8[0];
        lbl_1_bss_904.g = lbl_1_bss_8F8[1];
        lbl_1_bss_904.b = lbl_1_bss_8F8[2];
        Hu3DGLightColorSet(lbl_1_bss_920, lbl_1_bss_904.r, lbl_1_bss_904.g, lbl_1_bss_904.b, lbl_1_bss_904.a);
    } else if (lbl_1_bss_914.y < 1000.0f) {
        lbl_1_bss_914.y += 2.5f;
        Hu3DGLightPosSetV(lbl_1_bss_920, &lbl_1_bss_914, &lbl_1_bss_908);
    }
    lbl_1_bss_8E8.x += (1.0f - lbl_1_rodata_6C[lbl_1_bss_8E4][0]) / time;
    if (lbl_1_bss_8E8.x > 1.0f) {
        lbl_1_bss_8E8.x = 1.0f;
    }
    lbl_1_bss_8E8.y += (1.0f - lbl_1_rodata_6C[lbl_1_bss_8E4][1]) / time;
    if (lbl_1_bss_8E8.y > 1.0f) {
        lbl_1_bss_8E8.y = 1.0f;
    }
    lbl_1_bss_8E8.z += (1.0f - lbl_1_rodata_6C[lbl_1_bss_8E4][2]) / time;
    if (lbl_1_bss_8E8.z > 1.0f) {
        lbl_1_bss_8E8.z = 1.0f;
    }
    Hu3DAmbColorSet(lbl_1_bss_8E8.x, lbl_1_bss_8E8.y, lbl_1_bss_8E8.z);
    if (lbl_1_bss_8E4 == 0) {
        Hu3DFogClear();
    }
}

void fn_1_20B0(void)
{
    lbl_1_bss_8C8.center = (HuVecF) { 0.0f, 100.0f, 0.0f };
    lbl_1_bss_8C8.rot = (HuVecF) { -40.0f, 0.0f, 0.0f };
    lbl_1_bss_8C8.zoom = 2155.0f;
    omCameraViewSet(&lbl_1_bss_8C8);
}

void fn_1_2188(void)
{
    switch (lbl_1_bss_8C0) {
        case 148:
            lbl_1_bss_8C8.center = (HuVecF) { 0.0f, 550.0f, 0.0f };
            lbl_1_bss_8C8.rot = (HuVecF) { -15.0f, 0.0f, 0.0f };
            lbl_1_bss_8C8.zoom = 2000.0f;
            omCameraViewMove(&lbl_1_bss_8C8, 200, 3);
            break;
        case 538:
            lbl_1_bss_8C8.center = (HuVecF) { 0.0f, 0.0f, 0.0f };
            lbl_1_bss_8C8.rot = (HuVecF) { -40.0f, 0.0f, 0.0f };
            lbl_1_bss_8C8.zoom = 2500.0f;
            omCameraViewMove(&lbl_1_bss_8C8, 240, 3);
            break;
        case 950:
            lbl_1_bss_8C8.center = (HuVecF) { 0.0f, 100.0f, 0.0f };
            omCameraViewMove(&lbl_1_bss_8C8, 240, 3);
            break;
        case 1538:
            lbl_1_bss_8C8.rot = (HuVecF) { -52.0f, -70.0f, 0.0f };
            omCameraViewMove(&lbl_1_bss_8C8, 400, 3);
            break;
        case 2338:
            lbl_1_bss_8C8.rot = (HuVecF) { -40.0f, 10.0f, 0.0f };
            omCameraViewMove(&lbl_1_bss_8C8, 300, 3);
            break;
        case 2638:
            lbl_1_bss_8C8.center = (HuVecF) { -496.5f, 300.0f, 112.5f };
            lbl_1_bss_8C8.rot = (HuVecF) { -45.5f, -2.7f, 0.0f };
            lbl_1_bss_8C8.zoom = 2545.5f;
            omCameraViewMove(&lbl_1_bss_8C8, 200, 3);
            break;
        case 2938:
            lbl_1_bss_8C8.center = (HuVecF) { 0.0f, 300.0f, 500.0f };
            lbl_1_bss_8C8.rot = (HuVecF) { -30.0f, 0.0f, 0.0f };
            omCameraViewMove(&lbl_1_bss_8C8, 200, 3);
            break;
        case 3100:
            lbl_1_bss_8C8.center = (HuVecF) { 0.0f, 500.0f, -200.0f };
            lbl_1_bss_8C8.rot = (HuVecF) { -30.0f, 0.0f, 0.0f };
            lbl_1_bss_8C8.zoom = 2200.0f;
            omCameraViewMove(&lbl_1_bss_8C8, 300, 3);
            break;
        case 3638:
            lbl_1_bss_8C8.center = (HuVecF) { 635.0f, 200.0f, 17.5f };
            lbl_1_bss_8C8.rot = (HuVecF) { -414.5f, -20.5f, 0.0f };
            lbl_1_bss_8C8.zoom = 2772.0f;
            omCameraViewMove(&lbl_1_bss_8C8, 400, 3);
            break;
        case 4638:
            lbl_1_bss_8C8.center = (HuVecF) { 0.0f, 100.0f, 0.0f };
            lbl_1_bss_8C8.rot = (HuVecF) { -40.0f, 0.0f, 0.0f };
            lbl_1_bss_8C8.zoom = 3000.0f;
            omCameraViewMove(&lbl_1_bss_8C8, 400, 3);
            break;
    }
}

void fn_1_2848(void)
{
    s32 i;
    s32 j;
    MGACTOR_PARAM param;
    HuVecF otherPos;
    HuVecF pos;
    HuVecF dir;

    param.height = 150.0f;
    param.radius = 40.0f;
    param.param = 0;
    param.type = 0;
    param.attr = 0;
    param.narrowHook = NULL;
    param.correctHookParam = 0;
    param.correctHook = NULL;
    for (i = 0; i < 4; i++) {
        lbl_1_bss_C8[i].charNo = GwPlayerConf[i].charNo;
        lbl_1_bss_C8[i].padNo = GwPlayerConf[i].padNo;
        lbl_1_bss_18[i].comDif = GwPlayerConf[i].comDif;
        lbl_1_bss_18[i].type = GwPlayerConf[i].type;
        lbl_1_bss_18[i].unk08 = 0;
        lbl_1_bss_18[i].unk0C = 0;
        lbl_1_bss_18[i].unk10 = -1;
        lbl_1_bss_18[i].unk14 = 0;
        lbl_1_bss_C8[i].player = MgPlayerCreate(i, &param, 8, 1, 0x2F, NULL);
        MgPlayerAttrSet(lbl_1_bss_C8[i].player, 1);
        Hu3DModelObjPosGet(lbl_1_bss_85C[i][0], "fook00", &lbl_1_bss_C8[i].player->actor->pos);
        lbl_1_bss_C8[i].player->actor->pos.y += 100.0f;
        lbl_1_bss_C8[i].player->actor->rotY = 0.0f;
        lbl_1_bss_C8[i].mdlId = lbl_1_bss_C8[i].player->actor->mdlId;
        Hu3DModelCameraSet(lbl_1_bss_C8[i].mdlId, 1);
        Hu3DModelShadowSet(lbl_1_bss_C8[i].mdlId);
        Hu3DModelLayerSet(lbl_1_bss_C8[i].mdlId, 1);
        CharEffectLayerSet(3);
        for (j = 0; j < 7; j++) {
            lbl_1_bss_C8[i].motId[j] = CharMotionCreate(lbl_1_bss_C8[i].charNo, lbl_1_data_28[j]);
        }
        CharMotionDataClose(lbl_1_bss_C8[i].charNo);
        lbl_1_bss_C8[i].unk16 = 0;
        lbl_1_bss_C8[i].unk1C = 0;
        lbl_1_bss_C8[i].unk20 = 0;
        lbl_1_bss_C8[i].unk5C = 0;
        lbl_1_bss_C8[i].unk58 = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_m664, 0x42), HU_MEMNUM_OVL, HEAP_DVD));
        Hu3DModelCameraSet(lbl_1_bss_C8[i].unk58, 1);
        Hu3DModelAttrSet(lbl_1_bss_C8[i].unk58, HU3D_ATTR_DISPOFF);
        Hu3DModelScaleSet(lbl_1_bss_C8[i].unk58, 1.5f, 1.5f, 1.5f);
        Hu3DModelLayerSet(lbl_1_bss_C8[i].unk58, 5);
        lbl_1_bss_C8[i].unk5A = Hu3DJointMotion(lbl_1_bss_C8[i].unk58, HuDataSelHeapReadNum(DATANUM(DATA_m664, 0x43), HU_MEMNUM_OVL, HEAP_DVD));
        MgPlayerVibrateCreate(lbl_1_bss_C8[i].player);
    }
    for (i = 0; i < 4; i++) {
        pos = lbl_1_bss_C8[i].player->actor->pos;
        otherPos = lbl_1_bss_C8[3 - i].player->actor->pos;
        PSVECSubtract(&otherPos, &pos, &dir);
        lbl_1_bss_C8[i].player->actor->rotY = 180.0 * (atan2(dir.x, dir.z) / M_PI);
    }
    MgActorExec();
}

void fn_1_2E08(void)
{
    s32 i;
    float mag;
    HuVecF pos;

    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_C8[i].unk5C == 0) {
            if (lbl_1_bss_C8[i].player->stunType == 1 || lbl_1_bss_C8[i].player->stunType == 2) {
                lbl_1_bss_C8[i].unk5C = 1;
                fn_1_B910(0x85E, lbl_1_bss_C8[i].mdlId, 1);
            }
        } else if (lbl_1_bss_C8[i].player->stunType == 6) {
            lbl_1_bss_C8[i].unk5C = 0;
        }
        if (lbl_1_bss_18[i].type != 0) {
            fn_1_AC58(i);
        }
        if (lbl_1_bss_C8[i].unk1C >= 0 && lbl_1_bss_C8[i].player->actor->pos.y < 0.0f) {
            pos = lbl_1_bss_C8[i].player->actor->pos;
            pos.y = 0.0f;
            Hu3DModelPosSetV(lbl_1_bss_C8[i].unk58, &pos);
            Hu3DModelRotSet(lbl_1_bss_C8[i].unk58, 0.0f, lbl_1_bss_C8[i].player->actor->rotY, 0.0f);
            Hu3DModelAttrReset(lbl_1_bss_C8[i].unk58, HU3D_ATTR_DISPOFF);
            Hu3DMotionSet(lbl_1_bss_C8[i].unk58, lbl_1_bss_C8[i].unk5A);
            Hu3DModelShadowReset(lbl_1_bss_C8[i].mdlId);
            omVibrate(i, 20, 20, 0);
            if (MgSeqModeGet() == 5) {
                lbl_1_bss_C8[i].unk20 = lbl_1_bss_8BC;
                lbl_1_bss_8BC--;
            }
            lbl_1_bss_C8[i].unk1C = -2;
            fn_1_B910(0x85C, lbl_1_bss_C8[i].mdlId, 1);
        }
        fn_1_3868(i);
        if (lbl_1_bss_C8[i].unk1C != 0) {
            MgPlayerAttrSet(lbl_1_bss_C8[i].player, 1);
            switch (lbl_1_bss_C8[i].unk1C) {
                case -1:
                    if (lbl_1_bss_C8[i].unk16 == 0) {
                        CharMotionShiftSet(lbl_1_bss_C8[i].charNo, lbl_1_bss_C8[i].motId[3], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
                        lbl_1_bss_C8[i].unk16 = 3;
                        lbl_1_bss_C8[i].unk28 = 0;
                        lbl_1_bss_C8[i].unk2C = lbl_1_bss_C8[i].player->actor->pos;
                        lbl_1_bss_C8[i].unk50 = lbl_1_bss_C8[i].player->actor->pos.y;
                        PSVECSubtract(&lbl_1_bss_C8[i].unk38, &lbl_1_bss_C8[i].unk2C, &lbl_1_bss_C8[i].unk44);
                        mag = PSVECMag(&lbl_1_bss_C8[i].unk44);
                        PSVECNormalize(&lbl_1_bss_C8[i].unk44, &lbl_1_bss_C8[i].unk44);
                        PSVECScale(&lbl_1_bss_C8[i].unk44, &lbl_1_bss_C8[i].unk44, mag / 120.0f);
                    }
                    if (lbl_1_bss_C8[i].unk16 == 3) {
                        if (++lbl_1_bss_C8[i].unk28 < 120) {
                            lbl_1_bss_C8[i].unk2C = lbl_1_bss_C8[i].player->actor->pos;
                            lbl_1_bss_C8[i].unk2C.y = lbl_1_bss_C8[i].unk50 + 1200.0 * sin(M_PI * (1.5f * lbl_1_bss_C8[i].unk28) / 180.0);
                            PSVECAdd(&lbl_1_bss_C8[i].unk44, &lbl_1_bss_C8[i].unk2C, &lbl_1_bss_C8[i].unk2C);
                            lbl_1_bss_C8[i].player->actor->pos = lbl_1_bss_C8[i].unk2C;
                            Hu3DModelPosSetV(lbl_1_bss_C8[i].mdlId, &lbl_1_bss_C8[i].unk2C);
                        } else {
                            Hu3DModelAttrSet(lbl_1_bss_C8[i].mdlId, HU3D_ATTR_DISPOFF);
                        }
                    }
                    break;
                case 1:
                    if (lbl_1_bss_C8[i].unk16 == 0) {
                        CharMotionShiftSet(lbl_1_bss_C8[i].charNo, lbl_1_bss_C8[i].motId[2], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
                        lbl_1_bss_C8[i].unk16 = 2;
                    }
                    if (lbl_1_bss_C8[i].unk24 >= 90) {
                        CharMotionShiftSet(lbl_1_bss_C8[i].charNo, lbl_1_bss_C8[i].motId[0], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
                        lbl_1_bss_C8[i].unk16 = 0;
                        lbl_1_bss_C8[i].unk1C = 0;
                        MgPlayerAttrReset(lbl_1_bss_C8[i].player, 1);
                        lbl_1_bss_C8[i].player->omObj->mtnId[0] = lbl_1_bss_C8[i].unk18;
                    }
                    break;
                case 2:
                    if (lbl_1_bss_C8[i].unk16 == 0) {
                        CharMotionShiftSet(lbl_1_bss_C8[i].charNo, lbl_1_bss_C8[i].motId[1], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
                        lbl_1_bss_C8[i].unk16 = 1;
                    }
                    if (lbl_1_bss_C8[i].unk24 >= 90) {
                        CharMotionShiftSet(lbl_1_bss_C8[i].charNo, lbl_1_bss_C8[i].motId[0], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
                        lbl_1_bss_C8[i].unk16 = 0;
                        lbl_1_bss_C8[i].unk1C = 0;
                        MgPlayerAttrReset(lbl_1_bss_C8[i].player, 1);
                        lbl_1_bss_C8[i].player->omObj->mtnId[0] = lbl_1_bss_C8[i].unk18;
                    }
                    break;
            }
            lbl_1_bss_C8[i].unk24++;
        }
    }
}

void fn_1_3868(s32 playerNo)
{
    s32 i;
    s32 j;
    float dist;
    HuVecF pos;
    HuVecF objPos;
    HuVecF dir;
    HuVec2f ofs;

    pos = lbl_1_bss_C8[playerNo].player->actor->pos;
    pos.y += 75.0f;
    if (lbl_1_bss_8C0 > 2500) {
        for (i = 0; i < 2; i++) {
            for (j = 0; j < 3; j++) {
                if (lbl_1_bss_248[i][j].unk38 == 2) {
                    objPos = lbl_1_bss_248[i][j].pos;
                    PSVECSubtract(&objPos, &pos, &dir);
                    dist = PSVECMag(&dir);
                    if (dist < 88.0f && lbl_1_bss_C8[playerNo].unk1C == 0) {
                        lbl_1_bss_C8[playerNo].unk1C = -1;
                        lbl_1_bss_C8[playerNo].unk24 = 0;
                        lbl_1_bss_248[i][j].unk40 = 2;
                        ofs.x = frandmod(150) + 3000;
                        ofs.y = frandmod(600);
                        if (frandmod(2)) {
                            ofs.y *= -1.0f;
                        }
                        lbl_1_bss_C8[playerNo].unk38.y = 0.0f;
                        if (lbl_1_bss_464 == 0) {
                            lbl_1_bss_C8[playerNo].unk38.x = pos.x + ofs.x;
                            lbl_1_bss_C8[playerNo].unk38.z = pos.z + ofs.y;
                        } else if (lbl_1_bss_464 == 1) {
                            lbl_1_bss_C8[playerNo].unk38.x = pos.x + ofs.y;
                            lbl_1_bss_C8[playerNo].unk38.z = pos.z + ofs.x;
                        } else {
                            lbl_1_bss_C8[playerNo].unk38.x = pos.x - ofs.x;
                            lbl_1_bss_C8[playerNo].unk38.z = pos.z + ofs.y;
                        }
                        MgPlayerDespawn(lbl_1_bss_C8[playerNo].player);
                        Hu3DModelAttrReset(lbl_1_bss_C8[playerNo].mdlId, HU3D_ATTR_DISPOFF);
                        omVibrate(playerNo, 20, 20, 0);
                        if (MgSeqModeGet() == 5) {
                            lbl_1_bss_C8[playerNo].unk20 = lbl_1_bss_8BC;
                            lbl_1_bss_8BC--;
                        }
                    }
                }
            }
        }
    } else if (lbl_1_bss_8C0 > 1700) {
        for (i = 0; i < 5; i++) {
            for (j = 0; j < 4; j++) {
                if (lbl_1_bss_6F4[i][j] == 0) {
                    Hu3DModelObjPosGet(lbl_1_bss_844[i], (j == 0) ? "nuts_hook0" : (j == 1) ? "nuts_hook1" : (j == 2) ? "nuts_hook2" : "nuts_hook3", &objPos);
                    objPos.y -= lbl_1_bss_6A4[i][j];
                    PSVECSubtract(&objPos, &pos, &dir);
                    dist = PSVECMag(&dir);
                    if (dist < 84.0f) {
                        if (lbl_1_bss_C8[playerNo].unk1C == 0) {
                            if (lbl_1_bss_C8[playerNo].player->stunType == 0) {
                                lbl_1_bss_C8[playerNo].unk1C = 2;
                                lbl_1_bss_C8[playerNo].unk24 = 0;
                                lbl_1_bss_C8[playerNo].unk18 = lbl_1_bss_C8[playerNo].player->omObj->mtnId[0];
                                lbl_1_bss_C8[playerNo].player->omObj->mtnId[0] = lbl_1_bss_C8[playerNo].motId[1];
                            }
                            omVibrate(playerNo, 20, 7, 3);
                        }
                        lbl_1_bss_6F4[i][j] = 1;
                    }
                }
            }
        }
    }
}

void fn_1_3E74(void)
{
    s32 num;
    s16 mdlId[6];
    HuVecF ofs;
    HuVecF pos;

    num = 0;
    lbl_1_bss_86E = Hu3DModelCreateData(DATANUM(DATA_m664, 0x14));
    Hu3DModelCameraSet(lbl_1_bss_86E, 1);
    Hu3DModelPosSet(lbl_1_bss_86E, 0.0f, 0.0f, 0.0f);
    lbl_1_bss_850[0] = lbl_1_bss_850[1] = 0.0f;
    Hu3DMotionSpeedSet(lbl_1_bss_86E, lbl_1_bss_850[0]);
    Hu3DMotionCalc(lbl_1_bss_86E);
    Hu3DModelScaleSet(lbl_1_bss_86E, 10.0f, 10.0f, 10.0f);
    Hu3DModelObjPosGet(lbl_1_bss_86E, "fk_ikada", &pos);
    ofs = (HuVecF) { 0.0f, 0.0f, 0.0f };
    PSVECSubtract(&ofs, &pos, &lbl_1_bss_40C);
    num += fn_1_420C(&mdlId[num]);
    num += fn_1_4848(&mdlId[num]);
    fn_1_4DD8();
    fn_1_5770();
    num += fn_1_58E8(&mdlId[num]);
    fn_1_6704();
    fn_1_7E24();
    fn_1_8E44();
    MgActorColMapInit(mdlId, num, 8);
}

void fn_1_4060(void)
{
    HuVecF ofs;
    HuVecF pos;

    if (lbl_1_bss_8C0 == 0) {
        lbl_1_bss_850[0] = lbl_1_bss_850[1] = 0.025f;
        Hu3DMotionSpeedSet(lbl_1_bss_86E, lbl_1_bss_850[0]);
    }
    Hu3DModelObjPosGet(lbl_1_bss_86E, "fk_ikada", &pos);
    ofs = (HuVecF) { 0.0f, 0.0f, 0.0f };
    PSVECSubtract(&ofs, &pos, &lbl_1_bss_40C);
    if (lbl_1_bss_8C0 >= 2138 && lbl_1_bss_8C0 <= 2438) {
        lbl_1_bss_850[1] = lbl_1_bss_850[1] - 0.0013333333f * lbl_1_bss_850[0];
        Hu3DMotionSpeedSet(lbl_1_bss_86E, lbl_1_bss_850[1]);
        if (lbl_1_bss_8C0 == 2438) {
            lbl_1_bss_850[0] = lbl_1_bss_850[1];
        }
    }
    fn_1_476C();
    fn_1_4CC8();
    fn_1_5108();
    fn_1_5860();
    fn_1_6D7C();
    fn_1_8244();
    fn_1_9704();
    fn_1_5D3C();
}

s32 fn_1_420C(s16 *mdlId)
{
    s32 i;
    s32 num;

    num = 0;
    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_8E4 == 0) {
            lbl_1_bss_8A0[i] = Hu3DModelCreateData(DATA_m664 + i);
        } else {
            lbl_1_bss_8A0[i] = Hu3DModelCreateData(DATA_m664 + ((i == 0) ? 0 : i + 3));
        }
        Hu3DModelCameraSet(lbl_1_bss_8A0[i], 1);
        Hu3DModelPosSetV(lbl_1_bss_8A0[i], &lbl_1_bss_40C);
        Hu3DModelScaleSet(lbl_1_bss_8A0[i], 10.0f, 10.0f, 10.0f);
        if (i == 0) {
            Hu3DModelLayerSet(lbl_1_bss_8A0[i], 4);
        }
        if (i > 0) {
            Hu3DModelAttrSet(lbl_1_bss_8A0[i], HU3D_ATTR_DISPOFF);
        }
        lbl_1_bss_894[i] = Hu3DModelCreateData(DATA_m664 + 7 + i);
        Hu3DModelCameraSet(lbl_1_bss_894[i], 1);
        Hu3DModelPosSetV(lbl_1_bss_894[i], &lbl_1_bss_40C);
        Hu3DModelScaleSet(lbl_1_bss_894[i], 10.0f, 10.0f, 10.0f);
        if (i > 0) {
            Hu3DModelAttrSet(lbl_1_bss_894[i], HU3D_ATTR_DISPOFF);
        }
        *mdlId = lbl_1_bss_894[i];
        mdlId++;
        num++;
    }
    lbl_1_bss_89E = Hu3DModelCreateData(DATA_m664 + ((lbl_1_bss_8E4 == 0) ? 11 : 12));
    Hu3DModelCameraSet(lbl_1_bss_89E, 1);
    Hu3DModelPosSetV(lbl_1_bss_89E, &lbl_1_bss_40C);
    Hu3DModelScaleSet(lbl_1_bss_89E, 10.0f, 10.0f, 10.0f);
    Hu3DModelAttrSet(lbl_1_bss_89E, HU3D_ATTR_DISPOFF);
    for (i = 0; i < 2; i++) {
        lbl_1_bss_870[i] = Hu3DModelCreateData(DATA_m664 + 18 + i);
        Hu3DModelCameraSet(lbl_1_bss_870[i], 1);
        Hu3DModelPosSetV(lbl_1_bss_870[i], &lbl_1_bss_40C);
        Hu3DModelAttrSet(lbl_1_bss_870[i], HU3D_MOTATTR_LOOP);
        Hu3DMotionSpeedSet(lbl_1_bss_870[i], (i == 0) ? 0.2f : 0.1f);
        Hu3DMotionCalc(lbl_1_bss_870[i]);
        Hu3DModelScaleSet(lbl_1_bss_870[i], 10.0f, 10.0f, 10.0f);
        Hu3DModelLayerSet(lbl_1_bss_870[i], (i == 0) ? 3 : 2);
    }
    lbl_1_bss_86C = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_m664, 0x15), HU_MEMNUM_OVL, HEAP_DVD));
    Hu3DModelCameraSet(lbl_1_bss_86C, 1);
    Hu3DModelPosSetV(lbl_1_bss_86C, &lbl_1_bss_40C);
    Hu3DModelScaleSet(lbl_1_bss_86C, 10.0f, 10.0f, 10.0f);
    Hu3DModelAttrSet(lbl_1_bss_86C, HU3D_MOTATTR_LOOP);
    Hu3DMotionSpeedSet(lbl_1_bss_86C, 0.33f);
    Hu3DModelLayerSet(lbl_1_bss_86C, 4);
    return num;
}

void fn_1_476C(void)
{
    s32 i;

    for (i = 0; i < 4; i++) {
        Hu3DModelPosSetV(lbl_1_bss_8A0[i], &lbl_1_bss_40C);
        Hu3DModelPosSetV(lbl_1_bss_894[i], &lbl_1_bss_40C);
    }
    Hu3DModelPosSetV(lbl_1_bss_89E, &lbl_1_bss_40C);
    for (i = 0; i < 2; i++) {
        Hu3DModelPosSetV(lbl_1_bss_870[i], &lbl_1_bss_40C);
    }
    Hu3DModelPosSetV(lbl_1_bss_86C, &lbl_1_bss_40C);
}

HuVecF lbl_1_data_80 = { -6000.0f, 0.0f, 22397.1191f };

s32 fn_1_4848(s16 *mdlId)
{
    s32 i;
    s32 num;
    HuVecF pos;
    HuVecF rot;

    num = 0;
    for (i = 0; i < 4; i++) {
        lbl_1_bss_85C[i][0] = Hu3DModelCreateData(DATANUM(DATA_m664, 0x16));
        Hu3DModelCameraSet(lbl_1_bss_85C[i][0], 1);
        pos = lbl_1_bss_40C;
        PSVECAdd(&pos, &lbl_1_data_80, &pos);
        Hu3DModelPosSetV(lbl_1_bss_85C[i][0], &pos);
        rot.x = rot.z = 0.0f;
        rot.y = (i == 0) ? 0.0f : (i == 1) ? -90.0f : (i == 2) ? 90.0f : 180.0f;
        Hu3DModelRotSetV(lbl_1_bss_85C[i][0], &rot);
        Hu3DModelScaleSet(lbl_1_bss_85C[i][0], 10.0f, 10.0f, 10.0f);
        Hu3DMotionSpeedSet(lbl_1_bss_85C[i][0], 0.0f);
        Hu3DMotionCalc(lbl_1_bss_85C[i][0]);
        lbl_1_bss_85C[i][1] = Hu3DModelCreateData(DATANUM(DATA_m664, 0x17));
        Hu3DModelObjPosGet(lbl_1_bss_85C[i][0], "fook00", &pos);
        Hu3DModelPosSetV(lbl_1_bss_85C[i][1], &pos);
        *mdlId = lbl_1_bss_85C[i][1];
        mdlId++;
        num++;
    }
    lbl_1_bss_85A = Hu3DModelCreateData(DATANUM(DATA_m664, 0x18));
    Hu3DModelCameraSet(lbl_1_bss_85A, 1);
    pos = lbl_1_bss_40C;
    PSVECAdd(&pos, &lbl_1_data_80, &pos);
    Hu3DModelPosSetV(lbl_1_bss_85A, &pos);
    Hu3DModelScaleSet(lbl_1_bss_85A, 10.0f, 10.0f, 10.0f);
    lbl_1_bss_858 = Hu3DModelCreateData(DATA_m664 + ((lbl_1_bss_8E4 == 0) ? 25 : 26));
    Hu3DModelCameraSet(lbl_1_bss_858, 1);
    Hu3DModelPosSet(lbl_1_bss_858, 0.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(lbl_1_bss_858, 10.0f, 10.0f, 10.0f);
    Hu3DModelAttrSet(lbl_1_bss_858, HU3D_ATTR_DISPOFF);
    Hu3DModelShadowMapSet(lbl_1_bss_858);
    Hu3DModelAttrSet(lbl_1_bss_858, HU3D_MOTATTR_LOOP);
    Hu3DMotionSpeedSet(lbl_1_bss_858, 0.2f);
    return num;
}

void fn_1_4CC8(void)
{
    s32 i;
    HuVecF pos;

    for (i = 0; i < 4; i++) {
        pos = lbl_1_bss_40C;
        PSVECAdd(&pos, &lbl_1_data_80, &pos);
        Hu3DModelPosSetV(lbl_1_bss_85C[i][0], &pos);
        Hu3DModelObjPosGet(lbl_1_bss_85C[i][0], "fook00", &pos);
        Hu3DModelPosSetV(lbl_1_bss_85C[i][1], &pos);
    }
    pos = lbl_1_bss_40C;
    PSVECAdd(&pos, &lbl_1_data_80, &pos);
    Hu3DModelPosSetV(lbl_1_bss_85A, &pos);
}

void fn_1_4DD8(void)
{
    s32 i;
    Mtx mtx;
    HuVecF pos;
    HuVecF rot;

    for (i = 0; i < 16; i++) {
        if (i < 2) {
            lbl_1_bss_874[i] = Hu3DModelCreateData(DATA_m664 + 13 + i);
            Hu3DModelPosSetV(lbl_1_bss_874[i], &lbl_1_bss_40C);
        } else {
            lbl_1_bss_874[i] = Hu3DModelCreateData(DATANUM(DATA_m664, 0xF));
            Hu3DModelObjMtxGet(lbl_1_bss_874[1], (i == 2) ? "drfook00" : (i == 3) ? "drfook01" : (i == 4) ? "drfook02" : (i == 5) ? "drfook03" : (i == 6) ? "drfook04" : (i == 7) ? "drfook05" : (i == 8) ? "drfook06" : (i == 9) ? "drfook07" : (i == 10) ? "drfook08" : (i == 11) ? "drfook09" : (i == 12) ? "drfook10" : (i == 13) ? "drfook11" : (i == 14) ? "drfook12" : "drfook13", mtx);
            Hu3DMtxTransGet(mtx, &pos);
            Hu3DMtxRotGet(mtx, &rot);
            rot.y += 180.0f;
            Hu3DModelPosSetV(lbl_1_bss_874[i], &pos);
            Hu3DModelRotSetV(lbl_1_bss_874[i], &rot);
        }
        Hu3DModelCameraSet(lbl_1_bss_874[i], 1);
        Hu3DMotionSpeedSet(lbl_1_bss_874[i], 0.0f);
        Hu3DMotionCalc(lbl_1_bss_874[i]);
        Hu3DModelScaleSet(lbl_1_bss_874[i], 10.0f, 10.0f, 10.0f);
        Hu3DModelLayerSet(lbl_1_bss_874[i], 4);
    }
}

void fn_1_5108(void)
{
    s32 i;
    HuVecF pos;

    for (i = 0; i < 16; i++) {
        if (i < 2) {
            Hu3DModelPosSetV(lbl_1_bss_874[i], &lbl_1_bss_40C);
        } else {
            Hu3DModelObjPosGet(lbl_1_bss_874[1], (i == 2) ? "drfook00" : (i == 3) ? "drfook01" : (i == 4) ? "drfook02" : (i == 5) ? "drfook03" : (i == 6) ? "drfook04" : (i == 7) ? "drfook05" : (i == 8) ? "drfook06" : (i == 9) ? "drfook07" : (i == 10) ? "drfook08" : (i == 11) ? "drfook09" : (i == 12) ? "drfook10" : (i == 13) ? "drfook11" : (i == 14) ? "drfook12" : "drfook13", &pos);
            Hu3DModelPosSetV(lbl_1_bss_874[i], &pos);
        }
    }
    switch (lbl_1_bss_8C0) {
        case 288:
            Hu3DMotionSpeedSet(lbl_1_bss_874[0], 0.04f);
            break;
        case 585:
            i = frandmod(2);
            Hu3DMotionSpeedSet(i ? lbl_1_bss_874[2] : lbl_1_bss_874[9], 0.6f);
            fn_1_B910(0x850, lbl_1_bss_874[(i == 0) ? 2 : 9], 1);
            break;
        case 630:
            i = frandmod(2);
            Hu3DMotionSpeedSet(i ? lbl_1_bss_874[3] : lbl_1_bss_874[10], 0.6f);
            fn_1_B910(0x850, lbl_1_bss_874[(i == 0) ? 3 : 10], 1);
            break;
        case 670:
            i = frandmod(2);
            Hu3DMotionSpeedSet(i ? lbl_1_bss_874[4] : lbl_1_bss_874[11], 0.6f);
            fn_1_B910(0x850, lbl_1_bss_874[(i == 0) ? 4 : 11], 1);
            break;
        case 720:
            i = frandmod(2);
            Hu3DMotionSpeedSet(i ? lbl_1_bss_874[5] : lbl_1_bss_874[12], 0.6f);
            fn_1_B910(0x850, lbl_1_bss_874[(i == 0) ? 5 : 12], 1);
            break;
        case 765:
            i = frandmod(2);
            Hu3DMotionSpeedSet(i ? lbl_1_bss_874[6] : lbl_1_bss_874[13], 0.6f);
            fn_1_B910(0x850, lbl_1_bss_874[(i == 0) ? 6 : 13], 1);
            break;
        case 830:
            i = frandmod(2);
            Hu3DMotionSpeedSet(i ? lbl_1_bss_874[7] : lbl_1_bss_874[14], 0.6f);
            fn_1_B910(0x850, lbl_1_bss_874[(i == 0) ? 7 : 14], 1);
            break;
        case 890:
            i = frandmod(2);
            Hu3DMotionSpeedSet(i ? lbl_1_bss_874[8] : lbl_1_bss_874[15], 0.6f);
            fn_1_B910(0x850, lbl_1_bss_874[(i == 0) ? 8 : 15], 1);
            break;
    }
    if (lbl_1_bss_8C0 == 315) {
        HuAudFXPlay(0x857);
    }
}

void fn_1_5770(void)
{
    lbl_1_bss_89C = Hu3DModelCreateData(DATA_m664 + ((lbl_1_bss_8E4 == 0) ? 16 : 17));
    Hu3DModelCameraSet(lbl_1_bss_89C, 1);
    Hu3DModelPosSetV(lbl_1_bss_89C, &lbl_1_bss_40C);
    Hu3DModelScaleSet(lbl_1_bss_89C, 10.0f, 10.0f, 10.0f);
    Hu3DMotionSpeedSet(lbl_1_bss_89C, 0.0f);
    Hu3DMotionCalc(lbl_1_bss_89C);
}

void fn_1_5860(void)
{
    if (lbl_1_bss_8C0 > 1370) {
        fn_1_1A70();
    }
    Hu3DModelPosSetV(lbl_1_bss_89C, &lbl_1_bss_40C);
    switch (lbl_1_bss_8C0) {
        case 1368:
            Hu3DMotionSpeedSet(lbl_1_bss_89C, 1.0f);
            HuAudFXPlay(0x851);
            break;
    }
}

s32 fn_1_58E8(s16 *mdlId)
{
    s32 i;
    s32 num;

    num = 0;
    for (i = 0; i < 1; i++) {
        lbl_1_bss_41C[i].unk00 = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_m664, 0x34), HU_MEMNUM_OVL, HEAP_DVD));
        Hu3DModelCameraSet(lbl_1_bss_41C[i].unk00, 1);
        lbl_1_bss_41C[i].unk04 = (HuVecF) { 0.0f, 0.0f, 0.0f };
        Hu3DModelPosSetV(lbl_1_bss_41C[i].unk00, &lbl_1_bss_41C[i].unk04);
        lbl_1_bss_41C[i].unk10 = (HuVecF) { 0.0f, 0.0f, 0.0f };
        Hu3DModelRotSetV(lbl_1_bss_41C[i].unk00, &lbl_1_bss_41C[i].unk10);
        Hu3DModelShadowMapSet(lbl_1_bss_41C[i].unk00);
        lbl_1_bss_41C[i].unk02 = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_m664, 0x35), HU_MEMNUM_OVL, HEAP_DVD));
        Hu3DModelCameraSet(lbl_1_bss_41C[i].unk02, 1);
        Hu3DModelPosSetV(lbl_1_bss_41C[i].unk02, &lbl_1_bss_41C[i].unk04);
        Hu3DModelRotSetV(lbl_1_bss_41C[i].unk02, &lbl_1_bss_41C[i].unk10);
        Hu3DModelAttrSet(lbl_1_bss_41C[i].unk02, HU3D_ATTR_DISPOFF);
        *mdlId = lbl_1_bss_41C[i].unk02;
        mdlId++;
        num++;
        lbl_1_bss_41C[i].unk28 = 0;
        lbl_1_bss_41C[i].unk30 = 0.0f;
        lbl_1_bss_41C[i].unk2C = 0;
        lbl_1_bss_41C[i].unk34 = 90.0f;
    }
    lbl_1_bss_418 = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_m664, 0x36), HU_MEMNUM_OVL, HEAP_DVD));
    Hu3DModelCameraSet(lbl_1_bss_418, 1);
    Hu3DModelPosSet(lbl_1_bss_418, 0.0f, 5.0f, 0.0f);
    Hu3DModelRotSet(lbl_1_bss_418, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrSet(lbl_1_bss_418, HU3D_MOTATTR_LOOP);
    Hu3DMotionSpeedSet(lbl_1_bss_418, 0.3f);
    Hu3DModelLayerSet(lbl_1_bss_418, 4);
    lbl_1_bss_404[0] = lbl_1_bss_404[1] = 0.0f;
    lbl_1_bss_3FC[0] = frandmod(2) ? 1 : -1;
    lbl_1_bss_3FC[1] = frandmod(2) ? 1 : -1;
    lbl_1_bss_3F8 = 0;
    return num;
}

void fn_1_5D3C(void)
{
    if (lbl_1_bss_3F8 > 0) {
        lbl_1_bss_3F8--;
    }
    fn_1_5D90();
    fn_1_640C();
}

/* @@PART2@@ */
/* Retail calls sprintf unprototyped (no crclr) */
int sprintf();

/* Needed in m664.h instead of part 1's s32 fn_1_B910(s32, s16, s16): bit 15 of seId is a flag */
s16 fn_1_B910(s16 seId, s16 mdlId, s16 camNo);
void fn_1_B8FC(M664_COM *com, s32 stkX, s32 stkY, s32 btnDown, s32 btn);

void fn_1_5D90(void)
{
    float speed;
    float swayTime;
    float tiltX;
    float tiltZ;
    float swayRot;
    s32 i;

    for (i = 0; i < 2; i++) {
        speed = frandmod(5) + 1;
        speed /= 100.0f;
        if (lbl_1_bss_3FC[i] == 1) {
            lbl_1_bss_404[i] += speed;
            if (lbl_1_bss_404[i] > 1.0f) {
                lbl_1_bss_404[i] = 1.0f;
                lbl_1_bss_3FC[i] = -1;
            }
        }
        else {
            lbl_1_bss_404[i] -= speed;
            if (lbl_1_bss_404[i] < -1.0f) {
                lbl_1_bss_404[i] = -1.0f;
                lbl_1_bss_3FC[i] = 1;
            }
        }
        if (i == 0) {
            tiltX = lbl_1_bss_404[0];
        }
        else {
            tiltZ = lbl_1_bss_404[1];
        }
    }
    for (i = 0; i < 1; i++) {
        if (lbl_1_bss_3F8 > 0) {
            lbl_1_bss_41C[i].unk1C.x = 10.0f * -tiltX;
            lbl_1_bss_41C[i].unk1C.z = 10.0f * -tiltZ;
            lbl_1_bss_41C[i].unk10.x += (lbl_1_bss_41C[i].unk1C.x - lbl_1_bss_41C[i].unk10.x) / 20.0f;
            lbl_1_bss_41C[i].unk10.z += (lbl_1_bss_41C[i].unk1C.z - lbl_1_bss_41C[i].unk10.z) / 20.0f;
        }
        else {
            lbl_1_bss_41C[i].unk1C.x = 5.0f * -tiltX;
            lbl_1_bss_41C[i].unk1C.z = 5.0f * -tiltZ;
            lbl_1_bss_41C[i].unk10.x += (lbl_1_bss_41C[i].unk1C.x - lbl_1_bss_41C[i].unk10.x) / 40.0f;
            lbl_1_bss_41C[i].unk10.z += (lbl_1_bss_41C[i].unk1C.z - lbl_1_bss_41C[i].unk10.z) / 40.0f;
        }
        swayTime = 120.0f;
        if (lbl_1_bss_41C[i].unk2C) {
            lbl_1_bss_41C[i].unk34 += 180.0f / swayTime;
            if (lbl_1_bss_41C[i].unk34 >= 180.0f) {
                lbl_1_bss_41C[i].unk34 = 180.0f;
                lbl_1_bss_41C[i].unk2C = 0;
            }
            swayRot = 15.0f;
        }
        else {
            lbl_1_bss_41C[i].unk34 -= 180.0f / swayTime;
            if (lbl_1_bss_41C[i].unk34 <= -180.0f) {
                lbl_1_bss_41C[i].unk34 = -180.0f;
                lbl_1_bss_41C[i].unk2C = 1;
            }
            swayRot = -15.0f;
        }
        lbl_1_bss_41C[i].unk10.y += (swayRot / swayTime) * HuSin(lbl_1_bss_41C[i].unk34);
        Hu3DModelRotSetV(lbl_1_bss_41C[i].unk00, &lbl_1_bss_41C[i].unk10);
        Hu3DModelRotSetV(lbl_1_bss_41C[i].unk02, &lbl_1_bss_41C[i].unk10);
    }
    Hu3DModelRotSet(lbl_1_bss_418, 0.0f, lbl_1_bss_41C[0].unk10.y, 0.0f);
}

void fn_1_640C(void)
{
    float time;
    s32 i;

    for (i = 0; i < 1; i++) {
        if (lbl_1_bss_3F8 > 0) {
            time = 20.0f;
        }
        else {
            time = 40.0f;
        }
        if (lbl_1_bss_41C[i].unk28) {
            lbl_1_bss_41C[i].unk30 += 90.0f / time;
            if (lbl_1_bss_41C[i].unk30 >= 90.0f) {
                lbl_1_bss_41C[i].unk30 = 90.0f;
                lbl_1_bss_41C[i].unk28 = 0;
            }
        }
        else {
            lbl_1_bss_41C[i].unk30 -= 90.0f / time;
            if (lbl_1_bss_41C[i].unk30 <= -90.0f) {
                lbl_1_bss_41C[i].unk30 = -90.0f;
                lbl_1_bss_41C[i].unk28 = 1;
            }
        }
        if (lbl_1_bss_3F8 > 0) {
            lbl_1_bss_41C[i].unk04.y += 0.8f * HuSin(lbl_1_bss_41C[i].unk30);
        }
        else {
            lbl_1_bss_41C[i].unk04.y += 0.4f * HuSin(lbl_1_bss_41C[i].unk30);
        }
        Hu3DModelPosSetV(lbl_1_bss_41C[i].unk00, &lbl_1_bss_41C[i].unk04);
        Hu3DModelPosSetV(lbl_1_bss_41C[i].unk02, &lbl_1_bss_41C[i].unk04);
    }
}
void fn_1_6704(void)
{
    s32 i;
    s32 j;
    HuVecF pos;
    Mtx mtx;

    for (i = 0; i < 3; i++) {
        lbl_1_bss_69E[i] = Hu3DModelCreate(HuDataSelHeapReadNum(DATA_m664 + ((lbl_1_bss_8E4 == 0) ? i + 0x1B : i + 0x1E), HU_MEMNUM_OVL, HEAP_DVD));
        Hu3DModelCameraSet(lbl_1_bss_69E[i], HU3D_CAM0);
        Hu3DModelPosSetV(lbl_1_bss_69E[i], &lbl_1_bss_40C);
        Hu3DModelScaleSet(lbl_1_bss_69E[i], 10.0f, 10.0f, 10.0f);
        Hu3DModelAttrSet(lbl_1_bss_69E[i], HU3D_ATTR_DISPOFF);
        if (i == 1) {
            Hu3DMotionSpeedSet(lbl_1_bss_69E[1], 0.0f);
            Hu3DMotionCalc(lbl_1_bss_69E[1]);
        }
        for (j = 0; j < 7; j++) {
            lbl_1_bss_674[i][j] = Hu3DModelCreate(HuDataSelHeapReadNum(DATA_m664 + i + 0x21, HU_MEMNUM_OVL, HEAP_DVD));
            Hu3DModelCameraSet(lbl_1_bss_674[i][j], HU3D_CAM0);
            Hu3DModelPosSetV(lbl_1_bss_674[i][j], &lbl_1_bss_40C);
            Hu3DMotionSpeedSet(lbl_1_bss_674[i][j], 0.0f);
            Hu3DMotionCalc(lbl_1_bss_674[i][j]);
            Hu3DModelScaleSet(lbl_1_bss_674[i][j], 10.0f, 10.0f, 10.0f);
        }
    }
    for (i = 0; i < 7; i++) {
        lbl_1_bss_46C[i] = Hu3DModelCreate(HuDataSelHeapReadNum(DATA_m664 + ((lbl_1_bss_8E4 == 0) ? i + 0x24 : i + 0x2C), HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelCameraSet(lbl_1_bss_46C[i], HU3D_CAM0);
        Hu3DModelObjMtxGet(lbl_1_bss_674[0][i], "sl0", mtx);
        Hu3DMtxTransGet(mtx, &lbl_1_bss_578[0][i]);
        Hu3DMtxRotGet(mtx, &lbl_1_bss_47C[0][i]);
        Hu3DModelPosSetV(lbl_1_bss_46C[i], &lbl_1_bss_578[0][i]);
        Hu3DModelRotSetV(lbl_1_bss_46C[i], &lbl_1_bss_47C[0][i]);
        Hu3DModelAttrSet(lbl_1_bss_46C[i], HU3D_MOTATTR_LOOP);
        Hu3DModelScaleSet(lbl_1_bss_46C[i], 8.5f, 8.5f, 8.5f);
        Hu3DModelAttrSet(lbl_1_bss_46C[i], HU3D_ATTR_DISPOFF);
        Hu3DModelLayerSet(lbl_1_bss_46C[i], 5);
        if (i >= 5) {
            lbl_1_bss_468[i - 5] = Hu3DJointMotion(lbl_1_bss_46C[i], HuDataSelHeapReadNum(DATA_m664 + ((lbl_1_bss_8E4 == 0) ? 0x2B : 0x33), HU_MEMNUM_OVL, HEAP_MODEL));
            Hu3DMotionSpeedSet(lbl_1_bss_46C[i], 0.0f);
        }
    }
    lbl_1_bss_464 = 0;
    for (i = 0; i < 3; i++) {
        lbl_1_bss_458[i] = Hu3DModelCreate(HuDataSelHeapReadNum(DATA_m664 + 0x38, HU_MEMNUM_OVL, HEAP_DVD));
        Hu3DModelCameraSet(lbl_1_bss_458[i], HU3D_CAM0);
        Hu3DModelObjPosGet(lbl_1_bss_46C[(i == 0) ? 0 : ((i == 1) ? 5 : 6)], (i == 0) ? "he0" : "he1", &pos);
        Hu3DModelPosSetV(lbl_1_bss_458[i], &pos);
        Hu3DModelAttrSet(lbl_1_bss_458[i], HU3D_ATTR_DISPOFF);
        lbl_1_bss_454[0] = Hu3DJointMotion(lbl_1_bss_458[i], HuDataSelHeapReadNum(DATA_m664 + 0x39, HU_MEMNUM_OVL, HEAP_DVD));
        lbl_1_bss_454[1] = Hu3DJointMotion(lbl_1_bss_458[i], HuDataSelHeapReadNum(DATA_m664 + 0x3A, HU_MEMNUM_OVL, HEAP_DVD));
        Hu3DMotionSet(lbl_1_bss_458[i], lbl_1_bss_454[0]);
        Hu3DModelAttrSet(lbl_1_bss_458[i], HU3D_MOTATTR_LOOP);
    }
}
void fn_1_6D7C(void)
{
    s32 i;
    s32 j;
    float rotY;
    HuVecF center;
    HuVecF bombPos;
    HuVecF dir;
    HuVecF pos;
    Mtx mtx;

    for (i = 0; i < 3; i++) {
        Hu3DModelPosSetV(lbl_1_bss_69E[i], &lbl_1_bss_40C);
        for (j = 0; j < 7; j++) {
            Hu3DModelPosSetV(lbl_1_bss_674[i][j], &lbl_1_bss_40C);
        }
    }
    if (lbl_1_bss_8C0 == 0xE03 || lbl_1_bss_8C0 == 0xEFD) {
        lbl_1_bss_464++;
    }
    for (i = 0; i < 7; i++) {
        Hu3DModelObjMtxGet(lbl_1_bss_674[lbl_1_bss_464][i], (lbl_1_bss_464 == 0) ? "sl0" : ((lbl_1_bss_464 == 1) ? "sl1" : "sl2"), mtx);
        Hu3DMtxTransGet(mtx, &lbl_1_bss_578[lbl_1_bss_464][i]);
        Hu3DMtxRotGet(mtx, &lbl_1_bss_47C[lbl_1_bss_464][i]);
        Hu3DModelPosSetV(lbl_1_bss_46C[i], &lbl_1_bss_578[lbl_1_bss_464][i]);
        Hu3DModelRotSetV(lbl_1_bss_46C[i], &lbl_1_bss_47C[lbl_1_bss_464][i]);
        if (lbl_1_bss_464 == 0) {
            if (lbl_1_bss_8C0 >= 0xB8E) {
                lbl_1_bss_460 = 0.001f + lbl_1_bss_460;
                if (lbl_1_bss_460 > 0.2f) {
                    lbl_1_bss_460 = 0.2f;
                }
                Hu3DMotionSpeedSet(lbl_1_bss_674[lbl_1_bss_464][i], lbl_1_bss_460);
            }
            else if (lbl_1_bss_8C0 >= 0xB2A) {
                lbl_1_bss_460 -= 0.001f;
                if (lbl_1_bss_460 < 0.12f) {
                    lbl_1_bss_460 = 0.12f;
                }
                Hu3DMotionSpeedSet(lbl_1_bss_674[lbl_1_bss_464][i], lbl_1_bss_460);
            }
            else {
                lbl_1_bss_460 = 0.2f;
            }
        }
        else {
            lbl_1_bss_460 = (lbl_1_bss_464 == 1) ? 0.5f : 0.12f;
        }
    }
    if (lbl_1_bss_8C0 == 0xD0A) {
        Hu3DMotionSpeedSet(lbl_1_bss_69E[1], 1.0f);
    }
    if (lbl_1_bss_8C0 == 0xD19) {
        Hu3DMotionSpeedSet(lbl_1_bss_69E[1], 0.0f);
    }
    if (lbl_1_bss_8C0 == 0xE22) {
        Hu3DMotionSpeedSet(lbl_1_bss_69E[1], 1.0f);
    }
    if (lbl_1_bss_8C0 == 0xE22) {
        HuAudFXPlay(0x859);
    }
    if (lbl_1_bss_8C0 == 0xE31) {
        HuAudFXPlay(0x855);
    }
    switch (lbl_1_bss_8C0) {
        case 0xA4E:
        case 0xE04:
        case 0xEFE:
            Hu3DMotionSpeedSet(lbl_1_bss_674[lbl_1_bss_464][0], lbl_1_bss_460);
            fn_1_B910(0x85D, lbl_1_bss_46C[0], 1);
            break;
        case 0xA58:
        case 0xE0B:
        case 0xF11:
            Hu3DMotionSpeedSet(lbl_1_bss_674[lbl_1_bss_464][1], lbl_1_bss_460);
            break;
        case 0xA61:
        case 0xE12:
        case 0xF20:
            Hu3DMotionSpeedSet(lbl_1_bss_674[lbl_1_bss_464][2], lbl_1_bss_460);
            Hu3DMotionSpeedSet(lbl_1_bss_674[lbl_1_bss_464][5], lbl_1_bss_460);
            break;
        case 0xA69:
        case 0xE19:
        case 0xF2E:
            Hu3DMotionSpeedSet(lbl_1_bss_674[lbl_1_bss_464][3], lbl_1_bss_460);
            break;
        case 0xA72:
        case 0xE1F:
        case 0xF3E:
            Hu3DMotionSpeedSet(lbl_1_bss_674[lbl_1_bss_464][4], lbl_1_bss_460);
            Hu3DMotionSpeedSet(lbl_1_bss_674[lbl_1_bss_464][6], lbl_1_bss_460);
            break;
    }
    if (lbl_1_bss_8C0 >= 0xA4E && lbl_1_bss_8C0 < 0x1216 && lbl_1_bss_10[1] >= -1) {
        if (lbl_1_bss_8C0 == 0xA4E) {
            lbl_1_bss_10[1] = fn_1_B910(0x856, lbl_1_bss_46C[0], 1);
        }
        else {
            lbl_1_bss_10[1] = fn_1_B910(0x8856, lbl_1_bss_46C[0], 1);
        }
    }
    if (lbl_1_bss_8C0 == 0x1216) {
        if (lbl_1_bss_10[1] > -1) {
            HuAudFXFadeOut(lbl_1_bss_10[1], 300);
            lbl_1_bss_10[1] = -1;
        }
        if (lbl_1_bss_10[0] != -1) {
            HuAudFXFadeOut(lbl_1_bss_10[0], 300);
            lbl_1_bss_10[0] = -1;
        }
    }
    for (i = 0; i < 2; i++) {
        Hu3DModelObjPosGet(lbl_1_bss_46C[i + 5], "bom", &bombPos);
        center = (HuVecF) { 0.0f, 0.0f, 0.0f };
        PSVECSubtract(&center, &bombPos, &dir);
        rotY = (HuAtan(-dir.z, dir.x) > 180.0) ? HuAtan(-dir.z, dir.x) - 360.0 : ((HuAtan(-dir.z, dir.x) <= -180.0) ? 360.0 + HuAtan(-dir.z, dir.x) : HuAtan(-dir.z, dir.x));
        Hu3DModelRotSet(lbl_1_bss_46C[i + 5], 0.0f, rotY, 0.0f);
    }
    switch (lbl_1_bss_8C0) {
        case 0xB0C:
            Hu3DMotionShiftSet(lbl_1_bss_458[1], lbl_1_bss_454[1], 0.0f, 8.0f, HU3D_MOTATTR_NONE);
            Hu3DMotionSpeedSet(lbl_1_bss_458[1], 2.0f);
            break;
        case 0xB25:
            Hu3DMotionShiftSet(lbl_1_bss_458[1], lbl_1_bss_454[0], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
            Hu3DMotionSpeedSet(lbl_1_bss_458[1], 1.0f);
            break;
        case 0xBA2:
            Hu3DMotionShiftSet(lbl_1_bss_458[2], lbl_1_bss_454[1], 0.0f, 8.0f, HU3D_MOTATTR_NONE);
            Hu3DMotionSpeedSet(lbl_1_bss_458[2], 2.0f);
            break;
        case 0xBBB:
            Hu3DMotionShiftSet(lbl_1_bss_458[2], lbl_1_bss_454[0], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
            Hu3DMotionSpeedSet(lbl_1_bss_458[2], 1.0f);
            break;
        case 0xE40:
            Hu3DMotionShiftSet(lbl_1_bss_458[1], lbl_1_bss_454[1], 0.0f, 8.0f, HU3D_MOTATTR_NONE);
            Hu3DMotionSpeedSet(lbl_1_bss_458[1], 2.0f);
            break;
        case 0xE59:
            Hu3DMotionShiftSet(lbl_1_bss_458[1], lbl_1_bss_454[0], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
            Hu3DMotionSpeedSet(lbl_1_bss_458[1], 1.0f);
            break;
        case 0xE45:
            Hu3DMotionShiftSet(lbl_1_bss_458[2], lbl_1_bss_454[1], 0.0f, 8.0f, HU3D_MOTATTR_NONE);
            Hu3DMotionSpeedSet(lbl_1_bss_458[2], 2.0f);
            break;
        case 0xE5E:
            Hu3DMotionShiftSet(lbl_1_bss_458[2], lbl_1_bss_454[0], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
            Hu3DMotionSpeedSet(lbl_1_bss_458[2], 1.0f);
            break;
        case 0x111A:
            Hu3DMotionShiftSet(lbl_1_bss_458[1], lbl_1_bss_454[1], 0.0f, 8.0f, HU3D_MOTATTR_NONE);
            Hu3DMotionSpeedSet(lbl_1_bss_458[1], 2.0f);
            break;
        case 0x1133:
            Hu3DMotionShiftSet(lbl_1_bss_458[1], lbl_1_bss_454[0], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
            Hu3DMotionSpeedSet(lbl_1_bss_458[1], 1.0f);
            break;
        case 0x119C:
            Hu3DMotionShiftSet(lbl_1_bss_458[2], lbl_1_bss_454[1], 0.0f, 8.0f, HU3D_MOTATTR_NONE);
            Hu3DMotionSpeedSet(lbl_1_bss_458[2], 2.0f);
            break;
        case 0x11B5:
            Hu3DMotionShiftSet(lbl_1_bss_458[2], lbl_1_bss_454[0], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
            /* Retail sets the speed of model 1 here, not model 2 */
            Hu3DMotionSpeedSet(lbl_1_bss_458[1], 1.0f);
            break;
    }
    rotY += 90.0f;
    for (i = 0; i < 3; i++) {
        Hu3DModelObjPosGet(lbl_1_bss_46C[(i == 0) ? 0 : ((i == 1) ? 5 : 6)], (i == 0) ? "he0" : "he1", &pos);
        Hu3DModelPosSetV(lbl_1_bss_458[i], &pos);
        if (i == 0) {
            Hu3DModelRotSet(lbl_1_bss_458[i], 0.0f, 90.0f + lbl_1_bss_47C[lbl_1_bss_464][0].y, 0.0f);
        }
        else {
            Hu3DModelRotSet(lbl_1_bss_458[i], 0.0f, rotY, 0.0f);
        }
    }
}
void fn_1_7E24(void)
{
    s32 i;
    s32 j;

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 3; j++) {
            lbl_1_bss_248[i][j].unk00 = Hu3DModelCreate(HuDataSelHeapReadNum(DATA_m664 + 0x37, HU_MEMNUM_OVL, HEAP_MODEL));
            Hu3DModelCameraSet(lbl_1_bss_248[i][j].unk00, HU3D_CAM0);
            Hu3DModelShadowSet(lbl_1_bss_248[i][j].unk00);
            Hu3DModelPosSet(lbl_1_bss_248[i][j].unk00, 0.0f, 0.0f, 0.0f);
            Hu3DModelScaleSet(lbl_1_bss_248[i][j].unk00, 8.0f, 8.0f, 8.0f);
            Hu3DModelAttrSet(lbl_1_bss_248[i][j].unk00, HU3D_ATTR_DISPOFF);
            lbl_1_bss_248[i][j].unk38 = 0;
            lbl_1_bss_248[i][j].unk40 = 0;
            lbl_1_bss_248[i][j].unk1C.x = frandmod(400);
            if (frandmod(2)) {
                lbl_1_bss_248[i][j].unk1C.x *= -1.0f;
            }
            lbl_1_bss_248[i][j].unk1C.y = 250.0f;
            lbl_1_bss_248[i][j].unk1C.z = frandmod(400);
            if (frandmod(2)) {
                lbl_1_bss_248[i][j].unk1C.z *= -1.0f;
            }
            lbl_1_bss_248[i][j].unk44 = Hu3DModelCreate(HuDataSelHeapReadNum(DATA_m664 + 0x44, HU_MEMNUM_OVL, HEAP_DVD));
            Hu3DModelCameraSet(lbl_1_bss_248[i][j].unk44, HU3D_CAM0);
            Hu3DModelAttrSet(lbl_1_bss_248[i][j].unk44, HU3D_ATTR_DISPOFF);
            Hu3DModelScaleSet(lbl_1_bss_248[i][j].unk44, 3.5f, 3.5f, 3.5f);
            Hu3DModelLayerSet(lbl_1_bss_248[i][j].unk44, 5);
            lbl_1_bss_248[i][j].unk46 = Hu3DJointMotion(lbl_1_bss_248[i][j].unk44, HuDataSelHeapReadNum(DATA_m664 + 0x45, HU_MEMNUM_OVL, HEAP_DVD));
        }
    }
}

void fn_1_8244(void)
{
    s32 i;
    s32 slot;
    s32 j;
    s32 modelNo;
    s32 frame;
    float t;
    HuVecF pos;

    slot = lbl_1_bss_464;
    i = -1;
    switch (lbl_1_bss_8C0) {
        case 0xB22:
            i = 0;
            break;
        case 0xBB8:
            i = 1;
            break;
        case 0xE56:
            i = 0;
            break;
        case 0xE5B:
            i = 1;
            break;
        case 0x1130:
            i = 0;
            break;
        case 0x11B2:
            i = 1;
            break;
    }
    if (i != -1 && lbl_1_bss_248[i][slot].unk38 == 0) {
        lbl_1_bss_248[i][slot].unk38 = 1;
        lbl_1_bss_248[i][slot].unk3C = 0;
        modelNo = (i == 0) ? 5 : 6;
        Hu3DMotionSet(lbl_1_bss_46C[modelNo], lbl_1_bss_468[i]);
        Hu3DMotionSpeedSet(lbl_1_bss_46C[modelNo], 1.0f);
    }
    for (i = 0; i < 2; i++) {
        modelNo = (i == 0) ? 5 : 6;
        if (lbl_1_bss_248[i][slot].unk38 == 1) {
            frame = (lbl_1_bss_464 == 1) ? 0x21 : 0x14;
            if (Hu3DMotionTimeGet(lbl_1_bss_46C[modelNo]) < frame) {
                continue;
            }
            lbl_1_bss_248[i][slot].unk38 = 2;
            Hu3DModelObjPosGet(lbl_1_bss_46C[modelNo], "bom", &lbl_1_bss_248[i][slot].unk10);
        }
        else if (lbl_1_bss_248[i][slot].unk38 == 2) {
            if (lbl_1_bss_248[i][slot].unk3C == 0) {
                fn_1_B910(0x853, lbl_1_bss_46C[modelNo], 1);
            }
            lbl_1_bss_248[i][slot].unk3C++;
            t = lbl_1_bss_248[i][slot].unk3C / 120.0f;
            lbl_1_bss_248[i][slot].pos.x = t * lbl_1_bss_248[i][slot].unk1C.x + (1.0f - t) * lbl_1_bss_248[i][slot].unk10.x;
            lbl_1_bss_248[i][slot].pos.y = t * lbl_1_bss_248[i][slot].unk1C.y + (1.0f - t) * lbl_1_bss_248[i][slot].unk10.y + 1200.0 * sin(M_PI * t);
            lbl_1_bss_248[i][slot].pos.z = t * lbl_1_bss_248[i][slot].unk1C.z + (1.0f - t) * lbl_1_bss_248[i][slot].unk10.z;
            Hu3DModelPosSetV(lbl_1_bss_248[i][slot].unk00, &lbl_1_bss_248[i][slot].pos);
            Hu3DModelAttrReset(lbl_1_bss_248[i][slot].unk00, HU3D_ATTR_DISPOFF);
            if (lbl_1_bss_248[i][slot].pos.y < lbl_1_bss_248[i][slot].unk1C.y - 10.0f && lbl_1_bss_248[i][slot].unk40 == 0) {
                lbl_1_bss_248[i][slot].unk40 = (lbl_1_bss_248[i][slot].unk1C.y > 0.0f) ? 1 : -1;
                if (lbl_1_bss_248[i][slot].unk40 == 1) {
                    fn_1_B910(0x854, lbl_1_bss_248[i][slot].unk00, 1);
                }
                else {
                    fn_1_B910(0x85C, lbl_1_bss_248[i][slot].unk00, 1);
                }
            }
            if (lbl_1_bss_248[i][slot].unk40 != 0) {
                pos = lbl_1_bss_248[i][slot].pos;
                Hu3DModelPosSetV(lbl_1_bss_248[i][slot].unk44, &pos);
                Hu3DModelRotSet(lbl_1_bss_248[i][slot].unk44, 0.0f, frandmod(360), 0.0f);
                Hu3DModelAttrReset(lbl_1_bss_248[i][slot].unk44, HU3D_ATTR_DISPOFF);
                Hu3DMotionSet(lbl_1_bss_248[i][slot].unk44, lbl_1_bss_248[i][slot].unk46);
                if (lbl_1_bss_248[i][slot].unk40 == 1) {
                    for (j = 0; j < 4; j++) {
                        if (lbl_1_bss_C8[j].player->actor->colGroundAttr & 0x407F) {
                            if (lbl_1_bss_C8[j].unk1C == 0) {
                                if (lbl_1_bss_C8[j].player->stunType == 0) {
                                    lbl_1_bss_C8[j].unk1C = 1;
                                    lbl_1_bss_C8[j].unk24 = 0;
                                    lbl_1_bss_C8[j].unk18 = lbl_1_bss_C8[j].player->omObj->mtnId[0];
                                    lbl_1_bss_C8[j].player->omObj->mtnId[0] = lbl_1_bss_C8[j].motId[2];
                                }
                                omVibrate(j, 20, 7, 3);
                            }
                            lbl_1_bss_3F8 = 180;
                        }
                    }
                    lbl_1_bss_248[i][slot].unk38 = 3;
                }
                else if (lbl_1_bss_248[i][slot].unk40 == -1) {
                    Hu3DModelAttrSet(lbl_1_bss_248[i][slot].unk00, HU3D_ATTR_DISPOFF);
                    Hu3DModelShadowReset(lbl_1_bss_248[i][slot].unk00);
                    lbl_1_bss_248[i][slot].unk38 = 4;
                }
                else {
                    lbl_1_bss_248[i][slot].unk38 = 3;
                    lbl_1_bss_248[i][slot].unk40 = 1;
                }
            }
        }
        else if (lbl_1_bss_248[i][slot].unk38 == 3) {
            if (lbl_1_bss_248[i][slot].unk40 % 2) {
                Hu3DModelScaleSet(lbl_1_bss_248[i][slot].unk00, 10.0f, 10.0f, 10.0f);
            }
            else {
                Hu3DModelScaleSet(lbl_1_bss_248[i][slot].unk00, 8.0f, 8.0f, 8.0f);
            }
            if (++lbl_1_bss_248[i][slot].unk40 == 5) {
                Hu3DModelAttrSet(lbl_1_bss_248[i][slot].unk00, HU3D_ATTR_DISPOFF);
                Hu3DModelShadowReset(lbl_1_bss_248[i][slot].unk00);
                lbl_1_bss_248[i][slot].unk38 = 4;
            }
        }
        if (Hu3DMotionTimeGet(lbl_1_bss_46C[modelNo]) == 79.0f) {
            Hu3DMotionSpeedSet(lbl_1_bss_46C[modelNo], 0.0f);
        }
    }
}
void fn_1_8E44(void)
{
    s32 i;
    s32 j;
    s32 hookNo;
    HU3D_MOTIONID motId;
    HuVecF pos;
    HuVecF rot;
    Mtx mtx;

    lbl_1_bss_84E = Hu3DModelCreate(HuDataSelHeapReadNum(DATA_m664 + 0x3E, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelCameraSet(lbl_1_bss_84E, HU3D_CAM0);
    Hu3DModelPosSetV(lbl_1_bss_84E, &lbl_1_bss_40C);
    Hu3DModelScaleSet(lbl_1_bss_84E, 10.0f, 10.0f, 10.0f);
    for (i = 0; i < 5; i++) {
        lbl_1_bss_844[i] = Hu3DModelCreate(HuDataSelHeapReadNum(DATA_m664 + ((lbl_1_bss_8E4 == 0) ? 0x3B : 0x41), HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelCameraSet(lbl_1_bss_844[i], HU3D_CAM0);
        Hu3DModelObjMtxGet(lbl_1_bss_84E, (i == 0) ? "ut_hook0" : ((i == 1) ? "ut_hook1" : ((i == 2) ? "ut_hook2" : ((i == 3) ? "ut_hook3" : "ut_hook4"))), mtx);
        Hu3DMtxTransGet(mtx, &pos);
        Hu3DMtxRotGet(mtx, &rot);
        Hu3DModelPosSetV(lbl_1_bss_844[i], &pos);
        Hu3DModelRotSetV(lbl_1_bss_844[i], &rot);
        Hu3DModelAttrSet(lbl_1_bss_844[i], HU3D_MOTATTR_LOOP);
        Hu3DMotionCalc(lbl_1_bss_844[i]);
        Hu3DMotionSpeedSet(lbl_1_bss_844[i], 0.0f);
        Hu3DModelScaleSet(lbl_1_bss_844[i], 10.0f, 10.0f, 10.0f);
        Hu3DModelAttrSet(lbl_1_bss_844[i], HU3D_ATTR_DISPOFF);
        for (j = 0; j < 4; j++) {
            lbl_1_bss_81C[i][j] = Hu3DModelCreate(HuDataSelHeapReadNum(DATA_m664 + 0x3C, HU_MEMNUM_OVL, HEAP_MODEL));
            Hu3DModelCameraSet(lbl_1_bss_81C[i][j], HU3D_CAM0);
            Hu3DModelObjPosGet(lbl_1_bss_844[i], (j == 0) ? "nuts_hook0" : ((j == 1) ? "nuts_hook1" : ((j == 2) ? "nuts_hook2" : "nuts_hook3")), &pos);
            Hu3DModelPosSetV(lbl_1_bss_81C[i][j], &pos);
            Hu3DModelScaleSet(lbl_1_bss_81C[i][j], 2.0f, 2.0f, 2.0f);
            Hu3DModelAttrSet(lbl_1_bss_81C[i][j], HU3D_ATTR_DISPOFF);
            Hu3DModelShadowSet(lbl_1_bss_81C[i][j]);
            lbl_1_bss_744[i][j] = frandmod(2);
            lbl_1_bss_744[i][j] *= frandmod(50);
            lbl_1_bss_6A4[i][j] = 0.0f;
            lbl_1_bss_6F4[i][j] = 0;
            lbl_1_bss_7CC[i][j][0] = Hu3DModelCreate(HuDataSelHeapReadNum(DATA_m664 + 0x3D, HU_MEMNUM_OVL, HEAP_MODEL));
            Hu3DModelCameraSet(lbl_1_bss_7CC[i][j][0], HU3D_CAM0);
            Hu3DModelAttrSet(lbl_1_bss_7CC[i][j][0], HU3D_ATTR_DISPOFF);
            Hu3DMotionSpeedSet(lbl_1_bss_7CC[i][j][0], 0.0f);
            Hu3DModelScaleSet(lbl_1_bss_7CC[i][j][0], 2.0f, 2.0f, 2.0f);
            Hu3DModelLayerSet(lbl_1_bss_7CC[i][j][0], 5);
            lbl_1_bss_7CC[i][j][1] = Hu3DModelCreate(HuDataSelHeapReadNum(DATA_m664 + 0x42, HU_MEMNUM_OVL, HEAP_MODEL));
            Hu3DModelCameraSet(lbl_1_bss_7CC[i][j][1], HU3D_CAM0);
            Hu3DModelAttrSet(lbl_1_bss_7CC[i][j][1], HU3D_ATTR_DISPOFF);
            Hu3DMotionSpeedSet(lbl_1_bss_7CC[i][j][1], 0.0f);
            Hu3DModelScaleSet(lbl_1_bss_7CC[i][j][1], 2.0f, 2.0f, 2.0f);
            Hu3DModelLayerSet(lbl_1_bss_7CC[i][j][1], 5);
        }
        hookNo = frandmod(3);
        sprintf(lbl_1_bss_798[i], "%s", (hookNo == 0) ? "uk_hook" : ((hookNo == 1) ? "uk_hook1" : "uk_hook2"));
    }
    lbl_1_bss_7CA = Hu3DModelCreate(HuDataSelHeapReadNum(DATA_m664 + 0x3F, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelCameraSet(lbl_1_bss_7CA, HU3D_CAM0);
    Hu3DModelObjMtxGet(lbl_1_bss_844[0], lbl_1_bss_798[0], mtx);
    Hu3DMtxTransGet(mtx, &pos);
    Hu3DMtxRotGet(mtx, &rot);
    Hu3DModelPosSetV(lbl_1_bss_7CA, &pos);
    Hu3DModelRotSetV(lbl_1_bss_7CA, &rot);
    Hu3DModelScaleSet(lbl_1_bss_7CA, 1.5f, 1.5f, 1.5f);
    Hu3DModelAttrSet(lbl_1_bss_7CA, HU3D_ATTR_DISPOFF);
    motId = Hu3DJointMotion(lbl_1_bss_7CA, HuDataSelHeapReadNum(DATA_m664 + 0x40, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DMotionSet(lbl_1_bss_7CA, motId);
    Hu3DModelAttrSet(lbl_1_bss_7CA, HU3D_MOTATTR_LOOP);
    Hu3DMotionSpeedSet(lbl_1_bss_7CA, 0.0f);
}
void fn_1_9704(void)
{
    s32 i;
    s32 j;
    s32 hookNo;
    s32 frame;
    HuVecF pos;
    HuVecF rot;
    HuVecF begin;
    HuVecF end;
    u32 polyCode;
    Mtx mtx;

    if (lbl_1_bss_8C0 == 0) {
        for (j = 0; j < 5; j++) {
            Hu3DMotionSpeedSet(lbl_1_bss_844[j], 1.0f);
        }
        Hu3DMotionSpeedSet(lbl_1_bss_7CA, 1.0f);
        lbl_1_bss_794 = 0.0f;
    }
    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_8C0 >= 0x672 && lbl_1_bss_744[0][i] != 0) {
            frame = lbl_1_bss_744[0][i] + 0x672;
            if (lbl_1_bss_8C0 >= frame) {
                lbl_1_bss_6A4[0][i] += 0.2f * (lbl_1_bss_8C0 - frame);
            }
            if (lbl_1_bss_8C0 == frame) {
                fn_1_B910(0x85A, lbl_1_bss_81C[0][i], 1);
            }
        }
        if (lbl_1_bss_8C0 >= 0x6F4 && lbl_1_bss_744[1][i] != 0) {
            frame = lbl_1_bss_744[1][i] + 0x6F4;
            if (lbl_1_bss_8C0 >= frame) {
                lbl_1_bss_6A4[1][i] += 0.2f * (lbl_1_bss_8C0 - frame);
            }
            if (lbl_1_bss_8C0 == frame) {
                fn_1_B910(0x85A, lbl_1_bss_81C[1][i], 1);
            }
        }
        if (lbl_1_bss_8C0 >= 0x744 && lbl_1_bss_744[2][i] != 0) {
            frame = lbl_1_bss_744[2][i] + 0x744;
            if (lbl_1_bss_8C0 >= frame) {
                lbl_1_bss_6A4[2][i] += 0.2f * (lbl_1_bss_8C0 - frame);
            }
            if (lbl_1_bss_8C0 == frame) {
                fn_1_B910(0x85A, lbl_1_bss_81C[2][i], 1);
            }
        }
        if (lbl_1_bss_8C0 >= 0x7E4 && lbl_1_bss_744[3][i] != 0) {
            frame = lbl_1_bss_744[3][i] + 0x7E4;
            if (lbl_1_bss_8C0 >= frame) {
                lbl_1_bss_6A4[3][i] += 0.2f * (lbl_1_bss_8C0 - frame);
            }
            if (lbl_1_bss_8C0 == frame) {
                fn_1_B910(0x85A, lbl_1_bss_81C[3][i], 1);
            }
        }
        if (lbl_1_bss_8C0 >= 0x843 && lbl_1_bss_744[4][i] != 0) {
            frame = lbl_1_bss_744[4][i] + 0x843;
            if (lbl_1_bss_8C0 >= frame) {
                lbl_1_bss_6A4[4][i] += 0.2f * (lbl_1_bss_8C0 - frame);
            }
            if (lbl_1_bss_8C0 == frame) {
                fn_1_B910(0x85A, lbl_1_bss_81C[4][i], 1);
            }
        }
    }
    Hu3DModelPosSetV(lbl_1_bss_84E, &lbl_1_bss_40C);
    for (j = 0; j < 5; j++) {
        Hu3DModelObjPosGet(lbl_1_bss_84E, (j == 0) ? "ut_hook0" : ((j == 1) ? "ut_hook1" : ((j == 2) ? "ut_hook2" : ((j == 3) ? "ut_hook3" : "ut_hook4"))), &pos);
        Hu3DModelPosSetV(lbl_1_bss_844[j], &pos);
        for (i = 0; i < 4; i++) {
            Hu3DModelObjPosGet(lbl_1_bss_844[j], (i == 0) ? "nuts_hook0" : ((i == 1) ? "nuts_hook1" : ((i == 2) ? "nuts_hook2" : "nuts_hook3")), &pos);
            pos.y -= lbl_1_bss_6A4[j][i];
            Hu3DModelPosSetV(lbl_1_bss_81C[j][i], &pos);
            if (lbl_1_bss_6F4[j][i] == 0) {
                begin = pos;
                end = pos;
                end.y -= 44.0f;
                /* Retail passes a 4-byte local as the 0x1C-byte poly: the hit overwrites end, begin and rot.x */
                if (end.y > 50.0f && MgActorColMapPolyGet(&begin, &end, -1, (MGACTOR_COLMAP_POLY *)&polyCode)) {
                    lbl_1_bss_6F4[j][i] = 1;
                    fn_1_B910(0x852, lbl_1_bss_81C[j][i], 1);
                }
                if (pos.y < 0.0f) {
                    lbl_1_bss_6F4[j][i] = -1;
                    fn_1_B910(0x85C, lbl_1_bss_81C[j][i], 1);
                }
            }
            if (lbl_1_bss_6F4[j][i] == 1) {
                Hu3DMotionSpeedSet(lbl_1_bss_7CC[j][i][0], 1.0f);
                Hu3DModelAttrSet(lbl_1_bss_81C[j][i], HU3D_ATTR_DISPOFF);
                Hu3DModelAttrReset(lbl_1_bss_7CC[j][i][0], HU3D_ATTR_DISPOFF);
                Hu3DModelPosSetV(lbl_1_bss_7CC[j][i][0], &pos);
                lbl_1_bss_6F4[j][i] = 2;
                Hu3DModelShadowReset(lbl_1_bss_81C[j][i]);
            }
            else if (lbl_1_bss_6F4[j][i] == 2) {
                if (Hu3DMotionEndCheck(lbl_1_bss_7CC[j][i][0])) {
                    Hu3DModelAttrSet(lbl_1_bss_7CC[j][i][0], HU3D_ATTR_DISPOFF);
                }
            }
            if (lbl_1_bss_6F4[j][i] == -1) {
                Hu3DMotionSpeedSet(lbl_1_bss_7CC[j][i][1], 1.0f);
                Hu3DModelAttrReset(lbl_1_bss_7CC[j][i][1], HU3D_ATTR_DISPOFF);
                Hu3DModelPosSetV(lbl_1_bss_7CC[j][i][1], &pos);
                lbl_1_bss_6F4[j][i] = -2;
                Hu3DModelShadowReset(lbl_1_bss_81C[j][i]);
            }
            else if (lbl_1_bss_6F4[j][i] == -2) {
                if (Hu3DMotionEndCheck(lbl_1_bss_7CC[j][i][1])) {
                    Hu3DModelAttrSet(lbl_1_bss_7CC[j][i][1], HU3D_ATTR_DISPOFF);
                    Hu3DModelAttrSet(lbl_1_bss_81C[j][i], HU3D_ATTR_DISPOFF);
                }
            }
        }
    }
    hookNo = (lbl_1_bss_8C0 < 0x758) ? 0 : ((lbl_1_bss_8C0 < 0x7BC) ? 1 : ((lbl_1_bss_8C0 < 0x848) ? 2 : ((lbl_1_bss_8C0 < 0x8A2) ? 3 : 4)));
    Hu3DModelObjMtxGet(lbl_1_bss_844[hookNo], lbl_1_bss_798[hookNo], mtx);
    Hu3DMtxTransGet(mtx, &pos);
    frame = Hu3DMotionTimeGet(lbl_1_bss_7CA);
    if (frame >= 20 && frame < 60) {
        lbl_1_bss_794 += 4.5f;
        pos.y += 150.0 * HuSin(lbl_1_bss_794);
    }
    else {
        lbl_1_bss_794 = 0.0f;
    }
    Hu3DMtxRotGet(mtx, &rot);
    Hu3DModelPosSetV(lbl_1_bss_7CA, &pos);
    Hu3DModelRotSetV(lbl_1_bss_7CA, &rot);
    if (lbl_1_bss_8C0 >= 0x6A4 && lbl_1_bss_8C0 <= 0x94C && frame == 20) {
        fn_1_B910(0x85B, lbl_1_bss_7CA, 1);
    }
}
void fn_1_A428(void)
{
    s32 i;
    s32 j;

    switch (lbl_1_bss_8C0) {
        case 0xFA:
            for (i = 0; i < 4; i++) {
                Hu3DModelAttrSet(lbl_1_bss_85C[i][0], HU3D_ATTR_DISPOFF);
                Hu3DModelAttrSet(lbl_1_bss_85C[i][1], HU3D_ATTR_DISPOFF);
            }
            Hu3DModelAttrSet(lbl_1_bss_85A, HU3D_ATTR_DISPOFF);
            break;
        case 0x3E8:
            for (i = 0; i < 16; i++) {
                Hu3DModelAttrSet(lbl_1_bss_874[i], HU3D_ATTR_DISPOFF);
            }
            Hu3DModelAttrSet(lbl_1_bss_86C, HU3D_ATTR_DISPOFF);
            break;
        case 0x546:
            Hu3DModelAttrReset(lbl_1_bss_8A0[1], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrReset(lbl_1_bss_894[1], HU3D_ATTR_DISPOFF);
            break;
        case 0x60E:
            Hu3DModelAttrSet(lbl_1_bss_8A0[0], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrSet(lbl_1_bss_894[0], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrSet(lbl_1_bss_89C, HU3D_ATTR_DISPOFF);
            Hu3DModelAttrReset(lbl_1_bss_89E, HU3D_ATTR_DISPOFF);
            break;
        case 0x6A4:
            Hu3DModelAttrReset(lbl_1_bss_7CA, HU3D_ATTR_DISPOFF);
            for (i = 0; i < 5; i++) {
                Hu3DModelAttrReset(lbl_1_bss_844[i], HU3D_ATTR_DISPOFF);
                for (j = 0; j < 4; j++) {
                    Hu3DModelAttrReset(lbl_1_bss_81C[i][j], HU3D_ATTR_DISPOFF);
                }
            }
            break;
        case 0x7D0:
            Hu3DModelAttrReset(lbl_1_bss_8A0[2], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrReset(lbl_1_bss_894[2], HU3D_ATTR_DISPOFF);
            break;
        case 0x9C4:
            Hu3DModelAttrSet(lbl_1_bss_89E, HU3D_ATTR_DISPOFF);
            for (i = 0; i < 5; i++) {
                Hu3DModelAttrSet(lbl_1_bss_844[i], HU3D_ATTR_DISPOFF);
                for (j = 0; j < 4; j++) {
                    Hu3DModelAttrSet(lbl_1_bss_81C[i][j], HU3D_ATTR_DISPOFF);
                    Hu3DModelAttrSet(lbl_1_bss_7CC[i][j][0], HU3D_ATTR_DISPOFF);
                    Hu3DModelAttrSet(lbl_1_bss_7CC[i][j][1], HU3D_ATTR_DISPOFF);
                }
            }
            Hu3DModelAttrSet(lbl_1_bss_7CA, HU3D_ATTR_DISPOFF);
            Hu3DModelAttrReset(lbl_1_bss_69E[0], HU3D_ATTR_DISPOFF);
            for (i = 0; i < 7; i++) {
                Hu3DModelAttrReset(lbl_1_bss_46C[i], HU3D_ATTR_DISPOFF);
            }
            for (i = 0; i < 3; i++) {
                Hu3DModelAttrReset(lbl_1_bss_458[i], HU3D_ATTR_DISPOFF);
            }
            break;
        case 0xC80:
            Hu3DModelAttrReset(lbl_1_bss_69E[1], HU3D_ATTR_DISPOFF);
            break;
        case 0xCE4:
            Hu3DModelAttrReset(lbl_1_bss_8A0[3], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrReset(lbl_1_bss_894[3], HU3D_ATTR_DISPOFF);
            break;
        case 0xE92:
            Hu3DModelAttrSet(lbl_1_bss_8A0[1], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrSet(lbl_1_bss_894[1], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrReset(lbl_1_bss_69E[2], HU3D_ATTR_DISPOFF);
            break;
        case 0xFA0:
            Hu3DModelAttrSet(lbl_1_bss_8A0[2], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrSet(lbl_1_bss_894[2], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrSet(lbl_1_bss_69E[0], HU3D_ATTR_DISPOFF);
            break;
        case 0xF6E:
            Hu3DModelAttrSet(lbl_1_bss_69E[1], HU3D_ATTR_DISPOFF);
            break;
    }
}

void fn_1_A8F0(void)
{
    s32 i;
    s32 j;

    for (i = 0; i < 4; i++) {
        Hu3DModelAttrSet(lbl_1_bss_C8[i].unk58, HU3D_ATTR_DISPOFF);
    }
    for (i = 0; i < 4; i++) {
        Hu3DModelAttrSet(lbl_1_bss_8A0[i], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(lbl_1_bss_894[i], HU3D_ATTR_DISPOFF);
    }
    Hu3DModelAttrSet(lbl_1_bss_89E, HU3D_ATTR_DISPOFF);
    for (i = 0; i < 16; i++) {
        Hu3DModelAttrSet(lbl_1_bss_874[i], HU3D_ATTR_DISPOFF);
    }
    Hu3DModelAttrSet(lbl_1_bss_89C, HU3D_ATTR_DISPOFF);
    for (i = 0; i < 2; i++) {
        Hu3DModelAttrSet(lbl_1_bss_870[i], HU3D_ATTR_DISPOFF);
    }
    Hu3DModelAttrSet(lbl_1_bss_86C, HU3D_ATTR_DISPOFF);
    for (i = 0; i < 4; i++) {
        Hu3DModelAttrSet(lbl_1_bss_85C[i][0], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(lbl_1_bss_85C[i][1], HU3D_ATTR_DISPOFF);
    }
    Hu3DModelAttrSet(lbl_1_bss_85A, HU3D_ATTR_DISPOFF);
    for (i = 0; i < 3; i++) {
        Hu3DModelAttrSet(lbl_1_bss_69E[i], HU3D_ATTR_DISPOFF);
    }
    for (i = 0; i < 7; i++) {
        Hu3DModelAttrSet(lbl_1_bss_46C[i], HU3D_ATTR_DISPOFF);
    }
    for (i = 0; i < 3; i++) {
        Hu3DModelAttrSet(lbl_1_bss_458[i], HU3D_ATTR_DISPOFF);
    }
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 3; j++) {
            Hu3DModelAttrSet(lbl_1_bss_248[i][j].unk00, HU3D_ATTR_DISPOFF);
            Hu3DModelAttrSet(lbl_1_bss_248[i][j].unk44, HU3D_ATTR_DISPOFF);
        }
    }
    for (i = 0; i < 5; i++) {
        Hu3DModelAttrSet(lbl_1_bss_844[i], HU3D_ATTR_DISPOFF);
        for (j = 0; j < 4; j++) {
            Hu3DModelAttrSet(lbl_1_bss_81C[i][j], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrSet(lbl_1_bss_7CC[i][j][0], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrSet(lbl_1_bss_7CC[i][j][1], HU3D_ATTR_DISPOFF);
        }
    }
    Hu3DModelAttrSet(lbl_1_bss_7CA, HU3D_ATTR_DISPOFF);
}
void fn_1_AC58(s32 playerNo)
{
    s32 i;
    s32 rnd;
    s32 action;
    s32 setWait;
    s32 noPad;
    float speed;
    HuVecF pos;
    HuVecF targetPos;
    HuVecF dir;
    float dist;

    if (lbl_1_bss_C8[playerNo].unk20 != 0 || lbl_1_bss_C8[playerNo].unk1C != 0) {
        MgPlayerPadSet(lbl_1_bss_C8[playerNo].player, 0, 0, 0, 0);
        return;
    }
    fn_1_B8FC(&lbl_1_bss_18[playerNo], 0, 0, 0, 0);
    pos = lbl_1_bss_C8[playerNo].player->actor->pos;
    pos.y = 0.0f;
    setWait = noPad = 0;
    if (lbl_1_bss_C8[playerNo].player->actor->colGroundAttr & 0x407F) {
        if (lbl_1_bss_18[playerNo].unk0C != 0) {
            lbl_1_bss_18[playerNo].unk0C--;
            MgPlayerPadSet(lbl_1_bss_C8[playerNo].player, 0, 0, 0, 0);
            return;
        }
        if (lbl_1_bss_C8[playerNo].player->stunType != 0 && lbl_1_bss_18[playerNo].comDif <= 1) {
            MgPlayerPadSet(lbl_1_bss_C8[playerNo].player, 0, 0, 0, 0);
            return;
        }
        targetPos.x = targetPos.y = targetPos.z = 0.0f;
        PSVECSubtract(&targetPos, &pos, &dir);
        dist = PSVECMag(&dir);
        if (lbl_1_bss_18[playerNo].unk14 != 0) {
            lbl_1_bss_18[playerNo].unk14 = 0;
        }
        if (lbl_1_bss_18[playerNo].unk08 == 0) {
            for (i = 0; i < 4; i++) {
                if (i != playerNo && lbl_1_bss_C8[i].unk20 == 0 && lbl_1_bss_C8[i].unk1C > 0) {
                    lbl_1_bss_18[playerNo].unk10 = i;
                    break;
                }
            }
            if (lbl_1_bss_18[playerNo].unk10 == -1) {
                for (i = 0; i < 4; i++) {
                    if (i != playerNo && lbl_1_bss_C8[i].unk20 == 0) {
                        if (frandmod(2)) {
                            lbl_1_bss_18[playerNo].unk10 = i;
                            break;
                        }
                        if (lbl_1_bss_18[playerNo].unk10 <= -3) {
                            lbl_1_bss_18[playerNo].unk10 = i;
                        }
                        else if (i == 3) {
                            i = 0;
                            lbl_1_bss_18[playerNo].unk10--;
                        }
                    }
                }
            }
        }
        else if (lbl_1_bss_18[playerNo].unk10 != -1) {
            targetPos = lbl_1_bss_C8[lbl_1_bss_18[playerNo].unk10].player->actor->pos;
            targetPos.y = 0.0f;
            noPad = 1;
            MgPlayerComStkOn(lbl_1_bss_C8[playerNo].player);
            speed = (lbl_1_bss_18[playerNo].comDif == 3) ? 10.0f : ((lbl_1_bss_18[playerNo].comDif == 2) ? 8.0f : ((lbl_1_bss_18[playerNo].comDif == 1) ? 6.0f : 5.0f));
            if (MgPlayerVecChase(lbl_1_bss_C8[playerNo].player, &targetPos, speed, 100.0f)) {
                MgPlayerComStkOff(lbl_1_bss_C8[playerNo].player);
                noPad = 0;
                if (lbl_1_bss_18[playerNo].comDif == 3) {
                    action = frandmod(2) ? 1 : 2;
                }
                else if (lbl_1_bss_18[playerNo].comDif == 2) {
                    action = frandmod(3) ? 2 : 1;
                }
                else if (lbl_1_bss_18[playerNo].comDif == 1) {
                    rnd = frandmod(10);
                    action = (rnd > 4) ? 1 : ((rnd > 1) ? 2 : 0);
                }
                else {
                    rnd = frandmod(10);
                    action = (rnd > 5) ? 1 : ((rnd > 1) ? 2 : 0);
                }
                targetPos = lbl_1_bss_C8[lbl_1_bss_18[playerNo].unk10].player->actor->pos;
                targetPos.y = 0.0f;
                PSVECSubtract(&targetPos, &pos, &dir);
                if (action == 1) {
                    fn_1_B8FC(&lbl_1_bss_18[playerNo], dir.x, -dir.z, 0x100, 0);
                    lbl_1_bss_18[playerNo].unk0C = 0;
                }
                else if (action == 2) {
                    fn_1_B8FC(&lbl_1_bss_18[playerNo], dir.x, -dir.z, 0x200, 0);
                    setWait = 1;
                }
                else {
                    lbl_1_bss_18[playerNo].unk10 = -1;
                    lbl_1_bss_18[playerNo].unk08 = 0;
                }
            }
        }
        else {
            lbl_1_bss_18[playerNo].unk08 = 0;
        }
    }
    else if (lbl_1_bss_18[playerNo].unk14 != 0) {
        targetPos.x = targetPos.y = targetPos.z = 0.0f;
        PSVECSubtract(&targetPos, &pos, &dir);
        PSVECNormalize(&dir, &dir);
        PSVECScale(&dir, &dir, 50.0f);
        fn_1_B8FC(&lbl_1_bss_18[playerNo], dir.x, -dir.z, 0, 0x100);
    }
    else if (lbl_1_bss_18[playerNo].unk10 != -1) {
        targetPos = lbl_1_bss_C8[lbl_1_bss_18[playerNo].unk10].player->actor->pos;
        targetPos.y = 0.0f;
        PSVECSubtract(&targetPos, &pos, &dir);
        PSVECNormalize(&dir, &dir);
        PSVECScale(&dir, &dir, 10.0f);
        if (++lbl_1_bss_18[playerNo].unk0C < 5) {
            fn_1_B8FC(&lbl_1_bss_18[playerNo], dir.x, -dir.z, 0, 0x100);
        }
        else {
            if (lbl_1_bss_18[playerNo].comDif >= 2) {
                fn_1_B8FC(&lbl_1_bss_18[playerNo], 0, 0, 0x200, 0x100);
            }
            else if (lbl_1_bss_18[playerNo].comDif == 1) {
                if (frandmod(3) == 0) {
                    fn_1_B8FC(&lbl_1_bss_18[playerNo], 0, 0, 0x200, 0x100);
                }
            }
            else if (frandmod(5) == 0) {
                fn_1_B8FC(&lbl_1_bss_18[playerNo], 0, 0, 0x200, 0x100);
            }
            setWait = 1;
        }
    }
    else {
        lbl_1_bss_18[playerNo].unk08 = 0;
    }
    if (setWait) {
        lbl_1_bss_18[playerNo].unk0C = (lbl_1_bss_18[playerNo].comDif == 3) ? 0 : ((lbl_1_bss_18[playerNo].comDif == 2) ? 60 : ((lbl_1_bss_18[playerNo].comDif == 1) ? 120 : 180));
    }
    /* Retail reads lbl_1_bss_C8[-1] here when there is no target */
    if (lbl_1_bss_C8[lbl_1_bss_18[playerNo].unk10].unk20 != 0) {
        lbl_1_bss_18[playerNo].unk10 = -1;
        lbl_1_bss_18[playerNo].unk08 = 0;
    }
    if (lbl_1_bss_18[playerNo].unk10 > -1) {
        lbl_1_bss_18[playerNo].unk08++;
        lbl_1_bss_18[playerNo].unk08 %= 300;
        if (lbl_1_bss_18[playerNo].unk08 == 0) {
            lbl_1_bss_18[playerNo].unk10 = -1;
        }
    }
    if (!noPad) {
        MgPlayerPadSet(lbl_1_bss_C8[playerNo].player, lbl_1_bss_18[playerNo].unk18, lbl_1_bss_18[playerNo].unk1C, lbl_1_bss_18[playerNo].unk20, lbl_1_bss_18[playerNo].unk24);
    }
}

void fn_1_B8FC(M664_COM *com, s32 stkX, s32 stkY, s32 btnDown, s32 btn)
{
    com->unk18 = stkX;
    com->unk1C = stkY;
    com->unk20 = btnDown;
    com->unk24 = btn;
}
s16 fn_1_B910(s16 seId, s16 modelId, s16 camBit)
{
    s32 panMin;
    s32 pan;
    s32 panMax;
    s16 seNo;
    float x;
    float scale;
    HuVecF pos;
    HuVecF scrPos;

    panMin = 0x20;
    panMax = 0x60;
    scale = 576.0f / (panMax - panMin);
    pos = Hu3DData[modelId].pos;
    Hu3D3Dto2D(&pos, camBit, &scrPos);
    if ((seId & 0x7FFF) == 0x85C || (seId & 0x7FFF) == 0x85E || (seId & 0x7FFF) == 0x85D || (seId & 0x7FFF) == 0x856 || (seId & 0x7FFF) == 0x85B
        || (seId & 0x7FFF) == 0x85A) {
        if (scrPos.x < 0.0f) {
            scrPos.x = 0.0f;
        }
        if (scrPos.x > 576.0) {
            scrPos.x = 576.0f;
        }
    }
    else {
        if (scrPos.x < 0.0f || scrPos.x > 576.0f) {
            return -1;
        }
        if (scrPos.y < 0.0f || scrPos.y > 480.0f) {
            return -1;
        }
    }
    if ((seId & 0x7FFF) == 0x85C || (seId & 0x7FFF) == 0x85E || (seId & 0x7FFF) == 0x85D || (seId & 0x7FFF) == 0x856 || (seId & 0x7FFF) == 0x853
        || (seId & 0x7FFF) == 0x854 || (seId & 0x7FFF) == 0x85B || (seId & 0x7FFF) == 0x85A || (seId & 0x7FFF) == 0x852) {
        x = scrPos.x;
    }
    else {
        x = 576.0f - scrPos.x;
    }
    pan = panMin + (s32)(x / scale);
    if (!(seId & 0x8000)) {
        seNo = HuAudFXPlay(seId & 0x7FFF);
        if ((seId & 0x7FFF) == 0x856) {
            lbl_1_bss_8 = seNo;
        }
    }
    else {
        seNo = lbl_1_bss_8;
    }
    HuAudFXPanning(seNo, pan);
    return seNo;
}
/* @@END@@ */
