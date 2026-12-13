/* @@HEAD@@ */
#include "game/audio.h"
#include "game/charman.h"
#include "game/data.h"
#include "game/frand.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/hsfex.h"
#include "game/object.h"
#include "game/pad.h"
#include "game/process.h"
#include "game/seqman.h"
#include "dolphin.h"
#include "math.h"

/* @@PART1@@ */
/* @@PART2@@ */
/* Provisional (part 2): types and data from part 1's HEAD, until it commits */
typedef struct M630Player_s {
    s16 charMdlId; /* 0x00 */
    s16 mdlId; /* 0x02 */
    HU3D_MOTIONID motId[9]; /* 0x04 */
    s16 motNo; /* 0x16 */
    HuVecF pos; /* 0x18 */
    float rotY; /* 0x24 */
    s32 padNo; /* 0x28 */
    s32 mode; /* 0x2C */
    s32 time; /* 0x30 */
} M630_PLAYER; /* size 0x34 */

typedef struct M630Com_s {
    s32 dif; /* 0x00 */
    s32 unk04; /* 0x04 */
    s32 unk08; /* 0x08 */
    s32 unk0C; /* 0x0C */
    s32 unk10; /* 0x10 */
    s32 unk14; /* 0x14 */
} M630_COM; /* size 0x18 */

typedef struct M630Shot_s {
    HU3D_MODELID mdlId[15]; /* 0x000 */
    HuVecF pos[15]; /* 0x020 */
    float tpLvl[15]; /* 0x0D4 */
    s32 state[15]; /* 0x110 */
    s32 mode; /* 0x14C */
    s32 next; /* 0x150 */
    HU3D_MODELID effMdlId[15]; /* 0x154 */
    s32 target[15]; /* 0x174 */
} M630_SHOT; /* size 0x1B0 */

typedef struct M630Cannon_s {
    HU3D_MODELID mdlId; /* 0x00 */
    s16 unk02; /* 0x02 */
    HU3D_MODELID baseMdlId; /* 0x04 */
    s16 unk06; /* 0x06 */
    HuVecF pos; /* 0x08 */
    s32 unk14;
} M630_CANNON; /* size 0x18 */

typedef struct M630Barrel_s {
    HU3D_MODELID mdlId; /* 0x00 */
    float rotX; /* 0x04 */
} M630_BARREL; /* size 0x8 */

typedef struct M630Npc_s {
    HU3D_MODELID mdlId; /* 0x00 */
    HU3D_MOTIONID motId[2]; /* 0x02 */
    s16 unk06;
    s32 unk08[4];
    s32 mode; /* 0x18 */
    s32 unk1C;
} M630_NPC; /* size 0x20 */

/* .bss is laid out in reverse definition order */
M630_PLAYER lbl_1_bss_754[4];
M630_CANNON lbl_1_bss_6FC[3];
M630_BARREL lbl_1_bss_6E4[3];
M630_SHOT lbl_1_bss_1D4[3];
M630_COM lbl_1_bss_174[4];
s32 lbl_1_bss_16C;
float lbl_1_bss_168;
M630_NPC lbl_1_bss_28[10];

HuVecF lbl_1_data_4C[4] = { { 300.0f, 0.0f, -2360.0f }, { 300.0f, 0.0f, -763.58f }, { 100.0f, 0.0f, -444.296f }, { -100.0f, 0.0f, -123.149f } };

void fn_1_6360(s32 playerNo);
void fn_1_6D70(s32 playerNo);
void fn_1_7204(s32 playerNo);
s16 fn_1_7724(s16 seNo, s16 mdlId, s16 camBit);
void fn_1_7C34(Mtx mtx, s32 camBit);
s32 fn_1_7EF4(HuVecF *in, HuVecF *out);

void fn_1_4010(void)
{
    float limit;
    s32 i;
    s32 j;
    HuVecF pos;

    for (i = 0; i < 4; i++) {
        limit = (i == 0) ? 368.0f : 400.0f;
        if (lbl_1_bss_754[i].pos.x > limit) {
            lbl_1_bss_754[i].pos.x = limit;
        }
        else if (lbl_1_bss_754[i].pos.x < -limit) {
            lbl_1_bss_754[i].pos.x = -limit;
        }
        lbl_1_bss_754[i].pos.z = lbl_1_data_4C[i].z;
        Hu3DModelPosSetV(lbl_1_bss_754[i].mdlId, &lbl_1_bss_754[i].pos);
        Hu3DModelRotSet(lbl_1_bss_754[i].mdlId, 0.0f, lbl_1_bss_754[i].rotY, 0.0f);
    }
    for (i = 0; i < 3; i++) {
        Hu3DModelPosSetV(lbl_1_bss_6FC[i].mdlId, &lbl_1_bss_6FC[i].pos);
        Hu3DModelRotSet(lbl_1_bss_6E4[i].mdlId, lbl_1_bss_6E4[i].rotX, 0.0f, 0.0f);
        Hu3DModelPosSet(lbl_1_bss_6FC[i].baseMdlId, lbl_1_bss_6FC[i].pos.x, 0.0f, lbl_1_bss_6FC[i].pos.z);
        for (j = 0; j < 15; j++) {
            Hu3DModelPosSetV(lbl_1_bss_1D4[i].mdlId[j], &lbl_1_bss_1D4[i].pos[j]);
            if (lbl_1_bss_1D4[i].state[j] != 0) {
                if (lbl_1_bss_1D4[i].state[j] == -2) {
                    pos = lbl_1_bss_1D4[i].pos[j];
                    pos.z += 25.2f;
                }
                else {
                    pos = lbl_1_bss_754[lbl_1_bss_1D4[i].target[j]].pos;
                    pos.y += 70.0f;
                    pos.z += 65.2f;
                }
                Hu3DModelPosSetV(lbl_1_bss_1D4[i].effMdlId[j], &pos);
            }
        }
    }
}

void fn_1_43E8(s32 playerNo)
{
    s32 shotNo;
    s32 i;

    shotNo = playerNo - 1;
    if (lbl_1_bss_1D4[shotNo].mode == 0 && lbl_1_bss_754[playerNo].mode >= 0 && (HuPadBtnDown[lbl_1_bss_754[playerNo].padNo] & PAD_BUTTON_A)) {
        omVibrate(lbl_1_bss_754[playerNo].padNo, 20, 4, 4);
        lbl_1_bss_1D4[shotNo].tpLvl[lbl_1_bss_1D4[shotNo].next] = 1.0f;
        lbl_1_bss_1D4[shotNo].state[lbl_1_bss_1D4[shotNo].next] = 2;
        Hu3DModelTPLvlSet(lbl_1_bss_1D4[shotNo].mdlId[lbl_1_bss_1D4[shotNo].next], lbl_1_bss_1D4[shotNo].tpLvl[lbl_1_bss_1D4[shotNo].next]);
        if (++lbl_1_bss_1D4[shotNo].next == 15) {
            lbl_1_bss_1D4[shotNo].next = 0;
        }
        lbl_1_bss_1D4[shotNo].mode = 1;
        CharMotionShiftSet(lbl_1_bss_754[playerNo].charMdlId, lbl_1_bss_754[playerNo].motId[7], 0.0f, 8.0f, HU3D_MOTATTR_NONE);
        Hu3DMotionSpeedSet(lbl_1_bss_754[playerNo].charMdlId, 2.0f);
    }
    for (i = 0; i < 15; i++) {
        if (lbl_1_bss_1D4[shotNo].state[i] == 2 && lbl_1_bss_1D4[shotNo].mode == 4) {
            lbl_1_bss_1D4[shotNo].state[i] = 1;
            Hu3DModelDispOn(lbl_1_bss_1D4[shotNo].mdlId[i]);
            HuAudFXPlay((shotNo == 0) ? 0x728 : ((shotNo == 1) ? 0x72D : 0x72E));
        }
        if (lbl_1_bss_1D4[shotNo].state[i] == 1) {
            lbl_1_bss_1D4[shotNo].pos[i].z -= 40.0f;
            if (lbl_1_bss_1D4[shotNo].pos[i].z < lbl_1_bss_754[0].pos.z - 210.0f) {
                lbl_1_bss_1D4[shotNo].state[i] = -2;
                fn_1_7724(0x729, lbl_1_bss_1D4[shotNo].mdlId[i], 1);
            }
        }
        else if (lbl_1_bss_1D4[shotNo].state[i] < 0) {
            if (1.0f == lbl_1_bss_1D4[shotNo].tpLvl[i]) {
                Hu3DModelDispOn(lbl_1_bss_1D4[shotNo].effMdlId[i]);
                Hu3DMotionSpeedSet(lbl_1_bss_1D4[shotNo].effMdlId[i], 1.0f);
                Hu3DMotionTimeSet(lbl_1_bss_1D4[shotNo].effMdlId[i], 0.0f);
                if (lbl_1_bss_1D4[shotNo].state[i] == -1) {
                    Hu3DModelScaleSet(lbl_1_bss_1D4[shotNo].effMdlId[i], 1.8000001f, 1.8000001f, 1.8000001f);
                }
                else {
                    Hu3DModelScaleSet(lbl_1_bss_1D4[shotNo].effMdlId[i], 0.90000004f, 0.90000004f, 0.90000004f);
                }
            }
            Hu3DModelScaleSet(lbl_1_bss_1D4[shotNo].mdlId[i], 1.8000001f + (5.0f - 5.0f * lbl_1_bss_1D4[shotNo].tpLvl[i]),
                1.8000001f + (5.0f - 5.0f * lbl_1_bss_1D4[shotNo].tpLvl[i]), 1.8000001f + (5.0f - 5.0f * lbl_1_bss_1D4[shotNo].tpLvl[i]));
            Hu3DModelTPLvlSet(lbl_1_bss_1D4[shotNo].mdlId[i], lbl_1_bss_1D4[shotNo].tpLvl[i]);
            lbl_1_bss_1D4[shotNo].tpLvl[i] -= 0.1f;
            if (lbl_1_bss_1D4[shotNo].tpLvl[i] < 0.0f) {
                lbl_1_bss_1D4[shotNo].tpLvl[i] = 0.0f;
                Hu3DModelDispOff(lbl_1_bss_1D4[shotNo].mdlId[i]);
                Hu3DModelScaleSet(lbl_1_bss_1D4[shotNo].mdlId[i], 1.8000001f, 1.8000001f, 1.8000001f);
                lbl_1_bss_1D4[shotNo].state[i] = 0;
            }
        }
    }
    if (lbl_1_bss_1D4[shotNo].mode != 0) {
        if (lbl_1_bss_1D4[shotNo].mode == 7 && lbl_1_bss_754[playerNo].mode >= 0) {
            CharMotionShiftSet(lbl_1_bss_754[playerNo].charMdlId, lbl_1_bss_754[playerNo].motId[6], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
            Hu3DMotionSpeedSet(lbl_1_bss_754[playerNo].charMdlId, 1.0f);
        }
        if (lbl_1_bss_1D4[shotNo].mode == 30) {
            lbl_1_bss_1D4[shotNo].mode = 0;
        }
        else {
            lbl_1_bss_1D4[shotNo].mode++;
        }
    }
}

s32 fn_1_4CD4(s32 playerNo)
{
    float dist;
    s32 i;
    s32 j;
    s32 result;
    HuVecF playerPos;
    HuVecF pos;
    HuVecF dir;

    result = 0;
    playerPos = lbl_1_bss_754[playerNo].pos;
    playerPos.y = 0.0f;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 15; j++) {
            if (lbl_1_bss_1D4[i].state[j] == 1) {
                pos = lbl_1_bss_1D4[i].pos[j];
                pos.y = 0.0f;
                VECSubtract(&pos, &playerPos, &dir);
                dist = VECMag(&dir);
                if (dist < 65.2f) {
                    fn_1_7724(0x729, lbl_1_bss_754[playerNo].mdlId, 1);
                    lbl_1_bss_1D4[i].state[j] = -1;
                    lbl_1_bss_1D4[i].target[j] = playerNo;
                    if (lbl_1_bss_754[playerNo].mode == 0) {
                        lbl_1_bss_754[playerNo].mode = -1;
                        if (playerNo == 0) {
                            omVibrate(lbl_1_bss_754[playerNo].padNo, 20, 20, 0);
                            return 1;
                        }
                        else {
                            omVibrate(lbl_1_bss_754[playerNo].padNo, 20, 7, 3);
                        }
                    }
                }
            }
        }
    }
    return result;
}

void fn_1_4F10(void)
{
    s32 i;
    s32 j;

    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_754[i].mode == -1) {
            if (i == 0) {
                lbl_1_bss_754[i].mode = -3;
                CharMotionShiftSet(lbl_1_bss_754[i].charMdlId, lbl_1_bss_754[i].motId[8], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
            }
            else {
                lbl_1_bss_754[i].mode = -2;
                CharMotionShiftSet(lbl_1_bss_754[i].charMdlId, lbl_1_bss_754[i].motId[3], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
                Hu3DMotionSpeedSet(lbl_1_bss_754[i].charMdlId, 1.0f);
            }
        }
        else if (lbl_1_bss_754[i].mode == -2) {
            if (++lbl_1_bss_754[i].time == 90) {
                lbl_1_bss_754[i].mode = 1;
                CharMotionShiftSet(lbl_1_bss_754[i].charMdlId, lbl_1_bss_754[i].motId[(i == 0) ? 0 : 6], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
                Hu3DMotionSpeedSet(lbl_1_bss_754[i].charMdlId, 1.0f);
                lbl_1_bss_754[i].time = 0;
            }
        }
        else if (lbl_1_bss_754[i].mode == 1) {
            if ((lbl_1_bss_754[i].time / 3) % 2) {
                Hu3DModelDispOn(lbl_1_bss_754[i].mdlId);
            }
            else {
                Hu3DModelDispOff(lbl_1_bss_754[i].mdlId);
            }
            if (++lbl_1_bss_754[i].time == 60) {
                lbl_1_bss_754[i].mode = 0;
                lbl_1_bss_754[i].time = 0;
            }
        }
        else {
            Hu3DModelDispOn(lbl_1_bss_754[i].mdlId);
        }
    }
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 15; j++) {
            if (Hu3DMotionEndCheck(lbl_1_bss_1D4[i].effMdlId[j])) {
                Hu3DModelDispOff(lbl_1_bss_1D4[i].effMdlId[j]);
            }
        }
    }
    HuPrcVSleep();
}

void fn_1_52F4(s32 playerNo)
{
    s32 rangeTbl[6] = { 1000, 800, 600, 400, 250, 100 };
    s32 rangeChance[4][5] = {
        { 0, 5, 30, 50, 0 },
        { 0, 10, 40, 40, 0 },
        { 5, 15, 50, 30, 0 },
        { 20, 30, 30, 20, 0 },
    };
    s32 stkTbl[4] = { 56, 56, 56, 56 };
    s32 unusedTbl1[4] = { 70, 80, 90, 98 };
    s32 unusedTbl2[4] = { 50, 75, 90, 98 };
    HuVecF near[3];
    HuVecF playerPos;
    HuVecF pos;
    HuVecF dir;
    float margin;
    float dist;
    float range;
    s32 i;
    s32 j;
    s32 num;
    s32 sum;
    s32 rand;

    HuPadStkX[lbl_1_bss_754[playerNo].padNo] = 0;
    HuPadStkY[lbl_1_bss_754[playerNo].padNo] = 0;
    HuPadBtnDown[lbl_1_bss_754[playerNo].padNo] = 0;
    margin = (lbl_1_bss_174[playerNo].dif >= 2) ? 50.0f : ((lbl_1_bss_174[playerNo].dif == 1) ? 60.0f + frandmod(100) : 80.0f + frandmod(150));
    if (playerNo == 0) {
        playerPos = lbl_1_bss_754[playerNo].pos;
        sum = 0;
        rand = frandmod(100);
        for (i = 0; i < 5; i++) {
            sum += rangeChance[lbl_1_bss_174[playerNo].dif][i];
            if (rand < sum) {
                range = frandmod(rangeTbl[i]);
                if (range < rangeTbl[i + 1]) {
                    range = rangeTbl[i + 1];
                }
                break;
            }
        }
        range += playerPos.z;
        num = 0;
        for (i = 0; i < 3; i++) {
            for (j = 0; j < 15; j++) {
                if (lbl_1_bss_1D4[i].state[j] == 1) {
                    pos = lbl_1_bss_1D4[i].pos[j];
                    if (pos.z < range) {
                        if (num == 0) {
                            near[0] = pos;
                            num = 1;
                        }
                        else if (num == 1) {
                            if (pos.z > near[0].z) {
                                near[1] = pos;
                            }
                            else {
                                near[1] = near[0];
                                near[0] = pos;
                            }
                            num = 2;
                        }
                        else if (num == 2) {
                            if (pos.z > near[0].z) {
                                if (pos.z > near[1].z) {
                                    near[2] = pos;
                                }
                                else {
                                    near[2] = near[1];
                                    near[1] = pos;
                                }
                            }
                            else {
                                near[2] = near[1];
                                near[1] = near[0];
                                near[0] = pos;
                            }
                            num = 3;
                        }
                        else if (pos.z > near[0].z) {
                            if (pos.z > near[1].z) {
                                if (!(pos.z > near[2].z)) {
                                    near[2] = pos;
                                }
                            }
                            else {
                                near[2] = near[1];
                                near[1] = pos;
                            }
                        }
                        else {
                            near[2] = near[1];
                            near[1] = near[0];
                            near[0] = pos;
                        }
                    }
                }
            }
        }
        playerPos.y = playerPos.z = 0.0f;
        for (i = 0; i < num; i++) {
            near[i].y = near[i].z = 0.0f;
            VECSubtract(&near[i], &playerPos, &dir);
            dist = VECMag(&dir);
            if (dist < 65.2f) {
                if (lbl_1_bss_16C == 0) {
                    if (near[i].x < playerPos.x) {
                        lbl_1_bss_168 = (65.2f + margin) + near[i].x;
                        lbl_1_bss_16C = 1;
                        if (lbl_1_bss_168 > 368.0f) {
                            lbl_1_bss_168 = near[i].x - (65.2f + margin);
                            lbl_1_bss_16C = -1;
                        }
                    }
                    else {
                        lbl_1_bss_168 = near[i].x - (65.2f + margin);
                        lbl_1_bss_16C = -1;
                        if (lbl_1_bss_168 < -368.0f) {
                            lbl_1_bss_168 = (65.2f + margin) + near[i].x;
                            lbl_1_bss_16C = 1;
                        }
                    }
                }
                else if (lbl_1_bss_16C == 1) {
                    lbl_1_bss_168 = (65.2f + margin) + near[i].x;
                    if (lbl_1_bss_168 > 368.0f) {
                        lbl_1_bss_168 = near[i].x - (65.2f + margin);
                        lbl_1_bss_16C = -1;
                    }
                }
                else if (lbl_1_bss_16C == -1) {
                    lbl_1_bss_168 = near[i].x - (65.2f + margin);
                    if (lbl_1_bss_168 < -368.0f) {
                        lbl_1_bss_168 = (65.2f + margin) + near[i].x;
                        lbl_1_bss_16C = 1;
                    }
                }
            }
        }
        if (lbl_1_bss_16C == 1) {
            if (playerPos.x >= lbl_1_bss_168) {
                lbl_1_bss_16C = 0;
            }
            else {
                HuPadStkX[lbl_1_bss_754[playerNo].padNo] = stkTbl[lbl_1_bss_174[playerNo].dif];
            }
        }
        else if (lbl_1_bss_16C == -1) {
            if (playerPos.x <= lbl_1_bss_168) {
                lbl_1_bss_16C = 0;
            }
            else {
                HuPadStkX[lbl_1_bss_754[playerNo].padNo] = -stkTbl[lbl_1_bss_174[playerNo].dif];
            }
        }
        else if (lbl_1_bss_174[playerNo].dif <= 1) {
            if (lbl_1_bss_174[playerNo].unk14 == 0) {
                if (frandmod(30) == 15) {
                    lbl_1_bss_174[playerNo].unk14 = frandmod(10) + 15;
                }
            }
            else if (--lbl_1_bss_174[playerNo].unk14 <= 0) {
                lbl_1_bss_174[playerNo].unk14 = 0;
                lbl_1_bss_174[playerNo].unk10 = frandmod(2);
            }
            else if (lbl_1_bss_174[playerNo].unk10 == 1) {
                HuPadStkX[lbl_1_bss_754[playerNo].padNo] = stkTbl[lbl_1_bss_174[playerNo].dif] / 2;
                if (playerPos.x > 318.0f) {
                    lbl_1_bss_174[playerNo].unk10 = 0;
                }
            }
            else {
                HuPadStkX[lbl_1_bss_754[playerNo].padNo] = -stkTbl[lbl_1_bss_174[playerNo].dif] / 2;
                if (playerPos.x < -318.0f) {
                    lbl_1_bss_174[playerNo].unk10 = 1;
                }
            }
        }
        if (lbl_1_bss_16C == 0) {
            if (lbl_1_bss_754[playerNo].rotY < 0.0f) {
                lbl_1_bss_754[playerNo].rotY += 18.0f;
                if (lbl_1_bss_754[playerNo].rotY > 0.0f) {
                    lbl_1_bss_754[playerNo].rotY = 0.0f;
                }
                if (lbl_1_bss_754[playerNo].motNo != 1) {
                    CharMotionShiftSet(lbl_1_bss_754[playerNo].charMdlId, lbl_1_bss_754[playerNo].motId[1], 0.0f, 5.0f, HU3D_MOTATTR_LOOP);
                    lbl_1_bss_754[playerNo].motNo = 1;
                }
            }
            else if (lbl_1_bss_754[playerNo].rotY > 0.0f) {
                lbl_1_bss_754[playerNo].rotY -= 18.0f;
                if (lbl_1_bss_754[playerNo].rotY < 0.0f) {
                    lbl_1_bss_754[playerNo].rotY = 0.0f;
                }
                if (lbl_1_bss_754[playerNo].motNo != 1) {
                    CharMotionShiftSet(lbl_1_bss_754[playerNo].charMdlId, lbl_1_bss_754[playerNo].motId[1], 0.0f, 5.0f, HU3D_MOTATTR_LOOP);
                    lbl_1_bss_754[playerNo].motNo = 1;
                }
            }
        }
    }
    else if ((lbl_1_bss_174[playerNo].dif == 0 && frandmod(100) < 5) || (lbl_1_bss_174[playerNo].dif == 1 && frandmod(100) < 5)
        || (lbl_1_bss_174[playerNo].dif == 2 && frandmod(100) < 20) || (lbl_1_bss_174[playerNo].dif == 3 && frandmod(100) < 50)) {
        num = 0;
        if (frandmod(2)) {
            fn_1_6360(playerNo);
            num++;
        }
        if (frandmod(2)) {
            fn_1_6D70(playerNo);
            num++;
        }
        if (frandmod(2)) {
            fn_1_7204(playerNo);
            num++;
        }
        if (num == 0) {
            num = frandmod(3);
            if (num == 0) {
                fn_1_6360(playerNo);
            }
            else if (num == 1) {
                fn_1_6D70(playerNo);
            }
            else {
                fn_1_7204(playerNo);
            }
        }
    }
}

void fn_1_6360(s32 playerNo)
{
    HuVecF pos;
    HuVecF otherPos;
    s32 btnChance[4] = { 20, 30, 70, 99 };
    s32 waitChance[4] = { 20, 30, 80, 100 };
    s32 helpChance[4] = { 2, 5, 20, 40 };
    s32 unusedTbl[4] = { 70, 30, 2, 1 };

    pos = lbl_1_bss_754[playerNo].pos;
    otherPos = lbl_1_bss_754[0].pos;
    if (playerNo == 1) {
        if (frandmod(100) + 1 <= btnChance[lbl_1_bss_174[playerNo].dif]) {
            if (pos.x >= otherPos.x - 40.0f && pos.x <= 40.0f + otherPos.x) {
                HuPadBtnDown[lbl_1_bss_754[playerNo].padNo] = PAD_BUTTON_A;
            }
        }
        else if (frandmod(100) + 1 <= btnChance[lbl_1_bss_174[playerNo].dif]) {
            HuPadBtnDown[lbl_1_bss_754[playerNo].padNo] = PAD_BUTTON_A;
        }
    }
    else if (playerNo == 2) {
        if (frandmod(100) + 1 <= btnChance[lbl_1_bss_174[playerNo].dif]) {
            if (pos.x >= otherPos.x - 40.0f && pos.x <= 40.0f + otherPos.x) {
                if (frandmod(100) + 1 <= waitChance[lbl_1_bss_174[playerNo].dif]) {
                    otherPos = lbl_1_bss_754[1].pos;
                    if (pos.x < otherPos.x - 40.0f - 80.0f || pos.x > 80.0f + (40.0f + otherPos.x)) {
                        HuPadBtnDown[lbl_1_bss_754[playerNo].padNo] = PAD_BUTTON_A;
                        if (lbl_1_bss_174[1].unk04 != 0 && frandmod(100) + 1 <= helpChance[lbl_1_bss_174[playerNo].dif]) {
                            HuPadBtnDown[lbl_1_bss_754[1].padNo] = PAD_BUTTON_A;
                        }
                    }
                }
                else if (frandmod(100) + 1 <= btnChance[lbl_1_bss_174[playerNo].dif]) {
                    HuPadBtnDown[lbl_1_bss_754[playerNo].padNo] = PAD_BUTTON_A;
                }
            }
        }
        else if (frandmod(100) + 1 <= btnChance[lbl_1_bss_174[playerNo].dif]) {
            HuPadBtnDown[lbl_1_bss_754[playerNo].padNo] = PAD_BUTTON_A;
        }
    }
    else {
        if (frandmod(100) + 1 <= btnChance[lbl_1_bss_174[playerNo].dif]) {
            if (pos.x >= otherPos.x - 40.0f && pos.x <= 40.0f + otherPos.x) {
                if (frandmod(100) + 1 <= waitChance[lbl_1_bss_174[playerNo].dif]) {
                    otherPos = lbl_1_bss_754[1].pos;
                    if (pos.x < otherPos.x - 40.0f - 150.0f || pos.x > 150.0f + (40.0f + otherPos.x)) {
                        if (frandmod(100) + 1 <= waitChance[lbl_1_bss_174[playerNo].dif]) {
                            otherPos = lbl_1_bss_754[2].pos;
                            if (pos.x < otherPos.x - 40.0f - 100.0f || pos.x > 100.0f + (40.0f + otherPos.x)) {
                                HuPadBtnDown[lbl_1_bss_754[playerNo].padNo] = PAD_BUTTON_A;
                                if (lbl_1_bss_174[1].unk04 != 0 && frandmod(100) + 1 <= helpChance[lbl_1_bss_174[playerNo].dif]) {
                                    HuPadBtnDown[lbl_1_bss_754[1].padNo] = PAD_BUTTON_A;
                                }
                                if (frandmod(100) + 1 <= waitChance[lbl_1_bss_174[playerNo].dif]) {
                                    pos = lbl_1_bss_754[2].pos;
                                    otherPos = lbl_1_bss_754[1].pos;
                                    if (pos.x < otherPos.x - 40.0f - 80.0f || pos.x > 80.0f + (40.0f + otherPos.x)) {
                                        if (lbl_1_bss_174[2].unk04 != 0 && frandmod(100) + 1 <= helpChance[lbl_1_bss_174[playerNo].dif]) {
                                            HuPadBtnDown[lbl_1_bss_754[2].padNo] = PAD_BUTTON_A;
                                        }
                                    }
                                }
                                else if (frandmod(100) + 1 <= btnChance[lbl_1_bss_174[playerNo].dif]) {
                                    HuPadBtnDown[lbl_1_bss_754[playerNo].padNo] = PAD_BUTTON_A;
                                }
                            }
                        }
                        else if (frandmod(100) + 1 <= btnChance[lbl_1_bss_174[playerNo].dif]) {
                            HuPadBtnDown[lbl_1_bss_754[playerNo].padNo] = PAD_BUTTON_A;
                        }
                    }
                }
                else if (frandmod(100) + 1 <= btnChance[lbl_1_bss_174[playerNo].dif]) {
                    HuPadBtnDown[lbl_1_bss_754[playerNo].padNo] = PAD_BUTTON_A;
                }
            }
        }
        else if (frandmod(100) + 1 <= btnChance[lbl_1_bss_174[playerNo].dif]) {
            HuPadBtnDown[lbl_1_bss_754[playerNo].padNo] = PAD_BUTTON_A;
        }
    }
}

void fn_1_6D70(s32 playerNo)
{
    HuVecF pos[4];
    s32 flag;

    flag = 0;
    pos[0] = lbl_1_bss_754[0].pos;
    pos[1] = lbl_1_bss_754[1].pos;
    pos[2] = lbl_1_bss_754[2].pos;
    pos[3] = lbl_1_bss_754[3].pos;
    if (pos[1].x > 80.0f + pos[3].x && pos[2].x > 80.0f + pos[3].x && pos[3].x >= pos[0].x - 60.0f && pos[3].x <= pos[0].x - 20.0f) {
        flag = 1;
    }
    if (pos[1].x < pos[3].x - 80.0f && pos[2].x < pos[3].x - 80.0f && pos[3].x >= 20.0f + pos[0].x && pos[3].x <= 60.0f + pos[0].x) {
        flag = 1;
    }
    if (pos[1].x > 80.0f + pos[3].x && pos[2].x < pos[3].x - 80.0f && pos[3].x >= pos[0].x - 40.0f && pos[3].x <= 40.0f + pos[0].x) {
        flag = 1;
    }
    if (pos[1].x < pos[3].x - 80.0f && pos[2].x > 80.0f + pos[3].x && pos[3].x >= pos[0].x - 40.0f && pos[3].x <= 40.0f + pos[0].x) {
        flag = 1;
    }
    if (flag) {
        if (playerNo == 1) {
            HuPadBtnDown[lbl_1_bss_754[playerNo].padNo] = PAD_BUTTON_A;
        }
        else if (playerNo == 2) {
            if (pos[2].x < pos[1].x - 40.0f - 80.0f || pos[2].x > 80.0f + (40.0f + pos[1].x)) {
                HuPadBtnDown[lbl_1_bss_754[playerNo].padNo] = PAD_BUTTON_A;
            }
        }
        else if (playerNo == 3) {
            if ((pos[0].x < pos[1].x - 40.0f - 150.0f || pos[0].x > 150.0f + (40.0f + pos[1].x))
                && (pos[0].x < pos[2].x - 40.0f - 100.0f || pos[0].x > 100.0f + (40.0f + pos[2].x))) {
                HuPadBtnDown[lbl_1_bss_754[playerNo].padNo] = PAD_BUTTON_A;
            }
        }
    }
}

void fn_1_7204(s32 playerNo)
{
    HuVecF pos[3];
    s32 flag;

    flag = 0;
    pos[0] = lbl_1_bss_754[1].pos;
    pos[1] = lbl_1_bss_754[2].pos;
    pos[2] = lbl_1_bss_754[3].pos;
    if (pos[1].x - pos[0].x > 80.0f && pos[1].x - pos[0].x < 200.0f && pos[2].x - pos[1].x > 80.0f && pos[2].x - pos[1].x < 200.0f) {
        flag = 1;
    }
    if (pos[2].x - pos[0].x > 80.0f && pos[2].x - pos[0].x < 200.0f && pos[1].x - pos[2].x > 80.0f && pos[1].x - pos[2].x < 200.0f) {
        flag = 1;
    }
    if (pos[0].x - pos[1].x > 80.0f && pos[0].x - pos[1].x < 200.0f && pos[2].x - pos[0].x > 80.0f && pos[2].x - pos[0].x < 200.0f) {
        flag = 1;
    }
    if (pos[1].x - pos[0].x > 80.0f && pos[1].x - pos[0].x < 200.0f && pos[0].x - pos[2].x > 80.0f && pos[0].x - pos[2].x < 200.0f) {
        flag = 1;
    }
    if (pos[0].x - pos[1].x > 80.0f && pos[0].x - pos[1].x < 200.0f && pos[1].x - pos[2].x > 80.0f && pos[1].x - pos[2].x < 200.0f) {
        flag = 1;
    }
    if (pos[0].x - pos[2].x > 80.0f && pos[0].x - pos[2].x < 200.0f && pos[2].x - pos[1].x > 80.0f && pos[2].x - pos[1].x < 200.0f) {
        flag = 1;
    }
    if (flag) {
        HuPadBtnDown[lbl_1_bss_754[playerNo].padNo] = PAD_BUTTON_A;
    }
}

void fn_1_75C8(void)
{
    s32 i;

    for (i = 0; i < 10; i++) {
        switch (lbl_1_bss_28[i].mode) {
            case 0:
                if (frandmod(120) == 0) {
                    Hu3DMotionShiftSet(lbl_1_bss_28[i].mdlId, lbl_1_bss_28[i].motId[1], 0.0f, 8.0f, HU3D_MOTATTR_NONE);
                    lbl_1_bss_28[i].mode = 1;
                }
                break;
            case 1:
                if (Hu3DMotionShiftIDGet(lbl_1_bss_28[i].mdlId) == -1) {
                    Hu3DMotionShiftSet(lbl_1_bss_28[i].mdlId, lbl_1_bss_28[i].motId[0], 0.0f, 8.0f, HU3D_MOTATTR_NONE);
                    lbl_1_bss_28[i].mode = 0;
                }
                break;
        }
    }
}

s16 fn_1_7724(s16 seNo, s16 mdlId, s16 camBit)
{
    s16 seId;
    s32 pan;
    s32 panMin;
    s32 panMax;
    float scale;
    HuVecF mdlPos;
    HuVecF pos2D;

    panMin = 48;
    panMax = 80;
    scale = 576.0f / (panMax - panMin);
    mdlPos = Hu3DData[mdlId].pos;
    Hu3D3Dto2D(&mdlPos, camBit, &pos2D);
    if (pos2D.x < 0.0f || pos2D.x > 576.0f) {
        return -1;
    }
    if (pos2D.y < 0.0f || pos2D.y > 480.0f) {
        return -1;
    }
    pan = panMin + (s32)(pos2D.x / scale);
    seId = HuAudFXPlay(seNo);
    HuAudFXPanning(seId, pan);
    return seId;
}

void fn_1_78A4(M630_PLAYER *player)
{
    Mtx camMtx;
    HuVecF vel;
    HuVecF dir;
    float angle;
    float mag;
    float magXZ;

    vel.x = HuPadStkX[player->padNo] / 5.6f;
    vel.y = 0.0f;
    vel.z = HuPadStkY[player->padNo] / 5.6f;
    fn_1_7C34(camMtx, 1);
    MTXMultVec(camMtx, &vel, &vel);
    player->pos.x += vel.x;
    player->pos.y += vel.y;
    player->pos.z += vel.z;
    mag = vel.z * vel.z + (vel.x * vel.x + vel.y * vel.y);
    if (mag >= 0.001) {
        fn_1_7EF4(&vel, &dir);
        if (dir.z > 1.0f) {
            dir.z = 1.0f;
        }
        else if (dir.z < -1.0f) {
            dir.z = -1.0f;
        }
        angle = acosf(dir.z);
        if (dir.x < 0.0f) {
            angle = -angle;
        }
        player->rotY = (180.0f * angle) / M_PI;
    }
    magXZ = vel.x * vel.x + vel.z * vel.z;
    if (magXZ > 25.0f) {
        if (player->motNo != 2) {
            CharMotionShiftSet(player->charMdlId, player->motId[2], 0.0f, 5.0f, HU3D_MOTATTR_LOOP);
            player->motNo = 2;
        }
    }
    else if (magXZ > 0.001) {
        if (player->motNo != 1) {
            CharMotionShiftSet(player->charMdlId, player->motId[1], 0.0f, 5.0f, HU3D_MOTATTR_LOOP);
            player->motNo = 1;
        }
    }
    else {
        if (player->motNo != 0) {
            CharMotionShiftSet(player->charMdlId, player->motId[0], 0.0f, 5.0f, HU3D_MOTATTR_LOOP);
            player->motNo = 0;
        }
    }
}

void fn_1_7C34(Mtx mtx, s32 camBit)
{
    HuVecF eye;
    HuVecF center;
    HuVecF camUp;
    HuVecF x;
    HuVecF y;
    HuVecF z;
    HuVecF tmp;
    HuVecF dir;
    HuVecF pos;
    HuVecF target;
    HuVecF up;

    Hu3DCameraPosGet(camBit, &pos, &up, &target);
    eye.x = pos.x;
    eye.y = pos.y;
    eye.z = pos.z;
    center.x = target.x;
    center.y = target.y;
    center.z = target.z;
    camUp.x = up.x;
    camUp.y = up.y;
    camUp.z = up.z;
    x.x = 1.0f;
    x.y = 0.0f;
    x.z = 0.0f;
    y.x = 0.0f;
    y.y = 1.0f;
    y.z = 0.0f;
    z.x = 0.0f;
    z.y = 0.0f;
    z.z = 1.0f;
    VECSubtract(&center, &eye, &dir);
    tmp = dir;
    tmp.y = 0.0f;
    if (VECSquareMag(&tmp) < 0.001) {
        tmp = dir;
        dir = camUp;
        VECScale(&tmp, &camUp, -1.0f);
    }
    dir.y = 0.0f;
    fn_1_7EF4(&dir, &dir);
    if (VECDotProduct(&y, &camUp) < 0.0f) {
        y.y *= -1.0f;
        z.z *= -1.0f;
    }
    VECCrossProduct(&dir, &y, &x);
    z = dir;
    mtx[0][0] = x.x;
    mtx[0][1] = x.y;
    mtx[0][2] = x.z;
    mtx[0][3] = 0.0f;
    mtx[1][0] = y.x;
    mtx[1][1] = y.y;
    mtx[1][2] = y.z;
    mtx[1][3] = 0.0f;
    mtx[2][0] = z.x;
    mtx[2][1] = z.y;
    mtx[2][2] = z.z;
    mtx[2][3] = 0.0f;
}

s32 fn_1_7EF4(HuVecF *in, HuVecF *out)
{
    s32 result;

    if (VECSquareMag(in) < 0.000001) {
        out->x = 0.01f * (frandmod(20) - 10.0f);
        out->z = 0.01f * (frandmod(20) - 10.0f);
        out->y = frandmod(1) ? 0.01f : -0.01f;
        VECNormalize(out, out);
        result = FALSE;
    }
    else {
        VECNormalize(in, out);
        result = TRUE;
    }
    return result;
}
/* @@END@@ */
