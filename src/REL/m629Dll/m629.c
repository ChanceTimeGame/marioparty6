/* @@HEAD@@ */
#include "REL/m629Dll/m629.h"
#include "math.h"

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
s32 lbl_1_bss_4;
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
    Center.z += 20.0 * ((HuPadTrigL[0] - HuPadTrigR[0]) * 0.0078125);
    zoomOut = 0;
    if ((HuPadBtn[0] & PAD_BUTTON_X) && CZoom > 25.0f) {
        zoomOut = 1;
    }
    CZoom += 25.0 * (((HuPadBtn[0] & PAD_BUTTON_Y) != 0) - zoomOut);
    CZoom = (CZoom <= 0.0f) ? 25.0f : CZoom;
    CRot.y += HuPadSubStkX[0] * 0.03125;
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
    s32 btnY;
    s32 i;
    s32 no;
    HuVecF hookPos;
    HuVecF basePos;
    HuVecF smokePos;
    float baseY;
    M629_WORK *players[4];

    work = obj->data;
    hold = 0;
    press = 0;
    btnY = 0;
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
            btnY = HuPadBtnDown[work->padNo] & PAD_BUTTON_Y;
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
                work->comTimer = waitBase[work->dif] + (((rand8() % missRate[work->dif]) ? 1 : 0) + rand8() % (waitRand[work->dif] * 2 + 1)) - waitRand[work->dif];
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
                    else if (work->vel < 12.0f && (press | btnY) && work->modeTime > 0) {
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
    float total = decel * 0.5f + (accel * 0.5f + flat);
    return (t < accel) ? ((1.0f + t) * 0.5f * t / accel / total)
        : (t < accel + flat) ? ((1.0f + accel) * 0.5f * accel / accel / total + (t - accel) / total)
        : (t < decel + (accel + flat) - 1.0f) ? (1.0f - (1.0f + (decel + (accel + flat) - t - 1.0f)) * 0.5f * (decel + (accel + flat) - 1.0f - t) / (decel - 1.0f) / total)
        : 1.0f;
}

void fn_1_1F90(OMOBJ *obj)
{
    s32 i;
    s32 side;
    s32 winner;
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
                    lbl_1_data_B8[side != 0] += lbl_1_bss_69C[side][i].power * 0.0625f;
                    if (lbl_1_bss_69C[side][i].time >= (side ? 30 : 30) + 16) {
                        lbl_1_bss_69C[side][i].power = 0.0f;
                        lbl_1_bss_69C[side][i].time = 0;
                    }
                }
            }
        }
    }
    if ((lbl_1_bss_14 == 1 || lbl_1_bss_14 == 2) && lbl_1_data_AC == -1 && (lbl_1_data_B8[0] >= 110.0f || lbl_1_data_B8[1] >= 165.0f)) {
        winner = 0;
        if (lbl_1_data_B8[0] >= 110.0f && lbl_1_data_B8[1] >= 165.0f) {
            winner = 1;
        }
        lbl_1_data_AC = winner ? 4 : (lbl_1_data_B8[0] >= 110.0f) ? 0 : (lbl_1_data_B8[1] >= 165.0f) ? 1 : 4;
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
            lbl_1_data_160[0] = 360.0f * (rand8() * 0.00390625f);
            lbl_1_data_160[1] = 360.0f * (rand8() * 0.00390625f);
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
        Center.y = Center.y + 5.0f * ((10 - lbl_1_data_C8) * (2.0f * (rand8() / 255.0f) - 1.0f));
    }
}

/* @@PART2@@ */
void fn_1_3324(s16 mode, s16 frameNo) { }
void fn_1_3328(s16 mode, s16 frameNo) { }
void fn_1_332C(s16 mode, s16 frameNo) { }
void fn_1_3330(s16 mode, s16 frameNo) { }
void fn_1_3334(s16 mode, s16 frameNo) { }
void fn_1_3338(s16 mode, s16 frameNo) { }
void fn_1_333C(s16 mode, s16 frameNo) { }
void ObjectSetup(void) { }
void fn_1_58BC(s16 mode, s16 frameNo) { }
void fn_1_5A08(s16 mode, s16 frameNo) { }

/* @@END@@ */
