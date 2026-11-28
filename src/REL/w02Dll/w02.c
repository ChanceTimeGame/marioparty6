/* @@HEAD@@ */
#include "REL/w02Dll.h"
#include "game/audio.h"
#include "game/charman.h"
#include "game/data.h"
#include "game/gamework.h"
#include "game/main.h"
#include "game/memory.h"
#include "game/pad.h"
#include "game/sprite.h"
#include "game/wipe.h"
#include "game/board/audio.h"
#include "game/board/camera.h"
#include "game/board/capevent.h"
#include "game/board/capsule.h"
#include "game/board/exit.h"
#include "game/board/guide.h"
#include "game/board/math.h"
#include "game/board/opening.h"
#include "game/board/scroll.h"
#include "game/board/shopevent.h"
#include "game/board/star.h"
#include "game/board/telop.h"
#include "game/board/window.h"
#include "game/board/wipe.h"
#include "string.h"
#include "math.h"

/* sprite.h leaves it out (WipeImage breaks with it) */
void HuSprTexLoad(ANIMDATA *anim, s16 bmpNo, s16 texMapId, GXTexWrapMode wrapS, GXTexWrapMode wrapT, GXTexFilter filter);
s16 HmfInverseMtxF3X3(Mtx src, Mtx dst);

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

/* .bss is laid out in reverse definition order */
MBOBJID lbl_1_bss_5C;
s32 lbl_1_bss_4C[4];
s32 lbl_1_bss_3C[4];
s32 lbl_1_bss_2C[4];
void *lbl_1_bss_18[5];
s16 lbl_1_bss_14;
OMOBJ *lbl_1_bss_10;
OMOBJ *lbl_1_bss_C;
W02_WORK *lbl_1_bss_8;
W02_BOARDWORK *lbl_1_bss_4;
OMOBJ *lbl_1_bss_0;

HuVecF lbl_1_data_0[3] = {
    { 1790.0f, 0.0f, -1960.0f },
    { 1455.0f, 0.0f, -2145.0f },
    { 1275.0f, 0.0f, -2480.0f }
};
HuVecF lbl_1_data_24[7] = {
    { 0.0f, -12.0f, 0.0f },
    { 0.0f, -45.0f, 0.0f },
    { 0.0f, -78.0f, 0.0f },
    { -1010.0f, -395.0f, 382.0f },
    { -2825.0f, -395.0f, 285.0f },
    { 0.0f, 60.0f, 0.0f },
    { 0.0f, 160.0f, 0.0f }
};
HuVecF lbl_1_data_78[6] = {
    { -3840.0f, 470.0f, -4105.0f },
    { -3840.0f, 1690.0f, -4535.0f },
    { -3840.0f, 1690.0f, -4535.0f },
    { -2735.0f, 1690.0f, -5795.0f },
    { -2735.0f, 1690.0f, -5795.0f },
    { -1825.0f, 470.0f, -5795.0f }
};
HuVecF lbl_1_data_C0[6] = {
    { 0.0f, 0.0f, 0.0f },
    { 90.0f, 180.0f, 0.0f },
    { 90.0f, 0.0f, 0.0f },
    { 90.0f, -90.0f, 0.0f },
    { 90.0f, 90.0f, 0.0f },
    { 0.0f, 90.0f, 0.0f }
};
char *lbl_1_data_1C0[16] = {
    "arrowhook1", "arrowhook2", "arrowhook3", "arrowhook4", "arrowhook5", "arrowhook6", "arrowhook7", "arrowhook8", "arrowhook9", "arrowhook10", "arrowhook11", "arrowhook12", "arrowhook13", "arrowhook14", "arrowhook15", "arrowhook16"
};
char *lbl_1_data_234[5] = {
    "sakuhook1", "sakuhook2", "sakuhook3", "sakuhook4", "sakuhook5"
};
char *lbl_1_data_284[6] = {
    "belthook1", "belthook2", "belthook3", "belthook4", "belthook5", "belthook6"
};
char *lbl_1_data_2F0[9] = {
    "stfhook1", "stfhook2", "stfhook3", "stfhook4", "stfhook5", "stfhook6", "stfhook7", "stfhook8", "stfhook9"
};
char *lbl_1_data_32C[2] = {
    "planthook1", "planthook2"
};
char *lbl_1_data_348[2] = {
    "tankhook1", "tankhook2"
};
char *lbl_1_data_418[19] = {
    "pipehook1", "pipehook2", "pipehook3", "pipehook4", "pipehook5", "pipehook6", "pipehook7", "pipehook8", "pipehook9", "pipehook10", "pipehook11", "pipehook12", "pipehook13", "pipehook14", "pipehook15", "pipehook16", "pipehook17", "pipehook18", "pipehook19"
};
char *lbl_1_data_490[4] = {
    "steamhook1", "steamhook2", "steamhook3", "steamhook4"
};
char *lbl_1_data_4B8[2] = {
    "flifthook1", "flifthook2"
};
char *lbl_1_data_4D4[2] = {
    "machook1", "machook2"
};
HuVecF lbl_1_data_4DC = { -53.0f, 0.0f, 0.0f };
HuVecF lbl_1_data_4E8 = { 28.0f, -160.0f, -3094.0f };
float lbl_1_data_4F4 = 13139.0f;
HuVecF lbl_1_data_4F8 = { 282.0f, 0.0f, 0.0f }; /* unreferenced */
HuVecF lbl_1_data_504 = { 0.0f, 544.0f, -2233.0f };
float lbl_1_data_510 = 14778.0f;

#define W02_RANDF() (0.0000000037252903f * mbRandMod(0x10000000))

static inline void *W02Malloc(s32 size)
{
    return HuMemDirectMallocNum(HEAP_HEAP, size, HU_MEMNUM_OVL);
}

static inline MBOBJID W02MapObjGet(void)
{
    return lbl_1_bss_5C;
}

/* Later .data (string literals, local initialisers, tables) is defined with the function that
   uses it first: CodeWarrior emits it in function order. */

/* @@PART1@@ */
int _prolog(void) {
    const VoidFunc* ctors = _ctors;
    while (*ctors != 0) {
        (**ctors)();
        ctors++;
    }
    ObjectSetup();
    return 0;
}

void _epilog(void) {
    const VoidFunc* dtors = _dtors;
    while (*dtors != 0) {
        (**dtors)();
        dtors++;
    }
}

void ObjectSetup(void)
{
    GwSystem.partyF = TRUE;
    mbObjectSetup(1, fn_1_F4, fn_1_1B70);
}

void fn_1_F4(void)
{
    W02_WORK *work;
    int boardNo;
    int i;
    int objId;
    float scale;
    float t;
    Mtx mtx;

    boardNo = mbBoardNoGet();
    HuAudSndGrpSetSet(23);
    mbMasuInit(W02_DATANUM(0));
    lbl_1_bss_4 = (W02_BOARDWORK *)GwSystem.boardWork;
    if (mbSaveNewF) {
        lbl_1_bss_4->unk0 = 0;
        lbl_1_bss_4->unk1 = lbl_1_bss_4->unk2 = lbl_1_bss_4->unk3 = 0;
        lbl_1_bss_4->unk4 = 0;
        fn_1_154E8();
        fn_1_159FC(-1);
    }
    work = lbl_1_bss_8 = W02Malloc(sizeof(W02_WORK));
    memset(work, 0, sizeof(W02_WORK));
    for (i = 0; i < 4; i++) {
        lbl_1_bss_3C[i] = -1;
    }
    for (i = 0; i < 4; i++) {
        lbl_1_bss_2C[i] = -1;
    }
    work->unk11EC = -1;
    work->unk11F0 = 0;
    work->unk11F4 = 0;
    work->unk11F8 = 0;
    work->unk1290 = 0;
    work->unk1294 = 0;
    work->unk129C = -1;
    work->unk1298 = HuSprAnimDataRead(W02_DATANUM(0x39));
    lbl_1_bss_5C = mbObjCreate(W02_DATANUM(3), NULL, FALSE);
    mbObjPosSet(lbl_1_bss_5C, 0.0f, 0.0f, 0.0f);
    mbObjAttrSet(W02MapObjGet(), 0x40000001);
    mbObjCullRadiusSet(lbl_1_bss_5C, -1.0f);
    mbScrollInit(W02_DATANUM(1));
    mbCapThrowColCreate(W02_DATANUM(2));
    fn_1_3CC8();
    fn_1_89A8();
    fn_1_DD5C();
    fn_1_AD84();
    fn_1_471C();
    fn_1_135B0();
    mbev_ShopExInit(W02_DATANUM(4), fn_1_312C);
    mbev_NextTimeSet(fn_1_31D8);
    work->unk137C = 0;
    work->unk1380 = 0;
    mbLightFuncSet(fn_1_37C0, fn_1_3878);
    objId = mbObjCreate(W02_DATANUM(5), NULL, FALSE);
    for (i = 0; i < 16; i++) {
        mbObjHookSet(lbl_1_bss_5C, lbl_1_data_1C0[i], objId);
    }
    objId = mbObjCreate(W02_DATANUM(6), NULL, FALSE);
    work->unk12C8 = objId;
    mbObjMotionSpeedSet(objId, 0.0f);
    objId = mbObjCreate(W02_DATANUM(9), NULL, FALSE);
    for (i = 0; i < 5; i++) {
        mbObjHookSet(lbl_1_bss_5C, lbl_1_data_234[i], objId);
    }
    objId = mbObjCreate(W02_DATANUM(11), NULL, FALSE);
    for (i = 0; i < 6; i++) {
        mbObjHookSet(lbl_1_bss_5C, lbl_1_data_284[i], objId);
    }
    objId = mbObjCreate(W02_DATANUM(12), NULL, FALSE);
    for (i = 0; i < 9; i++) {
        mbObjHookSet(lbl_1_bss_5C, lbl_1_data_2F0[i], objId);
    }
    objId = mbObjCreate(W02_DATANUM(13), NULL, FALSE);
    for (i = 0; i < 2; i++) {
        mbObjHookSet(lbl_1_bss_5C, lbl_1_data_32C[i], objId);
    }
    objId = mbObjCreate(W02_DATANUM(14), NULL, FALSE);
    mbObjAttrSet(objId, 0x40000001);
    for (i = 0; i < 2; i++) {
        mbObjHookSet(lbl_1_bss_5C, lbl_1_data_348[i], objId);
    }
    objId = mbObjCreate(W02_DATANUM(15), NULL, FALSE);
    for (i = 0; i < 19; i++) {
        mbObjHookSet(lbl_1_bss_5C, lbl_1_data_418[i], objId);
    }
    for (i = 0; i < 3; i++) {
        objId = mbObjCreate(W02_DATANUM(8), NULL, TRUE);
        work->unk12BC[i] = objId;
        mbObjMotionSpeedSet(objId, 0.0f);
        mbObjPosSetV(objId, &lbl_1_data_0[i]);
        mbObjRotSetV(objId, &lbl_1_data_24[i]);
    }
    objId = mbObjCreate(W02_DATANUM(10), NULL, FALSE);
    mbObjAttrSet(objId, 0x40000001);
    for (i = 0; i < 2; i++) {
        mbObjHookSet(lbl_1_bss_5C, lbl_1_data_4B8[i], objId);
    }
    objId = mbObjCreate(W02_DATANUM(18), NULL, FALSE);
    mbObjAttrSet(objId, 0x40000001);
    for (i = 0; i < 2; i++) {
        mbObjHookSet(lbl_1_bss_5C, lbl_1_data_4D4[i], objId);
    }
    for (i = 0; i < 6; i++) {
        objId = mbObjCreate(W02_DATANUM(7), NULL, TRUE);
        mbObjPosSetV(objId, &lbl_1_data_78[i]);
        mbObjRotSetV(objId, &lbl_1_data_C0[i]);
    }
    objId = mbObjCreate(W02_DATANUM(16), NULL, FALSE);
    mbObjLayerSet(objId, 1);
    objId = mbObjCreate(W02_DATANUM(48), NULL, FALSE);
    work->unk12CC = objId;
    mbObjAttrSet(objId, 0x40000001);
    mbObjDispSet(objId, FALSE);
    objId = mbObjCreate(W02_DATANUM(49), NULL, FALSE);
    mbObjLayerSet(objId, 3);
    mbObjAttrSet(objId, 0x40000001);
    mbObjHookSet(objId, "dronehook1", work->unk12CC);
    mbObjHookSet(objId, "dronehook2", work->unk12CC);
    mbObjHookSet(objId, "dronehook3", work->unk12CC);
    objId = mbObjCreate(W02_DATANUM(19), NULL, FALSE);
    work->unk12D0 = objId;
    mbObjAttrSet(objId, 0x40000001);
    mbObjDispSet(objId, FALSE);
    for (i = 0; i < 5; i++) {
        objId = mbObjCreate(W02_DATANUM(22), NULL, TRUE);
        work->unk12D4[i] = objId;
        mbObjAttrSet(objId, 0x40000001);
        t = W02_RANDF();
        mbObjMotionTimeSet(objId, mbObjMotionMaxTimeGet(objId) * t);
        mbObjMotionSpeedSet(objId, 0.8f + 4.0f * (-0.5f + W02_RANDF()));
        if (i == 0) {
            mbObjScaleSet(objId, 1.0f, 1.0f, 1.0f);
            work->unk12E8[i] = 360.0f * W02_RANDF();
        } else {
            scale = 0.5f + 0.2f * W02_RANDF();
            mbObjScaleSet(objId, scale, scale, scale);
            work->unk12E8[i] = 20.0f + work->unk12E8[i - 1] + 5.0f * W02_RANDF();
        }
        if (GwSystem.curTime) {
            scale = 0.1f * i + (0.3f + 0.05f * W02_RANDF());
            mbObjScaleSet(objId, scale, scale, scale);
        }
        work->unk12FC[i] = 650.0f + 50.0f * (-0.5f + W02_RANDF());
        work->unk1310[i] = 0.0f;
    }
    work->unk1324 = -0.3f;
    Hu3DMotionCalc(mbObjModelIDGet(lbl_1_bss_5C));
    for (i = 0; i < 4; i++) {
        Hu3DModelObjMtxGet(mbObjModelIDGet(lbl_1_bss_5C), lbl_1_data_490[i], mtx);
        work->unk1328[i].x = mtx[0][3];
        work->unk1328[i].y = mtx[1][3];
        work->unk1328[i].z = mtx[2][3];
        if (GwSystem.curTime == 0) {
            work->unk1358[i] = 60.0f * (1.0f + 0.5f * W02_RANDF());
        } else {
            work->unk1358[i] = 60.0f * (2.0f + W02_RANDF());
        }
        if (GwSystem.curTime == 0) {
            work->unk1368[i] = 60.0f * (0.5f + 0.2f * W02_RANDF());
        } else {
            work->unk1368[i] = 60.0f * (0.2f + 0.1f * W02_RANDF());
        }
    }
    work->unk1378 = 1;
    fn_1_A914();
    objId = mbObjCreate(W02_DATANUM(40), NULL, FALSE);
    work->unk1210 = objId;
    if (GwSystem.curTime == 0) {
        mbObjMotionTimeSet(objId, 0.0f);
    } else {
        mbObjMotionTimeSet(objId, mbObjMotionMaxTimeGet(objId) / 2);
    }
    mbObjMotionSpeedSet(objId, 0.0f);
    objId = mbObjCreate(W02_DATANUM(50), NULL, FALSE);
    work->unk121C = objId;
    mbObjAttrSet(objId, 0x40000001);
    mbObjLayerSet(objId, 3);
    mbObjDispSet(objId, FALSE);
    objId = mbObjCreate(W02_DATANUM(51), NULL, FALSE);
    work->unk1220 = objId;
    mbObjHookSet(work->unk121C, "leverhook", objId);
    mbObjAttrSet(objId, 0x40000001);
    mbObjLayerSet(objId, 3);
    objId = mbObjCreate(W02_DATANUM(52), NULL, FALSE);
    work->unk1284 = objId;
    mbObjAttrSet(objId, 0x40000001);
    mbObjLayerSet(objId, 3);
    mbObjDispSet(objId, FALSE);
    objId = mbObjCreate(W02_DATANUM(53), NULL, FALSE);
    work->unk1288 = objId;
    mbObjHookSet(work->unk1284, "lever2hook", objId);
    mbObjLayerSet(objId, 3);
    mbObjAttrSet(objId, 0x40000001);
    objId = mbObjCreate(W02_DATANUM(54), NULL, FALSE);
    work->unk128C = objId;
    mbObjHookSet(work->unk1288, "lifthook", objId);
    mbObjLayerSet(objId, 3);
    mbObjMotionSpeedSet(objId, 0.0f);
    fn_1_1735C();
    mbBranchMAttrSet(0x502);
    HuDataDirClose(W02_DATANUM(0));
    mbev_MasuMoveStartSet(fn_1_39EC);
    mbev_MasuMoveEndSet(fn_1_39F4);
    mbev_MasuHatenaSet(fn_1_387C);
    mbev_MasuLinkTblHookSet(fn_1_3AF4);
    mbPlayerTurnInitHookSet(fn_1_3AFC);
    mbMapHookSet(fn_1_3B44);
    mbOpeningInstHookSet(fn_1_30F4);
    mbOpeningStarInstHookSet(NULL);
    mbStarMoveHookSet(fn_1_15794);
    fn_1_1557C();
    lbl_1_bss_0 = omAddObjEx(mbObjMan, 0x8000, 0, 0, -1, fn_1_1BD8);
    mbOpeningViewSet(&lbl_1_data_4DC, &lbl_1_data_4E8, lbl_1_data_4F4);
    mbMapCameraSet(NULL, &lbl_1_data_504, lbl_1_data_510);
}

void fn_1_1B70(void)
{
    if (lbl_1_bss_5C >= 0) {
        mbObjKill(lbl_1_bss_5C);
        lbl_1_bss_5C = -1;
    }
    mbCapThrowColCreate(-1);
    lbl_1_bss_0 = NULL;
}

void fn_1_1BD8(OMOBJ *obj)
{
}

void fn_1_30F4(void)
{
    mbWinCreate(2, 0x30001A, mbGuideSpeakerNoGet());
    mbWinTopWait();
}

void fn_1_312C(int mapObjId)
{
    int objId;

    objId = mbObjCreate(W02_DATANUM(0x11), NULL, TRUE);
    mbObjAttrSet(objId, 0x40000001);
    mbObjHookSet(mapObjId, "plhook", objId);
}

HuVecF lbl_1_data_5BC = { 0.0f, 1652.0f, -2010.0f };
HuVecF lbl_1_data_5C8 = { 315.0f, 0.0f, 0.0f };
float lbl_1_data_5D4 = 5000.0f;
HuVecF lbl_1_data_5D8 = { 0.0f, 1200.0f, -2029.0f };
HuVecF lbl_1_data_5E4 = { 320.0f, 0.0f, 0.0f };
float lbl_1_data_5F0 = 1500.0f;
HuVecF lbl_1_data_5F4 = { 2863.0f, 1289.0f, -2029.0f };
HuVecF lbl_1_data_600 = { 341.0f, -14.0f, 0.0f };
float lbl_1_data_60C = 875.0f;
HuVecF lbl_1_data_610 = { 3663.0f, 789.0f, -2029.0f };
HuVecF lbl_1_data_61C = { 341.0f, 30.0f, 0.0f };
float lbl_1_data_628 = 575.0f;
HuVecF lbl_1_data_62C = { -80.0f, 1285.0f, -1707.0f };
HuVecF lbl_1_data_638 = { 315.0f, 0.0f, 0.0f };
float lbl_1_data_644 = 5975.0f;

void fn_1_31D8(void)
{
    W02_WORK *work = lbl_1_bss_8;
    int i;
    int winId;
    HuVec2f winPos;

    for (i = 0; i < 4; i++) {
        mbPlayerDispSet(i, FALSE);
    }
    mbCameraCenterSetV(&lbl_1_data_62C);
    mbCameraRotSetV(&lbl_1_data_638);
    mbCameraZoomSet(lbl_1_data_644);
    mbWipeFadeIn();
    mbTelopTimeChangeCreate();
    while (mbTelopTimeChangeCheck()) {
        HuPrcVSleep();
    }
    mbWipeFadeOut();
    HuPrcVSleep();
    mbCameraCenterSetV(&lbl_1_data_5BC);
    mbCameraRotSetV(&lbl_1_data_5C8);
    mbCameraZoomSet(lbl_1_data_5D4);
    if (!work->unk137C) {
        mbCameraMovePos(&lbl_1_data_5D8, &lbl_1_data_5E4, NULL, lbl_1_data_5F0, -1.0f, 250);
    }
    for (i = 0; i < 4; i++) {
        mbPlayerDispSet(i, TRUE);
    }
    mbWipeFadeIn();
    winId = mbWinCreateHelp(0x26000C);
    mbWinPosGet(winId, &winPos);
    winPos.y = 408.0f;
    mbWinPosSet(winId, winPos.x, winPos.y);
    work->unk1380 = 1;
    fn_1_3FB8();
    while (fn_1_4470() && !work->unk137C) {
        fn_1_3754();
    }
    for (i = 0; i < 60.0f; i++) {
        fn_1_3754();
    }
    if (!work->unk137C) {
        mbWipeFadeOut();
    }
    mbWipeWait();
    for (i = 0; i < 4; i++) {
        mbPlayerRotSet(i, 0.0f, 0.0f, 0.0f);
    }
    mbCameraCenterSetV(&lbl_1_data_5F4);
    mbCameraRotSetV(&lbl_1_data_600);
    mbCameraZoomSet(lbl_1_data_60C);
    if (GwSystem.curTime == 0) {
        mbObjMotionTimeSet(work->unk1210, mbObjMotionMaxTimeGet(work->unk1210) / 2);
    } else {
        mbObjMotionTimeSet(work->unk1210, 0.0f);
    }
    if (!work->unk137C) {
        mbCameraMovePos(&lbl_1_data_610, &lbl_1_data_61C, NULL, lbl_1_data_628, -1.0f, 250);
    }
    if (!work->unk137C) {
        mbWipeFadeIn();
    }
    if (!work->unk137C) {
        mbAudFXPlay(0x5A3);
    }
    mbObjMotionSpeedSet(work->unk1210, 1.0f);
    if (GwSystem.curTime == 0) {
        while (mbObjMotionTimeGet(work->unk1210) < mbObjMotionMaxTimeGet(work->unk1210) && !work->unk137C) {
            fn_1_3754();
        }
    } else {
        while (mbObjMotionTimeGet(work->unk1210) < mbObjMotionMaxTimeGet(work->unk1210) / 2 && !work->unk137C) {
            fn_1_3754();
        }
    }
    mbObjMotionSpeedSet(work->unk1210, 0.0f);
    for (i = 0; i < 60.0f; i++) {
        fn_1_3754();
    }
    if (!work->unk137C) {
        mbWipeFadeOut();
    }
    fn_1_3754();
    mbWipeWait();
    for (i = 0; i < 4; i++) {
        mbPlayerDispSet(i, FALSE);
    }
    if (GwSystem.curTime == 0) {
        mbObjMotionTimeSet(work->unk1210, 0.0f);
    } else {
        mbObjMotionTimeSet(work->unk1210, mbObjMotionMaxTimeGet(work->unk1210) / 2);
    }
    while (fn_1_4470()) {
        HuPrcVSleep();
    }
    for (i = 0; i < 4; i++) {
        mbPlayerRotSet(i, 0.0f, 0.0f, 0.0f);
    }
    work->unk1380 = 0;
    mbWinKill(winId);
    for (i = 0; i < 4; i++) {
        mbPlayerDispSet(i, TRUE);
    }
}

/* @@PART2@@ */
/* @@PART3@@ */
/* @@PART4@@ */
/* @@PART5@@ */
/* @@PART6@@ */
/* @@PART7@@ */
/* @@END@@ */
