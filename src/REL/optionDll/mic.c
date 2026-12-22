/* The microphone test and its level meter */
/* Retail keeps include/math.h out of this file: its .rodata has no sqrtf statics. */
#define _MATH_H
#include "REL/optionDll/option.h"
#include "game/audio.h"
#include "game/mic.h"

#define M_PI 3.141592653589793
double cos(double x);

#define OPTION_MESS(no) MESSNUM(MESS_OPTION_MESS, no)
#define GUIDE_MESS(no) MESSNUM(MESS_SYS_GUIDE, no)

/* members of the sprite group lbl_1_bss_BF0 */
#define MIC_SPR_MIC 0
#define MIC_SPR_WAVE 1
#define MIC_SPR_BASE 5
#define MIC_SPR_FRAME 13
#define MIC_SPR_LEVEL 21
#define MIC_SPR_MAX 29

#define MIC_WAVE_MAX 4
#define MIC_LEVEL_MAX 8

HUSPR_GROUPID lbl_1_bss_BF0;

static void fn_1_F0B0(void);

void fn_1_E6F8(void)
{
    s16 i;
    HUSPRID sprId;

    lbl_1_bss_BF0 = HuSprGrpCreate(MIC_SPR_MAX);
    sprId = HuSprCreate(lbl_1_bss_BF8[48], 100, 0);
    HuSprGrpMemberSet(lbl_1_bss_BF0, MIC_SPR_MIC, sprId);
    HuSprPosSet(lbl_1_bss_BF0, MIC_SPR_MIC, -170.0f, 10.0f);
    for (i = 0; i < MIC_WAVE_MAX; i++) {
        sprId = HuSprCreate(lbl_1_bss_BF8[49], 100, 0);
        HuSprGrpMemberSet(lbl_1_bss_BF0, i + MIC_SPR_WAVE, sprId);
        HuSprPosSet(lbl_1_bss_BF0, i + MIC_SPR_WAVE, -161.0f, -10.0f);
    }
    for (i = 0; i < MIC_LEVEL_MAX; i++) {
        sprId = HuSprCreate(lbl_1_bss_BF8[50], 110, 0);
        HuSprGrpMemberSet(lbl_1_bss_BF0, i + MIC_SPR_BASE, sprId);
        HuSprPosSet(lbl_1_bss_BF0, i + MIC_SPR_BASE, (i * 38) - 50, 10.0f);
    }
    for (i = 0; i < MIC_LEVEL_MAX; i++) {
        sprId = HuSprCreate(lbl_1_bss_BF8[51], 105, 0);
        HuSprGrpMemberSet(lbl_1_bss_BF0, i + MIC_SPR_FRAME, sprId);
        HuSprPosSet(lbl_1_bss_BF0, i + MIC_SPR_FRAME, (i * 38) - 50, 10.0f);
    }
    for (i = 0; i < MIC_LEVEL_MAX; i++) {
        sprId = HuSprCreate(lbl_1_bss_BF8[i + 52], 100, 0);
        HuSprGrpMemberSet(lbl_1_bss_BF0, i + MIC_SPR_LEVEL, sprId);
        HuSprPosSet(lbl_1_bss_BF0, i + MIC_SPR_LEVEL, (i * 38) - 50, 10.0f);
    }
    HuSprGrpPosSet(lbl_1_bss_BF0, 288.0f, 200.0f);
    for (i = 0; i < MIC_SPR_MAX; i++) {
        HuSprAttrSet(lbl_1_bss_BF0, i, HUSPR_ATTR_DISPOFF);
    }
}

void fn_1_EA6C(void)
{
    s16 i;
    HUWINID titleWin;
    s16 time;
    s16 waveNo;
    s32 micF;
    HUPROCESS *process;
    s32 level;
    float t;

    waveNo = 0;
    micF = HuMCMicGet();
    HuMCMicSet(TRUE);
    HuMCInit(0);
    if (HuMCMount(1) != 0) {
        HuMCClose();
        HuMCMicSet(micF);
        HuWinDispOff(lbl_1_bss_6A0);
        HuWinMesSet(lbl_1_bss_6A2, OPTION_MESS(67));
        HuWinMesWait(lbl_1_bss_6A2);
        HuWinKeyWaitEntry(lbl_1_bss_6A2);
        HuWinMesWait(lbl_1_bss_6A2);
        return;
    }
    HuSprGrpPosSet(lbl_1_bss_5D4, 288.0f, 200.0f);
    HuSprAttrReset(lbl_1_bss_5D4, OPTION_SPR_BOARD, HUSPR_ATTR_DISPOFF);
    for (i = 0; i < MIC_SPR_MAX; i++) {
        HuSprAttrReset(lbl_1_bss_BF0, i, HUSPR_ATTR_DISPOFF);
    }
    for (i = 0; i < MIC_WAVE_MAX; i++) {
        HuSprScaleSet(lbl_1_bss_BF0, i + MIC_SPR_WAVE, 0.0f, 0.0f);
    }
    for (i = 0; i < MIC_LEVEL_MAX; i++) {
        HuSprAttrSet(lbl_1_bss_BF0, i + MIC_SPR_LEVEL, HUSPR_ATTR_DISPOFF);
    }
    titleWin = HuWinCreate(-10000.0f, 53.0f, 400, 40, 0);
    HuWinPriSet(titleWin, 10);
    HuWinBGTPLvlSet(titleWin, 0.0f);
    HuWinAttrSet(titleWin, HUWIN_ATTR_ALIGN_CENTER);
    HuWinMesSpeedSet(titleWin, 0);
    HuWinMesSet(titleWin, OPTION_MESS(65));
    HuAudFXPlay(1205);
    for (i = 1; i <= 10; i++) {
        t = i / 10.0f;
        HuWinPosSet(titleWin, 288.0f - (200.0f * t), 200.0f - (147.0f * t));
        HuWinScaleSet(titleWin, t, t);
        HuSprGrpScaleSet(lbl_1_bss_5D4, t, t);
        HuSprGrpScaleSet(lbl_1_bss_BF0, t, t);
        HuPrcVSleep();
    }
    HuMCLevelInit();
    HuMCShiftsSet(0);
    HuWinMesSet(lbl_1_bss_6A2, OPTION_MESS(66));
    HuWinMesSet(lbl_1_bss_6A0, GUIDE_MESS(22));
    time = 0;
    while (TRUE) {
        HuPrcVSleep();
        if (HuPadBtnDown[0] & PAD_BUTTON_B) {
            break;
        }
        for (i = 0; i < MIC_LEVEL_MAX; i++) {
            HuSprAttrSet(lbl_1_bss_BF0, i + MIC_SPR_LEVEL, HUSPR_ATTR_DISPOFF);
        }
        if (HuMCButtonGet()) {
            if (((time++) & 0xF) == 0) {
                process = HuPrcChildCreate(fn_1_F0B0, 1000, 0x2000, 0, HuPrcCurrentGet());
                process->property = (void *)((waveNo++) & 3);
            }
            level = HuMCLevelGet(-50, MIC_LEVEL_MAX);
            for (i = 0; i < level; i++) {
                HuSprAttrReset(lbl_1_bss_BF0, i + MIC_SPR_LEVEL, HUSPR_ATTR_DISPOFF);
            }
        }
    }
    for (i = 0; i < MIC_LEVEL_MAX; i++) {
        HuSprAttrSet(lbl_1_bss_BF0, i + MIC_SPR_LEVEL, HUSPR_ATTR_DISPOFF);
    }
    HuAudFXPlay(1206);
    HuWinDispOff(lbl_1_bss_6A0);
    for (i = 1; i <= 10; i++) {
        t = 1.0f - (i / 10.0f);
        HuWinPosSet(titleWin, 288.0f - (200.0f * t), 200.0f - (147.0f * t));
        HuWinScaleSet(titleWin, t, t);
        HuSprGrpScaleSet(lbl_1_bss_5D4, t, t);
        HuSprGrpScaleSet(lbl_1_bss_BF0, t, t);
        HuPrcVSleep();
    }
    HuWinKill(titleWin);
    for (i = 0; i < OPTION_SPR_MAX; i++) {
        HuSprAttrSet(lbl_1_bss_5D4, i, HUSPR_ATTR_DISPOFF);
    }
    for (i = 0; i < MIC_SPR_MAX; i++) {
        HuSprAttrSet(lbl_1_bss_BF0, i, HUSPR_ATTR_DISPOFF);
    }
    HuSprGrpScaleSet(lbl_1_bss_5D4, 1.0f, 1.0f);
    HuSprGrpPosSet(lbl_1_bss_5D4, 288.0f, 240.0f);
    HuMCClose();
    HuMCMicSet(micF);
}

static void fn_1_F0B0(void)
{
    s32 memberNo;
    s32 i;
    HUPROCESS *process;
    float t;
    float scale;

    process = HuPrcCurrentGet();
    memberNo = (s32)process->property;
    memberNo += MIC_SPR_WAVE;
    HuSprScaleSet(lbl_1_bss_BF0, memberNo, 0.0f, 0.0f);
    for (i = 1; i <= 55; i++) {
        t = i / 55.0f;
        scale = HuCos(90.0f * t);
        HuSprScaleSet(lbl_1_bss_BF0, memberNo, scale, scale);
        HuSprTPLvlSet(lbl_1_bss_BF0, memberNo, t);
        HuPrcVSleep();
    }
    HuPrcEnd();
    while (TRUE) {
        HuPrcVSleep();
    }
}
