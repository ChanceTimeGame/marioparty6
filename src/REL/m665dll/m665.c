#include "REL/m665dll/m665.h"
#include "math.h"

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

/* .bss comes out in reverse definition order */
OMOBJMAN *lbl_1_bss_8;
s16 lbl_1_bss_4;
s16 lbl_1_bss_2;
u16 lbl_1_bss_0;

MGSEQ_PARAM lbl_1_data_0 = {
    300,
    MGSEQ_TIMER_RIGHT,
    fn_1_F0,
    fn_1_1A4,
    fn_1_33C,
    fn_1_37C,
    fn_1_400,
    fn_1_464,
    fn_1_484,
    fn_1_488,
    fn_1_48C,
};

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

void ObjectSetup(void)
{
    lbl_1_bss_8 = omInitObjMan(256, 0x2000);
    omGameSysInit(lbl_1_bss_8);
    MgSeqCreate(&lbl_1_data_0);
}

void fn_1_F0(s16 mode, s16 frameNo)
{
    s16 timeNo;

    lbl_1_bss_2 = 0;
    HuMCInit(0);
    HuMCThresholdSet(100);
    HuMCSelWinCreate(HUMC_SEL_POS_LEFT, HUMC_SEL_POS_TOP);
    timeNo = GwMgTime;
    if (timeNo == 0) {
        lbl_1_bss_4 = HuMCContextCreate("/mic/ctx/m665_words");
    } else {
        lbl_1_bss_4 = HuMCContextCreate("/mic/ctx/m665_words");
    }
    fn_1_E3C();
    MgSeqModeNext();
}

void fn_1_1A4(s16 mode, s16 frameNo)
{
    if (frameNo == 0) {
        HuMCSelWinItemSet(MESSNUM(0x45, 0x00), 4, lbl_1_bss_10[lbl_1_bss_250.soloNo].padNo);
    }
    fn_1_4D4();
}

void fn_1_200(HUMC_RESPONSE *resp)
{
    if (resp->result != HUMC_RESPONSE_READY || resp->nbrWords == 0) {
        return;
    }
    if (resp->conf < 3000) {
        lbl_1_bss_0 = M665_WORD_LOW;
        return;
    }
    switch (*resp->itemP) {
        case 0:
            lbl_1_bss_0 = M665_WORD_SHOT;
            break;
        case 1:
            lbl_1_bss_0 = M665_WORD_MISSILE;
            break;
        case 2:
            lbl_1_bss_0 = M665_WORD_LASER;
            break;
        case 3:
            lbl_1_bss_0 = M665_WORD_GUN;
            break;
        case 4:
            lbl_1_bss_0 = M665_WORD_BOMB;
            break;
        case 5:
            lbl_1_bss_0 = M665_WORD_KILLER;
            break;
        default:
            lbl_1_bss_0 = 0;
            break;
    }
    OSReport("Result %d\n", resp->val);
}

void fn_1_33C(s16 mode, s16 frameNo)
{
    if (frameNo == 0) {
        lbl_1_bss_250.bgmNo = HuAudBGMPlay(0x4B);
    }
}

void fn_1_37C(s16 mode, s16 frameNo)
{
    if (frameNo == 0) {
        fn_1_11DE4();
        fn_1_C6B8();
        HuMCListenerCreate(lbl_1_bss_4, fn_1_200, (u8)lbl_1_bss_10[lbl_1_bss_250.soloNo].padNo);
    }
    if (fn_1_C64() != 0) {
        MgSeqModeNext();
    }
}

void fn_1_400(s16 mode, s16 frameNo)
{
    if (frameNo == 0) {
        HuMCListenerKill();
        fn_1_11E4C();
        fn_1_BFD8();
        HuAudSStreamFadeOut(lbl_1_bss_250.bgmNo, 100);
        if (lbl_1_bss_250.result == -1) {
            MgSeqDrawSet();
        }
    }
}

void fn_1_464(s16 mode, s16 frameNo)
{
    fn_1_778();
}

void fn_1_484(s16 mode, s16 frameNo)
{
}

void fn_1_488(s16 mode, s16 frameNo)
{
}

void fn_1_48C(s16 mode, s16 frameNo)
{
    if (lbl_1_bss_2 != 0) {
        HuMCResponseResultGet();
        lbl_1_bss_2 = 0;
    }
    HuMCClose();
}

void fn_1_4D4(void)
{
    OM_CAMERA_VIEW view;

    switch (lbl_1_bss_250.mode) {
        case 0:
            MgSeqModeChangeOff();
            if (lbl_1_bss_250.timer++ > 60) {
                lbl_1_bss_250.timer = 0;
                lbl_1_bss_250.mode++;
                break;
            }
            if (lbl_1_bss_250.timer == 10) {
                HuAudFXPlay(0x85F);
                lbl_1_bss_10[lbl_1_bss_250.soloNo].solo.fxNo = HuAudFXPlay(0x863);
            }
            break;
        case 1:
            fn_1_C004();
            lbl_1_bss_250.mode++;
            break;
        case 2:
            if (lbl_1_bss_250.timer++ > 60) {
                lbl_1_bss_250.timer = 0;
                lbl_1_bss_250.mode++;
            }
            break;
        case 3:
            view.center.x = 0.0f;
            view.center.y = 250.0f;
            view.center.z = -1190.0f;
            view.rot.x = -30.0f;
            view.rot.y = 0.0f;
            view.rot.z = 0.0f;
            view.zoom = 6000.0f;
            omCameraViewMove(&view, 120, 0);
            lbl_1_bss_250.mode++;
            break;
        case 4:
            if (lbl_1_bss_250.timer++ > 60) {
                lbl_1_bss_250.mode++;
                lbl_1_bss_250.timer = 0;
            }
            if (lbl_1_bss_250.timer == 30) {
                fn_1_1FFC();
            }
            break;
        case 5:
            if (fn_1_11E50() != 0) {
                lbl_1_bss_250.mode++;
            }
            break;
        case 6:
            if (lbl_1_bss_250.timer++ > 30) {
                lbl_1_bss_250.timer = 0;
                lbl_1_bss_250.mode = 0;
                MgSeqModeNext();
            }
    }
}

void fn_1_778(void)
{
    s32 i;

    switch (lbl_1_bss_250.mode) {
        case 0:
            MgSeqModeChangeOff();
            WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 60);
            if (lbl_1_bss_10[lbl_1_bss_250.soloNo].solo.fxNo != -1) {
                HuAudFXFadeOut(lbl_1_bss_10[lbl_1_bss_250.soloNo].solo.fxNo, 60);
                lbl_1_bss_10[lbl_1_bss_250.soloNo].solo.fxNo = -1;
            }
            lbl_1_bss_250.mode++;
            break;
        case 1:
            if (!WipeCheck()) {
                for (i = 0; i < 3; i++) {
                    if (lbl_1_bss_2E8.killer[i].fxNo != -1) {
                        HuAudFXStop(lbl_1_bss_2E8.killer[i].fxNo);
                        lbl_1_bss_2E8.killer[i].fxNo = -1;
                    }
                }
                lbl_1_bss_10[lbl_1_bss_250.soloNo].solo.moveF = 0;
                fn_1_C778();
                Hu3DModelAttrReset(lbl_1_bss_250.backMdlId, HU3D_ATTR_DISPOFF);
                for (i = 0; i < 4; i++) {
                    Hu3DModelPosSet(lbl_1_bss_250.stageMdlId[i], 0.0f, 0.0f, -3500.0f - 5000.0f * i);
                }
                fn_1_C0E0();
                lbl_1_bss_250.baseMoveF = 1;
                lbl_1_bss_2E8.shotF = 0;
                Center.x = 0.0f;
                Center.y = 340.0f;
                Center.z = 0.0f;
                CRot.x = -4.0f;
                CRot.y = 0.0f;
                CRot.z = 0.0f;
                CZoom = 2900.0f;
                lbl_1_bss_250.scrollSpeed = 0.0f;
                lbl_1_bss_10[lbl_1_bss_250.soloNo].solo.speed = 0.0f;
                lbl_1_bss_250.mode++;
            }
            break;
        case 2:
            if (lbl_1_bss_250.result == 0) {
                fn_1_50DC();
                fn_1_1247C();
            } else if (lbl_1_bss_250.result == 1) {
                fn_1_51F8();
                fn_1_12228();
            } else {
                fn_1_53C0();
                fn_1_12720();
            }
            lbl_1_bss_250.mode++;
            break;
        case 3:
            WipeCreate(WIPE_MODE_IN, WIPE_TYPE_PREV, 60);
            lbl_1_bss_250.mode++;
            break;
        case 4:
            if (!WipeCheck()) {
                if (lbl_1_bss_250.result == 0) {
                    fn_1_2058(4, 8.0f);
                    for (i = 0; i < 3; i++) {
                        fn_1_11D98(i, 5, 8.0f);
                    }
                } else if (lbl_1_bss_250.result == 1) {
                    fn_1_2058(5, 8.0f);
                    for (i = 0; i < 3; i++) {
                        fn_1_11D98(i, 4, 8.0f);
                    }
                } else {
                    fn_1_2058(5, 8.0f);
                    for (i = 0; i < 3; i++) {
                        fn_1_11D98(i, 5, 8.0f);
                    }
                }
                MgSeqModeNext();
            }
    }
}

s16 fn_1_C64(void)
{
    s32 i;
    M665_PLAYER *player;
    s16 result;
    s16 endF;

    result = -1;
    endF = 0;
    for (i = 0; i < 3; i++) {
        player = &lbl_1_bss_10[lbl_1_bss_250.groupNo[i]];
        if (player->group.mode < 5) break;
    }
    if (i == 3) {
        lbl_1_bss_250.result = result = 0;
        endF = 1;
    }
    player = &lbl_1_bss_10[lbl_1_bss_250.soloNo];
    if (player->solo.damage >= 300) {
        if (result == 0) {
            result = -1;
        } else {
            result = 1;
        }
        endF = 1;
        lbl_1_bss_250.result = result;
    }
    if (endF != 0) {
        switch (lbl_1_bss_250.result) {
            case -1:
                MgSeqDrawSet();
                break;
            case 0:
                MgSeqWinnerSet(lbl_1_bss_10[lbl_1_bss_250.soloNo].charNo, -1, -1, -1);
                break;
            case 1:
                MgSeqWinnerSet(lbl_1_bss_10[lbl_1_bss_250.groupNo[0]].charNo, lbl_1_bss_10[lbl_1_bss_250.groupNo[1]].charNo, lbl_1_bss_10[lbl_1_bss_250.groupNo[2]].charNo, -1);
        }
    }
    return endF;
}
