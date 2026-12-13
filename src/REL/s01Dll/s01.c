#include "dolphin.h"
#include "humath.h"
#include "datadir_enum.h"
#include "game/audio.h"
#include "game/data.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/memory.h"
#include "game/object.h"
#include "game/process.h"
#include "game/board/audio.h"
#include "game/board/board.h"
#include "game/board/camera.h"
#include "game/board/exit.h"
#include "game/board/masu.h"
#include "game/board/math.h"
#include "game/board/object.h"
#include "game/board/opening.h"
#include "game/board/pause.h"
#include "game/board/player.h"
#include "game/board/scroll.h"
#include "game/board/single.h"
#include "game/board/wipe.h"
#include "string.h"
#include "math.h"

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

typedef float (*S01_CURVEFUNC)(HuVecF *a, HuVecF *b, HuVecF *c, HuVecF *d, float t);

/* lbl_1_bss_30: the three gates the ? spaces open */
typedef struct S01Gate_s {
    /* 0x00 */ MBOBJID objId;
    /* 0x02 */ s16 masuId;
} S01_GATE; /* size 0x4 */

/* lbl_1_bss_8: the five NPCs that react to the passing spaces */
typedef struct S01Npc_s {
    /* 0x00 */ MBOBJID objId;
    /* 0x04 */ int no;
} S01_NPC; /* size 0x8 */

typedef struct S01ObjPos_s {
    /* 0x00 */ HuVecF pos;
    /* 0x0C */ float rotY;
} S01_OBJPOS; /* size 0x10 */

void ObjectSetup(void);
void fn_1_F4(void);
void fn_1_270(void);
void fn_1_274(OMOBJ *obj);
int fn_1_2B8(int playerNo, s16 masuId);
int fn_1_314(int playerNo, s16 masuId);
int fn_1_374(int playerNo, s16 masuId);
void fn_1_3E0(int playerNo);
void fn_1_3E4(int playerNo);
void fn_1_404(void);
void fn_1_468(void);
void fn_1_46C(BOOL startF);
void fn_1_4C8(void);
void fn_1_590(int playerNo, int gateNo);
void fn_1_87C(void);
void fn_1_8F0(void);
void fn_1_9B8(int playerNo, int no);
void fn_1_A50(void);
void fn_1_AFC(void);
void fn_1_C38(void);
void fn_1_CEC(void);
void fn_1_DAC(int playerNo, s16 masuId);
float fn_1_12CC(S01_CURVEFUNC func, HuVecF *a, HuVecF *b, HuVecF *c, HuVecF *d, float t);
float fn_1_1474(S01_CURVEFUNC func, HuVecF *a, HuVecF *b, HuVecF *c, HuVecF *d, float t);
float fn_1_1684(S01_CURVEFUNC func, HuVecF *a, HuVecF *b, HuVecF *c, HuVecF *d, float t, float len, int maxIter);
float fn_1_19A0(S01_CURVEFUNC func, HuVecF *a, HuVecF *b, HuVecF *c, HuVecF *d, float t, float len, int maxIter);
float fn_1_1C54(HuVecF *a, HuVecF *b, HuVecF *c, HuVecF *d, float t);
float fn_1_1CF8(HuVecF *a, HuVecF *b, HuVecF *c, HuVecF *d, float t);
float fn_1_1DB4(HuVecF *a, HuVecF *b, HuVecF *c, HuVecF *d, float t);
float fn_1_1E70(float a, float b, float c, float d, float t);
float fn_1_1EF8(float a, float b, float c, float d, float t);
void fn_1_1FD0(HuVecF *a, HuVecF *b, HuVecF *c, HuVecF *d, HuVecF *dst, float t);
void fn_1_2290(HuVecF *a, HuVecF *b, HuVecF *c, HuVecF *d, HuVecF *dst, float t);
void fn_1_2640(HuVecF *src, int num, HuVecF *dst, float t);
float fn_1_27B0(int i, int k, float t);
void fn_1_2D24(HuVecF *ctrl, int num, HuVecF *dst, float t);
void fn_1_2FE0(HuVecF *list, int idx, int num, HuVecF *p0, HuVecF *p1, HuVecF *p2, HuVecF *p3);
void fn_1_31BC(HuVecF *list, int idx, int num, HuVecF *p0, HuVecF *p1, HuVecF *t0, HuVecF *t1);
void fn_1_330C(HuVecF *a, HuVecF *b, HuVecF *dst, float t);
void fn_1_3370(int playerNo, HuVecF *target, float rotY, float height, int time);
void fn_1_3610(void);
OSTick fn_1_363C(void);

/* .bss is laid out in reverse definition order */
float *lbl_1_bss_48;
OSTick lbl_1_bss_44;
void *lbl_1_bss_40;
MBOBJID lbl_1_bss_3C;
S01_GATE lbl_1_bss_30[3];
S01_NPC lbl_1_bss_8[5];
MBOBJID lbl_1_bss_2[3];
MBOBJID lbl_1_bss_0;

/* The board path library's static helpers (as w04): nothing here calls them, but CodeWarrior
   compiles them first (their literals open .rodata) and the linker strips the bodies.
   fn_1_12CC..fn_1_19A0, fn_1_1E70, fn_1_1EF8 and fn_1_3370 are their twins at the end of .text. */
static float S01PathLenGet2(void *func, HuVecF *a, HuVecF *b, HuVecF *c, HuVecF *d, float end)
{
    int i;
    int div;
    float start;
    float t;
    float delta;
    float sum;

    div = 10;
    start = 0;
    delta = (end - start) / div;
    t = start;
    sum = 0;
    for (i = 0; i < div - 1; i++) {
        t += delta;
        sum += ((float (*)())func)(a, b, c, d, t);
    }
    sum = 0.5 * delta * (2.0 * sum + (((float (*)())func)(a, b, c, d, start) + ((float (*)())func)(a, b, c, d, end)));
    return sum;
}

static float S01PathLenGet(void *func, HuVecF *a, HuVecF *b, HuVecF *c, HuVecF *d, float end)
{
    int div;
    int j;
    int i;
    float start;
    float delta;
    float dLen;
    float dAccel;
    float len;

    div = 10;
    start = 0;
    len = 0;
    delta = end - start;
    dLen = 0.5f * (delta * (((float (*)())func)(a, b, c, d, start) + ((float (*)())func)(a, b, c, d, end)));
    for (i = 1; i <= div; i *= 2) {
        for (dAccel = 0, j = 1; j <= i; j++) {
            dAccel += ((float (*)())func)(a, b, c, d, start + (delta * (j - 0.5f)));
        }
        dAccel *= delta;
        len = 0.33333334f * (dLen + (2.0f * dAccel));
        delta *= 0.5f;
        dLen = 0.5f * (dLen + dAccel);
    }
    return len;
}

static float S01PathTimeGet(void *func, HuVecF *a, HuVecF *b, HuVecF *c, HuVecF *d, float t, float len)
{
    int step;
    float pathLen;
    float speed;
    float oldT;
    float minLen;

    minLen = 0.1f;
    step = 0;
    do {
        pathLen = S01PathLenGet2(func, a, b, c, d, t) - len;
        if (fabs(speed = ((float (*)())func)(a, b, c, d, t)) < minLen) {
            speed = 1.0f;
        }
        oldT = t;
        t -= pathLen / speed;
        step++;
    } while (t != oldT && step < 10);
    return t;
}

static float S01Hermite(float a, float b, float c, float d, float t)
{
    float invTime = 1.0f - t;
    return (d * (t * (t * t))) + ((c * (invTime * ((3.0f * t) * t))) + ((a * (invTime * (invTime * invTime))) + (b * (invTime * ((3.0f * t) * invTime)))));
}

static float S01HermiteSlope(float a, float b, float c, float d, float t)
{
    float tt = t * t;
    return ((3.0f * tt) * d) + ((c * ((-9.0f * tt) + (6.0f * t))) + ((a * (((-3.0f * tt) - (6.0f * t)) - 3.0f)) + (b * (3.0f + ((9.0f * tt) - (12.0f * t))))));
}

static void S01PlayerJumpTo(int playerNo, HuVecF *target, float rotY, float height, int time)
{
    int i;
    s16 left;
    float t;
    float rate;
    float rotStart;
    HuVecF pos;
    HuVecF newPos;
    HuVecF diff;

    mbPlayerMotionShiftSet(playerNo, 4, 0.0f, 8.0f, 0);
    mbPlayerPosGet(playerNo, &pos);
    rotStart = mbPlayerRotYGet(playerNo);
    PSVECSubtract(target, &pos, &diff);
    for (i = 0; i <= time; i++) {
        t = (float)i / time;
        if (i == time - 6U) {
            mbPlayerMotionShiftSet(playerNo, 5, 0.0f, 2.0f, 0);
        }
        newPos.x = pos.x + (t * diff.x);
        newPos.y = pos.y + (t * diff.y) + (height * HuSin(180.0f * t));
        newPos.z = pos.z + (t * diff.z);
        mbPlayerPosSetV(playerNo, &newPos);
        rate = i / 6.0f;
        if (rate > 1.0f) {
            rate = 1.0f;
        }
        mbPlayerRotYSet(playerNo, mbAngleLerp(rotStart, rotY, rate));
        left = time - i;
        mbPlayerWorkGet(playerNo)->masuNext = left;
        HuPrcVSleep();
    }
    mbPlayerMotionShiftSet(playerNo, 1, 0.0f, 2.0f, 0x40000001);
}

HuVecF lbl_1_data_0 = { 0.0f, 0.0f, 300.0f };
HuVecF lbl_1_data_C = { -28.0f, 0.0f, 0.0f };
HuVecF lbl_1_data_18 = { 0.0f, 0.0f, 0.0f };
int lbl_1_data_24[3] = { DATA_s01 | 3, DATA_s01 | 4, DATA_s01 | 5 };
HuVecF lbl_1_data_30[3] = {
    { -150.0f, 566.0f, -375.0f },
    { 191.0f, 828.0f, -1272.0f },
    { -806.0f, 887.0f, -1481.0f }
};
S01_OBJPOS lbl_1_data_54[5] = {
    { { -556.0f, -8.0f, 756.0f }, 41.0f },
    { { 190.0f, 219.0f, 160.0f }, -15.0f },
    { { -1204.0f, 384.0f, -465.0f }, 37.0f },
    { { -1123.0f, 338.0f, -548.0f }, 22.0f },
    { { 1480.0f, 661.0f, -1111.0f }, -40.0f }
};
int lbl_1_data_A4[3] = { DATA_s01 | 7, DATA_s01 | 8, -1 };
int lbl_1_data_B0[5] = { 1, 2, 3, 3, 4 };
S01_OBJPOS lbl_1_data_C4[3] = {
    { { -203.0f, -11.0f, 857.0f }, 50.0f },
    { { 523.0f, 99.0f, 411.0f }, -55.0f },
    { { -801.0f, 653.0f, -870.0f }, 45.0f }
};
int lbl_1_data_F4[6] = { DATA_s01 | 10, DATA_s01 | 11, DATA_s01 | 12, DATA_s01 | 13, DATA_s01 | 14, -1 };
int lbl_1_data_10C[2] = { DATA_s01 | 17, -1 };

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
    GwSystem.partyF = FALSE;
    mbObjectSetup(6, fn_1_F4, fn_1_270);
}

void fn_1_F4(void)
{
    MBOBJID *mapObj = &lbl_1_bss_3C;
    int boardNo = mbBoardNoGet();

    HuAudSndGrpSetSet(29);
    lbl_1_bss_40 = GwSystem.boardWork;
    mbMasuInit(DATA_s01);
    *mapObj = mbObjCreate(DATA_s01 | 2, NULL, FALSE);
    mbObjAttrSet(*mapObj, 0x40000001);
    mbScrollInit(DATA_s01 | 1);
    mbLightFuncSet(fn_1_404, fn_1_468);
    mbPlayerTurnInitHookSet(fn_1_3E0);
    mbPlayerTurnCloseHookSet(fn_1_3E4);
    mbOpeningViewSet(&lbl_1_data_C, &lbl_1_data_18, 6500.0f);
    mbev_MasuMoveEndSet(fn_1_314);
    mbev_MasuMoveStartSet(fn_1_2B8);
    mbev_MasuHatenaSet(fn_1_374);
    mbMapCameraSet(NULL, &lbl_1_data_0, 9800.0f);
    mbMapHookSet(fn_1_46C);
    omAddObjEx(mbObjMan, 0x200C, 0, 0, -1, fn_1_274);
    fn_1_4C8();
    fn_1_8F0();
    fn_1_AFC();
    fn_1_C38();
    HuDataDirClose(DATA_s01);
}

void fn_1_270(void)
{
}

void fn_1_274(OMOBJ *obj)
{
    if (mbExitCheck()) {
        omDelObjEx(HuPrcCurrentGet(), obj);
    } else {
        fn_1_A50();
        fn_1_CEC();
    }
}

int fn_1_2B8(int playerNo, s16 masuId)
{
    u32 attr = mbMasuMAttrGet(masuId);
    if (attr & 0x80) {
        fn_1_DAC(playerNo, masuId);
    }
    return 0;
}

int fn_1_314(int playerNo, s16 masuId)
{
    u32 attr = mbMasuMAttrGet(masuId);
    if (attr & 0x70) {
        fn_1_9B8(playerNo, mbev_MasuBitGet(attr, 0x70));
    }
    return 0;
}

int fn_1_374(int playerNo, s16 masuId)
{
    u32 attr = mbMasuMAttrGet(masuId);
    if (attr & 3) {
        fn_1_590(playerNo, mbev_MasuBitGet(attr, 3) - 1);
        return 0;
    }
    return 0;
}

void fn_1_3E0(int playerNo)
{
}

void fn_1_3E4(int playerNo)
{
    fn_1_87C();
}

void fn_1_404(void)
{
    MBOBJID *mapObj = &lbl_1_bss_3C;

    Hu3DModelLightInfoSet(mbObjModelIDGet(*mapObj), 1);
    Hu3DFogSet(5000.0f, 70000.0f, 200, 200, 100);
}

void fn_1_468(void)
{
}

void fn_1_46C(BOOL startF)
{
    if (startF) {
        Hu3DFogClear();
    } else {
        Hu3DFogSet(5000.0f, 70000.0f, 200, 200, 100);
    }
}

void fn_1_4C8(void)
{
    S01_GATE *gate = lbl_1_bss_30;
    int i;
    u32 attr;

    for (i = 0; i < 3; i++, gate++) {
        gate->objId = mbObjCreate(lbl_1_data_24[i], NULL, FALSE);
        mbObjPosSetV(gate->objId, &lbl_1_data_30[i]);
        mbObjMotionSpeedSet(gate->objId, 0.0f);
        attr = mbev_MasuAttrGet(i + 1, 0xC);
        gate->masuId = mbMasuFind_MAttrMatchIdGet(-1, attr, 0xC);
    }
}

void fn_1_590(int playerNo, int gateNo)
{
    S01_GATE *gate = &lbl_1_bss_30[gateNo];
    int seNo;
    int i;
    float t;
    HuVecF start;
    HuVecF end;
    HuVecF pos;
    s16 motId[2];

    motId[0] = mbPlayerMotionCreate(playerNo, 0x930022);
    mbPlayerRotateStart(playerNo, 0, 15);
    mbCameraPlayerViewSetFast(playerNo, 2);
    mbCameraShakeSet(48, 200.0f);
    seNo = mbAudFXPlay(0x60D);
    HuPrcSleep(48);
    mbPlayerMotionShiftSet(playerNo, 9, 0.0f, 4.0f, 0);
    mbMasuPosGet(GwPlayer[playerNo].masuId, &start);
    mbMasuPosGet(gate->masuId, &end);
    GwPlayer[playerNo].masuIdNext = gate->masuId;
    mbMasuNextSet(gate->masuId);
    mbPlayerColSnapPlayerSet(playerNo, FALSE);
    for (i = 0; i <= 42U; i++) {
        t = i / 42.0f;
        if (i == 0U) {
            mbObjMotionSpeedSet(gate->objId, 1.0f);
            mbAudFXPlay(0x60E);
            mbAudFXStop(seNo);
        } else if (i == 24U) {
            mbPlayerMotionShiftSet(playerNo, motId[0], 0.0f, 8.0f, 0);
        }
        pos.x = start.x + (t * (end.x - start.x));
        pos.y = start.y + (t * (end.y - start.y)) + (100.0f * (3.5f * mbSinDeg(180.0f * t)));
        pos.z = start.z + (t * (end.z - start.z));
        mbPlayerPosSetV(playerNo, &pos);
        HuPrcVSleep();
    }
    mbPlayerMotionShiftSet(playerNo, 6, 0.0f, 4.0f, 0x40000001);
    HuPrcSleep(60);
    mbWipeFadeOut();
    mbPlayerColSnapPlayerSet(playerNo, TRUE);
    mbPlayerMotionKill(playerNo, motId[0]);
    GwPlayer[playerNo].masuId = gate->masuId;
}

void fn_1_87C(void)
{
    S01_GATE *gate = lbl_1_bss_30;
    int i;

    for (i = 0; i < 3; i++, gate++) {
        mbObjMotionSpeedSet(gate->objId, 0.0f);
        mbObjMotionTimeSet(gate->objId, 0.0f);
    }
}

void fn_1_8F0(void)
{
    S01_NPC *npc = lbl_1_bss_8;
    int i;

    for (i = 0; i < 5; i++, npc++) {
        npc->objId = mbObjCreate(DATA_s01 | 6, lbl_1_data_A4, FALSE);
        mbObjPosSetV(npc->objId, &lbl_1_data_54[i].pos);
        mbObjRotYSet(npc->objId, lbl_1_data_54[i].rotY);
        mbObjMotionSet(npc->objId, 1, 0x40000001);
        npc->no = lbl_1_data_B0[i];
    }
}

void fn_1_9B8(int playerNo, int no)
{
    S01_NPC *npc = lbl_1_bss_8;
    int i;

    for (i = 0; i < 5; i++, npc++) {
        if (no == npc->no) {
            mbObjMotionShiftSet(npc->objId, 2, 0.0f, 4.0f, 0);
            mbObjMotionShapeSet(npc->objId, 2, 0);
        }
    }
}

void fn_1_A50(void)
{
    S01_NPC *npc = lbl_1_bss_8;
    int i;

    for (i = 0; i < 5; i++, npc++) {
        if (mbObjMotionGet(npc->objId) != 1 && mbObjMotionEndCheck(npc->objId)) {
            mbObjMotionShiftSet(npc->objId, 1, 0.0f, 4.0f, 0x40000001);
            mbObjMotionShapeSet(npc->objId, 1, 0x40000040);
        }
    }
}

void fn_1_AFC(void)
{
    MBOBJID *objId = lbl_1_bss_2;
    int num = 5;
    int i;
    int a;
    int b;
    int tmp;
    int motNo[16];

    for (i = 0; i < num; i++) {
        motNo[i] = i + 1;
    }
    for (i = 0; i < 100; i++) {
        a = mbRandMod(num);
        b = mbRandMod(num);
        tmp = motNo[a];
        motNo[a] = motNo[b];
        motNo[b] = tmp;
    }
    for (i = 0; i < 3; i++, objId++) {
        *objId = mbObjCreate(DATA_s01 | 9, lbl_1_data_F4, FALSE);
        mbObjPosSetV(*objId, &lbl_1_data_C4[i].pos);
        mbObjRotYSet(*objId, lbl_1_data_C4[i].rotY);
        mbObjMotionSet(*objId, motNo[i], 0x40000001);
    }
}

void fn_1_C38(void)
{
    MBOBJID *objId = &lbl_1_bss_0;
    HuVecF pos;

    *objId = mbObjCreate(DATA_s01 | 16, lbl_1_data_10C, TRUE);
    mbObjMotionSet(*objId, 1, 0x40000001);
    mbObjScaleSet(*objId, 0.5f, 0.5f, 0.5f);
    Hu3DModelObjPosGet(mbObjModelIDGet(lbl_1_bss_3C), "jyango", &pos);
    mbObjPosSetV(*objId, &pos);
}

void fn_1_CEC(void)
{
    MBOBJID *objId = &lbl_1_bss_0;
    float rotY;
    HuVecF pos;
    HuVecF target;
    HuVecF dir;

    mbObjPosGet(*objId, &pos);
    Hu3DModelObjPosGet(mbObjModelIDGet(lbl_1_bss_3C), "jyango", &target);
    PSVECSubtract(&target, &pos, &dir);
    rotY = HuAtan(dir.x, dir.z);
    mbObjRotYSet(*objId, rotY);
    mbObjPosSetV(*objId, &target);
}

HuVecF lbl_1_data_11C = { -15.0f, 0.0f, 0.0f };
HuVecF lbl_1_data_128 = { -90.0f, 0.0f, 0.0f };

void fn_1_DAC(int playerNo, s16 masuId)
{
    S01_GATE *gate = &lbl_1_bss_30[2];
    s16 curMasu;
    int seNo;
    int i;
    float rotY;
    float t;
    HuVecF start;
    HuVecF end;
    HuVecF pos2;
    HuVecF pos;
    HuVecF dir;
    s16 motId[2];

    mbPauseDisableSet(TRUE);
    motId[0] = mbPlayerMotionCreate(playerNo, 0x930017);
    motId[1] = mbPlayerMotionCreate(playerNo, 0x930022);
    mbMoveNumDispSet(playerNo, FALSE);
    mbCameraMovePlayer(playerNo, &lbl_1_data_11C, NULL, 2400.0f, -1.0f, 120);
    curMasu = GwPlayer[playerNo].masuId;
    mbMasuPosGet(curMasu, &start);
    mbMasuPosGet(masuId, &end);
    PSVECSubtract(&end, &start, &dir);
    rotY = HuAtan(dir.x, dir.z);
    mbPlayerRotYSet(playerNo, rotY);
    mbPlayerMotionShiftSet(playerNo, 2, 0.0f, 4.0f, 0x40000001);
    for (i = 0; i <= 120U; i++) {
        t = i / 120.0f;
        pos.x = start.x + (t * dir.x);
        pos.y = start.y + (t * dir.y);
        pos.z = start.z + (t * dir.z);
        mbPlayerPosSetV(playerNo, &pos);
        if (i % 30 == 0) {
            omVibrate(playerNo, 20, 7, 3);
        }
        HuPrcVSleep();
    }
    mbPlayerMotionShiftSet(playerNo, motId[0], 0.0f, 4.0f, 0x40000001);
    HuPrcSleep(30);
    mbCameraShakeSet(60, 200.0f);
    seNo = mbAudFXPlay(0x60D);
    HuPrcSleep(60);
    mbObjMotionSpeedSet(gate->objId, 1.0f);
    omVibrate(playerNo, 20, 20, 0);
    mbAudFXPlay(0x60E);
    mbAudFXStop(seNo);
    HuPrcSleep(12);
    mbPlayerMotionShiftSet(playerNo, 9, 0.0f, 4.0f, 0);
    mbCameraFocusObjSet(-1);
    dir.x = dir.y = dir.z = 0.0f;
    mbPlayerPosGet(playerNo, &pos2);
    for (i = 0; i < 72U; i++) {
        dir.y += -16.333334f;
        pos2.y += 0.016666668f * dir.y;
        mbPlayerPosSetV(playerNo, &pos2);
        if (i == 18U) {
            mbPlayerMotionShiftSet(playerNo, motId[1], 0.0f, 8.0f, 0x40000001);
        }
        HuPrcVSleep();
    }
    mbWipeDissolveFadeOut();
    mbCameraMovePos(NULL, &lbl_1_data_128, NULL, 200.0f, -1.0f, -1);
    mbObjDispSet(gate->objId, FALSE);
    pos2.y = start.y;
    dir.y = -980.00006f;
    mbPlayerPosSetV(playerNo, &pos2);
    mbWipeCreate(1, 0x81, 30);
    mbMusFadeOutSpeed(0, 1000);
    mbWipeSpecialCreate(1, 6, 90);
    mbAudFXPlay(0x60F);
    for (i = 0; i <= 90U; i++) {
        t = i / 90.0f;
        dir.y += -16.333334f;
        pos2.y += 0.016666668f * dir.y;
        mbPlayerPosSetV(playerNo, &pos2);
        HuPrcVSleep();
    }
    mbWipeSpecialWait();
    mbWipeFadeOutTime(1);
    mbWipeSpecialKill();
    mbPlayerMotionKill(playerNo, motId[0]);
    mbPlayerMotionKill(playerNo, motId[1]);
    mbSingleReturnWrite();
}

float fn_1_12CC(S01_CURVEFUNC func, HuVecF *a, HuVecF *b, HuVecF *c, HuVecF *d, float t)
{
    int n;
    float start;
    float h;
    float x;
    float sum;
    int i;

    n = 10;
    start = 0.0f;
    h = (t - start) / n;
    x = start;
    sum = 0.0f;
    for (i = 0; i < n - 1; i++) {
        x += h;
        sum += func(a, b, c, d, x);
    }
    sum = 0.5 * h * (2.0 * sum + (func(a, b, c, d, start) + func(a, b, c, d, t)));
    return sum;
}

float fn_1_1474(S01_CURVEFUNC func, HuVecF *a, HuVecF *b, HuVecF *c, HuVecF *d, float t)
{
    int n;
    float start;
    float result;
    float h;
    float trap;
    int i;
    float sum;
    int k;

    n = 10;
    start = 0.0f;
    result = 0.0f;
    h = t - start;
    trap = 0.5f * (h * (func(a, b, c, d, start) + func(a, b, c, d, t)));
    for (k = 1; k <= n; k *= 2) {
        sum = 0.0f;
        for (i = 1; i <= k; i++) {
            sum += func(a, b, c, d, start + h * (i - 0.5f));
        }
        sum *= h;
        result = 0.33333334f * (trap + 2.0f * sum);
        h *= 0.5f;
        trap = 0.5f * (trap + sum);
    }
    return result;
}

float fn_1_1684(S01_CURVEFUNC func, HuVecF *a, HuVecF *b, HuVecF *c, HuVecF *d, float t, float len, int maxIter)
{
    float eps;
    int i;
    float diff;
    float speed;
    float prev;

    eps = 0.1f;
    i = 0;
    do {
        diff = fn_1_1474(func, a, b, c, d, t) - len;
        speed = func(a, b, c, d, t);
        if (fabsf2(speed) < eps) {
            speed = 1.0f;
        }
        prev = t;
        t -= diff / speed;
        i++;
    } while (t != prev && i < maxIter);
    return t;
}

float fn_1_19A0(S01_CURVEFUNC func, HuVecF *a, HuVecF *b, HuVecF *c, HuVecF *d, float t, float len, int maxIter)
{
    float eps;
    int i;
    float diff;
    float speed;
    float prev;

    eps = 0.1f;
    i = 0;
    do {
        diff = fn_1_12CC(func, a, b, c, d, t) - len;
        speed = func(a, b, c, d, t);
        if (fabsf2(speed) < eps) {
            speed = 1.0f;
        }
        prev = t;
        t -= diff / speed;
        i++;
    } while (t != prev && i < maxIter);
    return t;
}

float fn_1_1C54(HuVecF *a, HuVecF *b, HuVecF *c, HuVecF *d, float t)
{
    HuVecF slope;

    slope.x = mbBezierCalcSlope(a->x, b->x, c->x, t);
    slope.y = mbBezierCalcSlope(a->y, b->y, c->y, t);
    slope.z = mbBezierCalcSlope(a->z, b->z, c->z, t);
    return PSVECMag(&slope);
}

float fn_1_1CF8(HuVecF *a, HuVecF *b, HuVecF *c, HuVecF *d, float t)
{
    HuVecF slope;

    slope.x = fn_1_1EF8(a->x, b->x, c->x, d->x, t);
    slope.y = fn_1_1EF8(a->y, b->y, c->y, d->y, t);
    slope.z = fn_1_1EF8(a->z, b->z, c->z, d->z, t);
    return PSVECMag(&slope);
}

float fn_1_1DB4(HuVecF *a, HuVecF *b, HuVecF *c, HuVecF *d, float t)
{
    HuVecF slope;

    slope.x = mbHermiteCalcSlope(a->x, b->x, c->x, d->x, t);
    slope.y = mbHermiteCalcSlope(a->y, b->y, c->y, d->y, t);
    slope.z = mbHermiteCalcSlope(a->z, b->z, c->z, d->z, t);
    return PSVECMag(&slope);
}

float fn_1_1E70(float a, float b, float c, float d, float t)
{
    float invTime = 1.0f - t;
    return (d * (t * (t * t))) + ((c * (invTime * ((3.0f * t) * t))) + ((a * (invTime * (invTime * invTime))) + (b * (invTime * ((3.0f * t) * invTime)))));
}

float fn_1_1EF8(float a, float b, float c, float d, float t)
{
    float tt = t * t;
    return ((3.0f * tt) * d) + ((c * ((-9.0f * tt) + (6.0f * t))) + ((a * (((-3.0f * tt) - (6.0f * t)) - 3.0f)) + (b * (3.0f + ((9.0f * tt) - (12.0f * t))))));
}

void fn_1_1FD0(HuVecF *a, HuVecF *b, HuVecF *c, HuVecF *d, HuVecF *dst, float t)
{
    dst->x = fn_1_1E70(a->x, b->x, c->x, d->x, t);
    dst->y = fn_1_1E70(a->y, b->y, c->y, d->y, t);
    dst->z = fn_1_1E70(a->z, b->z, c->z, d->z, t);
}

void fn_1_2290(HuVecF *a, HuVecF *b, HuVecF *c, HuVecF *d, HuVecF *dst, float t)
{
    dst->x = fn_1_1EF8(a->x, b->x, c->x, d->x, t);
    dst->y = fn_1_1EF8(a->y, b->y, c->y, d->y, t);
    dst->z = fn_1_1EF8(a->z, b->z, c->z, d->z, t);
}

void fn_1_2640(HuVecF *src, int num, HuVecF *dst, float t)
{
    HuVecF *buf;
    HuVecF *work;
    int j;
    int i;

    buf = HuMemDirectMallocNum(HEAP_HEAP, num * sizeof(HuVecF), HU_MEMNUM_OVL);
    work = buf;
    memcpy(work, src, num * sizeof(HuVecF));
    for (j = 1; j < num; j++) {
        for (i = 0; i < num - j; i++) {
            work[i].x = work[i].x + (t * (work[i + 1].x - work[i].x));
            work[i].y = work[i].y + (t * (work[i + 1].y - work[i].y));
            work[i].z = work[i].z + (t * (work[i + 1].z - work[i].z));
        }
    }
    *dst = work[0];
    HuMemDirectFree(work);
}

float fn_1_27B0(int i, int k, float t)
{
    float a;
    float b;
    float d;

    if (k == 0) {
        if (t >= lbl_1_bss_48[i] && t < lbl_1_bss_48[i + 1]) {
            return 1.0f;
        } else {
            return 0.0f;
        }
    }
    d = lbl_1_bss_48[i + k] - lbl_1_bss_48[i];
    if (d > 0.0f) {
        a = ((t - lbl_1_bss_48[i]) * fn_1_27B0(i, k - 1, t)) / d;
    } else {
        a = 0.0f;
    }
    d = lbl_1_bss_48[i + k + 1] - lbl_1_bss_48[i + 1];
    if (d > 0.0f) {
        b = ((lbl_1_bss_48[i + k + 1] - t) * fn_1_27B0(i + 1, k - 1, t)) / d;
    } else {
        b = 0.0f;
    }
    return a + b;
}

void fn_1_2D24(HuVecF *ctrl, int num, HuVecF *dst, float t)
{
    int n;
    int degree;
    int i;
    float *knotFree;
    float *knot;
    float w;
    HuVecF pos;

    degree = 3;
    if (t < 0.0f) {
        *dst = ctrl[0];
        return;
    }
    if (t >= 1.0f) {
        *dst = ctrl[num - 1];
        return;
    }
    knot = HuMemDirectMallocNum(HEAP_HEAP, (num + degree + 1) * sizeof(float), HU_MEMNUM_OVL);
    lbl_1_bss_48 = knot;
    n = 0;
    for (i = 0; i <= degree; i++) {
        lbl_1_bss_48[n++] = 0.0f;
    }
    for (i = 0; i < num - degree - 1; i++) {
        lbl_1_bss_48[n++] = (float)(i + 1) / (num - degree);
    }
    for (i = 0; i <= degree; i++) {
        lbl_1_bss_48[n++] = 1.0f;
    }
    pos.x = pos.y = pos.z = 0.0f;
    for (i = 0; i < num; i++) {
        w = fn_1_27B0(i, degree, t);
        pos.x += w * ctrl[i].x;
        pos.y += w * ctrl[i].y;
        pos.z += w * ctrl[i].z;
    }
    knotFree = lbl_1_bss_48;
    HuMemDirectFree(knotFree);
    *dst = pos;
}

void fn_1_2FE0(HuVecF *list, int idx, int num, HuVecF *p0, HuVecF *p1, HuVecF *p2, HuVecF *p3)
{
    HuVecF *p;
    HuVecF a;
    HuVecF b;
    HuVecF c;

    if (idx > num - 1) {
        idx = num - 1;
    }
    p = &list[idx];
    if (idx == num - 1) {
        a = p[0];
        b = a;
        c = a;
    } else if (idx == num - 2) {
        a = p[1];
        b = a;
        c = a;
    } else if (idx == num - 3) {
        a = p[1];
        b = p[2];
        c = b;
    } else {
        a = p[1];
        b = p[2];
        c = p[3];
    }
    *p0 = p[0];
    *p1 = a;
    *p2 = b;
    *p3 = c;
}

void fn_1_31BC(HuVecF *list, int idx, int num, HuVecF *p0, HuVecF *p1, HuVecF *t0, HuVecF *t1)
{
    HuVecF *p;
    HuVecF tan0;
    HuVecF tan1;

    if (idx > num - 1) {
        idx = num - 1;
    }
    p = &list[idx];
    if (idx == 0) {
        PSVECSubtract(&p[1], &p[0], &tan0);
    } else {
        PSVECSubtract(&p[1], &p[-1], &tan0);
    }
    if (idx == num - 2) {
        PSVECSubtract(&p[1], &p[0], &tan1);
    } else {
        PSVECSubtract(&p[2], &p[0], &tan1);
    }
    PSVECScale(&tan0, &tan0, 0.5f);
    PSVECScale(&tan1, &tan1, 0.5f);
    *p0 = p[0];
    *p1 = p[1];
    *t0 = tan0;
    *t1 = tan1;
}

void fn_1_330C(HuVecF *a, HuVecF *b, HuVecF *dst, float t)
{
    HuVecF diff;

    PSVECSubtract(b, a, &diff);
    PSVECScale(&diff, &diff, t);
    PSVECAdd(a, &diff, dst);
}

void fn_1_3370(int playerNo, HuVecF *target, float rotY, float height, int time)
{
    int i;
    s16 left;
    float t;
    float rate;
    float rotStart;
    HuVecF pos;
    HuVecF newPos;
    HuVecF diff;

    mbPlayerMotionShiftSet(playerNo, 4, 0.0f, 8.0f, 0);
    mbPlayerPosGet(playerNo, &pos);
    rotStart = mbPlayerRotYGet(playerNo);
    PSVECSubtract(target, &pos, &diff);
    for (i = 0; i <= time; i++) {
        t = (float)i / time;
        if (i == time - 6U) {
            mbPlayerMotionShiftSet(playerNo, 5, 0.0f, 2.0f, 0);
        }
        newPos.x = pos.x + (t * diff.x);
        newPos.y = pos.y + (t * diff.y) + (height * HuSin(180.0f * t));
        newPos.z = pos.z + (t * diff.z);
        mbPlayerPosSetV(playerNo, &newPos);
        rate = i / 6.0f;
        if (rate > 1.0f) {
            rate = 1.0f;
        }
        mbPlayerRotYSet(playerNo, mbAngleLerp(rotStart, rotY, rate));
        left = time - i;
        mbPlayerWorkGet(playerNo)->masuNext = left;
        HuPrcVSleep();
    }
    mbPlayerMotionShiftSet(playerNo, 1, 0.0f, 2.0f, 0x40000001);
}

void fn_1_3610(void)
{
    lbl_1_bss_44 = OSGetTick();
}

OSTick fn_1_363C(void)
{
    return OSGetTick() - lbl_1_bss_44;
}
