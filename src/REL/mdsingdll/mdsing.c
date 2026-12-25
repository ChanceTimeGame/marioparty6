/* @@HEAD@@ */
#include "REL/mdsingdll.h"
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
#include "stdio.h"
#include "dolphin.h"

#include "datadir_enum.h"

/* frandmod and rand8 are called unprototyped: game/frand.h stays out of this unit */

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

/* .bss is laid out in reverse definition order */
s32 lbl_1_bss_13A4[5];
HU3D_LIGHTID lbl_1_bss_13A0[1];
HUWINID lbl_1_bss_1398[4];
MDSING_CAMERA lbl_1_bss_1348;
MDSING_RULE lbl_1_bss_1340;
MDSING_PLAYER lbl_1_bss_1308[4];
ANIMDATA *lbl_1_bss_12A4[25];
HUSPR_GROUPID lbl_1_bss_1292[9];
HUSPRID lbl_1_bss_1258[29];
ANIMDATA *lbl_1_bss_11F4[25];
MDSING_MODEL lbl_1_bss_E74[16];
MDSING_PATH lbl_1_bss_E14[2];
MDSING_PATH lbl_1_bss_DB4[2];
MDSING_PATH lbl_1_bss_CF4[4];
HuVecF lbl_1_bss_CDC[2];
HuVecF lbl_1_bss_CAC[4];
float lbl_1_bss_C94[6];
HUWINID lbl_1_bss_C80[10];
MDSING_LISTLINE lbl_1_bss_880[128];
MDSING_LISTLINE lbl_1_bss_480[128];
s16 lbl_1_bss_47C[2];
ANIMDATA *lbl_1_bss_478;
HUSPR_GROUPID lbl_1_bss_474;
MDSING_NUM lbl_1_bss_3E4[9];
ANIMDATA *lbl_1_bss_3E0;
s32 lbl_1_bss_3DC; /* part 3 */
s16 lbl_1_bss_3D8;
s16 lbl_1_bss_358[64];
HuVecF lbl_1_bss_58[64];
s32 lbl_1_bss_54; /* part 3 */
s32 lbl_1_bss_50; /* part 3 */
s16 lbl_1_bss_4C;
s16 lbl_1_bss_4A;
s16 lbl_1_bss_48;
s32 lbl_1_bss_44; /* part 3 */
s16 lbl_1_bss_40;
s16 lbl_1_bss_3E;
s16 lbl_1_bss_3C;
OMOBJ *lbl_1_bss_38;
s16 lbl_1_bss_34;
s16 lbl_1_bss_32;
s16 lbl_1_bss_30;
s32 lbl_1_bss_2C;
s32 lbl_1_bss_28;
OMOBJ *lbl_1_bss_24;
s16 lbl_1_bss_22;
s16 lbl_1_bss_20;
OMOBJ *lbl_1_bss_18[2];
OMOBJ *lbl_1_bss_14;
OMOBJ *lbl_1_bss_10;
OMOBJ *lbl_1_bss_C;
OMOBJ *lbl_1_bss_8;
OMOBJ *lbl_1_bss_4;
OMOBJMAN *lbl_1_bss_0;

MDSING_PRIZE lbl_1_data_0[50] = {
    { -1, 10, 0x190074, -1, 10 },
    { -1, 11, 0x190073, -1, 0 },
    { -1, 1, 0x190068, -1, -1 },
    { 1, 12, 0x190000, 0x190033, 10 },
    { 2, 13, 0x190001, 0x190034, 15 },
    { 3, 14, 0x190002, 0x190035, 20 },
    { 4, 15, 0x190003, 0x190036, 25 },
    { 5, 18, 0x190004, 0x190037, 30 },
    { 7, 0, 0x190006, 0x190039, 50 },
    { 8, 0, 0x190007, 0x19003A, 100 },
    { 9, 0, 0x190008, 0x19003B, 100 },
    { 10, 0, 0x190009, 0x19003C, 100 },
    { -1, 1, 0x190069, -1, -1 },
    { 11, 0, 0x19000A, 0x19003D, 20 },
    { 12, 0, 0x19000B, 0x19003E, 30 },
    { 13, 0, 0x19000C, 0x19003F, 10 },
    { 14, 0, 0x19000D, 0x190040, 10 },
    { 15, 0, 0x19000E, 0x190041, 30 },
    { 16, 0, 0x19000F, 0x190042, 30 },
    { 17, 0, 0x190010, 0x190043, 10 },
    { 18, 0, 0x190011, 0x190044, 5 },
    { 19, 0, 0x190012, 0x190045, 50 },
    { 20, 0, 0x190013, 0x190046, 100 },
    { -1, 1, 0x19006A, -1, -1 },
    { 21, 0, 0x190014, 0x190047, 10 },
    { 22, 0, 0x190015, 0x190048, 30 },
    { 23, 0, 0x190016, 0x190049, 10 },
    { 24, 0, 0x190017, 0x19004A, 30 },
    { 25, 0, 0x190018, 0x19004B, 20 },
    { 26, 0, 0x190019, 0x19004C, 30 },
    { 27, 0, 0x19001A, 0x19004D, 20 },
    { 28, 0, 0x19001B, 0x19004E, 10 },
    { 29, 0, 0x19001C, 0x19004F, 20 },
    { 30, 0, 0x19001D, 0x190050, 20 },
    { -1, 1, 0x19006B, -1, -1 },
    { 31, 16, 0x19001E, 0x190051, 10 },
    { 32, 17, 0x19001F, 0x190052, 10 },
    { 33, 0, 0x190020, 0x190053, 15 },
    { 34, 0, 0x190021, 0x190054, 15 },
    { 35, 0, 0x190022, 0x190055, 15 },
    { 36, 0, 0x190023, 0x190056, 30 },
    { 37, 0, 0x190024, 0x190057, 30 },
    { 38, 0, 0x190025, 0x190058, 50 },
    { 39, 0, 0x190026, 0x190059, 50 },
    { 40, 0, 0x190027, 0x19005A, 300 },
    { -1, 1, 0x19006C, -1, -1 },
    { 48, 0, 0x19002F, 0x190062, 50 },
    { 49, 0, 0x190030, 0x190063, 100 },
    { 50, 0, 0x190031, 0x190064, 300 },
    { -1, -1, -1, -1, -1 },
};
s32 lbl_1_data_320[3] = {
    -1, -1, -1,
};
s32 lbl_1_data_32C[25] = {
    DATANUM(DATA_mdsing, 16), DATANUM(DATA_mdsing, 4), DATANUM(DATA_mdsing, 5), DATANUM(DATA_mdsing, 6),
    DATANUM(DATA_mdsing, 7), DATANUM(DATA_mdsing, 8), DATANUM(DATA_mdsing, 9), DATANUM(DATA_mdsing, 10),
    DATANUM(DATA_mdsing, 11), DATANUM(DATA_mdsing, 18), DATANUM(DATA_mdsing, 19), DATANUM(DATA_mdsing, 20),
    DATANUM(DATA_mdsing, 15), DATANUM(DATA_mdsing, 13), DATANUM(DATA_mdsing, 12), DATANUM(DATA_mdsing, 17),
    DATANUM(DATA_mdsing, 139), DATANUM(DATA_mdsing, 140), DATANUM(DATA_mdsing, 141), DATANUM(DATA_mdsing, 145),
    DATANUM(DATA_mdsing, 146), DATANUM(DATA_mdsing, 149), DATANUM(DATA_mdsing, 148), DATANUM(DATA_mdsing, 147),
    DATANUM(DATA_mdsing, 151),
};
s16 lbl_1_data_390[10] = { 2, 3, 6, 4, 2, 2, 6, 3, 1, 0 };
MDSING_SPRDATA lbl_1_data_3A4[29] = {
    { 0, 0, 0, 10, 0, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f },
    { 1, 0, 9, 0, 0, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f },
    { 1, 1, 10, 0, 0, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f },
    { 1, 2, 11, 0, 0, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f },
    { 2, 0, 12, 0, 0, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f },
    { 2, 1, 12, 0, 2, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f },
    { 2, 2, 12, 0, 5, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f },
    { 2, 3, 12, 0, 7, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f },
    { 2, 4, 12, 0, 4, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f },
    { 2, 5, 12, 0, 6, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f },
    { 3, 0, 13, 0, 0, 0.0f, 0.0f, 0.8f, 0.8f, 0.0f },
    { 3, 1, 13, 0, 0, 0.0f, 0.0f, 0.8f, 0.8f, 0.0f },
    { 3, 2, 13, 0, 0, 0.0f, 0.0f, 0.8f, 0.8f, 0.0f },
    { 3, 3, 13, 0, 0, 0.0f, 0.0f, 0.8f, 0.8f, 0.0f },
    { 4, 0, 13, 0, 0, 22.0f, -24.0f, 1.0f, 1.0f, 0.0f },
    { 4, 1, 14, 10, 0, 22.0f, -24.0f, 1.0f, 1.0f, 0.0f },
    { 5, 0, 13, 0, 0, 22.0f, -24.0f, 1.0f, 1.0f, 0.0f },
    { 5, 1, 14, 10, 0, 22.0f, -24.0f, 1.0f, 1.0f, 0.0f },
    { 0, 1, 15, 0, 0, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f },
    { 6, 0, 16, 8, 0, 0.0f, 8.0f, 1.0f, 1.0f, 0.0f },
    { 6, 1, 17, 6, 0, 0.0f, -140.0f, 1.0f, 1.0f, 0.0f },
    { 6, 2, 17, 6, 0, 0.0f, 156.0f, 1.0f, 1.0f, 0.0f },
    { 6, 3, 18, 10, 0, 0.0f, -185.0f, 1.0f, 1.0f, 0.0f },
    { 6, 4, 19, 4, 0, -150.0f, -140.0f, 0.8f, 0.8f, 0.0f },
    { 6, 5, 20, 4, 0, 150.0f, -140.0f, 0.8f, 0.8f, 0.0f },
    { 7, 0, 21, 200, 0, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f },
    { 7, 1, 22, 200, 0, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f },
    { 7, 2, 23, 200, 0, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f },
    { 8, 0, 24, 0, 0, 288.0f, 240.0f, 10.0f, 10.0f, 0.0f },
};
s32 lbl_1_data_744[25] = {
    DATANUM(DATA_mdsing, 22), DATANUM(DATA_mdsing, 23), DATANUM(DATA_mdsing, 24), DATANUM(DATA_mdsing, 25),
    DATANUM(DATA_mdsing, 26), DATANUM(DATA_mdsing, 27), DATANUM(DATA_mdsing, 28), DATANUM(DATA_mdsing, 29),
    DATANUM(DATA_mdsing, 30), DATANUM(DATA_mdsing, 31), DATANUM(DATA_mdsing, 32), DATANUM(DATA_mdsing, 33),
    DATANUM(DATA_mdsing, 34), DATANUM(DATA_mdsing, 35), DATANUM(DATA_mdsing, 36), DATANUM(DATA_mdsing, 37),
    DATANUM(DATA_mdsing, 38), DATANUM(DATA_mdsing, 39), DATANUM(DATA_mdsing, 40), DATANUM(DATA_mdsing, 41),
    DATANUM(DATA_mdsing, 42), DATANUM(DATA_mdsing, 43), DATANUM(DATA_mdsing, 44), DATANUM(DATA_mdsing, 45),
    DATANUM(DATA_mdsing, 46),
};
HuVecF lbl_1_data_7A8[27] = {
    { 0.0f, 275.0f, 0.0f },
    { -340.0f, 375.0f, 0.0f },
    { 340.0f, 375.0f, 0.0f },
    { -140.0f, 275.0f, 0.0f },
    { 0.0f, 275.0f, 0.0f },
    { 140.0f, 275.0f, 0.0f },
    { -140.0f, 275.0f, 0.0f },
    { 0.0f, 275.0f, 0.0f },
    { 140.0f, 275.0f, 0.0f },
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
    { -60.0f, 65.0f, 0.0f },
    { 60.0f, 65.0f, 0.0f },
    { -75.0f, 300.0f, 0.0f },
    { 75.0f, 300.0f, 0.0f },
    { -60.0f, 125.0f, 0.0f },
    { 60.0f, 125.0f, 0.0f },
};
s32 lbl_1_data_8EC = -1;

/* @@PART1@@ */
/* fn_1_0 */
void MdSingWinCallback(HUWINID winId, u32 mess, s16 no)
{
    s32 messTbl[1] = { -1 };
    s32 seTbl[16] = {
        0x3B5, 0x3B6, 0x3B7, 0x3B8, 0x3B9, 0x3BA, 0x3BB, -1,
        0x3AD, 0x3AE, 0x3AF, 0x3B0, 0x3B1, 0x3B2, 0x3B3, -1
    };
    s16 i;
    no--;
    OSReport("# ========== win callback :: %d\n", no);
    if (lbl_1_data_8EC != mess) {
        lbl_1_data_8EC = mess;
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

s16 lbl_1_data_912[3] = { 0 };

/* fn_1_1A4 */
void MdSingUnlockInit(void)
{
    lbl_1_bss_30 = 0;
    lbl_1_bss_32 = 0;
    if (GWBankFlagGet(2)) {
        lbl_1_bss_30 = 1;
    }
    if (GWBankFlagGet(4)) {
        lbl_1_bss_32 = 1;
    }
    lbl_1_data_912[0] = 1;
    lbl_1_data_912[1] = 1;
    lbl_1_data_912[2] = 1;
}

/* fn_1_250 */
void MdSingCharDataLoad(void)
{
    s16 charNo[5];
    s16 i;
    s32 statId;
    charNo[0] = lbl_1_bss_1308[0].charNo;
    charNo[1] = lbl_1_bss_1308[1].charNo;
    charNo[2] = 11;
    charNo[3] = 12;
    charNo[4] = 13;
    for (i = 0; i < 5; i++) {
        if (CharMotionAMemPGet(charNo[i]) == NULL) {
            break;
        }
    }
    if (i != 5) {
        CharDataClose(-1);
        for (i = 0; i < 5; i++) {
            statId = HuDataDirReadAsync(CharDataDirTbl[charNo[i]][4]);
            if (statId != -1) {
                while (HuDataGetAsyncStat(statId) == 0) {
                    HuPrcVSleep();
                }
            }
            CharMotionInit(charNo[i]);
            HuDataDirClose(CharDataDirTbl[charNo[i]][4]);
        }
    }
}

/* fn_1_3A0 */
s32 lbl_1_data_918[4] = { DATA_s01, DATA_s02, DATA_s03, DATA_w11 };

void MdSingReadProc(void)
{
    s32 dirTbl[2] = { DATA_board_us, DATA_capsule };
    s16 i;
    s32 statId;
    MdSingCharDataLoad();
    for (i = 0; i < 2; i++) {
        statId = HuDataDirReadAsync(dirTbl[i]);
        if (statId != -1) {
            while (HuDataGetAsyncStat(statId) == 0) {
                HuPrcVSleep();
            }
        }
        HuAR_MRAMtoARAM(dirTbl[i]);
        while (HuARDMACheck()) {
            HuPrcVSleep();
        }
        HuDataDirClose(dirTbl[i]);
    }
    statId = HuDataDirReadAsync(lbl_1_data_918[lbl_1_bss_1340.boardNo]);
    if (statId != -1) {
        while (HuDataGetAsyncStat(statId) == 0) {
            HuPrcVSleep();
        }
    }
    lbl_1_bss_34 = 1;
    HuPrcEnd();
    while (1) {
        HuPrcVSleep();
    }
}

/* fn_1_5E8 */
void MdSingReadInit(void)
{
    lbl_1_bss_34 = 0;
    OSReport("\n>>>>>>>>>> mdminidll :: READ INIT!! <<<<<<<<<<\n");
    OSReport("0x%x :: _effect\n", _effect);
    OSReport("0x%x :: _gamemes\n", _gamemes);
    OSReport("0x%x :: _mgconst\n", _mgconst);
    OSReport("0x%x :: _win\n", _win);
    HuAMemDump();
    OSReport("\n");
    HuDataDirClose(DATA_mdsing);
    HuPrcChildCreate(MdSingReadProc, 0x100, 0x4000, 0, lbl_1_bss_0);
}

/* fn_1_6B4 */
void MdSingGameWorkSet(void)
{
    s16 i;
    s16 charNo = 0;
    charNo = lbl_1_bss_1308[0].charNo;
    GwCommon.storyMgPack = lbl_1_bss_1340.mgPack;
    for (i = 0; i < 1; i++) {
        GwPlayer[i].comF = 0;
        GwPlayer[i].comDif = 0;
        GwPlayer[i].charNo = lbl_1_bss_1308[i].charNo;
        GwPlayer[i].padNo = 0;
        GwPlayer[i].team = 0;
    }
    for (i = 1; i < 4; i++) {
        GwPlayer[i].comF = 1;
        GwPlayer[i].comDif = 0;
        charNo++;
        if (charNo >= 14) {
            charNo -= 14;
        }
        GwPlayer[i].charNo = charNo;
        GwPlayer[i].padNo = i;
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
    for (i = 0; i < 4; i++) {
        OSReport("%d\n", GwPlayerConf[i].charNo);
    }
    GwCommon.confSingleDiff = lbl_1_bss_1340.comDif;
    GwCommon.storyMgPack = lbl_1_bss_1340.mgPack;
    _ClearFlag(0x1000E);
    GWSingleDataInit();
    GWSingleMgRecordNumSet(0);
    GWSingleMgWinNumSet(0);
    GwSystem.turnPlayerNo = 0;
    for (i = 0; i < 4; i++) {
        GwCommon.singleMgWinNum[i] = 0;
    }
    mbSaveInit(lbl_1_bss_1340.boardNo + 6);
    mbSaveStoryInit(lbl_1_bss_1308[1].charNo, lbl_1_bss_1340.mgPack, lbl_1_bss_1340.comDif);
}

/* fn_1_B34 */
void MdSingGameWorkSet2(void)
{
    s16 i;
    for (i = 0; i < 1; i++) {
        GwPlayer[i].comF = 1;
        GwPlayer[i].comDif = 0;
        GwPlayer[i].charNo = 0;
        GwPlayer[i].padNo = 0;
        GwPlayer[i].team = 0;
    }
    for (i = 1; i < 4; i++) {
        GwPlayer[i].comF = 1;
        GwPlayer[i].comDif = 0;
        GwPlayer[i].charNo = i;
        GwPlayer[i].padNo = i;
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
    lbl_1_bss_1308[1].charNo = GwPlayer[1].charNo;
    for (i = 0; i < 4; i++) {
        OSReport("%d\n", GwPlayerConf[i].charNo);
    }
    lbl_1_bss_1340.boardNo = 3;
    mbSaveInit(10);
}

/* fn_1_EA0 */
void MdSingOvlGoto(void)
{
    OMOVLHIS *his;
    do {
        HuPrcVSleep();
    } while (lbl_1_bss_34 == 0);
    his = omOvlHisGet(0);
    omOvlHisChg(0, his->ovl, 1, lbl_1_bss_1308[1].charNo);
    OSReport("\n>>>>>>>>>> mdsingdll :: READ END!! <<<<<<<<<<\n");
    OSReport("0x%x :: _effect\n", _effect);
    OSReport("0x%x :: _gamemes\n", _gamemes);
    OSReport("0x%x :: _mgconst\n", _mgconst);
    OSReport("0x%x :: _win\n", _win);
    HuAMemDump();
    OSReport("\n");
    switch (lbl_1_bss_1340.boardNo) {
        case 0:
            omOvlCallEx(DLL_s01dll, 1, 0, 0);
            break;
        case 1:
            omOvlCallEx(DLL_s02dll, 1, 0, 0);
            break;
        case 2:
            omOvlCallEx(DLL_s03dll, 1, 0, 0);
            break;
    }
}

/* fn_1_FEC */
void MdSingARamDump(void)
{
    OMOVLHIS *his;
    do {
        HuPrcVSleep();
    } while (lbl_1_bss_34 == 0);
    his = omOvlHisGet(0);
    omOvlHisChg(0, his->ovl, 2, 0);
    OSReport("\n>>>>>>>>>> mdsingdll :: READ END!! <<<<<<<<<<\n");
    OSReport("0x%x :: _effect\n", _effect);
    OSReport("0x%x :: _gamemes\n", _gamemes);
    OSReport("0x%x :: _mgconst\n", _mgconst);
    OSReport("0x%x :: _win\n", _win);
    HuAMemDump();
    OSReport("\n");
    omOvlCallEx(DLL_w11dll, 1, 0, 0);
}

/* fn_1_10D0 */
void MdSingARamFree(void)
{
    HuARDirFree(DATA_board);
    HuARDirFree(DATA_board_us);
    HuARDirFree(DATA_capsule);
    OSReport(">>>>>>>>>> mdsingdll :: objsetup!! <<<<<<<<<<\n");
    OSReport("0x%x :: _effect\n", _effect);
    OSReport("0x%x :: _gamemes\n", _gamemes);
    OSReport("0x%x :: _mgconst\n", _mgconst);
    OSReport("0x%x :: _win\n", _win);
    HuAMemDump();
    OSReport("\n");
}

/* fn_1_1180 */
void MdSingARamFreeReturn(void)
{
    CharDataClose(-1);
    HuARDirFree(DATA_board);
    HuARDirFree(DATA_board_us);
    HuARDirFree(DATA_capsule);
    OSReport("\n>>>>>>>>>> mdsingdll :: ovlreturn!! <<<<<<<<<<\n");
    OSReport("0x%x :: _effect\n", _effect);
    OSReport("0x%x :: _gamemes\n", _gamemes);
    OSReport("0x%x :: _mgconst\n", _mgconst);
    OSReport("0x%x :: _win\n", _win);
    HuAMemDump();
    OSReport("\n");
}

/* fn_1_1230 */
float MdSingBezier(float a, float b, float c, float t)
{
    float u = 1.0f - t;
    return c * (t * t) + (a * (u * u) + 2.0f * (b * (u * t)));
}

/* fn_1_128C */
void MdSingBezierV(HuVecF *out, float t, HuVecF *a, HuVecF *b, HuVecF *c)
{
    out->x = MdSingBezier(a->x, b->x, c->x, t);
    out->y = MdSingBezier(a->y, b->y, c->y, t);
    out->z = MdSingBezier(a->z, b->z, c->z, t);
}

/* fn_1_1494 */
float MdSingSmooth(float cur, float target, float speed)
{
    if (cur == target) {
        return target;
    }
    return (target + cur * (speed - 1.0f)) / speed;
}

/* fn_1_14C4 */
void MdSingSmoothV(HuVecF *cur, HuVecF *target, float speed)
{
    cur->x = MdSingSmooth(cur->x, target->x, speed);
    cur->y = MdSingSmooth(cur->y, target->y, speed);
    cur->z = MdSingSmooth(cur->z, target->z, speed);
}

/* fn_1_1608 */
float MdSingSinLerp90(float start, float end, float time, float maxTime)
{
    if (time <= 0.0f) {
        return start;
    }
    if (time >= maxTime) {
        return end;
    }
    return start + (end - start) * HuSin((90.0f / maxTime) * time);
}

/* fn_1_16F0 */
float MdSingLerp(float start, float end, float time, float maxTime)
{
    if (time <= 0.0f) {
        return start;
    }
    if (time >= maxTime) {
        return end;
    }
    return start + (time / maxTime) * (end - start);
}

/* fn_1_1734 */
void MdSingModelMoveLook(HU3D_MODELID mdlId, HuVecF *start, HuVecF *end, float time, float maxTime)
{
    HuVecF pos;
    HuVecF rot;
    HuVecF newPos;
    HuVecF newRot;
    Hu3DModelPosGet(mdlId, &pos);
    Hu3DModelRotGet(mdlId, &rot);
    newPos.x = MdSingLerp(start->x, end->x, time, maxTime);
    newPos.y = MdSingLerp(start->y, end->y, time, maxTime);
    newPos.z = MdSingLerp(start->z, end->z, time, maxTime);
    pos.x -= newPos.x;
    pos.z -= newPos.z;
    newRot.y = -HuAtan(pos.x, -pos.z);
    if (rot.y - newRot.y > 180.0f) {
        rot.y -= 360.0f;
    } else if (rot.y - newRot.y < -180.0f) {
        rot.y += 360.0f;
    }
    newRot.x = rot.x;
    newRot.y = MdSingSmooth(rot.y, newRot.y, 10.0f);
    newRot.z = rot.z;
    Hu3DModelPosSetV(mdlId, &newPos);
    Hu3DModelRotSetV(mdlId, &newRot);
}

/* fn_1_1A9C */
void MdSingModelRotTurn(HU3D_MODELID mdlId, float rotY)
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
    newRot.y = MdSingSmooth(rot.y, newRot.y, 10.0f);
    newRot.z = rot.z;
    Hu3DModelRotSetV(mdlId, &newRot);
}

/* fn_1_1BDC */
void MdSingModelMoveTurn(HU3D_MODELID mdlId, HuVecF *start, HuVecF *end, float time, float maxTime, float rotY)
{
    if (time <= maxTime) {
        MdSingModelMoveLook(mdlId, start, end, time, maxTime);
    } else {
        MdSingModelRotTurn(mdlId, rotY);
    }
}

/* fn_1_205C */
float MdSingCosLerp90(float start, float end, float time, float maxTime)
{
    if (time <= 0.0f) {
        return start;
    }
    if (time >= maxTime) {
        return end;
    }
    return start + (end - start) * (1.0 - HuCos((90.0f / maxTime) * time));
}

/* fn_1_2154 */
float MdSingSinLerp180(float start, float end, float time, float maxTime)
{
    if (time <= 0.0f || time >= maxTime) {
        return start;
    }
    return start + (end - start) * HuSin((180.0f / maxTime) * time);
}

/* fn_1_2228 */
void MdSingModelBezierMove(HU3D_MODELID mdlId, HuVecF *a, HuVecF *b, HuVecF *c, float time, float maxTime)
{
    float t;
    HuVecF pos;
    HuVecF ofs;
    HuVecF rot;
    t = MdSingLerp(0.0f, 1.0f, time, maxTime);
    MdSingBezierV(&pos, t, a, b, c);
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
    rot.y = MdSingSmooth(rot.y, ofs.y, 10.0f);
    Hu3DModelPosSet(mdlId, pos.x, pos.y, pos.z);
    Hu3DModelRotSet(mdlId, 0.0f, rot.y, 0.0f);
}

/* fn_1_267C */
void MdSingPlayerInit(void)
{
    s16 i;
    MDSING_PLAYER *player;
    for (i = 0, player = lbl_1_bss_1308; i < 4; i++, player++) {
        player->state = 0;
        player->unk2 = 0;
        player->com = 0;
        if (i != 0) {
            player->com = 1;
        }
        player->comDif = 0;
        player->charNo = 0;
        player->padNo = i;
    }
}

/* fn_1_26FC */
void MdSingCameraJump(MDSING_CAMERA *camera)
{
    memcpy(&camera->center, &camera->centerEnd, sizeof(HuVecF));
    memcpy(&camera->rot, &camera->rotEnd, sizeof(HuVecF));
    camera->zoom = camera->zoomEnd;
}

/* fn_1_274C */
void MdSingCameraStop(MDSING_CAMERA *camera)
{
    memcpy(&camera->centerEnd, &camera->center, sizeof(HuVecF));
    memcpy(&camera->rotEnd, &camera->rot, sizeof(HuVecF));
    camera->zoomEnd = camera->zoom;
}

/* fn_1_279C */
void MdSingCameraSmooth(MDSING_CAMERA *camera, float speed)
{
    MdSingSmoothV(&camera->center, &camera->centerEnd, speed);
    MdSingSmoothV(&camera->rot, &camera->rotEnd, speed);
    camera->zoom = MdSingSmooth(camera->zoom, camera->zoomEnd, speed);
}

/* fn_1_2A50 */
void MdSingCameraFuncSet(MDSING_CAMERA_FUNC func)
{
    lbl_1_bss_1348.func = func;
}

/* fn_1_2A60 */
void MdSingCameraDebug(OMOBJ *obj, MDSING_CAMERA *camera)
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
    MdSingCameraSmooth(camera, 15.0f);
    print8(16, 110, 1.0f, "-----===== CAMERA TEST =====-----");
    print8(16, 120, 1.0f, "CENTER : %.2f, %.2f, %.2f", camera->center.x, camera->center.y, camera->center.z);
    print8(16, 130, 1.0f, "ROT    : %.2f, %.2f, %.2f", camera->rot.x, camera->rot.y, camera->rot.z);
    print8(16, 140, 1.0f, "ZOOM   : %.2f", camera->zoom);
}

/* fn_1_3170 */
void MdSingCameraFuncCall(OMOBJ *obj, MDSING_CAMERA *camera)
{
    if (camera->func) {
        camera->func(obj, camera);
    }
}

/* fn_1_31BC */
void MdSingCameraUpdate(OMOBJ *obj)
{
    MDSING_CAMERA *camera = &lbl_1_bss_1348;
    MdSingCameraFuncCall(obj, camera);
    Center.x = camera->center.x;
    Center.y = camera->center.y;
    Center.z = camera->center.z;
    CRot.x = camera->rot.x;
    CRot.y = camera->rot.y;
    CRot.z = camera->rot.z;
    CZoom = camera->zoom;
    omOutView(obj);
}

/* fn_1_328C */
void MdSingCameraInit(MDSING_CAMERA_FUNC func)
{
    MDSING_CAMERA *camera = &lbl_1_bss_1348;
    Hu3DCameraCreate(HU3D_CAM0);
    Hu3DCameraPerspectiveSet(HU3D_CAM0, 30.0f, 10.0f, 10000.0f, 1.2f);
    Hu3DCameraViewportSet(HU3D_CAM0, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    memset(camera, 0, sizeof(MDSING_CAMERA));
    camera->func = func;
    camera->center.x = 0.0f;
    camera->center.y = 65.0f;
    camera->center.z = -800.0f;
    camera->rot.x = -7.25f;
    camera->rot.y = 0.0f;
    camera->rot.z = 0.0f;
    if (lbl_1_bss_30 == 0) {
        camera->zoom = 2650.0f;
    } else {
        camera->zoom = 2150.0f;
    }
    camera->obj = omAddObjEx(lbl_1_bss_0, 0x7FDA, 16, 16, -1, MdSingCameraUpdate);
}

/* fn_1_3428 */
void MdSingCameraKill(void)
{
    MDSING_CAMERA *camera = &lbl_1_bss_1348;
    Hu3DCameraKill(HU3D_CAM0);
    if (camera->obj) {
        omDelObjEx(lbl_1_bss_0, camera->obj);
    }
    camera->obj = NULL;
}

/* fn_1_3484 */
void MdSingLightInit(void)
{
    lbl_1_bss_13A0[0] = Hu3DGLightCreate(0.0f, 1.0f, 1.0f, 0.0f, -1.0f, -1.0f, 255, 255, 255);
    Hu3DGLightInfinitytSet(lbl_1_bss_13A0[0]);
    Hu3DGLightStaticSet(lbl_1_bss_13A0[0], TRUE);
    lbl_1_bss_13A0[1] = Hu3DGLightCreate(-1.0f, 1.0f, -1.0f, 1.0f, -1.0f, -1.0f, 255, 255, 255);
    Hu3DGLightInfinitytSet(lbl_1_bss_13A0[1]);
    Hu3DGLightStaticSet(lbl_1_bss_13A0[1], TRUE);
}

/* fn_1_35B0 */
void MdSingLightKill(void)
{
    Hu3DGLightKill(lbl_1_bss_13A0[0]);
    Hu3DGLightKill(lbl_1_bss_13A0[1]);
}

/* fn_1_35EC */
void MdSingWinOpen(s16 winNo)
{
    if (winNo == 0) {
        HuWinDispOn(lbl_1_bss_1398[winNo]);
    } else {
        HuWinExOpen(lbl_1_bss_1398[winNo]);
    }
}

/* fn_1_365C */
void MdSingWinClose(s16 winNo)
{
    if (winNo == 0) {
        HuWinDispOff(lbl_1_bss_1398[winNo]);
    } else {
        HuWinExClose(lbl_1_bss_1398[winNo]);
    }
}

/* fn_1_36CC */
void MdSingWinWait(s16 winNo)
{
    HuWinMesWait(lbl_1_bss_1398[winNo]);
}

/* fn_1_3708 */
s16 MdSingWinChoiceGet(s16 winNo, s16 mode)
{
    s16 choice = 0;
    if (mode == 1) {
        HuWinAttrSet(lbl_1_bss_1398[winNo], HUWIN_ATTR_NOCANCEL);
    } else {
        HuWinAttrReset(lbl_1_bss_1398[winNo], HUWIN_ATTR_NOCANCEL);
    }
    choice = HuWinChoiceGet(lbl_1_bss_1398[winNo], -1);
    if (mode == 2 && choice == -1) {
        choice = 1;
    }
    return choice;
}

/* fn_1_37DC */
void MdSingWinMesSet(s16 winNo, s32 mess, s16 speed)
{
    HuWinAttrSet(lbl_1_bss_1398[winNo], HUWIN_ATTR_ALIGN_CENTER);
    HuWinMesSet(lbl_1_bss_1398[winNo], mess);
    HuWinMesSpeedSet(lbl_1_bss_1398[winNo], speed);
    if (lbl_1_data_8EC != mess) {
        lbl_1_data_8EC = -1;
    }
}

/* fn_1_3898 */
void MdSingWinInsertMesSet(s16 winNo, s32 mess, s16 insertNo)
{
    HuWinHomeClear(lbl_1_bss_1398[winNo]);
    HuWinInsertMesSet(lbl_1_bss_1398[winNo], mess, insertNo);
}

/* fn_1_3908 */
void MdSingWinInit(void)
{
    s16 i;
    HuWinInit(1);
    lbl_1_bss_1398[0] = HuWinExCreateFrame(16.0f, 337.0f, 544, 42, -1, 0);
    HuWinDispOff(lbl_1_bss_1398[0]);
    HuWinBGTPLvlSet(lbl_1_bss_1398[0], 0.0f);
    lbl_1_bss_1398[1] = HuWinExCreateFrame(16.0f, 372.0f, 544, 68, -1, 0);
    HuWinDispOff(lbl_1_bss_1398[1]);
    HuWinBGTPLvlSet(lbl_1_bss_1398[1], 0.9f);
    lbl_1_bss_1398[2] = HuWinExCreateFrame(16.0f, 372.0f, 544, 68, -1, 3);
    HuWinDispOff(lbl_1_bss_1398[2]);
    HuWinBGTPLvlSet(lbl_1_bss_1398[2], 0.9f);
    lbl_1_bss_1398[3] = HuWinExCreateFrame(16.0f, 372.0f, 544, 68, -1, 4);
    HuWinDispOff(lbl_1_bss_1398[3]);
    HuWinBGTPLvlSet(lbl_1_bss_1398[3], 0.9f);
    for (i = 0; i < 4; i++) {
        winData[lbl_1_bss_1398[i]].padMask = HUWIN_PLAYER_1;
        HuWinCallbackSet(lbl_1_bss_1398[i], (HUWIN_CALLBACK)MdSingWinCallback);
    }
}

/* fn_1_3B30 */
void MdSingWinKill(void)
{
    s16 i;
    for (i = 0; i < 4; i++) {
        HuWinExKill(lbl_1_bss_1398[i]);
    }
    HuWinAllKill();
}

s16 lbl_1_data_A98[2] = { -1, -1 };
s32 lbl_1_data_A9C[3] = { -1, -1, -1 };

/* fn_1_3B8C */
void MdSingMainWinOpen(s16 winNo)
{
    if (lbl_1_data_A98[0] != -1 && lbl_1_data_A98[0] != winNo) {
        MdSingWinClose(lbl_1_data_A98[0]);
    }
    if (lbl_1_data_A98[0] == -1 || lbl_1_data_A98[0] != winNo) {
        lbl_1_data_A98[0] = winNo;
        lbl_1_data_A9C[0] = -1;
        lbl_1_data_A9C[1] = -1;
        MdSingWinOpen(lbl_1_data_A98[0]);
    }
}

/* fn_1_3CF8 */
void MdSingMainWinClose(void)
{
    if (lbl_1_data_A98[0] != -1) {
        MdSingWinClose(lbl_1_data_A98[0]);
    }
    lbl_1_data_A98[0] = -1;
    lbl_1_data_A9C[0] = -1;
    lbl_1_data_A9C[1] = -1;
}

/* fn_1_3DB4 */
void MdSingMainWinWait(void)
{
    if (lbl_1_data_A98[0] != -1) {
        MdSingWinWait(lbl_1_data_A98[0]);
    }
}

/* fn_1_3E14 */
s16 MdSingMainWinChoiceGet(s16 mode)
{
    if (lbl_1_data_A98[0] != -1) {
        return MdSingWinChoiceGet(lbl_1_data_A98[0], mode);
    }
    return 0;
}

/* fn_1_3F0C */
void MdSingMainWinMesSet(s16 winNo, s32 mess, s16 speed)
{
    MdSingMainWinOpen(winNo);
    if (lbl_1_data_A9C[0] != mess) {
        lbl_1_data_A9C[0] = mess;
        lbl_1_data_A9C[1] = -1;
        MdSingWinMesSet(lbl_1_data_A98[0], lbl_1_data_A9C[0], speed);
    }
}

/* fn_1_4144 */
void MdSingMainWinInsertMesSet(s16 winNo, s32 mess, s16 insertNo)
{
    MdSingMainWinOpen(winNo);
    if (lbl_1_data_A9C[1] != mess) {
        lbl_1_data_A9C[0] = -1;
        lbl_1_data_A9C[1] = mess;
        MdSingWinInsertMesSet(lbl_1_data_A98[0], lbl_1_data_A9C[1], insertNo);
    }
}

/* fn_1_4338 */
void MdSingHelpWinMesSet(s32 mess)
{
    if (lbl_1_data_A98[1] == -1) {
        lbl_1_data_A98[1] = 0;
        lbl_1_data_A9C[2] = -1;
        MdSingWinOpen(lbl_1_data_A98[1]);
        HuWinPosSet(lbl_1_bss_1398[0], 16.0f, 337.0f);
    }
    if (lbl_1_data_A9C[2] != mess) {
        lbl_1_data_A9C[2] = mess;
        MdSingWinMesSet(lbl_1_data_A98[1], lbl_1_data_A9C[2], 0);
    }
}

/* fn_1_44E4 */
void MdSingSubWinMesSet(s32 mess)
{
    if (lbl_1_data_A98[1] == -1) {
        lbl_1_data_A98[1] = 0;
        lbl_1_data_A9C[2] = -1;
        MdSingWinOpen(lbl_1_data_A98[1]);
        HuWinPosSet(lbl_1_bss_1398[0], 16.0f, 408.0f);
    }
    if (lbl_1_data_A9C[2] != mess) {
        lbl_1_data_A9C[2] = mess;
        MdSingWinMesSet(lbl_1_data_A98[1], lbl_1_data_A9C[2], 0);
    }
}

/* fn_1_4690 */
void MdSingHelpWinClose(void)
{
    if (lbl_1_data_A98[1] != -1) {
        MdSingWinClose(lbl_1_data_A98[1]);
    }
    lbl_1_data_A98[1] = -1;
    lbl_1_data_A9C[2] = -1;
}

/* fn_1_473C */
void MdSingShadowInit(void)
{
    HuVecF pos = { 0.0f, 3000.0f, 600.0f };
    HuVecF up = { 0.0f, 1.0f, 0.0f };
    HuVecF target = { 0.0f, 0.0f, 0.0f };
    Hu3DShadowCreate(30.0f, 10.0f, 10000.0f);
    Hu3DShadowPosSet(&pos, &up, &target);
}

/* fn_1_47F0 */
void MdSingShadowKill(void)
{
}

/* fn_1_47F4 */
void MdSingSprGrpAttrSet(HUSPR_GROUPID grpId, u32 attr)
{
    HUSPR_GROUP *grpP = &HuSprGrpData[grpId];
    s16 i;
    for (i = 0; i < grpP->sprNum; i++) {
        HuSprAttrSet(grpId, i, (u16)attr);
    }
}

/* fn_1_4874 */
void MdSingSprGrpAttrReset(HUSPR_GROUPID grpId, u32 attr)
{
    HUSPR_GROUP *grpP = &HuSprGrpData[grpId];
    s16 i;
    for (i = 0; i < grpP->sprNum; i++) {
        HuSprAttrReset(grpId, i, (u16)attr);
    }
}

/* fn_1_48F4 */
void MdSingSprInit(void)
{
    MDSING_SPRDATA *sprData;
    s16 i;
    for (i = 0; i < 26; i++) {
        lbl_1_bss_12A4[i] = HuSprAnimRead(HuDataSelHeapReadNum(lbl_1_data_32C[i], HU_MEMNUM_OVL, HEAP_MODEL));
    }
    for (i = 0; i < 9; i++) {
        lbl_1_bss_1292[i] = HuSprGrpCreate(lbl_1_data_390[i]);
    }
    for (i = 0, sprData = lbl_1_data_3A4; i < 27; i++, sprData++) {
        lbl_1_bss_1258[i] = HuSprCreate(lbl_1_bss_12A4[sprData->animNo], sprData->prio + 6000, sprData->bank);
        HuSprGrpMemberSet(lbl_1_bss_1292[sprData->grpNo], sprData->memberNo, lbl_1_bss_1258[i]);
        HuSprPosSet(lbl_1_bss_1292[sprData->grpNo], sprData->memberNo, sprData->posX, sprData->posY);
        HuSprScaleSet(lbl_1_bss_1292[sprData->grpNo], sprData->memberNo, sprData->scaleX, sprData->scaleY);
        HuSprZRotSet(lbl_1_bss_1292[sprData->grpNo], sprData->memberNo, sprData->zRot);
    }
    for (i = 0; i < 9; i++) {
        MdSingSprGrpAttrSet(lbl_1_bss_1292[i], HUSPR_ATTR_DISPOFF);
    }
}

/* fn_1_4B40 */
void MdSingSprKill(void)
{
}

/* fn_1_4B44 */
void MdSingHostItemThrowUpdate(OMOBJ *obj)
{
    s16 doneNum = 0;
    float maxTime = 60.0f;
    OMOBJ *obj1 = NULL;
    OMOBJ *obj2 = lbl_1_bss_C;
    MDSING_PATH *path1 = &lbl_1_bss_E14[0];
    MDSING_PATH *path2 = &lbl_1_bss_E14[1];
    HuVecF pos;
    if (obj1 != NULL) {
        pos.x = MdSingSinLerp90(path1->pos[0].x, 500.0f, path1->time, maxTime);
        pos.y = MdSingSinLerp180(path1->pos[0].y, 400.0f, path1->time, maxTime);
        pos.z = path1->pos[0].z;
        if ((path1->time += 1.0f) > maxTime) {
            doneNum++;
            fn_1_323A8(0, NULL, 0);
        } else {
            fn_1_323A8(0, &pos, 1);
        }
    }
    if (obj2 != NULL) {
        pos.x = MdSingSinLerp90(path2->pos[0].x, -500.0f, path2->time, maxTime);
        pos.y = MdSingSinLerp180(path2->pos[0].y, 400.0f, path2->time, maxTime);
        pos.z = path2->pos[0].z;
        if ((path2->time += 1.0f) > maxTime) {
            doneNum++;
            fn_1_323A8(1, NULL, 0);
        } else {
            fn_1_323A8(1, &pos, 1);
        }
    }
    if (doneNum >= 2) {
        obj->objFunc = NULL;
    }
}

/* fn_1_4F94 */
void MdSingHostItemHoldUpdate(OMOBJ *obj)
{
    OMOBJ *obj1 = NULL;
    OMOBJ *obj2 = lbl_1_bss_C;
    MDSING_PATH *path1 = &lbl_1_bss_E14[0];
    MDSING_PATH *path2 = &lbl_1_bss_E14[1];
    if (obj1 != NULL) {
        Hu3DModelObjPosGet(obj1->mdlId[0], "gN00m1-itemhook_R", &path1->pos[0]);
        fn_1_323A8(0, &path1->pos[0], 1);
        path1->time = 0.0f;
    }
    if (obj2 != NULL) {
        Hu3DModelObjPosGet(obj2->mdlId[0], "gN00m1-itemhook_R", &path2->pos[0]);
        fn_1_323A8(1, &path2->pos[0], 1);
        path2->time = 0.0f;
    }
    if (++obj->work[0] > 30) {
        obj->work[0] = 0;
        obj->objFunc = MdSingHostItemThrowUpdate;
    }
}

/* fn_1_5098 */
void MdSingHostItemThrowSet(void)
{
    Hu3DMotionShiftSet(lbl_1_bss_C->mdlId[0], lbl_1_bss_C->mtnId[7], 0.0f, 5.0f, 0);
    lbl_1_bss_38 = omAddObjEx(lbl_1_bss_0, 0x1000, 16, 16, -1, MdSingHostItemHoldUpdate);
    lbl_1_bss_38->work[0] = 0;
    HuAudFXPlay(0x49F);
}

/* fn_1_514C */
void MdSingHostBReactUpdate(OMOBJ *obj)
{
    Hu3DMotionSpeedSet(obj->mdlId[0], 2.0f);
    if (obj->work[3]++ > 30) {
        obj->objFunc = NULL;
        Hu3DMotionSpeedSet(obj->mdlId[0], 1.0f);
        Hu3DMotionShiftSet(obj->mdlId[0], obj->mtnId[0], 0.0f, 15.0f, HU3D_MOTATTR_LOOP);
    }
}

/* fn_1_51F4 */
void MdSingHostBReactSet(void)
{
    OMOBJ *obj = lbl_1_bss_C;
    Hu3DMotionShiftSet(obj->mdlId[0], obj->mtnId[3], 0.0f, 10.0f, 0);
    obj->work[3] = 0;
    obj->objFunc = MdSingHostBReactUpdate;
}

/* fn_1_5268 */
void MdSingHostBFlyUpdate(OMOBJ *obj)
{
    MDSING_PATH *path = &lbl_1_bss_DB4[0];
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
        MdSingModelBezierMove(obj->mdlId[0], &path->pos[0], &path->pos[1], &path->pos[2], path->time, path->maxTime);
        if ((path->time += 1.0f) > path->maxTime) {
            HuAudFXStop(lbl_1_bss_13A4[0]);
            path->mode = 2;
        }
    }
    Hu3DModelPosGet(obj->mdlId[0], &pos);
    MdSingEffSet(4, &pos, 1, 5);
    if (path->mode == 2) {
        obj->objFunc = NULL;
    }
}

/* fn_1_57E4 */
void MdSingHostBFlySet(void)
{
    MDSING_PATH *path = &lbl_1_bss_DB4[0];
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
    lbl_1_bss_13A4[0] = HuAudFXPlay(0x47E);
    obj->objFunc = MdSingHostBFlyUpdate;
}

/* fn_1_595C */
void MdSingHostBWalkUpdate(OMOBJ *obj)
{
    HuVecF pos[2] = { { 0.0f, 0.0f, 0.0f }, { 325.0f, 0.0f, 100.0f } };
    float time = obj->work[0];
    MdSingModelMoveTurn(obj->mdlId[0], &pos[0], &pos[1], time, 30.0f, -15.0f);
    Hu3DMotionSpeedSet(obj->mdlId[0], 1.5f);
    if (++obj->work[0] > 60) {
        Hu3DMotionSpeedSet(obj->mdlId[0], 1.0f);
        Hu3DMotionShiftSet(obj->mdlId[0], obj->mtnId[0], 0.0f, 15.0f, HU3D_MOTATTR_LOOP);
        obj->objFunc = NULL;
    }
}

/* fn_1_5EF4 */
s32 MdSingHostBWalkSet(void)
{
    OMOBJ *obj = lbl_1_bss_C;
    HuVecF pos;
    Hu3DModelPosGet(obj->mdlId[0], &pos);
    if (pos.x < -100.0f) {
        return 0;
    }
    obj->work[0] = 0;
    obj->objFunc = MdSingHostBWalkUpdate;
    Hu3DMotionShiftSet(obj->mdlId[0], obj->mtnId[1], 0.0f, 0.0f, HU3D_MOTATTR_LOOP);
    return 1;
}

/* fn_1_5FA0 */
void MdSingHostBCreate(OMOBJ *obj)
{
    omSetStatBit(obj, 0x100);
    obj->mdlId[0] = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mdsing, 0x2F), HU_MEMNUM_OVL, HEAP_MODEL));
    obj->mdlId[1] = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mdsing, 0x30), HU_MEMNUM_OVL, HEAP_MODEL));
    obj->mtnId[0] = Hu3DJointMotion(obj->mdlId[0], HuDataSelHeapReadNum(DATANUM(DATA_mdsing, 0x31), HU_MEMNUM_OVL, HEAP_MODEL));
    obj->mtnId[1] = Hu3DJointMotion(obj->mdlId[0], HuDataSelHeapReadNum(DATANUM(DATA_mdsing, 0x32), HU_MEMNUM_OVL, HEAP_MODEL));
    obj->mtnId[2] = Hu3DJointMotion(obj->mdlId[0], HuDataSelHeapReadNum(DATANUM(DATA_mdsing, 0x33), HU_MEMNUM_OVL, HEAP_MODEL));
    obj->mtnId[3] = Hu3DJointMotion(obj->mdlId[0], HuDataSelHeapReadNum(DATANUM(DATA_mdsing, 0x34), HU_MEMNUM_OVL, HEAP_MODEL));
    obj->mtnId[4] = Hu3DJointMotion(obj->mdlId[0], HuDataSelHeapReadNum(DATANUM(DATA_mdsing, 0x35), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelHookSet(obj->mdlId[0], "gN01m1-itemhook_R", obj->mdlId[1]);
    if (lbl_1_bss_28 == 0) {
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

/* fn_1_62B4 */
void MdSingHostKill(OMOBJ *obj)
{
    if (obj) {
        Hu3DMotionKill(obj->mtnId[0]);
        Hu3DMotionKill(obj->mtnId[1]);
        Hu3DMotionKill(obj->mtnId[2]);
        Hu3DMotionKill(obj->mtnId[3]);
        Hu3DMotionKill(obj->mtnId[4]);
        Hu3DMotionKill(obj->mtnId[5]);
        Hu3DModelKill(obj->mdlId[0]);
        omDelObjEx(lbl_1_bss_0, obj);
    }
    obj->objFunc = NULL;
}

/* fn_1_633C */
void MdSingPlayerJumpUpdate(OMOBJ *obj)
{
    s16 i;
    MDSING_PLAYER *player;
    MDSING_PATH *jump;
    HU3D_MODELID mdlId;
    float t;
    HuVecF sePos;
    HuVecF rot;
    HuVecF mdlPos;
    HuVecF pos;
    for (i = 0, player = &lbl_1_bss_1308[i]; i < 4; i++, player++) {
        jump = &lbl_1_bss_CF4[i];
        if (jump->mode != 1) {
            continue;
        }
        mdlId = obj->mdlId[player->charNo];
        t = MdSingLerp(0.0f, 1.0f, jump->time, jump->maxTime);
        MdSingBezierV(&pos, t, &jump->pos[0], &jump->pos[1], &jump->pos[2]);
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
        rot.y = MdSingSmooth(rot.y, mdlPos.y, 10.0f);
        Hu3DModelPosSet(mdlId, pos.x, pos.y, pos.z);
        Hu3DModelRotSet(mdlId, 0.0f, rot.y, 0.0f);
        if ((jump->time += 1.0f) > jump->maxTime) {
            jump->mode = 2;
            Hu3DModelAttrSet(obj->mdlId[player->charNo], HU3D_ATTR_DISPOFF);
        }
        Hu3DModelPosGet(obj->mdlId[player->charNo], &sePos);
        if (player->com == 0) {
            MdSingEffSet(i, &sePos, 1, player->padNo);
        } else {
            MdSingEffSet(i, &sePos, 1, 4);
        }
    }
    for (i = 0; i < 4; i++) {
        jump = &lbl_1_bss_CF4[i];
        if (jump->mode != 2) {
            break;
        }
    }
    if (i == 4) {
        obj->objFunc = NULL;
    }
}

/* fn_1_68C0 */
void MdSingPlayerJumpStart(void)
{
    MDSING_PATH *jump;
    MDSING_PLAYER *player;
    OMOBJ *obj = lbl_1_bss_10;
    s16 i;
    for (i = 0, player = &lbl_1_bss_1308[i]; i < 4; i++, player++) {
        jump = &lbl_1_bss_CF4[i];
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
    obj->objFunc = MdSingPlayerJumpUpdate;
}

/* fn_1_6A7C */
void MdSingPlayerScaleUpdate(OMOBJ *obj)
{
    s16 i;
    MDSING_PLAYER *player;
    float scale;
    for (i = 0, player = &lbl_1_bss_1308[i]; i < 4; i++, player++) {
        scale = MdSingLerp(0.0f, 1.0f, obj->work[0], obj->work[1]);
        Hu3DModelScaleSet(obj->mdlId[player->charNo], scale, scale, scale);
    }
    if ((obj->work[0] += 1.0f) > obj->work[1]) {
        obj->objFunc = NULL;
    }
}

/* fn_1_6C48 */
void MdSingPlayerAppear(void)
{
    OMOBJ *obj = lbl_1_bss_10;
    s16 i;
    MDSING_PLAYER *player;
    HuVecF pos;
    for (i = 0, player = &lbl_1_bss_1308[i]; i < 4; i++, player++) {
        Hu3DModelPosGet(lbl_1_bss_E74[player->charNo].mdlId, &pos);
        if (player->com) {
            MdSingHitEffSet(i, &pos, 4, 0);
        } else {
            MdSingHitEffSet(i, &pos, player->padNo, 0);
        }
    }
    for (i = 0, player = &lbl_1_bss_1308[i]; i < 4; i++, player++) {
        Hu3DModelPosGet(lbl_1_bss_E74[player->charNo].mdlId, &pos);
        pos.y -= 70.0f;
        Hu3DModelPosSetV(obj->mdlId[player->charNo], &pos);
        Hu3DModelScaleSet(obj->mdlId[player->charNo], 0.0f, 0.0f, 0.0f);
        Hu3DModelAttrReset(obj->mdlId[player->charNo], HU3D_ATTR_DISPOFF);
    }
    obj->work[0] = 0;
    obj->work[1] = 15;
    obj->objFunc = MdSingPlayerScaleUpdate;
    HuPrcSleep(15);
    HuAudFXPlay(0x4A1);
    for (i = 0, player = &lbl_1_bss_1308[i]; i < 4; i++, player++) {
        Hu3DModelPosGet(lbl_1_bss_E74[player->charNo].mdlId, &pos);
        if (player->com) {
            MdSingHitEffSet(i, &pos, 4, 1);
        } else {
            MdSingHitEffSet(i, &pos, player->padNo, 1);
        }
    }
}

/* fn_1_6E94 */
void MdSingCharFootStep(OMOBJ *obj)
{
    s8 timeTbl[14][4] = {
        { 15, 29, -1, -1 },
        { 5, 19, -1, -1 },
        { 5, 22, -1, -1 },
        { 12, 28, -1, -1 },
        { 18, 35, -1, -1 },
        { 0, 16, -1, -1 },
        { 12, 28, -1, -1 },
        { 14, 30, -1, -1 },
        { 10, 32, -1, -1 },
        { 16, 32, -1, -1 },
        { 14, 30, -1, -1 },
        { 16, 32, -1, -1 },
        { 16, 32, -1, -1 },
        { 16, 32, -1, -1 },
    };
    s16 charNo = lbl_1_bss_22;
    float time = Hu3DMotionTimeGet(obj->mdlId[charNo]);
    s16 i;
    for (i = 0; i < 3; i++) {
        if (time == timeTbl[charNo][i]) {
            CharFXPlay(charNo, 181);
        }
    }
}

/* fn_1_7134 */
void MdSingCharMdlCreate(OMOBJ *obj)
{
    s16 i;
    omSetStatBit(obj, 0x100);
    for (i = 0; i < 11; i++) {
        obj->mdlId[i] = Hu3DModelCreate(HuDataSelHeapReadNum(DATA_mdsing + i + 0x38, HU_MEMNUM_OVL, HEAP_MODEL));
        obj->mtnId[i * 2] = Hu3DJointMotion(obj->mdlId[i], HuDataSelHeapReadNum(DATA_mdsing + i + 0x43, HU_MEMNUM_OVL, HEAP_MODEL));
        obj->mtnId[(i * 2) + 1] = Hu3DJointMotion(obj->mdlId[i], HuDataSelHeapReadNum(DATA_mdsing + i + 0x4E, HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelAttrSet(obj->mdlId[i], HU3D_ATTR_DISPOFF);
        Hu3DModelLayerSet(obj->mdlId[i], 1);
        Hu3DMotionShiftSet(obj->mdlId[i], obj->mtnId[i * 2], 0.0f, 0.0f, HU3D_MOTATTR_LOOP);
        Hu3DModelShadowSet(obj->mdlId[i]);
    }
    if (lbl_1_bss_20 == 1) {
        i = lbl_1_bss_22;
        obj->mtnId[23] = Hu3DJointMotion(obj->mdlId[i], HuDataSelHeapReadNum(DATA_mdsing + i + 0x59, HU_MEMNUM_OVL, HEAP_MODEL));
        obj->mtnId[24] = Hu3DJointMotion(obj->mdlId[i], HuDataSelHeapReadNum(DATA_mdsing + i + 0x64, HU_MEMNUM_OVL, HEAP_MODEL));
        obj->mtnId[25] = Hu3DJointMotion(obj->mdlId[i], HuDataSelHeapReadNum(DATA_mdsing + i + 0x6F, HU_MEMNUM_OVL, HEAP_MODEL));
        obj->mtnId[26] = Hu3DJointMotion(obj->mdlId[i], HuDataSelHeapReadNum(DATA_mdsing + i + 0x7A, HU_MEMNUM_OVL, HEAP_MODEL));
    }
    obj->objFunc = NULL;
}

/* fn_1_73D4 */
void MdSingCharMdlKill(OMOBJ *obj)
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

/* fn_1_7484 */
void MdSingTitleFadeOut(OMOBJ *obj)
{
    float tpLvl = MdSingLerp(1.0f, 0.0f, obj->work[0], 10.0f);
    HuSprGrpTPLvlSet(lbl_1_bss_1292[0], tpLvl);
    if (++obj->work[0] > 10) {
        MdSingSprGrpAttrSet(lbl_1_bss_1292[0], HUSPR_ATTR_DISPOFF);
        obj->objFunc = NULL;
    }
}

/* fn_1_7668 */
void MdSingTitleShow(void)
{
    s16 no;
    if (lbl_1_bss_28 != 0) {
        HuSprGrpPosSet(lbl_1_bss_1292[7], 288.0f, 120.0f);
        no = GwSystem.storyChar - 6;
        HuSprAttrReset(lbl_1_bss_1292[7], no, HUSPR_ATTR_DISPOFF);
        HuSprGrpDrawNoSet(lbl_1_bss_1292[7], 64);
    } else {
        HuSprGrpPosSet(lbl_1_bss_1292[0], 288.0f, 120.0f);
        MdSingSprGrpAttrReset(lbl_1_bss_1292[0], HUSPR_ATTR_DISPOFF);
    }
}

/* fn_1_778C */
void MdSingTitleFadeOutStart(void)
{
    OMOBJ *obj = lbl_1_bss_4;
    obj->work[0] = 0;
    obj->objFunc = MdSingTitleFadeOut;
}

/* fn_1_77C0 */
void MdSingStageCreate(OMOBJ *obj)
{
    s16 i;
    omSetStatBit(obj, 0x100);
    for (i = 0; i < 3; i++) {
        obj->mdlId[i] = Hu3DModelCreate(HuDataSelHeapReadNum(DATA_mdsing + i, HU_MEMNUM_OVL, HEAP_MODEL));
        obj->mtnId[i] = Hu3DMotionIDGet(obj->mdlId[i]);
        Hu3DModelLayerSet(obj->mdlId[i], 1);
        Hu3DMotionShiftSet(obj->mdlId[i], obj->mtnId[i], 0.0f, 0.0f, HU3D_MOTATTR_LOOP);
        Hu3DModelShadowMapSet(obj->mdlId[i]);
    }
    MdSingTitleShow();
    obj->objFunc = NULL;
}

/* fn_1_79D0 */
void MdSingStageKill(OMOBJ *obj)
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

/* fn_1_7A60 */
void MdSingDescFadeIn(s16 memberNo)
{
    OMOBJ *obj = lbl_1_bss_8;
    HuSprGrpPosSet(lbl_1_bss_1292[1], 288.0f, 60.0f);
    HuSprGrpTPLvlSet(lbl_1_bss_1292[1], 0.0f);
    MdSingSprGrpAttrSet(lbl_1_bss_1292[1], HUSPR_ATTR_DISPOFF);
    HuSprAttrReset(lbl_1_bss_1292[1], memberNo, HUSPR_ATTR_DISPOFF);
    obj->work[2] = 1;
    obj->work[3] = 0;
}

/* fn_1_7B64 */
void MdSingDescFadeOutStart(void)
{
    OMOBJ *obj = lbl_1_bss_8;
    obj->work[2] = 2;
    obj->work[3] = 0;
}

/* fn_1_7B94 */
void MdSingDescInit(void)
{
    HuSprGrpPosSet(lbl_1_bss_1292[1], 288.0f, 60.0f);
    HuSprGrpTPLvlSet(lbl_1_bss_1292[1], 0.0f);
}

/* fn_1_7BF4 */
void MdSingDescUpdate(OMOBJ *obj)
{
    float tpLvl;
    switch (obj->work[2]) {
        case 1:
            tpLvl = MdSingLerp(0.0f, 1.0f, obj->work[3], 10.0f);
            HuSprGrpTPLvlSet(lbl_1_bss_1292[1], tpLvl);
            if (++obj->work[3] > 10) {
                obj->work[2] = 0;
            }
            break;
        case 2:
            tpLvl = MdSingLerp(1.0f, 0.0f, obj->work[3], 10.0f);
            HuSprGrpTPLvlSet(lbl_1_bss_1292[1], tpLvl);
            if (++obj->work[3] > 10) {
                obj->work[2] = 0;
            }
            break;
    }
}

/* fn_1_7E3C */
void MdSingPicSet(s16 picNo)
{
    OMOBJ *obj = lbl_1_bss_8;
    Hu3DAnimAnimSet(obj->mtnId[2], lbl_1_bss_12A4[(picNo * 2) + 3]);
    Hu3DAnimAnimSet(obj->mtnId[3], lbl_1_bss_12A4[(picNo * 2) + 4]);
    obj->work[0] = 1;
    obj->work[1] = 0;
}

/* fn_1_7EE0 */
void MdSingPicFadeOut(void)
{
    OMOBJ *obj = lbl_1_bss_8;
    obj->work[0] = 2;
    obj->work[1] = 0;
    MdSingDescFadeOutStart();
}

/* fn_1_7F34 */
void MdSingPicUpdate(OMOBJ *obj)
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
            tpLvl = MdSingLerp(1.0f, 0.0f, obj->work[1], 30.0f);
            Hu3DModelTPLvlSet(obj->mdlId[0], tpLvl);
            if (++obj->work[1] > 30) {
                obj->work[0] = 0;
            }
            break;
        case 2:
            tpLvl = MdSingLerp(0.0f, 1.0f, obj->work[1], 30.0f);
            Hu3DModelTPLvlSet(obj->mdlId[0], tpLvl);
            if (++obj->work[1] > 30) {
                obj->work[0] = 0;
            }
            break;
    }
    MdSingDescUpdate(obj);
}

/* fn_1_842C */
void MdSingPicCreate(OMOBJ *obj)
{
    s16 i;
    omSetStatBit(obj, 0x100);
    for (i = 0; i < 2; i++) {
        if (i == 0) {
            obj->mdlId[i] = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mdsing, 3), HU_MEMNUM_OVL, HEAP_MODEL));
        } else {
            obj->mdlId[i] = Hu3DModelLink(obj->mdlId[0]);
        }
        Hu3DModelPosSet(obj->mdlId[i], 0.0f, -100.0f, -850.0f - i);
        Hu3DModelRotSet(obj->mdlId[i], 0.0f, 0.0f, 0.0f);
        Hu3DModelAttrSet(obj->mdlId[i], HU3D_MOTATTR_PAUSE);
        Hu3DModelLayerSet(obj->mdlId[i], 0);
        obj->mtnId[i * 2] = Hu3DAnimCreate(lbl_1_bss_12A4[1], obj->mdlId[i], "dpic00");
        obj->mtnId[(i * 2) + 1] = Hu3DAnimCreate(lbl_1_bss_12A4[2], obj->mdlId[i], "dpic01");
    }
    MdSingDescInit();
    obj->objFunc = MdSingPicUpdate;
}

/* fn_1_8670 */
void MdSingPicKill(OMOBJ *obj)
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

/* fn_1_876C */
void MdSingIconAOn(s16 playerNo, s16 bank)
{
    lbl_1_bss_CDC[playerNo].x = 0.85f;
    MdSingSprGrpAttrReset(lbl_1_bss_1292[playerNo + 4], HUSPR_ATTR_DISPOFF);
    HuSprBankSet(lbl_1_bss_1292[playerNo + 4], 0, bank);
}

/* fn_1_8858 */
void MdSingIconAOff(s16 playerNo)
{
    lbl_1_bss_CDC[playerNo].x = 0.0f;
}

/* fn_1_8880 */
void MdSingMarkCreate(OMOBJ *obj)
{
    s16 i;
    MDSING_PLAYER *player;
    HuVecF pos;
    HuVecF pos2D;
    for (i = 0, player = lbl_1_bss_1308; i < 4; i++, player++) {
        Hu3DModelPosGet(lbl_1_bss_E74[lbl_1_bss_1308[i].charNo].mdlId, &pos);
        Hu3D3Dto2D(&pos, 1, &pos2D);
        HuSprGrpPosSet(lbl_1_bss_1292[i + 4], pos2D.x - 18.0f, (s16)(pos2D.y - 23.0f));
        HuSprAttrReset(lbl_1_bss_1292[i + 4], 0, 8);
        lbl_1_bss_CDC[i].y = MdSingSmooth(lbl_1_bss_CDC[i].y, lbl_1_bss_CDC[i].x, 3.0f);
        HuSprGrpScaleSet(lbl_1_bss_1292[i + 4], lbl_1_bss_CDC[i].y, lbl_1_bss_CDC[i].y);
    }
}

/* fn_1_8A80 */
void MdSingMarkUpdate(OMOBJ *obj)
{
    s16 i;
    for (i = 0; i < 4; i++) {
        lbl_1_bss_CDC[i].x = 0.0f;
        lbl_1_bss_CDC[i].y = 0.0f;
        lbl_1_bss_CDC[i].z = 0.0f;
    }
    obj->objFunc = MdSingMarkCreate;
}

/* fn_1_8B24 */
void MdSingMarkKill(void)
{
}

/* fn_1_8B28 */
void MdSingMarkPosSet(s16 memberNo, HuVecF *pos, float ofsX, float ofsY)
{
    HuVecF pos2D = { 0.0f, 0.0f, 0.0f };
    if (pos) {
        Hu3D3Dto2D(pos, 1, &pos2D);
    }
    HuSprPosSet(lbl_1_bss_1292[2], memberNo, pos2D.x + ofsX, pos2D.y + ofsY);
}

s16 lbl_1_data_AC8[6] = { 0 };

/* fn_1_8BC0 */
void MdSingIconOpen(s16 no, HuVecF *pos, float ofsX, float ofsY)
{
    MdSingMarkPosSet(no, pos, ofsX, ofsY);
    HuSprScaleSet(lbl_1_bss_1292[2], no, 2.0f, 2.0f);
    HuSprAttrReset(lbl_1_bss_1292[2], no, HUSPR_ATTR_DISPOFF);
    lbl_1_bss_C94[no] = 2.0f;
    lbl_1_data_AC8[no] = 1;
}

/* fn_1_8CE4 */
void MdSingIconClose(s16 no)
{
    HuSprAttrSet(lbl_1_bss_1292[2], no, HUSPR_ATTR_DISPOFF);
    lbl_1_data_AC8[no] = 0;
}

/* fn_1_8D40 */
void MdSingIconPush(s16 no)
{
    lbl_1_bss_C94[no] = 2.0f;
    if (lbl_1_data_AC8[no] == 1) {
        HuAudFXPlay(0);
    }
}

/* fn_1_8DB4 */
void MdSingIconUpdate(void)
{
    s16 i;
    for (i = 0; i < 6; i++) {
        lbl_1_bss_C94[i] = MdSingSmooth(lbl_1_bss_C94[i], 1.0f, 5.0f);
        HuSprScaleSet(lbl_1_bss_1292[2], i, lbl_1_bss_C94[i], lbl_1_bss_C94[i]);
    }
}

/* fn_1_8ED8 */
void MdSingIconCloseAll(void)
{
    s16 i;
    for (i = 0; i < 6; i++) {
        MdSingIconClose(i);
        lbl_1_data_AC8[i] = 0;
    }
}

/* fn_1_8F64 */
void MdSingMarkerPosSet(s16 no, HuVecF *pos)
{
    lbl_1_bss_CAC[no].x = pos->x - 50.0f;
    lbl_1_bss_CAC[no].y = 50.0f + pos->y;
    lbl_1_bss_CAC[no].z = 50.0f + pos->z;
}

/* fn_1_8FEC */
void MdSingMarkerShow(int no, HuVecF *pos, s16 bank)
{
    OMOBJ *obj = lbl_1_bss_18[0];
    Hu3DModelPosSet(obj->mdlId[(s16)no], pos->x, pos->y, pos->z);
    Hu3DModelRotSet(obj->mdlId[(s16)no], 0.0f, 0.0f, 180.0f);
    Hu3DModelScaleSet(obj->mdlId[(s16)no], 1.0f, 1.0f, 1.0f);
    MdSingMarkerPosSet((s16)no, pos);
    Hu3DModelAttrReset(obj->mdlId[(s16)no], HU3D_ATTR_DISPOFF);
    HuSprScaleSet(lbl_1_bss_1292[3], no, 0.8f, 0.8f);
    HuSprAttrReset(lbl_1_bss_1292[3], no, HUSPR_ATTR_DISPOFF);
    HuSprBankSet(lbl_1_bss_1292[3], no, bank);
}

/* fn_1_91C0 */
void MdSingMarkerHide(int no)
{
    OMOBJ *obj = lbl_1_bss_18[0];
    Hu3DModelAttrSet(obj->mdlId[(s16)no], HU3D_ATTR_DISPOFF);
    HuSprScaleSet(lbl_1_bss_1292[3], no, 0.8f, 0.8f);
    HuSprAttrSet(lbl_1_bss_1292[3], no, HUSPR_ATTR_DISPOFF);
}

/* fn_1_9258 */
void MdSingMarkerUpdate(OMOBJ *obj)
{
    HuVecF pos;
    HuVecF pos2D;
    s16 i;
    for (i = 0; i < 4; i++) {
        Hu3DModelPosGet(obj->mdlId[i], &pos);
        MdSingSmoothV(&pos, &lbl_1_bss_CAC[i], 3.0f);
        Hu3DModelPosSetV(obj->mdlId[i], &pos);
        Hu3D3Dto2D(&pos, 1, &pos2D);
        HuSprPosSet(lbl_1_bss_1292[3], (s16)i, pos2D.x, pos2D.y);
        HuSprScaleSet(lbl_1_bss_1292[3], (s16)i, 0.8f, 0.8f);
        Hu3DModelRotGet(obj->mdlId[i], &pos);
        pos.z = MdSingSmooth(pos.z, 0.0f, 3.0f);
        Hu3DModelRotSetV(obj->mdlId[i], &pos);
        Hu3DModelScaleGet(obj->mdlId[i], &pos);
        pos.x = pos.y = pos.z = MdSingSmooth(pos.x, 0.4f, 3.0f);
        Hu3DModelScaleSetV(obj->mdlId[i], &pos);
    }
    MdSingIconUpdate();
}

/* fn_1_9718 */
void MdSingMarkerObjInit(OMOBJ *obj)
{
    s16 i;
    omSetStatBit(obj, OM_STAT_MODELPAUSE);
    for (i = 0; i < 4; i++) {
        if (i == 0) {
            obj->mdlId[i] = Hu3DModelCreateData(DATANUM(DATA_mdsing, 0x14));
            obj->mtnId[i] = Hu3DMotionIDGet(obj->mdlId[0]);
        } else {
            obj->mdlId[i] = Hu3DModelLink(obj->mdlId[0]);
        }
        Hu3DModelLayerSet(obj->mdlId[i], 1);
        Hu3DMotionShiftSet(obj->mdlId[i], obj->mtnId[0], 0.0f, 0.0f, HU3D_MOTATTR_LOOP);
        MdSingMarkerHide(i);
    }
    MdSingIconCloseAll();
    obj->objFunc = MdSingMarkerUpdate;
}

/* fn_1_9910 */
void MdSingMarkerObjKill(OMOBJ *obj)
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

/* fn_1_9998 */
s16 MdSingCursorFind(s16 cur, s16 dir1, s16 dir2, s16 dir3, s16 (*link)[9], s16 num)
{
    s16 next;
    s16 i;
    if (dir1 == -1) {
        return -1;
    }
    next = link[cur][dir1];
    if (next == -1) {
        next = MdSingCursorFind(cur, dir2, dir3, -1, link, num);
    }
    for (i = 0; i < num; i++) {
        if (cur != i && link[i][8] != -1 && next == i) {
            next = MdSingCursorFind(next, dir1, dir2, dir3, link, num);
            if (next == -1) {
                next = MdSingCursorFind(cur, dir2, dir3, -1, link, num);
            }
        }
    }
    return next;
}

/* fn_1_9D80 */
s16 MdSingCursorDirFind(s16 cur, s16 (*link)[9], s16 dir, s16 num)
{
    s16 dirTbl[12][3] = {
        { 2, 1, 3 }, { 6, 7, 5 }, { 0, 7, 1 }, { 4, 5, 3 },
        { 1, 2, 0 }, { 3, 2, 4 }, { 7, 6, 0 }, { 5, 6, 4 },
        { 1, 0, 2 }, { 7, 0, 6 }, { 3, 4, 2 }, { 5, 4, 6 }
    };
    return MdSingCursorFind(cur, dirTbl[dir][0], dirTbl[dir][1], dirTbl[dir][2], link, num);
}

/* fn_1_9E28 */
s16 MdSingCursorMove(s16 padNo, s16 *cur, s16 (*link)[9], s16 num)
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
    if (MDSING_ABS(stick.x) < 0.25f && MDSING_ABS(stick.y) < 0.25f) {
        return FALSE;
    }
    stick.z = sqrtf((stick.x * stick.x) + (stick.y * stick.y));
    stick.x /= stick.z;
    stick.y /= stick.z;
    if (MDSING_ABS(stick.y) < 0.25f) {
        if (stick.x > 0.0f) {
            dir = 0;
        } else {
            dir = 1;
        }
    } else if (MDSING_ABS(stick.x) < 0.25f) {
        if (stick.y > 0.0f) {
            dir = 2;
        } else {
            dir = 3;
        }
    } else {
        if (!padNo) {
        }
        if (MDSING_ABS(stick.x) > MDSING_ABS(stick.y)) {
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
    next = MdSingCursorDirFind(*cur, link, dir, num);
    if (next != -1) {
        link[*cur][8] = -1;
        *cur = next;
        link[*cur][8] = 1;
        HuAudFXPlay(0);
        return TRUE;
    }
    return FALSE;
}

/* fn_1_A3A8 */
void MdSingPanelAnimSet(s16 mdlNo, s16 animSlot, s16 animDataNo, s16 bank)
{
    MDSING_MODEL *panel = &lbl_1_bss_E74[mdlNo];
    Hu3DAnimAnimSet(panel->animId[animSlot], lbl_1_bss_11F4[animDataNo]);
    if (bank != -1) {
        Hu3DAnimBankSet(panel->animId[animSlot], bank);
    }
}

/* fn_1_A450 */
void MdSingPanelAnimSetAll(s16 mdlNo, s16 animDataNo)
{
    s16 i;
    for (i = 0; i < 4; i++) {
        MdSingPanelAnimSet(mdlNo, i, animDataNo, -1);
    }
}

/* fn_1_A4DC */
void MdSingPanelSpinIn(s16 mdlNo, s16 time, s16 maxTime, HuVecF *pos, float scale)
{
    MDSING_MODEL *panel = &lbl_1_bss_E74[mdlNo];
    float value;
    if (time == 0) {
        if (lbl_1_bss_3C == 0) {
            HuAudFXPlay(52);
            lbl_1_bss_3C = 1;
        }
        Hu3DModelPosSet(panel->mdlId, pos->x, pos->y, pos->z);
        Hu3DModelRotSet(panel->mdlId, 0.0f, 0.0f, 0.0f);
        Hu3DModelScaleSet(panel->mdlId, 0.0f, 0.0f, 0.0f);
        Hu3DModelAttrReset(panel->mdlId, HU3D_ATTR_DISPOFF);
    } else {
        lbl_1_bss_3C = 0;
    }
    value = MdSingLerp(-540.0f, 0.0f, time, maxTime);
    Hu3DModelRotSet(panel->mdlId, 0.0f, value, 0.0f);
    value = MdSingLerp(0.0f, scale, time, maxTime);
    Hu3DModelScaleSet(panel->mdlId, value, value, 1.0f);
}

/* fn_1_A8E8 */
void MdSingPanelSpinOut(s16 mdlNo, s16 time, s16 maxTime)
{
    MDSING_MODEL *panel = &lbl_1_bss_E74[mdlNo];
    float value;
    if (time == 0) {
        if (lbl_1_bss_3C == 0) {
            HuAudFXPlay(53);
            lbl_1_bss_3C = 1;
        }
        Hu3DModelPosGet(panel->mdlId, &panel->pos);
        Hu3DModelRotGet(panel->mdlId, &panel->rot);
        Hu3DModelScaleGet(panel->mdlId, &panel->scale);
    } else {
        lbl_1_bss_3C = 0;
    }
    value = MdSingLerp(panel->rot.y, panel->rot.y - 540.0f, time, maxTime);
    Hu3DModelRotSet(panel->mdlId, 0.0f, value, 0.0f);
    value = MdSingLerp(panel->scale.x, 0.0f, time, maxTime);
    Hu3DModelScaleSet(panel->mdlId, value, value, 1.0f);
    if (time <= maxTime) {
        Hu3DModelAttrReset(panel->mdlId, HU3D_ATTR_DISPOFF);
    }
}

/* fn_1_ACB8 */
void MdSingPanelMove(s16 mdlNo, s16 time, s16 maxTime, HuVecF *end, float scaleEnd)
{
    MDSING_MODEL *panel = &lbl_1_bss_E74[mdlNo];
    HuVecF newPos;
    float value;
    if (time == 0) {
        Hu3DModelPosGet(panel->mdlId, &panel->pos);
        Hu3DModelRotGet(panel->mdlId, &panel->rot);
        Hu3DModelScaleGet(panel->mdlId, &panel->scale);
    }
    newPos.x = MdSingLerp(panel->pos.x, end->x, time, maxTime);
    newPos.y = MdSingLerp(panel->pos.y, end->y, time, maxTime);
    newPos.z = MdSingLerp(panel->pos.z, end->z, time, maxTime);
    Hu3DModelPosSet(panel->mdlId, newPos.x, newPos.y, newPos.z);
    value = MdSingLerp(panel->scale.x, scaleEnd, time, maxTime);
    Hu3DModelScaleSet(panel->mdlId, value, value, 1.0f);
}

/* fn_1_B2A8 */
void MdSingPanelFlip(s16 mdlNo, s16 animBase, s16 animNo, s16 time, s16 maxTime, s16 turnNum)
{
    MDSING_MODEL *panel = &lbl_1_bss_E74[mdlNo];
    HuVecF rot;
    if (time == 0 || time >= maxTime) {
        Hu3DModelRotSet(panel->mdlId, 0.0f, 0.0f, 0.0f);
    }
    if (time >= maxTime) {
        MdSingPanelAnimSetAll(mdlNo, animNo + animBase);
        return;
    }
    Hu3DModelRotGet(panel->mdlId, &rot);
    rot.y = MdSingLerp(0.0f, 180.0f * turnNum, time, maxTime);
    if (MDSING_ABS(rot.y) >= 90.0f) {
        MdSingPanelAnimSetAll(mdlNo, animNo + animBase);
    }
    Hu3DModelRotSetV(panel->mdlId, &rot);
}

/* fn_1_B630 */
void MdSingPanelRotReset(s16 mdlNo, float rotY, s16 time, s16 maxTime)
{
    MDSING_MODEL *panel = &lbl_1_bss_E74[mdlNo];
    float value;
    if (time == 0) {
        Hu3DModelRotGet(panel->mdlId, &panel->rot);
        if (panel->rot.y - rotY > 180.0f) {
            panel->rot.y -= 360.0f;
        } else if (panel->rot.y - rotY < -180.0f) {
            panel->rot.y += 360.0f;
        }
    }
    value = MdSingLerp(panel->rot.y, 0.0f, time, maxTime);
    Hu3DModelRotSet(panel->mdlId, 0.0f, value, 0.0f);
}

/* fn_1_B898 */
void MdSingPanelStatSet(s16 stat)
{
    lbl_1_bss_24->mtnId[0] = stat;
}

/* fn_1_B8B0 */
s16 MdSingPanelStatGet(void)
{
    return lbl_1_bss_24->mtnId[0];
}

/* fn_1_B8C8 */
s16 MdSingPanelTimeCheck(void)
{
    OMOBJ *obj = lbl_1_bss_24;
    if (obj->work[0] >= 10) {
        return TRUE;
    } else {
        return FALSE;
    }
}

/* fn_1_B900 */
void MdSingPanelFuncStart(OMOBJ_FUNC func)
{
    OMOBJ *obj = lbl_1_bss_24;
    MdSingPanelStatSet(0);
    obj->work[0] = 0;
    obj->work[1] = 0;
    obj->work[2] = 0;
    obj->work[3] = 0;
    obj->objFunc = func;
    while (lbl_1_bss_24->mtnId[0] == 0) {
        HuPrcVSleep();
    }
}

/* fn_1_B998 */
void MdSingPanelInit(void)
{
    char *texName[4] = { "ys77120", "ys77121", "ys77060", "ys77061" };
    s16 i;
    s16 j;
    for (i = 0; i < 21; i++) {
        lbl_1_bss_11F4[i] = HuSprAnimDataRead(lbl_1_data_744[i]);
    }
    for (i = 0; i < 21; i++) {
        memset(&lbl_1_bss_E74[i], 0, sizeof(MDSING_MODEL));
        if (i == 0) {
            lbl_1_bss_E74[i].mdlId = Hu3DModelCreateData(DATANUM(DATA_mdsing, 0x19));
        } else {
            lbl_1_bss_E74[i].mdlId = Hu3DModelLink(lbl_1_bss_E74[0].mdlId);
        }
        for (j = 0; j < 4; j++) {
            lbl_1_bss_E74[i].animId[j] = Hu3DAnimCreate(lbl_1_bss_11F4[0], lbl_1_bss_E74[i].mdlId, texName[j]);
        }
        Hu3DModelLayerSet(lbl_1_bss_E74[i].mdlId, 1);
        Hu3DModelAttrSet(lbl_1_bss_E74[i].mdlId, HU3D_ATTR_DISPOFF);
    }
    lbl_1_bss_24 = omAddObjEx(lbl_1_bss_0, 0x1000, 16, 16, -1, NULL);
}

/* fn_1_BBC8 */
void MdSingPanelKill(void)
{
    s16 i;
    s16 j;
    if (lbl_1_bss_24) {
        MdSingPanelStatSet(-1);
        for (i = 20; i >= 0; i--) {
            for (j = 0; j < 4; j++) {
                Hu3DAnimKill(lbl_1_bss_E74[i].animId[j]);
            }
            Hu3DModelKill(lbl_1_bss_E74[i].mdlId);
        }
    }
    lbl_1_bss_24 = NULL;
}

/* fn_1_BCA4 */
void MdSingCharModelSpin(s16 charNo)
{
    MDSING_MODEL *charP = &lbl_1_bss_E74[charNo];
    HuVecF rot;

    Hu3DModelRotGet(charP->mdlId, &rot);
    rot.y += 6.0f;
    if (rot.y > 360.0f) {
        rot.y -= 360.0f;
    }
    Hu3DModelRotSetV(charP->mdlId, &rot);
}

/* fn_1_BD40 */
void MdSingCharModelRotReset(s16 charNo)
{
    MDSING_MODEL *charP = &lbl_1_bss_E74[charNo];

    Hu3DModelRotSet(charP->mdlId, 0.0f, 0.0f, 0.0f);
}

MDSING_CHARSLOT lbl_1_data_AF4[11] = {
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

/* fn_1_BDA8 */
void MdSingCharSelMain(OMOBJ *obj)
{
    s16 i;
    s16 j;
    MDSING_PLAYER *player;

    for (i = 0, player = lbl_1_bss_1308; i < 4; i++, player++) {
        if (player->com != 0) {
            continue;
        }
        if (player->state == 0) {
            if (obj->work[i]++ > 10) {
                if (MdSingCursorMove(player->padNo, &player->charNo, (s16 (*)[9])lbl_1_data_AF4, 11) != 0) {
                    MdSingMarkerPosSet(i, &lbl_1_data_7A8[player->charNo + 14]);
                    obj->work[i] = 0;
                } else if (HuPadBtnDown[player->padNo] & PAD_BUTTON_A) {
                    if (lbl_1_bss_30 == 0 && player->charNo == 10) {
                        HuAudFXPlay(4);
                    } else {
                        CharFXPlay(player->charNo, 0x24B);
                        player->state = 1;
                        MdSingMarkerHide(i);
                        MdSingIconAOn(i, player->padNo);
                        MdSingPanelAnimSet((s16)player->charNo, 0, (s16)player->charNo, 1);
                        MdSingPanelAnimSet((s16)player->charNo, 2, (s16)player->charNo, 1);
                        fn_1_341B8(i, &lbl_1_data_7A8[player->charNo + 14], player->padNo);
                    }
                }
            }
        } else if (HuPadBtnDown[player->padNo] & PAD_BUTTON_B) {
            player->state = 0;
            MdSingMarkerShow(i, &lbl_1_data_7A8[player->charNo + 14], player->padNo);
            MdSingIconAOff(i);
            MdSingPanelAnimSet((s16)player->charNo, 0, (s16)player->charNo, 0);
            MdSingPanelAnimSet((s16)player->charNo, 2, (s16)player->charNo, 0);
        }
    }
    for (i = 0; i < 11; i++) {
        for (j = 0, player = lbl_1_bss_1308; j < 4; j++, player++) {
            if (player->com == 0 && player->charNo == i && player->state == 0) {
                break;
            }
        }
        if (j == 4) {
            MdSingCharModelRotReset(i);
        } else {
            MdSingCharModelSpin(i);
        }
    }
}

/* fn_1_C264 */
void MdSingCharSelInit(OMOBJ *obj)
{
    s16 i;
    MDSING_PLAYER *player;

    for (i = 0, player = lbl_1_bss_1308; i < 4; i++, player++) {
        if (player->com == 0 && player->state == 0) {
            lbl_1_data_AF4[player->charNo].owner = 1;
            MdSingMarkerShow(i, &lbl_1_data_7A8[player->charNo + 14], player->padNo);
        }
    }
    obj->work[0] = 10;
    obj->objFunc = MdSingCharSelMain;
    lbl_1_bss_24->mtnId[0] = 1;
}

/* fn_1_C4C8 */
void MdSingCharSelClose(OMOBJ *obj)
{
    s16 i;
    MDSING_PLAYER *player;

    for (i = 0, player = lbl_1_bss_1308; i < 4; i++, player++) {
        if (player->com == 0 && player->state == 0) {
            MdSingMarkerHide(i);
        }
    }
    for (i = 0; i < 11; i++) {
        MdSingCharModelRotReset(i);
    }
    obj->objFunc = NULL;
    lbl_1_bss_24->mtnId[0] = 1;
}

/* fn_1_C614 */
void MdSingCharSelReset(OMOBJ *obj)
{
    MDSING_PLAYER *player = lbl_1_bss_1308;

    player->state = 0;
    MdSingIconAOff(0);
    MdSingPanelAnimSet((s16)player->charNo, 0, (s16)player->charNo, 0);
    MdSingPanelAnimSet((s16)player->charNo, 2, (s16)player->charNo, 0);
    obj->objFunc = NULL;
    lbl_1_bss_24->mtnId[0] = 1;
}

/* fn_1_C724 */
void MdSingComCharSelMain(OMOBJ *obj)
{
    s16 i;
    s16 j;
    MDSING_PLAYER *player;

    for (i = 0, player = lbl_1_bss_1308; i < 4; i++, player++) {
        if (player->com != 1 || player->state == 1) {
            continue;
        }
        if (player->state == 0) {
            if (obj->work[0]++ <= 10) {
                break;
            }
            if (MdSingCursorMove(0, &player->charNo, (s16 (*)[9])lbl_1_data_AF4, 11) != 0) {
                MdSingMarkerPosSet(i, &lbl_1_data_7A8[player->charNo + 14]);
                obj->work[0] = 0;
                break;
            }
            if (HuPadBtnDown[0] & PAD_BUTTON_A) {
                if (lbl_1_bss_30 == 0 && player->charNo == 10) {
                    HuAudFXPlay(4);
                    break;
                }
                CharFXPlay(player->charNo, 0x24B);
                player->state = 1;
                player->comDif = 1;
                MdSingMarkerHide(i);
                MdSingIconAOn(i, 4);
                MdSingPanelAnimSet((s16)player->charNo, 0, (s16)player->charNo, 1);
                MdSingPanelAnimSet((s16)player->charNo, 2, (s16)player->charNo, 1);
                MdSingCursorEffSet(i, &lbl_1_data_7A8[player->charNo + 14], 4);
                for (j = 0; j < 4; j++) {
                    if (lbl_1_bss_1308[j].com == 1 && lbl_1_bss_1308[j].state == 0) {
                        break;
                    }
                }
                if (j != 4) {
                    obj->objFunc = MdSingCharSelInit;
                } else {
                    obj->objFunc = NULL;
                }
                break;
            }
            if (HuPadBtnDown[0] & PAD_BUTTON_B) {
                HuAudFXPlay(3);
                lbl_1_data_AF4[player->charNo].owner = -1;
                MdSingMarkerHide(i);
                for (j = 3; j >= 0; j--) {
                    if (lbl_1_bss_1308[j].com == 1 && lbl_1_bss_1308[j].state == 1) {
                        lbl_1_bss_1308[j].state = 0;
                        lbl_1_data_AF4[lbl_1_bss_1308[j].charNo].owner = -1;
                        MdSingIconAOff(j);
                        MdSingPanelAnimSet((s16)lbl_1_bss_1308[j].charNo, 0, (s16)lbl_1_bss_1308[j].charNo, 0);
                        MdSingPanelAnimSet((s16)lbl_1_bss_1308[j].charNo, 2, (s16)lbl_1_bss_1308[j].charNo, 0);
                        break;
                    }
                }
                if (j != -1) {
                    obj->objFunc = MdSingCharSelInit;
                } else {
                    obj->objFunc = NULL;
                }
            }
        }
        break;
    }
    for (i = 0; i < 11; i++) {
        if (player->charNo == i && player->state == 0) {
            MdSingCharModelSpin(i);
        } else {
            MdSingCharModelRotReset(i);
        }
    }
}

/* fn_1_CB8C */
void MdSingComCharSelInit(OMOBJ *obj)
{
    s16 i;
    s16 j;
    MDSING_PLAYER *player;

    for (i = 0, player = lbl_1_bss_1308; i < 4; i++, player++) {
        if (player->com == 1 && player->state == 0) {
            for (j = 0; j < 11; j++) {
                if (lbl_1_data_AF4[j].owner == -1) {
                    player->charNo = j;
                    lbl_1_data_AF4[j].owner = 1;
                    break;
                }
            }
            MdSingMarkerShow(i, &lbl_1_data_7A8[player->charNo + 14], 4);
            break;
        }
    }
    obj->work[0] = 10;
    obj->objFunc = MdSingComCharSelMain;
    lbl_1_bss_24->mtnId[0] = 1;
}

/* fn_1_CE2C */
void MdSingComCharSelClose(OMOBJ *obj)
{
    s16 i;
    MDSING_PLAYER *player;

    for (i = 0, player = lbl_1_bss_1308; i < 4; i++, player++) {
        if (player->com == 1 && player->state == 0) {
            lbl_1_data_AF4[player->charNo].owner = -1;
            MdSingMarkerHide(i);
            break;
        }
    }
    for (i = 0; i < 11; i++) {
        MdSingCharModelRotReset(i);
    }
    obj->objFunc = NULL;
    lbl_1_bss_24->mtnId[0] = 1;
}

/* fn_1_CF94 */
void MdSingCharSelOpen(OMOBJ *obj)
{
    s16 i;
    s16 j;
    s16 time;
    MDSING_PLAYER *player;
    MDSING_MODEL *charP;
    float value;

    if (obj->work[0] == 0) {
        for (i = 0; i < 11; i++) {
            MdSingPanelAnimSetAll(i, i);
            MdSingPanelAnimSet(i, 1, i, 2);
            MdSingPanelAnimSet(i, 3, i, 2);
            lbl_1_data_AF4[i].owner = -1;
        }
        if (lbl_1_bss_30 == 0) {
            MdSingPanelAnimSetAll(10, 11);
        }
        for (j = 0, player = lbl_1_bss_1308; j < 4; j++, player++) {
            player->state = 0;
            player->unk2 = 0;
            player->comDif = 0;
            player->charNo = j;
            player->padNo = j;
        }
    }
    for (i = 0; i < 11; i++) {
        time = obj->work[0];
        charP = &lbl_1_bss_E74[i];
        if (time == 0) {
            if (lbl_1_bss_3C == 0) {
                HuAudFXPlay(52);
                lbl_1_bss_3C = 1;
            }
            Hu3DModelPosSet(charP->mdlId, lbl_1_data_7A8[i + 14].x, lbl_1_data_7A8[i + 14].y, lbl_1_data_7A8[i + 14].z);
            Hu3DModelRotSet(charP->mdlId, 0.0f, 0.0f, 0.0f);
            Hu3DModelScaleSet(charP->mdlId, 0.0f, 0.0f, 0.0f);
            Hu3DModelAttrReset(charP->mdlId, 1);
        } else {
            lbl_1_bss_3C = 0;
        }
        value = MdSingLerp(-540.0f, 0.0f, time, 10.0f);
        Hu3DModelRotSet(charP->mdlId, 0.0f, value, 0.0f);
        value = MdSingLerp(0.0f, 1.25f, time, 10.0f);
        Hu3DModelScaleSet(charP->mdlId, value, value, 1.0f);
    }
    if (obj->work[0]++ > 10) {
        obj->objFunc = NULL;
        lbl_1_bss_24->mtnId[0] = 1;
    }
}

/* fn_1_D57C */
void MdSingCharSelOutB(OMOBJ *obj)
{
    s16 i;
    s16 j;
    for (i = 0; i < 11; i++) {
        for (j = 0; j < 4; j++) {
            if (i == lbl_1_bss_1308[j].charNo) {
                break;
            }
        }
        if (j == 4) {
            MdSingPanelSpinOut(i, obj->work[0], 10);
        }
    }
    if (obj->work[0] >= 10) {
        for (i = 0; i < 4; i++) {
            MdSingPanelMove((s16)lbl_1_bss_1308[i].charNo, obj->work[0] - 10, 10, &lbl_1_data_7A8[i + 25], 1.25f);
        }
    }
    if (obj->work[0]++ > 20) {
        obj->objFunc = NULL;
        lbl_1_bss_24->mtnId[0] = 1;
    }
}

/* fn_1_DE98 */
void MdSingPlayerHide(OMOBJ *obj)
{
    s16 i;
    MDSING_PLAYER *player;
    if (obj->work[0] == 0) {
        for (i = 0; i < 4; i++) {
            lbl_1_bss_CDC[i].x = 0.0f;
        }
    }
    for (i = 0, player = lbl_1_bss_1308; i < 4; i++, player++) {
        MdSingPanelSpinOut((s16)player->charNo, obj->work[0], 10);
    }
    if (obj->work[0]++ > 10) {
        obj->objFunc = NULL;
        lbl_1_bss_24->mtnId[0] = 1;
    }
}

/* fn_1_E290 */
void MdSingComModelOut(OMOBJ *obj)
{
    s16 i;
    if (obj->work[0] == 0) {
        for (i = 0; i < 4; i++) {
            lbl_1_bss_CDC[i].x = 0.0f;
        }
    }
    for (i = 0; i < 11; i++) {
        MdSingPanelSpinOut(i, obj->work[0], 10);
    }
    if (obj->work[0]++ > 10) {
        obj->objFunc = NULL;
        lbl_1_bss_24->mtnId[0] = 1;
    }
}

/* fn_1_E688 */
void MdSingBoardFocus(s16 no)
{
    MDSING_MODEL *mdl = &lbl_1_bss_E74[no + 11];
    HuVecF vec;
    Hu3DModelPosGet(mdl->mdlId, &vec);
    MdSingSmoothV(&vec, &lbl_1_data_7A8[no + 7], 5.0f);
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
    vec.y = vec.x = MdSingSmooth(vec.x, 2.25f, 5.0f);
    Hu3DModelScaleSetV(mdl->mdlId, &vec);
    Hu3DModelLayerSet(mdl->mdlId, 2);
}

/* fn_1_E9A8 */
void MdSingBoardUnfocus(s16 no)
{
    MDSING_MODEL *mdl = &lbl_1_bss_E74[no + 11];
    Hu3DModelPosSetV(mdl->mdlId, &lbl_1_data_7A8[no + 1]);
    Hu3DModelRotSet(mdl->mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(mdl->mdlId, 1.25f, 1.25f, 1.0f);
    mdl->time = 0;
    Hu3DModelLayerSet(mdl->mdlId, 1);
}

/* fn_1_EA7C */
void MdSingBoardSelUpdate(OMOBJ *obj)
{
    s16 i;
    if (obj->work[0]++ >= 10) {
        if (HuPadDStkRep[0] & PAD_BUTTON_LEFT) {
            lbl_1_bss_1340.boardNo--;
            if (lbl_1_bss_1340.boardNo < 0) {
                lbl_1_bss_1340.boardNo += 6;
            }
            obj->work[0] = 0;
            obj->work[1] = 0;
            MdSingDescFadeIn(lbl_1_bss_1340.boardNo);
            lbl_1_bss_C94[0] = 2.0f;
            if (lbl_1_data_AC8[0] == 1) {
                HuAudFXPlay(0);
            }
        }
        else if (HuPadDStkRep[0] & PAD_BUTTON_RIGHT) {
            lbl_1_bss_1340.boardNo++;
            if (lbl_1_bss_1340.boardNo >= 6) {
                lbl_1_bss_1340.boardNo -= 6;
            }
            obj->work[0] = 0;
            obj->work[1] = 1;
            MdSingDescFadeIn(lbl_1_bss_1340.boardNo);
            lbl_1_bss_C94[1] = 2.0f;
            if (lbl_1_data_AC8[1] == 1) {
                HuAudFXPlay(0);
            }
        }
    }
    for (i = 0; i < 6; i++) {
        if (i == lbl_1_bss_1340.boardNo) {
            MdSingBoardFocus(i);
        }
        else {
            MdSingBoardUnfocus(i);
        }
    }
}

/* fn_1_F15C */
void MdSingBoardSelStart(OMOBJ *obj)
{
    s16 i;
    for (i = 0; i < 6; i++) {
        lbl_1_bss_E74[i + 11].time = 0;
    }
    MdSingIconOpen(0, lbl_1_data_7A8, -240.0f, 0.0f);
    MdSingIconOpen(1, lbl_1_data_7A8, 240.0f, 0.0f);
    obj->work[0] = 10;
    obj->objFunc = MdSingBoardSelUpdate;
    lbl_1_bss_24->mtnId[0] = 1;
}

/* fn_1_F3C8 */
void MdSingBoardRotReset(OMOBJ *obj)
{
    s16 i;
    if (obj->work[0] == 0) {
        HuSprAttrSet(lbl_1_bss_1292[2], 0, 4);
        lbl_1_data_AC8[0] = 0;
        HuSprAttrSet(lbl_1_bss_1292[2], 1, 4);
        lbl_1_data_AC8[1] = 0;
    }
    for (i = 0; i < 6; i++) {
        lbl_1_bss_E74[i + 11].time = 0;
        MdSingPanelRotReset(i + 11, 0.0f, obj->work[0], 10);
    }
    if (obj->work[0]++ > 10) {
        obj->objFunc = NULL;
        lbl_1_bss_24->mtnId[0] = 1;
    }
}

/* fn_1_F6D0 */
void MdSingBoardAppear(OMOBJ *obj)
{
    s16 i;
    lbl_1_bss_1340.boardNo = 0;
    if (obj->work[0] == 0) {
        for (i = 0; i < 6; i++) {
            MdSingPanelAnimSetAll(i + 11, i + 12);
            if (lbl_1_data_912[i] == 0) {
                MdSingPanelAnimSet(i + 11, 2, 20, -1);
                MdSingPanelAnimSet(i + 11, 3, 20, -1);
            }
        }
    }
    for (i = 0; i < 6; i++) {
        MdSingPanelSpinIn(i + 11, obj->work[0], 10, &lbl_1_data_7A8[i + 1], 1.25f);
    }
    if (obj->work[0]++ > 10) {
        Hu3DZClearLayerSet(2);
        MdSingDescFadeIn(lbl_1_bss_1340.boardNo);
        obj->objFunc = NULL;
        lbl_1_bss_24->mtnId[0] = 1;
    }
}

/* fn_1_FCC8 */
void MdSingBoardSelWait(OMOBJ *obj)
{
    if (obj->work[0] == 0) {
        MdSingPicFadeOut();
    }
    if (obj->work[0]++ > 30) {
        obj->objFunc = NULL;
        lbl_1_bss_24->mtnId[0] = 1;
    }
}

/* fn_1_FD5C */
void MdSingBoardDecide(OMOBJ *obj)
{
    s16 i;
    HuVecF rot;
    for (i = 0; i < 6; i++) {
        if (i != lbl_1_bss_1340.boardNo) {
            MdSingPanelSpinOut(i + 11, obj->work[0], 10);
        }
    }
    if (obj->work[0] >= 10) {
        MdSingPanelMove(lbl_1_bss_1340.boardNo + 11, obj->work[0] - 10, 10, &lbl_1_data_7A8[13], 1.5f);
        Hu3DModelRotGet(lbl_1_bss_E74[lbl_1_bss_1340.boardNo + 11].mdlId, &rot);
        rot.y += 54.0f;
        Hu3DModelRotSetV(lbl_1_bss_E74[lbl_1_bss_1340.boardNo + 11].mdlId, &rot);
    }
    if (obj->work[0] == 20) {
        Hu3DLayerHookReset(2);
        fn_1_33FC0(&lbl_1_data_7A8[13]);
        HuAudFXPlay(0x49E);
        MdSingPicSet(lbl_1_bss_1340.boardNo);
        Hu3DModelAttrSet(lbl_1_bss_E74[lbl_1_bss_1340.boardNo + 11].mdlId, HU3D_ATTR_DISPOFF);
    }
    if (obj->work[0]++ > 90) {
        obj->objFunc = NULL;
        lbl_1_bss_24->mtnId[0] = 1;
    }
}

/* fn_1_10744 */
void MdSingMdlSpinHide(OMOBJ *obj)
{
    s16 i;
    s16 time;
    MDSING_MODEL *model;
    float value;

    if (obj->work[0] == 0) {
        OMOBJ *mainObj = lbl_1_bss_8;
        mainObj->work[2] = 2;
        mainObj->work[3] = 0;
    }
    for (i = 0; i < 6; i++) {
        time = obj->work[0];
        model = &lbl_1_bss_E74[(s16)(i + 11)];
        if (time == 0) {
            if (!lbl_1_bss_3C) {
                HuAudFXPlay(53);
                lbl_1_bss_3C = 1;
            }
            Hu3DModelPosGet(model->mdlId, &model->pos);
            Hu3DModelRotGet(model->mdlId, &model->rot);
            Hu3DModelScaleGet(model->mdlId, &model->scale);
        } else {
            lbl_1_bss_3C = 0;
        }
        value = MdSingLerp(model->rot.y, model->rot.y - 540.0f, time, 10.0f);
        Hu3DModelRotSet(model->mdlId, 0.0f, value, 0.0f);
        value = MdSingLerp(model->scale.x, 0.0f, time, 10.0f);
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

/* fn_1_10B18 */
void fn_1_10B18(OMOBJ *obj)
{
    s16 i;
    MDSING_PLAYER *player;

    HuSprGrpPosSet(lbl_1_bss_1292[1], 288.0f, 60.0f + obj->work[0] * 5);
    if (lbl_1_bss_1340.boardNo == 5) {
        for (i = 0, player = lbl_1_bss_1308; i < 4; i++, player++) {
            if (i == 0) {
                MdSingPanelMove((s16)player->charNo, obj->work[0], 10, &lbl_1_data_7A8[37], 1.25f);
            } else {
                lbl_1_bss_CDC[i].x = 0.0f;
                MdSingPanelSpinOut((s16)player->charNo, obj->work[0], 10);
            }
        }
    } else {
        for (i = 0, player = lbl_1_bss_1308; i < 4; i++, player++) {
            MdSingPanelMove((s16)player->charNo, obj->work[0], 10, &lbl_1_data_7A8[i + 29], 1.25f);
        }
    }
    if (obj->work[0]++ > 10) {
        obj->objFunc = NULL;
        lbl_1_bss_24->mtnId[0] = 1;
    }
}

/* fn_1_119E8 */
void fn_1_119E8(OMOBJ *obj)
{
    s16 i;
    s16 j;
    for (i = 0; i < 11; i++) {
        for (j = 0; j < 4; j++) {
            if (i == lbl_1_bss_1308[j].charNo) {
                break;
            }
        }
        if (j == 4) {
            MdSingPanelSpinOut(i, obj->work[0], 10);
        }
    }
    if (obj->work[0] >= 10) {
        for (i = 0; i < 4; i++) {
            MdSingPanelMove((s16)lbl_1_bss_1308[i].charNo, obj->work[0] - 10, 10, &lbl_1_data_7A8[i + 25], 1.25f);
        }
    }
    if (obj->work[0]++ > 20) {
        obj->objFunc = NULL;
        lbl_1_bss_24->mtnId[0] = 1;
    }
}

/* fn_1_1241C */
void fn_1_1241C(OMOBJ *obj)
{
    s16 i;
    s16 j;
    for (i = 0; i < 11; i++) {
        for (j = 0; j < 4; j++) {
            if (i == lbl_1_bss_1308[j].charNo) {
                break;
            }
        }
        if (j == 4) {
            MdSingPanelSpinOut(i, obj->work[0], 10);
        }
    }
    if (obj->work[0] >= 10) {
        for (i = 0; i < 4; i++) {
            MdSingPanelMove((s16)lbl_1_bss_1308[i].charNo, obj->work[0] - 10, 10, &lbl_1_data_7A8[i + 25], 1.25f);
        }
    }
    if (obj->work[0]++ > 20) {
        obj->objFunc = NULL;
        lbl_1_bss_24->mtnId[0] = 1;
    }
}

/* fn_1_12E68 */
void fn_1_12E68(OMOBJ *obj)
{
    s16 i;
    MDSING_PLAYER *player;

    HuSprGrpPosSet(lbl_1_bss_1292[1], 288.0f, 60.0f + obj->work[0] * 5);
    if (lbl_1_bss_1340.boardNo == 5) {
        for (i = 0, player = lbl_1_bss_1308; i < 4; i++, player++) {
            if (i == 0) {
                MdSingPanelMove((s16)player->charNo, obj->work[0], 10, &lbl_1_data_7A8[37], 1.25f);
            } else {
                lbl_1_bss_CDC[i].x = 0.0f;
                MdSingPanelSpinOut((s16)player->charNo, obj->work[0], 10);
            }
        }
    } else {
        for (i = 0, player = lbl_1_bss_1308; i < 4; i++, player++) {
            MdSingPanelMove((s16)player->charNo, obj->work[0], 10, &lbl_1_data_7A8[i + 29], 1.25f);
        }
    }
    if (obj->work[0]++ > 10) {
        obj->objFunc = NULL;
        lbl_1_bss_24->mtnId[0] = 1;
    }
}

/* fn_1_13D38 */
void fn_1_13D38(OMOBJ *obj)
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
    if (num >= lbl_1_bss_1340.playerNum) {
        if (obj->work[0]++ > 10) {
            if (HuPadDStkRep[0] & PAD_BUTTON_LEFT) {
                lbl_1_bss_1340.playerNum--;
                if (lbl_1_bss_1340.playerNum < numMin) {
                    lbl_1_bss_1340.playerNum = num;
                }
                obj->work[0] = 0;
                obj->work[1] = 0;
                MdSingIconPush(4);
            } else if (HuPadDStkRep[0] & PAD_BUTTON_RIGHT) {
                lbl_1_bss_1340.playerNum++;
                if (lbl_1_bss_1340.playerNum >= num + 1) {
                    lbl_1_bss_1340.playerNum = numMin;
                }
                obj->work[0] = 0;
                obj->work[1] = 1;
                MdSingIconPush(5);
            }
            if (num == numMin) {
                obj->work[0] = 12;
                if (obj->work[3] == 1) {
                    obj->work[3] = 0;
                    MdSingIconClose(4);
                    MdSingIconClose(5);
                }
            } else if (obj->work[3] == 0) {
                obj->work[3] = 1;
                MdSingIconOpen(4, lbl_1_data_7A8, -180.0f, 0.0f);
                MdSingIconOpen(5, lbl_1_data_7A8, 180.0f, 0.0f);
            }
        }
    } else {
        lbl_1_bss_1340.playerNum = num;
        obj->work[0] = 0;
        obj->work[1] = 0;
    }
    if (obj->work[0] <= 10) {
        for (i = 0; i < 4; i++) {
            if (obj->work[1] != 0) {
                if (i < lbl_1_bss_1340.playerNum) {
                    MdSingPanelFlip(i + 17, 0, 19, obj->work[0], 10, 1);
                } else {
                    MdSingPanelFlip(i + 17, 0, 18, obj->work[0], 10, 1);
                }
            } else {
                if (i < lbl_1_bss_1340.playerNum) {
                    MdSingPanelFlip(i + 17, 0, 19, obj->work[0], 10, -1);
                } else {
                    MdSingPanelFlip(i + 17, 0, 18, obj->work[0], 10, -1);
                }
            }
        }
    }
}

/* fn_1_14DA8 */
void MdSingRuleSelectStart(OMOBJ *obj)
{
    HuVecF pos;

    Hu3DModelPosGet(lbl_1_bss_E74[lbl_1_bss_1340.boardNo + 21].mdlId, &pos);
    MdSingIconOpen(2, &pos, 0.0f, -65.0f);
    MdSingIconOpen(3, &pos, 0.0f, 65.0f);
    pos.x = 0.0f;
    MdSingIconOpen(4, &pos, -220.0f, 0.0f);
    MdSingIconOpen(5, &pos, 220.0f, 0.0f);
    obj->work[0] = 10;
    obj->objFunc = fn_1_13D38;
    lbl_1_bss_24->mtnId[0] = 1;
}

/* fn_1_15198 */
void MdSingRuleSelectEnd(OMOBJ *obj)
{
    MdSingIconClose(2);
    MdSingIconClose(3);
    MdSingIconClose(4);
    MdSingIconClose(5);
    obj->objFunc = NULL;
    MdSingPanelStatSet(1);
}

/* fn_1_15280 */
void MdSingPlayerNumOpenExec(OMOBJ *obj)
{
    s16 numMin = 1;
    s16 i;
    for (i = 0; i < 4; i++) {
        MdSingPanelSpinIn(i + 17, obj->work[0], 10, &lbl_1_data_7A8[i + 33], 1.25f);
    }
    if (obj->work[0] == 0) {
        for (i = 0, lbl_1_bss_1340.playerNum = 0; i < 4; i++) {
            if (HuPadStatGet(i) == 0) {
                lbl_1_bss_1340.playerNum++;
            }
        }
        if (lbl_1_bss_1340.playerNum < numMin) {
            lbl_1_bss_1340.playerNum = numMin;
        }
        for (i = 0; i < 4; i++) {
            if (i < lbl_1_bss_1340.playerNum) {
                MdSingPanelAnimSetAll(i + 17, 19);
            } else {
                MdSingPanelAnimSetAll(i + 17, 18);
            }
        }
    }
    for (i = 0; i < 4; i++) {
        MdSingPanelSpinIn(i + 17, obj->work[0], 10, &lbl_1_data_7A8[i + 33], 1.25f);
    }
    if (obj->work[0]++ > 10) {
        obj->objFunc = NULL;
        lbl_1_bss_24->mtnId[0] = 1;
    }
}

/* fn_1_15AC4 */
void fn_1_15AC4(OMOBJ *obj)
{
    s16 i;
    s16 j;
    for (i = 0; i < 11; i++) {
        for (j = 0; j < 4; j++) {
            if (i == lbl_1_bss_1308[j].charNo) {
                break;
            }
        }
        if (j == 4) {
            MdSingPanelSpinOut(i, obj->work[0], 10);
        }
    }
    if (obj->work[0] >= 10) {
        for (i = 0; i < 4; i++) {
            MdSingPanelMove((s16)lbl_1_bss_1308[i].charNo, obj->work[0] - 10, 10, &lbl_1_data_7A8[i + 25], 1.25f);
        }
    }
    if (obj->work[0]++ > 20) {
        obj->objFunc = NULL;
        lbl_1_bss_24->mtnId[0] = 1;
    }
}

/* fn_1_164A8 */
void fn_1_164A8(OMOBJ *obj)
{
    s16 i;
    s16 j;
    for (i = 0; i < 11; i++) {
        for (j = 0; j < 4; j++) {
            if (i == lbl_1_bss_1308[j].charNo) {
                break;
            }
        }
        if (j == 4) {
            MdSingPanelSpinOut(i, obj->work[0], 10);
        }
    }
    if (obj->work[0] >= 10) {
        for (i = 0; i < 4; i++) {
            MdSingPanelMove((s16)lbl_1_bss_1308[i].charNo, obj->work[0] - 10, 10, &lbl_1_data_7A8[i + 25], 1.25f);
        }
    }
    if (obj->work[0]++ > 20) {
        obj->objFunc = NULL;
        lbl_1_bss_24->mtnId[0] = 1;
    }
}

/* fn_1_16E70 */

/* fn_1_1750C */
void MdSingAllKill(void)
{
    MdSingStageKill(lbl_1_bss_4);
    MdSingPicKill(lbl_1_bss_8);
    MdSingHostKill(lbl_1_bss_C);
    MdSingHostKill(lbl_1_bss_10);
    MdSingCharMdlKill(lbl_1_bss_10);
    MdSingInfoWinKill();
    MdSingMarkerObjKill(lbl_1_bss_18[0]);
    MdSingParticleKill();
    MdSingPanelKill();
    MdSingWinKill();
    MdSingLightKill();
    MdSingCameraKill();
}

/* fn_1_1791C */
void MdSingExitWait(OMOBJ *obj)
{
    if (!WipeCheck()) {
        MdSingAllKill();
        omOvlReturnEx(1, 1);
    }
}

/* fn_1_17958 */
void MdSingExitCheck(OMOBJ *obj)
{
    if (omSysExitReq) {
        WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 60);
        obj->objFunc = MdSingExitWait;
    }
}

/* fn_1_179B0 */
void MdSingExitExec(void)
{
    s16 result = 0;
    result = fn_1_20624(0);
    if (lbl_1_data_320[0] != -1) {
        HuAudSStreamFadeOut(lbl_1_data_320[0], 1000);
        lbl_1_data_320[0] = -1;
    }
    switch (result) {
        case 0:
        case 1:
            WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 60);
            while (WipeCheck()) {
                HuPrcVSleep();
            }
            break;
        case 2:
            WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 60);
            while (WipeCheck()) {
                HuPrcVSleep();
            }
            break;
    }
    MdSingAllKill();
    if (result == 2) {
        MdSingOvlGoto();
    } else if (result == 1) {
        MdSingARamDump();
    } else {
        MdSingARamFreeReturn();
        omOvlReturnEx(1, 1);
    }
    HuPrcEnd();
    while (1) {
        HuPrcVSleep();
    }
}

/* fn_1_17D38 */
void MdSingInit(void)
{
    lbl_1_bss_0 = omInitObjMan(27, 0x2000);
    omGameSysInit(lbl_1_bss_0);
    MdSingCameraInit(fn_1_18DB0);
    MdSingLightInit();
    MdSingWinInit();
    MdSingShadowInit();
    MdSingSprInit();
    MdSingPanelInit();
    fn_1_33264(lbl_1_bss_0);
    lbl_1_bss_4 = omAddObjEx(lbl_1_bss_0, 0x1000, 16, 16, -1, MdSingStageCreate);
    lbl_1_bss_8 = omAddObjEx(lbl_1_bss_0, 0x1000, 16, 16, -1, MdSingPicCreate);
    lbl_1_bss_C = omAddObjEx(lbl_1_bss_0, 0x1000, 16, 16, -1, MdSingHostBCreate);
    lbl_1_bss_10 = omAddObjEx(lbl_1_bss_0, 0x1000, 16, 32, -1, MdSingCharMdlCreate);
    lbl_1_bss_14 = omAddObjEx(lbl_1_bss_0, 0x1000, 16, 16, -1, MdSingMarkUpdate);
    lbl_1_bss_18[0] = omAddObjEx(lbl_1_bss_0, 0x1000, 16, 16, -1, MdSingMarkerObjInit);
    HuPrcChildCreate(MdSingExitExec, 0x3000, 0x3000, 0, lbl_1_bss_0);
}

/* fn_1_188C0 */
void MdSingRetryProc(void)
{
    OMOVLHIS *his;
    HuPrcVSleep();
    OSReport("\n-----===== retry setting ok!! =====-----\n\n");
    MdSingOvlGoto();
    HuPrcEnd();
    while (1) {
        HuPrcVSleep();
    }
}

/* fn_1_18A18 */
void MdSingRetryInit(void)
{
    lbl_1_bss_0 = omInitObjMan(27, 0x2000);
    fn_1_193B0();
    MdSingGameWorkSet();
    lbl_1_bss_34 = 1;
    OSReport("\n-----===== retry setting!! =====-----\n\n");
    HuPrcChildCreate(MdSingRetryProc, 0x3000, 0x3000, 0, lbl_1_bss_0);
}

/* fn_1_18A98 */
void MdSingDataClose(void)
{
    HuDataDirCloseAll();
}

/* ObjectSetup */
void ObjectSetup(void)
{
    s16 charNo;
    s16 stat;
    OSReport("\n-----===== MARIO PARTY 6 :: SINGLE MODE =====-----\n\n");
    lbl_1_bss_28 = omovlevtno;
    lbl_1_bss_2C = omovlstat;
    stat = GwPlayer[0].mgCoinBonus;
    OSReport("%d - stat %d\n", lbl_1_bss_28, stat);
    if (lbl_1_bss_28 == 1) {
        charNo = GwPlayer[0].mgCoinBonus;
        if (charNo == 0) {
            MdSingRetryInit();
            return;
        }
    }
    HuDataDirCloseAll();
    MdSingARamFree();
    MdSingUnlockInit();
    MdSingInit();
}

#include "../src/REL/mdsingdll/mdsing_part2.c"
/* @@END@@ */
