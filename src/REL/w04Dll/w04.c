/* @@HEAD@@ */
/* Retail calls these with other types than the board headers declare: hide the header
   prototypes while including, then redeclare (colours by value; results used without extsh) */
#define mbPlayerMetalColorSet mbPlayerMetalColorSet_ptr
#define mbMasuFind_TypeStepGet mbMasuFind_TypeStepGet_s16
#define mbMasuFind_MAttrStepGet mbMasuFind_MAttrStepGet_s16
#define mbPlayerMotionGet mbPlayerMotionGet_s16
#define Hu3D3Dto2D Hu3D3Dto2D_proto
#include "REL/w04Dll.h"
#include "game/audio.h"
#include "game/charman.h"
#include "game/data.h"
#include "game/esprite.h"
#include "game/frand.h"
#include "game/gamemes.h"
#include "game/hsfex.h"
#include "game/gamework.h"
#include "game/main.h"
#include "game/memory.h"
#include "game/pad.h"
#include "game/sprite.h"
#include "game/wipe.h"
#include "game/window.h"
#include "game/board/audio.h"
#include "game/board/branch.h"
#include "game/board/camera.h"
#include "game/board/capevent.h"
#include "game/board/capsule.h"
#include "game/board/coin.h"
#include "game/board/dice.h"
#include "game/board/comchoice.h"
#include "game/board/exit.h"
#include "game/board/guide.h"
#include "game/board/malloc.h"
#include "game/board/math.h"
#include "game/board/opening.h"
#include "game/board/scroll.h"
#include "game/board/shopevent.h"
#include "game/board/status.h"
#include "game/board/star.h"
#include "game/board/telop.h"
#include "game/board/window.h"
#include "game/board/wipe.h"
#undef mbPlayerMetalColorSet
#undef mbMasuFind_TypeStepGet
#undef mbMasuFind_MAttrStepGet
#undef mbPlayerMotionGet
#undef Hu3D3Dto2D
void mbPlayerMetalColorSet(GXColor shadow, GXColor hilite);
int mbMasuFind_TypeStepGet(s16 id, s16 type);
int mbMasuFind_MAttrStepGet(s16 id, u32 mAttr);
int mbPlayerMotionGet(int playerNo);
/* retail calls it unprototyped (dead result copies after the call) */
int Hu3D3Dto2D();
#include "string.h"
#include "math.h"

/* sprite.h leaves it out (WipeImage breaks with it) */
void HuSprTexLoad(ANIMDATA *anim, s16 bmpNo, s16 texMapId, GXTexWrapMode wrapS, GXTexWrapMode wrapT, GXTexFilter filter);
s16 HmfInverseMtxF3X3(Mtx src, Mtx dst);

/* snpc.h is left out: retail calls the mbObjFade* functions unprototyped (extsh on the id) */
void mbObjFadeCreate();
void mbObjFadeKill();
void mbObjFadeTexColorSet();

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

/* .bss is laid out in reverse definition order */
float *lbl_1_bss_7310;
OSTick lbl_1_bss_730C;
W04_BOARDWORK *lbl_1_bss_7308;
W04_WORK lbl_1_bss_7280;
W04_TIMECHANGE lbl_1_bss_7270;
W04_DICENPC *lbl_1_bss_726C;
s32 lbl_1_bss_7268;
ANIMDATA *lbl_1_bss_7264;
s32 lbl_1_bss_7260;
s32 lbl_1_bss_725C;
HU3D_MODELID lbl_1_bss_724C[8];
s32 lbl_1_bss_7248;
s32 lbl_1_bss_7244;
u8 lbl_1_bss_1244[0x6000];
s16 lbl_1_bss_1240;
s32 lbl_1_bss_123C;
s32 lbl_1_bss_1238;
s32 lbl_1_bss_1234;
s32 lbl_1_bss_1230;
s32 lbl_1_bss_122C;
u8 lbl_1_bss_1218[0x14];
s16 lbl_1_bss_1214;
u8 lbl_1_bss_D94[0x480];
s32 lbl_1_bss_D90;
u8 lbl_1_bss_D80[0x10];
u8 lbl_1_bss_C50[0x130];
u8 lbl_1_bss_950[0x300];
u8 lbl_1_bss_590[0x3C0];
u8 lbl_1_bss_580[0x10];
u8 lbl_1_bss_570[0x10];
u8 lbl_1_bss_420[0x150];
u8 lbl_1_bss_60[0x3C0];
u8 lbl_1_bss_58[8];
u8 lbl_1_bss_50[8];
HuVecF lbl_1_bss_44;
HuVecF lbl_1_bss_38;
u8 lbl_1_bss_8[0x30];
u8 lbl_1_bss_0[8];

/* fn_1_1738's camera paths (only through lbl_1_data_500) */
HuVecF lbl_1_data_0[5] = {
    { -1200.0f, 130.0f, 1650.0f },
    { -1200.0f, 130.0f, 1850.0f },
    { -1200.0f, 130.0f, 2050.0f },
    { -1200.0f, 102.0f, 2250.0f },
    { -1200.0f, 74.0f, 2450.0f }
};
HuVecF lbl_1_data_3C[5] = {
    { -2150.0f, 1230.0f, -2950.0f },
    { -2150.0f, 1230.0f, -2750.0f },
    { -2150.0f, 1230.0f, -2550.0f },
    { -2150.0f, 1202.0f, -2350.0f },
    { -2150.0f, 1174.0f, -2150.0f }
};
HuVecF lbl_1_data_78[5] = {
    { 1835.0f, 1680.0f, -3050.0f },
    { 1835.0f, 1680.0f, -2850.0f },
    { 1835.0f, 1680.0f, -2650.0f },
    { 1835.0f, 1652.0f, -2450.0f },
    { 1835.0f, 1624.0f, -2250.0f }
};
HuVecF lbl_1_data_B4[5] = {
    { 3214.0f, 630.0f, 980.0f },
    { 3085.0f, 630.0f, 1305.0f },
    { 2956.0f, 630.0f, 1630.0f },
    { 2690.0f, 602.0f, 1630.0f },
    { 2424.0f, 574.0f, 1630.0f }
};
/* part 2 (fn_1_5C64): a 32-point path */
HuVecF lbl_1_data_F0[32] = {
    { -2485.0f, 1675.0f, -2175.0f },
    { -2297.885f, 1675.0f, -2322.92f },
    { -2081.144f, 1675.0f, -2418.22f },
    { -1843.52f, 1675.0f, -2417.87f },
    { -1608.255f, 1675.0f, -2377.93f },
    { -1371.081f, 1675.0f, -2354.74f },
    { -1134.261f, 1675.0f, -2382.09f },
    { -896.837f, 1675.0f, -2400.25f },
    { -660.441f, 1675.0f, -2368.45f },
    { -423.039f, 1675.0f, -2346.79f },
    { -184.46f, 1675.0f, -2351.95f },
    { 54.157f, 1676.506f, -2354.62f },
    { 290.462f, 1703.149f, -2351.2f },
    { 506.48f, 1775.467f, -2376.08f },
    { 718.227f, 1859.294f, -2399.99f },
    { 956.314f, 1861.171f, -2400.0f },
    { 1167.295f, 1939.835f, -2397.44f },
    { 1392.981f, 1982.084f, -2391.89f },
    { 1618.036f, 1975.879f, -2468.55f },
    { 1840.724f, 1975.004f, -2553.74f },
    { 2076.248f, 1975.088f, -2587.77f },
    { 2308.334f, 1976.236f, -2544.29f },
    { 2373.397f, 1966.68f, -2334.18f },
    { 2295.803f, 1880.792f, -2128.38f },
    { 2123.346f, 1546.497f, -1837.03f },
    { 1967.822f, 1168.79f, -1590.32f },
    { 1819.745f, 789.411f, -1341.52f },
    { 1669.963f, 467.988f, -1026.51f },
    { 1578.404f, 315.186f, -587.08f },
    { 1556.063f, 285.211f, -113.11f },
    { 1560.252f, 324.709f, 361.85f },
    { 1500.0f, 500.0f, 800.0f },
};
HuVecF lbl_1_data_270 = { 0.0f, 0.0f, -120.0f };
char *lbl_1_data_290[2] = { "flower_h1", "flower_h2" };
char *lbl_1_data_36C[20] = {
    "tree_h_a1", "tree_h_a2", "tree_h_a3", "tree_h_a4", "tree_h_a5", "tree_h_a6", "tree_h_a7",
    "tree_h_a8", "tree_h_a9", "tree_h_a10", "tree_h_a11", "tree_h_a12", "tree_h_a13", "tree_h_a14",
    "tree_h_a15", "tree_h_a16", "tree_h_a17", "tree_h_a18", "tree_h_a19", "tree_h_a20"
};
char *lbl_1_data_3F0[5] = { "tree_h_b1", "tree_h_b2", "tree_h_b3", "tree_h_b4", "tree_h_b5" };
char *lbl_1_data_438[5] = { "tree_h_c1", "tree_h_c2", "tree_h_c3", "tree_h_c4", "tree_h_c5" };
char *lbl_1_data_45C[2] = { "sori_h1", "sori_h2" };
HuVecF lbl_1_data_464 = { -28.0f, 0.0f, 0.0f };
HuVecF lbl_1_data_470 = { 0.0f, 500.0f, 0.0f };

#define W04_RANDF() (0.0000000037252903f * mbRandMod(0x10000000))

static inline void *W04Malloc(s32 size)
{
    return HuMemDirectMallocNum(HEAP_HEAP, size, HU_MEMNUM_OVL);
}

static inline void W04Free(void *ptr)
{
    HuMemDirectFree(ptr);
}

static inline float W04SinDeg(float deg)
{
    return mbSinDeg(deg);
}

static inline float W04CosDeg(float deg)
{
    return mbCosDeg(deg);
}

/* Copies through float registers (a plain struct assignment copies words) */
static inline void W04VecCopy(HuVecF *dst, HuVecF *src)
{
    float x = src->x;
    float y = src->y;
    float z = src->z;
    dst->x = x;
    dst->y = y;
    dst->z = z;
}

/* MSL's sqrtf with plain constants (0.5 and 3.0 sit in this unit's .rodata pool) */
static inline float W04Sqrtf(float x)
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

/* Retail calls sprintf unprototyped (no crclr before the call) */
int sprintf();

/* Static helpers: CodeWarrior inlines them into later functions, compiles them here (their
   literals open .rodata) and the linker strips the unreferenced bodies. fn_1_DF78..fn_1_E64C,
   fn_1_EB1C, fn_1_EBA4 and fn_1_1001C are their emitted twins at the end of .text. */
static float W04PathLenGet2(void *func, HuVecF *a, HuVecF *b, HuVecF *c, HuVecF *d, float end)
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

static float W04PathLenGet(void *func, HuVecF *a, HuVecF *b, HuVecF *c, HuVecF *d, float end)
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

static float W04PathTimeGet(void *func, HuVecF *a, HuVecF *b, HuVecF *c, HuVecF *d, float t, float len)
{
    int step;
    float pathLen;
    float speed;
    float oldT;
    float minLen;

    minLen = 0.1f;
    step = 0;
    do {
        pathLen = W04PathLenGet2(func, a, b, c, d, t) - len;
        if (fabs(speed = ((float (*)())func)(a, b, c, d, t)) < minLen) {
            speed = 1.0f;
        }
        oldT = t;
        t -= pathLen / speed;
        step++;
    } while (t != oldT && step < 10);
    return t;
}

static float W04Hermite(float a, float b, float c, float d, float t)
{
    float invTime = 1.0f - t;
    return (d * (t * (t * t))) + ((c * (invTime * ((3.0f * t) * t))) + ((a * (invTime * (invTime * invTime))) + (b * (invTime * ((3.0f * t) * invTime)))));
}

static float W04HermiteSlope(float a, float b, float c, float d, float t)
{
    float tt = t * t;
    return ((3.0f * tt) * d) + ((c * ((-9.0f * tt) + (6.0f * t))) + ((a * (((-3.0f * tt) - (6.0f * t)) - 3.0f)) + (b * (3.0f + ((9.0f * tt) - (12.0f * t))))));
}

/* static twin of fn_1_1001C (part 4), for the jumps parts inline before it */
static void W04PlayerJumpTo(int playerNo, HuVecF *target, float rotY, float height, int time)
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
    mbObjectSetup(3, fn_1_F4, fn_1_9DC);
}

void fn_1_F4(void)
{
    W04_WORK *work = &lbl_1_bss_7280;
    int boardNo = mbBoardNoGet();
    int objNo;
    u32 i;

    HuAudSndGrpSetSet(25);
    lbl_1_bss_7308 = (W04_BOARDWORK *)GwSystem.boardWork;
    mbObjDirSet(DATA_w04, DATA_w04n);
    mbMasuInit(W04_DIR);
    mbCapThrowColCreate(W04_DATANUM(2));
    work->mapObj = mbObjCreate(W04_DATANUM(3), NULL, FALSE);
    mbObjAttrSet(work->mapObj, 0x40000001);
    objNo = 0;
    work->obj[objNo] = mbObjCreate(W04_DATANUM(4), NULL, FALSE);
    mbObjLayerSet(work->obj[objNo], 1);
    objNo++;
    work->obj[objNo] = work->shadowObj = mbObjCreate(W04_DATANUM(0x14), NULL, FALSE);
    objNo++;
    work->obj[objNo] = mbObjCreate(W04_DATANUM(9), NULL, FALSE);
    mbObjAttrSet(work->obj[objNo], 0x40000001);
    objNo++;
    work->obj[objNo] = mbObjCreate(W04_DATANUM(0xA), NULL, FALSE);
    mbObjAttrSet(work->obj[objNo], 0x40000001);
    objNo++;
    for (i = 0; i < sizeof(lbl_1_data_36C) / sizeof(lbl_1_data_36C[0]); i++) {
        work->obj[objNo] = mbObjCreate(W04_DATANUM(0x17), NULL, TRUE);
        mbObjAttrSet(work->obj[objNo], 0x40000001);
        mbObjHookSet(work->mapObj, lbl_1_data_36C[i], work->obj[objNo]);
        objNo++;
    }
    for (i = 0; i < sizeof(lbl_1_data_3F0) / sizeof(lbl_1_data_3F0[0]); i++) {
        work->obj[objNo] = mbObjCreate(W04_DATANUM(0x18), NULL, TRUE);
        mbObjAttrSet(work->obj[objNo], 0x40000001);
        mbObjHookSet(work->mapObj, lbl_1_data_3F0[i], work->obj[objNo]);
        objNo++;
    }
    for (i = 0; i < sizeof(lbl_1_data_438) / sizeof(lbl_1_data_438[0]); i++) {
        work->obj[objNo] = mbObjCreate(W04_DATANUM(0x19), NULL, TRUE);
        mbObjAttrSet(work->obj[objNo], 0x40000001);
        mbObjHookSet(work->mapObj, lbl_1_data_438[i], work->obj[objNo]);
        objNo++;
    }
    for (i = 0; i < sizeof(lbl_1_data_290) / sizeof(lbl_1_data_290[0]); i++) {
        work->obj[objNo] = mbObjCreate(W04_DATANUM(0x1A), NULL, TRUE);
        mbObjAttrSet(work->obj[objNo], 0x40000001);
        mbObjHookSet(work->mapObj, lbl_1_data_290[i], work->obj[objNo]);
        objNo++;
    }
    for (i = 0; i < sizeof(lbl_1_data_45C) / sizeof(lbl_1_data_45C[0]); i++) {
        work->obj[objNo] = mbObjCreate(W04_DATANUM(0x1B), NULL, TRUE);
        mbObjHookSet(work->mapObj, lbl_1_data_45C[i], work->obj[objNo]);
        objNo++;
    }
    mbScrollInit(W04_DATANUM(1));
    mbLightFuncSet(fn_1_EC4, fn_1_1010);
    if (mbSaveNewF) {
        memset(lbl_1_bss_7308, 0, sizeof(W04_BOARDWORK));
    }
    mbPlayerTurnInitHookSet(fn_1_DF4);
    mbPlayerTurnCloseHookSet(fn_1_E28);
    mbev_ShopExInit(W04_DATANUM(5), fn_1_1014);
    mbev_ShopBackMotCreate(W04_DATANUM(7), -1, 1, TRUE, "kanban_h");
    mbev_MasuMoveEndSet(fn_1_C04);
    mbev_MasuMoveStartSet(fn_1_BA8);
    mbOpeningInstHookSet(fn_1_A04);
    mbOpeningStarInstHookSet(NULL);
    mbOpeningViewSet(&lbl_1_data_464, &lbl_1_data_470, 6500.0f);
    mbev_MasuHatenaSet(fn_1_D3C);
    mbBranchComStarHookSet(fn_1_1140);
    mbScrollHookSet(fn_1_1338);
    mbMapCameraSet(NULL, &lbl_1_data_270, 14600.0f);
    mbMapHookSet(fn_1_1388);
    mbev_NextTimeSet(fn_1_143C);
    omAddObjEx(mbObjMan, 0x200C, 0, 0, -1, fn_1_B5C);
    fn_1_1D74();
    fn_1_495C();
    fn_1_4C48();
    fn_1_5B14();
    fn_1_707C();
    fn_1_AC0C();
    fn_1_D3EC();
    fn_1_D4F8();
    fn_1_D674();
    fn_1_DA4C();
    fn_1_DB84();
    fn_1_DDB8();
    HuDataDirClose(W04_DIR);
}

void fn_1_9DC(void)
{
    fn_1_215C();
    fn_1_4ACC();
    fn_1_4EA8();
}

void fn_1_A04(void)
{
    static const HuVecF rot = { -30.0f, 0.0f, 0.0f };
    s16 winId;
    s16 masuId;
    s16 linkId;

    mbCameraStackPush();
    winId = mbWinCreate(2, 0x320015, mbGuideSpeakerNoGet());
    mbWinWait(winId);
    winId = mbWinCreate(2, 0x320016, mbGuideSpeakerNoGet());
    mbWinWait(winId);
    mbWipeDissolveFadeOut();
    masuId = mbMasuFind_MAttrIdGet(-1, 0x380);
    linkId = mbMasuAttrFindLink(masuId, 0x2000);
    mbCameraMoveMasu(linkId, &rot, NULL, 3700.0f, -1.0f, -1);
    mbCameraMoveWait();
    mbWipeDissolveFadeIn();
    winId = mbWinCreate(2, 0x320017, mbGuideSpeakerNoGet());
    mbWinWait(winId);
    winId = mbWinCreate(2, 0x320018, mbGuideSpeakerNoGet());
    mbWinWait(winId);
    winId = mbWinCreate(2, 0x320019, mbGuideSpeakerNoGet());
    mbWinWait(winId);
    mbWipeDissolveFadeOut();
    mbCameraStackPop(-1);
    mbWipeDissolveFadeIn();
}

void fn_1_B5C(OMOBJ *obj)
{
    if (mbExitCheck()) {
        omDelObjEx(HuPrcCurrentGet(), obj);
    } else {
        fn_1_4F6C();
        fn_1_D618();
        fn_1_DEDC();
        fn_1_DD1C();
    }
}

int fn_1_BA8(int playerNo, s16 masuId)
{
    u32 mAttr = mbMasuMAttrGet(masuId);

    if (mAttr & 0x400) {
        fn_1_D5B0();
    }
    if (mAttr & 0x4000) {
        fn_1_DE74(0);
    }
    return 0;
}

int fn_1_C04(int playerNo, s16 masuId)
{
    u32 mAttr = mbMasuMAttrGet(masuId);

    if (mAttr & 0x380) {
        return fn_1_21EC(playerNo, masuId, mbev_MasuBitGet(mAttr, 0x380) - 1);
    }
    if (mAttr & 0x3800) {
        fn_1_DB18(mbev_MasuBitGet(mAttr, 0x3800) - 1);
    }
    if ((mAttr & 0x10) && GwSystem.curTime && !GwPlayer[playerNo].comF && !lbl_1_bss_7308->unk4_7) {
        fn_1_4B54(playerNo, masuId);
    }
    if (mAttr & 0x18000) {
        fn_1_DC8C(mbev_MasuBitGet(mAttr, 0x18000) - 1);
    }
    return 0;
}

int fn_1_D3C(int playerNo, s16 masuId)
{
    u32 mAttr = mbMasuMAttrGet(masuId);

    if (mAttr & 0x2) {
        fn_1_5C64(playerNo, masuId);
        return 0;
    } else if (mAttr & 0x8) {
        if (GwSystem.curTime) {
            fn_1_709C(playerNo, masuId);
        } else {
            fn_1_AC10(playerNo, masuId);
        }
        return 0;
    } else {
        return 1;
    }
}

void fn_1_DF4(int playerNo)
{
    fn_1_5AF4(1.0f);
    fn_1_5B04(TRUE);
}

void fn_1_E28(int playerNo)
{
    W04_WORK *work = &lbl_1_bss_7280;
    HU3D_LIGHT *light = Hu3DGlobalLight;
    int i;

    for (i = 0; i < 4; i++) {
        mbObjShadowReset(mbPlayerObjIDGet(i));
    }
    light->color.r = work->lightColor.r;
    light->color.g = work->lightColor.g;
    light->color.b = work->lightColor.b;
    mbObjShadowMapReset(lbl_1_bss_7280.shadowObj);
    fn_1_5B04(TRUE);
    mbMasuPlayerFadeSet(FALSE);
}

void fn_1_EC4(void)
{
    W04_WORK *work = &lbl_1_bss_7280;
    HU3D_LIGHT *light = Hu3DGlobalLight;
    int i;
    int playerNo;
    int handicap;

    if (mbSaveNewF) {
        if (!GWTeamGet()) {
            for (i = 0; i < 4; i++) {
                handicap = GwPlayer[i].handicap;
                mbPlayerStarSet(i, handicap + 5);
            }
        } else {
            for (i = 0; i < 2; i++) {
                playerNo = mbPlayerTeamFindPlayer(i, 0);
                handicap = GwPlayer[playerNo].handicap;
                mbPlayerStarSet(playerNo, handicap + 10);
            }
        }
    }
    Hu3DBGColorSet(255, 255, 255);
    Hu3DModelLightInfoSet(mbObjModelIDGet(work->mapObj), 1);
    Hu3DFogSet(5000.0f, 70000.0f, 200, 200, 200);
    work->lightColor.r = light->color.r;
    work->lightColor.g = light->color.g;
    work->lightColor.b = light->color.b;
}

void fn_1_1010(void)
{
}

void fn_1_1014(int objId)
{
    MBOBJID newObj;
    HuVecF pos;
    HuVecF rot;

    newObj = mbObjCreate(W04_DATANUM(6), NULL, TRUE);
    mbObjPosGet(objId, &pos);
    mbObjRotGet(objId, &rot);
    mbObjPosSetV(newObj, &pos);
    mbObjRotSetV(newObj, &rot);
    newObj = mbObjCreate(W04_DATANUM(8), NULL, TRUE);
    mbObjAttrSet(newObj, 0x40000001);
    mbObjHookSet(objId, "smoke_f1", newObj);
    mbObjLayerSet(objId, 3);
    mbObjCullRadiusSet(objId, 400.0f);
}

s32 lbl_1_data_490[4] = { 7, 9, 11, 13 };

int fn_1_1140(int playerNo, int linkNum, s16 *linkTbl, BOOL partyF)
{
    int i;
    s16 starNo;
    u32 mAttr;
    int minStep;
    s16 masuId;
    s16 targetId;
    int step;
    s16 otherId;
    int dist;

    minStep = 9999;
    if (partyF) {
        for (i = 0; i < linkNum; i++) {
            mAttr = mbMasuMAttrGet(linkTbl[i]);
            if (mAttr & 0x40) {
                return i;
            }
        }
        return 0;
    }
    starNo = -1;
    for (i = 0; i < linkNum; i++) {
        mAttr = mbMasuMAttrGet(linkTbl[i]);
        if (mAttr & 0x40) {
            starNo = i;
        }
    }
    if (starNo < 0) {
        return mbRandMod(linkNum);
    }
    masuId = GwPlayer[playerNo].masuId;
    targetId = fn_1_28EC(masuId, GwPlayer[playerNo].moveNum);
    step = mbMasuFind_MAttrStepGet(masuId, 0x380);
    if (step > GwPlayer[playerNo].moveNum) {
        return starNo;
    }
    for (i = 0; i < 4; i++) {
        if (i != playerNo) {
            otherId = GwPlayer[i].masuId;
            dist = mbMasuFind_IdStepGet(otherId, targetId);
            if (dist < minStep) {
                minStep = dist;
            }
        }
    }
    if (minStep < lbl_1_data_490[GwPlayer[playerNo].comDif]) {
        for (i = 0; i < linkNum; i++) {
            if (starNo != i) {
                return i;
            }
        }
    }
    return starNo;
}

void fn_1_1338(BOOL inF)
{
    if (inF) {
        fn_1_5AF4(0.5f);
    } else {
        fn_1_5AF4(1.0f);
    }
}

void fn_1_1388(BOOL mapF)
{
    int i;
    int num;
    s16 list[20];

    if (mapF) {
        fn_1_5B04(FALSE);
        Hu3DFogClear();
        num = mbMasuMAttrListGet(0x380, list);
        for (i = 0; i < num; i++) {
            mbMapSprAdd(20, list[i]);
        }
    } else {
        fn_1_5B04(TRUE);
        Hu3DFogSet(5000.0f, 70000.0f, 200, 200, 200);
    }
}

void fn_1_143C(void)
{
    W04_TIMECHANGE *work = &lbl_1_bss_7270;
    int i;
    MBOBJID objId;
    s16 winId;
    HUPROCESS *proc;
    HuVecF pos;

    for (i = 0; i < 4; i++) {
        mbPlayerDispSet(i, FALSE);
    }
    memset(work, 0, sizeof(W04_TIMECHANGE));
    proc = HuPrcChildCreate(fn_1_1738, 0x2007, 0x8000, 0, mbMainProc);
    work->anim = HuSprAnimRead(HuDataSelHeapReadNum(mbBoardDataNumGet(0x5005E), HU_MEMNUM_OVL, HEAP_MODEL));
    HuSprAnimLock(work->anim);
    work->particleId = mbParticleCreate(work->anim, 30);
    Hu3DModelLayerSet(work->particleId, 5);
    mbParticleAttrSet(work->particleId, 8);
    mbParticleBlendModeSet(work->particleId, 1);
    mbParticleHookSet(work->particleId, fn_1_19EC);
    Hu3DModelAttrSet(work->particleId, HU3D_ATTR_DISPOFF);
    winId = -1;
    if (GwSystem.curTime == 0) {
        for (i = 0; i < 3; i++) {
            objId = fn_1_4B28(i);
            mbObjPosGet(objId, &pos);
            mbObjFadeCreate(objId, &pos);
            mbObjFadeTexColorSet(objId, 0x80, 0x80, 0x80, 1.0f);
            mbObjDispSet(objId, TRUE);
        }
    }
    do {
        if (work->startF) {
            if (winId < 0) {
                winId = mbWinCreateHelp(0x26000C);
                mbWinPosSet(winId, 228, 408);
            }
            for (i = 0; i < 4; i++) {
                if (!GwPlayer[i].comF && (HuPadBtnDown[GwPlayer[i].padNo] & PAD_BUTTON_START)) {
                    HuPrcKill(proc);
                    work->endF = TRUE;
                    break;
                }
            }
        }
        HuPrcVSleep();
    } while (!work->endF);
    mbWipeWait();
    if (!WipeCheckIn()) {
        mbWipeFadeOut();
    }
    if (GwSystem.curTime == 0) {
        for (i = 0; i < 3; i++) {
            objId = fn_1_4B28(i);
            mbObjFadeKill(objId);
            mbObjDispSet(objId, FALSE);
        }
    }
    mbWinKill(winId);
    mbParticleKill(work->particleId);
    HuSprAnimKill(work->anim);
    for (i = 0; i < 4; i++) {
        mbPlayerDispSet(i, TRUE);
    }
}

HuVecF lbl_1_data_4A0[3][2] = {
    { { -50.0f, 15.0f, 0.0f }, { -20.0f, 0.0f, 0.0f } },
    { { -30.0f, -10.0f, 0.0f }, { -20.0f, 0.0f, 0.0f } },
    { { -60.0f, 15.0f, 0.0f }, { -20.0f, 0.0f, 0.0f } }
};
float lbl_1_data_4E8[3][2] = { { 5000.0f, 2000.0f }, { 3000.0f, 2000.0f }, { 2500.0f, 2000.0f } };
/* unreferenced: the paths at the top of .data and their lengths */
HuVecF *lbl_1_data_500[4] = { lbl_1_data_0, lbl_1_data_3C, lbl_1_data_78, lbl_1_data_B4 };
s32 lbl_1_data_510[4] = { 5, 5, 5, 5 };

void fn_1_1738(void)
{
    W04_TIMECHANGE *work = &lbl_1_bss_7270;
    MBPARTICLE *particleP;
    int i;
    MBOBJID objId;
    int j;
    float t;
    HuVecF pos;
    HuVecF objPos;

    particleP = Hu3DData[work->particleId].hookData;
    pos.x = 0.0f;
    pos.y = 300.0f;
    pos.z = -250.0f;
    mbCameraMovePos(&pos, NULL, NULL, 5000.0f, -1.0f, 1);
    mbCameraMoveWait();
    mbWipeFadeIn();
    mbTelopTimeChangeCreate();
    while (mbTelopTimeChangeCheck()) {
        HuPrcVSleep();
    }
    mbWipeFadeOut();
    work->startF = TRUE;
    for (i = 0; i < 3; i++) {
        objId = fn_1_4B28(i);
        mbObjPosGet(objId, &objPos);
        pos.x = objPos.x;
        pos.y = 1000.0f + objPos.y;
        pos.z = objPos.z;
        mbCameraMovePos(&pos, &lbl_1_data_4A0[i][0], NULL, lbl_1_data_4E8[i][0], -1.0f, 1);
        HuPrcVSleep();
        pos.y -= 1000.0f;
        mbCameraMovePos(&pos, &lbl_1_data_4A0[i][1], NULL, lbl_1_data_4E8[i][1], -1.0f, 240);
        mbCameraCurveTypeSet(1);
        mbWipeFadeIn();
        if (GwSystem.curTime == 0) {
            Hu3DModelPosSetV(work->particleId, &objPos);
            Hu3DModelAttrReset(work->particleId, HU3D_ATTR_DISPOFF);
            particleP->unk00 = 0;
            for (j = 0; j <= 180u; j++) {
                t = j / 180.0f;
                mbObjPosSet(objId, objPos.x, objPos.y - 300.0f * t, objPos.z);
                HuPrcVSleep();
            }
        } else {
            HuPrcSleep(180);
        }
        mbWipeFadeOut();
    }
    work->endF = TRUE;
    HuPrcEnd();
}

void fn_1_19EC(HU3D_MODEL *modelP, MBPARTICLE *particleP, Mtx mtx)
{
    MBPARTICLEDATA *data;
    int i;
    int num;
    GXColor color = { 0x80, 0x80, 0x80, 0x80 };

    if (particleP->unk00 == 0) {
        data = particleP->data;
        for (i = 0; i < particleP->num; i++, data++) {
            data->pos.x = 150.0f * frandf() - 75.0f;
            data->pos.y = 0.0f;
            data->pos.z = 150.0f * frandf() - 75.0f;
            data->vel.x = 0.0f;
            data->vel.y = 400.0f + 400.0f * frandf();
            data->vel.z = 0.0f;
            data->scale = 100.0f + 50.0f * frandf();
            data->animTime = 0.0f;
            data->animSpeed = 0.5f;
            data->animNo = 0;
            data->dispF = FALSE;
            data->pauseF = TRUE;
            data->time = 1.0f + 60.0f * frandf();
            data->color = color;
        }
        particleP->unk00 = 1;
        particleP->count = 0;
    }
    num = 0;
    data = particleP->data;
    for (i = 0; i < particleP->num; i++, data++) {
        if (data->time) {
            if (--data->time == 0) {
                data->dispF = TRUE;
                data->pauseF = FALSE;
            }
            num++;
        } else {
            if (data->pauseF) {
                if (particleP->count > 168) {
                    continue;
                }
                data->pos.x = 150.0f * frandf() - 75.0f;
                data->pos.y = 0.0f;
                data->pos.z = 150.0f * frandf() - 75.0f;
                data->animTime = 0.0f;
                data->animSpeed = 0.5f;
                data->animNo = 0;
                data->dispF = TRUE;
                data->pauseF = FALSE;
            }
            data->pos.x += 0.016666668f * data->vel.x;
            data->pos.y += 0.016666668f * data->vel.y;
            data->pos.z += 0.016666668f * data->vel.z;
            num++;
        }
    }
    if (num == 0) {
        Hu3DModelAttrSet(particleP->modelId, HU3D_ATTR_DISPOFF);
    }
}

int lbl_1_data_520[3] = { DATANUM(DATA_w04, 0x21), DATANUM(DATA_w04, 0x22), -1 };
int lbl_1_data_52C[3] = { DATANUM(DATA_w04n, 0x21), DATANUM(DATA_w04n, 0x22), -1 };

void fn_1_1D74(void)
{
    W04_DICENPC *npc;
    int i;
    u32 mAttr;
    HuVecF masuPos;
    HuVecF linkPos;
    HuVecF dir;

    lbl_1_bss_7268 = mbMasuMAttrListGet(0x380, NULL);
    npc = lbl_1_bss_726C = mbMalloc(lbl_1_bss_7268 * sizeof(W04_DICENPC));
    for (i = 0; i < lbl_1_bss_7268; i++, npc++) {
        if (GwSystem.curTime == 0) {
            npc->objId = mbObjCreate(W04_DATANUM(0x20), lbl_1_data_520, FALSE);
        } else {
            npc->objId = mbObjCreate(W04_DATANUM(0x20), lbl_1_data_52C, FALSE);
        }
        mbObjDispSet(npc->objId, FALSE);
        mbObjMotionSet(npc->objId, 1, 0x40000001);
        npc->baseObjId = mbObjCreate(W04_DATANUM(0xC), NULL, TRUE);
        npc->effObjId = mbObjCreate(W04_DATANUM(0x27), NULL, TRUE);
        mbObjDispSet(npc->effObjId, FALSE);
        npc->capObjId = mbCapObjCreate(30, 0);
        mbObjDispSet(npc->capObjId, FALSE);
        mAttr = mbev_MasuAttrGet(i + 1, 0x380);
        npc->masuId = mbMasuFind_MAttrMatchIdGet(-1, mAttr, 0x380);
        mbMasuPosGet(npc->masuId, &masuPos);
        npc->linkMasuId = mbMasuAttrFindLink(npc->masuId, 0x2000);
        mbMasuPosGet(npc->linkMasuId, &linkPos);
        mbObjPosSet(npc->objId, linkPos.x, 30.000002f + linkPos.y, linkPos.z);
        mbObjPosSetV(npc->baseObjId, &linkPos);
        PSVECSubtract(&masuPos, &linkPos, &dir);
        npc->rotY = HuAtan(dir.x, dir.z);
        mbObjRotYSet(npc->objId, npc->rotY);
        mbObjRotYSet(npc->baseObjId, npc->rotY);
        npc->no = i;
        npc->playerNo = -1;
        npc->unk20 = -1;
    }
    lbl_1_bss_7264 = HuSprAnimRead(HuDataSelHeapReadNum(mbBoardDataNumGet(0x5005E), HU_MEMNUM_OVL, HEAP_MODEL));
    HuSprAnimLock(lbl_1_bss_7264);
    for (i = 0; i < 8; i++) {
        lbl_1_bss_724C[i] = mbParticleCreate(lbl_1_bss_7264, 20);
        Hu3DModelLayerSet(lbl_1_bss_724C[i], 5);
        mbParticleAttrSet(lbl_1_bss_724C[i], 8);
        mbParticleHookSet(lbl_1_bss_724C[i], fn_1_44B8);
        Hu3DModelAttrSet(lbl_1_bss_724C[i], HU3D_ATTR_DISPOFF);
    }
}

void fn_1_215C(void)
{
    if (lbl_1_bss_726C != NULL) {
        W04Free(lbl_1_bss_726C);
        lbl_1_bss_726C = NULL;
    }
    if (lbl_1_bss_7264 != NULL) {
        HuSprAnimKill(lbl_1_bss_7264);
        lbl_1_bss_7264 = NULL;
    }
}

s32 lbl_1_data_538[3] = { 15, 19, 20 };
s32 lbl_1_data_544[3] = { 10, 20, 30 };
s32 lbl_1_data_550[3] = { 7, 14, 21 };

int fn_1_21EC(int playerNo, s16 masuId, int no)
{
    W04_DICENPC *npc;
    MBPLAYERWORK *playerWork;
    HuVecF ofs = { 0.0f, 300.0f, 0.0f };
    s16 winId;
    int choice;
    int i;
    int level;
    int value;
    int diceType;
    int cost;
    int comNum;
    HuVec2f center;
    HuVecF pos;
    char str[16];

    npc = &lbl_1_bss_726C[no];
    playerWork = mbPlayerWorkGet(playerNo);
    mbPlayerRotateStart(playerNo, 180.0f + npc->rotY, 15);
    while (!mbPlayerRotateCheck(playerNo)) {
        HuPrcVSleep();
    }
    if (GwSystem.curTime == 0) {
        if (mbPlayerCoinGet(playerNo) < 20) {
            winId = mbWinCreate(2, 0x320001, -1);
            mbWinWait(winId);
            return FALSE;
        }
    } else {
        if (mbPlayerCoinGet(playerNo) < 10) {
            winId = mbWinCreate(2, 0x320002, -1);
            mbWinWait(winId);
            return FALSE;
        }
    }
    if (GwSystem.curTime == 0) {
        level = 0;
    } else {
        level = 0;
        for (i = 0; i < 3; i++) {
            if (lbl_1_data_544[i] > mbPlayerCoinGet(playerNo)) {
                break;
            }
            level = i;
        }
    }
    do {
        winId = mbWinCreateChoice(2, 0x320000, 0x16, 0);
        mbWinCenterGet(winId, &center);
        mbWinChoiceGet(winId);
        mbWinPosSet(winId, center.x, 288);
        mbAudFXPlay(1001);
        if (GwPlayer[playerNo].comF) {
            comNum = fn_1_2748(playerNo, masuId);
            if (comNum >= 0 && comNum <= lbl_1_data_550[level]) {
                mbComChoiceUpSet();
            } else {
                mbComChoiceDownSet();
            }
        }
        mbWinWait(winId);
        choice = mbWinChoiceGet(winId);
        if (choice == 2) {
            mbMoveNumDispSet(playerNo, FALSE);
            mbev_Scroll(playerNo, FALSE);
            mbMoveNumDispSet(playerNo, TRUE);
        }
    } while (choice == 2);
    if (choice < 0 || choice == 1) {
        return FALSE;
    }
    mbMoveNumDispSet(playerNo, FALSE);
    if (GwSystem.curTime == 0) {
        winId = mbWinCreateChoice(1, 0x320005, 0x16, 0);
    } else {
        winId = mbWinCreateChoice(1, 0x320006, 0x16, 0);
        for (i = level + 1; i < 3; i++) {
            mbWinChoiceDisable(winId, i);
        }
    }
    mbWinChoiceGet(winId);
    if (GwPlayer[playerNo].comF) {
        mbComChoiceListDownSet(level);
    }
    mbWinWait(winId);
    choice = mbWinChoiceGet(winId);
    if (GwSystem.curTime == 0) {
        if (choice < 0 || choice == 1) {
            mbMoveNumDispSet(playerNo, TRUE);
            return FALSE;
        }
        diceType = 15;
        cost = 20;
    } else {
        if (choice < 0 || choice == 3) {
            mbMoveNumDispSet(playerNo, TRUE);
            return FALSE;
        }
        diceType = lbl_1_data_538[choice];
        cost = lbl_1_data_544[choice];
    }
    mbCoinAddProcExec(playerNo, -cost, -1, TRUE);
    mbCameraPlayerViewSet(playerNo, 0);
    mbPlayerRotateStart(playerNo, 0, 18);
    mbCameraMoveWait();
    while (!mbPlayerRotateCheck(playerNo)) {
        HuPrcVSleep();
    }
    value = mbDiceProcExec(playerNo, diceType, NULL, NULL, TRUE, TRUE, NULL, TRUE);
    mbDiceNumKill(playerNo);
    mbPlayerPosGet(playerNo, &pos);
    npc->diceNumObj = mbDiceSNpcNumObjCreate(&pos, &ofs, value, 0, 1);
    winId = mbWinCreate(2, 0x320007, 0x16);
    sprintf(str, "%d", value);
    mbWinInsertMesSet(winId, MESSNUM_PTR(str), 0);
    mbAudFXPlay(1001);
    mbWinWait(winId);
    mbCameraPlayerViewSet(playerNo, 2);
    mbCameraMoveWait();
    npc->playerNo = playerNo;
    fn_1_29F4(npc, value);
    mbDiceSNpcNumKill(npc->diceNumObj);
    GwPlayer[playerNo].moveNum = 0;
    return TRUE;
}

int fn_1_2748(int playerNo, s16 masuId)
{
    int i;
    s16 curId;
    int step;

    step = 0;
    curId = masuId;
    do {
        curId = fn_1_2810(curId);
        if (mbMasuDispCheck(curId)) {
            step++;
        }
        for (i = 0; i < 4; i++) {
            if (i != playerNo && curId == GwPlayer[i].masuId) {
                return step;
            }
        }
    } while (curId != masuId);
    return -1;
}

s16 fn_1_2810(s16 masuId)
{
    int i;
    s16 nextId;
    u32 mAttr;
    int num;
    u16 attr;
    s16 linkTbl[MASU_LINK_MAX];

    nextId = -1;
    num = mbMasuLinkTblGet(masuId, linkTbl);
    for (i = 0; i < num; i++) {
        attr = mbMasuAttrGet(linkTbl[i]);
        mAttr = mbMasuMAttrGet(linkTbl[i]);
        if (!(attr & mbBranchAttrGet()) && !(mAttr & mbBranchMAttrGet())) {
            if (mAttr & 0x40) {
                return linkTbl[i];
            }
            if (nextId < 0) {
                nextId = linkTbl[i];
            }
        }
    }
    return nextId;
}

s16 fn_1_28EC(s16 masuId, int num)
{
    while (num != 0) {
        masuId = fn_1_2810(masuId);
        if (mbMasuDispCheck(masuId)) {
            num--;
        }
    }
    return masuId;
}

HuVecF lbl_1_data_560 = { -35.0f, 0.0f, 0.0f };

void fn_1_29F4(W04_DICENPC *npc, int num)
{
    int playerNo;
    HUPROCESS *proc;
    s16 masuId;
    s16 nextId;
    s16 motId;
    s16 winId;
    u32 i;
    HUPROCESS *liftProc;
    HUPROCESS *numProc;
    float t;
    float rotY;
    float ofsY;
    HuVecF masuPos;
    HuVecF linkPos;
    HuVecF hookPos;
    HuVecF playerPos;
    HuVecF numOfs;
    HuVecF ofs;
    HuVecF objPos;
    HuVecF masuRot;
    HuVecF pos;
    char str[16];

    playerNo = npc->playerNo;
    proc = HuPrcCurrentGet();
    GwPlayer[playerNo].masuIdNext = fn_1_28EC(npc->masuId, num);
    HuPrcVSleep();
    while (!mbPlayerColCheck()) {
        HuPrcVSleep();
    }
    motId = mbPlayerMotionCreate(playerNo, DATANUM(0x93, 0x42));
    mbMasuPosGet(npc->masuId, &masuPos);
    mbMasuPosGet(npc->linkMasuId, &linkPos);
    mbObjPosSet(npc->objId, linkPos.x, 30.000002f + linkPos.y, linkPos.z);
    Hu3DModelObjPosGet(mbObjModelIDGet(npc->objId), "itemhook_C", &hookPos);
    mbPlayerMotionShiftSet(playerNo, 4, 0.0f, 8.0f, 0);
    mbObjMotionSet(npc->objId, 2, 0x40000001);
    mbPlayerPosGet(playerNo, &playerPos);
    rotY = mbPlayerRotYGet(playerNo);
    mbDiceSNpcNumOfsGet(npc->diceNumObj, &numOfs);
    mbObjDispSet(npc->objId, TRUE);
    liftProc = HuPrcChildCreate(fn_1_438C, proc->prio, 0x4000, 0, mbMainProc);
    liftProc->property = npc;
    for (i = 0; i <= 30u; i++) {
        t = (int)(i + 5) / 30.0f;
        if (t > 1.0f) {
            t = 1.0f;
        }
        if (i == 24u) {
            mbPlayerMotionShiftSet(playerNo, motId, 0.0f, 8.0f, 0x40000001);
        }
        ofsY = 30.000002f * mbCosDeg(90.0f * t);
        pos.x = linkPos.x + t * (masuPos.x - linkPos.x);
        pos.y = ofsY + (linkPos.y + t * (masuPos.y - linkPos.y));
        pos.z = linkPos.z + t * (masuPos.z - linkPos.z);
        mbObjPosSet(npc->objId, pos.x, pos.y, pos.z);
        t = (int)i / 30.0f;
        pos.y = playerPos.y + t * (hookPos.y - playerPos.y) + 100.0f * (3.0f * mbSinDeg(180.0f * t));
        mbPlayerPosSet(playerNo, playerPos.x, pos.y, playerPos.z);
        mbPlayerRotYSet(playerNo, mbAngleLerp(rotY, npc->rotY, t));
        ofs.x = numOfs.x;
        ofs.y = numOfs.y + 100.0f * (2.0f * t);
        ofs.z = numOfs.z;
        mbDiceSNpcNumOfsSet(npc->diceNumObj, &ofs);
        HuPrcVSleep();
    }
    mbCameraFocusObjSet(npc->objId);
    mbCameraOffsetSet(0.0f, 150.0f, 0.0f);
    mbPlayerPosSet(playerNo, 0.0f, 0.0f, 0.0f);
    mbPlayerRotSet(playerNo, 0.0f, 0.0f, 0.0f);
    mbPlayerScaleSet(playerNo, 1.0f, 1.0f, 1.0f);
    mbObjHookSet(npc->objId, "itemhook_C", mbPlayerObjIDGet(playerNo));
    numProc = HuPrcChildCreate(fn_1_47BC, proc->prio, 0x4000, 0, mbMainProc);
    numProc->property = npc;
    npc->unk1C = 0;
    lbl_1_bss_7260 = 0;
    lbl_1_bss_725C = 0;
    masuId = npc->masuId;
    while (num != 0) {
        nextId = fn_1_2810(masuId);
        fn_1_3618(npc, masuId, nextId);
        masuId = nextId;
        if (mbMasuDispCheck(masuId)) {
            num--;
        }
        mbDiceSNpcNumSet(npc->diceNumObj, num);
    }
    mbDiceSNpcNumDispSet(npc->diceNumObj, FALSE);
    mbObjMotionSet(npc->objId, 1, 0x40000001);
    rotY = mbObjRotYGet(npc->objId);
    for (i = 0; i <= 12u; i++) {
        t = (int)i / 12.0f;
        mbObjRotYSet(npc->objId, mbAngleEaseOut(rotY, 0.0f, t));
        HuPrcVSleep();
    }
    mbObjHookReset(npc->objId);
    Hu3DModelObjPosGet(mbObjModelIDGet(npc->objId), "itemhook_C", &pos);
    mbPlayerPosSetV(playerNo, &pos);
    mbPlayerRotYSet(playerNo, mbObjRotYGet(npc->objId));
    if (npc->unk1C == 0) {
        winId = mbWinCreate(2, 0x320004, 0x16);
        mbAudFXPlay(1001);
    } else {
        winId = mbWinCreate(2, 0x320003, 0x16);
        sprintf(str, "%d", npc->unk1C);
        mbWinInsertMesSet(winId, MESSNUM_PTR(str), 0);
        mbAudFXPlay(1001);
    }
    mbWinWait(winId);
    mbCameraMovePlayer(playerNo, &lbl_1_data_560, NULL, 1600.0f, -1.0f, 30);
    mbCameraMoveWait();
    if (npc->unk1C) {
        mbPlayerMotionShiftSet(playerNo, 7, 0.0f, 8.0f, 0);
        CharFXPlay(GwPlayer[playerNo].charNo, 0x23D);
    } else {
        mbPlayerMotionShiftSet(playerNo, 8, 0.0f, 8.0f, 0);
        CharFXPlay(GwPlayer[playerNo].charNo, 0x249);
    }
    if (npc->unk1C == 0) {
        mbAudFXPlay(1498);
    }
    mbStarAddProcExec(playerNo, npc->unk1C, TRUE, TRUE);
    while (!mbPlayerMotionEndCheck(playerNo)) {
        HuPrcVSleep();
    }
    HuPrcSleep(12);
    mbCameraFocusObjSet(-1);
    mbObjPosGet(npc->objId, &objPos);
    mbPlayerPosGet(playerNo, &playerPos);
    mbMasuPosGet(masuId, &masuPos);
    mbMasuRotGet(masuId, &masuRot);
    mbPlayerMotionShiftSet(playerNo, 4, 0.0f, 8.0f, 0);
    lbl_1_bss_7260 = 1;
    mbObjFadeCreate(npc->objId, &objPos);
    mbObjFadeTexRotSet(npc->objId, &objPos, &masuRot);
    mbObjFadeTexColorSet(npc->objId, 0, 0, 0, 1.0f);
    npc->unk20 = mbAudFXPlay(1085);
    for (i = 0; i < 30u; i++) {
        t = (int)i / 30.0f;
        pos.y = objPos.y + 100.0f * (-2.0f * t);
        mbObjPosSet(npc->objId, objPos.x, pos.y, objPos.z);
        mbObjRotYSet(npc->objId, 720.0f * t);
        if (i == 54u) {
            mbPlayerMotionShiftSet(playerNo, 5, 0.0f, 2.0f, 0);
        }
        pos.x = playerPos.x + t * (masuPos.x - playerPos.x);
        pos.y = playerPos.y + t * (masuPos.y - playerPos.y) + 100.0f * mbSinDeg(180.0f * t);
        pos.z = playerPos.z + t * (masuPos.z - playerPos.z);
        mbPlayerPosSetV(playerNo, &pos);
        HuPrcVSleep();
    }
    mbAudFXStop(npc->unk20);
    npc->unk20 = -1;
    HuPrcKill(numProc);
    HuPrcKill(liftProc);
    GwPlayer[playerNo].masuId = masuId;
    mbPlayerMotionShiftSet(playerNo, 1, 0.0f, 8.0f, 0x40000001);
    mbObjDispSet(npc->objId, FALSE);
    mbObjFadeKill(npc->objId);
    mbObjRotYSet(npc->objId, npc->rotY);
    mbPlayerMotionKill(playerNo, motId);
}

/* @@PART2@@ */
/* @@PART3@@ */
/* @@PART4@@ */
/* @@END@@ */
