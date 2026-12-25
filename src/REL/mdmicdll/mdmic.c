/* called without a prototype in this file */
#define HuAudSStreamFadeOut HuAudSStreamFadeOut_proto
#include "REL/mdmicdll.h"
#include "game/armem.h"
/* Retail calls these unprototyped (extsh on s16 arguments) */
#define HuAudFXPanning HuAudFXPanning_proto
#define HuAudFXVolSet HuAudFXVolSet_proto
#define HuAudFXPlayPan HuAudFXPlayPan_proto
#define HuAudFXPlayVolPan HuAudFXPlayVolPan_proto
#define CharFXPlay CharFXPlay_proto
#include "game/audio.h"
#undef HuAudFXPanning
#undef HuAudFXVolSet
#undef HuAudFXPlayPan
#undef HuAudFXPlayVolPan
#undef CharFXPlay
void HuAudFXPanning();
s32 HuAudFXVolSet();
int HuAudFXPlayPan();
int HuAudFXPlayVolPan();
int CharFXPlay();
#define CharMotionAMemPGet CharMotionAMemPGet_proto
#include "game/charman.h"
#undef CharMotionAMemPGet
/* compared with li 0 + cmplw: retail sees a pointer result */
void *CharMotionAMemPGet(s16 charNo);
#include "game/board/board.h"
#include "game/data.h"
#include "game/flag.h"
#include "game/gamework.h"
#include "game/memory.h"
#include "game/mgdata.h"
#include "game/pad.h"
#include "game/printfunc.h"
#include "game/wipe.h"
#include "humath.h"
#include "string.h"
#define sprintf sprintf_proto
#include "stdio.h"
#undef sprintf
int sprintf();
#include "dolphin.h"

#include "datadir_enum.h"
#undef HuAudSStreamFadeOut
int HuAudSStreamFadeOut();

/* frandmod and rand8 are called unprototyped: game/frand.h stays out of this unit */

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

/* .bss is laid out in reverse definition order */
s32 lbl_1_bss_A50[4];
HU3D_LIGHTID lbl_1_bss_A4C[2];
HUWINID lbl_1_bss_A44[4];
MDMIC_CAMERA lbl_1_bss_9F4;
MDMIC_RULE lbl_1_bss_9DC;
MDMIC_PLAYER lbl_1_bss_9A4[4];
ANIMDATA *lbl_1_bss_924[32];
HUSPR_GROUPID lbl_1_bss_900[18];
HUSPRID lbl_1_bss_888[60];
ANIMDATA *lbl_1_bss_814[29];
MDMIC_MODEL lbl_1_bss_29C[25];
s16 lbl_1_bss_298;
MDMIC_PATH lbl_1_bss_238[2];
MDMIC_PATH lbl_1_bss_1D8[2];
MDMIC_PATH lbl_1_bss_118[4];
HUWINID lbl_1_bss_114[2];
HuVecF lbl_1_bss_E4[4];
HuVecF lbl_1_bss_B4[4];
HuVecF lbl_1_bss_9C[2];
float lbl_1_bss_90[3];
HuVecF lbl_1_bss_60[4];
float lbl_1_bss_48[6];
s16 lbl_1_bss_44;
s16 lbl_1_bss_42;
s16 lbl_1_bss_40;
OMOBJ *lbl_1_bss_3C;
OMOBJ *lbl_1_bss_38;
OMOBJ *lbl_1_bss_34;
s16 lbl_1_bss_30;
s16 lbl_1_bss_2E;
s16 lbl_1_bss_2C;
s16 lbl_1_bss_2A;
s16 lbl_1_bss_28;
OMOBJ *lbl_1_bss_24;
OMOBJ *lbl_1_bss_1C[2];
OMOBJ *lbl_1_bss_18;
OMOBJ *lbl_1_bss_14;
OMOBJ *lbl_1_bss_10;
OMOBJ *lbl_1_bss_C;
OMOBJ *lbl_1_bss_8;
OMOBJ *lbl_1_bss_4;
OMOBJMAN *lbl_1_bss_0;

/* .data */
s32 lbl_1_data_0 = -1;
s16 lbl_1_data_4[4][4] = {
    { 0, 1, 2, 3 },
    { 1, 0, 2, 3 },
    { 2, 0, 1, 3 },
    { 3, 0, 1, 2 },
};
s32 lbl_1_data_24[32] = {
    DATANUM(DATA_mdmic, 21), DATANUM(DATA_mdmic, 4), DATANUM(DATA_mdmic, 5), DATANUM(DATA_mdmic, 6),
    DATANUM(DATA_mdmic, 7), DATANUM(DATA_mdmic, 8), DATANUM(DATA_mdmic, 9), DATANUM(DATA_mdmic, 10),
    DATANUM(DATA_mdmic, 11), DATANUM(DATA_mdmic, 16), DATANUM(DATA_mdmic, 17), DATANUM(DATA_mdmic, 18),
    DATANUM(DATA_mdmic, 25), DATANUM(DATA_mdmic, 25), DATANUM(DATA_mdmic, 25), DATANUM(DATA_mdmic, 23),
    DATANUM(DATA_mdmic, 24), DATANUM(DATA_mdmic, 25), DATANUM(DATA_mdmic, 25), DATANUM(DATA_mdmic, 25),
    DATANUM(DATA_mdmic, 25), DATANUM(DATA_mdmic, 20), DATANUM(DATA_mdmic, 13), DATANUM(DATA_mdmic, 12),
    DATANUM(DATA_mdmic, 14), DATANUM(DATA_mdmic, 15), DATANUM(DATA_mdmic, 25), DATANUM(DATA_mdmic, 25),
    DATANUM(DATA_mdmic, 25), DATANUM(DATA_mdmic, 25), DATANUM(DATA_mdmic, 54), DATANUM(DATA_mdmic, 22),
};
s16 lbl_1_data_A4[18] = {
    2, 8, 6, 4, 2, 2, 2, 2, 4, 4, 4, 4, 5, 2, 4, 4, 1, 9,
};
MDMIC_SPRDATA lbl_1_data_C8[60] = {
    { 0, 0, 0, 10, 0, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f },
    { 1, 0, 15, 0, 0, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f },
    { 1, 1, 15, 0, 1, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f },
    { 1, 2, 15, 0, 2, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f },
    { 1, 3, 16, 1, 0, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f },
    { 1, 4, 16, 1, 0, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f },
    { 1, 5, 16, 1, 0, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f },
    { 2, 0, 21, 0, 0, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f },
    { 2, 1, 21, 0, 2, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f },
    { 2, 2, 21, 0, 5, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f },
    { 2, 3, 21, 0, 7, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f },
    { 2, 4, 21, 0, 4, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f },
    { 2, 5, 21, 0, 6, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f },
    { 3, 0, 22, 0, 0, 0.0f, 0.0f, 0.8f, 0.8f, 0.0f },
    { 3, 1, 22, 0, 0, 0.0f, 0.0f, 0.8f, 0.8f, 0.0f },
    { 3, 2, 22, 0, 0, 0.0f, 0.0f, 0.8f, 0.8f, 0.0f },
    { 3, 3, 22, 0, 0, 0.0f, 0.0f, 0.8f, 0.8f, 0.0f },
    { 4, 0, 22, 9, 0, 22.0f, -24.0f, 1.0f, 1.0f, 0.0f },
    { 4, 1, 23, 10, 0, 22.0f, -24.0f, 1.0f, 1.0f, 0.0f },
    { 5, 0, 22, 9, 0, 22.0f, -24.0f, 1.0f, 1.0f, 0.0f },
    { 5, 1, 23, 10, 0, 22.0f, -24.0f, 1.0f, 1.0f, 0.0f },
    { 6, 0, 22, 9, 0, 22.0f, -24.0f, 1.0f, 1.0f, 0.0f },
    { 6, 1, 23, 10, 0, 22.0f, -24.0f, 1.0f, 1.0f, 0.0f },
    { 7, 0, 22, 9, 0, 22.0f, -24.0f, 1.0f, 1.0f, 0.0f },
    { 7, 1, 23, 10, 0, 22.0f, -24.0f, 1.0f, 1.0f, 0.0f },
    { 8, 0, 25, 9, 0, -44.0f, 24.0f, 1.0f, 1.0f, 0.0f },
    { 8, 1, 24, 9, 10, -25.0f, 25.0f, 0.8f, 0.8f, 0.0f },
    { 8, 2, 24, 9, 0, -4.0f, 24.0f, 0.9f, 0.9f, 0.0f },
    { 8, 3, 23, 10, 1, -22.0f, 24.0f, 1.0f, 1.0f, 0.0f },
    { 9, 0, 25, 9, 0, -44.0f, 24.0f, 1.0f, 1.0f, 0.0f },
    { 9, 1, 24, 9, 10, -25.0f, 25.0f, 0.8f, 0.8f, 0.0f },
    { 9, 2, 24, 9, 0, -4.0f, 24.0f, 0.9f, 0.9f, 0.0f },
    { 9, 3, 23, 10, 1, -22.0f, 24.0f, 1.0f, 1.0f, 0.0f },
    { 10, 0, 25, 9, 0, -44.0f, 24.0f, 1.0f, 1.0f, 0.0f },
    { 10, 1, 24, 9, 10, -25.0f, 25.0f, 0.8f, 0.8f, 0.0f },
    { 10, 2, 24, 9, 0, -4.0f, 24.0f, 0.9f, 0.9f, 0.0f },
    { 10, 3, 23, 10, 1, -22.0f, 24.0f, 1.0f, 1.0f, 0.0f },
    { 11, 0, 25, 9, 0, -44.0f, 24.0f, 1.0f, 1.0f, 0.0f },
    { 11, 1, 24, 9, 10, -25.0f, 25.0f, 0.8f, 0.8f, 0.0f },
    { 11, 2, 24, 9, 0, -4.0f, 24.0f, 0.9f, 0.9f, 0.0f },
    { 11, 3, 23, 10, 1, -22.0f, 24.0f, 1.0f, 1.0f, 0.0f },
    { 12, 0, 27, 9, 0, -125.0f, 0.0f, 1.0f, 1.0f, 0.0f },
    { 12, 1, 27, 9, 0, -85.0f, 0.0f, 1.0f, 1.0f, 0.0f },
    { 12, 2, 27, 9, 0, -5.0f, 0.0f, 1.0f, 1.0f, 0.0f },
    { 12, 3, 27, 9, 0, 35.0f, 0.0f, 1.0f, 1.0f, 0.0f },
    { 12, 4, 26, 10, 0, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f },
    { 13, 0, 28, 10, 0, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f },
    { 17, 0, 9, 11, 0, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f },
    { 17, 1, 11, 10, 0, -56.0f, 0.0f, 1.0f, 1.0f, 0.0f },
    { 17, 2, 10, 10, 0, -40.0f, 0.0f, 1.0f, 1.0f, 0.0f },
    { 17, 3, 10, 10, 10, -24.0f, 0.0f, 1.0f, 1.0f, 0.0f },
    { 17, 4, 10, 10, 0, -8.0f, 0.0f, 1.0f, 1.0f, 0.0f },
    { 17, 5, 10, 10, 0, 8.0f, 0.0f, 1.0f, 1.0f, 0.0f },
    { 17, 6, 10, 10, 11, 24.0f, 0.0f, 1.0f, 1.0f, 0.0f },
    { 17, 7, 10, 10, 0, 40.0f, 0.0f, 1.0f, 1.0f, 0.0f },
    { 17, 8, 10, 10, 0, 56.0f, 0.0f, 1.0f, 1.0f, 0.0f },
    { 16, 0, 30, 0, 0, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f },
    { 0, 1, 31, 0, 0, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f },
    { 1, 6, 16, 1, 0, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f },
    { 1, 7, 16, 1, 0, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f },
};
s32 lbl_1_data_848[29] = {
    DATANUM(DATA_mdmic, 29), DATANUM(DATA_mdmic, 30), DATANUM(DATA_mdmic, 31), DATANUM(DATA_mdmic, 32),
    DATANUM(DATA_mdmic, 33), DATANUM(DATA_mdmic, 34), DATANUM(DATA_mdmic, 35), DATANUM(DATA_mdmic, 36),
    DATANUM(DATA_mdmic, 37), DATANUM(DATA_mdmic, 38), DATANUM(DATA_mdmic, 39), DATANUM(DATA_mdmic, 40),
    DATANUM(DATA_mdmic, 41), DATANUM(DATA_mdmic, 42), DATANUM(DATA_mdmic, 43), DATANUM(DATA_mdmic, 44),
    DATANUM(DATA_mdmic, 45), DATANUM(DATA_mdmic, 46), DATANUM(DATA_mdmic, 27), DATANUM(DATA_mdmic, 28),
    DATANUM(DATA_mdmic, 47), DATANUM(DATA_mdmic, 48), DATANUM(DATA_mdmic, 49), DATANUM(DATA_mdmic, 50),
    DATANUM(DATA_mdmic, 51), DATANUM(DATA_mdmic, 52), DATANUM(DATA_mdmic, 53), DATANUM(DATA_mdmic, 55),
    DATANUM(DATA_mdmic, 56),
};
HuVecF lbl_1_data_8BC[80] = {
    { 0.0f, 275.0f, 0.0f },
    { -140.0f, 275.0f, 0.0f },
    { 0.0f, 275.0f, 0.0f },
    { 140.0f, 275.0f, 0.0f },
    { 40.0f, 225.0f, 0.0f },
    { 120.0f, 325.0f, 0.0f },
    { 200.0f, 225.0f, 0.0f },
    { -140.0f, 275.0f, 0.0f },
    { 0.0f, 275.0f, 0.0f },
    { 140.0f, 275.0f, 0.0f },
    { 40.0f, 275.0f, 0.0f },
    { 120.0f, 275.0f, 0.0f },
    { 200.0f, 275.0f, 0.0f },
    { 0.0f, 275.0f, -800.0f },
    { -195.0f, 380.0f, 0.0f },
    { -65.0f, 380.0f, 0.0f },
    { 65.0f, 380.0f, 0.0f },
    { 195.0f, 380.0f, 0.0f },
    { -130.0f, 240.0f, 0.0f },
    { 0.0f, 240.0f, 0.0f },
    { 130.0f, 240.0f, 0.0f },
    { -195.0f, 100.0f, 0.0f },
    { -65.0f, 100.0f, 0.0f },
    { 65.0f, 100.0f, 0.0f },
    { 195.0f, 100.0f, 0.0f },
    { -180.0f, 65.0f, 0.0f },
    { -60.0f, 65.0f, 0.0f },
    { 60.0f, 65.0f, 0.0f },
    { 180.0f, 65.0f, 0.0f },
    { -180.0f, 125.0f, 0.0f },
    { -60.0f, 125.0f, 0.0f },
    { 60.0f, 125.0f, 0.0f },
    { 180.0f, 125.0f, 0.0f },
    { -180.0f, 275.0f, 0.0f },
    { -60.0f, 275.0f, 0.0f },
    { 60.0f, 275.0f, 0.0f },
    { 180.0f, 275.0f, 0.0f },
    { -320.0f, 375.0f, 0.0f },
    { -340.0f, 240.0f, 0.0f },
    { 340.0f, 375.0f, 0.0f },
    { 340.0f, 240.0f, 0.0f },
    { -225.0f, 300.0f, 0.0f },
    { -75.0f, 300.0f, 0.0f },
    { 75.0f, 300.0f, 0.0f },
    { 225.0f, 300.0f, 0.0f },
    { -180.0f, 175.0f, 0.0f },
    { -60.0f, 175.0f, 0.0f },
    { 60.0f, 175.0f, 0.0f },
    { 180.0f, 175.0f, 0.0f },
    { -220.0f, 175.0f, 0.0f },
    { -20.0f, 175.0f, 0.0f },
    { 100.0f, 175.0f, 0.0f },
    { 220.0f, 175.0f, 0.0f },
    { -220.0f, 65.0f, 0.0f },
    { -20.0f, 65.0f, 0.0f },
    { 100.0f, 65.0f, 0.0f },
    { 220.0f, 65.0f, 0.0f },
    { -220.0f, 125.0f, 0.0f },
    { -20.0f, 125.0f, 0.0f },
    { 100.0f, 125.0f, 0.0f },
    { 220.0f, 125.0f, 0.0f },
    { -160.0f, 0.0f, 0.0f },
    { 160.0f, 0.0f, 0.0f },
    { -225.0f, 275.0f, 0.0f },
    { -75.0f, 275.0f, 0.0f },
    { 75.0f, 275.0f, 0.0f },
    { 225.0f, 275.0f, 0.0f },
    { -160.0f, 325.0f, 0.0f },
    { -80.0f, 225.0f, 0.0f },
    { 0.0f, 325.0f, 0.0f },
    { 80.0f, 225.0f, 0.0f },
    { 160.0f, 325.0f, 0.0f },
    { -160.0f, 275.0f, 0.0f },
    { -80.0f, 275.0f, 0.0f },
    { 0.0f, 275.0f, 0.0f },
    { 80.0f, 275.0f, 0.0f },
    { 160.0f, 275.0f, 0.0f },
    { -120.0f, 175.0f, 0.0f },
    { 0.0f, 175.0f, 0.0f },
    { 120.0f, 175.0f, 0.0f },
};
s32 lbl_1_data_C7C = -1;

void MdMicWinCallback(HUWINID winId, u32 mess, s16 no)
{
    s32 messTbl[1] = { -1 };
    s32 seTbl[16] = {
        0x3B5, 0x3B6, 0x3B7, 0x3B8, 0x3B9, 0x3BA, 0x3BB, -1,
        0x3AD, 0x3AE, 0x3AF, 0x3B0, 0x3B1, 0x3B2, 0x3B3, -1
    };
    s16 i;
    no--;
    OSReport("# ========== win callback :: %d\n", no);
    if (lbl_1_data_C7C != mess) {
        lbl_1_data_C7C = mess;
        for (i = 0;; i++) {
            if (messTbl[i] == -1) {
                HuAudFXPlay(seTbl[no]);
                break;
            }
            if (mess == messTbl[i]) {
                if (no >= 8) {
                    HuAudFXPlayPan(seTbl[no], 80);
                } else {
                    HuAudFXPlayPan(seTbl[no], 48);
                }
                break;
            }
        }
    }
}

/* .data: after the strings of MdMicWinCallback */
s16 lbl_1_data_CA2[3] = { 0 };
s16 lbl_1_data_CA8[6] = { 0 };
s32 lbl_1_data_CB4[3] = { 0 };

void MdMicUnlockInit(void)
{
    lbl_1_bss_2C = 0;
    lbl_1_bss_2E = 0;
    if (GWBankFlagGet(2)) {
        lbl_1_bss_2C = 1;
    }
    if (GWBankFlagGet(3)) {
        lbl_1_bss_2E = 1;
    }
    lbl_1_data_CA2[0] = 1;
    lbl_1_data_CA2[1] = 1;
    lbl_1_data_CA2[2] = 0;
    if (GWBankFlagGet(52)) {
        lbl_1_data_CA2[2] = 1;
    }
    lbl_1_data_CB4[0] = GWMikeActRecordGet(0);
    lbl_1_data_CB4[1] = GWMikeActRecordGet(1);
    lbl_1_data_CB4[2] = GWMikeActRecordGet(2);
    lbl_1_data_CA8[0] = 1;
    lbl_1_data_CA8[1] = 1;
    lbl_1_data_CA8[2] = 1;
    lbl_1_data_CA8[3] = 1;
    lbl_1_data_CA8[4] = 1;
}

void MdMicCharDataLoad(void)
{
    s16 i;
    s32 statId;
    for (i = 0; i < 4; i++) {
        if (CharMotionAMemPGet(GwPlayer[i].charNo) == NULL) {
            break;
        }
    }
    if (i != 4) {
        CharDataClose(-1);
        for (i = 0; i < 4; i++) {
            statId = HuDataDirReadAsync(CharDataDirTbl[GwPlayer[i].charNo][4]);
            if (statId != -1) {
                while (HuDataGetAsyncStat(statId) == 0) {
                    HuPrcVSleep();
                }
            }
            CharMotionInit(GwPlayer[i].charNo);
            HuDataDirClose(CharDataDirTbl[GwPlayer[i].charNo][4]);
        }
    }
}

void MdMicReadProc(void)
{
    s32 dirTbl[3] = { DATA_micquiz, DATA_mikeact, DATA_inst };
    s32 statId;
    s32 i;
    MdMicCharDataLoad();
    statId = HuDataDirReadAsync(dirTbl[lbl_1_bss_9DC.modeNo]);
    if (statId != -1) {
        while (HuDataGetAsyncStat(statId) == 0) {
            HuPrcVSleep();
        }
    }
    if (lbl_1_bss_9DC.modeNo == 0) {
        HuAR_MRAMtoARAM(dirTbl[lbl_1_bss_9DC.modeNo]);
        while (HuARDMACheck()) {
            HuPrcVSleep();
        }
        HuDataDirClose(dirTbl[lbl_1_bss_9DC.modeNo]);
    }
    if (lbl_1_bss_9DC.modeNo == 1) {
        for (i = 0; i < 4; i++) {
            statId = HuDataDirReadAsync(CharDataDirTbl[GwPlayer[i].charNo][2]);
            if (statId != -1) {
                while (HuDataGetAsyncStat(statId) == 0) {
                    HuPrcVSleep();
                }
            }
            HuAR_MRAMtoARAM(CharDataDirTbl[GwPlayer[i].charNo][2]);
            while (HuARDMACheck()) {
                HuPrcVSleep();
            }
            HuDataDirClose(CharDataDirTbl[GwPlayer[i].charNo][2]);
        }
    }
    lbl_1_bss_30 = 1;
    HuPrcEnd();
    while (1) {
        HuPrcVSleep();
    }
}

void MdMicReadInit(void)
{
    lbl_1_bss_30 = 0;
    OSReport("\n>>>>>>>>>> mdmicdll :: READ INIT!! <<<<<<<<<<\n");
    OSReport("0x%x :: _effect\n", _effect);
    OSReport("0x%x :: _gamemes\n", _gamemes);
    OSReport("0x%x :: _mgconst\n", _mgconst);
    OSReport("0x%x :: _win\n", _win);
    HuAMemDump();
    OSReport("\n");
    HuDataDirClose(DATA_mdmic);
    HuPrcChildCreate(MdMicReadProc, 0x100, 0x4000, 0, lbl_1_bss_0);
}

void MdMicGameWorkSet(void)
{
    s16 i;
    if (lbl_1_bss_9DC.modeNo == 2) {
        lbl_1_bss_9A4[lbl_1_data_4[lbl_1_bss_9DC.teamNo][0]].unk2 = 0;
        lbl_1_bss_9A4[lbl_1_data_4[lbl_1_bss_9DC.teamNo][1]].unk2 = 1;
        lbl_1_bss_9A4[lbl_1_data_4[lbl_1_bss_9DC.teamNo][2]].unk2 = 1;
        lbl_1_bss_9A4[lbl_1_data_4[lbl_1_bss_9DC.teamNo][3]].unk2 = 1;
    } else {
        lbl_1_bss_9A4[lbl_1_data_4[lbl_1_bss_9DC.teamNo][0]].unk2 = 0;
        lbl_1_bss_9A4[lbl_1_data_4[lbl_1_bss_9DC.teamNo][1]].unk2 = 0;
        lbl_1_bss_9A4[lbl_1_data_4[lbl_1_bss_9DC.teamNo][2]].unk2 = 0;
        lbl_1_bss_9A4[lbl_1_data_4[lbl_1_bss_9DC.teamNo][3]].unk2 = 0;
    }
    for (i = 0; i < 4; i++) {
        GwPlayer[i].comF = lbl_1_bss_9A4[i].com;
        GwPlayer[i].comDif = lbl_1_bss_9A4[i].comDif;
        GwPlayer[i].charNo = lbl_1_bss_9A4[i].charNo;
        GwPlayer[i].padNo = lbl_1_bss_9A4[i].padNo;
        GwPlayer[i].team = lbl_1_bss_9A4[i].unk2;
    }
    for (i = 0; i < 4; i++) {
        GwPlayerConf[i].type = GwPlayer[i].comF;
        GwPlayerConf[i].comDif = GwPlayer[i].comDif;
        GwPlayerConf[i].charNo = GwPlayer[i].charNo;
        GwPlayerConf[i].padNo = GwPlayer[i].padNo;
        GwPlayerConf[i].grpNo = GwPlayer[i].team;
    }
}

/* .data: after the strings of MdMicReadInit */
s16 lbl_1_data_D36[5] = { 665, 666, 667, 669, 670 };

void MdMicOvlGoto(void)
{
    OMOVLHIS *his;
    s32 mgNo;
    do {
        HuPrcVSleep();
    } while (lbl_1_bss_30 == 0);
    his = omOvlHisGet(0);
    omOvlHisChg(0, his->ovl, 1, lbl_1_bss_9DC.modeNo);
    OSReport("\n>>>>>>>>>> mdmicdll :: READ END!! <<<<<<<<<<\n");
    OSReport("0x%x :: _effect\n", _effect);
    OSReport("0x%x :: _gamemes\n", _gamemes);
    OSReport("0x%x :: _mgconst\n", _mgconst);
    OSReport("0x%x :: _win\n", _win);
    HuAMemDump();
    OSReport("\n");
    if (lbl_1_bss_9DC.modeNo == 0) {
        omOvlCallEx(DLL_micquizdll, 1, 0, 0);
    } else if (lbl_1_bss_9DC.modeNo == 1) {
        switch (lbl_1_bss_9DC.itemNo) {
            case 0:
                GwSystem.subGameNo = 0;
                break;
            case 1:
                GwSystem.subGameNo = 1;
                break;
            case 2:
                GwSystem.subGameNo = 2;
                break;
        }
        omOvlCallEx(DLL_mikeactdll, 1, 0, 0);
    } else if (lbl_1_bss_9DC.modeNo == 2) {
        MgInstExitF = TRUE;
        MgPauseExitF = TRUE;
        _SetFlag(0x30001);
        _SetFlag(0x30004);
        GwMgTime = 0;
        GwSystem.mgInstDispF = 1;
        mgNo = lbl_1_data_D36[lbl_1_bss_9DC.itemNo];
        GWMgUnlockSet(mgNo);
        GwSystem.mgNo = mgNo - 601;
        omOvlCallEx(DLL_instdll, 1, 0, 0);
    }
}

void MdMicARamDump(void)
{
    s16 i;
    HuARDirFree(DATA_micquiz);
    HuDataDirClose(DATA_mikeact);
    HuDataDirClose(DATA_inst);
    for (i = 0; i < 14; i++) {
        HuARDirFree(CharDataDirTbl[i][2]);
    }
    OSReport(">>>>>>>>>> mdmicdll :: objsetup!! <<<<<<<<<<\n");
    OSReport("0x%x :: _effect\n", _effect);
    OSReport("0x%x :: _gamemes\n", _gamemes);
    OSReport("0x%x :: _mgconst\n", _mgconst);
    OSReport("0x%x :: _win\n", _win);
    HuAMemDump();
    OSReport("\n");
}

void MdMicARamFree(void)
{
    s16 i;
    CharDataClose(-1);
    HuARDirFree(DATA_micquiz);
    HuDataDirClose(DATA_mikeact);
    HuDataDirClose(DATA_inst);
    for (i = 0; i < 14; i++) {
        HuARDirFree(CharDataDirTbl[i][2]);
    }
    OSReport("\n>>>>>>>>>> mdmicdll :: dllreturn!! <<<<<<<<<<\n");
    OSReport("0x%x :: _effect\n", _effect);
    OSReport("0x%x :: _gamemes\n", _gamemes);
    OSReport("0x%x :: _mgconst\n", _mgconst);
    OSReport("0x%x :: _win\n", _win);
    HuAMemDump();
    OSReport("\n");
}

float MdMicBezier(float a, float b, float c, float t)
{
    float u = 1.0f - t;
    return c * (t * t) + (a * (u * u) + 2.0f * (b * (u * t)));
}

void MdMicBezierV(HuVecF *out, float t, HuVecF *a, HuVecF *b, HuVecF *c)
{
    out->x = MdMicBezier(a->x, b->x, c->x, t);
    out->y = MdMicBezier(a->y, b->y, c->y, t);
    out->z = MdMicBezier(a->z, b->z, c->z, t);
}

float MdMicSmooth(float cur, float target, float speed)
{
    if (cur == target) {
        return target;
    }
    return (target + cur * (speed - 1.0f)) / speed;
}

void MdMicSmoothV(HuVecF *cur, HuVecF *target, float speed)
{
    cur->x = MdMicSmooth(cur->x, target->x, speed);
    cur->y = MdMicSmooth(cur->y, target->y, speed);
    cur->z = MdMicSmooth(cur->z, target->z, speed);
}

float MdMicSinLerp90(float start, float end, float time, float maxTime)
{
    if (time <= 0.0f) {
        return start;
    }
    if (time >= maxTime) {
        return end;
    }
    return start + (end - start) * HuSin((90.0f / maxTime) * time);
}

float MdMicLerp(float start, float end, float time, float maxTime)
{
    if (time <= 0.0f) {
        return start;
    }
    if (time >= maxTime) {
        return end;
    }
    return start + (time / maxTime) * (end - start);
}

void MdMicModelMoveLook(HU3D_MODELID mdlId, HuVecF *start, HuVecF *end, float time, float maxTime)
{
    HuVecF pos;
    HuVecF rot;
    HuVecF newPos;
    HuVecF newRot;
    Hu3DModelPosGet(mdlId, &pos);
    Hu3DModelRotGet(mdlId, &rot);
    newPos.x = MdMicLerp(start->x, end->x, time, maxTime);
    newPos.y = MdMicLerp(start->y, end->y, time, maxTime);
    newPos.z = MdMicLerp(start->z, end->z, time, maxTime);
    pos.x -= newPos.x;
    pos.z -= newPos.z;
    newRot.y = -HuAtan(pos.x, -pos.z);
    if (rot.y - newRot.y > 180.0f) {
        rot.y -= 360.0f;
    } else if (rot.y - newRot.y < -180.0f) {
        rot.y += 360.0f;
    }
    newRot.x = rot.x;
    newRot.y = MdMicSmooth(rot.y, newRot.y, 10.0f);
    newRot.z = rot.z;
    Hu3DModelPosSetV(mdlId, &newPos);
    Hu3DModelRotSetV(mdlId, &newRot);
}

void MdMicModelRotTurn(HU3D_MODELID mdlId, float rotY)
{
    HuVecF rot;
    HuVecF newRot;
    Hu3DModelRotGet(mdlId, &rot);
    newRot.y = rotY;
    if (rot.y - newRot.y > 180.0f) {
        rot.y -= 360.0f;
    } else if (rot.y - newRot.y < -180.0f) {
        rot.y += 360.0f;
    }
    newRot.x = rot.x;
    newRot.y = MdMicSmooth(rot.y, newRot.y, 10.0f);
    newRot.z = rot.z;
    Hu3DModelRotSetV(mdlId, &newRot);
}

void MdMicModelMoveTurn(HU3D_MODELID mdlId, HuVecF *start, HuVecF *end, float time, float maxTime, float rotY)
{
    if (time <= maxTime) {
        MdMicModelMoveLook(mdlId, start, end, time, maxTime);
    } else {
        MdMicModelRotTurn(mdlId, rotY);
    }
}

float MdMicSinLerp180(float start, float end, float time, float maxTime)
{
    if (time <= 0.0f || time >= maxTime) {
        return start;
    }
    return start + (end - start) * HuSin((180.0f / maxTime) * time);
}

void MdMicModelBezierMove(HU3D_MODELID mdlId, HuVecF *a, HuVecF *b, HuVecF *c, float time, float maxTime)
{
    float t;
    HuVecF pos;
    HuVecF ofs;
    HuVecF rot;
    t = MdMicLerp(0.0f, 1.0f, time, maxTime);
    MdMicBezierV(&pos, t, a, b, c);
    Hu3DModelPosGet(mdlId, &ofs);
    Hu3DModelRotGet(mdlId, &rot);
    ofs.x -= pos.x;
    ofs.z -= pos.z;
    ofs.y = -HuAtan(ofs.x, -ofs.z);
    if (rot.y - ofs.y > 180.0f) {
        rot.y -= 360.0f;
    } else if (rot.y - ofs.y < -180.0f) {
        rot.y += 360.0f;
    }
    rot.y = MdMicSmooth(rot.y, ofs.y, 10.0f);
    Hu3DModelPosSet(mdlId, pos.x, pos.y, pos.z);
    Hu3DModelRotSet(mdlId, 0.0f, rot.y, 0.0f);
}

void MdMicPlayerInit(void)
{
    s16 i;
    MDMIC_PLAYER *player;
    for (i = 0, player = lbl_1_bss_9A4; i < 4; i++, player++) {
        player->state = 0;
        player->unk2 = 0;
        player->comDif = 0;
        player->charNo = i;
        player->padNo = i;
    }
}

void MdMicPlayerComSet(void)
{
    s16 num = lbl_1_bss_9DC.playerNum;
    s16 i;
    MDMIC_PLAYER *player;
    lbl_1_bss_9A4[0].com = 0;
    num--;
    for (i = 1, player = &lbl_1_bss_9A4[1]; i < 4; i++, player++) {
        if (num > 0 && HuPadStatGet(i) == 0) {
            player->com = 0;
            num--;
        } else {
            player->com = 1;
        }
    }
}

void MdMicCameraJump(MDMIC_CAMERA *camera)
{
    memcpy(&camera->center, &camera->centerEnd, sizeof(HuVecF));
    memcpy(&camera->rot, &camera->rotEnd, sizeof(HuVecF));
    camera->zoom = camera->zoomEnd;
}

void MdMicCameraStop(MDMIC_CAMERA *camera)
{
    memcpy(&camera->centerEnd, &camera->center, sizeof(HuVecF));
    memcpy(&camera->rotEnd, &camera->rot, sizeof(HuVecF));
    camera->zoomEnd = camera->zoom;
}

void MdMicCameraSmooth(MDMIC_CAMERA *camera, float speed)
{
    MdMicSmoothV(&camera->center, &camera->centerEnd, speed);
    MdMicSmoothV(&camera->rot, &camera->rotEnd, speed);
    camera->zoom = MdMicSmooth(camera->zoom, camera->zoomEnd, speed);
}

void MdMicCameraFuncSet(MDMIC_CAMERA_FUNC func)
{
    lbl_1_bss_9F4.func = func;
}

void MdMicCameraDebug(OMOBJ *obj, MDMIC_CAMERA *camera)
{
    float stkX = HuPadStkX[0];
    float stkY = -HuPadStkY[0];
    float subY = -HuPadSubStkY[0];
    float subX = HuPadSubStkX[0];
    float dx;
    float dz;
    camera->rotEnd.x += 0.02f * subY;
    if (camera->rotEnd.x > 85.0f) {
        camera->rotEnd.x = 85.0f;
    }
    if (camera->rotEnd.x < -85.0f) {
        camera->rotEnd.x = -85.0f;
    }
    camera->rotEnd.y += 0.02f * subX;
    if (HuPadBtn[0] & PAD_TRIGGER_L) {
        camera->centerEnd.y -= 0.25f * stkY;
    } else if (HuPadBtn[0] & PAD_TRIGGER_R) {
        camera->zoomEnd += 0.25f * stkY;
        if (camera->zoomEnd < 5.0f) {
            camera->zoomEnd = 5.0f;
        }
    } else {
        dx = stkX * HuSin(90.0f + camera->rot.y) + stkY * HuSin(camera->rot.y);
        dz = stkX * HuCos(90.0f + camera->rot.y) + stkY * HuCos(camera->rot.y);
        camera->centerEnd.x += 0.25f * dx;
        camera->centerEnd.z += 0.25f * dz;
    }
    MdMicCameraSmooth(camera, 15.0f);
    print8(16, 110, 1.0f, "-----===== CAMERA TEST =====-----");
    print8(16, 120, 1.0f, "CENTER : %.2f, %.2f, %.2f", camera->center.x, camera->center.y, camera->center.z);
    print8(16, 130, 1.0f, "ROT    : %.2f, %.2f, %.2f", camera->rot.x, camera->rot.y, camera->rot.z);
    print8(16, 140, 1.0f, "ZOOM   : %.2f", camera->zoom);
}

/* .data: after the strings of MdMicCameraDebug */
s16 lbl_1_data_E32[3] = { -1, -1, 0 };
s32 lbl_1_data_E38[3] = { -1, -1, -1 };

void MdMicCameraFuncCall(OMOBJ *obj, MDMIC_CAMERA *camera)
{
    if (camera->func) {
        camera->func(obj, camera);
    }
}

void MdMicCameraUpdate(OMOBJ *obj)
{
    MDMIC_CAMERA *camera = &lbl_1_bss_9F4;
    MdMicCameraFuncCall(obj, camera);
    Center.x = camera->center.x;
    Center.y = camera->center.y;
    Center.z = camera->center.z;
    CRot.x = camera->rot.x;
    CRot.y = camera->rot.y;
    CRot.z = camera->rot.z;
    CZoom = camera->zoom;
    omOutView(obj);
}

void MdMicCameraInit(MDMIC_CAMERA_FUNC func)
{
    MDMIC_CAMERA *camera = &lbl_1_bss_9F4;
    Hu3DCameraCreate(HU3D_CAM0);
    Hu3DCameraPerspectiveSet(HU3D_CAM0, 30.0f, 10.0f, 10000.0f, 1.2f);
    Hu3DCameraViewportSet(HU3D_CAM0, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    memset(camera, 0, sizeof(MDMIC_CAMERA));
    camera->func = func;
    camera->center.x = 0.0f;
    camera->center.y = 65.0f;
    camera->center.z = -800.0f;
    camera->rot.x = -7.25f;
    camera->rot.y = 0.0f;
    camera->rot.z = 0.0f;
    if (lbl_1_bss_28 == 0) {
        camera->zoom = 2650.0f;
    } else {
        camera->zoom = 2150.0f;
    }
    camera->obj = omAddObjEx(lbl_1_bss_0, 0x7FDA, 0, 0, -1, MdMicCameraUpdate);
}

void MdMicCameraKill(void)
{
    MDMIC_CAMERA *camera = &lbl_1_bss_9F4;
    Hu3DCameraKill(HU3D_CAM0);
    if (camera->obj) {
        omDelObjEx(lbl_1_bss_0, camera->obj);
    }
    camera->obj = NULL;
}

void MdMicLightInit(void)
{
    lbl_1_bss_A4C[0] = Hu3DGLightCreate(0.0f, 1.0f, 1.0f, 0.0f, -1.0f, -1.0f, 255, 255, 255);
    Hu3DGLightInfinitytSet(lbl_1_bss_A4C[0]);
    Hu3DGLightStaticSet(lbl_1_bss_A4C[0], TRUE);
    lbl_1_bss_A4C[1] = Hu3DGLightCreate(-1.0f, 1.0f, -1.0f, 1.0f, -1.0f, -1.0f, 255, 255, 255);
    Hu3DGLightInfinitytSet(lbl_1_bss_A4C[1]);
    Hu3DGLightStaticSet(lbl_1_bss_A4C[1], TRUE);
}

void MdMicLightKill(void)
{
    Hu3DGLightKill(lbl_1_bss_A4C[0]);
    Hu3DGLightKill(lbl_1_bss_A4C[1]);
}

void MdMicWinOpen(s16 winNo)
{
    if (winNo == 0) {
        HuWinDispOn(lbl_1_bss_A44[winNo]);
    } else {
        HuWinExOpen(lbl_1_bss_A44[winNo]);
    }
}

void MdMicWinClose(s16 winNo)
{
    if (winNo == 0) {
        HuWinDispOff(lbl_1_bss_A44[winNo]);
    } else {
        HuWinExClose(lbl_1_bss_A44[winNo]);
    }
}

void MdMicWinWait(s16 winNo)
{
    HuWinMesWait(lbl_1_bss_A44[winNo]);
}

s16 MdMicWinChoiceGet(s16 winNo, s16 mode)
{
    s16 choice = 0;
    if (mode == 1) {
        HuWinAttrSet(lbl_1_bss_A44[winNo], HUWIN_ATTR_NOCANCEL);
    } else {
        HuWinAttrReset(lbl_1_bss_A44[winNo], HUWIN_ATTR_NOCANCEL);
    }
    choice = HuWinChoiceGet(lbl_1_bss_A44[winNo], -1);
    if (mode == 2 && choice == -1) {
        choice = 1;
    }
    return choice;
}

void MdMicWinMesSet(s16 winNo, s32 mess, s16 speed)
{
    HuWinAttrSet(lbl_1_bss_A44[winNo], HUWIN_ATTR_ALIGN_CENTER);
    HuWinMesSet(lbl_1_bss_A44[winNo], mess);
    HuWinMesSpeedSet(lbl_1_bss_A44[winNo], speed);
    if (lbl_1_data_C7C != mess) {
        lbl_1_data_C7C = -1;
    }
}

void MdMicWinInsertMesSet(s16 winNo, s32 mess, s16 insertNo)
{
    HuWinHomeClear(lbl_1_bss_A44[winNo]);
    HuWinInsertMesSet(lbl_1_bss_A44[winNo], mess, insertNo);
}

void MdMicWinInit(void)
{
    s16 i;
    HuWinInit(1);
    lbl_1_bss_A44[0] = HuWinExCreateFrame(16.0f, 337.0f, 544, 42, -1, 0);
    HuWinDispOff(lbl_1_bss_A44[0]);
    HuWinBGTPLvlSet(lbl_1_bss_A44[0], 0.0f);
    lbl_1_bss_A44[1] = HuWinExCreateFrame(16.0f, 372.0f, 544, 68, -1, 0);
    HuWinDispOff(lbl_1_bss_A44[1]);
    HuWinBGTPLvlSet(lbl_1_bss_A44[1], 0.9f);
    lbl_1_bss_A44[2] = HuWinExCreateFrame(16.0f, 372.0f, 544, 68, -1, 3);
    HuWinDispOff(lbl_1_bss_A44[2]);
    HuWinBGTPLvlSet(lbl_1_bss_A44[2], 0.9f);
    lbl_1_bss_A44[3] = HuWinExCreateFrame(16.0f, 372.0f, 544, 68, -1, 4);
    HuWinDispOff(lbl_1_bss_A44[3]);
    HuWinBGTPLvlSet(lbl_1_bss_A44[3], 0.9f);
    for (i = 0; i < 4; i++) {
        winData[lbl_1_bss_A44[i]].padMask = HUWIN_PLAYER_1;
        HuWinCallbackSet(lbl_1_bss_A44[i], (HUWIN_CALLBACK)MdMicWinCallback);
    }
}

void MdMicWinKill(void)
{
    s16 i;
    for (i = 0; i < 4; i++) {
        HuWinExKill(lbl_1_bss_A44[i]);
    }
    HuWinAllKill();
}

void MdMicMainWinOpen(s16 winNo)
{
    if (lbl_1_data_E32[0] != -1 && lbl_1_data_E32[0] != winNo) {
        MdMicWinClose(lbl_1_data_E32[0]);
    }
    if (lbl_1_data_E32[0] == -1 || lbl_1_data_E32[0] != winNo) {
        lbl_1_data_E32[0] = winNo;
        lbl_1_data_E38[0] = -1;
        lbl_1_data_E38[1] = -1;
        MdMicWinOpen(lbl_1_data_E32[0]);
    }
}

void MdMicMainWinClose(void)
{
    if (lbl_1_data_E32[0] != -1) {
        MdMicWinClose(lbl_1_data_E32[0]);
    }
    lbl_1_data_E32[0] = -1;
    lbl_1_data_E38[0] = -1;
    lbl_1_data_E38[1] = -1;
}

void MdMicMainWinWait(void)
{
    if (lbl_1_data_E32[0] != -1) {
        MdMicWinWait(lbl_1_data_E32[0]);
    }
}

s16 MdMicMainWinChoiceGet(s16 mode)
{
    if (lbl_1_data_E32[0] != -1) {
        return MdMicWinChoiceGet(lbl_1_data_E32[0], mode);
    }
    return 0;
}

void MdMicMainWinMesSet(s16 winNo, s32 mess, s16 speed)
{
    MdMicMainWinOpen(winNo);
    if (lbl_1_data_E38[0] != mess) {
        lbl_1_data_E38[0] = mess;
        lbl_1_data_E38[1] = -1;
        MdMicWinMesSet(lbl_1_data_E32[0], lbl_1_data_E38[0], speed);
    }
}

void MdMicMainWinInsertMesSet(s16 winNo, s32 mess, s16 insertNo)
{
    MdMicMainWinOpen(winNo);
    if (lbl_1_data_E38[1] != mess) {
        lbl_1_data_E38[0] = -1;
        lbl_1_data_E38[1] = mess;
        MdMicWinInsertMesSet(lbl_1_data_E32[0], lbl_1_data_E38[1], insertNo);
    }
}

void MdMicHelpWinMesSet(s32 mess)
{
    if (lbl_1_data_E32[1] == -1) {
        lbl_1_data_E32[1] = 0;
        lbl_1_data_E38[2] = -1;
        MdMicWinOpen(lbl_1_data_E32[1]);
    }
    if (lbl_1_data_E38[2] != mess) {
        lbl_1_data_E38[2] = mess;
        MdMicWinMesSet(lbl_1_data_E32[1], lbl_1_data_E38[2], 0);
    }
}

void MdMicHelpWinClose(void)
{
    if (lbl_1_data_E32[1] != -1) {
        MdMicWinClose(lbl_1_data_E32[1]);
    }
    lbl_1_data_E32[1] = -1;
    lbl_1_data_E38[2] = -1;
}

void MdMicShadowInit(void)
{
    HuVecF pos = { 0.0f, 3000.0f, 600.0f };
    HuVecF up = { 0.0f, 1.0f, 0.0f };
    HuVecF target = { 0.0f, 0.0f, 0.0f };
    Hu3DShadowCreate(30.0f, 10.0f, 10000.0f);
    Hu3DShadowPosSet(&pos, &up, &target);
}

void MdMicShadowKill(void)
{
}

void MdMicSprGrpAttrSet(HUSPR_GROUPID grpId, u32 attr)
{
    HUSPR_GROUP *grpP = &HuSprGrpData[grpId];
    s16 i;
    for (i = 0; i < grpP->sprNum; i++) {
        HuSprAttrSet(grpId, i, (u16)attr);
    }
}

void MdMicSprGrpAttrReset(HUSPR_GROUPID grpId, u32 attr)
{
    HUSPR_GROUP *grpP = &HuSprGrpData[grpId];
    s16 i;
    for (i = 0; i < grpP->sprNum; i++) {
        HuSprAttrReset(grpId, i, (u16)attr);
    }
}

void MdMicSprInit(void)
{
    MDMIC_SPRDATA *sprData;
    s16 i;
    for (i = 0; i < 32; i++) {
        lbl_1_bss_924[i] = HuSprAnimRead(HuDataSelHeapReadNum(lbl_1_data_24[i], HU_MEMNUM_OVL, HEAP_MODEL));
    }
    for (i = 0; i < 18; i++) {
        lbl_1_bss_900[i] = HuSprGrpCreate(lbl_1_data_A4[i]);
    }
    for (i = 0, sprData = lbl_1_data_C8; i < 60; i++, sprData++) {
        lbl_1_bss_888[i] = HuSprCreate(lbl_1_bss_924[sprData->animNo], sprData->prio, sprData->bank);
        HuSprGrpMemberSet(lbl_1_bss_900[sprData->grpNo], sprData->memberNo, lbl_1_bss_888[i]);
        HuSprPosSet(lbl_1_bss_900[sprData->grpNo], sprData->memberNo, sprData->posX, sprData->posY);
        HuSprScaleSet(lbl_1_bss_900[sprData->grpNo], sprData->memberNo, sprData->scaleX, sprData->scaleY);
        HuSprZRotSet(lbl_1_bss_900[sprData->grpNo], sprData->memberNo, sprData->zRot);
    }
    for (i = 0; i < 18; i++) {
        MdMicSprGrpAttrSet(lbl_1_bss_900[i], HUSPR_ATTR_DISPOFF);
    }
}

void MdMicSprKill(void)
{
}

void MdMicDescWinCreate(void)
{
    lbl_1_bss_298 = HuWinExCreateFrame(134.0f, 40.0f, 300, 42, -1, 0);
    HuWinDispOff(lbl_1_bss_298);
    HuWinBGTPLvlSet(lbl_1_bss_298, 0.0f);
    HuWinPriSet(lbl_1_bss_298, 0);
}

void MdMicDescWinKill(void)
{
    HuWinExKill(lbl_1_bss_298);
}

void MdMicTimeSet(s32 time, s16 mdlId)
{
    OMOBJ *obj = lbl_1_bss_38;
    s32 min;
    s32 sec;
    s32 msec;
    if (lbl_1_bss_9DC.modeNo == 1) {
        obj->work[0] = mdlId;
        obj->work[1] = 1;
        min = time / 3600;
        sec = time % 3600 / 60;
        msec = 1.6666666f * (time % 3600 % 60);
        HuSprBankSet(lbl_1_bss_900[17], 2, min % 10);
        HuSprBankSet(lbl_1_bss_900[17], 4, sec / 10);
        HuSprBankSet(lbl_1_bss_900[17], 5, sec % 10);
        HuSprBankSet(lbl_1_bss_900[17], 7, msec / 10);
        if (time == 35999) {
            HuSprBankSet(lbl_1_bss_900[17], 8, 9);
        } else {
            HuSprBankSet(lbl_1_bss_900[17], 8, msec % 10);
        }
    }
}

void MdMicTimeOff(void)
{
    OMOBJ *obj = lbl_1_bss_38;
    obj->work[1] = 0;
}

void MdMicTimeUpdate(OMOBJ *obj)
{
    HuVecF pos;
    HuVecF pos2D;
    if (obj->work[1] == 0) {
        MdMicSprGrpAttrSet(lbl_1_bss_900[17], HUSPR_ATTR_DISPOFF);
    } else {
        MdMicSprGrpAttrReset(lbl_1_bss_900[17], HUSPR_ATTR_DISPOFF);
        Hu3DModelPosGet(obj->work[0], &pos);
        Hu3D3Dto2D(&pos, 1, &pos2D);
        HuSprGrpPosSet(lbl_1_bss_900[17], pos2D.x, 55.0f + pos2D.y);
    }
}

void MdMicTimeInit(void)
{
    lbl_1_bss_38 = omAddObjEx(lbl_1_bss_0, 0x2000, 0, 0, -1, MdMicTimeUpdate);
    MdMicTimeOff();
}

void MdMicTimeKill(void)
{
}

void MdMicHostItemThrowUpdate(OMOBJ *obj)
{
    s16 doneNum = 0;
    float maxTime = 60.0f;
    OMOBJ *obj1 = lbl_1_bss_C;
    OMOBJ *obj2 = NULL;
    MDMIC_PATH *path1 = &lbl_1_bss_238[0];
    MDMIC_PATH *path2 = &lbl_1_bss_238[1];
    HuVecF pos;
    if (obj1 != NULL) {
        pos.x = MdMicSinLerp90(path1->pos[0].x, 500.0f, path1->time, maxTime);
        pos.y = MdMicSinLerp180(path1->pos[0].y, 400.0f, path1->time, maxTime);
        pos.z = path1->pos[0].z;
        if ((path1->time += 1.0f) > maxTime) {
            doneNum++;
            fn_1_3A528(0, NULL, 0);
        } else {
            fn_1_3A528(0, &pos, 1);
        }
    }
    if (obj2 != NULL) {
        pos.x = MdMicSinLerp90(path2->pos[0].x, -500.0f, path2->time, maxTime);
        pos.y = MdMicSinLerp180(path2->pos[0].y, 400.0f, path2->time, maxTime);
        pos.z = path2->pos[0].z;
        if ((path2->time += 1.0f) > maxTime) {
            doneNum++;
            fn_1_3A528(1, NULL, 0);
        } else {
            fn_1_3A528(1, &pos, 1);
        }
    }
    if (doneNum >= 2) {
        obj->objFunc = NULL;
    }
}

void MdMicHostItemHoldUpdate(OMOBJ *obj)
{
    OMOBJ *obj1 = lbl_1_bss_C;
    OMOBJ *obj2 = NULL;
    MDMIC_PATH *path1 = &lbl_1_bss_238[0];
    MDMIC_PATH *path2 = &lbl_1_bss_238[1];
    if (obj1 != NULL) {
        Hu3DModelObjPosGet(obj1->mdlId[0], "gN00m1-itemhook_R", &path1->pos[0]);
        fn_1_3A528(0, &path1->pos[0], 1);
        path1->time = 0.0f;
    }
    if (obj2 != NULL) {
        Hu3DModelObjPosGet(obj2->mdlId[0], "gN00m1-itemhook_R", &path2->pos[0]);
        fn_1_3A528(1, &path2->pos[0], 1);
        path2->time = 0.0f;
    }
    if (++obj->work[0] > 30) {
        obj->work[0] = 0;
        obj->objFunc = MdMicHostItemThrowUpdate;
    }
}

void MdMicHostItemThrowSet(void)
{
    Hu3DMotionShiftSet(lbl_1_bss_C->mdlId[0], lbl_1_bss_C->mtnId[4], 0.0f, 5.0f, 0);
    lbl_1_bss_3C = omAddObjEx(lbl_1_bss_0, 0x1000, 16, 16, -1, MdMicHostItemHoldUpdate);
    lbl_1_bss_3C->work[0] = 0;
    HuAudFXPlay(0x49F);
}

void MdMicHostReactUpdate(OMOBJ *obj)
{
    Hu3DMotionSpeedSet(obj->mdlId[0], 2.0f);
    if (obj->work[3]++ > 30) {
        obj->objFunc = NULL;
        Hu3DMotionSpeedSet(obj->mdlId[0], 1.0f);
        Hu3DMotionShiftSet(obj->mdlId[0], obj->mtnId[0], 0.0f, 15.0f, HU3D_MOTATTR_LOOP);
    }
}

void MdMicHostReactSet(void)
{
    OMOBJ *obj = lbl_1_bss_C;
    Hu3DMotionShiftSet(obj->mdlId[0], obj->mtnId[3], 0.0f, 10.0f, 0);
    obj->work[3] = 0;
    obj->objFunc = MdMicHostReactUpdate;
}

void MdMicHostFlyUpdate(OMOBJ *obj)
{
    MDMIC_PATH *path = &lbl_1_bss_1D8[0];
    HuVecF pos;
    if (path->mode == 0) {
        Hu3DModelPosGet(obj->mdlId[0], &pos);
        pos.y += 5.0f;
        Hu3DModelPosSetV(obj->mdlId[0], &pos);
        if ((path->time += 1.0f) > path->maxTime) {
            Hu3DModelPosGet(obj->mdlId[0], &path->pos[0]);
            path->mode = 1;
            path->time = 0.0f;
            path->maxTime = 90.0f;
        }
    }
    if (path->mode == 1) {
        MdMicModelBezierMove(obj->mdlId[0], &path->pos[0], &path->pos[1], &path->pos[2], path->time, path->maxTime);
        if ((path->time += 1.0f) > path->maxTime) {
            path->mode = 2;
            HuAudFXStop(lbl_1_bss_A50[0]);
        }
    }
    Hu3DModelPosGet(obj->mdlId[0], &pos);
    fn_1_3CAB8(4, &pos, 1, 5);
    if (path->mode == 2) {
        obj->objFunc = NULL;
    }
}

void MdMicHostFlySet(void)
{
    MDMIC_PATH *path = &lbl_1_bss_1D8[0];
    OMOBJ *obj = lbl_1_bss_C;
    path->mode = 0;
    path->time = 0.0f;
    path->maxTime = 20.0f;
    Hu3DModelPosGet(obj->mdlId[0], &path->pos[0]);
    path->pos[0].x = -325.0f;
    path->pos[0].y = 0.0f;
    path->pos[0].z = 100.0f;
    Hu3DModelPosGet(obj->mdlId[0], &path->pos[1]);
    path->pos[1].x = 100.0f;
    path->pos[1].y = 600.0f;
    path->pos[1].z = 200.0f;
    Hu3DModelPosGet(obj->mdlId[0], &path->pos[2]);
    path->pos[2].x = 100.0f;
    path->pos[2].y = 225.0f;
    path->pos[2].z = -1000.0f;
    Hu3DMotionShiftSet(obj->mdlId[0], obj->mtnId[2], 0.0f, 0.0f, 0);
    lbl_1_bss_A50[0] = HuAudFXPlay(0x47E);
    obj->objFunc = MdMicHostFlyUpdate;
}

void MdMicHostWalkUpdate(OMOBJ *obj)
{
    HuVecF pos[2] = { { 0.0f, 0.0f, 0.0f }, { -325.0f, 0.0f, 100.0f } };
    float time = obj->work[0];
    MdMicModelMoveTurn(obj->mdlId[0], &pos[0], &pos[1], time, 30.0f, 15.0f);
    Hu3DMotionSpeedSet(obj->mdlId[0], 1.5f);
    if (++obj->work[0] > 60) {
        Hu3DMotionSpeedSet(obj->mdlId[0], 1.0f);
        Hu3DMotionShiftSet(obj->mdlId[0], obj->mtnId[0], 0.0f, 15.0f, HU3D_MOTATTR_LOOP);
        obj->objFunc = NULL;
    }
}

s32 MdMicHostWalkSet(void)
{
    OMOBJ *obj = lbl_1_bss_C;
    HuVecF pos;
    Hu3DModelPosGet(obj->mdlId[0], &pos);
    if (pos.x < -100.0f) {
        return 0;
    }
    obj->work[0] = 0;
    obj->objFunc = MdMicHostWalkUpdate;
    Hu3DMotionShiftSet(obj->mdlId[0], obj->mtnId[1], 0.0f, 0.0f, HU3D_MOTATTR_LOOP);
    return 1;
}

void MdMicHostCreate(OMOBJ *obj)
{
    omSetStatBit(obj, 0x100);
    obj->mdlId[0] = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mdmic, 0x39), HU_MEMNUM_OVL, HEAP_MODEL));
    obj->mtnId[0] = Hu3DJointMotion(obj->mdlId[0], HuDataSelHeapReadNum(DATANUM(DATA_mdmic, 0x3A), HU_MEMNUM_OVL, HEAP_MODEL));
    obj->mtnId[1] = Hu3DJointMotion(obj->mdlId[0], HuDataSelHeapReadNum(DATANUM(DATA_mdmic, 0x3B), HU_MEMNUM_OVL, HEAP_MODEL));
    obj->mtnId[2] = Hu3DJointMotion(obj->mdlId[0], HuDataSelHeapReadNum(DATANUM(DATA_mdmic, 0x3C), HU_MEMNUM_OVL, HEAP_MODEL));
    obj->mtnId[3] = Hu3DJointMotion(obj->mdlId[0], HuDataSelHeapReadNum(DATANUM(DATA_mdmic, 0x3D), HU_MEMNUM_OVL, HEAP_MODEL));
    obj->mtnId[4] = Hu3DJointMotion(obj->mdlId[0], HuDataSelHeapReadNum(DATANUM(DATA_mdmic, 0x3E), HU_MEMNUM_OVL, HEAP_MODEL));
    if (lbl_1_bss_28 == 0) {
        Hu3DModelPosSet(obj->mdlId[0], 0.0f, 0.0f, 0.0f);
        Hu3DModelRotSet(obj->mdlId[0], 0.0f, 0.0f, 0.0f);
    } else {
        Hu3DModelPosSet(obj->mdlId[0], -325.0f, 0.0f, 100.0f);
        Hu3DModelRotSet(obj->mdlId[0], 0.0f, 15.0f, 0.0f);
    }
    Hu3DModelScaleSet(obj->mdlId[0], 1.25f, 1.25f, 1.25f);
    Hu3DModelLayerSet(obj->mdlId[0], 1);
    Hu3DMotionShiftSet(obj->mdlId[0], obj->mtnId[0], 0.0f, 0.0f, HU3D_MOTATTR_LOOP);
    Hu3DModelShadowSet(obj->mdlId[0]);
    obj->objFunc = NULL;
}

void MdMicHostKill(OMOBJ *obj)
{
    if (obj) {
        Hu3DMotionKill(obj->mtnId[0]);
        Hu3DMotionKill(obj->mtnId[1]);
        Hu3DMotionKill(obj->mtnId[2]);
        Hu3DMotionKill(obj->mtnId[3]);
        Hu3DMotionKill(obj->mtnId[4]);
        Hu3DModelKill(obj->mdlId[0]);
        omDelObjEx(lbl_1_bss_0, obj);
    }
    obj->objFunc = NULL;
}

void MdMicPlayerJumpUpdate(OMOBJ *obj)
{
    s16 num;
    s16 i;
    MDMIC_PLAYER *player;
    MDMIC_PATH *jump;
    HuVecF sePos;
    if (lbl_1_bss_9DC.modeNo == 0) {
        num = 4;
    } else if (lbl_1_bss_9DC.modeNo == 1) {
        num = 4;
    } else if (lbl_1_bss_9DC.modeNo == 2) {
        num = 4;
    }
    for (i = 0, player = &lbl_1_bss_9A4[i]; i < num; i++, player++) {
        jump = &lbl_1_bss_118[i];
        if (jump->mode != 1) {
            continue;
        }
        MdMicModelBezierMove(obj->mdlId[player->charNo], &jump->pos[0], &jump->pos[1], &jump->pos[2], jump->time, jump->maxTime);
        if ((jump->time += 1.0f) > jump->maxTime) {
            jump->mode = 2;
            Hu3DModelAttrSet(obj->mdlId[player->charNo], HU3D_ATTR_DISPOFF);
        }
        Hu3DModelPosGet(obj->mdlId[player->charNo], &sePos);
        if (player->com == 0) {
            fn_1_3CAB8(i, &sePos, 1, player->padNo);
        } else {
            fn_1_3CAB8(i, &sePos, 1, 4);
        }
    }
    for (i = 0; i < num; i++) {
        jump = &lbl_1_bss_118[i];
        if (jump->mode != 2) {
            break;
        }
    }
    if (i == num) {
        obj->objFunc = NULL;
    }
}

void MdMicPlayerJumpStart(void)
{
    MDMIC_PATH *jump;
    MDMIC_PLAYER *player;
    s16 num;
    s16 comSkipF = 0;
    OMOBJ *obj = lbl_1_bss_14;
    s16 i;
    if (lbl_1_bss_9DC.modeNo == 0) {
        num = 4;
        comSkipF = 1;
    } else if (lbl_1_bss_9DC.modeNo == 1) {
        num = 4;
    } else if (lbl_1_bss_9DC.modeNo == 2) {
        num = 4;
    }
    for (i = 0, player = &lbl_1_bss_9A4[i]; i < num; i++, player++) {
        jump = &lbl_1_bss_118[i];
        if (comSkipF == 1 && player->com == 1) {
            continue;
        }
        jump->mode = 1;
        jump->time = 0.0f;
        jump->maxTime = 90.0f;
        Hu3DModelPosGet(obj->mdlId[player->charNo], &jump->pos[0]);
        Hu3DModelPosGet(obj->mdlId[player->charNo], &jump->pos[1]);
        jump->pos[1].x += 0.5f * jump->pos[1].x;
        jump->pos[1].y = 550.0f;
        jump->pos[1].z = 100.0f;
        Hu3DModelPosGet(obj->mdlId[player->charNo], &jump->pos[2]);
        jump->pos[2].y = 225.0f;
        jump->pos[2].z = -800.0f;
        Hu3DMotionShiftSet(obj->mdlId[player->charNo], obj->mtnId[(player->charNo * 2) + 1], 0.0f, 10.0f, HU3D_MOTATTR_LOOP);
    }
    HuAudFXPlay(0x4A2);
    obj->objFunc = MdMicPlayerJumpUpdate;
}

void MdMicPlayerScaleUpdate(OMOBJ *obj)
{
    s16 i;
    MDMIC_PLAYER *player;
    float scale;
    for (i = 0, player = &lbl_1_bss_9A4[i]; i < 4; i++, player++) {
        scale = MdMicLerp(0.0f, 1.0f, obj->work[0], obj->work[1]);
        Hu3DModelScaleSet(obj->mdlId[player->charNo], scale, scale, scale);
    }
    if ((obj->work[0] += 1.0f) > obj->work[1]) {
        obj->objFunc = NULL;
    }
}

void MdMicPlayerAppear(void)
{
    s16 num;
    OMOBJ *obj = lbl_1_bss_14;
    s16 comSkipF = 0;
    s16 i;
    MDMIC_PLAYER *player;
    HuVecF pos;
    if (lbl_1_bss_9DC.modeNo == 0) {
        num = 4;
        comSkipF = 1;
    } else if (lbl_1_bss_9DC.modeNo == 1) {
        num = 4;
    } else if (lbl_1_bss_9DC.modeNo == 2) {
        num = 4;
    }
    for (i = 0, player = &lbl_1_bss_9A4[i]; i < num; i++, player++) {
        if (comSkipF == 1 && player->com == 1) {
            continue;
        }
        Hu3DModelPosGet(lbl_1_bss_29C[player->charNo].mdlId, &pos);
        if (player->com) {
            fn_1_3C554(i, &pos, 4, 0);
        } else {
            fn_1_3C554(i, &pos, player->padNo, 0);
        }
    }
    for (i = 0, player = &lbl_1_bss_9A4[i]; i < num; i++, player++) {
        if (comSkipF == 1 && player->com == 1) {
            continue;
        }
        Hu3DModelPosGet(lbl_1_bss_29C[player->charNo].mdlId, &pos);
        pos.y -= 70.0f;
        Hu3DModelPosSetV(obj->mdlId[player->charNo], &pos);
        Hu3DModelScaleSet(obj->mdlId[player->charNo], 0.0f, 0.0f, 0.0f);
        Hu3DModelAttrReset(obj->mdlId[player->charNo], HU3D_ATTR_DISPOFF);
    }
    obj->work[0] = 0;
    obj->work[1] = 15;
    obj->objFunc = MdMicPlayerScaleUpdate;
    HuPrcSleep(15);
    HuAudFXPlay(0x4A1);
    for (i = 0, player = &lbl_1_bss_9A4[i]; i < num; i++, player++) {
        if (comSkipF == 1 && player->com == 1) {
            continue;
        }
        Hu3DModelPosGet(lbl_1_bss_29C[player->charNo].mdlId, &pos);
        if (player->com) {
            fn_1_3C554(i, &pos, 4, 1);
        } else {
            fn_1_3C554(i, &pos, player->padNo, 1);
        }
    }
}

void MdMicCharMdlCreate(OMOBJ *obj)
{
    s16 i;
    omSetStatBit(obj, 0x100);
    for (i = 0; i < 11; i++) {
        obj->mdlId[i] = Hu3DModelCreate(HuDataSelHeapReadNum(DATA_mdmic + i + 0x45, HU_MEMNUM_OVL, HEAP_MODEL));
        obj->mtnId[i * 2] = Hu3DJointMotion(obj->mdlId[i], HuDataSelHeapReadNum(DATA_mdmic + i + 0x50, HU_MEMNUM_OVL, HEAP_MODEL));
        obj->mtnId[(i * 2) + 1] = Hu3DJointMotion(obj->mdlId[i], HuDataSelHeapReadNum(DATA_mdmic + i + 0x5B, HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelAttrSet(obj->mdlId[i], HU3D_ATTR_DISPOFF);
        Hu3DModelLayerSet(obj->mdlId[i], 1);
        Hu3DMotionShiftSet(obj->mdlId[i], obj->mtnId[i * 2], 0.0f, 0.0f, HU3D_MOTATTR_LOOP);
        Hu3DModelShadowSet(obj->mdlId[i]);
    }
    obj->objFunc = NULL;
}

void MdMicCharMdlKill(OMOBJ *obj)
{
    s16 i;
    if (obj) {
        for (i = 0; i < 11; i++) {
            Hu3DMotionKill(obj->mtnId[i * 2]);
            Hu3DMotionKill(obj->mtnId[(i * 2) + 1]);
            Hu3DModelKill(obj->mdlId[i]);
        }
        omDelObjEx(lbl_1_bss_0, obj);
    }
    obj = NULL;
}

void MdMicTitleFadeOut(OMOBJ *obj)
{
    float tpLvl = MdMicLerp(1.0f, 0.0f, obj->work[0], 10.0f);
    HuSprGrpTPLvlSet(lbl_1_bss_900[0], tpLvl);
    if (++obj->work[0] > 10) {
        MdMicSprGrpAttrSet(lbl_1_bss_900[0], HUSPR_ATTR_DISPOFF);
        obj->objFunc = NULL;
    }
}

void MdMicTitleShow(void)
{
    if (lbl_1_bss_28 == 0) {
        HuSprGrpPosSet(lbl_1_bss_900[0], 288.0f, 120.0f);
        MdMicSprGrpAttrReset(lbl_1_bss_900[0], HUSPR_ATTR_DISPOFF);
    }
}

void MdMicTitleFadeOutStart(void)
{
    OMOBJ *obj = lbl_1_bss_4;
    obj->work[0] = 0;
    obj->objFunc = MdMicTitleFadeOut;
}

void MdMicStageCreate(OMOBJ *obj)
{
    s16 i;
    omSetStatBit(obj, 0x100);
    for (i = 0; i < 3; i++) {
        obj->mdlId[i] = Hu3DModelCreate(HuDataSelHeapReadNum(DATA_mdmic + i, HU_MEMNUM_OVL, HEAP_MODEL));
        obj->mtnId[i] = Hu3DMotionIDGet(obj->mdlId[i]);
        Hu3DModelLayerSet(obj->mdlId[i], 1);
        Hu3DMotionShiftSet(obj->mdlId[i], obj->mtnId[i], 0.0f, 0.0f, HU3D_MOTATTR_LOOP);
        Hu3DModelShadowMapSet(obj->mdlId[i]);
    }
    MdMicTitleShow();
    obj->objFunc = NULL;
}

void MdMicStageKill(OMOBJ *obj)
{
    s16 i;
    if (obj) {
        for (i = 0; i < 3; i++) {
            Hu3DMotionKill(obj->mtnId[i]);
            Hu3DModelKill(obj->mdlId[i]);
        }
        omDelObjEx(lbl_1_bss_0, obj);
    }
    obj = NULL;
}

void MdMicDescFadeIn(s16 memberNo)
{
    OMOBJ *obj = lbl_1_bss_8;
    s32 messTbl[5] = { 0x50040, 0x50041, 0x50042, 0x50044, 0x50045 };
    HuSprGrpPosSet(lbl_1_bss_900[1], 288.0f, 60.0f);
    HuSprGrpTPLvlSet(lbl_1_bss_900[1], 0.0f);
    MdMicSprGrpAttrSet(lbl_1_bss_900[1], HUSPR_ATTR_DISPOFF);
    HuSprAttrReset(lbl_1_bss_900[1], memberNo, HUSPR_ATTR_DISPOFF);
    obj->work[2] = 1;
    obj->work[3] = 0;
    if (memberNo > 2) {
        lbl_1_bss_40 = 1;
        HuWinAttrSet(lbl_1_bss_298, HUWIN_ATTR_ALIGN_CENTER);
        if (lbl_1_data_CA8[memberNo - 3] == 0) {
            HuWinMesSet(lbl_1_bss_298, 0x120002);
        } else {
            HuWinMesSet(lbl_1_bss_298, messTbl[memberNo - 3]);
        }
        HuWinMesSpeedSet(lbl_1_bss_298, 0);
        HuWinDispOn(lbl_1_bss_298);
        HuSprGrpTPLvlSet(lbl_1_bss_900[1], 1.0f);
        obj->work[2] = 0;
        obj->work[3] = 0;
    } else {
        HuWinDispOff(lbl_1_bss_298);
        lbl_1_bss_40 = 0;
    }
}

void MdMicDescFadeOutStart(void)
{
    OMOBJ *obj = lbl_1_bss_8;
    obj->work[2] = 2;
    obj->work[3] = 0;
    HuWinDispOff(lbl_1_bss_298);
}

void MdMicDescInit(void)
{
    HuSprGrpPosSet(lbl_1_bss_900[1], 288.0f, 60.0f);
    HuSprGrpTPLvlSet(lbl_1_bss_900[1], 0.0f);
}

void MdMicDescUpdate(OMOBJ *obj)
{
    float tpLvl;
    float maxTime = 10.0f;
    if (lbl_1_bss_40 == 1) {
        maxTime = 5.0f;
    }
    switch (obj->work[2]) {
        case 1:
            tpLvl = MdMicLerp(0.0f, 1.0f, obj->work[3], maxTime);
            HuSprGrpTPLvlSet(lbl_1_bss_900[1], tpLvl);
            if (++obj->work[3] > maxTime) {
                obj->work[2] = 0;
            }
            break;
        case 2:
            tpLvl = MdMicLerp(1.0f, 0.0f, obj->work[3], maxTime);
            HuSprGrpTPLvlSet(lbl_1_bss_900[1], tpLvl);
            if (++obj->work[3] > maxTime) {
                obj->work[2] = 0;
            }
            break;
    }
}

void MdMicPicSet(s16 picNo)
{
    OMOBJ *obj = lbl_1_bss_8;
    Hu3DAnimAnimSet(obj->mtnId[2], lbl_1_bss_924[(picNo * 2) + 3]);
    Hu3DAnimAnimSet(obj->mtnId[3], lbl_1_bss_924[(picNo * 2) + 4]);
    obj->work[0] = 1;
    obj->work[1] = 0;
}

void MdMicPicSetNow(s16 picNo)
{
    OMOBJ *obj = lbl_1_bss_8;
    Hu3DAnimAnimSet(obj->mtnId[2], lbl_1_bss_924[(picNo * 2) + 3]);
    Hu3DAnimAnimSet(obj->mtnId[3], lbl_1_bss_924[(picNo * 2) + 4]);
    obj->work[0] = 3;
    obj->work[1] = 0;
}

void MdMicPicFadeOut(void)
{
    OMOBJ *obj = lbl_1_bss_8;
    obj->work[0] = 2;
    obj->work[1] = 0;
    MdMicDescFadeOutStart();
}

void MdMicPicFadeOutStart(void)
{
    OMOBJ *obj = lbl_1_bss_8;
    obj->work[0] = 2;
    obj->work[1] = 0;
}

void MdMicPicUpdate(OMOBJ *obj)
{
    s16 i;
    HuVecF rot;
    float tpLvl;
    for (i = 0; i < 2; i++) {
        Hu3DModelRotGet(obj->mdlId[i], &rot);
        rot.z -= 0.1f;
        if (rot.z < 0.0f) {
            rot.z += 360.0f;
        }
        Hu3DModelRotSetV(obj->mdlId[i], &rot);
    }
    switch (obj->work[0]) {
        case 1:
            tpLvl = MdMicLerp(1.0f, 0.0f, obj->work[1], 30.0f);
            Hu3DModelTPLvlSet(obj->mdlId[0], tpLvl);
            if (++obj->work[1] > 30) {
                obj->work[0] = 0;
            }
            break;
        case 2:
            tpLvl = MdMicLerp(0.0f, 1.0f, obj->work[1], 30.0f);
            Hu3DModelTPLvlSet(obj->mdlId[0], tpLvl);
            if (++obj->work[1] > 30) {
                obj->work[0] = 0;
            }
            break;
        case 3:
            Hu3DModelTPLvlSet(obj->mdlId[0], 0.0f);
            obj->work[0] = 0;
            break;
    }
    MdMicDescUpdate(obj);
}

void MdMicPicCreate(OMOBJ *obj)
{
    s16 i;
    omSetStatBit(obj, 0x100);
    for (i = 0; i < 2; i++) {
        if (i == 0) {
            obj->mdlId[i] = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mdmic, 3), HU_MEMNUM_OVL, HEAP_MODEL));
        } else {
            obj->mdlId[i] = Hu3DModelLink(obj->mdlId[0]);
        }
        Hu3DModelPosSet(obj->mdlId[i], 0.0f, -100.0f, -850.0f - i);
        Hu3DModelRotSet(obj->mdlId[i], 0.0f, 0.0f, 0.0f);
        Hu3DModelAttrSet(obj->mdlId[i], HU3D_MOTATTR_PAUSE);
        Hu3DModelLayerSet(obj->mdlId[i], 0);
        obj->mtnId[i * 2] = Hu3DAnimCreate(lbl_1_bss_924[1], obj->mdlId[i], "dpic00");
        obj->mtnId[(i * 2) + 1] = Hu3DAnimCreate(lbl_1_bss_924[2], obj->mdlId[i], "dpic01");
    }
    MdMicDescInit();
    obj->objFunc = MdMicPicUpdate;
}

/* .data: after the strings of MdMicPicCreate */
s16 lbl_1_data_E64[6] = { 0 };

void MdMicPicKill(OMOBJ *obj)
{
    s16 i;
    if (obj) {
        for (i = 0; i < 2; i++) {
            Hu3DAnimKill(obj->mtnId[i * 2]);
            Hu3DAnimKill(obj->mtnId[(i * 2) + 1]);
            obj->mtnId[i * 2] = -1;
            obj->mtnId[(i * 2) + 1] = -1;
        }
        for (i = 1; i >= 0; i--) {
            Hu3DModelKill(obj->mdlId[i]);
        }
        omDelObjEx(lbl_1_bss_0, obj);
    }
    obj = NULL;
}

u32 MdMicPairMesGet(s16 a, s16 b)
{
    s8 pairTbl[55][2] = {
        { 0, 1 }, { 0, 2 }, { 0, 3 }, { 0, 4 }, { 0, 5 }, { 0, 6 }, { 0, 7 }, { 0, 8 }, { 0, 9 }, { 0, 10 },
        { 1, 2 }, { 1, 3 }, { 1, 4 }, { 1, 5 }, { 1, 6 }, { 1, 7 }, { 1, 8 }, { 1, 9 }, { 1, 10 },
        { 2, 3 }, { 2, 4 }, { 2, 5 }, { 2, 6 }, { 2, 7 }, { 2, 8 }, { 2, 9 }, { 2, 10 },
        { 3, 4 }, { 3, 5 }, { 3, 6 }, { 3, 7 }, { 3, 8 }, { 3, 9 }, { 3, 10 },
        { 4, 5 }, { 4, 6 }, { 4, 7 }, { 4, 8 }, { 4, 9 }, { 4, 10 },
        { 5, 6 }, { 5, 7 }, { 5, 8 }, { 5, 9 }, { 5, 10 },
        { 6, 7 }, { 6, 8 }, { 6, 9 }, { 6, 10 },
        { 7, 8 }, { 7, 9 }, { 7, 10 },
        { 8, 9 }, { 8, 10 },
        { 9, 10 }
    };
    s8 i;
    for (i = 0; i < 55; i++) {
        if (a == pairTbl[i][0] && b == pairTbl[i][1]) {
            break;
        }
        if (a == pairTbl[i][1] && b == pairTbl[i][0]) {
            break;
        }
    }
    if (i == 55) {
        return 0x30037;
    }
    return i + 0x30000;
}

void MdMicInfoWinMesSet(s16 winNo, u32 mess)
{
    HuWinAttrSet(lbl_1_bss_114[winNo], HUWIN_ATTR_ALIGN_CENTER);
    HuWinMesSet(lbl_1_bss_114[winNo], mess);
    HuWinMesSpeedSet(lbl_1_bss_114[winNo], 0);
}

void MdMicInfoWinOpen(u32 mess0, u32 mess1)
{
    HuWinDispOn(lbl_1_bss_114[0]);
    HuWinDispOn(lbl_1_bss_114[1]);
    MdMicInfoWinMesSet(0, mess0);
    MdMicInfoWinMesSet(1, mess1);
    MdMicSprGrpAttrReset(lbl_1_bss_900[13], HUSPR_ATTR_DISPOFF);
}

void MdMicInfoWinClose(void)
{
    HuWinDispOff(lbl_1_bss_114[0]);
    HuWinDispOff(lbl_1_bss_114[1]);
    MdMicSprGrpAttrSet(lbl_1_bss_900[13], HUSPR_ATTR_DISPOFF);
}

void MdMicInfoWinCreate(void)
{
    HuVecF winPos[2] = {
        { 150.0f, 120.0f, 0.0f },
        { 426.0f, 120.0f, 0.0f }
    };
    s16 i;
    for (i = 0; i < 2; i++) {
        lbl_1_bss_114[i] = HuWinExCreateFrame(winPos[i].x - 124.0f, 6.0f + winPos[i].y, 240, 42, -1, 0);
        HuWinDispOff(lbl_1_bss_114[i]);
        HuWinBGTPLvlSet(lbl_1_bss_114[i], 0.0f);
        HuWinPriSet(lbl_1_bss_114[i], 0);
        HuSprPosSet(lbl_1_bss_900[13], i, winPos[i].x, winPos[i].y);
    }
}

void MdMicInfoWinKill(void)
{
    s16 i;
    for (i = 0; i < 2; i++) {
        HuWinExKill(lbl_1_bss_114[i]);
    }
}

void MdMicIconAOnNow(s16 playerNo, s16 bank)
{
    lbl_1_bss_E4[playerNo].x = 0.85f;
    lbl_1_bss_E4[playerNo].y = 0.85f;
    MdMicSprGrpAttrReset(lbl_1_bss_900[playerNo + 4], HUSPR_ATTR_DISPOFF);
    HuSprBankSet(lbl_1_bss_900[playerNo + 4], 0, bank);
}

void MdMicIconAOn(s16 playerNo, s16 bank)
{
    lbl_1_bss_E4[playerNo].x = 0.85f;
    MdMicSprGrpAttrReset(lbl_1_bss_900[playerNo + 4], HUSPR_ATTR_DISPOFF);
    HuSprBankSet(lbl_1_bss_900[playerNo + 4], 0, bank);
}

void MdMicIconAOff(s16 playerNo)
{
    lbl_1_bss_E4[playerNo].x = 0.0f;
}

void MdMicIconABankSet(s16 playerNo, s16 bank)
{
    HuSprBankSet(lbl_1_bss_900[playerNo + 4], 0, bank);
}

void MdMicIconBOn(s16 playerNo, s16 bank)
{
    lbl_1_bss_B4[playerNo].x = 0.85f;
    MdMicSprGrpAttrReset(lbl_1_bss_900[playerNo + 8], HUSPR_ATTR_DISPOFF);
    HuSprBankSet(lbl_1_bss_900[playerNo + 8], 2, bank);
}

void MdMicIconBOff(s16 playerNo)
{
    lbl_1_bss_B4[playerNo].x = 0.0f;
}

void MdMicIconBBankSet(s16 playerNo, s16 bank)
{
    HuSprBankSet(lbl_1_bss_900[playerNo + 8], 2, bank);
}

void MdMicIconCOn(s16 teamNo, s16 bank)
{
    lbl_1_bss_9C[teamNo].x = 0.85f;
    MdMicSprGrpAttrReset(lbl_1_bss_900[teamNo + 14], HUSPR_ATTR_DISPOFF);
    HuSprBankSet(lbl_1_bss_900[teamNo + 14], 2, bank);
}

void MdMicIconCOff(s16 teamNo)
{
    lbl_1_bss_9C[teamNo].x = 0.0f;
}

void MdMicIconCBankSet(s16 teamNo, s16 bank)
{
    HuSprBankSet(lbl_1_bss_900[teamNo + 14], 2, bank);
}

void MdMicIconDOn(void)
{
    lbl_1_bss_90[0] = 0.5f;
    MdMicSprGrpAttrReset(lbl_1_bss_900[16], HUSPR_ATTR_DISPOFF);
}

void MdMicIconDOff(void)
{
    lbl_1_bss_90[0] = 0.0f;
}

void MdMicIconAllUpdate(OMOBJ *obj)
{
    s16 i;
    MDMIC_PLAYER *player;
    HuVecF pos;
    HuVecF pos2D;
    for (i = 0, player = lbl_1_bss_9A4; i < 4; i++, player++) {
        Hu3DModelPosGet(lbl_1_bss_29C[lbl_1_bss_9A4[i].charNo].mdlId, &pos);
        Hu3D3Dto2D(&pos, 1, &pos2D);
        HuSprGrpPosSet(lbl_1_bss_900[i + 4], pos2D.x - 18.0f, (s16)(pos2D.y - 23.0f));
        HuSprAttrReset(lbl_1_bss_900[i + 4], 0, 8);
        lbl_1_bss_E4[i].y = MdMicSmooth(lbl_1_bss_E4[i].y, lbl_1_bss_E4[i].x, 3.0f);
        HuSprGrpScaleSet(lbl_1_bss_900[i + 4], lbl_1_bss_E4[i].y, lbl_1_bss_E4[i].y);
        Hu3DModelPosGet(lbl_1_bss_29C[lbl_1_bss_9A4[i].charNo].mdlId, &pos);
        Hu3D3Dto2D(&pos, 1, &pos2D);
        HuSprGrpPosSet(lbl_1_bss_900[i + 8], 18.0f + pos2D.x, 23.0f + pos2D.y);
        lbl_1_bss_B4[i].y = MdMicSmooth(lbl_1_bss_B4[i].y, lbl_1_bss_B4[i].x, 3.0f);
        HuSprGrpScaleSet(lbl_1_bss_900[i + 8], lbl_1_bss_B4[i].y, lbl_1_bss_B4[i].y);
    }
    for (i = 0; i < 2; i++) {
        Hu3DModelPosGet(lbl_1_bss_29C[lbl_1_bss_9A4[i].charNo].mdlId, &pos);
        pos.x = lbl_1_data_8BC[i + 61].x;
        Hu3D3Dto2D(&pos, 1, &pos2D);
        HuSprGrpPosSet(lbl_1_bss_900[i + 14], pos2D.x, 23.0f + pos2D.y);
        lbl_1_bss_9C[i].y = MdMicSmooth(lbl_1_bss_9C[i].y, lbl_1_bss_9C[i].x, 3.0f);
        HuSprGrpScaleSet(lbl_1_bss_900[i + 14], lbl_1_bss_9C[i].y, lbl_1_bss_9C[i].y);
    }
    Hu3DModelPosGet(lbl_1_bss_29C[lbl_1_bss_9A4[i].charNo].mdlId, &pos);
    pos.x = -120.0f;
    Hu3D3Dto2D(&pos, 1, &pos2D);
    HuSprGrpPosSet(lbl_1_bss_900[16], pos2D.x, pos2D.y);
    lbl_1_bss_90[1] = MdMicSmooth(lbl_1_bss_90[1], lbl_1_bss_90[0], 3.0f);
    HuSprGrpScaleSet(lbl_1_bss_900[16], lbl_1_bss_90[1], lbl_1_bss_90[1]);
}

void MdMicIconInit(OMOBJ *obj)
{
    s16 i;
    for (i = 0; i < 4; i++) {
        lbl_1_bss_E4[i].x = lbl_1_bss_E4[i].y = 0.0f;
        lbl_1_bss_B4[i].x = lbl_1_bss_B4[i].y = 0.0f;
    }
    for (i = 0; i < 2; i++) {
        lbl_1_bss_9C[i].x = lbl_1_bss_9C[i].y = 0.0f;
    }
    lbl_1_bss_90[0] = lbl_1_bss_90[1] = 0.0f;
    obj->objFunc = MdMicIconAllUpdate;
    MdMicInfoWinCreate();
}

void MdMicIconKill(void)
{
    MdMicInfoWinKill();
}

void MdMicMarkPosSet(s16 memberNo, HuVecF *pos, float ofsX, float ofsY)
{
    HuVecF pos2D = { 0.0f, 0.0f, 0.0f };
    if (pos) {
        Hu3D3Dto2D(pos, 1, &pos2D);
    }
    HuSprPosSet(lbl_1_bss_900[2], memberNo, pos2D.x + ofsX, pos2D.y + ofsY);
}

void MdMicIconOpen(s16 no, HuVecF *pos, float ofsX, float ofsY)
{
    MdMicMarkPosSet(no, pos, ofsX, ofsY);
    HuSprScaleSet(lbl_1_bss_900[2], no, 2.0f, 2.0f);
    HuSprAttrReset(lbl_1_bss_900[2], no, HUSPR_ATTR_DISPOFF);
    lbl_1_bss_48[no] = 2.0f;
    lbl_1_data_E64[no] = 1;
}

void MdMicIconClose(s16 no)
{
    HuSprAttrSet(lbl_1_bss_900[2], no, HUSPR_ATTR_DISPOFF);
    lbl_1_data_E64[no] = 0;
}

void MdMicIconPush(s16 no)
{
    lbl_1_bss_48[no] = 2.0f;
    if (lbl_1_data_E64[no] == 1) {
        HuAudFXPlay(0);
    }
}

void MdMicIconUpdate(void)
{
    s16 i;
    for (i = 0; i < 6; i++) {
        lbl_1_bss_48[i] = MdMicSmooth(lbl_1_bss_48[i], 1.0f, 5.0f);
        HuSprScaleSet(lbl_1_bss_900[2], i, lbl_1_bss_48[i], lbl_1_bss_48[i]);
    }
}

void MdMicIconCloseAll(void)
{
    s16 i;
    for (i = 0; i < 6; i++) {
        MdMicIconClose(i);
        lbl_1_data_E64[i] = 0;
    }
}

void MdMicMarkerPosSet(s16 no, HuVecF *pos)
{
    lbl_1_bss_60[no].x = pos->x - 50.0f;
    lbl_1_bss_60[no].y = 50.0f + pos->y;
    lbl_1_bss_60[no].z = 50.0f + pos->z;
}

void MdMicMarkerShow(int no, HuVecF *pos, s16 bank)
{
    OMOBJ *obj = lbl_1_bss_1C[0];
    Hu3DModelPosSet(obj->mdlId[(s16)no], pos->x, pos->y, pos->z);
    Hu3DModelRotSet(obj->mdlId[(s16)no], 0.0f, 0.0f, 180.0f);
    Hu3DModelScaleSet(obj->mdlId[(s16)no], 1.0f, 1.0f, 1.0f);
    MdMicMarkerPosSet((s16)no, pos);
    Hu3DModelAttrReset(obj->mdlId[(s16)no], HU3D_ATTR_DISPOFF);
    HuSprScaleSet(lbl_1_bss_900[3], no, 0.8f, 0.8f);
    HuSprAttrReset(lbl_1_bss_900[3], no, HUSPR_ATTR_DISPOFF);
    HuSprBankSet(lbl_1_bss_900[3], no, bank);
}

void MdMicMarkerHide(int no)
{
    OMOBJ *obj = lbl_1_bss_1C[0];
    Hu3DModelAttrSet(obj->mdlId[(s16)no], HU3D_ATTR_DISPOFF);
    HuSprScaleSet(lbl_1_bss_900[3], no, 0.8f, 0.8f);
    HuSprAttrSet(lbl_1_bss_900[3], no, HUSPR_ATTR_DISPOFF);
}

void MdMicMarkerUpdate(OMOBJ *obj)
{
    HuVecF pos;
    HuVecF pos2D;
    s16 i;
    for (i = 0; i < 4; i++) {
        Hu3DModelPosGet(obj->mdlId[i], &pos);
        MdMicSmoothV(&pos, &lbl_1_bss_60[i], 3.0f);
        Hu3DModelPosSetV(obj->mdlId[i], &pos);
        Hu3D3Dto2D(&pos, 1, &pos2D);
        HuSprPosSet(lbl_1_bss_900[3], (s16)i, pos2D.x, pos2D.y);
        HuSprScaleSet(lbl_1_bss_900[3], (s16)i, 0.8f, 0.8f);
        Hu3DModelRotGet(obj->mdlId[i], &pos);
        pos.z = MdMicSmooth(pos.z, 0.0f, 3.0f);
        Hu3DModelRotSetV(obj->mdlId[i], &pos);
        Hu3DModelScaleGet(obj->mdlId[i], &pos);
        pos.x = pos.y = pos.z = MdMicSmooth(pos.x, 0.4f, 3.0f);
        Hu3DModelScaleSetV(obj->mdlId[i], &pos);
    }
    MdMicIconUpdate();
}

void MdMicMarkerObjInit(OMOBJ *obj)
{
    s16 i;
    omSetStatBit(obj, OM_STAT_MODELPAUSE);
    for (i = 0; i < 4; i++) {
        if (i == 0) {
            obj->mdlId[i] = Hu3DModelCreateData(DATANUM(DATA_mdmic, 0x13));
            obj->mtnId[i] = Hu3DMotionIDGet(obj->mdlId[0]);
        } else {
            obj->mdlId[i] = Hu3DModelLink(obj->mdlId[0]);
        }
        Hu3DModelLayerSet(obj->mdlId[i], 1);
        Hu3DMotionShiftSet(obj->mdlId[i], obj->mtnId[0], 0.0f, 0.0f, HU3D_MOTATTR_LOOP);
        MdMicMarkerHide(i);
    }
    MdMicIconCloseAll();
    obj->objFunc = MdMicMarkerUpdate;
}

void MdMicMarkerObjKill(OMOBJ *obj)
{
    s16 i;
    if (obj) {
        Hu3DMotionKill(obj->mtnId[0]);
        for (i = 3; i >= 0; i--) {
            Hu3DModelKill(obj->mdlId[i]);
        }
        omDelObjEx(lbl_1_bss_0, obj);
    }
    obj = NULL;
}

s16 MdMicCursorFind(s16 cur, s16 dir1, s16 dir2, s16 dir3, s16 (*link)[9], s16 num)
{
    s16 next;
    s16 i;
    if (dir1 == -1) {
        return -1;
    }
    next = link[cur][dir1];
    if (next == -1) {
        next = MdMicCursorFind(cur, dir2, dir3, -1, link, num);
    }
    for (i = 0; i < num; i++) {
        if (cur != i && link[i][8] != -1 && next == i) {
            next = MdMicCursorFind(next, dir1, dir2, dir3, link, num);
            if (next == -1) {
                next = MdMicCursorFind(cur, dir2, dir3, -1, link, num);
            }
        }
    }
    return next;
}

s16 MdMicCursorDirFind(s16 cur, s16 (*link)[9], s16 dir, s16 num)
{
    s16 dirTbl[12][3] = {
        { 2, 1, 3 }, { 6, 7, 5 }, { 0, 7, 1 }, { 4, 5, 3 },
        { 1, 2, 0 }, { 3, 2, 4 }, { 7, 6, 0 }, { 5, 6, 4 },
        { 1, 0, 2 }, { 7, 0, 6 }, { 3, 4, 2 }, { 5, 4, 6 }
    };
    return MdMicCursorFind(cur, dirTbl[dir][0], dirTbl[dir][1], dirTbl[dir][2], link, num);
}

#define MDMIC_ABS(x) (((x) < 0.0f) ? -(x) : (x))

s16 MdMicCursorMove(s16 padNo, s16 *cur, s16 (*link)[9], s16 num)
{
    s16 next = 0;
    s16 dir = 0;
    HuVecF stick = { 0.0f, 0.0f, 0.0f };
    if (HuPadDStkRep[padNo] & PAD_BUTTON_UP) {
        stick.y = 1.0f;
    } else if (HuPadDStkRep[padNo] & PAD_BUTTON_DOWN) {
        stick.y = -1.0f;
    }
    if (HuPadDStkRep[padNo] & PAD_BUTTON_LEFT) {
        stick.x = -1.0f;
    } else if (HuPadDStkRep[padNo] & PAD_BUTTON_RIGHT) {
        stick.x = 1.0f;
    }
    if (MDMIC_ABS(stick.x) < 0.25f && MDMIC_ABS(stick.y) < 0.25f) {
        return FALSE;
    }
    stick.z = sqrtf((stick.x * stick.x) + (stick.y * stick.y));
    stick.x /= stick.z;
    stick.y /= stick.z;
    if (MDMIC_ABS(stick.y) < 0.25f) {
        if (stick.x > 0.0f) {
            dir = 0;
        } else {
            dir = 1;
        }
    } else if (MDMIC_ABS(stick.x) < 0.25f) {
        if (stick.y > 0.0f) {
            dir = 2;
        } else {
            dir = 3;
        }
    } else {
        if (!padNo) {
        }
        if (MDMIC_ABS(stick.x) > MDMIC_ABS(stick.y)) {
        if (stick.x > 0.0f) {
            if (stick.y > 0.0f) {
                dir = 4;
            } else {
                dir = 5;
            }
        } else {
            if (stick.y > 0.0f) {
                dir = 6;
            } else {
                dir = 7;
            }
        }
    } else {
        if (stick.y > 0.0f) {
            if (stick.x > 0.0f) {
                dir = 8;
            } else {
                dir = 9;
            }
        } else {
            if (stick.x > 0.0f) {
                dir = 10;
            } else {
                dir = 11;
            }
        }
        }
    }
    next = MdMicCursorDirFind(*cur, link, dir, num);
    if (next != -1) {
        link[*cur][8] = -1;
        *cur = next;
        link[*cur][8] = 1;
        HuAudFXPlay(0);
        return TRUE;
    }
    return FALSE;
}

void MdMicPanelAnimSet(s16 mdlNo, s16 animSlot, s16 animDataNo, s16 bank)
{
    MDMIC_MODEL *panel = &lbl_1_bss_29C[mdlNo];
    Hu3DAnimAnimSet(panel->animId[animSlot], lbl_1_bss_814[animDataNo]);
    if (bank != -1) {
        Hu3DAnimBankSet(panel->animId[animSlot], bank);
    }
}

void MdMicPanelAnimSetAll(s16 mdlNo, s16 animDataNo)
{
    s16 i;
    for (i = 0; i < 4; i++) {
        MdMicPanelAnimSet(mdlNo, i, animDataNo, -1);
    }
}

void MdMicPanelPosSet(s16 mdlNo, HuVecF *pos, float scale)
{
    MDMIC_MODEL *panel = &lbl_1_bss_29C[mdlNo];
    Hu3DModelPosSet(panel->mdlId, pos->x, pos->y, pos->z);
    Hu3DModelScaleSet(panel->mdlId, scale, scale, 1.0f);
    Hu3DModelAttrReset(panel->mdlId, HU3D_ATTR_DISPOFF);
}

void MdMicPanelSpinIn(s16 mdlNo, s16 time, s16 maxTime, HuVecF *pos, float scale)
{
    MDMIC_MODEL *panel = &lbl_1_bss_29C[mdlNo];
    float value;
    if (time == 0) {
        if (lbl_1_bss_42 == 0) {
            HuAudFXPlay(52);
            lbl_1_bss_42 = 1;
        }
        Hu3DModelPosSet(panel->mdlId, pos->x, pos->y, pos->z);
        Hu3DModelRotSet(panel->mdlId, 0.0f, 0.0f, 0.0f);
        Hu3DModelScaleSet(panel->mdlId, 0.0f, 0.0f, 0.0f);
        Hu3DModelAttrReset(panel->mdlId, HU3D_ATTR_DISPOFF);
    } else {
        lbl_1_bss_42 = 0;
    }
    value = MdMicLerp(-540.0f, 0.0f, time, maxTime);
    Hu3DModelRotSet(panel->mdlId, 0.0f, value, 0.0f);
    value = MdMicLerp(0.0f, scale, time, maxTime);
    Hu3DModelScaleSet(panel->mdlId, value, value, 1.0f);
}

void MdMicPanelSpinOut(s16 mdlNo, s16 time, s16 maxTime)
{
    MDMIC_MODEL *panel = &lbl_1_bss_29C[mdlNo];
    float value;
    if (time == 0) {
        if (lbl_1_bss_42 == 0) {
            HuAudFXPlay(53);
            lbl_1_bss_42 = 1;
        }
        Hu3DModelPosGet(panel->mdlId, &panel->pos);
        Hu3DModelRotGet(panel->mdlId, &panel->rot);
        Hu3DModelScaleGet(panel->mdlId, &panel->scale);
    } else {
        lbl_1_bss_42 = 0;
    }
    value = MdMicLerp(panel->rot.y, panel->rot.y - 540.0f, time, maxTime);
    Hu3DModelRotSet(panel->mdlId, 0.0f, value, 0.0f);
    value = MdMicLerp(panel->scale.x, 0.0f, time, maxTime);
    Hu3DModelScaleSet(panel->mdlId, value, value, 1.0f);
    if (time <= maxTime) {
        Hu3DModelAttrReset(panel->mdlId, HU3D_ATTR_DISPOFF);
    }
}

void MdMicPanelMove(s16 mdlNo, s16 time, s16 maxTime, HuVecF *end, float scaleEnd)
{
    MDMIC_MODEL *panel = &lbl_1_bss_29C[mdlNo];
    HuVecF newPos;
    float value;
    if (time == 0) {
        Hu3DModelPosGet(panel->mdlId, &panel->pos);
        Hu3DModelRotGet(panel->mdlId, &panel->rot);
        Hu3DModelScaleGet(panel->mdlId, &panel->scale);
    }
    newPos.x = MdMicLerp(panel->pos.x, end->x, time, maxTime);
    newPos.y = MdMicLerp(panel->pos.y, end->y, time, maxTime);
    newPos.z = MdMicLerp(panel->pos.z, end->z, time, maxTime);
    Hu3DModelPosSet(panel->mdlId, newPos.x, newPos.y, newPos.z);
    value = MdMicLerp(panel->scale.x, scaleEnd, time, maxTime);
    Hu3DModelScaleSet(panel->mdlId, value, value, 1.0f);
}

void MdMicPanelFlip(s16 mdlNo, s16 animBase, s16 animNo, s16 time, s16 maxTime, s16 turnNum)
{
    MDMIC_MODEL *panel = &lbl_1_bss_29C[mdlNo];
    HuVecF rot;
    if (time == 0 || time >= maxTime) {
        Hu3DModelRotSet(panel->mdlId, 0.0f, 0.0f, 0.0f);
    }
    if (time >= maxTime) {
        MdMicPanelAnimSetAll(mdlNo, animNo + animBase);
        return;
    }
    Hu3DModelRotGet(panel->mdlId, &rot);
    rot.y = MdMicLerp(0.0f, 180.0f * turnNum, time, maxTime);
    if (MDMIC_ABS(rot.y) >= 90.0f) {
        MdMicPanelAnimSetAll(mdlNo, animNo + animBase);
    }
    Hu3DModelRotSetV(panel->mdlId, &rot);
}

void MdMicPanelFlipB(s16 mdlNo, s16 animBase, s16 animNo, s16 time, s16 maxTime, s16 turnNum, s16 hideF)
{
    MDMIC_MODEL *panel = &lbl_1_bss_29C[mdlNo];
    HuVecF rot;
    if (time == 0 || time >= maxTime) {
        Hu3DModelRotSet(panel->mdlId, 0.0f, 0.0f, 0.0f);
    }
    if (time >= maxTime) {
        MdMicPanelAnimSetAll(mdlNo, animNo + animBase);
        return;
    }
    Hu3DModelRotGet(panel->mdlId, &rot);
    rot.y = MdMicLerp(0.0f, 180.0f * turnNum, time, maxTime);
    if (MDMIC_ABS(rot.y) >= 90.0f) {
        MdMicPanelAnimSetAll(mdlNo, animNo + animBase);
        if (hideF == 0) {
            Hu3DModelAttrReset(panel->mdlId, HU3D_ATTR_DISPOFF);
        } else {
            Hu3DModelAttrSet(panel->mdlId, HU3D_ATTR_DISPOFF);
        }
    }
    Hu3DModelRotSetV(panel->mdlId, &rot);
}

void MdMicPanelRotReset(s16 mdlNo, float rotY, s16 time, s16 maxTime)
{
    MDMIC_MODEL *panel = &lbl_1_bss_29C[mdlNo];
    float value;
    if (time == 0) {
        Hu3DModelRotGet(panel->mdlId, &panel->rot);
        if (panel->rot.y - rotY > 180.0f) {
            panel->rot.y -= 360.0f;
        } else if (panel->rot.y - rotY < -180.0f) {
            panel->rot.y += 360.0f;
        }
    }
    value = MdMicLerp(panel->rot.y, 0.0f, time, maxTime);
    Hu3DModelRotSet(panel->mdlId, 0.0f, value, 0.0f);
}

void MdMicPanelStatSet(s16 stat)
{
    lbl_1_bss_24->mtnId[0] = stat;
}

s16 MdMicPanelStatGet(void)
{
    return lbl_1_bss_24->mtnId[0];
}

s16 MdMicPanelTimeCheck(void)
{
    OMOBJ *obj = lbl_1_bss_24;
    if (obj->work[0] >= 10) {
        return TRUE;
    } else {
        return FALSE;
    }
}

void MdMicPanelFuncStart(OMOBJ_FUNC func)
{
    OMOBJ *obj = lbl_1_bss_24;
    MdMicPanelStatSet(0);
    obj->work[0] = 0;
    obj->work[1] = 0;
    obj->work[2] = 0;
    obj->work[3] = 0;
    obj->objFunc = func;
    while (lbl_1_bss_24->mtnId[0] == 0) {
        HuPrcVSleep();
    }
}

void MdMicPanelInit(void)
{
    char *texName[4] = { "ys77120", "ys77121", "ys77060", "ys77061" };
    s16 i;
    s16 j;
    for (i = 0; i < 29; i++) {
        lbl_1_bss_814[i] = HuSprAnimDataRead(lbl_1_data_848[i]);
    }
    for (i = 0; i < 25; i++) {
        memset(&lbl_1_bss_29C[i], 0, sizeof(MDMIC_MODEL));
        if (i == 0) {
            lbl_1_bss_29C[i].mdlId = Hu3DModelCreateData(DATANUM(DATA_mdmic, 0x1A));
        } else {
            lbl_1_bss_29C[i].mdlId = Hu3DModelLink(lbl_1_bss_29C[0].mdlId);
        }
        for (j = 0; j < 4; j++) {
            lbl_1_bss_29C[i].animId[j] = Hu3DAnimCreate(lbl_1_bss_814[0], lbl_1_bss_29C[i].mdlId, texName[j]);
        }
        Hu3DModelLayerSet(lbl_1_bss_29C[i].mdlId, 1);
        Hu3DModelAttrSet(lbl_1_bss_29C[i].mdlId, HU3D_ATTR_DISPOFF);
    }
    lbl_1_bss_24 = omAddObjEx(lbl_1_bss_0, 0x1000, 0, 1, -1, NULL);
}

void MdMicPanelKill(void)
{
    s16 i;
    s16 j;
    if (lbl_1_bss_24) {
        MdMicPanelStatSet(-1);
        for (i = 24; i >= 0; i--) {
            for (j = 0; j < 4; j++) {
                Hu3DAnimKill(lbl_1_bss_29C[i].animId[j]);
            }
            Hu3DModelKill(lbl_1_bss_29C[i].mdlId);
        }
    }
    lbl_1_bss_24 = NULL;
}

void MdMicPlayerNumSelMain(OMOBJ *obj)
{
    s16 i;
    s16 maxNum = 0;
    s16 minNum;
    if (lbl_1_bss_9DC.modeNo == 2) {
        minNum = 1;
    } else {
        minNum = 1;
    }
    for (i = 0; i < 4; i++) {
        if (HuPadStatGet(i) == 0) {
            maxNum++;
        }
    }
    if (maxNum < minNum) {
        maxNum = minNum;
    }
    if (maxNum >= lbl_1_bss_9DC.playerNum) {
        if (obj->work[0]++ > 10) {
            if (HuPadDStkRep[0] & PAD_BUTTON_LEFT) {
                lbl_1_bss_9DC.playerNum--;
                if (lbl_1_bss_9DC.playerNum < minNum) {
                    lbl_1_bss_9DC.playerNum = maxNum;
                }
                obj->work[0] = 0;
                obj->work[1] = 0;
                MdMicIconPush(4);
            } else if (HuPadDStkRep[0] & PAD_BUTTON_RIGHT) {
                lbl_1_bss_9DC.playerNum++;
                if (lbl_1_bss_9DC.playerNum >= maxNum + 1) {
                    lbl_1_bss_9DC.playerNum = minNum;
                }
                obj->work[0] = 0;
                obj->work[1] = 1;
                MdMicIconPush(5);
            }
            if (maxNum == minNum) {
                obj->work[0] = 12;
                if (obj->work[3] == 1) {
                    obj->work[3] = 0;
                    MdMicIconClose(4);
                    MdMicIconClose(5);
                }
            } else if (obj->work[3] == 0) {
                obj->work[3] = 1;
                MdMicIconOpen(4, &lbl_1_data_8BC[0], -180.0f, 0.0f);
                MdMicIconOpen(5, &lbl_1_data_8BC[0], 180.0f, 0.0f);
            }
        }
    } else {
        lbl_1_bss_9DC.playerNum = maxNum;
        obj->work[0] = 0;
        obj->work[1] = 0;
    }
    if (lbl_1_bss_9DC.modeNo == 2) {
        if (obj->work[0] <= 10) {
            for (i = 0; i < 4; i++) {
                if (obj->work[1]) {
                    if (i < lbl_1_bss_9DC.playerNum) {
                        MdMicPanelFlip(i + 17, 18, 1, obj->work[0], 10, 1);
                    } else {
                        MdMicPanelFlip(i + 17, 18, 0, obj->work[0], 10, 1);
                    }
                } else {
                    if (i < lbl_1_bss_9DC.playerNum) {
                        MdMicPanelFlip(i + 17, 18, 1, obj->work[0], 10, -1);
                    } else {
                        MdMicPanelFlip(i + 17, 18, 0, obj->work[0], 10, -1);
                    }
                }
            }
        }
    } else {
        if (obj->work[0] <= 10) {
            for (i = 0; i < 4; i++) {
                if (obj->work[1]) {
                    if (i < lbl_1_bss_9DC.playerNum) {
                        MdMicPanelFlipB(i + 17, 18, 1, obj->work[0], 10, 1, 0);
                    } else {
                        MdMicPanelFlipB(i + 17, 18, 0, obj->work[0], 10, 1, 1);
                    }
                } else {
                    if (i < lbl_1_bss_9DC.playerNum) {
                        MdMicPanelFlipB(i + 17, 18, 1, obj->work[0], 10, -1, 0);
                    } else {
                        MdMicPanelFlipB(i + 17, 18, 0, obj->work[0], 10, -1, 1);
                    }
                }
            }
        }
    }
}

void MdMicPlayerNumSelStart(OMOBJ *obj)
{
    obj->work[0] = 10;
    obj->objFunc = MdMicPlayerNumSelMain;
    lbl_1_bss_24->mtnId[0] = 1;
}

void MdMicPlayerNumSelEnd(OMOBJ *obj)
{
    MdMicIconClose(4);
    MdMicIconClose(5);
    obj->objFunc = NULL;
    lbl_1_bss_24->mtnId[0] = 1;
}

void MdMicPlayerNumSelOpen(OMOBJ *obj)
{
    s16 i;
    s16 minNum;
    if (lbl_1_bss_9DC.modeNo == 2) {
        minNum = 1;
    } else {
        minNum = 1;
    }
    for (i = 0; i < 4; i++) {
        MdMicPanelSpinIn(i + 17, obj->work[0], 10, &lbl_1_data_8BC[i + 33], 1.25f);
    }
    if (obj->work[0] == 0) {
        for (i = 0, lbl_1_bss_9DC.playerNum = 0; i < 4; i++) {
            if (HuPadStatGet(i) == 0) {
                lbl_1_bss_9DC.playerNum++;
            }
        }
        if (lbl_1_bss_9DC.playerNum < minNum) {
            lbl_1_bss_9DC.playerNum = minNum;
        }
        for (i = 0; i < 4; i++) {
            if (i < lbl_1_bss_9DC.playerNum) {
                MdMicPanelAnimSetAll(i + 17, 19);
            } else {
                MdMicPanelAnimSetAll(i + 17, 18);
                if (lbl_1_bss_9DC.modeNo == 0) {
                    Hu3DModelAttrSet(lbl_1_bss_29C[i + 17].mdlId, HU3D_ATTR_DISPOFF);
                }
            }
        }
    }
    if (obj->work[0]++ > 10) {
        obj->objFunc = NULL;
        MdMicPanelStatSet(1);
    }
}

void MdMicComModelOut(OMOBJ *obj)
{
    s16 i;
    s16 time;
    MDMIC_MODEL *charP;
    float value;

    for (i = 0; i < 4; i++) {
        time = obj->work[0];
        charP = &lbl_1_bss_29C[(s16)(i + 17)];
        if (time == 0) {
            if (lbl_1_bss_42 == 0) {
                HuAudFXPlay(53);
                lbl_1_bss_42 = 1;
            }
            Hu3DModelPosGet(charP->mdlId, &charP->pos);
            Hu3DModelRotGet(charP->mdlId, &charP->rot);
            Hu3DModelScaleGet(charP->mdlId, &charP->scale);
        } else {
            lbl_1_bss_42 = 0;
        }
        value = MdMicLerp(charP->rot.y, charP->rot.y - 540.0f, time, 10.0f);
        Hu3DModelRotSet(charP->mdlId, 0.0f, value, 0.0f);
        value = MdMicLerp(charP->scale.x, 0.0f, time, 10.0f);
        Hu3DModelScaleSet(charP->mdlId, value, value, 1.0f);
        if (time <= 10) {
            Hu3DModelAttrReset(charP->mdlId, 1);
        }
        if (i >= lbl_1_bss_9DC.playerNum && lbl_1_bss_9DC.modeNo == 0) {
            Hu3DModelAttrSet(lbl_1_bss_29C[i + 17].mdlId, HU3D_ATTR_DISPOFF);
        }
    }
    if (obj->work[0]++ > 10) {
        obj->objFunc = NULL;
        lbl_1_bss_24->mtnId[0] = 1;
    }
}

void MdMicCharModelSpin(s16 charNo)
{
    MDMIC_MODEL *charP = &lbl_1_bss_29C[charNo];
    HuVecF rot;

    Hu3DModelRotGet(charP->mdlId, &rot);
    rot.y += 6.0f;
    if (rot.y > 360.0f) {
        rot.y -= 360.0f;
    }
    Hu3DModelRotSetV(charP->mdlId, &rot);
}

void MdMicCharModelRotReset(s16 charNo)
{
    MDMIC_MODEL *charP = &lbl_1_bss_29C[charNo];

    Hu3DModelRotSet(charP->mdlId, 0.0f, 0.0f, 0.0f);
}

MDMIC_CHARSLOT lbl_1_data_E90[11] = {
    { { -1, -1, 1, 5, 4, -1, -1, -1 }, -1 },
    { { -1, -1, 2, 6, 5, 4, 0, -1 }, -1 },
    { { -1, -1, 3, -1, 6, 5, 1, -1 }, -1 },
    { { -1, -1, -1, -1, -1, 6, 2, -1 }, -1 },
    { { 0, 1, 5, 9, 8, 7, -1, -1 }, -1 },
    { { 1, 2, 6, 10, 9, 8, 4, 0 }, -1 },
    { { 2, 3, 10, 10, 10, 9, 5, 1 }, -1 },
    { { -1, 4, 8, -1, -1, -1, -1, -1 }, -1 },
    { { 4, 5, 9, -1, -1, -1, 7, -1 }, -1 },
    { { 5, 6, 10, -1, -1, -1, 8, 4 }, -1 },
    { { 6, -1, -1, -1, -1, -1, 9, 5 }, -1 },
};

void MdMicCharSelMain(OMOBJ *obj)
{
    s16 i;
    s16 j;
    MDMIC_PLAYER *player;

    for (i = 0, player = lbl_1_bss_9A4; i < 4; i++, player++) {
        if (player->com != 0) {
            continue;
        }
        if (player->state == 0) {
            if (obj->work[i]++ > 10) {
                if (MdMicCursorMove(player->padNo, &player->charNo, (s16 (*)[9])lbl_1_data_E90, 11) != 0) {
                    MdMicMarkerPosSet(i, &lbl_1_data_8BC[player->charNo + 14]);
                    obj->work[i] = 0;
                } else if (HuPadBtnDown[player->padNo] & PAD_BUTTON_A) {
                    if (lbl_1_bss_2C == 0 && player->charNo == 10) {
                        HuAudFXPlay(4);
                    } else {
                        CharFXPlay(player->charNo, 0x24B);
                        player->state = 1;
                        MdMicMarkerHide(i);
                        MdMicIconAOn(i, player->padNo);
                        MdMicPanelAnimSet((s16)player->charNo, 0, (s16)player->charNo, 1);
                        MdMicPanelAnimSet((s16)player->charNo, 2, (s16)player->charNo, 1);
                        fn_1_3C258(i, &lbl_1_data_8BC[player->charNo + 14], player->padNo);
                    }
                }
            }
        } else if (HuPadBtnDown[player->padNo] & PAD_BUTTON_B) {
            player->state = 0;
            MdMicMarkerShow(i, &lbl_1_data_8BC[player->charNo + 14], player->padNo);
            MdMicIconAOff(i);
            MdMicPanelAnimSet((s16)player->charNo, 0, (s16)player->charNo, 0);
            MdMicPanelAnimSet((s16)player->charNo, 2, (s16)player->charNo, 0);
        }
    }
    for (i = 0; i < 11; i++) {
        for (j = 0, player = lbl_1_bss_9A4; j < 4; j++, player++) {
            if (player->com == 0 && player->charNo == i && player->state == 0) {
                break;
            }
        }
        if (j == 4) {
            MdMicCharModelRotReset(i);
        } else {
            MdMicCharModelSpin(i);
        }
    }
}

void MdMicCharSelInit(OMOBJ *obj)
{
    s16 i;
    MDMIC_PLAYER *player;

    for (i = 0, player = lbl_1_bss_9A4; i < 4; i++, player++) {
        if (player->com == 0 && player->state == 0) {
            lbl_1_data_E90[player->charNo].owner = 1;
            MdMicMarkerShow(i, &lbl_1_data_8BC[player->charNo + 14], player->padNo);
        }
    }
    obj->work[0] = 10;
    obj->objFunc = MdMicCharSelMain;
    lbl_1_bss_24->mtnId[0] = 1;
}

void MdMicCharSelClose(OMOBJ *obj)
{
    s16 i;
    MDMIC_PLAYER *player;

    for (i = 0, player = lbl_1_bss_9A4; i < 4; i++, player++) {
        if (player->com == 0 && player->state == 0) {
            MdMicMarkerHide(i);
        }
    }
    for (i = 0; i < 11; i++) {
        MdMicCharModelRotReset(i);
    }
    obj->objFunc = NULL;
    lbl_1_bss_24->mtnId[0] = 1;
}

void MdMicCharSelReset(OMOBJ *obj)
{
    MDMIC_PLAYER *player = lbl_1_bss_9A4;

    player->state = 0;
    MdMicIconAOff(0);
    MdMicPanelAnimSet((s16)player->charNo, 0, (s16)player->charNo, 0);
    MdMicPanelAnimSet((s16)player->charNo, 2, (s16)player->charNo, 0);
    obj->objFunc = NULL;
    lbl_1_bss_24->mtnId[0] = 1;
}

void MdMicComSelMain(OMOBJ *obj)
{
    s16 i;
    s16 j;
    MDMIC_PLAYER *player;
    HuVecF pos;

    for (i = 0, player = lbl_1_bss_9A4; i < 4; i++, player++) {
        if (player->com != 1) {
            continue;
        }
        if (player->state == 2) {
            continue;
        }
        if (player->state == 0) {
            if (obj->work[0]++ > 10) {
                if (MdMicCursorMove(0, &player->charNo, (s16 (*)[9])lbl_1_data_E90, 11) != 0) {
                    MdMicMarkerPosSet(i, &lbl_1_data_8BC[player->charNo + 14]);
                    obj->work[0] = 0;
                } else if (HuPadBtnDown[0] & PAD_BUTTON_A) {
                    if (lbl_1_bss_2C == 0 && player->charNo == 10) {
                        HuAudFXPlay(4);
                    } else {
                        CharFXPlay(player->charNo, 0x24B);
                        player->state = 1;
                        player->comDif = 1;
                        MdMicMarkerHide(i);
                        MdMicIconAOn(i, player->comDif + 5);
                        MdMicPanelAnimSet((s16)player->charNo, 0, (s16)player->charNo, 1);
                        MdMicPanelAnimSet((s16)player->charNo, 2, (s16)player->charNo, 1);
                        Hu3DModelPosGet(lbl_1_bss_29C[player->charNo].mdlId, &pos);
                        MdMicIconOpen(4, &pos, -40.0f, -45.0f);
                        MdMicIconOpen(5, &pos, 40.0f, -45.0f);
                        fn_1_3C258(i, &lbl_1_data_8BC[player->charNo + 14], 4);
                    }
                } else if (HuPadBtnDown[0] & PAD_BUTTON_B) {
                    HuAudFXPlay(3);
                    lbl_1_data_E90[player->charNo].owner = -1;
                    MdMicMarkerHide(i);
                    for (j = 3; j >= 0; j--) {
                        if (lbl_1_bss_9A4[j].com == 1 && lbl_1_bss_9A4[j].state == 2) {
                            lbl_1_bss_9A4[j].state = 0;
                            lbl_1_data_E90[lbl_1_bss_9A4[j].charNo].owner = -1;
                            MdMicIconAOff(j);
                            MdMicPanelAnimSet((s16)lbl_1_bss_9A4[j].charNo, 0, (s16)lbl_1_bss_9A4[j].charNo, 0);
                            MdMicPanelAnimSet((s16)lbl_1_bss_9A4[j].charNo, 2, (s16)lbl_1_bss_9A4[j].charNo, 0);
                            break;
                        }
                    }
                    if (j != -1) {
                        obj->objFunc = MdMicComSelInit;
                    } else {
                        obj->objFunc = NULL;
                    }
                }
            }
        } else if (player->state == 1) {
            if (obj->work[0]++ > 10) {
                if (HuPadDStkRep[0] & PAD_BUTTON_LEFT) {
                    player->comDif--;
                    if (lbl_1_bss_2E == 0) {
                        if (player->comDif < 0) {
                            player->comDif += 3;
                        }
                    } else if (player->comDif < 0) {
                        player->comDif += 4;
                    }
                    obj->work[0] = 0;
                    MdMicIconPush(4);
                } else if (HuPadDStkRep[0] & PAD_BUTTON_RIGHT) {
                    player->comDif++;
                    if (lbl_1_bss_2E == 0) {
                        if (player->comDif > 2) {
                            player->comDif -= 3;
                        }
                    } else if (player->comDif > 3) {
                        player->comDif -= 4;
                    }
                    obj->work[0] = 0;
                    MdMicIconPush(5);
                } else if (HuPadBtnDown[0] & PAD_BUTTON_A) {
                    HuAudFXPlay(1);
                    player->state = 2;
                    MdMicIconClose(4);
                    MdMicIconClose(5);
                    for (j = 0; j < 4; j++) {
                        if (lbl_1_bss_9A4[j].com == 1 && lbl_1_bss_9A4[j].state == 0) {
                            break;
                        }
                    }
                    if (j != 4) {
                        obj->objFunc = MdMicComSelInit;
                    } else {
                        obj->objFunc = NULL;
                    }
                } else if (HuPadBtnDown[0] & PAD_BUTTON_B) {
                    HuAudFXPlay(3);
                    player->state = 0;
                    MdMicIconClose(4);
                    MdMicIconClose(5);
                    MdMicPanelAnimSet((s16)player->charNo, 0, (s16)player->charNo, 0);
                    MdMicPanelAnimSet((s16)player->charNo, 2, (s16)player->charNo, 0);
                    MdMicMarkerShow(i, &lbl_1_data_8BC[player->charNo + 14], 4);
                    MdMicIconAOff(i);
                }
            }
            MdMicIconABankSet(i, player->comDif + 5);
        }
        break;
    }
    for (i = 0; i < 11; i++) {
        if (player->charNo == i && player->state == 0) {
            MdMicCharModelSpin(i);
        } else {
            MdMicCharModelRotReset(i);
        }
    }
}

void MdMicComSelInit(OMOBJ *obj)
{
    s16 i;
    s16 j;
    MDMIC_PLAYER *player;
    HuVecF pos;

    for (i = 0, player = lbl_1_bss_9A4; i < 4; i++, player++) {
        if (player->com != 1) {
            continue;
        }
        if (player->state == 0) {
            for (j = 0; j < 11; j++) {
                if (lbl_1_data_E90[j].owner == -1) {
                    player->charNo = j;
                    lbl_1_data_E90[j].owner = 1;
                    break;
                }
            }
            MdMicMarkerShow(i, &lbl_1_data_8BC[player->charNo + 14], 4);
            break;
        }
        if (player->state == 1) {
            Hu3DModelPosGet(lbl_1_bss_29C[player->charNo].mdlId, &pos);
            MdMicIconOpen(4, &pos, -40.0f, -45.0f);
            MdMicIconOpen(5, &pos, 40.0f, -45.0f);
            break;
        }
    }
    obj->work[0] = 10;
    obj->objFunc = MdMicComSelMain;
    lbl_1_bss_24->mtnId[0] = 1;
}

void MdMicComSelClose(OMOBJ *obj)
{
    s16 i;
    MDMIC_PLAYER *player;

    for (i = 0, player = lbl_1_bss_9A4; i < 4; i++, player++) {
        if (player->com != 1) {
            continue;
        }
        if (player->state == 0) {
            lbl_1_data_E90[player->charNo].owner = -1;
            MdMicMarkerHide(i);
            break;
        }
        if (player->state == 1) {
            MdMicIconClose(4);
            MdMicIconClose(5);
            break;
        }
    }
    for (i = 0; i < 11; i++) {
        MdMicCharModelRotReset(i);
    }
    obj->objFunc = NULL;
    lbl_1_bss_24->mtnId[0] = 1;
}

void MdMicComCharSelMain(OMOBJ *obj)
{
    s16 i;
    s16 j;
    MDMIC_PLAYER *player;

    for (i = 0, player = lbl_1_bss_9A4; i < 4; i++, player++) {
        if (player->com != 1 || player->state == 1) {
            continue;
        }
        if (player->state == 0) {
            if (obj->work[0]++ <= 10) {
                break;
            }
            if (MdMicCursorMove(0, &player->charNo, (s16 (*)[9])lbl_1_data_E90, 11) != 0) {
                MdMicMarkerPosSet(i, &lbl_1_data_8BC[player->charNo + 14]);
                obj->work[0] = 0;
                break;
            }
            if (HuPadBtnDown[0] & PAD_BUTTON_A) {
                if (lbl_1_bss_2C == 0 && player->charNo == 10) {
                    HuAudFXPlay(4);
                    break;
                }
                CharFXPlay(player->charNo, 0x24B);
                player->state = 1;
                player->comDif = 1;
                MdMicMarkerHide(i);
                MdMicIconAOn(i, 4);
                MdMicPanelAnimSet((s16)player->charNo, 0, (s16)player->charNo, 1);
                MdMicPanelAnimSet((s16)player->charNo, 2, (s16)player->charNo, 1);
                fn_1_3C258(i, &lbl_1_data_8BC[player->charNo + 14], 4);
                for (j = 0; j < 4; j++) {
                    if (lbl_1_bss_9A4[j].com == 1 && lbl_1_bss_9A4[j].state == 0) {
                        break;
                    }
                }
                if (j != 4) {
                    obj->objFunc = MdMicComCharSelInit;
                } else {
                    obj->objFunc = NULL;
                }
                break;
            }
            if (HuPadBtnDown[0] & PAD_BUTTON_B) {
                HuAudFXPlay(3);
                lbl_1_data_E90[player->charNo].owner = -1;
                MdMicMarkerHide(i);
                for (j = 3; j >= 0; j--) {
                    if (lbl_1_bss_9A4[j].com == 1 && lbl_1_bss_9A4[j].state == 1) {
                        lbl_1_bss_9A4[j].state = 0;
                        lbl_1_data_E90[lbl_1_bss_9A4[j].charNo].owner = -1;
                        MdMicIconAOff(j);
                        MdMicPanelAnimSet((s16)lbl_1_bss_9A4[j].charNo, 0, (s16)lbl_1_bss_9A4[j].charNo, 0);
                        MdMicPanelAnimSet((s16)lbl_1_bss_9A4[j].charNo, 2, (s16)lbl_1_bss_9A4[j].charNo, 0);
                        break;
                    }
                }
                if (j != -1) {
                    obj->objFunc = MdMicComCharSelInit;
                } else {
                    obj->objFunc = NULL;
                }
            }
        }
        break;
    }
    for (i = 0; i < 11; i++) {
        if (player->charNo == i && player->state == 0) {
            MdMicCharModelSpin(i);
        } else {
            MdMicCharModelRotReset(i);
        }
    }
}

void MdMicComCharSelInit(OMOBJ *obj)
{
    s16 i;
    s16 j;
    MDMIC_PLAYER *player;

    for (i = 0, player = lbl_1_bss_9A4; i < 4; i++, player++) {
        if (player->com == 1 && player->state == 0) {
            for (j = 0; j < 11; j++) {
                if (lbl_1_data_E90[j].owner == -1) {
                    player->charNo = j;
                    lbl_1_data_E90[j].owner = 1;
                    break;
                }
            }
            MdMicMarkerShow(i, &lbl_1_data_8BC[player->charNo + 14], 4);
            break;
        }
    }
    obj->work[0] = 10;
    obj->objFunc = MdMicComCharSelMain;
    lbl_1_bss_24->mtnId[0] = 1;
}

void MdMicComCharSelClose(OMOBJ *obj)
{
    s16 i;
    MDMIC_PLAYER *player;

    for (i = 0, player = lbl_1_bss_9A4; i < 4; i++, player++) {
        if (player->com == 1 && player->state == 0) {
            lbl_1_data_E90[player->charNo].owner = -1;
            MdMicMarkerHide(i);
            break;
        }
    }
    for (i = 0; i < 11; i++) {
        MdMicCharModelRotReset(i);
    }
    obj->objFunc = NULL;
    lbl_1_bss_24->mtnId[0] = 1;
}

void MdMicCharSelOpen(OMOBJ *obj)
{
    s16 i;
    s16 j;
    s16 time;
    MDMIC_PLAYER *player;
    MDMIC_MODEL *charP;
    OMOBJ *mainObj;
    float value;

    if (obj->work[0] == 0) {
        mainObj = lbl_1_bss_8;
        mainObj->work[2] = 2;
        mainObj->work[3] = 0;
        HuWinDispOff(lbl_1_bss_298);
        for (i = 0; i < 11; i++) {
            MdMicPanelAnimSetAll(i, i);
            MdMicPanelAnimSet(i, 1, i, 2);
            MdMicPanelAnimSet(i, 3, i, 2);
            lbl_1_data_E90[i].owner = -1;
        }
        if (lbl_1_bss_2C == 0) {
            MdMicPanelAnimSetAll(10, 11);
        }
        for (j = 0, player = lbl_1_bss_9A4; j < 4; j++, player++) {
            player->state = 0;
            player->unk2 = 0;
            player->comDif = 0;
            player->charNo = j;
            player->padNo = j;
        }
    }
    for (i = 0; i < 11; i++) {
        time = obj->work[0];
        charP = &lbl_1_bss_29C[i];
        if (time == 0) {
            if (lbl_1_bss_42 == 0) {
                HuAudFXPlay(52);
                lbl_1_bss_42 = 1;
            }
            Hu3DModelPosSet(charP->mdlId, lbl_1_data_8BC[i + 14].x, lbl_1_data_8BC[i + 14].y, lbl_1_data_8BC[i + 14].z);
            Hu3DModelRotSet(charP->mdlId, 0.0f, 0.0f, 0.0f);
            Hu3DModelScaleSet(charP->mdlId, 0.0f, 0.0f, 0.0f);
            Hu3DModelAttrReset(charP->mdlId, 1);
        } else {
            lbl_1_bss_42 = 0;
        }
        value = MdMicLerp(-540.0f, 0.0f, time, 10.0f);
        Hu3DModelRotSet(charP->mdlId, 0.0f, value, 0.0f);
        value = MdMicLerp(0.0f, 1.25f, time, 10.0f);
        Hu3DModelScaleSet(charP->mdlId, value, value, 1.0f);
    }
    if (obj->work[0]++ > 10) {
        obj->objFunc = NULL;
        lbl_1_bss_24->mtnId[0] = 1;
    }
}

void MdMicPlayerMoveIn(OMOBJ *obj)
{
    s16 i;
    s16 j;
    for (i = 0; i < 11; i++) {
        for (j = 0; j < 4; j++) {
            if (i == lbl_1_bss_9A4[j].charNo) {
                break;
            }
        }
        if (j == 4) {
            MdMicPanelSpinOut(i, obj->work[0], 10);
        }
    }
    if (obj->work[0] >= 10) {
        for (i = 0; i < 4; i++) {
            MdMicPanelMove((s16)lbl_1_bss_9A4[i].charNo, obj->work[0] - 10, 10, &lbl_1_data_8BC[i + 25], 1.25f);
        }
    }
    if (obj->work[0]++ > 20) {
        if (lbl_1_bss_9DC.modeNo != 2) {
            MdMicDescFadeIn(lbl_1_bss_9DC.modeNo);
        }
        obj->objFunc = NULL;
        MdMicPanelStatSet(1);
    }
}

void MdMicHumanMoveIn(OMOBJ *obj)
{
    s16 i;
    s16 j;
    s16 num;
    HuVecF pos;
    num = 0;
    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_9A4[i].com == 0) {
            num++;
        }
    }
    for (i = 0; i < 11; i++) {
        for (j = 0; j < 4; j++) {
            if (lbl_1_bss_9A4[j].com == 0 && i == lbl_1_bss_9A4[j].charNo) {
                break;
            }
        }
        if (j == 4) {
            MdMicPanelSpinOut(i, obj->work[0], 10);
        }
    }
    if (obj->work[0] >= 10) {
        for (j = 0, i = 0; i < 4; i++) {
            if (lbl_1_bss_9A4[i].com == 1) {
                continue;
            }
            switch (num) {
                case 2:
                    pos.x = lbl_1_data_8BC[j + 46].x;
                    pos.y = 125.0f;
                    pos.z = lbl_1_data_8BC[j + 46].z;
                    MdMicPanelMove((s16)lbl_1_bss_9A4[i].charNo, obj->work[0] - 10, 10, &pos, 1.25f);
                    j++;
                    break;
                case 3:
                    pos.x = lbl_1_data_8BC[j + 77].x;
                    pos.y = 125.0f;
                    pos.z = lbl_1_data_8BC[j + 77].z;
                    MdMicPanelMove((s16)lbl_1_bss_9A4[i].charNo, obj->work[0] - 10, 10, &pos, 1.25f);
                    j++;
                    break;
                case 4:
                    pos.x = lbl_1_data_8BC[j + 45].x;
                    pos.y = 125.0f;
                    pos.z = lbl_1_data_8BC[j + 45].z;
                    MdMicPanelMove((s16)lbl_1_bss_9A4[i].charNo, obj->work[0] - 10, 10, &pos, 1.25f);
                    j++;
                    break;
            }
        }
    }
    if (obj->work[0]++ > 20) {
        MdMicDescFadeIn(lbl_1_bss_9DC.modeNo);
        obj->objFunc = NULL;
        MdMicPanelStatSet(1);
    }
}

void MdMicPlayerMoveInDesc(OMOBJ *obj)
{
    s16 i;
    s16 j;
    for (i = 0; i < 11; i++) {
        for (j = 0; j < 4; j++) {
            if (i == lbl_1_bss_9A4[j].charNo) {
                break;
            }
        }
        if (j == 4) {
            MdMicPanelSpinOut(i, obj->work[0], 10);
        }
    }
    if (obj->work[0] >= 10) {
        MdMicDescFadeIn(lbl_1_bss_9DC.modeNo);
        for (i = 0; i < 4; i++) {
            MdMicPanelMove((s16)lbl_1_bss_9A4[i].charNo, obj->work[0] - 10, 10, &lbl_1_data_8BC[i + 25], 1.25f);
        }
    }
    if (obj->work[0]++ > 20) {
        obj->objFunc = NULL;
        MdMicPanelStatSet(1);
    }
}

void MdMicPlayerHide(OMOBJ *obj)
{
    s16 i;
    MDMIC_PLAYER *player;
    if (obj->work[0] == 0) {
        for (i = 0; i < 4; i++) {
            lbl_1_bss_E4[i].x = 0.0f;
        }
    }
    for (i = 0, player = lbl_1_bss_9A4; i < 4; i++, player++) {
        MdMicPanelSpinOut((s16)player->charNo, obj->work[0], 10);
    }
    if (obj->work[0]++ > 10) {
        obj->objFunc = NULL;
        lbl_1_bss_24->mtnId[0] = 1;
    }
}

void MdMicCharAllHide(OMOBJ *obj)
{
    s16 i;
    if (obj->work[0] == 0) {
        if (lbl_1_bss_9DC.modeNo != 1) {
            MdMicDescFadeIn(lbl_1_bss_9DC.modeNo);
        }
        for (i = 0; i < 4; i++) {
            lbl_1_bss_E4[i].x = 0.0f;
        }
    }
    for (i = 0; i < 11; i++) {
        MdMicPanelSpinOut(i, obj->work[0], 10);
    }
    if (obj->work[0]++ > 10) {
        obj->objFunc = NULL;
        MdMicPanelStatSet(1);
    }
}

void MdMicBoardFocus(s16 no)
{
    MDMIC_MODEL *mdl = &lbl_1_bss_29C[no + 11];
    HuVecF vec;
    Hu3DModelPosGet(mdl->mdlId, &vec);
    MdMicSmoothV(&vec, &lbl_1_data_8BC[no + 7], 5.0f);
    Hu3DModelPosSetV(mdl->mdlId, &vec);
    if (mdl->time++ > 30) {
        mdl->time = 35;
        Hu3DModelRotGet(mdl->mdlId, &vec);
        vec.y += 3.0f;
        if (vec.y >= 360.0f) {
            vec.y -= 360.0f;
        }
        Hu3DModelRotSetV(mdl->mdlId, &vec);
    }
    Hu3DModelScaleGet(mdl->mdlId, &vec);
    vec.y = vec.x = MdMicSmooth(vec.x, 2.25f, 5.0f);
    Hu3DModelScaleSetV(mdl->mdlId, &vec);
    Hu3DModelLayerSet(mdl->mdlId, 2);
}

void MdMicBoardUnfocus(s16 no)
{
    MDMIC_MODEL *mdl = &lbl_1_bss_29C[no + 11];
    Hu3DModelPosSetV(mdl->mdlId, &lbl_1_data_8BC[no + 1]);
    Hu3DModelRotSet(mdl->mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(mdl->mdlId, 1.25f, 1.25f, 1.0f);
    mdl->time = 0;
    Hu3DModelLayerSet(mdl->mdlId, 1);
}

void MdMicBoardSelUpdate(OMOBJ *obj)
{
    s16 i;
    if (obj->work[0]++ >= 10) {
        if (HuPadDStkRep[0] & PAD_BUTTON_LEFT) {
            lbl_1_bss_9DC.modeNo--;
            if (lbl_1_bss_9DC.modeNo < 0) {
                lbl_1_bss_9DC.modeNo += 3;
            }
            obj->work[0] = 0;
            obj->work[1] = 0;
            MdMicDescFadeIn(lbl_1_bss_9DC.modeNo);
            MdMicIconPush(0);
        } else if (HuPadDStkRep[0] & PAD_BUTTON_RIGHT) {
            lbl_1_bss_9DC.modeNo++;
            if (lbl_1_bss_9DC.modeNo >= 3) {
                lbl_1_bss_9DC.modeNo -= 3;
            }
            obj->work[0] = 0;
            obj->work[1] = 1;
            MdMicDescFadeIn(lbl_1_bss_9DC.modeNo);
            MdMicIconPush(1);
        }
    }
    for (i = 0; i < 3; i++) {
        if (i == lbl_1_bss_9DC.modeNo) {
            MdMicBoardFocus(i);
        } else {
            MdMicBoardUnfocus(i);
        }
    }
}

void MdMicBoardSelStart(OMOBJ *obj)
{
    s16 i;
    for (i = 0; i < 3; i++) {
        lbl_1_bss_29C[i + 11].time = 0;
    }
    MdMicIconOpen(0, lbl_1_data_8BC, -200.0f, 0.0f);
    MdMicIconOpen(1, lbl_1_data_8BC, 200.0f, 0.0f);
    obj->work[0] = 10;
    obj->objFunc = MdMicBoardSelUpdate;
    lbl_1_bss_24->mtnId[0] = 1;
}

void MdMicBoardRotReset(OMOBJ *obj)
{
    s16 i;
    if (obj->work[0] == 0) {
        HuSprAttrSet(lbl_1_bss_900[2], 0, 4);
        lbl_1_data_E64[0] = 0;
        HuSprAttrSet(lbl_1_bss_900[2], 1, 4);
        lbl_1_data_E64[1] = 0;
    }
    for (i = 0; i < 3; i++) {
        lbl_1_bss_29C[i + 11].time = 0;
        MdMicPanelRotReset(i + 11, 0.0f, obj->work[0], 10);
    }
    if (obj->work[0]++ > 10) {
        obj->objFunc = NULL;
        lbl_1_bss_24->mtnId[0] = 1;
    }
}

void MdMicBoardAppear(OMOBJ *obj)
{
    s16 i;
    lbl_1_bss_9DC.modeNo = 0;
    if (obj->work[0] == 0) {
        for (i = 0; i < 3; i++) {
            MdMicPanelAnimSetAll(i + 11, i + 12);
            MdMicPanelAnimSet(i + 11, 1, i + 12, 1);
            MdMicPanelAnimSet(i + 11, 3, i + 12, 1);
        }
    }
    for (i = 0; i < 3; i++) {
        MdMicPanelSpinIn(i + 11, obj->work[0], 10, &lbl_1_data_8BC[i + 1], 1.25f);
    }
    if (obj->work[0]++ > 10) {
        Hu3DZClearLayerSet(2);
        MdMicDescFadeIn(lbl_1_bss_9DC.modeNo);
        obj->objFunc = NULL;
        MdMicPanelStatSet(1);
    }
}

void MdMicPicClose(OMOBJ *obj)
{
    if (obj->work[0] == 0) {
        if (lbl_1_bss_9DC.modeNo != 1) {
            MdMicPicFadeOut();
        } else {
            MdMicPicFadeOutStart();
        }
    }
    if (obj->work[0]++ > 30) {
        obj->objFunc = NULL;
        MdMicPanelStatSet(1);
    }
}

void MdMicBoardDecide(OMOBJ *obj)
{
    s16 i;
    HuVecF rot;
    for (i = 0; i < 3; i++) {
        if (i != lbl_1_bss_9DC.modeNo) {
            MdMicPanelSpinOut(i + 11, obj->work[0], 10);
        }
    }
    if (obj->work[0] >= 10) {
        MdMicPanelMove(lbl_1_bss_9DC.modeNo + 11, obj->work[0] - 10, 10, &lbl_1_data_8BC[13], 1.5f);
        Hu3DModelRotGet(lbl_1_bss_29C[lbl_1_bss_9DC.modeNo + 11].mdlId, &rot);
        rot.y += 54.0f;
        Hu3DModelRotSetV(lbl_1_bss_29C[lbl_1_bss_9DC.modeNo + 11].mdlId, &rot);
    }
    if (obj->work[0] == 20) {
        Hu3DLayerHookReset(2);
        fn_1_3C060(&lbl_1_data_8BC[13]);
        HuAudFXPlay(0x49E);
        MdMicPicSet(lbl_1_bss_9DC.modeNo);
        Hu3DModelAttrSet(lbl_1_bss_29C[lbl_1_bss_9DC.modeNo + 11].mdlId, HU3D_ATTR_DISPOFF);
    }
    if (obj->work[0]++ > 90) {
        obj->objFunc = NULL;
        lbl_1_bss_24->mtnId[0] = 1;
    }
}

void MdMicMdlSpinHide(OMOBJ *obj)
{
    s16 i;
    s16 time;
    MDMIC_MODEL *model;
    float value;

    if (obj->work[0] == 0) {
        OMOBJ *mainObj = lbl_1_bss_8;
        mainObj->work[2] = 2;
        mainObj->work[3] = 0;
        HuWinDispOff(lbl_1_bss_298);
    }
    for (i = 0; i < 3; i++) {
        time = obj->work[0];
        model = &lbl_1_bss_29C[(s16)(i + 11)];
        if (time == 0) {
            if (!lbl_1_bss_42) {
                HuAudFXPlay(53);
                lbl_1_bss_42 = 1;
            }
            Hu3DModelPosGet(model->mdlId, &model->pos);
            Hu3DModelRotGet(model->mdlId, &model->rot);
            Hu3DModelScaleGet(model->mdlId, &model->scale);
        } else {
            lbl_1_bss_42 = 0;
        }
        value = MdMicLerp(model->rot.y, model->rot.y - 540.0f, time, 10.0f);
        Hu3DModelRotSet(model->mdlId, 0.0f, value, 0.0f);
        value = MdMicLerp(model->scale.x, 0.0f, time, 10.0f);
        Hu3DModelScaleSet(model->mdlId, value, value, 1.0f);
        if (time <= 10) {
            Hu3DModelAttrReset(model->mdlId, HU3D_ATTR_DISPOFF);
        }
    }
    if (obj->work[0]++ > 10) {
        Hu3DLayerHookReset(2);
        obj->objFunc = NULL;
        lbl_1_bss_24->mtnId[0] = 1;
    }
}

void MdMicHandicapSelect(OMOBJ *obj)
{
    HuVecF pos;

    if (obj->work[0]++ >= 10) {
        if (HuPadDStkRep[0] & PAD_BUTTON_LEFT) {
            lbl_1_bss_9DC.handicapCursor--;
            if (lbl_1_bss_9DC.handicapCursor < 0) {
                lbl_1_bss_9DC.handicapCursor = lbl_1_bss_9DC.playerNum - 1;
            }
            obj->work[0] = 0;
            MdMicIconPush(4);
        } else if (HuPadDStkRep[0] & PAD_BUTTON_RIGHT) {
            lbl_1_bss_9DC.handicapCursor++;
            if (lbl_1_bss_9DC.handicapCursor >= lbl_1_bss_9DC.playerNum) {
                lbl_1_bss_9DC.handicapCursor = 0;
            }
            obj->work[0] = 0;
            MdMicIconPush(5);
        } else if (HuPadDStkRep[0] & PAD_BUTTON_UP) {
            lbl_1_bss_9A4[lbl_1_bss_9DC.handicapCursor].handicap--;
            if (lbl_1_bss_9A4[lbl_1_bss_9DC.handicapCursor].handicap < 0) {
                lbl_1_bss_9A4[lbl_1_bss_9DC.handicapCursor].handicap += 10;
            }
            obj->work[0] = 0;
            MdMicIconPush(2);
            MdMicIconBBankSet(lbl_1_bss_9DC.handicapCursor, lbl_1_bss_9A4[lbl_1_bss_9DC.handicapCursor].handicap);
        } else if (HuPadDStkRep[0] & PAD_BUTTON_DOWN) {
            lbl_1_bss_9A4[lbl_1_bss_9DC.handicapCursor].handicap++;
            if (lbl_1_bss_9A4[lbl_1_bss_9DC.handicapCursor].handicap > 9) {
                lbl_1_bss_9A4[lbl_1_bss_9DC.handicapCursor].handicap -= 10;
            }
            obj->work[0] = 0;
            MdMicIconPush(3);
            MdMicIconBBankSet(lbl_1_bss_9DC.handicapCursor, lbl_1_bss_9A4[lbl_1_bss_9DC.handicapCursor].handicap);
        }
    }
    Hu3DModelPosGet(lbl_1_bss_29C[lbl_1_bss_9A4[lbl_1_bss_9DC.handicapCursor].charNo].mdlId, &pos);
    MdMicMarkPosSet(2, &pos, 0.0f, -80.0f);
    MdMicMarkPosSet(3, &pos, 0.0f, 80.0f);
}

void MdMicHandicapSelectStart(OMOBJ *obj)
{
    HuVecF pos;

    Hu3DModelPosGet(lbl_1_bss_29C[lbl_1_bss_9A4[lbl_1_bss_9DC.handicapCursor].charNo].mdlId, &pos);
    MdMicIconOpen(2, &pos, 0.0f, -80.0f);
    MdMicIconOpen(3, &pos, 0.0f, 80.0f);
    pos.x = 0.0f;
    switch (lbl_1_bss_9DC.playerNum) {
        case 2:
            MdMicIconOpen(4, &pos, -100.0f, 0.0f);
            MdMicIconOpen(5, &pos, 100.0f, 0.0f);
            break;
        case 3:
            MdMicIconOpen(4, &pos, -140.0f, 0.0f);
            MdMicIconOpen(5, &pos, 140.0f, 0.0f);
            break;
        case 4:
            MdMicIconOpen(4, &pos, -180.0f, 0.0f);
            MdMicIconOpen(5, &pos, 180.0f, 0.0f);
            break;
    }
    obj->work[0] = 10;
    obj->objFunc = MdMicHandicapSelect;
    MdMicPanelStatSet(1);
}

void MdMicHandicapSelectEnd(OMOBJ *obj)
{
    MdMicIconClose(2);
    MdMicIconClose(3);
    MdMicIconClose(4);
    MdMicIconClose(5);
    obj->objFunc = NULL;
    MdMicPanelStatSet(1);
}

void MdMicHandicapOpen(OMOBJ *obj)
{
    s16 i;

    lbl_1_bss_9DC.handicapCursor = 0;
    if (obj->work[0]++ > 10) {
        for (i = 0; i < lbl_1_bss_9DC.playerNum; i++) {
            lbl_1_bss_9A4[i].handicap = 0;
            MdMicIconBOn(i, lbl_1_bss_9A4[i].handicap);
        }
        obj->objFunc = NULL;
        MdMicPanelStatSet(1);
    }
}

void MdMicHandicapMoveIn(OMOBJ *obj)
{
    s16 i;
    MDMIC_PLAYER *player;
    HuVecF pos;

    lbl_1_bss_9DC.handicapCursor = 0;
    for (i = 0, player = lbl_1_bss_9A4; i < lbl_1_bss_9DC.playerNum; i++, player++) {
        switch (lbl_1_bss_9DC.playerNum) {
            case 2:
                pos.x = lbl_1_data_8BC[i + 46].x;
                pos.y = 175.0f;
                pos.z = lbl_1_data_8BC[i + 46].z;
                break;
            case 3:
                pos.x = lbl_1_data_8BC[i + 77].x;
                pos.y = 175.0f;
                pos.z = lbl_1_data_8BC[i + 77].z;
                break;
            case 4:
                pos.x = lbl_1_data_8BC[i + 45].x;
                pos.y = 175.0f;
                pos.z = lbl_1_data_8BC[i + 45].z;
                break;
        }
        MdMicPanelMove((s16)lbl_1_bss_9A4[i].charNo, obj->work[0], 10, &pos, 1.25f);
    }
    if (obj->work[0]++ > 10) {
        obj->objFunc = NULL;
        MdMicPanelStatSet(1);
    }
}

void MdMicHandicapMoveOut(OMOBJ *obj)
{
    s16 i;
    MDMIC_PLAYER *player;
    HuVecF pos;

    for (i = 0, player = lbl_1_bss_9A4; i < lbl_1_bss_9DC.playerNum; i++, player++) {
        switch (lbl_1_bss_9DC.playerNum) {
            case 2:
                pos.x = lbl_1_data_8BC[i + 46].x;
                pos.y = 125.0f;
                pos.z = lbl_1_data_8BC[i + 46].z;
                break;
            case 3:
                pos.x = lbl_1_data_8BC[i + 77].x;
                pos.y = 125.0f;
                pos.z = lbl_1_data_8BC[i + 77].z;
                break;
            case 4:
                pos.x = lbl_1_data_8BC[i + 45].x;
                pos.y = 125.0f;
                pos.z = lbl_1_data_8BC[i + 45].z;
                break;
        }
        MdMicPanelMove((s16)lbl_1_bss_9A4[i].charNo, obj->work[0], 10, &pos, 1.25f);
    }
    if (obj->work[0]++ > 10) {
        obj->objFunc = NULL;
        MdMicPanelStatSet(1);
    }
}

void MdMicHandicapClose(OMOBJ *obj)
{
    s16 i;

    if (obj->work[0] == 0) {
        for (i = 0; i < lbl_1_bss_9DC.playerNum; i++) {
            MdMicIconBOff(i);
        }
    }
    if (obj->work[0]++ > 10) {
        obj->objFunc = NULL;
        MdMicPanelStatSet(1);
    }
}

void MdMicItemMoveIn(OMOBJ *obj)
{
    MdMicPanelMove(lbl_1_bss_9DC.itemNo + 11, obj->work[0], 10, &lbl_1_data_8BC[0], 2.25f);
    if (obj->work[0]++ > 10) {
        obj->objFunc = NULL;
        MdMicPanelStatSet(1);
    }
}

void MdMicPanelOut(OMOBJ *obj)
{
    s16 i;
    MDMIC_PLAYER *player;

    if (obj->work[0] == 0) {
        MdMicDescFadeOutStart();
        for (i = 0; i < 4; i++) {
            MdMicIconAOff(i);
        }
        MdMicIconDOff();
    }
    MdMicPanelSpinOut(lbl_1_bss_9DC.itemNo + 11, obj->work[0], 10);
    for (i = 0, player = lbl_1_bss_9A4; i < 4; i++, player++) {
        MdMicPanelSpinOut((s16)player->charNo, obj->work[0], 10);
    }
    if (obj->work[0]++ > 10) {
        MdMicPlayerAppear();
        obj->objFunc = NULL;
        MdMicPanelStatSet(1);
    }
}

void MdMicPanelOutAll(OMOBJ *obj)
{
    s16 i;
    MDMIC_PLAYER *player;

    if (obj->work[0] == 0) {
        MdMicPicFadeOut();
        for (i = 0; i < 4; i++) {
            MdMicIconAOff(i);
        }
        MdMicIconDOff();
    }
    MdMicPanelSpinOut(lbl_1_bss_9DC.itemNo + 11, obj->work[0], 10);
    for (i = 0, player = lbl_1_bss_9A4; i < 4; i++, player++) {
        MdMicPanelSpinOut((s16)player->charNo, obj->work[0], 10);
    }
    if (obj->work[0]++ > 10) {
        obj->objFunc = NULL;
        MdMicPanelStatSet(1);
    }
}

void MdMicItemMoveOut(OMOBJ *obj)
{
    MdMicPanelMove(lbl_1_bss_9DC.itemNo + 11, obj->work[0], 10, &lbl_1_data_8BC[37], 1.5f);
    if (obj->work[0]++ > 10) {
        obj->objFunc = NULL;
        MdMicPanelStatSet(1);
    }
}

void MdMicStepEndA(OMOBJ *obj)
{
    obj->objFunc = NULL;
    MdMicPanelStatSet(1);
}

void MdMicPlayerOut(OMOBJ *obj)
{
    s16 i;
    MDMIC_PLAYER *player;

    if (obj->work[0] == 0) {
        MdMicDescFadeOutStart();
        for (i = 0, player = lbl_1_bss_9A4; i < 4; i++, player++) {
            if (player->com == 0) {
                MdMicIconAOff(i);
                MdMicIconBOff(i);
            }
        }
    }
    for (i = 0, player = lbl_1_bss_9A4; i < 4; i++, player++) {
        if (player->com == 0) {
            MdMicPanelSpinOut((s16)player->charNo, obj->work[0], 10);
        }
    }
    if (obj->work[0]++ > 10) {
        MdMicPlayerAppear();
        obj->objFunc = NULL;
        MdMicPanelStatSet(1);
    }
}

void MdMicPlayerOutAll(OMOBJ *obj)
{
    s16 i;
    MDMIC_PLAYER *player;

    if (obj->work[0] == 0) {
        MdMicPicFadeOut();
        for (i = 0, player = lbl_1_bss_9A4; i < 4; i++, player++) {
            if (player->com == 0) {
                MdMicIconAOff(i);
                MdMicIconBOff(i);
            }
        }
    }
    for (i = 0, player = lbl_1_bss_9A4; i < 4; i++, player++) {
        if (player->com == 0) {
            MdMicPanelSpinOut((s16)player->charNo, obj->work[0], 10);
        }
    }
    if (obj->work[0]++ > 10) {
        obj->objFunc = NULL;
        MdMicPanelStatSet(1);
    }
}

void MdMicStepEndB(OMOBJ *obj)
{
    obj->objFunc = NULL;
    MdMicPanelStatSet(1);
}

void MdMicStepEndC(OMOBJ *obj)
{
    obj->objFunc = NULL;
    MdMicPanelStatSet(1);
}

void MdMicTimePanelOut(OMOBJ *obj)
{
    s16 i;
    MDMIC_PLAYER *player;

    if (obj->work[0] == 0) {
        MdMicDescFadeOutStart();
        MdMicTimeOff();
        for (i = 0; i < 4; i++) {
            MdMicIconAOff(i);
        }
    }
    MdMicPanelSpinOut(lbl_1_bss_9DC.itemNo + 11, obj->work[0], 10);
    for (i = 0, player = lbl_1_bss_9A4; i < 4; i++, player++) {
        MdMicPanelSpinOut((s16)player->charNo, obj->work[0], 10);
    }
    if (obj->work[0]++ > 10) {
        MdMicPlayerAppear();
        obj->objFunc = NULL;
        MdMicPanelStatSet(1);
    }
}

void MdMicTimePanelOutAll(OMOBJ *obj)
{
    s16 i;
    MDMIC_PLAYER *player;

    if (obj->work[0] == 0) {
        MdMicPicFadeOut();
        MdMicTimeOff();
        for (i = 0; i < 4; i++) {
            MdMicIconAOff(i);
        }
    }
    MdMicPanelSpinOut(lbl_1_bss_9DC.itemNo + 11, obj->work[0], 10);
    for (i = 0, player = lbl_1_bss_9A4; i < 4; i++, player++) {
        MdMicPanelSpinOut((s16)player->charNo, obj->work[0], 10);
    }
    if (obj->work[0]++ > 10) {
        obj->objFunc = NULL;
        MdMicPanelStatSet(1);
    }
}

void MdMicStepEndD(OMOBJ *obj)
{
    obj->objFunc = NULL;
    MdMicPanelStatSet(1);
}

/* the team whose first member is a computer player cannot be chosen */
void MdMicTeamSelect(OMOBJ *obj)
{
    HuVecF rot;
    s16 i;
    MDMIC_PLAYER *player;

    if (obj->work[0]++ > 10) {
        if (HuPadDStkRep[0] & PAD_BUTTON_LEFT) {
            do {
                lbl_1_bss_9DC.teamNo--;
                if (lbl_1_bss_9DC.teamNo < 0) {
                    lbl_1_bss_9DC.teamNo = 3;
                }
            } while (lbl_1_bss_9A4[lbl_1_data_4[lbl_1_bss_9DC.teamNo][0]].com != 0);
            obj->work[0] = 0;
            obj->work[1] = 0;
            MdMicIconPush(4);
        } else if (HuPadDStkRep[0] & PAD_BUTTON_RIGHT) {
            do {
                lbl_1_bss_9DC.teamNo++;
                if (lbl_1_bss_9DC.teamNo >= 4) {
                    lbl_1_bss_9DC.teamNo = 0;
                }
            } while (lbl_1_bss_9A4[lbl_1_data_4[lbl_1_bss_9DC.teamNo][0]].com != 0);
            obj->work[0] = 0;
            obj->work[1] = 1;
            MdMicIconPush(5);
        }
    }
    if (obj->work[0] < 10) {
        for (i = 0; i < 4; i++) {
            player = &lbl_1_bss_9A4[lbl_1_data_4[lbl_1_bss_9DC.teamNo][i]];
            Hu3DModelRotGet(lbl_1_bss_29C[player->charNo].mdlId, &rot);
            if (obj->work[1]) {
                rot.y += 18.0f;
                if (rot.y > 90.0f) {
                    Hu3DModelPosSetV(lbl_1_bss_29C[player->charNo].mdlId, &lbl_1_data_8BC[i + 49]);
                }
            } else {
                rot.y -= 18.0f;
                if (rot.y < -90.0f) {
                    Hu3DModelPosSetV(lbl_1_bss_29C[player->charNo].mdlId, &lbl_1_data_8BC[i + 49]);
                }
            }
            Hu3DModelRotSetV(lbl_1_bss_29C[player->charNo].mdlId, &rot);
        }
    } else {
        for (i = 0; i < 4; i++) {
            player = &lbl_1_bss_9A4[lbl_1_data_4[lbl_1_bss_9DC.teamNo][i]];
            Hu3DModelRotGet(lbl_1_bss_29C[player->charNo].mdlId, &rot);
            rot.y = 0.0f;
            Hu3DModelRotSetV(lbl_1_bss_29C[player->charNo].mdlId, &rot);
        }
    }
}

void MdMicTeamSelectStart(OMOBJ *obj)
{
    HuVecF pos;

    Hu3DModelPosGet(lbl_1_bss_29C[lbl_1_bss_9A4[0].charNo].mdlId, &pos);
    pos.x = 0.0f;
    MdMicIconOpen(4, &pos, -210.0f, 0.0f);
    MdMicIconOpen(5, &pos, 210.0f, 0.0f);
    obj->work[0] = 10;
    obj->objFunc = MdMicTeamSelect;
    MdMicPanelStatSet(1);
}

void MdMicTeamSelectEnd(OMOBJ *obj)
{
    MdMicIconClose(4);
    MdMicIconClose(5);
    obj->objFunc = NULL;
    MdMicPanelStatSet(1);
}

void MdMicTeamOpen(OMOBJ *obj)
{
    s16 i;
    MDMIC_PLAYER *player;

    lbl_1_bss_9DC.teamNo = 0;
    if (obj->work[0] == 0) {
        for (i = 0; i < 4; i++) {
            player = &lbl_1_bss_9A4[i];
            MdMicPanelAnimSet(player->charNo, 0, player->charNo, 1);
            MdMicPanelAnimSet(player->charNo, 1, player->charNo, 1);
            MdMicPanelAnimSet(player->charNo, 2, player->charNo, 1);
            MdMicPanelAnimSet(player->charNo, 3, player->charNo, 1);
        }
        MdMicIconDOn();
    }
    for (i = 0; i < 4; i++) {
        MdMicPanelMove((s16)lbl_1_bss_9A4[i].charNo, obj->work[0], 10, &lbl_1_data_8BC[i + 49], 1.25f);
    }
    if (obj->work[0]++ > 10) {
        obj->objFunc = NULL;
        MdMicPanelStatSet(1);
    }
}

void MdMicTeamReset(OMOBJ *obj)
{
    s16 i;
    MDMIC_PLAYER *player;

    if (obj->work[0] == 0) {
        for (i = 0; i < 4; i++) {
            player = &lbl_1_bss_9A4[i];
            MdMicPanelAnimSet(player->charNo, 0, player->charNo, 1);
            MdMicPanelAnimSet(player->charNo, 2, player->charNo, 1);
        }
    }
    for (i = 0; i < 4; i++) {
        player = &lbl_1_bss_9A4[lbl_1_data_4[lbl_1_bss_9DC.teamNo][i]];
        MdMicPanelMove((s16)player->charNo, obj->work[0], 10, &lbl_1_data_8BC[i + 49], 1.25f);
    }
    if (obj->work[0]++ > 10) {
        obj->objFunc = NULL;
        MdMicPanelStatSet(1);
    }
}

void MdMicTeamDecide(OMOBJ *obj)
{
    s16 i;
    MDMIC_PLAYER *player;

    if (obj->work[0] == 0) {
        for (i = 0; i < 4; i++) {
            player = &lbl_1_bss_9A4[lbl_1_data_4[lbl_1_bss_9DC.teamNo][i]];
            MdMicPanelAnimSet(player->charNo, 0, player->charNo, 3);
        }
        MdMicPanelAnimSet(lbl_1_bss_9A4[lbl_1_data_4[lbl_1_bss_9DC.teamNo][0]].charNo, 2, 25, -1);
        MdMicPanelAnimSet(lbl_1_bss_9A4[lbl_1_data_4[lbl_1_bss_9DC.teamNo][1]].charNo, 2, 26, -1);
        MdMicPanelAnimSet(lbl_1_bss_9A4[lbl_1_data_4[lbl_1_bss_9DC.teamNo][2]].charNo, 2, 26, -1);
        MdMicPanelAnimSet(lbl_1_bss_9A4[lbl_1_data_4[lbl_1_bss_9DC.teamNo][3]].charNo, 2, 26, -1);
    }
    for (i = 0; i < 4; i++) {
        player = &lbl_1_bss_9A4[lbl_1_data_4[lbl_1_bss_9DC.teamNo][i]];
        MdMicPanelMove((s16)player->charNo, obj->work[0], 10, &lbl_1_data_8BC[i + 53], 1.25f);
    }
    if (obj->work[0]++ > 10) {
        obj->objFunc = NULL;
        MdMicPanelStatSet(1);
    }
}

void MdMicTeamClose(OMOBJ *obj)
{
    s16 i;
    MDMIC_PLAYER *player;

    if (obj->work[0] == 0) {
        MdMicIconDOff();
    }
    for (i = 0; i < 4; i++) {
        player = &lbl_1_bss_9A4[i];
        MdMicPanelMove((s16)player->charNo, obj->work[0], 10, &lbl_1_data_8BC[i + 25], 1.25f);
    }
    if (obj->work[0]++ > 10) {
        obj->objFunc = NULL;
        MdMicPanelStatSet(1);
    }
}

void MdMicItemFocus(s16 no)
{
    MDMIC_MODEL *panel = &lbl_1_bss_29C[no + 11];
    HuVecF vec;

    Hu3DModelPosGet(panel->mdlId, &vec);
    if (lbl_1_bss_9DC.modeNo == 1) {
        MdMicSmoothV(&vec, &lbl_1_data_8BC[no + 7], 5.0f);
    } else {
        MdMicSmoothV(&vec, &lbl_1_data_8BC[no + 72], 5.0f);
    }
    Hu3DModelPosSetV(panel->mdlId, &vec);
    if (panel->time++ > 30) {
        panel->time = 35;
        Hu3DModelRotGet(panel->mdlId, &vec);
        vec.y += 3.0f;
        if (vec.y >= 360.0f) {
            vec.y -= 360.0f;
        }
        Hu3DModelRotSetV(panel->mdlId, &vec);
    }
    Hu3DModelScaleGet(panel->mdlId, &vec);
    vec.y = vec.x = MdMicSmooth(vec.x, 2.25f, 5.0f);
    Hu3DModelScaleSetV(panel->mdlId, &vec);
    Hu3DModelLayerSet(panel->mdlId, 2);
}

void MdMicItemUnfocus(s16 no)
{
    MDMIC_MODEL *panel = &lbl_1_bss_29C[no + 11];

    if (lbl_1_bss_9DC.modeNo == 1) {
        Hu3DModelPosSetV(panel->mdlId, &lbl_1_data_8BC[no + 1]);
    } else {
        Hu3DModelPosSetV(panel->mdlId, &lbl_1_data_8BC[no + 67]);
    }
    Hu3DModelRotSet(panel->mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(panel->mdlId, 1.25f, 1.25f, 1.0f);
    panel->time = 0;
    Hu3DModelLayerSet(panel->mdlId, 1);
}

/* mode 1: the three courses of the action game, otherwise the five minigames */
void MdMicItemSelect(OMOBJ *obj)
{
    s16 i;
    s16 num;

    if (lbl_1_bss_9DC.modeNo == 1) {
        num = 3;
    } else {
        num = 5;
    }
    if (obj->work[0]++ >= 10) {
        if (HuPadDStkRep[0] & PAD_BUTTON_LEFT) {
            lbl_1_bss_9DC.itemNo--;
            if (lbl_1_bss_9DC.itemNo < 0) {
                lbl_1_bss_9DC.itemNo += num;
            }
            obj->work[0] = 0;
            obj->work[1] = 0;
            MdMicIconPush(0);
            if (lbl_1_bss_9DC.modeNo == 2) {
                MdMicDescFadeIn(lbl_1_bss_9DC.itemNo + 3);
            }
        } else if (HuPadDStkRep[0] & PAD_BUTTON_RIGHT) {
            lbl_1_bss_9DC.itemNo++;
            if (lbl_1_bss_9DC.itemNo >= num) {
                lbl_1_bss_9DC.itemNo -= num;
            }
            obj->work[0] = 0;
            obj->work[1] = 1;
            MdMicIconPush(1);
            if (lbl_1_bss_9DC.modeNo == 2) {
                MdMicDescFadeIn(lbl_1_bss_9DC.itemNo + 3);
            }
        }
    }
    for (i = 0; i < num; i++) {
        if (i == lbl_1_bss_9DC.itemNo) {
            if (lbl_1_data_CA2[i] == 0) {
                MdMicTimeOff();
            } else {
                MdMicTimeSet(lbl_1_data_CB4[i], lbl_1_bss_29C[i + 11].mdlId);
            }
            MdMicItemFocus(i);
        } else {
            MdMicItemUnfocus(i);
        }
    }
}

void MdMicItemSelectStart(OMOBJ *obj)
{
    s16 i;
    s16 num;

    if (lbl_1_bss_9DC.modeNo == 1) {
        num = 3;
    } else {
        num = 5;
    }
    for (i = 0; i < num; i++) {
        lbl_1_bss_29C[i + 11].time = 0;
    }
    if (lbl_1_bss_9DC.modeNo == 1) {
        MdMicIconOpen(0, &lbl_1_data_8BC[0], -200.0f, 0.0f);
        MdMicIconOpen(1, &lbl_1_data_8BC[0], 200.0f, 0.0f);
    } else {
        MdMicIconOpen(0, &lbl_1_data_8BC[0], -210.0f, 0.0f);
        MdMicIconOpen(1, &lbl_1_data_8BC[0], 210.0f, 0.0f);
    }
    obj->work[0] = 10;
    obj->objFunc = MdMicItemSelect;
    MdMicPanelStatSet(1);
}

void MdMicItemRotReset(OMOBJ *obj)
{
    s16 i;
    s16 num;

    if (lbl_1_bss_9DC.modeNo == 1) {
        num = 3;
    } else {
        num = 5;
    }
    if (obj->work[0] == 0) {
        MdMicIconClose(0);
        MdMicIconClose(1);
    }
    for (i = 0; i < num; i++) {
        lbl_1_bss_29C[i + 11].time = 0;
        MdMicPanelRotReset(i + 11, 0.0f, obj->work[0], 10);
    }
    if (obj->work[0]++ > 10) {
        obj->objFunc = NULL;
        MdMicPanelStatSet(1);
    }
}

s16 lbl_1_data_F56[5] = { 665, 666, 667, 669, 670 };

static inline int MdMicMgNoGet(void)
{
    return GwSystem.mgNo + 601;
}

void MdMicItemOpen(OMOBJ *obj)
{
    s16 i;
    s16 num;

    if (lbl_1_bss_9DC.modeNo == 1) {
        num = 3;
    } else {
        num = 5;
    }
    if (obj->work[0] == 0) {
        lbl_1_bss_9DC.itemNo = 0;
        if (lbl_1_bss_9DC.modeNo == 2 && lbl_1_bss_28 == 1) {
            for (i = 0; i < 5; i++) {
                if (lbl_1_data_F56[i] == MdMicMgNoGet()) {
                    break;
                }
            }
            if (i < 5) {
                lbl_1_bss_9DC.itemNo = i;
            }
        } else if (lbl_1_bss_9DC.modeNo == 1 && lbl_1_bss_28 == 1) {
            lbl_1_bss_9DC.itemNo = GWSubGameNoGet();
        }
    }
    if (obj->work[0] == 0) {
        for (i = 0; i < num; i++) {
            if (lbl_1_bss_9DC.modeNo == 1) {
                MdMicPanelAnimSetAll(i + 11, i + 15);
                if (lbl_1_data_CA2[i] == 0) {
                    MdMicPanelAnimSet(i + 11, 2, 27, -1);
                    MdMicPanelAnimSet(i + 11, 3, 27, -1);
                }
            } else {
                MdMicPanelAnimSetAll(i + 11, i + 20);
                if (lbl_1_data_CA8[i] == 0) {
                    MdMicPanelAnimSet(i + 11, 2, 28, -1);
                    MdMicPanelAnimSet(i + 11, 3, 28, -1);
                }
            }
        }
    }
    for (i = 0; i < num; i++) {
        if (lbl_1_bss_9DC.modeNo == 1) {
            MdMicPanelSpinIn(i + 11, obj->work[0], 10, &lbl_1_data_8BC[i + 1], 1.25f);
        } else {
            MdMicPanelSpinIn(i + 11, obj->work[0], 10, &lbl_1_data_8BC[i + 67], 1.25f);
        }
    }
    if (obj->work[0]++ > 10) {
        Hu3DZClearLayerSet(2);
        if (lbl_1_bss_9DC.modeNo == 2) {
            MdMicDescFadeIn(lbl_1_bss_9DC.itemNo + 3);
        } else if (lbl_1_bss_28 == 1 && lbl_1_bss_44 == 0) {
            lbl_1_bss_44 = 1;
            MdMicDescFadeIn(lbl_1_bss_9DC.modeNo);
        }
        lbl_1_bss_28 = 0;
        obj->objFunc = NULL;
        MdMicPanelStatSet(1);
    }
}

void MdMicItemSpinOut(OMOBJ *obj)
{
    if (obj->work[0] == 0) {
        MdMicTimeOff();
    }
    MdMicPanelSpinOut(lbl_1_bss_9DC.itemNo + 11, obj->work[0], 10);
    if (obj->work[0]++ > 10) {
        obj->objFunc = NULL;
        MdMicPanelStatSet(1);
    }
}

void MdMicItemDecide(OMOBJ *obj)
{
    s16 i;
    s16 num;

    if (lbl_1_bss_9DC.modeNo == 1) {
        num = 3;
    } else {
        num = 5;
    }
    for (i = 0; i < num; i++) {
        if (i != lbl_1_bss_9DC.itemNo) {
            MdMicPanelSpinOut(i + 11, obj->work[0], 10);
        }
    }
    if (obj->work[0] >= 10) {
        if (lbl_1_bss_9DC.modeNo == 1) {
            MdMicPanelMove(lbl_1_bss_9DC.itemNo + 11, obj->work[0] - 10, 10, &lbl_1_data_8BC[0], 2.25f);
        } else {
            MdMicPanelMove(lbl_1_bss_9DC.itemNo + 11, obj->work[0] - 10, 10, &lbl_1_data_8BC[37], 1.25f);
        }
    }
    if (obj->work[0] == 20) {
        Hu3DLayerHookReset(2);
        lbl_1_bss_9DC.modeNo == 2;
    }
    if (obj->work[0]++ > 20) {
        obj->objFunc = NULL;
        MdMicPanelStatSet(1);
    }
}

void MdMicItemClose(OMOBJ *obj)
{
    s16 i;
    s16 num;

    if (lbl_1_bss_9DC.modeNo == 1) {
        num = 3;
    } else {
        num = 5;
    }
    if (obj->work[0] == 0) {
        lbl_1_bss_9DC.modeNo == 2;
        MdMicTimeOff();
    }
    for (i = 0; i < num; i++) {
        MdMicPanelSpinOut(i + 11, obj->work[0], 10);
    }
    if (obj->work[0]++ > 10) {
        Hu3DLayerHookReset(2);
        obj->objFunc = NULL;
        MdMicPanelStatSet(1);
    }
}

void MdMicAllKill(void)
{
    MdMicStageKill(lbl_1_bss_4);
    MdMicPicKill(lbl_1_bss_8);
    MdMicHostKill(lbl_1_bss_C);
    MdMicCharMdlKill(lbl_1_bss_14);
    MdMicIconKill();
    MdMicMarkerObjKill(lbl_1_bss_1C[0]);
    MdMicDescWinKill();
    fn_1_3BE34();
    MdMicPanelKill();
    MdMicWinKill();
    MdMicLightKill();
    MdMicCameraKill();
}

void MdMicExitWait(OMOBJ *obj)
{
    if (!WipeCheck()) {
        MdMicAllKill();
        omOvlReturnEx(1, 1);
    }
}

void MdMicExitCheck(OMOBJ *obj)
{
    if (omSysExitReq) {
        WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 60);
        obj->objFunc = MdMicExitWait;
    }
}

void MdMicMainProc(void)
{
    s16 result = 0;

    result = fn_1_34C78(0);
    if (lbl_1_data_0 != -1) {
        HuAudSStreamFadeOut(lbl_1_data_0, 1000);
        lbl_1_data_0 = -1;
    }
    switch (result) {
        case 0:
        case 1:
            _ClearFlag(0x30001);
            _ClearFlag(0x30004);
            WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 60);
            while (WipeCheck()) {
                HuPrcVSleep();
            }
            break;
        case 2:
        case 3:
            WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 60);
            while (WipeCheck()) {
                HuPrcVSleep();
            }
            break;
    }
    MdMicAllKill();
    if (result == 2) {
        MdMicOvlGoto();
    } else {
        MgPauseExitF = 0;
        MdMicARamFree();
        omOvlReturnEx(1, 1);
    }
    HuPrcEnd();
    while (1) {
        HuPrcVSleep();
    }
}

void MdMicInit(void)
{
    lbl_1_bss_0 = omInitObjMan(27, 0x2000);
    omGameSysInit(lbl_1_bss_0);
    MdMicCameraInit(fn_1_25550);
    MdMicLightInit();
    MdMicWinInit();
    MdMicShadowInit();
    MdMicSprInit();
    MdMicPanelInit();
    MdMicTimeInit();
    fn_1_3B3E4(lbl_1_bss_0);
    MdMicDescWinCreate();
    lbl_1_bss_4 = omAddObjEx(lbl_1_bss_0, 0x1000, 4, 4, -1, MdMicStageCreate);
    lbl_1_bss_8 = omAddObjEx(lbl_1_bss_0, 0x1000, 2, 4, -1, MdMicPicCreate);
    lbl_1_bss_C = omAddObjEx(lbl_1_bss_0, 0x1000, 1, 4, -1, MdMicHostCreate);
    lbl_1_bss_14 = omAddObjEx(lbl_1_bss_0, 0x1000, 16, 32, -1, MdMicCharMdlCreate);
    lbl_1_bss_18 = omAddObjEx(lbl_1_bss_0, 0x1000, 0, 0, -1, MdMicIconInit);
    lbl_1_bss_1C[0] = omAddObjEx(lbl_1_bss_0, 0x1000, 4, 1, -1, MdMicMarkerObjInit);
    HuPrcChildCreate(MdMicMainProc, 0x3000, 0x3000, 0, lbl_1_bss_0);
}

void ObjectSetup(void)
{
    OSReport("\n-----===== MARIO PARTY 6 :: MICROPHONE MODE =====-----\n\n");
    MdMicARamDump();
    MgInstExitF = 0;
    MgPauseExitF = 0;
    MgExitReq = 0;
    MdMicUnlockInit();
    lbl_1_bss_28 = omovlevtno;
    lbl_1_bss_2A = omovlstat;
    _ClearFlag(0x30001);
    _ClearFlag(0x30004);
    MdMicInit();
}

/* ObjectSetup stays a call in retail; the cumulative auto-inline budget here would inline it */
#pragma dont_inline on
int _prolog(void) {
    const VoidFunc* ctors = _ctors;
    while (*ctors != 0) {
        (**ctors)();
        ctors++;
    }
    ObjectSetup();
    return 0;
}
#pragma dont_inline reset

void _epilog(void) {
    const VoidFunc* dtors = _dtors;
    while (*dtors != 0) {
        (**dtors)();
        dtors++;
    }
}

void fn_1_25550(OMOBJ *obj, MDMIC_CAMERA *camera)
{
    camera->centerEnd.x = 0.0f;
    camera->centerEnd.y = 65.0f;
    camera->centerEnd.z = -800.0f;
    camera->rotEnd.x = -7.25f;
    camera->rotEnd.y = 0.0f;
    camera->rotEnd.z = 0.0f;
    camera->zoomEnd = 2150.0f;
    MdMicCameraSmooth(camera, 15.0f);
}

void fn_1_258B4(OMOBJ *obj, MDMIC_CAMERA *camera)
{
    camera->center.y = MdMicLerp(camera->centerEnd.y, 275.0f, camera->time, 60.0f);
    camera->center.z = MdMicLerp(camera->centerEnd.z, -2900.0f, camera->time, 60.0f);
    camera->rot.x = MdMicLerp(camera->rotEnd.x, 0.0f, camera->time, 60.0f);
    camera->time += 1.0f;
}

void fn_1_25ADC(OMOBJ *obj, MDMIC_CAMERA *camera)
{
    camera->time = 0.0f;
    MdMicCameraJump(camera);
    MdMicCameraFuncSet(fn_1_258B4);
}

void fn_1_25B50(void)
{
    s16 i;
    lbl_1_bss_9DC.playerNum = 0;
    lbl_1_bss_9DC.modeNo = lbl_1_bss_2A;
    if (lbl_1_bss_9DC.modeNo == 0) {
        lbl_1_bss_9DC.itemNo = 0;
    } else {
        MdMicPicSetNow(lbl_1_bss_9DC.modeNo);
        for (i = 0; i < 4; i++) {
            lbl_1_bss_9A4[i].state = 0;
            lbl_1_bss_9A4[i].unk2 = 0;
            lbl_1_bss_9A4[i].com = GwPlayer[i].comF;
            lbl_1_bss_9A4[i].comDif = GwPlayer[i].comDif;
            lbl_1_bss_9A4[i].charNo = GwPlayer[i].charNo;
            lbl_1_bss_9A4[i].padNo = GwPlayer[i].padNo;
            if (lbl_1_bss_9A4[i].com == 0) {
                MdMicIconAOnNow(i, lbl_1_bss_9A4[i].padNo);
                lbl_1_bss_9DC.playerNum++;
            } else if (lbl_1_bss_9DC.modeNo == 1) {
                MdMicIconAOnNow(i, 4);
            } else {
                MdMicIconAOnNow(i, lbl_1_bss_9A4[i].comDif + 5);
            }
        }
        for (i = 0; i < 11; i++) {
            MdMicPanelAnimSetAll(i, i);
            MdMicPanelAnimSet(i, 1, i, 1);
            MdMicPanelAnimSet(i, 3, i, 1);
            MdMicPanelAnimSet(i, 0, i, 1);
            MdMicPanelAnimSet(i, 2, i, 1);
        }
        for (i = 0; i < 4; i++) {
            MdMicPanelPosSet((s16)lbl_1_bss_9A4[i].charNo, &lbl_1_data_8BC[i + 25], 1.25f);
        }
    }
}

s32 fn_1_262E8(void)
{
    HuPrcSleep(5);
    if (lbl_1_bss_28 == 1) {
        fn_1_25B50();
    }
    lbl_1_data_0 = HuAudSStreamPlay(5);
    WipeCreate(WIPE_MODE_IN, WIPE_TYPE_NORMAL, 60);
    while (WipeCheck()) {
        HuPrcVSleep();
    }
    return 1;
}

s16 fn_1_26364(void)
{
    MdMicHostReactSet();
    MdMicMainWinMesSet(3, 0x1B0020, 1);
    return MdMicMainWinChoiceGet(2);
}

s16 fn_1_2666C(void)
{
    s16 result = 0;
    MdMicHostReactSet();
    MdMicMainWinMesSet(3, 0x1B0000, 1);
    MdMicMainWinWait();
    while (1) {
        HuPrcVSleep();
        MdMicMainWinMesSet(3, 0x1B0023, 1);
        result = MdMicMainWinChoiceGet(0);
        if (result == -1) {
            if (!fn_1_26364()) {
                result = -1;
                break;
            }
        } else {
            if (result == 0) {
                MdMicMainWinMesSet(3, 0x1B0024, 1);
                MdMicMainWinWait();
            }
            result = 1;
            break;
        }
    }
    MdMicTitleFadeOutStart();
    return result;
}

s32 fn_1_27158(void) /* returns nothing; the callers ignore the result */
{
    HuVecF pos;
    Hu3DModelPosGet(lbl_1_bss_C->mdlId[0], &pos);
    if (pos.x > -200.0f) {
        MdMicHostWalkSet();
        MdMicMainWinClose();
        HuPrcSleep(60);
    }
}

s32 fn_1_272D4(void)
{
    fn_1_27158();
    MdMicHostReactSet();
    MdMicMainWinMesSet(3, 0x1B0001, 1);
    MdMicMainWinWait();
    return 1;
}

s16 fn_1_276E0(s16 backF) /* never reads it */
{
    MDMIC_PLAYER *player;
    s16 i;
    s16 num;
    s16 result = 0;
    MdMicPanelFuncStart(MdMicPlayerNumSelOpen);
    while (1) {
        HuPrcVSleep();
        MdMicPanelFuncStart(MdMicPlayerNumSelStart);
        MdMicHelpWinMesSet(0x1000A);
        if (lbl_1_bss_9DC.modeNo == 2) {
            MdMicMainWinMesSet(3, lbl_1_bss_9DC.playerNum + 0xD0009, 0);
        } else if (lbl_1_bss_9DC.playerNum <= 1) {
            MdMicMainWinMesSet(3, 0x1B0021, 0);
        } else {
            MdMicMainWinInsertMesSet(3, 0x1B000D - (lbl_1_bss_9DC.playerNum - 1), 0);
            MdMicMainWinMesSet(3, 0x1B0005, 0);
        }
        while (1) {
            HuPrcVSleep();
            MdMicHelpWinMesSet(0x1000A);
            if (lbl_1_bss_9DC.modeNo == 2) {
                MdMicMainWinMesSet(3, lbl_1_bss_9DC.playerNum + 0xD0009, 0);
            } else if (lbl_1_bss_9DC.playerNum <= 1) {
                MdMicMainWinMesSet(3, 0x1B0021, 0);
            } else {
                MdMicMainWinInsertMesSet(3, 0x1B000D - (lbl_1_bss_9DC.playerNum - 1), 0);
                MdMicMainWinMesSet(3, 0x1B0005, 0);
            }
            if (MdMicPanelTimeCheck()) {
                if (HuPadBtnDown[0] & PAD_BUTTON_A) {
                    if (lbl_1_bss_9DC.modeNo == 0 && lbl_1_bss_9DC.playerNum <= 1) {
                        HuAudFXPlay(4);
                        continue;
                    }
                    HuAudFXPlay(2);
                    num = lbl_1_bss_9DC.playerNum;
                    lbl_1_bss_9A4[0].com = FALSE;
                    num--;
                    for (i = 1, player = &lbl_1_bss_9A4[1]; i < 4; i++, player++) {
                        if (num > 0 && HuPadStatGet(i) == 0) {
                            player->com = FALSE;
                            num--;
                        } else {
                            player->com = TRUE;
                        }
                    }
                    result = 0;
                    break;
                } else if (HuPadBtnDown[0] & PAD_BUTTON_B) {
                    HuAudFXPlay(3);
                    result = 1;
                    break;
                } else if (HuPadBtnDown[0] & PAD_BUTTON_X) {
                    HuAudFXPlay(3);
                    result = -1;
                    break;
                }
            }
        }
        MdMicHelpWinClose();
        MdMicPanelFuncStart(MdMicPlayerNumSelEnd);
        if (result == -1) {
            if (fn_1_26364()) {
                continue;
            }
            result = -1;
        }
        break;
    }
    if (result != -1) {
        MdMicPanelFuncStart(MdMicComModelOut);
    }
    return result;
}

s16 fn_1_29184(void)
{
    s16 i;
    s16 num;
    for (i = 0, num = 0; i < 4; i++) {
        if (lbl_1_bss_9A4[i].state == 1) {
            num++;
        }
    }
    if (lbl_1_bss_9DC.playerNum <= num) {
        return 0;
    } else if (lbl_1_bss_9A4[0].state == 0) {
        return 1;
    } else {
        return -1;
    }
}

s16 fn_1_29224(s16 resetF)
{
    s16 result = 0;
    if (resetF) {
        MdMicPanelFuncStart(MdMicCharSelReset);
    }
    while (1) {
        HuPrcVSleep();
        MdMicHelpWinMesSet(0x1000A);
        MdMicHostReactSet();
        MdMicMainWinMesSet(3, 0xD000E, 0);
        MdMicPanelFuncStart(MdMicCharSelInit);
        while (1) {
            HuPrcVSleep();
            MdMicMainWinMesSet(3, 0xD000E, 0);
            result = fn_1_29184();
            if (MdMicPanelTimeCheck()) {
                if (result == 0) {
                    result = 0;
                    break;
                } else if (result == 1 && (HuPadBtnDown[0] & PAD_BUTTON_B)) {
                    HuAudFXPlay(3);
                    result = 1;
                    break;
                } else if (HuPadBtnDown[0] & PAD_BUTTON_X) {
                    HuAudFXPlay(3);
                    result = -1;
                    break;
                }
            }
        }
        MdMicHelpWinClose();
        MdMicPanelFuncStart(MdMicCharSelClose);
        if (result != -1) {
            break;
        }
        if (!fn_1_26364()) {
            result = -1;
            break;
        }
    }
    return result;
}

s16 fn_1_29E70(s16 *comNo, s16 *firstComNo, s16 *lastNo)
{
    s16 i;
    s16 num = 0;
    *comNo = 0;
    *firstComNo = 0;
    *lastNo = 3;
    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_9A4[i].com == TRUE) {
            *firstComNo = i;
            break;
        }
    }
    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_9A4[i].com == TRUE && lbl_1_bss_9A4[i].state != 2) {
            break;
        }
    }
    *comNo = i;
    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_9A4[i].com == TRUE && lbl_1_bss_9A4[i].state != 2) {
            num++;
        }
    }
    return num;
}

s16 fn_1_29FA4() /* called with 0, which it never reads */
{
    s16 result = 0;
    s16 comNo = 0;
    s16 firstComNo = 0;
    s16 lastNo = 0;
    s16 num = 0;
    num = fn_1_29E70(&comNo, &firstComNo, &lastNo);
    while (1) {
        HuPrcVSleep();
        MdMicHelpWinMesSet(0x1000A);
        MdMicHostReactSet();
        if (lbl_1_bss_9A4[comNo].state == 0) {
            MdMicMainWinInsertMesSet(3, 0xD0013 - (num - 1), 0);
            MdMicMainWinMesSet(3, 0xD000F, 0);
        } else {
            MdMicMainWinMesSet(3, 0xD0014, 0);
        }
        MdMicPanelFuncStart(MdMicComSelInit);
        while (1) {
            HuPrcVSleep();
            if (lbl_1_bss_9A4[comNo].state == 0) {
                MdMicMainWinInsertMesSet(3, 0xD0013 - (num - 1), 0);
                MdMicMainWinMesSet(3, 0xD000F, 0);
            } else {
                MdMicMainWinMesSet(3, 0xD0014, 0);
            }
            if (MdMicPanelTimeCheck()) {
                num = fn_1_29E70(&comNo, &firstComNo, &lastNo);
                if (comNo > lastNo) {
                    result = 0;
                    break;
                } else if (firstComNo == comNo && lbl_1_bss_9A4[comNo].state == 0 && (HuPadBtnDown[0] & PAD_BUTTON_B)) {
                    HuAudFXPlay(3);
                    result = 1;
                    break;
                } else if (HuPadBtnDown[0] & PAD_BUTTON_X) {
                    HuAudFXPlay(3);
                    result = -1;
                    break;
                }
            }
        }
        MdMicHelpWinClose();
        MdMicPanelFuncStart(MdMicComSelClose);
        if (result != -1) {
            break;
        }
        if (!fn_1_26364()) {
            result = -1;
            break;
        }
    }
    return result;
}

s16 fn_1_2B590(s16 hideF)
{
    s16 result = 0;
    s16 resetF = 0;
    if (hideF) {
        MdMicPanelFuncStart(MdMicPlayerHide);
    }
    MdMicPanelFuncStart(MdMicCharSelOpen);
    switch (lbl_1_bss_9DC.playerNum) {
        case 0:
            result = fn_1_29FA4(0);
            break;
        case 4:
            result = fn_1_29224(0);
            break;
        default:
            while (1) {
                HuPrcVSleep();
                result = fn_1_29224(resetF);
                if (result != 0) {
                    break;
                }
                result = fn_1_29FA4(0);
                if (result != 1) {
                    break;
                }
                resetF = 1;
            }
            break;
    }
    if (result == 0) {
        MdMicPanelFuncStart(MdMicPlayerMoveIn);
    } else if (result == 1) {
        MdMicPanelFuncStart(MdMicCharAllHide);
    }
    return result;
}

s16 fn_1_2B844(s16 hideF)
{
    s16 result = 0;
    s16 resetF = 0;
    if (hideF) {
        MdMicPanelFuncStart(MdMicPlayerHide);
    }
    MdMicPanelFuncStart(MdMicCharSelOpen);
    result = fn_1_29224(0);
    if (result == 0) {
        MdMicPanelFuncStart(MdMicHumanMoveIn);
    } else if (result == 1) {
        MdMicPanelFuncStart(MdMicCharAllHide);
    }
    return result;
}

s16 fn_1_2BA88(s16 *comNo, s16 *firstComNo, s16 *lastNo)
{
    s16 i;
    s16 num = 0;
    *comNo = 0;
    *firstComNo = 0;
    *lastNo = 3;
    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_9A4[i].com == TRUE) {
            *firstComNo = i;
            break;
        }
    }
    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_9A4[i].com == TRUE && lbl_1_bss_9A4[i].state != 1) {
            break;
        }
    }
    *comNo = i;
    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_9A4[i].com == TRUE && lbl_1_bss_9A4[i].state != 1) {
            num++;
        }
    }
    return num;
}

s16 fn_1_2BBBC() /* called with 0, which it never reads */
{
    s16 result = 0;
    s16 comNo = 0;
    s16 firstComNo = 0;
    s16 lastNo = 0;
    s16 num = 0;
    num = fn_1_29E70(&comNo, &firstComNo, &lastNo);
    while (1) {
        HuPrcVSleep();
        MdMicHelpWinMesSet(0x1000A);
        MdMicHostReactSet();
        MdMicMainWinInsertMesSet(3, 0x1B000D - (num - 1), 0);
        MdMicMainWinMesSet(3, 0x1B0009, 0);
        MdMicPanelFuncStart(MdMicComCharSelInit);
        while (1) {
            HuPrcVSleep();
            MdMicMainWinInsertMesSet(3, 0x1B000D - (num - 1), 0);
            MdMicMainWinMesSet(3, 0x1B0009, 0);
            if (MdMicPanelTimeCheck()) {
                num = fn_1_2BA88(&comNo, &firstComNo, &lastNo);
                if (comNo > lastNo) {
                    result = 0;
                    break;
                }
                if (firstComNo == comNo && lbl_1_bss_9A4[comNo].state == 0 && (HuPadBtnDown[0] & PAD_BUTTON_B)) {
                    HuAudFXPlay(3);
                    result = 1;
                    break;
                }
                if (HuPadBtnDown[0] & PAD_BUTTON_X) {
                    HuAudFXPlay(3);
                    result = -1;
                    break;
                }
            }
        }
        MdMicHelpWinClose();
        MdMicPanelFuncStart(MdMicComCharSelClose);
        if (result != -1) {
            break;
        }
        if (!fn_1_26364()) {
            result = -1;
            break;
        }
    }
    return result;
}

s16 fn_1_2CD28(s16 hideF)
{
    MDMIC_PLAYER *player;
    s16 i;
    s16 num;
    s16 result = 0;
    s16 resetF = 0;
    lbl_1_bss_9DC.playerNum = 1;
    num = lbl_1_bss_9DC.playerNum;
    lbl_1_bss_9A4[0].com = FALSE;
    num--;
    for (i = 1, player = &lbl_1_bss_9A4[1]; i < 4; i++, player++) {
        if (num > 0 && HuPadStatGet(i) == 0) {
            player->com = FALSE;
            num--;
        } else {
            player->com = TRUE;
        }
    }
    if (hideF) {
        MdMicPanelFuncStart(MdMicPlayerHide);
    }
    MdMicPanelFuncStart(MdMicCharSelOpen);
    switch (lbl_1_bss_9DC.playerNum) {
        case 0:
            result = fn_1_2BBBC(0);
            break;
        case 4:
            result = fn_1_29224(0);
            break;
        default:
            while (1) {
                HuPrcVSleep();
                result = fn_1_29224(resetF);
                if (result != 0) {
                    break;
                }
                result = fn_1_2BBBC(0);
                if (result != 1) {
                    break;
                }
                resetF = 1;
            }
            break;
    }
    if (result == 0) {
        MdMicPanelFuncStart(MdMicPlayerMoveInDesc);
    } else if (result == 1) {
        MdMicPanelFuncStart(MdMicCharAllHide);
    }
    return result;
}

s16 fn_1_2D06C(s16 backF)
{
    s16 result = 0;
    if (backF) {
        MdMicPanelFuncStart(MdMicPicClose);
    }
    MdMicPanelFuncStart(MdMicBoardAppear);
    while (1) {
        HuPrcVSleep();
        MdMicPanelFuncStart(MdMicBoardSelStart);
        MdMicHelpWinMesSet(0x1000A);
        MdMicMainWinMesSet(3, lbl_1_bss_9DC.modeNo + 0x1B0002, 0);
        while (1) {
            HuPrcVSleep();
            MdMicMainWinMesSet(3, lbl_1_bss_9DC.modeNo + 0x1B0002, 0);
            if (MdMicPanelTimeCheck()) {
                if (HuPadBtnDown[0] & PAD_BUTTON_A) {
                    HuAudFXPlay(2);
                    result = 0;
                    break;
                } else if (HuPadBtnDown[0] & PAD_BUTTON_B) {
                    HuAudFXPlay(3);
                    result = -1;
                    break;
                } else if (HuPadBtnDown[0] & PAD_BUTTON_X) {
                    HuAudFXPlay(3);
                    result = -1;
                    break;
                }
            }
        }
        MdMicHelpWinClose();
        MdMicPanelFuncStart(MdMicBoardRotReset);
        if (result != -1) {
            break;
        }
        if (!fn_1_26364()) {
            result = -1;
            break;
        }
    }
    if (result == 0) {
        MdMicPanelFuncStart(MdMicBoardDecide);
    } else if (result == 1) {
        MdMicPanelFuncStart(MdMicMdlSpinHide);
    }
    return result;
}

s16 fn_1_2DD78(s16 backF)
{
    s16 result = 0;
    if (backF == 0) {
        MdMicPanelFuncStart(MdMicHandicapOpen);
    } else {
        MdMicPanelFuncStart(MdMicHandicapMoveIn);
    }
    while (1) {
        HuPrcVSleep();
        MdMicPanelFuncStart(MdMicHandicapSelectStart);
        MdMicHelpWinMesSet(0x1000A);
        MdMicMainWinInsertMesSet(3, lbl_1_bss_9A4[lbl_1_bss_9DC.handicapCursor].charNo, 0);
        MdMicMainWinMesSet(3, 0xD0022, 0);
        while (1) {
            HuPrcVSleep();
            MdMicMainWinInsertMesSet(3, lbl_1_bss_9A4[lbl_1_bss_9DC.handicapCursor].charNo, 0);
            MdMicMainWinMesSet(3, 0xD0022, 0);
            if (MdMicPanelTimeCheck()) {
                if (HuPadBtnDown[0] & PAD_BUTTON_A) {
                    HuAudFXPlay(2);
                    result = 0;
                    break;
                } else if (HuPadBtnDown[0] & PAD_BUTTON_B) {
                    HuAudFXPlay(3);
                    result = 1;
                    break;
                } else if (HuPadBtnDown[0] & PAD_BUTTON_X) {
                    HuAudFXPlay(3);
                    result = -1;
                    break;
                }
            }
        }
        MdMicHelpWinClose();
        MdMicPanelFuncStart(MdMicHandicapSelectEnd);
        if (result != -1) {
            break;
        }
        if (!fn_1_26364()) {
            result = -1;
            break;
        }
    }
    if (result == 0) {
        MdMicPanelFuncStart(MdMicHandicapMoveOut);
    } else if (result == 1) {
        MdMicPanelFuncStart(MdMicHandicapClose);
    }
    return result;
}

s16 fn_1_2EE38(void)
{
    s16 result = 0;
    MdMicPanelFuncStart(MdMicItemMoveIn);
    HuPrcVSleep();
    MdMicHostReactSet();
    MdMicMainWinMesSet(3, 0x1B001B, 1);
    if ((result = MdMicMainWinChoiceGet(2)) == 0) {
        MdMicMainWinMesSet(3, 0x1B001F, 1);
        HuPrcSleep(60);
        MdMicHostItemThrowSet();
        HuPrcSleep(60);
        MdMicMainWinClose();
        MdMicPanelFuncStart(MdMicPanelOut);
        result = 0;
    } else {
        MdMicHostReactSet();
        MdMicMainWinMesSet(3, 0x1B001C, 1);
        if ((result = MdMicMainWinChoiceGet(2)) == 0) {
            MdMicPanelFuncStart(MdMicPanelOutAll);
            result = 1;
        } else {
            MdMicPanelFuncStart(MdMicItemMoveOut);
            result = 2;
        }
    }
    return result;
}

s16 fn_1_2F9A4(void)
{
    s16 result = 0;
    MdMicPanelFuncStart(MdMicStepEndA);
    HuPrcVSleep();
    MdMicHostReactSet();
    MdMicMainWinMesSet(3, 0x1B001B, 1);
    if ((result = MdMicMainWinChoiceGet(2)) == 0) {
        MdMicMainWinMesSet(3, 0x1B001D, 1);
        HuPrcSleep(60);
        MdMicHostItemThrowSet();
        HuPrcSleep(60);
        MdMicMainWinClose();
        MdMicPanelFuncStart(MdMicPlayerOut);
        result = 0;
    } else {
        MdMicHostReactSet();
        MdMicMainWinMesSet(3, 0x1B001C, 1);
        if ((result = MdMicMainWinChoiceGet(2)) == 0) {
            MdMicPanelFuncStart(MdMicPlayerOutAll);
            result = 1;
        } else {
            MdMicPanelFuncStart(MdMicStepEndB);
            result = 2;
        }
    }
    return result;
}

s16 fn_1_30510(void)
{
    s16 result = 0;
    MdMicPanelFuncStart(MdMicStepEndC);
    HuPrcVSleep();
    MdMicHostReactSet();
    MdMicMainWinMesSet(3, 0x1B001B, 1);
    if ((result = MdMicMainWinChoiceGet(2)) == 0) {
        MdMicMainWinMesSet(3, 0x1B001E, 1);
        HuPrcSleep(60);
        MdMicHostItemThrowSet();
        HuPrcSleep(60);
        MdMicMainWinClose();
        MdMicPanelFuncStart(MdMicTimePanelOut);
        result = 0;
    } else {
        MdMicHostReactSet();
        MdMicMainWinMesSet(3, 0x1B001C, 1);
        if ((result = MdMicMainWinChoiceGet(2)) == 0) {
            MdMicPanelFuncStart(MdMicTimePanelOutAll);
            result = 1;
        } else {
            MdMicPanelFuncStart(MdMicStepEndD);
            result = 2;
        }
    }
    return result;
}

void fn_1_3107C(void)
{
    MdMicGameWorkSet();
    MdMicReadInit();
    HuPrcSleep(10);
    MdMicPlayerJumpStart();
    MdMicHostFlySet();
    HuPrcSleep(10);
    fn_1_3C9F8();
    if (lbl_1_data_0 != -1) {
        HuAudSStreamFadeOut(lbl_1_data_0, 3000);
        lbl_1_data_0 = -1;
    }
    HuAudFXPlay(0x4A3);
    HuPrcSleep(90);
    MdMicCameraFuncSet(fn_1_258B4);
    HuPrcSleep(60);
}

s16 fn_1_31770(s16 backF)
{
    s16 result = 0;
    if (backF) {
        MdMicPanelFuncStart(MdMicItemSpinOut);
    }
    MdMicPanelFuncStart(MdMicItemOpen);
    while (1) {
        HuPrcVSleep();
        MdMicPanelFuncStart(MdMicItemSelectStart);
        MdMicHelpWinMesSet(0x1000A);
        if (lbl_1_data_CA2[lbl_1_bss_9DC.itemNo] == 1) {
            MdMicMainWinMesSet(3, lbl_1_bss_9DC.itemNo + 0x1B0011, 0);
        } else {
            MdMicMainWinMesSet(3, 0x1B0026, 0);
        }
        while (1) {
            HuPrcVSleep();
            if (lbl_1_data_CA2[lbl_1_bss_9DC.itemNo] == 1) {
                MdMicMainWinMesSet(3, lbl_1_bss_9DC.itemNo + 0x1B0011, 0);
            } else {
                MdMicMainWinMesSet(3, 0x1B0026, 0);
            }
            if (MdMicPanelTimeCheck()) {
                if (HuPadBtnDown[0] & PAD_BUTTON_A) {
                    if (lbl_1_data_CA2[lbl_1_bss_9DC.itemNo] == 0) {
                        HuAudFXPlay(4);
                        continue;
                    }
                    HuAudFXPlay(2);
                    result = 0;
                    break;
                } else if (HuPadBtnDown[0] & PAD_BUTTON_B) {
                    HuAudFXPlay(3);
                    result = 1;
                    break;
                } else if (HuPadBtnDown[0] & PAD_BUTTON_X) {
                    HuAudFXPlay(3);
                    result = -1;
                    break;
                }
            }
        }
        MdMicHelpWinClose();
        MdMicPanelFuncStart(MdMicItemRotReset);
        if (result != -1) {
            break;
        }
        if (!fn_1_26364()) {
            result = -1;
            break;
        }
    }
    if (result == 0) {
        MdMicPanelFuncStart(MdMicItemDecide);
    } else if (result == 1) {
        MdMicPanelFuncStart(MdMicItemClose);
    }
    return result;
}

s16 fn_1_32934(s16 backF)
{
    s16 result = 0;
    if (backF) {
        MdMicPanelFuncStart(MdMicItemSpinOut);
    }
    MdMicPanelFuncStart(MdMicItemOpen);
    while (1) {
        HuPrcVSleep();
        MdMicPanelFuncStart(MdMicItemSelectStart);
        MdMicHelpWinMesSet(0x1000A);
        if (lbl_1_data_CA8[lbl_1_bss_9DC.itemNo] == 0) {
            MdMicMainWinMesSet(3, 0x1B0019, 0);
        } else {
            MdMicMainWinMesSet(3, 0x1B0022, 0);
        }
        while (1) {
            HuPrcVSleep();
            if (lbl_1_data_CA8[lbl_1_bss_9DC.itemNo] == 0) {
                MdMicMainWinMesSet(3, 0x1B0019, 0);
            } else {
                MdMicMainWinMesSet(3, 0x1B0022, 0);
            }
            if (MdMicPanelTimeCheck()) {
                if (HuPadBtnDown[0] & PAD_BUTTON_A) {
                    if (lbl_1_data_CA8[lbl_1_bss_9DC.itemNo] == 0) {
                        HuAudFXPlay(4);
                        continue;
                    }
                    HuAudFXPlay(2);
                    result = 0;
                    break;
                } else if (HuPadBtnDown[0] & PAD_BUTTON_B) {
                    HuAudFXPlay(3);
                    result = 1;
                    break;
                } else if (HuPadBtnDown[0] & PAD_BUTTON_X) {
                    HuAudFXPlay(3);
                    result = -1;
                    break;
                }
            }
        }
        MdMicHelpWinClose();
        MdMicPanelFuncStart(MdMicItemRotReset);
        if (result != -1) {
            break;
        }
        if (!fn_1_26364()) {
            result = -1;
            break;
        }
    }
    if (result == 0) {
        MdMicPanelFuncStart(MdMicItemDecide);
    } else if (result == 1) {
        MdMicPanelFuncStart(MdMicItemClose);
    }
    return result;
}

s16 fn_1_33AD8(s16 backF)
{
    s16 result = 0;
    if (backF == 0) {
        MdMicPanelFuncStart(MdMicTeamOpen);
    } else {
        MdMicPanelFuncStart(MdMicTeamReset);
    }
    while (1) {
        HuPrcVSleep();
        MdMicHelpWinMesSet(0x1000A);
        if (lbl_1_bss_9DC.playerNum != 1) {
            MdMicPanelFuncStart(MdMicTeamSelectStart);
            MdMicHostReactSet();
            MdMicMainWinMesSet(3, 0x1B000F, 0);
        } else {
            MdMicMainWinMesSet(3, 0x1B0010, 0);
        }
        while (1) {
            HuPrcVSleep();
            if (lbl_1_bss_9DC.playerNum != 1) {
                MdMicMainWinMesSet(3, 0x1B000F, 0);
                if (!MdMicPanelTimeCheck()) {
                    continue;
                }
            } else {
                MdMicMainWinMesSet(3, 0x1B0010, 0);
            }
            if (HuPadBtnDown[0] & PAD_BUTTON_A) {
                HuAudFXPlay(2);
                result = 0;
                break;
            } else if (HuPadBtnDown[0] & PAD_BUTTON_B) {
                HuAudFXPlay(3);
                result = 1;
                break;
            } else if (HuPadBtnDown[0] & PAD_BUTTON_X) {
                HuAudFXPlay(3);
                result = -1;
                break;
            }
        }
        MdMicHelpWinClose();
        MdMicPanelFuncStart(MdMicTeamSelectEnd);
        if (result != -1) {
            break;
        }
        if (!fn_1_26364()) {
            result = -1;
            break;
        }
    }
    if (result == 0) {
        MdMicPanelFuncStart(MdMicTeamDecide);
    } else if (result == 1) {
        MdMicPanelFuncStart(MdMicTeamClose);
    }
    return result;
}

s16 fn_1_34C78() /* called with 0, which it never reads */
{
    s16 mode = 0;
    s16 result = 0;
    s16 back = 0;
    fn_1_262E8();
    if (lbl_1_bss_28 == 0) {
        result = fn_1_2666C();
        if (result == -1) {
            return 0;
        }
        result = 0;
        mode = 0;
        back = 0;
    } else if (lbl_1_bss_9DC.modeNo == 0) {
        mode = 1;
        back = 0;
        lbl_1_bss_28 = 0;
    } else if (lbl_1_bss_9DC.modeNo == 1) {
        mode = 801;
        back = 0;
    } else {
        mode = 902;
        back = 0;
    }
    do {
        HuPrcVSleep();
        switch (mode) {
            case 0:
                fn_1_272D4();
                mode = 1;
                back = 0;
                break;
            case 1:
                result = fn_1_2D06C(back);
                if (result == 1) {
                    mode = 0;
                    back = 1;
                } else if (result == 0) {
                    mode = lbl_1_bss_9DC.modeNo * 100 + 700;
                    back = 0;
                }
                break;
            case 2:
                fn_1_3107C();
                return 2;
            case 700:
                result = fn_1_276E0(back);
                if (result == 0) {
                    mode = 701;
                    back = 0;
                } else if (result == 1) {
                    mode = 1;
                    back = 1;
                }
                break;
            case 701:
                result = fn_1_2B844(back);
                if (result == 0) {
                    mode = 703;
                    back = 0;
                } else if (result == 1) {
                    mode = 700;
                    back = 1;
                }
                break;
            case 703:
                result = fn_1_2F9A4();
                if (result == 0) {
                    mode = 2;
                    back = 0;
                } else if (result == 1) {
                    mode = 0;
                    back = 0;
                } else if (result == 2) {
                    mode = 701;
                    back = 1;
                }
                break;
            case 800:
                result = fn_1_2CD28(back);
                if (result == 0) {
                    mode = 801;
                    back = 0;
                } else if (result == 1) {
                    mode = 1;
                    back = 1;
                }
                break;
            case 801:
                result = fn_1_31770(back);
                if (result == 0) {
                    mode = 802;
                    back = 0;
                } else if (result == 1) {
                    mode = 800;
                    back = 1;
                }
                break;
            case 802:
                result = fn_1_30510();
                if (result == 0) {
                    mode = 2;
                    back = 0;
                } else if (result == 1) {
                    mode = 0;
                    back = 0;
                } else if (result == 2) {
                    mode = 801;
                    back = 1;
                }
                break;
            case 900:
                result = fn_1_276E0(back);
                if (result == 0) {
                    mode = 901;
                    back = 0;
                } else if (result == 1) {
                    mode = 1;
                    back = 1;
                }
                break;
            case 901:
                result = fn_1_2B590(back);
                if (result == 0) {
                    mode = 902;
                    back = 0;
                } else if (result == 1) {
                    mode = 900;
                    back = 1;
                }
                break;
            case 902:
                result = fn_1_32934(back);
                if (result == 0) {
                    mode = 903;
                    back = 0;
                } else if (result == 1) {
                    mode = 901;
                    back = 1;
                }
                break;
            case 903:
                result = fn_1_33AD8(back);
                if (result == 0) {
                    mode = 904;
                    back = 0;
                } else if (result == 1) {
                    mode = 902;
                    back = 1;
                }
                break;
            case 904:
                result = fn_1_2EE38();
                if (result == 0) {
                    mode = 2;
                    back = 0;
                } else if (result == 1) {
                    mode = 0;
                    back = 0;
                } else if (result == 2) {
                    mode = 903;
                    back = 1;
                }
                break;
        }
    } while (result != -1);
    return 0;
}
