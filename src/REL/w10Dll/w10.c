#include "game/audio.h"
#include "game/data.h"
#include "game/esprite.h"
#include "game/flag.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/object.h"
#include "game/process.h"
#include "game/sprite.h"
#include "game/board/audio.h"
#include "game/board/board.h"
#include "game/board/camera.h"
#include "game/board/capsule.h"
#include "game/board/effect.h"
#include "game/board/guide.h"
#include "game/board/masu.h"
#include "game/board/math.h"
#include "game/board/mgcall.h"
#include "game/board/object.h"
#include "game/board/opening.h"
#include "game/board/player.h"
#include "game/board/scroll.h"
#include "game/board/shopevent.h"
#include "game/board/star.h"
#include "game/board/status.h"
#include "game/board/telop.h"
#include "game/board/tutorial.h"
#include "game/board/window.h"
#include "game/board/wipe.h"
#include "datadir_enum.h"
#include "math.h"

/* Not dice.h: retail passes an argument to mbDiceKillCheckAll (fn_1_2EF8). */
typedef u16 (*MBDICEPADBTNHOOK)(int playerNo);
int mbDiceExec(int playerNo, int diceType, s8 *valueTbl, int tutorialNum, BOOL padWinF, BOOL waitF, HuVecF *pos, int color);
BOOL mbDiceKillCheckAll();
void mbDicePadBtnHookSet(int playerNo, MBDICEPADBTNHOOK hook);
void mbDiceNumShrinkSet(int playerNo);

static inline BOOL mbTimeDayCheck(void)
{
    return GwSystem.curTime == 0;
}

#define W10_DIR (mbTimeDayCheck() ? DATA_w10 : DATA_w10n)

static inline float W10Fabs(register float x)
{
    asm {
        fabs x, x
    }
    return x;
}

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

void ObjectSetup(void);
void fn_1_1F4(void);
void fn_1_418(void);
void fn_1_458(OMOBJ *obj);
void fn_1_45C(void);
void fn_1_490(void);
void fn_1_494(void);
void fn_1_4BC(void);
void fn_1_554(void);
void fn_1_A68(void);
void fn_1_C3C(void);
void fn_1_D78(int mess, u8 *colorTbl);
void fn_1_E3C(int mess, u8 *posTbl, int bank, s16 *sprIdOut);
void fn_1_135C(s16 *sprId);
void fn_1_16B4(s16 *sprId);
void fn_1_1710(int bank, s16 *sprId);
void fn_1_1924(void);
void fn_1_2234(int mess, int dataNum);
void fn_1_2484(void);
void fn_1_2B34(void);
void fn_1_2CB8(void);
u16 fn_1_2EA8(int playerNo);
void fn_1_2EF8(void);
void fn_1_306C(float x, float y, float z);
void fn_1_30EC(void);

static s16 lbl_1_bss_10;
static int lbl_1_bss_0[4];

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
    GWPartySet(TRUE);
    _SetFlag(FLAG_BOARD_TUTORIAL);
    GwSystem.turnMax = 20;
    GwSystem.tagF = FALSE;
    GWBonusStarSet(FALSE);
    GWMgInstDispSet(TRUE);
    GWMgComDispSet(TRUE);
    GwSystem.mgPack = 0;
    GWVibrateSet(GwCommon.vibrateF);
    GWMessSpeedSet(GW_MESS_SPEED_NORMAL);
    mbObjectSetup(9, fn_1_1F4, fn_1_418);
}

void fn_1_1F4(void)
{
    int boardNo = mbBoardNoGet();

    HuAudSndGrpSetSet(28);
    mbObjDirSet(DATA_w10, DATA_w10n);
    mbMasuInit(W10_DIR);
    lbl_1_bss_10 = mbObjCreate(W10_DIR | 1, NULL, FALSE);
    mbObjAttrSet(lbl_1_bss_10, 0x40000001);
    mbObjPosSet(lbl_1_bss_10, 0.0f, 0.0f, 0.0f);
    mbObjCullRadiusSet(lbl_1_bss_10, -1.0f);
    mbScrollInit(0);
    mbCapThrowColCreate(-1);
    mbLightFuncSet(fn_1_45C, fn_1_490);
    mbOpeningInstHookSet(NULL);
    mbOpeningStarInstHookSet(NULL);
    mbev_ShopInit(W10_DIR | 2);
    HuDataDirClose(W10_DIR);
    omAddObjEx(mbObjMan, 0x8000, 0, 0, -1, fn_1_458);
    mbStarMasuNextSet(mbMasuFind_TypeSearch(-1, 7));
    fn_1_494();
}

void fn_1_418(void)
{
    if (lbl_1_bss_10 >= 0) {
        mbObjKill(lbl_1_bss_10);
    }
}

void fn_1_458(OMOBJ *obj)
{
}

void fn_1_45C(void)
{
    Hu3DModelLightInfoSet(mbObjModelIDGet(lbl_1_bss_10), 1);
}

void fn_1_490(void)
{
}

void fn_1_494(void)
{
    mbTutorialMainFuncSet(fn_1_4BC);
}

void fn_1_4BC(void)
{
    static s8 motTbl[] = { 1, 12, 21, 7, -1 };
    mbTutorialGuideCreate(motTbl, TRUE);
    switch (mbTutorialModeGet()) {
        case 0:
            fn_1_2CB8();
            fn_1_554();
            fn_1_A68();
            mbTutorialModeSet(1);
            break;

        case 1:
            mbTutorialCallWait(1);
            fn_1_C3C();
            fn_1_1924();
            fn_1_2484();
            fn_1_2B34();
            mbTutorialModeSet(2);
            mbTutorialVSleep();
            mbTutorialExitOnSet(FALSE);
            mbTutorialExitSet();
            break;
    }
    mbTutorialCallWait(24);
}

void fn_1_554(void)
{
    int winNo;

    fn_1_306C(-0.75f, -0.7f, -800.0f);
    mbTutorialTurnCall(1);
    mbTutorialWinMesExec(0x2A0008);
    mbTutorialCallWait(6);
    winNo = mbTutorialWinCreate(0x2A0009);
    mbWinInsertMesSet(winNo, mbPlayerNameMesGet(0), 0);
    mbWinInsertMesSet(winNo, (u32)"1", 1);
    mbTutorialWinKeyWait(winNo);
    mbTutorialCallWait(10);
    mbTutorialWinMesExec(0x2A000A);
    mbTutorialWinMesMasuExec(0x2A000B, 0xB0000);
    mbTutorialTurnCall(2);
    mbTutorialMesMasuCall(10, 0x2A000C, 0xB0001);
    mbTutorialTurnCall(3);
    mbTutorialMesMasuCall(4, 0x2A000D, 0xB0002);
    mbTutorialTurnCall(4);
    mbTutorialMesMasuCall(4, 0x2A000E, 0xB0003);
    mbTutorialCallWait(2);
    fn_1_30EC();
    mbWipeDissolveFadeIn();
    mbTutorialWinMesExec(0x2A000F);
    mbWipeDissolveFadeOut();
    mbTutorialTurnCall(5);
    mbTutorialMesMasuCall(4, 0x2A0010, 0xB0004);
    mbTutorialTurnCall(5);
    mbTutorialMesMasuCall(4, 0x2A0011, 0xB0005);
    mbTutorialCallWait(3);
    mbCapMasuPlayerTypeSet(mbMasuFind_MAttrIdGet(-1, 1), 10, 3);
    mbCapMasuPlayerTypeSet(mbMasuFind_MAttrIdGet(-1, 2), 20, 0);
    mbPlayerCapsuleAdd(0, 12);
    mbPlayerCapsuleAdd(1, 11);
    mbPlayerCapsuleAdd(3, 0);
    mbTutorialWinMesExec(0x2A0014);
    mbTutorialTurnCall(8);
    mbTutorialCallResult(21, 11);
    mbTutorialMesMasuCall(22, 0x2A0015, 0xB0008);
    mbTutorialCallResult(19, 1);
    mbTutorialWinMesExec(0x2A0016);
    mbTutorialCallResult(20, 23);
    mbTutorialMesCall(3, 0x2A0017);
    mbTutorialCapsuleUseCall(0);
    mbTutorialMesCall(16, 0x2A0018);
    mbTutorialTurnCall(4);
    mbTutorialTurnCall(7);
    mbTutorialCallResult(21, 31);
    mbTutorialGuideCall(2);
    mbTutorialCapsuleUseCall(12);
    mbTutorialMesCall(16, 0x2A0019);
    mbTutorialCallResult(17, mbMasuFind_MAttrIdGet(-1, 4));
    mbTutorialWinMesExec(0x2A001A);
    mbTutorialMesCall(18, 0x2A001B);
    mbTutorialTurnCall(3);
    mbTutorialCallWait(4);
    mbWipeDissolveFadeOut();
    mbCameraPlayerViewSetFast(GwSystem.turnPlayerNo, 0);
    mbWipeDissolveFadeIn();
    mbTutorialWinMesExec(0x2A001C);
    mbTutorialCapsuleUseCall(11);
    mbTutorialCallResult(17, mbMasuFind_MAttrIdGet(-1, 4));
    mbTutorialMesCall(18, 0x2A001D);
    mbTutorialTurnCall(1);
    mbTutorialMesCall(4, 0x2A001E);
    mbTutorialCapsuleUseCall(23);
    mbTutorialMesCall(16, 0x2A001F);
    mbTutorialCallResult(17, mbMasuFind_MAttrIdGet(-1, 8));
    mbTutorialMesCall(18, 0x2A0020);
    mbTutorialTurnCall(5);
    mbTutorialMultiCall(9, 1);
    mbPlayerMotIdleSet(GwSystem.turnPlayerNo);
    mbTutorialWinMesExec(0x2A0021);
    mbTutorialGuideCall(4);
    mbCameraStackPush();
    mbCameraMoveMasu(mbMasuFind_MAttrIdGet(-1, 2), NULL, NULL, -1.0f, -1.0f, 60);
    mbCameraMoveWait();
    mbTutorialWinMesExec(0x2A0025);
    mbCameraStackPop(40);
    mbCameraMoveWait();
    mbTutorialMultiCall(9, 3);
    mbPlayerMotIdleSet(GwSystem.turnPlayerNo);
    mbTutorialWinMesExec(0x2A0022);
    mbMoveNumDispSet(GwSystem.turnPlayerNo, FALSE);
    mbCameraStackPush();
    mbCameraMoveMasu(mbMasuFind_MAttrIdGet(-1, 2), NULL, NULL, -1.0f, -1.0f, 30);
    mbCameraMoveWait();
    mbTutorialWinMesExec(0x2A0026);
    mbCameraStackPop(20);
    mbCameraMoveWait();
    mbMoveNumDispSet(GwSystem.turnPlayerNo, TRUE);
    mbTutorialCapsuleUseCall(31);
    mbTutorialMesCall(16, 0x2A0023);
    mbTutorialTurnCall(1);
    mbTutorialMesCall(4, 0x2A0024);
}

void fn_1_A68(void)
{
    int rotTime;
    int starNum;
    int i;
    int winNo;
    int grpId;

    mbTutorialCallWait(2);
    fn_1_30EC();
    mbStatusDispForceSetAll(FALSE);
    mbWipeDissolveFadeIn();
    mbTutorialWinMesExec(0x2A0027);
    starNum = 3;
    grpId = mbTelopTimeSprCreate();
    mbTutorialSprGrpSet(grpId);
    mbTelopTimeStarSet(grpId, starNum);
    HuSprGrpPosSet(grpId, 288.0f, 176.0f);
    winNo = mbTutorialWinCreate(0x2A0028);
    for (i = 0; i <= 30; i++) {
        mbTelopTimeTPLvlSet(grpId, (1.0f / 30.0f) * i);
        HuPrcVSleep();
    }
    rotTime = 0;
    while (!mbWinDoneCheck(winNo)) {
        rotTime++;
        if (rotTime >= 60) {
            rotTime = 0;
        }
        mbTelopTimeSprRotSet(grpId, (1.0f / 60.0f) * rotTime);
        HuPrcVSleep();
    }
    while (starNum != 0) {
        rotTime++;
        if (rotTime >= 60) {
            rotTime = 0;
            starNum--;
            mbTelopTimeStarSet(grpId, starNum);
        }
        mbTelopTimeSprRotSet(grpId, (1.0f / 60.0f) * rotTime);
        HuPrcVSleep();
    }
    mbWipeFadeOut();
    mbTutorialSprGrpKill(grpId);
}

void fn_1_C3C(void)
{
    int i;

    for (i = 0; i < 4; i++) {
        mbPlayerDispSet(i, FALSE);
    }
    fn_1_306C(-0.75f, -0.7f, -800.0f);
    mbWipeDissolveFadeIn();
    mbGuideFadeIn(mbTutorialGuideGet());
    mbTutorialWinMesExec(0x2A0029);
    mbWipeDissolveFadeOut();
    mbTutorialViewMasuSet(mbMasuFind_TypeSearch(-1, 6));
    mbWipeDissolveFadeIn();
    mbTutorialWinMesMasuExec(0x2A002A, 0xB0005);
    mbTutorialWinMesMasuExec(0x2A002B, 0xB0006);
    mbTutorialWinMesExec(0x2A002C);
    mbWipeDissolveFadeOut();
    mbTutorialViewMasuSet(mbMasuFind_TypeSearch(-1, 7));
    mbTutorialVSleep();
    mbCameraZoomSet(mbCameraPlayerViewZoomGet(1));
    mbWipeDissolveFadeIn();
    mbTutorialWinMesExec(0x2A003E);
    mbTutorialWinMesExec(0x2A003F);
    mbStarDispSetAll(FALSE);
    mbMasuTypeSet(mbMasuFind_TypeSearch(-1, 7), 1);
    mbTutorialWinMesExec(0x2A0040);
    mbWipeDissolveFadeOut();
}

void fn_1_D78(int mess, u8 *colorTbl)
{
    int i;
    int time;
    int winNo;

    winNo = mbTutorialWinCreate(mess);
    for (time = 0; time <= 36U; time++) {
        for (i = 0; i < 4; i++) {
            mbStatusRainbowSet(i, time / 36.0f, colorTbl[i]);
        }
        mbTutorialVSleep();
    }
    mbTutorialWinKeyWait(winNo);
}

static HuVec2f lbl_1_data_8[] = {
    { 150.8f, 129.59999f },
    { 425.2f, 129.59999f },
    { 150.8f, 165.59999f },
    { 425.2f, 165.59999f },
    { 150.8f, 201.59999f },
    { 425.2f, 201.59999f },
    { 150.8f, 237.59999f },
    { 425.2f, 237.59999f },
    { 150.8f, 273.59998f },
    { 425.2f, 273.59998f },
};

static u8 lbl_1_data_58[] = { 0, 1, 2, 3, 0, 0, 4, 0, 0 };

void fn_1_E3C(int mess, u8 *posTbl, int bank, s16 *sprIdOut)
{
    int i;
    int sprIdA;
    int sprIdB;
    int winNo;
    float t;
    float fade;
    float scaleX;
    float scaleY;
    float moveT;
    HuVecF pos;

    sprIdA = -1;
    sprIdB = -1;
    for (i = 0; i < 4; i++) {
        mbStatusPosGet(i, &pos);
        mbStatusMoveTo(i, &pos, (HuVecF *)&lbl_1_data_8[posTbl[i]]);
    }
    while (!mbStatusOffCheckAll()) {
        mbTutorialVSleep();
    }
    winNo = mbTutorialWinCreate(mess);
    if (bank >= 0) {
        sprIdA = mbTutorialSprCreate(mbBoardDataNumGet(0x5008A));
        espPriSet(sprIdA, 90);
        espPosSet(sprIdA, 288.0f, 201.59999f);
        espScaleSet(sprIdA, 0.5f, 0.5f);
        sprIdB = mbTutorialSprCreate(mbBoardDataNumGet(0x50084));
        espPriSet(sprIdB, 100);
        espBankSet(sprIdB, lbl_1_data_58[bank]);
        espPosSet(sprIdB, 288.0f, -201.59999f);
        espScaleSet(sprIdB, 0.75f, 0.75f);
        mbAudFXPlay(0x458);
        for (i = 1; i <= 30; i++) {
            t = i / 30.0f;
            scaleX = 0.5f * mbSinDeg(90.0f * t) + 1.5f * mbSinDeg(180.0f * t);
            scaleY = 0.5f * mbSinDeg(90.0f * t) + 1.5f * W10Fabs(mbSinDeg(360.0f * t));
            espPosSet(sprIdA, 288.0f - 32.0f * (1.0f - t), 201.59999f + 64.0f * mbSinDeg(180.0f * t));
            espScaleSet(sprIdA, scaleX, scaleY);
            espZRotSet(sprIdA, 360.0f * -t);
            mbTutorialVSleep();
        }
        for (i = 1; i <= 20; i++) {
            moveT = i / 20.0f;
            espPosSet(sprIdB, 288.0f, 100.0f * moveT - 30.0f);
            mbTutorialVSleep();
        }
    }
    mbTutorialWinKeyWait(winNo);
    if (bank >= 0) {
        if (sprIdOut == NULL) {
            for (i = 0; i < 12U; i++) {
                fade = i / 12.0f;
                espScaleSet(sprIdA, 0.5f * (1.0f - fade), 0.5f * (1.0f - fade));
                espTPLvlSet(sprIdA, 1.0f - fade);
                espTPLvlSet(sprIdB, 1.0f - fade);
                mbTutorialVSleep();
            }
            mbTutorialSprKill(sprIdA);
            mbTutorialSprKill(sprIdB);
            sprIdA = sprIdB = -1;
        } else {
            sprIdOut[0] = sprIdA;
            sprIdOut[1] = sprIdB;
        }
    }
}

void fn_1_135C(s16 *sprId)
{
    int unusedA = -1;
    int unusedB = -1;
    int i;
    float t;
    float scale;
    float scaleB;
    HuVecF pos;

    if (sprId != NULL) {
        for (i = 1; i <= 12U; i++) {
            t = i / 12.0f;
            scale = 0.1f + 0.4f * cos(M_PI * (90.0f * t) / 180.0);
            espScaleSet(sprId[0], scale, scale);
            mbTutorialVSleep();
        }
        for (i = 0; i < 4; i++) {
            mbStatusPosGet(i, &pos);
            if (pos.x >= 288.0f) {
                pos.x = 704.0f;
            } else {
                pos.x = -128.0f;
            }
            if (pos.y > 217.59999f) {
                pos.y += 128.0f;
            } else if (pos.y < 185.59999f) {
                pos.y -= 128.0f;
            }
            mbStatusMoveSet(i, NULL, &pos, 1, 15);
        }
        mbAudFXPlay(0x459);
        mbMgCallVsEffCreate();
        for (i = 1; i <= 30U; i++) {
            t = i / 30.0f;
            scale = 0.1f + 3.0f * mbSinDeg(90.0f * t);
            espScaleSet(sprId[0], scale, scale);
            espTPLvlSet(sprId[0], 1.0f - t);
            espZRotSet(sprId[0], 360.0f * mbSinDeg(90.0f * t));
            espPosSet(sprId[1], 288.0f, 70.0f + 8.0f * t);
            scaleB = 0.75f + 0.25f * t;
            espScaleSet(sprId[1], scaleB, scaleB);
            mbTutorialVSleep();
        }
        espDispOff(sprId[0]);
    }
}

void fn_1_16B4(s16 *sprId)
{
    if (sprId[1] >= 0) {
        mbTutorialSprKill(sprId[1]);
    }
    if (sprId[0] >= 0) {
        mbTutorialSprKill(sprId[0]);
    }
    sprId[1] = sprId[0] = -1;
}

static u8 lbl_1_data_61[] = { 0, 1, 2, 3, 0, 0, 4, 0, 0 };

void fn_1_1710(int bank, s16 *sprId)
{
    int time;
    int unused = -1;
    int newSprId;
    int i;
    float t;

    newSprId = -1;
    newSprId = mbTutorialSprCreate(mbBoardDataNumGet(0x50084));
    espPriSet(newSprId, 100);
    espBankSet(newSprId, lbl_1_data_61[bank]);
    espPosSet(newSprId, 288.0f, -201.59999f);
    espScaleSet(newSprId, 1.0f, 1.0f);
    for (i = 1; i <= 50; i++) {
        if (i <= 20) {
            t = i / 20.0f;
            espPosSet(newSprId, 288.0f, 108.0f * t - 30.0f);
        }
        time = i - 6;
        if (time >= 0 && time <= 30) {
            t = time / 30.0f;
            espPosSet(sprId[1], 288.0f, 78.0f + 250.0f * t);
            espZRotSet(sprId[1], 40.0f * t);
            espTPLvlSet(sprId[1], 1.0f - t);
        }
        mbTutorialVSleep();
    }
    espDispOff(sprId[1]);
    mbTutorialSprKill(sprId[1]);
    sprId[1] = newSprId;
}

static u8 lbl_1_data_6A[] = { 0, 1, 8, 9 };
static u8 lbl_1_data_6E[] = { 2, 3, 6, 7 };
static u8 lbl_1_data_72[] = { 2, 6, 3, 7 };
static u8 lbl_1_data_76[] = { 0, 4, 8, 5 };
static u8 lbl_1_data_7A[] = { 1, 2, 3, 1 };
static u8 lbl_1_data_7E[] = { 1, 1, 1, 1 };
static u8 lbl_1_data_82[] = { 1, 1, 2, 2 };
static u8 lbl_1_data_86[] = { 2, 2, 1, 2 };
static u8 lbl_1_data_8A[] = { 1, 1, 1, 2 };

void fn_1_1924(void)
{
    int i;
    int winNo;
    s16 sprId[2];

    fn_1_30EC();
    mbWipeDissolveFadeIn();
    mbTutorialWinMesExec(0x2A002D);
    mbEffFadeCreate(16, 96);
    mbEffFadeCameraSet(2);
    mbStatusColorAllSet(0);
    for (i = 0; i < 4; i++) {
        mbStatusLayoutSet(i, 0);
    }
    mbStatusDispSetAll(TRUE);
    mbTutorialWinMesExec(0x2A002E);
    fn_1_E3C(0x2A002F, lbl_1_data_6A, -1, NULL);
    fn_1_D78(0x2A0030, lbl_1_data_7A);
    fn_1_D78(0x2A0031, lbl_1_data_7E);
    fn_1_E3C(0x2A0032, lbl_1_data_6E, 0, NULL);
    fn_1_D78(0x2A0033, lbl_1_data_86);
    fn_1_D78(0x2A0034, lbl_1_data_82);
    fn_1_E3C(0x2A0035, lbl_1_data_72, 2, NULL);
    fn_1_D78(0x2A0036, lbl_1_data_86);
    fn_1_D78(0x2A0037, lbl_1_data_8A);
    fn_1_E3C(0x2A0038, lbl_1_data_76, 1, sprId);
    mbTutorialWinMesExec(0x2A0039);
    fn_1_135C(sprId);
    mbTutorialMgCallExec(1);
    mbTutorialWinMesExec(0x2A003A);
    winNo = mbTutorialWinCreate(0x2A003B);
    fn_1_1710(3, sprId);
    mbTutorialWinWait(winNo);
    mbGuideMotionShiftSet(mbTutorialGuideGet(), 12, TRUE);
    fn_1_1710(6, sprId);
    mbTutorialWinKeyWait(winNo);
    mbTutorialWinMesExec(0x2A003C);
    mbWipeDissolveFadeOut();
    mbEffFadeOutSet(1);
    mbStatusDispForceSetAll(FALSE);
    mbTutorialMgCallClose();
    fn_1_16B4(sprId);
}

void fn_1_2234(int mess, int dataNum)
{
    HuVecF pos3D;
    HuVecF pos = { 0.0f, 0.2f, -650.0f };
    int i;
    int winNo;
    int mdlId;
    float t;

    winNo = mbTutorialWinCreate(mess);
    mdlId = mbTutorialModelCreate(dataNum, FALSE);
    mbObjCameraSet(mdlId, 4);
    mbNormPosto3D(&pos, 4, &pos3D);
    mbObjPosSetV(mdlId, &pos3D);
    for (i = 0; i <= 30U; i++) {
        t = i / 30.0f;
        mbObjScaleSet(mdlId, 2.0f * t, 2.0f, 2.0f * t);
        mbObjRotSet(mdlId, 0.0f, -720.0f * (1.0f - t), 0.0f);
        mbTutorialVSleep();
    }
    mbTutorialWinKeyWait(winNo);
    for (i = 0; i <= 12U; i++) {
        t = i / 12.0f;
        mbObjScaleSet(mdlId, 2.0f * (1.0f - t), 2.0f, 2.0f * (1.0f - t));
        mbObjRotSet(mdlId, 0.0f, 720.0f * t, 0.0f);
        mbTutorialVSleep();
    }
    mbTutorialModelKill(mdlId);
}

void fn_1_2484(void)
{
    fn_1_30EC();
    mbWipeDissolveFadeIn();
    mbTutorialWinMesExec(0x2A0041);
    mbTutorialWinMesExec(0x2A0042);
    fn_1_2234(0x2A0043, 0xB000E);
    fn_1_2234(0x2A0044, 0xB000F);
    fn_1_2234(0x2A0045, 0xB0010);
    mbTutorialWinMesExec(0x2A0046);
    mbWipeDissolveFadeOut();
}

void fn_1_2B34(void)
{
    HuVecF pos;
    int i;
    int masuId;

    masuId = mbTutorialViewSet();
    mbTutorialVSleep();
    mbCameraOffsetSet(0.0f, 130.0f, 0.0f);
    mbCameraRotSet(-20.0f, 0.0f, 0.0f);
    mbMasuPosGet(masuId, &pos);
    pos.x -= 300.0f;
    for (i = 0; i < 4; i++) {
        mbPlayerDispSet(i, TRUE);
        mbPlayerPosSetV(i, &pos);
        pos.x += 200.0f;
    }
    mbWipeDissolveFadeIn();
    mbTutorialWinMesExec(0x2A0047);
    for (i = 0; i < 4; i++) {
        mbPlayerWinLoseVoicePlay(i, 7, 0x243);
        mbPlayerMotionShiftSet(i, 7, 0.0f, 8.0f, 0);
    }
    for (i = 0; i < 4; i++) {
        mbPlayerMotionEndWait(i);
    }
    for (i = 0; i < 60U; i++) {
        mbTutorialVSleep();
    }
    mbWipeFadeOut();
}

void fn_1_2CB8(void)
{
    static HuVecF guidePos = { -0.75f, -0.7f, -750.0f };
    HuVecF pos;
    int playerTbl[4] = { 3, 0, 2, 1 };
    int i;
    int j;
    int winNo;
    int masuId;
    OMOBJ *guide;

    mbTutorialCallWait(0);
    masuId = mbTutorialViewSet();
    mbTutorialVSleep();
    mbCameraOffsetSet(0.0f, 130.0f, 0.0f);
    mbCameraRotSet(-20.0f, 0.0f, 0.0f);
    fn_1_306C(-0.75f, -0.7f, -800.0f);
    mbMasuPosGet(masuId, &pos);
    pos.x -= 300.0f;
    for (i = 0; i < 4; i++) {
        mbPlayerPosSetV(playerTbl[i], &pos);
        pos.x += 200.0f;
    }
    mbWipeFadeIn();
    guide = mbTutorialGuideGet();
    mbGuideFadeIn(guide);
    mbGuideMotionShiftSet(guide, 12, TRUE);
    winNo = mbTutorialWinCreate(0x2A0000);
    mbTutorialWinKeyWait(winNo);
    mbGuideMotionShiftSet(guide, 12, TRUE);
    mbTutorialWinMesExec(0x2A0001);
    fn_1_2EF8();
    mbTutorialWinMesExec(0x2A0007);
    mbGuideMotionShiftSet(guide, 21, TRUE);
    while (!mbGuideMotionCheck(guide)) {
        mbTutorialVSleep();
    }
    mbWipeFadeOut();
    for (j = 0; j < 4; j++) {
        mbPlayerPosReset(j);
    }
}

u16 fn_1_2EA8(int playerNo)
{
    if (lbl_1_bss_0[playerNo] != 0 && --lbl_1_bss_0[playerNo] == 0) {
        return PAD_BUTTON_A;
    }
    return 0;
}

void fn_1_2EF8(void)
{
    static int diceTbl[4] = { 9, 7, 5, 2 };
    int i;
    int winNo;

    for (i = 0; i < 4; i++) {
        mbDiceExec(i, 0, NULL, diceTbl[i] - 1, FALSE, FALSE, NULL, 0);
        lbl_1_bss_0[i] = mbRandMod(30) + 30;
        mbDicePadBtnHookSet(i, fn_1_2EA8);
    }
    while (!mbDiceKillCheckAll(i)) {
        mbTutorialVSleep();
    }
    mbTutorialWinMesExec(0x2A0002);
    for (i = 0; i < 4; i++) {
        winNo = mbTutorialWinCreate(i + 0x2A0003);
        mbWinInsertMesSet(winNo, mbPlayerNameMesGet(i), 0);
        mbTutorialWinKeyWait(winNo);
        mbDiceNumShrinkSet(i);
        mbStatusDispSet(i, TRUE);
        mbPlayerWinLoseVoicePlay(i, 12, 0x243);
        mbPlayerMotionShiftSet(i, 12, 0.0f, 8.0f, 0);
        mbPlayerMotionEndWait(i);
        mbPlayerMotIdleSet(i);
    }
    HuPrcSleep(30);
}

void fn_1_306C(float x, float y, float z)
{
    HuVecF pos;
    OMOBJ *guide;
    int mdlId;

    pos.x = x;
    pos.y = y;
    pos.z = z;
    guide = mbTutorialGuideGet();
    mdlId = mbGuideModelGet(guide);
    mbNormPosto3D(&pos, 4, &pos);
    mbObjPosSetV(mdlId, &pos);
}

void fn_1_30EC(void)
{
    static HuVecF center = { 0.0f, 0.0f, 0.0f };
    mbCameraFocusReset();
    mbCameraMoveOnSet(FALSE);
    mbCameraCenterSetV(&center);
    mbCameraZoomSet(10000.0f);
    mbCameraRotSet(-40.0f, 0.0f, 0.0f);
}
