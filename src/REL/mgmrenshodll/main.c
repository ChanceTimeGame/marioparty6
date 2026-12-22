/* text 0xDC60-0xF810, .rodata 0x1D0-0x248, .data 0x500-0x558, .bss 0x150-0x15C: ObjectSetup (inlined into
   _prolog), the setup and the main state machine. */
/* frandmod is called unprototyped: game/frand.h stays out of this file */
#include "REL/mgmrenshodll/mgmrensho.h"
#include "game/charman.h"
#include "game/data.h"
#include "game/armem.h"
#include "game/audio.h"
#include "game/flag.h"
#include "game/gamework.h"
#include "game/hsfex.h"
#include "game/memory.h"
#include "game/mgdata.h"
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

OMOBJMAN *lbl_1_bss_158;
s16 lbl_1_bss_154;
HU3D_MODELID lbl_1_bss_152;
s16 lbl_1_bss_150;

static inline void MgNoSet(s32 mgNo)
{
    GWMgUnlockSet(mgNo);
    GwSystem.mgNo = mgNo - 601;
}

static inline s16 MgCoinBonusGet(s16 playerNo)
{
    return GwPlayer[playerNo].mgCoinBonus;
}

/* stream numbers */
s32 lbl_1_data_500 = -1;
s32 lbl_1_data_504 = -1;
s32 lbl_1_data_508 = -1;
s32 lbl_1_data_50C = -1;
s32 lbl_1_data_510 = -1;
s32 lbl_1_data_514 = -1;
s32 lbl_1_data_518 = -1;
s32 lbl_1_data_51C = -1;

void ObjectSetup(void)
{
    lbl_1_bss_158 = omInitObjMan(100, 0x2000);
    MgModeSubMode = 0;
    fn_1_E9C();
    HuPrcChildCreate(fn_1_EEBC, 100, 0x3000, 0, lbl_1_bss_158);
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

void fn_1_DDB8(void)
{
    u8 mgTbl[104];
    HuVecF pos;
    HuVecF target;
    HuVecF up;
    s16 i;
    s16 mgNo; /* also the "may be played" flag and a counter */
    s16 num;
    s16 skipNum;
    s16 maxNum;
    OMOVLHIS *his = omOvlHisGet(0);

    if (his->evtno == 0) {
        MgModeSubMode = 1;
        memset(MgModeScore, 0, sizeof(MgModeScore));
        MgGameNo = 100;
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
            if (GWMgUnlockGet(mgNo) && (MgDataTbl[i].type == MG_TYPE_4P || MgDataTbl[i].type == MG_TYPE_1VS3)) {
                mgNo = TRUE;
                if (MgDataTbl[i].flag & MG_FLAG_MIC) {
                    mgNo = FALSE;
                }
                if (i == 21 || i == 22) {
                    mgNo = FALSE;
                }
                if (i == 15 || i == 19 || i == 54 || i == 61) {
                    mgNo = FALSE;
                }
                if (mgNo) {
                    MgModeWork[num] = i;
                    num++;
                }
            }
        }
        maxNum = num / 2;
        skipNum = 0;
        for (i = 0; MgDataTbl[i].ovl != 0xFFFF; i++) {
            mgNo = i + 601;
            if (GWMgUnlockGet(mgNo) && MgDataTbl[i].type == MG_TYPE_KETTOU) {
                mgNo = TRUE;
                if (MgDataTbl[i].flag & MG_FLAG_MIC) {
                    mgNo = FALSE;
                }
                if (i == 21 || i == 22) {
                    mgNo = FALSE;
                }
                if (i == 15 || i == 19 || i == 54 || i == 61) {
                    mgNo = FALSE;
                }
                if (mgNo) {
                    skipNum++;
                }
            }
        }
        skipNum = skipNum - maxNum;
        if (skipNum > 0) {
            skipNum = frandmod(skipNum + 1);
        }
        for (i = 0; MgDataTbl[i].ovl != 0xFFFF && maxNum > 0; i++) {
            mgNo = i + 601;
            if (GWMgUnlockGet(mgNo) && MgDataTbl[i].type == MG_TYPE_KETTOU) {
                mgNo = TRUE;
                if (MgDataTbl[i].flag & MG_FLAG_MIC) {
                    mgNo = FALSE;
                }
                if (i == 21 || i == 22) {
                    mgNo = FALSE;
                }
                if (i == 15 || i == 19 || i == 54 || i == 61) {
                    mgNo = FALSE;
                }
                if (mgNo) {
                    if (skipNum <= 0) {
                        MgModeWork[num] = i;
                        num++;
                        maxNum--;
                    } else {
                        skipNum--;
                    }
                }
            }
        }
        for (i = 0, maxNum = 0; i < 101; i++) {
            mgTbl[i] = MgModeWork[i];
            if (MgModeWork[i] != 255) {
                maxNum++;
            }
        }
        skipNum = 0;
        for (mgNo = maxNum; mgNo > 0; mgNo--) {
            i = frandmod(mgNo);
            for (num = 0; num < maxNum; num++) {
                if (mgTbl[num] != 255) {
                    if (i == 0) {
                        MgModeWork[skipNum] = mgTbl[num];
                        mgTbl[num] = 255;
                        skipNum++;
                        break;
                    }
                    i--;
                }
            }
        }
        for (i = 0; MgModeWork[i] != 255; i++) {
        }
        num = i;
        for (i = 0; i <= MgGameNo && num <= MgGameNo; i++, num++) {
            MgModeWork[num] = MgModeWork[i];
        }
        MgModeWork[num] = 255;
    } else {
        MgModeSubMode = his->evtno;
    }
    _SetFlag(0x30001);
    Hu3DBGColorSet(0, 0, 0);
    i = Hu3DGLightCreate(1.0f, 1.0f, 1.0f, -1.0f, -1.0f, -1.0f, 255, 255, 255);
    Hu3DGLightInfinitytSet(i);
    i = Hu3DGLightCreate(-1.0f, 1.0f, 1.0f, 1.0f, -1.0f, -1.0f, 255, 255, 255);
    Hu3DGLightInfinitytSet(i);
    Hu3DShadowCreate(45.0f, 1000.0f, 5000.0f);
    pos.x = 0.0f;
    pos.y = 3500.0f;
    pos.z = -1250.0f;
    up.x = 0.0f;
    up.y = 1.0f;
    up.z = -0.25f;
    target.x = 0.0f;
    target.y = 0.0f;
    target.z = -1000.0f;
    Hu3DShadowPosSet(&pos, &up, &target);
    Hu3DShadowTPLvlSet(0.6f);
    if (his->evtno != 0) {
        for (i = 0; i < 4; i++) {
            MgModeScore[i] = MgCoinBonusGet(i);
        }
        MgModePlayNum++;
        if (MgModePlayNum >= MgGameNo) {
            MgModePlayNum = MgGameNo;
        }
    }
    fn_1_94A8();
    fn_1_9D2C();
    fn_1_14B8();
    fn_1_2F9C();
    fn_1_78FC();
    fn_1_8600();
    if (his->evtno != 0) {
        fn_1_9978();
        fn_1_106C(2);
    }
    fn_1_E80C();
    HuDataDirClose(DATA_mgmrensho);
    fn_1_9A70();
    if (MgModePlayNum == 0) {
        MgModeWorkInt[0] = 1;
    }
    if (MgModeWorkInt[0] != 0) {
        if (MgModePlayNum <= 31) {
            lbl_1_data_500 = HuAudSStreamPlay(56);
        } else if (MgModePlayNum <= 41) {
            lbl_1_data_504 = HuAudSStreamPlay(61);
        } else if (MgModePlayNum <= 61) {
            lbl_1_data_508 = HuAudSStreamPlay(57);
        } else if (MgModePlayNum <= 81) {
            lbl_1_data_50C = HuAudSStreamPlay(58);
        } else {
            lbl_1_data_510 = HuAudSStreamPlay(59);
        }
    } else {
        lbl_1_data_514 = HuAudSStreamPlay(49);
    }
    if (MgModePlayNum == 0) {
        MgModeWorkInt[0] = 0;
    }
    WipeCreate(WIPE_MODE_IN, 0, 50);
    while (WipeCheck()) {
        HuPrcVSleep();
    }
}

void fn_1_E80C(void)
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
    lbl_1_bss_152 = fn_1_0(0, 0, &pos); /* mgNo is not used */
    Hu3DModelScaleSet(lbl_1_bss_152, 0.0f, 0.0f, 0.0f);
    fn_1_E908();
}

void fn_1_E908(void)
{
    u8 mgTbl[11];
    s16 i;
    s16 j;
    s16 num;
    u8 mgNo;

    lbl_1_bss_150 = 1;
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

void fn_1_EA94(void)
{
    if (lbl_1_bss_150 != 0) {
        fn_1_4F8();
    }
    lbl_1_bss_150 = 0;
}

void fn_1_EAD8(void)
{
    HuVecF pos;
    float scale;
    s16 time;
    s16 loopF; /* never initialised: a stale nonzero register starts the loop */

    fn_1_9B9C();
    HuPrcVSleep();
    pos.x = -76.0f;
    pos.y = -63.0f;
    pos.z = -200.0f;
    VECAdd(&Hu3DCamera[0].pos, &pos, &pos);
    Hu3DModelPosSetV(lbl_1_bss_152, &pos);
    VECSubtract(&Hu3DCamera[0].pos, &Hu3DCamera[0].target, &pos);
    scale = HuAtan(-pos.y, pos.z);
    pos.y = HuAtan(pos.x, pos.z);
    pos.x = scale;
    pos.z = 0.0f;
    Hu3DModelRotSetV(lbl_1_bss_152, &pos);
    scale = 0.0f;
    Hu3DModelScaleSet(lbl_1_bss_152, scale, scale, scale);
    HuPrcVSleep();
    fn_1_43C();
    HuPrcVSleep();
    HuAudFXPlay(1212);
    while (scale < 0.18f) {
        Hu3DModelScaleSet(lbl_1_bss_152, scale, scale, scale);
        scale += 0.018000001f;
        if (scale >= 0.18f) {
            scale = 0.18f;
        }
        HuPrcVSleep();
    }
    Hu3DModelScaleSet(lbl_1_bss_152, 0.18f, 0.18f, 0.18f);
    HuPrcVSleep();
    lbl_1_data_51C = HuAudFXPlay(1213);
    time = 1;
    while (loopF) {
        fn_1_43C();
        HuPrcVSleep();
        HuPrcVSleep();
        HuPrcVSleep();
        HuPrcVSleep();
        time++;
        if (time > 25) {
            loopF = FALSE;
        }
    }
    fn_1_EA94();
    if (lbl_1_data_51C >= 0) {
        HuAudFXStop(lbl_1_data_51C);
    }
    lbl_1_data_51C = -1;
    HuAudFXPlay(1214);
    if (frandmod(2)) {
        lbl_1_bss_154 = 1;
    } else {
        lbl_1_bss_154 = 0;
    }
    fn_1_5E0(MgModeWork[MgModePlayNum], lbl_1_bss_154);
    fn_1_6F4();
    HuPrcVSleep();
}

void fn_1_EE24(void)
{
    fn_1_7F0();
    WipeCreate(WIPE_MODE_OUT, 0, 50);
    while (WipeCheck()) {
        HuPrcVSleep();
    }
    fn_1_EA94();
    fn_1_824();
    fn_1_15CC();
    fn_1_1028();
    _ClearFlag(0x30001);
    SLSaveModeExec(0);
    omOvlReturnEx(1, TRUE);
    HuPrcEnd();
    while (1) {
        HuPrcVSleep();
    }
}

/* one step of the state machine: the process restarts it when it returns */
void fn_1_EEBC(void)
{
    s16 result;
    OMOVLHIS *his = omOvlHisGet(0);

    switch (MgModeSubMode) {
        case 0:
            fn_1_DDB8();
            break;
        case 1:
            fn_1_106C(0);
            fn_1_16D0();
            MgModeSubMode = 2;
            break;
        case 2:
            fn_1_106C(1);
            fn_1_A0CC();
            HuPrcSleep(10);
            fn_1_106C(2);
            fn_1_17DC();
            fn_1_A348();
            HuPrcSleep(10);
            MgModeSubMode = 3;
            break;
        case 3:
            fn_1_1938();
            MgModeSubMode = 4;
            break;
        case 4:
            fn_1_EAD8();
            MgModeSubMode = 5;
            HuPrcSleep(25);
            break;
        case 5:
            result = fn_1_1A78();
            fn_1_9E20();
            if (result < 0) {
                HuAudSStreamAllFadeOut(1000);
                fn_1_EE24();
            } else if (result > 0) {
                MgModeSubMode = 7;
            } else {
                MgModeSubMode = 6;
            }
            break;
        case 6:
            MgModeSubMode = 8;
            omOvlHisChg(0, his->ovl, MgModeSubMode, his->stat);
            fn_1_7F0();
            HuAudSStreamAllFadeOut(1000);
            WipeCreate(WIPE_MODE_OUT, 0, 60);
            while (WipeCheck()) {
                HuPrcVSleep();
            }
            GWMgInstDispSet(FALSE);
            MgNoSet(MgModeWork[MgModePlayNum] + 601);
            if (lbl_1_bss_154 != 0) {
                GWMgTimeSet(1);
            } else {
                GWMgTimeSet(0);
            }
            fn_1_EA94();
            fn_1_824();
            omOvlCallEx(DLL_instdll, TRUE, 0, 0);
            while (1) {
                HuPrcVSleep();
            }
            break;
        case 7:
            MgModeSubMode = 8;
            omOvlHisChg(0, his->ovl, MgModeSubMode, his->stat);
            fn_1_7F0();
            HuAudSStreamAllFadeOut(1000);
            WipeCreate(WIPE_MODE_OUT, 0, 60);
            while (WipeCheck()) {
                HuPrcVSleep();
            }
            GWMgInstDispSet(TRUE);
            MgNoSet(MgModeWork[MgModePlayNum] + 601);
            if (lbl_1_bss_154 != 0) {
                GWMgTimeSet(1);
            } else {
                GWMgTimeSet(0);
            }
            fn_1_EA94();
            fn_1_824();
            omOvlCallEx(DLL_instdll, TRUE, 0, 0);
            while (1) {
                HuPrcVSleep();
            }
            break;
        case 8:
            fn_1_D2BC();
            fn_1_1E9C();
            fn_1_D3A8();
            MgModeSubMode = 9;
            if (MgModeWorkInt[0] == 0) {
                MgModeSubMode = 11;
            }
            break;
        case 9:
            fn_1_D5A0();
            fn_1_2038();
            if (MgModePlayNum >= MgGameNo) {
                MgModeSubMode = 11;
            } else {
                MgModeSubMode = 10;
            }
            break;
        case 10:
            MgModeSubMode = 3;
            break;
        case 11:
            fn_1_221C();
            MgModeSubMode = 12;
            HuPrcVSleep();
            break;
        case 12:
            fn_1_D964();
            MgModeSubMode = 13;
            HuPrcVSleep();
            break;
        case 13:
            fn_1_9B9C();
            MgModeSubMode = -1;
            result = fn_1_2A00();
            HuAudSStreamAllFadeOut(1000);
            fn_1_F54C();
            if (result != 0) {
                fn_1_7F0();
                WipeCreate(WIPE_MODE_OUT, 0, 50);
                while (WipeCheck()) {
                    HuPrcVSleep();
                }
                fn_1_EA94();
                fn_1_824();
                _ClearFlag(0x30001);
                SLSaveModeExec(0);
                omOvlHisChg(0, his->ovl, 0, 0);
                omOvlReturnEx(0, TRUE);
                while (1) {
                    HuPrcVSleep();
                }
            }
            break;
        default:
            fn_1_EE24();
            break;
    }
}

/* save the longest run */
void fn_1_F54C(void)
{
    u8 num = MgModePlayNum;
    s16 i;

    if (MgModeWorkInt[0] == 0) {
        num--;
    }
    if (GwCommon.renshoMgRecordNum < num) {
        GwCommon.renshoMgRecordNum = num;
        for (i = 0; i < num; i++) {
            GwCommon.renshoMgRecord[i] = MgModeWork[i];
        }
    }
}

/* normalise src; a null vector gives a random direction and FALSE */
s32 fn_1_F5F8(HuVecF *src, HuVecF *dst)
{
    if (VECSquareMag(src) <= 0.001) {
        dst->x = 0.01f * (frandmod(20) - 10.0f);
        dst->z = 0.01f * (frandmod(20) - 10.0f);
        dst->y = frandmod(1) ? 0.01f : -0.01f;
        VECNormalize(dst, dst);
        return FALSE;
    }
    VECNormalize(src, dst);
    return TRUE;
}

void fn_1_F750(float rotX, float rotY, float rotZ, HuVecF *src, HuVecF *dst)
{
    Mtx rotMtx;
    Mtx tmpMtx;

    MTXRotRad(rotMtx, 'x', MTXDegToRad(rotX));
    MTXRotRad(tmpMtx, 'y', MTXDegToRad(rotY));
    MTXConcat(tmpMtx, rotMtx, rotMtx);
    MTXRotRad(tmpMtx, 'z', MTXDegToRad(rotZ));
    MTXConcat(tmpMtx, rotMtx, rotMtx);
    MTXMultVecSR(rotMtx, src, dst);
}
