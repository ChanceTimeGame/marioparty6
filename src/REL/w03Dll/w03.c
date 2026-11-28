/* @@HEAD@@ */
/* Retail calls these with other types than the board headers declare: hide the header
   prototypes while including, then redeclare (part 2: colours by value; parts 3/6: results
   used without extsh) */
#define mbPlayerMetalColorSet mbPlayerMetalColorSet_ptr
#define mbMasuFind_TypeStepGet mbMasuFind_TypeStepGet_s16
#define mbPlayerMotionGet mbPlayerMotionGet_s16
#define Hu3D3Dto2D Hu3D3Dto2D_proto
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
/* @@PART3@@ */
/* @@PART4@@ */
/* @@PART5@@ */
/* @@PART6@@ */
/* @@END@@ */
