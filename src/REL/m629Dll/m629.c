/* @@HEAD@@ */
/* called without a prototype in this file */
#define HuAudSStreamFadeOut HuAudSStreamFadeOut_proto
#include "REL/m629Dll/m629.h"
#include "math.h"
#undef HuAudSStreamFadeOut
int HuAudSStreamFadeOut();

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

/* .bss is laid out in reverse definition order */
M629_HIT lbl_1_bss_69C[4][16];
M629_QUEUE lbl_1_bss_5FC[8];
OMOBJ *lbl_1_bss_5F8;
OMOBJ *lbl_1_bss_5F4;
OMOBJ *lbl_1_bss_5E4[4];
OMOBJ *lbl_1_bss_5E0;
s32 lbl_1_bss_5DC;
OMOBJMAN *lbl_1_bss_5D8;
s16 lbl_1_bss_5D4;
s32 lbl_1_bss_5D0;
Mtx lbl_1_bss_30[30];
s32 lbl_1_bss_2C;
s32 lbl_1_bss_28;
s32 lbl_1_bss_18[4];
s32 lbl_1_bss_14;
s32 lbl_1_bss_10;
s32 lbl_1_bss_C;
s32 lbl_1_bss_8;
MGTIMER *lbl_1_bss_4;
s32 lbl_1_bss_0;

s32 lbl_1_data_0[14] = {
    0x00900000, 0x00380000, 0x00C20000, 0x00F50000, 0x00EE0000, 0x00160000, 0x00E80000,
    0x00320000, 0x00D10000, 0x00B90000, 0x002C0000, 0x00B90000, 0x00B90000, 0x00B90000,
};
s32 lbl_1_data_38[10] = {
    0x00930000, 0x00930003, 0x00930004, 0x00930008, 0x0093000A,
    0x00930009, 0x008E0044, 0x008E0045, 0x00930027, 0x00930028,
};
u8 lbl_1_data_60[10] = { 3, 2, 2, 2, 2, 2, 1, 1, 3, 3 };
/* Motion n: loop off (1) or on (0), shift time, start frame */
u8 lbl_1_data_6A[10] = { 0, 1, 1, 1, 1, 1, 0, 1, 1, 1 };
u8 lbl_1_data_74[10] = { 8, 0, 0, 0, 0, 0, 0, 4, 8, 8 };
s32 lbl_1_data_80[10] = { 0, 0, 5, 0, 0, 0, 0, 1, 0, 0 };
s16 lbl_1_data_A8 = -1;
s32 lbl_1_data_AC = -1;
s32 lbl_1_data_B0 = -1;
s32 lbl_1_data_B4 = -1;
float lbl_1_data_B8[2] = { 0.0f, 0.0f };
s32 lbl_1_data_C0 = 1;
s32 lbl_1_data_C4 = 300;
s32 lbl_1_data_C8 = 0xFFFF;
s32 lbl_1_data_CC[4] = { -357, 116, 357, 596 };
s32 lbl_1_data_DC[4] = { 0, 65, 65, 65 };
s32 lbl_1_data_EC[4] = { 150, 140, 290, 140 };
MGSEQ_PARAM lbl_1_data_FC = {
    0,
    0,
    fn_1_58BC,
    fn_1_3324,
    fn_1_3328,
    fn_1_332C,
    fn_1_3330,
    fn_1_3334,
    fn_1_3338,
    fn_1_333C,
    fn_1_5A08,
};
u8 lbl_1_data_124[14] = { 0x00, 0x00, 0x18, 0x5A, 0x1E, 0x00, 0x12, 0x2A, 0x60, 0x1E, 0x2A, 0x1E, 0x1E, 0x1E };
HuVecF lbl_1_data_134 = { 0.0f, 5000.0f, 0.0f };
HuVecF lbl_1_data_140 = { 0.0f, -0.5f, -1.0f };
GXColor lbl_1_data_14C = { 0xB0, 0xB0, 0xFF, 0xFF };
char lbl_1_data_150[16] = "m629_01-cyl42";
float lbl_1_data_160[2] = { 0.0f, 0.0f };
s32 lbl_1_data_168[2] = { 0, 0 };
char lbl_1_data_170[20] = "m629_pistonhoos-air";

#define M629_MOTSHIFT(obj, n) \
    Hu3DMotionShiftSet((obj)->mdlId[0], (obj)->mtnId[n], lbl_1_data_80[n], lbl_1_data_74[n], \
        lbl_1_data_6A[n] ? HU3D_MOTATTR_NONE : HU3D_MOTATTR_LOOP)

#define M629_QUEUE_PUSH(q, v) \
    if (lbl_1_bss_5FC[q].num < 3) { \
        lbl_1_bss_5FC[q].val[lbl_1_bss_5FC[q].num] = v; \
        lbl_1_bss_5FC[q].num++; \
    }

/* @@PART1@@ */
float fn_1_0(float x, float y)
{
    return sqrtf(x * x + y * y);
}

void fn_1_134(float *x, float *y, float max)
{
    float len = fn_1_0(*x, *y);
    if (len > max) {
        *x = max * (*x / len);
        *y = max * (*y / len);
    }
}

void fn_1_2DC(s32 *x, s32 *y, float max)
{
    float len = fn_1_0(*x, *y);
    if (len > max) {
        *x = max * (*x / len);
        *y = max * (*y / len);
    }
}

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

void fn_1_5CC(void)
{
    s32 zoomOut;
    Center.x += 5.0 * (((HuPadBtn[0] & PAD_BUTTON_RIGHT) != 0) - ((HuPadBtn[0] & PAD_BUTTON_LEFT) != 0));
    Center.y += 25.0 * (((HuPadBtn[0] & PAD_BUTTON_UP) != 0) - ((HuPadBtn[0] & PAD_BUTTON_DOWN) != 0));
    Center.z += 20.0 * ((HuPadTrigL[0] - HuPadTrigR[0]) / 128.0);
    zoomOut = 0;
    if ((HuPadBtn[0] & PAD_BUTTON_Y) && CZoom > 25.0f) {
        zoomOut = 1;
    }
    CZoom += 25.0 * (((HuPadBtn[0] & PAD_BUTTON_X) != 0) - zoomOut);
    CZoom = (CZoom <= 0.0f) ? 25.0f : CZoom;
    CRot.y += HuPadSubStkX[0] / 32.0;
    CRot.x += HuPadSubStkY[0] / -32.0;
}

void fn_1_940(s32 side, float power)
{
    s32 i;
    for (i = 0; i < (side ? 3 : 16); i++) {
        if (lbl_1_bss_69C[side][i].time == 0) {
            lbl_1_bss_69C[side][i].time = 1;
            lbl_1_bss_69C[side][i].power = power;
            break;
        }
    }
}

void fn_1_9E8(OMOBJ *obj)
{
    M629_WORK *work;
    s32 hold;
    s32 press;
    s32 btnL;
    s32 i;
    s32 no;
    float baseY;
    M629_WORK *players[4];

    work = obj->data;
    hold = 0;
    press = 0;
    btnL = 0;
    no = work->no;
    lbl_1_bss_5DC = MgSeqModeGet();
    lbl_1_bss_0 = MgSeqFrameNoGet();
    for (i = 0; i < 4; i++) {
        players[i] = lbl_1_bss_5E4[i]->data;
    }
    if (lbl_1_bss_5DC == 2) {
        if (lbl_1_bss_0 >= 100 && lbl_1_bss_0 < 180 && (lbl_1_bss_0 - 100) % 8 == 0 && work->no == 0) {
            press = hold = 1;
        }
        if (lbl_1_bss_0 == 100 && work->no != 0) {
            press = hold = 1;
        }
        if (lbl_1_bss_0 == 105 && work->no != 0) {
            press = hold = 1;
        }
    }
    else if (lbl_1_bss_5DC == 5) {
        if (work->padNo != -1) {
            btnL = HuPadBtnDown[work->padNo] & PAD_BUTTON_TRIGGER_L;
            press = HuPadBtnDown[work->padNo] & PAD_BUTTON_A;
            hold = HuPadBtn[work->padNo] & PAD_BUTTON_A;
        }
        else if (work->no == 0) {
            s32 waitBase[4] = { 18, 15, 9, 4 };
            s32 waitRand[4] = { 4, 3, 2, 1 };
            s32 missRate[4] = { 1, 1, 1, 5 };
            work->comTimer -= (work->comTimer > 0);
            if (work->comTimer <= 0) {
                if (lbl_1_bss_0 > 1) {
                    press = hold = 1;
                }
                work->comTimer = waitBase[work->dif] + ((rand8() % missRate[work->dif]) ? 1 : 0) + rand8() % (waitRand[work->dif] * 2 + 1) - waitRand[work->dif];
            }
        }
        else {
            s32 jumpBase[4] = { 145, 100, 75, 20 };
            s32 jumpRand[4] = { 40, 35, 35, 20 };
            float jumpHeight[4][2] = { { 0.5f, 0.55f }, { 0.5f, 0.6f }, { 0.5f, 0.5f }, { 0.75f, 0.25f } };
            if (work->mode == 0) {
                work->comTimer -= (work->comTimer > 0);
                if (work->comTimer <= 0) {
                    if (lbl_1_bss_0 <= 1) {
                        work->comTimer = (jumpBase[work->dif] + rand8() % (jumpRand[work->dif] + 1)) / 3;
                    }
                    else {
                        press = hold = 1;
                        work->comTarget = jumpHeight[work->dif][0] + (jumpHeight[work->dif][1] * rand8()) / 255.0f;
                        work->comTimer = jumpBase[work->dif] + rand8() % (jumpRand[work->dif] + 1);
                    }
                }
            }
            else if (work->mode == 1) {
                hold = 1;
                if ((work->vel > 0.0f && obj->trans.y > 250.0f * work->comTarget && work->dif >= 2)
                    || (work->vel < 0.0f && obj->trans.y < 250.0f * work->comTarget)) {
                    press = hold = 1;
                }
            }
        }
    }
    if (lbl_1_data_AC == -1 || lbl_1_bss_5DC < 8) {
        if (work->no == 0) {
            work->time++;
            if (press) {
                work->time = 0;
                fn_1_940(0, (lbl_1_bss_5DC == 5) ? 1 : 1);
                M629_QUEUE_PUSH(1, lbl_1_data_CC[0]);
                if (lbl_1_bss_5DC < 5) {
                    Hu3DModelAttrReset(lbl_1_bss_5E0->mdlId[25], HU3D_MOTATTR_PAUSE);
                }
                M629_MOTSHIFT(obj, 7);
                work->mode = 7;
            }
            else if (work->time == 10) {
                work->mode = 6;
                M629_MOTSHIFT(obj, 6);
            }
            if (lbl_1_bss_5DC > 5 && work->mode == 6 && work->time >= 10) {
                HuVecF hookPos;
                Hu3DModelObjPosGet(obj->mdlId[0], CharModelItemHookGet(work->charNo, 2, 0), &hookPos);
                work->ballPos.x = hookPos.x;
                work->ballPos.y = hookPos.y;
                work->ballPos.z = hookPos.z;
                work->ballVelY = 20.0f;
                work->ballRotX = 0.0f;
                work->ballScale = 1.0f;
                work->ballF = 1;
                Hu3DModelHookReset(obj->mdlId[0]);
                M629_MOTSHIFT(obj, 0);
                work->mode = 0;
            }
        }
        else {
            HuVecF basePos;
            Hu3DModelObjPosGet(lbl_1_bss_5E0->mdlId[work->no + 10], lbl_1_data_150, &basePos);
            baseY = (65.0f + basePos.y) - 55.5;
            work->modeTime++;
            switch (work->mode) {
                case 2:
                    if (work->modeTime > 3) {
                        work->mode = 0;
                        work->modeTime = 0;
                        M629_MOTSHIFT(obj, 0);
                    }
                case 0:
                    obj->trans.y = baseY;
                    if (press && (work->mode != 2 || work->modeTime > 1)) {
                        work->mode = 1;
                        work->modeTime = 0;
                        work->vel = 28.14f;
                        M629_MOTSHIFT(obj, 1);
                    }
                    if (work->mode != 1) {
                        break;
                    }
                case 1:
                    if (!hold && work->vel >= 12.0f) {
                        work->vel = 12.0f;
                    }
                    work->vel += -1.5f;
                    obj->trans.y += work->vel;
                    if (obj->trans.y <= baseY) {
                        work->mode = 2;
                        work->modeTime = 0;
                        obj->trans.y = baseY;
                        work->vel = 0.0f;
                        M629_MOTSHIFT(obj, 2);
                    }
                    else if (work->vel < 12.0f && (press | btnL) && work->modeTime > 0) {
                        work->mode = 3;
                        work->modeTime = 0;
                        work->vel = 0.0f;
                        M629_MOTSHIFT(obj, 3);
                    }
                    break;
                case 3:
                    if (work->modeTime == 20) {
                        work->vel = -10.0f;
                        work->jumpY = obj->trans.y;
                    }
                    if (work->modeTime >= 20) {
                        work->vel += -1.5f;
                        obj->trans.y += work->vel;
                        if (obj->trans.y <= baseY) {
                            work->mode = 4;
                            work->modeTime = 0;
                            obj->trans.y = baseY;
                            work->vel = 0.0f;
                            M629_MOTSHIFT(obj, 4);
                            omVibrate(work->playerNo, 20, 7, 3);
                            fn_1_940(work->no, (lbl_1_bss_5DC == 5) ? ((work->jumpY > 250.0f) ? 10.0f : 10.0f * (work->jumpY / 250.0f)) : 5.0f);
                            if (lbl_1_bss_5DC < 5) {
                                Hu3DModelAttrReset(lbl_1_bss_5E0->mdlId[26], HU3D_MOTATTR_PAUSE);
                            }
                        }
                    }
                    break;
                case 4:
                    obj->trans.y = baseY;
                    if (work->modeTime >= 23) {
                        work->mode = 5;
                        work->modeTime = 0;
                        M629_MOTSHIFT(obj, 5);
                    }
                    break;
                case 5:
                    if (work->modeTime >= 12) {
                        work->mode = 0;
                        work->modeTime = 0;
                        M629_MOTSHIFT(obj, 0);
                    }
                    break;
            }
        }
    }
    if (work->ballF > 0) {
        work->ballPos.y += work->ballVelY;
        work->ballVelY -= 0.8f;
        work->ballRotX += 32.727272f;
        work->ballScale -= 0.02f;
        Hu3DModelPosSet(obj->mdlId[1], work->ballPos.x, work->ballPos.y, work->ballPos.z);
        Hu3DModelRotSet(obj->mdlId[1], work->ballRotX, 0.0f, 0.0f);
        Hu3DModelScaleSet(obj->mdlId[1], work->ballScale, work->ballScale, work->ballScale);
        if (work->ballVelY < -1.0f) {
            HuVecF smokePos;
            smokePos.x = work->ballPos.x;
            smokePos.y = work->ballPos.y;
            smokePos.z = work->ballPos.z;
            CharEffectSmokeCreate(-1, &smokePos);
            Hu3DModelAttrSet(obj->mdlId[1], HU3D_ATTR_DISPOFF);
            work->ballF = 0;
        }
    }
}

float fn_1_1DCC(float t, float accel, float flat, float decel)
{
    float total = decel / 2.0f + (accel / 2.0f + flat);
    return (t < accel) ? ((1.0f + t) / 2.0f * t / accel / total)
        : (t < accel + flat) ? ((1.0f + accel) / 2.0f * accel / accel / total + (t - accel) / total)
        : (t < decel + (accel + flat) - 1.0f) ? (1.0f - (1.0f + (decel + (accel + flat) - t - 1.0f)) / 2.0f * (decel + (accel + flat) - 1.0f - t - 1.0f) / (decel - 1.0f) / total)
        : 1.0f;
}

void fn_1_1F90(OMOBJ *obj)
{
    s32 i;
    s32 side;
    float rate;
    float rest;
    float zoomRate;
    float zoomRest;
    HU3D_MODEL *modelP;
    float speed;
    M629_WORK *players[4];

    for (i = 0; i < 4; i++) {
        players[i] = lbl_1_bss_5E4[i]->data;
    }
    lbl_1_bss_5DC = MgSeqModeGet();
    lbl_1_bss_0 = MgSeqFrameNoGet();
    lbl_1_data_B0++;
    lbl_1_data_B0 %= 0xF0000000;
    lbl_1_bss_C += (lbl_1_bss_C < 0xFFFF);
    for (i = 0; i < (lbl_1_bss_10 ? 1 : 2); i++) {
        modelP = &Hu3DData[obj->mdlId[i + 28]];
        modelP->pos.x -= (i == 0) ? 0.16666667f : 0.125f;
    }
    if (lbl_1_data_B0 >= 10 && lbl_1_data_B0 < 40) {
        Hu3DMotionTimeSet(obj->mdlId[18], lbl_1_data_B0 - 10);
        Hu3DModelObjMtxGet(obj->mdlId[18], lbl_1_data_170, lbl_1_bss_30[lbl_1_data_B0 - 10]);
        lbl_1_bss_30[lbl_1_data_B0 - 10][2][3] -= 32768.0f;
    }
    for (side = 0; side < 4; side++) {
        for (i = 0; i < (side ? 3 : 16); i++) {
            if (lbl_1_bss_69C[side][i].time != 0) {
                if (lbl_1_bss_69C[side][i].time == 1) {
                    s32 hammerMdl[4] = { 2, 11, 12, 13 };
                    s32 baseMdl[4] = { 14, 15, 16, 17 };
                    Hu3DModelAttrReset(obj->mdlId[hammerMdl[side]], HU3D_MOTATTR_PAUSE);
                    Hu3DMotionTimeSet(obj->mdlId[hammerMdl[side]], 0.0f);
                    if (side == 0) {
                        Hu3DModelAttrReset(obj->mdlId[lbl_1_bss_28 + 3], HU3D_ATTR_DISPOFF);
                        Hu3DModelAttrReset(obj->mdlId[lbl_1_bss_28 + 3], HU3D_MOTATTR_PAUSE);
                        Hu3DMotionTimeSet(obj->mdlId[lbl_1_bss_28 + 3], 0.0f);
                        lbl_1_bss_28++;
                        lbl_1_bss_28 %= 8;
                    }
                    else if (side != 0) {
                        Hu3DModelAttrReset(obj->mdlId[baseMdl[side]], HU3D_MOTATTR_PAUSE);
                        Hu3DMotionTimeSet(obj->mdlId[baseMdl[side]], 0.0f);
                    }
                }
                lbl_1_bss_69C[side][i].time++;
                if ((side ? 30 : 30) == lbl_1_bss_69C[side][i].time) {
                    M629_QUEUE_PUSH(side ? 5 : 0, lbl_1_data_CC[side ? 2 : 0]);
                }
                if (lbl_1_bss_69C[side][i].time > (side ? 30 : 30)) {
                    lbl_1_data_B8[side != 0] += lbl_1_bss_69C[side][i].power / 16.0f;
                    if (lbl_1_bss_69C[side][i].time >= (side ? 30 : 30) + 16) {
                        lbl_1_bss_69C[side][i].power = 0.0f;
                        lbl_1_bss_69C[side][i].time = 0;
                    }
                }
            }
        }
    }
    if ((lbl_1_bss_14 == 1 || lbl_1_bss_14 == 2) && lbl_1_data_AC == -1 && (lbl_1_data_B8[0] >= 110.0f || lbl_1_data_B8[1] >= 165.0f)) {
        lbl_1_data_AC = (lbl_1_data_B8[0] >= 110.0f && lbl_1_data_B8[1] >= 165.0f) ? 4 : (lbl_1_data_B8[0] >= 110.0f) ? 0 : (lbl_1_data_B8[1] >= 165.0f) ? 1 : 4;
        if (lbl_1_data_AC == 0) {
            omVibrate(players[0]->playerNo, 30, 30, 0);
        }
        else if (lbl_1_data_AC == 1) {
            omVibrate(players[1]->playerNo, 30, 30, 0);
            omVibrate(players[2]->playerNo, 30, 30, 0);
            omVibrate(players[3]->playerNo, 30, 30, 0);
        }
    }
    for (i = 0; i < 2; i++) {
        rate = lbl_1_data_B8[i] / (i == 0 ? 110 : 165);
        if (lbl_1_bss_2C == 0) {
            lbl_1_bss_2C = 1;
            lbl_1_data_160[0] = 360.0f * (rand8() / 256.0f);
            lbl_1_data_160[1] = 360.0f * (rand8() / 256.0f);
        }
        if (rate >= 1.0f) {
            Hu3DModelAttrSet(obj->mdlId[i + 19], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrReset(obj->mdlId[i + 21], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrReset(obj->mdlId[i + 23], HU3D_ATTR_DISPOFF);
            if (lbl_1_data_168[i] == 0) {
                Hu3DMotionTimeSet(obj->mdlId[i + 21], 0.0f);
                Hu3DMotionTimeSet(obj->mdlId[i + 23], 0.0f);
                lbl_1_data_C8 = 0;
                M629_QUEUE_PUSH(2, lbl_1_data_CC[i * 2]);
                M629_QUEUE_PUSH(lbl_1_bss_10 ? 4 : 3, lbl_1_data_CC[i * 2]);
            }
            Hu3DModelAttrReset(obj->mdlId[i + 32], HU3D_ATTR_DISPOFF);
            lbl_1_data_168[i] = 1;
        }
        else {
            rest = 1.0f - rate;
            Hu3DMotionTimeSet(obj->mdlId[i + 19], 58.0f * (1.0f - (0.25f * rest + 0.75f * (rest * (rest * rest)))));
        }
        lbl_1_data_160[i] += 0.85714287f;
        Hu3DModelRotSet(obj->mdlId[i + 19], 0.0f, 0.0f, sin(M_PI * lbl_1_data_160[i] / 180.0) * ((rate < 0.25f) ? 0.0f : (rate < 0.75f) ? 2.0f * ((rate - 0.25f) / 0.5f) : 2.0f));
        Hu3DModelRotSet(obj->mdlId[i + 21], 0.0f, 0.0f, sin(M_PI * lbl_1_data_160[i] / 180.0) * ((rate < 0.25f) ? 0.0f : (rate < 0.75f) ? 2.0f * ((rate - 0.25f) / 0.5f) : 2.0f));
    }
    lbl_1_data_C8 += (lbl_1_data_C8 < 0xFFFF);
    if ((lbl_1_bss_5DC == 8 || lbl_1_bss_14 == 3) && lbl_1_data_AC != 4) {
        zoomRate = 0.05f;
        zoomRest = 1.0f - zoomRate;
        CZoom = 1800.0f * zoomRate + CZoom * zoomRest;
        Center.x = Center.x * zoomRest + zoomRate * (lbl_1_data_AC == 0 ? -357 : 357);
        Center.y = 75.0f * zoomRate + Center.y * zoomRest;
    }
    else if (lbl_1_bss_5DC < 8) {
        Center.x = 0.0f;
        Center.y = 230.0f;
        Center.z = 0.0f;
    }
    if (lbl_1_data_C8 < 10) {
        Center.x = Center.x + 5.0f * ((10 - lbl_1_data_C8) * (2.0f * (rand8() / 255.0f) - 1.0f));
        Center.y += 5.0f * ((10 - lbl_1_data_C8) * (2.0f * (rand8() / 255.0f) - 1.0f));
    }
}

/* @@PART2@@ */
void fn_1_3324(s16 mode, s16 frameNo)
{
}

void fn_1_3328(s16 mode, s16 frameNo)
{
}

void fn_1_332C(s16 mode, s16 frameNo)
{
}

void fn_1_3330(s16 mode, s16 frameNo)
{
}

void fn_1_3334(s16 mode, s16 frameNo)
{
}

void fn_1_3338(s16 mode, s16 frameNo)
{
}

void fn_1_333C(s16 mode, s16 frameNo)
{
    if (frameNo >= 60) {
        MgSeqModeNext();
    }
}

#define SE_NO (lbl_1_bss_10 ? 7 : 6)

void fn_1_336C(OMOBJ *obj)
{
    M629_WORK *work[4];
    s32 frameNo;
    s32 i;
    s32 seNo;

    frameNo = MgSeqFrameNoGet();
    lbl_1_bss_5DC = MgSeqModeGet();
    for (i = 0; i < 4; i++) {
        work[i] = lbl_1_bss_5E4[i]->data;
    }
    for (i = 0; i < 8; i++) {
        s32 seId[8] = { 0x720, 0x721, 0x722, 0x723, 0x724, 0x725, 0x726, 0x727 };
        if (lbl_1_bss_5FC[i].num > 3) {
            lbl_1_bss_5FC[i].num = 3;
        }
        if (lbl_1_bss_5FC[i].num > 0) {
            if (seId[i] != -1) {
                seNo = HuAudFXPlay(seId[i]);
                lbl_1_bss_5FC[i].seNo = seNo;
                HuAudFXPanning(seNo, (s32)(0.5 + (64.0f + 63.0f * (0.25f * (lbl_1_bss_5FC[i].val[lbl_1_bss_5FC[i].num - 1] / 400.0f)))));
            }
            lbl_1_bss_5FC[i].num--;
        }
    }
    if (lbl_1_bss_5DC == 3 && frameNo == 1) {
        HuAudFXFadeOut(lbl_1_bss_5FC[SE_NO].seNo, 500);
    }
    frameNo = MgSeqFrameNoGet();
    lbl_1_bss_5DC = MgSeqModeGet();
    switch (lbl_1_bss_5DC) {
        case 0:
            break;
        case 2:
            if (frameNo == 1) {
                if (lbl_1_bss_5FC[SE_NO].num < 3) {
                    lbl_1_bss_5FC[SE_NO].val[lbl_1_bss_5FC[SE_NO].num] = 0.0f;
                    lbl_1_bss_5FC[SE_NO].num++;
                }
            }
            break;
        case 3:
            if (lbl_1_data_B4 == -1 && GameMesFXPlayCheck(MgSeqGameMesIdGet())) {
                lbl_1_data_B4 = HuAudBGMPlay(0x51);
            }
            break;
        case 5:
            if (frameNo == 0) {
                lbl_1_data_B8[0] = 10.0f;
                lbl_1_data_B8[1] = 15.0f;
                lbl_1_bss_14 = 1;
            }
            if (!lbl_1_bss_4 && frameNo == (lbl_1_data_C4 - 30) * 60 - 1) {
                lbl_1_bss_4 = MgTimerCreate(0);
                MgTimerParamSet(lbl_1_bss_4, 1800, 0, 0);
                MgTimerRecordDispOn(lbl_1_bss_4);
                MgTimerModeOnSet(lbl_1_bss_4, 0);
            }
            if (lbl_1_data_AC != -1) {
                MgSeqModeNext();
            }
            else if (lbl_1_bss_4 && MgTimerValueGet(lbl_1_bss_4) == 0) {
                MgSeqModeNext();
            }
            break;
        case 6:
            lbl_1_bss_14 = 2;
            if (lbl_1_data_B4 != -1 && GameMesFXPlayCheck(MgSeqGameMesIdGet())) {
                HuAudSStreamFadeOut(lbl_1_data_B4, 100);
                lbl_1_data_B4 = -1;
            }
            if (frameNo >= 20 && lbl_1_bss_4) {
                MgTimerDispOff(lbl_1_bss_4);
                lbl_1_bss_4 = NULL;
            }
            break;
        case 7:
            if (frameNo >= 60) {
                if (lbl_1_data_AC == -1) {
                    lbl_1_data_AC = 4;
                }
                if (lbl_1_data_AC == 0) {
                    MgSeqWinnerSet(work[0]->charNo, -1, -1, -1);
                    GWMgCoinBonusSet(work[0]->playerNo, 10);
                }
                else if (lbl_1_data_AC == 1) {
                    MgSeqWinnerSet(work[1]->charNo, work[2]->charNo, work[3]->charNo, -1);
                    GWMgCoinBonusSet(work[1]->playerNo, 10);
                    GWMgCoinBonusSet(work[2]->playerNo, 10);
                    GWMgCoinBonusSet(work[3]->playerNo, 10);
                }
                else {
                    MgSeqWinnerSet(-1, -1, -1, -1);
                }
                MgSeqModeNext();
            }
            break;
        case 8:
            if (frameNo == 0) {
                lbl_1_bss_14 = 3;
                for (i = 0; i < 4; i++) {
                    if (lbl_1_data_AC == (i > 0)) {
                        Hu3DMotionShiftSet(lbl_1_bss_5E4[i]->mdlId[0], lbl_1_bss_5E4[i]->mtnId[8], lbl_1_data_80[8], lbl_1_data_74[8],
                            lbl_1_data_6A[8] ? HU3D_MOTATTR_NONE : HU3D_MOTATTR_LOOP);
                    }
                    else {
                        Hu3DMotionShiftSet(lbl_1_bss_5E4[i]->mdlId[0], lbl_1_bss_5E4[i]->mtnId[9], lbl_1_data_80[9], lbl_1_data_74[9],
                            lbl_1_data_6A[9] ? HU3D_MOTATTR_NONE : HU3D_MOTATTR_LOOP);
                    }
                }
            }
            break;
        case 11:
            break;
    }
}

void fn_1_3C8C(OMOBJ *obj)
{
    static GXColor lightCol = { 255, 255, 255, 255 };
    static HuVecF lightDir = { 0.2f, -1.0f, -0.5f };
    s32 order[4] = { 0, 1, 2, 3 };
    s32 num;
    s32 j;
    s32 i;
    s32 mdlNo;
    M629_WORK *work;
    s32 lightId;

    num = 0;
    work = obj->data;
    memset(work, 0, sizeof(M629_WORK));
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            if (i == GwPlayerConf[j].grpNo) {
                order[num] = j;
                num++;
            }
        }
    }
    work->no = obj->work[0];
    work->playerNo = order[work->no];
    if (work->playerNo == 4) {
        work->playerNo = work->no;
    }
    work->charNo = GwPlayerConf[work->playerNo].charNo;
    work->unk08 = (work->charNo >= 11) ? 9 : work->charNo;
    work->padNo = (GwPlayerConf[work->playerNo].type) ? -1 : GwPlayerConf[work->playerNo].padNo;
    work->dif = (work->padNo != -1) ? 0 : GwPlayerConf[work->playerNo].comDif;
    obj->mdlId[0] = CharModelCreate(work->charNo, 2);
    for (i = 0; i < 10; i++) {
        if (lbl_1_data_60[i] & ((work->no == 0) ? 1 : 2)) {
            obj->mtnId[i] = CharMotionCreate(work->charNo, lbl_1_data_38[i]);
        }
    }
    omSetTra(obj, lbl_1_data_CC[work->no], lbl_1_data_DC[work->no], lbl_1_data_EC[work->no]);
    i = (work->no == 0) ? 6 : 0;
    Hu3DMotionShiftSet(obj->mdlId[0], obj->mtnId[i], lbl_1_data_80[i], lbl_1_data_74[i], lbl_1_data_6A[i] ? HU3D_MOTATTR_NONE : HU3D_MOTATTR_LOOP);
    work->mode = i;
    Hu3DModelLayerSet(obj->mdlId[0], 3);
    CharEffectLayerSet(3);
    Hu3DModelShadowSet(obj->mdlId[0]);
    if (work->no == 0) {
        mdlNo = 1;
        obj->mdlId[mdlNo] = Hu3DModelCreateData(0x580007);
        Hu3DModelLayerSet(obj->mdlId[mdlNo], 3);
        Hu3DModelHookSet(obj->mdlId[0], CharModelItemHookGet(work->charNo, 2, 0), obj->mdlId[mdlNo]);
        Hu3DModelShadowSet(obj->mdlId[mdlNo]);
    }
    if (!lbl_1_bss_10 && work->charNo == 6) {
        Hu3DModelAmbSet(obj->mdlId[0], 1.4f, 1.4f, 1.4f);
    }
    else if (!lbl_1_bss_10 && work->charNo != 2 && work->charNo != 5) {
        Hu3DModelAmbSet(obj->mdlId[0], 1.2f, 1.2f, 1.2f);
    }
    for (i = 0; i < 2; i++) {
        mdlNo = (i == 0) ? 0 : 1;
        Hu3DModelLightBitReset(obj->mdlId[mdlNo], lbl_1_bss_5D0);
        if (lbl_1_bss_10) {
            lightId = Hu3DLLightCreateV(obj->mdlId[mdlNo], &lbl_1_data_134, &lbl_1_data_140, &lbl_1_data_14C);
        }
        else {
            lightId = Hu3DLLightCreateV(obj->mdlId[mdlNo], &lbl_1_data_134, &lightDir, &lightCol);
        }
        Hu3DLLightInfinitytSet(obj->mdlId[mdlNo], lightId);
        Hu3DLLightStaticSet(obj->mdlId[mdlNo], lightId, 1);
    }
    obj->objFunc = fn_1_9E8;
}

void fn_1_4290(HU3D_MODEL *modelP, Mtx *mtx)
{
    Mtx drawMtx;
    s32 mode;
    s32 i;

    mode = MgSeqModeGet();
    Hu3DModelObjDrawInit();
    for (i = 0; i < 16; i++) {
        if (lbl_1_bss_69C[0][i].time >= 2 && lbl_1_bss_69C[0][i].time <= 30) {
            PSMTXConcat(*mtx, lbl_1_bss_30[lbl_1_bss_69C[0][i].time - 2], drawMtx);
            Hu3DModelObjDraw(lbl_1_bss_5E0->mdlId[14], lbl_1_data_170, drawMtx);
        }
    }
}

void fn_1_4368(HU3D_MODEL *modelP, Mtx *mtx)
{
    Mtx drawMtx;
    Mtx scaleMtx;
    HSF_OBJECT *objP;

    objP = Hu3DModelObjPtrGet(lbl_1_bss_5E0->mdlId[1], lbl_1_bss_10 ? "m629_n_stage-sky" : "m629_stage-sky");
    PSMTXTrans(drawMtx, objP->mesh.base.pos.x, objP->mesh.base.pos.y, objP->mesh.base.pos.z);
    PSMTXScale(scaleMtx, objP->mesh.base.scale.x, objP->mesh.base.scale.y, objP->mesh.base.scale.z);
    PSMTXConcat(drawMtx, scaleMtx, drawMtx);
    PSMTXConcat(*mtx, drawMtx, drawMtx);
    Hu3DModelObjDrawInit();
    Hu3DModelObjPtrDraw(lbl_1_bss_5E0->mdlId[1], objP, drawMtx);
}

void fn_1_444C(OMOBJ *obj)
{
    M629_WORK *work[4];
    s32 i;
    s32 mdlNo;
    HSF_OBJECT *objP;

    for (i = 0; i < 4; i++) {
        work[i] = lbl_1_bss_5E4[i]->data;
    }
    mdlNo = 0;
    obj->mdlId[mdlNo] = Hu3DModelCreateData(lbl_1_bss_10 ? 0x580001 : 0x580000);
    Hu3DModelLayerSet(obj->mdlId[mdlNo], 2);
    Hu3DModelAttrSet(obj->mdlId[mdlNo], HU3D_MOTATTR_LOOP);
    mdlNo = 1;
    obj->mdlId[mdlNo] = Hu3DModelLink(obj->mdlId[0]);
    Hu3DModelLayerSet(obj->mdlId[mdlNo], 0);
    Hu3DModelAttrSet(obj->mdlId[mdlNo], HU3D_ATTR_DISPOFF);
    mdlNo = 35;
    obj->mdlId[mdlNo] = Hu3DHookFuncCreate(fn_1_4368);
    Hu3DModelLayerSet(obj->mdlId[mdlNo], 0);
    objP = Hu3DModelObjPtrGet(obj->mdlId[0], lbl_1_bss_10 ? "m629_n_stage-sky" : "m629_stage-sky");
    objP->mesh.base.scale.x = objP->mesh.base.scale.y = objP->mesh.base.scale.z = 0.0f;
    for (i = 0; i < (lbl_1_bss_10 ? 1 : 2); i++) {
        mdlNo = i + 28;
        obj->mdlId[mdlNo] = Hu3DModelCreateData((i == 0) ? (lbl_1_bss_10 ? 0x580006 : 0x580004) : 0x580005);
        Hu3DModelLayerSet(obj->mdlId[mdlNo], 1);
        Hu3DModelPosSet(obj->mdlId[mdlNo], 0.0f, 0.0f, 0.0f);
        Hu3DModelAttrSet(obj->mdlId[mdlNo], HU3D_MOTATTR_LOOP);
    }
    mdlNo = 30;
    obj->mdlId[mdlNo] = Hu3DModelCreateData(lbl_1_bss_10 ? 0x58001D : 0x58001D);
    Hu3DModelLayerSet(obj->mdlId[mdlNo], 2);
    Hu3DModelAttrSet(obj->mdlId[mdlNo], HU3D_MOTATTR_LOOP);
    if (!lbl_1_bss_10) {
        mdlNo = 31;
        obj->mdlId[mdlNo] = Hu3DModelCreateData(0x58001F);
        Hu3DModelLayerSet(obj->mdlId[mdlNo], 2);
        Hu3DModelAttrSet(obj->mdlId[mdlNo], HU3D_MOTATTR_LOOP);
    }
    mdlNo = 2;
    obj->mdlId[mdlNo] = Hu3DModelCreateData(lbl_1_bss_10 ? 0x58000B : 0x580009);
    Hu3DModelLayerSet(obj->mdlId[mdlNo], 2);
    Hu3DModelPosSet(obj->mdlId[mdlNo], 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrSet(obj->mdlId[mdlNo], HU3D_MOTATTR_PAUSE);
    Hu3DModelShadowMapObjSet(obj->mdlId[mdlNo], "m629_02-chair");
    for (i = 0; i < 8; i++) {
        mdlNo = i + 3;
        if (i == 0) {
            obj->mdlId[mdlNo] = Hu3DModelCreateData(0x58000C);
        }
        else {
            obj->mdlId[mdlNo] = Hu3DModelLink(obj->mdlId[3]);
        }
        Hu3DModelLayerSet(obj->mdlId[mdlNo], 3);
        Hu3DModelPosSet(obj->mdlId[mdlNo], -357.0f, 26.0f, 290.7662f);
        Hu3DModelAttrSet(obj->mdlId[mdlNo], HU3D_ATTR_DISPOFF);
    }
    mdlNo = 27;
    obj->mdlId[mdlNo] = Hu3DModelCreateData(lbl_1_bss_10 ? 0x580003 : 0x580002);
    Hu3DModelLayerSet(obj->mdlId[mdlNo], 2);
    Hu3DModelPosSet(obj->mdlId[mdlNo], 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrSet(obj->mdlId[mdlNo], HU3D_MOTATTR_LOOP);
    for (i = 0; i < 3; i++) {
        mdlNo = i + 11;
        if (i == 0) {
            obj->mdlId[mdlNo] = Hu3DModelCreateData(lbl_1_bss_10 ? 0x58000A : 0x580008);
        }
        else {
            obj->mdlId[mdlNo] = Hu3DModelLink(obj->mdlId[11]);
        }
        Hu3DModelLayerSet(obj->mdlId[mdlNo], 2);
        Hu3DModelPosSet(obj->mdlId[mdlNo], lbl_1_data_CC[i + 1], lbl_1_data_DC[i + 1], lbl_1_data_EC[i + 1]);
        Hu3DModelAttrSet(obj->mdlId[mdlNo], HU3D_MOTATTR_PAUSE);
        Hu3DModelShadowMapObjSet(obj->mdlId[mdlNo], lbl_1_data_150);
    }
    for (i = 0; i < 4; i++) {
        s32 dataNo[2][4] = { { 0x58000D, 0x58000E, 0x58000F, 0x580010 }, { 0x580011, 0x580012, 0x580013, 0x580014 } };
        mdlNo = i + 14;
        obj->mdlId[mdlNo] = Hu3DModelCreateData(dataNo[lbl_1_bss_10][i]);
        Hu3DModelAttrSet(obj->mdlId[mdlNo], HU3D_MOTATTR_PAUSE);
        Hu3DModelLayerSet(obj->mdlId[mdlNo], 2);
    }
    mdlNo = 18;
    obj->mdlId[mdlNo] = Hu3DModelLink(obj->mdlId[14]);
    Hu3DModelAttrSet(obj->mdlId[mdlNo], HU3D_MOTATTR_PAUSE);
    Hu3DModelLayerSet(obj->mdlId[mdlNo], 2);
    Hu3DModelPosSet(obj->mdlId[mdlNo], 0.0f, 0.0f, 32768.0f);
    for (i = 0; i < 2; i++) {
        s32 dataNoA[2] = { 0x580015, 0x580016 };
        s32 dataNoB[2] = { 0x580017, 0x580018 };
        s32 pos[2][3] = { { -357, 105, -200 }, { 357, 105, -200 } };
        mdlNo = i + 19;
        obj->mdlId[mdlNo] = Hu3DModelCreateData(lbl_1_bss_10 ? dataNoA[i] : dataNoA[i]);
        Hu3DModelAttrSet(obj->mdlId[mdlNo], HU3D_MOTATTR_PAUSE);
        Hu3DModelLayerSet(obj->mdlId[mdlNo], 2);
        Hu3DModelPosSet(obj->mdlId[mdlNo], pos[i][0], pos[i][1], pos[i][2]);
        mdlNo = i + 21;
        obj->mdlId[mdlNo] = Hu3DModelCreateData(lbl_1_bss_10 ? dataNoB[i] : dataNoB[i]);
        Hu3DModelAttrSet(obj->mdlId[mdlNo], HU3D_ATTR_DISPOFF);
        Hu3DModelLayerSet(obj->mdlId[mdlNo], 2);
        Hu3DModelPosSet(obj->mdlId[mdlNo], pos[i][0], pos[i][1], pos[i][2]);
        mdlNo = i + 23;
        if (i == 0) {
            obj->mdlId[mdlNo] = Hu3DModelCreateData(lbl_1_bss_10 ? 0x580021 : 0x580020);
        }
        else {
            obj->mdlId[mdlNo] = Hu3DModelLink(obj->mdlId[23]);
        }
        Hu3DModelAttrSet(obj->mdlId[mdlNo], HU3D_ATTR_DISPOFF);
        Hu3DModelLayerSet(obj->mdlId[mdlNo], 2);
        Hu3DModelPosSet(obj->mdlId[mdlNo], pos[i][0], pos[i][1], pos[i][2]);
    }
    for (i = 0; i < 2; i++) {
        s32 dataNo[2][2] = { { 0x580019, 0x58001A }, { 0x58001B, 0x58001C } };
        mdlNo = i + 25;
        obj->mdlId[mdlNo] = Hu3DModelCreateData(dataNo[lbl_1_bss_10][i]);
        Hu3DModelAttrSet(obj->mdlId[mdlNo], HU3D_MOTATTR_PAUSE | HU3D_MOTATTR_LOOP);
        Hu3DModelLayerSet(obj->mdlId[mdlNo], 2);
    }
    for (i = 0; i < 2; i++) {
        s32 pos[2][3] = { { -357, 105, -200 }, { 357, 105, -200 } };
        mdlNo = i + 32;
        obj->mdlId[mdlNo] = Hu3DModelCreateData(lbl_1_bss_10 ? 0x58001E : 0x58001E);
        Hu3DModelAttrSet(obj->mdlId[mdlNo], HU3D_ATTR_DISPOFF);
        Hu3DModelLayerSet(obj->mdlId[mdlNo], 2);
        Hu3DModelPosSet(obj->mdlId[mdlNo], pos[i][0], pos[i][1], pos[i][2]);
    }
    mdlNo = 34;
    obj->mdlId[mdlNo] = Hu3DHookFuncCreate(fn_1_4290);
    Hu3DModelLayerSet(obj->mdlId[mdlNo], 2);
    memset(lbl_1_bss_69C, 0, sizeof(lbl_1_bss_69C));
    obj->objFunc = fn_1_1F90;
}

void fn_1_53B8(OMOBJ *obj)
{
    obj->objFunc = fn_1_336C;
}

void ObjectSetup(void)
{
    s32 i;

    OSReport("******* M629 ObjectSetup *********\n");
    if (GWMgTimeGet() == 1) {
        lbl_1_bss_10 = 1;
    }
    lbl_1_bss_5D8 = MgActorObjectSetup();
    for (i = 0; i < 8; i++) {
        lbl_1_bss_5FC[i].num = 0;
        lbl_1_bss_5FC[i].seNo = -1;
    }
    Hu3DCameraCreate(1);
    Hu3DCameraPerspectiveSet(1, 25.0f, 20.0f, 25000.0f, 1.2f);
    Hu3DCameraViewportSet(1, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(1, 0, 0, 640, 480);
    CZoom = 2950.0f;
    Center.x = 0.0f;
    Center.y = 230.0f;
    Center.z = 0.0f;
    CRot.x = -13.85f;
    CRot.y = 0.0f;
    CRot.z = 0.0f;
    Hu3DLighInit();
    {
        HuVecF lightPos = { 0.0f, 5000.0f, 0.0f };
        HuVecF lightDir = { 0.2f, -1.0f, -0.4f };
        HuVecF lightDirN = { 0.0f, -1.0f, -1.0f };
        GXColor lightCol = { 255, 255, 255, 255 };
        GXColor lightColN = { 192, 192, 255, 255 };
        HuVecF shadowPos;
        HuVecF shadowUp;
        HuVecF shadowTarget;

        lbl_1_bss_5D0 = Hu3DGLightCreateV(&lightPos, lbl_1_bss_10 ? &lightDirN : &lightDir, lbl_1_bss_10 ? &lightCol : &lightCol);
        Hu3DGLightStaticSet(lbl_1_bss_5D0, 1);
        Hu3DGLightInfinitytSet(lbl_1_bss_5D0);
        if (lbl_1_bss_10) {
            shadowPos.x = 0.0f;
            shadowPos.y = 10000.0f;
            shadowPos.z = -1500.0f;
            shadowUp.x = 0.0f;
            shadowUp.y = 1.0f;
            shadowUp.z = 0.0f;
        }
        else {
            shadowPos.x = -1500.0f;
            shadowPos.y = 10000.0f;
            shadowPos.z = 1500.0f;
            shadowUp.x = 0.0f;
            shadowUp.y = 1.0f;
            shadowUp.z = 0.0f;
        }
        shadowTarget.x = 0.0f;
        shadowTarget.y = 0.0f;
        shadowTarget.z = 0.01f;
        Hu3DShadowMultiCreate(8.0f, 5000.0f, 13000.0f, 1);
        Hu3DShadowMultiTPLvlSet(0.5f, 1);
        Hu3DShadowMultiPosSet(&shadowPos, &shadowUp, &shadowTarget, 1);
        Hu3DShadowMultiColSet(0, 0, 0, 1);
    }
    lbl_1_bss_5D4 = -1;
    lbl_1_data_AC = -1;
    MgSeqCreate(&lbl_1_data_FC);
}

void fn_1_58BC(s16 mode, s16 frameNo)
{
    s32 i;
    OMOBJ *obj;

    lbl_1_bss_5E0 = omAddObjEx(lbl_1_bss_5D8, 101, 36, 0, 1, fn_1_444C);
    for (i = 0; i < 4; i++) {
        obj = lbl_1_bss_5E4[i] = omAddObjEx(lbl_1_bss_5D8, 100, 2, 10, 0, fn_1_3C8C);
        obj->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M629_WORK), HU_MEMNUM_OVL);
        obj->work[0] = i;
    }
    lbl_1_bss_5F4 = omAddObjEx(lbl_1_bss_5D8, OM_OUTVIEW_PRIO, 0, 0, -1, omOutView);
    lbl_1_bss_5F4->work[0] = 1;
    lbl_1_bss_5F8 = omAddObjEx(lbl_1_bss_5D8, 102, 0, 0, -1, fn_1_53B8);
    MgSeqModeNext();
}

void fn_1_5A08(s16 mode, s16 frameNo)
{
    M629_WORK *work;
    s32 i;

    MgSeqModeNext();
    for (i = 0; i < 4; i++) {
        work = lbl_1_bss_5E4[i]->data;
    }
    if (lbl_1_bss_5D4 >= 0) {
        GameMesKill(lbl_1_bss_5D4);
    }
    GameMesClose();
    HuAudAllStop();
    omOvlReturnEx(lbl_1_data_C0, 1);
}
/* @@END@@ */
