/* text 0x112B8-0x12A88, .rodata 0x290-0x2E0, .data 0xAC8-0xADC, .bss 0xAF8-0xB04: ObjectSetup (inlined into
   _prolog), the setup and the main state machine. */
/* frandmod is called unprototyped: game/frand.h stays out of this file */
/* Retail does not carry math.h's sqrtf statics in this file's .rodata:
 * keep include/math.h out and declare what this file uses. */
#define _MATH_H
#define M_PI 3.141592653589793
double atan2(double y, double x);
#include "REL/mgmbingodll/mgmbingo.h"
#include "game/audio.h"
#include "game/data.h"
#include "game/flag.h"
#include "game/gamework.h"
#include "game/hsfex.h"
#include "game/memory.h"
#include "game/process.h"
#include "game/wipe.h"
#include "humath.h"
#include "string.h"
#include "datadir_enum.h"
/* called with an argument it does not take */
#define SLSaveModeExec SLSaveModeExec_proto
#include "game/saveload.h"
#undef SLSaveModeExec
void SLSaveModeExec();

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

OMOBJMAN *lbl_1_bss_B00;
s16 lbl_1_bss_AFC; /* the next minigame's time of day */
HU3D_MODELID lbl_1_bss_AFA;
s16 lbl_1_bss_AF8;

static inline void MgNoSet(s32 mgNo)
{
    GWMgUnlockSet(mgNo);
    GwSystem.mgNo = mgNo - 601;
}

static inline s16 MgCoinBonusGet(s16 playerNo)
{
    return GwPlayer[playerNo].mgCoinBonus;
}

/* stream and sound effect numbers */
s32 lbl_1_data_AC8 = -1;
s32 lbl_1_data_ACC = -1;
s32 lbl_1_data_AD0 = -1;
s32 lbl_1_data_AD4 = -1;
s32 lbl_1_data_AD8 = -1;

void ObjectSetup(void)
{
    lbl_1_bss_B00 = omInitObjMan(100, 0x2000);
    MgModeSubMode = 0;
    fn_1_E9C();
    HuPrcChildCreate(fn_1_1217C, 100, 0x3000, 0, lbl_1_bss_B00);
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

void fn_1_11410(void)
{
    u8 mgTbl[100];
    HuVecF pos;
    HuVecF target;
    HuVecF up;
    s16 i;
    s16 num;
    s16 mgNo; /* also the "may be played" flag and a counter */
    s16 outNum;
    s16 maxNum;
    OMOVLHIS *his = omOvlHisGet(0);

    if (his->evtno == 0) {
        MgModeSubMode = 1;
        memset(MgModeScore, 0, sizeof(MgModeScore));
        MgGameNo = 2;
        memset(MgModeWork, 255, sizeof(MgModeWork));
        MgModeWork[0] = 0;
        MgModePlayNum = 0;
        for (i = 0; i < 4; i++) {
            MgBattleOrder[i] = i;
        }
        memset(MgModeWorkInt, 0, sizeof(MgModeWorkInt));
        memset(MgModeWorkFloat, 0, sizeof(MgModeWorkFloat));
        for (i = 0, num = 0; MgDataTbl[i].ovl != 0xFFFF; i++) {
            mgNo = i + 601;
            if (GWMgUnlockGet(mgNo) && MgDataTbl[i].type == MG_TYPE_4P) {
                mgNo = TRUE;
                if (MgDataTbl[i].flag & MG_FLAG_MIC) {
                    mgNo = FALSE;
                }
                if (i == 21) {
                    mgNo = FALSE;
                }
                if (mgNo) {
                    MgModeWork[num] = i;
                    num++;
                }
            }
        }
        for (i = 0, maxNum = 0; i < 100; i++) {
            mgTbl[i] = MgModeWork[i];
            if (MgModeWork[i] != 255) {
                maxNum++;
            }
        }
        outNum = 0;
        for (mgNo = maxNum; mgNo > 0; mgNo--) {
            i = frandmod(mgNo);
            for (num = 0; num < maxNum; num++) {
                if (mgTbl[num] != 255) {
                    if (i == 0) {
                        MgModeWork[outNum] = mgTbl[num];
                        mgTbl[num] = 255;
                        outNum++;
                        break;
                    }
                    i--;
                }
            }
        }
    } else {
        MgModeSubMode = his->evtno;
    }
    _SetFlag(0x30001);
    Hu3DBGColorSet(0, 0, 0);
    i = Hu3DGLightCreate(0.0f, 1000.0f, 1000.0f, 0.0f, -1.0f, -0.5f, 255, 255, 255);
    Hu3DGLightInfinitytSet(i);
    Hu3DShadowCreate(35.0f, 1000.0f, 5000.0f);
    pos.x = 0.0f;
    pos.y = 3500.0f;
    pos.z = -250.0f;
    up.x = 0.0f;
    up.y = 1.0f;
    up.z = -0.25f;
    target.x = 0.0f;
    target.y = 2100.0f;
    target.z = 0.0f;
    Hu3DShadowPosSet(&pos, &up, &target);
    Hu3DShadowTPLvlSet(0.6f);
    if (his->evtno != 0) {
        for (i = 0; i < 4; i++) {
            MgModeScore[i] = MgCoinBonusGet(i);
            if (MgModeScore[i] < 10) {
                MgModeScore[i] = 0;
            }
            if (MgModeScore[i] >= 10) {
                MgModeScore[i] = 10;
            }
        }
        MgModePlayNum++;
        if (MgModeWork[MgModePlayNum] == 255) {
            MgModePlayNum = 0;
        }
        MgModeWorkInt[15]++;
        if (MgModeWorkInt[15] >= 1005) {
            MgModeWorkInt[15] -= 1000;
        }
    }
    if (frandmod(2)) {
        lbl_1_bss_AFC = 1;
    } else {
        lbl_1_bss_AFC = 0;
    }
    fn_1_1720();
    fn_1_10548();
    fn_1_3B6C();
    fn_1_4300(his->evtno);
    fn_1_C168();
    fn_1_EE74();
    if (his->evtno != 0) {
        fn_1_C578();
    }
    fn_1_11A60();
    fn_1_90F4();
    lbl_1_data_AC8 = HuAudSStreamPlay(55);
    WipeCreate(WIPE_MODE_IN, 0, 50);
    fn_1_799C(TRUE);
    HuPrcVSleep();
    fn_1_799C(FALSE);
    while (WipeCheck()) {
        HuPrcVSleep();
    }
}

void fn_1_11A60(void)
{
    HuVecF pos;
    s32 mgNo;

    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    mgNo = 0;
    if (MgModePlayNum == 0) {
        mgNo = MgModeWork[MgModePlayNum];
    } else {
        mgNo = MgModeWork[MgModePlayNum - 1];
    }
    lbl_1_bss_AFA = fn_1_0(0, 0, &pos); /* mgNo is not used */
    Hu3DModelScaleSet(lbl_1_bss_AFA, 0.0f, 0.0f, 0.0f);
    fn_1_11B5C();
}

void fn_1_11B5C(void)
{
    u8 mgTbl[11];
    s16 i;
    s16 j;
    s16 num;
    u8 mgNo;

    lbl_1_bss_AF8 = 1;
    memset(mgTbl, 255, sizeof(mgTbl));
    num = 0;
    for (i = 0; i < 10 && MgModeWork[i] != 255; i++) {
        mgTbl[i] = MgModeWork[i];
        num++;
    }
    for (i = 0; i < num && mgTbl[i] != 255; i++) {
        for (j = i + 1; j < num && mgTbl[j] != 255; j++) {
            if (frandmod(100) < 50) {
                mgNo = mgTbl[i];
                mgTbl[i] = mgTbl[j];
                mgTbl[j] = mgNo;
            }
        }
    }
    HuPrcVSleep();
    if (num >= 5) {
        fn_1_2A4(5, mgTbl);
    } else {
        fn_1_2A4(num, mgTbl);
    }
    HuPrcVSleep();
}

void fn_1_11CE8(void)
{
    if (lbl_1_bss_AF8 != 0) {
        fn_1_4F8();
    }
    lbl_1_bss_AF8 = 0;
}

void fn_1_11D2C(void)
{
    HuVecF pos;
    float scale;
    s16 time;

    HuPrcVSleep();
    pos.x = 0.0f;
    pos.y = 18.0f;
    pos.z = -250.0f;
    VECAdd(&Hu3DCamera[0].pos, &pos, &pos);
    Hu3DModelPosSetV(lbl_1_bss_AFA, &pos);
    VECSubtract(&Hu3DCamera[0].pos, &Hu3DCamera[0].target, &pos);
    scale = HuAtan(-pos.y, pos.z);
    pos.y = HuAtan(pos.x, pos.z);
    pos.x = scale;
    pos.z = 0.0f;
    Hu3DModelRotSetV(lbl_1_bss_AFA, &pos);
    scale = 0.0f;
    Hu3DModelScaleSet(lbl_1_bss_AFA, scale, scale, scale);
    HuPrcVSleep();
    fn_1_43C();
    HuPrcVSleep();
    HuAudFXPlay(1212);
    while (scale < 0.12f) {
        Hu3DModelScaleSet(lbl_1_bss_AFA, scale, scale, scale);
        scale += 0.012f;
        if (scale >= 0.12f) {
            scale = 0.12f;
        }
        HuPrcVSleep();
    }
    Hu3DModelScaleSet(lbl_1_bss_AFA, 0.12f, 0.12f, 0.12f);
    HuPrcVSleep();
    lbl_1_data_AD0 = HuAudFXPlay(1213);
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
    fn_1_11CE8();
    if (lbl_1_data_AD0 >= 0) {
        HuAudFXStop(lbl_1_data_AD0);
    }
    lbl_1_data_AD0 = -1;
    HuAudFXPlay(1214);
    fn_1_5E0(MgModeWork[MgModePlayNum], lbl_1_bss_AFC);
    fn_1_6F4();
    HuPrcVSleep();
}

/* Quit: back to the previous menu */
void fn_1_12038(void)
{
    fn_1_7F0();
    HuAudSStreamFadeOut(lbl_1_data_AC8, 1000);
    WipeCreate(WIPE_MODE_OUT, 0, 60);
    while (WipeCheck()) {
        HuPrcVSleep();
    }
    fn_1_11CE8();
    fn_1_824();
    fn_1_1970();
    fn_1_1088();
    _ClearFlag(0x30001);
    SLSaveModeExec(0);
    omOvlReturnEx(1, TRUE);
    HuPrcEnd();
    while (1) {
        HuPrcVSleep();
    }
}

/* the same without the music */
void fn_1_120E4(void)
{
    fn_1_7F0();
    WipeCreate(WIPE_MODE_OUT, 0, 60);
    while (WipeCheck()) {
        HuPrcVSleep();
    }
    fn_1_11CE8();
    fn_1_824();
    fn_1_1970();
    fn_1_1088();
    _ClearFlag(0x30001);
    SLSaveModeExec(0);
    omOvlReturnEx(1, TRUE);
    HuPrcEnd();
    while (1) {
        HuPrcVSleep();
    }
}

/* one step of the state machine: the process restarts it when it returns */
void fn_1_1217C(void)
{
    s16 result;
    s16 otherF = FALSE;
    OMOVLHIS *his = omOvlHisGet(0);

    if (MgModeSubMode == 0) {
        fn_1_11410();
    } else if (MgModeSubMode == 1) {
        fn_1_108C(1, 1);
        HuAudFXPlay(1261);
        fn_1_4FB4(1);
        HuPrcSleep(40);
        fn_1_4FB4(0);
        HuPrcVSleep();
        fn_1_CFA8();
        fn_1_D538();
        fn_1_1B08();
        MgModeSubMode = 2;
    } else if (MgModeSubMode == 2) {
        MgModeSubMode = 3;
    } else if (MgModeSubMode == 3) {
        MgModeSubMode = 4;
    } else if (MgModeSubMode == 4) {
        result = fn_1_F018();
        MgModeSubMode = 5;
        if (result != 0) {
            MgModeSubMode = -1;
        }
    } else if (MgModeSubMode == 5) {
        fn_1_1ED8();
        MgModeSubMode = 6;
    } else if (MgModeSubMode == 6) {
        MgModeSubMode = 7;
    } else if (MgModeSubMode == 7) {
        fn_1_11D2C();
        MgModeSubMode = 8;
    } else if (MgModeSubMode == 8) {
        result = fn_1_26EC();
        if (result < 0) {
            fn_1_12038();
        }
        if (result > 0) {
            MgModeSubMode = 10;
        } else {
            MgModeSubMode = 9;
        }
        fn_1_C848();
    } else if (MgModeSubMode == 9) {
        MgModeSubMode = 11;
        omOvlHisChg(0, his->ovl, MgModeSubMode, his->stat);
        fn_1_7F0();
        HuAudSStreamFadeOut(lbl_1_data_AC8, 1000);
        WipeCreate(WIPE_MODE_OUT, 0, 50);
        while (WipeCheck()) {
            HuPrcVSleep();
        }
        GWMgInstDispSet(FALSE);
        MgNoSet(MgModeWork[MgModePlayNum] + 601);
        if (lbl_1_bss_AFC != 0) {
            GWMgTimeSet(1);
        } else {
            GWMgTimeSet(0);
        }
        fn_1_11CE8();
        fn_1_824();
        omOvlCallEx(DLL_instdll, TRUE, 0, 0);
        while (1) {
            HuPrcVSleep();
        }
    } else if (MgModeSubMode == 10) {
        MgModeSubMode = 11;
        omOvlHisChg(0, his->ovl, MgModeSubMode, his->stat);
        fn_1_7F0();
        HuAudSStreamFadeOut(lbl_1_data_AC8, 1000);
        WipeCreate(WIPE_MODE_OUT, 0, 50);
        while (WipeCheck()) {
            HuPrcVSleep();
        }
        GWMgInstDispSet(TRUE);
        MgNoSet(MgModeWork[MgModePlayNum] + 601);
        if (lbl_1_bss_AFC != 0) {
            GWMgTimeSet(1);
        } else {
            GWMgTimeSet(0);
        }
        fn_1_11CE8();
        fn_1_824();
        omOvlCallEx(DLL_instdll, TRUE, 0, 0);
        while (1) {
            HuPrcVSleep();
        }
    } else {
        otherF = TRUE;
    }
    if (MgModeSubMode == 11) {
        MgModeSubMode = 12;
    } else if (MgModeSubMode == 12) {
        fn_1_F704();
        if (MgModeWorkInt[0] >= MgGameNo || MgModeWorkInt[1] >= MgGameNo || MgModeWorkInt[2] >= MgGameNo
            || MgModeWorkInt[3] >= MgGameNo) {
            MgModeSubMode = 14;
        } else {
            MgModeSubMode = 13;
        }
    } else if (MgModeSubMode == 13) {
        fn_1_FCF4();
        MgModeSubMode = 6;
    } else if (MgModeSubMode == 14) {
        MgModeSubMode = 15;
    } else if (MgModeSubMode == 15) {
        fn_1_FD14();
        MgModeSubMode = 16;
    } else if (MgModeSubMode == 16) {
        MgModeSubMode = -1;
        result = fn_1_38E4();
        HuAudSStreamFadeOut(lbl_1_data_ACC, 1000);
        fn_1_10970(FALSE);
        if (result != 0) {
            fn_1_7F0();
            WipeCreate(WIPE_MODE_OUT, 0, 50);
            while (WipeCheck()) {
                HuPrcVSleep();
            }
            fn_1_11CE8();
            fn_1_824();
            _ClearFlag(0x30001);
            SLSaveModeExec(0);
            omOvlHisChg(0, his->ovl, 0, 0);
            omOvlReturnEx(0, TRUE);
            while (1) {
                HuPrcVSleep();
            }
        } else {
            fn_1_120E4();
        }
    } else {
        if (otherF >= 1) {
            fn_1_12038();
        }
    }
}
