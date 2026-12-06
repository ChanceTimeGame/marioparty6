/* @@HEAD@@ */
#include "REL/mdminidll.h"
#include "game/armem.h"
/* Retail calls these unprototyped (extsh on s16 arguments) */
#define HuAudFXPanning HuAudFXPanning_proto
#define HuAudFXVolSet HuAudFXVolSet_proto
#define HuAudFXPlayPan HuAudFXPlayPan_proto
#define HuAudFXPlayVolPan HuAudFXPlayVolPan_proto
#include "game/audio.h"
#undef HuAudFXPanning
#undef HuAudFXVolSet
#undef HuAudFXPlayPan
#undef HuAudFXPlayVolPan
void HuAudFXPanning();
s32 HuAudFXVolSet();
int HuAudFXPlayPan();
int HuAudFXPlayVolPan();
#define CharMotionAMemPGet CharMotionAMemPGet_proto
#include "game/charman.h"
#undef CharMotionAMemPGet
/* compared with li 0 + cmplw: retail sees a pointer result */
void *CharMotionAMemPGet(s16 charNo);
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
#include "stdio.h"
#include "dolphin.h"

#include "datadir_enum.h"

/* frandmod and rand8 are called unprototyped: game/frand.h stays out of this unit */

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

/* .bss is laid out in reverse definition order */
s32 lbl_1_bss_864[5];
HU3D_LIGHTID lbl_1_bss_860[2];
HUWINID lbl_1_bss_858[4];
MDMINI_CAMERA lbl_1_bss_808;
MDMINI_RULE lbl_1_bss_804;
MDMINI_PLAYER lbl_1_bss_7CC[4];
ANIMDATA *lbl_1_bss_764[26];
HUSPR_GROUPID lbl_1_bss_752[9];
HUSPRID lbl_1_bss_71C[27];
ANIMDATA *lbl_1_bss_6C8[21];
MDMINI_MODEL lbl_1_bss_230[21];
MDMINI_PATH lbl_1_bss_1D0[2];
MDMINI_PATH lbl_1_bss_170[2];
MDMINI_PATH lbl_1_bss_B0[4];
HuVecF lbl_1_bss_80[4];
HuVecF lbl_1_bss_50[4];
float lbl_1_bss_38[6];
s16 lbl_1_bss_34;
OMOBJ *lbl_1_bss_30;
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
OMOBJMAN *lbl_1_bss_4;
s16 lbl_1_bss_0;

s16 lbl_1_data_0[23] = { 601, 602, 603, 604, 605, 606, 607, 608, 609, 610, 611, 612, 613, 614, 615, 616, 618, 619, 620, 621, 648, 650, -1 };
s16 lbl_1_data_2E[11] = { 625, 626, 627, 628, 629, 630, 631, 632, 633, 634, -1 };
s16 lbl_1_data_44[12] = { 635, 636, 637, 638, 639, 640, 641, 643, 644, 645, 668, -1 };
s16 lbl_1_data_5C[16] = { 617, 624, 651, 652, 653, 654, 655, 656, 657, 658, 659, 660, 661, 662, 663, -1 };
s16 lbl_1_data_7C[11] = { 601, 604, 606, 608, 615, 621, 648, 650, 646, 649, -1 };
s32 lbl_1_data_94 = -1;
s32 lbl_1_data_98[26] = {
    DATANUM(DATA_mdmini, 22), DATANUM(DATA_mdmini, 4), DATANUM(DATA_mdmini, 5), DATANUM(DATA_mdmini, 6),
    DATANUM(DATA_mdmini, 7), DATANUM(DATA_mdmini, 8), DATANUM(DATA_mdmini, 9), DATANUM(DATA_mdmini, 16),
    DATANUM(DATA_mdmini, 17), DATANUM(DATA_mdmini, 10), DATANUM(DATA_mdmini, 11), DATANUM(DATA_mdmini, 12),
    DATANUM(DATA_mdmini, 13), DATANUM(DATA_mdmini, 14), DATANUM(DATA_mdmini, 15), DATANUM(DATA_mdmini, 24),
    DATANUM(DATA_mdmini, 24), DATANUM(DATA_mdmini, 24), DATANUM(DATA_mdmini, 24), DATANUM(DATA_mdmini, 24),
    DATANUM(DATA_mdmini, 24), DATANUM(DATA_mdmini, 21), DATANUM(DATA_mdmini, 19), DATANUM(DATA_mdmini, 18),
    DATANUM(DATA_mdmini, 23), DATANUM(DATA_mdmini, 93),
};
s16 lbl_1_data_100[10] = { 2, 6, 6, 4, 2, 2, 2, 2, 1, 0 };
MDMINI_SPRDATA lbl_1_data_114[27] = {
    { 0, 0, 0, 10, 0, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f },
    { 1, 0, 15, 0, 0, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f },
    { 1, 1, 15, 0, 1, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f },
    { 1, 2, 15, 0, 5, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f },
    { 1, 3, 15, 0, 2, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f },
    { 1, 4, 15, 0, 3, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f },
    { 1, 5, 15, 0, 4, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f },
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
    { 0, 1, 24, 0, 0, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f },
    { 8, 0, 25, 0, 0, 288.0f, 240.0f, 10.0f, 10.0f, 0.0f },
};
s32 lbl_1_data_474[21] = {
    DATANUM(DATA_mdmini, 28), DATANUM(DATA_mdmini, 29), DATANUM(DATA_mdmini, 30), DATANUM(DATA_mdmini, 31),
    DATANUM(DATA_mdmini, 32), DATANUM(DATA_mdmini, 33), DATANUM(DATA_mdmini, 34), DATANUM(DATA_mdmini, 35),
    DATANUM(DATA_mdmini, 36), DATANUM(DATA_mdmini, 37), DATANUM(DATA_mdmini, 38), DATANUM(DATA_mdmini, 39),
    DATANUM(DATA_mdmini, 40), DATANUM(DATA_mdmini, 41), DATANUM(DATA_mdmini, 45), DATANUM(DATA_mdmini, 42),
    DATANUM(DATA_mdmini, 43), DATANUM(DATA_mdmini, 44), DATANUM(DATA_mdmini, 26), DATANUM(DATA_mdmini, 27),
    DATANUM(DATA_mdmini, 46),
};
HuVecF lbl_1_data_4C8[38] = {
    { 0.0f, 275.0f, 0.0f },
    { -200.0f, 325.0f, 0.0f },
    { -120.0f, 225.0f, 0.0f },
    { -40.0f, 325.0f, 0.0f },
    { 40.0f, 225.0f, 0.0f },
    { 120.0f, 325.0f, 0.0f },
    { 200.0f, 225.0f, 0.0f },
    { -200.0f, 275.0f, 0.0f },
    { -120.0f, 275.0f, 0.0f },
    { -40.0f, 275.0f, 0.0f },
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
    { -180.0f, 60.0f, 0.0f },
    { -60.0f, 60.0f, 0.0f },
    { 60.0f, 60.0f, 0.0f },
    { 180.0f, 60.0f, 0.0f },
    { -180.0f, 125.0f, 0.0f },
    { -60.0f, 125.0f, 0.0f },
    { 60.0f, 125.0f, 0.0f },
    { 180.0f, 125.0f, 0.0f },
    { -180.0f, 275.0f, 0.0f },
    { -60.0f, 275.0f, 0.0f },
    { 60.0f, 275.0f, 0.0f },
    { 180.0f, 275.0f, 0.0f },
    { 0.0f, 125.0f, 0.0f },
};
s32 lbl_1_data_690 = -1;

/* part 4 helpers (from wt-ma04) */

/* @@PART1@@ */
/* fn_1_0 */
void MdMiniWinCallback(HUWINID winId, u32 mess, s16 no)
{
    s32 messTbl[1] = { -1 };
    s32 seTbl[16] = {
        0x3B5, 0x3B6, 0x3B7, 0x3B8, 0x3B9, 0x3BA, 0x3BB, -1,
        0x3AD, 0x3AE, 0x3AF, 0x3B0, 0x3B1, 0x3B2, 0x3B3, -1
    };
    s16 i;
    no--;
    OSReport("# ========== win callback :: %d\n", no);
    if (lbl_1_data_690 != mess) {
        lbl_1_data_690 = mess;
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

/* fn_1_1A4 */
s16 MdMiniMgUnlockCheck(s16 mode)
{
    s16 result = 0;
    s16 i;
    switch (mode) {
        case 0:
            result = 1;
            break;
        case 1:
            for (i = 0;; i++) {
                if (lbl_1_data_0[i] == -1) {
                    return 0;
                }
                if (GWMgUnlockGet(lbl_1_data_0[i]) == 1) {
                    break;
                }
            }
            for (i = 0;; i++) {
                if (lbl_1_data_2E[i] == -1) {
                    return 0;
                }
                if (GWMgUnlockGet(lbl_1_data_2E[i]) == 1) {
                    break;
                }
            }
            for (i = 0;; i++) {
                if (lbl_1_data_44[i] == -1) {
                    return 0;
                }
                if (GWMgUnlockGet(lbl_1_data_44[i]) == 1) {
                    break;
                }
            }
            result = 1;
            break;
        case 2:
            for (i = 0;; i++) {
                if (lbl_1_data_0[i] == -1) {
                    return 0;
                }
                if (GWMgUnlockGet(lbl_1_data_0[i]) == 1) {
                    break;
                }
            }
            result = 1;
            break;
        case 3:
            for (i = 0;; i++) {
                if (lbl_1_data_5C[i] == -1) {
                    return 0;
                }
                if (GWMgUnlockGet(lbl_1_data_5C[i]) == 1) {
                    break;
                }
            }
            result = 1;
            break;
        case 4:
            for (i = 0;; i++) {
                if (lbl_1_data_7C[i] == -1) {
                    return 1;
                }
                if (GWMgUnlockGet(lbl_1_data_7C[i]) == 0) {
                    break;
                }
            }
            result = 0;
            break;
        case 5:
            for (i = 0;; i++) {
                if (lbl_1_data_0[i] == -1) {
                    return 0;
                }
                if (GWMgUnlockGet(lbl_1_data_0[i]) == 1) {
                    break;
                }
            }
            for (i = 0;; i++) {
                if (lbl_1_data_2E[i] == -1) {
                    return 0;
                }
                if (GWMgUnlockGet(lbl_1_data_2E[i]) == 1) {
                    break;
                }
            }
            for (i = 0;; i++) {
                if (lbl_1_data_5C[i] == -1) {
                    return 0;
                }
                if (GWMgUnlockGet(lbl_1_data_5C[i]) == 1) {
                    break;
                }
            }
            result = 1;
            break;
    }
    return result;
}

s16 lbl_1_data_6B6[6] = { 0 };

/* fn_1_558 */
void MdMiniUnlockInit(void)
{
    lbl_1_bss_28 = 0;
    lbl_1_bss_2A = 0;
    if (GWBankFlagGet(2)) {
        lbl_1_bss_28 = 1;
    }
    if (GWBankFlagGet(3)) {
        lbl_1_bss_2A = 1;
    }
    lbl_1_data_6B6[0] = 1;
    lbl_1_data_6B6[1] = 1;
    lbl_1_data_6B6[2] = 1;
    lbl_1_data_6B6[3] = 1;
    lbl_1_data_6B6[4] = 1;
    lbl_1_data_6B6[5] = 0;
    if (GWBankFlagGet(7)) {
        lbl_1_data_6B6[5] = 1;
    }
    lbl_1_data_6B6[1] = MdMiniMgUnlockCheck(1);
    lbl_1_data_6B6[2] = MdMiniMgUnlockCheck(2);
    lbl_1_data_6B6[3] = MdMiniMgUnlockCheck(3);
    lbl_1_data_6B6[4] = MdMiniMgUnlockCheck(4);
    if (lbl_1_data_6B6[5] == 1) {
        lbl_1_data_6B6[5] = MdMiniMgUnlockCheck(5);
    }
}

/* fn_1_6CC MdMiniCharDataLoad (84) from mdpartydll:MdMiniCharDataLoad */
void MdMiniCharDataLoad(void)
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

/* fn_1_81C */
void MdMiniReadProc(void)
{
    s32 dirTbl[6] = { DATA_mgmfree, DATA_mgmbattle, DATA_mgmbingo, DATA_mgmtournament, DATA_mgmdecathlon, DATA_mgmrensho };
    s16 i;
    s32 statId;
    MdMiniCharDataLoad();
    if (lbl_1_bss_804.modeNo <= 4) {
        statId = HuDataDirReadAsync(dirTbl[lbl_1_bss_804.modeNo]);
        if (statId != -1) {
            while (HuDataGetAsyncStat(statId) == 0) {
                HuPrcVSleep();
            }
        }
        HuAR_MRAMtoARAM(dirTbl[lbl_1_bss_804.modeNo]);
        while (HuARDMACheck()) {
            HuPrcVSleep();
        }
        HuDataDirClose(dirTbl[lbl_1_bss_804.modeNo]);
    }
    lbl_1_bss_2C = 1;
    HuPrcEnd();
    while (1) {
        HuPrcVSleep();
    }
}

/* fn_1_A4C MdMiniReadInit (51) from mdpartydll:MdMiniReadInit */
void MdMiniReadInit(void)
{
    lbl_1_bss_2C = 0;
    OSReport("\n>>>>>>>>>> mdminidll :: READ INIT!! <<<<<<<<<<\n");
    OSReport("0x%x :: _effect\n", _effect);
    OSReport("0x%x :: _gamemes\n", _gamemes);
    OSReport("0x%x :: _mgconst\n", _mgconst);
    OSReport("0x%x :: _win\n", _win);
    HuAMemDump();
    OSReport("\n");
    HuDataDirClose(DATA_mdmini);
    HuPrcChildCreate(MdMiniReadProc, 0x100, 0x4000, 0, lbl_1_bss_4);
}

/* fn_1_B18 */
void MdMiniARamFree(void)
{
    HuARDirFree(DATA_mgmfree);
    HuARDirFree(DATA_mgmbattle);
    HuARDirFree(DATA_mgmbingo);
    HuARDirFree(DATA_mgmtournament);
    HuARDirFree(DATA_mgmdecathlon);
    OSReport(">>>>>>>>>> mdminidll :: objsetup!! <<<<<<<<<<\n");
    OSReport("0x%x :: _effect\n", _effect);
    OSReport("0x%x :: _gamemes\n", _gamemes);
    OSReport("0x%x :: _mgconst\n", _mgconst);
    OSReport("0x%x :: _win\n", _win);
    HuAMemDump();
    OSReport("\n");
}

/* fn_1_BD0 */
void MdMiniARamFreeReturn(void)
{
    CharDataClose(-1);
    HuARDirFree(DATA_mgmfree);
    HuARDirFree(DATA_mgmbattle);
    HuARDirFree(DATA_mgmbingo);
    HuARDirFree(DATA_mgmtournament);
    HuARDirFree(DATA_mgmdecathlon);
    OSReport("\n>>>>>>>>>> mdminidll :: dllreturn!! <<<<<<<<<<\n");
    OSReport("0x%x :: _effect\n", _effect);
    OSReport("0x%x :: _gamemes\n", _gamemes);
    OSReport("0x%x :: _mgconst\n", _mgconst);
    OSReport("0x%x :: _win\n", _win);
    HuAMemDump();
    OSReport("\n");
}

/* fn_1_C90 */
void MdMiniGameWorkSet(void)
{
    s16 i;
    for (i = 0; i < 4; i++) {
        GwPlayer[i].comF = lbl_1_bss_7CC[i].com;
        GwPlayer[i].comDif = lbl_1_bss_7CC[i].comDif;
        GwPlayer[i].charNo = lbl_1_bss_7CC[i].charNo;
        GwPlayer[i].padNo = lbl_1_bss_7CC[i].padNo;
        GwPlayer[i].team = 0;
    }
    for (i = 0; i < 4; i++) {
        GwPlayerConf[i].grpNo = 0;
        GwPlayerConf[i].type = GwPlayer[i].comF;
        GwPlayerConf[i].comDif = GwPlayer[i].comDif;
        GwPlayerConf[i].charNo = GwPlayer[i].charNo;
        GwPlayerConf[i].padNo = GwPlayer[i].padNo;
        GwPlayerConf[i].grpNo = GwPlayer[i].team;
    }
}

/* fn_1_F10 */
void MdMiniOvlGoto(void)
{
    OMOVLHIS *his;
    do {
        HuPrcVSleep();
    } while (lbl_1_bss_2C == 0);
    his = omOvlHisGet(0);
    omOvlHisChg(0, his->ovl, 1, 0);
    OSReport("\n>>>>>>>>>> mdminidll :: READ END!! <<<<<<<<<<\n");
    OSReport("0x%x :: _effect\n", _effect);
    OSReport("0x%x :: _gamemes\n", _gamemes);
    OSReport("0x%x :: _mgconst\n", _mgconst);
    OSReport("0x%x :: _win\n", _win);
    HuAMemDump();
    OSReport("\n");
    switch (lbl_1_bss_804.modeNo) {
        case 0:
            omOvlCallEx(DLL_mgmfreedll, 1, 0, 0);
            break;
        case 1:
            omOvlCallEx(DLL_mgmbattledll, 1, 0, 0);
            break;
        case 2:
            omOvlCallEx(DLL_mgmbingodll, 1, 0, 0);
            break;
        case 3:
            omOvlCallEx(DLL_mgmtournamentdll, 1, 0, 0);
            break;
        case 4:
            omOvlCallEx(DLL_mgmdecathlondll, 1, 0, 0);
            break;
        case 5:
            omOvlCallEx(DLL_mgmrenshodll, 1, 0, 0);
            break;
    }
}

/* fn_1_10AC MdMiniBezier (23) from mdseldll:MdMiniBezier */
float MdMiniBezier(float a, float b, float c, float t)
{
    float u = 1.0f - t;
    return c * (t * t) + (a * (u * u) + 2.0f * (b * (u * t)));
}

/* fn_1_1108 MdMiniBezierV (130) from mdseldll:MdMiniBezierV */
void MdMiniBezierV(HuVecF *out, float t, HuVecF *a, HuVecF *b, HuVecF *c)
{
    out->x = MdMiniBezier(a->x, b->x, c->x, t);
    out->y = MdMiniBezier(a->y, b->y, c->y, t);
    out->z = MdMiniBezier(a->z, b->z, c->z, t);
}

/* fn_1_1310 MdMiniSmooth (12) from mdpresultdll:fn_1_1F8BC */
float MdMiniSmooth(float cur, float target, float speed)
{
    if (cur == target) {
        return target;
    }
    return (target + cur * (speed - 1.0f)) / speed;
}

/* fn_1_1340 MdMiniSmoothV (81) from mdpresultdll:fn_1_1FB50 */
void MdMiniSmoothV(HuVecF *cur, HuVecF *target, float speed)
{
    cur->x = MdMiniSmooth(cur->x, target->x, speed);
    cur->y = MdMiniSmooth(cur->y, target->y, speed);
    cur->z = MdMiniSmooth(cur->z, target->z, speed);
}

/* fn_1_1484 MdMiniSinLerp90 (58) from mdseldll:MdMiniSinLerp90 */
float MdMiniSinLerp90(float start, float end, float time, float maxTime)
{
    if (time <= 0.0f) {
        return start;
    }
    if (time >= maxTime) {
        return end;
    }
    return start + (end - start) * HuSin((90.0f / maxTime) * time);
}

/* fn_1_156C MdMiniLerp (17) from mdseldll:MdMiniLerp */
float MdMiniLerp(float start, float end, float time, float maxTime)
{
    if (time <= 0.0f) {
        return start;
    }
    if (time >= maxTime) {
        return end;
    }
    return start + (time / maxTime) * (end - start);
}

/* fn_1_15B0 MdMiniModelMoveLook (218) from mdpartydll:MdMiniModelMoveLook */
void MdMiniModelMoveLook(HU3D_MODELID mdlId, HuVecF *start, HuVecF *end, float time, float maxTime)
{
    HuVecF pos;
    HuVecF rot;
    HuVecF newPos;
    HuVecF newRot;
    Hu3DModelPosGet(mdlId, &pos);
    Hu3DModelRotGet(mdlId, &rot);
    newPos.x = MdMiniLerp(start->x, end->x, time, maxTime);
    newPos.y = MdMiniLerp(start->y, end->y, time, maxTime);
    newPos.z = MdMiniLerp(start->z, end->z, time, maxTime);
    pos.x -= newPos.x;
    pos.z -= newPos.z;
    newRot.y = -HuAtan(pos.x, -pos.z);
    if (rot.y - newRot.y > 180.0f) {
        rot.y -= 360.0f;
    } else if (rot.y - newRot.y < -180.0f) {
        rot.y += 360.0f;
    }
    newRot.x = rot.x;
    newRot.y = MdMiniSmooth(rot.y, newRot.y, 10.0f);
    newRot.z = rot.z;
    Hu3DModelPosSetV(mdlId, &newPos);
    Hu3DModelRotSetV(mdlId, &newRot);
}

/* fn_1_1918 MdMiniModelRotTurn (80) from mdpartydll:MdMiniModelRotTurn */
void MdMiniModelRotTurn(HU3D_MODELID mdlId, float rotY)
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
    newRot.y = MdMiniSmooth(rot.y, newRot.y, 10.0f);
    newRot.z = rot.z;
    Hu3DModelRotSetV(mdlId, &newRot);
}

/* fn_1_1A58 MdMiniModelMoveTurn (288) from mdpartydll:MdMiniModelMoveTurn */
void MdMiniModelMoveTurn(HU3D_MODELID mdlId, HuVecF *start, HuVecF *end, float time, float maxTime, float rotY)
{
    if (time <= maxTime) {
        MdMiniModelMoveLook(mdlId, start, end, time, maxTime);
    } else {
        MdMiniModelRotTurn(mdlId, rotY);
    }
}

/* fn_1_1ED8 MdMiniSinLerp180 (53) from mdpresultdll:fn_1_1FE74 */
float MdMiniSinLerp180(float start, float end, float time, float maxTime)
{
    if (time <= 0.0f || time >= maxTime) {
        return start;
    }
    return start + (end - start) * HuSin((180.0f / maxTime) * time);
}

/* fn_1_1FAC MdMiniModelBezierMove (277) from mdpartydll:MdMiniModelBezierMove */
void MdMiniModelBezierMove(HU3D_MODELID mdlId, HuVecF *a, HuVecF *b, HuVecF *c, float time, float maxTime)
{
    float t;
    HuVecF pos;
    HuVecF ofs;
    HuVecF rot;
    t = MdMiniLerp(0.0f, 1.0f, time, maxTime);
    MdMiniBezierV(&pos, t, a, b, c);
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
    rot.y = MdMiniSmooth(rot.y, ofs.y, 10.0f);
    Hu3DModelPosSet(mdlId, pos.x, pos.y, pos.z);
    Hu3DModelRotSet(mdlId, 0.0f, rot.y, 0.0f);
}

/* fn_1_2400 MdMiniPlayerInit (24) from mdpartydll:MdMiniPlayerInit */
void MdMiniPlayerInit(void)
{
    s16 i;
    MDMINI_PLAYER *player;
    for (i = 0, player = lbl_1_bss_7CC; i < 4; i++, player++) {
        player->state = 0;
        player->unk2 = 0;
        player->comDif = 0;
        player->charNo = i;
        player->padNo = i;
    }
}

/* fn_1_2460 MdMiniPlayerComSet (45) from mdpartydll:MdMiniPlayerComSet */
void MdMiniPlayerComSet(void)
{
    s16 num = lbl_1_bss_804.playerNum;
    s16 i;
    MDMINI_PLAYER *player;
    lbl_1_bss_7CC[0].com = 0;
    num--;
    for (i = 1, player = &lbl_1_bss_7CC[1]; i < 4; i++, player++) {
        if (num > 0 && HuPadStatGet(i) == 0) {
            player->com = 0;
            num--;
        } else {
            player->com = 1;
        }
    }
}

/* fn_1_2514 MdMiniCameraJump (20) from mdpresultdll:MdMiniCameraJump */
void MdMiniCameraJump(MDMINI_CAMERA *camera)
{
    memcpy(&camera->center, &camera->centerEnd, sizeof(HuVecF));
    memcpy(&camera->rot, &camera->rotEnd, sizeof(HuVecF));
    camera->zoom = camera->zoomEnd;
}

/* fn_1_2564 MdMiniCameraStop (20) from mdpresultdll:MdMiniCameraJump */
void MdMiniCameraStop(MDMINI_CAMERA *camera)
{
    memcpy(&camera->centerEnd, &camera->center, sizeof(HuVecF));
    memcpy(&camera->rotEnd, &camera->rot, sizeof(HuVecF));
    camera->zoomEnd = camera->zoom;
}

/* fn_1_25B4 MdMiniCameraSmooth (173) from mdpartydll:MdMiniCameraSmooth */
void MdMiniCameraSmooth(MDMINI_CAMERA *camera, float speed)
{
    MdMiniSmoothV(&camera->center, &camera->centerEnd, speed);
    MdMiniSmoothV(&camera->rot, &camera->rotEnd, speed);
    camera->zoom = MdMiniSmooth(camera->zoom, camera->zoomEnd, speed);
}

void MdMiniCameraFuncSet(MDMINI_CAMERA_FUNC func)
{
    lbl_1_bss_808.func = func;
}

/* fn_1_2878 MdMiniCameraDebug (452) from mdpartydll:MdMiniCameraDebug */
void MdMiniCameraDebug(OMOBJ *obj, MDMINI_CAMERA *camera)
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
    MdMiniCameraSmooth(camera, 15.0f);
    print8(16, 110, 1.0f, "-----===== CAMERA TEST =====-----");
    print8(16, 120, 1.0f, "CENTER : %.2f, %.2f, %.2f", camera->center.x, camera->center.y, camera->center.z);
    print8(16, 130, 1.0f, "ROT    : %.2f, %.2f, %.2f", camera->rot.x, camera->rot.y, camera->rot.z);
    print8(16, 140, 1.0f, "ZOOM   : %.2f", camera->zoom);
}

/* fn_1_2F88 MdMiniCameraFuncCall (19) from mdpresultdll:MdMiniCameraFuncCall */
void MdMiniCameraFuncCall(OMOBJ *obj, MDMINI_CAMERA *camera)
{
    if (camera->func) {
        camera->func(obj, camera);
    }
}

/* fn_1_2FD4 MdMiniCameraUpdate (52) from mdpresultdll:MdMiniCameraUpdate */
void MdMiniCameraUpdate(OMOBJ *obj)
{
    MDMINI_CAMERA *camera = &lbl_1_bss_808;
    MdMiniCameraFuncCall(obj, camera);
    Center.x = camera->center.x;
    Center.y = camera->center.y;
    Center.z = camera->center.z;
    CRot.x = camera->rot.x;
    CRot.y = camera->rot.y;
    CRot.z = camera->rot.z;
    CZoom = camera->zoom;
    omOutView(obj);
}

/* fn_1_30A4 MdMiniCameraInit (103) from mdpartydll:MdMiniCameraInit */
void MdMiniCameraInit(MDMINI_CAMERA_FUNC func)
{
    MDMINI_CAMERA *camera = &lbl_1_bss_808;
    Hu3DCameraCreate(HU3D_CAM0);
    Hu3DCameraPerspectiveSet(HU3D_CAM0, 30.0f, 10.0f, 10000.0f, 1.2f);
    Hu3DCameraViewportSet(HU3D_CAM0, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    memset(camera, 0, sizeof(MDMINI_CAMERA));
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
    camera->obj = omAddObjEx(lbl_1_bss_4, 0x7FDA, 16, 16, -1, MdMiniCameraUpdate);
}

/* fn_1_3240 MdMiniCameraKill (23) from mdpresultdll:MdMiniCameraKill */
void MdMiniCameraKill(void)
{
    MDMINI_CAMERA *camera = &lbl_1_bss_808;
    Hu3DCameraKill(HU3D_CAM0);
    if (camera->obj) {
        omDelObjEx(lbl_1_bss_4, camera->obj);
    }
    camera->obj = NULL;
}

/* fn_1_329C MdMiniLightInit (75) from mdpartydll:MdMiniLightInit */
void MdMiniLightInit(void)
{
    lbl_1_bss_860[0] = Hu3DGLightCreate(0.0f, 1.0f, 1.0f, 0.0f, -1.0f, -1.0f, 255, 255, 255);
    Hu3DGLightInfinitytSet(lbl_1_bss_860[0]);
    Hu3DGLightStaticSet(lbl_1_bss_860[0], TRUE);
    lbl_1_bss_860[1] = Hu3DGLightCreate(-1.0f, 1.0f, -1.0f, 1.0f, -1.0f, -1.0f, 255, 255, 255);
    Hu3DGLightInfinitytSet(lbl_1_bss_860[1]);
    Hu3DGLightStaticSet(lbl_1_bss_860[1], TRUE);
}

/* fn_1_33C8 MdMiniLightKill (15) from mdpresultdll:MdMiniLightKill */
void MdMiniLightKill(void)
{
    Hu3DGLightKill(lbl_1_bss_860[0]);
    Hu3DGLightKill(lbl_1_bss_860[1]);
}

/* fn_1_3404 MdMiniWinOpen (28) from mdseldll:MdMiniWinOpen */
void MdMiniWinOpen(s16 winNo)
{
    if (winNo == 0) {
        HuWinDispOn(lbl_1_bss_858[winNo]);
    } else {
        HuWinExOpen(lbl_1_bss_858[winNo]);
    }
}

/* fn_1_3474 MdMiniWinClose (28) from mdseldll:MdMiniWinOpen */
void MdMiniWinClose(s16 winNo)
{
    if (winNo == 0) {
        HuWinDispOff(lbl_1_bss_858[winNo]);
    } else {
        HuWinExClose(lbl_1_bss_858[winNo]);
    }
}

/* fn_1_34E4 MdMiniWinWait (15) from mdseldll:MdMiniWinWait */
void MdMiniWinWait(s16 winNo)
{
    HuWinMesWait(lbl_1_bss_858[winNo]);
}

/* fn_1_3520 MdMiniWinChoiceGet (53) from mdseldll:MdMiniWinChoiceGet */
s16 MdMiniWinChoiceGet(s16 winNo, s16 mode)
{
    s16 choice = 0;
    if (mode == 1) {
        HuWinAttrSet(lbl_1_bss_858[winNo], HUWIN_ATTR_NOCANCEL);
    } else {
        HuWinAttrReset(lbl_1_bss_858[winNo], HUWIN_ATTR_NOCANCEL);
    }
    choice = HuWinChoiceGet(lbl_1_bss_858[winNo], -1);
    if (mode == 2 && choice == -1) {
        choice = 1;
    }
    return choice;
}

/* fn_1_35F4 MdMiniWinMesSet (47) from mdseldll:MdMiniWinMesSet */
void MdMiniWinMesSet(s16 winNo, s32 mess, s16 speed)
{
    HuWinAttrSet(lbl_1_bss_858[winNo], HUWIN_ATTR_ALIGN_CENTER);
    HuWinMesSet(lbl_1_bss_858[winNo], mess);
    HuWinMesSpeedSet(lbl_1_bss_858[winNo], speed);
    if (lbl_1_data_690 != mess) {
        lbl_1_data_690 = -1;
    }
}

/* fn_1_36B0 MdMiniWinInsertMesSet (28) from mdpresultdll:MdMiniWinInsertMesSet */
void MdMiniWinInsertMesSet(s16 winNo, s32 mess, s16 insertNo)
{
    HuWinHomeClear(lbl_1_bss_858[winNo]);
    HuWinInsertMesSet(lbl_1_bss_858[winNo], mess, insertNo);
}

/* fn_1_3720 MdMiniWinInit (138) from mdbankdll:fn_1_CE4 */
void MdMiniWinInit(void)
{
    s16 i;
    HuWinInit(1);
    lbl_1_bss_858[0] = HuWinExCreateFrame(16.0f, 337.0f, 544, 42, -1, 0);
    HuWinDispOff(lbl_1_bss_858[0]);
    HuWinBGTPLvlSet(lbl_1_bss_858[0], 0.0f);
    lbl_1_bss_858[1] = HuWinExCreateFrame(16.0f, 372.0f, 544, 68, -1, 0);
    HuWinDispOff(lbl_1_bss_858[1]);
    HuWinBGTPLvlSet(lbl_1_bss_858[1], 0.9f);
    lbl_1_bss_858[2] = HuWinExCreateFrame(16.0f, 372.0f, 544, 68, -1, 3);
    HuWinDispOff(lbl_1_bss_858[2]);
    HuWinBGTPLvlSet(lbl_1_bss_858[2], 0.9f);
    lbl_1_bss_858[3] = HuWinExCreateFrame(16.0f, 372.0f, 544, 68, -1, 4);
    HuWinDispOff(lbl_1_bss_858[3]);
    HuWinBGTPLvlSet(lbl_1_bss_858[3], 0.9f);
    for (i = 0; i < 4; i++) {
        winData[lbl_1_bss_858[i]].padMask = HUWIN_PLAYER_1;
        HuWinCallbackSet(lbl_1_bss_858[i], (HUWIN_CALLBACK)MdMiniWinCallback);
    }
}

/* fn_1_3948 MdMiniWinKill (23) from mdseldll:MdMiniWinKill */
void MdMiniWinKill(void)
{
    s16 i;
    for (i = 0; i < 4; i++) {
        HuWinExKill(lbl_1_bss_858[i]);
    }
    HuWinAllKill();
}

/* fn_1_39A4 MdMiniMainWinOpen (91) from mdpartydll:MdMiniMainWinOpen */
s16 lbl_1_data_82C[2] = { -1, -1 };
s32 lbl_1_data_830[3] = { -1, -1, -1 };

void MdMiniMainWinOpen(s16 winNo)
{
    if (lbl_1_data_82C[0] != -1 && lbl_1_data_82C[0] != winNo) {
        MdMiniWinClose(lbl_1_data_82C[0]);
    }
    if (lbl_1_data_82C[0] == -1 || lbl_1_data_82C[0] != winNo) {
        lbl_1_data_82C[0] = winNo;
        lbl_1_data_830[0] = -1;
        lbl_1_data_830[1] = -1;
        MdMiniWinOpen(lbl_1_data_82C[0]);
    }
}

/* fn_1_3B10 MdMiniMainWinClose (47) from mdbankdll:fn_1_10E4 */
void MdMiniMainWinClose(void)
{
    if (lbl_1_data_82C[0] != -1) {
        MdMiniWinClose(lbl_1_data_82C[0]);
    }
    lbl_1_data_82C[0] = -1;
    lbl_1_data_830[0] = -1;
    lbl_1_data_830[1] = -1;
}

/* fn_1_3BCC MdMiniMainWinWait (24) from mdseldll:MdMiniMainWinWait */
void MdMiniMainWinWait(void)
{
    if (lbl_1_data_82C[0] != -1) {
        MdMiniWinWait(lbl_1_data_82C[0]);
    }
}

/* fn_1_3C2C MdMiniMainWinChoiceGet (62) from mdseldll:MdMiniMainWinChoiceGet */
s16 MdMiniMainWinChoiceGet(s16 mode)
{
    if (lbl_1_data_82C[0] != -1) {
        return MdMiniWinChoiceGet(lbl_1_data_82C[0], mode);
    }
    return 0;
}

/* fn_1_3D24 MdMiniMainWinMesSet (142) from mdpartydll:MdMiniMainWinMesSet */
void MdMiniMainWinMesSet(s16 winNo, s32 mess, s16 speed)
{
    MdMiniMainWinOpen(winNo);
    if (lbl_1_data_830[0] != mess) {
        lbl_1_data_830[0] = mess;
        lbl_1_data_830[1] = -1;
        MdMiniWinMesSet(lbl_1_data_82C[0], lbl_1_data_830[0], speed);
    }
}

/* fn_1_3F5C MdMiniMainWinInsertMesSet (125) from mdpartydll:MdMiniMainWinInsertMesSet */
void MdMiniMainWinInsertMesSet(s16 winNo, s32 mess, s16 insertNo)
{
    MdMiniMainWinOpen(winNo);
    if (lbl_1_data_830[1] != mess) {
        lbl_1_data_830[0] = -1;
        lbl_1_data_830[1] = mess;
        MdMiniWinInsertMesSet(lbl_1_data_82C[0], lbl_1_data_830[1], insertNo);
    }
}

/* fn_1_4150 MdMiniHelpWinMesSet (97) from mdseldll:MdMiniHelpWinMesSet */
void MdMiniHelpWinMesSet(s32 mess)
{
    if (lbl_1_data_82C[1] == -1) {
        lbl_1_data_82C[1] = 0;
        lbl_1_data_830[2] = -1;
        MdMiniWinOpen(lbl_1_data_82C[1]);
    }
    if (lbl_1_data_830[2] != mess) {
        lbl_1_data_830[2] = mess;
        MdMiniWinMesSet(lbl_1_data_82C[1], lbl_1_data_830[2], 0);
    }
}

/* fn_1_42D4 MdMiniHelpWinClose (43) from mdseldll:MdMiniMainWinClose */
void MdMiniHelpWinClose(void)
{
    if (lbl_1_data_82C[1] != -1) {
        MdMiniWinClose(lbl_1_data_82C[1]);
    }
    lbl_1_data_82C[1] = -1;
    lbl_1_data_830[2] = -1;
}

/* fn_1_4380 MdMiniShadowInit (45) from mdpresultdll:MdMiniShadowInit */
void MdMiniShadowInit(void)
{
    HuVecF pos = { 0.0f, 3000.0f, 600.0f };
    HuVecF up = { 0.0f, 1.0f, 0.0f };
    HuVecF target = { 0.0f, 0.0f, 0.0f };
    Hu3DShadowCreate(30.0f, 10.0f, 10000.0f);
    Hu3DShadowPosSet(&pos, &up, &target);
}

void MdMiniShadowKill(void)
{
}

/* fn_1_4438 MdMiniSprGrpAttrSet (32) from mdseldll:MdMiniSprGrpAttrSet */
void MdMiniSprGrpAttrSet(HUSPR_GROUPID grpId, u32 attr)
{
    HUSPR_GROUP *grpP = &HuSprGrpData[grpId];
    s16 i;
    for (i = 0; i < grpP->sprNum; i++) {
        HuSprAttrSet(grpId, i, (u16)attr);
    }
}

/* fn_1_44B8 MdMiniSprGrpAttrReset (32) from mdseldll:MdMiniSprGrpAttrSet */
void MdMiniSprGrpAttrReset(HUSPR_GROUPID grpId, u32 attr)
{
    HUSPR_GROUP *grpP = &HuSprGrpData[grpId];
    s16 i;
    for (i = 0; i < grpP->sprNum; i++) {
        HuSprAttrReset(grpId, i, (u16)attr);
    }
}

void MdMiniSprInit(void)
{
    MDMINI_SPRDATA *sprData;
    s16 i;
    for (i = 0; i < 26; i++) {
        lbl_1_bss_764[i] = HuSprAnimRead(HuDataSelHeapReadNum(lbl_1_data_98[i], HU_MEMNUM_OVL, HEAP_MODEL));
    }
    for (i = 0; i < 9; i++) {
        lbl_1_bss_752[i] = HuSprGrpCreate(lbl_1_data_100[i]);
    }
    for (i = 0, sprData = lbl_1_data_114; i < 27; i++, sprData++) {
        lbl_1_bss_71C[i] = HuSprCreate(lbl_1_bss_764[sprData->animNo], sprData->prio + 6000, sprData->bank);
        HuSprGrpMemberSet(lbl_1_bss_752[sprData->grpNo], sprData->memberNo, lbl_1_bss_71C[i]);
        HuSprPosSet(lbl_1_bss_752[sprData->grpNo], sprData->memberNo, sprData->posX, sprData->posY);
        HuSprScaleSet(lbl_1_bss_752[sprData->grpNo], sprData->memberNo, sprData->scaleX, sprData->scaleY);
        HuSprZRotSet(lbl_1_bss_752[sprData->grpNo], sprData->memberNo, sprData->zRot);
    }
    for (i = 0; i < 9; i++) {
        MdMiniSprGrpAttrSet(lbl_1_bss_752[i], HUSPR_ATTR_DISPOFF);
    }
}

void MdMiniSprKill(void)
{
}

void MdMiniHostItemThrowUpdate(OMOBJ *obj)
{
    s16 doneNum = 0;
    float maxTime = 60.0f;
    OMOBJ *obj1 = NULL;
    OMOBJ *obj2 = lbl_1_bss_10;
    MDMINI_PATH *path1 = &lbl_1_bss_1D0[0];
    MDMINI_PATH *path2 = &lbl_1_bss_1D0[1];
    HuVecF pos;
    if (obj1 != NULL) {
        pos.x = MdMiniSinLerp90(path1->pos[0].x, 500.0f, path1->time, maxTime);
        pos.y = MdMiniSinLerp180(path1->pos[0].y, 400.0f, path1->time, maxTime);
        pos.z = path1->pos[0].z;
        if ((path1->time += 1.0f) > maxTime) {
            doneNum++;
            fn_1_23EC4(0, NULL, 0);
        } else {
            fn_1_23EC4(0, &pos, 1);
        }
    }
    if (obj2 != NULL) {
        pos.x = MdMiniSinLerp90(path2->pos[0].x, -500.0f, path2->time, maxTime);
        pos.y = MdMiniSinLerp180(path2->pos[0].y, 400.0f, path2->time, maxTime);
        pos.z = path2->pos[0].z;
        if ((path2->time += 1.0f) > maxTime) {
            doneNum++;
            fn_1_23EC4(1, NULL, 0);
        } else {
            fn_1_23EC4(1, &pos, 1);
        }
    }
    if (doneNum >= 2) {
        obj->objFunc = NULL;
    }
}

void MdMiniHostItemHoldUpdate(OMOBJ *obj)
{
    OMOBJ *obj1 = NULL;
    OMOBJ *obj2 = lbl_1_bss_10;
    MDMINI_PATH *path1 = &lbl_1_bss_1D0[0];
    MDMINI_PATH *path2 = &lbl_1_bss_1D0[1];
    if (obj1 != NULL) {
        Hu3DModelObjPosGet(obj1->mdlId[0], "gN00m1-itemhook_R", &path1->pos[0]);
        fn_1_23EC4(0, &path1->pos[0], 1);
        path1->time = 0.0f;
    }
    if (obj2 != NULL) {
        Hu3DModelObjPosGet(obj2->mdlId[0], "gN00m1-itemhook_R", &path2->pos[0]);
        fn_1_23EC4(1, &path2->pos[0], 1);
        path2->time = 0.0f;
    }
    if (++obj->work[0] > 30) {
        obj->work[0] = 0;
        obj->objFunc = MdMiniHostItemThrowUpdate;
    }
}

void MdMiniHostItemThrowSet(void)
{
    Hu3DMotionShiftSet(lbl_1_bss_10->mdlId[0], lbl_1_bss_10->mtnId[4], 0.0f, 5.0f, 0);
    lbl_1_bss_30 = omAddObjEx(lbl_1_bss_4, 0x1000, 16, 16, -1, MdMiniHostItemHoldUpdate);
    lbl_1_bss_30->work[0] = 0;
    HuAudFXPlay(0x4A0);
}

/* fn_1_4D98 MdMiniHostBReactUpdate (42) from mdpresultdll:fn_1_4A9C */
void MdMiniHostBReactUpdate(OMOBJ *obj)
{
    Hu3DMotionSpeedSet(obj->mdlId[0], 2.0f);
    if (obj->work[3]++ > 30) {
        obj->objFunc = NULL;
        Hu3DMotionSpeedSet(obj->mdlId[0], 1.0f);
        Hu3DMotionShiftSet(obj->mdlId[0], obj->mtnId[0], 0.0f, 15.0f, HU3D_MOTATTR_LOOP);
    }
}

/* fn_1_4E40 MdMiniHostBReactSet (29) from mdpresultdll:fn_1_4B44 */
void MdMiniHostBReactSet(void)
{
    OMOBJ *obj = lbl_1_bss_10;
    Hu3DMotionShiftSet(obj->mdlId[0], obj->mtnId[3], 0.0f, 10.0f, 0);
    obj->work[3] = 0;
    obj->objFunc = MdMiniHostBReactUpdate;
}

/* fn_1_4EB4 MdMiniHostBFlyUpdate (352) from mdpartydll:MdMiniHostBFlyUpdate */
void MdMiniHostBFlyUpdate(OMOBJ *obj)
{
    MDMINI_PATH *path = &lbl_1_bss_170[1];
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
        MdMiniModelBezierMove(obj->mdlId[0], &path->pos[0], &path->pos[1], &path->pos[2], path->time, path->maxTime);
        if ((path->time += 1.0f) > path->maxTime) {
            HuAudFXStop(lbl_1_bss_864[1]);
            path->mode = 2;
        }
    }
    Hu3DModelPosGet(obj->mdlId[0], &pos);
    fn_1_26454(5, &pos, 1, 6);
    if (path->mode == 2) {
        obj->objFunc = NULL;
    }
}

/* fn_1_5434 MdMiniHostBFlySet (95) from mdpartydll:MdMiniHostBFlySet */
void MdMiniHostBFlySet(void)
{
    MDMINI_PATH *path = &lbl_1_bss_170[1];
    OMOBJ *obj = lbl_1_bss_10;
    path->mode = 0;
    path->time = 0.0f;
    path->maxTime = 20.0f;
    Hu3DModelPosGet(obj->mdlId[0], &path->pos[0]);
    path->pos[0].x = 325.0f;
    path->pos[0].y = 0.0f;
    path->pos[0].z = 100.0f;
    Hu3DModelPosGet(obj->mdlId[0], &path->pos[1]);
    path->pos[1].x = 0.0f;
    path->pos[1].y = 400.0f;
    path->pos[1].z = 200.0f;
    Hu3DModelPosGet(obj->mdlId[0], &path->pos[2]);
    path->pos[2].x = 0.0f;
    path->pos[2].y = 125.0f;
    path->pos[2].z = -1000.0f;
    Hu3DMotionShiftSet(obj->mdlId[0], obj->mtnId[2], 0.0f, 0.0f, 0);
    lbl_1_bss_864[1] = HuAudFXPlay(0x47C);
    obj->objFunc = MdMiniHostBFlyUpdate;
}

/* fn_1_55B0 MdMiniHostBWalkUpdate (358) from mdpartydll:MdMiniHostBWalkUpdate */
void MdMiniHostBWalkUpdate(OMOBJ *obj)
{
    HuVecF pos[2] = { { 0.0f, 0.0f, 0.0f }, { 325.0f, 0.0f, 100.0f } };
    float time = obj->work[0];
    MdMiniModelMoveTurn(obj->mdlId[0], &pos[0], &pos[1], time, 30.0f, -15.0f);
    Hu3DMotionSpeedSet(obj->mdlId[0], 1.5f);
    if (++obj->work[0] > 60) {
        Hu3DMotionSpeedSet(obj->mdlId[0], 1.0f);
        Hu3DMotionShiftSet(obj->mdlId[0], obj->mtnId[0], 0.0f, 15.0f, HU3D_MOTATTR_LOOP);
        obj->objFunc = NULL;
    }
}

/* fn_1_5B48 MdMiniHostBWalkSet (43) from mdpartydll:MdMiniHostBWalkSet */
s32 MdMiniHostBWalkSet(void)
{
    OMOBJ *obj = lbl_1_bss_10;
    HuVecF pos;
    Hu3DModelPosGet(obj->mdlId[0], &pos);
    if (pos.x > 100.0f) {
        return 0;
    }
    obj->work[0] = 0;
    obj->objFunc = MdMiniHostBWalkUpdate;
    Hu3DMotionShiftSet(obj->mdlId[0], obj->mtnId[1], 0.0f, 0.0f, HU3D_MOTATTR_LOOP);
    return 1;
}

void MdMiniHostBCreate(OMOBJ *obj)
{
    omSetStatBit(obj, 0x100);
    obj->mdlId[0] = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mdmini, 0x2F), HU_MEMNUM_OVL, HEAP_MODEL));
    obj->mdlId[1] = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mdmini, 0x30), HU_MEMNUM_OVL, HEAP_MODEL));
    obj->mtnId[0] = Hu3DJointMotion(obj->mdlId[0], HuDataSelHeapReadNum(DATANUM(DATA_mdmini, 0x31), HU_MEMNUM_OVL, HEAP_MODEL));
    obj->mtnId[1] = Hu3DJointMotion(obj->mdlId[0], HuDataSelHeapReadNum(DATANUM(DATA_mdmini, 0x32), HU_MEMNUM_OVL, HEAP_MODEL));
    obj->mtnId[2] = Hu3DJointMotion(obj->mdlId[0], HuDataSelHeapReadNum(DATANUM(DATA_mdmini, 0x33), HU_MEMNUM_OVL, HEAP_MODEL));
    obj->mtnId[3] = Hu3DJointMotion(obj->mdlId[0], HuDataSelHeapReadNum(DATANUM(DATA_mdmini, 0x34), HU_MEMNUM_OVL, HEAP_MODEL));
    obj->mtnId[4] = Hu3DJointMotion(obj->mdlId[0], HuDataSelHeapReadNum(DATANUM(DATA_mdmini, 0x35), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelHookSet(obj->mdlId[0], "gN01m1-itemhook_R", obj->mdlId[1]);
    if (lbl_1_bss_0 == 0) {
        Hu3DModelPosSet(obj->mdlId[0], 0.0f, 0.0f, 0.0f);
        Hu3DModelRotSet(obj->mdlId[0], 0.0f, 0.0f, 0.0f);
    } else {
        Hu3DModelPosSet(obj->mdlId[0], 325.0f, 0.0f, 100.0f);
        Hu3DModelRotSet(obj->mdlId[0], 0.0f, -15.0f, 0.0f);
    }
    Hu3DModelScaleSet(obj->mdlId[0], 1.25f, 1.25f, 1.25f);
    Hu3DModelLayerSet(obj->mdlId[0], 1);
    Hu3DMotionShiftSet(obj->mdlId[0], obj->mtnId[0], 0.0f, 0.0f, HU3D_MOTATTR_LOOP);
    Hu3DModelShadowSet(obj->mdlId[0]);
    obj->objFunc = NULL;
}

void MdMiniHostKill(OMOBJ *obj)
{
    if (obj) {
        Hu3DModelHookReset(obj->mdlId[1]);
        Hu3DMotionKill(obj->mtnId[0]);
        Hu3DMotionKill(obj->mtnId[1]);
        Hu3DMotionKill(obj->mtnId[2]);
        Hu3DMotionKill(obj->mtnId[3]);
        Hu3DMotionKill(obj->mtnId[4]);
        Hu3DModelKill(obj->mdlId[0]);
        Hu3DModelKill(obj->mdlId[1]);
        omDelObjEx(lbl_1_bss_4, obj);
    }
    obj->objFunc = NULL;
}

void MdMiniPlayerJumpUpdate(OMOBJ *obj)
{
    s16 num = 4;
    s16 i;
    MDMINI_PLAYER *player;
    MDMINI_PATH *jump;
    HU3D_MODELID mdlId;
    float t;
    HuVecF sePos;
    HuVecF rot;
    HuVecF mdlPos;
    HuVecF pos;
    if (lbl_1_bss_804.modeNo == 5) {
        num = 1;
    } else {
        num = 4;
    }
    for (i = 0, player = &lbl_1_bss_7CC[i]; i < num; i++, player++) {
        jump = &lbl_1_bss_B0[i];
        if (jump->mode != 1) {
            continue;
        }
        mdlId = obj->mdlId[player->charNo];
        t = MdMiniLerp(0.0f, 1.0f, jump->time, jump->maxTime);
        MdMiniBezierV(&pos, t, &jump->pos[0], &jump->pos[1], &jump->pos[2]);
        Hu3DModelPosGet(mdlId, &mdlPos);
        Hu3DModelRotGet(mdlId, &rot);
        mdlPos.x -= pos.x;
        mdlPos.z -= pos.z;
        mdlPos.y = -HuAtan(mdlPos.x, -mdlPos.z);
        if (rot.y - mdlPos.y > 180.0f) {
            rot.y -= 360.0f;
        } else if (rot.y - mdlPos.y < -180.0f) {
            rot.y += 360.0f;
        }
        rot.y = MdMiniSmooth(rot.y, mdlPos.y, 10.0f);
        Hu3DModelPosSet(mdlId, pos.x, pos.y, pos.z);
        Hu3DModelRotSet(mdlId, 0.0f, rot.y, 0.0f);
        if ((jump->time += 1.0f) > jump->maxTime) {
            jump->mode = 2;
            Hu3DModelAttrSet(obj->mdlId[player->charNo], HU3D_ATTR_DISPOFF);
        }
        Hu3DModelPosGet(obj->mdlId[player->charNo], &sePos);
        if (player->com == 0) {
            fn_1_26454(i, &sePos, 1, player->padNo);
        } else {
            fn_1_26454(i, &sePos, 1, 4);
        }
    }
    for (i = 0; i < num; i++) {
        jump = &lbl_1_bss_B0[i];
        if (jump->mode != 2) {
            break;
        }
    }
    if (i == num) {
        obj->objFunc = NULL;
    }
}

void MdMiniPlayerJumpStart(void)
{
    MDMINI_PATH *jump;
    MDMINI_PLAYER *player;
    s16 num = 4;
    OMOBJ *obj = lbl_1_bss_14;
    s16 i;
    if (lbl_1_bss_804.modeNo == 5) {
        num = 1;
    } else {
        num = 4;
    }
    for (i = 0, player = &lbl_1_bss_7CC[i]; i < num; i++, player++) {
        jump = &lbl_1_bss_B0[i];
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
    obj->objFunc = MdMiniPlayerJumpUpdate;
}

void MdMiniPlayerScaleUpdate(OMOBJ *obj)
{
    s16 i;
    MDMINI_PLAYER *player;
    float scale;
    s16 num = 4;
    if (lbl_1_bss_804.modeNo == 5) {
        num = 1;
    } else {
        num = 4;
    }
    for (i = 0, player = &lbl_1_bss_7CC[i]; i < num; i++, player++) {
        scale = MdMiniLerp(0.0f, 1.0f, obj->work[0], obj->work[1]);
        Hu3DModelScaleSet(obj->mdlId[player->charNo], scale, scale, scale);
    }
    if ((obj->work[0] += 1.0f) > obj->work[1]) {
        obj->objFunc = NULL;
    }
}

void MdMiniPlayerAppear(void)
{
    s16 num = 4;
    OMOBJ *obj = lbl_1_bss_14;
    s16 i;
    MDMINI_PLAYER *player;
    HuVecF pos;
    if (lbl_1_bss_804.modeNo == 5) {
        num = 1;
    } else {
        num = 4;
    }
    for (i = 0, player = &lbl_1_bss_7CC[i]; i < num; i++, player++) {
        Hu3DModelPosGet(lbl_1_bss_230[player->charNo].mdlId, &pos);
        if (player->com) {
            fn_1_25EF0(i, &pos, 4, 0);
        } else {
            fn_1_25EF0(i, &pos, player->padNo, 0);
        }
    }
    for (i = 0, player = &lbl_1_bss_7CC[i]; i < num; i++, player++) {
        Hu3DModelPosGet(lbl_1_bss_230[player->charNo].mdlId, &pos);
        pos.y -= 70.0f;
        Hu3DModelPosSetV(obj->mdlId[player->charNo], &pos);
        Hu3DModelScaleSet(obj->mdlId[player->charNo], 0.0f, 0.0f, 0.0f);
        Hu3DModelAttrReset(obj->mdlId[player->charNo], HU3D_ATTR_DISPOFF);
    }
    obj->work[0] = 0;
    obj->work[1] = 15;
    obj->objFunc = MdMiniPlayerScaleUpdate;
    HuPrcSleep(15);
    HuAudFXPlay(0x4A1);
    for (i = 0, player = &lbl_1_bss_7CC[i]; i < num; i++, player++) {
        Hu3DModelPosGet(lbl_1_bss_230[player->charNo].mdlId, &pos);
        if (player->com) {
            fn_1_25EF0(i, &pos, 4, 1);
        } else {
            fn_1_25EF0(i, &pos, player->padNo, 1);
        }
    }
}

/* fn_1_6B74 MdMiniCharMdlCreate (104) from mdpartydll:MdMiniCharMdlCreate */
void MdMiniCharMdlCreate(OMOBJ *obj)
{
    s16 i;
    omSetStatBit(obj, 0x100);
    for (i = 0; i < 11; i++) {
        obj->mdlId[i] = Hu3DModelCreate(HuDataSelHeapReadNum(DATA_mdmini + i + 0x36, HU_MEMNUM_OVL, HEAP_MODEL));
        obj->mtnId[i * 2] = Hu3DJointMotion(obj->mdlId[i], HuDataSelHeapReadNum(DATA_mdmini + i + 0x41, HU_MEMNUM_OVL, HEAP_MODEL));
        obj->mtnId[(i * 2) + 1] = Hu3DJointMotion(obj->mdlId[i], HuDataSelHeapReadNum(DATA_mdmini + i + 0x4C, HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelAttrSet(obj->mdlId[i], HU3D_ATTR_DISPOFF);
        Hu3DModelLayerSet(obj->mdlId[i], 1);
        Hu3DMotionShiftSet(obj->mdlId[i], obj->mtnId[i * 2], 0.0f, 0.0f, HU3D_MOTATTR_LOOP);
        Hu3DModelShadowSet(obj->mdlId[i]);
    }
    obj->objFunc = NULL;
}

/* fn_1_6D14 MdMiniCharMdlKill (44) from mdpartydll:MdMiniCharMdlKill */
void MdMiniCharMdlKill(OMOBJ *obj)
{
    s16 i;
    if (obj) {
        for (i = 0; i < 11; i++) {
            Hu3DMotionKill(obj->mtnId[i * 2]);
            Hu3DMotionKill(obj->mtnId[(i * 2) + 1]);
            Hu3DModelKill(obj->mdlId[i]);
        }
        omDelObjEx(lbl_1_bss_4, obj);
    }
    obj = NULL;
}

/* fn_1_6DC4 MdMiniTitleFadeOut (101) from mdpartydll:MdMiniTitleFadeOut */
void MdMiniTitleFadeOut(OMOBJ *obj)
{
    float tpLvl = MdMiniLerp(1.0f, 0.0f, obj->work[0], 10.0f);
    HuSprGrpTPLvlSet(lbl_1_bss_752[0], tpLvl);
    if (++obj->work[0] > 10) {
        MdMiniSprGrpAttrSet(lbl_1_bss_752[0], HUSPR_ATTR_DISPOFF);
        obj->objFunc = NULL;
    }
}

/* fn_1_6F58 MdMiniTitleShow (47) from mdpartydll:MdMiniTitleShow */
void MdMiniTitleShow(void)
{
    if (lbl_1_bss_28 == 0) {
        HuSprGrpPosSet(lbl_1_bss_752[0], 288.0f, 120.0f);
        MdMiniSprGrpAttrReset(lbl_1_bss_752[0], HUSPR_ATTR_DISPOFF);
    }
}

/* fn_1_7014 MdMiniTitleFadeOutStart (13) from mdpartydll:MdMiniTitleFadeOutStart */
void MdMiniTitleFadeOutStart(void)
{
    OMOBJ *obj = lbl_1_bss_8;
    obj->work[0] = 0;
    obj->objFunc = MdMiniTitleFadeOut;
}

/* fn_1_7048 MdMiniStageCreate (104) from mdpartydll:MdMiniStageCreate */
void MdMiniStageCreate(OMOBJ *obj)
{
    s16 i;
    omSetStatBit(obj, 0x100);
    for (i = 0; i < 3; i++) {
        obj->mdlId[i] = Hu3DModelCreate(HuDataSelHeapReadNum(DATA_mdmini + i, HU_MEMNUM_OVL, HEAP_MODEL));
        obj->mtnId[i] = Hu3DMotionIDGet(obj->mdlId[i]);
        Hu3DModelLayerSet(obj->mdlId[i], 1);
        Hu3DMotionShiftSet(obj->mdlId[i], obj->mtnId[i], 0.0f, 0.0f, HU3D_MOTATTR_LOOP);
        Hu3DModelShadowMapSet(obj->mdlId[i]);
    }
    MdMiniTitleShow();
    obj->objFunc = NULL;
}

void MdMiniStageKill(OMOBJ *obj)
{
    s16 i;
    if (obj) {
        obj->objFunc = NULL;
        for (i = 0; i < 3; i++) {
            Hu3DMotionKill(obj->mtnId[i]);
            Hu3DModelKill(obj->mdlId[i]);
        }
        omDelObjEx(lbl_1_bss_4, obj);
    }
    obj = NULL;
}

/* fn_1_7280 MdMiniDescFadeIn (65) from mdpartydll:MdMiniDescFadeIn */
void MdMiniDescFadeIn(s16 memberNo)
{
    OMOBJ *obj = lbl_1_bss_C;
    HuSprGrpPosSet(lbl_1_bss_752[1], 288.0f, 60.0f);
    HuSprGrpTPLvlSet(lbl_1_bss_752[1], 0.0f);
    MdMiniSprGrpAttrSet(lbl_1_bss_752[1], HUSPR_ATTR_DISPOFF);
    HuSprAttrReset(lbl_1_bss_752[1], memberNo, HUSPR_ATTR_DISPOFF);
    obj->work[2] = 1;
    obj->work[3] = 0;
}

/* fn_1_7384 MdMiniDescFadeOutStart (12) from mdpartydll:MdMiniDescFadeOutStart */
void MdMiniDescFadeOutStart(void)
{
    OMOBJ *obj = lbl_1_bss_C;
    obj->work[2] = 2;
    obj->work[3] = 0;
}

/* fn_1_73B4 MdMiniDescInit (24) from mdpartydll:MdMiniDescInit */
void MdMiniDescInit(void)
{
    HuSprGrpPosSet(lbl_1_bss_752[1], 288.0f, 60.0f);
    HuSprGrpTPLvlSet(lbl_1_bss_752[1], 0.0f);
}

/* fn_1_7414 MdMiniDescUpdate (146) from mdpartydll:MdMiniDescUpdate */
void MdMiniDescUpdate(OMOBJ *obj)
{
    float tpLvl;
    switch (obj->work[2]) {
        case 1:
            tpLvl = MdMiniLerp(0.0f, 1.0f, obj->work[3], 10.0f);
            HuSprGrpTPLvlSet(lbl_1_bss_752[1], tpLvl);
            if (++obj->work[3] > 10) {
                obj->work[2] = 0;
            }
            break;
        case 2:
            tpLvl = MdMiniLerp(1.0f, 0.0f, obj->work[3], 10.0f);
            HuSprGrpTPLvlSet(lbl_1_bss_752[1], tpLvl);
            if (++obj->work[3] > 10) {
                obj->work[2] = 0;
            }
            break;
    }
}

/* @@PART2@@ */
/* part 2 functions are renamed; old names stay usable (for the unit header) */
#define fn_1_765C MdMiniPicSet
#define fn_1_7700 MdMiniPicFadeOut
#define fn_1_7754 MdMiniPicUpdate
#define fn_1_7C4C MdMiniPicCreate
#define fn_1_7E90 MdMiniPicKill
#define fn_1_809C MdMiniIconAOn
#define fn_1_8188 MdMiniIconAOff
#define fn_1_81B0 MdMiniIconABankSet
#define fn_1_84D8 MdMiniMarkPosSet
#define fn_1_8570 MdMiniIconOpen
#define fn_1_8694 MdMiniIconClose
#define fn_1_86F0 MdMiniIconPush
#define fn_1_8764 MdMiniIconUpdate
#define fn_1_8888 MdMiniIconCloseAll
#define fn_1_8914 MdMiniMarkerPosSet
#define fn_1_899C MdMiniMarkerShow
#define fn_1_8B70 MdMiniMarkerHide
#define fn_1_8C08 MdMiniMarkerUpdate
#define fn_1_90C8 MdMiniMarkerObjInit
#define fn_1_92C0 MdMiniMarkerObjKill
#define fn_1_9348 MdMiniCursorFind
#define fn_1_9730 MdMiniCursorDirFind
#define fn_1_97D8 MdMiniCursorMove
#define fn_1_9D58 MdMiniPanelAnimSet
#define fn_1_9E00 MdMiniPanelAnimSetAll
#define fn_1_9F24 MdMiniPanelSpinIn
#define fn_1_A330 MdMiniPanelSpinOut
#define fn_1_A700 MdMiniPanelMove
#define fn_1_ACF0 MdMiniPanelFlip
#define fn_1_B078 MdMiniPanelRotReset
#define fn_1_B2E0 MdMiniPanelStatSet
#define fn_1_B2F8 MdMiniPanelStatGet
#define fn_1_B310 MdMiniPanelTimeCheck
#define fn_1_B348 MdMiniPanelFuncStart
#define fn_1_B3E0 MdMiniPanelInit
#define fn_1_B610 MdMiniPanelKill
#define fn_1_B6EC MdMiniPlayerNumSelExec
#define fn_1_C6A8 MdMiniPlayerNumSelStart
#define fn_1_C6D8 MdMiniPlayerNumSelEnd
#define fn_1_C770 MdMiniPlayerNumOpenExec
#define fn_1_D09C MdMiniComModelOut
#define fn_1_D450 MdMiniCharModelSpin
#define fn_1_D4EC MdMiniCharModelRotReset
#define fn_1_D554 MdMiniCharSelMain
#define fn_1_DD00 MdMiniCharSelInit
#define fn_1_DF64 MdMiniCharSelClose
#define fn_1_E0B0 MdMiniCharSelReset
#define fn_1_E1C0 MdMiniComSelMain
#define fn_1_F0A8 MdMiniComSelInit

/* part 2 prototypes (for the unit header) */
void MdMiniPicSet(s16 picNo);
void MdMiniPicFadeOut(void);
void MdMiniPicUpdate(OMOBJ *obj);
void MdMiniPicCreate(OMOBJ *obj);
void MdMiniPicKill(OMOBJ *obj);
void fn_1_7F8C(s16 playerNo, s16 bank);
void MdMiniIconAOn(s16 playerNo, s16 bank);
void MdMiniIconAOff(s16 playerNo);
void MdMiniIconABankSet(s16 playerNo, s16 bank);
void fn_1_81FC(OMOBJ *obj);
void fn_1_8430(OMOBJ *obj);
void fn_1_84D4(void);
void MdMiniMarkPosSet(s16 memberNo, HuVecF *pos, float ofsX, float ofsY);
void MdMiniIconOpen(s16 no, HuVecF *pos, float ofsX, float ofsY);
void MdMiniIconClose(s16 no);
void MdMiniIconPush(s16 no);
void MdMiniIconUpdate(void);
void MdMiniIconCloseAll(void);
void MdMiniMarkerPosSet(s16 no, HuVecF *pos);
void MdMiniMarkerShow(int no, HuVecF *pos, s16 bank);
void MdMiniMarkerHide(int no);
void MdMiniMarkerUpdate(OMOBJ *obj);
void MdMiniMarkerObjInit(OMOBJ *obj);
void MdMiniMarkerObjKill(OMOBJ *obj);
s16 MdMiniCursorFind(s16 cur, s16 dir1, s16 dir2, s16 dir3, s16 (*link)[9], s16 num);
s16 MdMiniCursorDirFind(s16 cur, s16 (*link)[9], s16 dir, s16 num);
s16 MdMiniCursorMove(s16 padNo, s16 *cur, s16 (*link)[9], s16 num);
void MdMiniPanelAnimSet(s16 mdlNo, s16 animSlot, s16 animDataNo, s16 bank);
void MdMiniPanelAnimSetAll(s16 mdlNo, s16 animDataNo);
void fn_1_9E8C(s16 mdlNo, HuVecF *pos, float scale);
void MdMiniPanelSpinIn(s16 mdlNo, s16 time, s16 maxTime, HuVecF *pos, float scale);
void MdMiniPanelSpinOut(s16 mdlNo, s16 time, s16 maxTime);
void MdMiniPanelMove(s16 mdlNo, s16 time, s16 maxTime, HuVecF *end, float scaleEnd);
void MdMiniPanelFlip(s16 mdlNo, s16 animBase, s16 animNo, s16 time, s16 maxTime, s16 turnNum);
void MdMiniPanelRotReset(s16 mdlNo, float rotY, s16 time, s16 maxTime);
void MdMiniPanelStatSet(s16 stat);
s16 MdMiniPanelStatGet(void);
s16 MdMiniPanelTimeCheck(void);
void MdMiniPanelFuncStart(OMOBJ_FUNC func);
void MdMiniPanelInit(void);
void MdMiniPanelKill(void);
void MdMiniPlayerNumSelExec(OMOBJ *obj);
void MdMiniPlayerNumSelStart(OMOBJ *obj);
void MdMiniPlayerNumSelEnd(OMOBJ *obj);
void MdMiniPlayerNumOpenExec(OMOBJ *obj);
void MdMiniComModelOut(OMOBJ *obj);
void MdMiniCharModelSpin(s16 charNo);
void MdMiniCharModelRotReset(s16 charNo);
void MdMiniCharSelMain(OMOBJ *obj);
void MdMiniCharSelInit(OMOBJ *obj);
void MdMiniCharSelClose(OMOBJ *obj);
void MdMiniCharSelReset(OMOBJ *obj);
void MdMiniComSelMain(OMOBJ *obj);
void MdMiniComSelInit(OMOBJ *obj);

/* fn_1_765C */
void MdMiniPicSet(s16 picNo)
{
    OMOBJ *obj = lbl_1_bss_C;
    Hu3DAnimAnimSet(obj->mtnId[2], lbl_1_bss_764[(picNo * 2) + 3]);
    Hu3DAnimAnimSet(obj->mtnId[3], lbl_1_bss_764[(picNo * 2) + 4]);
    obj->work[0] = 1;
    obj->work[1] = 0;
}

/* fn_1_7700 */
void MdMiniPicFadeOut(void)
{
    OMOBJ *obj = lbl_1_bss_C;
    obj->work[0] = 2;
    obj->work[1] = 0;
    MdMiniDescFadeOutStart();
}

/* fn_1_7754 */
void MdMiniPicUpdate(OMOBJ *obj)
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
            tpLvl = MdMiniLerp(1.0f, 0.0f, obj->work[1], 30.0f);
            Hu3DModelTPLvlSet(obj->mdlId[0], tpLvl);
            if (++obj->work[1] > 30) {
                obj->work[0] = 0;
            }
            break;
        case 2:
            tpLvl = MdMiniLerp(0.0f, 1.0f, obj->work[1], 30.0f);
            Hu3DModelTPLvlSet(obj->mdlId[0], tpLvl);
            if (++obj->work[1] > 30) {
                obj->work[0] = 0;
            }
            break;
    }
    MdMiniDescUpdate(obj);
}

/* fn_1_7C4C */
void MdMiniPicCreate(OMOBJ *obj)
{
    s16 i;
    omSetStatBit(obj, 0x100);
    for (i = 0; i < 2; i++) {
        if (i == 0) {
            obj->mdlId[i] = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mdmini, 3), HU_MEMNUM_OVL, HEAP_MODEL));
        } else {
            obj->mdlId[i] = Hu3DModelLink(obj->mdlId[0]);
        }
        Hu3DModelPosSet(obj->mdlId[i], 0.0f, -100.0f, -850.0f - i);
        Hu3DModelRotSet(obj->mdlId[i], 0.0f, 0.0f, 0.0f);
        Hu3DModelAttrSet(obj->mdlId[i], HU3D_MOTATTR_PAUSE);
        Hu3DModelLayerSet(obj->mdlId[i], 0);
        obj->mtnId[i * 2] = Hu3DAnimCreate(lbl_1_bss_764[1], obj->mdlId[i], "dpic00");
        obj->mtnId[(i * 2) + 1] = Hu3DAnimCreate(lbl_1_bss_764[2], obj->mdlId[i], "dpic01");
    }
    MdMiniDescInit();
    obj->objFunc = MdMiniPicUpdate;
}

/* fn_1_7E90 */
void MdMiniPicKill(OMOBJ *obj)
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
        omDelObjEx(lbl_1_bss_4, obj);
    }
    obj = NULL;
}

/* fn_1_7F8C */
void fn_1_7F8C(s16 playerNo, s16 bank)
{
    lbl_1_bss_80[playerNo].x = 0.85f;
    lbl_1_bss_80[playerNo].y = 0.85f;
    MdMiniSprGrpAttrReset(lbl_1_bss_752[playerNo + 4], HUSPR_ATTR_DISPOFF);
    HuSprBankSet(lbl_1_bss_752[playerNo + 4], 0, bank);
}

/* fn_1_809C */
void MdMiniIconAOn(s16 playerNo, s16 bank)
{
    lbl_1_bss_80[playerNo].x = 0.85f;
    MdMiniSprGrpAttrReset(lbl_1_bss_752[playerNo + 4], HUSPR_ATTR_DISPOFF);
    HuSprBankSet(lbl_1_bss_752[playerNo + 4], 0, bank);
}

/* fn_1_8188 */
void MdMiniIconAOff(s16 playerNo)
{
    lbl_1_bss_80[playerNo].x = 0.0f;
}

/* fn_1_81B0 */
void MdMiniIconABankSet(s16 playerNo, s16 bank)
{
    HuSprBankSet(lbl_1_bss_752[playerNo + 4], 0, bank);
}

/* fn_1_81FC */
void fn_1_81FC(OMOBJ *obj)
{
    s16 i;
    MDMINI_PLAYER *player;
    HuVecF pos;
    HuVecF pos2D;
    for (i = 0, player = lbl_1_bss_7CC; i < 4; i++, player++) {
        Hu3DModelPosGet(lbl_1_bss_230[lbl_1_bss_7CC[i].charNo].mdlId, &pos);
        Hu3D3Dto2D(&pos, 1, &pos2D);
        HuSprGrpPosSet(lbl_1_bss_752[i + 4], pos2D.x - 18.0f, (s16)(pos2D.y - 23.0f));
        HuSprAttrReset(lbl_1_bss_752[i + 4], 0, 8);
        lbl_1_bss_80[i].y = MdMiniSmooth(lbl_1_bss_80[i].y, lbl_1_bss_80[i].x, 3.0f);
        HuSprGrpScaleSet(lbl_1_bss_752[i + 4], lbl_1_bss_80[i].y, lbl_1_bss_80[i].y);
    }
}

/* fn_1_8430 */
void fn_1_8430(OMOBJ *obj)
{
    s16 i;
    for (i = 0; i < 4; i++) {
        lbl_1_bss_80[i].x = 0.0f;
        lbl_1_bss_80[i].y = 0.0f;
        lbl_1_bss_80[i].z = 0.0f;
    }
    obj->objFunc = fn_1_81FC;
}

/* fn_1_84D4 */
void fn_1_84D4(void)
{
}

/* fn_1_84D8 */
void MdMiniMarkPosSet(s16 memberNo, HuVecF *pos, float ofsX, float ofsY)
{
    HuVecF pos2D = { 0.0f, 0.0f, 0.0f };
    if (pos) {
        Hu3D3Dto2D(pos, 1, &pos2D);
    }
    HuSprPosSet(lbl_1_bss_752[2], memberNo, pos2D.x + ofsX, pos2D.y + ofsY);
}

/* .data: after the strings of MdMiniPicCreate */
s16 lbl_1_data_86E[6] = { 0 };

/* fn_1_8570 */
void MdMiniIconOpen(s16 no, HuVecF *pos, float ofsX, float ofsY)
{
    MdMiniMarkPosSet(no, pos, ofsX, ofsY);
    HuSprScaleSet(lbl_1_bss_752[2], no, 2.0f, 2.0f);
    HuSprAttrReset(lbl_1_bss_752[2], no, HUSPR_ATTR_DISPOFF);
    lbl_1_bss_38[no] = 2.0f;
    lbl_1_data_86E[no] = 1;
}

/* fn_1_8694 */
void MdMiniIconClose(s16 no)
{
    HuSprAttrSet(lbl_1_bss_752[2], no, HUSPR_ATTR_DISPOFF);
    lbl_1_data_86E[no] = 0;
}

/* fn_1_86F0 */
void MdMiniIconPush(s16 no)
{
    lbl_1_bss_38[no] = 2.0f;
    if (lbl_1_data_86E[no] == 1) {
        HuAudFXPlay(0);
    }
}

/* fn_1_8764 */
void MdMiniIconUpdate(void)
{
    s16 i;
    for (i = 0; i < 6; i++) {
        lbl_1_bss_38[i] = MdMiniSmooth(lbl_1_bss_38[i], 1.0f, 5.0f);
        HuSprScaleSet(lbl_1_bss_752[2], i, lbl_1_bss_38[i], lbl_1_bss_38[i]);
    }
}

/* fn_1_8888 */
void MdMiniIconCloseAll(void)
{
    s16 i;
    for (i = 0; i < 6; i++) {
        MdMiniIconClose(i);
        lbl_1_data_86E[i] = 0;
    }
}

/* fn_1_8914 */
void MdMiniMarkerPosSet(s16 no, HuVecF *pos)
{
    lbl_1_bss_50[no].x = pos->x - 50.0f;
    lbl_1_bss_50[no].y = 50.0f + pos->y;
    lbl_1_bss_50[no].z = 50.0f + pos->z;
}

/* fn_1_899C */
/* Show and Hide take an int member number: retail extends it to s16 for the model calls only */
void MdMiniMarkerShow(int no, HuVecF *pos, s16 bank)
{
    OMOBJ *obj = lbl_1_bss_1C[0];
    Hu3DModelPosSet(obj->mdlId[(s16)no], pos->x, pos->y, pos->z);
    Hu3DModelRotSet(obj->mdlId[(s16)no], 0.0f, 0.0f, 180.0f);
    Hu3DModelScaleSet(obj->mdlId[(s16)no], 1.0f, 1.0f, 1.0f);
    MdMiniMarkerPosSet((s16)no, pos);
    Hu3DModelAttrReset(obj->mdlId[(s16)no], HU3D_ATTR_DISPOFF);
    HuSprScaleSet(lbl_1_bss_752[3], no, 0.8f, 0.8f);
    HuSprAttrReset(lbl_1_bss_752[3], no, HUSPR_ATTR_DISPOFF);
    HuSprBankSet(lbl_1_bss_752[3], no, bank);
}

/* fn_1_8B70 */
void MdMiniMarkerHide(int no)
{
    OMOBJ *obj = lbl_1_bss_1C[0];
    Hu3DModelAttrSet(obj->mdlId[(s16)no], HU3D_ATTR_DISPOFF);
    HuSprScaleSet(lbl_1_bss_752[3], no, 0.8f, 0.8f);
    HuSprAttrSet(lbl_1_bss_752[3], no, HUSPR_ATTR_DISPOFF);
}

/* fn_1_8C08 */
void MdMiniMarkerUpdate(OMOBJ *obj)
{
    HuVecF pos;
    HuVecF pos2D;
    s16 i;
    for (i = 0; i < 4; i++) {
        Hu3DModelPosGet(obj->mdlId[i], &pos);
        MdMiniSmoothV(&pos, &lbl_1_bss_50[i], 3.0f);
        Hu3DModelPosSetV(obj->mdlId[i], &pos);
        Hu3D3Dto2D(&pos, 1, &pos2D);
        HuSprPosSet(lbl_1_bss_752[3], (s16)i, pos2D.x, pos2D.y);
        HuSprScaleSet(lbl_1_bss_752[3], (s16)i, 0.8f, 0.8f);
        Hu3DModelRotGet(obj->mdlId[i], &pos);
        pos.z = MdMiniSmooth(pos.z, 0.0f, 3.0f);
        Hu3DModelRotSetV(obj->mdlId[i], &pos);
        Hu3DModelScaleGet(obj->mdlId[i], &pos);
        pos.x = pos.y = pos.z = MdMiniSmooth(pos.x, 0.4f, 3.0f);
        Hu3DModelScaleSetV(obj->mdlId[i], &pos);
    }
    MdMiniIconUpdate();
}

/* fn_1_90C8 */
void MdMiniMarkerObjInit(OMOBJ *obj)
{
    s16 i;
    omSetStatBit(obj, OM_STAT_MODELPAUSE);
    for (i = 0; i < 4; i++) {
        if (i == 0) {
            obj->mdlId[i] = Hu3DModelCreateData(DATANUM(DATA_mdmini, 0x14));
            obj->mtnId[i] = Hu3DMotionIDGet(obj->mdlId[0]);
        } else {
            obj->mdlId[i] = Hu3DModelLink(obj->mdlId[0]);
        }
        Hu3DModelLayerSet(obj->mdlId[i], 1);
        Hu3DMotionShiftSet(obj->mdlId[i], obj->mtnId[0], 0.0f, 0.0f, HU3D_MOTATTR_LOOP);
        MdMiniMarkerHide(i);
    }
    MdMiniIconCloseAll();
    obj->objFunc = MdMiniMarkerUpdate;
}

/* fn_1_92C0 */
void MdMiniMarkerObjKill(OMOBJ *obj)
{
    s16 i;
    if (obj) {
        Hu3DMotionKill(obj->mtnId[0]);
        for (i = 3; i >= 0; i--) {
            Hu3DModelKill(obj->mdlId[i]);
        }
        omDelObjEx(lbl_1_bss_4, obj);
    }
    obj = NULL;
}

/* fn_1_9348 */
s16 MdMiniCursorFind(s16 cur, s16 dir1, s16 dir2, s16 dir3, s16 (*link)[9], s16 num)
{
    s16 next;
    s16 i;
    if (dir1 == -1) {
        return -1;
    }
    next = link[cur][dir1];
    if (next == -1) {
        next = MdMiniCursorFind(cur, dir2, dir3, -1, link, num);
    }
    for (i = 0; i < num; i++) {
        if (cur != i && link[i][8] != -1 && next == i) {
            next = MdMiniCursorFind(next, dir1, dir2, dir3, link, num);
            if (next == -1) {
                next = MdMiniCursorFind(cur, dir2, dir3, -1, link, num);
            }
        }
    }
    return next;
}

/* fn_1_9730 */
s16 MdMiniCursorDirFind(s16 cur, s16 (*link)[9], s16 dir, s16 num)
{
    s16 dirTbl[12][3] = {
        { 2, 1, 3 }, { 6, 7, 5 }, { 0, 7, 1 }, { 4, 5, 3 },
        { 1, 2, 0 }, { 3, 2, 4 }, { 7, 6, 0 }, { 5, 6, 4 },
        { 1, 0, 2 }, { 7, 0, 6 }, { 3, 4, 2 }, { 5, 4, 6 }
    };
    return MdMiniCursorFind(cur, dirTbl[dir][0], dirTbl[dir][1], dirTbl[dir][2], link, num);
}

/* fn_1_97D8 */
#define MDMINI_ABS(x) (((x) < 0.0f) ? -(x) : (x))
s16 MdMiniCursorMove(s16 padNo, s16 *cur, s16 (*link)[9], s16 num)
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
    if (MDMINI_ABS(stick.x) < 0.25f && MDMINI_ABS(stick.y) < 0.25f) {
        return FALSE;
    }
    stick.z = sqrtf((stick.x * stick.x) + (stick.y * stick.y));
    stick.x /= stick.z;
    stick.y /= stick.z;
    if (MDMINI_ABS(stick.y) < 0.25f) {
        if (stick.x > 0.0f) {
            dir = 0;
        } else {
            dir = 1;
        }
    } else if (MDMINI_ABS(stick.x) < 0.25f) {
        if (stick.y > 0.0f) {
            dir = 2;
        } else {
            dir = 3;
        }
    } else {
        if (!padNo) {
        }
        if (MDMINI_ABS(stick.x) > MDMINI_ABS(stick.y)) {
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
    next = MdMiniCursorDirFind(*cur, link, dir, num);
    if (next != -1) {
        link[*cur][8] = -1;
        *cur = next;
        link[*cur][8] = 1;
        HuAudFXPlay(0);
        return TRUE;
    }
    return FALSE;
}

/* fn_1_9D58 */
void MdMiniPanelAnimSet(s16 mdlNo, s16 animSlot, s16 animDataNo, s16 bank)
{
    MDMINI_MODEL *panel = &lbl_1_bss_230[mdlNo];
    Hu3DAnimAnimSet(panel->animId[animSlot], lbl_1_bss_6C8[animDataNo]);
    if (bank != -1) {
        Hu3DAnimBankSet(panel->animId[animSlot], bank);
    }
}

/* fn_1_9E00 */
void MdMiniPanelAnimSetAll(s16 mdlNo, s16 animDataNo)
{
    s16 i;
    for (i = 0; i < 4; i++) {
        MdMiniPanelAnimSet(mdlNo, i, animDataNo, -1);
    }
}

/* fn_1_9E8C */
void fn_1_9E8C(s16 mdlNo, HuVecF *pos, float scale)
{
    MDMINI_MODEL *panel = &lbl_1_bss_230[mdlNo];
    Hu3DModelPosSet(panel->mdlId, pos->x, pos->y, pos->z);
    Hu3DModelScaleSet(panel->mdlId, scale, scale, 1.0f);
    Hu3DModelAttrReset(panel->mdlId, HU3D_ATTR_DISPOFF);
}

/* fn_1_9F24 */
void MdMiniPanelSpinIn(s16 mdlNo, s16 time, s16 maxTime, HuVecF *pos, float scale)
{
    MDMINI_MODEL *panel = &lbl_1_bss_230[mdlNo];
    float value;
    if (time == 0) {
        if (lbl_1_bss_34 == 0) {
            HuAudFXPlay(52);
            lbl_1_bss_34 = 1;
        }
        Hu3DModelPosSet(panel->mdlId, pos->x, pos->y, pos->z);
        Hu3DModelRotSet(panel->mdlId, 0.0f, 0.0f, 0.0f);
        Hu3DModelScaleSet(panel->mdlId, 0.0f, 0.0f, 0.0f);
        Hu3DModelAttrReset(panel->mdlId, HU3D_ATTR_DISPOFF);
    } else {
        lbl_1_bss_34 = 0;
    }
    value = MdMiniLerp(-540.0f, 0.0f, time, maxTime);
    Hu3DModelRotSet(panel->mdlId, 0.0f, value, 0.0f);
    value = MdMiniLerp(0.0f, scale, time, maxTime);
    Hu3DModelScaleSet(panel->mdlId, value, value, 1.0f);
}

/* fn_1_A330 */
void MdMiniPanelSpinOut(s16 mdlNo, s16 time, s16 maxTime)
{
    MDMINI_MODEL *panel = &lbl_1_bss_230[mdlNo];
    float value;
    if (time == 0) {
        if (lbl_1_bss_34 == 0) {
            HuAudFXPlay(53);
            lbl_1_bss_34 = 1;
        }
        Hu3DModelPosGet(panel->mdlId, &panel->pos);
        Hu3DModelRotGet(panel->mdlId, &panel->rot);
        Hu3DModelScaleGet(panel->mdlId, &panel->scale);
    } else {
        lbl_1_bss_34 = 0;
    }
    value = MdMiniLerp(panel->rot.y, panel->rot.y - 540.0f, time, maxTime);
    Hu3DModelRotSet(panel->mdlId, 0.0f, value, 0.0f);
    value = MdMiniLerp(panel->scale.x, 0.0f, time, maxTime);
    Hu3DModelScaleSet(panel->mdlId, value, value, 1.0f);
    if (time <= maxTime) {
        Hu3DModelAttrReset(panel->mdlId, HU3D_ATTR_DISPOFF);
    }
}

/* fn_1_A700 */
void MdMiniPanelMove(s16 mdlNo, s16 time, s16 maxTime, HuVecF *end, float scaleEnd)
{
    MDMINI_MODEL *panel = &lbl_1_bss_230[mdlNo];
    HuVecF newPos;
    float value;
    if (time == 0) {
        Hu3DModelPosGet(panel->mdlId, &panel->pos);
        Hu3DModelRotGet(panel->mdlId, &panel->rot);
        Hu3DModelScaleGet(panel->mdlId, &panel->scale);
    }
    newPos.x = MdMiniLerp(panel->pos.x, end->x, time, maxTime);
    newPos.y = MdMiniLerp(panel->pos.y, end->y, time, maxTime);
    newPos.z = MdMiniLerp(panel->pos.z, end->z, time, maxTime);
    Hu3DModelPosSet(panel->mdlId, newPos.x, newPos.y, newPos.z);
    value = MdMiniLerp(panel->scale.x, scaleEnd, time, maxTime);
    Hu3DModelScaleSet(panel->mdlId, value, value, 1.0f);
}

/* fn_1_ACF0 */
void MdMiniPanelFlip(s16 mdlNo, s16 animBase, s16 animNo, s16 time, s16 maxTime, s16 turnNum)
{
    MDMINI_MODEL *panel = &lbl_1_bss_230[mdlNo];
    HuVecF rot;
    if (time == 0 || time >= maxTime) {
        Hu3DModelRotSet(panel->mdlId, 0.0f, 0.0f, 0.0f);
    }
    if (time >= maxTime) {
        MdMiniPanelAnimSetAll(mdlNo, animNo + animBase);
        return;
    }
    Hu3DModelRotGet(panel->mdlId, &rot);
    rot.y = MdMiniLerp(0.0f, 180.0f * turnNum, time, maxTime);
    if (MDMINI_ABS(rot.y) >= 90.0f) {
        MdMiniPanelAnimSetAll(mdlNo, animNo + animBase);
    }
    Hu3DModelRotSetV(panel->mdlId, &rot);
}

/* fn_1_B078 */
void MdMiniPanelRotReset(s16 mdlNo, float rotY, s16 time, s16 maxTime)
{
    MDMINI_MODEL *panel = &lbl_1_bss_230[mdlNo];
    float value;
    if (time == 0) {
        Hu3DModelRotGet(panel->mdlId, &panel->rot);
        if (panel->rot.y - rotY > 180.0f) {
            panel->rot.y -= 360.0f;
        } else if (panel->rot.y - rotY < -180.0f) {
            panel->rot.y += 360.0f;
        }
    }
    value = MdMiniLerp(panel->rot.y, 0.0f, time, maxTime);
    Hu3DModelRotSet(panel->mdlId, 0.0f, value, 0.0f);
}

/* fn_1_B2E0 */
void MdMiniPanelStatSet(s16 stat)
{
    lbl_1_bss_24->mtnId[0] = stat;
}

/* fn_1_B2F8 */
s16 MdMiniPanelStatGet(void)
{
    return lbl_1_bss_24->mtnId[0];
}

/* fn_1_B310 */
s16 MdMiniPanelTimeCheck(void)
{
    OMOBJ *obj = lbl_1_bss_24;
    if (obj->work[0] >= 10) {
        return TRUE;
    } else {
        return FALSE;
    }
}

/* fn_1_B348 */
void MdMiniPanelFuncStart(OMOBJ_FUNC func)
{
    OMOBJ *obj = lbl_1_bss_24;
    MdMiniPanelStatSet(0);
    obj->work[0] = 0;
    obj->work[1] = 0;
    obj->work[2] = 0;
    obj->work[3] = 0;
    obj->objFunc = func;
    while (lbl_1_bss_24->mtnId[0] == 0) {
        HuPrcVSleep();
    }
}

/* fn_1_B3E0 */
void MdMiniPanelInit(void)
{
    char *texName[4] = { "ys77120", "ys77121", "ys77060", "ys77061" };
    s16 i;
    s16 j;
    for (i = 0; i < 21; i++) {
        lbl_1_bss_6C8[i] = HuSprAnimDataRead(lbl_1_data_474[i]);
    }
    for (i = 0; i < 21; i++) {
        memset(&lbl_1_bss_230[i], 0, sizeof(MDMINI_MODEL));
        if (i == 0) {
            lbl_1_bss_230[i].mdlId = Hu3DModelCreateData(DATANUM(DATA_mdmini, 0x19));
        } else {
            lbl_1_bss_230[i].mdlId = Hu3DModelLink(lbl_1_bss_230[0].mdlId);
        }
        for (j = 0; j < 4; j++) {
            lbl_1_bss_230[i].animId[j] = Hu3DAnimCreate(lbl_1_bss_6C8[0], lbl_1_bss_230[i].mdlId, texName[j]);
        }
        Hu3DModelLayerSet(lbl_1_bss_230[i].mdlId, 1);
        Hu3DModelAttrSet(lbl_1_bss_230[i].mdlId, HU3D_ATTR_DISPOFF);
    }
    lbl_1_bss_24 = omAddObjEx(lbl_1_bss_4, 0x1000, 16, 16, -1, NULL);
}

/* fn_1_B610 */
void MdMiniPanelKill(void)
{
    s16 i;
    s16 j;
    if (lbl_1_bss_24) {
        MdMiniPanelStatSet(-1);
        for (i = 20; i >= 0; i--) {
            for (j = 0; j < 4; j++) {
                Hu3DAnimKill(lbl_1_bss_230[i].animId[j]);
            }
            Hu3DModelKill(lbl_1_bss_230[i].mdlId);
        }
    }
    lbl_1_bss_24 = NULL;
}

/* fn_1_B6EC */
void MdMiniPlayerNumSelExec(OMOBJ *obj)
{
    s16 numMin = 1;
    s16 num = 0;
    s16 i;
    for (i = 0; i < 4; i++) {
        if (HuPadStatGet(i) == 0) {
            num++;
        }
    }
    if (num < numMin) {
        num = numMin;
    }
    if (num >= lbl_1_bss_804.playerNum) {
        if (obj->work[0]++ > 10) {
            if (HuPadDStkRep[0] & PAD_BUTTON_LEFT) {
                lbl_1_bss_804.playerNum--;
                if (lbl_1_bss_804.playerNum < numMin) {
                    lbl_1_bss_804.playerNum = num;
                }
                obj->work[0] = 0;
                obj->work[1] = 0;
                MdMiniIconPush(4);
            } else if (HuPadDStkRep[0] & PAD_BUTTON_RIGHT) {
                lbl_1_bss_804.playerNum++;
                if (lbl_1_bss_804.playerNum >= num + 1) {
                    lbl_1_bss_804.playerNum = numMin;
                }
                obj->work[0] = 0;
                obj->work[1] = 1;
                MdMiniIconPush(5);
            }
            if (num == numMin) {
                obj->work[0] = 12;
                if (obj->work[3] == 1) {
                    obj->work[3] = 0;
                    MdMiniIconClose(4);
                    MdMiniIconClose(5);
                }
            } else if (obj->work[3] == 0) {
                obj->work[3] = 1;
                MdMiniIconOpen(4, lbl_1_data_4C8, -180.0f, 0.0f);
                MdMiniIconOpen(5, lbl_1_data_4C8, 180.0f, 0.0f);
            }
        }
    } else {
        lbl_1_bss_804.playerNum = num;
        obj->work[0] = 0;
        obj->work[1] = 0;
    }
    if (obj->work[0] <= 10) {
        for (i = 0; i < 4; i++) {
            if (obj->work[1] != 0) {
                if (i < lbl_1_bss_804.playerNum) {
                    MdMiniPanelFlip(i + 17, 0, 19, obj->work[0], 10, 1);
                } else {
                    MdMiniPanelFlip(i + 17, 0, 18, obj->work[0], 10, 1);
                }
            } else {
                if (i < lbl_1_bss_804.playerNum) {
                    MdMiniPanelFlip(i + 17, 0, 19, obj->work[0], 10, -1);
                } else {
                    MdMiniPanelFlip(i + 17, 0, 18, obj->work[0], 10, -1);
                }
            }
        }
    }
}

/* fn_1_C6A8 */
void MdMiniPlayerNumSelStart(OMOBJ *obj)
{
    obj->work[0] = 10;
    obj->objFunc = MdMiniPlayerNumSelExec;
    lbl_1_bss_24->mtnId[0] = 1;
}

/* fn_1_C6D8 */
void MdMiniPlayerNumSelEnd(OMOBJ *obj)
{
    MdMiniIconClose(4);
    MdMiniIconClose(5);
    obj->objFunc = NULL;
    lbl_1_bss_24->mtnId[0] = 1;
}

/* fn_1_C770 */
void MdMiniPlayerNumOpenExec(OMOBJ *obj)
{
    s16 numMin = 1;
    s16 i;
    for (i = 0; i < 4; i++) {
        MdMiniPanelSpinIn(i + 17, obj->work[0], 10, &lbl_1_data_4C8[i + 33], 1.25f);
    }
    if (obj->work[0] == 0) {
        for (i = 0, lbl_1_bss_804.playerNum = 0; i < 4; i++) {
            if (HuPadStatGet(i) == 0) {
                lbl_1_bss_804.playerNum++;
            }
        }
        if (lbl_1_bss_804.playerNum < numMin) {
            lbl_1_bss_804.playerNum = numMin;
        }
        for (i = 0; i < 4; i++) {
            if (i < lbl_1_bss_804.playerNum) {
                MdMiniPanelAnimSetAll(i + 17, 19);
            } else {
                MdMiniPanelAnimSetAll(i + 17, 18);
            }
        }
    }
    for (i = 0; i < 4; i++) {
        MdMiniPanelSpinIn(i + 17, obj->work[0], 10, &lbl_1_data_4C8[i + 33], 1.25f);
    }
    if (obj->work[0]++ > 10) {
        obj->objFunc = NULL;
        lbl_1_bss_24->mtnId[0] = 1;
    }
}

/* fn_1_D09C */
void MdMiniComModelOut(OMOBJ *obj)
{
    s16 i;
    s16 time;
    MDMINI_MODEL *charP;
    float value;

    for (i = 0; i < 4; i++) {
        time = obj->work[0];
        charP = &lbl_1_bss_230[(s16)(i + 17)];
        if (time == 0) {
            if (lbl_1_bss_34 == 0) {
                HuAudFXPlay(53);
                lbl_1_bss_34 = 1;
            }
            Hu3DModelPosGet(charP->mdlId, &charP->pos);
            Hu3DModelRotGet(charP->mdlId, &charP->rot);
            Hu3DModelScaleGet(charP->mdlId, &charP->scale);
        } else {
            lbl_1_bss_34 = 0;
        }
        value = MdMiniLerp(charP->rot.y, charP->rot.y - 540.0f, time, 10.0f);
        Hu3DModelRotSet(charP->mdlId, 0.0f, value, 0.0f);
        value = MdMiniLerp(charP->scale.x, 0.0f, time, 10.0f);
        Hu3DModelScaleSet(charP->mdlId, value, value, 1.0f);
        if (time <= 10) {
            Hu3DModelAttrReset(charP->mdlId, 1);
        }
    }
    if (obj->work[0]++ > 10) {
        obj->objFunc = NULL;
        lbl_1_bss_24->mtnId[0] = 1;
    }
}

/* fn_1_D450 */
void MdMiniCharModelSpin(s16 charNo)
{
    MDMINI_MODEL *charP = &lbl_1_bss_230[charNo];
    HuVecF rot;

    Hu3DModelRotGet(charP->mdlId, &rot);
    rot.y += 6.0f;
    if (rot.y > 360.0f) {
        rot.y -= 360.0f;
    }
    Hu3DModelRotSetV(charP->mdlId, &rot);
}

/* fn_1_D4EC */
void MdMiniCharModelRotReset(s16 charNo)
{
    MDMINI_MODEL *charP = &lbl_1_bss_230[charNo];

    Hu3DModelRotSet(charP->mdlId, 0.0f, 0.0f, 0.0f);
}

MDMINI_CHARSLOT lbl_1_data_89A[11] = {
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

/* fn_1_D554 */
void MdMiniCharSelMain(OMOBJ *obj)
{
    s16 i;
    s16 j;
    MDMINI_PLAYER *player;

    for (i = 0, player = lbl_1_bss_7CC; i < 4; i++, player++) {
        if (player->com != 0) {
            continue;
        }
        if (player->state == 0) {
            if (obj->work[i]++ > 10) {
                if (MdMiniCursorMove(player->padNo, &player->charNo, (s16 (*)[9])lbl_1_data_89A, 11) != 0) {
                    MdMiniMarkerPosSet(i, &lbl_1_data_4C8[player->charNo + 14]);
                    obj->work[i] = 0;
                } else if (HuPadBtnDown[player->padNo] & PAD_BUTTON_A) {
                    if (lbl_1_bss_28 == 0 && player->charNo == 10) {
                        HuAudFXPlay(4);
                    } else {
                        CharFXPlay(player->charNo, 0x24B);
                        player->state = 1;
                        MdMiniMarkerHide(i);
                        MdMiniIconAOn(i, player->padNo);
                        MdMiniPanelAnimSet((s16)player->charNo, 0, (s16)player->charNo, 1);
                        MdMiniPanelAnimSet((s16)player->charNo, 2, (s16)player->charNo, 1);
                        fn_1_25BF4(i, &lbl_1_data_4C8[player->charNo + 14], player->padNo);
                    }
                }
            }
        } else if (HuPadBtnDown[player->padNo] & PAD_BUTTON_B) {
            player->state = 0;
            MdMiniMarkerShow(i, &lbl_1_data_4C8[player->charNo + 14], player->padNo);
            MdMiniIconAOff(i);
            MdMiniPanelAnimSet((s16)player->charNo, 0, (s16)player->charNo, 0);
            MdMiniPanelAnimSet((s16)player->charNo, 2, (s16)player->charNo, 0);
        }
    }
    for (i = 0; i < 11; i++) {
        for (j = 0, player = lbl_1_bss_7CC; j < 4; j++, player++) {
            if (player->com == 0 && player->charNo == i && player->state == 0) {
                break;
            }
        }
        if (j == 4) {
            MdMiniCharModelRotReset(i);
        } else {
            MdMiniCharModelSpin(i);
        }
    }
}

/* fn_1_DD00 */
void MdMiniCharSelInit(OMOBJ *obj)
{
    s16 i;
    MDMINI_PLAYER *player;

    for (i = 0, player = lbl_1_bss_7CC; i < 4; i++, player++) {
        if (player->com == 0 && player->state == 0) {
            lbl_1_data_89A[player->charNo].owner = 1;
            MdMiniMarkerShow(i, &lbl_1_data_4C8[player->charNo + 14], player->padNo);
        }
    }
    obj->work[0] = 10;
    obj->objFunc = MdMiniCharSelMain;
    lbl_1_bss_24->mtnId[0] = 1;
}

/* fn_1_DF64 */
void MdMiniCharSelClose(OMOBJ *obj)
{
    s16 i;
    MDMINI_PLAYER *player;

    for (i = 0, player = lbl_1_bss_7CC; i < 4; i++, player++) {
        if (player->com == 0 && player->state == 0) {
            MdMiniMarkerHide(i);
        }
    }
    for (i = 0; i < 11; i++) {
        MdMiniCharModelRotReset(i);
    }
    obj->objFunc = NULL;
    lbl_1_bss_24->mtnId[0] = 1;
}

/* fn_1_E0B0 */
void MdMiniCharSelReset(OMOBJ *obj)
{
    MDMINI_PLAYER *player = lbl_1_bss_7CC;

    player->state = 0;
    MdMiniIconAOff(0);
    MdMiniPanelAnimSet((s16)player->charNo, 0, (s16)player->charNo, 0);
    MdMiniPanelAnimSet((s16)player->charNo, 2, (s16)player->charNo, 0);
    obj->objFunc = NULL;
    lbl_1_bss_24->mtnId[0] = 1;
}

/* fn_1_E1C0 */
void MdMiniComSelMain(OMOBJ *obj)
{
    s16 i;
    s16 j;
    MDMINI_PLAYER *player;
    HuVecF pos;

    for (i = 0, player = lbl_1_bss_7CC; i < 4; i++, player++) {
        if (player->com != 1) {
            continue;
        }
        if (player->state == 2) {
            continue;
        }
        if (player->state == 0) {
            if (obj->work[0]++ > 10) {
                if (MdMiniCursorMove(0, &player->charNo, (s16 (*)[9])lbl_1_data_89A, 11) != 0) {
                    MdMiniMarkerPosSet(i, &lbl_1_data_4C8[player->charNo + 14]);
                    obj->work[0] = 0;
                } else if (HuPadBtnDown[0] & PAD_BUTTON_A) {
                    if (lbl_1_bss_28 == 0 && player->charNo == 10) {
                        HuAudFXPlay(4);
                    } else {
                        CharFXPlay(player->charNo, 0x24B);
                        player->state = 1;
                        player->comDif = 1;
                        MdMiniMarkerHide(i);
                        MdMiniIconAOn(i, player->comDif + 5);
                        MdMiniPanelAnimSet((s16)player->charNo, 0, (s16)player->charNo, 1);
                        MdMiniPanelAnimSet((s16)player->charNo, 2, (s16)player->charNo, 1);
                        Hu3DModelPosGet(lbl_1_bss_230[player->charNo].mdlId, &pos);
                        MdMiniIconOpen(4, &pos, -40.0f, -45.0f);
                        MdMiniIconOpen(5, &pos, 40.0f, -45.0f);
                        fn_1_25BF4(i, &lbl_1_data_4C8[player->charNo + 14], 4);
                    }
                } else if (HuPadBtnDown[0] & PAD_BUTTON_B) {
                    HuAudFXPlay(3);
                    lbl_1_data_89A[player->charNo].owner = -1;
                    MdMiniMarkerHide(i);
                    for (j = 3; j >= 0; j--) {
                        if (lbl_1_bss_7CC[j].com == 1 && lbl_1_bss_7CC[j].state == 2) {
                            lbl_1_bss_7CC[j].state = 0;
                            lbl_1_data_89A[lbl_1_bss_7CC[j].charNo].owner = -1;
                            MdMiniIconAOff(j);
                            MdMiniPanelAnimSet((s16)lbl_1_bss_7CC[j].charNo, 0, (s16)lbl_1_bss_7CC[j].charNo, 0);
                            MdMiniPanelAnimSet((s16)lbl_1_bss_7CC[j].charNo, 2, (s16)lbl_1_bss_7CC[j].charNo, 0);
                            break;
                        }
                    }
                    if (j != -1) {
                        obj->objFunc = MdMiniComSelInit;
                    } else {
                        obj->objFunc = NULL;
                    }
                }
            }
        } else if (player->state == 1) {
            if (obj->work[0]++ > 10) {
                if (HuPadDStkRep[0] & PAD_BUTTON_LEFT) {
                    player->comDif--;
                    if (lbl_1_bss_2A == 0) {
                        if (player->comDif < 0) {
                            player->comDif += 3;
                        }
                    } else if (player->comDif < 0) {
                        player->comDif += 4;
                    }
                    obj->work[0] = 0;
                    MdMiniIconPush(4);
                } else if (HuPadDStkRep[0] & PAD_BUTTON_RIGHT) {
                    player->comDif++;
                    if (lbl_1_bss_2A == 0) {
                        if (player->comDif > 2) {
                            player->comDif -= 3;
                        }
                    } else if (player->comDif > 3) {
                        player->comDif -= 4;
                    }
                    obj->work[0] = 0;
                    MdMiniIconPush(5);
                } else if (HuPadBtnDown[0] & PAD_BUTTON_A) {
                    HuAudFXPlay(1);
                    player->state = 2;
                    MdMiniIconClose(4);
                    MdMiniIconClose(5);
                    for (j = 0; j < 4; j++) {
                        if (lbl_1_bss_7CC[j].com == 1 && lbl_1_bss_7CC[j].state == 0) {
                            break;
                        }
                    }
                    if (j != 4) {
                        obj->objFunc = MdMiniComSelInit;
                    } else {
                        obj->objFunc = NULL;
                    }
                } else if (HuPadBtnDown[0] & PAD_BUTTON_B) {
                    HuAudFXPlay(3);
                    player->state = 0;
                    MdMiniIconClose(4);
                    MdMiniIconClose(5);
                    MdMiniPanelAnimSet((s16)player->charNo, 0, (s16)player->charNo, 0);
                    MdMiniPanelAnimSet((s16)player->charNo, 2, (s16)player->charNo, 0);
                    MdMiniMarkerShow(i, &lbl_1_data_4C8[player->charNo + 14], 4);
                    MdMiniIconAOff(i);
                }
            }
            MdMiniIconABankSet(i, player->comDif + 5);
        }
        break;
    }
    for (i = 0; i < 11; i++) {
        if (player->charNo == i && player->state == 0) {
            MdMiniCharModelSpin(i);
        } else {
            MdMiniCharModelRotReset(i);
        }
    }
}

/* fn_1_F0A8 */
void MdMiniComSelInit(OMOBJ *obj)
{
    s16 i;
    s16 j;
    MDMINI_PLAYER *player;
    HuVecF pos;

    for (i = 0, player = lbl_1_bss_7CC; i < 4; i++, player++) {
        if (player->com != 1) {
            continue;
        }
        if (player->state == 0) {
            for (j = 0; j < 11; j++) {
                if (lbl_1_data_89A[j].owner == -1) {
                    player->charNo = j;
                    lbl_1_data_89A[j].owner = 1;
                    break;
                }
            }
            MdMiniMarkerShow(i, &lbl_1_data_4C8[player->charNo + 14], 4);
            break;
        }
        if (player->state == 1) {
            Hu3DModelPosGet(lbl_1_bss_230[player->charNo].mdlId, &pos);
            MdMiniIconOpen(4, &pos, -40.0f, -45.0f);
            MdMiniIconOpen(5, &pos, 40.0f, -45.0f);
            break;
        }
    }
    obj->work[0] = 10;
    obj->objFunc = MdMiniComSelMain;
    lbl_1_bss_24->mtnId[0] = 1;
}

/* @@PART3@@ */
/* not in REL/mdminidll.h yet: fn_1_68F0 (part 1), fn_1_259FC (effect.c) */
void fn_1_68F0(void);
void fn_1_259FC(HuVecF *pos);

void fn_1_F52C(OMOBJ *obj)
{
    s16 i;
    MDMINI_PLAYER *player;

    for (i = 0, player = lbl_1_bss_7CC; i < 4; i++, player++) {
        if (player->com != 1) {
            continue;
        }
        if (player->state == 0) {
            lbl_1_data_89A[player->charNo].owner = -1;
            fn_1_8B70(i);
            break;
        }
        if (player->state == 1) {
            fn_1_8694(4);
            fn_1_8694(5);
            break;
        }
    }
    for (i = 0; i < 11; i++) {
        fn_1_D4EC(i);
    }
    obj->objFunc = NULL;
    lbl_1_bss_24->mtnId[0] = 1;
}

void fn_1_F6F8(OMOBJ *obj)
{
    s16 i;
    s16 j;
    s16 time;
    MDMINI_PLAYER *player;
    MDMINI_MODEL *charP;
    float value;

    if (obj->work[0] == 0) {
        for (i = 0; i < 11; i++) {
            fn_1_9E00(i, i);
            fn_1_9D58(i, 1, i, 2);
            fn_1_9D58(i, 3, i, 2);
            lbl_1_data_89A[i].owner = -1;
        }
        if (lbl_1_bss_28 == 0) {
            fn_1_9E00(10, 11);
        }
        for (j = 0, player = lbl_1_bss_7CC; j < 4; j++, player++) {
            player->state = 0;
            player->unk2 = 0;
            player->comDif = 0;
            player->charNo = j;
            player->padNo = j;
        }
    }
    for (i = 0; i < 11; i++) {
        time = obj->work[0];
        charP = &lbl_1_bss_230[i];
        if (time == 0) {
            if (lbl_1_bss_34 == 0) {
                HuAudFXPlay(52);
                lbl_1_bss_34 = 1;
            }
            Hu3DModelPosSet(charP->mdlId, lbl_1_data_4C8[i + 14].x, lbl_1_data_4C8[i + 14].y, lbl_1_data_4C8[i + 14].z);
            Hu3DModelRotSet(charP->mdlId, 0.0f, 0.0f, 0.0f);
            Hu3DModelScaleSet(charP->mdlId, 0.0f, 0.0f, 0.0f);
            Hu3DModelAttrReset(charP->mdlId, 1);
        } else {
            lbl_1_bss_34 = 0;
        }
        value = fn_1_156C(-540.0f, 0.0f, time, 10.0f);
        Hu3DModelRotSet(charP->mdlId, 0.0f, value, 0.0f);
        value = fn_1_156C(0.0f, 1.25f, time, 10.0f);
        Hu3DModelScaleSet(charP->mdlId, value, value, 1.0f);
    }
    if (obj->work[0]++ > 10) {
        obj->objFunc = NULL;
        lbl_1_bss_24->mtnId[0] = 1;
    }
}

void fn_1_FCC0(OMOBJ *obj)
{
    s16 i;
    s16 j;
    for (i = 0; i < 11; i++) {
        for (j = 0; j < 4; j++) {
            if (i == lbl_1_bss_7CC[j].charNo) {
                break;
            }
        }
        if (j == 4) {
            fn_1_A330(i, obj->work[0], 10);
        }
    }
    if (obj->work[0] >= 10) {
        for (i = 0; i < 4; i++) {
            fn_1_A700((s16)lbl_1_bss_7CC[i].charNo, obj->work[0] - 10, 10, &lbl_1_data_4C8[i + 25], 1.25f);
        }
    }
    if (obj->work[0]++ > 20) {
        obj->objFunc = NULL;
        lbl_1_bss_24->mtnId[0] = 1;
    }
}

void fn_1_105DC(OMOBJ *obj)
{
    s16 i;
    MDMINI_PLAYER *player;
    if (obj->work[0] == 0) {
        for (i = 0; i < 4; i++) {
            lbl_1_bss_80[i].x = 0.0f;
        }
    }
    for (i = 0, player = lbl_1_bss_7CC; i < 4; i++, player++) {
        fn_1_A330((s16)player->charNo, obj->work[0], 10);
    }
    if (obj->work[0]++ > 10) {
        obj->objFunc = NULL;
        lbl_1_bss_24->mtnId[0] = 1;
    }
}

void fn_1_109D4(OMOBJ *obj)
{
    s16 i;
    if (obj->work[0] == 0) {
        for (i = 0; i < 4; i++) {
            lbl_1_bss_80[i].x = 0.0f;
        }
    }
    for (i = 0; i < 11; i++) {
        fn_1_A330(i, obj->work[0], 10);
    }
    if (obj->work[0]++ > 10) {
        obj->objFunc = NULL;
        lbl_1_bss_24->mtnId[0] = 1;
    }
}

void fn_1_10DCC(s16 no)
{
    MDMINI_MODEL *mdl = &lbl_1_bss_230[no + 11];
    HuVecF vec;
    Hu3DModelPosGet(mdl->mdlId, &vec);
    fn_1_1340(&vec, &lbl_1_data_4C8[no + 7], 5.0f);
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
    vec.y = vec.x = fn_1_1310(vec.x, 2.25f, 5.0f);
    Hu3DModelScaleSetV(mdl->mdlId, &vec);
    Hu3DModelLayerSet(mdl->mdlId, 2);
}

void fn_1_110EC(s16 no)
{
    MDMINI_MODEL *mdl = &lbl_1_bss_230[no + 11];
    Hu3DModelPosSetV(mdl->mdlId, &lbl_1_data_4C8[no + 1]);
    Hu3DModelRotSet(mdl->mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(mdl->mdlId, 1.25f, 1.25f, 1.0f);
    mdl->time = 0;
    Hu3DModelLayerSet(mdl->mdlId, 1);
}

void fn_1_111C0(OMOBJ *obj)
{
    s16 i;
    if (obj->work[0]++ >= 10) {
        if (HuPadDStkRep[0] & PAD_BUTTON_LEFT) {
            lbl_1_bss_804.modeNo--;
            if (lbl_1_bss_804.modeNo < 0) {
                lbl_1_bss_804.modeNo += 6;
            }
            obj->work[0] = 0;
            obj->work[1] = 0;
            fn_1_7280(lbl_1_bss_804.modeNo);
            lbl_1_bss_38[0] = 2.0f;
            if (lbl_1_data_86E[0] == 1) {
                HuAudFXPlay(0);
            }
        }
        else if (HuPadDStkRep[0] & PAD_BUTTON_RIGHT) {
            lbl_1_bss_804.modeNo++;
            if (lbl_1_bss_804.modeNo >= 6) {
                lbl_1_bss_804.modeNo -= 6;
            }
            obj->work[0] = 0;
            obj->work[1] = 1;
            fn_1_7280(lbl_1_bss_804.modeNo);
            lbl_1_bss_38[1] = 2.0f;
            if (lbl_1_data_86E[1] == 1) {
                HuAudFXPlay(0);
            }
        }
    }
    for (i = 0; i < 6; i++) {
        if (i == lbl_1_bss_804.modeNo) {
            fn_1_10DCC(i);
        }
        else {
            fn_1_110EC(i);
        }
    }
}

void fn_1_118A0(OMOBJ *obj)
{
    s16 i;
    for (i = 0; i < 6; i++) {
        lbl_1_bss_230[i + 11].time = 0;
    }
    fn_1_8570(0, lbl_1_data_4C8, -240.0f, 0.0f);
    fn_1_8570(1, lbl_1_data_4C8, 240.0f, 0.0f);
    obj->work[0] = 10;
    obj->objFunc = fn_1_111C0;
    lbl_1_bss_24->mtnId[0] = 1;
}

void fn_1_11B0C(OMOBJ *obj)
{
    s16 i;
    if (obj->work[0] == 0) {
        HuSprAttrSet(lbl_1_bss_752[2], 0, 4);
        lbl_1_data_86E[0] = 0;
        HuSprAttrSet(lbl_1_bss_752[2], 1, 4);
        lbl_1_data_86E[1] = 0;
    }
    for (i = 0; i < 6; i++) {
        lbl_1_bss_230[i + 11].time = 0;
        fn_1_B078(i + 11, 0.0f, obj->work[0], 10);
    }
    if (obj->work[0]++ > 10) {
        obj->objFunc = NULL;
        lbl_1_bss_24->mtnId[0] = 1;
    }
}

void fn_1_11E14(OMOBJ *obj)
{
    s16 i;
    lbl_1_bss_804.modeNo = 0;
    if (obj->work[0] == 0) {
        for (i = 0; i < 6; i++) {
            fn_1_9E00(i + 11, i + 12);
            if (lbl_1_data_6B6[i] == 0) {
                fn_1_9D58(i + 11, 2, 20, -1);
                fn_1_9D58(i + 11, 3, 20, -1);
            }
        }
    }
    for (i = 0; i < 6; i++) {
        fn_1_9F24(i + 11, obj->work[0], 10, &lbl_1_data_4C8[i + 1], 1.25f);
    }
    if (obj->work[0]++ > 10) {
        Hu3DZClearLayerSet(2);
        fn_1_7280(lbl_1_bss_804.modeNo);
        obj->objFunc = NULL;
        lbl_1_bss_24->mtnId[0] = 1;
    }
}

void fn_1_1240C(OMOBJ *obj)
{
    if (obj->work[0] == 0) {
        fn_1_7700();
    }
    if (obj->work[0]++ > 30) {
        obj->objFunc = NULL;
        lbl_1_bss_24->mtnId[0] = 1;
    }
}

void fn_1_124A0(OMOBJ *obj)
{
    s16 i;
    HuVecF rot;
    for (i = 0; i < 6; i++) {
        if (i != lbl_1_bss_804.modeNo) {
            fn_1_A330(i + 11, obj->work[0], 10);
        }
    }
    if (obj->work[0] >= 10) {
        fn_1_A700(lbl_1_bss_804.modeNo + 11, obj->work[0] - 10, 10, &lbl_1_data_4C8[13], 1.5f);
        Hu3DModelRotGet(lbl_1_bss_230[lbl_1_bss_804.modeNo + 11].mdlId, &rot);
        rot.y += 54.0f;
        Hu3DModelRotSetV(lbl_1_bss_230[lbl_1_bss_804.modeNo + 11].mdlId, &rot);
    }
    if (obj->work[0] == 20) {
        Hu3DLayerHookReset(2);
        fn_1_259FC(&lbl_1_data_4C8[13]);
        HuAudFXPlay(0x49E);
        fn_1_765C(lbl_1_bss_804.modeNo);
        Hu3DModelAttrSet(lbl_1_bss_230[lbl_1_bss_804.modeNo + 11].mdlId, HU3D_ATTR_DISPOFF);
    }
    if (obj->work[0]++ > 90) {
        obj->objFunc = NULL;
        lbl_1_bss_24->mtnId[0] = 1;
    }
}

void fn_1_12E88(OMOBJ *obj)
{
    s16 i;
    s16 time;
    MDMINI_MODEL *model;
    float value;

    if (obj->work[0] == 0) {
        OMOBJ *mainObj = lbl_1_bss_C;
        mainObj->work[2] = 2;
        mainObj->work[3] = 0;
    }
    for (i = 0; i < 6; i++) {
        time = obj->work[0];
        model = &lbl_1_bss_230[(s16)(i + 11)];
        if (time == 0) {
            if (!lbl_1_bss_34) {
                HuAudFXPlay(53);
                lbl_1_bss_34 = 1;
            }
            Hu3DModelPosGet(model->mdlId, &model->pos);
            Hu3DModelRotGet(model->mdlId, &model->rot);
            Hu3DModelScaleGet(model->mdlId, &model->scale);
        } else {
            lbl_1_bss_34 = 0;
        }
        value = fn_1_156C(model->rot.y, model->rot.y - 540.0f, time, 10.0f);
        Hu3DModelRotSet(model->mdlId, 0.0f, value, 0.0f);
        value = fn_1_156C(model->scale.x, 0.0f, time, 10.0f);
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

void fn_1_1325C(OMOBJ *obj)
{
    s16 i;
    MDMINI_PLAYER *player;

    HuSprGrpPosSet(lbl_1_bss_752[1], 288.0f, 60.0f + obj->work[0] * 5);
    if (lbl_1_bss_804.modeNo == 5) {
        for (i = 0, player = lbl_1_bss_7CC; i < 4; i++, player++) {
            if (i == 0) {
                fn_1_A700((s16)player->charNo, obj->work[0], 10, &lbl_1_data_4C8[37], 1.25f);
            } else {
                lbl_1_bss_80[i].x = 0.0f;
                fn_1_A330((s16)player->charNo, obj->work[0], 10);
            }
        }
    } else {
        for (i = 0, player = lbl_1_bss_7CC; i < 4; i++, player++) {
            fn_1_A700((s16)player->charNo, obj->work[0], 10, &lbl_1_data_4C8[i + 29], 1.25f);
        }
    }
    if (obj->work[0]++ > 10) {
        obj->objFunc = NULL;
        lbl_1_bss_24->mtnId[0] = 1;
    }
}

void fn_1_1406C(OMOBJ *obj)
{
    s16 i;
    MDMINI_PLAYER *player;
    if (obj->work[0] == 0) {
        fn_1_7384();
        for (i = 0; i < 4; i++) {
            lbl_1_bss_80[i].x = 0.0f;
        }
    }
    for (i = 0, player = lbl_1_bss_7CC; i < 4; i++, player++) {
        fn_1_A330((s16)player->charNo, obj->work[0], 10);
    }
    if (obj->work[0]++ > 10) {
        fn_1_68F0();
        obj->objFunc = NULL;
        lbl_1_bss_24->mtnId[0] = 1;
    }
}

void fn_1_14484(OMOBJ *obj)
{
    s16 i;
    MDMINI_PLAYER *player;
    if (obj->work[0] == 0) {
        fn_1_7700();
        for (i = 0; i < 4; i++) {
            lbl_1_bss_80[i].x = 0.0f;
        }
    }
    for (i = 0, player = lbl_1_bss_7CC; i < 4; i++, player++) {
        fn_1_A330((s16)player->charNo, obj->work[0], 10);
    }
    if (obj->work[0]++ > 10) {
        obj->objFunc = NULL;
        lbl_1_bss_24->mtnId[0] = 1;
    }
}

/* @@PART4@@ */
/* part 4 needs (not in part 1's HEAD): fn_1_MoveScale, a static inline every caller inlines */
/* never emitted on its own: every call is inlined */
static inline void fn_1_MoveScale(s16 no, s16 time, HuVecF *end, float scale)
{
    HuVecF pos;
    MDMINI_MODEL *model;
    float value;

    model = &lbl_1_bss_230[no];
    if (time == 0) {
        Hu3DModelPosGet(model->mdlId, &model->pos);
        Hu3DModelRotGet(model->mdlId, &model->rot);
        Hu3DModelScaleGet(model->mdlId, &model->scale);
    }
    pos.x = fn_1_156C(model->pos.x, end->x, time, 10.0f);
    pos.y = fn_1_156C(model->pos.y, end->y, time, 10.0f);
    pos.z = fn_1_156C(model->pos.z, end->z, time, 10.0f);
    Hu3DModelPosSet(model->mdlId, pos.x, pos.y, pos.z);
    value = fn_1_156C(model->scale.x, scale, time, 10.0f);
    Hu3DModelScaleSet(model->mdlId, value, value, 1.0f);
}

void fn_1_15E0C(void);

void fn_1_148B4(OMOBJ *obj)
{
    s16 i;
    MDMINI_PLAYER *player;
    if (lbl_1_bss_804.modeNo == 5) {
        for (i = 0, player = lbl_1_bss_7CC; i < 4; i++, player++) {
            if (i == 0) {
                fn_1_MoveScale((s16)player->charNo, obj->work[0], &lbl_1_data_4C8[i + 25], 1.25f);
            } else {
                fn_1_809C(i, player->comDif + 5);
                fn_1_9F24((s16)player->charNo, obj->work[0], 10, &lbl_1_data_4C8[i + 25], 1.25f);
            }
        }
    } else {
        for (i = 0, player = lbl_1_bss_7CC; i < 4; i++, player++) {
            fn_1_MoveScale((s16)player->charNo, obj->work[0], &lbl_1_data_4C8[i + 25], 1.25f);
        }
    }
    if (obj->work[0]++ > 10) {
        obj->objFunc = NULL;
        lbl_1_bss_24->mtnId[0] = 1;
    }
}

void fn_1_157B4(void)
{
    fn_1_71E8(lbl_1_bss_8);
    fn_1_7E90(lbl_1_bss_C);
    fn_1_5EC0(lbl_1_bss_10);
}

void fn_1_159BC(void)
{
    fn_1_257D0();
    fn_1_B610();
    fn_1_3948();
    fn_1_33C8();
    fn_1_3240();
}

void fn_1_15B3C(OMOBJ *obj)
{
    if (!WipeCheck()) {
        fn_1_159BC();
        omOvlReturnEx(1, 1);
    }
}

void fn_1_15CD8(OMOBJ *obj)
{
    if (omSysExitReq) {
        WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 60);
        obj->objFunc = fn_1_15B3C;
    }
}

void fn_1_15D30(void)
{
    s16 i;
    for (i = 0; i < 4; i++) {
        HuWinDispOff(lbl_1_bss_858[i]);
    }
    HuSprPriSet(lbl_1_bss_752[8], 0, 5500);
    fn_1_44B8(lbl_1_bss_752[8], HUSPR_ATTR_DISPOFF);
    HuPrcSleep(5);
}

void fn_1_15E0C(void)
{
    s16 mode = 0;
    mode = fn_1_1E86C(0);
    if (lbl_1_data_94 != -1) {
        HuAudSStreamFadeOut(lbl_1_data_94, 1000);
        lbl_1_data_94 = -1;
    }
    switch (mode) {
        case 0:
        case 1:
            WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 60);
            while (WipeCheck()) {
                HuPrcVSleep();
            }
            fn_1_157B4();
            HuPrcSleep(5);
            fn_1_15D30();
            _ClearFlag(0x30001);
            _ClearFlag(0x30002);
            _ClearFlag(0x30003);
            _ClearFlag(0x30004);
            GWBankStarAdd(GWMgPlayNumGet() / 10);
            SLSaveModeExec(0);
            break;
        case 2:
            WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 60);
            while (WipeCheck()) {
                HuPrcVSleep();
            }
            break;
    }
    if (mode == 2) {
        fn_1_F10();
    } else {
        fn_1_BD0();
        omOvlReturnEx(1, 1);
    }
    HuPrcEnd();
    while (1) {
        HuPrcVSleep();
    }
}

void fn_1_16400(void)
{
    lbl_1_bss_4 = omInitObjMan(27, 0x2000);
    omGameSysInit(lbl_1_bss_4);
    fn_1_30A4(fn_1_17294);
    fn_1_329C();
    fn_1_3720();
    fn_1_4380();
    fn_1_4538();
    fn_1_B3E0();
    fn_1_24D80(lbl_1_bss_4);
    lbl_1_bss_8 = omAddObjEx(lbl_1_bss_4, 0x1000, 16, 16, -1, fn_1_7048);
    lbl_1_bss_C = omAddObjEx(lbl_1_bss_4, 0x1000, 16, 16, -1, fn_1_7C4C);
    lbl_1_bss_10 = omAddObjEx(lbl_1_bss_4, 0x1000, 16, 16, -1, fn_1_5BF4);
    lbl_1_bss_14 = omAddObjEx(lbl_1_bss_4, 0x1000, 16, 32, -1, fn_1_6B74);
    lbl_1_bss_18 = omAddObjEx(lbl_1_bss_4, 0x1000, 16, 16, -1, fn_1_8430);
    lbl_1_bss_1C[0] = omAddObjEx(lbl_1_bss_4, 0x1000, 16, 16, -1, fn_1_90C8);
    HuPrcChildCreate(fn_1_15E0C, 0x3000, 0x3000, 0, lbl_1_bss_4);
}

void ObjectSetup(void)
{
    OSReport("\n-----===== MARIO PARTY 6 :: MINIGAME MODE =====-----\n\n");
    fn_1_B18();
    MgPauseExitF = FALSE;
    lbl_1_bss_28 = 0;
    lbl_1_bss_2A = 0;
    if (GWBankFlagGet(2)) {
        lbl_1_bss_28 = 1;
    }
    if (GWBankFlagGet(3)) {
        lbl_1_bss_2A = 1;
    }
    lbl_1_data_6B6[0] = 1;
    lbl_1_data_6B6[1] = 1;
    lbl_1_data_6B6[2] = 1;
    lbl_1_data_6B6[3] = 1;
    lbl_1_data_6B6[4] = 1;
    lbl_1_data_6B6[5] = 0;
    if (GWBankFlagGet(7)) {
        lbl_1_data_6B6[5] = 1;
    }
    lbl_1_data_6B6[1] = fn_1_1A4(1);
    lbl_1_data_6B6[2] = fn_1_1A4(2);
    lbl_1_data_6B6[3] = fn_1_1A4(3);
    lbl_1_data_6B6[4] = fn_1_1A4(4);
    if (lbl_1_data_6B6[5] == 1) {
        lbl_1_data_6B6[5] = fn_1_1A4(5);
    }
    lbl_1_bss_0 = omovlevtno;
    if (lbl_1_bss_0 == 0) {
        GWMgPlayNumSet(0);
    }
    MgInstExitF = FALSE;
    MgPauseExitF = FALSE;
    MgExitReq = FALSE;
    _SetFlag(0x30001);
    _ClearFlag(0x30002);
    _ClearFlag(0x30003);
    _ClearFlag(0x30004);
    fn_1_16400();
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

void fn_1_17294(OMOBJ *obj, MDMINI_CAMERA *camera)
{
    camera->centerEnd.x = 0.0f;
    camera->centerEnd.y = 65.0f;
    camera->centerEnd.z = -800.0f;
    camera->rotEnd.x = -7.25f;
    camera->rotEnd.y = 0.0f;
    camera->rotEnd.z = 0.0f;
    camera->zoomEnd = 2150.0f;
    fn_1_25B4(camera, 15.0f);
}

void fn_1_175F8(OMOBJ *obj, MDMINI_CAMERA *camera)
{
    camera->center.y = fn_1_156C(camera->centerEnd.y, 275.0f, camera->time, 60.0f);
    camera->center.z = fn_1_156C(camera->centerEnd.z, -2900.0f, camera->time, 60.0f);
    camera->rot.x = fn_1_156C(camera->rotEnd.x, 0.0f, camera->time, 60.0f);
    camera->time += 1.0f;
}

void fn_1_17820(OMOBJ *obj, MDMINI_CAMERA *camera)
{
    camera->time = 0.0f;
    fn_1_2514(camera);
    fn_1_2868(fn_1_175F8);
}

void fn_1_17894(void)
{
    s16 i;
    lbl_1_bss_804.playerNum = 0;
    lbl_1_bss_804.modeNo = 0;
    for (i = 0; i < 4; i++) {
        lbl_1_bss_7CC[i].state = 0;
        lbl_1_bss_7CC[i].unk2 = 0;
        lbl_1_bss_7CC[i].com = GwPlayer[i].comF;
        lbl_1_bss_7CC[i].comDif = GwPlayer[i].comDif;
        lbl_1_bss_7CC[i].charNo = GwPlayer[i].charNo;
        lbl_1_bss_7CC[i].padNo = GwPlayer[i].padNo;
        if (lbl_1_bss_7CC[i].com == 0) {
            fn_1_7F8C(i, lbl_1_bss_7CC[i].padNo);
            lbl_1_bss_804.playerNum++;
        } else {
            fn_1_7F8C(i, lbl_1_bss_7CC[i].comDif + 5);
        }
    }
    for (i = 0; i < 11; i++) {
        fn_1_9E00(i, i);
        fn_1_9D58(i, 1, i, 2);
        fn_1_9D58(i, 3, i, 2);
        fn_1_9D58(i, 0, i, 1);
        fn_1_9D58(i, 2, i, 1);
    }
    for (i = 0; i < 4; i++) {
        fn_1_9E8C((s16)lbl_1_bss_7CC[i].charNo, &lbl_1_data_4C8[i + 25], 1.25f);
    }
}

s32 fn_1_17E78(void)
{
    HuPrcSleep(5);
    if (lbl_1_bss_0 == 1) {
        fn_1_17894();
    }
    lbl_1_data_94 = HuAudSStreamPlay(6);
    WipeCreate(WIPE_MODE_IN, WIPE_TYPE_NORMAL, 60);
    while (WipeCheck()) {
        HuPrcVSleep();
    }
    return 1;
}

s32 fn_1_17EF4(void)
{
    fn_1_4E40();
    fn_1_3D24(2, 0x110000, 1);
    fn_1_3BCC();
    fn_1_7014();
    return 1;
}

s16 fn_1_181CC(void)
{
    fn_1_4E40();
    fn_1_3D24(2, 0x110002, 1);
    return fn_1_3C2C(2);
}

void fn_1_184D4(void)
{
    HuVecF pos;
    Hu3DModelPosGet(lbl_1_bss_10->mdlId[0], &pos);
    if (pos.x < 200.0f) {
        fn_1_5B48();
        fn_1_3B10();
        HuPrcSleep(60);
    }
}

s32 fn_1_18650(void)
{
    fn_1_184D4();
    fn_1_4E40();
    fn_1_3D24(2, 0x110001, 1);
    fn_1_3BCC();
    return 1;
}

s16 fn_1_18A5C() /* callers pass an argument it never reads */
{
    MDMINI_PLAYER *player;
    s16 i;
    s16 num;
    s16 result = 0;
    fn_1_B348(fn_1_C770);
    while (1) {
        HuPrcVSleep();
        fn_1_B348(fn_1_C6A8);
        fn_1_4150(0x1000A);
        fn_1_4E40();
        fn_1_3D24(2, lbl_1_bss_804.playerNum + 0xD0009, 0);
        while (1) {
            HuPrcVSleep();
            fn_1_4150(0x1000A);
            fn_1_3D24(2, lbl_1_bss_804.playerNum + 0xD0009, 0);
            if (fn_1_B310()) {
                if (HuPadBtnDown[0] & PAD_BUTTON_A) {
                    HuAudFXPlay(2);
                    num = lbl_1_bss_804.playerNum;
                    lbl_1_bss_7CC[0].com = FALSE;
                    num--;
                    for (i = 1, player = &lbl_1_bss_7CC[1]; i < 4; i++, player++) {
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
                    result = -1;
                    break;
                } else if (HuPadBtnDown[0] & PAD_BUTTON_X) {
                    HuAudFXPlay(3);
                    result = -1;
                    break;
                }
            }
        }
        fn_1_42D4();
        fn_1_B348(fn_1_C6D8);
        if (result == -1) {
            if (fn_1_181CC()) {
                continue;
            }
            result = -1;
        }
        break;
    }
    if (result != -1) {
        fn_1_B348(fn_1_D09C);
    }
    return result;
}
/* @@PART5@@ */
/* part 5: other parts' functions not yet in REL/mdminidll.h (bodies come from the splice) */
void fn_1_148B4(OMOBJ *obj);
s32 fn_1_17E78(void);
s32 fn_1_17EF4(void);
s32 fn_1_18650(void);

s16 fn_1_198A0(void)
{
    s16 i;
    s16 num;
    for (i = 0, num = 0; i < 4; i++) {
        if (lbl_1_bss_7CC[i].state == 1) {
            num++;
        }
    }
    if (lbl_1_bss_804.playerNum <= num) {
        return 0;
    } else if (lbl_1_bss_7CC[0].state == 0) {
        return 1;
    } else {
        return -1;
    }
}

s16 fn_1_19940(s16 resetF)
{
    s16 result = 0;
    if (resetF) {
        fn_1_B348(fn_1_E0B0);
    }
    while (1) {
        HuPrcVSleep();
        fn_1_4150(0x1000A);
        fn_1_4E40();
        fn_1_3D24(2, 0x110007, 0);
        fn_1_B348(fn_1_DD00);
        while (1) {
            HuPrcVSleep();
            fn_1_3D24(2, 0x110007, 0);
            result = fn_1_198A0();
            if (fn_1_B310()) {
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
        fn_1_42D4();
        fn_1_B348(fn_1_DF64);
        if (result != -1) {
            break;
        }
        if (!fn_1_181CC()) {
            result = -1;
            break;
        }
    }
    return result;
}

s16 fn_1_1A58C(s16 *comNo, s16 *firstComNo, s16 *lastNo)
{
    s16 i;
    s16 num = 0;
    *comNo = 0;
    *firstComNo = 0;
    *lastNo = 3;
    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_7CC[i].com == TRUE) {
            *firstComNo = i;
            break;
        }
    }
    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_7CC[i].com == TRUE && lbl_1_bss_7CC[i].state != 2) {
            break;
        }
    }
    *comNo = i;
    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_7CC[i].com == TRUE && lbl_1_bss_7CC[i].state != 2) {
            num++;
        }
    }
    return num;
}

s16 fn_1_1A6C0()
{
    s16 result = 0;
    s16 comNo = 0;
    s16 firstComNo = 0;
    s16 lastNo = 0;
    s16 num = 0;
    num = fn_1_1A58C(&comNo, &firstComNo, &lastNo);
    while (1) {
        HuPrcVSleep();
        fn_1_4150(0x1000A);
        fn_1_4E40();
        if (lbl_1_bss_7CC[comNo].state == 0) {
            fn_1_3F5C(2, 0xD0013 - (num - 1), 0);
            fn_1_3D24(2, 0x110008, 0);
        } else {
            fn_1_3D24(2, 0x11000C, 0);
        }
        fn_1_B348(fn_1_F0A8);
        while (1) {
            HuPrcVSleep();
            if (lbl_1_bss_7CC[comNo].state == 0) {
                fn_1_3F5C(2, 0xD0013 - (num - 1), 0);
                fn_1_3D24(2, 0x110008, 0);
            } else {
                fn_1_3D24(2, 0x11000C, 0);
            }
            if (fn_1_B310()) {
                num = fn_1_1A58C(&comNo, &firstComNo, &lastNo);
                if (comNo > lastNo) {
                    result = 0;
                    break;
                } else if (firstComNo == comNo && lbl_1_bss_7CC[comNo].state == 0 && (HuPadBtnDown[0] & PAD_BUTTON_B)) {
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
        fn_1_42D4();
        fn_1_B348(fn_1_F52C);
        if (result != -1) {
            break;
        }
        if (!fn_1_181CC()) {
            result = -1;
            break;
        }
    }
    return result;
}

s16 fn_1_1BCAC(s16 hideF)
{
    s16 result = 0;
    s16 resetF = 0;
    if (hideF) {
        fn_1_B348(fn_1_105DC);
    }
    fn_1_B348(fn_1_F6F8);
    switch (lbl_1_bss_804.playerNum) {
        case 0:
            result = fn_1_1A6C0(0);
            break;
        case 4:
            result = fn_1_19940(0);
            break;
        default:
            while (1) {
                HuPrcVSleep();
                result = fn_1_19940(resetF);
                if (result != 0) {
                    break;
                }
                result = fn_1_1A6C0(0);
                if (result != 1) {
                    break;
                }
                resetF = 1;
            }
            break;
    }
    if (result == 0) {
        fn_1_B348(fn_1_FCC0);
    } else if (result == 1) {
        fn_1_B348(fn_1_109D4);
    }
    return result;
}

s16 fn_1_1BF60(s16 flag)
{
    s16 result = 0;
    s32 mesTbl[6] = { 0x11000D, 0x11000E, 0x110011, 0x11000F, 0x110010, 0x110012 };
    if (flag != 0) {
        fn_1_B348(fn_1_1240C);
    }
    fn_1_B348(fn_1_11E14);
    while (TRUE) {
        HuPrcVSleep();
        fn_1_B348(fn_1_118A0);
        fn_1_4150(0x1000A);
        fn_1_4E40();
        if (lbl_1_data_6B6[lbl_1_bss_804.modeNo] == 1) {
            fn_1_3D24(2, mesTbl[lbl_1_bss_804.modeNo], 0);
        } else if (lbl_1_bss_804.modeNo == 5 && GWBankFlagGet(7) == FALSE) {
            fn_1_3D24(2, 0x110017, 0);
        } else {
            fn_1_3D24(2, 0x110016, 0);
        }
        while (TRUE) {
            HuPrcVSleep();
            if (lbl_1_data_6B6[lbl_1_bss_804.modeNo] == 1) {
                fn_1_3D24(2, mesTbl[lbl_1_bss_804.modeNo], 0);
            } else if (lbl_1_bss_804.modeNo == 5 && GWBankFlagGet(7) == FALSE) {
                fn_1_3D24(2, 0x110017, 0);
            } else {
                fn_1_3D24(2, 0x110016, 0);
            }
            if (fn_1_B310()) {
                if (HuPadBtnDown[0] & PAD_BUTTON_A) {
                    if (lbl_1_data_6B6[lbl_1_bss_804.modeNo] == 0) {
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
        fn_1_42D4();
        fn_1_B348(fn_1_11B0C);
        if (result != -1) {
            break;
        }
        if (!fn_1_181CC()) {
            result = -1;
            break;
        }
    }
    if (result == 0) {
        fn_1_B348(fn_1_124A0);
    } else if (result == 1) {
        fn_1_B348(fn_1_12E88);
    }
    return result;
}

s16 fn_1_1D640(void)
{
    s16 result;
    fn_1_B348(fn_1_1325C);
    HuPrcVSleep();
    fn_1_4E40();
    fn_1_3D24(2, 0x110013, 1);
    result = fn_1_3C2C(2);
    if (result == 0) {
        fn_1_3D24(2, 0x110015, 1);
        HuPrcSleep(60);
        fn_1_4CE4();
        HuPrcSleep(60);
        fn_1_3B10();
        fn_1_B348(fn_1_1406C);
        result = 0;
    } else {
        fn_1_4E40();
        fn_1_3D24(2, 0x110014, 1);
        result = fn_1_3C2C(2);
        if (result == 0) {
            fn_1_B348(fn_1_14484);
            result = 1;
        } else {
            fn_1_B348(fn_1_148B4);
            result = 2;
        }
    }
    return result;
}

void fn_1_1E1AC(void)
{
    fn_1_C90();
    fn_1_A4C();
    HuPrcSleep(10);
    fn_1_6520();
    fn_1_5434();
    HuPrcSleep(10);
    fn_1_26394();
    if (lbl_1_data_94 != -1) {
        HuAudSStreamFadeOut(lbl_1_data_94, 3000);
        lbl_1_data_94 = -1;
    }
    HuAudFXPlay(0x4A3);
    HuPrcSleep(90);
    fn_1_2868(fn_1_175F8);
    HuPrcSleep(60);
}

s16 fn_1_1E86C() /* called with 0, which it never reads */
{
    s16 mode = 0;
    s16 result = 0;
    s16 back = 0;
    fn_1_17E78();
    if (lbl_1_bss_0 == 0) {
        fn_1_17EF4();
        mode = 0;
        back = 0;
    } else {
        mode = 3;
        back = 0;
    }
    do {
        HuPrcVSleep();
        switch (mode) {
            case 0:
                fn_1_18650();
                mode = 1;
                back = 0;
                break;
            case 1:
                result = fn_1_18A5C(back);
                if (result == 0) {
                    mode = 2;
                    back = 0;
                }
                break;
            case 2:
                result = fn_1_1BCAC(back);
                if (result == 0) {
                    mode = 3;
                    back = 0;
                } else if (result == 1) {
                    mode = 1;
                    back = 1;
                }
                break;
            case 3:
                result = fn_1_1BF60(back);
                if (result == 0) {
                    mode = 4;
                    back = 0;
                } else if (result == 1) {
                    mode = 2;
                    back = 1;
                }
                break;
            case 4:
                result = fn_1_1D640();
                if (result == 0) {
                    mode = 5;
                    back = 0;
                } else if (result == 1) {
                    mode = 0;
                    back = 0;
                } else if (result == 2) {
                    mode = 3;
                    back = 1;
                }
                break;
            case 5:
                fn_1_1E1AC();
                return 2;
        }
    } while (result != -1);
    return 0;
}

/* @@END@@ */
