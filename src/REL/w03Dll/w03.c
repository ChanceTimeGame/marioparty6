/* @@HEAD@@ */
/* Retail calls these with other types than the board headers declare: hide the header
   prototypes while including, then redeclare (part 2: colours by value; parts 3/6: results
   used without extsh) */
#define mbPlayerMetalColorSet mbPlayerMetalColorSet_ptr
#define mbMasuFind_TypeStepGet mbMasuFind_TypeStepGet_s16
#define mbPlayerMotionGet mbPlayerMotionGet_s16
#define Hu3D3Dto2D Hu3D3Dto2D_proto
/* called without a prototype in this file */
#define mbBranchMAttrSet mbBranchMAttrSet_proto
#define mbBranchComStarHookSet mbBranchComStarHookSet_proto
#include "REL/w03Dll.h"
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
#include "game/board/audio.h"
#include "game/board/camera.h"
#include "game/board/capevent.h"
#include "game/board/capsule.h"
#include "game/board/coin.h"
#include "game/board/dice.h"
#include "game/board/comchoice.h"
#include "game/board/exit.h"
#include "game/board/guide.h"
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
#undef mbPlayerMotionGet
#undef Hu3D3Dto2D
void mbPlayerMetalColorSet(GXColor shadow, GXColor hilite);
int mbMasuFind_TypeStepGet(s16 id, s16 type);
int mbPlayerMotionGet(int playerNo);
/* part 4: retail calls it unprototyped (dead result copies after the call) */
int Hu3D3Dto2D();
#include "string.h"
#include "math.h"
#undef mbBranchMAttrSet
void mbBranchMAttrSet();
#undef mbBranchComStarHookSet
void mbBranchComStarHookSet();

/* sprite.h leaves it out (WipeImage breaks with it) */
void HuSprTexLoad(ANIMDATA *anim, s16 bmpNo, s16 texMapId, GXTexWrapMode wrapS, GXTexWrapMode wrapT, GXTexFilter filter);
s16 HmfInverseMtxF3X3(Mtx src, Mtx dst);

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

/* .bss is laid out in reverse definition order */
MBOBJID lbl_1_bss_5C4;
W03_WORK lbl_1_bss_4D4;
W03_BOARDWORK *lbl_1_bss_4D0;
W03_SKIP lbl_1_bss_4C8;
W03_LIFT lbl_1_bss_468[6];
s32 lbl_1_bss_450[6];
W03_BSS10 lbl_1_bss_10[16];
s32 lbl_1_bss_C;
s32 lbl_1_bss_8;
s32 lbl_1_bss_4;
OMOBJ *lbl_1_bss_0;

/* unreferenced: a 100-point path */
HuVecF lbl_1_data_0[100] = {
    { -2611.752f, 1165.225f, -680.96f },
    { -2488.202f, 1164.682f, -609.04f },
    { -2362.564f, 1164.357f, -540.87f },
    { -2232.383f, 1164.563f, -482.03f },
    { -2094.719f, 1165.941f, -445.09f },
    { -1956.348f, 1170.094f, -467.73f },
    { -1860.058f, 1178.418f, -569.79f },
    { -1815.621f, 1191.378f, -704.18f },
    { -1816.306f, 1210.451f, -845.25f },
    { -1859.177f, 1237.092f, -978.12f },
    { -1942.702f, 1270.112f, -1088.49f },
    { -2054.413f, 1303.983f, -1170.26f },
    { -2182.64f, 1334.675f, -1224.57f },
    { -2320.198f, 1359.67f, -1252.87f },
    { -2461.747f, 1377.387f, -1256.9f },
    { -2603.14f, 1387.891f, -1239.75f },
    { -2741.254f, 1391.559f, -1203.43f },
    { -2873.158f, 1388.424f, -1148.8f },
    { -2994.777f, 1377.804f, -1074.93f },
    { -3098.276f, 1358.016f, -978.99f },
    { -3172.593f, 1328.743f, -861.06f },
    { -3208.795f, 1293.68f, -727.85f },
    { -3205.778f, 1258.717f, -589.86f },
    { -3161.407f, 1230.325f, -457.65f },
    { -3080.827f, 1211.737f, -341.7f },
    { -2971.709f, 1198.429f, -251.13f },
    { -2841.852f, 1183.876f, -194.71f },
    { -2702.092f, 1160.64f, -188.28f },
    { -2570.74f, 1127.954f, -232.13f },
    { -2453.157f, 1093.22f, -305.38f },
    { -2343.25f, 1060.391f, -390.65f },
    { -2236.215f, 1030.774f, -480.66f },
    { -2128.691f, 1005.199f, -571.33f },
    { -2018.159f, 982.591f, -659.1f },
    { -1903.01f, 961.062f, -740.98f },
    { -1780.701f, 938.915f, -811.45f },
    { -1651.171f, 914.74f, -866.33f },
    { -1514.956f, 887.374f, -899.01f },
    { -1375.86f, 856.149f, -901.5f },
    { -1238.621f, 823.322f, -879.79f },
    { -1104.651f, 792.482f, -840.72f },
    { -972.028f, 765.677f, -794.64f },
    { -838.721f, 746.526f, -746.79f },
    { -702.972f, 737.042f, -703.25f },
    { -563.626f, 744.003f, -673.64f },
    { -423.932f, 770.968f, -666.29f },
    { -291.054f, 819.22f, -685.78f },
    { -167.285f, 880.286f, -722.26f },
    { -51.874f, 949.813f, -769.87f },
    { 57.197f, 1024.872f, -823.73f },
    { 163.428f, 1102.997f, -878.93f },
    { 270.876f, 1182.561f, -929.45f },
    { 380.585f, 1265.179f, -968.87f },
    { 481.872f, 1362.833f, -991.37f },
    { 539.057f, 1491.908f, -997.65f },
    { 537.104f, 1634.117f, -999.47f },
    { 492.144f, 1769.188f, -999.97f },
    { 402.304f, 1878.909f, -1000.0f },
    { 273.767f, 1938.315f, -1000.0f },
    { 132.09f, 1936.816f, -1000.0f },
    { 3.76f, 1876.407f, -1000.0f },
    { -92.846f, 1772.277f, -1000.0f },
    { -142.237f, 1639.365f, -999.99f },
    { -130.043f, 1498.179f, -999.54f },
    { -59.532f, 1375.012f, -997.78f },
    { 49.603f, 1283.706f, -993.99f },
    { 176.518f, 1219.525f, -982.27f },
    { 309.134f, 1173.352f, -956.4f },
    { 440.75f, 1141.544f, -911.16f },
    { 565.753f, 1121.076f, -845.35f },
    { 682.286f, 1108.561f, -763.68f },
    { 791.715f, 1100.399f, -672.12f },
    { 895.84f, 1093.807f, -574.41f },
    { 996.305f, 1086.469f, -472.98f },
    { 1094.33f, 1076.238f, -369.44f },
    { 1188.805f, 1061.964f, -263.13f },
    { 1276.498f, 1043.412f, -151.82f },
    { 1353.499f, 1020.554f, -33.67f },
    { 1415.657f, 993.727f, 92.08f },
    { 1459.845f, 963.711f, 224.52f },
    { 1486.572f, 931.277f, 361.06f },
    { 1498.218f, 896.861f, 499.27f },
    { 1496.667f, 860.689f, 637.52f },
    { 1484.601f, 823.03f, 774.85f },
    { 1463.544f, 783.993f, 910.73f },
    { 1433.132f, 743.625f, 1044.42f },
    { 1393.785f, 702.806f, 1175.6f },
    { 1342.479f, 662.421f, 1302.71f },
    { 1279.425f, 623.363f, 1424.81f },
    { 1202.087f, 586.918f, 1539.26f },
    { 1112.271f, 553.699f, 1645.25f },
    { 1008.264f, 525.388f, 1738.98f },
    { 894.666f, 501.322f, 1822.2f },
    { 774.073f, 480.944f, 1896.13f },
    { 648.299f, 463.776f, 1961.84f },
    { 519.569f, 448.707f, 2022.12f },
    { 388.807f, 435.219f, 2078.27f },
    { 256.692f, 422.865f, 2131.46f },
    { 123.745f, 411.246f, 2182.72f },
    { -9.61f, 400.0f, 2233.0f },
};
char lbl_1_data_4B0[3][8] = { "keta100", "keta10", "keta1" };
HuVecF lbl_1_data_4C8 = { -4165.0f, 772.0f, 283.0f };
HuVecF lbl_1_data_4D4[4] = {
    { -575.0f, 1500.0f, -2250.0f },
    { -195.0f, 1500.0f, -2250.0f },
    { 195.0f, 1500.0f, -2250.0f },
    { 575.0f, 1500.0f, -2250.0f }
};
s32 lbl_1_data_504[10] = {
    DATANUM(DATA_w03, 0x09), DATANUM(DATA_w03, 0x0A), DATANUM(DATA_w03, 0x0B), DATANUM(DATA_w03, 0x0C), DATANUM(DATA_w03, 0x0D),
    DATANUM(DATA_w03, 0x0E), DATANUM(DATA_w03, 0x0F), DATANUM(DATA_w03, 0x10), DATANUM(DATA_w03, 0x11), DATANUM(DATA_w03, 0x12)
};
s32 lbl_1_data_52C[10] = {
    DATANUM(DATA_w03n, 0x09), DATANUM(DATA_w03n, 0x0A), DATANUM(DATA_w03n, 0x0B), DATANUM(DATA_w03n, 0x0C), DATANUM(DATA_w03n, 0x0D),
    DATANUM(DATA_w03n, 0x0E), DATANUM(DATA_w03n, 0x0F), DATANUM(DATA_w03n, 0x10), DATANUM(DATA_w03n, 0x11), DATANUM(DATA_w03n, 0x12)
};
int lbl_1_data_554[5] = { DATANUM(DATA_w03, 0x27), DATANUM(DATA_w03, 0x28), DATANUM(DATA_w03, 0x29), DATANUM(DATA_w03, 0x2A), -1 };
int lbl_1_data_568[5] = { DATANUM(DATA_w03n, 0x27), DATANUM(DATA_w03n, 0x28), DATANUM(DATA_w03n, 0x29), DATANUM(DATA_w03n, 0x2A), -1 };
float lbl_1_data_57C[4] = { 45.0f, 77.0f, 102.0f, 127.0f };
float lbl_1_data_58C[4] = { 270.0f, 313.0f, 356.0f, 399.0f };
float lbl_1_data_59C[3] = { 283.0f, 293.0f, 330.0f };
s32 lbl_1_data_5A8[3] = { 10, 0, 1 };
char lbl_1_data_5B4[3][8] = { "r1", "r2", "r3" };
s32 lbl_1_data_5CC[4] = { 0, 3, 2, 1 };
HuVecF lbl_1_data_5DC = { -28.5f, 0.0f, 0.0f };
HuVecF lbl_1_data_5E8 = { 0.0f, -112.0f, 547.0f };
float lbl_1_data_5F4 = 14000.0f;
HuVecF lbl_1_data_5F8 = { 318.0f, 0.0f, 0.0f };
HuVecF lbl_1_data_604 = { -70.5f, -400.0f, 1458.0f };
float lbl_1_data_610 = 14299.0f;
HuVecF lbl_1_data_614 = { 0.0f, 20.0f, 0.0f }; /* unreferenced */

#define W03_RANDF() (0.0000000037252903f * mbRandMod(0x10000000))

static inline void *W03Malloc(s32 size)
{
    return HuMemDirectMallocNum(HEAP_HEAP, size, HU_MEMNUM_OVL);
}

static inline MBOBJID W03MapObjGet(void)
{
    return lbl_1_bss_5C4;
}

static inline void W03Free(void *ptr)
{
    HuMemDirectFree(ptr);
}

static inline float W03SinDeg(float deg)
{
    return mbSinDeg(deg);
}

static inline float W03CosDeg(float deg)
{
    return mbCosDeg(deg);
}

/* Copies through float registers (a plain struct assignment copies words) */
static inline void W03VecCopy(HuVecF *dst, HuVecF *src)
{
    float x = src->x;
    float y = src->y;
    float z = src->z;
    dst->x = x;
    dst->y = y;
    dst->z = z;
}

/* MSL's sqrtf with plain constants (0.5 and 3.0 sit in this unit's .rodata pool) */
static inline float W03Sqrtf(float x)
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

/* Part 2: defined in PART2 */
extern s32 lbl_1_data_6EC[2];

/* Part 2: fn_1_2718 builds its cost string in an inline (its locals sit below the by-value copies) */
static inline void W03CostStrSet(void)
{
    char coinStr[10];
    int nightF;

    nightF = GwSystem.curTime == 0;
    sprintf(coinStr, "%d", lbl_1_data_6EC[nightF]);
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
    mbObjectSetup(2, fn_1_F4, fn_1_1790);
}

void fn_1_F4(void)
{
    int boardNo;
    int i;
    int j;
    int objId;
    HSF_OBJECT *obj;
    int masuId;
    HuVecF pos;
    int modelId;
    HU3D_MODEL *modelP;

    boardNo = mbBoardNoGet();
    HuAudSndGrpSetSet(24);
    lbl_1_bss_4D0 = (W03_BOARDWORK *)GwSystem.boardWork;
    if (mbSaveNewF) {
        lbl_1_bss_4D0->unk0 = 0;
        lbl_1_bss_4D0->unk2 = 0;
        lbl_1_bss_4D0->unk7 = 20;
        for (i = 0; i < 3; i++) {
            lbl_1_bss_4D0->unk4[i] = 0;
        }
    }
    mbMasuInit(W03_DATANUM(0));
    lbl_1_bss_5C4 = mbObjCreate(W03_DATANUM(1), NULL, FALSE);
    mbObjPosSet(lbl_1_bss_5C4, 0.0f, 0.0f, 0.0f);
    mbObjAttrSet(W03MapObjGet(), 0x40000001);
    mbObjCullRadiusSet(lbl_1_bss_5C4, -1.0f);
    mbObjMotionSpeedSet(lbl_1_bss_5C4, 1.0f);
    mbObjMotionTimeSet(lbl_1_bss_5C4, 0.0f);
    mbObjAttrSet(W03MapObjGet(), 0x40000001);
    mbev_ShopInit(W03_DATANUM(2));
    mbev_NextTimeSet(fn_1_1D64);
    mbScrollInit(W03_DATANUM(0x24));
    mbLightFuncSet(fn_1_1BB8, fn_1_1C2C);
    lbl_1_bss_4D4.unk0 = objId = mbObjCreate(W03_DATANUM(3), NULL, FALSE);
    mbObjMotionSpeedSet(objId, 0.0f);
    mbObjPosSetV(objId, &lbl_1_data_4C8);
    mbObjRotSet(objId, 0.0f, 45.0f, 0.0f);
    lbl_1_bss_4D4.unk4 = objId = mbObjCreate(W03_DATANUM(4), NULL, FALSE);
    mbObjMotionSpeedSet(objId, 0.0f);
    lbl_1_bss_4D4.unk8 = objId = mbObjCreate(W03_DATANUM(5), NULL, FALSE);
    lbl_1_bss_4D4.unkC = objId = mbObjCreate(W03_DATANUM(6), NULL, FALSE);
    mbObjMotionSpeedSet(objId, 0.0f);
    lbl_1_bss_4D4.unk10 = objId = mbObjCreate(W03_DATANUM(7), NULL, FALSE);
    lbl_1_bss_4D4.unk14 = objId = mbObjCreate(W03_DATANUM(8), NULL, FALSE);
    mbObjMotionSpeedSet(objId, 0.0f);
    mbObjDispSet(objId, FALSE);
    lbl_1_bss_4D4.unk5C = objId = mbObjCreate(W03_DATANUM(0x17), NULL, FALSE);
    mbObjMotionSpeedSet(objId, 0.0f);
    for (i = 0; i < 6; i++) {
        if (i == 0) {
            lbl_1_bss_4D4.unk60[i] = objId = mbObjCreate(W03_DATANUM(0x18), NULL, FALSE);
        } else {
            lbl_1_bss_4D4.unk60[i] = objId = mbObjCreate(W03_DATANUM(0x18), NULL, TRUE);
        }
        mbObjMotionSpeedSet(objId, 0.0f);
        mbObjDispSet(objId, FALSE);
    }
    for (i = 0; i < 4; i++) {
        if (i == 0) {
            lbl_1_bss_4D4.unk78[i] = objId = mbObjCreate(W03_DATANUM(0x19), NULL, FALSE);
        } else {
            lbl_1_bss_4D4.unk78[i] = objId = mbObjCreate(W03_DATANUM(0x19), NULL, TRUE);
        }
        mbObjMotionSpeedSet(objId, 0.0f);
        mbObjPosSetV(objId, &lbl_1_data_4D4[i]);
        mbObjScaleSet(objId, 0.15f, 0.15f, 0.15f);
    }
    lbl_1_bss_4D4.unk88 = objId = mbObjCreate(W03_DATANUM(0x1A), NULL, FALSE);
    mbObjMotionSpeedSet(objId, 0.0f);
    lbl_1_bss_4D4.unk8C = objId = mbObjCreate(W03_DATANUM(0x1B), NULL, FALSE);
    mbObjMotionSpeedSet(objId, 0.0f);
    lbl_1_bss_4D4.unk90 = objId = mbObjCreate(W03_DATANUM(0x1C), NULL, FALSE);
    mbObjDispSet(objId, TRUE);
    mbObjMotionSpeedSet(objId, 0.0f);
    mbObjMotionTimeSet(objId, 0.0f);
    lbl_1_bss_4D4.unk94 = objId = mbObjCreate(W03_DATANUM(0x1D), NULL, FALSE);
    mbObjMotionSpeedSet(objId, 0.0f);
    lbl_1_bss_4D4.unk98 = objId = mbObjCreate(W03_DATANUM(0x1E), NULL, FALSE);
    mbObjMotionSpeedSet(objId, 0.0f);
    mbObjDispSet(objId, FALSE);
    lbl_1_bss_4D4.unk9C = objId = mbObjCreate(W03_DATANUM(0x1F), NULL, FALSE);
    mbObjDispSet(objId, TRUE);
    if (GwSystem.curTime == 0) {
        lbl_1_bss_4D4.unkA0 = objId = mbObjCreate(DATANUM(DATA_w03, 0x26), lbl_1_data_554, FALSE);
    } else {
        lbl_1_bss_4D4.unkA0 = objId = mbObjCreate(DATANUM(DATA_w03n, 0x26), lbl_1_data_568, FALSE);
    }
    masuId = mbMasuFind_MAttrIdGet(-1, 0x800);
    mbMasuPosGet(masuId, &pos);
    pos.y += 200.0f;
    pos.z -= 200.0f;
    mbObjDispSet(lbl_1_bss_4D4.unkA0, FALSE);
    if (GwSystem.curTime == 0) {
        for (i = 0; i < 10; i++) {
            lbl_1_bss_4D4.unkAC[i] = HuSprAnimRead(HuDataSelHeapReadNum(lbl_1_data_504[i], HU_MEMNUM_OVL, HEAP_MODEL));
        }
    } else {
        for (i = 0; i < 10; i++) {
            lbl_1_bss_4D4.unkAC[i] = HuSprAnimRead(HuDataSelHeapReadNum(lbl_1_data_52C[i], HU_MEMNUM_OVL, HEAP_MODEL));
        }
    }
    lbl_1_bss_4D4.unkDC = objId = espEntry(W03_DATANUM(0x21), 120, 0);
    espDrawNoSet(objId, 32);
    espPosSet(objId, 288.0f, 224.0f);
    espTPLvlSet(objId, 0.8f);
    espDispOff(objId);
    lbl_1_bss_4D4.unkE0 = objId = espEntry(W03_DATANUM(0x23), 110, 0);
    espDrawNoSet(objId, 32);
    espPosSet(objId, 248.0f, 222.0f);
    espDispOff(objId);
    for (i = 0; i < 3; i++) {
        lbl_1_bss_4D4.unkE4[i] = objId = espEntry(W03_DATANUM(0x22), 100, 0);
        espDrawNoSet(objId, 32);
        espPosSet(objId, lbl_1_data_59C[i], 224.0f);
        espBankSet(objId, lbl_1_data_5A8[i]);
        espDispOff(objId);
    }
    lbl_1_bss_4D4.unk18 = objId = espEntry(W03_DATANUM(0x21), 120, 0);
    espDrawNoSet(objId, 32);
    espPosSet(objId, 85.0f, 335.0f);
    espTPLvlSet(objId, 0.8f);
    espDispOff(objId);
    for (i = 0; i < 4; i++) {
        j = lbl_1_data_5CC[i];
        lbl_1_bss_4D4.unk1C[i] = objId = espEntry(W03_DIR | FILENUM(DATANUM(DATA_w03, 0x13) + j), 110, 0);
        espDrawNoSet(objId, 32);
        espPosSet(objId, lbl_1_data_57C[0], lbl_1_data_58C[i]);
        espDispOff(objId);
    }
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            lbl_1_bss_4D4.unk2C[i][j] = objId = espEntry(W03_DATANUM(0x22), 100, 0);
            espBankSet(objId, lbl_1_data_5A8[j]);
            espDrawNoSet(objId, 32);
            espPosSet(objId, lbl_1_data_57C[j + 1], lbl_1_data_58C[i]);
            espDispOff(objId);
        }
    }
    for (i = 0; i < 3; i++) {
        lbl_1_bss_4D4.unkD4[i] = Hu3DAnimCreate(lbl_1_bss_4D4.unkAC[0], mbObjModelIDGet(lbl_1_bss_4D4.unk8), lbl_1_data_4B0[i]);
    }
    for (i = 0; i < 16; i++) {
        lbl_1_bss_10[i].unk0 = -1;
        lbl_1_bss_10[i].unk4.x = 0.0f;
        lbl_1_bss_10[i].unk4.y = 0.0f;
        lbl_1_bss_10[i].unk4.y = 0.0f;
        lbl_1_bss_10[i].unk10.x = 0.0f;
        lbl_1_bss_10[i].unk10.y = 0.0f;
        lbl_1_bss_10[i].unk10.y = 0.0f;
        lbl_1_bss_10[i].unk1C.x = 0.0f;
        lbl_1_bss_10[i].unk1C.y = 0.0f;
        lbl_1_bss_10[i].unk1C.y = 0.0f;
        lbl_1_bss_10[i].unk28 = 0;
        lbl_1_bss_10[i].unk2C = 0;
        lbl_1_bss_10[i].unk30 = 0;
        lbl_1_bss_10[i].unk34 = 0;
        lbl_1_bss_10[i].unk38 = 0;
        lbl_1_bss_10[i].unk3C = 0;
        lbl_1_bss_10[i].unk40 = 0;
    }
    modelId = mbObjModelIDGet(lbl_1_bss_4D4.unk0);
    modelP = &Hu3DData[modelId];
    for (i = 0; i < 3; i++) {
        obj = fn_1_D150(modelP, lbl_1_data_5B4[i]);
        obj->mesh.base.rot.x = 45.0f * lbl_1_bss_4D0->unk4[i];
    }
    fn_1_DE88(lbl_1_bss_4D0->unk2);
    mbCapThrowColCreate(W03_DATANUM(0x25));
    HuDataDirClose(W03_DIR);
    mbev_MasuMoveStartSet(fn_1_1CCC);
    mbev_MasuMoveEndSet(fn_1_1CD4);
    mbev_MasuHatenaSet(fn_1_1C30);
    mbev_MasuLinkTblHookSet(fn_1_1D5C);
    lbl_1_bss_0 = omAddObjEx(mbObjMan, 0x8000, 0, 0, -1, fn_1_1BB4);
    mbOpeningViewSet(&lbl_1_data_5DC, &lbl_1_data_5E8, lbl_1_data_5F4);
    mbMapCameraSet(&lbl_1_data_5F8, &lbl_1_data_604, lbl_1_data_610);
    mbPlayerTurnInitHookSet(fn_1_1097C);
    mbBranchMAttrSet(0x800);
    mbBranchMAttrSet(0x1000);
    mbStarMasuFuncSet(fn_1_109C8);
    mbStarMoveHookSet(NULL);
    mbScrollStarFindFuncSet(fn_1_12220);
    mbBranchComStarHookSet(fn_1_12268);
    mbOpeningInstHookSet(fn_1_124FC);
    mbOpeningStarInstHookSet(fn_1_126C0);
}

void fn_1_1790(void)
{
    int i;
    int j;

    if (lbl_1_bss_5C4 >= 0) {
        mbObjKill(lbl_1_bss_5C4);
        lbl_1_bss_5C4 = -1;
    }
    lbl_1_bss_0 = NULL;
    if (lbl_1_bss_4D4.unk0 != -1) {
        mbObjKill(lbl_1_bss_4D4.unk0);
    }
    if (lbl_1_bss_4D4.unk4 != -1) {
        mbObjKill(lbl_1_bss_4D4.unk4);
    }
    if (lbl_1_bss_4D4.unk8 != -1) {
        mbObjKill(lbl_1_bss_4D4.unk8);
    }
    if (lbl_1_bss_4D4.unkC != -1) {
        mbObjKill(lbl_1_bss_4D4.unkC);
    }
    if (lbl_1_bss_4D4.unk10 != -1) {
        mbObjKill(lbl_1_bss_4D4.unk10);
    }
    if (lbl_1_bss_4D4.unk14 != -1) {
        mbObjKill(lbl_1_bss_4D4.unk14);
    }
    if (lbl_1_bss_4D4.unk5C != -1) {
        mbObjKill(lbl_1_bss_4D4.unk5C);
    }
    for (i = 0; i < 6; i++) {
        if (lbl_1_bss_4D4.unk60[i] != -1) {
            mbObjKill(lbl_1_bss_4D4.unk60[i]);
        }
    }
    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_4D4.unk78[i] != -1) {
            mbObjKill(lbl_1_bss_4D4.unk78[i]);
        }
    }
    if (lbl_1_bss_4D4.unk88 != -1) {
        mbObjKill(lbl_1_bss_4D4.unk88);
    }
    if (lbl_1_bss_4D4.unk8C != -1) {
        mbObjKill(lbl_1_bss_4D4.unk8C);
    }
    if (lbl_1_bss_4D4.unk90 != -1) {
        mbObjKill(lbl_1_bss_4D4.unk90);
    }
    if (lbl_1_bss_4D4.unk94 != -1) {
        mbObjKill(lbl_1_bss_4D4.unk94);
    }
    if (lbl_1_bss_4D4.unk98 != -1) {
        mbObjKill(lbl_1_bss_4D4.unk98);
    }
    if (lbl_1_bss_4D4.unkA0 != -1) {
        mbObjKill(lbl_1_bss_4D4.unkA0);
    }
    for (i = 0; i < 3; i++) {
        Hu3DAnimKill(lbl_1_bss_4D4.unkD4[i]);
    }
    espKill(lbl_1_bss_4D4.unkDC);
    espKill(lbl_1_bss_4D4.unkE0);
    for (i = 0; i < 3; i++) {
        espKill(lbl_1_bss_4D4.unkE4[i]);
    }
    espKill(lbl_1_bss_4D4.unk18);
    for (i = 0; i < 4; i++) {
        espKill(lbl_1_bss_4D4.unk1C[i]);
    }
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            espKill(lbl_1_bss_4D4.unk2C[i][j]);
        }
    }
}

void fn_1_1BB4(OMOBJ *obj)
{
}

void fn_1_1BB8(void)
{
    if (GwSystem.curTime == 0) {
        Hu3DBGColorSet(255, 255, 255);
    } else {
        Hu3DBGColorSet(0, 0, 0);
    }
    Hu3DModelLightInfoSet(mbObjModelIDGet(lbl_1_bss_5C4), 1);
}

void fn_1_1C2C(void)
{
}

int fn_1_1C30(int playerNo, s16 masuId)
{
    u32 mAttr = mbMasuMAttrGet(masuId);
    if (mAttr & 0x28) {
        fn_1_C59C(playerNo, masuId);
    }
    if (mAttr & 0x10) {
        fn_1_BD88(playerNo, masuId);
    }
    if (mAttr & 0x2) {
        fn_1_8F60(playerNo, masuId);
    }
    return 1;
}

int fn_1_1CC4(void)
{
    return 0;
}

int fn_1_1CCC(int playerNo, s16 masuId)
{
    return 0;
}

int fn_1_1CD4(int playerNo, s16 masuId)
{
    MASU *masu = mbMasuGet(masuId);
    u32 mAttr = mbMasuMAttrGet(masuId);
    if (mAttr & 0x1) {
        fn_1_2718(playerNo, masuId);
    }
    if (mAttr & 0x4) {
        fn_1_5900(playerNo, masuId);
    }
    return 0;
}

int fn_1_1D5C(s16 masuId, u32 mAttr, s16 *linkTbl, int hookF)
{
    return -1;
}

void fn_1_1D64(void)
{
    int i;
    W03_SKIP *skip;
    s16 winId;
    HUPROCESS *proc;

    skip = &lbl_1_bss_4C8;
    for (i = 0; i < 4; i++) {
        mbPlayerDispSet(i, FALSE);
    }
    memset(skip, 0, sizeof(W03_SKIP));
    proc = HuPrcChildCreate(fn_1_1F20, 0x2007, 0x8000, 0, mbMainProc);
    winId = -1;
    do {
        if (skip->activeF) {
            if (winId < 0) {
                winId = mbWinCreateHelp(0x26000C);
                mbWinPosSet(winId, 228, 408);
            }
            for (i = 0; i < 4; i++) {
                if (!GwPlayer[i].comF && (HuPadBtnDown[GwPlayer[i].padNo] & PAD_BUTTON_START)) {
                    HuPrcKill(proc);
                    skip->skipF = TRUE;
                    break;
                }
            }
        }
        HuPrcVSleep();
    } while (!skip->skipF);
    mbWipeWait();
    if (!WipeCheckIn()) {
        mbWipeFadeOut();
    }
    if (winId != -1) {
        mbWinKill(winId);
    }
    for (i = 0; i < 4; i++) {
        mbPlayerDispSet(i, TRUE);
    }
}

s32 lbl_1_data_620[6] = { 3, 5, 10, 20, 30, 40 };
s8 lbl_1_data_638[5] = { 1, 2, 4, 5, -1 };
s8 lbl_1_data_63D[4] = { 12, 23, 7, -1 };

void fn_1_1F20(void)
{
    W03_SKIP *skip;
    s16 masuId;
    int i;
    OMOBJ *guide;
    s16 winId;
    int diceRes;
    HuVecF pos;
    HuVecF rot;
    char buf[16];
    HuVecF objPos;

    skip = &lbl_1_bss_4C8;
    masuId = mbMasuFind_MAttrIdGet(-1, 0x800);
    mbMasuPosGet(masuId, &pos);
    pos.y += 100.0;
    rot.x = 331.8f;
    rot.y = 0.0f;
    rot.z = 0.0f;
    mbCameraMovePos(&pos, &rot, NULL, 12000.0f, 30.0f, 0);
    mbWipeFadeIn();
    mbTelopTimeChangeCreate();
    while (mbTelopTimeChangeCheck()) {
        HuPrcVSleep();
    }
    HuPrcSleep(20);
    mbWipeFadeOut();
    mbCameraMovePos(&pos, NULL, NULL, 1600.0f, 30.0f, 0);
    mbCameraMoveWait();
    mbWipeFadeIn();
    pos.y -= 100.0;
    guide = mbGuideCreateFlag(&pos, lbl_1_data_63D, FALSE, TRUE, FALSE);
    mbGuideMotionNextSet(guide, 1);
    lbl_1_bss_4D4.unkA4 = mbGuideModelGet(guide);
    if (GwSystem.curTime == 0) {
        mbAudGuidePlay(0x3B5);
        mbGuideMotionShiftSet(guide, 12, TRUE);
        winId = mbWinCreate(2, 0x310044, 6);
        mbWinPlayerDisable(winId, -1);
        mbWinTopWait();
        mbAudGuidePlay(0x3B5);
        mbGuideMotionSet(guide, 7, TRUE);
        winId = mbWinCreate(2, 0x31003D, 6);
        mbWinPlayerDisable(winId, -1);
        mbWinTopWait();
        mbGuideEnd(guide, TRUE);
        mbWipeFadeOut();
        for (i = 0; i < 4; i++) {
            mbPlayerDispSet(i, TRUE);
        }
    } else {
        if (lbl_1_bss_4D0->unk0 == 0) {
            mbAudGuidePlay(0x3B5);
            mbGuideMotionShiftSet(guide, 12, TRUE);
            winId = mbWinCreate(2, 0x31003F, 7);
            mbWinPlayerDisable(winId, -1);
            mbWinTopWait();
        } else {
            mbAudGuidePlay(0x3B5);
            mbGuideMotionShiftSet(guide, 12, TRUE);
            winId = mbWinCreate(2, 0x310040, 7);
            mbWinPlayerDisable(winId, -1);
            mbWinTopWait();
        }
        lbl_1_bss_4D0->unk0++;
        mbAudGuidePlay(0x3B6);
        mbGuideMotionShiftSet(guide, 12, TRUE);
        winId = mbWinCreate(2, 0x310041, 7);
        mbWinPlayerDisable(winId, -1);
        mbWinTopWait();
        mbObjPosGet(lbl_1_bss_4D4.unkA4, &objPos);
        diceRes = mbDiceProcExec(-1, 13, lbl_1_data_638, NULL, FALSE, FALSE, &objPos, 0);
        lbl_1_bss_4 = 50.0f * (0.3f + 0.7f * ((1.0f / 65536.0f) * (u16)frand()));
        mbDicePadBtnHookSet(-1, fn_1_2490);
        mbDiceMotHookSet(-1, fn_1_24C4);
        while (!mbDiceKillCheck(-1)) {
            HuPrcVSleep();
        }
        i = mbDiceResultGet(-1) - 1;
        lbl_1_bss_4D0->unk7 = lbl_1_data_620[i];
        sprintf(buf, "%d", lbl_1_bss_4D0->unk7);
        mbAudGuidePlay(0x3B6);
        mbGuideMotionShiftSet(guide, 12, TRUE);
        winId = mbWinCreate(2, 0x310042, 7);
        mbWinTopInsertMesSet((u32)buf, 0);
        mbWinPlayerDisable(winId, -1);
        mbWinTopWait();
        mbAudGuidePlay(0x3B5);
        mbGuideMotionSet(guide, 7, TRUE);
        winId = mbWinCreate(2, 0x31003E, 7);
        mbWinPlayerDisable(winId, -1);
        mbWinTopWait();
        mbWipeFadeOut();
        mbGuideKill(guide);
        for (i = 0; i < 4; i++) {
            mbPlayerDispSet(i, TRUE);
        }
        mbDiceNumKill(-1);
    }
    skip->skipF = TRUE;
    HuPrcEnd();
}

u16 fn_1_2490(int playerNo)
{
    if (--lbl_1_bss_4 == 0) {
        return PAD_BUTTON_A;
    }
    return 0;
}

void fn_1_24C4(int playerNo)
{
    float maxTime;
    float t;
    int i;
    HuVecF pos;

    maxTime = 24.0f;
    mbObjPosGet(lbl_1_bss_4D4.unkA4, &pos);
    mbObjMotionShiftSet(lbl_1_bss_4D4.unkA4, 23, 0.0f, 8.0f, 0);
    for (i = 0; i < maxTime; i++) {
        t = i / maxTime;
        mbObjPosSet(lbl_1_bss_4D4.unkA4, pos.x, pos.y + 100.0 * mbSinDeg(90.0f * t), pos.z);
        HuPrcVSleep();
    }
    mbDiceObjHit(-1);
    for (i = 0; i < 1.0f + maxTime; i++) {
        t = i / maxTime;
        mbObjPosSet(lbl_1_bss_4D4.unkA4, pos.x, pos.y + 100.0 * mbCosDeg(90.0f * t), pos.z);
        HuPrcVSleep();
    }
    HuPrcSleep(60);
    mbObjMotionShiftSet(lbl_1_bss_4D4.unkA4, 1, 0.0f, 8.0f, 0x40000001);
}

/* @@PART2@@ */
float lbl_1_data_644[4] = { 45.0f, 77.0f, 102.0f, 127.0f };
float lbl_1_data_654[4] = { 270.0f, 313.0f, 356.0f, 399.0f };
HuVecF lbl_1_data_664[2] = {
    { -3900.0f, 580.0f, 100.0f },
    { -3650.0f, 580.0f, 370.0f }
};
HuVecF lbl_1_data_67C = { -3580.0f, 900.0f, 865.0f };
HuVecF lbl_1_data_688 = { -5.0f, 45.0f, 0.0f };
s32 lbl_1_data_694[4] = { 0, 20, 15, 10 };
char lbl_1_data_6A4[3][8] = { "r1", "r2", "r3" };
s16 lbl_1_data_6BC[3][8] = {
    { 0, 2, 3, 2, 1, 3, 3, 1 },
    { 0, 1, 3, 2, 3, 3, 1, 2 },
    { 0, 3, 2, 1, 2, 1, 3, 3 }
};
s32 lbl_1_data_6EC[2] = { 5, 10 };


void fn_1_2718(int playerNo, s16 masuId)
{
    int state;
    int linkMasu;
    int coinMax;
    int coinWait;
    int motCnt = 0;
    int fadeCnt = 0;
    int coinNum = 0;
    int coinDispId;
    int mesTime;
    float speedA[3];
    float speedB[3];
    HuVecF camRot;
    HuVecF camCenter;
    HuVecF lampPos;
    HuVecF effPos;
    HuVecF capPos;
    HuVecF jackPos;
    HuVecF playerPos;
    HuVecF doorPos;
    HuVecF doorRot;
    HuVecF dirStart;
    HuVecF dir;
    HuVecF capMove;
    int stopF[3] = { 0, 0, 0 };
    int doneF[3] = { 0, 0, 0 };
    int symNo[3];
    int stopSym[3];
    float ofs[3];
    float brake[3];
    int stepNum[3];
    HuVecF numPos;
    HSF_OBJECT *reelObj[3];
    int reqF = 0;
    int fadeF = 0;
    int jackpotF = 0;
    int luckF = 0;
    int cheatF = 0;
    int winId;
    int costNo = 0;
    int hundred;
    int seNo;
    ANIMDATA *anim;
    HU3D_MODEL *modelP;
    HSF_DATA *hsf;
    int modelId;
    int i;
    int j;
    int k;
    s16 particleId;
    int stopIdx;
    int speakerNo;
    int stopNum;
    s16 mesId;
    int sym;
    int num;
    u16 btn;
    float s;
    float t;
    float comTimer;
    float alpha;
    float rotY;
    float posY;
    float speed0;
    float speed1;
    float speed2;
    float rotStep;
    float zoom;
    float angleA;
    float angleB;
    float angle;
    s16 particle2;
    s16 reelSym[3];

    if (GwSystem.curTime == 0) {
        speakerNo = 8;
        speed0 = 2.5f;
        speed1 = 4.5f;
        speed2 = 6.5f;
    } else {
        costNo++;
        speakerNo = 9;
        speed0 = 3.5f;
        speed1 = 6.5f;
        speed2 = 9.5f;
    }
    for (i = 0; i < 3; i++) {
        stepNum[i] = 1;
        speedA[i] = speed0;
        speedB[i] = speed0;
    }
    W03CostStrSet();
    mbPlayerMotionShiftSet(playerNo, 1, 0.0f, 8.0f, 0x40000001);
    mbMoveNumDispSet(playerNo, FALSE);
    if (mbPlayerCoinGet(playerNo) < lbl_1_data_6EC[costNo]) {
        mbPlayerWinLoseVoicePlay(playerNo, 13, 0x249);
        mbPlayerMotionShiftSet(playerNo, 13, 0.0f, 8.0f, 0);
        if (GwSystem.curTime == 0) {
            mbWinCreate(2, 0x310005, -1);
        } else {
            mbWinCreate(2, 0x310006, -1);
        }
        mbWinTopWait();
        mbPlayerMotionShiftSet(playerNo, 1, 0.0f, 8.0f, 0x40000001);
    } else {
        modelId = mbObjModelIDGet(lbl_1_bss_4D4.unk0);
        modelP = &Hu3DData[modelId];
        hsf = modelP->hsf;
        for (i = 0; i < 3; i++) {
            reelObj[i] = fn_1_D150(modelP, lbl_1_data_6A4[i]);
        }
        mbObjDispSet(lbl_1_bss_4D4.unkA0, TRUE);
        mbObjPosSetV(lbl_1_bss_4D4.unkA0, &lbl_1_data_664[0]);
        rotY = 45.0f;
        mbPlayerRotateStart(playerNo, -135, 15);
        while (!mbPlayerRotateCheck(playerNo)) {
            HuPrcVSleep();
        }
        mbObjMotionTimeSet(lbl_1_bss_4D4.unk4, 0.0f);
        mbObjMotionSpeedSet(lbl_1_bss_4D4.unk4, 2.0f);
        fn_1_D9E0(lbl_1_bss_4D4.unk4, lbl_1_bss_4D4.unkA0, rotY, 0.0f, lbl_1_data_664[0], lbl_1_data_664[1], 0);
        mbObjMotionTimeSet(lbl_1_bss_4D4.unk4, 120.0f);
        mbObjMotionSpeedSet(lbl_1_bss_4D4.unk4, 2.0f);
        while (mbObjMotionTimeGet(lbl_1_bss_4D4.unk4) < 180.0f) {
            HuPrcVSleep();
        }
        mbObjMotionTimeSet(lbl_1_bss_4D4.unk4, 0.0f);
        mbObjMotionSpeedSet(lbl_1_bss_4D4.unk4, 0.0f);
        mbObjMotionShiftSet(lbl_1_bss_4D4.unkA0, 2, 0.0f, 8.0f, 0x40000001);
        rotStep = 2.9999998f;
        for (i = 0; i < 15.000001f; i++) {
            rotY -= rotStep;
            mbObjRotSet(lbl_1_bss_4D4.unkA0, 0.0f, rotY, 0.0f);
            HuPrcVSleep();
        }
        mbObjMotionShiftSet(lbl_1_bss_4D4.unkA0, 1, 0.0f, 8.0f, 0x40000001);
        fn_1_12A14(0);
        mbWinCreate(2, 0x310000, speakerNo);
        mbWinTopWait();
        fn_1_12A14(0);
        if (GwSystem.curTime == 0) {
            mbWinCreateChoice(0, 0x310001, speakerNo, 0);
        } else {
            mbWinCreateChoice(0, 0x310002, speakerNo, 0);
        }
        if (GwPlayer[playerNo].comF) {
            mbComChoiceUpSet();
        }
        mbWinTopWait();
        if (mbWinTopChoiceGet() == 1 || mbWinTopChoiceGet() == -1) {
            mbObjMotionShiftSet(lbl_1_bss_4D4.unkA0, 4, 0.0f, 8.0f, 0x40000001);
            fn_1_12A14(1);
            mbWinCreate(2, 0x310004, speakerNo);
            mbWinTopWait();
            mbObjMotionSpeedSet(lbl_1_bss_4D4.unk4, 2.0f);
            fn_1_D9E0(lbl_1_bss_4D4.unk4, lbl_1_bss_4D4.unkA0, rotY, 135.0f, lbl_1_data_664[1], lbl_1_data_664[0], 1);
        } else {
            for (i = 0; i < lbl_1_data_6EC[costNo]; i++) {
                mbPlayerCoinAdd(playerNo, -1);
                mbAudFXPlay(14);
                mbAudFXPlay(0x5C9);
                if (++lbl_1_bss_4D0->unk2 > 999) {
                    lbl_1_bss_4D0->unk2 = 999;
                }
                fn_1_DE88(lbl_1_bss_4D0->unk2);
                HuPrcSleep(6);
            }
            mbAudFXPlay(15);
            mbPlayerMotionShiftSet(playerNo, 2, 0.0f, 8.0f, 0x40000001);
            linkMasu = mbMasuTypeFindLink(masuId, 0);
            mbPlayerMasuMoveSpeed(playerNo, linkMasu, 20, FALSE);
            mbPlayerPosGet(playerNo, &playerPos);
            mbObjPosGet(lbl_1_bss_4D4.unkA0, &doorPos);
            mbObjRotGet(lbl_1_bss_4D4.unkA0, &doorRot);
            PSVECSubtract(&playerPos, &doorPos, &dirStart);
            for (i = 0; i < 20; i++) {
                mbPlayerPosGet(playerNo, &playerPos);
                PSVECSubtract(&playerPos, &doorPos, &dir);
                angleA = atan2(dirStart.z, dirStart.x);
                angleB = atan2(dir.z, dir.x);
                angle = 180.0 * ((angleB - angleA) / M_PI);
                mbObjRotSet(lbl_1_bss_4D4.unkA0, doorRot.x, doorRot.y - angle, doorRot.z);
                HuPrcVSleep();
            }
            mbPlayerMotionShiftSet(playerNo, 1, 0.0f, 8.0f, 0x40000001);
            mbCameraCenterGet(&camCenter);
            mbCameraRotGet(&camRot);
            zoom = mbCameraZoomGet();
            mbCameraFocusPlayerSet(-1);
            mbCameraMovePos(&lbl_1_data_67C, &lbl_1_data_688, NULL, 2000.0f, -1.0f, 30);
            mbStatusDispSetAll(FALSE);
            while (!mbStatusOffCheckAll()) {
                HuPrcVSleep();
            }
            mbStatusDispFocusSet(playerNo, TRUE);
            while (!mbStatusMoveCheck(playerNo)) {
                HuPrcVSleep();
            }
            espDispOn(lbl_1_bss_4D4.unk18);
            for (i = 0; i < 4; i++) {
                espDispOn(lbl_1_bss_4D4.unk1C[i]);
            }
            for (i = 0; i < 4; i++) {
                for (j = 0; j < 3; j++) {
                    if (j != 0) {
                        espDispOn(lbl_1_bss_4D4.unk2C[i][j]);
                    }
                }
                if (GwSystem.curTime == 0) {
                    num = lbl_1_data_694[i];
                } else {
                    num = 2.0f * lbl_1_data_694[i];
                }
                if (i == 0) {
                    num = lbl_1_bss_4D0->unk2;
                }
                if (num >= 100) {
                    espDispOn(lbl_1_bss_4D4.unk2C[i][0]);
                    hundred = num / 100;
                    espBankSet(lbl_1_bss_4D4.unk2C[i][0], hundred);
                    num -= hundred * 100;
                    espPosSet(lbl_1_bss_4D4.unk1C[i], lbl_1_data_644[i], lbl_1_data_654[i]);
                } else {
                    numPos.x = 12.0f + lbl_1_data_644[0];
                    espPosSet(lbl_1_bss_4D4.unk1C[i], numPos.x, lbl_1_data_654[i]);
                }
                espBankSet(lbl_1_bss_4D4.unk2C[i][1], num / 10);
                espBankSet(lbl_1_bss_4D4.unk2C[i][2], num % 10);
            }
            for (k = 0; k <= 10.0f; k++) {
                t = k / 10.0f;
                s = mbSinDeg(90.0f * t);
                espScaleSet(lbl_1_bss_4D4.unk18, 0.7f, 2.1f * s);
                for (i = 0; i < 4; i++) {
                    espScaleSet(lbl_1_bss_4D4.unk1C[i], 0.8f, 0.8f * s);
                }
                for (i = 0; i < 4; i++) {
                    for (j = 0; j < 3; j++) {
                        espScaleSet(lbl_1_bss_4D4.unk2C[i][j], 0.6f, 0.6f * s);
                    }
                }
                HuPrcVSleep();
            }
            mbPlayerPosGet(playerNo, &effPos);
            effPos.y += 240.0;
            anim = HuSprAnimRead(HuDataReadNum(DATANUM(DATA_effect, 3), HU_MEMNUM_OVL));
            particleId = mbParticleCreate(anim, 128);
            mbParticleHookSet(particleId, fn_1_F704);
            Hu3DModelLayerSet(particleId, 5);
            Hu3DModelPosSetV(particleId, &effPos);
            mbObjPosSet(lbl_1_bss_4D4.unk10, effPos.x, 20.0f + effPos.y, effPos.z);
            mbObjRotSet(lbl_1_bss_4D4.unk10, 0.0f, 45.0f, 0.0f);
            mbObjAlphaSet(lbl_1_bss_4D4.unk10, 0);
            mbAudFXPlay(0x5C8);
            for (i = 0; i < 25.0f; i++) {
                alpha = (255.0f * i) / 25.0f;
                mbObjAlphaSet(lbl_1_bss_4D4.unk10, (int)alpha);
                HuPrcVSleep();
            }
            HuPrcSleep(10);
            mbAudFXPlay(0x5C3);
            mbObjMotionSpeedSet(lbl_1_bss_4D4.unkC, 1.0f);
            while (mbObjMotionTimeGet(lbl_1_bss_4D4.unkC) < 100.0f) {
                HuPrcVSleep();
            }
            mbAudFXPlay(0x5C4);
            mbParticleKill(particleId);
            particleId = -1;
            seNo = mbAudFXPlay(0x5C5);
            mesTime = 1200;
            mesId = GameMesCreate(1, 20, -1, -1);
            HuSprGrpDrawNoSet(GameMesGet(mesId)->grpId[0], 32);
            HuPrcVSleep();
            stopNum = 0;
            state = 0;
            comTimer = 50.0f + (frandmod(60) - 30.0f);
            stopIdx = 0;
            winId = mbWinCreateHelp(0x31000B);
            mbWinPosSet(winId, 240, 376);
            while (1) {
                for (i = 0; i < 3; i++) {
                    if ((reelObj[i]->mesh.base.rot.x += speedA[i]) >= 360.0f) {
                        reelObj[i]->mesh.base.rot.x -= 360.0f;
                    }
                }
                if (mesId == -1) {
                    if (winId != -1) {
                        mbWinKill(winId);
                        winId = -1;
                    }
                    if (!fadeF) {
                        fadeF = TRUE;
                        anim = HuSprAnimRead(HuDataReadNum(DATANUM(DATA_effect, 3), HU_MEMNUM_OVL));
                        particleId = mbParticleCreate(anim, 128);
                        mbParticleHookSet(particleId, fn_1_F704);
                        Hu3DModelLayerSet(particleId, 5);
                        Hu3DModelPosSetV(particleId, &effPos);
                    }
                    for (i = 0; i < 3; i++) {
                        if (!stopF[i]) {
                            symNo[i] = reelObj[i]->mesh.base.rot.x / 45.0f;
                            ofs[i] = reelObj[i]->mesh.base.rot.x - 45.0f * symNo[i];
                            brake[i] = speedB[i] / fabs(45.0f - ofs[i]);
                            stopF[i] = TRUE;
                            break;
                        }
                    }
                    for (i = 0; i < 3; i++) {
                        if (!doneF[i] && stopF[i]) {
                            speedA[i] -= 0.5f * brake[i] * speedB[i];
                            if (speedA[i] <= 0.0f) {
                                ofs[i] = reelObj[i]->mesh.base.rot.x - 45.0f * symNo[i];
                                if (ofs[i] >= 0.0f) {
                                    reelObj[i]->mesh.base.rot.x += 45.0f - ofs[i];
                                }
                                stopSym[i] = reelObj[i]->mesh.base.rot.x / 45.0f;
                                speedA[i] = 0.0f;
                                if (stopSym[i] >= 8) {
                                    stopSym[i] -= 8;
                                }
                                reelObj[i]->mesh.base.rot.x = 45.0f * stopSym[i];
                                doneF[i] = TRUE;
                                mbAudFXPlay(0x5C6);
                                stopNum++;
                            }
                        }
                    }
                } else {
                    if (GwPlayer[playerNo].comF) {
                        btn = 0;
                        if (GwPlayerConf[playerNo].comDif <= 1) {
                            comTimer -= 1.0f;
                            if (comTimer == 0.0f) {
                                btn |= PAD_BUTTON_A;
                                comTimer = 50.0f + (frandmod(60) - 30.0f);
                            }
                        } else {
                            switch (stopIdx) {
                                case 0:
                                    if (!stopF[0]) {
                                        comTimer -= 1.0f;
                                        if (comTimer <= 0.0f) {
                                            btn |= PAD_BUTTON_A;
                                            comTimer = 50.0f + (frandmod(60) - 30.0f);
                                        }
                                    }
                                    break;
                                case 1:
                                case 2:
                                    if (!stopF[stopIdx] && doneF[stopIdx - 1]) {
                                        comTimer -= 1.0f;
                                        if (comTimer <= 0.0f && stopIdx < 3) {
                                            sym = (reelObj[stopIdx]->mesh.base.rot.x + 13.0f * speedA[stopIdx]) / 45.0f;
                                            if (stopIdx == 2) {
                                                if (cheatF) {
                                                    sym++;
                                                }
                                            } else {
                                                sym++;
                                            }
                                            if (sym >= 8) {
                                                sym -= 8;
                                            }
                                            if (lbl_1_data_6BC[stopIdx - 1][stopSym[stopIdx - 1]] == lbl_1_data_6BC[stopIdx][sym]) {
                                                btn |= PAD_BUTTON_A;
                                                comTimer = 50.0f + (frandmod(60) - 30.0f);
                                            }
                                        }
                                    }
                                    break;
                            }
                        }
                    } else {
                        btn = HuPadBtnDown[GwPlayer[playerNo].padNo];
                    }
                    if ((btn & PAD_BUTTON_A) && state == 0) {
                        state = 1;
                    }
                    for (i = 0; i < 3; i++) {
                        if (!doneF[i] && stopF[i]) {
                            speedA[i] -= 0.5f * brake[i] * speedB[i];
                            if (speedA[i] <= 0.0f) {
                                ofs[i] = reelObj[i]->mesh.base.rot.x - 45.0f * symNo[i];
                                if (ofs[i] >= 0.0f) {
                                    reelObj[i]->mesh.base.rot.x += 45.0f * stepNum[i] - ofs[i];
                                }
                                stopSym[i] = reelObj[i]->mesh.base.rot.x / 45.0f;
                                speedA[i] = 0.0f;
                                if (stopSym[i] >= 8) {
                                    stopSym[i] -= 8;
                                }
                                reelObj[i]->mesh.base.rot.x = 45.0f * stopSym[i];
                                doneF[i] = TRUE;
                                stopIdx++;
                                reqF = TRUE;
                                mbAudFXPlay(0x5C6);
                                if (i == 0 && mbRandMod(10) < 6) {
                                    luckF = TRUE;
                                }
                                if (GwPlayerConf[playerNo].comDif == 2 && frandmod(8) == 0) {
                                    cheatF = TRUE;
                                }
                                if (GwPlayerConf[playerNo].comDif == 3 && frandmod(5) == 0) {
                                    cheatF = TRUE;
                                }
                            }
                        }
                    }
                }
                if (stopNum >= 3 && seNo >= 0) {
                    mbAudFXStop(seNo);
                    seNo = -1;
                }
                if (stopNum >= 3 && alpha <= 0.0f) {
                    if (winId != -1) {
                        mbWinKill(winId);
                        winId = -1;
                    }
                    break;
                }
                if (mbPlayerMotionEndCheck(playerNo)) {
                    mbPlayerMotionSet(playerNo, 1, 0x40000001);
                }
                switch (state) {
                    case 0:
                        break;
                    case 1:
                        if (motCnt == 0) {
                            mbPlayerMotionShiftSet(playerNo, 11, 10.0f, 5.0f, 0);
                            motCnt++;
                        } else if (motCnt++ > 13.0f) {
                            if (stopNum == 2) {
                                fadeF = TRUE;
                                anim = HuSprAnimRead(HuDataReadNum(DATANUM(DATA_effect, 3), HU_MEMNUM_OVL));
                                particleId = mbParticleCreate(anim, 128);
                                mbParticleHookSet(particleId, fn_1_F704);
                                Hu3DModelLayerSet(particleId, 5);
                                effPos.y += 20.0f;
                                Hu3DModelPosSetV(particleId, &effPos);
                                mbAudFXPlay(0x419);
                            } else if (stopNum == 1) {
                                speedB[2] = speedA[2] = speed2;
                            } else if (stopNum == 0) {
                                speedB[1] = speedB[2] = speedA[1] = speedA[2] = speed1;
                            }
                            mbAudFXPlay(0x424);
                            omVibrate(playerNo, 20, 7, 3);
                            state = 2;
                            motCnt = 0;
                            for (i = 0; i < 3; i++) {
                                if (!stopF[i]) {
                                    symNo[i] = reelObj[i]->mesh.base.rot.x / 45.0f;
                                    if (i == 1) {
                                        for (j = 0, k = symNo[i] + 1; j < 3; j++, k++) {
                                            if (k >= 8) {
                                                k -= 8;
                                            }
                                            if (lbl_1_data_6BC[0][stopSym[0]] == lbl_1_data_6BC[i][k]) {
                                                stepNum[i] += j;
                                                break;
                                            }
                                        }
                                    } else if (i == 2) {
                                        for (j = 0, k = symNo[i] + 1; j < 2; j++, k++) {
                                            if (k >= 8) {
                                                k -= 8;
                                            }
                                            if (lbl_1_data_6BC[1][stopSym[1]] == lbl_1_data_6BC[i][k]) {
                                                stepNum[i] += j;
                                                break;
                                            }
                                        }
                                    }
                                    ofs[i] = reelObj[i]->mesh.base.rot.x - 45.0f * symNo[i];
                                    brake[i] = speedB[i] / fabs(45.0f * stepNum[i] - ofs[i]);
                                    stopF[i] = TRUE;
                                    break;
                                }
                            }
                        }
                        break;
                    case 2:
                        mbObjPosGet(lbl_1_bss_4D4.unk10, &lampPos);
                        t = motCnt / 10.0f;
                        motCnt++;
                        if (t > 1.0f) {
                            t = 1.0f;
                            state = 3;
                            motCnt = 0;
                        }
                        s = mbSinDeg(180.0f * t);
                        posY = lampPos.y + 10.0f * s;
                        mbObjPosSet(lbl_1_bss_4D4.unk10, lampPos.x, posY, lampPos.z);
                        break;
                    case 3:
                        mbObjPosGet(lbl_1_bss_4D4.unk10, &lampPos);
                        t = motCnt / 10.0f;
                        motCnt++;
                        if (t > 1.0f) {
                            t = 1.0f;
                            state = 4;
                            motCnt = 0;
                        }
                        s = mbSinDeg(180.0f * t);
                        posY = lampPos.y - 10.0f * s;
                        mbObjPosSet(lbl_1_bss_4D4.unk10, lampPos.x, posY, lampPos.z);
                        break;
                    case 4:
                        if (reqF && mbPlayerMotionGet(playerNo) == 1) {
                            stopNum++;
                            state = 0;
                            reqF = FALSE;
                        }
                        break;
                }
                if (fadeF) {
                    fadeCnt++;
                    alpha = 255.0f - (255.0f * fadeCnt) / 25.0f;
                    if (alpha <= 0.0f) {
                        alpha = 0.0f;
                    }
                    mbObjAlphaSet(lbl_1_bss_4D4.unk10, (int)alpha);
                }
                if (mesTime >= 0) {
                    mesTime--;
                    if (mesTime >= 0) {
                        GameMesDispSet(mesId, 1, (mesTime + 59) / 60);
                    } else if (mesId >= 0) {
                        GameMesDispSet(mesId, 2, -1);
                        mesId = -1;
                    }
                }
                HuPrcVSleep();
            }
            if (mesId >= 0) {
                GameMesDispSet(mesId, 2, -1);
                mesId = -1;
            }
            for (k = 0; k <= 10.0f; k++) {
                t = k / 10.0f;
                s = mbCosDeg(90.0f * t);
                espScaleSet(lbl_1_bss_4D4.unk18, 0.7f, 2.1f * s);
                for (i = 0; i < 4; i++) {
                    espScaleSet(lbl_1_bss_4D4.unk1C[i], 0.8f, 0.8f * s);
                }
                for (i = 0; i < 4; i++) {
                    for (j = 0; j < 3; j++) {
                        espScaleSet(lbl_1_bss_4D4.unk2C[i][j], 0.6f, 0.6f * s);
                    }
                }
                HuPrcVSleep();
            }
            espDispOff(lbl_1_bss_4D4.unk18);
            for (i = 0; i < 4; i++) {
                espDispOff(lbl_1_bss_4D4.unk1C[i]);
            }
            for (i = 0; i < 4; i++) {
                for (j = 0; j < 3; j++) {
                    espDispOff(lbl_1_bss_4D4.unk2C[i][j]);
                }
            }
            for (i = 0; i < 3; i++) {
                reelSym[i] = lbl_1_data_6BC[i][stopSym[i]];
            }
            if (reelSym[0] == reelSym[1] && reelSym[1] == reelSym[2]) {
                jackpotF = TRUE;
                mbPlayerPosGet(playerNo, &jackPos);
                if (reelSym[0] == 0) {
                    fn_1_12A14(1);
                    mbWinCreate(2, 0x310008, speakerNo);
                    mbWinTopWait();
                    if (lbl_1_bss_4D0->unk2 >= 50) {
                        coinWait = 1;
                    } else if (lbl_1_bss_4D0->unk2 >= 20) {
                        coinWait = 3;
                    } else {
                        coinWait = 6;
                    }
                    coinMax = lbl_1_bss_4D0->unk2;
                    coinNum = lbl_1_bss_4D0->unk2;
                    for (i = 0; i < coinMax; i++) {
                        mbAudFXPlay(0x5C9);
                        fn_1_DE88(--lbl_1_bss_4D0->unk2);
                        HuPrcSleep(coinWait);
                    }
                } else {
                    fn_1_12A14(0);
                    mbWinCreate(2, 0x310007, speakerNo);
                    mbWinTopWait();
                    switch (reelSym[0]) {
                        case 1:
                            coinNum = lbl_1_data_694[2];
                            break;
                        case 2:
                            coinNum = lbl_1_data_694[1];
                            break;
                        case 3:
                            coinNum = lbl_1_data_694[3];
                            break;
                    }
                    if (GwSystem.curTime) {
                        coinNum *= 2.0f;
                    }
                }
                mbCameraMovePos(NULL, NULL, NULL, 1100.0f, -1.0f, 60);
                mbPlayerRotateStart(playerNo, 45, 15);
                while (!mbPlayerRotateCheck(playerNo)) {
                    HuPrcVSleep();
                }
                mbCameraMoveWait();
                mbPlayerPosGet(playerNo, &capPos);
                capPos.y += 450.0f;
                mbObjDispSet(lbl_1_bss_4D4.unk14, TRUE);
                mbObjRotSet(lbl_1_bss_4D4.unk14, 0.0f, 45.0f, 0.0f);
                mbObjAlphaSet(lbl_1_bss_4D4.unk14, 255);
                mbObjMotionTimeSet(lbl_1_bss_4D4.unk14, 0.0f);
                mbObjMotionSpeedSet(lbl_1_bss_4D4.unk14, 0.0f);
                for (i = 0; i < 60U; i++) {
                    s = i / 60.0f;
                    capMove.x = capPos.x;
                    capMove.y = capPos.y + 100.0f * (3.0f * mbCosDeg(90.0f * s));
                    capMove.z = capPos.z;
                    mbObjPosSetV(lbl_1_bss_4D4.unk14, &capMove);
                    HuPrcVSleep();
                }
                mbObjPosSetV(lbl_1_bss_4D4.unk14, &capPos);
                mbObjRotSet(lbl_1_bss_4D4.unk14, 0.0f, 45.0f, 0.0f);
                HuPrcSleep(50);
                mbObjMotionSpeedSet(lbl_1_bss_4D4.unk14, 1.0f);
                mbAudFXPlay(0x5CA);
                mbEffConfettiCreate(&capPos, 100, 20.0f);
                fn_1_E00C(coinNum);
                HuPrcSleep(30);
                mbEffConfettiReset();
                HuPrcSleep(30);
                particle2 = mbParticleCreate(anim, 64);
                mbParticleHookSet(particle2, fn_1_F704);
                Hu3DModelLayerSet(particle2, 5);
                Hu3DModelPosSetV(particle2, &capPos);
                mbAudFXPlay(0x419);
                for (i = 0; i < 25.0f; i++) {
                    alpha = 255.0f - (255.0f * i) / 25.0f;
                    mbObjAlphaSet(lbl_1_bss_4D4.unk14, (int)alpha);
                    HuPrcVSleep();
                }
                mbObjAlphaSet(lbl_1_bss_4D4.unk14, 0);
                mbPlayerPosGet(playerNo, &playerPos);
                playerPos.y += 250.0f;
                coinDispId = mbCoinDispCapsuleCreate(&playerPos, coinNum);
                mbPlayerWinLoseVoicePlay(playerNo, 12, 0x243);
                mbPlayerMotionShiftSet(playerNo, 12, 0.0f, 8.0f, 0);
                while (!mbPlayerMotionEndCheck(playerNo) && !mbCoinDispKillCheck(coinDispId)) {
                    HuPrcVSleep();
                }
                mbPlayerMotionShiftSet(playerNo, 1, 0.0f, 8.0f, 0x40000001);
                mbObjMotionShiftSet(lbl_1_bss_4D4.unkA0, 4, 0.0f, 8.0f, 0x40000001);
                fn_1_12A14(1);
                mbWinCreate(2, 0x31000A, speakerNo);
                mbWinTopWait();
            } else {
                mbPlayerWinLoseVoicePlay(playerNo, 13, 0x249);
                mbPlayerMotionShiftSet(playerNo, 13, 0.0f, 8.0f, 0);
                while (!mbPlayerMotionEndCheck(playerNo)) {
                    HuPrcVSleep();
                }
                mbPlayerMotionShiftSet(playerNo, 1, 0.0f, 8.0f, 0x40000001);
                mbObjMotionShiftSet(lbl_1_bss_4D4.unkA0, 4, 0.0f, 8.0f, 0x40000001);
                fn_1_12A14(2);
                mbWinCreate(2, 0x310009, speakerNo);
                mbWinTopWait();
            }
            mbCameraMovePlayer(playerNo, &camRot, NULL, zoom, -1.0f, 30);
            mbCameraMoveWait();
            mbStatusDispFocusSet(playerNo, FALSE);
            while (!mbStatusMoveCheck(playerNo)) {
                HuPrcVSleep();
            }
            mbStatusDispSetAll(TRUE);
            mbObjRotGet(lbl_1_bss_4D4.unkA0, &doorRot);
            mbObjMotionSpeedSet(lbl_1_bss_4D4.unk4, 2.0f);
            fn_1_D9E0(lbl_1_bss_4D4.unk4, lbl_1_bss_4D4.unkA0, doorRot.y, 90.0f, lbl_1_data_664[1], lbl_1_data_664[0], 1);
            mbPlayerMotionShiftSet(playerNo, 2, 0.0f, 8.0f, 0x40000001);
            mbPlayerMasuMoveTo(playerNo, masuId, TRUE);
            mbPlayerMotionShiftSet(playerNo, 1, 0.0f, 8.0f, 0x40000001);
            mbObjMotionSpeedSet(lbl_1_bss_4D4.unkC, 0.0f);
            mbObjMotionTimeSet(lbl_1_bss_4D4.unkC, 0.0f);
            if (jackpotF) {
                mbParticleKill(particle2);
                particle2 = -1;
                jackpotF = FALSE;
            }
            mbParticleKill(particleId);
            particleId = -1;
            HuDataDirClose(DATA_effect);
            for (i = 0; i < 3; i++) {
                lbl_1_bss_4D0->unk4[i] = stopSym[i];
            }
        }
    }
    mbObjDispSet(lbl_1_bss_4D4.unkA0, FALSE);
    mbMoveNumDispSet(playerNo, TRUE);
}

/* @@PART3@@ */
HuVecF lbl_1_data_6F4[2] = {
    { 3480.0f, 575.0f, -30.0f },
    { 3790.0f, 575.0f, 280.0f }
};
HuVecF lbl_1_data_70C = { 4580.0f, 640.0f, -160.0f };
HuVecF lbl_1_data_718 = { 4615.6f, 940.7f, 248.5f };

void fn_1_5900(int playerNo, s16 masuId)
{
    float scaleSpeed;
    float speed;
    float rotY;
    float rotSpeed;
    float angle1;
    float angle2;
    float fallSpeed;
    s32 i;
    s32 j;
    s32 cursor;
    s32 starNum;
    s32 liftNum;
    s32 speakerNo;
    s32 answer;
    s32 delay;
    GAMEMESID mesId;
    s32 espId;
    s32 timer;
    s32 stkX;
    s32 btn;
    s32 comWait;
    HuVecF liftOfs[6];
    HuVecF liftVel[6];
    HuVecF starVel[3];
    HuVecF starPos[3];
    HuVecF starRot[3];
    HuVecF starScale[3];
    HuVecF starOfs[3];
    s32 liftTime[6];
    s32 liftMode[6];
    s32 seNo[6];
    s32 starObj[3];
    s32 starTime[3];
    float starAngle[3];
    HuVecF playerDir;
    HuVecF playerDirNow;
    HuVecF cursorTarget;
    HuVecF cursor2D;
    HuVecF cursorPos;
    HuVecF basePos;
    HuVecF playerPos;
    HuVecF objPos;
    HuVecF objRot;
    HuVecF masuPos;
    char mesBuf[16];
    s32 linkMasu;
    s32 stkY;
    s32 dir;
    s32 comDir;
    s32 unusedNum;
    s32 moveNum;
    s32 starDispId;
    s32 answerLift;
    s32 comTarget;
    s32 shuffleNum;
    s32 rotateNum;
    s32 winId;

    if (GwSystem.curTime == 0) {
        speakerNo = 8;
        liftNum = 3;
        starNum = 2;
    } else {
        speakerNo = 9;
        liftNum = 6;
        starNum = 3;
    }
    for (i = 0; i < liftNum; i++) {
        lbl_1_bss_450[i] = i;
    }
    mbMoveNumDispSet(playerNo, FALSE);
    mbPlayerMotionShiftSet(playerNo, 1, 0.0f, 8.0f, 0x40000001);
    if (mbPlayerStarGet(playerNo) < 1) {
        mbPlayerWinLoseVoicePlay(playerNo, 13, 0x249);
        mbPlayerMotionShiftSet(playerNo, 13, 0.0f, 8.0f, 0);
        mbWinCreate(2, 0x310023, -1);
        mbWinTopWait();
        mbPlayerMotionShiftSet(playerNo, 1, 0.0f, 8.0f, 0x40000001);
    } else {
        mbObjDispSet(lbl_1_bss_4D4.unkA0, TRUE);
        mbObjPosSetV(lbl_1_bss_4D4.unkA0, &lbl_1_data_6F4[0]);
        rotY = 40.0f;
        mbPlayerRotateStart(playerNo, 180, 15);
        while (!mbPlayerRotateCheck(playerNo)) {
            HuPrcVSleep();
        }
        mbObjMotionTimeSet(lbl_1_bss_4D4.unk5C, 0.0f);
        mbObjMotionSpeedSet(lbl_1_bss_4D4.unk5C, 2.0f);
        fn_1_D9E0(lbl_1_bss_4D4.unk5C, lbl_1_bss_4D4.unkA0, rotY, 0.0f, lbl_1_data_6F4[0], lbl_1_data_6F4[1], 0);
        mbObjMotionTimeSet(lbl_1_bss_4D4.unk5C, 120.0f);
        mbObjMotionSpeedSet(lbl_1_bss_4D4.unk5C, 2.0f);
        while (mbObjMotionTimeGet(lbl_1_bss_4D4.unk5C) < 180.0f) {
            HuPrcVSleep();
        }
        mbObjMotionTimeSet(lbl_1_bss_4D4.unk5C, 0.0f);
        mbObjMotionSpeedSet(lbl_1_bss_4D4.unk5C, 0.0f);
        mbObjMotionShiftSet(lbl_1_bss_4D4.unkA0, 2, 0.0f, 8.0f, 0x40000001);
        rotSpeed = 35.0f / 15.0f;
        for (i = 0; i < 35.0f / (35.0f / 15.0f); i++) {
            rotY -= rotSpeed;
            mbObjRotSet(lbl_1_bss_4D4.unkA0, 0.0f, rotY, 0.0f);
            HuPrcVSleep();
        }
        mbObjMotionShiftSet(lbl_1_bss_4D4.unkA0, 1, 0.0f, 8.0f, 0x40000001);
        fn_1_12A14(0);
        mbWinCreate(2, 0x31001F, speakerNo);
        mbWinTopWait();
        fn_1_12A14(1);
        sprintf(mesBuf, "%d", starNum);
        mbWinCreate(2, 0x310020, speakerNo);
        mbWinTopInsertMesSet((u32)mesBuf, 0);
        mbWinTopWait();
        fn_1_12A14(1);
        mbWinCreateChoice(2, 0x310021, speakerNo, 0);
        if (GwPlayer[playerNo].comF) {
            mbComChoiceUpSet();
        }
        mbWinTopWait();
        if (mbWinTopChoiceGet() == 1 || mbWinTopChoiceGet() == -1) {
            mbObjMotionShiftSet(lbl_1_bss_4D4.unkA0, 4, 0.0f, 8.0f, 0x40000001);
            fn_1_12A14(2);
            mbWinCreate(2, 0x310022, speakerNo);
            mbWinTopWait();
            mbObjMotionSpeedSet(lbl_1_bss_4D4.unk5C, 2.0f);
            fn_1_D9E0(lbl_1_bss_4D4.unk5C, lbl_1_bss_4D4.unkA0, rotY, 130.0f, lbl_1_data_6F4[1], lbl_1_data_6F4[0], 1);
        } else {
            answer = mbRandMod(liftNum);
            mbPlayerMotionShiftSet(playerNo, 2, 0.0f, 8.0f, 0x40000001);
            linkMasu = mbMasuTypeFindLink(masuId, 0);
            mbPlayerMasuMoveSpeed(playerNo, linkMasu, 20, FALSE);
            mbPlayerPosGet(playerNo, &playerPos);
            mbObjPosGet(lbl_1_bss_4D4.unkA0, &objPos);
            mbObjRotGet(lbl_1_bss_4D4.unkA0, &objRot);
            PSVECSubtract(&playerPos, &objPos, &playerDir);
            for (i = 0; i < 20; i++) {
                mbPlayerPosGet(playerNo, &playerPos);
                PSVECSubtract(&playerPos, &objPos, &playerDirNow);
                angle1 = atan2(playerDir.z, playerDir.x);
                angle2 = atan2(playerDirNow.z, playerDirNow.x);
                speed = 180.0 * ((angle2 - angle1) / M_PI);
                mbObjRotSet(lbl_1_bss_4D4.unkA0, objRot.x, objRot.y - speed, objRot.z);
                HuPrcVSleep();
            }
            mbPlayerMotionShiftSet(playerNo, 1, 0.0f, 8.0f, 0x40000001);
            fn_1_12A14(0);
            mbWinCreate(2, 0x310024, speakerNo);
            mbWinTopWait();
            mbPlayerStarAdd(playerNo, -1);
            for (i = 0; i < starNum; i++) {
                starObj[i] = mbStarObjCreate();
                starPos[i].x = starPos[i].y = starPos[i].z = 0.0f;
                starRot[i].x = starRot[i].y = starRot[i].z = 0.0f;
                starScale[i].x = starScale[i].y = starScale[i].z = 0.0f;
                if (i != 0) {
                    mbStarObjDispSet(starObj[i], FALSE);
                } else {
                    mbPlayerPosGet(playerNo, &starPos[i]);
                }
                mbStarObjRotSetV(starObj[i], &starRot[i]);
            }
            speed = 12.0f;
            scaleSpeed = 1.0f / 60.0f;
            omVibrate(playerNo, 20, 7, 3);
            for (i = 0; i < 60u; i++) {
                starRot[0].y += speed;
                starScale[0].x += scaleSpeed;
                starScale[0].y += scaleSpeed;
                starScale[0].z += scaleSpeed;
                starPos[0].y += 5.0f;
                mbStarObjPosSetV(starObj[0], &starPos[0]);
                mbStarObjRotSetV(starObj[0], &starRot[0]);
                mbStarObjScaleSetV(starObj[0], &starScale[0]);
                HuPrcVSleep();
            }
            HuPrcSleep(30);
            for (i = 0; i < 60u; i++) {
                starRot[0].y += speed;
                starScale[0].x -= scaleSpeed;
                starScale[0].y -= scaleSpeed;
                starScale[0].z -= scaleSpeed;
                starPos[0].y += 2.0f;
                mbStarObjPosSetV(starObj[0], &starPos[0]);
                mbStarObjRotSetV(starObj[0], &starRot[0]);
                mbStarObjScaleSetV(starObj[0], &starScale[0]);
                HuPrcVSleep();
            }
            mbStarObjDispSet(starObj[0], FALSE);
            HuPrcSleep(20);
            mbCameraFocusPlayerSet(-1);
            mbCameraMovePos(&lbl_1_data_718, NULL, NULL, 2500.0f, -1.0f, 30);
            mbCameraMoveWait();
            basePos = lbl_1_data_70C;
            basePos.y += 1000.0f;
            fallSpeed = 1000.0f / 30.0f;
            for (i = 0; i < liftNum; i++) {
                liftTime[i] = i * 30;
                liftMode[i] = 0;
                mbObjPosSetV(lbl_1_bss_4D4.unk60[i], &basePos);
                mbObjDispSet(lbl_1_bss_4D4.unk60[i], TRUE);
                lbl_1_bss_468[i].pos = basePos;
                if (GwSystem.curTime == 0) {
                    lbl_1_bss_468[i].angle = 30.0f + 120.0f * i;
                } else {
                    lbl_1_bss_468[i].angle = 120.0f + 60.0f * i;
                }
                liftOfs[i].x = 300.0f * mbCosDeg(lbl_1_bss_468[i].angle);
                liftOfs[i].z = 300.0f * mbSinDeg(lbl_1_bss_468[i].angle);
                liftVel[i].x = liftOfs[i].x / 30.0f;
                liftVel[i].z = liftOfs[i].z / 30.0f;
            }
            moveNum = liftNum;
            while (moveNum != 0) {
                for (i = 0; i < liftNum; i++) {
                    switch (liftMode[i]) {
                        case 0:
                            if (--liftTime[i] <= 0) {
                                liftTime[i] = 0;
                                liftMode[i] = 1;
                            }
                            break;
                        case 1:
                            lbl_1_bss_468[i].pos.y -= fallSpeed;
                            mbObjPosSetV(lbl_1_bss_4D4.unk60[i], &lbl_1_bss_468[i].pos);
                            if (liftTime[i]++ >= 30) {
                                seNo[i] = mbAudFXPlay(0x5C7);
                                lbl_1_bss_468[i].pos.y = lbl_1_data_70C.y;
                                liftTime[i] = 0;
                                liftMode[i] = 2;
                            }
                            break;
                        case 2:
                            lbl_1_bss_468[i].pos.x += liftVel[i].x;
                            lbl_1_bss_468[i].pos.z += liftVel[i].z;
                            if (liftTime[i]++ >= 30) {
                                liftTime[i] = 0;
                                liftMode[i] = 3;
                                moveNum--;
                            }
                            break;
                        case 3:
                            break;
                    }
                    mbObjPosSetV(lbl_1_bss_4D4.unk60[i], &lbl_1_bss_468[i].pos);
                }
                HuPrcVSleep();
            }
            for (i = 0; i < liftNum; i++) {
                mbAudFXStop(seNo[i]);
            }
            mbStarObjDispSet(starObj[0], TRUE);
            starPos[0] = lbl_1_bss_468[answer].pos;
            starPos[0].y += 300.0f;
            for (i = 0; i < 60u; i++) {
                starRot[0].y += speed;
                starScale[0].x += scaleSpeed;
                starScale[0].y += scaleSpeed;
                starScale[0].z += scaleSpeed;
                mbStarObjPosSetV(starObj[0], &starPos[0]);
                mbStarObjRotSetV(starObj[0], &starRot[0]);
                mbStarObjScaleSetV(starObj[0], &starScale[0]);
                HuPrcVSleep();
            }
            HuPrcSleep(30);
            for (i = 0; i < 60u; i++) {
                starRot[0].y += speed;
                starScale[0].x -= scaleSpeed;
                starScale[0].y -= scaleSpeed;
                starScale[0].z -= scaleSpeed;
                starPos[0].y -= 5.0f;
                mbStarObjPosSetV(starObj[0], &starPos[0]);
                mbStarObjRotSetV(starObj[0], &starRot[0]);
                mbStarObjScaleSetV(starObj[0], &starScale[0]);
                HuPrcVSleep();
            }
            mbStarObjDispSet(starObj[0], FALSE);
            fn_1_12A14(1);
            mbWinCreate(2, 0x310025, speakerNo);
            mbWinTopWait();
            fn_1_12A14(0);
            mbWinCreate(2, 0x310026, speakerNo);
            mbWinTopWait();
            unusedNum = mbRandMod(3) + 2;
            dir = mbRandMod(2);
            for (i = 0; i < liftNum; i++) {
            }
            lbl_1_bss_8 = 1;
            for (i = 0; i < mbRandMod(2) + 2; i++) {
                shuffleNum = mbRandMod(2) + 1;
                for (j = 0; j < shuffleNum; j++) {
                    fn_1_8154(dir);
                    dir = mbRandMod(2);
                }
                rotateNum = mbRandMod(6) + 3;
                for (j = 0; j < rotateNum; j++) {
                    fn_1_8758();
                }
            }
            fn_1_12A14(1);
            mbWinCreate(2, 0x310027, speakerNo);
            mbWinTopWait();
            answerLift = answer;
            espId = espEntry(mbBoardDataNumGet(0x50001), 2000, 0);
            espDispOn(espId);
            espDrawNoSet(espId, 32);
            espAttrSet(espId, 1);
            espBankSet(espId, 0);
            delay = 0;
            cursor = mbRandMod(liftNum);
            cursorPos = lbl_1_bss_468[lbl_1_bss_450[cursor]].pos;
            cursorPos.x -= 100.0f;
            cursorPos.y += 200.0f;
            Hu3D3Dto2D(&cursorPos, 1, &cursor2D);
            espPosSet(espId, cursor2D.x, cursor2D.y);
            winId = mbWinCreateHelp(0x31002B);
            mbWinPosSet(winId, 228, 330);
            timer = 600;
            mesId = GameMesCreate(1, 10, -1, -1);
            HuSprGrpDrawNoSet(GameMesGet(mesId)->grpId[0], 32);
            HuPrcVSleep();
            if (GwPlayer[playerNo].comF) {
                if ((1.0f / 65536.0f) * (frand() & 0xFFFF) <= 0.1f) {
                    comTarget = answer;
                } else {
                    comTarget = mbRandMod(liftNum);
                }
            }
            if ((1.0f / 65536.0f) * (frand() & 0xFFFF) >= 0.5f) {
                comDir = 10;
            } else {
                comDir = -10;
            }
            comWait = mbRandMod(20) + 20;
            while (1) {
                if (mesId == -1) {
                    break;
                }
                if (!GwPlayer[playerNo].comF) {
                    if (delay <= 0) {
                        stkX = mbPadStkXGet(GwPlayer[playerNo].padNo);
                        stkY = mbPadStkYGet(GwPlayer[playerNo].padNo);
                        btn = HuPadBtnDown[GwPlayer[playerNo].padNo];
                    } else {
                        stkX = stkY = btn = 0;
                        delay--;
                    }
                    if (btn & PAD_BUTTON_A) {
                        break;
                    }
                } else {
                    if (cursor == comTarget && delay <= 0 && comWait <= 0) {
                        btn |= PAD_BUTTON_A;
                        break;
                    }
                    if (delay <= 0) {
                        if (comWait-- <= 0) {
                            stkX = comDir;
                            comWait = mbRandMod(20) + 20;
                        }
                    } else {
                        stkX = stkY = btn = 0;
                        delay--;
                    }
                }
                if (stkX < -8) {
                    delay = 16;
                    cursor--;
                } else if (stkX > 8) {
                    delay = 16;
                    cursor++;
                }
                if (cursor < 0) {
                    cursor = liftNum - 1;
                } else if (cursor > liftNum - 1) {
                    cursor = 0;
                }
                cursorPos = lbl_1_bss_468[lbl_1_bss_450[cursor]].pos;
                cursorPos.x -= 100.0f;
                cursorPos.y += 200.0f;
                Hu3D3Dto2D(&cursorPos, 1, &cursorTarget);
                cursor2D.x = cursor2D.x + 0.1f * (cursorTarget.x - cursor2D.x);
                cursor2D.y = cursor2D.y + 0.1f * (cursorTarget.y - cursor2D.y);
                espPosSet(espId, cursor2D.x, cursor2D.y);
                if (timer >= 0) {
                    timer--;
                    if (timer >= 0) {
                        GameMesDispSet(mesId, 1, (timer + 59) / 60);
                    } else {
                        GameMesDispSet(mesId, 2, -1);
                        mesId = -1;
                    }
                }
                HuPrcVSleep();
            }
            if (mesId >= 0) {
                GameMesDispSet(mesId, 2, -1);
                mesId = -1;
            }
            espKill(espId);
            mbWinKill(winId);
            if (answerLift == lbl_1_bss_450[cursor]) {
                starScale[0].x = starScale[0].y = starScale[0].z = 0.0f;
                starRot[0].x = starRot[0].y = starRot[0].z = 0.0f;
                starPos[0] = lbl_1_bss_468[answer].pos;
                starPos[0].y += 80.0f;
                mbStarObjDispSet(starObj[0], TRUE);
                mbStarObjPosSetV(starObj[0], &starPos[0]);
                mbStarObjScaleSetV(starObj[0], &starScale[0]);
                mbStarObjRotSetV(starObj[0], &starRot[0]);
            }
            scaleSpeed = 0.8f / 60.0f;
            mbAudFXPlay(0x5D3);
            for (i = 0; i < 60u; i++) {
                starScale[0].x += scaleSpeed;
                starScale[0].y += scaleSpeed;
                starScale[0].z += scaleSpeed;
                mbStarObjScaleSetV(starObj[0], &starScale[0]);
                lbl_1_bss_468[lbl_1_bss_450[cursor]].pos.y += 5.0f;
                mbObjPosSetV(lbl_1_bss_4D4.unk60[lbl_1_bss_450[cursor]], &lbl_1_bss_468[lbl_1_bss_450[cursor]].pos);
                HuPrcVSleep();
            }
            HuPrcSleep(10);
            if (answerLift == lbl_1_bss_450[cursor]) {
                for (i = 0; i < starNum; i++) {
                    if (i != 0) {
                        starPos[i] = starPos[0];
                        starScale[i] = starScale[0];
                    }
                    if (GwSystem.curTime == 0) {
                        starVel[i].x = ((lbl_1_bss_468[lbl_1_bss_450[cursor]].pos.x - 100.0 * mbCosDeg(180.0f * i)) - lbl_1_bss_468[lbl_1_bss_450[cursor]].pos.x) / 50.0;
                    } else {
                        starVel[i].x = ((lbl_1_bss_468[lbl_1_bss_450[cursor]].pos.x - 100.0f * (1.5f * mbCosDeg(90.0f * i))) - lbl_1_bss_468[lbl_1_bss_450[cursor]].pos.x) / 50.0f;
                    }
                    mbStarObjDispSet(starObj[i], TRUE);
                    mbStarObjPosSetV(starObj[i], &starPos[i]);
                    mbStarObjScaleSetV(starObj[i], &starScale[i]);
                    mbStarObjRotSetV(starObj[i], &starRot[i]);
                }
                for (i = 0; i < 50.0f; i++) {
                    for (j = 0; j < starNum; j++) {
                        starPos[j].x += starVel[j].x;
                        mbStarObjPosSetV(starObj[j], &starPos[j]);
                    }
                    HuPrcVSleep();
                }
                fn_1_12A14(0);
                mbWinCreate(2, 0x310028, speakerNo);
                mbWinTopWait();
                speed = 12.0f;
                scaleSpeed = 0.8f / 60.0f;
                for (i = 0; i < 60u; i++) {
                    for (j = 0; j < starNum; j++) {
                        starRot[j].y += speed;
                        starScale[j].x -= scaleSpeed;
                        starScale[j].y -= scaleSpeed;
                        starScale[j].z -= scaleSpeed;
                        mbStarObjRotSetV(starObj[j], &starRot[j]);
                        mbStarObjScaleSetV(starObj[j], &starScale[j]);
                    }
                    HuPrcVSleep();
                }
                for (i = 0; i < starNum; i++) {
                    mbStarObjDispFlagSet(starObj[i], FALSE);
                }
                HuPrcSleep(20);
                for (i = 0; i < starNum; i++) {
                    mbStarObjDispSet(starObj[i], FALSE);
                }
                HuPrcSleep(10);
                mbPlayerRotateStart(playerNo, 0, 15);
                while (!mbPlayerRotateCheck(playerNo)) {
                    HuPrcVSleep();
                }
                mbPlayerMotionShiftSet(playerNo, 1, 0.0f, 1.0f, 0x40000001);
                mbCameraPlayerViewSet(playerNo, 2);
                for (i = 0; i < starNum; i++) {
                    mbStarObjDispSet(starObj[i], TRUE);
                }
                for (i = 0; i < starNum; i++) {
                    mbPlayerPosGet(playerNo, &starPos[i]);
                    starAngle[i] = 30.0f + 120.0f * i;
                    starOfs[i].x = 200.0f * mbCosDeg(starAngle[i]);
                    starOfs[i].z = 200.0f * mbSinDeg(starAngle[i]);
                    starOfs[i].y = 300.0f;
                    starPos[i].x += starOfs[i].x;
                    starPos[i].y += starOfs[i].y;
                    starPos[i].z += starOfs[i].z;
                    mbStarObjPosSetV(starObj[i], &starPos[i]);
                    starTime[i] = i * 30;
                }
                speed = 12.0f;
                scaleSpeed = 1.0f / 60.0f;
                for (i = 0; i < 60u; i++) {
                    for (j = 0; j < starNum; j++) {
                        starRot[j].y -= speed;
                        starScale[j].x += scaleSpeed;
                        starScale[j].y += scaleSpeed;
                        starScale[j].z += scaleSpeed;
                        mbStarObjRotSetV(starObj[j], &starRot[j]);
                        mbStarObjScaleSetV(starObj[j], &starScale[j]);
                    }
                    HuPrcVSleep();
                }
                HuPrcSleep(30);
                rotSpeed = 9.0f;
                mbPlayerPosGet(playerNo, &playerPos);
                for (i = 0; i < 60u; i++) {
                    for (j = 0; j < starNum; j++) {
                        starRot[j].y -= speed;
                        starScale[j].x -= scaleSpeed;
                        starScale[j].y -= scaleSpeed;
                        starScale[j].z -= scaleSpeed;
                        mbStarObjRotSetV(starObj[j], &starRot[j]);
                        mbStarObjScaleSetV(starObj[j], &starScale[j]);
                    }
                    HuPrcVSleep();
                }
                omVibrate(playerNo, 20, 20, 0);
                for (i = 0; i < starNum; i++) {
                    mbStarObjDispFlagSet(starObj[i], FALSE);
                }
                HuPrcSleep(20);
                for (i = 0; i < starNum; i++) {
                    mbStarObjDispSet(starObj[i], FALSE);
                }
                mbStarAddExec(playerNo, starNum);
                starDispId = mbStarDispPlayerCreate(playerNo, starNum);
                mbPlayerWinLoseVoicePlay(playerNo, 12, 0x243);
                mbPlayerMotionShiftSet(playerNo, 12, 0.0f, 8.0f, 0);
                while (!mbPlayerMotionEndCheck(playerNo) && !mbStarDispCheck(starDispId)) {
                    HuPrcVSleep();
                }
            } else {
                fn_1_12A14(2);
                mbWinCreate(2, 0x310029, speakerNo);
                mbWinTopWait();
                scaleSpeed = 0.8f / 30.0f;
                for (i = 0; i < 30u; i++) {
                    mbStarObjScaleSetV(starObj[0], &starScale[0]);
                    lbl_1_bss_468[lbl_1_bss_450[cursor]].pos.y -= 10.0f;
                    mbObjPosSetV(lbl_1_bss_4D4.unk60[lbl_1_bss_450[cursor]], &lbl_1_bss_468[lbl_1_bss_450[cursor]].pos);
                    HuPrcVSleep();
                }
                HuPrcSleep(30);
                fn_1_12A14(0);
                mbWinCreate(2, 0x31002C, speakerNo);
                mbWinTopWait();
                starScale[0].x = starScale[0].y = starScale[0].z = 0.0f;
                starRot[0].x = starRot[0].y = starRot[0].z = 0.0f;
                starPos[0] = lbl_1_bss_468[answer].pos;
                starPos[0].y += 80.0f;
                mbStarObjDispSet(starObj[0], TRUE);
                mbStarObjPosSetV(starObj[0], &starPos[0]);
                mbStarObjScaleSetV(starObj[0], &starScale[0]);
                mbStarObjRotSetV(starObj[0], &starRot[0]);
                scaleSpeed = 0.8f / 60.0f;
                mbAudFXPlay(0x5D3);
                for (i = 0; i < 60u; i++) {
                    starScale[0].x += scaleSpeed;
                    starScale[0].y += scaleSpeed;
                    starScale[0].z += scaleSpeed;
                    mbStarObjScaleSetV(starObj[0], &starScale[0]);
                    lbl_1_bss_468[answer].pos.y += 5.0f;
                    mbObjPosSetV(lbl_1_bss_4D4.unk60[answer], &lbl_1_bss_468[answer].pos);
                    HuPrcVSleep();
                }
                mbPlayerWinLoseVoicePlay(playerNo, 13, 0x249);
                mbPlayerMotionShiftSet(playerNo, 13, 0.0f, 8.0f, 0);
                while (!mbPlayerMotionEndCheck(playerNo)) {
                    HuPrcVSleep();
                }
                HuPrcSleep(20);
                scaleSpeed = 0.8f / 30.0f;
                for (i = 0; i < 30u; i++) {
                    starScale[0].x -= scaleSpeed;
                    starScale[0].y -= scaleSpeed;
                    starScale[0].z -= scaleSpeed;
                    mbStarObjScaleSetV(starObj[0], &starScale[0]);
                    lbl_1_bss_468[answer].pos.y -= 10.0f;
                    mbObjPosSetV(lbl_1_bss_4D4.unk60[answer], &lbl_1_bss_468[answer].pos);
                    HuPrcVSleep();
                }
                mbStarObjDispFlagSet(starObj[0], FALSE);
                HuPrcSleep(60);
            }
            mbPlayerMotionShiftSet(playerNo, 1, 0.0f, 8.0f, 0x40000001);
            mbObjMotionShiftSet(lbl_1_bss_4D4.unkA0, 4, 0.0f, 8.0f, 0x40000001);
            fn_1_12A14(0);
            mbWinCreate(2, 0x31002A, speakerNo);
            mbWinTopWait();
            mbObjRotGet(lbl_1_bss_4D4.unkA0, &objRot);
            mbObjMotionSpeedSet(lbl_1_bss_4D4.unk5C, 2.0f);
            fn_1_D9E0(lbl_1_bss_4D4.unk5C, lbl_1_bss_4D4.unkA0, objRot.y, -170.0f, lbl_1_data_6F4[1], lbl_1_data_6F4[0], 1);
            mbWipeFadeOut();
            for (i = 0; i < liftNum; i++) {
                mbObjDispSet(lbl_1_bss_4D4.unk60[i], FALSE);
            }
            for (i = 0; i < starNum; i++) {
                mbStarObjKill(starObj[i]);
            }
            mbPlayerMotionShiftSet(playerNo, 1, 0.0f, 1.0f, 0x40000001);
            mbCameraPlayerViewSetFast(playerNo, 2);
            mbCameraFocusPlayerSet(playerNo);
            mbMasuPosGet(masuId, &masuPos);
            GwPlayer[playerNo].masuId = masuId;
            mbPlayerPosSetV(playerNo, &masuPos);
            mbWipeFadeIn();
            for (i = 0; i < liftNum; i++) {
            }
        }
    }
    mbMoveNumDispSet(playerNo, TRUE);
    mbObjDispSet(lbl_1_bss_4D4.unkA0, FALSE);
}

HuVecF lbl_1_data_724 = { 4580.0f, 640.0f, -160.0f };

void fn_1_8154(int dir)
{
    float speed;
    float accel;
    float time;
    s32 i;
    s32 num;
    s32 seNo[6];
    HuVecF ofs[6];

    if (GwSystem.curTime == 0) {
        num = 3;
    } else {
        num = 6;
    }
    for (i = 0; i < num; i++) {
        seNo[i] = mbAudFXPlay(0x5D2);
    }
    speed = 0.1f;
    time = mbRandMod(45) + 60;
    accel = 4.5f;
    while (time) {
        lbl_1_bss_8 = 1;
        for (i = 0; i < num; i++) {
            if (dir == 0) {
                lbl_1_bss_468[i].angle += accel * speed;
                if (lbl_1_bss_468[i].angle > 360.0f) {
                    lbl_1_bss_468[i].angle -= 360.0f;
                }
            } else if (dir != 0) {
                lbl_1_bss_468[i].angle -= accel * speed;
                if (lbl_1_bss_468[i].angle <= 0.0f) {
                    lbl_1_bss_468[i].angle += 360.0f;
                }
            }
            ofs[i].x = 300.0f * mbCosDeg(lbl_1_bss_468[i].angle);
            ofs[i].z = 300.0f * mbSinDeg(lbl_1_bss_468[i].angle);
            lbl_1_bss_468[i].pos.x = lbl_1_data_724.x + ofs[i].x;
            lbl_1_bss_468[i].pos.z = lbl_1_data_724.z + ofs[i].z;
            mbObjPosSetV(lbl_1_bss_4D4.unk60[i], &lbl_1_bss_468[i].pos);
        }
        speed += 0.05;
        if (speed >= 3.0f) {
            speed = 3.0f;
        }
        time -= 1.0f;
        HuPrcVSleep();
    }
    while (speed) {
        for (i = 0; i < num; i++) {
            if (dir == 0) {
                lbl_1_bss_468[i].angle += accel * speed;
                if (lbl_1_bss_468[i].angle > 360.0f) {
                    lbl_1_bss_468[i].angle -= 360.0f;
                }
            } else if (dir != 0) {
                lbl_1_bss_468[i].angle -= accel * speed;
                if (lbl_1_bss_468[i].angle <= 0.0f) {
                    lbl_1_bss_468[i].angle += 360.0f;
                }
            }
            ofs[i].x = 300.0f * mbCosDeg(lbl_1_bss_468[i].angle);
            ofs[i].z = 300.0f * mbSinDeg(lbl_1_bss_468[i].angle);
            lbl_1_bss_468[i].pos.x = lbl_1_data_724.x + ofs[i].x;
            lbl_1_bss_468[i].pos.z = lbl_1_data_724.z + ofs[i].z;
            mbObjPosSetV(lbl_1_bss_4D4.unk60[i], &lbl_1_bss_468[i].pos);
        }
        speed -= 0.05;
        if (speed < 0.0f) {
            speed = 0.0f;
        }
        lbl_1_bss_8 = 0;
        HuPrcVSleep();
    }
    for (i = 0; i < num; i++) {
        mbAudFXStop(seNo[i]);
    }
}

s32 lbl_1_data_730[3][2] = {
    { 0, 1 },
    { 0, 2 },
    { 1, 2 }
};
s32 lbl_1_data_748[3][2] = {
    { 0, 3 },
    { 1, 4 },
    { 2, 5 }
};

void fn_1_8758(void)
{
    float t;
    float maxTime;
    float tmp;
    s32 i;
    s32 a;
    s32 b;
    s32 no;
    s32 swap;
    HuVecF distB;
    HuVecF distA;

    no = mbRandMod(3);
    if (GwSystem.curTime == 0) {
        a = lbl_1_data_730[no][0];
        b = lbl_1_data_730[no][1];
        maxTime = 15.0f;
    } else {
        a = lbl_1_data_748[no][0];
        b = lbl_1_data_748[no][1];
        maxTime = 12.0f;
    }
    distA.x = lbl_1_bss_468[b].pos.x - lbl_1_bss_468[a].pos.x;
    distA.y = lbl_1_bss_468[b].pos.y - lbl_1_bss_468[a].pos.y;
    distA.z = lbl_1_bss_468[b].pos.z - lbl_1_bss_468[a].pos.z;
    distB.x = lbl_1_bss_468[a].pos.x - lbl_1_bss_468[b].pos.x;
    distB.y = lbl_1_bss_468[a].pos.y - lbl_1_bss_468[b].pos.y;
    distB.z = lbl_1_bss_468[a].pos.z - lbl_1_bss_468[b].pos.z;
    mbAudFXPlay(0x5C7);
    for (i = 0; i < maxTime; i++) {
        t = i / maxTime;
        mbObjPosSet(lbl_1_bss_4D4.unk60[a],
            lbl_1_bss_468[a].pos.x + distA.x * mbSinDeg(90.0f * t) + 1.2f * (100.0f * mbSinDeg(180.0f * t)) * fabs(mbSinDeg(lbl_1_bss_468[a].angle)),
            lbl_1_bss_468[a].pos.y + distA.y * mbSinDeg(90.0f * t),
            lbl_1_bss_468[a].pos.z + distA.z * mbSinDeg(90.0f * t) + 1.2f * (100.0f * mbSinDeg(180.0f * t)) * fabs(mbCosDeg(lbl_1_bss_468[a].angle)));
        mbObjPosSet(lbl_1_bss_4D4.unk60[b],
            lbl_1_bss_468[b].pos.x + distB.x * mbSinDeg(90.0f * t) + 1.2f * (100.0f * mbCosDeg(90.0f + 180.0f * t)) * fabs(mbSinDeg(lbl_1_bss_468[b].angle)),
            lbl_1_bss_468[b].pos.y + distB.y * mbSinDeg(90.0f * t),
            lbl_1_bss_468[b].pos.z + distB.z * mbSinDeg(90.0f * t) + 1.2f * (100.0f * mbCosDeg(90.0f + 180.0f * t)) * fabs(mbCosDeg(lbl_1_bss_468[b].angle)));
        HuPrcVSleep();
    }
    lbl_1_bss_468[a].pos.x += distA.x;
    lbl_1_bss_468[a].pos.z += distA.z;
    lbl_1_bss_468[b].pos.x += distB.x;
    lbl_1_bss_468[b].pos.z += distB.z;
    mbObjPosSetV(lbl_1_bss_4D4.unk60[a], &lbl_1_bss_468[a].pos);
    mbObjPosSetV(lbl_1_bss_4D4.unk60[b], &lbl_1_bss_468[b].pos);
    swap = lbl_1_bss_450[a];
    lbl_1_bss_450[a] = lbl_1_bss_450[b];
    lbl_1_bss_450[b] = swap;
    tmp = lbl_1_bss_468[a].angle;
    lbl_1_bss_468[a].angle = lbl_1_bss_468[b].angle;
    lbl_1_bss_468[b].angle = tmp;
}
/* @@PART4@@ */
u32 lbl_1_data_760[4] = { 0x80, 0x100, 0x200, 0x400 };
float lbl_1_data_770[4] = { 1.0f, 1.0f, 0.9f, 0.7f };
float lbl_1_data_780[4] = { -1.5f, -0.5f, 0.5f, 1.5f };
HuVecF lbl_1_data_790 = { -6.8f, 1619.0f, -1623.0f };
HuVecF lbl_1_data_79C = { -10.0f, 0.0f, 0.0f };
HuVecF lbl_1_data_7A8[2] = {
    { 0.0f, 1520.0f, -2750.0f },
    { 0.0f, 1520.0f, -2540.0f }
};
HuVecF lbl_1_data_7C0 = { -6.8f, 1876.6f, -1668.4f };
u32 lbl_1_data_7CC[3] = { 0x310012, 0x310013, 0x310014 };
HuVecF lbl_1_data_7D8[4] = {
    { -583.0f, 2306.0f, -2215.0f },
    { -206.0f, 2306.0f, -2215.0f },
    { 209.0f, 2306.0f, -2215.0f },
    { 616.0f, 2306.0f, -2215.0f }
};

void fn_1_8F60(int playerNo, s16 masuId)
{
    int i;
    int j;
    int player;
    int slot;
    int winMode;
    int total;
    int espId;
    int winner;
    GAMEMESID mesId;
    int wait;
    int stkX;
    int timer;
    int temp;
    HuVecF slotPos[4];
    int slotRank[4] = { 0, 0, 0, 0 };
    int coinTake[4];
    int starTake[4];
    s16 slotMasu[5];
    int rnd;
    int mesNo;
    int statId;
    int coinSum;
    int starSum;
    int maxSlot = 3;
    int minSlot = 0;
    int stkY;
    u32 btn;
    int comCount;
    int comTimer;
    int foundF = 0;
    int doneF;
    int helpWin;
    MASU *masu;
    int seNo;
    s16 masuNo;
    int slotUsed[4] = { 0, 0, 0, 0 };
    HuVecF espPos;
    HuVecF pos2D;
    HuVecF pos;
    float motTime[4];
    float motSpeed[4];
    int slotPlayer[4];
    int order[4];
    int rank[4];
    s16 masuSave[4];
    int teamA[2];
    int teamB[2];
    s16 winId;
    float zero;
    float maxTime;

    mbPlayerMotionShiftSet(playerNo, 1, 0.0f, 8.0f, 0x40000001);
    if (GwSystem.curTime == 0) {
        coinSum = 0;
        for (i = 0; i < 4; i++) {
            coinSum += mbPlayerCoinGet(i);
            coinTake[i] = 0;
        }
        if (coinSum == 0) {
            mbPlayerRotateStart(playerNo, 0, 15);
            while (!mbPlayerRotateCheck(playerNo)) {
                HuPrcVSleep();
            }
            mbPlayerWinLoseVoicePlay(playerNo, 13, 0x249);
            mbPlayerMotionShiftSet(playerNo, 13, 0.0f, 8.0f, 0);
            mbWinCreate(2, 0x31001C, -1);
            mbWinTopWait();
            mbPlayerMotionShiftSet(playerNo, 1, 0.0f, 8.0f, 0x40000001);
            goto end;
        }
    } else {
        starSum = 0;
        for (i = 0; i < 4; i++) {
            starSum += mbPlayerStarGet(i);
            starTake[i] = 0;
        }
        if (starSum == 0) {
            mbPlayerRotateStart(playerNo, 0, 15);
            while (mbPlayerRotateCheck(playerNo) == FALSE) {
                HuPrcVSleep();
            }
            mbPlayerWinLoseVoicePlay(playerNo, 13, 0x249);
            mbPlayerMotionShiftSet(playerNo, 13, 0.0f, 8.0f, 0);
            mbWinCreate(2, 0x31001D, -1);
            mbWinTopWait();
            mbPlayerMotionShiftSet(playerNo, 1, 0.0f, 8.0f, 0x40000001);
            goto end;
        }
    }
    for (i = 0; i < 4; i++) {
        rank[i] = GwPlayer[i].rank;
        order[i] = i;
    }
    for (i = 0; i < 4; i++) {
        for (j = i + 1; j < 4; j++) {
            if (rank[i] < rank[j]) {
                temp = rank[i];
                rank[i] = rank[j];
                rank[j] = temp;
                temp = order[i];
                order[i] = order[j];
                order[j] = temp;
            } else if (rank[i] == rank[j] && order[i] > order[j]) {
                temp = order[i];
                order[i] = order[j];
                order[j] = temp;
            }
        }
    }
    for (i = 0; i < 4; i++) {
        if (i > 0 && playerNo == order[i]) {
            for (j = i - 1; j > -1; j--) {
                order[j + 1] = order[j];
            }
            order[0] = playerNo;
            break;
        }
    }
    if (GwSystem.curTime == 0) {
        winMode = 8;
    } else {
        winMode = 9;
    }
    mbObjDispSet(lbl_1_bss_4D4.unkA0, TRUE);
    mbObjPosSetV(lbl_1_bss_4D4.unkA0, &lbl_1_data_7A8[0]);
    zero = 0.0f;
    for (i = 0; i < 4; i++) {
        mbPlayerColSnapPlayerSet(i, FALSE);
        masuSave[i] = GwPlayer[i].masuId;
    }
    for (i = 0; i < 4; i++) {
        mbMasuMAttrListGet(lbl_1_data_760[i], &masuNo);
        slotMasu[i] = masuNo;
        mbMasuPosGet(slotMasu[i], &slotPos[i]);
        slotPos[i].y += 200.0f;
        if (i == 2) {
            slotPos[i].x -= 50.0f;
        } else if (i == 3) {
            slotPos[i].x -= 100.0f;
        }
    }
    for (i = 0; i < 4; i++) {
        while (!foundF) {
            rnd = mbRandMod(4);
            if (slotRank[rnd] == 0) {
                slotRank[rnd] = i + 1;
                foundF = TRUE;
            }
        }
        foundF = FALSE;
    }
    statId = mbBGRead(DATA_effect);
    if (statId != -1) {
        mbBGReadWait(statId);
    }
    mbPlayerRotateStart(playerNo, 180, 15);
    while (!mbPlayerRotateCheck(playerNo)) {
        HuPrcVSleep();
    }
    mbCameraFocusPlayerSet(-1);
    mbCameraMovePos(&lbl_1_data_790, &lbl_1_data_79C, NULL, 2000.0f, -1.0f, 30);
    mbCameraMoveWait();
    mbObjMotionTimeSet(lbl_1_bss_4D4.unk88, 0.0f);
    mbObjMotionSpeedSet(lbl_1_bss_4D4.unk88, 2.0f);
    mbObjRotSet(lbl_1_bss_4D4.unkA0, 0.0f, 0.0f, 0.0f);
    fn_1_D9E0(lbl_1_bss_4D4.unk88, lbl_1_bss_4D4.unkA0, zero, 0.0f, lbl_1_data_7A8[0], lbl_1_data_7A8[1], FALSE);
    mbObjMotionTimeSet(lbl_1_bss_4D4.unk88, 120.0f);
    mbObjMotionSpeedSet(lbl_1_bss_4D4.unk88, 2.0f);
    while (mbObjMotionTimeGet(lbl_1_bss_4D4.unk88) < 180.0f) {
        HuPrcVSleep();
    }
    mbObjMotionTimeSet(lbl_1_bss_4D4.unk88, 0.0f);
    mbObjMotionSpeedSet(lbl_1_bss_4D4.unk88, 0.0f);
    fn_1_12A14(0);
    mbWinCreate(2, 0x31000C, winMode);
    mbWinTopWait();
    fn_1_12A14(0);
    mbWinCreateChoice(0, 0x31000D, winMode, 0);
    if (GwPlayer[playerNo].comF) {
        mbComChoiceUpSet();
    }
    mbWinTopWait();
    if (mbWinTopChoiceGet() == 1 || mbWinTopChoiceGet() == -1) {
        mbObjMotionShiftSet(lbl_1_bss_4D4.unkA0, 4, 0.0f, 8.0f, 0x40000001);
        fn_1_12A14(2);
        mbWinCreate(2, 0x31000E, winMode);
        mbWinTopWait();
        mbObjMotionSpeedSet(lbl_1_bss_4D4.unk88, 2.0f);
        fn_1_D9E0(lbl_1_bss_4D4.unk88, lbl_1_bss_4D4.unkA0, zero, 180.0f, lbl_1_data_7A8[1], lbl_1_data_7A8[0], TRUE);
        mbCameraFocusPlayerSet(playerNo);
        mbCameraPlayerViewSet(playerNo, 2);
        goto end;
    }
    fn_1_12A14(0);
    mbWinCreate(2, 0x31000F, winMode);
    mbWinTopWait();
    HuPrcSleep(30);
    mbWipeSpecialFadeInCreate(1, 60);
    mbMasuPosGet(masuId, &pos);
    for (i = 3; i > -1; i--) {
        mbPlayerPosSet(i, pos.x + 100.0f * lbl_1_data_780[i], pos.y, pos.z);
        mbPlayerRotYSet(i, 180.0f);
        mbPlayerMotionShiftSet(i, 1, 0.0f, 8.0f, 0x40000001);
    }
    mbWipeSpecialFadeOutCreate(1, 60);
    HuPrcVSleep();
    total = 0;
    if (GwSystem.curTime == 0) {
        fn_1_12A14(1);
        mbWinCreate(2, 0x310010, winMode);
        mbWinTopWait();
        if (GWTeamGet()) {
            for (i = 0; i < 2; i++) {
                teamA[i] = mbPlayerTeamFindPlayer(i, 0);
                teamB[i] = mbPlayerTeamFindPlayer(i, 1);
                if (mbPlayerCoinGet(teamA[i]) < 20) {
                    coinTake[teamA[i]] = mbPlayerCoinGet(teamA[i]);
                } else {
                    coinTake[teamA[i]] = 20;
                }
                total += coinTake[teamA[i]];
                coinTake[teamB[i]] = 0;
            }
        } else {
            for (i = 0; i < 4; i++) {
                if (mbPlayerCoinGet(i) < 10) {
                    coinTake[i] = mbPlayerCoinGet(i);
                } else {
                    coinTake[i] = 10;
                }
                total += coinTake[i];
            }
        }
        mbCoinAddAllExec(-coinTake[0], -coinTake[1], -coinTake[2], -coinTake[3]);
        if (total < 40) {
            fn_1_12A14(1);
            mbWinCreate(2, 0x310011, winMode);
            mbWinTopWait();
        }
    } else {
        fn_1_12A14(1);
        mbWinCreate(2, 0x31001A, winMode);
        mbWinTopWait();
        if (GWTeamGet()) {
            for (i = 0; i < 2; i++) {
                teamA[i] = mbPlayerTeamFindPlayer(i, 0);
                teamB[i] = mbPlayerTeamFindPlayer(i, 1);
                if (mbPlayerStarGet(teamA[i]) >= 2) {
                    starTake[teamA[i]] = 2;
                } else {
                    starTake[teamA[i]] = mbPlayerStarGet(teamA[i]);
                }
                total += starTake[teamA[i]];
                starTake[teamB[i]] = 0;
            }
        } else {
            for (i = 0; i < 4; i++) {
                if (mbPlayerStarGet(i) >= 1) {
                    starTake[i] = 1;
                } else {
                    starTake[i] = 0;
                }
                total += starTake[i];
            }
        }
        mbStarAddAllExec(-starTake[0], -starTake[1], -starTake[2], -starTake[3]);
        if (total < 4) {
            fn_1_12A14(1);
            mbWinCreate(2, 0x310011, winMode);
            mbWinTopWait();
        }
    }
    espId = espEntry(mbBoardDataNumGet(0x50001), 2000, 0);
    espDispOff(espId);
    espDrawNoSet(espId, 32);
    espAttrSet(espId, 1);
    espBankSet(espId, 0);
    HuPrcVSleep();
    for (i = 0, mesNo = 0; i < 3; i++) {
        player = order[i];
        omVibrate(player, 20, 7, 3);
        fn_1_12A14(1);
        winId = mbWinCreate(2, lbl_1_data_7CC[mesNo++], winMode);
        mbWinTopInsertMesSet(mbPlayerNameMesGet(player), 0);
        mbWinPlayerDisable(winId, player);
        mbWinTopWait();
        for (j = 0; j < 4; j++) {
            if (slotUsed[j] == 0) {
                maxSlot = j;
            }
        }
        for (j = 3; j > -1; j--) {
            if (slotUsed[j] == 0) {
                minSlot = j;
            }
        }
        slot = minSlot;
        wait = 0;
        timer = 300;
        mesId = GameMesCreate(1, 5, -1, -1);
        HuSprGrpDrawNoSet(GameMesGet(mesId)->grpId[0], 32);
        espDispOn(espId);
        Hu3D3Dto2D(&slotPos[slot], 1, &espPos);
        espPosSet(espId, espPos.x, espPos.y);
        comTimer = mbRandMod(20) + 30;
        comCount = 0;
        helpWin = mbWinCreateHelp(0x31001E);
        mbWinPosSet(helpWin, 176, 300);
        while (mesId != -1) {
            if (!GwPlayer[player].comF) {
                if (wait <= 0) {
                    stkX = mbPadStkXGet(GwPlayer[player].padNo);
                    stkY = mbPadStkYGet(GwPlayer[player].padNo);
                    btn = HuPadBtnDown[GwPlayer[player].padNo];
                } else {
                    stkY = btn = stkX = 0;
                    wait--;
                }
                if (btn & PAD_BUTTON_A) {
                    break;
                }
            } else if (wait <= 0 && comTimer-- <= 0) {
                if ((1.0f / 65536.0f) * (frand() & 0xFFFF) >= 0.5f && comCount < 3) {
                    comTimer = mbRandMod(20) + 20;
                    comCount++;
                    if (slot <= minSlot) {
                        stkX = 10;
                    } else if (slot >= maxSlot) {
                        stkX = -10;
                    } else if ((1.0f / 65536.0f) * (frand() & 0xFFFF) >= 0.3f) {
                        stkX = 10;
                    } else {
                        stkX = -10;
                    }
                } else {
                    btn |= PAD_BUTTON_A;
                    break;
                }
            } else {
                stkX = stkY = btn = 0;
                wait--;
            }
            if (stkX < -8 && slot > 0) {
                for (j = slot - 1; j > minSlot - 1; j--) {
                    if (slotUsed[j] == 0) {
                        slot = j;
                        wait = 16;
                        break;
                    }
                }
            } else if (stkX > 8 && slot < 3) {
                for (j = slot + 1; j < maxSlot + 1; j++) {
                    if (slotUsed[j] == 0) {
                        slot = j;
                        wait = 16;
                        break;
                    }
                }
            }
            if (slot < minSlot) {
                slot = minSlot;
            } else if (slot > maxSlot) {
                slot = maxSlot;
            }
            Hu3D3Dto2D(&slotPos[slot], 1, &pos2D);
            espPos.x += 0.1f * (pos2D.x - espPos.x);
            espPos.y += 0.1f * (pos2D.y - espPos.y);
            espPosSet(espId, espPos.x, espPos.y);
            if (timer >= 0) {
                timer--;
                if (timer >= 0) {
                    GameMesDispSet(mesId, 1, (timer + 59) / 60);
                } else if (mesId >= 0) {
                    GameMesDispSet(mesId, 2, -1);
                    mesId = -1;
                }
            }
            HuPrcVSleep();
        }
        if (mesId >= 0) {
            GameMesDispSet(mesId, 2, -1);
            mesId = -1;
        }
        mbWinKill(helpWin);
        helpWin = -1;
        slotUsed[slot] = TRUE;
        espDispOff(espId);
        slotPlayer[slot] = player;
        if (slot == 1 || slot == 2) {
            mbPlayerMasuMoveSpeed(player, slotMasu[slot], 30, TRUE);
        } else {
            mbPlayerMasuMoveSpeed(player, slotMasu[slot], 60, TRUE);
        }
        GwPlayer[player].masuId = slotMasu[slot];
        GwPlayer[player].masuIdPrev = slotMasu[slot];
        masu = mbMasuGet(slotMasu[slot]);
        GwPlayer[player].masuIdNext = masu->linkTbl[0];
        mbPlayerMoveExec(player, NULL, NULL, 30, NULL, TRUE);
        mbPlayerRotateStart(player, 0, 30);
        while (!mbPlayerRotateCheck(player)) {
            HuPrcVSleep();
        }
        mbPlayerMotionShiftSet(player, 1, 0.0f, 8.0f, 0x40000001);
    }
    player = order[3];
    omVibrate(player, 20, 7, 3);
    fn_1_12A14(1);
    winId = mbWinCreate(2, 0x310015, winMode);
    mbWinTopInsertMesSet(mbPlayerNameMesGet(player), 0);
    mbWinPlayerDisable(winId, player);
    mbWinTopWait();
    for (i = 0; i < 4; i++) {
        if (slotUsed[i] == 0) {
            slotUsed[i] = TRUE;
            slotPlayer[i] = player;
            if (i == 1 || i == 2) {
                mbPlayerMasuMoveSpeed(player, slotMasu[i], 30, TRUE);
            } else {
                mbPlayerMasuMoveSpeed(player, slotMasu[i], 60, TRUE);
            }
            GwPlayer[player].masuId = slotMasu[i];
            GwPlayer[player].masuIdPrev = slotMasu[i];
            masu = mbMasuGet(slotMasu[i]);
            GwPlayer[player].masuIdNext = masu->linkTbl[0];
            mbPlayerMoveExec(player, NULL, NULL, 30, NULL, TRUE);
            mbPlayerRotateStart(player, 0, 30);
            while (!mbPlayerRotateCheck(player)) {
                HuPrcVSleep();
            }
            mbPlayerMotionShiftSet(player, 1, 0.0f, 8.0f, 0x40000001);
            break;
        }
    }
    for (i = 0; i < 4; i++) {
        if (slotRank[i] == 1) {
            winner = i;
        }
    }
    mbCameraMovePos(&lbl_1_data_790, &lbl_1_data_79C, NULL, 2500.0f, -1.0f, 30);
    mbCameraMoveWait();
    fn_1_12A14(0);
    mbWinCreate(2, 0x310016, winMode);
    mbWinTopWait();
    mbStatusDispSetAll(FALSE);
    while (!mbStatusOffCheckAll()) {
        HuPrcVSleep();
    }
    mbMusPauseFadeOut(0, TRUE, 1000);
    mbCameraMovePos(&lbl_1_data_7C0, NULL, NULL, 2500.0f, -1.0f, 120);
    HuPrcSleep(60);
    seNo = mbAudFXPlay(31);
    for (i = 0; i < 4; i++) {
        motTime[i] = 580.0f;
        motTime[i] *= lbl_1_data_770[slotRank[i] - 1];
        motSpeed[i] = 2.0f;
        doneF = FALSE;
        mbObjMotionStartEndSet(lbl_1_bss_4D4.unk78[i], 0, motTime[i]);
        mbObjMotionSpeedSet(lbl_1_bss_4D4.unk78[i], motSpeed[i]);
        if (slotRank[i] == 1 || slotRank[i] == 2) {
            omVibrate(slotPlayer[i], 160.0f + 0.5f * motTime[i], 4, 4);
        } else {
            omVibrate(slotPlayer[i], 0.5f * motTime[i], 4, 4);
        }
    }
    while (!doneF) {
        for (i = 0; i < 4; i++) {
            if (mbObjMotionTimeGet(lbl_1_bss_4D4.unk78[i]) >= motTime[i]) {
                mbObjMotionSpeedSet(lbl_1_bss_4D4.unk78[i], 0.0f);
                mbObjMotionTimeSet(lbl_1_bss_4D4.unk78[i], motTime[i] - 1.0f);
                if (slotRank[i] == 1) {
                    doneF = TRUE;
                }
                motSpeed[i] = 0.0f;
            }
        }
        HuPrcVSleep();
    }
    HuPrcSleep(160);
    for (i = 0; i < 4; i++) {
        if (slotRank[i] == 1) {
            motTime[i] = mbObjMotionMaxTimeGet(lbl_1_bss_4D4.unk78[i]);
            motSpeed[i] = 3.0f;
            mbObjMotionStartEndSet(lbl_1_bss_4D4.unk78[i], 580, motTime[i]);
            mbObjMotionSpeedSet(lbl_1_bss_4D4.unk78[i], motSpeed[i]);
            omVibrate(slotPlayer[winner], 20, 7, 3);
        }
    }
    while (mbObjMotionTimeGet(lbl_1_bss_4D4.unk78[winner]) < 600.0f) {
        HuPrcVSleep();
    }
    mbAudFXPlay(32);
    if (GwSystem.curTime == 0) {
        fn_1_B148(slotPlayer[winner], total, lbl_1_data_7D8[winner]);
    } else {
        fn_1_B770(slotPlayer[winner], total, lbl_1_data_7D8[winner]);
    }
    mbMusPauseFadeOut(0, FALSE, 1000);
    mbStatusDispSetAll(TRUE);
    while (!mbStatusOffCheckAll()) {
        HuPrcVSleep();
    }
    fn_1_12A14(0);
    mbWinCreate(2, 0x310017, winMode);
    mbWinTopInsertMesSet(mbPlayerNameMesGet(slotPlayer[winner]), 0);
    mbWinTopWait();
    for (i = 0; i < 4; i++) {
        if (winner == i) {
            mbPlayerWinLoseVoicePlay(slotPlayer[i], 12, 0x243);
            mbPlayerMotionShiftSet(slotPlayer[i], 12, 0.0f, 8.0f, 0);
        } else {
            mbPlayerMotionShiftSet(slotPlayer[i], 13, 0.0f, 8.0f, 0);
        }
    }
    while (!mbPlayerMotionEndCheck(slotPlayer[winner])) {
        HuPrcVSleep();
    }
    HuPrcSleep(10);
    for (i = 0; i < 4; i++) {
        mbPlayerMotionShiftSet(slotPlayer[i], 1, 0.0f, 8.0f, 0x40000001);
    }
    HuPrcSleep(60);
    mbObjMotionShiftSet(lbl_1_bss_4D4.unkA0, 4, 0.0f, 8.0f, 0x40000001);
    fn_1_12A14(0);
    mbWinCreate(2, 0x310019, winMode);
    mbWinTopWait();
    HuPrcSleep(30);
    mbWipeFadeOut();
    mbObjPosSetV(lbl_1_bss_4D4.unkA0, &lbl_1_data_7A8[0]);
    mbObjMotionShiftSet(lbl_1_bss_4D4.unkA0, 1, 0.0f, 8.0f, 0x40000001);
    for (i = 3; i > -1; i--) {
        mbMasuPosGet(masuSave[i], &pos2D);
        mbPlayerPosSetV(i, &pos2D);
        GwPlayer[i].masuId = masuSave[i];
        mbev_PlayerColMasu(i, masuSave[i], TRUE);
        mbPlayerMotionShiftSet(i, 1, 0.0f, 8.0f, 0x40000001);
    }
    maxTime = mbObjMotionMaxTimeGet(lbl_1_bss_4D4.unk78[0]);
    for (i = 0; i < 4; i++) {
        mbObjMotionStartEndSet(lbl_1_bss_4D4.unk78[i], 0, maxTime);
        mbObjMotionTimeSet(lbl_1_bss_4D4.unk78[i], 0.0f);
        mbObjMotionSpeedSet(lbl_1_bss_4D4.unk78[i], 0.0f);
    }
    mbev_PlayerColMasu(playerNo, masuId, TRUE);
    mbCameraFocusPlayerSet(playerNo);
    mbCameraPlayerViewSetFast(playerNo, 2);
    espKill(espId);
    mbWipeFadeIn();
end:
    mbObjDispSet(lbl_1_bss_4D4.unkA0, FALSE);
    for (i = 0; i < 4; i++) {
        mbPlayerColSnapPlayerSet(i, TRUE);
    }
}

void fn_1_B148(int playerNo, int coinNum, HuVecF pos)
{
    int i;
    int count;
    ANIMDATA *anim;
    HuVecF playerPos;
    HuVecF partPos;
    HuVecF effPos;
    int coinId[40];
    int delay[40];
    int unused[40];
    int effId[40];
    int doneF[40];
    HuVecF coinPos[40];
    HuVecF vel[40];

    mbPlayerPosGet(playerNo, &playerPos);
    anim = HuSprAnimRead(HuDataReadNum(DATANUM(DATA_effect, 1), HU_MEMNUM_OVL));
    for (i = 0; i < 40; i++) {
        coinId[i] = -1;
        coinPos[i].x = coinPos[i].y = coinPos[i].z = 0.0f;
        delay[i] = 0;
        doneF[i] = FALSE;
        unused[i] = 0;
        effId[i] = -1;
    }
    for (i = 0; i < coinNum; i++) {
        coinId[i] = mbCoinCreate();
        coinPos[i] = pos;
        delay[i] = i * 4;
        vel[i].x = 100.0f * mbCosDeg(mbRandMod(180)) / 45.0f;
        vel[i].y = 0.15f * (50.0f + 100.0f * mbSinDeg(mbRandMod(90)));
        vel[i].z = (150.0f + 100.0f * mbSinDeg(mbRandMod(90))) / 45.0f;
        mbCoinObjDispSet(coinId[i], FALSE);
    }
    count = 0;
    while (i != 0) {
        for (i = 0; i < coinNum; i++) {
            if (count >= coinNum) {
                break;
            }
            if (--delay[i] <= 0 && !doneF[i]) {
                if (delay[i] == 0) {
                    effId[i] = mbParticleCreate(anim, 32);
                    mbParticleHookSet(effId[i], fn_1_104FC);
                    Hu3DModelLayerSet(effId[i], 5);
                    partPos = coinPos[i];
                    partPos.x += 100.0f * (0.5f * mbCosDeg(mbRandMod(180)));
                    partPos.y += 100.0f * (0.5f * mbCosDeg(mbRandMod(180)));
                    Hu3DModelPosSetV(effId[i], &partPos);
                }
                mbCoinObjDispSet(coinId[i], TRUE);
                coinPos[i].x += vel[i].x;
                coinPos[i].z += vel[i].z;
                vel[i].y += -1.6333334f;
                coinPos[i].y += vel[i].y;
                if (coinPos[i].y <= 150.0f + playerPos.y) {
                    effPos = playerPos;
                    effPos.y += 150.0f;
                    mbCoinEffCreate(&effPos);
                    mbCoinObjDispSet(coinId[i], FALSE);
                    doneF[i] = TRUE;
                    count++;
                    mbAudFXPlay(7);
                }
                mbCoinObjPosSetV(coinId[i], &coinPos[i]);
            }
        }
        HuPrcVSleep();
    }
    HuPrcSleep(30);
    mbCoinAddDispExec(playerNo, count, TRUE, TRUE);
    for (i = 0; i < coinNum; i++) {
        mbCoinObjNumDec(coinId[i]);
        if (effId[i] != -1) {
            mbParticleKill(effId[i]);
        }
    }
    HuDataDirClose(DATA_effect);
}

void fn_1_B770(int playerNo, int starNum, HuVecF pos)
{
    int i;
    int count;
    int dispId;
    ANIMDATA *anim;
    HuVecF playerPos;
    HuVecF partPos;
    int starId[40];
    int delay[40];
    int unused[40];
    int effId[40];
    int doneF[40];
    HuVecF starPos[40];
    HuVecF vel[40];

    count = 0;
    mbPlayerPosGet(playerNo, &playerPos);
    anim = HuSprAnimRead(HuDataReadNum(DATANUM(DATA_effect, 1), HU_MEMNUM_OVL));
    for (i = 0; i < 40; i++) {
        starId[i] = -1;
        starPos[i].x = starPos[i].y = starPos[i].z = 0.0f;
        delay[i] = 0;
        doneF[i] = FALSE;
        unused[i] = 0;
        effId[i] = -1;
    }
    for (i = 0; i < starNum; i++) {
        starId[i] = mbStarObjCreate();
        starPos[i] = pos;
        delay[i] = i * 10;
        vel[i].x = 100.0f * mbCosDeg(mbRandMod(180)) / 45.0f;
        vel[i].y = 0.15f * (50.0f + 100.0f * mbSinDeg(mbRandMod(90)));
        vel[i].z = (150.0f + 100.0f * mbSinDeg(mbRandMod(90))) / 45.0f;
        mbStarObjDispSet(starId[i], FALSE);
        mbStarObjDispFlagSet(starId[i], FALSE);
    }
    while (i != 0) {
        for (i = 0; i < starNum; i++) {
            if (count >= starNum) {
                break;
            }
            if (--delay[i] <= 0 && !doneF[i]) {
                if (delay[i] == 0) {
                    effId[i] = mbParticleCreate(anim, 160);
                    mbParticleHookSet(effId[i], fn_1_104FC);
                    Hu3DModelLayerSet(effId[i], 5);
                    partPos = starPos[i];
                    partPos.x += 100.0f * (0.5f * mbCosDeg(mbRandMod(180)));
                    partPos.y += 100.0f * (0.5f * mbCosDeg(mbRandMod(180)));
                    Hu3DModelPosSetV(effId[i], &partPos);
                }
                mbStarObjDispSet(starId[i], TRUE);
                starPos[i].x += vel[i].x;
                starPos[i].z += vel[i].z;
                vel[i].y += -1.6333334f;
                starPos[i].y += vel[i].y;
                if (starPos[i].y <= 150.0f + playerPos.y) {
                    mbStarObjDispSet(starId[i], FALSE);
                    doneF[i] = TRUE;
                    count++;
                    mbPlayerStarAdd(playerNo, 1);
                }
                mbStarObjPosSetV(starId[i], &starPos[i]);
            }
        }
        HuPrcVSleep();
    }
    HuPrcSleep(30);
    omVibrate(playerNo, 20, 7, 3);
    dispId = mbStarDispPlayerCreate(playerNo, starNum);
    while (!mbStarDispCheck(dispId)) {
        HuPrcVSleep();
    }
    for (i = 0; i < starNum; i++) {
        mbStarObjKill(starId[i]);
        if (effId[i] != -1) {
            mbParticleKill(effId[i]);
        }
    }
    HuDataDirClose(DATA_effect);
}

float lbl_1_data_808[3] = { -50.0f, 0.0f, 200.0f };

void fn_1_BD88(int playerNo, s16 masuId)
{
    int masuTbl[2] = { 42, 44 };
    float unused = 0.0f;
    int i;
    int sel;
    int effId;
    int loopF;
    int modelId;
    int motA;
    int motB;
    int motC;
    int seNo;
    int motD;
    int alpha;
    ANIMDATA *anim2;
    ANIMDATA *anim;
    int effIds[3];
    HuVecF rot;
    HuVecF rotOld;
    HuVecF dstPos;
    HuVecF sePos;
    Mtx mtx;

    if (mbRandMod(10) < 4) {
        sel = 0;
    } else {
        sel = 1;
    }
    motA = mbPlayerMotionCreate(playerNo, 0x930022);
    motB = mbPlayerMotionCreate(playerNo, 0x930011);
    motC = mbPlayerMotionCreate(playerNo, 0x930010);
    motD = mbPlayerMotionCreate(playerNo, 0x930017);
    mbPlayerRotateStart(playerNo, 0, 15);
    while (!mbPlayerRotateCheck(playerNo)) {
        HuPrcVSleep();
    }
    mbPlayerMotionShiftSet(playerNo, 1, 0.0f, 32.0f, 0x40000001);
    HuPrcSleep(10);
    modelId = mbObjModelIDGet(lbl_1_bss_4D4.unk90);
    mbObjDispSet(lbl_1_bss_4D4.unk90, TRUE);
    mbObjAlphaSet(lbl_1_bss_4D4.unk90, 255);
    mbObjMotionSpeedSet(lbl_1_bss_4D4.unk90, 1.0f);
    mbObjMotionTimeSet(lbl_1_bss_4D4.unk90, 0.0f);
    anim = HuSprAnimRead(HuDataReadNum(DATANUM(DATA_effect, 1), HU_MEMNUM_OVL));
    effId = mbParticleCreate(anim, 256);
    mbParticleHookSet(effId, fn_1_FCB4);
    Hu3DModelLayerSet(effId, 5);
    lbl_1_bss_C = 1;
    mbObjMotionSpeedSet(lbl_1_bss_4D4.unk8C, 1.0f);
    mbObjMotionTimeSet(lbl_1_bss_4D4.unk8C, 0.0f);
    loopF = TRUE;
    mbPlayerMotionShiftSet(playerNo, motD, 0.0f, 4.0f, 0x40000001);
    seNo = mbAudFXPlay(0x5CB);
    while (loopF) {
        Hu3DModelObjMtxGet(modelId, "fook", mtx);
        Hu3DMtxRotGet(mtx, &rot);
        sePos.x = mtx[0][3];
        sePos.y = mtx[1][3];
        sePos.z = mtx[2][3];
        mbAudFXPosPanning(seNo, &sePos);
        if (mbObjMotionTimeGet(lbl_1_bss_4D4.unk90) == 148.0f) {
            mbPlayerMotionShiftSet(playerNo, 9, 0.0f, 4.0f, 0);
        }
        if (mbObjMotionTimeGet(lbl_1_bss_4D4.unk90) >= 166.0f) {
            mbPlayerMotionShiftSet(playerNo, motA, 0.0f, 4.0f, 0x40000001);
            mbPlayerRotGet(playerNo, &rotOld);
            mbPlayerPosSet(playerNo, mtx[0][3], mtx[1][3], mtx[2][3]);
            mbPlayerRotSetV(playerNo, &rot);
        }
        if (sel == 0 && mbObjMotionTimeGet(lbl_1_bss_4D4.unk90) >= 370.0f) {
            lbl_1_bss_C = 0;
            mbMasuPosGet(masuTbl[sel], &dstPos);
            loopF = FALSE;
            mbev_PlayerColReserve(playerNo, masuTbl[sel], FALSE);
            mbPlayerMoveMain(playerNo, NULL, &dstPos, motB, 1.0f, 0, 30, NULL, TRUE);
        } else if (sel == 1 && mbObjMotionTimeGet(lbl_1_bss_4D4.unk90) >= 340.0f) {
            lbl_1_bss_C = 0;
            mbMasuPosGet(masuTbl[sel], &dstPos);
            loopF = FALSE;
            mbev_PlayerColReserve(playerNo, masuTbl[sel], FALSE);
            mbPlayerMoveMain(playerNo, NULL, &dstPos, motC, 1.0f, 0, 30, NULL, TRUE);
        }
        HuPrcVSleep();
    }
    mbAudFXStop(seNo);
    HuPrcSleep(10);
    mbParticleKill(effId);
    effId = -1;
    Hu3DModelObjMtxGet(modelId, "fook", mtx);
    anim2 = HuSprAnimRead(HuDataReadNum(DATANUM(DATA_effect, 3), HU_MEMNUM_OVL));
    for (i = 0; i < 3; i++) {
        effIds[i] = mbParticleCreate(anim2, 128);
        mbParticleHookSet(effIds[i], fn_1_F704);
        Hu3DModelLayerSet(effIds[i], 5);
        Hu3DModelPosSet(effIds[i], mtx[0][3] + lbl_1_data_808[i], mtx[1][3], mtx[2][3]);
    }
    for (i = 0; i < 25.0f; i++) {
        alpha = 255.0f - (255.0f * i) / 25.0f;
        mbObjAlphaSet(lbl_1_bss_4D4.unk90, (s16)alpha);
        HuPrcVSleep();
    }
    mbPlayerMotionShiftSet(playerNo, 1, 0.0f, 32.0f, 0x40000001);
    GwPlayer[playerNo].masuId = masuTbl[sel];
    mbPlayerRotateStart(playerNo, 0, 15);
    while (!mbPlayerRotateCheck(playerNo)) {
        HuPrcVSleep();
    }
    mbPlayerRotSet(playerNo, 0.0f, 0.0f, 0.0f);
    mbPlayerMotionKill(playerNo, motA);
    mbPlayerMotionKill(playerNo, motB);
    mbPlayerMotionKill(playerNo, motC);
    mbObjMotionSpeedSet(lbl_1_bss_4D4.unk8C, 0.0f);
    mbObjMotionTimeSet(lbl_1_bss_4D4.unk8C, 0.0f);
    mbObjMotionSpeedSet(lbl_1_bss_4D4.unk90, 0.0f);
    mbObjMotionTimeSet(lbl_1_bss_4D4.unk90, 0.0f);
    for (i = 0; i < 3; i++) {
        mbParticleKill(effIds[i]);
    }
    HuDataDirClose(DATA_effect);
}
/* @@PART5@@ */
HuVecF lbl_1_data_81C[3] = {
    { 2740.0f, 920.0f, -1040.0f },
    { 3005.0f, 920.0f, -425.0f },
    { 0.0f, 100.0f, 3450.0f }
};
float lbl_1_data_840[2] = { 0.0f, 119.0f };
int lbl_1_data_848[2] = { 117, 240 };

void fn_1_C59C(int playerNo, s16 masuId)
{
    s16 parId[4] = { -1, -1, -1, -1 };
    int num = 0;
    s16 nextMasuId;
    int otherNum = 0;
    int playerTbl[4] = { -1, -1, -1, -1 };
    int otherTbl[4] = { -1, -1, -1, -1 };
    int motA[4] = { -1, -1, -1, -1 };
    int motB[4] = { -1, -1, -1, -1 };
    float zoom;
    int maxTime;
    ANIMDATA *anim;
    int i;
    s16 cornerNo;
    u32 mAttr;
    int type;
    int effF;
    HuVecF playerPos;
    HuVecF pos;
    HuVecF cornerPos;
    HuVecF effPos;

    zoom = mbCameraZoomGet();
    nextMasuId = mbMasuFind_MAttrIdGet(-1, 0x40);
    mbMasuPosGet(nextMasuId, &pos);
    anim = HuSprAnimRead(HuDataReadNum(DATANUM(DATA_effect, 2), HU_MEMNUM_OVL));
    maxTime = mbObjMotionMaxTimeGet(lbl_1_bss_4D4.unk94);
    mbObjDispSet(lbl_1_bss_4D4.unk9C, FALSE);
    mbObjDispSet(lbl_1_bss_4D4.unk98, TRUE);
    mbObjMotionStartEndSet(lbl_1_bss_4D4.unk98, 0, 138);
    mbObjMotionTimeSet(lbl_1_bss_4D4.unk98, 0.0f);
    mbObjMotionSpeedSet(lbl_1_bss_4D4.unk98, 0.0f);
    for(i = 0; i < 4; i++) {
        if(masuId == GwPlayer[i].masuId) {
            playerTbl[num] = i;
            motA[num] = mbPlayerMotionCreate(playerTbl[num], DATANUM(DATA_mariomot, 0x22));
            motB[num] = mbPlayerMotionCreate(playerTbl[num], DATANUM(DATA_mariomot, 0x12));
            mbPlayerColSnapPlayerSet(i, FALSE);
            num++;
        }
        if(nextMasuId == GwPlayer[i].masuId) {
            otherTbl[otherNum] = i;
            mbPlayerColSnapPlayerSet(i, FALSE);
            otherNum++;
        }
    }
    if(otherNum != 0) {
        for(i = otherNum - 1; i > -1; i--) {
            cornerNo = mbPlayerMasuCornerGet(otherTbl[i]);
            if(cornerNo != 0) {
                cornerNo = num - 1 + cornerNo;
                mbMasuCornerRotPosGet(nextMasuId, cornerNo, &cornerPos);
                mbPlayerPosSetV(otherTbl[i], &cornerPos);
                mbPlayerMasuCornerSet(otherTbl[i], cornerNo);
            }
        }
    }
    HuPrcSleep(30);
    mAttr = mbMasuMAttrGet(masuId);
    if(mAttr & 0x8) {
        type = 0;
    } else if(mAttr & 0x20) {
        type = 1;
    }
    mbObjMotionTimeSet(lbl_1_bss_4D4.unk94, lbl_1_data_840[type]);
    mbObjMotionSpeedSet(lbl_1_bss_4D4.unk94, 1.0f);
    mbObjMotionStartEndSet(lbl_1_bss_4D4.unk94, lbl_1_data_840[type], 10.0f + lbl_1_data_840[type]);
    for(i = 0; i < num; i++) {
        mbPlayerRotYSet(playerTbl[i], 100.0f);
        mbPlayerMotionShiftSet(playerTbl[i], 9, 0.0f, 4.0f, 0);
    }
    mbAudFXPlay(0x5C1);
    while(!mbObjMotionEndCheck(lbl_1_bss_4D4.unk94)) {
        HuPrcVSleep();
    }
    while(!mbPlayerMotionEndCheck(playerNo)) {
        HuPrcVSleep();
    }
    mbObjMotionSpeedSet(lbl_1_bss_4D4.unk94, 0.0f);
    HuPrcVSleep();
    for(i = 0; i < num; i++) {
        mbPlayerMoveMain(playerTbl[i], NULL, &lbl_1_data_81C[type], motA[i], 1.0f, 0x40000001, 18, NULL, FALSE);
    }
    HuPrcSleep(10);
    mbObjMotionSpeedSet(lbl_1_bss_4D4.unk94, 1.0f);
    mbObjMotionStartEndSet(lbl_1_bss_4D4.unk94, 10.0f + lbl_1_data_840[type], lbl_1_data_848[type]);
    if(type == 0) {
        HuPrcSleep(10);
    }
    HuPrcSleep(20);
    mbAudFXPlay(0x5C2);
    mbAudFXPlay(0x5CF);
    omVibrate(playerNo, 20, 7, 3);
    HuPrcSleep(10);
    mbAudFXPlay(0x5D0);
    while(!mbObjMotionEndCheck(lbl_1_bss_4D4.unk94)) {
        HuPrcVSleep();
    }
    mbPlayerPosGet(playerNo, &playerPos);
    mbCameraMovePos(&playerPos, NULL, NULL, 5500.0f, -1.0f, 30);
    mbCameraMoveWait();
    mbCameraFocusPlayerSet(-1);
    mbCameraMoveMasu(nextMasuId, NULL, NULL, -1.0f, -1.0f, 120);
    mbCameraMoveWait();
    mbCameraMovePos(&lbl_1_data_81C[2], NULL, NULL, zoom, -1.0f, 30);
    mbCameraMoveWait();
    HuPrcSleep(20);
    omVibrate(playerNo, 20, 7, 3);
    mbAudFXPlay(0x5CF);
    mbObjMotionSpeedSet(lbl_1_bss_4D4.unk98, 1.0f);
    mbObjMotionTimeSet(lbl_1_bss_4D4.unk98, 0.0f);
    mbObjMotionStartEndSet(lbl_1_bss_4D4.unk98, 0, 90);
    while(mbObjMotionTimeGet(lbl_1_bss_4D4.unk98) < 80.0f) {
        if(70.0f == mbObjMotionTimeGet(lbl_1_bss_4D4.unk98)) {
            mbAudFXPlay(0x5C1);
        }
        HuPrcVSleep();
    }
    for(i = 0; i < num; i++) {
        mbPlayerPosSetV(playerTbl[i], &lbl_1_data_81C[2]);
    }
    HuPrcVSleep();
    for(i = 0; i < num; i++) {
        if(otherNum == 0) {
            mbPlayerMoveMain(playerTbl[i], &lbl_1_data_81C[2], &pos, motB[i], 1.0f, 0, 60, NULL, FALSE);
        } else {
            cornerNo = mbPlayerMasuCornerGet(playerTbl[i]);
            mbMasuCornerRotPosGet(nextMasuId, cornerNo, &cornerPos);
            mbPlayerMoveMain(playerTbl[i], &lbl_1_data_81C[2], &cornerPos, motB[i], 1.0f, 0, 60, NULL, FALSE);
        }
    }
    effF = FALSE;
    while(!mbPlayerMotionEndCheck(playerNo)) {
        if(!effF) {
            for(i = 0; i < num; i++) {
                if(mbPlayerMotionTimeGet(playerTbl[i]) >= 40.0f) {
                    mbPlayerPosGet(playerTbl[i], &effPos);
                    parId[i] = mbParticleCreate(anim, 32);
                    mbParticleHookSet(parId[i], fn_1_F704);
                    Hu3DModelLayerSet(parId[i], 5);
                    Hu3DModelPosSetV(parId[i], &effPos);
                    effF = TRUE;
                }
            }
        }
        HuPrcVSleep();
    }
    mbObjMotionStartEndSet(lbl_1_bss_4D4.unk98, 90, mbObjMotionMaxTimeGet(lbl_1_bss_4D4.unk98));
    mbAudFXDelaySet(17);
    mbAudFXPlay(0x5C0);
    HuPrcSleep(18);
    mbAudFXPlay(0x5D0);
    HuPrcSleep(40);
    for(i = 0; i < num; i++) {
        mbPlayerMotionSpeedSet(playerTbl[i], 0.1f);
        mbPlayerMotionShiftSet(playerTbl[i], 1, 0.0f, 32.0f, 0x40000001);
        mbPlayerRotYSet(playerTbl[i], 0.0f);
        GwPlayer[playerTbl[i]].masuId = nextMasuId;
    }
    HuPrcSleep(50);
    for(i = 0; i < num; i++) {
        mbPlayerMotionKill(playerTbl[i], motA[i]);
        mbPlayerMotionKill(playerTbl[i], motB[i]);
        mbPlayerMotionSpeedSet(playerTbl[i], 1.0f);
        mbParticleKill(parId[i]);
    }
    for(i = 0; i < 4; i++) {
        mbPlayerColSnapPlayerSet(i, TRUE);
    }
    mbObjMotionStartEndSet(lbl_1_bss_4D4.unk94, 0, maxTime);
    mbObjMotionTimeSet(lbl_1_bss_4D4.unk94, 0.0f);
    mbObjMotionSpeedSet(lbl_1_bss_4D4.unk94, 0.0f);
    HuDataDirClose(DATA_effect);
}

HSF_OBJECT *fn_1_D198(HU3D_MODEL *modelP, char *name, HSF_OBJECT *obj);

HSF_OBJECT *fn_1_D150(HU3D_MODEL *modelP, char *name)
{
    HSF_DATA *hsf = modelP->hsf;
    return fn_1_D198(modelP, name, hsf->root);
}

HSF_OBJECT *fn_1_D198(HU3D_MODEL *modelP, char *name, HSF_OBJECT *obj)
{
    int i;
    HSF_OBJECT *meshObj;
    HSF_OBJECT *replicaObj;
    HSF_OBJECT *ret;

    switch(obj->type) {
        case HSF_OBJ_NULL1:
        case HSF_OBJ_MESH:
        case HSF_OBJ_ROOT:
        case HSF_OBJ_JOINT:
        case HSF_OBJ_NULL2:
        case HSF_OBJ_NULL3:
        case HSF_OBJ_MAP:
        {
            meshObj = obj;
            if(!strcmp(name, meshObj->name)) {
                return meshObj;
            }
            for(i = 0; i < meshObj->mesh.childNum; i++) {
                ret = fn_1_D198(modelP, name, meshObj->mesh.child[i]);
                if(ret) {
                    return ret;
                }
            }
        }
            break;

        case HSF_OBJ_REPLICA:
        {
            replicaObj = obj;
            if(!strcmp(name, replicaObj->name)) {
                return replicaObj;
            }
            for(i = 0; i < replicaObj->mesh.childNum; i++) {
                ret = fn_1_D198(modelP, name, replicaObj->mesh.child[i]);
                if(ret) {
                    return ret;
                }
            }
        }
            break;
    }
    return NULL;
}

void fn_1_D9E0(int objA, int objB, float rotY, float rotOfs, HuVecF from, HuVecF to, int mode)
{
    int i;
    float t;
    float step;
    HuVecF pos;

    mbObjMotionShiftSet(lbl_1_bss_4D4.unkA0, 3, 0.0f, 8.0f, 0x40000001);
    if(mode == 0) {
        mbAudFXPlay(0x5BF);
        for(i = 0; i < 75.0f; i++) {
            if(mbObjMotionTimeGet(objA) >= 60.0f) {
                mbObjMotionSpeedSet(objA, 0.0f);
            }
            t = i / 75.0f;
            pos.x = from.x + t * (to.x - from.x);
            pos.y = from.y + t * (to.y - from.y);
            pos.z = from.z + t * (to.z - from.z);
            mbObjPosSetV(objB, &pos);
            mbObjRotSet(objB, 0.0f, rotY, 0.0f);
            HuPrcVSleep();
        }
        mbAudFXDelaySet(4);
        mbAudFXPlay(0x5C0);
    } else {
        mbAudFXPlay(0x5BF);
        step = rotOfs / 15.000001f;
        for(i = 0; i < 15.000001f; i++) {
            rotY -= step;
            mbObjRotSet(objB, 0.0f, rotY, 0.0f);
            HuPrcVSleep();
        }
        mbObjMotionShiftSet(lbl_1_bss_4D4.unkA0, 1, 0.0f, 8.0f, 0x40000001);
        HuPrcSleep(30);
        mbObjMotionTimeSet(objA, 90.0f);
        mbObjMotionSpeedSet(objA, 0.0f);
        mbObjMotionShiftSet(lbl_1_bss_4D4.unkA0, 3, 0.0f, 8.0f, 0x40000001);
        for(i = 0; i < 75.0f; i++) {
            if(25.0f == i) {
                mbAudFXDelaySet(20);
                mbAudFXPlay(0x5C0);
                mbObjMotionSpeedSet(objA, 2.0f);
            }
            t = i / 75.0f;
            pos.x = from.x + t * (to.x - from.x);
            pos.y = from.y + t * (to.y - from.y);
            pos.z = from.z + t * (to.z - from.z);
            mbObjPosSetV(objB, &pos);
            HuPrcVSleep();
        }
    }
    mbObjMotionShiftSet(lbl_1_bss_4D4.unkA0, 1, 0.0f, 8.0f, 0x40000001);
}

void fn_1_DE88(int num)
{
    int digit;
    int i;

    if(num > 999) {
        num = 999;
    }
    for(i = 0; i < 3; i++) {
        Hu3DAnimKill(lbl_1_bss_4D4.unkD4[i]);
    }
    digit = num / 100;
    lbl_1_bss_4D4.unkD4[0] = Hu3DAnimCreate(lbl_1_bss_4D4.unkAC[digit], mbObjModelIDGet(lbl_1_bss_4D4.unk8), lbl_1_data_4B0[0]);
    num -= digit * 100;
    digit = num / 10;
    lbl_1_bss_4D4.unkD4[1] = Hu3DAnimCreate(lbl_1_bss_4D4.unkAC[digit], mbObjModelIDGet(lbl_1_bss_4D4.unk8), lbl_1_data_4B0[1]);
    num -= digit * 10;
    lbl_1_bss_4D4.unkD4[2] = Hu3DAnimCreate(lbl_1_bss_4D4.unkAC[num], mbObjModelIDGet(lbl_1_bss_4D4.unk8), lbl_1_data_4B0[2]);
}

void fn_1_E00C(int coinNum)
{
    int unused = 0;
    int getNum = 0;
    int createNum = 0;
    int delay = 0;
    int i;
    MBOBJID killId;
    MBOBJID objId;
    HuVecF pos;

    for(i = 0; i < 16; i++) {
        objId = mbObjCreate(mbBoardDataNumGet(DATANUM(DATA_board, 4)), NULL, TRUE);
        lbl_1_bss_10[i].unk0 = objId;
        mbObjDispSet(lbl_1_bss_10[i].unk0, FALSE);
    }
    while(TRUE) {
        if(getNum >= coinNum) {
            break;
        }
        if(--delay <= 0 && createNum < coinNum) {
            for(i = 0; i < 16; i++) {
                if(!mbObjDispGet(lbl_1_bss_10[i].unk0)) {
                    mbObjDispSet(lbl_1_bss_10[i].unk0, TRUE);
                    delay = 6;
                    mbPlayerPosGet(GwSystem.turnPlayerNo, &pos);
                    lbl_1_bss_10[i].unk4.x = (pos.x + 100.0f * (0.2f * frandf())) - 10.0f;
                    lbl_1_bss_10[i].unk4.y = 400.0f + pos.y;
                    lbl_1_bss_10[i].unk4.z = pos.z;
                    lbl_1_bss_10[i].unk2C = 0;
                    lbl_1_bss_10[i].unk1C.y = -8.0f;
                    lbl_1_bss_10[i].unk10.y = mbRandMod(360);
                    lbl_1_bss_10[i].unk34 = 1;
                    lbl_1_bss_10[i].unk28 = 0;
                    mbObjPosSetV(lbl_1_bss_10[i].unk0, &lbl_1_bss_10[i].unk4);
                    mbObjRotSetV(lbl_1_bss_10[i].unk0, &lbl_1_bss_10[i].unk10);
                    mbObjScaleSet(lbl_1_bss_10[i].unk0, 0.8f, 0.8f, 0.8f);
                    mbObjAlphaSet(lbl_1_bss_10[i].unk0, lbl_1_bss_10[i].unk28);
                    createNum++;
                    break;
                }
            }
        }
        for(i = 0; i < 16; i++) {
            if(!mbObjDispGet(lbl_1_bss_10[i].unk0)) {
                continue;
            }
            PSVECAdd(&lbl_1_bss_10[i].unk4, &lbl_1_bss_10[i].unk1C, &lbl_1_bss_10[i].unk4);
            lbl_1_bss_10[i].unk1C.y -= 0.4f;
            if(lbl_1_bss_10[i].unk1C.y <= -30.0f) {
                lbl_1_bss_10[i].unk1C.y = -30.0f;
            }
            lbl_1_bss_10[i].unk10.y += 5.0f;
            lbl_1_bss_10[i].unk28 += 20;
            if(lbl_1_bss_10[i].unk28 >= 255) {
                lbl_1_bss_10[i].unk28 = 255;
            }
            mbObjPosSetV(lbl_1_bss_10[i].unk0, &lbl_1_bss_10[i].unk4);
            mbObjRotSetV(lbl_1_bss_10[i].unk0, &lbl_1_bss_10[i].unk10);
            mbObjAlphaSet(lbl_1_bss_10[i].unk0, lbl_1_bss_10[i].unk28);
            if(lbl_1_bss_10[i].unk4.y < 100.0f + pos.y) {
                if(mbPlayerCoinGet(GwSystem.turnPlayerNo) < 999) {
                    mbPlayerCoinAdd(GwSystem.turnPlayerNo, 1);
                    mbAudFXPlay(7);
                }
                mbCoinEffCreate(&lbl_1_bss_10[i].unk4);
                mbObjDispSet(lbl_1_bss_10[i].unk0, FALSE);
                getNum++;
                lbl_1_bss_10[i].unk4.x = lbl_1_bss_10[i].unk4.y = lbl_1_bss_10[i].unk4.z = 0.0f;
                lbl_1_bss_10[i].unk10.x = lbl_1_bss_10[i].unk10.y = lbl_1_bss_10[i].unk10.z = 0.0f;
                lbl_1_bss_10[i].unk1C.x = lbl_1_bss_10[i].unk1C.y = lbl_1_bss_10[i].unk1C.z = 0.0f;
                lbl_1_bss_10[i].unk2C = 0;
                lbl_1_bss_10[i].unk30 = 0;
                lbl_1_bss_10[i].unk34 = 0;
                lbl_1_bss_10[i].unk38 = 0;
                lbl_1_bss_10[i].unk3C = 0;
                lbl_1_bss_10[i].unk40 = 0;
            }
        }
        HuPrcVSleep();
    }
    mbAudFXPlay(15);
    for(i = 0; i < 16; i++) {
        killId = lbl_1_bss_10[i].unk0;
        mbObjKill(killId);
    }
}

#define W03_RANDU16() (0.000015258789f * (frand() & 0xFFFF))
#define W03_RANDS16() (0.000030517578f * (frand() & 0xFFFF))

HuVecF lbl_1_data_850[8] = {
    { 128.0f, 128.0f, 128.0f },
    { 200.0f, 0.0f, 0.0f },
    { 0.0f, 200.0f, 0.0f },
    { 0.0f, 0.0f, 200.0f },
    { 200.0f, 200.0f, 0.0f },
    { 0.0f, 200.0f, 200.0f },
    { 200.0f, 0.0f, 200.0f },
    { 200.0f, 150.0f, 0.0f }
};

void fn_1_E7A8(HU3D_MODEL *modelP, MBPARTICLE *particleP, Mtx mtx)
{
    MBPARTICLEDATA *data;
    int i;
    int colorNo;
    float angle;
    HuVecF dir;

    if(particleP->count == 0) {
        data = particleP->data;
        for(i = 0; i < particleP->num; i++, data++) {
            colorNo = mbRandMod(6);
            data->time = 1;
            data->aliveF = 50.0f * (0.4f + W03_RANDU16());
            data->animBank = (s16)((int)(16.0f * W03_RANDU16()) & 0xF);
            angle = 360.0f * (W03_RANDS16() - 1.0f);
            dir.x = 4.0f + mbSinDeg(angle);
            dir.z = mbCosDeg(angle) - 4.0f;
            dir.y = 4.0f + mbSinDeg(360.0f * W03_RANDU16());
            PSVECScale(&dir, &data->pos, 100.0f * (0.5f * (0.5f + 0.5f * W03_RANDU16())));
            PSVECScale(&dir, &data->vel, 2.0f * (1.5f * (0.7f + 0.3f * W03_RANDU16())));
            data->rot.z = 360.0f * W03_RANDU16();
            data->color.a = 0xFF;
            data->scale = 20.0f + 10.0f * W03_RANDU16();
            data->color.r = lbl_1_data_850[colorNo].x;
            data->color.g = lbl_1_data_850[colorNo].y;
            data->color.b = lbl_1_data_850[colorNo].z;
        }
        particleP->count = 1;
    }
    data = particleP->data;
    for(i = 0; i < particleP->num; i++, data++) {
        if(data->time == 0) {
            continue;
        }
        PSVECAdd(&data->pos, &data->vel, &data->pos);
        data->vel.y -= 0.392f;
        data->aliveF--;
        if(data->aliveF <= 0) {
            data->time = 0;
            data->scale = 0.0f;
        } else {
            data->aliveF < 10;
        }
    }
}

HuVecF lbl_1_data_8B0[8] = {
    { 128.0f, 128.0f, 128.0f },
    { 200.0f, 0.0f, 0.0f },
    { 0.0f, 200.0f, 0.0f },
    { 0.0f, 0.0f, 200.0f },
    { 200.0f, 200.0f, 0.0f },
    { 0.0f, 200.0f, 200.0f },
    { 200.0f, 0.0f, 200.0f },
    { 200.0f, 150.0f, 0.0f }
};

void fn_1_ECC8(HU3D_MODEL *modelP, MBPARTICLE *particleP, Mtx mtx)
{
    MBPARTICLEDATA *data;
    int i;
    int colorNo;
    float angle;
    HuVecF dir;

    if(particleP->count == 0) {
        data = particleP->data;
        for(i = 0; i < particleP->num; i++, data++) {
            colorNo = mbRandMod(6);
            data->time = 1;
            data->aliveF = 50.0f * (0.4f + W03_RANDU16());
            data->animBank = (s16)((int)(16.0f * W03_RANDU16()) & 0xF);
            angle = 360.0f * (W03_RANDS16() - 1.0f);
            dir.x = mbSinDeg(angle) - 4.0f;
            dir.z = 4.0f + mbCosDeg(angle);
            dir.y = 4.0f + mbSinDeg(360.0f * W03_RANDU16());
            PSVECScale(&dir, &data->pos, 100.0f * (0.5f * (0.5f + 0.5f * W03_RANDU16())));
            PSVECScale(&dir, &data->vel, 2.0f * (1.5f * (0.7f + 0.3f * W03_RANDU16())));
            data->rot.z = 360.0f * W03_RANDU16();
            data->color.a = 0xFF;
            data->scale = 20.0f + 10.0f * W03_RANDU16();
            data->color.r = lbl_1_data_8B0[colorNo].x;
            data->color.g = lbl_1_data_8B0[colorNo].y;
            data->color.b = lbl_1_data_8B0[colorNo].z;
        }
        particleP->count = 1;
    }
    data = particleP->data;
    for(i = 0; i < particleP->num; i++, data++) {
        if(data->time == 0) {
            continue;
        }
        PSVECAdd(&data->pos, &data->vel, &data->pos);
        data->vel.y -= 0.392f;
        data->aliveF--;
        if(data->aliveF <= 0) {
            data->time = 0;
            data->scale = 0.0f;
        } else {
            data->aliveF < 10;
        }
    }
}

HuVecF lbl_1_data_910[12] = {
    { 128.0f, 128.0f, 128.0f },
    { 200.0f, 0.0f, 0.0f },
    { 0.0f, 200.0f, 0.0f },
    { 0.0f, 0.0f, 200.0f },
    { 200.0f, 200.0f, 0.0f },
    { 0.0f, 200.0f, 200.0f },
    { 200.0f, 0.0f, 200.0f },
    { 200.0f, 150.0f, 0.0f },
    { 192.0f, 64.0f, 64.0f },
    { 0.0f, 131.0f, 131.0f },
    { 64.0f, 64.0f, 192.0f },
    { 131.0f, 131.0f, 0.0f }
};

void fn_1_F1E8(HU3D_MODEL *modelP, MBPARTICLE *particleP, Mtx mtx)
{
    MBPARTICLEDATA *data;
    int i;
    int colorNo;
    float angle;
    float angle2;
    HuVecF dir;

    if(particleP->count == 0) {
        data = particleP->data;
        for(i = 0; i < particleP->num; i++, data++) {
            colorNo = mbRandMod(6);
            data->time = 1;
            data->aliveF = 50.0f * (0.4f + W03_RANDU16());
            data->animBank = (s16)((int)(16.0f * W03_RANDU16()) & 0xF);
            angle = 360.0f * (W03_RANDS16() - 1.0f);
            angle2 = 180.0f * (W03_RANDS16() - 1.0f);
            dir.x = mbCosDeg(angle) - mbCosDeg(angle2);
            dir.z = 0.0f;
            dir.y = 3.0f + (mbSinDeg(angle) - mbSinDeg(angle2));
            PSVECScale(&dir, &data->pos, 100.0f * (0.5f * (0.5f + 0.5f * W03_RANDU16())));
            PSVECScale(&dir, &data->vel, 2.0f * (1.5f * (0.7f + 0.3f * W03_RANDU16())));
            data->rot.z = 90.0f;
            data->color.a = 0xFF;
            data->scale = 5.0f + 10.0f * W03_RANDU16();
            data->color.r = lbl_1_data_910[colorNo].x;
            data->color.g = lbl_1_data_910[colorNo].y;
            data->color.b = lbl_1_data_910[colorNo].z;
        }
        particleP->count = 1;
    }
    data = particleP->data;
    for(i = 0; i < particleP->num; i++, data++) {
        if(data->time == 0) {
            continue;
        }
        PSVECAdd(&data->pos, &data->vel, &data->pos);
        data->vel.y -= 0.588f;
        data->aliveF--;
        if(data->aliveF <= 0) {
            data->time = 0;
            data->scale = 0.0f;
        } else {
            data->aliveF < 10;
        }
    }
}
/* @@PART6@@ */
void fn_1_F704(HU3D_MODEL *modelP, MBPARTICLE *particleP, Mtx mtx)
{
    HuVecF dir;
    MBPARTICLEDATA *data;
    int i;
    float angle;
    float speed;

    if (particleP->count == 0) {
        data = particleP->data;
        for (i = 0; i < particleP->num; i++, data++) {
            data->time = 1;
            data->aliveF = 50.0f * (0.4f + 0.3f * (0.000015258789f * (frand() & 0xFFFF)));
            angle = 360.0f * ((0.000030517578f * (frand() & 0xFFFF)) - 1.0f);
            dir.x = mbSinDeg(angle);
            dir.z = mbCosDeg(angle);
            dir.y = 1.0f + mbSinDeg(360.0f * (0.000015258789f * (frand() & 0xFFFF)));
            if (dir.y > 1.0f) {
                dir.y -= 2.0f;
            }
            speed = 0.5f + 0.5f * dir.y;
            speed *= 0.7f;
            PSVECScale(&dir, &data->pos, 100.0f * (0.5f * (0.5f + 0.5f * (0.000015258789f * (frand() & 0xFFFF)))));
            PSVECScale(&dir, &data->vel, 2.0f * (1.5f * (0.7f + 0.3f * (0.000015258789f * (frand() & 0xFFFF)))));
            data->rot.z = 360.0f * (0.000015258789f * (frand() & 0xFFFF));
            data->scale = 60.0f + 60.0f * (0.000015258789f * (frand() & 0xFFFF));
            data->color.a = 20.0f + 80.0f * (0.000015258789f * (frand() & 0xFFFF));
            angle = 0.7f * speed + 0.3f * (0.000015258789f * (frand() & 0xFFFF));
            data->color.r = 255;
            data->color.g = 255;
            data->color.b = 255;
        }
        particleP->count = 1;
    }
    data = particleP->data;
    for (i = 0; i < particleP->num; i++, data++) {
        if (data->time == 0) {
            continue;
        }
        PSVECAdd(&data->pos, &data->vel, &data->pos);
        data->vel.y += 0.392f;
        data->aliveF--;
        if (data->aliveF <= 0) {
            data->time = 0;
            data->scale = 0.0f;
            data->color.a = 0;
        } else if (data->aliveF < 10 && data->color.a >= 10) {
            data->color.a -= 10;
        }
        if (data->color.a >= 10) {
            data->color.a -= 2;
        }
        data->scale += 4.0f;
    }
}

void fn_1_FCB4(HU3D_MODEL *modelP, MBPARTICLE *particleP, Mtx mtx)
{
    GXColor colorTbl[5] = {
        { 255, 255, 255, 255 },
        { 255, 255, 0, 255 },
        { 128, 255, 0, 255 },
        { 128, 255, 255, 255 },
        { 255, 128, 255, 255 }
    };
    HuVecF rot;
    Mtx objMtx;
    MBPARTICLEDATA *data;
    int i;
    int modelId;
    float angle;
    float radius;

    modelId = mbObjModelIDGet(lbl_1_bss_4D4.unk90);
    Hu3DModelObjMtxGet(modelId, "fook", objMtx);
    Hu3DMtxRotGet(objMtx, &rot);
    data = particleP->data;
    for (i = 0; i < particleP->num; i++, data++) {
        if (data->time == 0) {
            data->aliveF = 50.0f * (0.45f + 0.45f * (0.000015258789f * (frand() & 0xFFFF)));
            angle = 360.0f * frandf();
            radius = 100.0f * (0.5f * frandf());
            data->pos.x = objMtx[0][3] + radius * mbCosDeg(angle);
            data->pos.y = objMtx[1][3];
            data->pos.z = objMtx[2][3] + radius * mbSinDeg(angle);
            data->vel.x = 0.0f;
            data->vel.y = 0.0f;
            data->vel.z = 0.0f;
            data->scale = 10.0f + 40.0f * frandf();
            data->color = colorTbl[mbRandMod(5)];
            data->time = 1;
        } else {
            data->pos.x += 0.016666668f * data->vel.x;
            data->pos.y += 0.016666668f * data->vel.y;
            data->pos.z += 0.016666668f * data->vel.z;
            data->vel.x *= 0.9f;
            data->vel.y *= 0.9f;
            data->vel.z *= 0.9f;
            data->color.a -= 5;
            if (data->color.a <= 0) {
                data->color.a = 0;
            }
            data->scale -= 0.5f;
            if (data->scale <= 0.0f) {
                data->scale = 0.0f;
            }
            if (data->aliveF-- <= 0) {
                data->time = 0;
            }
        }
    }
}

void fn_1_100CC(HU3D_MODEL *modelP, MBPARTICLE *particleP, Mtx mtx)
{
    GXColor color = { 255, 255, 192, 192 };
    MBPARTICLEDATA *data;
    int i;
    int num;
    float angle;
    float radius;

    if (particleP->unk00 == 0) {
        data = particleP->data;
        for (i = 0; i < particleP->num; i++, data++) {
            if (lbl_1_bss_8 == 0) {
                data->aliveF = 0;
            } else {
                data->aliveF = 50.0f * (0.1f + 0.3f * (0.000015258789f * (frand() & 0xFFFF)));
            }
            angle = 360.0f * frandf();
            radius = 100.0f * (0.5f * frandf());
            data->pos.x = radius * mbCosDeg(angle);
            data->pos.y = 0.0f;
            data->pos.z = radius * mbSinDeg(angle);
            data->vel.x = 100.0f * (10.0f * mbCosDeg(angle));
            data->vel.y = 0.0f;
            data->vel.z = 100.0f * (10.0f * mbSinDeg(angle));
            data->scale = 100.0f + 20.0f * frandf();
            data->color = color;
            data->color.a = 20.0f + 80.0f * (0.000015258789f * (frand() & 0xFFFF));
        }
        particleP->unk00 = 1;
    }
    num = 0;
    data = particleP->data;
    for (i = 0; i < particleP->num; i++, data++) {
        if (data->aliveF == 0) {
            continue;
        }
        data->pos.x += 0.016666668f * data->vel.x;
        data->pos.y += 0.016666668f * data->vel.y;
        data->pos.z += 0.016666668f * data->vel.z;
        data->vel.x *= 0.9f;
        data->vel.y *= 0.9f;
        data->vel.z *= 0.9f;
        data->color.a -= 5;
        if (data->color.a <= 0) {
            data->color.a = 0;
        }
        data->scale -= 0.5f;
        if (data->scale <= 0.0f) {
            data->scale = 0.0f;
        }
        num++;
        data->aliveF--;
    }
    if (num == 0) {
        particleP->unk00 = 0;
    }
}

void fn_1_104FC(HU3D_MODEL *modelP, MBPARTICLE *particleP, Mtx mtx)
{
    GXColor colorTbl[5] = {
        { 255, 255, 255, 255 },
        { 255, 255, 0, 255 },
        { 128, 255, 0, 255 },
        { 128, 255, 255, 255 },
        { 255, 128, 255, 255 }
    };
    MBPARTICLEDATA *data;
    int i;
    int num;
    float angle;
    float radius;
    float tilt;

    if (particleP->unk00 == 0) {
        data = particleP->data;
        for (i = 0; i < particleP->num; i++, data++) {
            data->aliveF = 50.0f * (0.3f + 0.4f * (0.000015258789f * (frand() & 0xFFFF)));
            angle = 360.0f * frandf();
            tilt = 45.0f * frandf();
            radius = 100.0f * (0.5f * frandf());
            data->pos.x = radius * mbCosDeg(angle);
            data->pos.y = 0.0f;
            data->pos.z = radius * mbSinDeg(angle);
            data->vel.x = mbCosDeg(angle) * (3000.0f * (0.5f + mbSinDeg(tilt)));
            data->vel.y = mbSinDeg(angle) * (3000.0f * (0.5f + mbSinDeg(tilt)));
            data->vel.z = 0.0f;
            data->scale = 30.0f + 30.0f * frandf();
            data->color = colorTbl[mbRandMod(5)];
        }
        particleP->unk00 = 1;
    }
    num = 0;
    data = particleP->data;
    for (i = 0; i < particleP->num; i++, data++) {
        if (data->aliveF == 0) {
            continue;
        }
        data->pos.x += 0.016666668f * data->vel.x;
        data->pos.y += 0.016666668f * data->vel.y;
        data->pos.z += 0.016666668f * data->vel.z;
        data->vel.x *= 0.9f;
        data->vel.y *= 0.9f;
        data->vel.z *= 0.9f;
        data->aliveF--;
        if (data->aliveF <= 0) {
            data->time = 0;
            data->scale = 0.0f;
            data->color.a = 0;
        } else if (data->aliveF < 10 && data->color.a >= 10) {
            data->color.a -= 5;
        }
        if (data->color.a >= 10) {
            data->color.a -= 2;
        }
        num++;
    }
}

void fn_1_1097C(int playerNo)
{
    mbObjDispSet(lbl_1_bss_4D4.unk9C, TRUE);
    mbObjDispSet(lbl_1_bss_4D4.unk98, FALSE);
}

s8 lbl_1_data_9A0[4] = { 12, 6, 7, -1 };

void fn_1_109C8(void)
{
    W03_STARBUY stars[8];
    char costStr[16];
    char numStr[16];
    HuVecF guidePos;
    HuVecF pos;
    HuVecF starPos;
    HuVecF playerPos;
    int masuIdOld2;
    int star;
    int coin;
    int masuId;
    int starDispId;
    int dispNum;
    int cost;
    int unk18;
    int unk14;
    int masuIdOld;
    int gotNum;
    int prevDir;
    int helpWinId;
    int streamNo;
    int btn;
    int maxNum;
    int stkY;
    int helpF;
    int dir;
    int repeatCnt;
    int speakerNo;
    int nightF;
    OMOBJ *guide;
    int time;
    int num;
    int playerNo;
    int i;
    float t;
    float scale;
    float s;

    if (GwSystem.curTime == 0) {
        speakerNo = 6;
        nightF = 0;
    } else {
        speakerNo = 7;
        nightF = 1;
    }
    if (GwSystem.curTime == 0) {
        lbl_1_bss_4D0->unk7 = 20;
    }
    helpF = FALSE;
    playerNo = GwSystem.turnPlayerNo;
    masuIdOld = GwPlayer[playerNo].masuId;
    masuIdOld2 = masuIdOld;
    star = mbPlayerStarGet(playerNo);
    coin = mbPlayerCoinGet(playerNo);
    mbMoveNumDispSet(playerNo, FALSE);
    mbPlayerMotionShiftSet(playerNo, 1, 0.0f, 8.0f, 0x40000001);
    if (star >= 999) {
        mbWinCreate(2, 0x27000A + nightF, -1);
        mbWinTopWait();
        goto end;
    }
    sprintf(costStr, "%d", lbl_1_bss_4D0->unk7);
    mbWinCreate(2, 0x31002D, -1);
    mbWinTopInsertMesSet((u32)costStr, 0);
    mbWinTopWait();
    if (coin < lbl_1_bss_4D0->unk7) {
        mbPlayerWinLoseVoicePlay(playerNo, 13, 0x249);
        mbPlayerMotionShiftSet(playerNo, 13, 0.0f, 8.0f, 0);
        mbWinCreate(2, 0x31002F, -1);
        mbWinTopWait();
        mbPlayerMotionShiftSet(playerNo, 1, 0.0f, 8.0f, 0x40000001);
        goto end;
    }
    mbWinCreateChoice(2, 0x31002E, -1, 0);
    if (GwPlayer[playerNo].comF) {
        mbComChoiceUpSet();
    }
    mbWinTopWait();
    if (mbWinTopChoiceGet() == 1 || mbWinTopChoiceGet() == -1) {
        goto end;
    }
    mbMusFadeOutSpeed(0, 1000);
    mbCameraPlayerViewSet(playerNo, 0);
    mbStatusDispSetAll(FALSE);
    while (!mbStatusOffCheckAll()) {
        HuPrcVSleep();
    }
    mbStatusDispFocusSet(playerNo, TRUE);
    while (!mbStatusMoveCheck(playerNo)) {
        HuPrcVSleep();
    }
    masuId = mbMasuFind_MAttrIdGet(-1, 0x800);
    GwPlayer[playerNo].masuIdPrev = masuIdOld;
    mbPlayerMasuMoveTo(playerNo, masuId, TRUE);
    GwPlayer[playerNo].masuId = masuId;
    mbPlayerMotionShiftSet(playerNo, 1, 0.0f, 8.0f, 0x40000001);
    HuPrcSleep(30);
    mbMusPlay(1, 12, 127, 0);
    mbPlayerPosGet(playerNo, &pos);
    guidePos = pos;
    guidePos.y += 200.0f;
    guidePos.z -= 200.0f;
    guide = mbGuideCreateFlag(&guidePos, lbl_1_data_9A0, FALSE, TRUE, FALSE);
    mbGuideMotionNextSet(guide, 1);
    lbl_1_bss_4D4.unkA4 = mbGuideModelGet(guide);
    mbAudGuidePlay(0x3B5);
    mbGuideMotionShiftSet(guide, 12, TRUE);
    mbWinCreate(2, 0x310030 + nightF, speakerNo);
    mbWinTopWait();
    mbAudGuidePlay(0x3B6);
    mbGuideMotionShiftSet(guide, 12, TRUE);
    mbWinCreate(2, 0x310032 + nightF, speakerNo);
    mbWinTopInsertMesSet((u32)costStr, 0);
    mbWinTopWait();
    mbAudGuidePlay(0x3B6);
    mbGuideMotionShiftSet(guide, 12, TRUE);
    mbWinCreate(2, 0x310034 + nightF, speakerNo);
    mbWinTopWait();
retry:
    maxNum = coin / lbl_1_bss_4D0->unk7;
    if (maxNum >= 5) {
        maxNum = 5;
    }
    dispNum = num = 1;
    if (!helpF) {
        espDispOn(lbl_1_bss_4D4.unkDC);
        espDispOn(lbl_1_bss_4D4.unkE0);
        for (i = 1; i < 3; i++) {
            espDispOn(lbl_1_bss_4D4.unkE4[i]);
        }
        espBankSet(lbl_1_bss_4D4.unkE4[1], 10);
        espBankSet(lbl_1_bss_4D4.unkE4[2], 1);
        for (time = 0; time <= 10.0f; time++) {
            t = time / 10.0f;
            scale = mbSinDeg(90.0f * t);
            espScaleSet(lbl_1_bss_4D4.unkDC, 0.8f, 0.8f * scale);
            espScaleSet(lbl_1_bss_4D4.unkE0, 0.77f, 0.77f * scale);
            for (i = 0; i < 3; i++) {
                espScaleSet(lbl_1_bss_4D4.unkE4[i], 0.7f, 0.7f * scale);
            }
            HuPrcVSleep();
        }
        helpWinId = mbWinCreateHelp(0x310036);
        mbWinPosSet(helpWinId, 115, 288);
        helpF = TRUE;
    }
    dir = prevDir = repeatCnt = 0;
    while (1) {
        btn = HuPadBtnDown[GwPlayer[playerNo].padNo];
        stkY = mbPadStkYGet(GwPlayer[playerNo].padNo);
        if (GwPlayer[playerNo].comF) {
            btn = 0;
            stkY = 0;
            if (num < maxNum) {
                stkY = 32;
            } else {
                HuPrcSleep(5);
                btn = PAD_BUTTON_A;
            }
        }
        if (btn & PAD_BUTTON_A) {
            mbAudFXPlay(2);
            break;
        }
        if (btn & PAD_BUTTON_B) {
            if (helpF) {
                for (time = 0; time <= 10.0f; time++) {
                    t = time / 10.0f;
                    scale = mbCosDeg(90.0f * t);
                    espScaleSet(lbl_1_bss_4D4.unkDC, 0.8f, 0.8f * scale);
                    espScaleSet(lbl_1_bss_4D4.unkE0, 0.77f, 0.77f * scale);
                    for (i = 0; i < 3; i++) {
                        espScaleSet(lbl_1_bss_4D4.unkE4[i], 0.7f, 0.7f * scale);
                    }
                    HuPrcVSleep();
                }
                espDispOff(lbl_1_bss_4D4.unkDC);
                espDispOff(lbl_1_bss_4D4.unkE0);
                for (i = 0; i < 3; i++) {
                    espDispOff(lbl_1_bss_4D4.unkE4[i]);
                }
                mbWinKill(helpWinId);
                helpF = FALSE;
            }
            mbAudGuidePlay(0x3B6);
            mbGuideMotionShiftSet(guide, 12, TRUE);
            mbWinCreateChoice(2, 0x31003B + nightF, speakerNo, 0);
            if (GwPlayer[playerNo].comF) {
                mbComChoiceDownSet();
            }
            mbWinTopWait();
            if (mbWinTopChoiceGet() == 1 || mbWinTopChoiceGet() == -1) {
                goto retry;
            }
            mbAudGuidePlay(0x3B7);
            mbWinCreate(2, 0x31003D + nightF, speakerNo);
            mbWinTopWait();
            goto exit;
        }
        if (abs(stkY) >= 8) {
            if (stkY >= 10) {
                dir = 1;
            }
            if (stkY <= -10) {
                dir = -1;
            }
            if (dir == 0) {
                repeatCnt = 0;
            } else if (prevDir == dir) {
                if (++repeatCnt > 25.0f) {
                    num += dir;
                    repeatCnt -= 2;
                }
            } else {
                num += dir;
                repeatCnt = 0;
            }
            prevDir = dir;
            if (num < 1) {
                num = 1;
            } else if (num > 99) {
                num = 99;
            } else if (num > maxNum) {
                num = maxNum;
            }
        } else {
            prevDir = dir = repeatCnt = 0;
        }
        if (dispNum != num) {
            mbAudFXPlay(0);
            espBankSet(lbl_1_bss_4D4.unkE4[2], num);
            dispNum = num;
            if (repeatCnt < 22.5f) {
                HuPrcSleep(3);
            }
        }
        HuPrcVSleep();
    }
    if (helpF) {
        for (time = 0; time <= 10.0f; time++) {
            t = time / 10.0f;
            scale = mbCosDeg(90.0f * t);
            espScaleSet(lbl_1_bss_4D4.unkDC, 0.8f, 0.8f * scale);
            espScaleSet(lbl_1_bss_4D4.unkE0, 0.77f, 0.77f * scale);
            for (i = 0; i < 3; i++) {
                espScaleSet(lbl_1_bss_4D4.unkE4[i], 0.7f, 0.7f * scale);
            }
            HuPrcVSleep();
        }
        espDispOff(lbl_1_bss_4D4.unkDC);
        espDispOff(lbl_1_bss_4D4.unkE0);
        for (i = 0; i < 3; i++) {
            espDispOff(lbl_1_bss_4D4.unkE4[i]);
        }
        mbWinKill(helpWinId);
        helpF = FALSE;
    }
    cost = num * lbl_1_bss_4D0->unk7;
    sprintf(numStr, "%d", num);
    sprintf(costStr, "%d", cost);
    mbAudGuidePlay(0x3B5);
    mbGuideMotionShiftSet(guide, 12, TRUE);
    mbWinCreate(2, 0x310037 + nightF, speakerNo);
    mbWinTopInsertMesSet((u32)numStr, 0);
    mbWinTopInsertMesSet((u32)costStr, 1);
    mbWinTopWait();
    mbAudGuidePlay(0x3B6);
    mbGuideMotionShiftSet(guide, 12, TRUE);
    mbWinCreateChoice(2, 0x310039 + nightF, speakerNo, 0);
    if (GwPlayer[playerNo].comF) {
        mbComChoiceUpSet();
    }
    mbWinTopWait();
    if (mbWinTopChoiceGet() == 1 || mbWinTopChoiceGet() == -1) {
        goto retry;
    }
    mbAudGuidePlay(0x3B5);
    mbGuideMotionShiftSet(guide, 12, TRUE);
    mbWinCreate(2, 0x270006 + nightF, speakerNo);
    mbWinTopWait();
    mbPlayerRotateStart(playerNo, 0, 15);
    while (!mbPlayerRotateCheck(playerNo)) {
        HuPrcVSleep();
    }
    mbCoinAddExec(playerNo, -cost);
    mbObjMotionShiftSet(lbl_1_bss_4D4.unkA4, 6, 0.0f, 8.0f, 0);
    HuPrcSleep(60);
    mbPlayerPosGet(playerNo, &playerPos);
    gotNum = unk14 = unk18 = 0;
    for (i = 0; i < 8; i++) {
        stars[i].objId = mbStarObjCreate();
        stars[i].activeF = TRUE;
        stars[i].time = 0;
        stars[i].delay = i * 90;
        stars[i].pos = playerPos;
        stars[i].pos.y += 350.0f;
        stars[i].scale.x = stars[i].scale.y = stars[i].scale.z = 0.0f;
        stars[i].rot.x = stars[i].rot.y = stars[i].rot.z = 0.0f;
        mbStarObjPosSetV(stars[i].objId, &stars[i].pos);
        mbStarObjScaleSetV(stars[i].objId, &stars[i].scale);
        mbStarObjRotSetV(stars[i].objId, &stars[i].rot);
        mbStarObjDispSet(stars[i].objId, FALSE);
        stars[i].mode = 0;
    }
    while (gotNum < num) {
        for (i = 0; i < num; i++) {
            if (--stars[i].delay > 0) {
                continue;
            }
            if (!stars[i].activeF) {
                continue;
            }
            stars[i].time++;
            switch (stars[i].mode) {
                case 0:
                    if (stars[i].time == 1) {
                        stars[i].seNo = mbAudFXPlay(0x447);
                        mbAudFXPlay(0x448);
                        mbStarObjDispSet(stars[i].objId, TRUE);
                    }
                    t = stars[i].time / 60.0f;
                    if (t >= 1.0f) {
                        t = 1.0f;
                        stars[i].mode = 1;
                        stars[i].time = 0;
                    }
                    s = mbSinDeg(90.0f * t);
                    stars[i].scale.x = stars[i].scale.y = stars[i].scale.z = s;
                    stars[i].rot.y = 720.0f * mbSinDeg(90.0f * t);
                    break;
                case 1:
                    if (stars[i].time >= 10) {
                        mbAudFXStop(stars[i].seNo);
                        stars[i].mode = 2;
                        stars[i].time = 0;
                    }
                    break;
                case 2:
                    t = stars[i].time / 90.0f;
                    if (stars[i].time == 1) {
                        mbAudFXPlay(0x449);
                    }
                    if (stars[i].time == 30) {
                        mbStarObjDispFlagSet(stars[i].objId, FALSE);
                    }
                    if (stars[i].time == 45) {
                        omVibrate(playerNo, 20, 7, 3);
                        mbPlayerStarAdd(playerNo, 1);
                    }
                    if (t >= 1.0f) {
                        t = 1.0f;
                        stars[i].mode = 3;
                        stars[i].time = 0;
                        stars[i].activeF = FALSE;
                        gotNum++;
                        mbStarObjDispSet(stars[i].objId, FALSE);
                    }
                    s = mbCosDeg(90.0f * (2.0f * t));
                    if (s <= 0.0f) {
                        s = 0.0f;
                    }
                    stars[i].scale.x = stars[i].scale.y = stars[i].scale.z = s;
                    stars[i].rot.y = 720.0f * mbSinDeg(90.0f * t);
                    starPos = stars[i].pos;
                    mbStarObjPosSet(stars[i].objId, starPos.x, starPos.y - 100.0f * (3.5f * mbSinDeg(90.0f * t)), starPos.z);
                    break;
                case 3:
                    break;
            }
            mbStarObjScaleSetV(stars[i].objId, &stars[i].scale);
            mbStarObjRotSetV(stars[i].objId, &stars[i].rot);
        }
        HuPrcVSleep();
    }
    mbMusFadeOutSpeed(1, 1000);
    while (mbMusCheck(1)) {
        HuPrcVSleep();
    }
    HuPrcSleep(10);
    mbPlayerMotionShiftSet(playerNo, 1, 0.0f, 1.0f, 0x40000001);
    mbObjMotionShiftSet(lbl_1_bss_4D4.unkA4, 1, 0.0f, 8.0f, 0x40000001);
    streamNo = mbMusJinglePlay(39);
    starDispId = mbStarDispPlayerCreate(playerNo, num);
    mbPlayerWinLoseVoicePlay(playerNo, 7, 0x23D);
    mbPlayerMotionShiftSet(playerNo, 7, 0.0f, 8.0f, 0);
    mbMusJingleWait(streamNo);
    mbPlayerMotionEndWait(playerNo);
    mbPlayerMotionShiftSet(playerNo, 1, 0.0f, 8.0f, 0x40000001);
    HuPrcSleep(10);
    mbMusPlay(1, 12, 127, 0);
    mbAudGuidePlay(0x3B5);
    mbGuideMotionSet(guide, 7, TRUE);
    mbWinCreate(2, 0x31003D + nightF, speakerNo);
    mbWinTopWait();
    for (i = 0; i < 8; i++) {
        mbStarObjKill(stars[i].objId);
    }
exit:
    mbMusFadeOutSpeed(1, 1000);
    mbGuideEnd(guide, TRUE);
    mbStatusDispFocusSet(playerNo, FALSE);
    while (!mbStatusMoveCheck(playerNo)) {
        HuPrcVSleep();
    }
    mbStatusDispSetAll(TRUE);
    mbPlayerRotateStart(playerNo, 0, 15);
    while (!mbPlayerRotateCheck(playerNo)) {
        HuPrcVSleep();
    }
    mbCameraPlayerViewSet(playerNo, 2);
    GwPlayer[playerNo].masuIdPrev = masuIdOld;
    mbPlayerMasuMoveTo(playerNo, masuIdOld2, TRUE);
    GwPlayer[playerNo].masuId = masuIdOld2;
    mbPlayerMotionShiftSet(playerNo, 1, 0.0f, 8.0f, 0x40000001);
    mbMusBoardPlay();
end:
    mbMoveNumDispSet(playerNo, TRUE);
}

s16 fn_1_12220(int playerNo)
{
    return mbMasuFind_TypeIdGet(GwPlayer[playerNo].masuId, 7, TRUE, TRUE);
}

int fn_1_12268(int playerNo, int num, s16 *masuTbl, BOOL nearF)
{
    s16 listTbl[5];
    s16 stepTbl[5];
    int i;
    int j;
    int listNum;
    int coin;
    s16 mAttr2;
    int chance;
    int star;
    int min;
    int minNo;
    s16 mAttr;

    listNum = 0;
    for (i = 0; i < 5; i++) {
        listTbl[i] = 0;
    }
    coin = mbPlayerCoinGet(playerNo);
    star = mbPlayerStarGet(playerNo);
    if (nearF) {
        for (i = 0; i < num; i++) {
            stepTbl[i] = mbMasuFind_TypeStepGet(masuTbl[i], 7);
        }
        min = 10000;
        minNo = -1;
        for (i = 0; i < num; i++) {
            if (min > stepTbl[i]) {
                min = stepTbl[i];
                minNo = i;
            }
        }
        return minNo;
    }
    for (i = 0; i < num; i++) {
        mAttr = mbMasuMAttrGet(masuTbl[i]);
        if (mAttr & 0x2000) {
            for (j = 0; j < num; j++) {
                mAttr2 = mbMasuMAttrGet(masuTbl[j]);
                if (!(mAttr2 & 0x2000)) {
                    listTbl[listNum] = j;
                    listNum++;
                }
            }
            chance = mbRandMod(10);
            if (GwSystem.curTime == 0) {
                if (coin >= 20 && chance >= 2) {
                    return i;
                }
                return listTbl[mbRandMod(listNum)];
            } else {
                if (coin >= lbl_1_bss_4D0->unk7 && chance >= 5) {
                    return i;
                }
                return listTbl[mbRandMod(listNum)];
            }
        } else if (mAttr & 0x4000) {
            for (j = 0; j < num; j++) {
                mAttr2 = mbMasuMAttrGet(masuTbl[j]);
                if (!(mAttr2 & 0x4000)) {
                    listTbl[listNum] = j;
                    listNum++;
                }
            }
            if (star >= 1) {
                return i;
            }
            return listTbl[mbRandMod(listNum)];
        }
    }
    return mbRandMod(num);
}

HuVecF lbl_1_data_9A4 = { 0.0f, 650.0f, 1770.0f };
HuVecF lbl_1_data_9B0 = { -35.0f, 0.0f, 0.0f };
float lbl_1_data_9BC[4] = { 1800.0f, 0.0f, 250.0f, 0.0f };

void fn_1_124FC(void)
{
    HuVecF masuPos;
    HuVecF guidePos;
    int winId;
    s16 masuId;
    MBOBJID guideObj;

    mbAudGuidePlay(0x3B8);
    winId = mbWinCreate(2, 0x310045, 6);
    mbWinPlayerDisable(winId, -1);
    mbWinTopWait();
    winId = -1;
    mbWipeDissolveFadeOutTime(1);
    masuId = mbMasuFind_MAttrIdGet(-1, 0x800);
    mbMasuPosGet(masuId, &masuPos);
    mbCameraZoomSet(lbl_1_data_9BC[0]);
    mbCameraRotSetV(&lbl_1_data_9B0);
    mbCameraCenterSetV(&lbl_1_data_9A4);
    guidePos.x = lbl_1_data_9A4.x;
    guidePos.y = 200.0f + masuPos.y;
    guidePos.z = lbl_1_data_9A4.z - 400.0f;
    guideObj = mbOpeningGuideObjIdGet();
    mbObjPosSetV(guideObj, &guidePos);
    mbWipeDissolveFadeIn();
    mbAudGuidePlay(0x3B8);
    winId = mbWinCreate(2, 0x310046, 6);
    mbWinPlayerDisable(winId, -1);
    mbWinTopWait();
    winId = -1;
    mbAudGuidePlay(0x3B8);
    winId = mbWinCreate(2, 0x310047, 6);
    mbWinPlayerDisable(winId, -1);
    mbWinTopWait();
    winId = -1;
    mbAudGuidePlay(0x3B8);
    winId = mbWinCreate(2, 0x310048, 6);
    mbWinPlayerDisable(winId, -1);
    mbWinTopWait();
    winId = -1;
    mbWipeDissolveFadeOutTime(1);
    mbOpeningCameraPosRestore();
    mbOpeningGuidePosRestore();
    mbWipeDissolveFadeIn();
}

void fn_1_126C0(void)
{
    HuVecF attrPos;
    HuVecF masuPos;
    HuVecF guidePos;
    int i;
    int winId;
    int guideObj;
    s16 attrMasuId;
    s16 masuId;
    float t;

    mbWipeFadeOut();
    for (i = 0; i < 4; i++) {
        mbPlayerMotionShiftSet(i, 1, 0.0f, 1.0f, 0x40000001);
    }
    mbCameraZoomSet(2400.0f);
    mbCameraRotSet(-35.0f, 0.0f, 0.0f);
    attrMasuId = mbMasuFind_AttrIdGet(-1, 0x8000);
    mbMasuPosGet(attrMasuId, &attrPos);
    masuId = mbMasuFind_MAttrIdGet(-1, 0x800);
    mbMasuPosGet(masuId, &masuPos);
    mbWipeFadeIn();
    HuPrcSleep(10);
    mbAudGuidePlay(0x3B8);
    winId = mbWinCreate(2, 0x310049, 6);
    mbWinPlayerDisable(winId, -1);
    guidePos = masuPos;
    guidePos.y += 200.0f;
    guidePos.z -= 200.0f;
    masuPos.y += 100.0f;
    masuPos.z -= 100.0f;
    mbCameraMovePos(&masuPos, NULL, NULL, 2400.0f, -1.0f, 150);
    mbCameraMoveWait();
    mbWinTopWait();
    winId = -1;
    HuPrcSleep(20);
    mbCameraMovePos(NULL, NULL, NULL, 1800.0f, -1.0f, 30);
    mbCameraMoveWait();
    guideObj = mbOpeningGuideObjIdGet();
    for (i = 0; i < 100.0f; i++) {
        t = i / 100.0f;
        mbObjPosSet(guideObj, guidePos.x, guidePos.y + 100.0f * (6.0f * mbCosDeg(90.0f * t)), guidePos.z);
        HuPrcVSleep();
    }
    mbObjMotionShiftSet(guideObj, 12, 0.0f, 8.0f, 0x40000001);
    mbAudGuidePlay(0x3B8);
    winId = mbWinCreate(2, 0x31004A, 6);
    mbWinPlayerDisable(winId, -1);
    mbWinTopWait();
    winId = -1;
    mbWipeFadeOut();
    mbOpeningGuidePosRestore();
    mbOpeningCameraPosRestore();
    mbWipeFadeIn();
}

s32 lbl_1_data_9CC[4][2] = {
    { 0x3DA, 0x3C0 },
    { 0x3DB, 0x3C1 },
    { 0x3DC, 0x3C2 },
    { -1, -1 }
};

int fn_1_12A14(int no)
{
    int timeNo;

    if (GwSystem.curTime == 0) {
        timeNo = 0;
    } else {
        timeNo = 1;
    }
    return mbAudFXPlay(lbl_1_data_9CC[no][timeNo]);
}
/* @@END@@ */
