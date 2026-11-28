/* @@HEAD@@ */
/* Retail calls these with other types than the board headers declare: hide the header
   prototypes while including, then redeclare (part 2: colours by value; parts 3/6: results
   used without extsh) */
#define mbPlayerMetalColorSet mbPlayerMetalColorSet_ptr
#define mbMasuFind_TypeStepGet mbMasuFind_TypeStepGet_s16
#define mbPlayerMotionGet mbPlayerMotionGet_s16
#include "REL/w02Dll.h"
#include "game/audio.h"
#include "game/charman.h"
#include "game/data.h"
#include "game/frand.h"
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
#include "game/board/coin.h"
#include "game/board/comchoice.h"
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
#undef mbPlayerMetalColorSet
#undef mbMasuFind_TypeStepGet
#undef mbPlayerMotionGet
void mbPlayerMetalColorSet(GXColor shadow, GXColor hilite);
int mbMasuFind_TypeStepGet(s16 id, s16 type);
int mbPlayerMotionGet(int playerNo);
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
OMOBJ *lbl_1_bss_4C[4];
s32 lbl_1_bss_3C[4];
s32 lbl_1_bss_2C[4];
HUPROCESS *lbl_1_bss_18[5];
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

static inline void W02Free(void *ptr)
{
    HuMemDirectFree(ptr);
}

static inline float W02SinDeg(float deg)
{
    return mbSinDeg(deg);
}

static inline float W02CosDeg(float deg)
{
    return mbCosDeg(deg);
}

/* Copies through float registers (a plain struct assignment copies words) */
static inline void W02VecCopy(HuVecF *dst, HuVecF *src)
{
    float x = src->x;
    float y = src->y;
    float z = src->z;
    dst->x = x;
    dst->y = y;
    dst->z = z;
}

/* MSL's sqrtf with plain constants (0.5 and 3.0 sit in this unit's .rodata pool) */
static inline float W02Sqrtf(float x)
{
    const double _half = .5;
    const double _three = 3.0;
    volatile float y;
    if(x > 0.0f) {
        double guess = __frsqrte((double)x);
        guess = _half*guess*(_three-guess*guess*x);
        guess = _half*guess*(_three-guess*guess*x);
        guess = _half*guess*(_three-guess*guess*x);
        y = (float)(x*guess);
        return y;
    }
    return x;
}

static inline void W02ThrowEffCreate(HuVecF pos, HuVecF rot)
{
    fn_1_17894(&pos, &rot, 16);
}

/* Retail calls sprintf unprototyped (no crclr before the call) */
int sprintf();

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

HuVecF lbl_1_data_554[4] = {
    { -50.0f, 0.0f, 100.0f },
    { -40.0f, 100.0f, 10.0f },
    { 0.0f, 100.0f, 0.0f },
    { 0.0f, 0.0f, 100.0f }
};
int lbl_1_data_584[4] = { 5, 3, 2, 2 };
HuVecF lbl_1_data_594 = { 0.0f, -70.0f, -2950.0f };

void fn_1_1BD8(OMOBJ *obj)
{
    W02_WORK *work = lbl_1_bss_8;
    int masuId;
    int i;
    int no;
    float t;
    Mtx hookMtx;
    Mtx mtx;
    HuVecF pos;
    HuVecF vel;
    GXColor color;

    if (mbExitCheck() || lbl_1_bss_0 == NULL) {
        omDelObjEx(mbObjMan, obj);
        lbl_1_bss_0 = NULL;
        return;
    }
    for (masuId = 1; masuId < mbMasuNumGet(); masuId++) {
        if (mbMasuMAttrGet(masuId) & 0xC000) {
            no = (mbMasuMAttrGet(masuId) & 0xC000) >> 14;
            Hu3DModelObjMtxGet(mbObjModelIDGet(work->unk12BC[no - 1]), "pistonhook", hookMtx);
            hookMtx[1][3] += 10.0f;
            PSMTXIdentity(mtx);
            mtx[0][3] = hookMtx[0][3];
            mtx[1][3] = hookMtx[1][3];
            mtx[2][3] = hookMtx[2][3];
            mbMasuMtxSet(masuId, mtx);
            if (mbObjMotionSpeedGet(work->unk12BC[no - 1]) > 0.01f && mbObjMotionTimeGet(work->unk12BC[no - 1]) < 20.0f) {
                if (mbObjMotionTimeGet(work->unk12BC[no - 1]) == 1.0f) {
                    mbAudFXPlay(0x59B);
                }
                Hu3DModelObjMtxGet(mbObjModelIDGet(work->unk12BC[no - 1]), "steamhook", hookMtx);
                for (i = 0; i < 2; i++) {
                    pos.x = hookMtx[0][3];
                    pos.y = hookMtx[1][3];
                    pos.z = hookMtx[2][3];
                    vel.x = 100.0f * (0.01f + 0.05f * (-0.5f + W02_RANDF()));
                    vel.y = 100.0f * (0.2f + 0.2f * W02_RANDF());
                    vel.z = 100.0f * (0.01f + 0.05f * (-0.5f + W02_RANDF()));
                    t = W02_RANDF();
                    color.r = 192.0f + 32.0f * t;
                    color.g = 192.0f + 32.0f * t;
                    color.b = 192.0f + 32.0f * t;
                    color.a = 127.0f + 63.0f * W02_RANDF();
                    fn_1_176E4(pos, vel, 100.0f * (1.0f + 0.5f * W02_RANDF()), -0.5f + W02_RANDF(), 0.33f + 0.66f * W02_RANDF(), color);
                }
            }
        }
        mbMasuMAttrGet(masuId) & 0x10000;
    }
    for (masuId = 0; masuId < 4; masuId++) {
        if (work->unk1378 == 0 && --work->unk1358[masuId] <= 0) {
            for (i = 0; i < lbl_1_data_584[masuId]; i++) {
                pos = work->unk1328[masuId];
                switch (masuId) {
                    case 0:
                        vel.x = lbl_1_data_554[masuId].x * (0.2f * W02_RANDF());
                        vel.y = lbl_1_data_554[masuId].y * (0.2f * W02_RANDF());
                        vel.z = lbl_1_data_554[masuId].z * (0.2f * W02_RANDF());
                        break;
                    case 1:
                        vel.x = lbl_1_data_554[masuId].x * (0.2f * W02_RANDF());
                        vel.y = lbl_1_data_554[masuId].y * (0.2f * W02_RANDF());
                        vel.z = lbl_1_data_554[masuId].z * (0.2f * W02_RANDF());
                        break;
                    case 2:
                        vel.x = lbl_1_data_554[masuId].x * (0.2f * W02_RANDF());
                        vel.y = lbl_1_data_554[masuId].y * (0.2f * W02_RANDF());
                        vel.z = lbl_1_data_554[masuId].z * (0.2f * W02_RANDF());
                    case 3:
                        vel.x = lbl_1_data_554[masuId].x * (0.2f * W02_RANDF());
                        vel.y = lbl_1_data_554[masuId].y * (0.2f * W02_RANDF());
                        vel.z = lbl_1_data_554[masuId].z * (0.2f * W02_RANDF());
                }
                if (GwSystem.curTime) {
                    vel.x *= 0.5f + 0.1f * W02_RANDF();
                    vel.y *= 0.5f + 0.1f * W02_RANDF();
                    vel.z *= 0.5f + 0.1f * W02_RANDF();
                }
                t = W02_RANDF();
                color.r = 192.0f + 32.0f * t;
                color.g = 192.0f + 32.0f * t;
                color.b = 192.0f + 32.0f * t;
                color.a = 127.0f + 63.0f * W02_RANDF();
                fn_1_176E4(pos, vel, 100.0f * (1.0f + 0.5f * W02_RANDF()), 0.5f * (-0.5f + W02_RANDF()), 0.33f + 0.66f * W02_RANDF(), color);
            }
            if (--work->unk1368[masuId] <= 0) {
                if (GwSystem.curTime == 0) {
                    work->unk1358[masuId] = 60.0f * (1.0f + 0.5f * W02_RANDF());
                } else {
                    work->unk1358[masuId] = 60.0f * (2.0f + W02_RANDF());
                }
                if (GwSystem.curTime == 0) {
                    work->unk1368[masuId] = 60.0f * (0.5f + 0.2f * W02_RANDF());
                } else {
                    work->unk1368[masuId] = 60.0f * (0.2f + 0.1f * W02_RANDF());
                }
            }
        }
    }
    for (masuId = 0; masuId < 5; masuId++) {
        work->unk12E8[masuId] += work->unk1324;
        if (work->unk12E8[masuId] < 0.0f) {
            work->unk12E8[masuId] += 360.0f;
        }
        if (work->unk12E8[masuId] > 360.0f) {
            work->unk12E8[masuId] -= 360.0f;
        }
        work->unk1310[masuId] += 3.0f * W02_RANDF();
        pos.x = lbl_1_data_594.x + work->unk12FC[masuId] * sin(M_PI * work->unk12E8[masuId] / 180.0);
        pos.z = lbl_1_data_594.z + work->unk12FC[masuId] * cos(M_PI * work->unk12E8[masuId] / 180.0);
        pos.y = lbl_1_data_594.y + 0.2f * (100.0 * (sin(M_PI * work->unk1310[masuId] / 180.0) - 0.5));
        mbObjPosSetV(work->unk12D4[masuId], &pos);
        mbObjRotSet(work->unk12D4[masuId], 0.0f, work->unk12E8[masuId] - 90.0f, 0.0f);
    }
    if (work->unk1380 && !work->unk137C) {
        for (masuId = 0; masuId < 4; masuId++) {
            if (HuPadBtnDown[masuId] & PAD_BUTTON_START) {
                work->unk137C = 1;
            }
        }
    }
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
/* Part 2 needs coin.h (mbCoinDispCapsuleCreate returns s16): part 1's HEAD should include it */
#include "game/board/coin.h"

/* Part 2 data (.data 0x648-0x878; 0x7F4 is fn_1_6E28's, but it must precede 0x874) */
GXColor lbl_1_data_648 = { 0xC0, 0xC0, 0xFF, 0xFF };
GXColor lbl_1_data_64C = { 0x40, 0x40, 0x40, 0xFF };
char *lbl_1_data_6C0[14] = {
    "ghook00", "ghook01", "ghook02", "ghook03", "ghook04", "ghook05", "ghook06", "ghook07", "ghook08", "ghook09", "ghook10", "ghook11", "ghook12", "ghook13"
};
HuVecF lbl_1_data_6F8 = { 0.0f, 0.0f, -2950.0f }; /* unreferenced */
int lbl_1_data_704[15][4] = {
    { -1, -1, -1, -1 }, { 5, 14, 10, 9 }, { -1, -1, -1, -1 }, { 10, 9, 5, 14 }, { -1, -1, -1, -1 },
    { 6, 2, 6, 4 }, { 7, 5, 7, 5 }, { 8, 6, 8, 6 }, { 9, 7, 9, 7 }, { 2, 8, 4, 8 },
    { 11, 4, 11, 2 }, { 12, 10, 12, 10 }, { 13, 11, 13, 11 }, { 14, 12, 14, 12 }, { 4, 13, 2, 13 }
};
HuVec2f lbl_1_data_7F4[16] = {
    { 0.0f, 0.0f }, { 0.25f, 0.0f }, { 0.25f, 0.33f }, { 0.0f, 0.33f },
    { 0.25f, 0.0f }, { 0.5f, 0.0f }, { 0.5f, 0.33f }, { 0.25f, 0.33f },
    { 0.5f, 0.0f }, { 0.75f, 0.0f }, { 0.75f, 0.33f }, { 0.5f, 0.33f },
    { 0.75f, 0.0f }, { 1.0f, 0.0f }, { 1.0f, 0.33f }, { 0.75f, 0.33f }
};
void (*lbl_1_data_874[5])(void) = { fn_1_4FB0, fn_1_544C, fn_1_58E8, fn_1_5D6C, fn_1_6378 };

/* fn_1_387C calls these unprototyped (extsh on masuId) */
void fn_1_8C9C();

void fn_1_3754(void)
{
    W02_WORK *work = lbl_1_bss_8;

    if(work->unk137C && work->unk1380) {
        if(!mbWipeSpecialCheck() && !mbWipeSpecialStatGet()) {
            mbWipeFadeOut();
        }
    } else {
        HuPrcVSleep();
    }
}

void fn_1_37C0(void)
{
    Hu3DBGColorSet(0, 0, 0);
    Hu3DModelLightInfoSet(mbObjModelIDGet(lbl_1_bss_5C), 1);
    mbPlayerMetalColorSet(lbl_1_data_648, lbl_1_data_64C);
}

void fn_1_3878(void)
{
}

int fn_1_387C(int playerNo, s16 masuId)
{
    if(mbMasuMAttrGet(masuId) & 0x40) {
        fn_1_6CA0();
        fn_1_6CFC(0);
        fn_1_6D68();
        mbev_CapPlayerIdleWait();
    } else if(mbMasuMAttrGet(masuId) & 0x80) {
        fn_1_6CA0();
        fn_1_6CFC(1);
        fn_1_6D68();
        mbev_CapPlayerIdleWait();
    } else if(mbMasuMAttrGet(masuId) & 0x200) {
        fn_1_6CA0();
        fn_1_6CFC(2);
        fn_1_6D68();
        mbev_CapPlayerIdleWait();
    } else if(mbMasuMAttrGet(masuId) & 0x1) {
        fn_1_8C9C(playerNo, masuId);
    } else if(mbMasuMAttrGet(masuId) & 0x800) {
        if(GwSystem.curTime == 0) {
            fn_1_B11C(playerNo);
        } else {
            fn_1_B334(playerNo);
        }
    } else if(mbMasuMAttrGet(masuId) & 0x1000) {
        fn_1_E074(playerNo);
    } else if(mbMasuMAttrGet(masuId) & 0x20000) {
        fn_1_13708(playerNo, masuId);
    }
    return 1;
}

int fn_1_39E4(void)
{
    return 0;
}

int fn_1_39EC(int playerNo, s16 masuId)
{
    return 0;
}

int fn_1_39F4(int playerNo, s16 masuId)
{
    W02_WORK *work = lbl_1_bss_8;
    int no;

    if(mbMasuMAttrGet(masuId) & 0xC000) {
        no = (mbMasuMAttrGet(masuId) & 0xC000) >> 14;
        mbObjMotionTimeSet(work->unk12BC[no - 1], 0.0f);
        mbObjMotionSpeedSet(work->unk12BC[no - 1], 1.0f);
    }
    if(mbMasuMAttrGet(masuId) & 0x10000) {
        mbAudFXPlay(0x5AF);
        mbObjMotionSpeedSet(work->unk12C8, 1.0f);
        mbObjMotionTimeSet(work->unk12C8, 0.0f);
    }
    return 0;
}

int fn_1_3AF4(s16 masuId, u32 mAttr, s16 *linkTbl, int hookF)
{
    return 0;
}

void fn_1_3AFC(int playerNo)
{
    W02_WORK *work = lbl_1_bss_8;

    mbObjDispSet(work->unk12CC, TRUE);
    work->unk1378 = FALSE;
}

void fn_1_3B44(BOOL startF)
{
    W02_WORK *work = lbl_1_bss_8;
    W02_ITEM11A0 *spr = work->unk11A0;
    int i;
    int linkMasu;

    if(startF) {
        for(i = 1; i < mbMasuNumGet(); i++) {
            if(mbMasuMAttrGet(i) & 0x1) {
                linkMasu = mbMasuMAttrFindLink(i, 2);
                mbMapSprAdd(19, linkMasu);
                mbObjDispSet(spr->unk0, FALSE);
                spr++;
            }
        }
        mbObjDispSet(work->unk12CC, FALSE);
        for(i = 0; i < 5; i++) {
            mbObjDispSet(work->unk12D4[i], FALSE);
        }
        work->unk1378 = TRUE;
    } else {
        for(i = 1; i < mbMasuNumGet(); i++) {
            if(mbMasuMAttrGet(i) & 0x1) {
                mbObjDispSet(spr->unk0, TRUE);
                spr++;
            }
        }
        mbObjDispSet(work->unk12CC, TRUE);
        for(i = 0; i < 5; i++) {
            mbObjDispSet(work->unk12D4[i], TRUE);
        }
        work->unk1378 = FALSE;
    }
}

void fn_1_3CC8(void)
{
    HuVecF masuPos;
    HuVecF dir;
    W02_HOOKOBJ *hook;
    W02_WORK *work = lbl_1_bss_8;
    int i;
    int j;
    int objId;
    W02_HOOKMASU *hookMasu;

    objId = mbObjCreate(W02DataNumGet(DATANUM(DATA_w02, 20)), NULL, FALSE);
    work->mapObjId = objId;
    mbObjMotionSpeedSet(objId, 0.0f);
    Hu3DMotionCalc(mbObjModelIDGet(objId));
    work->rotateF = FALSE;
    work->mapObjId2 = mbObjCreate(W02DataNumGet(DATANUM(DATA_w02, 21)), NULL, FALSE);
    mbObjMotionSpeedSet(work->mapObjId2, 0.0f);
    mbObjLayerSet(work->mapObjId2, 3);
    for(i = 1; i < mbMasuNumGet(); i++) {
        mbMasuMAttrGet(i) & 0x3C;
    }
    hook = work->hook;
    for(i = 0; i < 14; i++, hook++) {
        Hu3DModelObjMtxGet(mbObjModelIDGet(objId), lbl_1_data_6C0[i], hook->mtx);
        hook->pos.x = hook->mtx[0][3];
        hook->pos.y = hook->mtx[1][3];
        hook->pos.z = hook->mtx[2][3];
    }
    hookMasu = work->hookMasu;
    work->hookMasuNum = 0;
    for(i = 1; i < mbMasuNumGet(); i++) {
        if((mbMasuMAttrGet(i) & 0x3C) && fn_1_46D0(i) >= 5) {
            hookMasu->masuId = i;
            mbMasuPosGet(i, &masuPos);
            hook = work->hook;
            for(j = 0; j < 14; j++, hook++) {
                PSVECSubtract(&masuPos, &hook->pos, &dir);
                dir.y = 0.0f;
                if(PSVECMag(&dir) <= 100.0f) {
                    break;
                }
            }
            j >= 14;
            hookMasu->hookNo = j;
            hookMasu++;
            work->hookMasuNum++;
        }
    }
    mbObjMotionTimeSet(objId, lbl_1_bss_4->unk0 * (0.25f * mbObjMotionMaxTimeGet(objId)));
    Hu3DMotionCalc(mbObjModelIDGet(objId));
    fn_1_4494();
    fn_1_45A4();
}

void fn_1_3FB8(void)
{
    W02_WORK *work = lbl_1_bss_8;

    if(!fn_1_4470()) {
        HuPrcChildCreate(fn_1_4020, 0x2003, 0x4000, 0, mbMainProc);
        work->rotateF = TRUE;
    }
}

void fn_1_4020(void)
{
    HuVecF pos;
    HuVecF masuPos;
    Mtx mtx;
    HuVecF ofs[4];
    HuVecF rot[4];
    W02_WORK *work = lbl_1_bss_8;
    int i;
    int time;
    int seNo;
    float maxTime;
    float unit;
    float start;
    float end;
    float t;
    float motTime;

    for(i = 0; i < 4; i++) {
        mbMasuPosGet(GwPlayer[i].masuId, &pos);
        mbPlayerPosGet(i, &ofs[i]);
        PSVECSubtract(&ofs[i], &pos, &ofs[i]);
        mbPlayerRotGet(i, &rot[i]);
    }
    maxTime = mbObjMotionMaxTimeGet(work->mapObjId);
    unit = 0.25f * maxTime;
    start = unit * lbl_1_bss_4->unk0;
    end = start + unit;
    if(end > maxTime) {
        end = maxTime;
    }
    if(lbl_1_bss_4->unk0 == 0) {
        start = 0.0f;
        end = unit;
    }
    seNo = mbAudFXPlay(0x59C);
    for(time = 0; time <= 120.0f; time++) {
        if(work->unk137C && mbWipeSpecialStatGet() && !mbWipeSpecialCheck()) {
            time = 120;
        }
        t = time / 120.0f;
        t = HuSin(90.0f * t);
        motTime = start + t * (end - start);
        mbObjMotionTimeSet(work->mapObjId, motTime);
        fn_1_4494();
        mbObjMotionTimeSet(work->mapObjId2, t * mbObjMotionMaxTimeGet(work->mapObjId2));
        mtxRot(mtx, 0.0f, 90.0f * -t, 0.0f);
        for(i = 0; i < 4; i++) {
            if(fn_1_46D0(GwPlayer[i].masuId) > 4) {
                mbMasuPosGet(GwPlayer[i].masuId, &masuPos);
                PSMTXMultVec(mtx, &ofs[i], &pos);
                PSVECAdd(&masuPos, &pos, &pos);
                mbPlayerPosSetV(i, &pos);
                mbPlayerRotSet(i, rot[i].x, rot[i].y - 90.0f * t, rot[i].z);
            }
        }
        HuPrcVSleep();
    }
    mbObjMotionTimeSet(work->mapObjId, end);
    fn_1_4494();
    if(seNo != -1) {
        mbAudFXStop(seNo);
    }
    if(++lbl_1_bss_4->unk0 >= 4) {
        lbl_1_bss_4->unk0 = 0;
    }
    fn_1_45A4();
    fn_1_1560C();
    work->rotateF = FALSE;
    HuPrcEnd();
}

int fn_1_4470(void)
{
    W02_WORK *work = lbl_1_bss_8;

    return work->rotateF;
}

void fn_1_4494(void)
{
    Mtx mtx;
    W02_WORK *work = lbl_1_bss_8;
    int objId = work->mapObjId;
    W02_HOOKOBJ *hook;
    W02_HOOKMASU *hookMasu;
    int i;

    Hu3DMotionCalc(mbObjModelIDGet(objId));
    hook = work->hook;
    for(i = 0; i < 14; i++, hook++) {
        Hu3DModelObjMtxGet(mbObjModelIDGet(objId), lbl_1_data_6C0[i], hook->mtx);
        hook->pos.x = hook->mtx[0][3];
        hook->pos.y = hook->mtx[1][3] += 3.0f;
        hook->pos.z = hook->mtx[2][3];
    }
    hookMasu = work->hookMasu;
    for(i = 0; i < work->hookMasuNum; i++, hookMasu++) {
        hook = &work->hook[hookMasu->hookNo];
        PSMTXIdentity(mtx);
        mtx[0][3] = hook->mtx[0][3];
        mtx[1][3] = hook->mtx[1][3];
        mtx[2][3] = hook->mtx[2][3];
        mbMasuMtxSet(hookMasu->masuId, mtx);
    }
}

void fn_1_45A4(void)
{
    W02_WORK *work = lbl_1_bss_8;
    int timeNo = lbl_1_bss_4->unk0;
    int i;
    int j;
    int hookNo;
    MASU *masu;
    int nextNo;

    for(i = 1; i < mbMasuNumGet(); i++) {
        if(mbMasuMAttrGet(i) & 0x3C) {
            hookNo = fn_1_46D0(i);
            if(hookNo > 0) {
                hookNo > 14;
            }
            nextNo = lbl_1_data_704[hookNo][timeNo];
            if(nextNo > 0) {
                for(j = 1; j < mbMasuNumGet(); j++) {
                    if((mbMasuMAttrGet(j) & 0x3C) && nextNo == fn_1_46D0(j)) {
                        break;
                    }
                }
                j >= mbMasuNumGet();
                masu = mbMasuGet(i);
                masu->linkTbl[0] = j;
            }
        }
    }
}

int fn_1_46D0(int masuId)
{
    u32 attr = mbMasuMAttrGet(masuId) & 0x3C;

    if(attr == 0) {
        return -1;
    }
    return (attr >> 2) & 0xF;
}

void fn_1_471C(void)
{
    HuVecF pos;
    int masuTbl[32];
    W02_ROW *lift;
    int i;
    int num;
    W02_WORK *work = lbl_1_bss_8;
    int objId;
    OMOBJ *obj;

    objId = mbObjCreate(W02DataNumGet(DATANUM(DATA_w02, 42)), NULL, FALSE);
    work->row[0].objId = objId;
    mbObjAttrSet(objId, 0x40000001);
    mbObjMotionSpeedSet(objId, 0.0f);
    objId = mbObjCreate(W02DataNumGet(DATANUM(DATA_w02, 43)), NULL, FALSE);
    work->row[1].objId = objId;
    mbObjAttrSet(objId, 0x40000001);
    mbObjMotionSpeedSet(objId, 0.0f);
    objId = mbObjCreate(W02DataNumGet(DATANUM(DATA_w02, 44)), NULL, FALSE);
    work->row[2].objId = objId;
    mbObjAttrSet(objId, 0x40000001);
    mbObjMotionSpeedSet(objId, 0.0f);
    objId = mbObjCreate(W02DataNumGet(DATANUM(DATA_w02, 45)), NULL, FALSE);
    work->row[3].objId = objId;
    mbObjAttrSet(objId, 0x40000001);
    mbObjMotionSpeedSet(objId, 0.0f);
    objId = mbObjCreate(W02DataNumGet(DATANUM(DATA_w02, 47)), NULL, FALSE);
    work->row[4].objId = objId;
    mbObjMotionSpeedSet(objId, 0.0f);
    objId = mbObjCreate(W02DataNumGet(DATANUM(DATA_w02, 46)), NULL, FALSE);
    work->unk1188 = objId;
    mbObjAttrSet(objId, 0x40000001);
    mbObjMotionSpeedSet(objId, 3.0f);

    lift = &work->row[0];
    for(i = 1, num = 0; i < mbMasuNumGet(); i++) {
        if(mbMasuMAttrGet(i) & 0x40) {
            if(num == 0) {
                mbMasuPosGet(i, &lift->start);
                mbMasuPosGet(i, &lift->end);
            } else {
                mbMasuPosGet(i, &pos);
                if(pos.x > lift->end.x) {
                    lift->end = pos;
                }
                if(pos.x < lift->start.x) {
                    lift->start = pos;
                }
            }
            masuTbl[num] = i;
            num++;
        }
    }
    lift->masuNum = num;
    lift->effNum = num * 2;
    fn_1_6E28(0, masuTbl, TRUE);
    fn_1_7280(0);
    obj = omAddObjEx(mbObjMan, 0x8000, 0, 0, -1, fn_1_7418);
    obj->work[0] = 0;

    lift = &work->row[1];
    for(i = 1, num = 0; i < mbMasuNumGet(); i++) {
        if(mbMasuMAttrGet(i) & 0x80) {
            if(num == 0) {
                mbMasuPosGet(i, &lift->start);
                mbMasuPosGet(i, &lift->end);
            } else {
                mbMasuPosGet(i, &pos);
                if(pos.z > lift->end.z) {
                    lift->end = pos;
                }
                if(pos.z < lift->start.z) {
                    lift->start = pos;
                }
            }
            masuTbl[num] = i;
            num++;
        }
    }
    lift->masuNum = num;
    lift->effNum = num * 2;
    fn_1_6E28(1, masuTbl, TRUE);
    fn_1_7280(1);
    obj = omAddObjEx(mbObjMan, 0x8000, 0, 0, -1, fn_1_7418);
    obj->work[0] = 1;

    lift = &work->row[2];
    for(i = 1, num = 0; i < mbMasuNumGet(); i++) {
        if(mbMasuMAttrGet(i) & 0x200) {
            if(num == 0) {
                mbMasuPosGet(i, &lift->start);
                mbMasuPosGet(i, &lift->end);
            } else {
                mbMasuPosGet(i, &pos);
                if(pos.x < lift->end.x) {
                    lift->end = pos;
                }
                if(pos.x > lift->start.x) {
                    lift->start = pos;
                }
            }
            masuTbl[num] = i;
            num++;
        }
    }
    lift->masuNum = num;
    lift->effNum = num * 2;
    fn_1_6E28(2, masuTbl, TRUE);
    fn_1_7280(2);
    obj = omAddObjEx(mbObjMan, 0x8000, 0, 0, -1, fn_1_7418);
    obj->work[0] = 2;

    lift = &work->row[3];
    for(i = 1, num = 0; i < mbMasuNumGet(); i++) {
        if(mbMasuMAttrGet(i) & 0x100) {
            if(num == 0) {
                mbMasuPosGet(i, &lift->start);
                mbMasuPosGet(i, &lift->end);
            } else {
                mbMasuPosGet(i, &pos);
                if(pos.z > lift->end.z) {
                    lift->end = pos;
                }
                if(pos.z < lift->start.z) {
                    lift->start = pos;
                }
            }
            masuTbl[num] = i;
            num++;
        }
    }
    lift->masuNum = num;
    lift->effNum = num * 2;
    fn_1_6E28(3, masuTbl, FALSE);

    lift = &work->row[4];
    for(i = 1, num = 0; i < mbMasuNumGet(); i++) {
        if(mbMasuMAttrGet(i) & 0x400) {
            if(num == 0) {
                mbMasuPosGet(i, &lift->start);
                mbMasuPosGet(i, &lift->end);
            } else {
                mbMasuPosGet(i, &pos);
                if(pos.z > lift->end.z) {
                    lift->end = pos;
                }
                if(pos.z < lift->start.z) {
                    lift->start = pos;
                }
            }
            masuTbl[num] = i;
            num++;
        }
    }
    lift->masuNum = num;
    lift->effNum = num * 2;
    fn_1_6E28(4, masuTbl, FALSE);

    fn_1_7548(0);
    fn_1_7548(1);
    fn_1_7548(2);
    if(lbl_1_bss_4->unk1) {
        fn_1_71B4(0);
        fn_1_7280(0);
    }
    if(lbl_1_bss_4->unk2) {
        fn_1_71B4(1);
        fn_1_7280(1);
    }
    if(lbl_1_bss_4->unk3) {
        fn_1_71B4(2);
        fn_1_7280(2);
    }
    fn_1_762C();
    HuDataDirClose(DATA_bmasu);
    fn_1_6CA0();
}

void fn_1_4FB0(void)
{
    HuVecF pos;
    int playerTbl[4];
    W02_WORK *work = lbl_1_bss_8;
    W02_ROW *lift = &work->row[0];
    int seNo;
    BOOL doneF = FALSE;
    BOOL procF = FALSE;
    int playerNum;
    int linkMasu;
    int time;
    int i;
    W02_EFFECT *particle;
    HU3D_MODEL *modelP;
    W02_EFFDATA *data;

    fn_1_7814();
    playerNum = fn_1_786C(playerTbl, 0x40);
    linkMasu = mbMasuMAttrFindLink(lift->masuId[0], 0x100);
    mbMasuNextDispSet(FALSE);
    work->coinNum += mbRandMod(3) + 4;
    seNo = mbAudFXPlay(0x59D);
    mbObjMotionSpeedSet(lift->objId, 2.72f);
    time = 0;
    while(!doneF) {
        lift->ofs += 10.0f;
        if(lift->ofs >= lift->len) {
            doneF = TRUE;
        }
        time++;
        for(i = 0; i < playerNum; i++) {
            if(playerTbl[i] == -1) {
                continue;
            }
            mbPlayerPosGet(playerTbl[i], &pos);
            pos.x += 10.0f;
            mbPlayerPosSetV(playerTbl[i], &pos);
            if(time % 20 == 1) {
                omVibrate(playerTbl[i], 20, 4, 4);
            }
            if(pos.x >= lift->endPos.x) {
                fn_1_7A4C(playerTbl[i], linkMasu);
                playerTbl[i] = -1;
            }
        }
        for(i = 0; i < playerNum; i++) {
            if(playerTbl[i] != -1) {
                break;
            }
        }
        if(i >= playerNum && fn_1_8338() && !procF) {
            fn_1_6CFC(3);
            procF = TRUE;
        }
        modelP = &Hu3DData[lift->modelId];
        particle = modelP->hookData;
        data = particle->data;
        for(i = 0; i < lift->effNum; i++, data++) {
            data->pos = lift->pos[i];
            data->pos.x += lift->ofs;
            data->pos.y += 3.0f;
            if(data->pos.x > lift->end.x || data->pos.x < lift->start.x) {
                if(data->color.a > 20) {
                    data->color.a -= 20;
                } else {
                    data->color.a = 0;
                }
            } else if(data->pos.x <= lift->end.x && data->pos.x >= lift->start.x) {
                if(data->color.a < 235) {
                    data->color.a += 20;
                } else {
                    data->color.a = 255;
                }
            }
        }
        fn_1_7548(0);
        HuPrcVSleep();
    }
    mbObjMotionSpeedSet(lift->objId, 0.0f);
    if(seNo != -1) {
        mbAudFXStop(seNo);
    }
    while(!fn_1_8338()) {
        HuPrcVSleep();
    }
    if(!procF) {
        fn_1_6CFC(3);
        procF = TRUE;
    }
    fn_1_71B4(0);
    fn_1_7280(0);
    lbl_1_bss_4->unk1 ^= 1;
    lift->ofs = 0.0f;
    modelP = &Hu3DData[lift->modelId];
    particle = modelP->hookData;
    data = particle->data;
    for(i = 0; i < lift->effNum; i++, data++) {
        data->pos = lift->pos[i];
        data->pos.y += 3.0f;
        if(i <= lift->masuNum) {
            data->color.a = 255;
        } else {
            data->color.a = 0;
        }
    }
    fn_1_7548(0);
    mbMasuNextDispSet(TRUE);
    lbl_1_bss_18[0] = NULL;
    HuPrcEnd();
}

void fn_1_544C(void)
{
    HuVecF pos;
    int playerTbl[4];
    s16 linkTbl[MASU_LINK_MAX];
    W02_WORK *work = lbl_1_bss_8;
    W02_ROW *lift = &work->row[1];
    int seNo;
    BOOL doneF = FALSE;
    BOOL procF = FALSE;
    int playerNum;
    int linkMasu;
    int time;
    int i;
    W02_EFFECT *particle;
    HU3D_MODEL *modelP;
    W02_EFFDATA *data;

    fn_1_7814();
    playerNum = fn_1_786C(playerTbl, 0x80);
    mbMasuLinkParentGet(lift->masuId[0], linkTbl);
    linkMasu = linkTbl[0];
    mbMasuNextDispSet(FALSE);
    work->coinNum += mbRandMod(2) + 3;
    seNo = mbAudFXPlay(0x59D);
    mbObjMotionSpeedSet(lift->objId, 2.72f);
    time = 0;
    while(!doneF) {
        lift->ofs += 10.0f;
        if(lift->ofs >= lift->len) {
            doneF = TRUE;
        }
        time++;
        for(i = 0; i < playerNum; i++) {
            if(playerTbl[i] == -1) {
                continue;
            }
            mbPlayerPosGet(playerTbl[i], &pos);
            pos.z += 10.0f;
            mbPlayerPosSetV(playerTbl[i], &pos);
            if(time % 20 == 1) {
                omVibrate(playerTbl[i], 20, 4, 4);
            }
            if(pos.z >= lift->endPos.z) {
                fn_1_7A4C(playerTbl[i], linkMasu);
                playerTbl[i] = -1;
            }
        }
        for(i = 0; i < playerNum; i++) {
            if(playerTbl[i] != -1) {
                break;
            }
        }
        if(i >= playerNum && fn_1_8338() && !procF) {
            fn_1_6CFC(0);
            procF = TRUE;
        }
        modelP = &Hu3DData[lift->modelId];
        particle = modelP->hookData;
        data = particle->data;
        for(i = 0; i < lift->effNum; i++, data++) {
            data->pos = lift->pos[i];
            data->pos.z += lift->ofs;
            data->pos.y += 3.0f;
            if(data->pos.z > lift->end.z || data->pos.z < lift->start.z) {
                if(data->color.a > 20) {
                    data->color.a -= 20;
                } else {
                    data->color.a = 0;
                }
            } else if(data->pos.z <= lift->end.z && data->pos.z >= lift->start.z) {
                if(data->color.a < 235) {
                    data->color.a += 20;
                } else {
                    data->color.a = 255;
                }
            }
        }
        fn_1_7548(1);
        HuPrcVSleep();
    }
    mbObjMotionSpeedSet(lift->objId, 0.0f);
    if(seNo != -1) {
        mbAudFXStop(seNo);
    }
    while(!fn_1_8338()) {
        HuPrcVSleep();
    }
    if(!procF) {
        fn_1_6CFC(0);
        procF = TRUE;
    }
    fn_1_71B4(1);
    fn_1_7280(1);
    lbl_1_bss_4->unk2 ^= 1;
    lift->ofs = 0.0f;
    modelP = &Hu3DData[lift->modelId];
    particle = modelP->hookData;
    data = particle->data;
    for(i = 0; i < lift->effNum; i++, data++) {
        data->pos = lift->pos[i];
        data->pos.y += 3.0f;
        if(i <= lift->masuNum) {
            data->color.a = 255;
        } else {
            data->color.a = 0;
        }
    }
    fn_1_7548(1);
    mbMasuNextDispSet(TRUE);
    lbl_1_bss_18[1] = NULL;
    HuPrcEnd();
}

void fn_1_58E8(void)
{
    HuVecF pos;
    int playerTbl[4];
    W02_WORK *work = lbl_1_bss_8;
    W02_ROW *lift = &work->row[2];
    int seNo;
    BOOL doneF = FALSE;
    BOOL procF = FALSE;
    int playerNum;
    int linkMasu;
    int time;
    int i;
    W02_EFFECT *particle;
    HU3D_MODEL *modelP;
    W02_EFFDATA *data;

    fn_1_7814();
    playerNum = fn_1_786C(playerTbl, 0x200);
    linkMasu = mbMasuMAttrFindLink(lift->masuId[0], 0x400);
    mbMasuNextDispSet(FALSE);
    seNo = mbAudFXPlay(0x59D);
    mbObjMotionSpeedSet(lift->objId, 2.72f);
    time = 0;
    while(!doneF) {
        lift->ofs += 10.0f;
        if(lift->ofs >= lift->len) {
            doneF = TRUE;
        }
        time++;
        for(i = 0; i < playerNum; i++) {
            if(playerTbl[i] == -1) {
                continue;
            }
            mbPlayerPosGet(playerTbl[i], &pos);
            pos.x -= 10.0f;
            mbPlayerPosSetV(playerTbl[i], &pos);
            if(time % 20 == 1) {
                omVibrate(playerTbl[i], 20, 4, 4);
            }
            if(pos.x <= lift->endPos.x) {
                fn_1_7A4C(playerTbl[i], linkMasu);
                playerTbl[i] = -1;
            }
        }
        for(i = 0; i < playerNum; i++) {
            if(playerTbl[i] != -1) {
                break;
            }
        }
        if(i >= playerNum && fn_1_8338() && !procF) {
            fn_1_6CFC(4);
            procF = TRUE;
        }
        modelP = &Hu3DData[lift->modelId];
        particle = modelP->hookData;
        data = particle->data;
        for(i = 0; i < lift->effNum; i++, data++) {
            data->pos = lift->pos[i];
            data->pos.x -= lift->ofs;
            data->pos.y += 3.0f;
            if(data->pos.x < lift->end.x || data->pos.x > lift->start.x) {
                if(data->color.a > 20) {
                    data->color.a -= 20;
                } else {
                    data->color.a = 0;
                }
            } else if(data->pos.x >= lift->end.x && data->pos.x <= lift->start.x) {
                if(data->color.a < 235) {
                    data->color.a += 20;
                } else {
                    data->color.a = 255;
                }
            }
        }
        fn_1_7548(2);
        HuPrcVSleep();
    }
    mbObjMotionSpeedSet(lift->objId, 0.0f);
    if(seNo != -1) {
        mbAudFXStop(seNo);
    }
    while(!fn_1_8338()) {
        HuPrcVSleep();
    }
    if(!procF) {
        fn_1_6CFC(4);
        procF = TRUE;
    }
    fn_1_71B4(2);
    fn_1_7280(2);
    lbl_1_bss_4->unk3 ^= 1;
    lift->ofs = 0.0f;
    modelP = &Hu3DData[lift->modelId];
    particle = modelP->hookData;
    data = particle->data;
    for(i = 0; i < lift->effNum; i++, data++) {
        data->pos = lift->pos[i];
        data->pos.y += 3.0f;
        if(i <= lift->masuNum) {
            data->color.a = 255;
        } else {
            data->color.a = 0;
        }
    }
    fn_1_7548(2);
    mbMasuNextDispSet(TRUE);
    lbl_1_bss_18[2] = NULL;
    HuPrcEnd();
}

void fn_1_5D6C(void)
{
    HuVecF pos;
    HuVecF vel;
    HuVecF basePos;
    int playerTbl[4];
    int playerTbl2[4];
    int coinNum[4];
    int coinId[4];
    int i;
    int playerNum;
    int time;
    int nextMasu;
    W02_WORK *work = lbl_1_bss_8;
    W02_ROW *lift = &work->row[3];
    int no;
    int playerNo;
    int seNo;
    BOOL doneF = FALSE;
    BOOL camF = FALSE;

    fn_1_7814();
    playerNum = fn_1_786C(playerTbl, 0x100);
    for(i = 0; i < playerNum; i++) {
        playerTbl2[i] = playerTbl[i];
    }
    for(i = 0; i < playerNum; i++) {
        coinNum[i] = 0;
    }
    nextMasu = mbev_CapMasuLinkNextGet(lift->masuId[0], NULL);
    mbev_PlayerColMasuSet(GwSystem.turnPlayerNo, nextMasu, FALSE);
    mbMasuNextDispSet(FALSE);
    fn_1_838C();
    seNo = mbAudFXPlay(0x59D);
    mbObjMotionSpeedSet(lift->objId, 4.1f);
    time = 0;
    while(!doneF) {
        lift->ofs += 15.000001f;
        if(lift->ofs >= lift->len) {
            doneF = TRUE;
        }
        time++;
        for(i = 0; i < playerNum; i++) {
            if(playerTbl[i] == -1) {
                continue;
            }
            mbPlayerPosGet(playerTbl[i], &pos);
            pos.z += 15.000001f;
            mbPlayerPosSetV(playerTbl[i], &pos);
            basePos = pos;
            if(time % 20 == 1) {
                omVibrate(playerTbl[i], 20, 4, 4);
            }
            if(pos.z >= lift->endPos.z) {
                fn_1_7A4C(playerTbl[i], nextMasu);
                playerTbl[i] = -1;
                if(!camF) {
                    pos.x = pos.z = 0.0f;
                    pos.y = 100.0f;
                    mbCameraMoveMasu(nextMasu, NULL, &pos, 1600.0f, -1.0f, 30);
                    camF = TRUE;
                }
            }
        }
        HuPrcVSleep();
    }
    for(i = 0; i < playerNum; i++) {
        if(playerTbl[i] != -1) {
            fn_1_7A4C(playerTbl[i], nextMasu);
            playerTbl[i] = -1;
        }
    }
    while(!fn_1_8338()) {
        HuPrcVSleep();
    }
    for(i = 0; i < work->coinNum; i++) {
        no = mbRandMod(playerNum);
        playerNo = playerTbl2[no];
        coinNum[no]++;
        time = 60.0f * (0.2f + 0.1f * W02_RANDF());
        mbPlayerPosGet(playerNo, &pos);
        pos.x += 0.5f * (100.0f * (-0.5f + W02_RANDF()));
        pos.y = 50.0f + basePos.y;
        pos.z = lift->endPos.z - 15.000001f * time;
        vel.x = vel.y = 0.0f;
        vel.z = 15.000001f;
        fn_1_87D0(&pos, &vel, playerNo, time);
        HuPrcSleep(mbRandMod(3) + 3);
    }
    while(fn_1_874C()) {
        HuPrcVSleep();
    }
    mbAudFXPlay(0xF);
    mbObjMotionSpeedSet(lift->objId, 0.0f);
    if(seNo != -1) {
        mbAudFXStop(seNo);
    }
    for(i = 0; i < playerNum; i++) {
        mbPlayerPosGet(playerTbl2[i], &pos);
        pos.y += 250.0f;
        coinId[i] = mbCoinDispCapsuleCreate(&pos, coinNum[i]);
    }
    do {
        for(i = 0; i < playerNum; i++) {
            if(coinId[i] != -1 && !mbCoinDispKillCheck(coinId[i])) {
                break;
            }
        }
        HuPrcVSleep();
    } while(i < playerNum);
    lift->ofs = 0.0f;
    mbMasuNextDispSet(TRUE);
    fn_1_8738();
    lbl_1_bss_18[3] = NULL;
    HuPrcEnd();
}

void fn_1_6378(void)
{
    HuVecF pos;
    HuVecF vel;
    HuVecF startPos;
    HuVecF endPos;
    HuVecF effPos;
    HuVecF effVel;
    int playerTbl[4];
    GXColor color;
    int i;
    int playerNum;
    W02_WORK *work = lbl_1_bss_8;
    W02_ROW *lift = &work->row[4];
    int j;
    int time;
    int linkMasu;
    int seNo;
    BOOL doneF = FALSE;
    BOOL procF = FALSE;
    BOOL effF = FALSE;
    float t;

    fn_1_7814();
    playerNum = fn_1_786C(playerTbl, 0x400);
    linkMasu = mbMasuMAttrFindLink(lift->masuId[0], 0x100);
    mbMasuPosGet(lift->masuId[1], &startPos);
    mbMasuPosGet(lift->masuId[0], &endPos);
    PSVECSubtract(&endPos, &startPos, &vel);
    PSVECScale(&vel, &vel, 1.0f / (lift->len / 20.0f));
    mbMasuNextDispSet(FALSE);
    work->coinNum += mbRandMod(5) + 8;
    mbObjMotionTimeSet(lift->objId, 0.0f);
    mbObjMotionSpeedSet(lift->objId, 0.2f);
    seNo = mbAudFXPlay(0x59E);
    time = 0;
    while(!doneF) {
        lift->ofs += 20.0f;
        if(lift->ofs >= lift->len) {
            doneF = TRUE;
        }
        time++;
        for(i = 0; i < playerNum; i++) {
            if(playerTbl[i] == -1) {
                continue;
            }
            mbPlayerPosGet(playerTbl[i], &pos);
            PSVECAdd(&pos, &vel, &pos);
            mbPlayerPosSetV(playerTbl[i], &pos);
            if(time % 20 == 1) {
                omVibrate(playerTbl[i], 20, 4, 4);
            }
            if(pos.z >= lift->endPos.z) {
                mbPlayerDispSet(playerTbl[i], TRUE);
                fn_1_7A4C(playerTbl[i], linkMasu);
                playerTbl[i] = -1;
            }
        }
        for(i = 0; i < playerNum; i++) {
            if(playerTbl[i] != -1) {
                break;
            }
        }
        if(i >= playerNum && fn_1_8338() && !procF) {
            fn_1_6CFC(3);
            procF = TRUE;
        }
        HuPrcVSleep();
    }
    if(seNo != -1) {
        mbAudFXStop(seNo);
    }
    for(i = 0; i < playerNum; i++) {
        if(playerTbl[i] == -1) {
            continue;
        }
        mbPlayerDispSet(playerTbl[i], TRUE);
        fn_1_7A4C(playerTbl[i], linkMasu);
        mbPlayerPosGet(playerTbl[i], &pos);
        playerTbl[i] = -1;
        for(j = 0; j < 32; j++) {
            effPos.x = pos.x + 100.0f * (0.5f * (-0.5f + W02_RANDF()));
            effPos.y = pos.y + 100.0f * (0.5f * (-0.5f + W02_RANDF()));
            effPos.z = pos.z + 100.0f * (0.5f * (-0.5f + W02_RANDF()));
            effVel.x = 100.0f * (0.1f * (-0.5f + W02_RANDF()));
            effVel.y = 100.0f * (0.1f * -W02_RANDF());
            effVel.z = 100.0f * (0.1f * (-0.5f + W02_RANDF()));
            t = W02_RANDF();
            color.r = 192.0f + 32.0f * t;
            color.g = 192.0f + 32.0f * t;
            color.b = 192.0f + 32.0f * t;
            color.a = 127.0f + 63.0f * W02_RANDF();
            fn_1_176E4(effPos, effVel, 100.0f * (1.0f + 0.5f * W02_RANDF()), 0.5f * (-0.5f + W02_RANDF()), 0.33f + 0.66f * W02_RANDF(), color);
            effF = TRUE;
        }
    }
    while(!fn_1_8338()) {
        HuPrcVSleep();
    }
    if(!procF) {
        fn_1_6CFC(3);
        procF = TRUE;
    }
    lift->ofs = 0.0f;
    mbMasuNextDispSet(TRUE);
    lbl_1_bss_18[4] = NULL;
    HuPrcEnd();
}

void fn_1_6CA0(void)
{
    W02_WORK *work = lbl_1_bss_8;
    int i;

    for(i = 0; i < 5; i++) {
        lbl_1_bss_18[i] = NULL;
    }
    work->coinNum = 0;
}

void fn_1_6CFC(int no)
{
    lbl_1_bss_18[no] = HuPrcChildCreate(lbl_1_data_874[no], 0x2004, 0x6000, 0, mbMainProc);
}
/* @@PART3@@ */
/* Part 3's .data (after part 2's lbl_1_data_874; lbl_1_data_7F4 sits before it, in HEAD) */
HuVecF lbl_1_data_888[5] = {
    { -300.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, -300.0f },
    { 300.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f }
};
HuVecF lbl_1_data_8C4[5] = {
    { 150.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 100.0f },
    { -100.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 100.0f },
    { 0.0f, 0.0f, 100.0f }
};
HuVecF lbl_1_data_900[4] = {
    { -0.5f, 0.0f, -0.5f },
    { 0.5f, 0.0f, -0.5f },
    { 0.5f, 0.0f, 0.5f },
    { -0.5f, 0.0f, 0.5f }
};
HuVecF lbl_1_data_930[4] = {
    { -0.5f, 0.0f, -0.5f },
    { 0.5f, 0.0f, -0.5f },
    { 0.5f, 0.0f, 0.5f },
    { -0.5f, 0.0f, 0.5f }
};
HuVec2f lbl_1_data_960[16] = {
    { 0.0f, 0.0f }, { 1.0f, 0.0f }, { 1.0f, 1.0f }, { 0.0f, 1.0f }
};
HuVecF lbl_1_data_9E0[9] = {
    { 0.0f, 0.0f, 0.0f },
    { -80.0f, 0.0f, -80.0f },
    { 80.0f, 0.0f, -80.0f },
    { -80.0f, 0.0f, 80.0f },
    { 80.0f, 0.0f, 80.0f },
    { -100.0f, 0.0f, 0.0f },
    { 100.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, -100.0f },
    { 0.0f, 0.0f, 100.0f }
};
float lbl_1_data_A4C[14] = { 1.0f, 1.1f, 1.3f, 1.0f, 0.8f, 1.2f, 1.2f, 1.2f, 1.3f, 0.9f, 1.3f, 0.9f, 0.9f, 0.9f };
s32 lbl_1_data_A84[3] = { 2, 0, 1 };
s32 lbl_1_data_A90[3] = { 0, 2, 1 };

/* fn_1_8C9C passes its object ids through these (their s16 parameter takes a slot of its own) */
static inline void W02ObjAttrSet(MBOBJID objId, u32 attr)
{
    mbObjAttrSet(objId, attr);
}

static inline void W02ObjAttrReset(MBOBJID objId, u32 attr)
{
    mbObjAttrReset(objId, attr);
}

void fn_1_6D68(void)
{
    int i;

    do {
        for(i = 0; i < 5; i++) {
            if(lbl_1_bss_18[i] != NULL) {
                break;
            }
        }
        HuPrcVSleep();
    } while(i < 5);
}

BOOL fn_1_6DCC(void)
{
    int i;

    for(i = 0; i < 5; i++) {
        if(lbl_1_bss_18[i] != NULL) {
            break;
        }
    }
    if(i < 5) {
        return FALSE;
    }
    return TRUE;
}

void fn_1_6E28(int no, int *masuTbl, BOOL effF)
{
    W02_WORK *work;
    W02_ROW *lift;
    float len;
    int i;
    int j;
    W02_EFFECT *eff;
    HU3D_MODEL *modelP;
    W02_EFFDATA *data;
    HuVecF dir;
    HuVecF pos;

    work = lbl_1_bss_8;
    lift = &work->row[no];
    PSVECSubtract(&lift->start, &lift->end, &dir);
    len = PSVECMag(&dir);
    if(len) {
        PSVECNormalize(&dir, &dir);
    }
    len /= lift->masuNum - 1;
    for(i = 0; i < lift->effNum; i++) {
        PSVECScale(&dir, &pos, len * i);
        PSVECAdd(&lift->end, &pos, &pos);
        lift->pos[i] = pos;
        lift->masuId[i] = -1;
        for(j = 0; j < lift->masuNum && lift->masuId[i] == -1; j++) {
            mbMasuPosGet(masuTbl[j], &pos);
            PSVECSubtract(&pos, &lift->pos[i], &pos);
            if(PSVECMag(&pos) < 50.0f) {
                lift->masuId[i] = masuTbl[j];
            }
        }
    }
    lift->len = len * lift->masuNum;
    lift->ofs = 0.0f;
    PSVECAdd(&lift->start, &lbl_1_data_888[no], &lift->start);
    PSVECAdd(&lift->end, &lbl_1_data_8C4[no], &lift->endPos);
    if(effF == FALSE) {
        lift->modelId = -1;
    } else {
        lift->modelId = fn_1_15E30(HuSprAnimDataRead(DATANUM(DATA_bmasu, 0)), lift->effNum);
        fn_1_16E44(lift->modelId, lbl_1_data_900, lbl_1_data_7F4);
        modelP = &Hu3DData[lift->modelId];
        eff = modelP->hookData;
        eff->dispAttr |= 0xC;
        data = eff->data;
        for(i = 0; i < lift->effNum; i++, data++) {
            data->no = 3;
            data->scale = 200.0f;
            data->rot.z = 0.0f;
            data->pos = lift->pos[i];
            data->pos.y += 3.0f;
            if(i < lift->masuNum + 1) {
                data->color.a = 255;
            } else {
                data->color.a = 0;
            }
        }
    }
}

void fn_1_71B4(int no)
{
    W02_WORK *work;
    W02_ROW *lift;
    int i;

    work = lbl_1_bss_8;
    lift = &work->row[no];
    for(i = 0; i < lift->masuNum; i++) {
        switch(mbMasuTypeGet(lift->masuId[i])) {
            case 1:
                mbMasuTypeSet(lift->masuId[i], 2);
                break;

            case 2:
                mbMasuTypeSet(lift->masuId[i], 1);
                break;
        }
    }
}

void fn_1_7280(int no)
{
    W02_WORK *work;
    W02_ROW *lift;
    W02_EFFECT *eff;
    HU3D_MODEL *modelP;
    W02_EFFDATA *data;
    int i;

    work = lbl_1_bss_8;
    lift = &work->row[no];
    modelP = &Hu3DData[lift->modelId];
    eff = modelP->hookData;
    data = eff->data;
    for(i = 0; i < lift->effNum; i++, data++) {
        if(i < lift->masuNum) {
            lift->type[i] = mbMasuTypeGet(lift->masuId[i]);
        } else {
            switch(lift->type[i % lift->masuNum]) {
                case 1:
                    lift->type[i] = 2;
                    break;

                case 2:
                    lift->type[i] = 1;
                    break;

                default:
                    lift->type[i] = lift->type[i % lift->masuNum];
                    break;
            }
        }
        switch(lift->type[i]) {
            case 1:
                data->no = 0;
                break;

            case 2:
                data->no = 1;
                break;

            case 3:
                data->no = 2;
                break;

            default:
                data->no = 3;
                break;
        }
    }
}

void fn_1_7418(OMOBJ *obj)
{
    W02_WORK *work;
    W02_ROW *lift;
    W02_EFFECT *eff;
    HU3D_MODEL *modelP;
    W02_EFFDATA *data;
    int i;

    work = lbl_1_bss_8;
    if(mbExitCheck()) {
        omDelObjEx(mbObjMan, obj);
        return;
    }
    lift = &work->row[obj->work[0]];
    if(fn_1_6DCC()) {
        modelP = &Hu3DData[lift->modelId];
        eff = modelP->hookData;
        data = eff->data;
        for(i = 0; i < lift->masuNum; i++, data++) {
            if(mbCapMasuDispTypeGet(lift->masuId[i]) == 1) {
                data->color.a = 0;
            } else {
                data->color.a = 255;
            }
        }
    }
}

void fn_1_7548(int no)
{
    W02_WORK *work;
    W02_ROW *lift;
    W02_EFFECT *eff;
    HU3D_MODEL *modelP;
    W02_EFFDATA *data;
    int i;
    Mtx mtx;

    work = lbl_1_bss_8;
    lift = &work->row[no];
    PSMTXIdentity(mtx);
    modelP = &Hu3DData[lift->modelId];
    eff = modelP->hookData;
    data = eff->data;
    for(i = 0; i < lift->masuNum; i++, data++) {
        mtx[0][3] = data->pos.x;
        mtx[1][3] = data->pos.y;
        mtx[2][3] = data->pos.z;
        mbMasuMtxSet(lift->masuId[i], mtx);
        if(data->color.a < 255) {
            mbMasuCapsuleSet(lift->masuId[i], -1);
        }
    }
}

void fn_1_762C(void)
{
    W02_WORK *work;
    int i;
    W02_EFFECT *eff;
    HU3D_MODEL *modelP;

    work = lbl_1_bss_8;
    for(i = 0; i < 4; i++) {
        work->effModelId[i] = fn_1_15E30(HuSprAnimDataRead(DATANUM(DATA_bmasu, 0)), 16);
        fn_1_16E44(work->effModelId[i], lbl_1_data_930, lbl_1_data_960);
        Hu3DModelLayerSet(work->effModelId[i], 2);
        modelP = &Hu3DData[work->effModelId[i]];
        eff = modelP->hookData;
        eff->dispAttr |= 0xC;
    }
    omAddObjEx(mbObjMan, 32768, 0, 0, -1, fn_1_774C);
}

void fn_1_774C(OMOBJ *obj)
{
    W02_WORK *work;
    W02_EFFECT *eff;
    W02_EFFDATA *data;
    int i;
    int j;
    HU3D_MODEL *modelP;

    work = lbl_1_bss_8;
    if(mbExitCheck()) {
        omDelObjEx(mbObjMan, obj);
        return;
    }
    for(i = 0; i < 4; i++) {
        modelP = &Hu3DData[work->effModelId[i]];
        eff = modelP->hookData;
        data = eff->data;
        for(j = 0; j < eff->num; j++, data++) {
            data->scale = 0.0f;
        }
    }
}

void fn_1_7814(void)
{
    int i;

    for(i = 0; i < 4; i++) {
        lbl_1_bss_4C[i] = NULL;
        lbl_1_bss_3C[i] = -1;
    }
}

int fn_1_786C(int *playerTbl, u32 mAttr)
{
    int num;
    int i;
    HU3D_MODEL *modelP;

    for(i = 0, num = 0; i < 4; i++) {
        if(mbMasuMAttrGet(GwPlayer[i].masuId) & mAttr) {
            mbPlayerColSnapPlayerSet(i, FALSE);
            playerTbl[num] = i;
            num++;
            if(mbPlayerMotionGet(i) != 6) {
                if(i != GwSystem.turnPlayerNo || (mbMasuMAttrGet(GwPlayer[i].masuId) & 0x40)) {
                    lbl_1_bss_3C[i] = mbPlayerMotionCreate(i, DATANUM(DATA_mariomot, 0x22));
                    mbPlayerMotionShiftSet(i, lbl_1_bss_3C[i], 0.0f, 8.0f, 0x40000001);
                } else {
                    lbl_1_bss_3C[i] = mbPlayerMotionCreate(i, DATANUM(DATA_mariomot, 0x12));
                    mbPlayerMotionShiftSet(i, lbl_1_bss_3C[i], 0.0f, 8.0f, 0);
                }
                modelP = &Hu3DData[mbObjModelIDGet(mbPlayerObjIDGet(i))];
                modelP->motShiftWork.speed = 2.0f;
            }
        }
    }
    return num;
}

void fn_1_7A4C(int playerNo, int masuId)
{
    OMOBJ *obj;
    W02_JUMP *jump;
    int i;
    int j;
    float len;
    HuVecF pos;
    HuVecF dir;

    obj = lbl_1_bss_4C[playerNo] = omAddObjEx(mbObjMan, 32768, 0, 0, -1, fn_1_7FD4);
    jump = HuMemDirectMallocNum(HEAP_HEAP, sizeof(W02_JUMP), HU_MEMNUM_OVL);
    obj->data = jump;
    memset(jump, 0, sizeof(W02_JUMP));
    jump->playerNo = playerNo;
    jump->masuId = masuId;
    jump->time = 0;
    jump->maxTime = 0;
    jump->height = 150.0f;
    if(mbMasuMAttrGet(GwPlayer[playerNo].masuId) & 0x400) {
        jump->height = 0.0f;
    } else if(mbMasuMAttrGet(GwPlayer[playerNo].masuId) & 0x200) {
        jump->height *= 2.0f;
    }
    mbPlayerPosGet(playerNo, &jump->start);
    mbMasuPosGet(masuId, &jump->end);
    lbl_1_bss_2C[playerNo] = -1;
    for(i = 0; i < 9; i++) {
        for(j = 0; j < 4; j++) {
            if(j != playerNo && (s16)GwPlayer[j].masuId == GwPlayer[playerNo].masuId && i == lbl_1_bss_2C[j]) {
                break;
            }
        }
        if(j < 4) {
            continue;
        }
        for(j = 0; j < 4; j++) {
            if(j != playerNo && masuId == GwPlayer[j].masuId) {
                mbPlayerPosGet(j, &pos);
                PSVECAdd(&jump->end, &lbl_1_data_9E0[i], &dir);
                PSVECSubtract(&pos, &dir, &dir);
                if(PSVECMag(&dir) < 75.0f) {
                    break;
                }
            }
        }
        if(j >= 4) {
            break;
        }
    }
    if(!(mbMasuMAttrGet(GwPlayer[playerNo].masuId) & 0x200)) {
        lbl_1_bss_2C[playerNo] = i;
        PSVECAdd(&jump->end, &lbl_1_data_9E0[i], &jump->end);
    }
    if(fabs(jump->start.y - jump->end.y) < 100.0 || (mbMasuMAttrGet(GwPlayer[playerNo].masuId) & 0x400) || (mbMasuMAttrGet(GwPlayer[playerNo].masuId) & 0x200)) {
        jump->noSpinF = TRUE;
    } else {
        jump->noSpinF = FALSE;
    }
    PSVECSubtract(&jump->start, &jump->end, &dir);
    len = PSVECMag(&dir);
    if(len > 0.0f) {
        jump->maxTime = len / 20.0f;
    }
    if(jump->maxTime < 24.0f) {
        jump->maxTime = 24;
    }
    jump->maxTime = jump->maxTime + 6.0f * lbl_1_data_A4C[GwPlayer[playerNo].charNo];
    if(mbMasuMAttrGet(masuId) & 0x400) {
        CharMotionUpdateSet(GwPlayer[playerNo].charNo, DATANUM(DATA_mariomot, 0x16), FALSE);
    } else {
        CharMotionUpdateSet(GwPlayer[playerNo].charNo, DATANUM(DATA_mariomot, 0x16), TRUE);
    }
    mbPlayerMotionShiftSet(playerNo, 6, 0.0f, 8.0f, 0x40000001);
    PSVECSubtract(&jump->end, &jump->start, &dir);
    jump->rotY = HuAtan(dir.x, dir.z);
}

void fn_1_7FD4(OMOBJ *obj)
{
    W02_JUMP *jump;
    float t;
    float len;
    HuVecF pos;
    HuVecF rot;
    HuVecF dir;

    jump = obj->data;
    if(mbExitCheck() || lbl_1_bss_4C[jump->playerNo] == NULL) {
        omDelObjEx(mbObjMan, obj);
        return;
    }
    t = (float)(++jump->time) / jump->maxTime;
    PSVECSubtract(&jump->end, &jump->start, &dir);
    len = PSVECMag(&dir);
    if(len > 0.0f) {
        PSVECNormalize(&dir, &dir);
    }
    PSVECScale(&dir, &dir, len * t);
    PSVECAdd(&jump->start, &dir, &pos);
    pos.y += jump->height * HuSin(180.0f * t);
    mbPlayerPosSetV(jump->playerNo, &pos);
    mbPlayerRotGet(jump->playerNo, &rot);
    if(jump->noSpinF == FALSE) {
        rot.x = 360.0f * t * t;
    } else {
        rot.x = 0.0f;
    }
    if(jump->noSpinF == FALSE) {
        rot.y = mbev_CapAngleLerp(jump->rotY, rot.y, 5.0f);
    } else {
        rot.y = mbev_CapAngleLerp(jump->rotY, rot.y, 1.0f);
    }
    rot.z = 0.0f;
    mbPlayerRotSetV(jump->playerNo, &rot);
    if(t >= 1.0f) {
        GwPlayer[jump->playerNo].masuId = jump->masuId;
        mbPlayerColSnapPlayerSet(jump->playerNo, TRUE);
        if(mbMasuMAttrGet(jump->masuId) & 0x400) {
            mbPlayerDispSet(jump->playerNo, FALSE);
        }
        if(lbl_1_bss_3C[jump->playerNo] != -1) {
            mbPlayerMotionKill(jump->playerNo, lbl_1_bss_3C[jump->playerNo]);
        }
        lbl_1_bss_3C[jump->playerNo] = -1;
        lbl_1_bss_2C[jump->playerNo] = -1;
        lbl_1_bss_4C[jump->playerNo] = NULL;
        omDelObjEx(mbObjMan, obj);
    }
}

BOOL fn_1_8338(void)
{
    int i;

    for(i = 0; i < 4; i++) {
        if(lbl_1_bss_4C[i] != NULL) {
            return FALSE;
        }
    }
    return TRUE;
}

void fn_1_838C(void)
{
    W02_COIN *coin;
    int i;
    OMOBJ *obj;

    obj = omAddObjEx(mbObjMan, 32768, 0, 0, -1, fn_1_8440);
    lbl_1_bss_10 = obj;
    coin = obj->data = HuMemDirectMallocNum(HEAP_HEAP, 64 * sizeof(W02_COIN), HU_MEMNUM_OVL);
    memset(coin, 0, 64 * sizeof(W02_COIN));
    for(i = 0; i < 64; i++, coin++) {
        coin->coinId = -1;
    }
}

void fn_1_8440(OMOBJ *obj)
{
    W02_COIN *coin;
    int i;
    float t;
    HuVecF pos;

    coin = obj->data;
    if(mbExitCheck() || lbl_1_bss_10 == NULL) {
        for(i = 0; i < 64; i++, coin++) {
            if(coin->coinId != -1) {
                mbCoinObjNumDec(coin->coinId);
            }
        }
        omDelObjEx(mbObjMan, obj);
        return;
    }
    for(i = 0; i < 64; i++, coin++) {
        if(!coin->activeF) {
            continue;
        }
        coin->rot.y += coin->rotSpeed;
        switch(coin->mode) {
            case 0:
                PSVECAdd(&coin->pos, &coin->vel, &coin->pos);
                mbCoinObjPosSetV(coin->coinId, &coin->pos);
                mbCoinObjRotSetV(coin->coinId, &coin->rot);
                if(++coin->time >= coin->maxTime) {
                    coin->time = 0;
                    coin->maxTime = 21;
                    coin->mode++;
                    coin->start = coin->pos;
                    mbPlayerPosGet(coin->playerNo, &coin->end);
                    coin->end.y += 100.0f;
                }
                break;

            case 1:
                t = (float)(++coin->time) / coin->maxTime;
                mbev_CapVecChase(t, &coin->start, &coin->end, &coin->pos);
                coin->pos.y = coin->start.y + (coin->end.y - coin->start.y) * HuSin(90.0f * t);
                mbCoinObjPosSetV(coin->coinId, &coin->pos);
                mbCoinObjRotSetV(coin->coinId, &coin->rot);
                if(t >= 1.0f) {
                    pos = coin->pos;
                    mbCoinEffCreate(&pos);
                    mbPlayerCoinAdd(coin->playerNo, 1);
                    mbAudFXPlay(7);
                    coin->activeF = FALSE;
                    mbCoinObjNumDec(coin->coinId);
                    coin->coinId = -1;
                }
                break;
        }
    }
}

void fn_1_8738(void)
{
    lbl_1_bss_10 = NULL;
}

int fn_1_874C(void)
{
    W02_COIN *coin;
    int i;
    int num;

    if(lbl_1_bss_10 == NULL) {
        return 0;
    }
    coin = lbl_1_bss_10->data;
    for(i = 0, num = 0; i < 64; i++, coin++) {
        if(coin->activeF) {
            num++;
        }
    }
    return num;
}

void fn_1_87D0(HuVecF *pos, HuVecF *vel, int playerNo, int maxTime)
{
    W02_COIN *coin;
    int i;

    if(lbl_1_bss_10 == NULL) {
        return;
    }
    coin = lbl_1_bss_10->data;
    for(i = 0; i < 64; i++, coin++) {
        if(!coin->activeF) {
            break;
        }
    }
    if(i >= 64) {
        return;
    }
    coin->activeF = TRUE;
    coin->coinId = mbCoinCreate();
    coin->mode = 0;
    coin->time = 0;
    coin->maxTime = maxTime;
    coin->playerNo = playerNo;
    coin->rotSpeed = 10.0f * (-0.5f + W02_RANDF());
    coin->pos = *pos;
    coin->vel = *vel;
    coin->rot.x = coin->rot.z = 0.0f;
    coin->rot.y = 360.0f * (W02_RANDF());
    mbPlayerPosGet(playerNo, &coin->end);
    mbCoinObjPosSetV(coin->coinId, &coin->pos);
    mbCoinObjRotSetV(coin->coinId, &coin->rot);
}

void fn_1_89A8(void)
{
    W02_WORK *work;
    int objId;
    W02_ITEM11A0 *gate;
    int i;
    int j;
    int num;
    HuVecF pos;

    work = lbl_1_bss_8;
    gate = work->unk11A0;
    for(i = 1, num = 0; i < mbMasuNumGet(); i++) {
        if(mbMasuMAttrGet(i) & 0x2) {
            gate->unk0 = objId = mbObjCreate(W02DataNumGet(DATANUM(DATA_w02, 0x17)), NULL, TRUE);
            mbObjAttrSet(objId, 0x40000001);
            mbMasuPosGet(i, &pos);
            mbObjPosSetV(objId, &pos);
            gate->unk4 = i;
            for(j = 1; j < mbMasuNumGet(); j++) {
                if(i == mbMasuMAttrFindLink(j, 2)) {
                    break;
                }
            }
            gate->unk8 = j;
            num++;
            gate++;
        }
    }
    work->unk11C4 = num;
    work->unk11C8 = objId = mbObjCreate(W02DataNumGet(DATANUM(DATA_w02, 0x18)), NULL, FALSE);
    mbObjDispSet(objId, FALSE);
    work->unk11CC = objId = mbObjCreate(W02DataNumGet(DATANUM(DATA_w02, 0x19)), NULL, FALSE);
    mbObjDispSet(objId, FALSE);
    work->unk11D0 = objId = mbObjCreate(W02DataNumGet(DATANUM(DATA_w02, 0x1A)), NULL, FALSE);
    mbObjDispSet(objId, FALSE);
    work->unk11D4 = objId = mbObjCreate(W02DataNumGet(DATANUM(DATA_w02, 0x1B)), NULL, FALSE);
    mbObjDispSet(objId, FALSE);
    work->unk11D8 = objId = mbObjCreate(W02DataNumGet(DATANUM(DATA_w02, 0x1C)), NULL, FALSE);
    mbObjDispSet(objId, FALSE);
}

void fn_1_8C9C(int playerNo, int masuId)
{
    HuVecF startPos;
    HuVecF endPos;
    HuVecF pos;
    int motNo[2];
    W02_WORK *work;
    W02_ITEM11A0 *gate;
    int linkMasuId;
    int gateNo;
    int choice;
    int gateIdx;
    int exitMasuId;
    int step;
    int step2;
    int i;
    int seNo;
    int doneF;
    float t;
    float maxTime;

    work = lbl_1_bss_8;
    gate = work->unk11A0;
    linkMasuId = mbMasuMAttrFindLink(masuId, 2);
    gateNo = fn_1_A4B4(linkMasuId);
    gateIdx = lbl_1_data_A84[gateNo];
    exitMasuId = fn_1_A51C(gateIdx);
    mbPlayerRotateStart(playerNo, 180, 15);
    while(!mbPlayerRotateCheck(playerNo)) {
        HuPrcVSleep();
    }
    fn_1_AA04(lbl_1_data_A90[gateNo]);
    mbObjMotionShiftSet(work->unk11E8, 3, 0.0f, 8.0f, 0x40000001);
    do {
        if(GwPlayer[playerNo].charNo == 1 && lbl_1_bss_4->unk4 == 0) {
            mbAudFXPlay(1459);
            mbWinCreateChoice(1, 0x300001, 14, 0);
            lbl_1_bss_4->unk4 = 1;
        } else {
            mbAudFXPlay(1460);
            mbWinCreateChoice(1, 0x300000, 14, 0);
        }
        mbWinTopInsertMesSet(mbPlayerNameMesGet(playerNo), 0);
        if(GwPlayer[playerNo].comF) {
            if(GwPlayer[playerNo].comDif < 2) {
                step = mbMasuFind_TypeStepGet(masuId, 7);
                if(step > 10 && W02_RANDF() > 0.3f) {
                    mbComChoiceUpSet();
                } else {
                    mbComChoiceDownSet();
                }
            } else {
                gate = &work->unk11A0[gateIdx];
                step = mbMasuFind_TypeStepGet(masuId, 7);
                step2 = mbMasuFind_TypeStepGet(gate->unk8, 7);
                if(step > step2) {
                    mbComChoiceUpSet();
                } else {
                    mbComChoiceDownSet();
                }
            }
        }
        mbWinTopWait();
        choice = mbWinTopChoiceGet();
        if(choice == 2) {
            mbev_Scroll(playerNo, FALSE);
        }
    } while(choice == 2);
    if(choice == 1 || choice == -1) {
        mbAudFXPlay(1468);
        mbWinCreate(2, 0x300003, 14);
        mbWinTopWait();
        mbObjMotionShiftSet(work->unk11E8, 4, 0.0f, 8.0f, 0x40000001);
        fn_1_AC34(lbl_1_data_A90[gateNo]);
        mbPlayerRotateStart(playerNo, 0, 15);
        while(!mbPlayerRotateCheck(playerNo)) {
            HuPrcVSleep();
        }
        return;
    }
    mbAudFXPlay(1467);
    mbWinCreate(2, 0x300002, 14);
    mbWinTopWait();
    mbObjMotionShiftSet(work->unk11E8, 1, 0.0f, 8.0f, 0x40000001);
    mbPlayerPosGet(playerNo, &startPos);
    mbMasuPosGet(linkMasuId, &endPos);
    PSVECSubtract(&endPos, &startPos, &pos);
    mbPlayerRotateStart(playerNo, HuAtan(pos.x, pos.z), 15);
    while(!mbPlayerRotateCheck(playerNo)) {
        HuPrcVSleep();
    }
    mbPlayerPosGet(playerNo, &startPos);
    mbMasuPosGet(linkMasuId, &endPos);
    mbPlayerColSnapPlayerSet(playerNo, FALSE);
    mbPlayerMotionShiftSet(playerNo, 3, 0.0f, 8.0f, 0x40000001);
    for(i = 0; i <= 30.0f; i++) {
        t = i / 30.0f;
        pos.x = startPos.x + t * (endPos.x - startPos.x);
        pos.y = startPos.y + t * (endPos.y - startPos.y);
        pos.z = startPos.z + t * (endPos.z - startPos.z);
        mbPlayerPosSetV(playerNo, &pos);
        HuPrcVSleep();
    }
    mbPlayerMotionShiftSet(playerNo, 1, 0.0f, 8.0f, 0x40000001);
    mbPlayerRotateStart(playerNo, 0, 15);
    while(!mbPlayerRotateCheck(playerNo)) {
        HuPrcVSleep();
    }
    HuPrcSleep(2);
    motNo[0] = mbPlayerMotionCreate(playerNo, DATANUM(DATA_mario, 0x21));
    HuPrcSleep(2);
    motNo[1] = mbPlayerMotionCreate(playerNo, DATANUM(DATA_mariomot, 0x1A));
    HuPrcSleep(2);
    fn_1_AB78(lbl_1_data_A90[gateNo]);
    mbMasuPosGet(linkMasuId, &startPos);
    mbMasuPosGet(exitMasuId, &endPos);
    mbAudFXPlay(1445);
    mbObjPosSetV(work->unk11C8, &startPos);
    mbObjMotionTimeSet(work->unk11C8, 0.0f);
    W02ObjAttrSet(work->unk11C8, 0x40000001);
    mbObjLayerSet(work->unk11C8, 4);
    mbObjDispSet(work->unk11C8, TRUE);
    for(i = 1; i < 30.0f; i++) {
        t = i / 30.0f;
        mbObjScaleSet(work->unk11C8, 1.0f, t, 1.0f);
        HuPrcVSleep();
    }
    mbAudFXPlay(1446);
    omVibrate(playerNo, 20, 7, 3);
    mbObjPosSetV(work->unk11CC, &startPos);
    mbObjMotionTimeSet(work->unk11CC, 0.0f);
    W02ObjAttrSet(work->unk11CC, 0x40000001);
    mbObjLayerSet(work->unk11CC, 3);
    mbObjDispSet(work->unk11CC, TRUE);
    for(i = 1; i < 30.0f; i++) {
        t = i / 30.0f;
        mbObjScaleSet(work->unk11CC, 1.0f, t, 1.0f);
        HuPrcVSleep();
    }
    for(i = 0; i < 30.0f; i++) {
        t = 1.0f - i / 30.0f;
        mbPlayerScaleSet(playerNo, t, 1.0f, t);
        mbObjScaleSet(work->unk11CC, t, 1.0f, t);
        HuPrcVSleep();
    }
    mbObjDispSet(work->unk11CC, FALSE);
    mbPlayerDispSet(playerNo, FALSE);
    mbObjPosSetV(work->unk11D0, &startPos);
    mbObjMotionTimeSet(work->unk11D0, 0.0f);
    W02ObjAttrReset(work->unk11D0, 0x40000004);
    mbObjLayerSet(work->unk11D0, 5);
    mbObjMotionSpeedSet(work->unk11D0, 2.0f);
    mbObjDispSet(work->unk11D0, TRUE);
    fn_1_A554(playerNo);
    for(i = 0; i < 30.0f; i++) {
        t = i / 30.0f;
        pos.x = startPos.x;
        pos.y = startPos.y + 800.0f * t;
        pos.z = startPos.z;
        mbPlayerPosSetV(playerNo, &pos);
        HuPrcVSleep();
    }
    mbPlayerPosGet(playerNo, &pos);
    mbObjPosSetV(work->unk11D4, &pos);
    mbObjScaleSet(work->unk11D4, 2.0f, 2.0f, 2.0f);
    mbObjMotionTimeSet(work->unk11D4, 0.0f);
    W02ObjAttrSet(work->unk11D4, 0x40000001);
    mbObjLayerSet(work->unk11D4, 4);
    mbObjDispSet(work->unk11D4, TRUE);
    if(GwPlayer[playerNo].charNo != 5) {
        mbObjAlphaSet(work->unk11D4, 127);
    } else {
        mbObjAlphaSet(work->unk11D4, 96);
    }
    mbPlayerPosGet(playerNo, &pos);
    mbObjPosSetV(work->unk11D8, &pos);
    mbObjScaleSet(work->unk11D8, 2.0f, 2.0f, 2.0f);
    mbObjMotionTimeSet(work->unk11D8, 0.0f);
    W02ObjAttrSet(work->unk11D8, 0x40000001);
    mbObjLayerSet(work->unk11D8, 3);
    mbObjDispSet(work->unk11D8, TRUE);
    mbPlayerMotionSet(playerNo, motNo[0], 0x40000001);
    PSVECSubtract(&endPos, &startPos, &pos);
    mbPlayerRotSet(playerNo, 0.0f, HuAtan(pos.x, pos.z), 0.0f);
    mbPlayerDispSet(playerNo, TRUE);
    while(!mbObjMotionEndCheck(work->unk11D0)) {
        maxTime = mbObjMotionMaxTimeGet(work->unk11D0);
        t = mbObjMotionTimeGet(work->unk11D0) / maxTime;
        if(t <= 0.1f) {
            t = 0.1f;
        }
        mbPlayerScaleSet(playerNo, t, t, t);
        mbObjScaleSet(work->unk11D4, 2.0f * t, 2.0f * t, 2.0f * t);
        mbObjScaleSet(work->unk11D8, 2.0f * t, 2.0f * t, 2.0f * t);
        HuPrcVSleep();
    }
    mbObjDispSet(work->unk11D0, FALSE);
    mbPlayerScaleSet(playerNo, 1.0f, 1.0f, 1.0f);
    mbObjScaleSet(work->unk11D4, 2.0f, 2.0f, 2.0f);
    mbObjScaleSet(work->unk11D8, 2.0f, 2.0f, 2.0f);
    mbPlayerMotionShiftSet(playerNo, motNo[1], 0.0f, 8.0f, 0x40000001);
    mbPlayerMotionSpeedSet(playerNo, 2.0f);
    seNo = mbAudFXPlay(1447);
    for(i = 0, doneF = FALSE; i < 180.0f; i++) {
        t = i / 180.0f;
        pos.x = startPos.x + t * (endPos.x - startPos.x);
        pos.y = 800.0f + (startPos.y + t * (endPos.y - startPos.y));
        pos.z = startPos.z + t * (endPos.z - startPos.z);
        mbPlayerPosSetV(playerNo, &pos);
        mbObjPosSetV(work->unk11D4, &pos);
        mbObjPosSetV(work->unk11D8, &pos);
        if(!doneF && t >= 0.5f) {
            mbObjPosSetV(work->unk11C8, &endPos);
            doneF = TRUE;
        }
        HuPrcVSleep();
    }
    if(seNo != -1) {
        mbAudFXStop(seNo);
    }
    mbObjPosSetV(work->unk11D0, &endPos);
    mbObjMotionTimeSet(work->unk11D0, mbObjMotionMaxTimeGet(work->unk11D0));
    mbObjLayerSet(work->unk11D0, 5);
    W02ObjAttrSet(work->unk11D0, 0x40000004);
    mbObjMotionSpeedSet(work->unk11D0, 2.0f);
    mbObjDispSet(work->unk11D0, TRUE);
    for(i = 0; i < 15.0; i++) {
        t = 1.0 - (float)i / 15.0;
        mbPlayerScaleSet(playerNo, t, t, t);
        mbObjScaleSet(work->unk11D4, 2.0f * t, 2.0f * t, 2.0f * t);
        mbObjScaleSet(work->unk11D8, 2.0f * t, 2.0f * t, 2.0f * t);
        HuPrcVSleep();
    }
    mbPlayerDispSet(playerNo, FALSE);
    mbObjDispSet(work->unk11D4, FALSE);
    mbObjDispSet(work->unk11D8, FALSE);
    mbPlayerMotionSet(playerNo, 1, 0x40000001);
    mbPlayerMotionKill(playerNo, motNo[0]);
    mbPlayerMotionKill(playerNo, motNo[1]);
    mbPlayerRotSet(playerNo, 0.0f, 0.0f, 0.0f);
    for(i = 0; i < 30.0f; i++) {
        t = i / 30.0f;
        pos.x = endPos.x;
        pos.y = endPos.y + 800.0f * (1.0f - t);
        pos.z = endPos.z;
        mbPlayerPosSetV(playerNo, &pos);
        HuPrcVSleep();
    }
    mbCameraMoveWait();
    mbObjDispSet(work->unk11D0, FALSE);
    mbPlayerDispSet(playerNo, TRUE);
    fn_1_A7BC(playerNo);
    mbAudFXPlay(1446);
    omVibrate(playerNo, 20, 7, 3);
    mbObjPosSetV(work->unk11CC, &endPos);
    mbObjMotionTimeSet(work->unk11CC, 0.0f);
    W02ObjAttrSet(work->unk11CC, 0x40000001);
    mbObjLayerSet(work->unk11CC, 3);
    mbObjDispSet(work->unk11CC, TRUE);
    for(i = 1; i < 30.0f; i++) {
        t = i / 30.0f;
        mbPlayerScaleSet(playerNo, t, 1.0f, t);
        mbObjScaleSet(work->unk11CC, t, 1.0f, t);
        HuPrcVSleep();
    }
    for(i = 0; i < 30.0f; i++) {
        t = 1.0f - i / 30.0f;
        mbObjScaleSet(work->unk11CC, 1.0f, t, 1.0f);
        HuPrcVSleep();
    }
    mbObjDispSet(work->unk11CC, FALSE);
    for(i = 0; i < 30.0f; i++) {
        t = 1.0f - i / 30.0f;
        mbObjScaleSet(work->unk11C8, 1.0f, t, 1.0f);
        HuPrcVSleep();
    }
    mbObjDispSet(work->unk11C8, FALSE);
    mbObjDispSet(work->unk11CC, FALSE);
    mbObjDispSet(work->unk11D0, FALSE);
    mbObjDispSet(work->unk11D4, FALSE);
    fn_1_ACF4(lbl_1_data_A90[gateNo]);
    gate = &work->unk11A0[gateIdx];
    mbMasuPosGet(exitMasuId, &startPos);
    mbMasuPosGet(gate->unk8, &endPos);
    GwPlayer[playerNo].masuIdNext = gate->unk8;
    PSVECSubtract(&endPos, &startPos, &pos);
    mbPlayerRotSet(playerNo, 0.0f, HuAtan(pos.x, pos.z), 0.0f);
    mbPlayerMotionShiftSet(playerNo, 3, 0.0f, 8.0f, 0x40000001);
    for(i = 0; i < 30.0f; i++) {
        t = i / 30.0f;
        pos.x = startPos.x + t * (endPos.x - startPos.x);
        pos.y = startPos.y + t * (endPos.y - startPos.y);
        pos.z = startPos.z + t * (endPos.z - startPos.z);
        mbPlayerPosSetV(playerNo, &pos);
        HuPrcVSleep();
    }
    mbPlayerMotionShiftSet(playerNo, 1, 0.0f, 8.0f, 0x40000001);
    mbPlayerRotateStart(playerNo, 0, 15);
    while(!mbPlayerRotateCheck(playerNo)) {
        HuPrcVSleep();
    }
    GwPlayer[playerNo].masuId = gate->unk8;
}

/* @@PART4@@ */
/* Part 4 needs (not in part 1's HEAD yet) */
#include "game/frand.h"
#include "game/board/coin.h"
#include "game/board/comchoice.h"
#include "game/board/capevent.h"


int fn_1_A4B4(int no)
{
    W02_WORK *work = lbl_1_bss_8;
    W02_ITEM11A0 *item;
    int i;
    for(item = work->unk11A0, i = 0; i < work->unk11C4; i++, item++) {
        if(item->unk4 == no) {
            return i;
        }
    }
    return -1;
}

int fn_1_A51C(int no)
{
    W02_WORK *work = lbl_1_bss_8;
    W02_ITEM11A0 *item = &work->unk11A0[no];
    return item->unk4;
}

void fn_1_A554(int playerNo)
{
    W02_WORK *work = lbl_1_bss_8;
    MBOBJID objId;
    HU3D_MODEL *modelP;
    HSF_DATA *hsf;
    HSF_MATERIAL *material;
    HSF_OBJECT *objP;
    HSF_OBJECT *obj;
    HSF_CONSTDATA *constData;
    s16 i;
    HSF_BUFFER *color;
    HSF_PALETTE *palette;
    objId = mbPlayerObjIDGet(playerNo);
    modelP = &Hu3DData[mbObjModelIDGet(objId)];
    hsf = modelP->hsf;
    material = hsf->material;
    color = hsf->color;
    palette = hsf->palette;
    work->unk11EC = playerNo;
    if(hsf->materialNum != 0) {
        work->unk11F0 = W02Malloc(hsf->materialNum*sizeof(HSF_MATERIAL));
        memcpy(work->unk11F0, hsf->material, hsf->materialNum*sizeof(HSF_MATERIAL));
    }
    if(hsf->paletteNum != 0) {
        work->unk11F4 = W02Malloc(hsf->paletteNum*sizeof(HSF_PALETTE));
        memcpy(work->unk11F4, hsf->palette, hsf->paletteNum*sizeof(HSF_PALETTE));
    }
    if(hsf->objectNum != 0) {
        work->unk11F8 = W02Malloc(hsf->objectNum*sizeof(u32));
        for(objP = hsf->object, i = 0; i < hsf->objectNum; objP++, i++) {
            obj = objP;
            if(obj->type == HSF_OBJ_MESH) {
                constData = obj->constData;
                work->unk11F8[i] = constData->attr;
            }
        }
    }
    if(GwPlayer[playerNo].charNo != 5) {
        mbObjAlphaSet(objId, 127);
    } else {
        mbObjAlphaSet(objId, 192);
    }
    mbPlayerAttrSet(playerNo, 0x800);
    for(i = 0; i < hsf->materialNum; i++, material++) {
        material->litColor[0] = 255;
        material->litColor[1] = 255;
        material->litColor[2] = 255;
        material->color[0] = 255;
        material->color[1] = 255;
        material->color[2] = 255;
        material->shadowColor[0] = 255;
        material->shadowColor[1] = 255;
        material->shadowColor[2] = 255;
        material->flags |= 0x10;
        material->flags &= ~0x1202;
    }
}

void fn_1_A7BC(int playerNo)
{
    W02_WORK *work = lbl_1_bss_8;
    MBOBJID objId;
    HU3D_MODEL *modelP;
    HSF_DATA *hsf;
    HSF_OBJECT *objP;
    s16 i;
    HSF_OBJECT *obj;
    HSF_CONSTDATA *constData;
    objId = mbPlayerObjIDGet(playerNo);
    modelP = &Hu3DData[mbObjModelIDGet(objId)];
    hsf = modelP->hsf;
    if(work->unk11EC == playerNo) {
        if(hsf->materialNum != 0) {
            memcpy(hsf->material, work->unk11F0, hsf->materialNum*sizeof(HSF_MATERIAL));
            W02Free(work->unk11F0);
        }
        if(hsf->paletteNum != 0) {
            memcpy(hsf->palette, work->unk11F4, hsf->paletteNum*sizeof(HSF_PALETTE));
            W02Free(work->unk11F4);
        }
        if(hsf->objectNum != 0) {
            for(objP = hsf->object, i = 0; i < hsf->objectNum; objP++, i++) {
                obj = objP;
                if(obj->type == HSF_OBJ_MESH) {
                    constData = obj->constData;
                    constData->attr = work->unk11F8[i];
                }
            }
            W02Free(work->unk11F8);
        }
        mbObjAttrSet(objId, 2);
        mbObjAttrReset(objId, 0x40800);
        work->unk11EC = -1;
    }
}

HuVecF lbl_1_data_A9C[3] = {
    { 1000.0f, 170.0f, -1600.0f },
    { -3300.0f, 720.0f, -3400.0f },
    { 2050.0f, 950.0f, -4550.0f }
};
HuVecF lbl_1_data_AC0[3] = {
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f }
};

void fn_1_A914(void)
{
    W02_WORK *work = lbl_1_bss_8;
    int i;
    s32 objId;
    for(i = 0; i < 3; i++) {
        objId = mbObjCreate(W02_DATANUM(29), NULL, TRUE);
        work->unk11DC[i] = objId;
        mbObjPosSetV(objId, &lbl_1_data_A9C[i]);
        mbObjRotSetV(objId, &lbl_1_data_AC0[i]);
        mbObjMotionSpeedSet(objId, 0.0f);
    }
    work->unk11E8 = -1;
}

void fn_1_AA04(int no)
{
    W02_WORK *work = lbl_1_bss_8;
    s32 objId = work->unk11DC[no];
    s32 statId;
    int motDataNum[16];
    statId = mbBGRead(DATA_capsulechar3);
    if(statId != -1) {
        mbBGReadWait(statId);
    }
    motDataNum[0] = DATANUM(DATA_capsulechar3, 1);
    motDataNum[1] = DATANUM(DATA_capsulechar3, 2);
    motDataNum[2] = DATANUM(DATA_capsulechar3, 4);
    motDataNum[3] = DATANUM(DATA_capsulechar3, 5);
    motDataNum[4] = -1;
    work->unk11E8 = mbObjCreate(DATA_capsulechar3, motDataNum, FALSE);
    mbObjMotionSet(work->unk11E8, 1, 0x40000001);
    mbObjLayerSet(work->unk11E8, 3);
    HuDataDirClose(DATA_capsulechar3);
    mbObjHookSet(objId, "oyhook", work->unk11E8);
    mbObjMotionTimeSet(objId, 0.0f);
    mbObjMotionSpeedSet(objId, 1.0f);
    mbAudFXPlay(0x5AD);
    do {
        HuPrcVSleep();
    } while(mbObjMotionTimeGet(objId) < 86.0f);
    mbAudFXPlay(0x5AE);
    mbObjMotionSpeedSet(objId, 0.0f);
}

void fn_1_AB78(int no)
{
    W02_WORK *work = lbl_1_bss_8;
    s32 objId = work->unk11DC[no];
    mbObjMotionSet(work->unk11E8, 2, 0);
    mbObjMotionSpeedSet(objId, 1.0f);
    do {
        HuPrcVSleep();
    } while(!mbObjMotionEndCheck(work->unk11E8));
    mbObjMotionShiftSet(work->unk11E8, 1, 0.0f, 8.0f, 0x40000001);
}

void fn_1_AC34(int no)
{
    W02_WORK *work = lbl_1_bss_8;
    s32 objId = work->unk11DC[no];
    mbObjMotionTimeSet(objId, 85.0f);
    mbObjMotionSpeedSet(objId, -2.0f);
    mbAudFXPlay(0x5AD);
    do {
        HuPrcVSleep();
    } while(mbObjMotionTimeGet(objId) > 0.0f);
    mbAudFXPlay(0x5AE);
    mbObjHookReset(objId);
    mbObjKill(work->unk11E8);
    work->unk11E8 = -1;
}

void fn_1_ACF4(int no)
{
    W02_WORK *work = lbl_1_bss_8;
    s32 objId = work->unk11DC[no];
    mbObjMotionTimeSet(objId, 0.0f);
    mbObjMotionSpeedSet(objId, 0.0f);
    mbObjHookReset(objId);
    mbObjKill(work->unk11E8);
    work->unk11E8 = -1;
}

void fn_1_AD84(void)
{
    W02_WORK *work = lbl_1_bss_8;
    s32 objId;
    int i;
    s32 masuId;
    s32 eyeId;
    s32 linkId;
    HuVecF linkPos;
    HuVecF pos;
    HuVecF dir;
    for(i = 1; i < mbMasuNumGet(); i++) {
        if(mbMasuMAttrGet(i) & 0x800) {
            break;
        }
    }
    masuId = mbMasuAttrFindLink(i, 0x2000);
    linkId = mbMasuAttrFindLink(masuId, 0x2000);
    mbMasuPosGet(masuId, &pos);
    mbMasuPosGet(linkId, &linkPos);
    PSVECSubtract(&pos, &linkPos, &dir);
    objId = mbObjCreate(W02_DATANUM(36), NULL, FALSE);
    work->unk11FC[0] = objId;
    mbObjPosSetV(objId, &linkPos);
    mbObjRotSet(objId, 0.0f, HuAtan(dir.x, dir.z), 0.0f);
    mbObjMotionSpeedSet(objId, 0.0f);
    objId = eyeId = mbObjCreate(W02_DATANUM(37), NULL, FALSE);
    work->unk11FC[1] = objId;
    mbObjPosSetV(objId, &linkPos);
    mbObjRotSet(objId, 0.0f, HuAtan(dir.x, dir.z), 0.0f);
    mbObjMotionSpeedSet(objId, 0.0f);
    objId = mbObjCreate(W02_DATANUM(38), NULL, FALSE);
    work->unk11FC[2] = objId;
    mbObjMotionSpeedSet(objId, 0.0f);
    mbObjHookSet(eyeId, "OYeyehook", objId);
    objId = mbObjCreate(W02_DATANUM(39), NULL, FALSE);
    work->unk11FC[3] = objId;
    mbObjMotionSpeedSet(objId, 0.0f);
    mbObjHookSet(eyeId, "OYhook", objId);
    objId = mbObjCreate(W02_DATANUM(41), NULL, FALSE);
    work->unk11FC[4] = objId;
    mbObjAttrSet(objId, 0x40000001);
    mbObjHookSet(work->unk11FC[3], "tosakahook", objId);
}

void fn_1_B11C(int playerNo)
{
    W02_WORK *work = lbl_1_bss_8;
    int capNum;
    int choice;
    capNum = mbPlayerCapsuleNumGet(playerNo);
    fn_1_B570(playerNo, 0, 0);
    if(capNum <= 0) {
        mbAudFXPlay(0x5BC);
        mbWinCreate(2, 0x300008, 14);
        mbWinTopWait();
        fn_1_B570(playerNo, 16, 0);
        return;
    }
    fn_1_B570(playerNo, 1, 0);
    do {
        mbAudFXPlay(0x5B3);
        mbWinCreateChoice(1, 0x300004, 14, 0);
        if(GwPlayer[playerNo].comF) {
            mbComChoiceLeftSet();
        }
        mbWinTopWait();
        choice = mbWinTopChoiceGet();
        if(choice == 2) {
            mbev_Scroll(playerNo, FALSE);
        }
    } while(choice == 2);
    if(choice == 1 || choice == -1) {
        mbAudFXPlay(0x5B5);
        mbObjMotionShiftSet(work->unk11E8, 3, 0.0f, 8.0f, 0x40000001);
        mbWinCreate(2, 0x300007, 14);
        mbWinTopWait();
        fn_1_B570(playerNo, 16, 0);
        return;
    }
    fn_1_B570(playerNo, 2, 0);
    fn_1_B570(playerNo, 3, capNum);
    mbAudFXPlay(0x5B4);
    mbObjMotionShiftSet(work->unk11E8, 3, 0.0f, 8.0f, 0x40000001);
    mbWinCreate(2, 0x300006, 14);
    mbWinTopWait();
    fn_1_B570(playerNo, 16, 0);
}

void fn_1_B334(int playerNo)
{
    W02_WORK *work = lbl_1_bss_8;
    int capNum;
    int i;
    int choice;
    int cost;
    capNum = mbPlayerCapsuleNumGet(playerNo);
    for(i = 0, cost = 0; i < capNum; i++) {
        cost += mbCapSellCostGet(mbPlayerCapsuleGet(playerNo, i), playerNo);
    }
    fn_1_B570(playerNo, 0, 0);
    if(capNum <= 0) {
        mbAudFXPlay(0x5BC);
        mbWinCreate(2, 0x30000D, 14);
        mbWinTopWait();
        fn_1_B570(playerNo, 16, 0);
        return;
    }
    fn_1_B570(playerNo, 1, 0);
    do {
        mbAudFXPlay(0x5B3);
        mbWinCreateChoice(1, 0x300009, 14, 0);
        if(GwPlayer[playerNo].comF) {
            mbComChoiceLeftSet();
        }
        mbWinTopWait();
        choice = mbWinTopChoiceGet();
        if(choice == 2) {
            mbev_Scroll(playerNo, FALSE);
        }
    } while(choice == 2);
    if(choice == 1 || choice == -1) {
        mbAudFXPlay(0x5B5);
        mbObjMotionShiftSet(work->unk11E8, 3, 0.0f, 8.0f, 0x40000001);
        mbWinCreate(2, 0x30000C, 14);
        mbWinTopWait();
        fn_1_B570(playerNo, 16, 0);
        return;
    }
    fn_1_B570(playerNo, 2, 0);
    fn_1_B570(playerNo, 4, cost);
    mbAudFXPlay(0x5B4);
    mbObjMotionShiftSet(work->unk11E8, 3, 0.0f, 8.0f, 0x40000001);
    mbWinCreate(2, 0x30000B, 14);
    mbWinTopWait();
    fn_1_B570(playerNo, 16, 0);
}

HuVecF lbl_1_data_B08 = { 0.0f, 500.0f, 0.0f };
HuVecF lbl_1_data_B14 = { 400.0f, 200.0f, 300.0f };
char *lbl_1_data_B34[2] = { "yearrhook", "yearlhook" };
float lbl_1_data_B3C[2] = { 210.0f, 30.0f };

void fn_1_B570(int playerNo, int mode, int arg)
{
    W02_WORK *work = lbl_1_bss_8;
    Mtx mtx;
    int caps[16];
    int motDataNum[16];
    HuVecF linkPos;
    HuVecF endPos;
    HuVecF dir;
    HuVecF midPos;
    HuVecF pos;
    HuVecF masuPos;
    HuVecF effPos;
    HuVecF effVel;
    int cnt[3];
    GXColor color;
    CAPSULE_LIST *list = NULL;
    s32 masuId;
    s32 linkId;
    s32 endId;
    int i;
    int j;
    s32 objId;
    int capObj;
    int capNum;
    int seNo;
    float t;
    masuId = GwPlayer[playerNo].masuId;
    linkId = mbMasuAttrFindLink(masuId, 0x2000);
    endId = mbMasuAttrFindLink(linkId, 0x2000);
    mbMasuPosGet(masuId, &masuPos);
    mbMasuPosGet(linkId, &linkPos);
    if(endId != -1) {
        mbMasuPosGet(endId, &endPos);
    } else {
        endPos.x = 200.0f+linkPos.x;
        endPos.y = linkPos.y;
        endPos.z = linkPos.z-100.0f;
    }
    PSVECSubtract(&endPos, &linkPos, &dir);
    switch(mode) {
        case 0:
            mbWipeSpecialFadeInCreate(1, 1);
            for(i = 0; i < 4; i++) {
                if(i != playerNo) {
                    mbPlayerDispSet(i, FALSE);
                }
            }
            mbPlayerColSnapPlayerSet(playerNo, FALSE);
            mbPlayerPosSetV(playerNo, &linkPos);
            mbPlayerRotSet(playerNo, 0.0f, HuAtan(dir.x, dir.z), 0.0f);
            pos.x = -30.0f;
            pos.y = 180.0+HuAtan(dir.x, dir.z);
            if(pos.y > 180.0f) {
                pos.y -= 360.0f;
            }
            pos.z = 0.0f;
            mbCameraMovePlayer(playerNo, &pos, &lbl_1_data_B08, 1900.0f, -1.0f, -1);
            mbCameraMoveWait();
            motDataNum[0] = DATANUM(DATA_capsulechar3, 1);
            motDataNum[1] = DATANUM(DATA_capsulechar3, 3);
            motDataNum[2] = DATANUM(DATA_capsulechar3, 4);
            motDataNum[3] = DATANUM(DATA_capsulechar3, 5);
            motDataNum[4] = -1;
            work->unk11E8 = mbObjCreate(DATA_capsulechar3, motDataNum, FALSE);
            mbObjMotionSet(work->unk11E8, 2, 0x40000001);
            mbObjLayerSet(work->unk11E8, 3);
            HuDataDirClose(DATA_capsulechar3);
            mbObjHookSet(work->unk1220, "oyamahook", work->unk11E8);
            mbObjMotionTimeSet(work->unk1220, 0.0f);
            mbObjDispSet(work->unk121C, TRUE);
            mbPlayerPosGet(playerNo, &pos);
            PSVECAdd(&pos, &lbl_1_data_B14, &pos);
            pos.y += 900.0f;
            mbObjPosSetV(work->unk121C, &pos);
            mbObjRotSet(work->unk121C, 0.0f, -90.0f, 0.0f);
            mbWipeSpecialFadeOutCreate(1, 60);
            mbAudFXPlay(0x5B2);
            for(i = 1; i <= 60.0f; i++) {
                t = i/60.0f;
                mbPlayerPosGet(playerNo, &pos);
                PSVECAdd(&pos, &lbl_1_data_B14, &pos);
                pos.y += 900.0-(900.0*HuSin(90.0f*t));
                mbObjPosSetV(work->unk121C, &pos);
                HuPrcVSleep();
            }
            mbObjMotionSpeedSet(work->unk1220, 0.0f);
            mbObjMotionShiftSet(work->unk11E8, 3, 0.0f, 8.0f, 0x40000001);
            break;

        case 1:
            objId = work->unk11FC[0];
            mbObjMotionTimeSet(objId, 0.0f);
            mbObjMotionSpeedSet(objId, 2.0f);
            objId = work->unk11FC[2];
            mbObjMotionTimeSet(objId, 0.0f);
            mbObjMotionSpeedSet(objId, 1.0f);
            break;

        case 2:
            mbObjMotionShiftSet(work->unk11E8, 1, 0.0f, 8.0f, 0x40000001);
            objId = work->unk11FC[3];
            mbObjMotionTimeSet(objId, 0.0f);
            mbObjMotionSpeedSet(objId, 1.0f);
            while(mbObjMotionTimeGet(objId) < 0.5f*mbObjMotionMaxTimeGet(objId)) {
                HuPrcVSleep();
            }
            mbObjMotionSpeedSet(objId, 0.0f);
            linkPos.y += 100.0f;
            endPos.y += 400.0f;
            capNum = mbPlayerCapsuleNumGet(playerNo);
            for(i = 0; i < capNum; i++) {
                capObj = mbCapObjColorCreate(mbPlayerCapsuleGet(playerNo, 0), TRUE);
                mbCapObjColorScaleSet(capObj, 0.5f, 0.5f, 0.5f);
                mbPlayerCapsuleRemove(playerNo, 0);
                for(j = 0; j < 30.0f; j++) {
                    t = j/30.0f;
                    pos.x = linkPos.x+(t*(endPos.x-linkPos.x));
                    pos.z = linkPos.z+(t*(endPos.z-linkPos.z));
                    pos.y = linkPos.y+(t*(endPos.y-linkPos.y))+(4.0*(100.0*HuSin(180.0f*t)));
                    mbCapObjColorPosSetV(capObj, &pos);
                    HuPrcVSleep();
                }
                mbCapObjColorKill(capObj);
                mbAudFXPlay(0x59F);
                omVibrate(playerNo, 20, 4, 4);
            }
            objId = work->unk11FC[3];
            mbObjMotionSpeedSet(objId, 1.0f);
            while(mbObjMotionTimeGet(objId) < mbObjMotionMaxTimeGet(objId)) {
                HuPrcVSleep();
            }
            mbObjMotionSpeedSet(objId, 0.0f);
            mbAudFXPlay(0x59B);
            for(i = 0; i < 60.0f; i++) {
                for(j = 0; j < 2; j++) {
                    Hu3DModelObjMtxGet(mbObjModelIDGet(work->unk11FC[1]), lbl_1_data_B34[j], mtx);
                    effPos.x = mtx[0][3];
                    effPos.y = mtx[1][3];
                    effPos.z = mtx[2][3];
                    effVel.x = (100.0*(0.1f*HuSin(lbl_1_data_B3C[j])))+(0.01f+(0.05f*(-0.5f+W02_RANDF())));
                    effVel.z = (100.0*(0.1f*HuCos(lbl_1_data_B3C[j])))+(0.01f+(0.05f*(-0.5f+W02_RANDF())));
                    effVel.y = 100.0f*(0.01f+(0.01f*W02_RANDF()));
                    t = W02_RANDF();
                    color.r = 192.0f+(32.0f*t);
                    color.g = 192.0f+(32.0f*t);
                    color.b = 192.0f+(32.0f*t);
                    color.a = 127.0f+(63.0f*W02_RANDF());
                    fn_1_176E4(effPos, effVel, 100.0f*(1.0f+(0.5f*W02_RANDF())), -0.5f+W02_RANDF(), 0.33f+(0.66f*W02_RANDF()), color);
                }
                HuPrcVSleep();
            }
            mbObjMotionShiftSet(work->unk11E8, 2, mbObjMotionTimeGet(work->unk1220), 8.0f, 0x40000001);
            while(mbObjMotionShiftIDGet(work->unk11E8) != -1) {
                HuPrcVSleep();
            }
            mbObjMotionSpeedSet(work->unk1220, 1.0f);
            mbObjMotionTimeSet(work->unk1220, mbObjMotionTimeGet(work->unk11E8));
            seNo = mbAudFXPlay(0x5A0);
            objId = work->unk11FC[0];
            mbObjMotionTimeSet(objId, 0.0f);
            mbObjMotionSpeedSet(objId, 1.0f);
            objId = work->unk11FC[1];
            mbObjMotionTimeSet(objId, 0.0f);
            mbObjMotionSpeedSet(objId, 2.0f);
            objId = work->unk11FC[2];
            mbObjMotionTimeSet(objId, 0.0f);
            mbObjMotionSpeedSet(objId, 2.0f);
            cnt[0] = 2;
            cnt[1] = 1;
            cnt[2] = 8;
            omVibrate(playerNo, 300, 4, 4);
            do {
                for(i = 0; i < 3; i++) {
                    objId = work->unk11FC[i];
                    if(cnt[i] > 0 && mbObjMotionTimeGet(objId) >= mbObjMotionMaxTimeGet(objId)) {
                        mbObjMotionTimeSet(objId, 0.0f);
                        cnt[i]--;
                    }
                }
                HuPrcVSleep();
            } while(cnt[0] > 0 || cnt[1] > 0 || cnt[2] > 0);
            do {
                for(i = 0; i < 3; i++) {
                    objId = work->unk11FC[i];
                    if(mbObjMotionTimeGet(objId) < mbObjMotionMaxTimeGet(objId)) {
                        break;
                    }
                }
                HuPrcVSleep();
            } while(i < 3);
            if(seNo != -1) {
                mbAudFXStop(seNo);
            }
            mbObjMotionSpeedSet(work->unk1220, 0.0f);
            mbObjMotionShiftSet(work->unk11E8, 1, 0.0f, 8.0f, 0x40000001);
            mbAudFXPlay(0x59B);
            for(i = 0; i < 60.0f; i++) {
                for(j = 0; j < 2; j++) {
                    Hu3DModelObjMtxGet(mbObjModelIDGet(work->unk11FC[1]), lbl_1_data_B34[j], mtx);
                    effPos.x = mtx[0][3];
                    effPos.y = mtx[1][3];
                    effPos.z = mtx[2][3];
                    effVel.x = (100.0*(0.1f*HuSin(lbl_1_data_B3C[j])))+(0.01f+(0.05f*(-0.5f+W02_RANDF())));
                    effVel.z = (100.0*(0.1f*HuCos(lbl_1_data_B3C[j])))+(0.01f+(0.05f*(-0.5f+W02_RANDF())));
                    effVel.y = 100.0f*(0.01f+(0.01f*W02_RANDF()));
                    t = W02_RANDF();
                    color.r = 192.0f+(32.0f*t);
                    color.g = 192.0f+(32.0f*t);
                    color.b = 192.0f+(32.0f*t);
                    color.a = 127.0f+(63.0f*W02_RANDF());
                    fn_1_176E4(effPos, effVel, 100.0f*(1.0f+(0.5f*W02_RANDF())), -0.5f+W02_RANDF(), 0.33f+(0.66f*W02_RANDF()), color);
                }
                HuPrcVSleep();
            }
            break;

        case 3:
            endPos.y += 50.0f;
            list = W02Malloc(33*sizeof(CAPSULE_LIST));
            capNum = mbCapListCopy(list);
            for(i = 0; i < arg; i++) {
                caps[i] = list[(frand()&0x7FFF)%capNum].capsuleNo;
                capObj = mbCapObjColorCreate(caps[i], TRUE);
                mbCapObjColorScaleSet(capObj, 0.5f, 0.5f, 0.5f);
                midPos.x = linkPos.x+(0.5f*dir.x)+(0.25f*(100.0f*(-0.5f+W02_RANDF())));
                midPos.y = linkPos.y;
                midPos.z = linkPos.z+(0.5f*dir.z)+(0.25f*(100.0f*(-0.5f+W02_RANDF())));
                mbAudFXPlay(0x5A1);
                for(j = 0; j < 30.0f; j++) {
                    t = j/30.0f;
                    pos.x = endPos.x+(t*(midPos.x-endPos.x));
                    pos.y = endPos.y+(t*(midPos.y-endPos.y))+(1.5*(100.0*HuSin(180.0f*t)));
                    pos.z = endPos.z+(t*(midPos.z-endPos.z));
                    mbCapObjColorPosSetV(capObj, &pos);
                    HuPrcVSleep();
                }
                for(j = 0; j < 30.0f; j++) {
                    t = j/30.0f;
                    pos.x = midPos.x+(t*(linkPos.x-midPos.x));
                    pos.y = midPos.y+(t*(linkPos.y-midPos.y))+(100.0*HuSin(180.0f*t));
                    pos.z = midPos.z+(t*(linkPos.z-midPos.z));
                    mbCapObjColorPosSetV(capObj, &pos);
                    HuPrcVSleep();
                }
                mbCapObjColorKill(capObj);
            }
            W02Free(list);
            mbPlayerRotateStart(playerNo, 180.0+HuAtan(dir.x, dir.z), 15);
            while(!mbPlayerRotateCheck(playerNo)) {
                HuPrcVSleep();
            }
            for(i = 0; i < arg; i++) {
                mbCapCapsuleGet(playerNo, caps[i]);
                mbPlayerCapsuleAdd(playerNo, caps[i]);
                mbPlayerWinLoseVoicePlay(playerNo, 12, 0x243);
                mbPlayerMotionShiftSet(playerNo, 12, 0.0f, 8.0f, 0);
                mbWinCreate(2, 0x300005, -1);
                mbWinTopInsertMesSet(mbCapUseMesGet(caps[i]), 0);
                mbWinTopWait();
                mbPlayerMotionShiftSet(playerNo, 1, 0.0f, 8.0f, 0x40000001);
            }
            break;

        case 4:
            fn_1_D410();
            endPos.y += 30.000002f;
            for(i = 0; i < arg; i++) {
                mbAudFXPlay(0x5A2);
                fn_1_D4D0(&endPos, &linkPos);
                HuPrcVSleep();
            }
            while(fn_1_DC70() > 0) {
                HuPrcVSleep();
            }
            fn_1_DCF0();
            mbPlayerRotateStart(playerNo, 180.0+HuAtan(dir.x, dir.z), 15);
            while(!mbPlayerRotateCheck(playerNo)) {
                HuPrcVSleep();
            }
            mbCoinAddDispExec(playerNo, arg, FALSE, TRUE);
            mbev_CapCoinDisp(playerNo, arg, TRUE, TRUE);
            break;

        case 16:
            mbObjMotionShiftSet(work->unk11E8, 4, 0.0f, 8.0f, 0x40000001);
            mbAudFXPlay(0x5B1);
            for(i = 1; i <= 60.0f; i++) {
                t = i/60.0f;
                mbPlayerPosGet(playerNo, &pos);
                PSVECAdd(&pos, &lbl_1_data_B14, &pos);
                pos.y += 900.0f*(t*t);
                mbObjPosSetV(work->unk121C, &pos);
                HuPrcVSleep();
            }
            mbWipeSpecialFadeInCreate(1, 1);
            for(i = 0; i < 4; i++) {
                mbPlayerDispSet(i, TRUE);
            }
            mbPlayerColSnapPlayerSet(playerNo, TRUE);
            mbPlayerPosSetV(playerNo, &masuPos);
            mbPlayerRotSet(playerNo, 0.0f, 0.0f, 0.0f);
            mbCameraPlayerViewSetFast(playerNo, 0);
            mbCameraMoveWait();
            mbObjHookReset(work->unk1220);
            mbObjKill(work->unk11E8);
            work->unk11E8 = -1;
            mbObjDispSet(work->unk121C, FALSE);
            mbWipeSpecialFadeOutCreate(1, 60);
            break;
    }
}

static inline MBOBJID W02FxObjCreate(void)
{
    return mbObjCreate(mbBoardDataNumGet(0x50004), NULL, TRUE);
}

void fn_1_D410(void)
{
    W02_WORK *work = lbl_1_bss_8;
    W02_FX1218 *fxP;
    int i;
    work->unk1214 = omAddObjEx(mbObjMan, 0x8000, 0, 0, -1, fn_1_D8EC);
    fxP = work->unk1218 = W02Malloc(64*sizeof(W02_FX1218));
    memset(work->unk1218, 0, 64*sizeof(W02_FX1218));
    for(i = 0; i < 64; i++, fxP++) {
        fxP->objId = -1;
    }
}

int fn_1_D4D0(HuVecF *start, HuVecF *end)
{
    W02_WORK *work = lbl_1_bss_8;
    W02_FX1218 *fxP = work->unk1218;
    int i;
    MBOBJID posId;
    MBOBJID rotId;
    MBOBJID scaleId;
    for(i = 0; i < 64; i++, fxP++) {
        if(fxP->objId == -1) {
            break;
        }
    }
    if(i >= 64) {
        return -1;
    }
    fxP->objId = W02FxObjCreate();
    fxP->no = i;
    fxP->mode = 0;
    fxP->time = 0;
    fxP->maxTime = 60.0f*(0.4f+(0.3f*W02_RANDF()));
    fxP->height = 100.0f*(1.2f+(0.6f*W02_RANDF()));
    fxP->rotSpeed = 20.0f*(-0.5f+W02_RANDF());
    fxP->start = *start;
    fxP->end = *end;
    fxP->rot.x = 0.0f;
    fxP->rot.y = 360.0f*W02_RANDF();
    fxP->rot.z = 0.0f;
    fxP->mid.x = fxP->start.x+(0.5f*(fxP->end.x-fxP->start.x))+(0.5f*(100.0f*(-0.5f+W02_RANDF())));
    fxP->mid.z = fxP->start.z+(0.5f*(fxP->end.z-fxP->start.z))+(0.5f*(100.0f*(-0.5f+W02_RANDF())));
    fxP->mid.y = fxP->start.y;
    posId = fxP->objId;
    mbObjPosSetV(posId, &fxP->start);
    rotId = fxP->objId;
    mbObjRotSetV(rotId, &fxP->rot);
    scaleId = fxP->objId;
    mbObjScaleSet(scaleId, 0.5f, 0.5f, 0.5f);
    return i;
}

void fn_1_D8EC(OMOBJ *obj)
{
    W02_WORK *work = lbl_1_bss_8;
    W02_FX1218 *fxP = work->unk1218;
    int i;
    float t;
    float s;
    float s2;
    HuVecF dir;
    HuVecF pos;
    MBOBJID posId;
    MBOBJID rotId;
    MBOBJID killId;
    if(mbExitCheck() || work->unk1214 == NULL) {
        omDelObjEx(mbObjMan, obj);
        return;
    }
    for(i = 0; i < 64; i++, fxP++) {
        if(fxP->objId == -1) {
            continue;
        }
        t = (float)++fxP->time/fxP->maxTime;
        if(fxP->mode == 0) {
            PSVECSubtract(&fxP->mid, &fxP->start, &dir);
            pos.x = fxP->start.x+(t*dir.x);
            s = mbSinDeg(180.0f*t);
            pos.y = fxP->start.y+(t*dir.y)+(fxP->height*s);
            pos.z = fxP->start.z+(t*dir.z);
        } else {
            PSVECSubtract(&fxP->end, &fxP->mid, &dir);
            pos.x = fxP->mid.x+(t*dir.x);
            s2 = mbSinDeg(180.0f*t);
            pos.y = fxP->mid.y+(t*dir.y)+(fxP->height*s2);
            pos.z = fxP->mid.z+(t*dir.z);
        }
        posId = fxP->objId;
        mbObjPosSetV(posId, &pos);
        rotId = fxP->objId;
        mbObjRotSetV(rotId, &fxP->rot);
        fxP->rot.y += fxP->rotSpeed;
        if(fxP->time >= fxP->maxTime) {
            if(fxP->mode >= 1) {
                killId = fxP->objId;
                mbObjKill(killId);
                fxP->objId = -1;
            } else {
                fxP->time = 0;
                fxP->maxTime = 60.0f*(0.4f+(0.3f*W02_RANDF()));
                fxP->height = 100.0f*(1.2f+(0.6f*W02_RANDF()));
                fxP->mode++;
                mbAudFXPlay(18);
            }
        }
    }
}
/* @@PART5@@ */
/* Part 5 needs these (part 1: move to HEAD; W02Free comes from part 4) */
#include "game/board/coin.h"
#include "game/board/comchoice.h"


void fn_1_10D20(W02_FLY *fly, HuVecF *pos, float speed, float scale);

int fn_1_DC70(void)
{
    W02_WORK *work = lbl_1_bss_8;
    W02_FX1218 *p = work->unk1218;
    int i;
    int num;

    if(p == NULL) {
        return 0;
    }
    for(i = 0, num = 0; i < 64; i++, p++) {
        if(p->objId != -1) {
            num++;
        }
    }
    return num;
}

void fn_1_DCF0(void)
{
    W02_WORK *work = lbl_1_bss_8;
    W02_FX1218 *p = work->unk1218;

    if(work->unk1218 != NULL) {
        W02Free(work->unk1218);
    }
    work->unk1218 = NULL;
    work->unk1214 = NULL;
}

HuVecF lbl_1_data_B94 = { -2690.0f, 1000.0f, -4900.0f };

void fn_1_DD5C(void)
{
    W02_WORK *work = lbl_1_bss_8;
    int fanObjId;
    int objId;

    fanObjId = mbObjCreate(W02_DATANUM(0x1E), NULL, FALSE);
    work->unk1224 = fanObjId;
    objId = fanObjId;
    mbObjAttrSet(objId, HU3D_MOTATTR_LOOP);
    mbObjMotionSpeedSet(objId, 0.0f);
    mbObjPosSetV(objId, &lbl_1_data_B94);
    objId = mbObjCreate(W02_DATANUM(0x1F), NULL, FALSE);
    work->unk1228 = objId;
    mbObjAttrSet(objId, HU3D_MOTATTR_LOOP);
    mbObjMotionSpeedSet(objId, 0.5f);
    mbObjHookSet(fanObjId, "fanhook", objId);
    objId = mbObjCreate(W02_DATANUM(0x20), NULL, TRUE);
    work->unk122C = objId;
    mbObjLayerSet(objId, 3);
    mbObjDispSet(objId, FALSE);
    objId = mbObjCreate(W02_DATANUM(0x21), NULL, TRUE);
    work->unk1230 = objId;
    mbObjLayerSet(objId, 3);
    mbObjDispSet(objId, FALSE);
    objId = mbObjCreate(W02_DATANUM(0x22), NULL, TRUE);
    work->unk1234 = objId;
    mbObjLayerSet(objId, 3);
    mbObjDispSet(objId, FALSE);
    objId = mbObjCreate(W02_DATANUM(0x23), NULL, TRUE);
    work->unk1238 = objId;
    mbObjLayerSet(objId, 3);
    mbObjDispSet(objId, FALSE);
    objId = W02FxObjCreate();
    work->unk123C = objId;
    mbObjDispSet(objId, FALSE);
}

HuVecF lbl_1_data_BA8 = { 0.0f, 200.0f, -400.0f };

void fn_1_E074(int playerNo)
{
    W02_WORK *work = lbl_1_bss_8;
    BOOL endF;
    int i;
    int coinNum;
    int time;
    int coinTotal;
    int camObjId;
    int choice;
    int fanSeNo;
    int motNo;
    int coinDispId;
    BOOL btnF;
    int j;
    BOOL seF;
    s32 modelId;
    int helpWinId;
    s32 statId;
    float t;
    int motTbl[5];
    HuVecF a;
    HuVecF b;
    HuVecF pos;
    HuVecF pos2;
    HuVecF pos3;
    HuVecF dir;
    HuVecF dir2;
    HuVecF rot;
    int coinGet[4];

    endF = FALSE;
    mbPlayerMotionShiftSet(playerNo, 1, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
    fn_1_10954();
    HuPrcSleep(2);
    fn_1_11904();
    HuPrcSleep(2);
    fn_1_125C0();
    HuPrcSleep(2);
    mbPlayerColSnapPlayerSet(playerNo, FALSE);
    modelId = mbObjModelIDGet(work->unk1224);
    motNo = mbPlayerMotionCreate(playerNo, 0x8E00D9);
    HuPrcSleep(2);
    camObjId = mbObjCreate(0xC0021, NULL, FALSE);
    mbObjDispSet(camObjId, FALSE);
    mbPlayerPosGet(playerNo, &pos);
    pos.x -= 400.0f;
    pos.y += 500.0f;
    mbObjPosSetV(camObjId, &pos);
    HuPrcSleep(2);
    mbPlayerRotateStart(playerNo, 180, 15);
    while(!mbPlayerRotateCheck(playerNo)) {
        HuPrcVSleep();
    }
    statId = mbBGRead(0x100000);
    if(statId != -1) {
        mbBGReadWait(statId);
    }
    HuPrcSleep(2);
    motTbl[0] = 0x100001;
    motTbl[1] = 0x100003;
    motTbl[2] = 0x100004;
    motTbl[3] = 0x100005;
    motTbl[4] = -1;
    work->unk11E8 = mbObjCreate(0x100000, NULL, FALSE);
    mbObjLayerSet(work->unk11E8, 3);
    mbObjDispSet(work->unk11E8, FALSE);
    HuPrcSleep(2);
    for(i = 0; motTbl[i] >= 0; i++) {
        mbObjMotionCreate(work->unk11E8, motTbl[i]);
        HuPrcSleep(2);
    }
    mbObjDispSet(work->unk11E8, TRUE);
    mbObjMotionSet(work->unk11E8, 2, HU3D_MOTATTR_LOOP);
    HuDataDirClose(0x100000);
    mbObjHookSet(work->unk1288, "oyama2hook", work->unk11E8);
    mbObjMotionTimeSet(work->unk1288, 0.0f);
    mbObjDispSet(work->unk1284, TRUE);
    mbPlayerPosGet(playerNo, &pos2);
    PSVECAdd(&pos2, &lbl_1_data_BA8, &pos2);
    pos2.y += 600.0f;
    mbObjPosSetV(work->unk1284, &pos2);
    mbObjRotSet(work->unk1284, 0.0f, 0.0f, 0.0f);
    mbAudFXPlay(0x5B2);
    for(i = 1; i <= 60.0f; i++) {
        t = i/60.0f;
        mbPlayerPosGet(playerNo, &pos2);
        PSVECAdd(&pos2, &lbl_1_data_BA8, &pos2);
        pos2.y += 600.0-(600.0*HuSin(90.0f*t));
        mbObjPosSetV(work->unk1284, &pos2);
        HuPrcVSleep();
    }
    mbObjMotionSpeedSet(work->unk1288, 0.0f);
    mbObjMotionShiftSet(work->unk11E8, 3, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
    do {
        mbAudFXPlay(0x5B3);
        mbWinCreateChoice(1, 0x30000F, 14, 0);
        if(GwPlayer[playerNo].comF) {
            mbComChoiceRightSet();
        }
        mbWinTopWait();
        choice = mbWinTopChoiceGet();
        switch(choice) {
            case 0:
                break;
            case 1:
                break;
            case 2:
                mbev_Scroll(playerNo, FALSE);
                break;
        }
    } while(choice == 2);
    if(choice != 0) {
        mbAudFXPlay(0x5B8);
        mbWinCreate(2, 0x300011, 14);
        mbWinTopWait();
    } else {
        rot.x = -33.0f;
        rot.y = 0.0f;
        rot.z = 0.0f;
        pos2.x = 0.0f;
        pos2.y = 0.0f;
        pos2.z = 0.0f;
        mbCameraMoveObj(camObjId, &rot, &pos2, 2700.0f, -1.0f, 21);
        mbObjMotionShiftSet(work->unk11E8, 1, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
        mbPlayerPosGet(playerNo, &pos);
        mbObjMotionSpeedSet(work->unk128C, 1.0f);
        while(!mbObjMotionEndCheck(work->unk128C)) {
            HuPrcVSleep();
        }
        fn_1_FF6C(&pos3);
        PSVECSubtract(&pos3, &pos, &dir);
        mbPlayerMotionSet(playerNo, 4, 0);
        mbPlayerRotSet(playerNo, 0.0f, HuAtan(dir.x, dir.z), 0.0f);
        for(i = 1; i <= 30.0f; i++) {
            t = i/30.0f;
            fn_1_FF6C(&pos3);
            pos2.x = pos.x+(t*(pos3.x-pos.x));
            pos2.y = pos.y+(t*(pos3.y-pos.y))+(2.0*(100.0*HuSin(180.0f*t)));
            pos2.z = pos.z+(t*(pos3.z-pos.z));
            mbPlayerPosSetV(playerNo, &pos2);
            HuPrcVSleep();
        }
        mbPlayerMotionShiftSet(playerNo, 1, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
        mbObjMotionShiftSet(work->unk11E8, 2, mbObjMotionTimeGet(work->unk1220), 8.0f, HU3D_MOTATTR_LOOP);
        while(mbObjMotionShiftIDGet(work->unk11E8) != -1) {
            HuPrcVSleep();
        }
        mbObjMotionSpeedSet(work->unk1288, 1.0f);
        mbObjMotionTimeSet(work->unk1288, mbObjMotionTimeGet(work->unk11E8));
        mbAudFXPlay(0x5B1);
        for(i = 1; i <= 60.0f; i++) {
            t = i/60.0f;
            mbMasuPosGet(GwPlayer[playerNo].masuId, &pos2);
            PSVECAdd(&pos2, &lbl_1_data_BA8, &pos2);
            pos2.y += 600.0*HuSin(90.0f*(t*t));
            mbObjPosSetV(work->unk1284, &pos2);
            fn_1_FF6C(&pos2);
            mbPlayerPosSetV(playerNo, &pos2);
            HuPrcVSleep();
        }
        mbPlayerPosGet(playerNo, &pos);
        fn_1_FEB4(&a, &b);
        PSVECSubtract(&b, &a, &dir);
        PSVECSubtract(&a, &pos, &dir2);
        mbPlayerRotSet(playerNo, 0.0f, HuAtan(dir2.x, dir2.z), 0.0f);
        mbPlayerMotionSet(playerNo, 4, 0);
        for(i = 1; i <= 30.0f; i++) {
            t = i/30.0f;
            pos2.x = pos.x+(t*(a.x-pos.x));
            pos2.y = pos.y+(t*(a.y-pos.y))+(2.0*(100.0*HuSin(180.0f*t)));
            pos2.z = pos.z+(t*(a.z-pos.z));
            mbPlayerPosSetV(playerNo, &pos2);
            HuPrcVSleep();
        }
        mbPlayerRotateStart(playerNo, HuAtan(dir.x, dir.z), 15);
        while(!mbPlayerRotateCheck(playerNo)) {
            HuPrcVSleep();
        }
        mbPlayerMotionShiftSet(playerNo, motNo, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
        mbAudFXPlay(0x5B1);
        for(i = 1; i <= 30.0f; i++) {
            t = i/30.0f;
            mbMasuPosGet(GwPlayer[playerNo].masuId, &pos2);
            PSVECAdd(&pos2, &lbl_1_data_BA8, &pos2);
            pos2.y += 600.0+(600.0*HuSin(90.0f*(t*t)));
            mbObjPosSetV(work->unk1284, &pos2);
            HuPrcVSleep();
        }
        mbObjDispSet(work->unk1284, FALSE);
        work->unk1378 = 1;
        mbAudFXPlay(0x5B7);
        mbWinCreate(2, 0x300010, 14);
        mbWinTopWait();
        fanSeNo = mbAudFXPlay(0x5A4);
        mbObjMotionSpeedSet(work->unk1224, 1.0f);
        W02ObjAttrSet(work->unk1224, HU3D_MOTATTR_LOOP);
        mbObjMotionSpeedSet(work->unk1228, 2.0f);
        W02ObjAttrSet(work->unk1228, HU3D_MOTATTR_LOOP);
        work->unk1244 = playerNo;
        work->unk1240 = 0;
        work->unk1248 = 1;
        work->unk124C = -1;
        work->unk1250 = 0;
        omAddObjEx(mbObjMan, 32768, 0, 0, -1, fn_1_10034);
        for(i = 0; i < 4; i++) {
            if(i != playerNo) {
                fn_1_12AC8(i, &a);
                HuPrcVSleep();
            }
        }
        omVibrate(playerNo, 120, 4, 4);
        HuPrcSleep(120);
        omVibrate(playerNo, 180, 7, 3);
        HuPrcSleep(60);
        mbWipeDissolveFadeOutTime(1);
        for(i = 0; i < 4; i++) {
            coinGet[i] = 0;
        }
        coinTotal = 0;
        helpWinId = mbWinCreateHelp(0x30000E);
        for(i = 0; i < 4; i++) {
            if(i == playerNo) {
                continue;
            }
            mbCameraPlayerViewSetFast(i, 1);
            mbCameraMoveWait();
            work->unk124C = i;
            if(GwSystem.turnNo <= 10) {
                coinNum = mbRandMod(6)+5;
            } else if(GwSystem.turnNo <= 20) {
                coinNum = mbRandMod(6)+10;
            } else if(GwSystem.turnNo <= 30) {
                coinNum = mbRandMod(6)+15;
            } else if(GwSystem.turnNo <= 40) {
                coinNum = mbRandMod(6)+20;
            } else {
                coinNum = mbRandMod(6)+25;
            }
            if(coinNum > mbPlayerCoinGet(i)) {
                coinNum = mbPlayerCoinGet(i);
            }
            mbWipeDissolveFadeIn();
            omVibrate(playerNo, 360, 7, 3);
            omVibrate(i, 360, 7, 3);
            HuPrcSleep(30);
            CharFXPlay(GwPlayer[i].charNo, 0x245);
            for(seF = FALSE, j = 0; j < 180.0f || coinNum > 0; j++) {
                if((j & 3) == 0 && coinNum > 0) {
                    btnF = FALSE;
                    if(!GwPlayer[i].comF) {
                        if(HuPadBtnDown[GwPlayer[i].padNo] & PAD_BUTTON_A) {
                            btnF = TRUE;
                        } else {
                            btnF = FALSE;
                        }
                    } else if(100.0f*W02_RANDF() < 10.0f*((GwPlayer[i].comDif*2)+1)) {
                        btnF = TRUE;
                    } else {
                        btnF = FALSE;
                    }
                    if(!btnF) {
                        mbPlayerPosGet(i, &pos2);
                        pos2.y += 150.0f;
                        pos2.x += 0.5f*(100.0f*(-0.5f+W02_RANDF()));
                        pos2.y += 0.5f*(100.0f*(-0.5f+W02_RANDF()));
                        pos2.z += 0.5f*(100.0f*(-0.5f+W02_RANDF()));
                        fn_1_126AC(&pos2, 1);
                        mbPlayerCoinAdd(i, -1);
                        mbAudFXPlay(14);
                        coinGet[i]++;
                    }
                    coinNum--;
                }
                if(!seF && coinNum <= 0) {
                    mbAudFXPlay(15);
                    seF = TRUE;
                }
                HuPrcVSleep();
            }
            if(!seF) {
                mbAudFXPlay(15);
                seF = TRUE;
            }
            mbPlayerPosGet(i, &pos2);
            pos2.y += 250.0f;
            coinDispId = mbCoinDispCreate(&pos2, -coinGet[i], -1, FALSE);
            if(coinDispId != -1) {
                while(!mbCoinDispKillCheck(coinDispId)) {
                    HuPrcVSleep();
                }
            }
            mbWipeDissolveFadeOutTime(1);
            if(!GwPlayer[i].comF) {
                HuPadRumbleStop(GwPlayer[i].padNo);
            }
            work->unk124C = -1;
        }
        for(i = 0; i < 4; i++) {
            coinTotal += coinGet[i];
        }
        mbWinKill(helpWinId);
        rot.x = -33.0f;
        rot.y = 0.0f;
        rot.z = 0.0f;
        pos2.x = 0.0f;
        pos2.y = 0.0f;
        pos2.z = 0.0f;
        mbCameraMoveObj(camObjId, &rot, &pos2, 2700.0f, -1.0f, -1);
        mbCameraMoveWait();
        for(i = 0; i < 10 && i < coinTotal; i++) {
            mbPlayerPosGet(playerNo, &pos2);
            pos2.x += (15.0f*(100.0f*W02_RANDF()))-500.0f;
            pos2.y -= 5.0f*(100.0f*W02_RANDF());
            pos2.z += 1000.0f+(20.0f*(100.0f*W02_RANDF()));
            fn_1_126AC(&pos2, 0);
        }
        mbWipeDissolveFadeIn();
        omVibrate(playerNo, 120, 7, 3);
        time = 120;
        do {
            work->unk1248 = time;
            if(time == 0) {
                omVibrate(playerNo, 180, 4, 4);
            }
            if(time < 0) {
                work->unk1250 = 1;
                if(work->unk12A0 > 0.0f) {
                    work->unk12A0 -= 0.002f;
                } else {
                    work->unk12A0 = 0.0f;
                }
            }
            if(--time <= 0 && fn_1_117E8() <= 0 && fn_1_129C0() <= 0) {
                W02ObjAttrReset(work->unk1224, HU3D_MOTATTR_LOOP);
                mbObjMotionSpeedSet(work->unk1228, 1.0f);
                if(mbObjMotionEndCheck(work->unk1224)) {
                    mbObjMotionSpeedSet(work->unk1224, 0.0f);
                    mbObjMotionSpeedSet(work->unk1228, 0.5f);
                    endF = TRUE;
                }
            }
            HuPrcVSleep();
        } while(!endF);
        if(fanSeNo != -1) {
            mbAudFXStop(fanSeNo);
        }
        work->unk1250 = 2;
        work->unk1244 = -1;
        mbMasuPosGet(GwPlayer[playerNo].masuId, &pos);
        fn_1_FEB4(&a, &b);
        PSVECSubtract(&b, &a, &dir);
        PSVECSubtract(&a, &pos, &dir2);
        mbPlayerMotionSet(playerNo, 4, 0);
        mbPlayerRotSet(playerNo, 0.0f, HuAtan(-dir2.x, -dir2.z), 0.0f);
        for(i = 1; i <= 30.0f; i++) {
            t = i/30.0f;
            pos2.x = a.x+(t*(pos.x-a.x));
            pos2.y = a.y+(t*(pos.y-a.y))+(4.5*(100.0*HuSin(180.0f*t)));
            pos2.z = a.z+(t*(pos.z-a.z));
            mbPlayerRotGet(playerNo, &rot);
            mbPlayerPosSetV(playerNo, &pos2);
            HuPrcVSleep();
        }
        mbPlayerMotionShiftSet(playerNo, 1, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
        mbPlayerRotateStart(playerNo, 0, 15);
        while(!mbPlayerRotateCheck(playerNo)) {
            HuPrcVSleep();
        }
        mbCameraPlayerViewSet(playerNo, 1);
        mbCameraMoveWait();
        mbCoinAddDispExec(playerNo, coinTotal, FALSE, TRUE);
        mbev_CapCoinDisp(playerNo, coinTotal, TRUE, TRUE);
        mbObjMotionTimeSet(work->unk128C, 0.0f);
        mbObjMotionSpeedSet(work->unk128C, 0.0f);
        mbObjDispSet(work->unk1284, TRUE);
        work->unk1378 = 0;
        mbAudFXPlay(0x5B2);
        for(i = 1; i <= 60.0f; i++) {
            t = i/60.0f;
            mbMasuPosGet(GwPlayer[playerNo].masuId, &pos2);
            PSVECAdd(&pos2, &lbl_1_data_BA8, &pos2);
            pos2.y += 600.0-(600.0*HuSin(90.0f*t));
            mbObjPosSetV(work->unk1284, &pos2);
            HuPrcVSleep();
        }
        mbObjMotionSpeedSet(work->unk1288, 0.0f);
        mbObjMotionShiftSet(work->unk11E8, 3, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
        mbAudFXPlay(0x5B4);
        mbWinCreate(2, 0x300012, 14);
        mbWinTopWait();
    }
    mbObjMotionShiftSet(work->unk11E8, 4, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
    mbAudFXPlay(0x5B1);
    for(i = 1; i <= 60.0f; i++) {
        t = i/60.0f;
        mbPlayerPosGet(playerNo, &pos2);
        PSVECAdd(&pos2, &lbl_1_data_BA8, &pos2);
        pos2.y += 600.0f*(t*t);
        mbObjPosSetV(work->unk1284, &pos2);
        HuPrcVSleep();
    }
    mbObjHookObjReset(work->unk1288, "oyama2hook");
    mbObjKill(work->unk11E8);
    work->unk11E8 = -1;
    mbObjDispSet(work->unk1284, FALSE);
    fn_1_11868();
    fn_1_12030();
    fn_1_12A2C();
    mbObjKill(camObjId);
    mbPlayerMotionKill(playerNo, motNo);
    mbPlayerColSnapPlayerSet(playerNo, TRUE);
}

void fn_1_FEB4(HuVecF *a, HuVecF *b)
{
    W02_WORK *work = lbl_1_bss_8;
    int modelId;
    Mtx mtxA;
    Mtx mtxB;

    modelId = mbObjModelIDGet(work->unk1224);
    Hu3DModelObjMtxGet(modelId, "char1hook", mtxA);
    Hu3DModelObjMtxGet(modelId, "char2hook", mtxB);
    a->x = mtxA[0][3];
    a->y = mtxA[1][3];
    a->z = mtxA[2][3];
    b->x = mtxB[0][3];
    b->y = mtxB[1][3];
    b->z = mtxB[2][3];
}

void fn_1_FF6C(HuVecF *pos)
{
    W02_WORK *work = lbl_1_bss_8;
    Mtx mtxA;
    Mtx mtxB;
    Mtx mtxC;

    Hu3DModelObjMtxGet(mbObjModelIDGet(work->unk1284), "lever2hook", mtxA);
    Hu3DModelObjMtxGet(mbObjModelIDGet(work->unk1288), "lifthook", mtxB);
    Hu3DModelObjMtxGet(mbObjModelIDGet(work->unk128C), "fanchrhook", mtxC);
    PSMTXConcat(mtxA, mtxB, mtxA);
    PSMTXConcat(mtxA, mtxC, mtxA);
    pos->x = mtxA[0][3];
    pos->y = mtxA[1][3];
    pos->z = mtxA[2][3];
}

void fn_1_10034(OMOBJ *obj)
{
    W02_WORK *work = lbl_1_bss_8;

    if(mbExitCheck() || work->unk1244 < 0) {
        omDelObjEx(mbObjMan, obj);
    } else {
        fn_1_100A8(work->unk1244, work->unk1248, work->unk124C);
    }
}

void fn_1_100A8(int playerNo, int time, int otherNo)
{
    W02_WORK *work = lbl_1_bss_8;
    int count;
    int i;
    float dist;
    HuVecF a;
    HuVecF b;
    HuVecF dir;
    HuVecF pos;

    count = work->unk1240;
    fn_1_FEB4(&a, &b);
    PSVECSubtract(&b, &a, &dir);
    dist = W02Sqrtf((dir.x*dir.x)+(dir.z*dir.z));
    mbPlayerPosSetV(playerNo, &a);
    mbPlayerRotSet(playerNo, HuAtan(-dir.y, dist), HuAtan(dir.x, dir.z), 0.0f);
    work->unk1254 = a;
    work->unk1254.y -= 300.0f;
    work->unk1260 = b;
    work->unk1260.y -= 300.0f;
    if(time > 0 && (count & 7) == 0) {
        if(otherNo == -1) {
            pos.x = 60.0f*(100.0f*(-0.5f+W02_RANDF()));
            pos.y = 500.0f;
            pos.z = -5000.0f+(60.0f*(100.0f*W02_RANDF()));
            fn_1_10AC0(&pos, 0);
        } else {
            mbPlayerPosGet(otherNo, &pos);
            pos.x += 10.0f*(100.0f*(-0.5f+W02_RANDF()));
            pos.z += 10.0f*(100.0f*(-0.5f+W02_RANDF()));
            fn_1_10AC0(&pos, 1);
        }
    }
    if(time > 0) {
        for(i = 0; i < 2; i++) {
            if(otherNo == -1) {
                pos.x = 60.0f*(100.0f*(-0.5f+W02_RANDF()));
                pos.y = 500.0f;
                pos.z = -5000.0f+(60.0f*(100.0f*W02_RANDF()));
                fn_1_120B4(&pos, 0);
            } else {
                mbPlayerPosGet(otherNo, &pos);
                pos.x += 15.0f*(100.0f*(-0.5f+W02_RANDF()));
                pos.y += 5.0f*(100.0f*W02_RANDF());
                pos.z += 5.0f*(100.0f*W02_RANDF());
                fn_1_120B4(&pos, 1);
            }
        }
    } else if(time <= 0 && time > -60.0f && (count & 3) == 0) {
        pos.x = 60.0f*(100.0f*(-0.5f+W02_RANDF()));
        pos.y = 500.0f;
        pos.z = -5000.0f+(60.0f*(100.0f*W02_RANDF()));
        fn_1_120B4(&pos, 0);
    }
    work->unk1240++;
}

int lbl_1_data_BE0[12] = {
    DATA_w02|0x23, DATA_w02|0x20, DATA_w02|0x23, DATA_w02|0x20, DATA_w02|0x23, DATA_w02|0x21,
    DATA_w02|0x23, DATA_w02|0x22, DATA_w02|0x23, DATA_w02|0x23, DATA_w02|0x20, DATA_w02|0x21
};

void fn_1_10954(void)
{
    W02_WORK *work = lbl_1_bss_8;
    W02_FLY *fly;
    int i;

    work->flyObj = omAddObjEx(mbObjMan, 32768, 0, 0, -1, fn_1_1119C);
    fly = work->fly = W02Malloc(32*sizeof(W02_FLY));
    memset(work->fly, 0, 32*sizeof(W02_FLY));
    work->flyInitF = 0;
    for(i = 0; i < 32; i++, fly++) {
        fly->objId = mbObjCreate(W02DataNumGet(lbl_1_data_BE0[i%12]), NULL, TRUE);
        mbObjLayerSet(fly->objId, 3);
        mbObjDispSet(fly->objId, FALSE);
        fly->activeF = FALSE;
        if(i & 1) {
            HuPrcVSleep();
        }
    }
    work->flyInitF = 1;
}
int fn_1_10AC0(HuVecF *pos, int type)
{
    W02_WORK *work = lbl_1_bss_8;
    W02_FLY *fly = work->fly;
    int i;

    i = mbRandMod(32);
    for(fly = &work->fly[i]; i < 32; i++, fly++) {
        if(!fly->activeF) {
            break;
        }
    }
    if(i >= 32) {
        for(i = 0, fly = work->fly; i < 32; i++, fly++) {
            if(!fly->activeF) {
                break;
            }
        }
    }
    if(i >= 32) {
        return -1;
    }
    fn_1_10D20(fly, pos, 1.0f, 0.75f);
    fly->angleSpeed = 0.5f+(0.5f*W02_RANDF());
    if(type) {
        fly->delay = 20;
    }
    mbObjDispSet(fly->objId, TRUE);
    fly->activeF = TRUE;
    W02ObjAttrSet(fly->objId, HU3D_MOTATTR_LOOP);
    fly->no = i;
    fly->rot.x = 180.0f*W02_RANDF();
    fly->rot.y = 180.0f*W02_RANDF();
    fly->rot.z = 0.0f;
    mbObjPosSetV(fly->objId, &fly->start);
    mbObjRotSetV(fly->objId, &fly->rot);
    return i;
}

void fn_1_10D20(W02_FLY *fly, HuVecF *pos, float speed, float scale)
{
    W02_WORK *work = lbl_1_bss_8;
    int i;
    float len;
    HuVecF start;
    HuVecF end;
    HuVecF dir;

    start = work->unk1254;
    end = work->unk1260;
    fly->time = 0;
    fly->maxTime = 0;
    fly->delay = -1;
    fly->trailF = 0;
    fly->prevPos = *pos;
    fly->pos = fly->prevPos;
    for(i = 0; i < 4; i++) {
        fly->hist[i] = fly->pos;
    }
    fly->start = *pos;
    fly->end = end;
    PSVECSubtract(&fly->end, &fly->start, &dir);
    len = PSVECMag(&dir);
    PSVECScale(&dir, &dir, scale);
    fly->ctrl.x = dir.x+(0.2f*(len*(-0.5f+W02_RANDF())));
    fly->ctrl.y = dir.y+(0.2f*(len*(-0.5f+W02_RANDF())));
    fly->ctrl.z = dir.z+(0.2f*(len*(-0.5f+W02_RANDF())));
    PSVECAdd(&fly->ctrl, &fly->start, &fly->ctrl);
    PSVECSubtract(&fly->end, &fly->start, &dir);
    fly->angle = 360.0f*W02_RANDF();
    fly->angleAccel = 10.0f+(5.0f*W02_RANDF());
    fly->swayScale = PSVECMag(&dir);
    fly->radius = (0.15f*fly->swayScale)+(100.0f*(1.0f+W02_RANDF()));
    fly->angleSpeed = 1.0f;
    if(speed <= 0.0f) {
        speed = 0.01f;
    }
    fly->maxTime = fly->swayScale/(50.0f*speed);
    if(fly->maxTime < 1) {
        fly->maxTime = 1;
    }
}
/* @@PART6@@ */
/* Part 6 helpers and data (candidates for HEAD: parts 4 and 7 define W02Free / W02SinDeg /
   W02CosDeg in their own sections) */
#include "game/board/coin.h"
u32 frand(void); /* game/frand.h stays out: frandmod is called unprototyped elsewhere */
/* Retail calls sprintf unprototyped (no crclr before the call) */







void fn_1_1119C(OMOBJ *obj)
{
    W02_WORK *work = lbl_1_bss_8;
    W02_FLY *fly = work->fly;
    int i;

    if (mbExitCheck() || work->flyObj == NULL) {
        omDelObjEx(mbObjMan, obj);
        return;
    }
    if (!work->flyInitF) {
        return;
    }
    for (i = 0; i < 32; i++, fly++) {
        if (!fly->activeF) {
            continue;
        }
        fn_1_112B4(fly);
        fly->rot.z = fly->angle;
        mbObjPosSetV(fly->objId, &fly->pos);
        mbObjRotSetV(fly->objId, &fly->rot);
        if (fly->time >= fly->maxTime || --fly->delay == 0) {
            mbObjDispSet(fly->objId, FALSE);
            fly->activeF = FALSE;
        }
    }
}

void fn_1_112B4(W02_FLY *fly)
{
    W02_WORK *work = lbl_1_bss_8;
    HuVecF start;
    HuVecF end;
    HuVecF dir;
    HuVecF ofs;
    HuVecF out;
    HuVecF bezier;
    HuVecF sway;
    Mtx rotMtx;
    float t;
    float s;

    start = work->unk1254;
    end = work->unk1260;
    t = (float)++fly->time / (float)fly->maxTime;
    fly->end = end;
    mbev_CapBezierGetV(t, &fly->start.x, &fly->ctrl.x, &fly->end.x, &bezier.x);
    PSVECSubtract(&end, &start, &dir);
    if (PSVECMag(&dir) > 0.0f) {
        PSVECNormalize(&dir, &dir);
    }
    PSVECScale(&dir, &dir, fly->swayScale * (0.3f * W02CosDeg(90.0f * t)));
    PSVECAdd(&start, &dir, &sway);
    if ((fly->angle += fly->angleSpeed * (5.0f + t * fly->angleAccel)) > 360.0f) {
        fly->angle -= 360.0f;
    }
    PSVECSubtract(&end, &start, &dir);
    mtxRot(rotMtx, 0.0f, HuAtan(dir.x, dir.z), 0.0f);
    ofs.x = (1.0f - 0.9f * t) * (fly->radius * W02SinDeg(fly->angle));
    ofs.y = (1.0f - 0.9f * t) * (fly->radius * W02CosDeg(fly->angle));
    ofs.z = 0.0f;
    PSMTXMultVec(rotMtx, &ofs, &ofs);
    PSVECAdd(&sway, &ofs, &sway);
    if (t < 0.75f) {
        s = 1.333333f * t;
    } else {
        s = 1.0f;
    }
    s = W02SinDeg(90.0f * s);
    s = s * s;
    out.x = bezier.x + s * (sway.x - bezier.x);
    out.y = bezier.y + s * (sway.y - bezier.y);
    out.z = bezier.z + s * (sway.z - bezier.z);
    fly->prevPos = fly->pos;
    fly->pos = out;
    if (fly->trailF) {
        W02VecCopy(&fly->hist[3], &fly->hist[2]);
        W02VecCopy(&fly->hist[2], &fly->hist[1]);
        W02VecCopy(&fly->hist[1], &fly->hist[0]);
        W02VecCopy(&fly->hist[0], &fly->pos);
    }
}

int fn_1_117E8(void)
{
    W02_WORK *work = lbl_1_bss_8;
    W02_FLY *fly = work->fly;
    int i;
    int num;

    if (fly == NULL) {
        return 0;
    }
    for (i = 0, num = 0; i < 32; i++, fly++) {
        if (fly->activeF) {
            num++;
        }
    }
    return num;
}

void fn_1_11868(void)
{
    W02_WORK *work = lbl_1_bss_8;
    W02_FLY *fly = work->fly;
    int i;

    if (work->fly != NULL) {
        for (i = 0; i < 32; i++, fly++) {
            mbObjKill(fly->objId);
        }
        W02Free(work->fly);
    }
    work->fly = NULL;
    work->flyObj = NULL;
}

HuVecF lbl_1_data_C10[4] = {
    { -0.5f, 0.0f, 0.5f },
    { 0.5f, 0.0f, 0.5f },
    { 0.5f, 0.0f, -0.5f },
    { -0.5f, 0.0f, -0.5f }
};

void fn_1_11904(void)
{
    W02_WORK *work = lbl_1_bss_8;
    W02_FLY *fly;
    int i;
    HU3D_MODEL *modelP;
    W02_PARTICLE *particleP;

    work->unk1290 = omAddObjEx(mbObjMan, 0x8000, 0, 0, -1, fn_1_11A54);
    fly = work->unk1294 = W02Malloc(256 * sizeof(W02_FLY));
    memset(work->unk1294, 0, 256 * sizeof(W02_FLY));
    for (i = 0; i < 256; i++, fly++) {
        fly->no = -1;
        fly->activeF = FALSE;
    }
    work->unk12A0 = 1.0f;
    work->unk129C = fn_1_15E30(work->unk1298, 0x300);
    fn_1_16E44(work->unk129C, lbl_1_data_C10, 0);
    fn_1_16E84(work->unk129C, 3, 3, 1);
    Hu3DModelLayerSet(work->unk129C, 5);
    modelP = &Hu3DData[work->unk129C];
    particleP = modelP->hookData;
    particleP->attr |= 0x2C;
}

void fn_1_11A54(OMOBJ *obj)
{
    W02_WORK *work = lbl_1_bss_8;
    W02_FLY *fly;
    HU3D_MODEL *modelP;
    W02_PARTICLE *particleP;
    W02_PARTICLEDATA *data;
    int i;
    int j;
    u8 alpha;
    u8 lastAlpha;
    u8 curAlpha;
    float lastScale;
    float curScale;
    float len;
    HuVecF dir;
    HuVecF lastPos;
    HuVecF curPos;
    HuVecF lastRot;
    HuVecF curRot;

    if (mbExitCheck() || work->unk1290 == NULL) {
        omDelObjEx(mbObjMan, obj);
        return;
    }
    fly = work->unk1294;
    modelP = &Hu3DData[work->unk129C];
    particleP = modelP->hookData;
    data = particleP->data;
    lastPos.x = lastPos.y = lastPos.z = 0.0f;
    lastRot = lastPos;
    curRot = lastRot;
    curPos = curRot;
    for (i = 0; i < 256; i++, fly++) {
        if (!fly->activeF) {
            data += 3;
            continue;
        }
        fn_1_112B4(fly);
        if (fly->time >= fly->maxTime || --fly->delay == 0) {
            fly->no = -1;
            fly->activeF = FALSE;
            for (j = 0; j < 3; j++, data++) {
                data->scale = 0.0f;
            }
            continue;
        }
        alpha = data->color.a += data->alphaSpeed;
        if (alpha > data->alphaMax) {
            alpha = data->alphaMax;
        }
        for (j = 0; j < 3; data++, j++) {
            W02VecCopy(&curPos, &data->pos);
            W02VecCopy(&curRot, &data->rot);
            curScale = data->scale;
            curAlpha = data->color.a;
            if (j == 0) {
                PSVECSubtract(&fly->hist[j], &fly->hist[j + 1], &dir);
                len = PSVECMag(&dir);
                PSVECScale(&dir, &dir, 0.5f);
                PSVECAdd(&fly->hist[j + 1], &dir, &data->pos);
                data->scale = len;
                len = W02Sqrtf(dir.x * dir.x + dir.z * dir.z);
                data->rot.x = HuAtan(-dir.y, len);
                data->rot.y = HuAtan(dir.x, dir.z);
                data->rot.z = 0.0f;
                data->color.a = alpha * work->unk12A0;
            } else {
                W02VecCopy(&data->pos, &lastPos);
                W02VecCopy(&data->rot, &lastRot);
                data->scale = lastScale;
                data->color.a = lastAlpha * work->unk12A0;
            }
            W02VecCopy(&lastPos, &curPos);
            W02VecCopy(&lastRot, &curRot);
            lastScale = curScale;
            lastAlpha = curAlpha;
        }
    }
}

void fn_1_12030(void)
{
    W02_WORK *work = lbl_1_bss_8;

    if (work->unk129C >= 0) {
        Hu3DModelKill(work->unk129C);
    }
    work->unk129C = -1;
    if (work->unk1294 != NULL) {
        W02Free(work->unk1294);
    }
    work->unk1294 = NULL;
    work->unk1290 = NULL;
}

void fn_1_120B4(HuVecF *pos, BOOL delayF)
{
    W02_WORK *work = lbl_1_bss_8;
    W02_FLY *fly = work->unk1294;
    HU3D_MODEL *modelP = &Hu3DData[work->unk129C];
    W02_PARTICLE *particleP = modelP->hookData;
    W02_PARTICLEDATA *data = particleP->data;
    W02_PARTICLEDATA *data2;
    HuVecF dir;
    float len;
    int i;
    int j;

    for (i = 0; i < 256; i++, fly++, data += 3) {
        if (fly->no < 0) {
            break;
        }
    }
    if (i < 256) {
        fn_1_10D20(fly, pos, 1.0f + W02_RANDF(), 0.75f);
        fly->no = i;
        fly->radius *= 1.0f + 0.2f * W02_RANDF();
        fly->trailF = TRUE;
        if (delayF) {
            fly->delay = 20;
        }
        fly->activeF = TRUE;
        data->scale = 100.0f * (1.0f + 0.5f * W02_RANDF());
        data->pos = *pos;
        data->animNo = (frand() & 0x7FFF) % 3 * 3;
        data->color.a = 0;
        data->alphaMax = 64.0f + 64.0f * W02_RANDF();
        data->alphaSpeed = 8;
        PSVECSubtract(&work->unk1254, pos, &dir);
        len = W02Sqrtf(dir.x * dir.x + dir.z * dir.z);
        data->rot.x = HuAtan(-dir.y, len);
        data->rot.y = HuAtan(dir.x, dir.z);
        data->rot.z = 0.0f;
        for (data2 = &data[1], j = 1; j < 3; j++, data2++) {
            data2->scale = data->scale;
            W02VecCopy(&data2->pos, &data->pos);
            W02VecCopy(&data2->rot, &data->rot);
            data2->animNo = data->animNo + j;
            data2->color.a = data->color.a;
        }
    }
}

void fn_1_125C0(void)
{
    W02_WORK *work = lbl_1_bss_8;
    W02_FLY *coin;
    int i;

    work->coinObj = omAddObjEx(mbObjMan, 0x8000, 0, 0, -1, fn_1_128A8);
    coin = work->coin = W02Malloc(32 * sizeof(W02_FLY));
    memset(work->coin, 0, 32 * sizeof(W02_FLY));
    work->coinInitF = FALSE;
    for (i = 0; i < 32; i++, coin++) {
        coin->objId = mbCoinCreate2();
        mbCoinObjDispSet(coin->objId, FALSE);
        coin->activeF = FALSE;
    }
    work->coinInitF = TRUE;
}

int fn_1_126AC(HuVecF *pos, BOOL delayF)
{
    W02_WORK *work = lbl_1_bss_8;
    W02_FLY *coin = work->coin;
    int i;

    for (i = 0; i < 32; i++, coin++) {
        if (!coin->activeF) {
            break;
        }
    }
    if (i >= 32) {
        return -1;
    }
    fn_1_10D20(coin, pos, 1.0f, 0.5f);
    coin->angleSpeed = 0.5f + 0.5f * W02_RANDF();
    if (delayF) {
        coin->delay = 15;
    }
    mbCoinObjDispSet(coin->objId, TRUE);
    coin->activeF = TRUE;
    coin->no = i;
    coin->rot.x = 180.0f * W02_RANDF();
    coin->rot.y = 180.0f * W02_RANDF();
    coin->rot.z = 0.0f;
    mbCoinObjPosSetV(coin->objId, &coin->start);
    mbCoinObjRotSetV(coin->objId, &coin->rot);
    return i;
}

void fn_1_128A8(OMOBJ *obj)
{
    W02_WORK *work = lbl_1_bss_8;
    W02_FLY *coin = work->coin;
    int i;

    if (mbExitCheck() || work->coinObj == NULL) {
        omDelObjEx(mbObjMan, obj);
        return;
    }
    if (!work->coinInitF) {
        return;
    }
    for (i = 0; i < 32; i++, coin++) {
        if (!coin->activeF) {
            continue;
        }
        fn_1_112B4(coin);
        coin->rot.z = coin->angle;
        mbCoinObjPosSetV(coin->objId, &coin->pos);
        mbCoinObjRotSetV(coin->objId, &coin->rot);
        if (coin->time >= coin->maxTime || --coin->delay == 0) {
            mbCoinObjDispSet(coin->objId, FALSE);
            coin->activeF = FALSE;
        }
    }
}

int fn_1_129C0(void)
{
    W02_WORK *work = lbl_1_bss_8;
    W02_FLY *coin = work->coin;
    int i;
    int num;

    for (i = 0, num = 0; i < 32; i++, coin++) {
        if (coin->activeF) {
            num++;
        }
    }
    return num;
}

void fn_1_12A2C(void)
{
    W02_WORK *work = lbl_1_bss_8;
    W02_FLY *coin = work->coin;
    int i;

    if (work->coin != NULL) {
        for (i = 0; i < 32; i++, coin++) {
            mbCoinObjNumDec(coin->objId);
        }
        W02Free(work->coin);
    }
    work->coin = NULL;
    work->coinObj = NULL;
}

OMOBJ *fn_1_12AC8(int playerNo, HuVecF *pos)
{
    OMOBJ *obj;
    W02_BLOW *work;
    HuVecF dir;

    obj = omAddObjEx(mbObjMan, 0x8000, 0, 0, -1, fn_1_12CB8);
    work = obj->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(W02_BLOW), HU_MEMNUM_OVL);
    memset(work, 0, sizeof(W02_BLOW));
    work->playerNo = playerNo;
    work->masuId = GwPlayer[playerNo].masuId;
    work->mode = 0;
    work->time = 0;
    work->maxTime = 0;
    work->dist = 100.0f * (0.3f + 0.2f * W02_RANDF());
    mbPlayerPosGet(playerNo, &work->start);
    PSVECSubtract(pos, &work->start, &dir);
    dir.y = 0.0f;
    if (PSVECMag(&dir) > 0.0f) {
        PSVECNormalize(&dir, &dir);
    }
    PSVECScale(&dir, &dir, work->dist);
    PSVECAdd(&work->start, &dir, &work->end);
    work->motId[0] = mbPlayerMotionCreate(playerNo, 0x930023);
    work->motId[1] = mbPlayerMotionCreate(playerNo, 0x930012);
    work->motId[2] = mbPlayerMotionCreate(playerNo, 0x930013);
    mbPlayerColSnapPlayerSet(work->playerNo, FALSE);
    return obj;
}

void fn_1_12CB8(OMOBJ *obj)
{
    W02_WORK *w = lbl_1_bss_8;
    W02_BLOW *work = obj->data;
    HuVecF pos;
    HuVecF rot;
    float t;

    if (mbExitCheck()) {
        omDelObjEx(mbObjMan, obj);
        return;
    }
    switch (work->mode) {
        case 0:
            work->time += 1.0f + 2.0f * W02_RANDF();
            t = fabs(W02SinDeg(work->time));
            pos.x = work->start.x + t * (work->end.x - work->start.x);
            pos.y = work->start.y + t * (work->end.y - work->start.y);
            pos.z = work->start.z + t * (work->end.z - work->start.z);
            mbPlayerPosSetV(work->playerNo, &pos);
            if (work->time >= 90) {
                mbPlayerMotionShiftSet(work->playerNo, 3, 0.0f, 8.0f, 0x40000001);
                work->mode++;
                work->maxTime = 0;
            }
            break;
        case 1:
            work->time += 1.0f + 2.0f * W02_RANDF();
            t = fabs(W02SinDeg(work->time));
            pos.x = work->start.x + t * (work->end.x - work->start.x);
            pos.y = work->start.y + t * (work->end.y - work->start.y);
            pos.z = work->start.z + t * (work->end.z - work->start.z);
            mbPlayerPosSetV(work->playerNo, &pos);
            mbPlayerRotGet(work->playerNo, &rot);
            PSVECSubtract(&work->start, &work->end, &pos);
            rot.y = mbev_CapAngleLerp(HuAtan(pos.x, pos.z), rot.y, 5.0f);
            mbPlayerRotSetV(work->playerNo, &rot);
            if (work->time >= 180) {
                mbPlayerMotionShiftSet(work->playerNo, work->motId[0], 0.0f, 8.0f, 0x40000001);
                work->mode++;
                work->maxTime = 0;
            }
            break;
        case 2:
            work->time += 1.0f + 2.0f * W02_RANDF();
            t = fabs(W02SinDeg(work->time));
            pos.x = work->start.x + t * (work->end.x - work->start.x);
            pos.y = work->start.y + t * (work->end.y - work->start.y);
            pos.z = work->start.z + t * (work->end.z - work->start.z);
            mbPlayerPosSetV(work->playerNo, &pos);
            if (w->unk1250 >= 1) {
                mbPlayerMotionShiftSet(work->playerNo, work->motId[1], 0.0f, 8.0f, 0);
                mbPlayerPosGet(work->playerNo, &work->end);
                work->mode++;
                work->time = 0;
                work->maxTime = 8;
            }
            break;
        case 3:
            t = 1.0f - (float)++work->time / (float)work->maxTime;
            if (t > 1.0f) {
                t = 1.0f;
            } else if (t < 0.0f) {
                t = 0.0f;
            }
            pos.x = work->start.x + t * (work->end.x - work->start.x);
            pos.y = work->start.y + t * (work->end.y - work->start.y);
            pos.z = work->start.z + t * (work->end.z - work->start.z);
            mbPlayerPosSetV(work->playerNo, &pos);
            if (t <= 0.0f && mbPlayerMotionEndCheck(work->playerNo)) {
                work->mode++;
                work->time = 0;
                work->maxTime = 0;
            }
            break;
        case 4:
            if (w->unk1250 >= 2) {
                mbPlayerMotionSet(work->playerNo, work->motId[2], 0);
                work->mode++;
                work->time = 0;
                work->maxTime = 0;
            }
            break;
        case 5:
            if (mbPlayerMotionEndCheck(work->playerNo)) {
                mbPlayerRotateStart(work->playerNo, 0, 15);
                mbPlayerMotionShiftSet(work->playerNo, 1, 0.0f, 8.0f, 0x40000001);
                work->mode++;
                work->time = 0;
                work->maxTime = 0;
            }
            break;
        case 6:
            if (++work->time > 20) {
                mbPlayerMotionKill(work->playerNo, work->motId[0]);
                mbPlayerMotionKill(work->playerNo, work->motId[1]);
                mbPlayerMotionKill(work->playerNo, work->motId[2]);
                omDelObjEx(mbObjMan, obj);
                return;
            }
            break;
    }
}

void fn_1_135B0(void)
{
    W02_WORK *work = lbl_1_bss_8;
    int objId;

    objId = mbObjCreate(W02DataNumGet(DATANUM(DATA_w02, 55)), NULL, FALSE);
    work->unk12A4 = objId;
    mbObjLayerSet(objId, 3);
    mbObjMotionSpeedSet(objId, 0.0f);
    mbObjLayerSet(objId, 3);
    objId = mbObjCreate(W02DataNumGet(DATANUM(DATA_w02, 56)), NULL, FALSE);
    work->unk12A8 = objId;
    mbObjLayerSet(objId, 3);
    mbObjMotionSpeedSet(objId, 0.0f);
    mbObjAttrSet(objId, 0x40000001);
    mbObjHookSet(work->unk12A4, "cpmac", objId);
    mbObjDispSet(objId, FALSE);
}

s32 lbl_1_data_C64[4][5] = {
    { 10, 30, 60, 100, 150 },
    { 10, 25, 50, 80, 120 },
    { 10, 20, 40, 60, 90 },
    { 5, 15, 30, 50, 75 }
};
HuVecF lbl_1_data_CB4 = { 3055.0f, 682.0f, -469.0f };
HuVecF lbl_1_data_CC0 = { 325.0f, 0.0f, 0.0f };
HuVecF lbl_1_data_CCC = { 2998.0f, 1111.0f, 22.0f };

void fn_1_13708(int playerNo, int masuId)
{
    W02_WORK *work = lbl_1_bss_8;
    int capList[33];
    char coinStr[5][16];
    Mtx mtxMac;
    Mtx mtxHook;
    Mtx mtxEnd;
    int motTbl[16];
    HuVecF posA;
    HuVecF posB;
    HuVecF dir;
    HuVecF pos;
    HuVecF vec;
    char numStr[16];
    s32 statId;
    int choiceNum;
    int camObjId;
    int coin;
    int capNum;
    s16 tmp;
    s16 masuA;
    s16 masuB;
    s16 masuC;
    s16 time;
    s16 camStack;
    int i;
    W02_STARTHROW *throwP;
    s32 *costTbl;
    s16 *masuList2;
    int num;
    s16 *masuList;
    OMOBJ *obj;
    s16 num2;
    int a;
    int b;
    int j;
    int capIdx;
    int choice;
    float t;
    float speed;
    float angle;
    float target;
    float rotY;

    throwP = work->unk12B4 = W02Malloc(5 * sizeof(W02_STARTHROW));
    memset(throwP, 0, 5 * sizeof(W02_STARTHROW));
    work->unk12AC = work->unk12B0 = 0;
    costTbl = lbl_1_data_C64[GwPlayer[playerNo].rank];
    masuA = masuId;
    masuB = mbMasuAttrFindLink(masuA, 0x2000);
    masuC = mbMasuAttrFindLink(masuB, 0x2000);
    mbMasuPosGet(masuA, &posA);
    mbMasuPosGet(masuB, &posB);
    statId = mbBGRead(DATANUM(DATA_capsulechar3, 0));
    if (statId != -1) {
        mbBGReadWait(statId);
    }
    motTbl[0] = DATANUM(DATA_capsulechar3, 1);
    motTbl[1] = DATANUM(DATA_capsulechar3, 3);
    motTbl[2] = DATANUM(DATA_capsulechar3, 4);
    motTbl[3] = DATANUM(DATA_capsulechar3, 5);
    motTbl[4] = -1;
    work->unk11E8 = mbObjCreate(DATANUM(DATA_capsulechar3, 0), motTbl, FALSE);
    mbObjLayerSet(work->unk11E8, 3);
    HuPrcVSleep();
    mbObjMotionSet(work->unk11E8, 1, 0x40000001);
    mbMasuPosGet(masuC, &pos);
    mbObjPosSetV(work->unk11E8, &pos);
    mbObjRotSet(work->unk11E8, 0.0f, -180.0f, 0.0f);
    HuDataDirClose(DATANUM(DATA_capsulechar3, 0));
    PSVECSubtract(&posB, &posA, &dir);
    mbPlayerMotionSet(playerNo, 4, 0);
    mbPlayerRotSet(playerNo, 0.0f, HuAtan(dir.x, dir.z), 0.0f);
    for (i = 1; i <= 30.0f; i++) {
        t = i / 30.0f;
        mbev_CapVecChase(t, &posA, &posB, &pos);
        pos.y += 2.0 * (100.0 * HuSin(180.0f * t));
        mbPlayerPosSetV(playerNo, &pos);
        HuPrcVSleep();
    }
    mbPlayerPosSetV(playerNo, &posB);
    mbPlayerMotionShiftSet(playerNo, 1, 0.0f, 8.0f, 0x40000001);
    pos.x = 0.0f;
    pos.y = 100.0f;
    pos.z = -300.0f;
    mbCameraMoveObj(work->unk11E8, NULL, &pos, -1.0f, -1.0f, 45);
    mbCameraMoveWait();
    mbAudFXPlay(0x5B3);
    mbWinCreate(2, 0x300013, 14);
    mbWinTopInsertMesSet(mbPlayerNameMesGet(playerNo), 0);
    mbWinTopWait();
    for (i = 1, num = 0; i < mbMasuNumGet(); i++) {
        if (mbCapThrowMasuCheck(i)) {
            num++;
        }
    }
    if (mbPlayerCoinGet(playerNo) < costTbl[0]) {
        mbAudFXPlay(0x5BA);
        mbWinCreate(2, 0x300016, 14);
        mbWinTopWait();
        goto end;
    }
    if (num <= 0) {
        mbAudFXPlay(0x5BA);
        mbWinCreate(2, 0x300015, 14);
        mbWinTopWait();
        goto end;
    }
    do {
        mbAudFXPlay(0x5BB);
        mbWinCreateChoice(1, 0x300014, 14, 0);
        for (i = 0, choiceNum = 0; i < 5; i++) {
            if (mbPlayerCoinGet(playerNo) < costTbl[i] || num <= i) {
                mbWinTopChoiceDisable(i);
            } else {
                choiceNum++;
            }
        }
        sprintf(numStr, "%d", choiceNum);
        mbWinTopInsertMesSet((u32)numStr, 0);
        if (costTbl[4] >= 100) {
            sprintf(coinStr[0], "%3d", costTbl[0]);
            mbWinTopInsertMesSet((u32)coinStr[0], 1);
            sprintf(coinStr[1], "%3d", costTbl[1]);
            mbWinTopInsertMesSet((u32)coinStr[1], 2);
            sprintf(coinStr[2], "%3d", costTbl[2]);
            mbWinTopInsertMesSet((u32)coinStr[2], 3);
            sprintf(coinStr[3], "%3d", costTbl[3]);
            mbWinTopInsertMesSet((u32)coinStr[3], 4);
            sprintf(coinStr[4], "%3d", costTbl[4]);
            mbWinTopInsertMesSet((u32)coinStr[4], 5);
        } else {
            sprintf(coinStr[0], "%d", costTbl[0]);
            mbWinTopInsertMesSet((u32)coinStr[0], 1);
            sprintf(coinStr[1], "%2d", costTbl[1]);
            mbWinTopInsertMesSet((u32)coinStr[1], 2);
            sprintf(coinStr[2], "%2d", costTbl[2]);
            mbWinTopInsertMesSet((u32)coinStr[2], 3);
            sprintf(coinStr[3], "%2d", costTbl[3]);
            mbWinTopInsertMesSet((u32)coinStr[3], 4);
            sprintf(coinStr[4], "%2d", costTbl[4]);
            mbWinTopInsertMesSet((u32)coinStr[4], 5);
        }
        if (GwPlayer[playerNo].comF) {
            coin = mbPlayerCoinGet(playerNo);
            if (mbMasuFind_TypeStepGet(masuId, 7) <= 10) {
                coin -= 20;
            }
            if (coin > costTbl[2]) {
                coin -= mbRandMod(10);
            }
            for (i = 0, j = -1; i < 5 && i < num; i++) {
                if (coin <= costTbl[i]) {
                    break;
                }
                j = i;
            }
            if (j >= 0) {
                mbComChoiceListDownSet(j);
            } else {
                mbComChoiceListDownSet(-1);
            }
        }
        mbWinTopWait();
        choice = mbWinTopChoiceGet();
        if (choice >= 0 && choice <= 4) {
            work->unk12B0 = choice + 1;
        } else if (choice == 5) {
            mbev_Scroll(playerNo, FALSE);
        }
    } while (choice == 5);
    if (work->unk12B0 == 0) {
        mbAudFXPlay(0x5BE);
        mbWinCreate(2, 0x300019, 14);
        mbWinTopWait();
        goto end;
    }
    mbCoinAddDispExec(playerNo, -costTbl[choice], TRUE, TRUE);
    masuList = W02Malloc(256 * sizeof(s16));
    masuList2 = W02Malloc(256 * sizeof(s16));
    memset(masuList, 0, 256 * sizeof(s16));
    memset(masuList2, 0, 256 * sizeof(s16));
    for (i = 1, num = 0; i < mbMasuNumGet(); i++) {
        if (mbCapThrowMasuCheck(i) && mbCapMasuDispTypeGet(i) == 0) {
            masuList[num] = i;
            num++;
        }
    }
    for (i = 0; i < num; i++) {
        a = i;
                b = mbRandMod(num);
                if (a != b) {
                    tmp = masuList[a];
                    masuList[a] = masuList[b];
                    masuList[b] = tmp;
                }
    }
    if (num < 5) {
        for (i = 1, num2 = 0; i < mbMasuNumGet(); i++) {
            if (mbCapThrowMasuCheck(i) && mbCapMasuDispTypeGet(i) != 0 && !mbev_CapPlayerCheck(mbCapMasuPlayerGet(i), playerNo)) {
                masuList2[num2] = i;
                num2++;
            }
        }
        if (num2 > 1) {
            for (i = 0; i < num2; i++) {
                a = i;
                b = mbRandMod(num2);
                if (a != b) {
                    tmp = masuList2[a];
                    masuList2[a] = masuList2[b];
                    masuList2[b] = tmp;
                }
            }
        }
        for (i = 0; i < num2; i++) {
            masuList[num] = masuList2[i];
            num++;
        }
    }
    if (num < 5) {
        for (i = 1, num2 = 0; i < mbMasuNumGet(); i++) {
            if (mbCapThrowMasuCheck(i) && mbCapMasuDispTypeGet(i) != 0 && mbev_CapPlayerCheck(mbCapMasuPlayerGet(i), playerNo)) {
                masuList2[num2] = i;
                num2++;
            }
        }
        if (num2 > 1) {
            for (i = 0; i < num2; i++) {
                a = i;
                b = mbRandMod(num2);
                if (a != b) {
                    tmp = masuList2[a];
                    masuList2[a] = masuList2[b];
                    masuList2[b] = tmp;
                }
            }
        }
        for (i = 0; i < num2; i++) {
            masuList[num] = masuList2[i];
            num++;
        }
    }
    for (i = 0, throwP = work->unk12B4; i < work->unk12B0 && i < num; i++, throwP++) {
        throwP->doneF = FALSE;
        throwP->playerNo = playerNo;
        throwP->masuId = masuList[i];
        throwP->maxTime = 0;
        throwP->start = lbl_1_data_CCC;
        throwP->pos = throwP->start;
        mbMasuPosGet(throwP->masuId, &throwP->end);
    }
    W02Free(masuList);
    W02Free(masuList2);
    capNum = mbCapRandomListGet(capList, 33);
    for (i = 0; i < capNum; i++) {
        a = i;
        b = mbRandMod(capNum);
        j = capList[a];
        capList[a] = capList[b];
        capList[b] = j;
    }
    obj = omAddObjEx(mbObjMan, 0x8000, 0, 0, -1, fn_1_14F9C);
    obj->work[0] = obj->work[1] = obj->work[2] = obj->work[3] = 0;
    mbAudFXPlay(0x5BC);
    mbWinCreate(2, 0x300017, 14);
    sprintf(numStr, "%d", work->unk12B0);
    mbWinTopInsertMesSet((u32)numStr, 0);
    mbWinTopWait();
    mbWipeSpecialFadeInCreate(1, 1);
    mbObjDispSet(work->unk12A8, TRUE);
    mbObjRotSet(work->unk12A8, 0.0f, 0.0f, 0.0f);
    mbObjMotionTimeSet(work->unk12A8, 0.0f);
    mbObjMotionSpeedSet(work->unk12A8, 1.0f);
    mbObjHookSet(work->unk12A8, "cpoyhook", work->unk11E8);
    mbObjMotionTimeSet(work->unk12A8, 0.0f);
    mbObjMotionSet(work->unk11E8, 2, 0x40000001);
    mbObjMotionTimeSet(work->unk11E8, 0.0f);
    mbObjPosSet(work->unk11E8, 0.0f, 0.0f, 0.0f);
    mbObjRotSet(work->unk11E8, 0.0f, 0.0f, 0.0f);
    camStack = mbCameraStackPush();
    camObjId = mbObjCreate(DATANUM(DATA_capsule, 68), NULL, FALSE);
    mbObjDispSet(camObjId, FALSE);
    mbObjPosSetV(camObjId, &lbl_1_data_CB4);
    mbCameraMoveObj(camObjId, &lbl_1_data_CC0, NULL, 3145.0f, -1.0f, -1);
    mbCameraMoveWait();
    mbWipeSpecialFadeOutCreate(1, 60);
    omVibrate(playerNo, 90, 4, 4);
    mbAudFXPlay(0x5A8);
    mbObjMotionTimeSet(work->unk12A4, 0.0f);
    mbObjMotionSpeedSet(work->unk12A4, 1.0f);
    HuPrcSleep(50);
    mbAudFXPlay(0x5A9);
    mbAudFXPlay(0x5AA);
    while (!mbObjMotionEndCheck(work->unk12A4)) {
        HuPrcVSleep();
    }
    mbAudFXPlay(0x5AB);
    angle = 0.0f;
    work->unk12B8 = FALSE;
    for (i = 0, throwP = work->unk12B4; i < work->unk12B0; i++, throwP++) {
        PSVECSubtract(&throwP->end, &throwP->start, &pos);
        target = HuAtan(pos.x, pos.z);
        rotY = fabs(mbev_CapAngleWrap(angle, target));
        time = rotY * 0.5f;
        if (time < 20) {
            time = 20;
        }
        if (time > 1) {
            mbAudFXPlay(0x5AA);
        }
        for (j = 1; j <= time; j++) {
            t = (float)j / time;
            t = HuSin(90.0f * t);
            rotY = mbev_CapAngleSumLerp(t, angle, target);
            mbObjRotSet(work->unk12A8, 0.0f, rotY, 0.0f);
            HuPrcVSleep();
        }
        angle = target;
        mbObjRotSet(work->unk12A8, 0.0f, angle, 0.0f);
        if (time > 1) {
            mbAudFXPlay(0x5AB);
        }
        Hu3DModelObjMtxGet(mbObjModelIDGet(work->unk12A4), "cpmac", mtxMac);
        Hu3DModelObjMtxGet(mbObjModelIDGet(work->unk12A8), "cpcphook", mtxHook);
        Hu3DModelObjMtxGet(mbObjModelIDGet(work->unk12A8), "cp2hook", mtxEnd);
        PSMTXConcat(mtxMac, mtxHook, mtxHook);
        PSMTXConcat(mtxMac, mtxEnd, mtxEnd);
        pos.x = mtxEnd[0][3];
        pos.y = mtxEnd[1][3];
        pos.z = mtxEnd[2][3];
        vec.x = mtxEnd[0][3] - mtxHook[0][3];
        vec.y = mtxEnd[1][3] - mtxHook[1][3];
        vec.z = mtxEnd[2][3] - mtxHook[2][3];
        if (PSVECMag(&vec) > 0.0f) {
            PSVECNormalize(&vec, &vec);
        }
        dir = vec;
        mbev_CapVecRotGet(&vec, &vec);
        vec.x += 90.0f;
        W02ThrowEffCreate(pos, vec);
        mbCameraShakeSet(30, 100.0f);
        mbAudFXPlay(0x5AC);
        omVibrate(playerNo, 20, 7, 3);
        throwP->chaseStart = pos;
        throwP->chaseEnd = pos;
        PSVECScale(&dir, &dir, 1000.0f);
        PSVECAdd(&throwP->chaseEnd, &dir, &throwP->chaseEnd);
        obj = omAddObjEx(mbObjMan, 0x8000, 0, 0, -1, fn_1_150F0);
        obj->work[0] = obj->work[2] = obj->work[3] = 0;
        obj->work[1] = i;
        HuPrcSleep(30);
    }
    mbWipeSpecialFadeInCreate(1, 1);
    work->unk12B8 = TRUE;
    work->unk1378 = TRUE;
    mbObjDispSet(work->unk12CC, FALSE);
    for (i = 0, capIdx = 0, throwP = work->unk12B4; i < work->unk12B0; i++, throwP++) {
        while (mbCapUseModeGet(capList[capIdx]) != 1 && mbCapUseModeGet(capList[capIdx]) != 2) {
            capIdx++;
            if (capIdx >= capNum) {
                capIdx = 0;
            }
        }
        while (!throwP->doneF) {
            HuPrcVSleep();
        }
        if (throwP->maxTime < 18.0f) {
            speed = 0.0f;
        } else if (throwP->maxTime < 60.0f) {
            speed = 0.4f;
        } else if (throwP->maxTime < 120.0f) {
            speed = 0.5f;
        } else if (throwP->maxTime < 180.0f) {
            speed = 0.6f;
        } else {
            speed = 0.7f;
        }
        mbCapAutoThrow(&throwP->start, &throwP->pos, &throwP->end, playerNo, throwP->masuId, capList[capIdx], throwP->maxTime, speed);
        capIdx++;
        if (capIdx >= capNum) {
            capIdx = 0;
        }
        HuPrcSleep(2);
    }
    work->unk1378 = FALSE;
    mbObjDispSet(work->unk12CC, TRUE);
    mbObjMotionTimeSet(work->unk12A4, 0.0f);
    mbObjMotionSpeedSet(work->unk12A4, 0.0f);
    mbObjHookReset(work->unk12A8);
    mbObjRotSet(work->unk12A8, 0.0f, 0.0f, 0.0f);
    mbMasuPosGet(masuC, &pos);
    mbObjPosSetV(work->unk11E8, &pos);
    mbObjRotSet(work->unk11E8, 0.0f, -180.0f, 0.0f);
    mbObjMotionSet(work->unk11E8, 3, 0x40000001);
    pos.x = 0.0f;
    pos.y = 100.0f;
    pos.z = -300.0f;
    mbCameraMoveObj(work->unk11E8, NULL, &pos, -1.0f, -1.0f, -1);
    mbCameraMoveWait();
    mbCameraStackPop(1);
    mbObjKill(camObjId);
    mbWipeSpecialFadeOutCreate(1, 60);
    mbAudFXPlay(0x5BD);
    mbWinCreate(2, 0x300018, 14);
    sprintf(numStr, "%d", work->unk12B0);
    mbWinTopInsertMesSet((u32)numStr, 0);
    mbWinTopWait();
end:
    mbWipeDissolveFadeOutTime(1);
    mbMasuPosGet(masuA, &pos);
    mbPlayerPosSetV(playerNo, &pos);
    mbPlayerRotSet(playerNo, 0.0f, 0.0f, 0.0f);
    mbPlayerColSnapPlayerSet(playerNo, TRUE);
    mbCameraPlayerViewSetFast(playerNo, 1);
    mbCameraMoveWait();
    mbObjHookReset(work->unk12A8);
    mbObjKill(work->unk11E8);
    work->unk11E8 = -1;
    mbObjDispSet(work->unk12A8, FALSE);
    W02Free(work->unk12B4);
    work->unk12B4 = NULL;
    mbWipeDissolveFadeInTime(60);
}

/* @@PART7@@ */
/* Part 7 needs these beyond part 1's HEAD and header */
#include "game/main.h"
#include "game/board/capevent.h"

void HuSprTexLoad(ANIMDATA *anim, s16 bmpNo, s16 texMapId, GXTexWrapMode wrapS, GXTexWrapMode wrapT, GXTexFilter filter);
s16 HmfInverseMtxF3X3(Mtx src, Mtx dst);

/* W02_WORK.unk12B4 points to unk12B0 of these (retail keeps the pointer in an s32 slot) */

void fn_1_14F9C(OMOBJ *obj);
void fn_1_150F0(OMOBJ *obj);
void fn_1_1557C(void);
void fn_1_1560C(void);
void fn_1_15794(void);
int fn_1_15DE4(int masuId);
int fn_1_176E4(HuVecF pos, HuVecF vel, float scale, float rotSpeed, float animSpeed, GXColor color);

#ifndef W02_RANDF
#define W02_RANDF() (0.0000000037252903f*mbRandMod(0x10000000))
#endif


void fn_1_14F9C(OMOBJ *obj)
{
    W02_STARTHROW *throwP;
    W02_WORK *work;
    HuVecF start;
    HuVecF end;
    int maxTime;
    work = lbl_1_bss_8;
    if(mbExitCheck() || obj->work[3]) {
        omDelObjEx(mbObjMan, obj);
        return;
    }
    throwP = &((W02_STARTHROW *)work->unk12B4)[work->unk12AC];
    switch(obj->work[0]) {
        case 0:
            start = throwP->start;
            end = throwP->end;
            mbCapEffThrowCreate(&start, &end);
            obj->work[0]++;
            break;
        case 1:
            if(mbCapEffThrowCheck(&start, &maxTime)) {
                throwP->doneF = TRUE;
                throwP->maxTime = maxTime;
                throwP->pos = start;
                if(++work->unk12AC >= work->unk12B0) {
                    obj->work[3] = TRUE;
                } else {
                    obj->work[0] = 0;
                }
            }
            break;
    }
}

void fn_1_150F0(OMOBJ *obj)
{
    W02_WORK *work;
    W02_STARTHROW *throwP;
    float t;
    HuVecF pos;
    HuVecF vel;
    GXColor color;
    float c;
    work = lbl_1_bss_8;
    if(mbExitCheck() || obj->work[3]) {
        omDelObjEx(mbObjMan, obj);
        return;
    }
    throwP = &((W02_STARTHROW *)work->unk12B4)[obj->work[1]];
    switch(obj->work[0]) {
        case 0:
            t = (++obj->work[2])/30.0f;
            mbev_CapVecChase(t, &throwP->chaseStart, &throwP->chaseEnd, &pos);
            vel.x = vel.y = vel.z = 0.0f;
            c = 63.0f*W02_RANDF();
            color.r = 192.0f+c;
            color.g = 192.0f+c;
            color.b = 192.0f+c;
            color.a = 192.0f+(63.0f*W02_RANDF());
            fn_1_176E4(pos, vel, 100.0f*(1.0f+(0.5f*W02_RANDF())), -0.5f+W02_RANDF(), 0.33f+(0.66f*W02_RANDF()), color);
            if(t >= 1.0f || work->unk12B8) {
                obj->work[0]++;
                obj->work[3] = TRUE;
            }
            break;
    }
}

void fn_1_154E8(void)
{
    int i;
    lbl_1_bss_4->unkE = 0;
    lbl_1_bss_4->unk5 = mbMasuMAttrListGet(0x1C0000, NULL);
    for(i=0; i<lbl_1_bss_4->unk5; i++) {
        lbl_1_bss_4->unk6[i] = i;
    }
}

void fn_1_1557C(void)
{
    s16 list[8];
    int num;
    num = mbMasuMAttrListGet(0x1C0000, list);
    lbl_1_bss_14 = list[lbl_1_bss_4->unk6[lbl_1_bss_4->unkE]];
    mbMasuTypeSet(lbl_1_bss_14, 7);
    mbStarMasuNextSet(lbl_1_bss_14);
    fn_1_1560C();
}

void fn_1_1560C(void)
{
    W02_WORK *work;
    int type;
    char name[32];
    work = lbl_1_bss_8;
    mbObjHookObjReset(lbl_1_bss_5C, "starhook1");
    mbObjHookObjReset(lbl_1_bss_5C, "starhook2");
    mbObjHookObjReset(lbl_1_bss_5C, "starhook3");
    mbObjHookObjReset(lbl_1_bss_5C, "starhook4");
    mbObjHookObjReset(lbl_1_bss_5C, "starhook5");
    mbObjHookObjReset(lbl_1_bss_5C, "starhook6");
    type = fn_1_15DE4(lbl_1_bss_14);
    if(type == 5) {
        if(lbl_1_bss_4->unk0 == 0) {
            type = 5;
        } else if(lbl_1_bss_4->unk0 == 1) {
            type = 5;
        } else if(lbl_1_bss_4->unk0 == 2) {
            type = 6;
        } else {
            type = 6;
        }
    }
    sprintf(name, "starhook%d", type);
    mbObjHookSet(lbl_1_bss_5C, name, work->unk12D0);
    mbObjDispSet(work->unk12D0, TRUE);
}

void fn_1_15794(void)
{
    HuVecF pos;
    mbMasuPosGet(lbl_1_bss_14, &pos);
    mbMasuTypeSet(lbl_1_bss_14, 1);
    if(++lbl_1_bss_4->unkE >= lbl_1_bss_4->unk5) {
        lbl_1_bss_4->unkE = 0;
    }
    fn_1_1557C();
}

void fn_1_159FC(int masuId)
{
    s16 list[8];
    int num;
    int type[8];
    int i;
    int a;
    int b;
    u8 tmp;
    int swapF;
    int k;
    int typeA;
    int typeB;
    num = mbMasuMAttrListGet(0x1C0000, list);
    for(i=0; i<lbl_1_bss_4->unk5; i++) {
        type[i] = fn_1_15DE4(list[i]);
    }
    for(i=0; i<100; i++) {
        a = mbRandMod(lbl_1_bss_4->unk5);
        b = mbRandMod(lbl_1_bss_4->unk5);
        tmp = lbl_1_bss_4->unk6[a];
        lbl_1_bss_4->unk6[a] = lbl_1_bss_4->unk6[b];
        lbl_1_bss_4->unk6[b] = tmp;
    }
    for(k=0; k<100; k++) {
        swapF = FALSE;
        for(i=0; i<lbl_1_bss_4->unk5; i++) {
            a = i%lbl_1_bss_4->unk5;
            b = mbRandMod(lbl_1_bss_4->unk5);
            tmp = lbl_1_bss_4->unk6[a];
            lbl_1_bss_4->unk6[a] = lbl_1_bss_4->unk6[b];
            lbl_1_bss_4->unk6[b] = tmp;
        }
        for(i=0; i<lbl_1_bss_4->unk5; i++) {
            a = i;
            b = i+1;
            if(b >= lbl_1_bss_4->unk5) {
                b = 0;
            }
            typeA = lbl_1_bss_4->unk6[a];
            typeB = lbl_1_bss_4->unk6[b];
            if(type[typeA] == 1 && type[typeB] == 2) {
                swapF = TRUE;
            }
            if(type[typeA] == 2 && type[typeB] == 3) {
                swapF = TRUE;
            }
            if(type[typeA] == 3 && type[typeB] == 4) {
                swapF = TRUE;
            }
            if(swapF) {
                tmp = lbl_1_bss_4->unk6[a];
                lbl_1_bss_4->unk6[a] = lbl_1_bss_4->unk6[b];
                lbl_1_bss_4->unk6[b] = tmp;
            }
        }
        if(masuId == list[lbl_1_bss_4->unk6[0]]) {
            a = 0;
            b = mbRandMod(lbl_1_bss_4->unk5-1)+1;
            tmp = lbl_1_bss_4->unk6[a];
            lbl_1_bss_4->unk6[a] = lbl_1_bss_4->unk6[b];
            lbl_1_bss_4->unk6[b] = tmp;
            swapF = TRUE;
        }
        if(!swapF) {
            break;
        }
    }
    for(i=0; i<lbl_1_bss_4->unk5; i++) {
    }
}

int fn_1_15DE4(int masuId)
{
    u32 attr = mbMasuMAttrGet(masuId) & 0x1C0000;
    if(attr == 0) {
        return -1;
    }
    return (attr >> 18) & 7;
}

/* The board's particle model (Hu3DData[].hookData of fn_1_15E30's model); ev_CapEffCreate's
   older sibling. */



#define W02_EFF_ATTR_COUNTER_RESET (1 << 0)
#define W02_EFF_ATTR_COUNTER_UPDATE (1 << 1)
#define W02_EFF_DISPATTR_ZBUF_OFF (1 << 0)
#define W02_EFF_DISPATTR_NOANIM (1 << 1)
#define W02_EFF_DISPATTR_CAMERA_ROT (1 << 2)
#define W02_EFF_DISPATTR_ROT3D (1 << 3)
#define W02_EFF_DISPATTR_ST_DONE (1 << 4)
#define W02_EFF_DISPATTR_CULL_OFF (1 << 5)

typedef struct W02EffWork_s {
    /* 0x00 */ int modelId;
    /* 0x04 */ int num;
    /* 0x08 */ u8 unk08[4];
    /* 0x0C */ ANIMDATA *anim;
} W02_EFFWORK; /* size 0x10 */

void fn_1_16300(HU3D_MODEL *modelP, Mtx *mtx);

static inline void *W02EffMalloc(u32 size, u32 num)
{
    return HuMemDirectMallocNum(HEAP_MODEL, size, num);
}

HU3D_MODELID fn_1_15E30(ANIMDATA *anim, s16 num)
{
    W02_EFFECT *effP;
    W02_EFFDATA *effDataP;
    s16 i;
    HuVec2f *st;
    HU3D_MODEL *modelP;
    HuVecF *vtx;
    HU3D_MODELID modelId;
    void *dlBuf;
    void *dlBegin;
    modelId = Hu3DHookFuncCreate(fn_1_16300);
    Hu3DModelCameraSet(modelId, HU3D_CAM0);
    modelP = &Hu3DData[modelId];
    modelP->hookData = effP = W02EffMalloc(sizeof(W02_EFFECT), modelP->mallocNo);
    effP->anim = anim;
    effP->num = num;
    effP->blendMode = HU3D_PARTICLE_BLEND_NORMAL;
    effP->dispAttr = 0;
    effP->hook = NULL;
    effP->hookMdlP = NULL;
    effP->count = 0;
    effP->attr = 0;
    effP->unk23 = 0;
    effP->prevCount = 0;
    effP->mode = effP->time = 0;
    effP->gridSt = NULL;
    effP->basePos = NULL;
    effP->data = effDataP = W02EffMalloc(num*sizeof(W02_EFFDATA), modelP->mallocNo);
    memset(effDataP, 0, num*sizeof(W02_EFFDATA));
    for(i=0; i<num; i++, effDataP++) {
        effDataP->scale = 0.0f;
        effDataP->rot.x = effDataP->rot.y = effDataP->rot.z = 0.0f;
        effDataP->animTime = 0.0f;
        effDataP->animSpeed = 1.0f;
        effDataP->pos.x = 0.0f;
        effDataP->pos.y = 0.0f;
        effDataP->pos.z = 0.0f;
        effDataP->color.r = effDataP->color.g = effDataP->color.b = effDataP->color.a = 255;
        effDataP->no = 0;
    }
    effP->vertex = vtx = W02EffMalloc(num*sizeof(HuVecF)*4, modelP->mallocNo);
    for(i=0; i<num*4; i++, vtx++) {
        vtx->x = vtx->y = vtx->z = 0.0f;
    }
    effP->st = st = W02EffMalloc(num*sizeof(HuVec2f)*4, modelP->mallocNo);
    for(i=0; i<num; i++) {
        st->x = 0.0f;
        st->y = 0.0f;
        st++;

        st->x = 1.0f;
        st->y = 0.0f;
        st++;

        st->x = 1.0f;
        st->y = 1.0f;
        st++;

        st->x = 0.0f;
        st->y = 1.0f;
        st++;
    }
    dlBegin = dlBuf = W02EffMalloc(0x10000, modelP->mallocNo);
    DCFlushRange(dlBuf, 0x10000);
    GXBeginDisplayList(dlBegin, 0x10000);
    GXBegin(GX_QUADS, GX_VTXFMT0, num*4);
    for(i=0; i<num; i++) {
        GXPosition1x16(i*4);
        GXColor1x16(i);
        GXTexCoord1x16(i*4);

        GXPosition1x16((i*4)+1);
        GXColor1x16(i);
        GXTexCoord1x16((i*4)+1);

        GXPosition1x16((i*4)+2);
        GXColor1x16(i);
        GXTexCoord1x16((i*4)+2);

        GXPosition1x16((i*4)+3);
        GXColor1x16(i);
        GXTexCoord1x16((i*4)+3);
    }
    GXEnd();
    effP->dlSize = GXEndDisplayList();
    effP->dl = W02EffMalloc(effP->dlSize, modelP->mallocNo);
    memcpy(effP->dl, dlBuf, effP->dlSize);
    DCFlushRange(effP->dl, effP->dlSize);
    HuMemDirectFree(dlBuf);
    return modelId;
}

HuVecF lbl_1_data_D44[4] = {
    { -0.5f, 0.5f, 0.0f },
    { 0.5f, 0.5f, 0.0f },
    { 0.5f, -0.5f, 0.0f },
    { -0.5f, -0.5f, 0.0f }
};

HuVec2f lbl_1_data_D74[4] = {
    { 0.0f, 0.0f },
    { 0.25f, 0.0f },
    { 0.25f, 0.25f },
    { 0.0f, 0.25f },
};

void fn_1_16300(HU3D_MODEL *modelP, Mtx *mtx)
{
    W02_EFFECT *effP;
    W02_EFFDATA *effDataP;
    HuVecF *vtx;
    HuVec2f *st;
    HuVecF *scaleVtxP;
    s16 i;
    s16 j;
    HuVecF *initVtxP;
    s16 bmpFmt;
    s16 row;
    s16 col;
    W02_EFFHOOK hook;

    Mtx mtxInv;
    Mtx mtxPos;
    Mtx mtxRotZ;
    HuVecF scaleVtx[4];
    HuVecF finalVtx[4];
    HuVecF initVtx[4];
    ROMtx basePosMtx;
    HuVecF *basePos;

    effP = modelP->hookData;
    if(effP->prevCounter != GlobalCounter || shadowModelDrawF) {
        if(effP->hookMdlP && effP->hookMdlP != modelP) {
            fn_1_16300(effP->hookMdlP, mtx);
        }
        GXLoadPosMtxImm(*mtx, GX_PNMTX0);
        GXSetNumTevStages(1);
        GXSetNumTexGens(1);
        GXSetTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY);
        GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
        if(shadowModelDrawF) {
            GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ONE, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO);
            GXSetZMode(GX_FALSE, GX_LEQUAL, GX_FALSE);
        } else {
            bmpFmt = (effP->anim->bmp->dataFmt & 0xF);
            if(bmpFmt == ANIM_BMP_I8 || bmpFmt == ANIM_BMP_I4) {
                GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ONE, GX_CC_RASC, GX_CC_ZERO);
            } else {
                GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_TEXC, GX_CC_RASC, GX_CC_ZERO);
            }
            if(effP->dispAttr & W02_EFF_DISPATTR_ZBUF_OFF) {
                GXSetZMode(GX_FALSE, GX_LEQUAL, GX_FALSE);
            } else if(modelP->attr & HU3D_ATTR_ZWRITE_OFF) {
                GXSetZMode(GX_TRUE, GX_LEQUAL, GX_TRUE);
            } else {
                GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
            }
        }
        GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_TEXA, GX_CA_RASA, GX_CA_ZERO);
        GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GXSetNumChans(1);
        GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_CLAMP, GX_AF_NONE);
        HuSprTexLoad(effP->anim, 0, GX_TEXMAP0, GX_REPEAT, GX_REPEAT, GX_LINEAR);
        GXSetAlphaCompare(GX_GEQUAL, 1, GX_AOP_AND, GX_GEQUAL, 1);
        GXSetZCompLoc(GX_FALSE);
        switch(effP->blendMode) {
            case HU3D_PARTICLE_BLEND_NORMAL:
                GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
                break;
            case HU3D_PARTICLE_BLEND_ADDCOL:
                GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_ONE, GX_LO_NOOP);
                break;
            case HU3D_PARTICLE_BLEND_INVCOL:
                GXSetBlendMode(GX_BM_BLEND, GX_BL_ZERO, GX_BL_INVSRCALPHA, GX_LO_NOOP);
                break;
        }
        if(effP->dispAttr & W02_EFF_DISPATTR_CULL_OFF) {
            GXSetCullMode(GX_CULL_NONE);
        } else {
            GXSetCullMode(GX_CULL_BACK);
        }
        if(HmfInverseMtxF3X3(*mtx, mtxInv) == FALSE) {
            PSMTXIdentity(mtxInv);
        }
        PSMTXReorder(mtxInv, basePosMtx);
        if(effP->hook) {
            hook = effP->hook;
            hook(modelP, effP, mtx);
        }
        if(effP->basePos == NULL) {
            basePos = lbl_1_data_D44;
        } else {
            basePos = effP->basePos;
        }
        effDataP = effP->data;
        vtx = effP->vertex;
        st = effP->st;
        if(effP->dispAttr & W02_EFF_DISPATTR_CAMERA_ROT) {
            PSMTXIdentity(mtxInv);
            PSMTXIdentity(*(Mtx *)(&basePosMtx));
            initVtx[0] = basePos[0];
            initVtx[1] = basePos[1];
            initVtx[2] = basePos[2];
            initVtx[3] = basePos[3];
        } else {
            /* retail passes the address of the pointer, not the table */
            PSMTXROMultVecArray(basePosMtx, (HuVecF *)&basePos, initVtx, 4);
        }
        for(i=0; i<effP->num; i++, effDataP++) {
            if(!effDataP->scale) {
                vtx->x = vtx->y = vtx->z = 0;
                vtx++;
                vtx->x = vtx->y = vtx->z = 0;
                vtx++;
                vtx->x = vtx->y = vtx->z = 0;
                vtx++;
                vtx->x = vtx->y = vtx->z = 0;
                vtx++;
            } else if(effP->dispAttr & W02_EFF_DISPATTR_ROT3D) {
                VECScale(&basePos[0], &scaleVtx[0], effDataP->scale);
                VECScale(&basePos[1], &scaleVtx[1], effDataP->scale);
                VECScale(&basePos[2], &scaleVtx[2], effDataP->scale);
                VECScale(&basePos[3], &scaleVtx[3], effDataP->scale);
                mtxRot(mtxPos, effDataP->rot.x, effDataP->rot.y, effDataP->rot.z);
                PSMTXMultVecArray(mtxPos, scaleVtx, finalVtx, 4);
                VECAdd(&finalVtx[0], &effDataP->pos, vtx++);
                VECAdd(&finalVtx[1], &effDataP->pos, vtx++);
                VECAdd(&finalVtx[2], &effDataP->pos, vtx++);
                VECAdd(&finalVtx[3], &effDataP->pos, vtx++);
            } else if(!effDataP->rot.z) {
                scaleVtxP = scaleVtx;
                initVtxP = initVtx;
                VECScale(initVtxP++, scaleVtxP, effDataP->scale);
                VECAdd(scaleVtxP++, &effDataP->pos, vtx++);
                VECScale(initVtxP++, scaleVtxP, effDataP->scale);
                VECAdd(scaleVtxP++, &effDataP->pos, vtx++);
                VECScale(initVtxP++, scaleVtxP, effDataP->scale);
                VECAdd(scaleVtxP++, &effDataP->pos, vtx++);
                VECScale(initVtxP++, scaleVtxP, effDataP->scale);
                VECAdd(scaleVtxP++, &effDataP->pos, vtx++);
            } else {
                VECScale(&basePos[0], &scaleVtx[0], effDataP->scale);
                VECScale(&basePos[1], &scaleVtx[1], effDataP->scale);
                VECScale(&basePos[2], &scaleVtx[2], effDataP->scale);
                VECScale(&basePos[3], &scaleVtx[3], effDataP->scale);
                PSMTXRotRad(mtxRotZ, 'Z', effDataP->rot.z);
                PSMTXConcat(mtxInv, mtxRotZ, mtxPos);
                PSMTXMultVecArray(mtxPos, scaleVtx, finalVtx, 4);
                VECAdd(&finalVtx[0], &effDataP->pos, vtx++);
                VECAdd(&finalVtx[1], &effDataP->pos, vtx++);
                VECAdd(&finalVtx[2], &effDataP->pos, vtx++);
                VECAdd(&finalVtx[3], &effDataP->pos, vtx++);
            }
        }
        effDataP = effP->data;
        st = effP->st;
        if(!(effP->dispAttr & W02_EFF_DISPATTR_NOANIM)) {
            if(effP->gridSt == NULL) {
                for(i=0; i<effP->num; i++, effDataP++) {
                    row = effDataP->no & 0x3;
                    col = (effDataP->no >> 2) & 0x3;
                    for(j=0; j<4; j++, st++) {
                        st->x = (0.25f*row)+lbl_1_data_D74[j].x;
                        st->y = (0.25f*col)+lbl_1_data_D74[j].y;
                    }
                }
            } else {
                for(i=0; i<effP->num; i++, effDataP++) {
                    for(j=0; j<4; j++, st++) {
                        st->x = effP->gridSt[j+(effDataP->no*4)].x;
                        st->y = effP->gridSt[j+(effDataP->no*4)].y;
                    }
                }
            }
            effP->dispAttr &= ~W02_EFF_DISPATTR_ST_DONE;
        } else if(!(effP->dispAttr & W02_EFF_DISPATTR_ST_DONE)) {
            for(i=0; i<effP->num; i++, effDataP++) {
                for(j=0; j<4; j++, st++) {
                    st->x = 4*lbl_1_data_D74[j].x;
                    st->y = 4*lbl_1_data_D74[j].y;
                }
            }
            effP->dispAttr |= W02_EFF_DISPATTR_ST_DONE;
        }
        DCFlushRangeNoSync(effP->vertex, effP->num*sizeof(HuVecF)*4);
        DCFlushRangeNoSync(effP->st, effP->num*sizeof(HuVec2f)*4);
        DCFlushRangeNoSync(effP->data, effP->num*sizeof(W02_EFFDATA));
        PPCSync();
        GXClearVtxDesc();
        GXSetVtxDesc(GX_VA_POS, GX_INDEX16);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
        GXSetArray(GX_VA_POS, effP->vertex, sizeof(HuVecF));
        GXSetVtxDesc(GX_VA_CLR0, GX_INDEX16);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
        GXSetArray(GX_VA_CLR0, &effP->data->color, sizeof(W02_EFFDATA));
        GXSetVtxDesc(GX_VA_TEX0, GX_INDEX16);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
        GXSetArray(GX_VA_TEX0, effP->st, sizeof(HuVec2f));
        GXCallDisplayList(effP->dl, effP->dlSize);
        if(shadowModelDrawF == FALSE) {
            if(!(effP->attr & W02_EFF_ATTR_COUNTER_UPDATE)) {
                effP->count++;
            }
            if(effP->prevCount != 0 && effP->prevCount <= effP->count) {
                if(effP->attr & W02_EFF_ATTR_COUNTER_RESET) {
                    effP->count = 0;
                }
                effP->count = effP->prevCount;
            }
            effP->prevCounter = GlobalCounter;
        }
    }
}

void fn_1_16E44(HU3D_MODELID modelId, HuVecF *basePos, HuVec2f *gridSt)
{
    HU3D_MODEL *modelP = &Hu3DData[modelId];
    W02_EFFECT *effP = modelP->hookData;
    effP->basePos = basePos;
    effP->gridSt = gridSt;
}

void fn_1_16E84(HU3D_MODELID modelId, int w, int h, BOOL flipF)
{
    int i;
    int j;
    W02_EFFECT *effP;
    int num;
    float invW;
    float invH;
    HU3D_MODEL *modelP;
    HuVec2f *st;
    if(w < 1) {
        w = 1;
    }
    if(h < 1) {
        h = 1;
    }
    num = w*h;
    invW = 1.0f/w;
    invH = 1.0f/h;
    modelP = &Hu3DData[modelId];
    effP = modelP->hookData;
    effP->gridSt = st = HuMemDirectMallocNum(HEAP_MODEL, num*sizeof(HuVec2f)*4, modelP->mallocNo);
    memset(st, 0, num*sizeof(HuVec2f)*4);
    for(i=0; i<h; i++) {
        for(j=0; j<w; j++) {
            if(flipF) {
                st->x = i*invW;
                st->y = j*invH;
                st++;
                st->x = (i+1)*invW;
                st->y = j*invH;
                st++;
                st->x = (i+1)*invW;
                st->y = (j+1)*invH;
                st++;
                st->x = i*invW;
                st->y = (j+1)*invH;
                st++;
            } else {
                st->x = j*invW;
                st->y = i*invH;
                st++;
                st->x = (j+1)*invW;
                st->y = i*invH;
                st++;
                st->x = (j+1)*invW;
                st->y = (i+1)*invH;
                st++;
                st->x = j*invW;
                st->y = (i+1)*invH;
                st++;
            }
        }
    }
}

void fn_1_172E8(HU3D_MODELID modelId)
{
    HU3D_MODEL *modelP = &Hu3DData[modelId];
    W02_EFFECT *effP = modelP->hookData;
    if(effP->anim != NULL) {
        HuSprAnimKill(effP->anim);
    }
    Hu3DModelKill(modelId);
}

void fn_1_17474(OMOBJ *obj);

void fn_1_1735C(void)
{
    OMOBJ *obj;
    W02_EFFWORK *work;
    ANIMDATA *anim;
    void *mem;
    W02_EFFECT *effP;
    HU3D_MODEL *modelP;
    int modelId;
    obj = lbl_1_bss_C = omAddObjEx(mbObjMan, 32768, 0, 0, -1, fn_1_17474);
    obj->data = mem = HuMemDirectMallocNum(HEAP_HEAP, sizeof(W02_EFFWORK), HU_MEMNUM_OVL);
    work = mem;
    memset(work, 0, sizeof(W02_EFFWORK));
    work->anim = anim = HuSprAnimRead(HuDataReadNum(DATANUM(DATA_capsule, 40), HU_MEMNUM_OVL));
    work->modelId = modelId = fn_1_15E30(anim, 512);
    fn_1_16E84(work->modelId, 4, 4, FALSE);
    Hu3DModelLayerSet(work->modelId, 5);
    work->num = 0;
    modelP = &Hu3DData[work->modelId];
    effP = modelP->hookData;
    effP->blendMode = HU3D_PARTICLE_BLEND_NORMAL;
}

void fn_1_17474(OMOBJ *obj)
{
    W02_EFFWORK *work;
    W02_EFFDATA *effDataP;
    W02_EFFECT *effP;
    HU3D_MODEL *modelP;
    int i;
    work = obj->data;
    if(mbExitCheck() || lbl_1_bss_C == NULL) {
        Hu3DModelKill(work->modelId);
        work->modelId = HU3D_MODELID_NONE;
        HuSprAnimKill(work->anim);
        work->anim = NULL;
        lbl_1_bss_C = NULL;
        omDelObjEx(mbObjMan, obj);
        return;
    }
    if(work->num <= 0) {
        Hu3DModelDispOff(work->modelId);
        return;
    }
    Hu3DModelDispOn(work->modelId);
    modelP = &Hu3DData[work->modelId];
    effP = modelP->hookData;
    effDataP = effP->data;
    effP->unk23 = 0;
    for(i=0; i<effP->num; i++, effDataP++) {
        if(effDataP->scale <= 0.0f) {
            continue;
        }
        effDataP->pos.x += effDataP->vel.x;
        effDataP->pos.y += effDataP->vel.y;
        effDataP->pos.z += effDataP->vel.z;
        effDataP->rot.z += effDataP->rotSpeed;
        if(effDataP->rot.z >= 360.0f) {
            effDataP->rot.z -= 360.0f;
        }
        effDataP->no = effDataP->animTime;
        effDataP->animTime += effDataP->animSpeed;
        if(effDataP->animTime >= 16.0f) {
            effDataP->no = 0;
            effDataP->time = 0;
            effDataP->scale = 0.0f;
            work->num--;
        }
    }
}

void fn_1_17688(void)
{
    lbl_1_bss_C = NULL;
}

int fn_1_1769C(void)
{
    W02_EFFWORK *work;
    if(lbl_1_bss_C == NULL) {
        return 0;
    }
    work = lbl_1_bss_C->data;
    return work->num;
}

int fn_1_176E4(HuVecF pos, HuVecF vel, float scale, float rotSpeed, float animSpeed, GXColor color)
{
    W02_EFFDATA *effDataP;
    W02_EFFECT *effP;
    W02_EFFWORK *work;
    int i;
    OMOBJ *obj;
    HU3D_MODEL *modelP;
    obj = lbl_1_bss_C;
    work = obj->data;
    modelP = &Hu3DData[work->modelId];
    effP = modelP->hookData;
    effDataP = effP->data;
    for(i=0; i<effP->num; i++, effDataP++) {
        if(effDataP->scale <= 0.0f) {
            break;
        }
    }
    if(i >= effP->num) {
        return -1;
    }
    effDataP->time = effDataP->maxTime = 0;
    effDataP->pos.x = pos.x;
    effDataP->pos.y = pos.y;
    effDataP->pos.z = pos.z;
    effDataP->vel.x = vel.x;
    effDataP->vel.y = vel.y;
    effDataP->vel.z = vel.z;
    effDataP->rotSpeed = rotSpeed;
    effDataP->scale = scale;
    effDataP->color = color;
    effDataP->rot.z = 360.0f*W02_RANDF();
    effDataP->no = 0;
    effDataP->time = 0;
    effDataP->animTime = 0.0f;
    effDataP->animSpeed = animSpeed;
    work->num++;
    return i;
}



void fn_1_17894(HuVecF *pos, HuVecF *rot, int num)
{
    int i;
    int angle;
    int c;
    HuVecF basePos;
    HuVecF vel;
    GXColor color;
    Mtx mtx;
    mtxRot(mtx, rot->x, rot->y, rot->z);
    for(i=0; i<num; i++) {
        basePos.x = pos->x;
        basePos.y = pos->y;
        basePos.z = pos->z;
        angle = (360.0f/num)*i;
        vel.x = 0.075f*(100.0f*W02SinDeg(angle))*(0.9f+(0.1f*W02_RANDF()));
        vel.y = 0.0f;
        vel.z = 0.075f*(100.0f*W02CosDeg(angle))*(0.9f+(0.1f*W02_RANDF()));
        PSMTXMultVec(mtx, &vel, &vel);
        c = 63.0f*W02_RANDF();
        color.r = c+192;
        color.g = c+192;
        color.b = c+192;
        color.a = 192.0f+(63.0f*W02_RANDF());
        fn_1_176E4(basePos, vel, 200.0f, 10.0f*(-0.5f+W02_RANDF()), 0.33f, color);
    }
}

/* @@END@@ */
