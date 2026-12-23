/* text 0xAB04-0x1A088, .rodata 0x248-0x398, .data 0x3F8-0x8D8, .bss 0x3E8-0x668: the four players (models,
   motions, walks and poses) and the sprites of the choice of the wager. */
/* frandmod is called unprototyped: game/frand.h stays out of this file */
/* Retail does not carry math.h's sqrtf statics in this file's .rodata:
 * keep include/math.h out and declare what this file uses. */
#define _MATH_H
#define M_PI 3.141592653589793
double cos(double x);
#include "dolphin.h"
#include "game/animdata.h"
#include "game/audio.h"
#include "game/charman.h"
#include "game/data.h"
#include "game/gamework.h"
#include "game/hsfex.h"
#include "game/hu3d.h"
#include "game/memory.h"
#include "game/mgdata.h"
#include "game/object.h"
#include "game/pad.h"
#include "game/process.h"
#include "game/sprite.h"
#include "humath.h"
#include "string.h"
#include "datadir_enum.h"

#define BATTLE_PLAYER_MOT_MAX 14

typedef struct BattlePlayer_s {
    s16 no; //0x00
    s16 charNo; //0x02
    s16 padNo; //0x04
    s16 grpNo; //0x06
    s32 type; //0x08
    s16 comDif; //0x0C
    s16 mode; //0x0E
    HU3D_MODELID mdlId; //0x10
    HU3D_MOTIONID mtnId[12]; //0x12
    s16 motNo; //0x2A index into the motion table, -1 none
    HuVecF pos; //0x2C
    HuVecF rot; //0x38
    float height; //0x44
    HuVecF targetPos; //0x48
    HuVecF vel; //0x54
    s16 time; //0x60
} BATTLE_PLAYER; //size 0x64

typedef struct BattleMotion_s {
    s16 motNo; //0x00
    float shiftTime; //0x04
    u32 attr; //0x08
    BOOL voiceF; //0x0C
} BATTLE_MOTION; //size 0x10

void fn_1_3840(void);
s32 fn_1_394C(void);
void fn_1_3B78(HuVecF *pos);
void fn_1_4548(u16 onF);
void fn_1_72E4(s16 no, HuVecF *pos, float *height);
s32 fn_1_1AF5C(HuVecF *src, HuVecF *dst);
void fn_1_1B0AC(float rotX, float rotY, float rotZ, HuVecF src, HuVecF *dst);
double fn_1_1B16C(HuVecF a, HuVecF b);

/* .bss comes out in reverse definition order */
BATTLE_PLAYER lbl_1_bss_4D4[4];
ANIMDATA *lbl_1_bss_494[16];
HUSPR_GROUPID lbl_1_bss_492;
HUSPRID lbl_1_bss_486[6];
HUSPR_GROUPID lbl_1_bss_484;
HUSPRID lbl_1_bss_478[6];
HUSPR_GROUPID lbl_1_bss_476;
HUSPRID lbl_1_bss_470[3];
HU3D_MODELID lbl_1_bss_468[4];
HU3D_ANIMID lbl_1_bss_448[4][4];
HUSPR_GROUPID lbl_1_bss_446;
HUSPRID lbl_1_bss_444;
HU3D_MODELID lbl_1_bss_43C[4];
HUSPR_GROUPID lbl_1_bss_43A;
HUSPRID lbl_1_bss_432[4];
HUSPR_GROUPID lbl_1_bss_42A[4];
HUSPRID lbl_1_bss_3EA[32];
s16 lbl_1_bss_3E8;

s32 lbl_1_data_3F8[12] = {
    DATANUM(DATA_mariomot, 0), DATANUM(DATA_mariomot, 1), DATANUM(DATA_mariomot, 2), DATANUM(DATA_mariomot, 3),
    DATANUM(DATA_mariomot, 4), DATANUM(DATA_mariomot, 6), DATANUM(DATA_mariomot, 40), DATANUM(DATA_mariomot, 36),
    DATANUM(DATA_mariomot, 37), DATANUM(DATA_mariomot, 21), DATANUM(DATA_mariomot, 34), DATANUM(DATA_mariomot, 63),
};
HuVecF lbl_1_data_428[3][4] = {
    { { -300.0f, 0.0f, 200.0f }, { -100.0f, 0.0f, 200.0f }, { 100.0f, 0.0f, 200.0f }, { 300.0f, 0.0f, 200.0f } },
    { { -300.0f, 0.0f, 200.0f }, { -60.0f, 0.0f, 200.0f }, { 120.0f, 0.0f, 200.0f }, { 300.0f, 0.0f, 200.0f } },
    { { -300.0f, 0.0f, 200.0f }, { -125.0f, 0.0f, 200.0f }, { 125.0f, 0.0f, 200.0f }, { 300.0f, 0.0f, 200.0f } },
};
HuVecF lbl_1_data_4B8[4] = {
    { 540.0f, 0.0f, -285.0f },
    { 540.0f, 0.0f, -95.0f },
    { 540.0f, 0.0f, 95.0f },
    { 540.0f, 0.0f, 285.0f },
};
float lbl_1_data_4E8[2] = { 300.0f, 100.0f }; /* z of the winners and of the losers */
s16 lbl_1_data_4F0[4] = { 0, 0, 0, 0 };
BATTLE_MOTION lbl_1_data_4F8[BATTLE_PLAYER_MOT_MAX] = {
    { 0, 0.0f, HU3D_MOTATTR_LOOP, TRUE },
    { 0, 8.0f, HU3D_MOTATTR_LOOP, TRUE },
    { 1, 8.0f, HU3D_MOTATTR_LOOP, TRUE },
    { 2, 8.0f, HU3D_MOTATTR_LOOP, TRUE },
    { 3, 8.0f, HU3D_MOTATTR_LOOP, TRUE },
    { 4, 0.0f, HU3D_MOTATTR_LOOP, TRUE },
    { 4, 8.0f, HU3D_MOTATTR_LOOP, TRUE },
    { 5, 8.0f, HU3D_MOTATTR_LOOP, TRUE },
    { 6, 8.0f, HU3D_MOTATTR_LOOP, TRUE },
    { 7, 8.0f, HU3D_MOTATTR_LOOP, TRUE },
    { 8, 8.0f, HU3D_MOTATTR_LOOP, TRUE },
    { 9, 8.0f, HU3D_MOTATTR_LOOP, FALSE },
    { 10, 8.0f, HU3D_MOTATTR_LOOP, TRUE },
    { 11, 8.0f, HU3D_MOTATTR_LOOP, TRUE },
};

void fn_1_AB04(s16 playerNo, s16 no)
{
    s16 motNo;

    if (playerNo < 0 || playerNo >= 4 || no < 0 || no >= BATTLE_PLAYER_MOT_MAX) {
        return;
    }
    if (lbl_1_bss_4D4[playerNo].motNo != no) {
        motNo = lbl_1_data_4F8[no].motNo;
        if (motNo != -1) {
            if (lbl_1_data_4F8[no].shiftTime <= 1.0f) {
                CharMotionSet(lbl_1_bss_4D4[playerNo].charNo, lbl_1_bss_4D4[playerNo].mtnId[motNo]);
                Hu3DModelAttrReset(lbl_1_bss_4D4[playerNo].mdlId, Hu3DModelMotionAttrGet(lbl_1_bss_4D4[playerNo].mdlId) | HU3D_MOTATTR);
                CharModelAttrSet(lbl_1_bss_4D4[playerNo].charNo, lbl_1_data_4F8[no].attr);
            } else {
                Hu3DModelAttrSet(lbl_1_bss_4D4[playerNo].mdlId, HU3D_MOTATTR_PAUSE);
                CharMotionShiftSet(lbl_1_bss_4D4[playerNo].charNo, lbl_1_bss_4D4[playerNo].mtnId[motNo], 0.0f,
                    lbl_1_data_4F8[no].shiftTime, lbl_1_data_4F8[no].attr);
            }
            CharModelVoiceFlagSet(lbl_1_bss_4D4[playerNo].charNo, lbl_1_data_4F8[no].voiceF);
        }
        lbl_1_bss_4D4[playerNo].motNo = no;
    }
}

float fn_1_AD8C(s16 playerNo)
{
    return lbl_1_bss_4D4[playerNo].height;
}

void fn_1_ADA8(void)
{
    s32 i;
    s32 j;

    for (i = 0; i < 4; i++) {
        lbl_1_bss_4D4[i].charNo = GwPlayerConf[i].charNo;
        lbl_1_bss_4D4[i].padNo = GwPlayerConf[i].padNo;
        lbl_1_bss_4D4[i].grpNo = GwPlayerConf[i].grpNo;
        lbl_1_bss_4D4[i].type = GwPlayerConf[i].type;
        lbl_1_bss_4D4[i].comDif = GwPlayerConf[i].comDif;
        lbl_1_bss_4D4[i].mode = 0;
        lbl_1_bss_4D4[i].mdlId = CharModelCreate(lbl_1_bss_4D4[i].charNo, 2);
        for (j = 0; j < 12; j++) {
            lbl_1_bss_4D4[i].mtnId[j] = CharMotionCreate(lbl_1_bss_4D4[i].charNo, lbl_1_data_3F8[j]);
        }
        CharMotionDataClose(lbl_1_bss_4D4[i].charNo);
        lbl_1_bss_4D4[i].motNo = -1;
        fn_1_AB04(i, 0);
        Hu3DModelCameraSet(lbl_1_bss_4D4[i].mdlId, 1);
        Hu3DModelLayerSet(lbl_1_bss_4D4[i].mdlId, 2);
        Hu3DModelShadowSet(lbl_1_bss_4D4[i].mdlId);
        lbl_1_bss_4D4[i].height = CharModelHeightGet(lbl_1_bss_4D4[i].charNo);
        lbl_1_bss_4D4[i].time = 0;
        lbl_1_bss_4D4[i].vel.x = lbl_1_bss_4D4[i].vel.y = lbl_1_bss_4D4[i].vel.z = 0.0f;
        lbl_1_bss_4D4[i].pos = lbl_1_data_428[0][i];
        lbl_1_bss_4D4[i].pos.y = 5.0f;
        Hu3DModelPosSetV(lbl_1_bss_4D4[i].mdlId, &lbl_1_bss_4D4[i].pos);
        lbl_1_bss_4D4[i].rot.x = lbl_1_bss_4D4[i].rot.y = lbl_1_bss_4D4[i].rot.z = 0.0f;
        Hu3DModelRotSetV(lbl_1_bss_4D4[i].mdlId, &lbl_1_bss_4D4[i].rot);
        Hu3DLLightCreate(lbl_1_bss_4D4[i].mdlId, 0.0f, 750.0f, 1500.0f, 0.0f, -0.5f, -1.0f, 192, 192, 192);
        CharMotionVoiceOnSet(lbl_1_bss_4D4[i].charNo, lbl_1_data_3F8[7], FALSE);
        CharMotionVoiceOnSet(lbl_1_bss_4D4[i].charNo, lbl_1_data_3F8[3], FALSE);
    }
    CharEffectLayerSet(3);
}

/* puts the players back where fn_1_BB7C left them and finds the ones who can still pay */
void fn_1_B414(void)
{
    s16 i;
    s16 j;
    s16 num;
    s16 coin;

    num = 0;
    for (i = 0; i < 4; i++) {
        lbl_1_bss_4D4[i].pos.x = MgModeWorkFloat[i];
        lbl_1_bss_4D4[i].pos.y = MgModeWorkFloat[i + 4];
        lbl_1_bss_4D4[i].pos.z = MgModeWorkFloat[i + 8];
        lbl_1_bss_4D4[i].rot.x = 0.0f;
        lbl_1_bss_4D4[i].rot.y = MgModeWorkFloat[i + 12];
        lbl_1_bss_4D4[i].rot.z = 0.0f;
        Hu3DModelPosSetV(lbl_1_bss_4D4[i].mdlId, &lbl_1_bss_4D4[i].pos);
        Hu3DModelRotSetV(lbl_1_bss_4D4[i].mdlId, &lbl_1_bss_4D4[i].rot);
        GwPlayerConf[i].grpNo = lbl_1_bss_4D4[i].grpNo = MgBattleOrder[i];
        coin = GwPlayer[i].mgCoinBonus;
        lbl_1_data_4F0[i] = coin;
        if (lbl_1_data_4F0[i] < 10) {
            lbl_1_data_4F0[i] = 0;
        } else {
            lbl_1_data_4F0[i] = 10;
            num++;
        }
    }
    if (MgModeSubMode == 0) {
        if (num > 1) {
            memset(lbl_1_data_4F0, 0, sizeof(lbl_1_data_4F0));
        }
    } else {
        for (i = 0; i < 4; i++) {
            if (lbl_1_data_4F0[i] != 0) {
                for (j = 0; j < 4; j++) {
                    if (lbl_1_bss_4D4[i].grpNo != lbl_1_bss_4D4[j].grpNo && lbl_1_data_4F0[j] != 0) {
                        memset(lbl_1_data_4F0, 0, sizeof(lbl_1_data_4F0));
                    }
                }
            }
        }
        for (i = 0; i < 4; i++) {
            if (lbl_1_data_4F0[i] != 0) {
                for (j = 0; j < 4; j++) {
                    if (lbl_1_bss_4D4[i].grpNo == lbl_1_bss_4D4[j].grpNo) {
                        lbl_1_data_4F0[j] = 10;
                    }
                }
            }
        }
    }
}

float fn_1_B85C(void)
{
    s16 i;
    float x;

    x = 60000.0f;
    for (i = 0; i < 4; i++) {
        if (x > lbl_1_bss_4D4[i].pos.x) {
            x = lbl_1_bss_4D4[i].pos.x;
        }
    }
    return x;
}

float fn_1_B8E0(void)
{
    s16 i;
    float x;

    x = -60000.0f;
    for (i = 0; i < 4; i++) {
        if (x < lbl_1_bss_4D4[i].pos.x) {
            x = lbl_1_bss_4D4[i].pos.x;
        }
    }
    return x;
}

/* the best score */
s16 fn_1_B964(void)
{
    s16 i;
    s16 score;

    score = MgModeScore[0];
    for (i = 1; i < 4; i++) {
        if (MgModeScore[i] > score) {
            score = MgModeScore[i];
        }
    }
    return score;
}

/* the widest gap between two scores */
s16 fn_1_B9E8(void)
{
    s16 i;
    s16 j;
    s16 max;
    s16 diff;

    max = 0;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            diff = MgModeScore[i] - MgModeScore[j];
            if (diff > max) {
                max = diff;
            }
        }
    }
    return max;
}

s16 fn_1_BA94(s16 playerNo)
{
    s16 charNo = lbl_1_bss_4D4[playerNo].charNo;

    if (lbl_1_data_4F0[playerNo] >= 10) {
        return charNo;
    }
    return -1;
}

/* the character of a player who won, -1 of one who did not */
s16 fn_1_BAEC(s16 playerNo)
{
    if (MgModeScore[playerNo] >= MgGameNo) {
        return lbl_1_bss_4D4[playerNo].charNo;
    }
    return -1;
}

s16 fn_1_BB40(s16 playerNo)
{
    return lbl_1_bss_4D4[playerNo].type;
}

s16 fn_1_BB60(s16 playerNo)
{
    return lbl_1_bss_4D4[playerNo].padNo;
}

/* keeps the players' places for the next time */
void fn_1_BB7C(void)
{
    s16 i;

    for (i = 0; i < 4; i++) {
        MgModeWorkFloat[i] = lbl_1_bss_4D4[i].pos.x;
        MgModeWorkFloat[i + 4] = lbl_1_bss_4D4[i].pos.y;
        MgModeWorkFloat[i + 8] = lbl_1_bss_4D4[i].pos.z;
        MgModeWorkFloat[i + 12] = lbl_1_bss_4D4[i].rot.y;
    }
}


/* walks to targetPos, then turns to the right; TRUE once done */
s16 fn_1_BC74(s16 playerNo)
{
    HuVecF dir;
    HuVecF vec;
    float dotZ;
    float dotX;
    float rotY;
    s16 turnF;
    s16 result;

    result = FALSE;
    turnF = FALSE;
    VECSubtract(&lbl_1_bss_4D4[playerNo].targetPos, &lbl_1_bss_4D4[playerNo].pos, &dir);
    dir.y = 0.0f;
    if (VECMag(&dir) > 7.0f) {
        fn_1_AB04(playerNo, 3);
        fn_1_1AF5C(&dir, &dir);
        turnF = FALSE;
        rotY = lbl_1_bss_4D4[playerNo].rot.y;
        vec.x = 1.0f;
        vec.y = 0.0f;
        vec.z = 0.0f;
        fn_1_1B0AC(0.0f, lbl_1_bss_4D4[playerNo].rot.y, 0.0f, vec, &vec);
        dotX = VECDotProduct(&dir, &vec);
        vec.x = vec.y = 0.0f;
        vec.z = 1.0f;
        fn_1_1B0AC(0.0f, lbl_1_bss_4D4[playerNo].rot.y, 0.0f, vec, &vec);
        dotZ = VECDotProduct(&dir, &vec);
        if (dotZ >= 0.0f) {
            if (dotX >= 0.0f) {
                lbl_1_bss_4D4[playerNo].rot.y += 20.0f;
            } else {
                lbl_1_bss_4D4[playerNo].rot.y -= 20.0f;
            }
            vec.x = vec.y = 0.0f;
            vec.z = 1.0f;
            fn_1_1B0AC(0.0f, lbl_1_bss_4D4[playerNo].rot.y, 0.0f, vec, &vec);
            dotZ = fn_1_1B16C(dir, vec);
            if (-20.0f < dotZ && dotZ < 20.0f) {
                lbl_1_bss_4D4[playerNo].rot.y = rotY;
                turnF = TRUE;
            }
        } else {
            if (dotX >= 0.0f) {
                lbl_1_bss_4D4[playerNo].rot.y += 20.0f;
            } else {
                lbl_1_bss_4D4[playerNo].rot.y -= 20.0f;
            }
        }
        if (turnF) {
            VECSubtract(&lbl_1_bss_4D4[playerNo].targetPos, &lbl_1_bss_4D4[playerNo].pos, &dir);
            dir.y = 0.0f;
            if (VECMag(&dir) > 7.0f) {
                fn_1_1AF5C(&dir, &dir);
                VECScale(&dir, &dir, 7.0f);
                lbl_1_bss_4D4[playerNo].pos.x = dir.x + lbl_1_bss_4D4[playerNo].pos.x;
                lbl_1_bss_4D4[playerNo].pos.y = 5.0f;
                lbl_1_bss_4D4[playerNo].pos.z = dir.z + lbl_1_bss_4D4[playerNo].pos.z;
            } else {
                lbl_1_bss_4D4[playerNo].pos = lbl_1_bss_4D4[playerNo].targetPos;
                lbl_1_bss_4D4[playerNo].pos.y = 5.0f;
            }
        }
    } else {
        fn_1_AB04(playerNo, 1);
        lbl_1_bss_4D4[playerNo].pos = lbl_1_bss_4D4[playerNo].targetPos;
        dir.x = 1.0f;
        dir.y = dir.z = 0.0f;
        vec.x = 1.0f;
        vec.y = 0.0f;
        vec.z = 0.0f;
        fn_1_1B0AC(0.0f, lbl_1_bss_4D4[playerNo].rot.y, 0.0f, vec, &vec);
        dotX = VECDotProduct(&dir, &vec);
        vec.x = vec.y = 0.0f;
        vec.z = 1.0f;
        fn_1_1B0AC(0.0f, lbl_1_bss_4D4[playerNo].rot.y, 0.0f, vec, &vec);
        dotZ = VECDotProduct(&dir, &vec);
        if (dotZ >= 0.0f) {
            if (dotX > 0.0f) {
                lbl_1_bss_4D4[playerNo].rot.y += 20.0f;
            } else if (dotX < 0.0f) {
                lbl_1_bss_4D4[playerNo].rot.y -= 20.0f;
            }
            vec.x = vec.y = 0.0f;
            vec.z = 1.0f;
            fn_1_1B0AC(0.0f, lbl_1_bss_4D4[playerNo].rot.y, 0.0f, vec, &vec);
            dotZ = fn_1_1B16C(dir, vec);
            if (-20.0f < dotZ && dotZ < 20.0f) {
                lbl_1_bss_4D4[playerNo].rot.y = 90.0f;
                result = TRUE;
            }
        } else {
            if (dotX >= 0.0f) {
                lbl_1_bss_4D4[playerNo].rot.y += 20.0f;
            } else {
                lbl_1_bss_4D4[playerNo].rot.y -= 20.0f;
            }
        }
    }
    Hu3DModelPosSetV(lbl_1_bss_4D4[playerNo].mdlId, &lbl_1_bss_4D4[playerNo].pos);
    Hu3DModelRotSetV(lbl_1_bss_4D4[playerNo].mdlId, &lbl_1_bss_4D4[playerNo].rot);
    return result;
}

#define MOTION_END_CHECK(no) \
    (CharMotionShiftIDGet(lbl_1_bss_4D4[no].charNo) < 0 \
        && Hu3DData[lbl_1_bss_4D4[no].mdlId].motWork.speed + CharMotionTimeGet(lbl_1_bss_4D4[no].charNo) \
            >= CharMotionMaxTimeGet(lbl_1_bss_4D4[no].charNo))

/* a won (winF above 0) or lost turn; -1 once done */
s16 fn_1_CA1C(s16 playerNo, s16 winF)
{
    s16 result = winF;

    if (winF < 0) {
        return -1;
    }
    if (winF > 0) {
        switch (lbl_1_bss_4D4[playerNo].mode) {
            case 0:
                lbl_1_bss_4D4[playerNo].mode = 2;
                break;
            case 2:
                if (lbl_1_bss_4D4[playerNo].motNo != 4) {
                    fn_1_AB04(playerNo, 4);
                    _CharFXPlay(lbl_1_bss_4D4[playerNo].charNo, 593, 0);
                    lbl_1_bss_4D4[playerNo].time = 0;
                    lbl_1_bss_4D4[playerNo].mode = 3;
                } else {
                    lbl_1_bss_4D4[playerNo].mode = 3;
                    lbl_1_bss_4D4[playerNo].time = 0;
                }
                break;
            case 3:
                if (lbl_1_bss_4D4[playerNo].motNo == 4 && MOTION_END_CHECK(playerNo)) {
                    CharModelAttrSet(lbl_1_bss_4D4[playerNo].charNo, HU3D_MOTATTR_PAUSE);
                }
                lbl_1_bss_4D4[playerNo].pos.x += 5.0f;
                lbl_1_bss_4D4[playerNo].pos.y += 15.0 * HuCos(3.6f * lbl_1_bss_4D4[playerNo].time);
                if (lbl_1_bss_4D4[playerNo].time >= 50) {
                    lbl_1_bss_4D4[playerNo].mode = 4;
                    lbl_1_bss_4D4[playerNo].time = 0;
                    lbl_1_bss_4D4[playerNo].pos.y = 0.0f;
                }
                lbl_1_bss_4D4[playerNo].time++;
                break;
            case 4:
                if (lbl_1_bss_4D4[playerNo].motNo == 4) {
                    fn_1_AB04(playerNo, 5);
                    fn_1_3840();
                    if (lbl_1_bss_4D4[playerNo].type == 0) {
                        omVibrate(playerNo, 20, 4, 4);
                    }
                } else if (lbl_1_bss_4D4[playerNo].motNo == 5) {
                    if (MOTION_END_CHECK(playerNo)) {
                        fn_1_AB04(playerNo, 1);
                        lbl_1_bss_4D4[playerNo].mode = 8;
                        lbl_1_bss_4D4[playerNo].time = 0;
                    }
                }
                break;
            case 8:
                if (CharMotionShiftIDGet(lbl_1_bss_4D4[playerNo].charNo) < 0) {
                    fn_1_AB04(playerNo, 2);
                    lbl_1_bss_4D4[playerNo].rot.y *= 0.8f;
                    if (-1.0f < lbl_1_bss_4D4[playerNo].rot.y && lbl_1_bss_4D4[playerNo].rot.y < 1.0) {
                        lbl_1_bss_4D4[playerNo].rot.y = 0.0f;
                        lbl_1_bss_4D4[playerNo].mode = 9;
                        lbl_1_bss_4D4[playerNo].time = 0;
                    }
                }
                break;
            case 9:
                fn_1_4548(1);
                lbl_1_bss_4D4[playerNo].rot.y = 0.0f;
                if (lbl_1_bss_4D4[playerNo].motNo != 9) {
                    fn_1_AB04(playerNo, 9);
                    _CharFXPlay(lbl_1_bss_4D4[playerNo].charNo, 579, 0);
                } else if (MOTION_END_CHECK(playerNo)) {
                    Hu3DModelAttrSet(lbl_1_bss_4D4[playerNo].mdlId, HU3D_MOTATTR_PAUSE);
                    result = -1;
                }
                break;
        }
    } else {
        switch (lbl_1_bss_4D4[playerNo].mode) {
            case 0:
                if (fn_1_394C()) {
                    lbl_1_bss_4D4[playerNo].mode = 2;
                    if (lbl_1_bss_4D4[playerNo].type == 0) {
                        omVibrate(playerNo, 20, 7, 3);
                    }
                }
                break;
            case 2:
                if (lbl_1_bss_4D4[playerNo].motNo != 11) {
                    fn_1_AB04(playerNo, 11);
                }
                lbl_1_bss_4D4[playerNo].mode = 3;
                lbl_1_bss_4D4[playerNo].time = 0;
                break;
            case 3:
                Hu3DMotionSpeedSet(lbl_1_bss_4D4[playerNo].mdlId, 2.0f);
                if (lbl_1_bss_4D4[playerNo].time >= 60) {
                    lbl_1_bss_4D4[playerNo].mode = 4;
                }
                lbl_1_bss_4D4[playerNo].time++;
                break;
            case 4:
                Hu3DMotionSpeedSet(lbl_1_bss_4D4[playerNo].mdlId, 1.0f);
                fn_1_AB04(playerNo, 1);
                lbl_1_bss_4D4[playerNo].mode = 8;
                lbl_1_bss_4D4[playerNo].time = 0;
                break;
            case 8:
                if (CharMotionShiftIDGet(lbl_1_bss_4D4[playerNo].charNo) < 0) {
                    fn_1_AB04(playerNo, 2);
                    lbl_1_bss_4D4[playerNo].rot.y *= 0.8f;
                    if (-1.0f < lbl_1_bss_4D4[playerNo].rot.y && lbl_1_bss_4D4[playerNo].rot.y < 1.0) {
                        lbl_1_bss_4D4[playerNo].rot.y = 0.0f;
                        lbl_1_bss_4D4[playerNo].mode = 9;
                        lbl_1_bss_4D4[playerNo].time = 0;
                    }
                }
                break;
            case 9:
                lbl_1_bss_4D4[playerNo].rot.y = 0.0f;
                if (lbl_1_bss_4D4[playerNo].motNo != 10) {
                    fn_1_AB04(playerNo, 10);
                } else if (MOTION_END_CHECK(playerNo)) {
                    Hu3DModelAttrSet(lbl_1_bss_4D4[playerNo].mdlId, HU3D_MOTATTR_PAUSE);
                    result = -1;
                }
                break;
        }
    }
    Hu3DModelPosSetV(lbl_1_bss_4D4[playerNo].mdlId, &lbl_1_bss_4D4[playerNo].pos);
    Hu3DModelRotSetV(lbl_1_bss_4D4[playerNo].mdlId, &lbl_1_bss_4D4[playerNo].rot);
    return result;
}

s16 fn_1_E770(s16 playerNo, s16 winF)
{
    s16 result = winF;

    if (winF < 0) {
        return -1;
    }
    switch (lbl_1_bss_4D4[playerNo].mode) {
        case 2:
            if (lbl_1_bss_4D4[playerNo].motNo != 10) {
                fn_1_AB04(playerNo, 10);
            }
            lbl_1_bss_4D4[playerNo].mode = 3;
            lbl_1_bss_4D4[playerNo].time = 0;
            break;
        case 3:
            if (MOTION_END_CHECK(playerNo)) {
                Hu3DModelAttrSet(lbl_1_bss_4D4[playerNo].mdlId, HU3D_MOTATTR_PAUSE);
                lbl_1_bss_4D4[playerNo].mode = 4;
                lbl_1_bss_4D4[playerNo].time = 0;
            }
            break;
        case 4:
            lbl_1_bss_4D4[playerNo].time++;
            if (lbl_1_bss_4D4[playerNo].time >= 25) {
                fn_1_AB04(playerNo, 1);
                lbl_1_bss_4D4[playerNo].mode = 0;
                lbl_1_bss_4D4[playerNo].time = 0;
                result = -1;
            }
            break;
        case 0:
        default:
            lbl_1_bss_4D4[playerNo].mode = 2;
            break;
    }
    Hu3DModelPosSetV(lbl_1_bss_4D4[playerNo].mdlId, &lbl_1_bss_4D4[playerNo].pos);
    Hu3DModelRotSetV(lbl_1_bss_4D4[playerNo].mdlId, &lbl_1_bss_4D4[playerNo].rot);
    return result;
}

/* turns to the right; TRUE while turning */
s16 fn_1_EE48(s16 playerNo)
{
    s16 result = FALSE;

    switch (lbl_1_bss_4D4[playerNo].mode) {
        case 0:
            result = FALSE;
            break;
        case 2:
        case 3:
        case 4:
        case 8:
        case 9:
            lbl_1_bss_4D4[playerNo].time = 0;
            Hu3DModelAttrReset(lbl_1_bss_4D4[playerNo].mdlId, HU3D_MOTATTR_PAUSE);
            fn_1_AB04(playerNo, 2);
            lbl_1_bss_4D4[playerNo].mode = 10;
            lbl_1_bss_4D4[playerNo].rot.y = 0.0f;
            result = TRUE;
            break;
        case 10:
            result = TRUE;
            lbl_1_bss_4D4[playerNo].rot.y += 3.0f;
            if (lbl_1_bss_4D4[playerNo].rot.y > 87.0f) {
                lbl_1_bss_4D4[playerNo].rot.y = 90.0f;
                fn_1_AB04(playerNo, 1);
                lbl_1_bss_4D4[playerNo].mode = 0;
                lbl_1_bss_4D4[playerNo].time = 0;
                result = FALSE;
            }
            break;
    }
    Hu3DModelPosSetV(lbl_1_bss_4D4[playerNo].mdlId, &lbl_1_bss_4D4[playerNo].pos);
    Hu3DModelRotSetV(lbl_1_bss_4D4[playerNo].mdlId, &lbl_1_bss_4D4[playerNo].rot);
    return result;
}

/* the places of the winners' and the losers' rows */
void fn_1_F464(void)
{
    HuVecF pos;
    s16 charNo[4];
    s16 order[4];
    s16 unused = 1;
    s16 i;
    s16 j;
    s16 winNum;
    s16 loseNum;
    s16 temp;

    winNum = 0;
    loseNum = 0;
    for (i = 0; i < 4; i++) {
        charNo[i] = fn_1_BAEC(i);
        if (charNo[i] >= 0) {
            winNum++;
        } else {
            loseNum++;
        }
        order[i] = i;
    }
    for (i = 0; i < 4; i++) {
        for (j = i + 1; j < 4; j++) {
            if (lbl_1_bss_4D4[order[i]].pos.z < lbl_1_bss_4D4[order[j]].pos.z) {
                temp = order[i];
                order[i] = order[j];
                order[j] = temp;
            }
        }
    }
    fn_1_3B78(&pos);
    for (i = 0, j = 0; i < 4; i++) {
        lbl_1_bss_4D4[order[i]].targetPos.x = 0.0f;
        lbl_1_bss_4D4[order[i]].targetPos.y = 0.0f;
        lbl_1_bss_4D4[order[i]].targetPos.z = lbl_1_data_4E8[0];
        if (charNo[order[i]] >= 0) {
            if (winNum == 1) {
                lbl_1_bss_4D4[order[i]].targetPos.x = pos.x;
            } else if (winNum == 2) {
                if (j == 0) {
                    lbl_1_bss_4D4[order[i]].targetPos.x = pos.x - 100.0f;
                } else {
                    lbl_1_bss_4D4[order[i]].targetPos.x = pos.x + 100.0f;
                }
            } else if (winNum == 3) {
                if (j == 0) {
                    lbl_1_bss_4D4[order[i]].targetPos.x = pos.x - 150.0f;
                } else if (j == 1) {
                    lbl_1_bss_4D4[order[i]].targetPos.x = pos.x;
                } else {
                    lbl_1_bss_4D4[order[i]].targetPos.x = pos.x + 150.0f;
                }
            }
            j++;
        }
    }
    for (i = 0, j = 0; i < 4; i++) {
        if (charNo[i] < 0) {
            lbl_1_bss_4D4[i].targetPos.y = 0.0f;
            lbl_1_bss_4D4[i].targetPos.z = lbl_1_data_4E8[1];
            if (loseNum == 1) {
                lbl_1_bss_4D4[i].targetPos.x = pos.x;
            } else if (loseNum == 2) {
                if (j == 0) {
                    lbl_1_bss_4D4[i].targetPos.x = pos.x - 50.0f;
                } else {
                    lbl_1_bss_4D4[i].targetPos.x = pos.x + 50.0f;
                }
            } else if (loseNum == 3) {
                if (j == 0) {
                    lbl_1_bss_4D4[i].targetPos.x = pos.x - 100.0f;
                } else if (j == 1) {
                    lbl_1_bss_4D4[i].targetPos.x = pos.x;
                } else {
                    lbl_1_bss_4D4[i].targetPos.x = pos.x + 100.0f;
                }
            }
            j++;
        }
    }
}

/* runs to targetPos, then turns to the front; TRUE once done */
s16 fn_1_FA3C(s16 playerNo)
{
    HuVecF dir;
    HuVecF vec;
    float dotZ;
    float dotX;
    float rotY;
    s16 turnF;
    s16 result;

    result = FALSE;
    turnF = FALSE;
    VECSubtract(&lbl_1_bss_4D4[playerNo].targetPos, &lbl_1_bss_4D4[playerNo].pos, &dir);
    dir.y = 0.0f;
    if (VECMag(&dir) > 150.0f) {
        fn_1_AB04(playerNo, 2);
        fn_1_1AF5C(&dir, &dir);
        turnF = FALSE;
        rotY = lbl_1_bss_4D4[playerNo].rot.y;
        vec.x = 1.0f;
        vec.y = 0.0f;
        vec.z = 0.0f;
        fn_1_1B0AC(0.0f, lbl_1_bss_4D4[playerNo].rot.y, 0.0f, vec, &vec);
        dotX = VECDotProduct(&dir, &vec);
        vec.x = vec.y = 0.0f;
        vec.z = 1.0f;
        fn_1_1B0AC(0.0f, lbl_1_bss_4D4[playerNo].rot.y, 0.0f, vec, &vec);
        dotZ = VECDotProduct(&dir, &vec);
        if (dotZ >= 0.0f) {
            if (dotX >= 0.0f) {
                lbl_1_bss_4D4[playerNo].rot.y += 20.0f;
            } else {
                lbl_1_bss_4D4[playerNo].rot.y -= 20.0f;
            }
            vec.x = vec.y = 0.0f;
            vec.z = 1.0f;
            fn_1_1B0AC(0.0f, lbl_1_bss_4D4[playerNo].rot.y, 0.0f, vec, &vec);
            dotZ = fn_1_1B16C(dir, vec);
            if (-20.0f < dotZ && dotZ < 20.0f) {
                lbl_1_bss_4D4[playerNo].rot.y = rotY;
                turnF = TRUE;
            }
        } else {
            if (dotX >= 0.0f) {
                lbl_1_bss_4D4[playerNo].rot.y += 20.0f;
            } else {
                lbl_1_bss_4D4[playerNo].rot.y -= 20.0f;
            }
        }
        if (turnF) {
            VECSubtract(&lbl_1_bss_4D4[playerNo].targetPos, &lbl_1_bss_4D4[playerNo].pos, &dir);
            dir.y = 0.0f;
            if (VECMag(&dir) > 7.0f) {
                fn_1_1AF5C(&dir, &dir);
                VECScale(&dir, &dir, 7.0f);
                lbl_1_bss_4D4[playerNo].pos.x = dir.x + lbl_1_bss_4D4[playerNo].pos.x;
                lbl_1_bss_4D4[playerNo].pos.y = 5.0f;
                lbl_1_bss_4D4[playerNo].pos.z = dir.z + lbl_1_bss_4D4[playerNo].pos.z;
            } else {
                lbl_1_bss_4D4[playerNo].pos = lbl_1_bss_4D4[playerNo].targetPos;
                lbl_1_bss_4D4[playerNo].pos.y = 5.0f;
            }
        }
    } else {
        fn_1_AB04(playerNo, 1);
        lbl_1_bss_4D4[playerNo].pos = lbl_1_bss_4D4[playerNo].targetPos;
        dir.x = 0.0f;
        dir.y = 0.0f;
        dir.z = 1.0f;
        vec.x = 1.0f;
        vec.y = 0.0f;
        vec.z = 0.0f;
        fn_1_1B0AC(0.0f, lbl_1_bss_4D4[playerNo].rot.y, 0.0f, vec, &vec);
        dotX = VECDotProduct(&dir, &vec);
        vec.x = vec.y = 0.0f;
        vec.z = 1.0f;
        fn_1_1B0AC(0.0f, lbl_1_bss_4D4[playerNo].rot.y, 0.0f, vec, &vec);
        dotZ = VECDotProduct(&dir, &vec);
        if (dotZ >= 0.0f) {
            if (dotX > 0.0f) {
                lbl_1_bss_4D4[playerNo].rot.y += 20.0f;
            } else if (dotX < 0.0f) {
                lbl_1_bss_4D4[playerNo].rot.y -= 20.0f;
            }
            vec.x = vec.y = 0.0f;
            vec.z = 1.0f;
            fn_1_1B0AC(0.0f, lbl_1_bss_4D4[playerNo].rot.y, 0.0f, vec, &vec);
            dotZ = fn_1_1B16C(dir, vec);
            if (-20.0f < dotZ && dotZ < 20.0f) {
                lbl_1_bss_4D4[playerNo].rot.y = 0.0f;
                result = TRUE;
            }
        } else {
            if (dotX >= 0.0f) {
                lbl_1_bss_4D4[playerNo].rot.y += 20.0f;
            } else {
                lbl_1_bss_4D4[playerNo].rot.y -= 20.0f;
            }
        }
    }
    Hu3DModelPosSetV(lbl_1_bss_4D4[playerNo].mdlId, &lbl_1_bss_4D4[playerNo].pos);
    Hu3DModelRotSetV(lbl_1_bss_4D4[playerNo].mdlId, &lbl_1_bss_4D4[playerNo].rot);
    return result;
}

s16 lbl_1_data_628[4] = { 0, 0, 0, 0 };

/* the losers fall; TRUE once every player is done */
s16 fn_1_107F0(void)
{
    HuVecF pos;
    s16 i;

    for (i = 0; i < 4; i++) {
        if (lbl_1_data_628[i] == 0) {
            if (fn_1_BAEC(i) >= 0) {
                lbl_1_data_628[i] = 1;
                continue;
            }
            switch (lbl_1_bss_4D4[i].mode) {
                case 5:
                    if (lbl_1_bss_4D4[i].motNo != 12) {
                        fn_1_AB04(i, 12);
                    }
                    lbl_1_bss_4D4[i].mode = 6;
                    lbl_1_bss_4D4[i].time = 0;
                    if (lbl_1_bss_4D4[i].type == 0) {
                        omVibrate(i, 50, 20, 0);
                    }
                    break;
                case 6:
                    lbl_1_bss_4D4[i].time++;
                    fn_1_3B78(&pos);
                    pos.x *= 0.5f;
                    if (lbl_1_bss_4D4[i].pos.x < pos.x) {
                        lbl_1_bss_4D4[i].pos.x += 2.0f;
                    } else if (lbl_1_bss_4D4[i].pos.x > pos.x) {
                        lbl_1_bss_4D4[i].pos.x -= 2.0f;
                    }
                    lbl_1_bss_4D4[i].pos.y -= 10.0f;
                    if (lbl_1_bss_4D4[i].time >= 90) {
                        lbl_1_bss_4D4[i].mode = 7;
                        lbl_1_bss_4D4[i].time = 0;
                    }
                    break;
                case 7:
                    fn_1_AB04(i, 1);
                    lbl_1_bss_4D4[i].mode = 0;
                    lbl_1_bss_4D4[i].time = 0;
                    lbl_1_data_628[i] = 1;
                    break;
                default:
                    lbl_1_bss_4D4[i].mode = 5;
                    break;
            }
            Hu3DModelPosSetV(lbl_1_bss_4D4[i].mdlId, &lbl_1_bss_4D4[i].pos);
            Hu3DModelRotSetV(lbl_1_bss_4D4[i].mdlId, &lbl_1_bss_4D4[i].rot);
        }
    }
    if (lbl_1_data_628[0] && lbl_1_data_628[1] && lbl_1_data_628[2] && lbl_1_data_628[3]) {
        return TRUE;
    }
    return FALSE;
}

/* drops to the ground; TRUE while falling */
s16 fn_1_11020(s16 playerNo)
{
    HuVecF vec;
    s16 result = FALSE;

    switch (lbl_1_bss_4D4[playerNo].mode) {
        case 11:
            Hu3DModelRotGet(lbl_1_bss_4D4[playerNo].mdlId, &vec);
            lbl_1_bss_4D4[playerNo].rot = vec;
            Hu3DModelPosGet(lbl_1_bss_4D4[playerNo].mdlId, &vec);
            lbl_1_bss_4D4[playerNo].pos = vec;
            fn_1_AB04(playerNo, 6);
            lbl_1_bss_4D4[playerNo].time = 0;
            lbl_1_bss_4D4[playerNo].mode = 12;
            result = TRUE;
            break;
        case 12:
            if (CharMotionShiftIDGet(lbl_1_bss_4D4[playerNo].charNo) < 0) {
                Hu3DModelAttrSet(lbl_1_bss_4D4[playerNo].mdlId, HU3D_MOTATTR_PAUSE);
                lbl_1_bss_4D4[playerNo].time++;
                lbl_1_bss_4D4[playerNo].pos.y -= lbl_1_bss_4D4[playerNo].time;
                if (lbl_1_bss_4D4[playerNo].pos.y <= 0.0f) {
                    lbl_1_bss_4D4[playerNo].pos.y = 0.0f;
                    Hu3DModelAttrReset(lbl_1_bss_4D4[playerNo].mdlId, HU3D_MOTATTR_PAUSE);
                    lbl_1_bss_4D4[playerNo].mode = 13;
                }
            }
            result = TRUE;
            break;
        case 13:
            result = TRUE;
            if (lbl_1_bss_4D4[playerNo].motNo != 1) {
                if (MOTION_END_CHECK(playerNo)) {
                    fn_1_AB04(playerNo, 1);
                    lbl_1_bss_4D4[playerNo].time = 0;
                }
            } else if (CharMotionShiftIDGet(lbl_1_bss_4D4[playerNo].charNo) < 0) {
                lbl_1_bss_4D4[playerNo].mode = 0;
                lbl_1_bss_4D4[playerNo].time = 0;
                result = FALSE;
            }
            break;
        default:
            lbl_1_bss_4D4[playerNo].mode = 0;
            result = FALSE;
            break;
    }
    Hu3DModelPosSetV(lbl_1_bss_4D4[playerNo].mdlId, &lbl_1_bss_4D4[playerNo].pos);
    Hu3DModelRotSetV(lbl_1_bss_4D4[playerNo].mdlId, &lbl_1_bss_4D4[playerNo].rot);
    return result;
}

s16 lbl_1_data_630[4] = { 0, 0, 0, 0 }; /* frames until a computer player jumps */
s16 lbl_1_data_638[4] = { 0, 0, 0, 0 }; /* the player has hit its block */

/* a jump at the block on button A: 1 on the hit, -1 before and after it, 0 once done */
s16 fn_1_11898(s16 playerNo)
{
    HuVecF pos;
    float height;
    u16 btn; /* never set for a computer player before its jump */
    s16 result = 0;

    if (lbl_1_bss_4D4[playerNo].type != 0) {
        if (lbl_1_data_630[playerNo] == 0) {
            lbl_1_data_630[playerNo] = frandmod(60) + 25;
        }
        lbl_1_data_630[playerNo]--;
        if (lbl_1_data_630[playerNo] < 0) {
            lbl_1_data_630[playerNo] = -1;
        }
        if (lbl_1_data_630[playerNo] == 0) {
            btn = PAD_BUTTON_A;
            lbl_1_data_630[playerNo] = -1;
        }
    } else {
        btn = HuPadBtnDown[lbl_1_bss_4D4[playerNo].padNo];
    }
    switch (lbl_1_bss_4D4[playerNo].mode) {
        case 2:
            if (lbl_1_bss_4D4[playerNo].motNo != 4) {
                fn_1_AB04(playerNo, 4);
            }
            lbl_1_bss_4D4[playerNo].mode = 3;
            lbl_1_bss_4D4[playerNo].time = 0;
            lbl_1_bss_4D4[playerNo].vel.y = 20.0f;
            result = -1;
            break;
        case 3:
            if (lbl_1_bss_4D4[playerNo].motNo == 4 && MOTION_END_CHECK(playerNo)) {
                CharModelAttrSet(lbl_1_bss_4D4[playerNo].charNo, HU3D_MOTATTR_PAUSE);
            }
            lbl_1_bss_4D4[playerNo].vel.y -= 0.5f;
            lbl_1_bss_4D4[playerNo].pos.y += lbl_1_bss_4D4[playerNo].vel.y;
            if (lbl_1_bss_4D4[playerNo].pos.y <= 0.0f) {
                lbl_1_bss_4D4[playerNo].mode = 4;
                lbl_1_bss_4D4[playerNo].time = 0;
                lbl_1_bss_4D4[playerNo].pos.y = 0.0f;
                lbl_1_bss_4D4[playerNo].vel.y = 0.0f;
            }
            fn_1_72E4(playerNo, &pos, &height);
            height = pos.y - height;
            pos.y = lbl_1_bss_4D4[playerNo].pos.y + lbl_1_bss_4D4[playerNo].height;
            if (pos.y >= height && lbl_1_data_638[playerNo] == 0) {
                lbl_1_bss_4D4[playerNo].vel.y = 0.0f;
                lbl_1_data_638[playerNo] = 1;
                result = 1;
            } else {
                result = -1;
            }
            break;
        case 4:
            result = -1;
            if (lbl_1_bss_4D4[playerNo].motNo == 4) {
                fn_1_AB04(playerNo, 5);
            } else if (lbl_1_bss_4D4[playerNo].motNo == 5) {
                if (MOTION_END_CHECK(playerNo)) {
                    fn_1_AB04(playerNo, 1);
                }
            } else {
                result = 0;
            }
            break;
        case 0:
        default:
            if (btn & PAD_BUTTON_A) {
                lbl_1_bss_4D4[playerNo].mode = 2;
            }
            result = -1;
            break;
    }
    Hu3DModelPosSetV(lbl_1_bss_4D4[playerNo].mdlId, &lbl_1_bss_4D4[playerNo].pos);
    Hu3DModelRotSetV(lbl_1_bss_4D4[playerNo].mdlId, &lbl_1_bss_4D4[playerNo].rot);
    return result;
}

void fn_1_124FC(void)
{
    s16 i;

    for (i = 0; i < 4; i++) {
        lbl_1_bss_4D4[i].mode = 0;
    }
}

void fn_1_12544(s16 grpId, s16 no, float *x, float *y)
{
    HUSPRITE *sp = &HuSprData[HuSprGrpData[grpId].sprId[no]];

    *x = sp->pos.x;
    *y = sp->pos.y;
}

s32 lbl_1_data_640[16] = {
    DATANUM(DATA_mgmbattle, 14), DATANUM(DATA_mgmbattle, 15), DATANUM(DATA_mgmbattle, 16), DATANUM(DATA_mgmbattle, 17),
    DATANUM(DATA_mgmbattle, 18), DATANUM(DATA_mgmbattle, 19), DATANUM(DATA_mgmbattle, 20), DATANUM(DATA_mgmbattle, 21),
    DATANUM(DATA_mgmbattle, 22), DATANUM(DATA_mgmbattle, 23), DATANUM(DATA_mgmbattle, 24), DATANUM(DATA_mgmbattle, 25),
    DATANUM(DATA_mgmbattle, 26), DATANUM(DATA_mgmbattle, 29), DATANUM(DATA_mgmbattle, 32), DATANUM(DATA_mgmbattle, 35),
};
/* the last sprites but one for 3, 5 and 7 games */
s32 lbl_1_data_680[3][3] = {
    { DATANUM(DATA_mgmbattle, 26), DATANUM(DATA_mgmbattle, 27), DATANUM(DATA_mgmbattle, 28) },
    { DATANUM(DATA_mgmbattle, 29), DATANUM(DATA_mgmbattle, 30), DATANUM(DATA_mgmbattle, 31) },
    { DATANUM(DATA_mgmbattle, 32), DATANUM(DATA_mgmbattle, 33), DATANUM(DATA_mgmbattle, 34) },
};
s32 lbl_1_data_6A4 = DATANUM(DATA_mgmbattle, 37);
HuVecF lbl_1_data_6A8 = { 288.0f, 122.0f, 0.0f };
HuVecF lbl_1_data_6B4 = { 288.0f, 122.0f, 0.0f };
HuVecF lbl_1_data_6C0 = { 0.0f, -105.0f, 0.0f };
HuVecF lbl_1_data_6CC = { 0.0f, 0.0f, 0.0f };
HuVecF lbl_1_data_6D8 = { 288.0f, 165.0f, 0.0f };
HuVecF lbl_1_data_6E4[3][4] = {
    { { 200.0f, 90.0f, 0.0f }, { 200.0f, 125.0f, 0.0f }, { 200.0f, 160.0f, 0.0f }, { 200.0f, 195.0f, 0.0f } },
    { { 165.0f, 90.0f, 0.0f }, { 165.0f, 125.0f, 0.0f }, { 165.0f, 160.0f, 0.0f }, { 165.0f, 195.0f, 0.0f } },
    { { 130.0f, 90.0f, 0.0f }, { 130.0f, 125.0f, 0.0f }, { 130.0f, 160.0f, 0.0f }, { 130.0f, 195.0f, 0.0f } },
};
HuVecF lbl_1_data_774[2][4] = {
    { { -200.0f, 325.0f, 1000.0f }, { -10.0f, 325.0f, 1000.0f }, { 90.0f, 325.0f, 1000.0f }, { 190.0f, 325.0f, 1000.0f } },
    { { -200.0f, 325.0f, 1000.0f }, { -90.0f, 325.0f, 1000.0f }, { 90.0f, 325.0f, 1000.0f }, { 200.0f, 325.0f, 1000.0f } },
};
HuVecF lbl_1_data_7D4[2][4] = {
    { { -197.0f, 400.0f, 1010.0f }, { -10.0f, 400.0f, 1010.0f }, { 90.0f, 400.0f, 1010.0f }, { 190.0f, 400.0f, 1010.0f } },
    { { -197.0f, 400.0f, 1010.0f }, { -90.0f, 400.0f, 1010.0f }, { 90.0f, 400.0f, 1010.0f }, { 197.0f, 400.0f, 1010.0f } },
};
HuVecF lbl_1_data_834[2] = {
    { 210.0f, 257.0f, 0.0f },
    { 287.0f, 255.0f, 0.0f },
};
HuVecF lbl_1_data_84C[2][4] = {
    { { 137.0f, 205.0f, 0.0f }, { 280.0f, 205.0f, 0.0f }, { 357.0f, 205.0f, 0.0f }, { 433.0f, 205.0f, 0.0f } },
    { { 137.0f, 205.0f, 0.0f }, { 218.0f, 205.0f, 0.0f }, { 357.0f, 205.0f, 0.0f }, { 438.0f, 205.0f, 0.0f } },
};

/* the sprites and the players' panels */
void fn_1_125A0(void)
{
    HuVecF ofs;
    float baseX;
    float x;
    float y;
    s16 i;
    s16 j;
    ANIMDATA *anim;

    if (MgGameNo == 5) {
        lbl_1_data_640[12] = lbl_1_data_680[0][1];
        lbl_1_data_640[13] = lbl_1_data_680[1][1];
        lbl_1_data_640[14] = lbl_1_data_680[2][1];
    }
    if (MgGameNo == 7) {
        lbl_1_data_640[12] = lbl_1_data_680[0][2];
        lbl_1_data_640[13] = lbl_1_data_680[1][2];
        lbl_1_data_640[14] = lbl_1_data_680[2][2];
    }
    for (i = 0; i < 16; i++) {
        lbl_1_bss_494[i] = HuSprAnimDataRead(lbl_1_data_640[i]);
    }
    lbl_1_bss_492 = HuSprGrpCreate(6);
    lbl_1_bss_486[0] = HuSprCreate(lbl_1_bss_494[5], 2, 0);
    HuSprGrpMemberSet(lbl_1_bss_492, 0, lbl_1_bss_486[0]);
    HuSprPosSet(lbl_1_bss_492, 0, 0.0f, 0.0f);
    lbl_1_bss_486[1] = HuSprCreate(lbl_1_bss_494[6], 2, 0);
    HuSprGrpMemberSet(lbl_1_bss_492, 1, lbl_1_bss_486[1]);
    HuSprPosSet(lbl_1_bss_492, 1, 0.0f, 0.0f);
    lbl_1_bss_486[2] = HuSprCreate(lbl_1_bss_494[7], 2, 0);
    HuSprGrpMemberSet(lbl_1_bss_492, 2, lbl_1_bss_486[2]);
    HuSprPosSet(lbl_1_bss_492, 2, 0.0f, 0.0f);
    lbl_1_bss_486[3] = HuSprCreate(lbl_1_bss_494[0], 1, 0);
    HuSprGrpMemberSet(lbl_1_bss_492, 3, lbl_1_bss_486[3]);
    HuSprPosSet(lbl_1_bss_492, 3, 0.0f, 0.0f);
    lbl_1_bss_486[4] = HuSprCreate(lbl_1_bss_494[3], 0, 0);
    HuSprGrpMemberSet(lbl_1_bss_492, 4, lbl_1_bss_486[4]);
    HuSprPosSet(lbl_1_bss_492, 4, -116.0f, 0.0f);
    lbl_1_bss_486[5] = HuSprCreate(lbl_1_bss_494[4], 0, 0);
    HuSprGrpMemberSet(lbl_1_bss_492, 5, lbl_1_bss_486[5]);
    HuSprPosSet(lbl_1_bss_492, 5, 116.0f, 0.0f);
    HuSprGrpPosSet(lbl_1_bss_492, lbl_1_data_6A8.x, lbl_1_data_6A8.y);
    HuSprGrpScaleSet(lbl_1_bss_492, 0.0f, 0.0f);

    lbl_1_bss_484 = HuSprGrpCreate(6);
    lbl_1_bss_478[0] = HuSprCreate(lbl_1_bss_494[8], 2, 0);
    HuSprGrpMemberSet(lbl_1_bss_484, 0, lbl_1_bss_478[0]);
    HuSprPosSet(lbl_1_bss_484, 0, 0.0f, 0.0f);
    lbl_1_bss_478[1] = HuSprCreate(lbl_1_bss_494[9], 2, 0);
    HuSprGrpMemberSet(lbl_1_bss_484, 1, lbl_1_bss_478[1]);
    HuSprPosSet(lbl_1_bss_484, 1, 0.0f, 0.0f);
    lbl_1_bss_478[2] = HuSprCreate(lbl_1_bss_494[10], 2, 0);
    HuSprGrpMemberSet(lbl_1_bss_484, 2, lbl_1_bss_478[2]);
    HuSprPosSet(lbl_1_bss_484, 2, 0.0f, 0.0f);
    lbl_1_bss_478[3] = HuSprCreate(lbl_1_bss_494[0], 1, 0);
    HuSprGrpMemberSet(lbl_1_bss_484, 3, lbl_1_bss_478[3]);
    HuSprPosSet(lbl_1_bss_484, 3, 0.0f, 0.0f);
    lbl_1_bss_478[4] = HuSprCreate(lbl_1_bss_494[3], 0, 0);
    HuSprGrpMemberSet(lbl_1_bss_484, 4, lbl_1_bss_478[4]);
    HuSprPosSet(lbl_1_bss_484, 4, -116.0f, 0.0f);
    lbl_1_bss_478[5] = HuSprCreate(lbl_1_bss_494[4], 0, 0);
    HuSprGrpMemberSet(lbl_1_bss_484, 5, lbl_1_bss_478[5]);
    HuSprPosSet(lbl_1_bss_484, 5, 116.0f, 0.0f);
    HuSprGrpPosSet(lbl_1_bss_484, lbl_1_data_6B4.x, lbl_1_data_6B4.y);
    HuSprGrpScaleSet(lbl_1_bss_484, 0.0f, 0.0f);

    lbl_1_bss_476 = HuSprGrpCreate(3);
    lbl_1_bss_470[0] = HuSprCreate(lbl_1_bss_494[2], 5000, 0);
    HuSprGrpMemberSet(lbl_1_bss_476, 0, lbl_1_bss_470[0]);
    HuSprPosSet(lbl_1_bss_476, 0, 0.0f, 0.0f);
    lbl_1_bss_470[1] = HuSprCreate(lbl_1_bss_494[3], 4500, 0);
    HuSprGrpMemberSet(lbl_1_bss_476, 1, lbl_1_bss_470[1]);
    HuSprPosSet(lbl_1_bss_476, 1, -218.0f, 0.0f);
    lbl_1_bss_470[2] = HuSprCreate(lbl_1_bss_494[4], 4500, 0);
    HuSprGrpMemberSet(lbl_1_bss_476, 2, lbl_1_bss_470[2]);
    HuSprPosSet(lbl_1_bss_476, 2, 218.0f, 0.0f);
    HuSprGrpPosSet(lbl_1_bss_476, 288.0f, 240.0f);
    HuSprGrpScaleSet(lbl_1_bss_476, 0.0f, 0.0f);

    lbl_1_bss_43A = HuSprGrpCreate(4);
    for (i = 0; i < 4; i++) {
        lbl_1_bss_468[i] = Hu3DModelCreateData(DATANUM(DATA_mgmbattle, 36));
        Hu3DModelCameraSet(lbl_1_bss_468[i], 1);
        Hu3DModelLayerSet(lbl_1_bss_468[i], 5);
        anim = HuSprAnimDataRead(lbl_1_data_6A4 + lbl_1_bss_4D4[i].charNo);
        lbl_1_bss_448[i][0] = Hu3DAnimCreate(anim, lbl_1_bss_468[i], "ys77120");
        lbl_1_bss_448[i][1] = Hu3DAnimCreate(anim, lbl_1_bss_468[i], "ys77121");
        lbl_1_bss_448[i][2] = Hu3DAnimCreate(anim, lbl_1_bss_468[i], "ys77060");
        lbl_1_bss_448[i][3] = Hu3DAnimCreate(anim, lbl_1_bss_468[i], "ys77061");
        Hu3DAnimBankSet(lbl_1_bss_448[i][0], 0);
        Hu3DAnimBankSet(lbl_1_bss_448[i][1], 0);
        Hu3DAnimBankSet(lbl_1_bss_448[i][2], 0);
        Hu3DAnimBankSet(lbl_1_bss_448[i][3], 0);
        Hu3DModelAmbSet(lbl_1_bss_468[i], 2.0f, 2.0f, 2.0f);
        Hu3DModelAttrSet(lbl_1_bss_468[i], HU3D_ATTR_DISPOFF);
        Hu3DModelPosSetV(lbl_1_bss_468[i], &lbl_1_data_774[0][i]);
        lbl_1_bss_43C[i] = Hu3DModelCreateData(DATANUM(DATA_mgmbattle, 49));
        Hu3DModelCameraSet(lbl_1_bss_43C[i], 1);
        Hu3DModelLayerSet(lbl_1_bss_43C[i], 5);
        Hu3DModelAmbSet(lbl_1_bss_43C[i], 2.0f, 2.0f, 2.0f);
        Hu3DModelAttrSet(lbl_1_bss_43C[i], HU3D_ATTR_DISPOFF);
        Hu3DModelPosSetV(lbl_1_bss_43C[i], &lbl_1_data_7D4[0][i]);
        Hu3DAnimCreate(HuSprAnimDataRead(DATANUM(DATA_mgmbattle, 50)), lbl_1_bss_43C[i], "icon");
        anim = HuSprAnimDataRead(DATANUM(DATA_mgmbattle, 51));
        lbl_1_bss_432[i] = HuSprCreate(anim, 2, i);
        HuSprGrpMemberSet(lbl_1_bss_43A, i, lbl_1_bss_432[i]);
        HuSprPosSet(lbl_1_bss_43A, i, lbl_1_data_84C[0][i].x, 0.0f);
    }
    HuSprGrpPosSet(lbl_1_bss_43A, 0.0f, lbl_1_data_84C[0][0].y);
    HuSprGrpScaleSet(lbl_1_bss_43A, 0.0f, 0.0f);

    lbl_1_bss_446 = HuSprGrpCreate(1);
    anim = HuSprAnimDataRead(DATANUM(DATA_mgmbattle, 48));
    lbl_1_bss_444 = HuSprCreate(anim, 0, 0);
    HuSprGrpMemberSet(lbl_1_bss_446, 0, lbl_1_bss_444);
    HuSprPosSet(lbl_1_bss_446, 0, lbl_1_data_834[0].x, 0.0f);
    HuSprScaleSet(lbl_1_bss_446, 0, 0.5f, 0.5f);
    HuSprGrpPosSet(lbl_1_bss_446, 0.0f, lbl_1_data_834[0].y);
    HuSprGrpScaleSet(lbl_1_bss_446, 0.0f, 0.0f);
    HuSprExecLayerSet(64, 4);
    HuSprGrpDrawNoSet(lbl_1_bss_476, 64);

    lbl_1_bss_42A[0] = HuSprGrpCreate(32);
    lbl_1_bss_3EA[0] = HuSprCreate(lbl_1_bss_494[11], 100, 0);
    HuSprGrpMemberSet(lbl_1_bss_42A[0], 0, lbl_1_bss_3EA[0]);
    HuSprPosSet(lbl_1_bss_42A[0], 0, lbl_1_data_6C0.x, lbl_1_data_6C0.y);
    lbl_1_bss_3EA[1] = HuSprCreate(lbl_1_bss_494[12], 100, 0);
    HuSprGrpMemberSet(lbl_1_bss_42A[0], 1, lbl_1_bss_3EA[1]);
    HuSprPosSet(lbl_1_bss_42A[0], 1, lbl_1_data_6CC.x, lbl_1_data_6CC.y);
    lbl_1_bss_3EA[2] = HuSprCreate(lbl_1_bss_494[13], 100, 0);
    HuSprGrpMemberSet(lbl_1_bss_42A[0], 2, lbl_1_bss_3EA[2]);
    HuSprPosSet(lbl_1_bss_42A[0], 2, lbl_1_data_6CC.x, lbl_1_data_6CC.y);
    lbl_1_bss_3EA[3] = HuSprCreate(lbl_1_bss_494[14], 100, 0);
    HuSprGrpMemberSet(lbl_1_bss_42A[0], 3, lbl_1_bss_3EA[3]);
    HuSprPosSet(lbl_1_bss_42A[0], 3, lbl_1_data_6CC.x, lbl_1_data_6CC.y);
    if (MgGameNo == 3) {
        baseX = 230.0f;
        ofs.x = 180.0f;
    } else if (MgGameNo == 5) {
        baseX = 230.0f;
        ofs.x = 216.0f;
    } else {
        baseX = 230.0f;
        ofs.x = 250.0f;
    }
    ofs.y = 85.0f;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 7; j++) {
            lbl_1_bss_3EA[4 + i * 7 + j] = HuSprCreate(lbl_1_bss_494[15], 50, 0);
            HuSprGrpMemberSet(lbl_1_bss_42A[0], 4 + i * 7 + j, lbl_1_bss_3EA[4 + i * 7 + j]);
            x = baseX + (j * 35 + 17) - ofs.x;
            y = (i * 33 + 32) - ofs.y;
            HuSprPosSet(lbl_1_bss_42A[0], 4 + i * 7 + j, x, y);
        }
    }
    HuSprGrpPosSet(lbl_1_bss_42A[0], lbl_1_data_6D8.x, lbl_1_data_6D8.y);
    HuSprGrpScaleSet(lbl_1_bss_42A[0], 0.0f, 0.0f);
}
