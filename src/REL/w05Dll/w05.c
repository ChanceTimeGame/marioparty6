/* @@HEAD@@ */
/* Retail calls these with other types than the board headers declare: hide the header
   prototypes while including, then redeclare (colours by value; results used without extsh) */
#define mbPlayerMetalColorSet mbPlayerMetalColorSet_ptr
#define mbMasuFind_TypeStepGet mbMasuFind_TypeStepGet_s16
#define mbMasuFind_MAttrStepGet mbMasuFind_MAttrStepGet_s16
#define mbPlayerMotionGet mbPlayerMotionGet_s16
#define Hu3D3Dto2D Hu3D3Dto2D_proto
#include "REL/w05Dll.h"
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


typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

/* .bss is laid out in reverse definition order */
MBOBJID lbl_1_bss_18;
OMOBJ *lbl_1_bss_14;
OMOBJ *lbl_1_bss_10;
OMOBJ *lbl_1_bss_C;
W05_WORK *lbl_1_bss_8;
W05_BOARDWORK *lbl_1_bss_4;
OMOBJ *lbl_1_bss_0;

HuVecF lbl_1_data_0 = { 2885.0f, 295.0f, 2670.0f };
HuVecF lbl_1_data_C = { 2885.0f, 295.0f, 2870.0f };
char *lbl_1_data_40[4] = { "shiphook1", "shiphook2", "shiphook3", "shiphook4" };
int lbl_1_data_50[3] = { 0x50004, DATANUM(DATA_w05, 0x27), DATANUM(DATA_w05, 0x26) };
/* unreferenced */
float lbl_1_data_5C[84] = {
    -1005.0f, 1.0f, 5265.0f, 300.0f, 50.0f, 1500.0f, -5095.0f, 400.0f, -190.0f, -4715.0f, 25.0f, -4835.0f,
    -4635.0f, 530.0f, -1435.0f, -4885.0f, 460.0f, -820.0f, 0.0f, 0.0f, 0.0f, 0.0f, 12.0f, 0.0f,
    0.0f, -10.0f, 0.0f, 0.0f, 105.0f, 0.0f, 0.0f, -10.0f, 0.0f, 0.0f, -10.0f, 0.0f,
    -1887.0f, 0.0f, -216.0f, -1887.0f, 78.0f, -617.0f, -1887.0f, 279.0f, -1014.0f, -1887.0f, 479.0f, -1410.0f,
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
    -3955.0f, 791.0f, 100.0f, -3487.0f, 791.0f, -200.0f, -3020.0f, 791.0f, -200.0f, -2470.0f, 791.0f, 90.0f,
    0.0f, 0.0f, 0.0f, 0.0f, -45.0f, 0.0f, 0.0f, -75.0f, 0.0f, 0.0f, -105.0f, 0.0f
};
char *lbl_1_data_1DC[4] = { "ukyasihook1", "ukyasihook2", "ukyasihook3", "ukyasihook4" };
char *lbl_1_data_214[4] = { "yasihook1", "yasihook2", "yasihook3", "yasihook4" };
char *lbl_1_data_254[5] = { "pslhook1", "pslhook2", "pslhook3", "pslhook4", "pslhook5" };
char *lbl_1_data_280[3] = { "rbhook1", "rbhook2", "rbhook3" };
char *lbl_1_data_2A0[2] = { "taruhook1", "taruhook2" };
char *lbl_1_data_2CC[3] = { "bananahook1", "bananahook2", "bananahook3" };
char *lbl_1_data_300[4] = { "hanahook1", "hanahook2", "hanahook3", "hanahook4" };
/* unreferenced */
float lbl_1_data_310[12] = {
    4102.0f, 656.0f, 2067.0f, -553.0f, 129.0f, 2898.0f, 0.0f, 0.0f, 0.0f, 0.0f, -18.0f, 0.0f
};
/* fn_1_F4: the opening view and the map camera */
HuVecF lbl_1_data_340 = { -37.0f, 0.0f, 0.0f };
HuVecF lbl_1_data_34C = { 136.0f, 90.0f, 952.0f };
float lbl_1_data_358 = 14510.0f;
/* unreferenced */
float lbl_1_data_35C[3] = { 276.0f, 0.0f, 0.0f };
HuVecF lbl_1_data_368 = { 0.0f, -159.0f, 1304.0f };
float lbl_1_data_374 = 16248.0f;

#define W05_RANDF() (0.0000000037252903f * mbRandMod(0x10000000))
static inline void *W05Malloc(s32 size)
{
    return HuMemDirectMallocNum(HEAP_HEAP, size, HU_MEMNUM_OVL);
}

static inline void W05Free(void *ptr)
{
    HuMemDirectFree(ptr);
}

static inline float W05SinDeg(float deg)
{
    return mbSinDeg(deg);
}

static inline float W05CosDeg(float deg)
{
    return mbCosDeg(deg);
}

/* Copies through float registers (a plain struct assignment copies words) */
static inline void W05VecCopy(HuVecF *dst, HuVecF *src)
{
    float x = src->x;
    float y = src->y;
    float z = src->z;
    dst->x = x;
    dst->y = y;
    dst->z = z;
}

/* MSL's sqrtf with plain constants (0.5 and 3.0 sit in this unit's .rodata pool) */
static inline float W05Sqrtf(float x)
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
static inline int W05HandicapGet(int playerNo)
{
    return GwPlayer[playerNo].handicap;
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
    mbObjectSetup(4, fn_1_F4, fn_1_1D50);
}

/* @@PART2@@ */
/* @@PART3@@ */
/* @@PART4@@ */
/* @@PART5@@ */
/* @@PART6@@ */
/* @@PART7@@ */
/* @@PART8@@ */
/* @@PART9@@ */
/* @@PART10@@ */
/* @@END@@ */
