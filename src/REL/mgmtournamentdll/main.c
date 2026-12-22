/* text 0xD544-0xE378, .rodata 0x1F0-0x228, .data 0x848-0x898, .bss 0x128-0x130: ObjectSetup and the main process */
#define _MATH_H
#include "humath.h"
#include "REL/mgmtournamentdll/mgmtournament.h"
#include "game/audio.h"
#include "game/flag.h"
#include "game/gamework.h"
#include "game/mgdata.h"
#include "game/process.h"
#include "game/wipe.h"
#include "string.h"

/* frandmod is called unprototyped */
int frandmod();
/* Retail passes an argument the DOL function ignores */
void SLSaveModeExec();

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

OMOBJMAN *lbl_1_bss_12C;
s16 lbl_1_bss_128;

s32 lbl_1_data_848 = -1;
s32 lbl_1_data_84C = -1;
s32 lbl_1_data_850 = -1;
s32 lbl_1_data_854 = -1;
s32 lbl_1_data_858 = -1;

void ObjectSetup(void)
{
    lbl_1_bss_12C = omInitObjMan(100, 0x2000);
    MgModeSubMode = 0;
    fn_1_E9C();
    HuPrcChildCreate(fn_1_DC28, 100, 0x3000, 0, lbl_1_bss_12C);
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

void fn_1_D69C(void)
{
    HuVecF camPos;
    HuVecF camTarget;
    HuVecF camUp;
    u8 mgList[101];
    s16 i;
    s16 j;
    s16 no;
    OMOVLHIS *his;
    s16 mgNum;
    s16 k;
    s16 score;

    his = omOvlHisGet(0);
    if (his->evtno == 0) {
        MgModeSubMode = 1;
        MgModeScore[0] = MgModeScore[1] = MgModeScore[2] = MgModeScore[3] = -1;
        MgGameNo = 0;
        memset(MgModeWork, 255, 256);
        MgModeWork[0] = 0;
        MgModePlayNum = 0;
        for (i = 0; i < 4; i++) {
            MgBattleOrder[i] = i;
        }
        memset(MgModeWorkInt, 0, 64);
        memset(MgModeWorkFloat, 0, 64);
        for (i = 0, j = 0; MgDataTbl[i].ovl != 0xFFFF; i++) {
            no = i + 601;
            if (GWMgUnlockGet(no) && MgDataTbl[i].type == 6) {
                MgModeWork[j] = i;
                j++;
            }
        }
        for (i = 0, mgNum = 0; i < 101; i++) {
            mgList[i] = MgModeWork[i];
            if (MgModeWork[i] != 0xFF) {
                mgNum++;
            }
        }
        /* shuffle the unlocked list */
        k = 0;
        for (no = mgNum; no > 0; no--) {
            i = frandmod(no);
            for (j = 0; j < mgNum; j++) {
                if (mgList[j] != 0xFF) {
                    if (i == 0) {
                        MgModeWork[k] = mgList[j];
                        mgList[j] = 0xFF;
                        k++;
                        break;
                    }
                    i--;
                }
            }
        }
    } else {
        MgModeSubMode = his->evtno;
    }
    _SetFlag(FLAG_INST_MG_MODE);
    i = Hu3DGLightCreate(0.0f, 1000.0f, 1000.0f, 0.0f, -1.0f, -0.5f, 255, 255, 255);
    Hu3DGLightInfinitytSet(i);
    Hu3DShadowCreate(30.0f, 20.0f, 12000.0f);
    camPos.x = 0.0f;
    camPos.y = 3450.0f;
    camPos.z = 2850.0f;
    camUp.x = 0.0f;
    camUp.y = 1.0f;
    camUp.z = -0.25f;
    camTarget.x = 0.0f;
    camTarget.y = -1550.0f;
    camTarget.z = 1600.0f;
    Hu3DShadowPosSet(&camPos, &camUp, &camTarget);
    Hu3DShadowTPLvlSet(0.6f);
    fn_1_2E28();
    fn_1_1A8C();
    fn_1_5154();
    fn_1_74BC();
    if (his->evtno != 0) {
        for (i = 0; i < 4; i++) {
            score = GwPlayer[i].mgCoinBonus;
            MgModeWorkInt[i + 8] = score;
        }
        MgModePlayNum++;
        if (MgModeWork[MgModePlayNum] == 0xFF) {
            MgModePlayNum = 0;
        }
        fn_1_3E04();
        fn_1_7924();
        fn_1_FE8();
        fn_1_3F8C();
        fn_1_5590();
    }
    fn_1_B57C();
    lbl_1_data_848 = HuAudSStreamPlay(54);
    WipeCreate(WIPE_MODE_IN, WIPE_TYPE_NORMAL, 50);
    WipeWait();
}

/* Quit: back to the previous menu */
void fn_1_DBB0(void)
{
    fn_1_7F0();
    WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 50);
    WipeWait();
    fn_1_B80C();
    fn_1_824();
    fn_1_4A1C();
    fn_1_1BA0();
    fn_1_1134();
    _ClearFlag(FLAG_INST_MG_MODE);
    SLSaveModeExec(0);
    omOvlReturnEx(1, 1);
    HuPrcEnd();
    while (1) {
        HuPrcVSleep();
    }
}

/* The main process. It returns after every state: the process entry is its own return address, so HuPrcCall starts it again */
void fn_1_DC28(void)
{
    s16 result;
    OMOVLHIS *his;

    his = omOvlHisGet(0);
    switch (MgModeSubMode) {
        case 0:
            fn_1_D69C();
            break;
        case 1:
            fn_1_1138();
            fn_1_1D74();
            fn_1_A6B4();
            MgModeSubMode = 2;
            break;
        case 2:
            fn_1_143C(1, 90);
            fn_1_5740(1, 90);
            HuPrcSleep(90);
            fn_1_5740(2, 90);
            HuPrcSleep(90);
            fn_1_AB48();
            fn_1_1E80();
            fn_1_3E04();
            fn_1_AD50();
            HuPrcVSleep();
            MgModeSubMode = 3;
            break;
        case 3:
            fn_1_B014();
            fn_1_13A4(60);
            fn_1_57E0(90);
            HuPrcSleep(90);
            fn_1_5A44(60);
            fn_1_1F90();
        case 4:
            fn_1_34F0();
            fn_1_B2E0();
            HuPrcSleep(76);
            MgModeSubMode = 5;
            break;
        case 5:
            fn_1_B850();
            MgModeSubMode = 6;
            HuPrcSleep(25);
            break;
        case 6:
            fn_1_64A8();
            result = fn_1_2128();
            if (result < 0) {
                HuAudSStreamFadeOut(lbl_1_data_848, 1000);
                fn_1_DBB0();
            } else if (result == 2) {
                fn_1_6D78();
                MgModeSubMode = 9;
                fn_1_818C();
                omOvlHisChg(0, his->ovl, MgModeSubMode, his->stat);
                fn_1_7F0();
                HuAudSStreamFadeOut(lbl_1_data_848, 1000);
                WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 50);
                WipeWait();
                fn_1_B80C();
                fn_1_824();
                omOvlReturnEx(0, 1);
                while (1) {
                    HuPrcVSleep();
                }
            } else if (result > 0) {
                MgModeSubMode = 8;
            } else {
                MgModeSubMode = 7;
            }
            break;
        case 7: {
            int mgNo;
            MgModeSubMode = 9;
            fn_1_818C();
            omOvlHisChg(0, his->ovl, MgModeSubMode, his->stat);
            fn_1_7F0();
            HuAudSStreamFadeOut(lbl_1_data_848, 1000);
            WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 50);
            WipeWait();
            GWMgInstDispSet(FALSE);
            mgNo = MgModeWork[MgModePlayNum] + 601;
            GWMgUnlockSet(mgNo);
            GwSystem.mgNo = mgNo - 601;
            if (lbl_1_bss_128) {
                GWMgTimeSet(1);
            } else {
                GWMgTimeSet(0);
            }
            fn_1_B80C();
            fn_1_824();
            omOvlCallEx(4, 1, 0, 0);
            while (1) {
                HuPrcVSleep();
            }
        }
        case 8: {
            int mgNo;
            MgModeSubMode = 9;
            fn_1_818C();
            omOvlHisChg(0, his->ovl, MgModeSubMode, his->stat);
            fn_1_7F0();
            HuAudSStreamFadeOut(lbl_1_data_848, 1000);
            WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 50);
            WipeWait();
            GWMgInstDispSet(TRUE);
            mgNo = MgModeWork[MgModePlayNum] + 601;
            GWMgUnlockSet(mgNo);
            GwSystem.mgNo = mgNo - 601;
            if (lbl_1_bss_128) {
                GWMgTimeSet(1);
            } else {
                GWMgTimeSet(0);
            }
            fn_1_B80C();
            fn_1_824();
            omOvlCallEx(4, 1, 0, 0);
            while (1) {
                HuPrcVSleep();
            }
        }
        case 9:
            MgModeSubMode = 10;
            break;
        case 10:
            result = fn_1_BAD4();
            if (result > 0) {
                MgModeSubMode = 12;
            } else if (result < 0) {
                MgModeSubMode = 4;
            } else {
                MgModeSubMode = 11;
            }
            break;
        case 11:
            MgModeSubMode = 3;
            break;
        case 12:
            fn_1_143C(11, 60);
            fn_1_5740(13, 90);
            HuPrcSleep(90);
            fn_1_5740(14, 50);
            HuPrcSleep(50);
            fn_1_2948();
            MgModeSubMode = 13;
            HuPrcVSleep();
            break;
        case 13:
            fn_1_CF6C();
            MgModeSubMode = 14;
            HuPrcVSleep();
            break;
        case 14:
            HuPrcSleep(25);
            MgModeSubMode = -1;
            result = fn_1_2BA0();
            if (lbl_1_data_854 >= 0) {
                HuAudFXStop(lbl_1_data_854);
                lbl_1_data_854 = -1;
            }
            HuAudSStreamFadeOut(lbl_1_data_84C, 1000);
            if (result) {
                fn_1_7F0();
                WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 50);
                WipeWait();
                fn_1_B80C();
                fn_1_824();
                fn_1_4A1C();
                _ClearFlag(FLAG_INST_MG_MODE);
                SLSaveModeExec(0);
                omOvlHisChg(0, his->ovl, 0, 0);
                omOvlReturnEx(0, 1);
                while (1) {
                    HuPrcVSleep();
                }
            }
            break;
        default:
            fn_1_DBB0();
            break;
    }
}
