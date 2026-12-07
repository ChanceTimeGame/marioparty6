#include "REL/m640dll/m640.h"
#include "math.h"

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

/* .bss is laid out in reverse definition order */
OMOBJMAN *lbl_1_bss_4;
s32 lbl_1_bss_0;

MGSEQ_PARAM lbl_1_data_0 = {
    300,
    0,
    fn_1_F0,
    fn_1_114,
    fn_1_13C,
    fn_1_170,
    fn_1_1B8,
    fn_1_220,
    fn_1_240,
    fn_1_268,
    fn_1_26C,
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
    lbl_1_bss_4 = omInitObjMan(256, 0x2000);
    omGameSysInit(lbl_1_bss_4);
    MgSeqCreate(&lbl_1_data_0);
}

void fn_1_F0(s16 mode, s16 frameNo)
{
    fn_1_86C();
    MgSeqModeNext();
}

void fn_1_114(s16 mode, s16 frameNo)
{
    fn_1_270(frameNo);
}

void fn_1_13C(s16 mode, s16 frameNo)
{
    if (frameNo == 0) {
        HuAudBGMPlay(83);
    }
}

void fn_1_170(s16 mode, s16 frameNo)
{
    if (frameNo == 0) {
        fn_1_351C(0, 0);
        fn_1_351C(1, 0);
    }
    fn_1_4CD8();
}

void fn_1_1B8(s16 mode, s16 frameNo)
{
    lbl_1_bss_4E8.mode = 0;
    lbl_1_bss_4E8.time = 0;
    if (frameNo == 0) {
        fn_1_3090();
        HuAudSStreamFadeOut(lbl_1_bss_4E8.streamNo, 100);
    }
    fn_1_355C();
}

void fn_1_220(s16 mode, s16 frameNo)
{
    fn_1_60C();
}

void fn_1_240(s16 mode, s16 frameNo)
{
    fn_1_868(frameNo);
}

void fn_1_268(s16 mode, s16 frameNo) { }

void fn_1_26C(s16 mode, s16 frameNo) { }

void fn_1_270(s16 frameNo)
{
    s16 camTime[4] = { 40, 80, 120, 160 };
    u16 camBit[2] = { 1, 2 };
    OM_CAMERA_VIEW view;
    s32 i;
    s32 j;

    if (frameNo == 30) {
        lbl_1_bss_0 = HuAudFXPlay(1919);
    }
    switch (lbl_1_bss_4E8.mode) {
        case 0:
            MgSeqModeChangeOff();
            lbl_1_bss_4E8.mode++;
            break;
        case 1:
            if (lbl_1_bss_4E8.time++ >= 200) {
                lbl_1_bss_4E8.time = 0;
                lbl_1_bss_4E8.mode++;
            }
            for (i = 0; i < 2; i++) {
                for (j = 0; j < 4; j++) {
                    if (lbl_1_bss_4E8.time == camTime[j]) {
                        fn_1_519C(i, j);
                        view.center.x = i * 1300;
                        view.center.y = 150.0f + j * 10;
                        view.center.z = 0.0f;
                        view.rot.x = (-5.0f - 2.0f * i) + 0.5f * j;
                        view.rot.y = 0.0f;
                        view.rot.z = 0.0f;
                        view.zoom = 1400.0f;
                        omCameraViewMoveSimpleMulti(camBit[i], &view, 40);
                    }
                }
            }
            break;
        case 2:
            if (fn_1_112C(lbl_1_bss_4E8.time++)) {
                HuAudFXPlay(1908);
                lbl_1_bss_4E8.mode++;
            }
            break;
        case 3:
            if (fn_1_BEC()) {
                HuAudFXFadeOut(lbl_1_bss_0, 500);
                lbl_1_bss_4E8.mode++;
            }
            break;
        case 4:
            if (fn_1_EC8()) {
                lbl_1_bss_4E8.mode++;
            }
            break;
        case 5:
            MgSeqModeNext();
            break;
    }
}

void fn_1_60C(void)
{
    s32 i;
    s32 playerNo1;
    s32 playerNo2;

    switch (lbl_1_bss_4E8.mode) {
        case 0:
            MgSeqModeChangeOff();
            lbl_1_bss_4E8.mode++;
            break;
        case 1:
            if (lbl_1_bss_4E8.winnerNum == 0 || lbl_1_bss_4E8.winnerNum == 2) {
                MgSeqWinnerSet(-1, -1, -1, -1);
                for (i = 0; i < 4; i++) {
                    fn_1_26B8(i, 3);
                }
                MgSeqModeNext();
            } else {
                MgSeqWinnerSet(lbl_1_bss_4FC[lbl_1_bss_4E8.winTeam].player[0]->charNo, lbl_1_bss_4FC[lbl_1_bss_4E8.winTeam].player[1]->charNo, -1, -1);
                playerNo1 = lbl_1_bss_4FC[lbl_1_bss_4E8.winTeam].player[0]->playerNo;
                if (!_CheckFlag(FLAG_MG_PRACTICE)) {
                    GwPlayer[playerNo1].mgCoinBonus = 10;
                }
                playerNo2 = lbl_1_bss_4FC[lbl_1_bss_4E8.winTeam].player[1]->playerNo;
                if (!_CheckFlag(FLAG_MG_PRACTICE)) {
                    GwPlayer[playerNo2].mgCoinBonus = 10;
                }
                lbl_1_bss_4E8.time = 0;
                lbl_1_bss_4E8.mode++;
            }
            break;
        case 2:
            if (fn_1_1C48((s32)lbl_1_bss_4E8.time++)) {
                lbl_1_bss_4E8.mode++;
            }
            break;
        case 3:
            MgSeqModeNext();
            break;
    }
}

void fn_1_868(s16 frameNo) { }

void fn_1_86C(void)
{
    memset(&lbl_1_bss_4E8, 0, sizeof(lbl_1_bss_4E8));
    memset(lbl_1_bss_4FC, 0, sizeof(lbl_1_bss_4FC));
    lbl_1_bss_4E8.winnerNum = 0;
    fn_1_8D4();
    fn_1_15C8();
    fn_1_2820();
    fn_1_5A28();
    fn_1_5DF0();
}
