/* the players, their teams and the battle's sequence */
/* Retail does not carry math.h's sqrtf statics in this file's .rodata:
 * keep include/math.h out and declare what this file uses. */
#define _MATH_H
#define M_PI 3.141592653589793
#include "REL/mgmbattledll/mgmbattle.h"
#include "game/audio.h"
#include "game/charman.h"
#include "game/frand.h"
#include "game/gamemes.h"
#include "game/gamework.h"
#include "game/pad.h"
#include "humath.h"
#include "string.h"

/* .bss is laid out in reverse definition order */
BATTLE_PLAYER lbl_1_bss_4D4[4];
HUSPRID lbl_1_bss_494[32];
HUSPR_GROUPID lbl_1_bss_492;
HUSPRID lbl_1_bss_486[6];
HUSPR_GROUPID lbl_1_bss_484;
HUSPRID lbl_1_bss_478[6];
HUSPR_GROUPID lbl_1_bss_476;
HUSPRID lbl_1_bss_470[3];
HU3D_MODELID lbl_1_bss_468[4];
HU3D_MODELID lbl_1_bss_448[16];
HUSPR_GROUPID lbl_1_bss_446;
HUSPRID lbl_1_bss_444;
HU3D_MODELID lbl_1_bss_43C[4];
HUSPR_GROUPID lbl_1_bss_43A;
HUSPRID lbl_1_bss_432[4];
HUSPR_GROUPID lbl_1_bss_42A;
HUSPRID lbl_1_bss_3EA[32];
HU3D_MODELID lbl_1_bss_3E8;

s32 lbl_1_data_3F8[12] = {
    0x930000, 0x930001, 0x930002, 0x930003, 0x930004, 0x930006, 0x930028, 0x930024, 0x930025, 0x930015, 0x930022, 0x93003F,
};
HuVecF lbl_1_data_428[3][4] = {
    {
        { -300.0f, 0.0f, 200.0f },
        { -100.0f, 0.0f, 200.0f },
        { 100.0f, 0.0f, 200.0f },
        { 300.0f, 0.0f, 200.0f },
    },
    {
        { -300.0f, 0.0f, 200.0f },
        { -60.0f, 0.0f, 200.0f },
        { 120.0f, 0.0f, 200.0f },
        { 300.0f, 0.0f, 200.0f },
    },
    {
        { -300.0f, 0.0f, 200.0f },
        { -125.0f, 0.0f, 200.0f },
        { 125.0f, 0.0f, 200.0f },
        { 300.0f, 0.0f, 200.0f },
    },
};
HuVecF lbl_1_data_4B8[4] = {
    { 540.0f, 0.0f, -285.0f },
    { 540.0f, 0.0f, -95.0f },
    { 540.0f, 0.0f, 95.0f },
    { 540.0f, 0.0f, 285.0f },
};
float lbl_1_data_4E8[2] = { 300.0f, 100.0f };
s16 lbl_1_data_4F0[4] = { 0, 0, 0, 0 };
BATTLE_MOTION lbl_1_data_4F8[14] = {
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
s16 lbl_1_data_628[4] = { 0, 0, 0, 0 };
float lbl_1_data_630[2] = { 0.0f, 0.0f };
float lbl_1_data_638[2] = { 0.0f, 0.0f };
s32 lbl_1_data_640[16] = {
    0x9C000E, 0x9C000F, 0x9C0010, 0x9C0011, 0x9C0012, 0x9C0013, 0x9C0014, 0x9C0015, 0x9C0016, 0x9C0017, 0x9C0018, 0x9C0019, 0x9C001A, 0x9C001D, 0x9C0020, 0x9C0023,
};
s32 lbl_1_data_680[9] = {
    0x9C001A, 0x9C001B, 0x9C001C, 0x9C001D, 0x9C001E, 0x9C001F, 0x9C0020, 0x9C0021, 0x9C0022,
};
s32 lbl_1_data_6A4 = 0x9C0025;
HuVecF lbl_1_data_6A8 = { 288.0f, 122.0f, 0.0f };
HuVecF lbl_1_data_6B4 = { 288.0f, 122.0f, 0.0f };
HuVecF lbl_1_data_6C0 = { 0.0f, -105.0f, 0.0f };
HuVecF lbl_1_data_6CC = { 0.0f, 0.0f, 0.0f };
HuVecF lbl_1_data_6D8 = { 288.0f, 165.0f, 0.0f };
HuVecF lbl_1_data_6E4[3][4] = {
    {
        { 200.0f, 90.0f, 0.0f },
        { 200.0f, 125.0f, 0.0f },
        { 200.0f, 160.0f, 0.0f },
        { 200.0f, 195.0f, 0.0f },
    },
    {
        { 165.0f, 90.0f, 0.0f },
        { 165.0f, 125.0f, 0.0f },
        { 165.0f, 160.0f, 0.0f },
        { 165.0f, 195.0f, 0.0f },
    },
    {
        { 130.0f, 90.0f, 0.0f },
        { 130.0f, 125.0f, 0.0f },
        { 130.0f, 160.0f, 0.0f },
        { 130.0f, 195.0f, 0.0f },
    },
};
HuVecF lbl_1_data_774[2][4] = {
    {
        { -200.0f, 325.0f, 1000.0f },
        { -10.0f, 325.0f, 1000.0f },
        { 90.0f, 325.0f, 1000.0f },
        { 190.0f, 325.0f, 1000.0f },
    },
    {
        { -200.0f, 325.0f, 1000.0f },
        { -90.0f, 325.0f, 1000.0f },
        { 90.0f, 325.0f, 1000.0f },
        { 200.0f, 325.0f, 1000.0f },
    },
};
HuVecF lbl_1_data_7D4[2][4] = {
    {
        { -197.0f, 400.0f, 1010.0f },
        { -10.0f, 400.0f, 1010.0f },
        { 90.0f, 400.0f, 1010.0f },
        { 190.0f, 400.0f, 1010.0f },
    },
    {
        { -197.0f, 400.0f, 1010.0f },
        { -90.0f, 400.0f, 1010.0f },
        { 90.0f, 400.0f, 1010.0f },
        { 197.0f, 400.0f, 1010.0f },
    },
};
HuVecF lbl_1_data_834[2] = {
    { 210.0f, 257.0f, 0.0f },
    { 287.0f, 255.0f, 0.0f },
};
HuVecF lbl_1_data_84C[2][4] = {
    {
        { 137.0f, 205.0f, 0.0f },
        { 280.0f, 205.0f, 0.0f },
        { 357.0f, 205.0f, 0.0f },
        { 433.0f, 205.0f, 0.0f },
    },
    {
        { 137.0f, 205.0f, 0.0f },
        { 218.0f, 205.0f, 0.0f },
        { 357.0f, 205.0f, 0.0f },
        { 438.0f, 205.0f, 0.0f },
    },
};
void fn_1_AB04(s16 playerNo, s16 motNo)
{
    s16 motId;

    if (playerNo < 0 || playerNo >= 4 || motNo < 0 || motNo >= 14) {
        return;
    }
    if (motNo != lbl_1_bss_4D4[playerNo].motNo) {
        motId = lbl_1_data_4F8[motNo].motNo;
        if (motId != -1) {
            if (lbl_1_data_4F8[motNo].shiftTime <= 1.0f) {
                CharMotionSet(lbl_1_bss_4D4[playerNo].charNo, lbl_1_bss_4D4[playerNo].motId[motId]);
                Hu3DModelAttrReset(lbl_1_bss_4D4[playerNo].modelId, Hu3DModelMotionAttrGet(lbl_1_bss_4D4[playerNo].modelId) | HU3D_MOTATTR);
                CharModelAttrSet(lbl_1_bss_4D4[playerNo].charNo, lbl_1_data_4F8[motNo].attr);
            } else {
                Hu3DModelAttrSet(lbl_1_bss_4D4[playerNo].modelId, HU3D_MOTATTR_PAUSE);
                CharMotionShiftSet(lbl_1_bss_4D4[playerNo].charNo, lbl_1_bss_4D4[playerNo].motId[motId], 0.0f, lbl_1_data_4F8[motNo].shiftTime, lbl_1_data_4F8[motNo].attr);
            }
            CharModelVoiceFlagSet(lbl_1_bss_4D4[playerNo].charNo, lbl_1_data_4F8[motNo].voiceF);
        }
        lbl_1_bss_4D4[playerNo].motNo = motNo;
    }
}

s16 fn_1_BA94(s16 playerNo)
{
    s16 charNo = lbl_1_bss_4D4[playerNo].charNo;

    if (lbl_1_data_4F0[playerNo] >= 10) {
        return charNo;
    } else {
        return -1;
    }
}

s16 fn_1_BAEC(s16 playerNo)
{
    if (MgModeScore[playerNo] >= MgGameNo) {
        return lbl_1_bss_4D4[playerNo].charNo;
    } else {
        return -1;
    }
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

/* the camera slides to the start */
void fn_1_139BC(void)
{
    float speed = 0.0f;
    s16 loopF = TRUE;

    speed = 12.0f;
    while (loopF) {
        Center.x -= speed;
        speed -= 0.09f;
        if (speed < 0.09f) {
            speed = 0.09f;
        }
        if (Center.x <= 0.0f) {
            Center.x = 0.0f;
            loopF = FALSE;
        }
        HuPrcVSleep();
    }
}

/* how many wins: 3, 5 or 7 */
void fn_1_13AAC(void)
{
    s16 i;
    s16 playerNo;
    s16 loopF;
    s16 prevNo;
    u16 stk;
    u16 btn;
    float time;
    float rate;
    float scale;

    i = 0;
    playerNo = -1;
    loopF = TRUE;
    fn_1_1408(2);
    fn_1_1648(2);
    fn_1_1528(2);
    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_4D4[i].type == 0) {
            playerNo = i;
            break;
        }
    }
    HuSprGrpScaleSet(lbl_1_bss_492, 0.0f, 0.0f);
    HuSprScaleSet(lbl_1_bss_492, 0, 1.0f, 1.0f);
    HuSprPosSet(lbl_1_bss_492, 0, 0.0f, 0.0f);
    HuSprScaleSet(lbl_1_bss_492, 1, 0.0f, 0.0f);
    HuSprPosSet(lbl_1_bss_492, 1, 0.0f, 0.0f);
    HuSprScaleSet(lbl_1_bss_492, 2, 0.0f, 0.0f);
    HuSprPosSet(lbl_1_bss_492, 2, 0.0f, 0.0f);
    HuSprScaleSet(lbl_1_bss_492, 4, 1.0f, 1.0f);
    HuSprScaleSet(lbl_1_bss_492, 5, 1.0f, 1.0f);
    HuAudFXPlay(1212);
    time = 0.0f;
    while (time < 1.0f) {
        time += 0.1f;
        if (time >= 1.0f) {
            time = 1.0f;
        }
        HuSprGrpScaleSet(lbl_1_bss_492, time, time);
        HuPrcVSleep();
    }
    HuSprGrpScaleSet(lbl_1_bss_492, 1.0f, 1.0f);
    HuSprGrpPosSet(lbl_1_bss_492, lbl_1_data_6A8.x, lbl_1_data_6A8.y);
    fn_1_1408(3);
    fn_1_1648(3);
    prevNo = 3;
    MgGameNo = 3;
    while (loopF) {
        stk = 0;
        btn = 0;
        if (playerNo >= 0) {
            stk = HuPadDStkRep[lbl_1_bss_4D4[playerNo].padNo];
            btn = HuPadBtnDown[lbl_1_bss_4D4[playerNo].padNo];
        }
        if (MgGameNo == 3) {
            if (prevNo != 3) {
                HuAudFXPlay(1211);
                HuSprGrpScaleSet(lbl_1_bss_492, 1.0f, 1.0f);
                time = rate = scale = 0.0f;
                while (time < 1.0f) {
                    time += 0.1f;
                    if (time >= 1.0f) {
                        time = 1.0f;
                    }
                    rate = 1.0f - time;
                    scale = 0.5f * (128.0f - 128.0f * time);
                    HuSprScaleSet(lbl_1_bss_492, 0, 1.0f, 1.0f);
                    if (prevNo == 5) {
                        HuSprScaleSet(lbl_1_bss_492, 1, 0.0f, 1.0f);
                        scale *= -1.0f;
                        scale += 64.0f;
                        scale = 1.0f + (1.0f - time) * (1.0f - time);
                        HuSprScaleSet(lbl_1_bss_492, 4, scale, scale);
                    } else if (prevNo == 7) {
                        HuSprScaleSet(lbl_1_bss_492, 2, 0.0f, 1.0f);
                        scale -= 64.0f;
                        scale = 1.0f + (1.0f - time) * (1.0f - time);
                        HuSprScaleSet(lbl_1_bss_492, 5, scale, scale);
                    }
                    HuPrcVSleep();
                }
                fn_1_1648(3);
            }
            prevNo = MgGameNo;
            if (btn & PAD_BUTTON_A) {
                loopF = FALSE;
            } else if (btn & PAD_BUTTON_B) {
                loopF = FALSE;
                MgGameNo = -1;
            } else if (stk & PAD_BUTTON_LEFT) {
                MgGameNo = 7;
            } else if (stk & PAD_BUTTON_RIGHT) {
                MgGameNo = 5;
            }
        } else if (MgGameNo == 5) {
            if (prevNo != 5) {
                HuAudFXPlay(1211);
                HuSprGrpScaleSet(lbl_1_bss_492, 1.0f, 1.0f);
                time = rate = scale = 0.0f;
                while (time < 1.0f) {
                    time += 0.1f;
                    if (time >= 1.0f) {
                        time = 1.0f;
                    }
                    rate = 1.0f - time;
                    scale = 0.5f * (128.0f - 128.0f * time);
                    HuSprScaleSet(lbl_1_bss_492, 1, 1.0f, 1.0f);
                    if (prevNo == 7) {
                        HuSprScaleSet(lbl_1_bss_492, 2, 0.0f, 1.0f);
                        scale *= -1.0f;
                        scale += 64.0f;
                        scale = 1.0f + (1.0f - time) * (1.0f - time);
                        HuSprScaleSet(lbl_1_bss_492, 4, scale, scale);
                    } else if (prevNo == 3) {
                        HuSprScaleSet(lbl_1_bss_492, 0, 0.0f, 1.0f);
                        scale -= 64.0f;
                        scale = 1.0f + (1.0f - time) * (1.0f - time);
                        HuSprScaleSet(lbl_1_bss_492, 5, scale, scale);
                    }
                    HuPrcVSleep();
                }
                fn_1_1648(4);
            }
            prevNo = MgGameNo;
            if (btn & PAD_BUTTON_A) {
                loopF = FALSE;
            } else if (btn & PAD_BUTTON_B) {
                loopF = FALSE;
                MgGameNo = -1;
            } else if (stk & PAD_BUTTON_LEFT) {
                MgGameNo = 3;
            } else if (stk & PAD_BUTTON_RIGHT) {
                MgGameNo = 7;
            }
        } else if (MgGameNo == 7) {
            if (prevNo != 7) {
                HuAudFXPlay(1211);
                HuSprGrpScaleSet(lbl_1_bss_492, 1.0f, 1.0f);
                time = rate = scale = 0.0f;
                while (time < 1.0f) {
                    time += 0.1f;
                    if (time >= 1.0f) {
                        time = 1.0f;
                    }
                    rate = 1.0f - time;
                    scale = 0.5f * (128.0f - 128.0f * time);
                    HuSprScaleSet(lbl_1_bss_492, 2, 1.0f, 1.0f);
                    if (prevNo == 3) {
                        HuSprScaleSet(lbl_1_bss_492, 0, 0.0f, 1.0f);
                        scale *= -1.0f;
                        scale += 64.0f;
                        scale = 1.0f + (1.0f - time) * (1.0f - time);
                        HuSprScaleSet(lbl_1_bss_492, 4, scale, scale);
                    } else if (prevNo == 5) {
                        HuSprScaleSet(lbl_1_bss_492, 1, 0.0f, 1.0f);
                        scale -= 64.0f;
                        scale = 1.0f + (1.0f - time) * (1.0f - time);
                        HuSprScaleSet(lbl_1_bss_492, 5, scale, scale);
                    }
                    HuPrcVSleep();
                }
                fn_1_1648(5);
            }
            prevNo = MgGameNo;
            if (btn & PAD_BUTTON_A) {
                loopF = FALSE;
            } else if (btn & PAD_BUTTON_B) {
                loopF = FALSE;
                MgGameNo = -1;
            } else if (stk & PAD_BUTTON_LEFT) {
                MgGameNo = 5;
            } else if (stk & PAD_BUTTON_RIGHT) {
                MgGameNo = 3;
            }
        }
        HuPrcVSleep();
    }
    if (MgGameNo > 0) {
        HuAudFXPlay(1216);
    } else {
        HuAudFXPlay(3);
    }
    HuAudFXPlay(1212);
    time = 1.0f;
    while (time > 0.0f) {
        time -= 0.1f;
        if (time <= 0.0f) {
            time = 0.0f;
        }
        HuSprGrpScaleSet(lbl_1_bss_492, time, time);
        HuPrcVSleep();
    }
    HuSprGrpScaleSet(lbl_1_bss_492, 0.0f, 0.0f);
    HuSprScaleSet(lbl_1_bss_492, 0, 0.0f, 0.0f);
    HuSprScaleSet(lbl_1_bss_492, 1, 0.0f, 0.0f);
    HuSprScaleSet(lbl_1_bss_492, 2, 0.0f, 0.0f);
    fn_1_1528(3);
    HuPrcVSleep();
}

/* the teams' type: MgModeSubMode */
void fn_1_148BC(void)
{
    s16 i;
    s16 playerNo;
    s16 loopF;
    s16 prevNo;
    u16 stk;
    u16 btn;
    float time;
    float rate;
    float scale;

    i = 0;
    playerNo = -1;
    loopF = TRUE;
    fn_1_1408(7);
    fn_1_1648(7);
    fn_1_1528(7);
    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_4D4[i].type == 0) {
            playerNo = i;
            break;
        }
    }
    HuSprGrpScaleSet(lbl_1_bss_484, 0.0f, 0.0f);
    HuSprScaleSet(lbl_1_bss_484, 0, 1.0f, 1.0f);
    HuSprPosSet(lbl_1_bss_484, 0, 0.0f, 0.0f);
    HuSprScaleSet(lbl_1_bss_484, 1, 0.0f, 0.0f);
    HuSprPosSet(lbl_1_bss_484, 1, 0.0f, 0.0f);
    HuSprScaleSet(lbl_1_bss_484, 2, 0.0f, 0.0f);
    HuSprPosSet(lbl_1_bss_484, 2, 0.0f, 0.0f);
    HuSprScaleSet(lbl_1_bss_484, 4, 1.0f, 1.0f);
    HuSprScaleSet(lbl_1_bss_484, 5, 1.0f, 1.0f);
    HuAudFXPlay(1212);
    time = 0.0f;
    while (time < 1.0f) {
        time += 0.1f;
        if (time >= 1.0f) {
            time = 1.0f;
        }
        HuSprGrpScaleSet(lbl_1_bss_484, time, time);
        HuPrcVSleep();
    }
    HuSprGrpScaleSet(lbl_1_bss_484, 1.0f, 1.0f);
    HuSprGrpPosSet(lbl_1_bss_484, lbl_1_data_6B4.x, lbl_1_data_6B4.y);
    fn_1_1408(8);
    fn_1_1648(8);
    prevNo = 0;
    MgModeSubMode = 0;
    while (loopF) {
        stk = 0;
        btn = 0;
        if (playerNo >= 0) {
            stk = HuPadDStkRep[lbl_1_bss_4D4[playerNo].padNo];
            btn = HuPadBtnDown[lbl_1_bss_4D4[playerNo].padNo];
        }
        if (MgModeSubMode == 0) {
            if (prevNo != 0) {
                HuAudFXPlay(1211);
                HuSprGrpScaleSet(lbl_1_bss_484, 1.0f, 1.0f);
                time = rate = scale = 0.0f;
                while (time < 1.0f) {
                    time += 0.1f;
                    if (time >= 1.0f) {
                        time = 1.0f;
                    }
                    rate = 1.0f - time;
                    scale = 0.5f * (128.0f - 128.0f * time);
                    HuSprScaleSet(lbl_1_bss_484, 0, 1.0f, 1.0f);
                    if (prevNo == 1) {
                        HuSprScaleSet(lbl_1_bss_484, 1, 0.0f, 1.0f);
                        scale *= -1.0f;
                        scale += 64.0f;
                        scale = 1.0f + (1.0f - time) * (1.0f - time);
                        HuSprScaleSet(lbl_1_bss_484, 4, scale, scale);
                    } else if (prevNo == 2) {
                        HuSprScaleSet(lbl_1_bss_484, 2, 0.0f, 1.0f);
                        scale -= 64.0f;
                        scale = 1.0f + (1.0f - time) * (1.0f - time);
                        HuSprScaleSet(lbl_1_bss_484, 5, scale, scale);
                    }
                    HuPrcVSleep();
                }
                fn_1_1648(8);
            }
            prevNo = MgModeSubMode;
            if (btn & PAD_BUTTON_A) {
                loopF = FALSE;
            } else if (btn & PAD_BUTTON_B) {
                loopF = FALSE;
                MgModeSubMode = -1;
            } else if (stk & PAD_BUTTON_LEFT) {
                MgModeSubMode = 2;
            } else if (stk & PAD_BUTTON_RIGHT) {
                MgModeSubMode = 1;
            }
        } else if (MgModeSubMode == 1) {
            if (prevNo != 1) {
                HuAudFXPlay(1211);
                HuSprGrpScaleSet(lbl_1_bss_484, 1.0f, 1.0f);
                time = rate = scale = 0.0f;
                while (time < 1.0f) {
                    time += 0.1f;
                    if (time >= 1.0f) {
                        time = 1.0f;
                    }
                    rate = 1.0f - time;
                    scale = 0.5f * (128.0f - 128.0f * time);
                    HuSprScaleSet(lbl_1_bss_484, 1, 1.0f, 1.0f);
                    if (prevNo == 2) {
                        HuSprScaleSet(lbl_1_bss_484, 2, 0.0f, 1.0f);
                        scale *= -1.0f;
                        scale += 64.0f;
                        scale = 1.0f + (1.0f - time) * (1.0f - time);
                        HuSprScaleSet(lbl_1_bss_484, 4, scale, scale);
                    } else if (prevNo == 0) {
                        HuSprScaleSet(lbl_1_bss_484, 0, 0.0f, 1.0f);
                        scale -= 64.0f;
                        scale = 1.0f + (1.0f - time) * (1.0f - time);
                        HuSprScaleSet(lbl_1_bss_484, 5, scale, scale);
                    }
                    HuPrcVSleep();
                }
                fn_1_1648(9);
            }
            prevNo = MgModeSubMode;
            if (btn & PAD_BUTTON_A) {
                loopF = FALSE;
            } else if (btn & PAD_BUTTON_B) {
                loopF = FALSE;
                MgModeSubMode = -1;
            } else if (stk & PAD_BUTTON_LEFT) {
                MgModeSubMode = 0;
            } else if (stk & PAD_BUTTON_RIGHT) {
                MgModeSubMode = 2;
            }
        } else if (MgModeSubMode == 2) {
            if (prevNo != 2) {
                HuAudFXPlay(1211);
                HuSprGrpScaleSet(lbl_1_bss_484, 1.0f, 1.0f);
                time = rate = scale = 0.0f;
                while (time < 1.0f) {
                    time += 0.1f;
                    if (time >= 1.0f) {
                        time = 1.0f;
                    }
                    rate = 1.0f - time;
                    scale = 0.5f * (128.0f - 128.0f * time);
                    HuSprScaleSet(lbl_1_bss_484, 2, 1.0f, 1.0f);
                    if (prevNo == 0) {
                        HuSprScaleSet(lbl_1_bss_484, 0, 0.0f, 1.0f);
                        scale *= -1.0f;
                        scale += 64.0f;
                        scale = 1.0f + (1.0f - time) * (1.0f - time);
                        HuSprScaleSet(lbl_1_bss_484, 4, scale, scale);
                    } else if (prevNo == 1) {
                        HuSprScaleSet(lbl_1_bss_484, 1, 0.0f, 1.0f);
                        scale -= 64.0f;
                        scale = 1.0f + (1.0f - time) * (1.0f - time);
                        HuSprScaleSet(lbl_1_bss_484, 5, scale, scale);
                    }
                    HuPrcVSleep();
                }
                fn_1_1648(10);
            }
            prevNo = MgModeSubMode;
            if (btn & PAD_BUTTON_A) {
                loopF = FALSE;
            } else if (btn & PAD_BUTTON_B) {
                loopF = FALSE;
                MgModeSubMode = -1;
            } else if (stk & PAD_BUTTON_LEFT) {
                MgModeSubMode = 1;
            } else if (stk & PAD_BUTTON_RIGHT) {
                MgModeSubMode = 0;
            }
        }
        HuPrcVSleep();
    }
    if (MgModeSubMode >= 0) {
        HuAudFXPlay(1216);
    } else {
        HuAudFXPlay(3);
    }
    HuAudFXPlay(1212);
    time = 1.0f;
    while (time > 0.0f) {
        time -= 0.1f;
        if (time <= 0.0f) {
            time = 0.0f;
        }
        HuSprGrpScaleSet(lbl_1_bss_484, time, time);
        HuPrcVSleep();
    }
    HuSprGrpScaleSet(lbl_1_bss_484, 0.0f, 0.0f);
    HuSprScaleSet(lbl_1_bss_484, 0, 0.0f, 0.0f);
    HuSprScaleSet(lbl_1_bss_484, 1, 0.0f, 0.0f);
    HuSprScaleSet(lbl_1_bss_484, 2, 0.0f, 0.0f);
    fn_1_1528(8);
    HuPrcVSleep();
}

/* the teams: 0 when they are chosen, -1 to go back */
s16 fn_1_156CC(void)
{
    Mtx mtx;
    s16 i;
    s16 no; /* also a frame count, a direction and a sprite bank */
    s16 result;
    s16 type;
    s16 playerNo;
    s16 loopF;
    u16 stk;
    u16 btn;
    float rot;
    float scale;

    result = 0;
    type = 0;
    playerNo = -1;
    for (i = 0; i < 4; i++) {
        lbl_1_bss_4D4[i].grpNo = i;
        MgBattleOrder[i] = i;
    }
    if (MgModeSubMode != 1 && MgModeSubMode != 2) {
        return result;
    }
    if (MgModeSubMode == 1) {
        type = 0;
    }
    if (MgModeSubMode == 2) {
        type = 1;
    }
    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_4D4[i].type == 0) {
            playerNo = i;
            break;
        }
    }
    fn_1_1408(22);
    fn_1_1648(22);
    fn_1_1528(22);
    HuPrcVSleep();
    HuAudFXPlay(1212);
    rot = 0.0f;
    while (rot < 1.0f) {
        rot += 0.1f;
        if (rot >= 1.0f) {
            rot = 1.0f;
        }
        HuSprGrpScaleSet(lbl_1_bss_476, rot, rot);
        HuPrcVSleep();
    }
    HuAudFXPlay(52);
    for (i = 0; i < 4; i++) {
        Hu3DModelDispOn(lbl_1_bss_468[i]);
        Hu3DModelPosSetV(lbl_1_bss_468[i], &lbl_1_data_774[type][i]);
    }
    for (no = 0; no < 12; no++) {
        rot = 45.0f * no;
        scale = 0.0833f * no;
        MTXRotDeg(mtx, 'y', rot);
        for (i = 0; i < 4; i++) {
            Hu3DModelMtxSet(lbl_1_bss_468[i], &mtx);
            Hu3DModelRotSet(lbl_1_bss_468[i], CRot.x, CRot.y, CRot.z);
            Hu3DModelScaleSet(lbl_1_bss_468[i], scale, scale, scale);
        }
        HuPrcVSleep();
    }
    MTXIdentity(mtx);
    for (i = 0; i < 4; i++) {
        Hu3DModelMtxSet(lbl_1_bss_468[i], &mtx);
        Hu3DModelScaleSet(lbl_1_bss_468[i], 1.0f, 1.0f, 1.0f);
    }
    HuSprPosSet(lbl_1_bss_446, 0, lbl_1_data_834[type].x, 0.0f);
    HuSprGrpPosSet(lbl_1_bss_446, 0.0f, lbl_1_data_834[type].y);
    HuSprGrpScaleSet(lbl_1_bss_446, 1.0f, 1.0f);
    HuPrcVSleep();
    for (i = 0; i < 4; i++) {
        Hu3DModelDispOn(lbl_1_bss_43C[i]);
        Hu3DModelPosSetV(lbl_1_bss_43C[i], &lbl_1_data_7D4[type][i]);
        no = i;
        if (lbl_1_bss_4D4[i].type != 0) {
            no = 4;
        }
        HuSprBankSet(lbl_1_bss_43A, i, no);
        HuSprPosSet(lbl_1_bss_43A, i, lbl_1_data_84C[type][i].x, 0.0f);
    }
    HuSprGrpPosSet(lbl_1_bss_43A, 0.0f, lbl_1_data_84C[type][0].y);
    HuSprGrpScaleSet(lbl_1_bss_43A, 1.0f, 1.0f);
    HuPrcVSleep();
    fn_1_1408(102);
    fn_1_1648(102);
    HuPrcVSleep();
    loopF = TRUE;
    while (loopF) {
        stk = 0;
        btn = 0;
        if (playerNo >= 0) {
            stk = HuPadDStkRep[lbl_1_bss_4D4[playerNo].padNo];
            btn = HuPadBtnDown[lbl_1_bss_4D4[playerNo].padNo];
        }
        if (MgModeSubMode == 1) {
            no = 0;
            if (stk & PAD_BUTTON_LEFT) {
                HuAudFXPlay(1211);
                for (i = 0; i < 3; i++) {
                    MgBattleOrder[i + 1] = lbl_1_bss_4D4[i].grpNo;
                }
                MgBattleOrder[0] = lbl_1_bss_4D4[3].grpNo;
                no = 1;
            } else if (stk & PAD_BUTTON_RIGHT) {
                HuAudFXPlay(1211);
                MgBattleOrder[3] = lbl_1_bss_4D4[0].grpNo;
                for (i = 1; i < 4; i++) {
                    MgBattleOrder[i - 1] = lbl_1_bss_4D4[i].grpNo;
                }
                no = 2;
            }
            if (no != 0) {
                scale = 2.0f;
                for (no = 0; no < 10; no++) {
                    rot = 20.0f * no;
                    MTXRotDeg(mtx, 'y', rot);
                    for (i = 0; i < 4; i++) {
                        Hu3DModelMtxSet(lbl_1_bss_468[i], &mtx);
                        if (no == 6) {
                            Hu3DModelPosSetV(lbl_1_bss_468[i], &lbl_1_data_774[type][MgBattleOrder[i]]);
                        }
                    }
                    scale -= 0.1f;
                    if (stk & PAD_BUTTON_LEFT) {
                        HuSprScaleSet(lbl_1_bss_476, 1, scale, scale);
                    } else if (stk & PAD_BUTTON_RIGHT) {
                        HuSprScaleSet(lbl_1_bss_476, 2, scale, scale);
                    }
                    HuPrcVSleep();
                }
                HuSprGrpScaleSet(lbl_1_bss_43A, 1.0f, 1.0f);
                for (i = 0; i < 4; i++) {
                    no = i;
                    if (lbl_1_bss_4D4[i].type != 0) {
                        no = 4;
                    }
                    HuSprBankSet(lbl_1_bss_43A, MgBattleOrder[i], no);
                    MTXIdentity(mtx);
                    Hu3DModelMtxSet(lbl_1_bss_468[i], &mtx);
                }
                HuPrcVSleep();
                for (i = 0; i < 4; i++) {
                    lbl_1_bss_4D4[i].grpNo = MgBattleOrder[i];
                }
            }
        } else if (MgModeSubMode == 2) {
            no = 0;
            if (stk & PAD_BUTTON_LEFT) {
                HuAudFXPlay(1211);
                for (i = 1; i < 3; i++) {
                    MgBattleOrder[i + 1] = lbl_1_bss_4D4[i].grpNo;
                }
                MgBattleOrder[1] = lbl_1_bss_4D4[3].grpNo;
                no = 1;
            } else if (stk & PAD_BUTTON_RIGHT) {
                HuAudFXPlay(1211);
                MgBattleOrder[3] = lbl_1_bss_4D4[1].grpNo;
                for (i = 2; i < 4; i++) {
                    MgBattleOrder[i - 1] = lbl_1_bss_4D4[i].grpNo;
                }
                no = 2;
            }
            if (no != 0) {
                scale = 2.0f;
                for (no = 0; no < 10; no++) {
                    rot = 20.0f * no;
                    MTXRotDeg(mtx, 'y', rot);
                    for (i = 1; i < 4; i++) {
                        Hu3DModelMtxSet(lbl_1_bss_468[i], &mtx);
                        if (no == 6) {
                            Hu3DModelPosSetV(lbl_1_bss_468[i], &lbl_1_data_774[type][MgBattleOrder[i]]);
                        }
                    }
                    scale -= 0.1f;
                    if (stk & PAD_BUTTON_LEFT) {
                        HuSprScaleSet(lbl_1_bss_476, 1, scale, scale);
                    } else if (stk & PAD_BUTTON_RIGHT) {
                        HuSprScaleSet(lbl_1_bss_476, 2, scale, scale);
                    }
                    HuPrcVSleep();
                }
                for (i = 0; i < 4; i++) {
                    no = i;
                    if (lbl_1_bss_4D4[i].type != 0) {
                        no = 4;
                    }
                    HuSprBankSet(lbl_1_bss_43A, MgBattleOrder[i], no);
                    MTXIdentity(mtx);
                    Hu3DModelMtxSet(lbl_1_bss_468[i], &mtx);
                }
                HuPrcVSleep();
                for (i = 0; i < 4; i++) {
                    lbl_1_bss_4D4[i].grpNo = MgBattleOrder[i];
                }
            }
        }
        if (btn & PAD_BUTTON_A) {
            loopF = FALSE;
            result = 0;
            HuAudFXPlay(1216);
        } else if (btn & PAD_BUTTON_B) {
            loopF = FALSE;
            result = -1;
            HuAudFXPlay(3);
        }
        HuPrcVSleep();
    }
    if (result == 0) {
        if (MgModeSubMode == 1) {
            result = 1;
        } else if (MgModeSubMode == 2) {
            result = 2;
        }
        for (i = 0; i < 4; i++) {
            lbl_1_bss_4D4[i].pos = lbl_1_data_428[result][lbl_1_bss_4D4[i].grpNo];
            Hu3DModelPosSetV(lbl_1_bss_4D4[i].modelId, &lbl_1_bss_4D4[i].pos);
            if (MgModeSubMode == 1) {
                if (lbl_1_bss_4D4[i].grpNo <= 0) {
                    lbl_1_bss_4D4[i].grpNo = 0;
                } else {
                    lbl_1_bss_4D4[i].grpNo = 1;
                }
            } else if (MgModeSubMode == 2) {
                if (lbl_1_bss_4D4[i].grpNo <= 1) {
                    lbl_1_bss_4D4[i].grpNo = 0;
                } else {
                    lbl_1_bss_4D4[i].grpNo = 1;
                }
            }
        }
        result = 0;
        for (i = 0; i < 4; i++) {
            GwPlayerConf[i].grpNo = MgBattleOrder[i] = lbl_1_bss_4D4[i].grpNo;
        }
    }
    fn_1_1528(102);
    HuPrcVSleep();
    HuSprGrpScaleSet(lbl_1_bss_43A, 0.0f, 0.0f);
    HuSprGrpScaleSet(lbl_1_bss_446, 0.0f, 0.0f);
    for (i = 0; i < 4; i++) {
        Hu3DModelDispOff(lbl_1_bss_43C[i]);
    }
    HuPrcVSleep();
    HuAudFXPlay(53);
    rot = 1.0f;
    scale = 0.0f;
    while (rot > 0.0f) {
        rot -= 0.1f;
        if (rot <= 0.0f) {
            rot = 0.0f;
        }
        scale += 45.0f;
        MTXRotDeg(mtx, 'y', scale);
        for (i = 0; i < 4; i++) {
            Hu3DModelMtxSet(lbl_1_bss_468[i], &mtx);
            Hu3DModelScaleSet(lbl_1_bss_468[i], rot, rot, rot);
        }
        HuPrcVSleep();
    }
    MTXIdentity(mtx);
    for (i = 0; i < 4; i++) {
        Hu3DModelMtxSet(lbl_1_bss_468[i], &mtx);
        Hu3DModelScaleSet(lbl_1_bss_468[i], 0.0f, 0.0f, 0.0f);
        Hu3DModelDispOff(lbl_1_bss_468[i]);
    }
    HuPrcVSleep();
    HuAudFXPlay(1212);
    rot = 1.0f;
    while (rot > 0.0f) {
        rot -= 0.1f;
        if (rot <= 0.0f) {
            rot = 0.0f;
        }
        HuSprGrpScaleSet(lbl_1_bss_476, rot, rot);
        HuPrcVSleep();
    }
    HuSprGrpScaleSet(lbl_1_bss_476, 0.0f, 0.0f);
    HuPrcVSleep();
    return result;
}

/* the list of minigames, shuffled; then the players take their places */
void fn_1_169FC(void)
{
    HuVecF center;
    HuVecF rot;
    HuVecF vec;
    s16 order[4];
    s16 i;
    s16 num; /* also an index and a player number */
    s16 time; /* also the value of a swap */
    s32 mgNo; /* also the "may be played" flag and a frame count */
    s16 type;
    float zoom;

    type = 0;
    if (MgModeSubMode == 1) {
        type = 1;
    } else if (MgModeSubMode == 2) {
        type = 2;
    }
    MgModePlayNum = 0;
    for (i = 0, num = 0; MgDataTbl[i].ovl != 0xFFFF; i++) {
        mgNo = i + 601;
        if (GWMgUnlockGet(mgNo) && type == MgDataTbl[i].type) {
            mgNo = TRUE;
            if (MgDataTbl[i].flag & MG_FLAG_MIC) {
                mgNo = FALSE;
            }
            if (i == 21 || i == 22 || i == 41) {
                mgNo = FALSE;
            }
            if (mgNo) {
                MgModeWork[num] = i;
                num++;
            }
        }
        MgModeWork[num] = 255;
    }
    for (; num < 256; num++) {
        MgModeWork[num] = 255;
    }
    for (i = 0; i < 256 && MgModeWork[i] != 255; i++) {
        for (num = 0; num < 256 && MgModeWork[num] != 255; num++) {
            if (frandmod(100) + 1 < 50) {
                time = MgModeWork[i];
                MgModeWork[i] = MgModeWork[num];
                MgModeWork[num] = time;
            }
        }
    }
    fn_1_35CC();
    for (i = 0; i < 4; i++) {
        order[i] = i;
    }
    for (i = 0; i < 4; i++) {
        for (num = i + 1; num < 4; num++) {
            if (lbl_1_bss_4D4[order[i]].pos.x > lbl_1_bss_4D4[order[num]].pos.x) {
                time = order[i];
                order[i] = order[num];
                order[num] = time;
            }
        }
    }
    for (i = 0; i < 4; i++) {
        lbl_1_bss_4D4[order[i]].targetPos = lbl_1_data_4B8[i];
    }
    mgNo = 0;
    i = TRUE;
    center = Center;
    rot = CRot;
    zoom = CZoom;
    while (i) {
        i = FALSE;
        if (mgNo <= 120) {
            time = mgNo;
            vec.x = -29.0f;
            vec.y = 0.0f;
            vec.z = 0.0f;
            CRot.x = CRot.x + 0.04f * (vec.x - CRot.x);
            CRot.y = CRot.y + 0.04f * (vec.y - CRot.y);
            CRot.z = CRot.z + 0.04f * (vec.z - CRot.z);
            if (time >= 120) {
                CRot = vec;
            }
            if (MgGameNo == 3) {
                vec.x = 1000.0f;
            } else if (MgGameNo == 5) {
                vec.x = 1250.0f;
            } else {
                vec.x = 1500.0f;
            }
            vec.y = 230.0f;
            vec.z = 230.0f;
            Center.x = center.x + time * ((vec.x - center.x) / 120.0f);
            Center.y = center.y + time * ((vec.y - center.y) / 120.0f);
            Center.z = center.z + time * ((vec.z - center.z) / 120.0f);
            if (time >= 120) {
                Center = vec;
            }
            vec.z = 5000.0f;
            CZoom += 0.04f * (vec.z - CZoom);
            if (time >= 120) {
                CZoom = vec.z;
            }
            i = TRUE;
        } else if (mgNo <= 165) {
            center = Center;
            rot = CRot;
            zoom = CZoom;
            i = TRUE;
        } else {
            time = mgNo - 165;
            vec.x = -29.0f;
            vec.y = 0.0f;
            vec.z = 0.0f;
            CRot.x = CRot.x + 0.06f * (vec.x - CRot.x);
            CRot.y = CRot.y + 0.06f * (vec.y - CRot.y);
            CRot.z = CRot.z + 0.06f * (vec.z - CRot.z);
            if (time >= 100) {
                CRot = vec;
            }
            vec.x = 975.0f;
            vec.y = 230.0f;
            vec.z = 230.0f;
            Center.x = Center.x + 0.06f * (vec.x - Center.x);
            Center.y = Center.y + 0.06f * (vec.y - Center.y);
            Center.z = Center.z + 0.06f * (vec.z - Center.z);
            if (time >= 100) {
                Center = vec;
            }
            vec.z = 2730.293f;
            CZoom += 0.06f * (vec.z - CZoom);
            if (time >= 100) {
                CZoom = vec.z;
            }
            i = TRUE;
            if (time >= 100) {
                i = FALSE;
            }
        }
        for (num = 0; num < 4; num++) {
            if (!fn_1_BC74(num)) {
                i = TRUE;
            }
        }
        HuPrcVSleep();
        mgNo++;
    }
    fn_1_1408(11);
    fn_1_1648(11);
    fn_1_1528(11);
}

/* the monitor */
void fn_1_174FC(void)
{
    HuVecF pos = { 0.0f, 0.0f, 0.0f };

    lbl_1_bss_3E8 = fn_1_0(0, 0, &pos);
    Hu3DModelRotSetV(lbl_1_bss_3E8, &CRot);
    Hu3DModelScaleSet(lbl_1_bss_3E8, 0.0f, 0.0f, 0.0f);
}

/* the monitor's pictures */
void fn_1_175A0(void)
{
    u8 mgList[128];
    s16 i;
    s16 num;
    s32 mgNo; /* also the "may be played" flag */
    s16 type;

    memset(mgList, 0, sizeof(mgList));
    type = 0;
    if (MgModeSubMode == 1) {
        type = 1;
    } else if (MgModeSubMode == 2) {
        type = 2;
    }
    for (i = 0, num = 0; MgDataTbl[i].ovl != 0xFFFF; i++) {
        mgNo = i + 601;
        if (GWMgUnlockGet(mgNo) && type == MgDataTbl[i].type) {
            mgNo = TRUE;
            if (MgDataTbl[i].flag & MG_FLAG_MIC) {
                mgNo = FALSE;
            }
            if (i == 21 || i == 22 || i == 41) {
                mgNo = FALSE;
            }
            if (mgNo) {
                mgList[num] = i;
                num++;
            }
        }
        mgList[num] = 255;
    }
    HuPrcVSleep();
    if (num >= 5) {
        fn_1_2A4(5, mgList);
    } else {
        fn_1_2A4(num, mgList);
    }
    HuPrcVSleep();
}

/* the next minigame on the monitor */
void fn_1_17740(void)
{
    HuVecF pos;
    HuVecF ofs = { 0.0f, -900.0f, -1800.0f };
    s16 no; /* set and never used */
    float scale;
    s16 time;

    pos.x = pos.y = 0.0f;
    pos.z = CZoom;
    fn_1_1B0AC(CRot.x, CRot.y, CRot.z, pos, &pos);
    VECAdd(&Center, &pos, &pos);
    VECAdd(&pos, &ofs, &pos);
    HuPrcVSleep();
    while (fn_1_45D4()) {
        HuPrcVSleep();
    }
    HuPrcSleep(30);
    Hu3DModelPosSetV(lbl_1_bss_3E8, &pos);
    Hu3DModelRotSetV(lbl_1_bss_3E8, &CRot);
    scale = 0.0f;
    Hu3DModelScaleSet(lbl_1_bss_3E8, scale, scale, scale);
    HuPrcVSleep();
    fn_1_43C();
    HuPrcVSleep();
    HuAudFXPlay(1212);
    while (scale < 1.0f) {
        Hu3DModelScaleSet(lbl_1_bss_3E8, scale, scale, scale);
        scale += 0.1f;
        if (scale >= 1.0f) {
            scale = 1.0f;
        }
        HuPrcVSleep();
    }
    Hu3DModelScaleSet(lbl_1_bss_3E8, 1.0f, 1.0f, 1.0f);
    HuPrcVSleep();
    lbl_1_data_8E4 = HuAudFXPlay(1213);
    no = 0;
    time = 1;
    while (time) {
        fn_1_43C();
        HuPrcVSleep();
        HuPrcVSleep();
        HuPrcVSleep();
        HuPrcVSleep();
        time++;
        if (time > 25) {
            time = 0;
        }
    }
    fn_1_4F8();
    if (lbl_1_data_8E4 >= 0) {
        HuAudFXStop(lbl_1_data_8E4);
    }
    lbl_1_data_8E4 = -1;
    if (frandmod(100) < 50) {
        MgModeWorkInt[0] = 1;
    } else {
        MgModeWorkInt[0] = 0;
    }
    HuAudFXPlay(1214);
    fn_1_5E0(MgModeWork[MgModePlayNum], MgModeWorkInt[0]);
    fn_1_6F4();
    HuPrcVSleep();
    fn_1_1408(12);
    fn_1_1648(12);
}

/* the minigame's winners move on; how many players have won the battle */
s16 fn_1_17A74(void)
{
    s16 i;
    s16 loopF = FALSE;
    s16 num = 0;
    s16 winNum = 0;
    s16 winF[4] = { 0, 0, 0, 0 };
    s16 state[4] = { 0, 0, 0, 0 };

    fn_1_1408(14);
    fn_1_1648(14);
    fn_1_1528(14);
    for (i = 0; i < 4; i++) {
        if (fn_1_BA94(i) >= 0) {
            winF[i] = TRUE;
            winNum++;
            MgModeScore[i]++;
            if (MgModeScore[i] >= MgGameNo) {
                MgModeScore[i] = MgGameNo;
            }
        }
    }
    for (i = 0; i < 4; i++) {
        state[i] = winF[i];
    }
    loopF = TRUE;
    while (loopF) {
        loopF = FALSE;
        for (i = 0; i < 4; i++) {
            if (winNum > 0) {
                state[i] = fn_1_CA1C(i, state[i]);
                if (state[i] >= 0 && lbl_1_bss_4D4[i].mode == 8
                    && (MgModeScore[0] >= MgGameNo || MgModeScore[1] >= MgGameNo || MgModeScore[2] >= MgGameNo
                        || MgModeScore[3] >= MgGameNo)) {
                    lbl_1_bss_4D4[i].mode = 0;
                    state[i] = -1;
                }
            } else {
                state[i] = fn_1_E770(i, state[i]);
            }
            if (state[i] >= 0) {
                loopF = TRUE;
            }
        }
        HuPrcVSleep();
    }
    num = 0;
    for (i = 0; i < 4; i++) {
        if (MgModeScore[i] >= MgGameNo) {
            num++;
        }
    }
    HuPrcVSleep();
    return num;
}

/* the ending: the winners rise, the others are hit, then the records */
void fn_1_17E40(void)
{
    HuVecF vec;
    s16 i;
    s16 loopF;
    s16 endF;

    fn_1_F464();
    loopF = TRUE;
    while (loopF) {
        loopF = FALSE;
        for (i = 0; i < 4; i++) {
            if (fn_1_BAEC(i) >= 0) {
                if (!fn_1_FA3C(i)) {
                    loopF = TRUE;
                }
            }
        }
        HuPrcVSleep();
    }
    fn_1_3974();
    HuPrcVSleep();
    loopF = TRUE;
    endF = FALSE;
    while (loopF) {
        loopF = FALSE;
        if (!endF) {
            endF = fn_1_3A80();
        }
        if (endF) {
            fn_1_1B358();
            if (fn_1_1B324()) {
                loopF = TRUE;
            }
            if (!fn_1_107F0()) {
                loopF = TRUE;
            }
        } else {
            loopF = TRUE;
        }
        HuPrcVSleep();
    }
    HuPrcVSleep();
    for (i = 0; i < 4; i++) {
        if (fn_1_BAEC(i) < 0) {
            lbl_1_bss_4D4[i].mode = 11;
            fn_1_AB04(i, 13);
            fn_1_5808(i, lbl_1_bss_4D4[i].modelId);
        }
    }
    HuPrcVSleep();
    loopF = TRUE;
    while (loopF) {
        loopF = fn_1_5E24();
        for (i = 0; i < 4; i++) {
            if (fn_1_5DA8(i)) {
                if (fn_1_11020(i)) {
                    loopF = TRUE;
                }
            } else {
                loopF = TRUE;
            }
        }
        HuPrcVSleep();
    }
    HuPrcVSleep();
    for (i = 0; i < 4; i++) {
        Hu3DModelRotGet(lbl_1_bss_4D4[i].modelId, &vec);
        lbl_1_bss_4D4[i].rot = vec;
        Hu3DModelPosGet(lbl_1_bss_4D4[i].modelId, &vec);
        lbl_1_bss_4D4[i].pos = vec;
    }
    if (fn_1_18434()) {
        fn_1_18508();
    }
    HuPrcVSleep();
    fn_1_1408(17);
    if (fn_1_18434()) {
        fn_1_1648(171);
    } else {
        fn_1_1648(17);
        fn_1_1648(172);
    }
    fn_1_1648(18);
    HuAudSStreamFadeOut(lbl_1_data_8D8, 200);
    fn_1_1528(18);
    HuPrcVSleep();
    fn_1_1899C();
    HuPrcVSleep();
    if (lbl_1_data_8E8 >= 0) {
        loopF = TRUE;
        while (loopF) {
            if (HuAudSStreamStatGet(lbl_1_data_8E8) == 0) {
                loopF = FALSE;
            }
            HuPrcVSleep();
        }
    }
    lbl_1_data_8DC = HuAudSStreamPlay(63);
    fn_1_19080();
    HuPrcVSleep();
}

/* two players of different teams have the same score */
s16 fn_1_18434(void)
{
    s16 i;
    s16 j;

    for (i = 0; i < 4; i++) {
        for (j = i + 1; j < 4; j++) {
            if (MgModeScore[i] == MgModeScore[j] && lbl_1_bss_4D4[i].grpNo != lbl_1_bss_4D4[j].grpNo) {
                return TRUE;
            }
        }
    }
    return FALSE;
}

/* the tie-break: each tied player draws an item */
void fn_1_18508(void)
{
    HuVecF pos;
    HuVecF dir;
    s16 tieF[4] = { 0, 0, 0, 0 };
    s16 i;
    s16 j;
    s16 loopF;

    fn_1_1408(20);
    fn_1_1648(20);
    fn_1_1528(20);
    HuPrcVSleep();
    for (i = 0; i < 4; i++) {
        for (j = i + 1; j < 4; j++) {
            if (MgModeScore[i] == MgModeScore[j] && lbl_1_bss_4D4[i].grpNo != lbl_1_bss_4D4[j].grpNo) {
                tieF[i] = tieF[j] = TRUE;
            }
        }
    }
    for (i = 0; i < 4; i++) {
        if (tieF[i]) {
            Hu3DModelPosGet(lbl_1_bss_4D4[i].modelId, &pos);
            pos.y += 300.0f;
            dir.x = dir.y = 0.0f;
            dir.z = CZoom;
            fn_1_1B0AC(CRot.x, CRot.y, CRot.z, dir, &dir);
            VECAdd(&Center, &dir, &dir);
            VECSubtract(&dir, &pos, &dir);
            fn_1_1AF5C(&dir, &dir);
            VECScale(&dir, &dir, 1000.0f);
            VECAdd(&pos, &dir, &pos);
            CharEffectSmokeCreate(HU3D_CAM0, &pos);
        }
    }
    for (i = 0; i < 4; i++) {
        HuPrcVSleep();
    }
    for (i = 0; i < 4; i++) {
        if (tieF[i]) {
            Hu3DModelPosGet(lbl_1_bss_4D4[i].modelId, &pos);
            pos.y += 300.0f;
            fn_1_71AC(i, pos);
        }
    }
    for (i = 0; i < 12; i++) {
        HuPrcVSleep();
    }
    fn_1_1408(100);
    fn_1_1648(100);
    HuPrcVSleep();
    loopF = TRUE;
    while (loopF) {
        loopF = FALSE;
        for (i = 0; i < 4; i++) {
            if (tieF[i] > 0) {
                j = fn_1_11898(i);
                if (j == 0) {
                    tieF[i] = -1;
                }
                if (j == 1) {
                    fn_1_734C(i);
                }
                loopF = TRUE;
            }
        }
        HuPrcVSleep();
    }
    fn_1_124FC();
    fn_1_1528(100);
    for (i = 0; i < 60; i++) {
        HuPrcVSleep();
    }
    fn_1_1408(21);
    fn_1_1648(21);
    for (i = 0; i < 4; i++) {
        if (tieF[i]) {
            fn_1_7370(i);
        }
    }
    fn_1_1528(21);
    HuPrcVSleep();
}

/* the winners */
void fn_1_1899C(void)
{
    s16 charNo[4];
    s16 i;
    s16 time;
    float maxTime;

    time = 0;
    fn_1_4548(TRUE);
    for (i = 0; i < 4; i++) {
        charNo[i] = fn_1_BAEC(i);
        if (charNo[i] >= 0 && lbl_1_bss_4D4[i].type == 0) {
            omVibrate(i, 20, 20, 0);
        }
    }
    GameMesMgWinnerCreate(charNo[0], charNo[1], charNo[2], charNo[3]);
    lbl_1_data_8E8 = HuAudJinglePlay(62);
    fn_1_3BB4();
    if (MgGameNo == 3) {
    } else if (MgGameNo == 5) {
        fn_1_7AF0();
    } else {
        fn_1_8428();
    }
    for (i = 0; i < 4; i++) {
        if (fn_1_BAEC(i) >= 0) {
            fn_1_AB04(i, 7);
        } else {
            fn_1_AB04(i, 8);
        }
    }
    HuPrcVSleep();
    for (time = 0; time < 300; time++) {
        for (i = 0; i < 4; i++) {
            if (CharMotionShiftIDGet(lbl_1_bss_4D4[i].charNo) < 0) {
                maxTime = CharMotionMaxTimeGet(lbl_1_bss_4D4[i].charNo);
                if (Hu3DData[lbl_1_bss_4D4[i].modelId].motWork.speed + CharMotionTimeGet(lbl_1_bss_4D4[i].charNo) >= maxTime) {
                    Hu3DModelAttrSet(lbl_1_bss_4D4[i].modelId, HU3D_MOTATTR_PAUSE);
                    lbl_1_bss_4D4[i].mode = 0;
                }
            }
        }
        HuPrcVSleep();
    }
    fn_1_4548(FALSE);
}

/* the table of scores */
void fn_1_19080(void)
{
    HuVecF pos;
    s16 order[4];
    s16 grp[4];
    s16 i;
    s16 j; /* also the table's type */
    s16 temp;
    s16 loopF;
    s16 playerNo;
    u16 btn;
    float ofs;
    float x;
    float y;
    s16 no;

    playerNo = -1;
    loopF = TRUE;
    fn_1_1B380();
    ofs = CRot.x;
    pos.x = Center.y;
    pos.y = Center.z;
    pos.z = CZoom;
    while (loopF) {
        CRot.x += (-21.0f - ofs) / 30.0f;
        Center.y += (240.0f - pos.x) / 30.0f;
        Center.z += (230.0f - pos.y) / 30.0f;
        CZoom += (2900.0f - pos.z) / 30.0f;
        if (CZoom >= 2900.0f) {
            loopF = FALSE;
        }
        HuPrcVSleep();
    }
    CRot.x = -21.0f;
    Center.y = 240.0f;
    Center.z = 230.0f;
    CZoom = 2900.0f;
    loopF = TRUE;
    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_4D4[i].type == 0) {
            playerNo = i;
            break;
        }
    }
    for (i = 0; i < 4; i++) {
        order[i] = i;
        grp[i] = lbl_1_bss_4D4[i].grpNo;
    }
    for (i = 0; i < 4; i++) {
        for (j = i + 1; j < 4; j++) {
            if (grp[i] > grp[j]) {
                temp = grp[i];
                grp[i] = grp[j];
                grp[j] = temp;
                temp = order[i];
                order[i] = order[j];
                order[j] = temp;
            }
        }
    }
    if (MgModeSubMode == 0) {
        for (i = 0; i < 4; i++) {
            for (j = i + 1; j < 4; j++) {
                if (MgModeScore[order[i]] < MgModeScore[order[j]]) {
                    temp = grp[i];
                    grp[i] = grp[j];
                    grp[j] = temp;
                    temp = order[i];
                    order[i] = order[j];
                    order[j] = temp;
                } else if (MgModeScore[order[i]] == MgModeScore[order[j]]) {
                    temp = fn_1_7394(order[i]);
                    no = fn_1_7394(order[j]);
                    if (temp < no) {
                        temp = grp[i];
                        grp[i] = grp[j];
                        grp[j] = temp;
                        temp = order[i];
                        order[i] = order[j];
                        order[j] = temp;
                    }
                }
            }
        }
    }
    HuSprGrpScaleSet(lbl_1_bss_42A, 1.0f, 1.0f);
    if (MgModeSubMode == 0) {
        HuSprScaleSet(lbl_1_bss_42A, 1, 1.0f, 1.0f);
        HuSprScaleSet(lbl_1_bss_42A, 2, 0.0f, 0.0f);
        HuSprScaleSet(lbl_1_bss_42A, 3, 0.0f, 0.0f);
    } else if (MgModeSubMode == 1) {
        HuSprScaleSet(lbl_1_bss_42A, 1, 0.0f, 0.0f);
        HuSprScaleSet(lbl_1_bss_42A, 2, 1.0f, 1.0f);
        HuSprScaleSet(lbl_1_bss_42A, 3, 0.0f, 0.0f);
    } else {
        HuSprScaleSet(lbl_1_bss_42A, 1, 0.0f, 0.0f);
        HuSprScaleSet(lbl_1_bss_42A, 2, 0.0f, 0.0f);
        HuSprScaleSet(lbl_1_bss_42A, 3, 1.0f, 1.0f);
    }
    pos.x = lbl_1_data_6D8.x;
    pos.y = lbl_1_data_6D8.y - 260.0f;
    HuSprGrpPosSet(lbl_1_bss_42A, pos.x, pos.y);
    if (MgGameNo == 3) {
        j = 0;
    } else if (MgGameNo == 5) {
        j = 1;
    } else {
        j = 2;
    }
    for (i = 0; i < 4; i++) {
        pos = lbl_1_data_6E4[j][i];
        pos.y -= 260.0f;
        fn_1_2FA0(i, pos);
    }
    for (i = 0; i < 4; i++) {
        fn_1_2F10(i, order[i]);
    }
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 7; j++) {
            HuSprScaleSet(lbl_1_bss_42A, 4 + i * 7 + j, 0.0f, 0.0f);
        }
    }
    if (MgModeSubMode == 0) {
        for (i = 0; i < 4; i++) {
            for (j = 0; j < 7; j++) {
                if (j < MgModeScore[order[i]]) {
                    HuSprScaleSet(lbl_1_bss_42A, 4 + i * 7 + j, 1.0f, 1.0f);
                }
            }
        }
    } else if (MgModeSubMode == 1) {
        for (i = 0; i < 4; i += 2) {
            for (j = 0; j < 7; j++) {
                if (j < MgModeScore[order[i]]) {
                    HuSprScaleSet(lbl_1_bss_42A, 4 + i * 7 + j, 1.0f, 1.0f);
                }
            }
        }
    } else {
        for (i = 0; i < 4; i += 2) {
            for (j = 0; j < 7; j++) {
                if (j < MgModeScore[order[i]]) {
                    HuSprScaleSet(lbl_1_bss_42A, 4 + i * 7 + j, 1.0f, 1.0f);
                    fn_1_12544(lbl_1_bss_42A, 4 + i * 7 + j, &x, &y);
                    y += 16.5f;
                    HuSprPosSet(lbl_1_bss_42A, 4 + i * 7 + j, x, y);
                }
            }
        }
    }
    HuPrcVSleep();
    if (MgGameNo == 3) {
        j = 0;
    } else if (MgGameNo == 5) {
        j = 1;
    } else {
        j = 2;
    }
    ofs = 260.0f;
    while (ofs >= 0.0f) {
        pos.x = lbl_1_data_6D8.x;
        pos.y = lbl_1_data_6D8.y - ofs;
        HuSprGrpPosSet(lbl_1_bss_42A, pos.x, pos.y);
        for (i = 0; i < 4; i++) {
            pos = lbl_1_data_6E4[j][i];
            pos.y -= ofs;
            fn_1_2FA0(i, pos);
        }
        ofs -= 6.0f;
        HuPrcVSleep();
    }
    HuSprGrpPosSet(lbl_1_bss_42A, lbl_1_data_6D8.x, lbl_1_data_6D8.y);
    if (MgGameNo == 3) {
        j = 0;
    } else if (MgGameNo == 5) {
        j = 1;
    } else {
        j = 2;
    }
    for (i = 0; i < 4; i++) {
        fn_1_2FA0(i, lbl_1_data_6E4[j][i]);
    }
    HuPrcVSleep();
    fn_1_1408(101);
    fn_1_1648(101);
    HuPrcVSleep();
    while (loopF) {
        btn = 0;
        if (playerNo >= 0) {
            btn = HuPadBtnDown[lbl_1_bss_4D4[playerNo].padNo];
        }
        if (btn & PAD_BUTTON_A) {
            loopF = FALSE;
            HuAudFXPlay(1);
        }
        HuPrcVSleep();
    }
    fn_1_1528(101);
    if (MgGameNo == 3) {
        j = 0;
    } else if (MgGameNo == 5) {
        j = 1;
    } else {
        j = 2;
    }
    temp = 300;
    ofs = 0.0f;
    while (ofs <= temp) {
        pos.x = lbl_1_data_6D8.x;
        pos.y = lbl_1_data_6D8.y - ofs;
        HuSprGrpPosSet(lbl_1_bss_42A, pos.x, pos.y);
        for (i = 0; i < 4; i++) {
            pos = lbl_1_data_6E4[j][i];
            pos.y -= ofs;
            fn_1_2FA0(i, pos);
        }
        ofs += 6.0f;
        HuPrcVSleep();
    }
    fn_1_3018();
    HuSprGrpScaleSet(lbl_1_bss_42A, 0.0f, 0.0f);
    HuPrcVSleep();
}
