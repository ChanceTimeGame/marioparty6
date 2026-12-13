#include "game/audio.h"
#include "game/data.h"
#include "game/esprite.h"
#include "game/flag.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/object.h"
#include "game/process.h"
#include "game/board/audio.h"
#include "game/board/board.h"
#include "game/board/camera.h"
#include "game/board/capsule.h"
#include "game/board/guide.h"
#include "game/board/masu.h"
#include "game/board/math.h"
#include "game/board/object.h"
#include "game/board/opening.h"
#include "game/board/player.h"
#include "game/board/scroll.h"
#include "game/board/status.h"
#include "game/board/telop.h"
#include "game/board/tutorial.h"
#include "game/board/window.h"
#include "game/board/wipe.h"
#include "datadir_enum.h"
#include "math.h"

/* The board has one data directory (w11) for day and night. */
static inline BOOL mbTimeDayCheck(void)
{
    return GwSystem.curTime == 0;
}

#define W11_DIR (mbTimeDayCheck() ? DATA_w11 : DATA_w11)

typedef struct W11_SPLINEWORK {
    BOOL startF;
    BOOL endF;
    int idx;
    float t;
    float startSlope;
    float endSlope;
} W11_SPLINEWORK;

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

void ObjectSetup(void);
void fn_1_1F4(void);
void fn_1_510(void);
void fn_1_550(OMOBJ *obj);
void fn_1_554(void);
void fn_1_588(void);
int fn_1_58C(int playerNo, s16 masuId);
void fn_1_5DC(int playerNo, s16 masuId);
void fn_1_918(void);
void fn_1_940(void);
void fn_1_984(void);
void fn_1_C00(int mess, int sprDataNum, int bankDataNum, int bank);
void fn_1_DF0(void);
void fn_1_F20(float t);
void fn_1_10A0(float t);
void fn_1_1200(void);
void fn_1_127C(float x, float y, float z);
void fn_1_12FC(float *tbl, int stride, W11_SPLINEWORK *work, float t);
float fn_1_1454(float *tbl, int stride, W11_SPLINEWORK *work);

static s16 lbl_1_bss_4;
static s16 lbl_1_bss_2;
static s16 lbl_1_bss_0;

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
    GWPartySet(FALSE);
    _SetFlag(FLAG_BOARD_TUTORIAL);
    GwSystem.turnMax = 20;
    GwSystem.tagF = FALSE;
    GWBonusStarSet(FALSE);
    GWMgInstDispSet(TRUE);
    GWMgComDispSet(TRUE);
    GwSystem.mgPack = 0;
    GWVibrateSet(GwCommon.vibrateF);
    GWMessSpeedSet(GW_MESS_SPEED_NORMAL);
    mbObjectSetup(10, fn_1_1F4, fn_1_510);
}

void fn_1_1F4(void)
{
    int boardNo = mbBoardNoGet();

    HuAudSndGrpSetSet(28);
    mbObjDirSet(DATA_w11, DATA_w11);
    mbMasuInit(W11_DIR);
    lbl_1_bss_4 = mbObjCreate(W11_DIR | 1, NULL, FALSE);
    mbObjAttrSet(lbl_1_bss_4, 0x40000001);
    mbObjPosSet(lbl_1_bss_4, 0.0f, 0.0f, 0.0f);
    mbObjCullRadiusSet(lbl_1_bss_4, -1.0f);
    mbScrollInit(0);
    mbCapThrowColCreate(-1);
    mbLightFuncSet(fn_1_554, fn_1_588);
    mbOpeningInstHookSet(NULL);
    mbOpeningStarInstHookSet(NULL);
    mbev_MasuMoveEndSet(fn_1_58C);
    lbl_1_bss_2 = mbObjCreate(W11_DIR | 2, NULL, FALSE);
    mbObjAttrSet(lbl_1_bss_2, 0x40000002);
    lbl_1_bss_0 = mbObjCreate(W11_DIR | 3, NULL, FALSE);
    mbObjAttrSet(lbl_1_bss_0, 0x40000041);
    mbObjMotionTimeSet(lbl_1_bss_0, 20.0f);
    mbObjMotionShapeTimeSet(lbl_1_bss_0, 20.0f);
    mbObjMotionSpeedSet(lbl_1_bss_0, 0.0f);
    mbObjMotionShapeSpeedSet(lbl_1_bss_0, 0.0f);
    HuDataDirClose(W11_DIR);
    omAddObjEx(mbObjMan, 0x8000, 0, 0, -1, fn_1_550);
    fn_1_918();
}

void fn_1_510(void)
{
    if (lbl_1_bss_4 >= 0) {
        mbObjKill(lbl_1_bss_4);
    }
}

void fn_1_550(OMOBJ *obj)
{
}

void fn_1_554(void)
{
    Hu3DModelLightInfoSet(mbObjModelIDGet(lbl_1_bss_4), 1);
}

void fn_1_588(void)
{
}

int fn_1_58C(int playerNo, s16 masuId)
{
    if (mbMasuMAttrGet(masuId) & 1) {
        fn_1_5DC(playerNo, masuId);
    }
    return 0;
}

void fn_1_5DC(int playerNo, s16 masuId)
{
    static HuVecF guidePos = { -0.75f, -0.7f, -750.0f };
    HuVecF pos;
    HuVecF vel;
    int motId[3];
    u32 i;
    int time;
    float prevTime;
    float motTime;

    motId[0] = 0;

    mbMoveNumDispSet(playerNo, FALSE);
    motId[1] = mbPlayerMotionCreate(playerNo, 0x930017);
    motId[2] = mbPlayerMotionCreate(playerNo, 0x930022);
    mbPlayerMotionShiftSet(playerNo, motId[1], 0.0f, 4.0f, 0x40000001);
    HuPrcSleep(120);
    mbObjAttrReset(lbl_1_bss_2, 0x40000002);
    mbAudFXPlay(0x604);
    mbPlayerMotionShiftSet(playerNo, 9, 0.0f, 4.0f, 0);
    HuPrcSleep(30);
    mbCameraFocusReset();
    mbPlayerMotionShiftSet(playerNo, motId[2], 0.0f, 8.0f, 0x40000001);
    mbPlayerColSnapPlayerSet(playerNo, FALSE);
    mbAudFXPlay(0x605);
    vel.x = vel.z = 0.0f;
    vel.y = -6.666667f;
    for (i = 0; i < 60; i++) {
        mbPlayerPosGet(playerNo, &pos);
        VECAdd(&pos, &vel, &pos);
        mbPlayerPosSetV(playerNo, &pos);
        vel.y += -2.7222226f;
        HuPrcVSleep();
    }
    mbTutorialCall(23);
    mbWipeDissolveFadeOut();
    mbStatusDispForceSetAll(FALSE);
    mbStatusMasuDispSet(FALSE);
    mbCameraFocusMasuSet(mbMasuFind_MAttrIdGet(-1, 2));
    mbCameraMoveOnSet(FALSE);
    mbCameraOffsetSet(0.0f, 50.0f, 0.0f);
    mbCameraRotSet(-35.0f, 0.0f, 0.0f);
    mbCameraZoomSet(3500.0f);
    mbObjMotionSpeedSet(lbl_1_bss_0, 1.0f);
    mbObjMotionShapeSpeedSet(lbl_1_bss_0, 1.0f);
    time = 30;
    mbWipeCreate(1, 0x81, time);
    time += 2;
    prevTime = -1.0f;
    while (1) {
        if (time != 0 && --time == 0) {
            mbTutorialCall(23);
        }
        Hu3DModelObjPosGet(mbObjModelIDGet(lbl_1_bss_0), "net_hook", &pos);
        mbPlayerPosSetV(playerNo, &pos);
        motTime = mbObjMotionShapeTimeGet(lbl_1_bss_0);
        if (motTime > 2.0f && prevTime <= 2.0f) {
            mbAudFXPlay(0x603);
        }
        prevTime = motTime;
        HuPrcVSleep();
    }
}

void fn_1_918(void)
{
    mbTutorialMainFuncSet(fn_1_940);
}

void fn_1_940(void)
{
    static s8 motTbl[] = { 1, 12, 21, 7, 4, 15, -1 };
    mbTutorialGuideCreate(motTbl, TRUE);
    fn_1_DF0();
    fn_1_984();
    fn_1_1200();
    mbTutorialExitSet();
    mbTutorialCallWait(24);
}

void fn_1_984(void)
{
    int winNo;

    fn_1_127C(-0.75f, -0.7f, -800.0f);
    mbTutorialCallWait(3);
    winNo = mbTutorialWinCreate(0x2A0049);
    mbTutorialWinKeyWait(winNo);
    mbTutorialTurnCall(4);
    mbTutorialWinMesExec(0x2A004A);
    mbTutorialCallWait(6);
    winNo = mbTutorialWinCreate(0x2A004B);
    mbWinInsertMesSet(winNo, mbPlayerNameMesGet(0), 0);
    mbWinInsertMesSet(winNo, (u32)"4", 1);
    mbTutorialWinKeyWait(winNo);
    mbTutorialCallWait(8);
    mbPlayerMotIdleSet(GwSystem.turnPlayerNo);
    mbTutorialWinMesExec(0x2A004C);
    fn_1_C00(0x2A004D, 0xB000C, 0x50084, 0);
    fn_1_C00(0x2A004E, 0xB000D, 0x50084, 1);
    fn_1_C00(0x2A004F, 0xB0007, 0x50084, 2);
    fn_1_C00(0x2A0050, 0xB000A, 0x50084, 3);
    mbTutorialWinMesExec(0x2A0056);
    mbCameraMovePlayer(GwSystem.turnPlayerNo, NULL, NULL, 1600.0f, -1.0f, 12);
    mbCameraMoveWait();
    mbTutorialTurnCall(5);
    fn_1_C00(0x2A0057, 0xB000B, 0x50084, 4);
    fn_1_C00(0x2A0051, 0xB0006, 0x5008E, 0);
    mbTutorialCallWait(9);
    mbPlayerMotIdleSet(GwSystem.turnPlayerNo);
    mbTutorialWinMesMasuExec(0x2A0054, 0xB0002);
    mbTutorialCallWait(9);
    mbPlayerMotIdleSet(GwSystem.turnPlayerNo);
    mbTutorialWinMesMasuExec(0x2A0055, 0xB0009);
    mbTutorialWinMesExec(0x2A0058);
    mbTutorialWinMesExec(0x2A0059);
}

void fn_1_C00(int mess, int sprDataNum, int bankDataNum, int bank)
{
    int i;
    int winNo;
    int sprId;
    int bankSprId;
    float t;

    mbTutorialCallWait(9);
    mbPlayerMotIdleSet(GwSystem.turnPlayerNo);
    winNo = mbTutorialWinCreate(mess);
    sprId = mbTutorialSprDispOn(mbBoardDataNumGet(sprDataNum));
    mbTutorialWinWait(winNo);
    mbGuideMotionShiftSet(mbTutorialGuideGet(), 12, TRUE);
    bankSprId = mbTutorialSprCreate(mbBoardDataNumGet(bankDataNum));
    espBankSet(bankSprId, bank);
    for (i = 0; i < 18U; i++) {
        t = i / 18.0f;
        espPosSet(bankSprId, 288.0f, -32.0f + 176.0f * mbSinDeg(90.0f * t));
        mbTutorialVSleep();
    }
    mbTutorialWinKeyWait(winNo);
    for (i = 0; i < 12U; i++) {
        t = 1.0f - i / 12.0f;
        espScaleSet(sprId, t, t);
        espTPLvlSet(bankSprId, t);
        mbTutorialVSleep();
    }
    mbTutorialSprKill(sprId);
    mbTutorialSprKill(bankSprId);
}

void fn_1_DF0(void)
{
    static HuVecF guidePos = { -0.75f, -0.7f, -750.0f };
    float t = 0.0f;
    OMOBJ *guide;

    mbTutorialCallWait(0);
    guide = mbTutorialGuideGet();
    mbGuideScreenSet(guide, FALSE);
    mbObjDispSet(mbGuideModelGet(guide), TRUE);
    mbGuideMotionShiftSet(guide, 15, FALSE);
    mbGuideMotionStop(guide);
    mbCameraFocusReset();
    mbCameraMoveOnSet(FALSE);
    fn_1_F20(t);
    fn_1_10A0(t);
    mbWipeFadeIn();
    while (t < 600.0f) {
        fn_1_F20(t);
        fn_1_10A0(t);
        mbTutorialVSleep();
        t += 1.2f;
    }
    mbWipeFadeOut();
    mbGuideScreenSet(guide, TRUE);
    mbObjRotSet(mbGuideModelGet(guide), 0.0f, 0.0f, 0.0f);
    mbGuideMotionSet(guide, 1, FALSE);
}

static float lbl_1_data_2C[][4] = {
    { 0.0f, 0.0f, 0.0f, 1000.0f },
    { 60.0f, 0.0f, 0.0f, 100.0f },
    { 120.0f, 0.0f, 500.0f, 0.0f },
    { 180.0f, 0.0f, 1000.0f, 0.0f },
    { 240.0f, 0.0f, 2000.0f, 0.0f },
    { 360.0f, 0.0f, 2600.0f, 0.0f },
    { 480.0f, 0.0f, 2600.0f, 0.0f },
    { -1.0f, 0.0f, 0.0f, 0.0f },
};

static float lbl_1_data_AC[][2] = {
    { 0.0f, 3000.0f },
    { 60.0f, 3000.0f },
    { 120.0f, 2500.0f },
    { 180.0f, 3000.0f },
    { 300.0f, 2000.0f },
    { 420.0f, 6000.0f },
    { 480.0f, 6000.0f },
    { -1.0f, 0.0f },
};

static float lbl_1_data_EC[][2] = {
    { 0.0f, -30.0f },
    { 60.0f, -30.0f },
    { 240.0f, -10.0f },
    { 360.0f, -60.0f },
    { -1.0f, 0.0f },
};

static float lbl_1_data_114[][2] = {
    { 0.0f, 0.0f },
    { 60.0f, 0.0f },
    { 120.0f, 30.0f },
    { 180.0f, -20.0f },
    { 270.0f, 20.0f },
    { 360.0f, 0.0f },
    { 480.0f, 0.0f },
    { -1.0f, 0.0f },
};

void fn_1_F20(float t)
{
    HuVecF center;
    W11_SPLINEWORK work;
    float rotX;
    float rotY;

    fn_1_12FC(&lbl_1_data_2C[0][0], 16, &work, t);
    center.x = fn_1_1454(&lbl_1_data_2C[0][1], 16, &work);
    center.y = fn_1_1454(&lbl_1_data_2C[0][2], 16, &work);
    center.z = fn_1_1454(&lbl_1_data_2C[0][3], 16, &work);
    mbCameraCenterSetV(&center);
    fn_1_12FC(&lbl_1_data_AC[0][0], 8, &work, t);
    rotX = fn_1_1454(&lbl_1_data_AC[0][1], 8, &work);
    mbCameraZoomSet(rotX);
    fn_1_12FC(&lbl_1_data_EC[0][0], 8, &work, t);
    rotX = fn_1_1454(&lbl_1_data_EC[0][1], 8, &work);
    fn_1_12FC(&lbl_1_data_114[0][0], 8, &work, t);
    rotY = fn_1_1454(&lbl_1_data_114[0][1], 8, &work);
    mbCameraRotSet(rotX, rotY, 0.0f);
}

static float lbl_1_data_154[][4] = {
    { 0.0f, -500.0f, 2000.0f, 4000.0f },
    { 60.0f, 500.0f, 100.0f, 300.0f },
    { 90.0f, 0.0f, 300.0f, 100.0f },
    { 120.0f, 300.0f, 700.0f, 300.0f },
    { 180.0f, 100.0f, 1200.0f, 400.0f },
    { 240.0f, -200.0f, 2000.0f, 200.0f },
    { 360.0f, 100.0f, 2600.0f, 0.0f },
    { 420.0f, 0.0f, 4000.0f, 500.0f },
    { 480.0f, 300.0f, 5000.0f, 1500.0f },
    { 540.0f, -100.0f, 8000.0f, 3000.0f },
    { -1.0f, 0.0f, 0.0f, 0.0f },
};

static float lbl_1_data_204[][2] = {
    { 0.0f, 40.0f },
    { 60.0f, 20.0f },
    { 120.0f, 0.0f },
    { 180.0f, -10.0f },
    { 240.0f, -30.0f },
    { 420.0f, -40.0f },
    { 480.0f, -60.0f },
    { -1.0f, 0.0f },
};

static float lbl_1_data_244[][2] = {
    { 0.0f, -972.0f },
    { 48.0f, -900.0f },
    { 66.0f, -828.0f },
    { 90.0f, -720.0f },
    { 180.0f, -540.0f },
    { 240.0f, -360.0f },
    { 300.0f, -180.0f },
    { 348.0f, 0.0f },
    { 390.0f, 180.0f },
    { 432.0f, 432.00003f },
    { 540.0f, 324.0f },
    { -1.0f, 0.0f },
};

void fn_1_10A0(float t)
{
    int mdlId;
    HuVecF pos;
    W11_SPLINEWORK work;
    float rotX;
    float rotY;

    mdlId = mbGuideModelGet(mbTutorialGuideGet());
    fn_1_12FC(&lbl_1_data_154[0][0], 16, &work, t);
    pos.x = fn_1_1454(&lbl_1_data_154[0][1], 16, &work);
    pos.y = fn_1_1454(&lbl_1_data_154[0][2], 16, &work);
    pos.z = fn_1_1454(&lbl_1_data_154[0][3], 16, &work);
    mbObjPosSetV(mdlId, &pos);
    fn_1_12FC(&lbl_1_data_204[0][0], 8, &work, t);
    rotX = fn_1_1454(&lbl_1_data_204[0][1], 8, &work);
    fn_1_12FC(&lbl_1_data_244[0][0], 8, &work, t);
    rotY = fn_1_1454(&lbl_1_data_244[0][1], 8, &work);
    mbObjRotSet(mdlId, rotX, rotY, 0.0f);
}

void fn_1_1200(void)
{
    mbTutorialCallWait(23);
    mbTutorialWinMesExec(0x2A005A);
    mbTutorialCallWait(23);
    mbTutorialCallEnd();
    mbTutorialWinMesExec(0x2A005B);
    mbTutorialWinMesExec(0x2A005C);
    mbTutorialExitOnSet(FALSE);
    mbWipeSpecialCreate(1, 6, 120);
    mbWipeSpecialWait();
    mbWipeFadeOutTime(1);
    mbWipeSpecialKill();
}

void fn_1_127C(float x, float y, float z)
{
    static HuVecF guidePos = { -0.75f, -0.7f, -750.0f };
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

#define SPLINE_TBL(i) (*(float *)((u8 *)tbl + stride * (i)))

void fn_1_12FC(float *tbl, int stride, W11_SPLINEWORK *work, float t)
{
    int i;
    int prev;
    float start;
    float end;
    float len;
    float rate;

    for (i = 1; t > SPLINE_TBL(i); i++) {
        if (0.0f > SPLINE_TBL(i)) {
            i--;
            t = SPLINE_TBL(i);
            break;
        }
    }
    prev = i - 1;
    start = SPLINE_TBL(prev);
    end = SPLINE_TBL(i);
    t -= start;
    len = end - start;
    rate = t / len;
    work->idx = prev;
    work->t = rate;
    work->startF = work->endF = TRUE;
    work->startSlope = work->endSlope = 0.0f;
    if (prev > 0) {
        work->startF = FALSE;
        work->startSlope = len / (end - SPLINE_TBL(prev - 1));
    }
    if (SPLINE_TBL(i + 1) >= 0.0f) {
        work->endF = FALSE;
        work->endSlope = len / (SPLINE_TBL(i + 1) - start);
    }
}

float fn_1_1454(float *tbl, int stride, W11_SPLINEWORK *work)
{
    float start;
    float end;
    float len;
    float startSlope;
    float endSlope;

    start = SPLINE_TBL(work->idx);
    end = SPLINE_TBL(work->idx + 1);
    len = end - start;
    if (work->startF) {
        startSlope = len;
    } else {
        startSlope = work->startSlope * (len + (start - SPLINE_TBL(work->idx - 1)));
    }
    if (work->endF) {
        endSlope = len;
    } else {
        endSlope = work->endSlope * (len + (SPLINE_TBL(work->idx + 2) - end));
    }
    return mbHermiteCalc(start, end, startSlope, endSlope, work->t);
}
