/* @@HEAD@@ */
/* Retail calls these with other types than the board headers declare: hide the header
   prototypes while including, then redeclare (part 2: colours by value; parts 3/6: results
   used without extsh) */
#define mbPlayerMetalColorSet mbPlayerMetalColorSet_ptr
#define mbMasuFind_TypeStepGet mbMasuFind_TypeStepGet_s16
#define mbPlayerMotionGet mbPlayerMotionGet_s16
#include "REL/w06Dll.h"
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
#include "game/board/snpc.h"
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
#include "game/printfunc.h"

/* sprite.h leaves it out (WipeImage breaks with it) */
void HuSprTexLoad(ANIMDATA *anim, s16 bmpNo, s16 texMapId, GXTexWrapMode wrapS, GXTexWrapMode wrapT, GXTexFilter filter);
s16 HmfInverseMtxF3X3(Mtx src, Mtx dst);

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

/* .bss is laid out in reverse definition order */
MBOBJID lbl_1_bss_4B4;
W06_BOARDWORK *lbl_1_bss_4B0;
W06_WORK lbl_1_bss_404;
W06_BSS2E4 lbl_1_bss_2E4[4][3];
s32 lbl_1_bss_2AC[14];
W06_BSS7C lbl_1_bss_7C;
s16 lbl_1_bss_74[4];
HuVecF lbl_1_bss_68;
s32 lbl_1_bss_64;
s16 lbl_1_bss_60;
s32 lbl_1_bss_48[6];
s32 lbl_1_bss_30[6];
float lbl_1_bss_2C;
float lbl_1_bss_28;
float lbl_1_bss_24;
s32 lbl_1_bss_20;
s32 lbl_1_bss_1C;
OMOBJ *lbl_1_bss_18;
s32 lbl_1_bss_14;
s32 lbl_1_bss_10;
static u32 lbl_1_bss_C; /* 4 bytes above lbl_1_bss_8 (its symbol is 8 bytes) */
s32 lbl_1_bss_8;
static u32 lbl_1_bss_4; /* 4 bytes above lbl_1_bss_0 */
OMOBJ *lbl_1_bss_0;

s32 lbl_1_data_0[3] = { 0, 0, -1 };
HuVecF lbl_1_data_C[6] = {
    { -3169.0f, 57.0f, 3710.0f },
    { 0.0f, 57.0f, 4535.0f },
    { 3169.0f, 57.0f, 3710.0f },
    { -2793.0f, 699.0f, -2360.0f },
    { 0.0f, 913.0f, -856.0f },
    { 2793.0f, 699.0f, -2360.0f }
};
HuVecF lbl_1_data_54[4] = {
    { 2491.0f, 317.0f, 458.0f },
    { 2700.0f, 317.0f, 788.0f },
    { 4010.0f, 706.0f, -378.0f },
    { 4160.0f, 706.0f, -116.0f }
};
u32 lbl_1_data_84[6] = { 1 << 0, 1 << 1, 1 << 2, 1 << 3, 1 << 4, 1 << 5 };
s32 lbl_1_data_9C[2][16] = {
    {
        DATANUM(DATA_capsulechar4, 1), DATANUM(DATA_capsulechar4, 4), DATANUM(DATA_capsulechar4, 7), DATANUM(DATA_capsulechar4, 17),
        DATANUM(DATA_capsulechar4, 12), DATANUM(DATA_capsulechar4, 20), DATANUM(DATA_capsulechar4, 22), DATANUM(DATA_capsulechar4, 13),
        -1
    },
    {
        DATANUM(DATA_capsulechar4, 28), DATANUM(DATA_capsulechar4, 31), DATANUM(DATA_capsulechar4, 34), DATANUM(DATA_capsulechar4, 43),
        DATANUM(DATA_capsulechar4, 38), DATANUM(DATA_capsulechar4, 46), DATANUM(DATA_capsulechar4, 48), DATANUM(DATA_capsulechar4, 39),
        -1
    }
};
s32 lbl_1_data_11C[2] = { DATANUM(DATA_w06, 42), -1 }; /* unreferenced */
s32 lbl_1_data_124[2] = { DATANUM(DATA_w06, 44), -1 };
s32 lbl_1_data_12C[2] = { DATANUM(DATA_w06n, 42), -1 }; /* unreferenced */
s32 lbl_1_data_134[2] = { DATANUM(DATA_w06n, 44), -1 };
u32 lbl_1_data_13C[12] = {
    1 << 31, 1 << 30, 1 << 29, 1 << 28, 1 << 27, 1 << 26, 1 << 25, 1 << 24, 1 << 23, 1 << 22, 1 << 21, 1 << 20
};
HuVecF lbl_1_data_16C = { -29.0f, 0.0f, 0.0f };
HuVecF lbl_1_data_178 = { 0.0f, 139.7f, 205.4f };
float lbl_1_data_184 = 16200.0f;
HuVecF lbl_1_data_188 = { -78.0f, 0.0f, 0.0f }; /* unreferenced */
HuVecF lbl_1_data_194 = { 0.0f, -106.52f, 835.76f };
float lbl_1_data_1A0 = 20474.0f;

#define W06_RANDF() (0.0000000037252903f * mbRandMod(0x10000000))

static inline void *W06Malloc(s32 size)
{
    return HuMemDirectMallocNum(HEAP_HEAP, size, HU_MEMNUM_OVL);
}

static inline MBOBJID W06MapObjGet(void)
{
    return lbl_1_bss_4B4;
}

static inline void W06Free(void *ptr)
{
    HuMemDirectFree(ptr);
}

static inline float W06SinDeg(float deg)
{
    return mbSinDeg(deg);
}

static inline float W06CosDeg(float deg)
{
    return mbCosDeg(deg);
}

/* Copies through float registers (a plain struct assignment copies words) */
static inline void W06VecCopy(HuVecF *dst, HuVecF *src)
{
    float x = src->x;
    float y = src->y;
    float z = src->z;
    dst->x = x;
    dst->y = y;
    dst->z = z;
}

/* MSL's sqrtf with plain constants (0.5 and 3.0 sit in this unit's .rodata pool) */
static inline float W06Sqrtf(float x)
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
    mbObjectSetup(5, fn_1_F4, fn_1_99C);
}

/* @@PART2@@ */
/* @@PART3@@ */
/* @@PART4@@ */
/* @@END@@ */
