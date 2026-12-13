/* @@HEAD@@ */
#include "REL/m630dll/m630.h"
#include "game/frand.h"
#include "math.h"

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

/* .bss is laid out in reverse definition order */
HUPROCESS *lbl_1_bss_834;
M630_WORK lbl_1_bss_828;
s32 lbl_1_bss_824;
M630_PLAYER lbl_1_bss_754[4];
s32 lbl_1_bss_750;
HuVecF lbl_1_bss_744;
M630_CART lbl_1_bss_6FC[3];
M630_WHEEL lbl_1_bss_6E4[3];
M630_TRAIL lbl_1_bss_1D4[3];
M630_COM lbl_1_bss_174[4];
s32 lbl_1_bss_170;
s32 lbl_1_bss_16C;
float lbl_1_bss_168;
M630_NPC lbl_1_bss_28[10];
s32 lbl_1_bss_18[4];
s32 lbl_1_bss_C[3];
s32 lbl_1_bss_8;
OMOBJMAN *lbl_1_bss_0;

MGSEQ_PARAM lbl_1_data_0 = {
    30,
    2,
    fn_1_F0,
    fn_1_3BC,
    fn_1_3DC,
    fn_1_3FC,
    fn_1_428,
    fn_1_448,
    fn_1_474,
    fn_1_494,
    fn_1_4B4,
};

s32 lbl_1_data_28[9] = {
    DATANUM(DATA_mariomot, 0x00),
    DATANUM(DATA_mariomot, 0x01),
    DATANUM(DATA_mariomot, 0x02),
    DATANUM(DATA_mariomot, 0x15),
    DATANUM(DATA_mariomot, 0x27),
    DATANUM(DATA_mariomot, 0x28),
    DATANUM(DATA_mario, 0x9A),
    DATANUM(DATA_mario, 0x9B),
    DATANUM(DATA_mariomot, 0x22),
};

HuVecF lbl_1_data_4C[4] = {
    { 300.0f, 0.0f, -2360.0f },
    { 300.0f, 0.0f, -763.58f },
    { 100.0f, 0.0f, -444.296f },
    { -100.0f, 0.0f, -123.149f },
};

float lbl_1_data_7C[4][2] = {
    { 0.0f, 300.0f },
    { 300.0f, 100.0f },
    { 0.0f, -100.0f },
    { -300.0f, -300.0f },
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
    lbl_1_bss_0 = omInitObjMan(200, 0x2000);
    omGameSysInit(lbl_1_bss_0);
    MgSeqCreate(&lbl_1_data_0);
}

void fn_1_F0(s16 mode, s16 frameNo)
{
    HuVecF lightPos = { 0.0f, 1000.0f, 5000.0f };
    HuVecF lightDir = { 0.0f, -1.0f, -1.0f };
    GXColor lightColor = { 255, 255, 255, 255 };
    HuVecF shadowPos = { 0.0f, 5000.0f, -2500.0f };
    HuVecF shadowUp = { 0.0f, 1.0f, 0.0f };
    HuVecF shadowTarget = { 0.0f, 0.0f, -2800.0f };
    OM_CAMERA_VIEW view;
    HU3D_LIGHTID lightId;

    Hu3DCameraCreate(HU3D_CAM0);
    Hu3DCameraViewportSet(HU3D_CAM0, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraPerspectiveSet(HU3D_CAM0, 10.0f, 20.0f, 30000.0f, 1.2f);
    omAddObjEx(lbl_1_bss_0, 0x7FDA, 0, 0, -1, omOutView);
    {
        HuVecF center = { 0.0f, 349.71820068359375f, -451.86000061035156f };
        HuVecF *centerP = &center;
        view.center = *centerP;
    }
    {
        HuVecF rot = { -22.577001571655273f, 0.0f, 0.0f };
        HuVecF *rotP = &rot;
        view.rot = *rotP;
    }
    view.zoom = 8000.0f;
    omCameraViewSet(&view);
    lightId = Hu3DGLightCreateV(&lightPos, &lightDir, &lightColor);
    Hu3DGLightStaticSet(lightId, TRUE);
    Hu3DGLightInfinitytSet(lightId);
    Hu3DShadowCreate(-60.0f, 20.0f, 10000.0f);
    Hu3DShadowColSet(0, 0, 0);
    Hu3DShadowTPLvlSet(0.5f);
    Hu3DShadowPosSet(&shadowPos, &shadowUp, &shadowTarget);
    fn_1_4E8();
    MgSeqModeNext();
}

void fn_1_3BC(s16 mode, s16 frameNo)
{
    fn_1_5D0();
}

void fn_1_3DC(s16 mode, s16 frameNo)
{
    fn_1_AF0();
}

void fn_1_3FC(s16 mode, s16 frameNo)
{
    if (fn_1_594()) {
        MgSeqModeNext();
    }
}

void fn_1_428(s16 mode, s16 frameNo)
{
    fn_1_B50();
}

void fn_1_448(s16 mode, s16 frameNo)
{
    if (fn_1_1670()) {
        MgSeqModeNext();
    }
}

void fn_1_474(s16 mode, s16 frameNo)
{
    fn_1_1E70();
}

void fn_1_494(s16 mode, s16 frameNo)
{
    fn_1_1E90();
}

void fn_1_4B4(s16 mode, s16 frameNo)
{
    HuAudAllStop();
    Hu3DModelAllKill();
    Hu3DLightAllKill();
    omOvlReturnEx(1, 1);
}

void fn_1_4E8(void)
{
    fn_1_1EB0();
    fn_1_25E0();
    lbl_1_bss_828.timer = 0;
    lbl_1_bss_828.count = -1;
    lbl_1_bss_828.endTime = 0;
    lbl_1_bss_170 = 0;
    lbl_1_bss_824 = 0;
    lbl_1_bss_C[0] = lbl_1_bss_C[1] = lbl_1_bss_C[2] = -1;
    lbl_1_bss_8 = -1;
}

s32 fn_1_594(void)
{
    lbl_1_bss_824 = fn_1_24F0();
    fn_1_75C8();
    return lbl_1_bss_824;
}

void fn_1_5D0(void)
{
    s32 i;

    for (i = 0; i < 4; i++) {
        HuPadStkX[lbl_1_bss_754[i].padNo] = 0;
        HuPadStkY[lbl_1_bss_754[i].padNo] = 0;
        HuPadBtnDown[lbl_1_bss_754[i].padNo] &= ~PAD_BUTTON_A;
    }
    lbl_1_bss_828.timer++;
    if (lbl_1_bss_828.count == -1) {
        if (lbl_1_bss_1D4[0].pos[0].z < -1900.0f && lbl_1_bss_754[0].pos.x > lbl_1_data_4C[2].x) {
            HuPadStkX[lbl_1_bss_754[0].padNo] = -56;
            if (lbl_1_bss_754[0].pos.x <= 20.0f + lbl_1_data_4C[2].x) {
                lbl_1_bss_828.count = 12;
            }
        }
        if (lbl_1_bss_1D4[1].pos[0].z < -1900.0f && lbl_1_bss_754[0].pos.x > lbl_1_data_4C[3].x) {
            HuPadStkX[lbl_1_bss_754[0].padNo] = -56;
            if (lbl_1_bss_754[0].pos.x <= 20.0f + lbl_1_data_4C[3].x) {
                lbl_1_bss_828.count = 12;
            }
        }
        if (lbl_1_bss_1D4[2].pos[0].z < -1900.0f) {
            HuPadStkX[lbl_1_bss_754[0].padNo] = -56;
            if (lbl_1_bss_754[0].pos.x <= 20.0f + -lbl_1_data_4C[0].x) {
                lbl_1_bss_828.count = 12;
            }
        }
    } else {
        if (--lbl_1_bss_828.count >= 0) {
            HuPadStkX[lbl_1_bss_754[0].padNo] = -lbl_1_bss_828.count;
            HuPadStkY[lbl_1_bss_754[0].padNo] = lbl_1_bss_828.count - 12;
        }
        if (lbl_1_bss_828.count == 0) {
            if (lbl_1_bss_754[0].pos.x <= 20.0f + -lbl_1_data_4C[0].x) {
                lbl_1_bss_828.count = -2;
            } else {
                lbl_1_bss_828.count = -1;
            }
            HuPadStkX[lbl_1_bss_754[0].padNo] = 0;
            HuPadStkY[lbl_1_bss_754[0].padNo] = 0;
            lbl_1_bss_754[0].rotY = 0.0f;
        }
    }
    fn_1_78A4(&lbl_1_bss_754[0]);
    fn_1_4010();
    if (lbl_1_bss_828.timer == 30) {
        HuPadBtnDown[lbl_1_bss_754[1].padNo] = PAD_BUTTON_A;
    } else if (lbl_1_bss_828.timer == 60) {
        HuPadBtnDown[lbl_1_bss_754[2].padNo] = PAD_BUTTON_A;
    } else if (lbl_1_bss_828.timer == 90) {
        HuPadBtnDown[lbl_1_bss_754[3].padNo] = PAD_BUTTON_A;
    }
    for (i = 1; i < 4; i++) {
        fn_1_43E8(i);
    }
    for (i = 0; i < 3; i++) {
        Hu3DModelPosSetV(lbl_1_bss_1D4[i].model[0], &lbl_1_bss_1D4[i].pos[0]);
    }
}

void fn_1_AF0(void)
{
    lbl_1_bss_828.timer = lbl_1_bss_828.count = 0;
    if (lbl_1_bss_8 == -1) {
        lbl_1_bss_8 = HuAudBGMPlay(81);
    }
}

void fn_1_B50(void)
{
    s32 i;
    s32 j;
    s32 playerNo1;
    s32 playerNo2;
    s32 playerNo3;
    s32 playerNo4;
    HuVecF pos;

    for (i = 0; i < 4; i++) {
        HuPadStkX[lbl_1_bss_754[i].padNo] = 0;
        HuPadStkY[lbl_1_bss_754[i].padNo] = 0;
        HuPadBtnDown[lbl_1_bss_754[i].padNo] &= ~PAD_BUTTON_A;
    }
    if (lbl_1_bss_828.count == 0) {
        if (lbl_1_bss_824 == 0) {
            lbl_1_bss_754[0].curMotId = lbl_1_bss_754[0].motId[0];
            CharMotionShiftSet(lbl_1_bss_754[0].charNo, lbl_1_bss_754[0].motId[0], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
        }
        for (i = 1; i < 4; i++) {
            lbl_1_bss_754[i].unk2C = 0;
            CharMotionShiftSet(lbl_1_bss_754[i].charNo, lbl_1_bss_754[i].motId[0], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
            Hu3DMotionSpeedSet(lbl_1_bss_754[i].charNo, 1.0f);
            Hu3DModelAttrReset(lbl_1_bss_754[i].model, HU3D_ATTR_DISPOFF);
            HuAudFXStop(lbl_1_bss_C[i - 1]);
            lbl_1_bss_C[i - 1] = -1;
        }
        HuPrcKill(lbl_1_bss_834);
        if (lbl_1_bss_824 == 0) {
            MgSeqWinnerSet(lbl_1_bss_754[0].charNo, -1, -1, -1);
            playerNo1 = lbl_1_bss_18[0];
            if (!_CheckFlag(FLAG_MG_PRACTICE)) {
                GwPlayer[playerNo1].mgCoinBonus = 10;
            }
        } else {
            MgSeqWinnerSet(lbl_1_bss_754[1].charNo, lbl_1_bss_754[2].charNo, lbl_1_bss_754[3].charNo, -1);
            playerNo2 = lbl_1_bss_18[1];
            if (!_CheckFlag(FLAG_MG_PRACTICE)) {
                GwPlayer[playerNo2].mgCoinBonus = 10;
            }
            playerNo3 = lbl_1_bss_18[2];
            if (!_CheckFlag(FLAG_MG_PRACTICE)) {
                GwPlayer[playerNo3].mgCoinBonus = 10;
            }
            playerNo4 = lbl_1_bss_18[3];
            if (!_CheckFlag(FLAG_MG_PRACTICE)) {
                GwPlayer[playerNo4].mgCoinBonus = 10;
            }
        }
        HuAudSStreamFadeOut(lbl_1_bss_8, 100);
    }
    if (lbl_1_bss_824 != 0) {
        if (lbl_1_bss_828.count == 0) {
            Hu3DModelShadowReset(lbl_1_bss_754[0].model);
            lbl_1_bss_744.x = (lbl_1_bss_754[0].pos.x > 0.0f) ? 15.0f : -15.0f;
        }
        if (lbl_1_bss_828.timer % 30 == 0) {
            lbl_1_bss_828.count++;
        }
        if (lbl_1_bss_828.count <= 5) {
            lbl_1_bss_828.timer++;
            lbl_1_bss_828.timer = lbl_1_bss_828.timer % 30;
            lbl_1_bss_754[0].pos.y = lbl_1_data_4C[0].y + (300.0f / lbl_1_bss_828.count) * sin(M_PI * (6.0f * lbl_1_bss_828.timer) / 180.0);
            lbl_1_bss_754[0].pos.x += lbl_1_bss_744.x;
            Hu3DModelPosSetV(lbl_1_bss_754[0].model, &lbl_1_bss_754[0].pos);
            lbl_1_bss_754[0].rotY += (lbl_1_bss_744.x > 0.0f) ? -3.0f : 3.0f;
            Hu3DModelRotSet(lbl_1_bss_754[0].model, 0.0f, lbl_1_bss_754[0].rotY, 0.0f);
        }
    } else {
        lbl_1_bss_828.count = 1;
    }
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 15; j++) {
            if (lbl_1_bss_1D4[i].state[j] != 0) {
                if (lbl_1_bss_1D4[i].state[j] == -1 || lbl_1_bss_1D4[i].state[j] == 1) {
                    if (1.0f == lbl_1_bss_1D4[i].tpLvl[j]) {
                        pos = lbl_1_bss_754[lbl_1_bss_1D4[i].playerNo[j]].pos;
                        pos.y += 70.0f;
                        pos.z += 65.2f;
                        Hu3DModelPosSetV(lbl_1_bss_1D4[i].effModel[j], &lbl_1_bss_1D4[i].pos[j]);
                        Hu3DModelAttrReset(lbl_1_bss_1D4[i].effModel[j], HU3D_ATTR_DISPOFF);
                        Hu3DMotionSpeedSet(lbl_1_bss_1D4[i].effModel[j], 1.0f);
                        Hu3DMotionTimeSet(lbl_1_bss_1D4[i].effModel[j], 0.0f);
                        Hu3DModelScaleSet(lbl_1_bss_1D4[i].effModel[j], 1.8f, 1.8f, 1.8f);
                    }
                    Hu3DModelScaleSet(lbl_1_bss_1D4[i].model[j], 1.8f + (5.0f - 5.0f * lbl_1_bss_1D4[i].tpLvl[j]), 1.8f + (5.0f - 5.0f * lbl_1_bss_1D4[i].tpLvl[j]), 1.8f + (5.0f - 5.0f * lbl_1_bss_1D4[i].tpLvl[j]));
                }
                Hu3DModelTPLvlSet(lbl_1_bss_1D4[i].model[j], lbl_1_bss_1D4[i].tpLvl[j]);
                lbl_1_bss_1D4[i].tpLvl[j] -= 0.1f;
                if (lbl_1_bss_1D4[i].tpLvl[j] < 0.0f) {
                    lbl_1_bss_1D4[i].tpLvl[j] = 0.0f;
                    Hu3DModelAttrSet(lbl_1_bss_1D4[i].model[j], HU3D_ATTR_DISPOFF);
                    Hu3DModelScaleSet(lbl_1_bss_1D4[i].model[j], 1.8f, 1.8f, 1.8f);
                    lbl_1_bss_1D4[i].state[j] = 0;
                }
            }
        }
    }
    fn_1_75C8();
}

s32 fn_1_1670(void)
{
    s32 i;
    s32 result;
    s32 doneNum;
    s32 dirNo;
    s32 dir;
    float target;

    result = 0;
    doneNum = 0;
    for (i = 0; i < 4; i++) {
        HuPadStkX[lbl_1_bss_754[i].padNo] = 0;
        HuPadStkY[lbl_1_bss_754[i].padNo] = 0;
        HuPadBtnDown[lbl_1_bss_754[i].padNo] &= ~PAD_BUTTON_A;
    }
    if (lbl_1_bss_824 == 0) {
        lbl_1_bss_824 = -1;
        lbl_1_bss_828.timer = 0;
    }
    if (lbl_1_bss_824 == -1) {
        if (lbl_1_bss_828.timer == 0) {
            if (lbl_1_bss_754[0].pos.x < lbl_1_data_7C[0][1]) {
                HuPadStkX[lbl_1_bss_754[0].padNo] = 56;
                if (lbl_1_bss_754[0].pos.x >= lbl_1_data_7C[0][1] - 20.0f) {
                    lbl_1_bss_828.timer = 12;
                }
                lbl_1_bss_828.count = 0;
            } else {
                HuPadStkX[lbl_1_bss_754[0].padNo] = -56;
                if (lbl_1_bss_754[0].pos.x <= 20.0f + lbl_1_data_7C[0][1]) {
                    lbl_1_bss_828.timer = 12;
                }
                lbl_1_bss_828.count = 1;
            }
        } else {
            if (--lbl_1_bss_828.timer >= 0) {
                if (lbl_1_bss_828.count == 0) {
                    HuPadStkX[lbl_1_bss_754[0].padNo] = lbl_1_bss_828.timer;
                } else {
                    HuPadStkX[lbl_1_bss_754[0].padNo] = -lbl_1_bss_828.timer;
                }
                HuPadStkY[lbl_1_bss_754[0].padNo] = lbl_1_bss_828.timer - 12;
            }
            if (lbl_1_bss_828.timer == 0) {
                lbl_1_bss_824 = 2;
                HuPadStkX[lbl_1_bss_754[0].padNo] = 0;
                HuPadStkY[lbl_1_bss_754[0].padNo] = 0;
                lbl_1_bss_754[0].rotY = 0.0f;
            }
        }
        fn_1_78A4(&lbl_1_bss_754[0]);
    } else if (lbl_1_bss_824 == 1) {
        Hu3DModelAttrSet(lbl_1_bss_754[0].model, HU3D_ATTR_DISPOFF);
        CharMotionUpdateSet(lbl_1_bss_754[0].charNo, lbl_1_data_28[8], FALSE);
    }
    for (i = 0; i < 3; i++) {
        if (lbl_1_bss_754[i + 1].rotY > 0.0f) {
            if (180.0f == lbl_1_bss_754[i + 1].rotY) {
                CharMotionShiftSet(lbl_1_bss_754[i + 1].charNo, lbl_1_bss_754[i + 1].motId[1], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
            }
            lbl_1_bss_754[i + 1].rotY -= 6.0f;
            if (lbl_1_bss_754[i + 1].rotY <= 0.0f) {
                lbl_1_bss_754[i + 1].rotY = 0.0f;
                CharMotionShiftSet(lbl_1_bss_754[i + 1].charNo, lbl_1_bss_754[i + 1].motId[0], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
            }
        }
        dirNo = (lbl_1_bss_824 == 1) ? 0 : 1;
        target = lbl_1_data_7C[i + 1][dirNo];
        dir = (lbl_1_bss_6FC[i].pos.x < target) ? 0 : 1;
        lbl_1_bss_6FC[i].dir = dir;
        if (fn_1_3B2C(i + 1, target)) {
            doneNum++;
        }
    }
    fn_1_4010();
    if (lbl_1_bss_824 > 0 && doneNum == 3) {
        if (++lbl_1_bss_828.endTime >= 15) {
            if (lbl_1_bss_824 == 1) {
                CharMotionShiftSet(lbl_1_bss_754[1].charNo, lbl_1_bss_754[1].motId[4], 0.0f, 8.0f, HU3D_MOTATTR_NONE);
                CharMotionShiftSet(lbl_1_bss_754[2].charNo, lbl_1_bss_754[2].motId[4], 0.0f, 8.0f, HU3D_MOTATTR_NONE);
                CharMotionShiftSet(lbl_1_bss_754[3].charNo, lbl_1_bss_754[3].motId[4], 0.0f, 8.0f, HU3D_MOTATTR_NONE);
            } else {
                CharMotionShiftSet(lbl_1_bss_754[0].charNo, lbl_1_bss_754[0].motId[4], 0.0f, 8.0f, HU3D_MOTATTR_NONE);
                CharMotionShiftSet(lbl_1_bss_754[1].charNo, lbl_1_bss_754[1].motId[5], 0.0f, 8.0f, HU3D_MOTATTR_NONE);
                CharMotionShiftSet(lbl_1_bss_754[2].charNo, lbl_1_bss_754[2].motId[5], 0.0f, 8.0f, HU3D_MOTATTR_NONE);
                CharMotionShiftSet(lbl_1_bss_754[3].charNo, lbl_1_bss_754[3].motId[5], 0.0f, 8.0f, HU3D_MOTATTR_NONE);
            }
            result = 1;
            MgSeqModeChangeOn();
        }
    } else {
        MgSeqModeChangeOff();
    }
    fn_1_75C8();
    return result;
}

void fn_1_1E70(void)
{
    fn_1_75C8();
}

void fn_1_1E90(void)
{
    fn_1_75C8();
}

void fn_1_1EB0(void)
{
    s32 i;
    s32 playerIdx;
    s32 k;
    s32 j;
    s32 comNum;
    s32 others[3];
    s32 order[3];

    for (i = 0; i < 4; i++) {
        if (GwPlayerConf[i].grpNo == 0) {
            lbl_1_bss_750 = i;
            break;
        }
    }
    for (i = 0, k = 0; i < 4; i++) {
        if (i != lbl_1_bss_750) {
            others[k++] = i;
        }
    }
    switch (frandmod(6)) {
        case 0:
            order[0] = others[0];
            order[1] = others[1];
            order[2] = others[2];
            break;
        case 1:
            order[0] = others[0];
            order[1] = others[2];
            order[2] = others[1];
            break;
        case 2:
            order[0] = others[1];
            order[1] = others[0];
            order[2] = others[2];
            break;
        case 3:
            order[0] = others[1];
            order[1] = others[2];
            order[2] = others[0];
            break;
        case 4:
            order[0] = others[2];
            order[1] = others[0];
            order[2] = others[1];
            break;
        case 5:
            order[0] = others[2];
            order[1] = others[1];
            order[2] = others[0];
            break;
    }
    for (i = 0, comNum = 1, k = 0; i < 4; i++) {
        playerIdx = (i == lbl_1_bss_750) ? 0 : comNum++;
        lbl_1_bss_754[playerIdx].charNo = GwPlayerConf[(playerIdx == 0) ? i : order[k]].charNo;
        lbl_1_bss_754[playerIdx].model = CharModelCreate(lbl_1_bss_754[playerIdx].charNo, 2);
        lbl_1_bss_754[playerIdx].pos = lbl_1_data_4C[playerIdx];
        Hu3DModelPosSetV(lbl_1_bss_754[playerIdx].model, &lbl_1_bss_754[playerIdx].pos);
        lbl_1_bss_754[playerIdx].rotY = (playerIdx == 0) ? 0.0f : 180.0f;
        Hu3DModelRotSet(lbl_1_bss_754[playerIdx].model, 0.0f, lbl_1_bss_754[playerIdx].rotY, 0.0f);
        Hu3DModelCameraSet(lbl_1_bss_754[playerIdx].model, HU3D_CAM0);
        Hu3DModelAttrSet(lbl_1_bss_754[playerIdx].model, HU3D_MOTATTR_LOOP);
        if (playerIdx == 0) {
            Hu3DModelShadowSet(lbl_1_bss_754[playerIdx].model);
        }
        Hu3DModelLayerSet(lbl_1_bss_754[playerIdx].model, 1);
        CharEffectLayerSet(3);
        for (j = 0; j < 9; j++) {
            lbl_1_bss_754[playerIdx].motId[j] = CharMotionCreate(lbl_1_bss_754[playerIdx].charNo, lbl_1_data_28[j]);
        }
        lbl_1_bss_754[playerIdx].curMotId = lbl_1_bss_754[playerIdx].motId[(playerIdx == 0) ? 0 : 6];
        CharMotionSet(lbl_1_bss_754[playerIdx].charNo, lbl_1_bss_754[playerIdx].curMotId);
        CharMotionDataClose(lbl_1_bss_754[playerIdx].charNo);
        lbl_1_bss_754[playerIdx].padNo = GwPlayerConf[(playerIdx == 0) ? i : order[k]].padNo;
        lbl_1_bss_754[playerIdx].unk2C = 0;
        lbl_1_bss_754[playerIdx].unk30 = 0;
        lbl_1_bss_174[playerIdx].comDif = GwPlayerConf[(playerIdx == 0) ? i : order[k]].comDif;
        lbl_1_bss_174[playerIdx].type = GwPlayerConf[(playerIdx == 0) ? i : order[k]].type;
        lbl_1_bss_174[playerIdx].unk08 = 0;
        lbl_1_bss_174[playerIdx].unk0C = 0;
        lbl_1_bss_174[playerIdx].unk10 = 1;
        lbl_1_bss_174[playerIdx].unk14 = 0;
        if (playerIdx != 0) {
            k++;
        }
        lbl_1_bss_18[playerIdx] = i;
    }
    lbl_1_bss_834 = HuPrcChildCreate(fn_1_4F10, 100, 0x2000, 0, HuPrcCurrentGet());
}

s32 fn_1_24F0(void)
{
    s32 result;
    s32 i;

    result = 0;
    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_174[i].type != 0) {
            fn_1_52F4(i);
        }
        if (i == 0) {
            if (lbl_1_bss_754[i].unk2C >= 0) {
                fn_1_78A4(&lbl_1_bss_754[i]);
            }
        } else {
            fn_1_3464(i);
        }
    }
    for (i = 0; i < 4; i++) {
        if (i > 0) {
            fn_1_43E8(i);
        }
        if (fn_1_4CD4(i)) {
            return 1;
        }
    }
    fn_1_4010();
    return result;
}

void fn_1_25E0(void)
{
    HuVecF wheelPos[3] = {
        { 0.0f, -52.4391f, -800.944f },
        { 0.0f, -52.4391f, -471.727f },
        { 0.0f, -52.4391f, -152.798f },
    };
    HuVecF npcPos[10] = {
        { 630.0f, -172.866f, -1900.0f },
        { -816.0f, -172.866f, -500.0f },
        { 699.0f, -172.866f, -937.8f },
        { 715.0f, -172.866f, -826.0f },
        { 710.6762f, -172.866f, -714.227f },
        { 703.0f, -172.866f, -610.0f },
        { 700.0f, -172.866f, -483.0f },
        { 710.0f, -172.866f, -381.0f },
        { 690.0f, -172.866f, -250.0f },
        { 700.0f, -172.866f, -107.0f },
    };
    float npcRot[10] = { -72.0f, -13.0f, -95.0f, -137.0f, -145.0f, -76.0f, -88.0f, -110.0f, -100.0f, -100.0f };
    HuVecF pos;
    s32 i;
    s32 j;
    HU3D_MODELID modelId;
    HU3D_MOTIONID motId;
    float maxTime;

    for (i = 0; i < 2; i++) {
        modelId = Hu3DModelCreateData(DATA_m630 + i);
        Hu3DModelCameraSet(modelId, HU3D_CAM0);
        Hu3DModelPosSet(modelId, 0.0f, 0.0f, 0.0f);
        Hu3DModelRotSet(modelId, 0.0f, 0.0f, 0.0f);
        Hu3DModelShadowMapSet(modelId);
        Hu3DModelLayerSet(modelId, 0);
    }
    modelId = Hu3DModelCreateData(DATANUM(DATA_m630, 0x02));
    Hu3DModelCameraSet(modelId, HU3D_CAM0);
    Hu3DModelPosSet(modelId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(modelId, 0.0f, 0.0f, 0.0f);
    modelId = Hu3DModelCreateData(DATANUM(DATA_m630, 0x03));
    Hu3DModelCameraSet(modelId, HU3D_CAM0);
    Hu3DModelPosSet(modelId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(modelId, 0.0f, 0.0f, 0.0f);
    Hu3DModelShadowMapSet(modelId);
    for (i = 0; i < 5; i++) {
        modelId = Hu3DModelCreateData(DATANUM(DATA_m630, 0x0F) + i);
        Hu3DModelCameraSet(modelId, HU3D_CAM0);
        Hu3DModelPosSet(modelId, 0.0f, 0.0f, 0.0f);
        Hu3DModelRotSet(modelId, 0.0f, 0.0f, 0.0f);
        if (i == 4) {
            Hu3DModelAttrSet(modelId, HU3D_MOTATTR_LOOP);
        }
    }
    for (i = 0; i < 3; i++) {
        lbl_1_bss_6FC[i].model = Hu3DModelCreateData(DATANUM(DATA_m630, 0x04) + i);
        Hu3DModelCameraSet(lbl_1_bss_6FC[i].model, HU3D_CAM0);
        lbl_1_bss_6FC[i].pos = lbl_1_bss_754[i + 1].pos;
        Hu3DModelPosSetV(lbl_1_bss_6FC[i].model, &lbl_1_bss_6FC[i].pos);
        Hu3DModelRotSet(lbl_1_bss_6FC[i].model, 0.0f, 0.0f, 0.0f);
        lbl_1_bss_6FC[i].dir = 1;
        lbl_1_bss_6FC[i].shadowModel = Hu3DModelCreateData(DATANUM(DATA_m630, 0x07));
        Hu3DModelCameraSet(lbl_1_bss_6FC[i].shadowModel, HU3D_CAM0);
        Hu3DModelPosSet(lbl_1_bss_6FC[i].shadowModel, lbl_1_bss_6FC[i].pos.x, 0.0f, lbl_1_bss_6FC[i].pos.z);
        Hu3DModelRotSet(lbl_1_bss_6FC[i].shadowModel, 0.0f, 0.0f, 0.0f);
        Hu3DModelLayerSet(lbl_1_bss_6FC[i].shadowModel, 2);
        lbl_1_bss_6E4[i].model = Hu3DModelCreateData(DATANUM(DATA_m630, 0x08) + i);
        Hu3DModelCameraSet(lbl_1_bss_6E4[i].model, HU3D_CAM0);
        Hu3DModelPosSetV(lbl_1_bss_6E4[i].model, &wheelPos[i]);
        lbl_1_bss_6E4[i].rotX = 0.0f;
        Hu3DModelRotSet(lbl_1_bss_6E4[i].model, lbl_1_bss_6E4[i].rotX, 0.0f, 0.0f);
        for (j = 0; j < 15; j++) {
            lbl_1_bss_1D4[i].model[j] = Hu3DModelCreateData(DATANUM(DATA_m630, 0x0B) + frandmod(4));
            Hu3DModelCameraSet(lbl_1_bss_1D4[i].model[j], HU3D_CAM0);
            lbl_1_bss_1D4[i].pos[j] = lbl_1_bss_754[i + 1].pos;
            lbl_1_bss_1D4[i].pos[j].y += 70.0f;
            lbl_1_bss_1D4[i].pos[j].z -= 65.2f;
            Hu3DModelPosSetV(lbl_1_bss_1D4[i].model[j], &lbl_1_bss_1D4[i].pos[j]);
            Hu3DModelRotSet(lbl_1_bss_1D4[i].model[j], 0.0f, 0.0f, 0.0f);
            lbl_1_bss_1D4[i].tpLvl[j] = 0.0f;
            Hu3DModelTPLvlSet(lbl_1_bss_1D4[i].model[j], lbl_1_bss_1D4[i].tpLvl[j]);
            Hu3DModelAttrSet(lbl_1_bss_1D4[i].model[j], HU3D_ATTR_DISPOFF);
            lbl_1_bss_1D4[i].state[j] = 0;
            Hu3DModelShadowSet(lbl_1_bss_1D4[i].model[j]);
            Hu3DModelScaleSet(lbl_1_bss_1D4[i].model[j], 1.8f, 1.8f, 1.8f);
            lbl_1_bss_1D4[i].effModel[j] = Hu3DModelCreateData(DATANUM(DATA_m630, 0x1A));
            Hu3DModelCameraSet(lbl_1_bss_1D4[i].effModel[j], HU3D_CAM0);
            pos = lbl_1_bss_754[i + 1].pos;
            pos.y += 70.0f;
            pos.z += 65.2f;
            Hu3DModelPosSetV(lbl_1_bss_1D4[i].effModel[j], &pos);
            Hu3DModelRotSet(lbl_1_bss_1D4[i].effModel[j], 0.0f, 0.0f, 0.0f);
            Hu3DModelAttrSet(lbl_1_bss_1D4[i].effModel[j], HU3D_ATTR_DISPOFF);
            Hu3DModelLayerSet(lbl_1_bss_1D4[i].effModel[j], 3);
            Hu3DMotionSpeedSet(lbl_1_bss_1D4[i].effModel[j], 0.0f);
            Hu3DMotionTimeSet(lbl_1_bss_1D4[i].effModel[j], 0.0f);
        }
        lbl_1_bss_1D4[i].unk14C = 0;
        lbl_1_bss_1D4[i].unk150 = 0;
    }
    for (i = 0; i < 2; i++) {
        modelId = Hu3DModelCreateData(DATANUM(DATA_m630, 0x14));
        Hu3DModelCameraSet(modelId, HU3D_CAM0);
        if (i == 0) {
            Hu3DModelPosSet(modelId, 759.0895f, -172.928f, -1294.64f);
            Hu3DModelRotSet(modelId, 0.0f, -111.728f, 0.0f);
        } else {
            Hu3DModelPosSet(modelId, -743.932f, -172.928f, -697.841f);
            Hu3DModelRotSet(modelId, 0.0f, -183.92f, 0.0f);
        }
        Hu3DModelAttrSet(modelId, HU3D_MOTATTR_LOOP);
        motId = Hu3DJointMotionData(modelId, DATANUM(DATA_m630, 0x15));
        Hu3DMotionSet(modelId, motId);
        Hu3DModelShadowSet(modelId);
    }
    for (i = 0; i < 10; i++) {
        lbl_1_bss_28[i].model = Hu3DModelCreateData(DATANUM(DATA_m630, 0x16));
        Hu3DModelCameraSet(lbl_1_bss_28[i].model, HU3D_CAM0);
        Hu3DModelPosSetV(lbl_1_bss_28[i].model, &npcPos[i]);
        Hu3DModelRotSet(lbl_1_bss_28[i].model, 0.0f, npcRot[i], 0.0f);
        Hu3DModelAttrSet(lbl_1_bss_28[i].model, HU3D_MOTATTR_LOOP);
        lbl_1_bss_28[i].motId[0] = Hu3DJointMotionData(lbl_1_bss_28[i].model, DATANUM(DATA_m630, 0x17));
        lbl_1_bss_28[i].motId[1] = Hu3DJointMotionData(lbl_1_bss_28[i].model, DATANUM(DATA_m630, 0x19));
        Hu3DMotionSet(lbl_1_bss_28[i].model, lbl_1_bss_28[i].motId[0]);
        maxTime = Hu3DMotionMotionMaxTimeGet(lbl_1_bss_28[i].motId[0]);
        Hu3DMotionTimeSet(lbl_1_bss_28[i].model, frandmod((s32)maxTime));
        Hu3DModelShadowSet(lbl_1_bss_28[i].model);
        lbl_1_bss_28[i].unk18 = 0;
    }
}

void fn_1_3464(s32 playerNo)
{
    s32 idx;
    s32 j;

    idx = playerNo - 1;
    if (lbl_1_bss_1D4[idx].unk14C > 0 && lbl_1_bss_1D4[idx].unk14C < 16) {
        if (lbl_1_bss_C[idx] != -1) {
            HuAudFXStop(lbl_1_bss_C[idx]);
            lbl_1_bss_C[idx] = -1;
        }
        return;
    }
    if (lbl_1_bss_C[idx] == -1) {
        lbl_1_bss_C[idx] = HuAudFXPlay((idx == 0) ? 0x72A : ((idx == 1) ? 0x72B : 0x72C));
    }
    if (idx == 0) {
        if (lbl_1_bss_6FC[idx].dir == 0) {
            lbl_1_bss_6FC[idx].pos.x += 3.3333333f;
            if (lbl_1_bss_6FC[idx].pos.x > 400.0f) {
                lbl_1_bss_6FC[idx].pos.x = 400.0f;
                lbl_1_bss_6FC[idx].dir = 1;
            }
            lbl_1_bss_6E4[idx].rotX -= 3.3333333f;
        } else {
            lbl_1_bss_6FC[idx].pos.x -= 3.3333333f;
            if (lbl_1_bss_6FC[idx].pos.x < -400.0f) {
                lbl_1_bss_6FC[idx].pos.x = -400.0f;
                lbl_1_bss_6FC[idx].dir = 0;
            }
            lbl_1_bss_6E4[idx].rotX += 3.3333333f;
        }
    } else if (idx == 1) {
        if (lbl_1_bss_6FC[idx].dir == 0) {
            lbl_1_bss_6FC[idx].pos.x += 5.0f;
            if (lbl_1_bss_6FC[idx].pos.x > 400.0f) {
                lbl_1_bss_6FC[idx].pos.x = 400.0f;
                lbl_1_bss_6FC[idx].dir = 1;
            }
            lbl_1_bss_6E4[idx].rotX -= 5.0f;
        } else {
            lbl_1_bss_6FC[idx].pos.x -= 5.0f;
            if (lbl_1_bss_6FC[idx].pos.x < -400.0f) {
                lbl_1_bss_6FC[idx].pos.x = -400.0f;
                lbl_1_bss_6FC[idx].dir = 0;
            }
            lbl_1_bss_6E4[idx].rotX += 5.0f;
        }
    } else {
        if (lbl_1_bss_6FC[idx].dir == 0) {
            lbl_1_bss_6FC[idx].pos.x += 10.0f;
            if (lbl_1_bss_6FC[idx].pos.x > 400.0f) {
                lbl_1_bss_6FC[idx].pos.x = 400.0f;
                lbl_1_bss_6FC[idx].dir = 1;
            }
            lbl_1_bss_6E4[idx].rotX -= 10.0f;
        } else {
            lbl_1_bss_6FC[idx].pos.x -= 10.0f;
            if (lbl_1_bss_6FC[idx].pos.x < -400.0f) {
                lbl_1_bss_6FC[idx].pos.x = -400.0f;
                lbl_1_bss_6FC[idx].dir = 0;
            }
            lbl_1_bss_6E4[idx].rotX += 10.0f;
        }
    }
    lbl_1_bss_754[playerNo].pos = lbl_1_bss_6FC[idx].pos;
    for (j = 0; j < 15; j++) {
        if (lbl_1_bss_1D4[idx].state[j] == 0) {
            lbl_1_bss_1D4[idx].pos[j] = lbl_1_bss_754[idx + 1].pos;
            lbl_1_bss_1D4[idx].pos[j].y += 70.0f;
            lbl_1_bss_1D4[idx].pos[j].z -= 65.2f;
        }
    }
}

s32 fn_1_3B2C(s32 playerNo, float target)
{
    s32 result;
    s32 idx;

    result = 0;
    idx = playerNo - 1;
    if (lbl_1_bss_C[idx] == -1) {
        lbl_1_bss_C[idx] = HuAudFXPlay((idx == 0) ? 0x72A : ((idx == 1) ? 0x72B : 0x72C));
    }
    if (idx == 0) {
        if (lbl_1_bss_6FC[idx].dir == 0) {
            lbl_1_bss_6FC[idx].pos.x += 3.3333333f;
            if (lbl_1_bss_6FC[idx].pos.x > target) {
                lbl_1_bss_6FC[idx].pos.x = target;
                result = 1;
            } else {
                lbl_1_bss_6E4[idx].rotX -= 3.3333333f;
            }
        } else {
            lbl_1_bss_6FC[idx].pos.x -= 3.3333333f;
            if (lbl_1_bss_6FC[idx].pos.x < target) {
                lbl_1_bss_6FC[idx].pos.x = target;
                result = 1;
            } else {
                lbl_1_bss_6E4[idx].rotX += 3.3333333f;
            }
        }
    } else if (idx == 1) {
        if (lbl_1_bss_6FC[idx].dir == 0) {
            lbl_1_bss_6FC[idx].pos.x += 5.0f;
            if (lbl_1_bss_6FC[idx].pos.x > target) {
                lbl_1_bss_6FC[idx].pos.x = target;
                result = 1;
            } else {
                lbl_1_bss_6E4[idx].rotX -= 5.0f;
            }
        } else {
            lbl_1_bss_6FC[idx].pos.x -= 5.0f;
            if (lbl_1_bss_6FC[idx].pos.x < target) {
                lbl_1_bss_6FC[idx].pos.x = target;
                result = 1;
            } else {
                lbl_1_bss_6E4[idx].rotX += 5.0f;
            }
        }
    } else {
        if (lbl_1_bss_6FC[idx].dir == 0) {
            lbl_1_bss_6FC[idx].pos.x += 10.0f;
            if (lbl_1_bss_6FC[idx].pos.x > target) {
                lbl_1_bss_6FC[idx].pos.x = target;
                result = 1;
            } else {
                lbl_1_bss_6E4[idx].rotX -= 10.0f;
            }
        } else {
            lbl_1_bss_6FC[idx].pos.x -= 10.0f;
            if (lbl_1_bss_6FC[idx].pos.x < target) {
                lbl_1_bss_6FC[idx].pos.x = target;
                result = 1;
            } else {
                lbl_1_bss_6E4[idx].rotX += 10.0f;
            }
        }
    }
    lbl_1_bss_754[playerNo].pos = lbl_1_bss_6FC[idx].pos;
    if (result && lbl_1_bss_C[idx] > -1) {
        HuAudFXStop(lbl_1_bss_C[idx]);
        lbl_1_bss_C[idx] = -2;
    }
    return result;
}

/* @@PART2@@ */
void fn_1_4010(void)
{
}

void fn_1_43E8(s32 playerNo)
{
}

s32 fn_1_4CD4(s32 playerNo)
{
    return 0;
}

void fn_1_4F10(void)
{
}

void fn_1_52F4(s32 playerNo)
{
}

void fn_1_6360(void)
{
}

void fn_1_6D70(void)
{
}

void fn_1_7204(void)
{
}

void fn_1_75C8(void)
{
}

void fn_1_7724(void)
{
}

void fn_1_78A4(M630_PLAYER *player)
{
}

void fn_1_7C34(void)
{
}

void fn_1_7EF4(void)
{
}

/* @@END@@ */
