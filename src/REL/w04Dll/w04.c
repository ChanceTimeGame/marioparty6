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
#include "game/board/snpc.h"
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
W04_FLAG *lbl_1_bss_7248;
s32 lbl_1_bss_7244;
W04_SNOW lbl_1_bss_1244[512];
HU3D_MODELID lbl_1_bss_1240;
void *lbl_1_bss_123C;
s32 lbl_1_bss_1238;
ANIMDATA *lbl_1_bss_1234;
float lbl_1_bss_1230;
s32 lbl_1_bss_122C;
W04_BALL lbl_1_bss_1218;
s16 lbl_1_bss_1214;
W04_GRID lbl_1_bss_D94[12][12];
s32 lbl_1_bss_D90;
int lbl_1_bss_D80[4];
W04_SNOWPLAYER lbl_1_bss_C50[4];
W04_SNOWBALL lbl_1_bss_950[16];
W04_COIN lbl_1_bss_590[16];
int lbl_1_bss_580[4];
int lbl_1_bss_570[4];
W04_COINPLAYER lbl_1_bss_420[4];
W04_COIN lbl_1_bss_60[16];
MBOBJID lbl_1_bss_58[4];
W04_BSS50 lbl_1_bss_50;
W04_BSS44 lbl_1_bss_44;
MBOBJID lbl_1_bss_38[6];
W04_BSS8 lbl_1_bss_8[4];
W04_BSS0 lbl_1_bss_0[1];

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

/* fn_1_EC4: each use is a fresh register */
static inline int W04HandicapGet(int playerNo)
{
    return GwPlayer[playerNo].handicap;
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

    if (mbSaveNewF) {
        if (!GWTeamGet()) {
            for (i = 0; i < 4; i++) {
                mbPlayerStarSet(i, W04HandicapGet(i) + 5);
            }
        } else {
            for (i = 0; i < 2; i++) {
                playerNo = mbPlayerTeamFindPlayer(i, 0);
                mbPlayerStarSet(playerNo, W04HandicapGet(playerNo) + 10);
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
    int minStep;
    u32 mAttr;
    int dist;
    s16 masuId;
    int step;
    s16 targetId;
    s16 otherId;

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
    mbParticleBlendModeSet((s16)work->particleId, 1);
    mbParticleHookSet(work->particleId, fn_1_19EC);
    Hu3DModelAttrSet(work->particleId, HU3D_ATTR_DISPOFF);
    winId = -1;
    if (GwSystem.curTime == 0) {
        for (i = 0; i < 3; i++) {
            objId = fn_1_4B28(i);
            mbObjPosGet(objId, &pos);
            mbObjFadeCreate((s16)objId, &pos);
            mbObjFadeTexColorSet((s16)objId, 0x80, 0x80, 0x80, 1.0f);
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
            mbObjFadeKill((s16)objId);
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
    int i;
    int j;
    MBOBJID objId;
    MBPARTICLE *particleP;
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
    s32 size;
    u32 mAttr;
    HuVecF masuPos;
    HuVecF linkPos;
    HuVecF dir;

    lbl_1_bss_7268 = mbMasuMAttrListGet(0x380, NULL);
    size = lbl_1_bss_7268 * sizeof(W04_DICENPC);
    lbl_1_bss_726C = npc = mbMalloc(size);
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
    if (lbl_1_bss_726C) {
        W04Free(lbl_1_bss_726C);
        lbl_1_bss_726C = NULL;
    }
    if (lbl_1_bss_7264) {
        HuSprAnimKill(lbl_1_bss_7264);
        lbl_1_bss_7264 = NULL;
    }
}

s32 lbl_1_data_538[3] = { 15, 19, 20 };
s32 lbl_1_data_544[3] = { 10, 20, 30 };
s32 lbl_1_data_550[3] = { 7, 14, 21 };

int fn_1_21EC(int playerNo, s16 masuId, int no)
{
    W04_DICENPC *npc = &lbl_1_bss_726C[no];
    MBPLAYERWORK *playerWork = mbPlayerWorkGet(playerNo);
    char str[16];
    HuVecF pos;
    HuVecF ofs = { 0.0f, 300.0f, 0.0f };
    HuVec2f center;
    s16 winId;
    int choice;
    int i;
    int level;
    int value;
    int diceType;
    int cost;
    int comNum;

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
    int num;
    u32 attr;
    u32 mAttr;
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
    s16 motId;
    s16 nextId;
    s16 winId;
    u32 i;
    HUPROCESS *liftProc;
    HUPROCESS *numProc;
    float t;
    float rotY;
    float ofsY;
    HuVecF pos;
    HuVecF playerPos;
    HuVecF hookPos;
    HuVecF objPos;
    HuVecF masuPos;
    HuVecF linkPos;
    HuVecF numOfs;
    HuVecF ofs;
    HuVecF masuRot;
    char str[16];

    playerNo = npc->playerNo;
    proc = HuPrcCurrentGet();
    GwPlayer[playerNo].masuIdNext = fn_1_28EC(npc->masuId, num);
    HuPrcVSleep();
    while (!mbPlayerColCheck()) {
        HuPrcVSleep();
    }
    motId = mbPlayerMotionCreate(playerNo, 0x930042);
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
    mbObjFadeCreate((s16)npc->objId, &objPos);
    mbObjFadeTexRotSet((s16)npc->objId, &objPos, &masuRot);
    mbObjFadeTexColorSet((s16)npc->objId, 0, 0, 0, 1.0f);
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
    mbObjFadeKill((s16)npc->objId);
    mbObjRotYSet(npc->objId, npc->rotY);
    mbPlayerMotionKill(playerNo, motId);
}

/* @@PART2@@ */
void fn_1_3618(W04_DICENPC *work, s16 masuFrom, s16 masuTo)
{
    float t;
    float tRot;
    float angle;
    float rotY;
    s16 masuNext;
    int capsuleIdx;
    int playerNum;
    int capsuleNum;
    int i;
    W04_CAPSULEPLAYER *capsuleP;
    W04_CAPSULEPLAYER capsuleTbl[4];
    int playerTbl[4];
    int starTbl[4] = { 0, 0, 0, 0 };
    HuVecF pos;
    HuVecF posFrom;
    HuVecF posTo;
    HuVecF playerPos;
    HuVecF dir;
    HuVecF rot;
    HuVecF ofs;

    playerNum = 0;
    for (i = 0; i < 4; i++) {
        if (i != work->playerNo && !(lbl_1_bss_725C & (1 << i)) && masuTo == GwPlayer[i].masuId) {
            playerTbl[playerNum++] = i;
        }
    }
    mbObjPosGet(work->objId, &posFrom);
    mbMasuPosGet(masuTo, &posTo);
    VECSubtract(&posTo, &posFrom, &dir);
    rotY = mbObjRotYGet(work->objId);
    angle = HuAtan(dir.x, dir.z);
    if (playerNum == 0) {
        work->moveF = (mbMasuAttrGet(masuFrom) & 0xA) != 0;
        for (i = 1; i <= 24U; i++) {
            t = i / 24.0f;
            if (!work->moveF) {
                VECSubtract(&posTo, &posFrom, &ofs);
                VECScale(&ofs, &ofs, t);
                VECAdd(&posFrom, &ofs, &pos);
            } else {
                pos.x = posFrom.x + t * (posTo.x - posFrom.x);
                pos.y = posFrom.y + t * (posTo.y - posFrom.y) + 100.0f * (2.0f * mbSinDeg(180.0f * t));
                pos.z = posFrom.z + t * (posTo.z - posFrom.z);
            }
            tRot = i / 24.0f;
            if (tRot > 1.0f) {
                tRot = 1.0f;
            }
            mbObjRotYSet(work->objId, mbAngleEaseOut(rotY, angle, tRot));
            mbObjPosSetV(work->objId, &pos);
            mbDiceSNpcNumPosSet(work->diceNumObj, &pos);
            if ((i - 1) % 30 == 0) {
                omVibrate(work->playerNo, 20, 4, 4);
            }
            HuPrcVSleep();
        }
        if (work->moveF) {
            work->landF = TRUE;
            work->moveF = FALSE;
        }
    } else {
        work->hitF = TRUE;
        capsuleNum = 0;
        for (i = 0; i < playerNum; i++) {
            capsuleIdx = mbPlayerCapsuleFind(playerTbl[i], 30);
            if (capsuleIdx >= 0) {
                capsuleTbl[capsuleNum].playerNo = playerTbl[i];
                capsuleTbl[capsuleNum].capsuleIdx = capsuleIdx;
                capsuleNum++;
            }
        }
        if (capsuleNum == 0) {
            HuPrcSleep(6);
            work->moveF = TRUE;
            for (i = 1; i <= 12U; i++) {
                t = i / 12.0f;
                pos.x = posFrom.x + t * (posTo.x - posFrom.x);
                pos.y = posFrom.y + t * (posTo.y - posFrom.y) + 100.0f * (3.0f * mbSinDeg(90.0f * t));
                pos.z = posFrom.z + t * (posTo.z - posFrom.z);
                mbObjRotYSet(work->objId, mbAngleEaseOut(rotY, angle, t));
                mbObjPosSetV(work->objId, &pos);
                mbDiceSNpcNumPosSet(work->diceNumObj, &pos);
                HuPrcVSleep();
            }
            HuPrcSleep(30);
            for (i = 0; i < playerNum; i++) {
                if (mbPlayerStarGet(playerTbl[i]) > 0) {
                    starTbl[playerTbl[i]] = -1;
                    work->unk1C++;
                }
                lbl_1_bss_725C |= 1 << playerTbl[i];
            }
            for (i = 1; i <= 6U; i++) {
                t = i / 6.0f;
                pos.y = posTo.y + 100.0f * (3.0f * mbCosDeg(90.0f * t));
                mbObjPosSetV(work->objId, &pos);
                mbDiceSNpcNumPosSet(work->diceNumObj, &pos);
                HuPrcVSleep();
            }
            mbAudFXPlay(0x5D7);
            omVibrate(work->playerNo, 20, 7, 3);
            for (i = 0; i < playerNum; i++) {
                omVibrate(playerTbl[i], 20, 7, 3);
            }
            work->landF = TRUE;
            mbAudFXPlay(0x43F);
            mbStarAddAllProcExecV(starTbl, starTbl, TRUE);
            work->moveF = FALSE;
            work->hitF = FALSE;
        } else {
            capsuleP = &capsuleTbl[mbRandMod(capsuleNum)];
            mbPlayerPosGet(capsuleP->playerNo, &playerPos);
            VECSubtract(&posFrom, &playerPos, &dir);
            mbObjMotionShiftSet(work->objId, 1, 0.0f, 8.0f, 0x40000001);
            mbPlayerRotateStart(capsuleP->playerNo, HuAtan(dir.x, dir.z), 12);
            while (!mbPlayerRotateCheck(capsuleP->playerNo)) {
                HuPrcVSleep();
            }
            mbObjDispSet(work->capObjId, TRUE);
            mbObjPosSet(work->capObjId, playerPos.x, 250.0f + playerPos.y, playerPos.z);
            for (i = 0; i <= 30U; i++) {
                t = i / 30.0f;
                mbObjScaleSet(work->capObjId, t, t, t);
                HuPrcVSleep();
            }
            pos.x = playerPos.x;
            pos.y = 250.0f + playerPos.y;
            pos.z = playerPos.z;
            mbCapEffUseWanWanCreate(capsuleP->playerNo, 30, &pos);
            omVibrate(capsuleP->playerNo, 20, 7, 3);
            GwPlayer[capsuleP->playerNo].capsuleUseNum++;
            HuPrcSleep(30);
            for (i = 0; i <= 30U; i++) {
                t = 1.0f - i / 30.0f;
                mbObjScaleSet(work->capObjId, t, t, t);
                HuPrcVSleep();
            }
            mbObjDispSet(work->capObjId, FALSE);
            mbPlayerMotionShiftSet(capsuleP->playerNo, 4, 0.0f, 4.0f, 0);
            mbAudFXPlay(0x440);
            HuPrcSleep(12);
            masuNext = fn_1_2810(masuTo);
            if (!(mbMasuMAttrGet(masuNext) & 0x20000)) {
                mbMasuPosGet(masuNext, &pos);
                VECSubtract(&pos, &posTo, &dir);
                VECScale(&dir, &dir, 0.5f);
                VECAdd(&posTo, &dir, &posTo);
            } else {
                mbMasuPosGet(masuNext, &posTo);
            }
            mbObjDispSet(work->effObjId, TRUE);
            mbObjRotSet(work->effObjId, 0.0f, 0.0f, 0.0f);
            mbPlayerCapsuleRemove(capsuleP->playerNo, capsuleP->capsuleIdx);
            mbObjMotionShiftSet(work->objId, 2, 0.0f, 8.0f, 0x40000001);
            work->moveF = TRUE;
            for (i = 0; i <= 30U; i++) {
                t = i / 30.0f;
                if (i == 24U) {
                    mbObjDispSet(work->effObjId, FALSE);
                }
                pos.y = 150.0f + playerPos.y + 100.0f * (2.0f * mbSinDeg(180.0f * t));
                mbObjPosSet(work->effObjId, playerPos.x, pos.y, playerPos.z);
                mbObjRotGet(work->effObjId, &rot);
                rot.x += 5.0f;
                rot.y += 10.0f;
                mbObjRotSetV(work->effObjId, &rot);
                mbObjRotYSet(work->objId, mbAngleEaseOut(rotY, angle, t));
                pos.x = posFrom.x + t * (posTo.x - posFrom.x);
                pos.y = posFrom.y + t * (posTo.y - posFrom.y) + 100.0f * (3.0f * mbSinDeg(180.0f * t));
                pos.z = posFrom.z + t * (posTo.z - posFrom.z);
                mbObjPosSetV(work->objId, &pos);
                mbDiceSNpcNumPosSet(work->diceNumObj, &pos);
                HuPrcVSleep();
            }
            mbPlayerMotionShiftSet(capsuleP->playerNo, 1, 0.0f, 4.0f, 0x40000001);
            work->moveF = FALSE;
            work->landF = TRUE;
            work->hitF = FALSE;
        }
    }
}
void fn_1_438C(void)
{
    W04_DICENPC *work;
    int i;
    MBPARTICLE *particleP;
    HuVecF pos;

    work = HuPrcCurrentGet()->property;
    while (1) {
        if ((mbObjMotionGet(work->objId) == 2 && mbObjMotionTimeGet(work->objId) == 12.0f && !work->moveF) || work->landF) {
            for (i = 0; i < 8; i++) {
                particleP = Hu3DData[lbl_1_bss_724C[i]].hookData;
                if (particleP->unk00 == 0) {
                    break;
                }
            }
            if (i < 8) {
                Hu3DModelAttrReset(lbl_1_bss_724C[i], HU3D_ATTR_DISPOFF);
                mbObjPosGet(work->objId, &pos);
                Hu3DModelPosSetV(lbl_1_bss_724C[i], &pos);
            }
            work->landF = FALSE;
            mbAudFXPlay(0x43C);
        }
        HuPrcVSleep();
    }
}

void fn_1_44B8(HU3D_MODEL *modelP, MBPARTICLE *particleP, Mtx mtx)
{
    float angle;
    float radius;
    MBPARTICLEDATA *data;
    int i;
    int num;
    GXColor color = { 255, 255, 192, 192 };

    if (particleP->unk00 == 0) {
        data = particleP->data;
        for (i = 0; i < particleP->num; i++, data++) {
            angle = 360.0f * frandf();
            radius = 100.0f * (0.5f * frandf());
            data->pos.x = radius * mbCosDeg(angle);
            data->pos.y = 0.0f;
            data->pos.z = radius * mbSinDeg(angle);
            data->vel.x = 100.0f * (10.0f * mbCosDeg(angle));
            data->vel.y = 0.0f;
            data->vel.z = 100.0f * (10.0f * mbSinDeg(angle));
            data->scale = 200.0f + 20.0f * frandf();
            data->animTime = 0.0f;
            data->animSpeed = 0.5f;
            data->animNo = 0;
            data->dispF = 1;
            data->pauseF = 0;
            data->color = color;
        }
        particleP->unk00 = 1;
    }
    num = 0;
    data = particleP->data;
    for (i = 0; i < particleP->num; i++, data++) {
        if (data->pauseF == 0) {
            data->pos.x += 0.016666668f * data->vel.x;
            data->pos.y += 0.016666668f * data->vel.y;
            data->pos.z += 0.016666668f * data->vel.z;
            data->vel.x *= 0.9f;
            data->vel.y *= 0.9f;
            data->vel.z *= 0.9f;
            num++;
        }
    }
    if (num == 0) {
        particleP->unk00 = 0;
        Hu3DModelAttrSet(particleP->modelId, HU3D_ATTR_DISPOFF);
    }
}

void fn_1_47BC(void)
{
    W04_DICENPC *work;
    int i;
    int state[4] = { 0, 0, 0, 0 };

    work = HuPrcCurrentGet()->property;
    while (1) {
        for (i = 0; i < 4; i++) {
            switch (state[i]) {
                case 0:
                    if ((lbl_1_bss_725C & (1 << i)) && state[i] == 0) {
                        mbPlayerMotionSet(i, 10, 0);
                        mbPlayerMotionStartEndSet(i, -1.0f, 10.0f);
                        state[i] = 1;
                    }
                    break;
                case 1:
                    if (lbl_1_bss_7260) {
                        mbPlayerMotionStartEndSet(i, -1.0f, mbPlayerMotionMaxTimeGet(i));
                        mbPlayerMotionTimeSet(i, 50.0f);
                        state[i]++;
                    }
                    break;
                case 2:
                    if (mbPlayerMotionEndCheck(i)) {
                        mbPlayerMotionSet(i, 1, 0x40000001);
                        state[i]++;
                    }
                    break;
            }
        }
        HuPrcVSleep();
    }
}

void fn_1_495C(void)
{
    W04_FLAG *flag;
    int i;
    s16 masuId;
    s32 size;
    s16 masuTbl[20];
    HuVecF linkPos;
    HuVecF pos;

    lbl_1_bss_7244 = mbMasuMAttrListGet(0x10, masuTbl);
    size = lbl_1_bss_7244 * sizeof(W04_FLAG);
    flag = mbMalloc(size);
    lbl_1_bss_7248 = flag;
    for (i = 0; i < lbl_1_bss_7244; i++, flag++) {
        flag->objId = mbObjCreate(W04_DATANUM(0x1F), NULL, TRUE);
        mbObjAttrSet(flag->objId, 0x40000001);
        if (GwSystem.curTime == 0) {
            mbObjDispSet(flag->objId, FALSE);
        }
        masuId = masuTbl[i];
        mbMasuPosGet(masuId, &pos);
        flag->masuId = mbMasuMAttrFindLink(masuId, 0x20);
        mbMasuPosGet(flag->masuId, &linkPos);
        mbObjPosSetV(flag->objId, &linkPos);
    }
    if (GwSystem.curTime != 0) {
        mbBranchMAttrSet(0x20);
    }
}

void fn_1_4ACC(void)
{
    if (lbl_1_bss_7248) {
        W04Free(lbl_1_bss_7248);
        lbl_1_bss_726C = NULL;
    }
}

s16 fn_1_4B28(int no)
{
    W04_FLAG *flag = &lbl_1_bss_7248[no];

    return flag->objId;
}

void fn_1_4B54(int playerNo, s16 masuId)
{
    s16 winId;
    s16 linkId;
    HuVecF playerPos;
    HuVecF linkPos;
    HuVecF dir;

    mbPlayerPosGet(playerNo, &playerPos);
    linkId = mbMasuMAttrFindLink(masuId, 0x20);
    mbMasuPosGet(linkId, &linkPos);
    VECSubtract(&linkPos, &playerPos, &dir);
    mbPlayerRotateStart(playerNo, HuAtan(dir.x, dir.z), 15);
    winId = mbWinCreate(2, 0x320014, -1);
    mbWinWait(winId);
    lbl_1_bss_7308->unk4_7 = TRUE;
}
void fn_1_4C48(void)
{
    W04_SNOW *snow;
    int i;

    snow = lbl_1_bss_1244;
    memset(lbl_1_bss_1244, 0, sizeof(lbl_1_bss_1244));
    for (i = 0; i < 512; i++, snow++) {
        snow->pos.x = -3000.0f + 6000.0f * frandf();
        snow->pos.y = 3000.0f * frandf();
        snow->pos.z = -3000.0f + 6000.0f * frandf();
        snow->vel.x = snow->vel.y = snow->vel.z = 0.0f;
        snow->angle = 360.0f * frandf();
        snow->sinAngle = mbSinDeg(snow->angle);
        snow->cosAngle = mbCosDeg(snow->angle);
        snow->swing = 3.1415927f * (frandf() - 0.5f);
        snow->swingVel = 0.0f;
        snow->scale = 1.0f + 0.5f * frandf();
    }
    lbl_1_bss_1240 = Hu3DHookFuncCreate(fn_1_53E4);
    Hu3DModelCameraSet(lbl_1_bss_1240, 1);
    Hu3DModelLayerSet(lbl_1_bss_1240, 5);
    lbl_1_bss_1238 = fn_1_57D8(&lbl_1_bss_123C);
    lbl_1_bss_1234 = HuSprAnimRead(HuDataSelHeapReadNum(W04_DATANUM(0x28), HU_MEMNUM_OVL, HEAP_MODEL));
    HuSprAnimLock(lbl_1_bss_1234);
    lbl_1_bss_1230 = 1.0f;
    lbl_1_bss_122C = TRUE;
}

void fn_1_4EA8(void)
{
    if (lbl_1_bss_123C) {
        W04Free(lbl_1_bss_123C);
        lbl_1_bss_123C = NULL;
    }
    if (lbl_1_bss_1234) {
        HuSprAnimKill(lbl_1_bss_1234);
        lbl_1_bss_1234 = NULL;
    }
    if (lbl_1_bss_1240 >= 0) {
        Hu3DModelKill(lbl_1_bss_1240);
        lbl_1_bss_1240 = -1;
    }
}

void fn_1_4F6C(void)
{
    float angle;
    float s;
    float accel;
    float speed;
    MBCAMERA *cameraP;
    W04_SNOW *snow;
    int i;
    HuVecF dir;
    HuVecF vel;

    cameraP = mbCameraGet();
    snow = lbl_1_bss_1244;
    if (cameraP->dispOn) {
        for (i = 0; i < 512; i++, snow++) {
            if (snow->pos.y < 0.0f || fn_1_5A20(&snow->pos)) {
                snow->pos.y = 3000.0f;
                snow->vel.x = snow->vel.y = snow->vel.z = 0.0f;
                snow->swing = 3.1415927f * (2.0f * frandf() - 1.0f);
            }
            if (1500.0f + cameraP->pos.x < snow->pos.x) {
                snow->pos.x = (-1500.0f + cameraP->pos.x) + fmod(snow->pos.x - (1500.0f + cameraP->pos.x), 3000.0);
            } else if (-1500.0f + cameraP->pos.x > snow->pos.x) {
                snow->pos.x = (1500.0f + cameraP->pos.x) + fmod(snow->pos.x - (-1500.0f + cameraP->pos.x), 3000.0);
            }
            if (cameraP->pos.z < snow->pos.z) {
                snow->pos.z = (-3000.0f + cameraP->pos.z) + fmod(snow->pos.z - cameraP->pos.z, 3000.0);
            } else if (-3000.0f + cameraP->pos.z > snow->pos.z) {
                snow->pos.z = cameraP->pos.z + fmod(snow->pos.z - (-3000.0f + cameraP->pos.z), 3000.0);
            }
            accel = 0.01f * (-980.0f * mbSinRad(snow->swing));
            snow->swingVel += 0.016666668f * accel;
            snow->swing += 0.016666668f * snow->swingVel;
            angle = 57.29578f * snow->swing;
            s = mbSinDeg(angle);
            dir.x = snow->sinAngle * s;
            dir.y = -mbCosDeg(angle);
            dir.z = snow->cosAngle * s;
            speed = 100.0f * (snow->swingVel * snow->swingVel);
            VECScale(&dir, &dir, speed);
            snow->vel.x += 0.016666668f * (dir.x - snow->vel.x);
            snow->vel.y += 0.016666668f * (-980.0f + dir.y - snow->vel.y);
            snow->vel.z += 0.016666668f * (dir.z - snow->vel.z);
            VECScale(&snow->vel, &vel, 0.016666668f);
            VECAdd(&snow->pos, &vel, &snow->pos);
            snow->swingVel *= 0.998f;
            VECScale(&snow->vel, &snow->vel, 0.95f);
        }
    }
}

void fn_1_53E4(HU3D_MODEL *modelP, Mtx *mtx)
{
    W04_SNOW *snow;
    int i;
    GXColor color = { 255, 255, 255, 255 };
    HuVecF pos;
    Mtx m;

    snow = lbl_1_bss_1244;
    if (lbl_1_bss_122C) {
        HuSprTexLoad(lbl_1_bss_1234, 0, GX_TEXMAP0, GX_CLAMP, GX_CLAMP, GX_LINEAR);
        GXSetNumTexGens(1);
        GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
        GXSetNumTevStages(1);
        GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
        GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ONE);
        GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_TEXA);
        GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GXSetNumChans(1);
        GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT0, GX_DF_CLAMP, GX_AF_SPOT);
        GXSetZCompLoc(GX_FALSE);
        GXSetAlphaCompare(GX_GEQUAL, 1, GX_AOP_AND, GX_GEQUAL, 1);
        GXSetCullMode(GX_CULL_BACK);
        GXSetZMode(GX_FALSE, GX_LEQUAL, GX_FALSE);
        GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
        GXSetNumTevStages(1);
        GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
        GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ONE);
        GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_TEXA, GX_CA_A0, GX_CA_ZERO);
        GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GXClearVtxDesc();
        GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
        GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
        GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
        for (i = 0; i < 512; i++, snow++) {
            MTXMultVec(*mtx, &snow->pos, &pos);
            MTXScale(m, snow->scale, snow->scale, 1.0f);
            mtxTransCat(m, pos.x, pos.y, pos.z);
            GXLoadPosMtxImm(m, GX_PNMTX0);
            if (pos.z <= 0.0f && pos.z > -1500.0f) {
                color.a = 255.0f * (pos.z / -1500.0f) * lbl_1_bss_1230;
            } else {
                color.a = 255.0f * lbl_1_bss_1230;
            }
            GXSetTevColor(GX_TEVREG0, color);
            GXCallDisplayList(lbl_1_bss_123C, lbl_1_bss_1238);
        }
    }
}

s32 fn_1_57D8(void **dlP)
{
    void *buf;
    s32 size;

    buf = W04Malloc(0x2000);
    DCInvalidateRange(buf, 0x2000);
    GXBeginDisplayList(buf, 0x2000);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(-12.0f, 12.0f, 0.0f);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(12.0f, 12.0f, 0.0f);
    GXTexCoord2f32(1.0f, 0.0f);
    GXPosition3f32(12.0f, -12.0f, 0.0f);
    GXTexCoord2f32(1.0f, 1.0f);
    GXPosition3f32(-12.0f, -12.0f, 0.0f);
    GXTexCoord2f32(0.0f, 1.0f);
    size = GXEndDisplayList();
    *dlP = W04Malloc(size);
    memcpy(*dlP, buf, size);
    DCFlushRange(*dlP, size);
    HuMemDirectFree(buf);
    return size;
}

HuVecF lbl_1_data_578[3] = {
    { 0.0f, 350.0f, 0.0f },
    { 1300.0f, 250.0f, 1450.0f },
    { 3550.0f, 650.0f, 300.0f }
};
float lbl_1_data_59C[3] = { 490000.0f, 160000.0f, 90000.0f };

int fn_1_5A20(HuVecF *pos)
{
    float dx;
    float dz;
    int i;

    for (i = 0; i < 3; i++) {
        if (pos->y > lbl_1_data_578[i].y) {
            continue;
        }
        dx = pos->x - lbl_1_data_578[i].x;
        dz = pos->z - lbl_1_data_578[i].z;
        if (dx * dx + dz * dz < lbl_1_data_59C[i]) {
            return TRUE;
        }
    }
    return FALSE;
}

void fn_1_5AF4(float alpha)
{
    lbl_1_bss_1230 = alpha;
}

void fn_1_5B04(BOOL flag)
{
    lbl_1_bss_122C = flag;
}

void fn_1_5B14(void)
{
    float minX;
    W04_BALL *ball;
    int i;
    int num;
    s16 masuTbl[32];
    HuVecF pos;

    ball = &lbl_1_bss_1218;
    ball->objId = mbObjCreate(W04_DATANUM(0x10), NULL, TRUE);
    mbObjDispSet(ball->objId, FALSE);
    ball->objId2 = mbObjCreate(W04_DATANUM(0x11), NULL, TRUE);
    mbObjDispSet(ball->objId2, FALSE);
    minX = 9999.0f;
    num = mbMasuMAttrListGet(4, masuTbl);
    for (i = 0; i < num; i++) {
        mbMasuPosGet(masuTbl[i], &pos);
        if (minX > pos.x) {
            lbl_1_bss_1214 = masuTbl[i];
            minX = pos.x;
        }
    }
}
void fn_1_5C64(int playerNo, s16 masuId)
{
    float t;
    float mag;
    float tmp;
    float angle;
    W04_BALL *ball;
    HUPROCESS *proc;
    HUPROCESS *child;
    int i;
    int seNo;
    Mtx mtx;
    Mtx rotMtx;
    HuVecF pos;
    HuVecF dir;

    ball = &lbl_1_bss_1218;
    proc = HuPrcCurrentGet();
    fn_1_D7C8();
    child = HuPrcChildCreate(fn_1_6064, proc->prio, 0x6000, 0, mbMainProc);
    child->property = ball;
    mbCameraMoveMasu(lbl_1_bss_1214, NULL, NULL, 3000.0f, -1.0f, -1);
    mbObjDispSet(ball->objId, TRUE);
    ball->state = 0;
    mbMasuPlayerFadeSet(TRUE);
    mbWipeDissolveFadeIn();
    for (i = 0; i < 24U; i++) {
        t = i / 24.0f;
        ball->pos.x = lbl_1_data_F0[0].x - 500.0f + 100.0f * (5.0f * t);
        ball->pos.y = lbl_1_data_F0[0].y + 800.0f * mbCosDeg(90.0f * t);
        ball->pos.z = lbl_1_data_F0[0].z;
        mbObjPosSetV(ball->objId, &ball->pos);
        HuPrcVSleep();
    }
    ball->state = 1;
    mbAudFXPlay(0x5D4);
    seNo = mbAudFXPlay(0x5D5);
    mbCameraShakeSet(12, 400.0f);
    mbCameraMoveObj(ball->objId, NULL, NULL, -1.0f, -1.0f, 60);
    for (i = 1; i <= 480U; i++) {
        t = i / 480.0f;
        fn_1_F9D0(lbl_1_data_F0, 32, &pos, t);
        VECSubtract(&pos, &ball->pos, &dir);
        mag = VECMag(&dir);
        if (mag > 0.0f) {
            angle = mag / 175.0f;
            tmp = -dir.x;
            dir.x = dir.z;
            dir.z = tmp;
            dir.y = 0.0f;
            MTXRotAxisRad(rotMtx, &dir, angle);
            mbObjMtxGet(ball->objId, mtx);
            MTXConcat(rotMtx, mtx, mtx);
            mbObjMtxSet(ball->objId, mtx);
        }
        ball->pos = pos;
        mbObjPosSetV(ball->objId, &ball->pos);
        HuPrcVSleep();
    }
    mbAudFXStop(seNo);
    ball->state = 2;
    mbAudFXPlay(0x5D4);
    mbCameraShakeSet(12, 400.0f);
    mbObjDispSet(ball->objId, FALSE);
    mbObjMotionTimeSet(ball->objId2, 0.0f);
    mbObjPosGet(ball->objId, &pos);
    mbObjPosSetV(ball->objId2, &pos);
    mbObjDispSet(ball->objId2, TRUE);
    mbCameraPlayerViewSet(playerNo, 2);
    HuPrcSleep(120);
    HuPrcKill(child);
    mbObjDispSet(ball->objId2, FALSE);
}

void fn_1_6064(void)
{
    float t;
    float mag;
    W04_BALLPLAYER *playerP;
    int i;
    W04_BALL *ball;
    int time;
    s16 masuId;
    W04_BALLPLAYER playerWork[4];
    HuVecF ballPos[4];
    Mtx mtx;
    Mtx invMtx;
    Mtx playerMtx;
    int playerTbl[4];
    HuVecF movePos;
    HuVecF playerPos;
    HuVecF objPos;
    HuVecF dir;
    int unused;

    time = 0;
    ball = HuPrcCurrentGet()->property;
    memset(playerWork, 0, sizeof(playerWork));
    masuId = mbMasuFind_AttrIdGet(-1, 0x8000);
    MTXRotRad(mtx, 'y', -1.5707964f);
    playerP = playerWork;
    unused = 0;
    for (i = 0; i < 4; i++, playerP++) {
        if (mbMasuMAttrGet(GwPlayer[i].masuId) & 0x4) {
            playerP->activeF = TRUE;
            mbPlayerRotSet(i, 0.0f, 0.0f, 0.0f);
            mbPlayerMtxSet(i, &mtx);
            mbPlayerMotionSet(i, 1, 0x40000001);
            mbPlayerColSnapPlayerSet(i, FALSE);
            playerTbl[i] = i;
        } else {
            playerP->activeF = FALSE;
            playerTbl[i] = -1;
        }
    }
    mbev_PlayerColBall(masuId, playerTbl, ballPos);
    while (1) {
        playerP = playerWork;
        for (i = 0; i < 4; i++, playerP++) {
            if (!playerP->activeF) {
                continue;
            }
            switch (playerP->mode) {
                case 0:
                    mbPlayerPosGet(i, &playerPos);
                    VECSubtract(&ball->pos, &playerPos, &dir);
                    dir.y = 0.0f;
                    mag = VECMag(&dir);
                    if (mag < 800.0f) {
                        playerP->mode = 1;
                        mbPlayerMotionShiftSet(i, 9, 0.0f, 4.0f, 0);
                    }
                    break;
                case 1:
                    if (mbPlayerMotionGet(i) == 9 && mbPlayerMotionEndCheck(i)) {
                        mbPlayerMotionSet(i, 1, 0x40000001);
                    }
                    if (ball->state == 1) {
                        mbPlayerPosGet(i, &playerPos);
                        VECSubtract(&ball->pos, &playerPos, &dir);
                        dir.y = 0.0f;
                        mag = VECMag(&dir);
                        if (mag < 150.0f) {
                            playerP->mode = 2;
                            mbObjPosGet(ball->objId, &objPos);
                            mbObjMtxGet(ball->objId, mtx);
                            VECSubtract(&playerPos, &objPos, &movePos);
                            MTXInverse(mtx, invMtx);
                            MTXMultVec(invMtx, &movePos, &dir);
                            mag = VECMag(&dir);
                            VECNormalize(&dir, &dir);
                            playerP->ofs.x = 195.0f * dir.x;
                            playerP->ofs.y = 195.0f * dir.y;
                            playerP->ofs.z = 195.0f * dir.z;
                            mbObjMtxGet(mbPlayerObjIDGet(i), playerMtx);
                            MTXConcat(invMtx, playerMtx, invMtx);
                            MTXCopy(invMtx, playerP->mtx);
                            CharModelVoiceFlagSet(GwPlayer[i].charNo, FALSE);
                            CharMotionVoiceOnSet(GwPlayer[i].charNo, 2, FALSE);
                            mbPlayerMotionShiftSet(i, 3, 0.0f, 4.0f, 0x40000001);
                            CharFXPlay(GwPlayer[i].charNo, 0x24C);
                        }
                    }
                    break;
                case 2:
                    mbObjMtxGet(ball->objId, mtx);
                    MTXMultVec(mtx, &playerP->ofs, &dir);
                    mbObjPosGet(ball->objId, &objPos);
                    VECAdd(&objPos, &dir, &movePos);
                    mbPlayerPosSetV(i, &movePos);
                    MTXConcat(mtx, playerP->mtx, playerMtx);
                    mbPlayerMtxSet(i, &playerMtx);
                    if (!(time & 0x1E)) {
                        omVibrate(i, 20, 7, 3);
                    }
                    if (ball->state == 2) {
                        playerP->mode = 3;
                        omVibrate(i, 20, 20, 0);
                        GwPlayer[i].masuIdNext = masuId;
                        MTXIdentity(mtx);
                        mbPlayerMtxSet(i, &mtx);
                        mbPlayerPosGet(i, &playerP->ofs);
                        playerP->time = 0;
                        playerP->maxTime = 54;
                        mbPlayerMotionSet(i, 1, 0x40000001);
                    }
                    break;
                case 3:
                    t = (float)playerP->time++ / playerP->maxTime;
                    movePos.x = playerP->ofs.x + t * (ballPos[i].x - playerP->ofs.x);
                    movePos.y = playerP->ofs.y + t * (ballPos[i].y - playerP->ofs.y) + 700.0f * mbSinDeg(180.0f * t);
                    movePos.z = playerP->ofs.z + t * (ballPos[i].z - playerP->ofs.z);
                    mbPlayerPosSetV(i, &movePos);
                    mbPlayerRotSet(i, 180.0f * t, 0.0f, 0.0f);
                    MTXRotRad(mtx, 'y', 0.017453292f * (1440.0f * t));
                    mbPlayerMtxSet(i, &mtx);
                    if (playerP->time > playerP->maxTime) {
                        playerP->mode = -1;
                        mbPlayerRotSet(i, 0.0f, 0.0f, 0.0f);
                        MTXIdentity(mtx);
                        mbPlayerMtxSet(i, &mtx);
                        mbPlayerMotionSet(i, 6, 0x40000001);
                        GwPlayer[i].masuId = masuId;
                        CharModelVoiceFlagSet(GwPlayer[i].charNo, TRUE);
                        CharMotionVoiceOnSet(GwPlayer[i].charNo, 2, TRUE);
                    }
                    break;
            }
        }
        time++;
        HuPrcVSleep();
    }
}

void fn_1_67D8(void)
{
    float mag;
    int y;
    int x;
    HuVecF pos;

    pos.z = 0.0f;
    for (y = 0; y < 12; y++) {
        for (x = 0; x < 12; x++) {
            pos.x = 65.0 + (-650.0 + 130.0 * (x - 1));
            pos.y = 65.0 + (-650.0 + 130.0 * (y - 1));
            mag = VECMag(&pos);
            if (mag < 650.0) {
                lbl_1_bss_D94[y][x].val = 0.0f;
            } else {
                lbl_1_bss_D94[y][x].val = -1.0f;
            }
        }
    }
}

W04_POINT lbl_1_data_5A8[8] = {
    { -1, -1 }, { 0, -1 }, { 1, -1 }, { 1, 0 },
    { 1, 1 }, { 0, 1 }, { -1, 1 }, { -1, 0 }
};

void fn_1_6980(W04_POINT *start)
{
    int i;
    int j;
    s16 head;
    s16 tail;
    int dist;
    W04_POINT queue[100];
    W04_POINT next;

    for (i = 0; i < 12; i++) {
        for (j = 0; j < 12; j++) {
            lbl_1_bss_D94[i][j].dist = 0;
        }
    }
    queue[0] = *start;
    lbl_1_bss_D94[start->y][start->x].dist = 1;
    head = 0;
    tail = 1;
    do {
        dist = lbl_1_bss_D94[queue[head].y][queue[head].x].dist + 1;
        for (i = 0; i < 8; i++) {
            next.x = queue[head].x + lbl_1_data_5A8[i].x;
            next.y = queue[head].y + lbl_1_data_5A8[i].y;
            if (lbl_1_bss_D94[next.y][next.x].dist == 0 && lbl_1_bss_D94[next.y][next.x].val >= 0.0f) {
                lbl_1_bss_D94[next.y][next.x].dist = dist;
                queue[tail++] = next;
            }
        }
        head++;
    } while (head != tail);
}

int fn_1_6BB0(W04_POINT *out)
{
    float minVal;
    int y;
    int x;
    int dist;
    W04_POINT pt;

    minVal = 9999.0f;
    for (y = 1; y < 11; y++) {
        for (x = 1; x < 11; x++) {
            if (lbl_1_bss_D94[y][x].dist != 0 && lbl_1_bss_D94[y][x].dist < 5 && lbl_1_bss_D94[y][x].val >= 0.0f && lbl_1_bss_D94[y][x].val < minVal) {
                minVal = lbl_1_bss_D94[y][x].val;
                pt.x = x;
                pt.y = y;
            }
        }
    }
    if (minVal == 9999.0f) {
        return FALSE;
    }
    dist = lbl_1_bss_D94[pt.y][pt.x].dist;
    for (y = 1; y < 11; y++) {
        for (x = 1; x < 11; x++) {
            if (lbl_1_bss_D94[y][x].dist >= dist) {
                lbl_1_bss_D94[y][x].dist = 0;
            }
        }
    }
    lbl_1_bss_D94[pt.y][pt.x].dist = dist;
    *out = pt;
    return TRUE;
}

void fn_1_6DC0(W04_POINT *start, W04_POINT *goal, W04_POINT *out)
{
    float min;
    float bestMin;
    int i;
    int sp;
    int goalDist;
    W04_POINT stack[100];
    W04_POINT path[10];
    W04_POINT best[10];
    W04_POINT next;
    W04_POINT cur;

    stack[0] = *start;
    sp = 1;
    bestMin = 1.0f;
    goalDist = lbl_1_bss_D94[goal->y][goal->x].dist;
    do {
        cur = stack[--sp];
        path[lbl_1_bss_D94[cur.y][cur.x].dist - 1] = cur;
        if (cur.x == goal->x && cur.y == goal->y) {
            min = 0.0f;
            for (i = 1; i < goalDist; i++) {
                if (lbl_1_bss_D94[path[i].y][path[i].x].val > min) {
                    min = lbl_1_bss_D94[path[i].y][path[i].x].val;
                }
            }
            if (min < bestMin) {
                bestMin = min;
                memcpy(best, path, goalDist * sizeof(W04_POINT));
            }
        } else {
            for (i = 0; i < 8; i++) {
                next.x = cur.x + lbl_1_data_5A8[i].x;
                next.y = cur.y + lbl_1_data_5A8[i].y;
                if (lbl_1_bss_D94[cur.y][cur.x].dist + 1 == lbl_1_bss_D94[next.y][next.x].dist) {
                    stack[sp++] = next;
                }
            }
        }
    } while (sp != 0);
    out->x = best[1].x;
    out->y = best[1].y;
}

void fn_1_707C(void)
{
    fn_1_9878();
}
/* @@PART3@@ */

HuVecF lbl_1_data_5E8 = { 0.0f, 350.0f, 0.0f };
HuVecF lbl_1_data_5F4 = { 0.0f, -100.0f, -50.0f };
HuVecF lbl_1_data_600 = { -45.0f, 0.0f, 0.0f };
s32 lbl_1_data_60C[3] = { DATANUM(DATA_mariomot, 0x10), DATANUM(DATA_mario, 0x15), DATANUM(DATA_mariomot, 0x5E) };
HuVecF lbl_1_data_618 = { 0.0f, 3300.0f, 10.0f };
HuVecF lbl_1_data_624 = { 0.0f, 1.0f, 0.0f };
HuVecF lbl_1_data_630 = { 0.0f, 0.0f, 0.0f };

void fn_1_709C(int playerNo, s16 masuId)
{
    HuVecF coinPos;
    HuVecF vec;
    int teamCnt[2];
    int coinDispId[2];
    HUPROCESS *proc;
    float dist;
    W04_COIN *coin;
    W04_SNOWBALL *ball;
    s16 winNo;
    int j;
    HU3D_LIGHT *light;
    int gx;
    int gy;
    int timer;
    int team;
    W04_SNOWPLAYER *work;
    int i;
    int doneNum;
    GAMEMESID mesId;
    s16 helpWinNo;

    proc = HuPrcCurrentGet();
    mbWipeSpecialFadeInCreate(1, 1);
    light = &Hu3DGlobalLight[0];
    light->color.r = light->color.g = light->color.b = 255;
    lbl_1_bss_1230 = 0.5f;
    mbStatusDispForceSetAll(FALSE);
    mbCameraMovePos(&lbl_1_data_5E8, &lbl_1_data_600, &lbl_1_data_5F4, 2800.0f, -1.0f, -1);
    memset(lbl_1_bss_C50, 0, sizeof(lbl_1_bss_C50));
    Hu3DShadowCreate(30.0f, 20.0f, 5000.0f);
    Hu3DShadowTPLvlSet(0.5f);
    Hu3DShadowPosSet(&lbl_1_data_618, &lbl_1_data_624, &lbl_1_data_630);
    Hu3DShadowColSet(16, 0, 32);
    mbObjShadowMapSet(lbl_1_bss_7280.shadowObj);
    for (work = lbl_1_bss_C50, i = 0; i < 4; i++, work++) {
        mbPlayerColSnapPlayerSet(i, FALSE);
        work->rotY = 0.0f;
        mbPlayerRotYSet(i, work->rotY);
        work->pos.x = lbl_1_data_5E8.x - 300.0f + 600.0f * (i % 2);
        work->pos.y = lbl_1_data_5E8.y;
        work->pos.z = lbl_1_data_5E8.z - 300.0f + 600.0f * (i / 2);
        mbPlayerPosSetV(i, &work->pos);
        work->targetNo = -1;
        for (j = 0; j < 3U; j++) {
            work->motId[j] = mbPlayerMotionCreate(i, lbl_1_data_60C[j]);
        }
        mbObjShadowSet(mbPlayerObjIDGet(i));
    }
    if (!GWTeamGet()) {
        for (i = 0; i < 4; i++) {
            lbl_1_bss_D80[i] = mbPlayerCoinGet(i);
        }
    } else {
        for (i = 0; i < 2; i++) {
            lbl_1_bss_D80[i] = mbPlayerTeamCoinGet(i);
        }
    }
    for (ball = lbl_1_bss_950, i = 0; i < 16; i++, ball++) {
        ball->activeF = 0;
        mbObjShadowSet(ball->objId);
    }
    memset(lbl_1_bss_590, 0, sizeof(lbl_1_bss_590));
    for (coin = lbl_1_bss_590, i = 0; i < 16; i++, coin++) {
        coin->activeF = 0;
        coin->coinId = mbCoinCreate2();
        coin->shadowId = mbObjCreate(W04_DATANUM(0x15), NULL, TRUE);
        mbObjLayerSet(coin->shadowId, 3);
        mbCoinObjDispSet(coin->coinId, FALSE);
        mbObjDispSet(coin->shadowId, FALSE);
    }
    vec.z = 0.0f;
    for (gy = 0; gy < 12; gy++) {
        for (gx = 0; gx < 12; gx++) {
            vec.x = 65.0 + (-650.0 + 130.0 * (gx - 1));
            vec.y = 65.0 + (-650.0 + 130.0 * (gy - 1));
            dist = PSVECMag(&vec);
            if (dist < 650.0) {
                lbl_1_bss_D94[gy][gx].val = 0.0f;
            } else {
                lbl_1_bss_D94[gy][gx].val = -1.0f;
            }
        }
    }
    mbWipeSpecialFadeOutCreate(1, 30);
    winNo = mbWinCreate(2, 0x32000B, 7);
    mbWinPlayerDisable(winNo, -1);
    mbAudGuidePlay(0x3B5);
    mbWinWait(winNo);
    winNo = mbWinCreate(2, 0x32000C, 7);
    mbWinPlayerDisable(winNo, -1);
    mbAudGuidePlay(0x3B6);
    mbWinWait(winNo);
    winNo = mbWinCreate(2, 0x32000D, 7);
    mbAudGuidePlay(0x3B5);
    mbWinPause(winNo);
    HuPrcSleep(90);
    mbWinKill(winNo);
    helpWinNo = mbWinCreateHelp(0x32000E);
    mbWinPosSet(helpWinNo, 192, 376);
    lbl_1_bss_D90 = 0;
    mesId = GameMesCreate(GAMEMES_TYPE_TIMER, 15, -1, -1);
    HuSprGrpDrawNoSet(GameMesGet(mesId)->grpId[0], 32);
    timer = 900;
    for (i = 0; i < 1080U; i++) {
        for (j = 0; j < 4; j++) {
            fn_1_8004(j);
        }
        fn_1_99BC();
        fn_1_9DFC();
        fn_1_9578();
        fn_1_A170();
        fn_1_AA44();
        for (work = lbl_1_bss_C50, j = 0; j < 4; j++, work++) {
            mbPlayerPosSetV(j, &work->pos);
            mbPlayerRotYSet(j, work->rotY);
        }
        if (timer >= 0) {
            if (--timer >= 0) {
                GameMesTimerValueSet(mesId, (timer + 59) / 60);
            } else {
                lbl_1_bss_D90 = 1;
                GameMesTimerEnd(mesId);
            }
        }
        HuPrcVSleep();
    }
    mbWipeDissolveFadeOut();
    mbWinKill(helpWinNo);
    work = lbl_1_bss_C50;
    teamCnt[0] = teamCnt[1] = 0;
    for (i = 0; i < 4; i++, work++) {
        mbPlayerRotYSet(i, 0.0f);
        if (!GWTeamGet()) {
            work->pos.x = lbl_1_data_5E8.x - 300.0f + 600.0f * (i % 2);
            work->pos.y = lbl_1_data_5E8.y;
            work->pos.z = lbl_1_data_5E8.z - 300.0f + 600.0f * (i / 2);
        } else {
            team = GWPlayerTeamGet(i);
            if (team == 0) {
                work->pos.x = lbl_1_data_5E8.x - 400.0f + 200.0f * teamCnt[team];
            } else {
                work->pos.x = 200.0f + lbl_1_data_5E8.x + 200.0f * teamCnt[team];
            }
            work->pos.y = lbl_1_data_5E8.y;
            work->pos.z = lbl_1_data_5E8.z;
            teamCnt[team]++;
        }
        mbPlayerPosSetV(i, &work->pos);
        mbPlayerMotionSet(i, 1, 0x40000001);
        mbPlayerDispSet(i, TRUE);
    }
    for (ball = lbl_1_bss_950, i = 0; i < 16; i++, ball++) {
        mbObjShadowReset(ball->objId);
    }
    for (coin = lbl_1_bss_590, i = 0; i < 16; i++, coin++) {
        mbCoinObjNumDec(coin->coinId);
        mbObjKill(coin->shadowId);
    }
    mbWipeDissolveFadeIn();
    HuPrcSleep(30);
    if (!GWTeamGet()) {
        for (i = 0; i < 4; i++) {
            lbl_1_bss_570[i] = lbl_1_bss_D80[i] - mbPlayerCoinGet(i);
            if (lbl_1_bss_570[i] >= 0) {
                mbPlayerMotionShiftSet(i, 7, 0.0f, 8.0f, 0);
                lbl_1_bss_580[i] = 1;
                CharFXPlay(GwPlayer[i].charNo, 0x23F);
            } else {
                mbPlayerMotionShiftSet(i, 8, 0.0f, 8.0f, 0);
                lbl_1_bss_580[i] = -1;
                CharFXPlay(GwPlayer[i].charNo, 0x249);
            }
        }
        mbCoinAddAllProcExecV(lbl_1_bss_570, lbl_1_bss_580, TRUE);
    } else {
        mbAudFXPlay(15);
        for (i = 0; i < 2; i++) {
            lbl_1_bss_570[i] = lbl_1_bss_D80[i] - mbPlayerTeamCoinGet(i);
            if (i == 0) {
                coinPos.x = lbl_1_data_5E8.x - 300.0f;
            } else {
                coinPos.x = 300.0f + lbl_1_data_5E8.x;
            }
            coinPos.y = 250.0f + lbl_1_data_5E8.y;
            coinPos.z = lbl_1_data_5E8.z;
            for (j = 0; j < 2; j++) {
                playerNo = mbPlayerTeamFindPlayer(i, j);
                if (lbl_1_bss_570[i] >= 0) {
                    mbPlayerMotionShiftSet(playerNo, 7, 0.0f, 8.0f, 0);
                    CharFXPlay(GwPlayer[playerNo].charNo, 0x23F);
                } else {
                    mbPlayerMotionShiftSet(playerNo, 8, 0.0f, 8.0f, 0);
                    CharFXPlay(GwPlayer[playerNo].charNo, 0x249);
                }
            }
            if (lbl_1_bss_570[i] >= 0) {
                coinDispId[i] = mbCoinDispCreate(&coinPos, lbl_1_bss_570[i], 1, TRUE);
            } else {
                coinDispId[i] = mbCoinDispCreate(&coinPos, lbl_1_bss_570[i], -1, TRUE);
            }
            mbPlayerTeamCoinSet(i, lbl_1_bss_570[i] + mbPlayerTeamCoinGet(i));
        }
        do {
            doneNum = 0;
            for (i = 0; i < 2; i++) {
                if (!mbCoinDispKillCheck(coinDispId[i])) {
                    doneNum++;
                }
            }
            HuPrcVSleep();
        } while (doneNum != 0);
    }
    HuPrcSleep(60);
    for (work = lbl_1_bss_C50, i = 0; i < 4; i++, work++) {
        for (j = 0; j < 3U; j++) {
            mbPlayerMotionKill(i, work->motId[j]);
        }
    }
    HuDataDirClose(W04_DIR);
}

void fn_1_8004(int playerNo)
{
    HuVecF stick;
    float stickX;
    float stickY;
    float mag;
    float speed;
    float velMag;
    W04_SNOWPLAYER *work;
    s8 padNo;
    s16 motNo;
    u16 btn;
    int attr;

    work = &lbl_1_bss_C50[playerNo];
    padNo = GwPlayer[playerNo].padNo;
    motNo = -1;
    switch (work->mode) {
        case 0:
            if (!lbl_1_bss_D90) {
                if (!GwPlayer[playerNo].comF) {
                    stick.x = mbPadStkXGet(padNo);
                    stick.y = mbPadStkYGet(padNo);
                    btn = HuPadBtnDown[padNo];
                } else {
                    btn = fn_1_8ACC(playerNo, &stick);
                }
            } else {
                stick.x = stick.y = 0.0f;
                btn = 0;
            }
            stickX = stick.x;
            stickY = -stick.y;
            mag = W04Sqrtf(stickX * stickX + stickY * stickY);
            if (mag > 0.0f) {
                stickX /= mag;
                stickY /= mag;
                if (mag > 72.0f) {
                    mag = 72.0f;
                }
                speed = 10000.0f * mag / 72.0f;
                work->vel.x += 0.016666668f * (stickX * speed);
                work->vel.z += 0.016666668f * (stickY * speed);
                velMag = W04Sqrtf(work->vel.x * work->vel.x + work->vel.z * work->vel.z);
                if (0.0f != velMag) {
                    work->vel.x /= velMag;
                    work->vel.z /= velMag;
                    if (velMag > 600.0f) {
                        velMag = 600.0f;
                    }
                    work->vel.x *= velMag;
                    work->vel.z *= velMag;
                }
                work->rotY = mbAngleEaseOut(work->rotY, HuAtan(work->vel.x, work->vel.z), 0.2f);
                if (velMag < 450.0f) {
                    motNo = 2;
                } else {
                    motNo = 3;
                }
                attr = 0x40000001;
            } else {
                work->vel.x = work->vel.z = 0.0f;
                motNo = 1;
                attr = 0x40000001;
            }
            work->pos.x += 0.016666668f * work->vel.x;
            work->pos.z += 0.016666668f * work->vel.z;
            work->vel.x *= 0.95f;
            work->vel.z *= 0.95f;
            if (btn & PAD_BUTTON_A) {
                work->mode = 1;
                work->time = 0;
                work->maxTime = 30;
                mbPlayerMotionShiftSet(playerNo, work->motId[2], 0.0f, 4.0f, 0);
                motNo = -1;
            }
            if (motNo >= 0 && mbObjMotionShiftIDGet(mbPlayerObjIDGet(playerNo)) < 0) {
                mbPlayerMotionShiftSet(playerNo, motNo, 0.0f, 8.0f, attr);
            }
            break;
        case 1:
            work->time++;
            if (work->time <= 11U) {
                if (work->time == 11U) {
                    fn_1_9CA0(playerNo);
                } else {
                    if (!GwPlayer[playerNo].comF) {
                        stick.x = mbPadStkXGet(padNo);
                        stick.y = mbPadStkYGet(padNo);
                        btn = HuPadBtnDown[padNo];
                    } else {
                        btn = fn_1_8ACC(playerNo, &stick);
                    }
                    if (0.0f != stick.x || 0.0f != stick.y) {
                        work->rotY = mbAngleEaseOut(work->rotY, HuAtan(stick.x, -stick.y), 0.2f);
                    }
                }
            }
            if (work->time > work->maxTime) {
                work->mode = 0;
                mbPlayerMotionShiftSet(playerNo, 1, 0.0f, 4.0f, 0x40000001);
            }
            break;
        case 2:
            work->pos.x += 0.016666668f * work->vel.x;
            work->pos.z += 0.016666668f * work->vel.z;
            work->vel.x *= 0.99f;
            work->vel.z *= 0.99f;
            if (mbPlayerMotionEndCheck(playerNo)) {
                work->mode = 3;
                work->time = 0;
                work->maxTime = 30;
                mbPlayerMotionShiftSet(playerNo, 6, 0.0f, 8.0f, 0x40000001);
                mbPlayerMotionSpeedSet(playerNo, 1.0f);
            }
            break;
        case 3:
            if (++work->time > work->maxTime) {
                work->mode = 4;
                mbPlayerMotionShiftSet(playerNo, work->motId[1], 0.0f, 8.0f, 0);
            }
            break;
        case 4:
            if (mbPlayerMotionEndCheck(playerNo)) {
                work->mode = 0;
                work->blinkTime = 90;
            }
            break;
    }
    if (work->blinkTime != 0) {
        if (--work->blinkTime == 0) {
            mbPlayerDispSet(playerNo, TRUE);
        } else {
            mbPlayerDispSet(playerNo, (work->blinkTime & 4) != 0);
        }
    }
}

void fn_1_89EC(int playerNo, HuVecF *dir)
{
    HuVecF vel;
    W04_SNOWPLAYER *work;

    work = &lbl_1_bss_C50[playerNo];
    work->mode = 2;
    mbPlayerMotionShiftSet(playerNo, work->motId[0], 0.0f, 8.0f, 0);
    mbPlayerMotionSpeedSet(playerNo, 2.0f);
    PSVECNormalize(dir, &vel);
    PSVECScale(&vel, &vel, 1000.0f);
    work->vel = vel;
    mbAudFXPlay(0x5D9);
    omVibrate(playerNo, 20, 7, 3);
}

float lbl_1_data_63C[4] = { 300.0f, 250.0f, 200.0f, 150.0f };

u16 fn_1_8ACC(int playerNo, HuVecF *stick)
{
    W04_POINT goal;
    W04_POINT next;
    W04_POINT cell;
    int list[4];
    HuVecF target;
    HuVecF pos;
    HuVecF dir;
    W04_POINT queue[100];
    float angle;
    float range;
    W04_SNOWPLAYER *work;
    int i;
    int dist;
    s16 head;
    int num;
    int j;
    int k;
    s16 tail;

    work = &lbl_1_bss_C50[playerNo];
    if (work->targetNo >= 0) {
        mbPlayerPosGet(playerNo, &pos);
        mbPlayerPosGet(work->targetNo, &target);
        PSVECAdd(&target, &work->targetOfs, &target);
        PSVECSubtract(&target, &pos, &dir);
        if (PSVECMag(&dir) >= 10.0f) {
            angle = HuAtan(dir.x, dir.z);
            stick->x = 70.0f * mbSinDeg(angle);
            stick->y = 70.0f * -mbCosDeg(angle);
        } else {
            stick->x = stick->y = 0.0f;
        }
        if (--work->targetTime == 0) {
            work->targetNo = -1;
            return PAD_BUTTON_A;
        }
        return 0;
    }
    work->cell.x = (int)((650.0 + work->pos.x) / 130.0) + 1;
    work->cell.y = (int)((650.0 + work->pos.z) / 130.0) + 1;
    fn_1_91AC(playerNo);
    for (i = 0; i < 12; i++) {
        for (k = 0; k < 12; k++) {
            lbl_1_bss_D94[i][k].dist = 0;
        }
    }
    queue[0] = work->cell;
    lbl_1_bss_D94[work->cell.y][work->cell.x].dist = 1;
    head = 0;
    tail = 1;
    do {
        dist = lbl_1_bss_D94[queue[head].y][queue[head].x].dist + 1;
        for (i = 0; i < 8; i++) {
            cell.x = queue[head].x + lbl_1_data_5A8[i].x;
            cell.y = queue[head].y + lbl_1_data_5A8[i].y;
            if (lbl_1_bss_D94[cell.y][cell.x].dist == 0 && lbl_1_bss_D94[cell.y][cell.x].val >= 0.0f) {
                lbl_1_bss_D94[cell.y][cell.x].dist = dist;
                queue[tail++] = cell;
            }
        }
        head++;
    } while (head != tail);
    if (fn_1_6BB0(&goal)) {
        fn_1_6DC0(&work->cell, &goal, &next);
        target.x = 65.0 + (-650.0 + 130.0 * (next.x - 1));
        target.y = 0.0f;
        target.z = 65.0 + (-650.0 + 130.0 * (next.y - 1));
        mbPlayerPosGet(playerNo, &pos);
        PSVECSubtract(&target, &pos, &dir);
        dir.y = 0.0f;
        if (work->cell.x != goal.x || work->cell.y != goal.y) {
            angle = HuAtan(dir.x, dir.z);
            stick->x = 70.0f * mbSinDeg(angle);
            stick->y = 70.0f * -mbCosDeg(angle);
        } else {
            stick->x = stick->y = 0.0f;
        }
    } else {
        stick->x = stick->y = 0.0f;
    }
    if (mbRandMod(100) < 4) {
        num = 0;
        for (j = 0; j < 4; j++) {
            if (j != playerNo) {
                list[num++] = j;
            }
        }
        work->targetNo = list[mbRandMod(num)];
        range = lbl_1_data_63C[GwPlayer[playerNo].comDif];
        work->targetOfs.x = range * frandf() + -range * frandf();
        work->targetOfs.y = 0.0f;
        work->targetOfs.z = range * frandf() + -range * frandf();
        work->targetTime = (3 - GwPlayer[playerNo].comDif) * 6 + 24;
    }
    return 0;
}

void fn_1_91AC(int playerNo)
{
    W04_POINT cell;
    HuVecF zPos;
    HuVecF vec;
    float dist;
    float weight;
    int i;
    int j;
    W04_COIN *coin;
    W04_SNOWPLAYER *work;
    int k;

    work = &lbl_1_bss_C50[playerNo];
    vec.z = 0.0f;
    for (i = 1; i < 11; i++) {
        for (j = 1; j < 11; j++) {
            if (lbl_1_bss_D94[i][j].val < 0.0f) {
                continue;
            }
            lbl_1_bss_D94[i][j].val = 0.0f;
            for (work = lbl_1_bss_C50, k = 0; k < 4; k++, work++) {
                if (k == playerNo) {
                    continue;
                }
                zPos.x = 65.0 + (-650.0 + 130.0 * j);
                zPos.y = 65.0 + (-650.0 + 130.0 * i);
                vec.x = zPos.x - (work->pos.x - lbl_1_data_5E8.x);
                vec.y = zPos.y - (work->pos.z - lbl_1_data_5E8.z);
                dist = PSVECMag(&vec);
                if (dist < 1300.0) {
                    weight = mbCosDeg(90.0 * (dist / 1300.0));
                    weight *= weight;
                    if (weight > lbl_1_bss_D94[i][j].val) {
                        lbl_1_bss_D94[i][j].val = weight;
                    }
                }
            }
        }
    }
    for (coin = lbl_1_bss_590, i = 0; i < 16; i++, coin++) {
        if (!coin->activeF) {
            continue;
        }
        cell.x = (int)((650.0 + coin->pos.x) / 130.0) + 1;
        cell.y = (int)((650.0 + coin->pos.z) / 130.0) + 1;
        weight = lbl_1_bss_D94[cell.y][cell.x].val;
        if (weight >= 0.0f) {
            weight -= 0.5f;
            if (weight < 0.0f) {
                weight = 0.0f;
            }
            lbl_1_bss_D94[cell.y][cell.x].val = weight;
        }
    }
}

void fn_1_9578(void)
{
    int i;

    for (i = 0; fn_1_95BC() && i < 50; i++) {
    }
}

s32 fn_1_95BC(void)
{
    HuVecF dir;
    HuVecF push[4];
    float dist;
    float scale;
    float eps;
    W04_SNOWPLAYER *a;
    W04_SNOWPLAYER *b;
    int i;
    int j;
    int num;

    num = 0;
    eps = 0.0001f;
    for (i = 0; i < 4; i++) {
        push[i].x = push[i].y = push[i].z = 0.0f;
    }
    for (i = 0; i < 3; i++) {
        a = &lbl_1_bss_C50[i];
        for (j = i + 1; j < 4; j++) {
            b = &lbl_1_bss_C50[j];
            PSVECSubtract(&a->pos, &b->pos, &dir);
            dist = PSVECMag(&dir);
            if (dist < 100.0) {
                PSVECNormalize(&dir, &dir);
                scale = 0.5 * (100.0 - dist) + eps;
                PSVECScale(&dir, &dir, scale);
                PSVECAdd(&push[i], &dir, &push[i]);
                PSVECSubtract(&push[j], &dir, &push[j]);
                num++;
            }
        }
    }
    for (i = 0; i < 4; i++) {
        a = &lbl_1_bss_C50[i];
        PSVECAdd(&a->pos, &push[i], &a->pos);
        dir.x = a->pos.x - lbl_1_data_5E8.x;
        dir.y = 0.0f;
        dir.z = a->pos.z - lbl_1_data_5E8.z;
        dist = PSVECMag(&dir);
        if (dist > 600.0) {
            PSVECNormalize(&dir, &dir);
            a->pos.x = lbl_1_data_5E8.x + 600.0 * dir.x;
            a->pos.z = lbl_1_data_5E8.z + 600.0 * dir.z;
        }
    }
    return num;
}

void fn_1_9878(void)
{
    W04_SNOWBALL *ball;
    int i;

    for (ball = lbl_1_bss_950, i = 0; i < 16; i++, ball++) {
        ball->objId = mbObjCreate(W04_DATANUM(0x12), NULL, TRUE);
        mbObjScaleSet(ball->objId, 0.3f, 0.3f, 0.3f);
        mbObjDispSet(ball->objId, FALSE);
        ball->breakObjId = mbObjCreate(W04_DATANUM(0x13), NULL, TRUE);
        mbObjScaleSet(ball->breakObjId, 0.3f, 0.3f, 0.3f);
        mbObjDispSet(ball->breakObjId, FALSE);
    }
}

void fn_1_99BC(void)
{
    HuVecF vel;
    float t;
    float dist;
    W04_SNOWBALL *ball;
    int i;

    for (ball = lbl_1_bss_950, i = 0; i < 16; i++, ball++) {
        if (!ball->activeF) {
            continue;
        }
        if (!ball->hitF) {
            t = (float)ball->time++ / ball->maxTime;
            vel = ball->vel;
            PSVECScale(&vel, &vel, 0.016666668f);
            PSVECAdd(&ball->pos, &vel, &ball->pos);
            ball->pos.y = mbBezierCalc(ball->startY, 100.0f + ball->startY, lbl_1_data_5E8.y, t);
            if (ball->time > ball->maxTime) {
                fn_1_9C18(i);
            } else {
                PSVECSubtract(&ball->pos, &lbl_1_data_5E8, &vel);
                dist = PSVECMag(&vel);
                if (dist > 700.0 && ball->pos.z < lbl_1_data_5E8.z) {
                    fn_1_9C18(i);
                    PSVECNormalize(&vel, &vel);
                    ball->pos.x = lbl_1_data_5E8.x + dist * vel.x;
                    ball->pos.y = lbl_1_data_5E8.y + dist * vel.y;
                    ball->pos.z = lbl_1_data_5E8.z + dist * vel.z;
                }
            }
            mbObjPosSetV(ball->objId, &ball->pos);
        } else if (mbObjMotionEndCheck(ball->breakObjId)) {
            ball->activeF = 0;
            mbObjDispSet(ball->breakObjId, FALSE);
        }
    }
}

void fn_1_9C18(int no)
{
    HuVecF pos;
    W04_SNOWBALL *ball;

    ball = &lbl_1_bss_950[no];
    mbObjDispSet(ball->objId, FALSE);
    mbObjPosGet(ball->objId, &pos);
    mbObjDispSet(ball->breakObjId, TRUE);
    mbObjPosSetV(ball->breakObjId, &pos);
    mbObjMotionTimeSet(ball->breakObjId, 0.0f);
    ball->hitF = 1;
}

s32 fn_1_9CA0(int playerNo)
{
    float rotY;
    W04_SNOWBALL *ball;
    int i;
    char *hook;

    for (ball = lbl_1_bss_950, i = 0; i < 16; i++, ball++) {
        if (!ball->activeF) {
            break;
        }
    }
    if (i >= 16) {
        return -1;
    }
    ball->activeF = 1;
    ball->hitF = 0;
    ball->playerNo = playerNo;
    hook = CharModelItemHookGet(GwPlayer[playerNo].charNo, 4, 0);
    Hu3DModelObjPosGet(mbPlayerModelIDGet(playerNo), hook, &ball->pos);
    ball->startY = ball->pos.y;
    rotY = mbPlayerRotYGet(playerNo);
    ball->vel.x = 1500.0f * mbSinDeg(rotY);
    ball->vel.y = 0.0f;
    ball->vel.z = 1500.0f * mbCosDeg(rotY);
    ball->time = 0;
    ball->maxTime = 30;
    mbObjDispSet(ball->objId, TRUE);
    return i;
}

void fn_1_9DFC(void)
{
    int list[4];
    HuVecF dir;
    float dist;
    int coinNum;
    W04_SNOWBALL *ball;
    W04_SNOWPLAYER *work;
    int i;
    int j;
    int num;
    int team;

    for (ball = lbl_1_bss_950, i = 0; i < 16; i++, ball++) {
        if (!ball->activeF || ball->hitF) {
            continue;
        }
        num = 0;
        for (work = lbl_1_bss_C50, j = 0; j < 4; j++, work++) {
            if (work->mode >= 2) {
                continue;
            }
            if (ball->playerNo == j) {
                continue;
            }
            PSVECSubtract(&ball->pos, &work->pos, &dir);
            dir.y = 0.0f;
            dist = PSVECMag(&dir);
            if (dist < 100.0) {
                list[num++] = j;
            }
        }
        if (num == 0) {
            continue;
        }
        j = list[mbRandMod(num)];
        fn_1_9C18(i);
        work = &lbl_1_bss_C50[j];
        if (work->blinkTime != 0) {
            continue;
        }
        if (lbl_1_bss_D90) {
            continue;
        }
        coinNum = mbRandMod(2) + 3;
        if (!GWTeamGet()) {
            if (lbl_1_bss_D80[j] >= coinNum) {
                coinNum = fn_1_A80C(j, coinNum);
            } else {
                coinNum = fn_1_A80C(j, lbl_1_bss_D80[j]);
            }
            lbl_1_bss_D80[j] -= coinNum;
        } else {
            team = GWPlayerTeamGet(j);
            if (lbl_1_bss_D80[team] >= coinNum) {
                coinNum = fn_1_A80C(j, coinNum);
            } else {
                coinNum = fn_1_A80C(j, lbl_1_bss_D80[team]);
            }
            lbl_1_bss_D80[team] -= coinNum;
        }
        fn_1_89EC(j, &ball->vel);
    }
}

void fn_1_A170(void)
{
    HuVecF dir;
    HuVecF normal;
    float dot;
    float dist;
    float scale;
    W04_COIN *coin;
    int i;

    for (coin = lbl_1_bss_590, i = 0; i < 16; i++, coin++) {
        if (!coin->activeF) {
            continue;
        }
        coin->vel.y += -49.000004f;
        coin->pos.x += 0.016666668f * coin->vel.x;
        coin->pos.y += 0.016666668f * coin->vel.y;
        coin->pos.z += 0.016666668f * coin->vel.z;
        coin->rot.y += coin->rotSpeed;
        if (coin->pos.y < 50.0f + lbl_1_data_5E8.y && coin->vel.y < 0.0f) {
            coin->vel.y = 0.3f * -coin->vel.y;
            coin->pos.y = 50.0f + lbl_1_data_5E8.y;
            if (coin->time < 0) {
                coin->time = 180;
                mbAudFXPlay(18);
            }
        }
        dir.x = coin->pos.x - lbl_1_data_5E8.x;
        dir.y = 0.0f;
        dir.z = coin->pos.z - lbl_1_data_5E8.z;
        dist = PSVECMag(&dir);
        if (dist > 600.0) {
            PSVECNormalize(&dir, &dir);
            coin->pos.x = lbl_1_data_5E8.x + 600.0 * dir.x;
            coin->pos.z = lbl_1_data_5E8.z + 600.0 * dir.z;
            normal.x = coin->pos.x - lbl_1_data_5E8.x;
            normal.y = 0.0f;
            normal.z = coin->pos.z - lbl_1_data_5E8.z;
            PSVECNormalize(&normal, &normal);
            dot = -coin->vel.x * normal.x + -coin->vel.z * normal.z;
            coin->vel.x += 2.0f * normal.x * dot;
            coin->vel.z += 2.0f * normal.z * dot;
            coin->vel.x *= 0.5f;
            coin->vel.z *= 0.5f;
        }
        if (coin->time > 0) {
            if (coin->time < 60U) {
                mbCoinObjDispSet(coin->coinId, (coin->time & 4) != 0);
            }
            if (--coin->time == 0) {
                coin->activeF = 0;
                mbCoinObjDispSet(coin->coinId, FALSE);
                mbObjDispSet(coin->shadowId, FALSE);
                continue;
            }
            coin->vel.x *= 0.95f;
            coin->vel.z *= 0.95f;
        }
        mbCoinObjPosSetV(coin->coinId, &coin->pos);
        mbCoinObjRotSetV(coin->coinId, &coin->rot);
        mbObjPosSet(coin->shadowId, coin->pos.x, 20.0f + lbl_1_data_5E8.y, coin->pos.z);
        mbObjRotSet(coin->shadowId, 0.0f, coin->rot.y, 0.0f);
        scale = 1.0f - (coin->pos.y - lbl_1_data_5E8.y) / 1500.0f;
        if (scale < 0.0f) {
            scale = 0.0f;
        } else if (scale > 1.0f) {
            scale = 1.0f;
        }
        mbObjScaleSet(coin->shadowId, scale, 1.0f, scale);
    }
}

s32 fn_1_A660(int playerNo)
{
    float angle;
    float speed;
    W04_COIN *coin;
    int i;
    W04_SNOWPLAYER *work;

    coin = lbl_1_bss_590;
    work = &lbl_1_bss_C50[playerNo];
    for (i = 0; i < 16; i++, coin++) {
        if (!coin->activeF) {
            break;
        }
    }
    if (i >= 16) {
        return -1;
    }
    coin->activeF = 1;
    angle = 360.0f * frandf();
    speed = 200.0f + 200.0f * frandf();
    coin->pos = work->pos;
    coin->vel.x = speed * mbCosDeg(angle);
    coin->vel.y = 1200.0f + 400.0f * frandf();
    coin->vel.z = speed * mbSinDeg(angle);
    coin->rot.x = coin->rot.y = coin->rot.z = 0.0f;
    coin->rotSpeed = 8.0f * (frandf() - 0.5f);
    coin->time = -1;
    mbCoinObjDispSet(coin->coinId, TRUE);
    mbObjDispSet(coin->shadowId, TRUE);
    return i;
}

s32 fn_1_A80C(int playerNo, int num)
{
    int i;
    int count;

    count = 0;
    for (i = 0; i < num; i++) {
        if (fn_1_A660(playerNo) >= 0) {
            count++;
        }
    }
    return count;
}

/* @@PART4@@ */
void fn_1_A9E0(int no)
{
    W04_COIN *coin = &lbl_1_bss_590[no];

    mbCoinEffCreate(&coin->pos);
    mbCoinObjDispSet(coin->coinId, FALSE);
    mbObjDispSet(coin->shadowId, FALSE);
    coin->activeF = FALSE;
}

void fn_1_AA44(void)
{
    int i;
    int j;
    W04_COIN *coin;
    W04_SNOWPLAYER *player;
    int num;
    int teamNo;
    float dist;
    int list[4];
    HuVecF diff;

    for (coin = lbl_1_bss_590, i = 0; i < 16; i++, coin++) {
        if (!coin->activeF) {
            continue;
        }
        num = 0;
        for (player = lbl_1_bss_C50, j = 0; j < 4; j++, player++) {
            if (player->mode != 0) {
                continue;
            }
            PSVECSubtract(&coin->pos, &player->pos, &diff);
            if (diff.y >= 200.0f) {
                continue;
            }
            diff.y = 0.0f;
            dist = PSVECMag(&diff);
            if (dist < 100.0) {
                list[num++] = j;
            }
        }
        if (num == 0) {
            continue;
        }
        j = list[mbRandMod(num)];
        fn_1_A9E0(i);
        if (!GWTeamGet()) {
            lbl_1_bss_D80[j]++;
        } else {
            teamNo = GwPlayer[j].team;
            lbl_1_bss_D80[teamNo]++;
        }
    }
}

void fn_1_AC0C(void)
{
}

HuVecF lbl_1_data_64C = { 0.0f, -100.0f, -50.0f };
HuVecF lbl_1_data_658 = { -45.0f, 0.0f, 0.0f };
s32 lbl_1_data_664[3] = { 0x930010, 0x8E0015, 0x93004A };
int lbl_1_data_670[4] = { 1, 1, 1, 1 };
HuVecF lbl_1_data_680 = { 0.0f, 3300.0f, 10.0f };
HuVecF lbl_1_data_68C = { 0.0f, 1.0f, 0.0f };
HuVecF lbl_1_data_698 = { 0.0f, 0.0f, 0.0f };

void fn_1_AC10(int playerNo, s16 masuId)
{
    int i;
    W04_COINPLAYER *work;
    int j;
    W04_COIN *coin;
    s16 winId;
    int col;
    int row;
    int timer;
    int count;
    GAMEMESID mesId;
    char *hookName;
    s16 helpWin;
    float dist;
    HUPROCESS *proc;
    HuVecF vec;
    int times[30];

    proc = HuPrcCurrentGet();
    mbWipeSpecialFadeInCreate(1, 1);
    lbl_1_bss_122C = 0;
    mbStatusDispForceSetAll(FALSE);
    mbCameraMovePos(&lbl_1_data_5E8, &lbl_1_data_658, &lbl_1_data_64C, 2800.0f, -1.0f, -1);
    memset(lbl_1_bss_420, 0, sizeof(lbl_1_bss_420));
    work = lbl_1_bss_420;
    Hu3DShadowCreate(30.0f, 20.0f, 5000.0f);
    Hu3DShadowTPLvlSet(0.6f);
    Hu3DShadowPosSet(&lbl_1_data_680, &lbl_1_data_68C, &lbl_1_data_698);
    Hu3DShadowColSet(32, 0, 64);
    mbObjShadowMapSet(lbl_1_bss_7280.shadowObj);
    for (i = 0; i < 4; i++, work++) {
        mbPlayerColSnapPlayerSet(i, FALSE);
        work->rotY = 0.0f;
        mbPlayerRotYSet(i, work->rotY);
        work->pos.x = (lbl_1_data_5E8.x - 300.0f) + 600.0f * (i % 2);
        work->pos.y = 10.0f + lbl_1_data_5E8.y;
        work->pos.z = (lbl_1_data_5E8.z - 300.0f) + 600.0f * (i / 2);
        mbPlayerPosSetV(i, &work->pos);
        work->unk40 = -1;
        for (j = 0; j < sizeof(lbl_1_data_664) / sizeof(s32); j++) {
            work->motId[j] = mbPlayerMotionCreate(i, lbl_1_data_664[j]);
        }
        work->objId[0] = mbObjCreate(W04_DATANUM(0x16), NULL, FALSE);
        hookName = CharModelItemHookGet(GwPlayer[i].charNo, 4, 2);
        mbObjHookSet(mbPlayerObjIDGet(i), hookName, work->objId[0]);
        work->objId[1] = mbObjCreate(W04_DATANUM(0x16), NULL, FALSE);
        hookName = CharModelItemHookGet(GwPlayer[i].charNo, 4, 3);
        mbObjHookSet(mbPlayerObjIDGet(i), hookName, work->objId[1]);
        mbObjShadowSet(mbPlayerObjIDGet(i));
    }
    memset(lbl_1_bss_D80, 0, sizeof(lbl_1_bss_D80));
    memset(lbl_1_bss_60, 0, sizeof(lbl_1_bss_60));
    for (coin = lbl_1_bss_60, i = 0; i < 16; i++, coin++) {
        coin->activeF = FALSE;
        coin->coinId = mbCoinCreate2();
        coin->shadowId = mbObjCreate(W04_DATANUM(0x15), NULL, TRUE);
        mbObjLayerSet(coin->shadowId, 3);
        mbCoinObjDispSet(coin->coinId, FALSE);
        mbObjDispSet(coin->shadowId, FALSE);
    }
    count = 0;
    for (i = 0; i < 30; i++) {
        times[i] = i * 780 / 30u;
    }
    vec.z = 0.0f;
    for (row = 0; row < 12; row++) {
        for (col = 0; col < 12; col++) {
            vec.x = 65.0 + (-650.0 + 130.0 * (col - 1));
            vec.y = 65.0 + (-650.0 + 130.0 * (row - 1));
            dist = PSVECMag(&vec);
            if (dist < 650.0) {
                lbl_1_bss_D94[row][col].val = 0.0f;
            } else {
                lbl_1_bss_D94[row][col].val = -1.0f;
            }
        }
    }
    mbWipeSpecialFadeOutCreate(1, 30);
    winId = mbWinCreate(2, 0x32000F, 6);
    mbWinPlayerDisable(winId, -1);
    mbAudGuidePlay(0x3B5);
    mbWinWait(winId);
    winId = mbWinCreate(2, 0x320010, 6);
    mbWinPlayerDisable(winId, -1);
    mbAudGuidePlay(0x3B6);
    mbWinWait(winId);
    winId = mbWinCreate(2, 0x32000A, 6);
    mbAudGuidePlay(0x3B5);
    mbWinPause(winId);
    HuPrcSleep(90);
    mbWinKill(winId);
    helpWin = mbWinCreateHelp(0x320013);
    mbWinPosSet(helpWin, 240, 400);
    lbl_1_bss_D90 = 0;
    mesId = GameMesCreate(1, 15, -1, -1);
    HuSprGrpDrawNoSet(GameMesGet(mesId)->grpId[0], 32);
    timer = 900;
    for (i = 0; i < 1080u; i++) {
        for (j = 0; j < 4; j++) {
            fn_1_B7CC(j);
        }
        if (count < 30 && i == times[count]) {
            fn_1_C810();
            count++;
        }
        fn_1_C52C();
        fn_1_C080();
        fn_1_CA00();
        for (work = lbl_1_bss_420, j = 0; j < 4; j++, work++) {
            mbPlayerPosSetV(j, &work->pos);
            mbPlayerRotYSet(j, work->rotY);
        }
        if (timer >= 0) {
            timer--;
            if (timer >= 0) {
                GameMesDispSet(mesId, 1, (timer + 59) / 60);
            } else {
                lbl_1_bss_D90 = 1;
                GameMesDispSet(mesId, 2, -1);
            }
        }
        HuPrcVSleep();
    }
    mbWipeDissolveFadeOut();
    mbWinKill(helpWin);
    for (work = lbl_1_bss_420, i = 0; i < 4; i++, work++) {
        mbPlayerRotYSet(i, 0.0f);
        work->pos.x = (lbl_1_data_5E8.x - 300.0f) + 600.0f * (i % 2);
        work->pos.y = lbl_1_data_5E8.y;
        work->pos.z = (lbl_1_data_5E8.z - 300.0f) + 600.0f * (i / 2);
        mbPlayerPosSetV(i, &work->pos);
        mbPlayerMotionSet(i, 1, HU3D_MOTATTR_LOOP);
        mbPlayerDispSet(i, TRUE);
        mbObjHookReset(mbPlayerObjIDGet(i));
        for (j = 0; j < 2; j++) {
            if (work->objId[j]) {
                mbObjKill(work->objId[j]);
                work->objId[j] = 0;
            }
        }
    }
    for (coin = lbl_1_bss_60, i = 0; i < 16; i++, coin++) {
        mbCoinObjNumDec(coin->coinId);
        mbObjKill(coin->shadowId);
    }
    mbWipeDissolveFadeIn();
    HuPrcSleep(30);
    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_D80[i] > 0) {
            mbPlayerMotionShiftSet(i, 7, 0.0f, 8.0f, 0);
            CharFXPlay(GwPlayer[i].charNo, 0x23F);
        } else {
            mbPlayerMotionShiftSet(i, 8, 0.0f, 8.0f, 0);
            CharFXPlay(GwPlayer[i].charNo, 0x249);
        }
    }
    mbCoinAddAllProcExecV(lbl_1_bss_D80, lbl_1_data_670, TRUE);
    HuPrcSleep(60);
    work = lbl_1_bss_420;
    for (i = 0; i < 4; i++, work++) {
        for (j = 0; j < sizeof(lbl_1_data_664) / sizeof(s32); j++) {
            mbPlayerMotionKill(i, work->motId[j]);
        }
    }
    HuDataDirClose(W04_DIR);
}

void fn_1_B7CC(int playerNo)
{
    W04_COINPLAYER *work = &lbl_1_bss_420[playerNo];
    s8 padNo = GwPlayer[playerNo].padNo;
    s16 motNo = -1;
    u16 btn;
    int attr;
    float stkX;
    float stkY;
    float mag;
    float speed;
    float velMag;
    HuVecF stk;

    switch (work->mode) {
        case 0:
            if (lbl_1_bss_D90 == 0) {
                if (!GwPlayer[playerNo].comF) {
                    stk.x = mbPadStkXGet(padNo);
                    stk.y = mbPadStkYGet(padNo);
                    btn = HuPadBtnDown[padNo];
                } else {
                    btn = fn_1_CB6C(playerNo, &stk);
                }
            } else {
                stk.x = stk.y = 0.0f;
                btn = 0;
            }
            stkX = stk.x;
            stkY = -stk.y;
            mag = W04Sqrtf(stkX * stkX + stkY * stkY);
            if (mag > 0.0f) {
                stkX /= mag;
                stkY /= mag;
                if (mag > 72.0f) {
                    mag = 72.0f;
                }
                speed = (2000.0f * mag) / 72.0f;
                work->vel.x += (1.0f / 60.0f) * (stkX * speed);
                work->vel.z += (1.0f / 60.0f) * (stkY * speed);
                velMag = W04Sqrtf(work->vel.x * work->vel.x + work->vel.z * work->vel.z);
                if (velMag != 0.0f) {
                    work->vel.x /= velMag;
                    work->vel.z /= velMag;
                    if (velMag > 1000.0f) {
                        velMag = 1000.0f;
                    }
                    work->vel.x *= velMag;
                    work->vel.z *= velMag;
                }
                work->rotY = mbAngleEaseOut(work->rotY, 180.0 * (atan2(stkX, stkY) / M_PI), 0.2f);
                motNo = work->motId[2];
                attr = HU3D_MOTATTR_LOOP;
            } else {
                motNo = 1;
                attr = HU3D_MOTATTR_LOOP;
            }
            work->pos.x += (1.0f / 60.0f) * work->vel.x;
            work->pos.z += (1.0f / 60.0f) * work->vel.z;
            work->vel.x *= 0.99f;
            work->vel.z *= 0.99f;
            if (motNo >= 0 && mbObjMotionShiftIDGet(mbPlayerObjIDGet(playerNo)) < 0) {
                mbPlayerMotionShiftSet(playerNo, motNo, 0.0f, 8.0f, attr);
            }
            break;
        case 1:
            work->pos.x += (1.0f / 60.0f) * work->vel.x;
            work->pos.z += (1.0f / 60.0f) * work->vel.z;
            work->vel.x *= 0.99f;
            work->vel.z *= 0.99f;
            if (mbPlayerMotionEndCheck(playerNo)) {
                work->mode = 2;
                work->time = 0;
                work->maxTime = 30;
                mbPlayerMotionShiftSet(playerNo, 6, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
                mbPlayerMotionSpeedSet(playerNo, 1.0f);
                work->vel.x = work->vel.z = 0.0f;
            }
            break;
        case 2:
            if (++work->time > work->maxTime) {
                work->mode = 3;
                mbPlayerMotionShiftSet(playerNo, work->motId[1], 0.0f, 8.0f, 0);
            }
            break;
        case 3:
            if (mbPlayerMotionEndCheck(playerNo)) {
                work->mode = 0;
                work->blinkTime = 90;
            }
            break;
    }
    if (work->blinkTime != 0) {
        if (--work->blinkTime == 0) {
            mbPlayerDispSet(playerNo, TRUE);
            work->hitF = FALSE;
        } else {
            mbPlayerDispSet(playerNo, (work->blinkTime & 4) != 0);
        }
    }
}

void fn_1_BF98(int playerNo, HuVecF *dir)
{
    W04_COINPLAYER *work = &lbl_1_bss_420[playerNo];
    HuVecF vel;

    work->hitF = TRUE;
    work->mode = 1;
    mbPlayerMotionShiftSet(playerNo, work->motId[0], 0.0f, 8.0f, 0);
    mbPlayerMotionSpeedSet(playerNo, 2.0f);
    PSVECNormalize(dir, &vel);
    PSVECScale(&vel, &vel, 500.0f);
    work->vel = vel;
    mbAudFXPlay(0x5D8);
    omVibrate(playerNo, 20, 7, 3);
}

void fn_1_C080(void)
{
    int i;

    for (i = 0; fn_1_C0C4() && i < 50; i++) {
    }
}

int fn_1_C0C4(void)
{
    int i;
    W04_COINPLAYER *a;
    int j;
    int count;
    W04_COINPLAYER *b;
    float dist;
    float scale;
    float eps;
    HuVecF diff;
    HuVecF push[4];

    count = 0;
    eps = 0.0001f;
    for (i = 0; i < 4; i++) {
        push[i].x = push[i].y = push[i].z = 0.0f;
    }
    for (i = 0; i < 3; i++) {
        a = &lbl_1_bss_420[i];
        for (j = i + 1; j < 4; j++) {
            b = &lbl_1_bss_420[j];
            PSVECSubtract(&a->pos, &b->pos, &diff);
            dist = PSVECMag(&diff);
            if (dist < 100.0) {
                PSVECNormalize(&diff, &diff);
                scale = 0.5 * (100.0 - dist) + eps;
                PSVECScale(&diff, &diff, scale);
                PSVECAdd(&push[i], &diff, &push[i]);
                PSVECSubtract(&push[j], &diff, &push[j]);
                if (lbl_1_bss_D90 == 0) {
                    if (!a->hitF) {
                        fn_1_BF98(i, &diff);
                    }
                    if (!b->hitF) {
                        PSVECScale(&diff, &diff, -1.0f);
                        fn_1_BF98(j, &diff);
                    }
                }
                count++;
            }
        }
    }
    for (i = 0; i < 4; i++) {
        a = &lbl_1_bss_420[i];
        PSVECAdd(&a->pos, &push[i], &a->pos);
        diff.x = a->pos.x - lbl_1_data_5E8.x;
        diff.y = 0.0f;
        diff.z = a->pos.z - lbl_1_data_5E8.z;
        dist = PSVECMag(&diff);
        if (dist > 600.0) {
            PSVECNormalize(&diff, &diff);
            a->pos.x = lbl_1_data_5E8.x + 600.0 * diff.x;
            a->pos.z = lbl_1_data_5E8.z + 600.0 * diff.z;
        }
    }
    return count;
}

void fn_1_C52C(void)
{
    W04_COIN *coin;
    int i;
    float scale;

    for (coin = lbl_1_bss_60, i = 0; i < 16; i++, coin++) {
        if (!coin->activeF) {
            continue;
        }
        coin->vel.y += -16.333334f;
        coin->pos.x += (1.0f / 60.0f) * coin->vel.x;
        coin->pos.y += (1.0f / 60.0f) * coin->vel.y;
        coin->pos.z += (1.0f / 60.0f) * coin->vel.z;
        coin->rot.y += coin->rotSpeed;
        if (coin->pos.y < 50.0f + lbl_1_data_5E8.y && coin->vel.y < 0.0f) {
            coin->vel.y = 0.3f * -coin->vel.y;
            coin->pos.y = 50.0f + lbl_1_data_5E8.y;
            if (coin->time < 0) {
                coin->time = 180;
                mbAudFXPlay(0x12);
            }
        }
        if (coin->time > 0) {
            if (coin->time < 60u) {
                mbCoinObjDispSet(coin->coinId, (coin->time & 4) != 0);
            }
            if (--coin->time == 0) {
                coin->activeF = FALSE;
                mbCoinObjDispSet(coin->coinId, FALSE);
                mbObjDispSet(coin->shadowId, FALSE);
                continue;
            }
        }
        mbCoinObjPosSetV(coin->coinId, &coin->pos);
        mbCoinObjRotSetV(coin->coinId, &coin->rot);
        mbObjPosSet(coin->shadowId, coin->pos.x, lbl_1_data_5E8.y, coin->pos.z);
        mbObjRotSet(coin->shadowId, 0.0f, coin->rot.y, 0.0f);
        scale = 1.0f - (coin->pos.y - lbl_1_data_5E8.y) / 1500.0f;
        if (scale < 0.0f) {
            scale = 0.0f;
        } else if (scale > 1.0f) {
            scale = 1.0f;
        }
        mbObjScaleSet(coin->shadowId, scale, 1.0f, scale);
    }
}

void fn_1_C810(void)
{
    W04_COIN *coin;
    int i;
    float angle;
    float radius;

    for (coin = lbl_1_bss_60, i = 0; i < 16; i++, coin++) {
        if (!coin->activeF) {
            break;
        }
    }
    if (i < 16) {
        coin->activeF = TRUE;
        angle = 360.0f * frandf();
        radius = 650.0 * frandf();
        coin->pos.x = lbl_1_data_5E8.x + radius * mbCosDeg(angle);
        coin->pos.y = 1500.0f + lbl_1_data_5E8.y;
        coin->pos.z = lbl_1_data_5E8.z + radius * mbSinDeg(angle);
        coin->vel.x = coin->vel.y = coin->vel.z = 0.0f;
        coin->rot.x = coin->rot.y = coin->rot.z = 0.0f;
        coin->rotSpeed = 8.0f * (frandf() - 0.5f);
        coin->time = -1;
        mbCoinObjDispSet(coin->coinId, TRUE);
        mbObjDispSet(coin->shadowId, TRUE);
    }
}

void fn_1_C99C(int no)
{
    W04_COIN *coin = &lbl_1_bss_60[no];

    mbCoinEffCreate(&coin->pos);
    mbCoinObjDispSet(coin->coinId, FALSE);
    mbObjDispSet(coin->shadowId, FALSE);
    coin->activeF = FALSE;
}

void fn_1_CA00(void)
{
    int i;
    int j;
    W04_COIN *coin;
    int k;
    int num;
    W04_COINPLAYER *player;
    float dist;
    int list[4];
    HuVecF diff;

    for (coin = lbl_1_bss_60, i = 0; i < 16; i++, coin++) {
        if (!coin->activeF) {
            continue;
        }
        num = 0;
        for (player = lbl_1_bss_420, j = 0; j < 4; j++, player++) {
            PSVECSubtract(&coin->pos, &player->pos, &diff);
            if (diff.y >= 200.0f) {
                continue;
            }
            diff.y = 0.0f;
            dist = PSVECMag(&diff);
            if (dist < 100.0) {
                list[num++] = j;
            }
        }
        if (num == 0) {
            continue;
        }
        j = list[mbRandMod(num)];
        fn_1_C99C(i);
        lbl_1_bss_D80[j]++;
    }
}

u16 fn_1_CB6C(int playerNo, HuVecF *stk)
{
    W04_COINPLAYER *work;
    W04_POINT target;
    W04_POINT next;
    W04_POINT pt;
    HuVecF dst;
    HuVecF pos;
    HuVecF dir;
    W04_POINT queue[100];
    int i;
    int j;
    s16 head;
    s16 tail;
    int dist;
    float angle;

    work = &lbl_1_bss_420[playerNo];
    work->cell.x = (int)((650.0 + work->pos.x) / 130.0) + 1;
    work->cell.y = (int)((650.0 + work->pos.z) / 130.0) + 1;
    fn_1_D020(playerNo);
    for (i = 0; i < 12; i++) {
        for (j = 0; j < 12; j++) {
            lbl_1_bss_D94[i][j].dist = 0;
        }
    }
    queue[0] = work->cell;
    lbl_1_bss_D94[work->cell.y][work->cell.x].dist = 1;
    head = 0;
    tail = 1;
    do {
        dist = lbl_1_bss_D94[queue[head].y][queue[head].x].dist + 1;
        for (i = 0; i < 8; i++) {
            pt.x = queue[head].x + lbl_1_data_5A8[i].x;
            pt.y = queue[head].y + lbl_1_data_5A8[i].y;
            if (lbl_1_bss_D94[pt.y][pt.x].dist == 0 && lbl_1_bss_D94[pt.y][pt.x].val >= 0.0f) {
                lbl_1_bss_D94[pt.y][pt.x].dist = dist;
                queue[tail++] = pt;
            }
        }
        head++;
    } while (head != tail);
    if (fn_1_6BB0(&target)) {
        fn_1_6DC0(&work->cell, &target, &next);
        dst.x = 65.0 + (-650.0 + 130.0 * (next.x - 1));
        dst.y = 0.0f;
        dst.z = 65.0 + (-650.0 + 130.0 * (next.y - 1));
        mbPlayerPosGet(playerNo, &pos);
        PSVECSubtract(&dst, &pos, &dir);
        dir.y = 0.0f;
        if (work->cell.x != target.x || work->cell.y != target.y) {
            angle = 180.0 * (atan2(dir.x, dir.z) / M_PI);
            stk->x = 70.0f * mbSinDeg(angle);
            stk->y = 70.0f * -mbCosDeg(angle);
        } else {
            stk->x = stk->y = 0.0f;
        }
    } else {
        stk->x = stk->y = 0.0f;
    }
    return 0;
}

void fn_1_D020(int playerNo)
{
    int i;
    int j;
    W04_COIN *coin;
    W04_COINPLAYER *work;
    int k;
    float w;
    float dist;
    HuVecF cell;
    HuVecF vec;
    W04_POINT pt;

    work = &lbl_1_bss_420[playerNo];
    vec.z = 0.0f;
    for (i = 1; i < 11; i++) {
        for (j = 1; j < 11; j++) {
            if (lbl_1_bss_D94[i][j].val < 0.0f) {
                continue;
            }
            lbl_1_bss_D94[i][j].val = 0.0f;
            for (work = lbl_1_bss_420, k = 0; k < 4; k++, work++) {
                if (k == playerNo) {
                    continue;
                }
                cell.x = 65.0 + (-650.0 + 130.0 * j);
                cell.y = 65.0 + (-650.0 + 130.0 * i);
                vec.x = cell.x - (work->pos.x - lbl_1_data_5E8.x);
                vec.y = cell.y - (work->pos.z - lbl_1_data_5E8.z);
                dist = PSVECMag(&vec);
                if (dist < 1300.0) {
                    w = mbCosDeg(90.0 * (dist / 1300.0));
                    w *= w;
                    if (w > lbl_1_bss_D94[i][j].val) {
                        lbl_1_bss_D94[i][j].val = w;
                    }
                }
            }
        }
    }
    for (coin = lbl_1_bss_60, i = 0; i < 16; i++, coin++) {
        if (!coin->activeF) {
            continue;
        }
        pt.x = (int)((650.0 + coin->pos.x) / 130.0) + 1;
        pt.y = (int)((650.0 + coin->pos.z) / 130.0) + 1;
        w = lbl_1_bss_D94[pt.y][pt.x].val;
        if (w >= 0.0f) {
            w -= 0.5f;
            if (w < 0.0f) {
                w = 0.0f;
            }
            lbl_1_bss_D94[pt.y][pt.x].val = w;
        }
    }
}

HuVecF lbl_1_data_6A4[4] = {
    { -2128.0f, 905.0f, -188.0f },
    { -1488.0f, 1070.0f, -509.0f },
    { 859.0f, 1507.0f, -1160.0f },
    { 3693.0f, 1113.0f, -511.0f }
};

void fn_1_D3EC(void)
{
    MBOBJID *objP;
    int i;

    for (objP = lbl_1_bss_58, i = 0; i < 4; i++, objP++) {
        *objP = mbObjCreate(W04_DATANUM(8), NULL, FALSE);
        mbObjLayerSet(*objP, 3);
        mbObjAttrSet(*objP, HU3D_MOTATTR_LOOP);
        mbObjPosSetV(*objP, &lbl_1_data_6A4[i]);
        mbObjMotionTimeSet(*objP, mbRandMod(mbObjMotionMaxTimeGet(*objP)));
    }
}

void fn_1_D4F8(void)
{
    W04_BSS50 *work = &lbl_1_bss_50;

    work->objId = mbObjCreate(W04_DATANUM(0xB), NULL, TRUE);
    work->masuId = mbMasuFind_MAttrIdGet(-1, 0x400);
    work->activeF = FALSE;
    mbObjMotionSpeedSet(work->objId, 0.0f);
    mbObjDispSet(work->objId, FALSE);
}

void fn_1_D5B0(void)
{
    W04_BSS50 *work = &lbl_1_bss_50;

    mbObjDispSet(work->objId, TRUE);
    mbObjMotionTimeSet(work->objId, 0.0f);
    mbObjMotionSpeedSet(work->objId, 1.0f);
    work->activeF = TRUE;
}

void fn_1_D618(void)
{
    W04_BSS50 *work = &lbl_1_bss_50;

    if (work->activeF && mbObjMotionEndCheck(work->objId)) {
        work->activeF = FALSE;
        mbObjDispSet(work->objId, FALSE);
    }
}

int lbl_1_data_6D4[2] = { DATANUM(DATA_w04, 0xF), -1 };
int lbl_1_data_6DC[2] = { DATANUM(DATA_w04n, 0xF), -1 };

void fn_1_D674(void)
{
    W04_BSS44 *work = &lbl_1_bss_44;

    if (GwSystem.curTime == 0) {
        work->objId = mbObjCreate(DATANUM(DATA_w04, 0xE), lbl_1_data_6D4, TRUE);
    } else {
        work->objId = mbObjCreate(DATANUM(DATA_w04n, 0xE), lbl_1_data_6DC, TRUE);
    }
    mbObjAttrSet(work->objId, HU3D_MOTATTR_LOOP);
    mbObjPosSet(work->objId, -3200.0f, 1100.0f, -1950.0f);
    work->rotY = 65.0f;
    mbObjRotSet(work->objId, 0.0f, work->rotY, 0.0f);
    work->ballObjId = mbObjCreate(W04_DATANUM(0x10), NULL, TRUE);
    mbObjDispSet(work->ballObjId, FALSE);
}

void fn_1_D7C8(void)
{
    W04_BSS44 *work = &lbl_1_bss_44;
    int i;
    float t;
    HuVecF pos;
    HuVecF hookPos;

    mbWipeSpecialFadeInCreate(1, 1);
    mbObjMotionSet(work->objId, 1, HU3D_MOTATTR_LOOP);
    mbObjMotionSpeedSet(work->objId, 0.0f);
    mbObjPosGet(work->objId, &pos);
    mbCameraMovePos(&pos, NULL, NULL, 2800.0f, -1.0f, -1);
    mbObjDispSet(work->ballObjId, TRUE);
    mbObjHookSet(work->objId, "y_h1", work->ballObjId);
    mbObjPosSet(work->ballObjId, 0.0f, 0.0f, 0.0f);
    mbWipeSpecialFadeOutCreate(1, 30);
    mbObjMotionSpeedSet(work->objId, 1.0f);
    mbAudFXDelaySet(18);
    mbAudFXPlay(0x5DC);
    HuPrcSleep(31);
    Hu3DModelObjPosGet(mbObjModelIDGet(work->objId), "y_h1", &hookPos);
    mbObjHookReset(work->objId);
    for (i = 0; i < 60u; i++) {
        t = i / 60.0f;
        pos.x = hookPos.x + 100.0f * (30.0f * (t * mbSinDeg(work->rotY)));
        pos.y = hookPos.y + 100.0f * (40.0f * mbSinDeg(90.0 * t));
        pos.z = hookPos.z + 100.0f * (30.0f * (t * mbCosDeg(work->rotY)));
        mbObjPosSetV(work->ballObjId, &pos);
        HuPrcVSleep();
    }
    mbWipeDissolveFadeOut();
    mbObjMotionSet(work->objId, 0, HU3D_MOTATTR_LOOP);
    mbObjDispSet(work->ballObjId, FALSE);
}

char *lbl_1_data_728[6] = { "mogura_h1", "mogura_h2", "mogura_h3", "mogura_h4", "mogura_h5", "mogura_h6" };

void fn_1_DA4C(void)
{
    MBOBJID *objP;
    W04_WORK *mapWork;
    int i;

    objP = lbl_1_bss_38;
    mapWork = &lbl_1_bss_7280;
    for (i = 0; i < 6; i++, objP++) {
        *objP = mbObjCreate(W04_DATANUM(0x1C), NULL, TRUE);
        mbObjHookSet(mapWork->mapObj, lbl_1_data_728[i], *objP);
        mbObjMotionSpeedSet(*objP, 0.0f);
    }
}

void fn_1_DB18(int no)
{
    MBOBJID *objP = &lbl_1_bss_38[no];

    mbObjMotionTimeSet(*objP, 0.0f);
    mbObjMotionSpeedSet(*objP, 1.0f);
    mbAudFXPlay(0x5DB);
}

char *lbl_1_data_768[4] = { "pengin_h1", "pengin_h2", "pengin_h3", "pengin_h4" };
int lbl_1_data_778[4] = { DATANUM(DATA_w04, 0x24), DATANUM(DATA_w04, 0x25), DATANUM(DATA_w04, 0x26), -1 };
int lbl_1_data_788[4] = { DATANUM(DATA_w04n, 0x24), DATANUM(DATA_w04n, 0x25), DATANUM(DATA_w04n, 0x26), -1 };
s32 lbl_1_data_798[4] = { 0, 0, 1, 1 };

void fn_1_DB84(void)
{
    W04_BSS8 *work;
    W04_WORK *mapWork;
    int i;

    work = lbl_1_bss_8;
    mapWork = &lbl_1_bss_7280;
    for (i = 0; i < 4; i++, work++) {
        if (GwSystem.curTime == 0) {
            work->objId = mbObjCreate(DATANUM(DATA_w04, 0x23), lbl_1_data_778, TRUE);
        } else {
            work->objId = mbObjCreate(DATANUM(DATA_w04n, 0x23), lbl_1_data_788, TRUE);
        }
        mbObjHookSet(mapWork->mapObj, lbl_1_data_768[i], work->objId);
        mbObjMotionSet(work->objId, 1, HU3D_MOTATTR_LOOP);
        work->activeF = FALSE;
        work->no = lbl_1_data_798[i];
    }
}

void fn_1_DC8C(int no)
{
    W04_BSS8 *work;
    int i;

    for (work = lbl_1_bss_8, i = 0; i < 4; i++, work++) {
        if (work->no == no) {
            work->activeF = TRUE;
            mbObjMotionShiftSet(work->objId, 2, 0.0f, 8.0f, 0);
        }
    }
}

void fn_1_DD1C(void)
{
    W04_BSS8 *work;
    int i;

    for (work = lbl_1_bss_8, i = 0; i < 4; i++, work++) {
        if (work->activeF && mbObjMotionEndCheck(work->objId)) {
            mbObjMotionShiftSet(work->objId, 1, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
            work->activeF = FALSE;
        }
    }
}

int lbl_1_data_7A8[2] = { DATANUM(DATA_w04, 0x1E), -1 };
int lbl_1_data_7B0[2] = { DATANUM(DATA_w04n, 0x1E), -1 };

void fn_1_DDB8(void)
{
    W04_BSS0 *work;
    int i;

    for (work = lbl_1_bss_0, i = 0; i < 1; i++, work++) {
        if (GwSystem.curTime == 0) {
            work->objId = mbObjCreate(DATANUM(DATA_w04, 0x1D), lbl_1_data_7A8, TRUE);
        } else {
            work->objId = mbObjCreate(DATANUM(DATA_w04n, 0x1D), lbl_1_data_7B0, TRUE);
        }
        mbObjAttrSet(work->objId, HU3D_MOTATTR_LOOP);
        work->activeF = FALSE;
    }
}

void fn_1_DE74(int no)
{
    W04_BSS0 *work = &lbl_1_bss_0[no];

    mbObjMotionSet(work->objId, 1, 0);
    mbObjMotionTimeSet(work->objId, 0.0f);
    work->activeF = TRUE;
}

void fn_1_DEDC(void)
{
    W04_BSS0 *work;
    int i;

    for (work = lbl_1_bss_0, i = 0; i < 1; i++, work++) {
        if (work->activeF && mbObjMotionEndCheck(work->objId)) {
            mbObjMotionShiftSet(work->objId, 0, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
            work->activeF = FALSE;
        }
    }
}

float fn_1_DF78(W04_CURVEFUNC func, HuVecF *a, HuVecF *b, HuVecF *c, HuVecF *d, float t)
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

float fn_1_E120(W04_CURVEFUNC func, HuVecF *a, HuVecF *b, HuVecF *c, HuVecF *d, float t)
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

float fn_1_E330(W04_CURVEFUNC func, HuVecF *a, HuVecF *b, HuVecF *c, HuVecF *d, float t, float len, int maxIter)
{
    float eps;
    int i;
    float diff;
    float speed;
    float prev;

    eps = 0.1f;
    i = 0;
    do {
        diff = fn_1_E120(func, a, b, c, d, t) - len;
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

float fn_1_E64C(W04_CURVEFUNC func, HuVecF *a, HuVecF *b, HuVecF *c, HuVecF *d, float t, float len, int maxIter)
{
    float eps;
    int i;
    float diff;
    float speed;
    float prev;

    eps = 0.1f;
    i = 0;
    do {
        diff = fn_1_DF78(func, a, b, c, d, t) - len;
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

float fn_1_E900(HuVecF *a, HuVecF *b, HuVecF *c, HuVecF *d, float t)
{
    HuVecF slope;

    slope.x = mbBezierCalcSlope(a->x, b->x, c->x, t);
    slope.y = mbBezierCalcSlope(a->y, b->y, c->y, t);
    slope.z = mbBezierCalcSlope(a->z, b->z, c->z, t);
    return PSVECMag(&slope);
}

float fn_1_E9A4(HuVecF *a, HuVecF *b, HuVecF *c, HuVecF *d, float t)
{
    HuVecF slope;

    slope.x = fn_1_EBA4(a->x, b->x, c->x, d->x, t);
    slope.y = fn_1_EBA4(a->y, b->y, c->y, d->y, t);
    slope.z = fn_1_EBA4(a->z, b->z, c->z, d->z, t);
    return PSVECMag(&slope);
}

float fn_1_EA60(HuVecF *a, HuVecF *b, HuVecF *c, HuVecF *d, float t)
{
    HuVecF slope;

    slope.x = mbHermiteCalcSlope(a->x, b->x, c->x, d->x, t);
    slope.y = mbHermiteCalcSlope(a->y, b->y, c->y, d->y, t);
    slope.z = mbHermiteCalcSlope(a->z, b->z, c->z, d->z, t);
    return PSVECMag(&slope);
}

float fn_1_EB1C(float a, float b, float c, float d, float t)
{
    float invTime = 1.0f - t;
    return (d * (t * (t * t))) + ((c * (invTime * ((3.0f * t) * t))) + ((a * (invTime * (invTime * invTime))) + (b * (invTime * ((3.0f * t) * invTime)))));
}

float fn_1_EBA4(float a, float b, float c, float d, float t)
{
    float tt = t * t;
    return ((3.0f * tt) * d) + ((c * ((-9.0f * tt) + (6.0f * t))) + ((a * (((-3.0f * tt) - (6.0f * t)) - 3.0f)) + (b * (3.0f + ((9.0f * tt) - (12.0f * t))))));
}

void fn_1_EC7C(HuVecF *a, HuVecF *b, HuVecF *c, HuVecF *d, HuVecF *dst, float t)
{
    dst->x = fn_1_EB1C(a->x, b->x, c->x, d->x, t);
    dst->y = fn_1_EB1C(a->y, b->y, c->y, d->y, t);
    dst->z = fn_1_EB1C(a->z, b->z, c->z, d->z, t);
}

void fn_1_EF3C(HuVecF *a, HuVecF *b, HuVecF *c, HuVecF *d, HuVecF *dst, float t)
{
    dst->x = fn_1_EBA4(a->x, b->x, c->x, d->x, t);
    dst->y = fn_1_EBA4(a->y, b->y, c->y, d->y, t);
    dst->z = fn_1_EBA4(a->z, b->z, c->z, d->z, t);
}

void fn_1_F2EC(HuVecF *src, int num, HuVecF *dst, float t)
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

float fn_1_F45C(int i, int k, float t)
{
    float a;
    float b;
    float d;

    if (k == 0) {
        if (t >= lbl_1_bss_7310[i] && t < lbl_1_bss_7310[i + 1]) {
            return 1.0f;
        } else {
            return 0.0f;
        }
    }
    d = lbl_1_bss_7310[i + k] - lbl_1_bss_7310[i];
    if (d > 0.0f) {
        a = ((t - lbl_1_bss_7310[i]) * fn_1_F45C(i, k - 1, t)) / d;
    } else {
        a = 0.0f;
    }
    d = lbl_1_bss_7310[i + k + 1] - lbl_1_bss_7310[i + 1];
    if (d > 0.0f) {
        b = ((lbl_1_bss_7310[i + k + 1] - t) * fn_1_F45C(i + 1, k - 1, t)) / d;
    } else {
        b = 0.0f;
    }
    return a + b;
}

void fn_1_F9D0(HuVecF *ctrl, int num, HuVecF *dst, float t)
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
    lbl_1_bss_7310 = knot;
    n = 0;
    for (i = 0; i <= degree; i++) {
        lbl_1_bss_7310[n++] = 0.0f;
    }
    for (i = 0; i < num - degree - 1; i++) {
        lbl_1_bss_7310[n++] = (float)(i + 1) / (num - degree);
    }
    for (i = 0; i <= degree; i++) {
        lbl_1_bss_7310[n++] = 1.0f;
    }
    pos.x = pos.y = pos.z = 0.0f;
    for (i = 0; i < num; i++) {
        w = fn_1_F45C(i, degree, t);
        pos.x += w * ctrl[i].x;
        pos.y += w * ctrl[i].y;
        pos.z += w * ctrl[i].z;
    }
    knotFree = lbl_1_bss_7310;
    HuMemDirectFree(knotFree);
    *dst = pos;
}

void fn_1_FC8C(HuVecF *list, int idx, int num, HuVecF *p0, HuVecF *p1, HuVecF *p2, HuVecF *p3)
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

void fn_1_FE68(HuVecF *list, int idx, int num, HuVecF *p0, HuVecF *p1, HuVecF *t0, HuVecF *t1)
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

void fn_1_FFB8(HuVecF *a, HuVecF *b, HuVecF *dst, float t)
{
    HuVecF diff;

    PSVECSubtract(b, a, &diff);
    PSVECScale(&diff, &diff, t);
    PSVECAdd(a, &diff, dst);
}

void fn_1_1001C(int playerNo, HuVecF *target, float rotY, float height, int time)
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

void fn_1_102BC(void)
{
    lbl_1_bss_730C = OSGetTick();
}

OSTick fn_1_102E8(void)
{
    return OSGetTick() - lbl_1_bss_730C;
}
/* @@END@@ */
