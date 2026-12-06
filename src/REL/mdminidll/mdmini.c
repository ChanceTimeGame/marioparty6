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
/* @@PART3@@ */
/* @@PART4@@ */
/* @@PART5@@ */
/* @@END@@ */
