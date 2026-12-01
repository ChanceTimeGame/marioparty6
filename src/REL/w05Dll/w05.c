/* @@HEAD@@ */
/* Retail calls these with other types than the board headers declare: hide the header
   prototypes while including, then redeclare (colours by value; results used without extsh) */
#define mbPlayerMetalColorSet mbPlayerMetalColorSet_ptr
#define mbMasuFind_TypeStepGet mbMasuFind_TypeStepGet_s16
#define mbMasuFind_MAttrStepGet mbMasuFind_MAttrStepGet_s16
#define mbPlayerMotionGet mbPlayerMotionGet_s16
#define Hu3D3Dto2D Hu3D3Dto2D_proto
#define mbStarGetExec mbStarGetExec_proto
#define mbMasuAttrFindLink mbMasuAttrFindLink_s16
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
#include "game/board/capselect.h"
#include "game/board/capspecial.h"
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
#undef mbStarGetExec
#undef mbMasuAttrFindLink
void mbPlayerMetalColorSet(GXColor shadow, GXColor hilite);
int mbMasuFind_TypeStepGet(s16 id, s16 type);
int mbMasuFind_MAttrStepGet(s16 id, u32 mAttr);
int mbPlayerMotionGet(int playerNo);
/* retail calls it unprototyped (dead result copies after the call) */
int Hu3D3Dto2D();
/* retail calls it with only the player (as capspecial.c does) */
void mbStarGetExec();
/* part 6 (fn_1_12D20): retail sign-extends the result into an s16 */
int mbMasuAttrFindLink(s16 id, u16 attr);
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
char *lbl_1_data_40[2][2] = { { "shiphook1", "shiphook2" }, { "shiphook3", "shiphook4" } };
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

/* part 9: the capsule effects' random table */
static inline s16 W05EffRand(void)
{
    if (++mbCapEffNum >= 1024) {
        mbCapEffNum = 0;
    }
    return mbCapEffData[mbCapEffNum];
}

static inline float W05EffRandF(void)
{
    return (1.0f / 32767.0f) * W05EffRand();
}

/* fn_1_F4: the map object's attribute goes through an inline (its id is spilled as an s16) */
static inline void W05ObjAttrSet(MBOBJID objId, u32 attr)
{
    mbObjAttrSet(objId, attr);
}

/* part 8 */
static inline float W05EffRandSF(void)
{
    return W05EffRandF() - 0.5f;
}

/* by-value: the copy's address is the inline's parameter */
static inline void W05SplashCreate(HuVecF pos)
{
    fn_1_1F9B0(&pos, 12);
}

#define W05_SIND(x) sin(M_PI * (x) / 180.0)
#define W05_COSD(x) cos(M_PI * (x) / 180.0)

static inline void *W05ModelMalloc(u32 size, u32 num)
{
    return HuMemDirectMallocNum(HEAP_MODEL, size, num);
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

void fn_1_F4(void)
{
    int masuId;
    int boardNo;
    W05_WORK *work;
    int objId;
    int i;
    int num;
    int linkA;
    int linkB;
    HuVecF posA;
    HuVecF posB;
    HuVecF diff;
    char name[32];
    Mtx mtxB;
    Mtx mtxA;
    Mtx mtxC;

    boardNo = mbBoardNoGet();
    HuAudSndGrpSetSet(26);
    mbMasuInit(W05_DATANUM(0));
    lbl_1_bss_4 = (W05_BOARDWORK *)GwSystem.boardWork;
    if (mbSaveNewF) {
        lbl_1_bss_4->state = 0;
    }
    work = lbl_1_bss_8 = W05Malloc(sizeof(W05_WORK));
    memset(work, 0, sizeof(W05_WORK));
    work->lightId = -1;
    work->lightMoveF = FALSE;
    work->lightTime = 0;
    work->lightMaxTime = 60;
    work->lightRot.x = work->lightRot.y = work->lightRot.z = 0.0f;
    work->lightRotEnd.x = work->lightRotEnd.y = work->lightRotEnd.z = 0.0f;
    work->unk1A4 = -1;
    work->unk1A8 = -1;
    work->unk5C = -1;
    work->unk2C0 = 0;
    work->unk2C4 = 0;
    work->unk2C8 = 0;
    work->unk1AC = 0;
    work->unk1B0 = 0;
    work->unk1B4 = 1.0f;
    work->unk1B8 = 1.0f;
    work->unk1BC = 360.0f * W05_RANDF();
    work->unk1C0 = 360.0f * W05_RANDF();
    work->unk1C4 = 360.0f * W05_RANDF();
    work->unk1C8 = 360.0f * W05_RANDF();
    work->unk1CC = 360.0f * W05_RANDF();
    work->unk1D0 = 360.0f * W05_RANDF();
    work->unk1D4 = 0.0f;
    work->unk1D8 = 0.0f;
    work->unk1DC = 0.0f;
    work->unk1E0 = 0.0f;
    work->unk1E4 = 1;
    work->unk1E8 = 0;
    work->unk1EC = 0;
    work->unk254 = 0;
    fn_1_80AC(-1, 0);
    fn_1_80D4(-1, 0);
    fn_1_80FC(-1, 0);
    fn_1_8124(-1, 0);
    lbl_1_bss_18 = mbObjCreate(W05_DATANUM(3), NULL, FALSE);
    mbObjPosSet(lbl_1_bss_18, 0.0f, 0.0f, 0.0f);
    W05ObjAttrSet(lbl_1_bss_18, 0x40000001);
    mbObjCullRadiusSet(lbl_1_bss_18, -1.0f);
    mbScrollInit(W05_DATANUM(1));
    mbCapThrowColCreate(W05_DATANUM(2));
    mbev_ShopInit(W05_DATANUM(0xE));
    mbev_ShopBackCreate(W05_DATANUM(0xD), -1, 0, TRUE);
    mbev_NextTimeSet(fn_1_24C4);
    work->unk2C4 = 0;
    work->unk2C8 = 0;
    mbLightFuncSet(fn_1_2010, fn_1_2094);
    objId = mbObjCreate(W05_DATANUM(5), NULL, FALSE);
    mbObjAttrSet(objId, 0x40000001);
    Hu3DMotionCalc(mbObjModelIDGet(lbl_1_bss_18));
    objId = mbObjCreate(W05_DATANUM(0xC), NULL, TRUE);
    work->obj0 = objId;
    Hu3DMotionCalc(mbObjModelIDGet(objId));
    for (i = 0; i < 4; i++) {
        mbObjHookSet(lbl_1_bss_18, lbl_1_data_1DC[i], objId);
        Hu3DModelObjMtxGet(mbObjModelIDGet(lbl_1_bss_18), lbl_1_data_1DC[i], mtxA);
        Hu3DModelObjMtxGet(mbObjModelIDGet(objId), "saruhook", mtxB);
        PSMTXConcat(mtxA, mtxB, mtxC);
        work->shipPos[i].x = mtxC[0][3];
        work->shipPos[i].y = mtxC[1][3];
        work->shipPos[i].z = mtxC[2][3];
    }
    objId = mbObjCreate(W05_DATANUM(0x10), NULL, FALSE);
    work->unk48 = objId;
    mbObjPosSetV(objId, &lbl_1_data_0);
    mbObjLayerSet(objId, 3);
    mbObjMotionSpeedSet(objId, 0.0f);
    objId = mbObjCreate(W05_DATANUM(0x11), NULL, FALSE);
    work->unk4C = objId;
    mbObjPosSetV(objId, &lbl_1_data_C);
    mbObjLayerSet(objId, 3);
    mbObjAttrSet(objId, 0x40000001);
    mbObjDispSet(objId, FALSE);
    objId = mbObjCreate(W05_DATANUM(0x13), NULL, FALSE);
    work->unk68 = objId;
    mbObjLayerSet(objId, 3);
    mbObjMotionSpeedSet(objId, 0.0f);
    mbObjMotionTimeSet(objId, mbObjMotionMaxTimeGet(objId));
    objId = mbObjCreate(W05_DATANUM(0x12), NULL, FALSE);
    work->unk64 = objId;
    mbObjLayerSet(objId, 3);
    mbObjMotionSpeedSet(objId, 0.0f);
    mbObjHookSet(work->unk68, "ikadahook", objId);
    objId = mbObjCreate(0xC003B, NULL, FALSE);
    work->unk88 = objId;
    mbObjLayerSet(objId, 3);
    mbObjDispSet(objId, FALSE);
    fn_1_15C98();
    objId = mbObjCreate(W05_DATANUM(0x17), NULL, FALSE);
    work->unk40 = objId;
    mbObjMotionSpeedSet(objId, 0.0f);
    for (masuId = 1, num = 0; masuId < mbMasuNumGet(); masuId++) {
        i = num;
        if (mbMasuMAttrGet(masuId) & 0x1) {
            if (num >= 2) {
                break;
            }
            linkA = (s16)mbMasuAttrFindLink(masuId, 0x2000);
            mbMasuPosGet(linkA, &posA);
            linkB = (s16)mbMasuAttrFindLink(linkA, 0x2000);
            mbMasuPosGet(linkB, &posB);
            PSVECSubtract(&posA, &posB, &diff);
            objId = mbObjCreate(W05_DATANUM(0x14), NULL, TRUE);
            work->masuObj[i] = objId;
            mbObjMotionSpeedSet(objId, 0.0f);
            mbObjPosSetV(objId, &posB);
            mbObjRotSet(objId, 0.0f, 180.0 * (atan2(diff.x, diff.z) / M_PI), 0.0f);
            objId = mbObjCreate(W05_DATANUM(0x15), NULL, TRUE);
            work->masuObj2[i] = objId;
            mbObjLayerSet(objId, 3);
            mbObjAttrSet(objId, 0x40000001);
            Hu3DMotionCalc(mbObjModelIDGet(work->masuObj[i]));
            Hu3DModelObjMtxGet(mbObjModelIDGet(work->masuObj[i]), "lhhook", mtxB);
            mbObjPosSet(objId, mtxB[0][3], mtxB[1][3], mtxB[2][3]);
            if (GwSystem.curTime == 0) {
                mbObjDispSet(objId, FALSE);
            }
            work->masuId[i] = masuId;
            num++;
        }
    }
    work->unk148 = 1.0f;
    work->unk14C = 1;
    objId = mbObjCreate(W05_DATANUM(7), NULL, FALSE);
    mbObjAttrSet(objId, 0x40000001);
    for (i = 0; i < 4; i++) {
        mbObjHookSet(lbl_1_bss_18, lbl_1_data_214[i], objId);
    }
    objId = mbObjCreate(W05_DATANUM(6), NULL, FALSE);
    for (i = 0; i < 5; i++) {
        mbObjHookSet(lbl_1_bss_18, lbl_1_data_254[i], objId);
    }
    objId = mbObjCreate(W05_DATANUM(8), NULL, FALSE);
    mbObjAttrSet(objId, 0x40000001);
    for (i = 0; i < 3; i++) {
        mbObjHookSet(lbl_1_bss_18, lbl_1_data_280[i], objId);
    }
    objId = mbObjCreate(W05_DATANUM(9), NULL, FALSE);
    mbObjAttrSet(objId, 0x40000001);
    for (i = 0; i < 2; i++) {
        mbObjHookSet(lbl_1_bss_18, lbl_1_data_2A0[i], objId);
    }
    objId = mbObjCreate(W05_DATANUM(0xA), NULL, FALSE);
    mbObjAttrSet(objId, 0x40000001);
    for (i = 0; i < 3; i++) {
        mbObjHookSet(lbl_1_bss_18, lbl_1_data_2CC[i], objId);
    }
    objId = mbObjCreate(W05_DATANUM(0xB), NULL, FALSE);
    mbObjAttrSet(objId, 0x40000001);
    for (i = 0; i < 3; i++) {
        mbObjHookSet(lbl_1_bss_18, lbl_1_data_300[i], objId);
    }
    if (GwSystem.curTime == 0) {
        objId = mbObjCreate(W05_DATANUM(0x2A), NULL, FALSE);
        mbObjAttrSet(objId, 0x40000001);
        mbObjMotionSpeedSet(objId, 2.0f);
        mbObjRotSet(objId, 0.0f, 90.0f, 0.0f);
        mbObjScaleSet(objId, 1.0f, 1.0f, 1.0f);
        for (i = 0; i < 12; i++) {
            sprintf(name, "gullhook%d", i + 1);
            mbObjHookSet(lbl_1_bss_18, name, objId);
        }
    } else {
        objId = mbObjCreate(W05_DATANUM(0x28), NULL, FALSE);
        mbObjMotionCreate(objId, W05_DATANUM(0x29));
        mbObjMotionSet(objId, 1, 0x40000001);
        mbObjHookSet(lbl_1_bss_18, "alienhook", objId);
    }
    objId = mbObjCreate(DATANUM(DATA_w05, 0xF), NULL, FALSE);
    mbObjLayerSet(objId, 1);
    for (i = 0; i < 3; i++) {
        objId = mbObjCreate(W05DataNumGet(lbl_1_data_50[i]), NULL, TRUE);
        work->nightObj[i] = objId;
        mbObjLayerSet(objId, 3);
        mbObjDispSet(objId, FALSE);
    }
    fn_1_2B54();
    fn_1_1698C();
    fn_1_19460();
    fn_1_1D82C();
    fn_1_1EAF4();
    mbBranchMAttrSet(0x1840);
    HuDataDirClose(DATA_w05);
    HuDataDirClose(DATA_w05n);
    mbPlayerTurnCloseHookSet(fn_1_21D8);
    mbev_MasuMoveStartSet(fn_1_2230);
    mbev_MasuMoveEndSet(fn_1_2238);
    mbev_MasuHatenaSet(fn_1_20F8);
    mbev_MasuLinkTblHookSet(fn_1_231C);
    mbMapHookSet(fn_1_2324);
    mbCapThrowHookSet(fn_1_246C);
    mbOpeningInstHookSet(fn_1_1FB8);
    mbOpeningStarInstHookSet(fn_1_2B50);
    mbBranchComStarHookSet(fn_1_28C8);
    lbl_1_bss_0 = omAddObjEx(mbObjMan, 32768, 0, 0, -1, fn_1_1DBC);
    mbOpeningViewSet(&lbl_1_data_340, &lbl_1_data_34C, lbl_1_data_358);
    mbMapCameraSet(NULL, &lbl_1_data_368, lbl_1_data_374);
}

void fn_1_1D50(void)
{
    if (lbl_1_bss_18 >= 0) {
        mbObjKill(lbl_1_bss_18);
        lbl_1_bss_18 = -1;
    }
    mbCapThrowColCreate(-1);
    fn_1_197F8();
    lbl_1_bss_0 = NULL;
}

void fn_1_1DBC(OMOBJ *obj)
{
    W05_WORK *work = lbl_1_bss_8;
    float t;
    HuVecF rot;
    HuVecF pos;
    HuVecF dir;
    Mtx mtx;
    int i;

    if (mbExitCheck() || lbl_1_bss_0 == NULL) {
        omDelObjEx(mbObjMan, obj);
        lbl_1_bss_0 = NULL;
        return;
    }
    if (work->lightId != -1 && work->lightMoveF) {
        t = (float)(++work->lightTime) / work->lightMaxTime;
        mbev_CapVecChase(t * t, &work->lightRot, &work->lightRotEnd, &rot);
        mtxRot(mtx, rot.x, rot.y, rot.z);
        pos = work->lightPos;
        PSMTXMultVec(mtx, &work->lightDir, &dir);
        Hu3DGLightPosSetV(work->lightId, &pos, &dir);
        if (t >= 1.0f) {
            work->lightMoveF = FALSE;
            work->lightRot = work->lightRotEnd;
        }
    }
    if (work->unk2C8 && !work->unk2C4) {
        for (i = 0; i < 4; i++) {
            if (HuPadBtnDown[i] & PAD_BUTTON_START) {
                work->unk2C4 = 1;
            }
        }
    }
}

void fn_1_1FB8(void)
{
    mbWinCreate(2, 0x330030, mbGuideSpeakerNoGet());
    mbWinTopWait();
    mbWipeDissolveFadeOutTime(1);
    fn_1_35F0(0, 0, 1);
    mbWipeDissolveFadeInTime(60);
}

void fn_1_2010(void)
{
    W05_WORK *work = lbl_1_bss_8;

    if (GwSystem.curTime == 0) {
        Hu3DBGColorSet(127, 127, 192);
    } else {
        Hu3DBGColorSet(64, 64, 127);
    }
    Hu3DModelLightInfoSet(mbObjModelIDGet(lbl_1_bss_18), 1);
}

void fn_1_2094(void)
{
    Hu3DBGColorSet(255, 255, 255);
}

void fn_1_20C0(float x, float y, float z, int time)
{
    W05_WORK *work = lbl_1_bss_8;

    work->lightMoveF = TRUE;
    work->lightRotEnd.x = x;
    work->lightRotEnd.y = y;
    work->lightRotEnd.z = z;
    work->lightMaxTime = time;
}

int fn_1_20F8(int playerNo, s16 masuId)
{
    if (!(mbMasuMAttrGet(masuId) & 0x1)) {
        if (mbMasuMAttrGet(masuId) & 0x20) {
            fn_1_E4A0(playerNo, masuId);
        } else if (mbMasuMAttrGet(masuId) & 0x8) {
            if (GwSystem.curTime == 0) {
                fn_1_12D20(playerNo, masuId);
            } else {
                fn_1_13C3C(playerNo, masuId);
            }
        } else if (mbMasuMAttrGet(masuId) & 0x2000) {
            fn_1_160E4(playerNo, masuId);
        }
    }
    return TRUE;
}

void fn_1_21D8(int playerNo)
{
    W05_WORK *work = lbl_1_bss_8;

    if (work->unk2C0) {
        fn_1_3308(1);
        fn_1_3540();
        work->unk2C0 = 0;
    }
}

int fn_1_2228(void)
{
    return 0;
}

int fn_1_2230(int playerNo, s16 masuId)
{
    return 0;
}

int fn_1_2238(int playerNo, s16 masuId)
{
    W05_WORK *work = lbl_1_bss_8;

    if (mbMasuMAttrGet(masuId) & 0x10) {
        fn_1_42B4(playerNo);
    } else if (!(mbMasuMAttrGet(masuId) & 0x1)) {
        if (mbMasuMAttrGet(masuId) & 0x400) {
            mbMoveNumDispSet(playerNo, FALSE);
            fn_1_8FC0(playerNo, masuId);
            mbMoveNumDispSet(playerNo, TRUE);
        } else if (mbMasuMAttrGet(masuId) & 0x2) {
            mbMoveNumDispSet(playerNo, FALSE);
            fn_1_9528(playerNo, masuId);
        }
    }
    return 0;
}

int fn_1_231C(s16 masuId, u32 mAttr, s16 *linkTbl, int hookF)
{
    return -1;
}

void fn_1_2324(BOOL startF)
{
    W05_WORK *work = lbl_1_bss_8;
    int i;

    if (startF) {
        work->unk2BC = 1;
        switch (lbl_1_bss_4->state) {
            case 0:
                for (i = 1; i < mbMasuNumGet(); i++) {
                    if (mbMasuMAttrGet(i) & 0x800) {
                        mbMapSprAdd(14, i);
                    }
                    if (mbMasuMAttrGet(i) & 0x1000) {
                        mbMapSprAdd(15, i);
                    }
                }
                break;
            case 1:
            default:
                for (i = 1; i < mbMasuNumGet(); i++) {
                    if (mbMasuMAttrGet(i) & 0x1000) {
                        mbMapSprAdd(14, i);
                    }
                    if (mbMasuMAttrGet(i) & 0x800) {
                        mbMapSprAdd(15, i);
                    }
                }
                break;
        }
        work->unk1E4 = 0;
    } else {
        work->unk2BC = 0;
        work->unk1E4 = 1;
    }
}

void fn_1_246C(BOOL startF)
{
    W05_WORK *work = lbl_1_bss_8;

    if (GwSystem.curTime) {
        if (startF) {
            work->unk14C = 0;
        } else {
            work->unk14C = 1;
        }
    }
}

/* fn_1_24C4: the time-change cameras */
HuVecF lbl_1_data_3A8 = { -3250.0f, 338.0f, 4762.0f };
HuVecF lbl_1_data_3B4 = { 328.0f, -5.0f, 0.0f };
float lbl_1_data_3C0 = 2500.0f;
/* unreferenced */
float lbl_1_data_3C4[21] = {
    -3250.0f, 838.0f, 3462.0f, 328.0f, 30.0f, 0.0f, 500.0f, 3853.0f, 195.0f, 1294.0f, 305.0f, -6.0f,
    0.0f, 3211.0f, 3853.0f, 695.0f, 1294.0f, 325.0f, -36.0f, 0.0f, 511.0f
};
HuVecF lbl_1_data_418 = { 902.0f, 1511.0f, -1149.0f };
HuVecF lbl_1_data_424 = { 315.0f, 9.0f, 0.0f };
float lbl_1_data_430 = 2092.0f;
HuVecF lbl_1_data_434 = { 902.0f, 1011.0f, -1149.0f };
HuVecF lbl_1_data_440 = { 360.0f, -20.0f, 0.0f };
float lbl_1_data_44C = 1592.0f;
HuVecF lbl_1_data_450 = { 3295.0f, 1309.0f, 4016.0f };
HuVecF lbl_1_data_45C = { 315.0f, 30.0f, 0.0f };
float lbl_1_data_468 = 2000.0f;
HuVecF lbl_1_data_46C = { 1890.0f, 209.0f, 3035.0f };
HuVecF lbl_1_data_478 = { 349.0f, -60.0f, 0.0f };
float lbl_1_data_484 = 1200.0f;
HuVecF lbl_1_data_488 = { -3304.0f, 1138.0f, 4758.0f };
HuVecF lbl_1_data_494 = { 352.0f, 351.0f, 0.0f };
float lbl_1_data_4A0 = 1500.0f;

void fn_1_24C4(void)
{
    int i;
    W05_WORK *work = lbl_1_bss_8;
    int winId;
    HuVec2f pos;

    for (i = 0; i < 4; i++) {
        mbPlayerDispSet(i, FALSE);
    }
    mbCameraCenterSetV(&lbl_1_data_488);
    mbCameraRotSetV(&lbl_1_data_494);
    mbCameraZoomSet(lbl_1_data_4A0);
    mbWipeFadeIn();
    mbTelopTimeChangeCreate();
    while (mbTelopTimeChangeCheck()) {
        HuPrcVSleep();
    }
    mbWipeFadeOut();
    HuPrcVSleep();
    mbCameraCenterSetV(&lbl_1_data_3A8);
    mbCameraRotSetV(&lbl_1_data_3B4);
    mbCameraZoomSet(lbl_1_data_3C0);
    mbCameraCenterSetV(&lbl_1_data_418);
    mbCameraRotSetV(&lbl_1_data_424);
    mbCameraZoomSet(lbl_1_data_430);
    if (!work->unk2C4) {
        mbCameraMovePos(&lbl_1_data_434, &lbl_1_data_440, NULL, lbl_1_data_44C, -1.0f, 160);
    }
    winId = mbWinCreateHelp(0x26000C);
    mbWinPosGet(winId, &pos);
    pos.y = 408.0f;
    mbWinPosSet(winId, pos.x, pos.y);
    work->unk2C8 = 1;
    if (!work->unk2C4) {
        mbWipeFadeIn();
    }
    for (i = 0; i < 60.0f; i++) {
        fn_1_285C();
    }
    for (i = 0; i < 60.0f; i++) {
        fn_1_285C();
    }
    if (!work->unk2C4) {
        mbWipeFadeOut();
    }
    mbWipeWait();
    while (!work->unk2C4 && !mbCameraMoveCheck()) {
        fn_1_285C();
    }
    mbCameraEyeSetV(&lbl_1_data_450);
    mbCameraCenterSetV(&lbl_1_data_450);
    mbCameraRotSetV(&lbl_1_data_45C);
    mbCameraZoomSet(lbl_1_data_468);
    mbCameraMoveOnSet(FALSE);
    fn_1_285C();
    mbCameraMoveOnSet(TRUE);
    if (!work->unk2C4) {
        mbCameraMovePos(&lbl_1_data_46C, &lbl_1_data_478, NULL, lbl_1_data_484, -1.0f, 300);
    }
    if (!work->unk2C4) {
        mbWipeFadeIn();
    }
    for (i = 0; i < 120.0f; i++) {
        fn_1_285C();
    }
    if (!work->unk2C4) {
        mbWipeFadeOut();
    }
    mbWipeWait();
    fn_1_285C();
    mbWipeWait();
    for (i = 0; i < 4; i++) {
        mbPlayerDispSet(i, TRUE);
    }
    work->unk2C8 = 0;
    mbWinKill(winId);
}

void fn_1_285C(void)
{
    W05_WORK *work = lbl_1_bss_8;

    if (work->unk2C4 && work->unk2C8) {
        if (!mbWipeSpecialCheck() && !mbWipeSpecialStatGet()) {
            mbWipeFadeOut();
        }
    } else {
        HuPrcVSleep();
    }
}

int fn_1_28C8(int playerNo, int linkNum, s16 *linkTbl, BOOL partyF)
{
    static const s8 comChanceTbl[4] = { 30, 20, 10, 0 };
    W05_WORK *work = lbl_1_bss_8;
    int i;
    int choice;
    int step;
    int minStep;
    int type;
    int maxStep;

    choice = -1;
    minStep = 9999;
    maxStep = 0;
    switch (lbl_1_bss_4->state) {
        case 0:
            type = 7;
            break;
        default:
            type = 10;
            break;
    }
    if (partyF) {
        for (i = 0; i < linkNum; i++) {
            step = mbMasuFind_TypeStepGet2(linkTbl[i], type, TRUE, TRUE);
            if (step < minStep) {
                choice = i;
                minStep = step;
            }
        }
        return choice;
    }
    if (type == 7) {
        for (i = 0; i < linkNum; i++) {
            step = mbMasuFind_TypeStepGet2(linkTbl[i], type, TRUE, TRUE);
            if (step < minStep) {
                choice = i;
                minStep = step;
            }
        }
        if (choice < 0 || (minStep > 20 && mbRandMod(100) < comChanceTbl[GwPlayer[playerNo].comDif])) {
            i = 0;
            while (TRUE) {
                if (mbMasuGet(linkTbl[i])->linkNum != 0 && mbRandMod(1000) < 500) {
                    break;
                }
                if (++i >= linkNum) {
                    i = 0;
                }
            }
            choice = i;
        }
        return choice;
    } else {
        for (i = 0; i < linkNum; i++) {
            step = mbMasuFind_TypeStepGet2(linkTbl[i], type, TRUE, TRUE);
            if (step > maxStep) {
                choice = i;
                maxStep = step;
            }
        }
        if (choice < 0 || (maxStep > 20 && mbRandMod(100) < comChanceTbl[GwPlayer[playerNo].comDif])) {
            i = 0;
            while (TRUE) {
                if (mbMasuGet(linkTbl[i])->linkNum != 0 && mbRandMod(1000) < 500) {
                    break;
                }
                if (++i >= linkNum) {
                    i = 0;
                }
            }
            choice = i;
        }
        return choice;
    }
}

void fn_1_2B50(void)
{
}

/* @@PART2@@ */
void fn_1_2B54(void)
{
    W05_WORK *work = lbl_1_bss_8;
    int objId;

    work->unk198[0] = objId = mbObjCreate(W05_DATANUM(0x20), NULL, FALSE);
    mbObjMotionSpeedSet(objId, 0.0f);
    mbObjMotionTimeSet(objId, 0.0f);
    work->unk198[1] = objId = mbObjCreate(W05_DATANUM(0x21), NULL, FALSE);
    mbObjMotionSpeedSet(objId, 0.0f);
    mbObjMotionTimeSet(objId, 0.0f);
    work->unk178 = objId = mbObjCreate(W05_DATANUM(0x18), NULL, FALSE);
    mbObjMotionSpeedSet(objId, 0.0f);
    mbObjMotionTimeSet(objId, 0.0f);
    work->unk17C = objId = mbObjCreate(W05_DATANUM(0x19), NULL, FALSE);
    mbObjMotionSpeedSet(objId, 0.0f);
    mbObjHookSet(work->unk178, "haghook", objId);
    work->unk180 = objId = mbObjCreate(W05_DATANUM(0x1A), NULL, FALSE);
    mbObjMotionSpeedSet(objId, 0.0f);
    mbObjMotionTimeSet(objId, 0.0f);
    work->unk184 = objId = mbObjCreate(W05_DATANUM(0x1B), NULL, FALSE);
    mbObjMotionSpeedSet(objId, 0.0f);
    mbObjMotionTimeSet(objId, mbObjMotionMaxTimeGet(objId) / 2);
    mbObjHookSet(work->unk180, "daihook", objId);
    work->unk188 = objId = mbObjCreate(W05_DATANUM(0x1C), NULL, FALSE);
    mbObjMotionSpeedSet(objId, 0.0f);
    mbObjMotionTimeSet(objId, mbObjMotionMaxTimeGet(objId) / 3.0f);
    mbObjHookSet(work->unk184, "canonhook", objId);
    work->unk18C = objId = mbObjCreate(W05_DATANUM(0x1D), NULL, FALSE);
    mbObjMotionSpeedSet(objId, 0.0f);
    mbObjMotionTimeSet(objId, 0.0f);
    mbObjHookSet(work->unk180, "yukahook", objId);
    work->unk194 = objId = mbObjCreate(W05_DATANUM(0x1E), NULL, FALSE);
    mbObjMotionSpeedSet(objId, 0.0f);
    mbObjMotionTimeSet(objId, 0.0f);
    mbObjHookSet(work->unk188, "canonhook2", objId);
    work->unk190 = objId = mbObjCreate(W05_DATANUM(0x1F), NULL, FALSE);
    mbObjDispSet(work->unk190, FALSE);
    mbObjLayerSet(work->unk190, 3);
    fn_1_3308(1);
    fn_1_3540();
}

void fn_1_3308(int no)
{
    W05_WORK *work = lbl_1_bss_8;

    mbObjHookReset(work->unk198[0]);
    mbObjHookReset(work->unk198[1]);
    work->unk1A4 = -1;
    work->unk1A8 = -1;
    switch (lbl_1_bss_4->state) {
        case 0:
            mbObjMotionSpeedSet(work->unk198[no], 0.0f);
            mbObjMotionTimeSet(work->unk198[no], 0.0f);
            mbObjHookSet(work->unk198[no], lbl_1_data_40[no][1], work->unk178);
            mbObjHookSet(work->unk198[no], lbl_1_data_40[no][0], work->unk180);
            break;
        case 1:
        default:
            mbObjMotionSpeedSet(work->unk198[no], 0.0f);
            mbObjMotionTimeSet(work->unk198[no], 0.0f);
            mbObjHookSet(work->unk198[no], lbl_1_data_40[no][0], work->unk178);
            mbObjHookSet(work->unk198[no], lbl_1_data_40[no][1], work->unk180);
            break;
    }
    if (work->unk254) {
        if (lbl_1_bss_4->state == 0) {
            mbObjMotionTimeSet(work->unk24C, 0.0f);
        } else {
            mbObjMotionTimeSet(work->unk24C, mbObjMotionMaxTimeGet(work->unk24C) / 2);
        }
    }
}

void fn_1_3540(void)
{
    W05_WORK *work = lbl_1_bss_8;
    int i;
    int masuId;

    for (i = 1; i < mbMasuNumGet(); i++) {
        if (mbMasuTypeGet(i) == 7 || mbMasuTypeGet(i) == 10) {
            break;
        }
    }
    masuId = i;
    switch (lbl_1_bss_4->state) {
        case 0:
            mbMasuTypeSet(masuId, 7);
            break;
        default:
            mbMasuTypeSet(masuId, 10);
            break;
    }
}

HuVecF lbl_1_data_4D4 = { 16.0f, 294.0f, 2384.0f };
HuVecF lbl_1_data_4E0 = { -35.0f, 0.0f, 0.0f };

void fn_1_35F0(BOOL fadeF, BOOL specialF, BOOL messF)
{
    W05_WORK *work = lbl_1_bss_8;
    int objId;
    int i;
    int seNo;
    float maxTime;
    float t;

    mbCameraStackPush();
    if (fadeF) {
        if (specialF) {
            mbWipeSpecialFadeInCreate(1, 1);
        } else {
            mbWipeDissolveFadeOutTime(1);
        }
    }
    mbCameraMoveWait();
    objId = mbObjCreate(DATANUM(DATA_capsule, 0x44), NULL, FALSE);
    mbObjDispSet(objId, FALSE);
    mbObjPosSetV(objId, &lbl_1_data_4D4);
    mbCameraMoveObj(objId, &lbl_1_data_4E0, NULL, 5482.0f, -1.0f, -1);
    mbCameraMoveWait();
    for (i = 0; i < 4; i++) {
        mbPlayerDispSet(i, FALSE);
    }
    switch (lbl_1_bss_4->state) {
        case 0:
            fn_1_3308(0);
            if (specialF) {
                mbWipeSpecialFadeOutCreate(1, 60);
            } else {
                mbWipeDissolveFadeInTime(60);
            }
            if (messF) {
                mbWinCreate(2, 0x330031, mbGuideSpeakerNoGet());
                mbWinTopWait();
            }
            seNo = mbAudFXPlay(0x5E7);
            mbObjMotionSpeedSet(work->unk198[0], 1.0f);
            mbObjMotionTimeSet(work->unk198[0], 0.0f);
            mbObjMotionTimeSet(work->unk17C, 0.0f);
            mbObjMotionSpeedSet(work->unk17C, 1.0f);
            work->unk1B0 = 1;
            work->unk1EC = 1;
            work->unk1AC = 1;
            while (!mbObjMotionEndCheck(work->unk198[0])) {
                maxTime = mbObjMotionMaxTimeGet(work->unk198[0]);
                t = mbObjMotionTimeGet(work->unk198[0]) / maxTime;
                t = HuSin(180.0f * t);
                work->unk1B4 = t;
                work->unk1B8 = t;
                HuPrcVSleep();
            }
            mbAudFXStop(seNo);
            work->unk1B0 = 0;
            work->unk1EC = 0;
            work->unk1AC = 0;
            if (messF) {
                mbWinCreate(2, 0x330032, mbGuideSpeakerNoGet());
                mbWinTopWait();
            }
            if (specialF) {
                mbWipeSpecialFadeInCreate(1, 1);
            } else {
                mbWipeDissolveFadeOutTime(1);
            }
            if (!messF) {
                lbl_1_bss_4->state = 1;
            }
            fn_1_3308(1);
            fn_1_3540();
            break;
        case 1:
        default:
            lbl_1_bss_4->state = 1;
            fn_1_3308(0);
            if (specialF) {
                mbWipeSpecialFadeOutCreate(1, 60);
            } else {
                mbWipeDissolveFadeInTime(60);
            }
            seNo = mbAudFXPlay(0x5E7);
            mbObjMotionSpeedSet(work->unk198[0], 1.0f);
            mbObjMotionTimeSet(work->unk198[0], 0.0f);
            work->unk1B0 = 1;
            work->unk1EC = 1;
            work->unk1AC = 1;
            mbObjMotionTimeSet(work->unk17C, 0.0f);
            mbObjMotionSpeedSet(work->unk17C, 1.0f);
            while (!mbObjMotionEndCheck(work->unk198[0])) {
                maxTime = mbObjMotionMaxTimeGet(work->unk198[0]);
                t = mbObjMotionTimeGet(work->unk198[0]) / maxTime;
                t = HuSin(180.0f * t);
                work->unk1B4 = t;
                work->unk1B8 = t;
                HuPrcVSleep();
            }
            mbAudFXStop(seNo);
            work->unk1B0 = 0;
            work->unk1EC = 0;
            work->unk1AC = 0;
            if (specialF) {
                mbWipeSpecialFadeInCreate(1, 1);
            } else {
                mbWipeDissolveFadeOutTime(1);
            }
            lbl_1_bss_4->state = 0;
            fn_1_3308(1);
            fn_1_3540();
            break;
    }
    mbCameraStackPop(1);
    if (!messF) {
        mbCameraPlayerViewSet(GwSystem.turnPlayerNo, 0);
        mbCameraMoveWait();
    }
    mbObjKill(objId);
    for (i = 0; i < 4; i++) {
        mbPlayerDispSet(i, TRUE);
    }
    if (fadeF) {
        if (specialF) {
            mbWipeSpecialFadeOutCreate(1, 60);
        } else {
            mbWipeDissolveFadeInTime(60);
        }
    }
}

void fn_1_42B4(int playerNo)
{
    W05_WORK *work = lbl_1_bss_8;

    switch (lbl_1_bss_4->state) {
        case 0:
            fn_1_433C(playerNo);
            break;
        case 1:
            fn_1_5900(playerNo);
            break;
        default:
            fn_1_5900(playerNo);
            break;
    }
    HuDataDirClose(DATA_capsulechar1);
}

void fn_1_433C(int playerNo)
{
    int motTbl[16];
    HuVecF playerPos;
    HuVecF posA;
    HuVecF posB;
    HuVecF dir;
    HuVecF rot;
    HuVecF pos;
    s32 statId;
    int seNo;
    float angle;
    W05_WORK *work = lbl_1_bss_8;
    int objId;
    int i;
    int masuId;
    int prevMasuId;
    float t;
    float rotY;
    float maxTime;

    mbMoveNumDispSet(playerNo, FALSE);
    mbPlayerMotionShiftSet(playerNo, 1, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
    if ((statId = mbBGRead(DATANUM(DATA_capsulechar1, 0))) != -1) {
        mbBGReadWait(statId);
    }
    motTbl[0] = DATANUM(DATA_capsulechar1, 0x0F);
    motTbl[1] = DATANUM(DATA_capsulechar1, 0x13);
    motTbl[2] = DATANUM(DATA_capsulechar1, 0x14);
    motTbl[3] = DATANUM(DATA_capsulechar1, 0x18);
    motTbl[4] = DATANUM(DATA_capsulechar1, 0x19);
    motTbl[5] = DATANUM(DATA_capsulechar1, 0x1A);
    motTbl[6] = -1;
    objId = mbObjCreate(DATANUM(DATA_capsulechar1, 0x0E), motTbl, FALSE);
    mbObjMotionSet(objId, 1, HU3D_MOTATTR_LOOP);
    mbObjDispSet(objId, FALSE);
    mbObjLayerSet(objId, 3);
    HuPrcVSleep();
    mbPlayerPosGet(playerNo, &playerPos);
    fn_1_76A4(0, &posA, NULL, NULL);
    fn_1_76A4(1, &posB, NULL, NULL);
    mbPlayerColSnapPlayerSet(playerNo, FALSE);
    VECSubtract(&posA, &playerPos, &dir);
    mbPlayerRotSet(playerNo, 0.0f, 180.0 * (atan2(dir.x, dir.z) / M_PI), 0.0f);
    mbPlayerMotionShiftSet(playerNo, 4, 0.0f, 8.0f, 0);
    for (i = 0; i <= 30.0f; i++) {
        t = i / 30.0f;
        fn_1_76A4(0, &posA, NULL, NULL);
        pos.x = playerPos.x + t * (posA.x - playerPos.x);
        pos.y = playerPos.y + t * (posA.y - playerPos.y) + 200.0 * HuSin(180.0f * t);
        pos.z = playerPos.z + t * (posA.z - playerPos.z);
        mbPlayerPosSetV(playerNo, &pos);
        HuPrcVSleep();
    }
    mbPlayerMotionShiftSet(playerNo, 1, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
    fn_1_80AC(playerNo, 0);
    work->unk1D4 = 1.0f;
    mbMusBoardFadeOut(0, 0, 1000, 1000, 30, FALSE);
    VECSubtract(&posB, &posA, &dir);
    mbPlayerRotateStart(playerNo, 180.0 * (atan2(dir.x, dir.z) / M_PI), 15);
    while (!mbPlayerRotateCheck(playerNo)) {
        HuPrcVSleep();
    }
    mbCameraPlayerViewSet(GwSystem.turnPlayerNo, 1);
    mbCameraMoveWait();
    mbAudFXPlay(0x5E8);
    mbObjDispSet(objId, TRUE);
    for (i = 0; i <= mbObjMotionMaxTimeGet(work->unk178); i++) {
        mbObjMotionTimeSet(work->unk178, i);
        fn_1_76A4(0, &posA, NULL, NULL);
        fn_1_76A4(1, &posB, NULL, NULL);
        VECSubtract(&posA, &posB, &dir);
        mbPlayerPosSetV(playerNo, &posA);
        mbObjPosSetV(objId, &posB);
        mbObjRotSet(objId, 0.0f, 180.0 * (atan2(dir.x, dir.z) / M_PI), 0.0f);
        HuPrcVSleep();
    }
    fn_1_80D4(objId, 1);
    mbAudFXDelaySet(30);
    mbAudFXPlay(0x3A8);
    mbev_CapPlayerMotShiftSet(objId, 2, 0, TRUE);
    mbev_CapPlayerMotShiftSet(objId, 1, HU3D_MOTATTR_LOOP, TRUE);
    if (mbPlayerCoinGet(playerNo) >= 20) {
        {
            int mess;
            if (!GwSystem.curTime) {
                mess = 0x330000;
            } else {
                mess = 0x330006;
            }
            mbWinCreateChoice(1, mess, mbGuideSpeakerNoGet(), 0);
        }
        if (GwPlayer[playerNo].comF) {
            mbComChoiceLeftSet();
        }
        mbWinTopWait();
        if (mbWinTopChoiceGet() == 0) {
            mbAudFXDelaySet(30);
            mbAudFXPlay(0x3A7);
            {
                int mess;
                if (!GwSystem.curTime) {
                    mess = 0x330001;
                } else {
                    mess = 0x330007;
                }
                mbWinCreate(2, mess, mbGuideSpeakerNoGet());
            }
            mbWinTopWait();
            mbPlayerRotateStart(playerNo, 0, 15);
            while (!mbPlayerRotateCheck(playerNo)) {
                HuPrcVSleep();
            }
            mbCoinAddDispExec(playerNo, -20, TRUE, FALSE);
            mbAudFXDelaySet(30);
            mbAudFXPlay(0x3A7);
            mbev_CapObjMotionSet(objId, 30, 6, 1, 0, HU3D_MOTATTR_LOOP, TRUE, TRUE);
            mbStarGetExec(playerNo);
            mbPlayerMotionShiftSet(playerNo, 1, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
            mbMusPlay(0, 30, 127, 0);
        } else {
            mbAudFXDelaySet(30);
            mbAudFXPlay(0x3A9);
            mbObjMotionShiftSet(objId, 5, 0.0f, 8.0f, 0);
            {
                int mess;
                if (!GwSystem.curTime) {
                    mess = 0x330003;
                } else {
                    mess = 0x330009;
                }
                mbWinCreate(2, mess, mbGuideSpeakerNoGet());
            }
            mbWinTopWait();
        }
    } else {
        mbAudFXDelaySet(30);
        mbAudFXPlay(0x3A9);
        mbObjMotionShiftSet(objId, 3, 0.0f, 8.0f, 0);
        {
            int mess;
            if (!GwSystem.curTime) {
                mess = 0x330002;
            } else {
                mess = 0x330008;
            }
            mbWinCreate(2, mess, mbGuideSpeakerNoGet());
        }
        mbWinTopWait();
    }
    mbObjMotionShiftSet(objId, 1, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
    {
        int mess;
        if (!GwSystem.curTime) {
            mess = 0x330004;
        } else {
            mess = 0x33000A;
        }
        mbWinCreate(2, mess, mbGuideSpeakerNoGet());
    }
    mbWinTopWait();
    for (i = 0; i < 4; i++) {
        if (i != playerNo) {
            mbPlayerDispSet(i, FALSE);
        }
    }
    mbCameraPlayerViewSet(GwSystem.turnPlayerNo, 2);
    mbCameraMoveWait();
    mbev_CapPlayerMotShiftSet(objId, 4, 0, TRUE);
    mbObjMotionShiftSet(objId, 1, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
    mbObjMotionSpeedSet(work->unk198[1], 0.0f);
    mbObjMotionTimeSet(work->unk198[1], 0.0f);
    mbObjHookSet(work->unk198[1], lbl_1_data_40[1][1], work->unk178);
    VECSubtract(&posA, &posB, &dir);
    mbPlayerRotateStart(playerNo, 180.0 * (atan2(dir.x, dir.z) / M_PI), 15);
    while (!mbPlayerRotateCheck(playerNo)) {
        HuPrcVSleep();
    }
    mbObjMotionTimeSet(work->unk17C, 0.0f);
    mbObjMotionSpeedSet(work->unk17C, 1.0f);
    work->unk1B0 = 1;
    work->unk1EC = 1;
    seNo = mbAudFXPlay(0x5E7);
    maxTime = 2.0f * (mbObjMotionMaxTimeGet(work->unk198[1]) / 5.0f);
    omVibrate(playerNo, 240, 4, 4);
    for (i = 0; i <= maxTime; i++) {
        work->unk1B4 = HuSin(180.0f * (i / maxTime));
        work->unk1B8 = 0.0f;
        mbObjMotionTimeSet(work->unk198[1], i);
        fn_1_76A4(0, &posA, NULL, NULL);
        fn_1_76A4(1, &posB, NULL, NULL);
        VECSubtract(&posA, &posB, &dir);
        mbPlayerPosSetV(playerNo, &posA);
        mbPlayerRotSet(playerNo, 0.0f, 180.0 * (atan2(dir.x, dir.z) / M_PI), 0.0f);
        mbObjPosSetV(objId, &posB);
        mbObjRotSet(objId, 0.0f, 180.0 * (atan2(dir.x, dir.z) / M_PI), 0.0f);
        HuPrcVSleep();
    }
    mbObjMotionSpeedSet(work->unk198[1], 0.0f);
    mbAudFXStop(seNo);
    work->unk1B0 = 0;
    work->unk1EC = 0;
    for (i = 1; i < mbMasuNumGet(); i++) {
        if (mbMasuAttrGet(i) == 0x8000) {
            masuId = i;
            break;
        }
    }
    if (i >= mbMasuNumGet()) {
        masuId = GwPlayer[playerNo].masuId;
    }
    prevMasuId = mbev_CapMasuPrevGet(masuId, &posA);
    mbPlayerPosGet(playerNo, &playerPos);
    mbev_PlayerColMasuSet(playerNo, prevMasuId, FALSE);
    fn_1_80AC(-1, 0);
    VECSubtract(&posA, &playerPos, &dir);
    mbPlayerRotSet(playerNo, 0.0f, 180.0 * (atan2(dir.x, dir.z) / M_PI), 0.0f);
    mbPlayerMotionShiftSet(playerNo, 4, 0.0f, 8.0f, 0);
    for (i = 0; i <= 30.0f; i++) {
        t = i / 30.0f;
        pos.x = playerPos.x + t * (posA.x - playerPos.x);
        pos.y = playerPos.y + t * (posA.y - playerPos.y) + 200.0 * HuSin(180.0f * t);
        pos.z = playerPos.z + t * (posA.z - playerPos.z);
        mbPlayerPosSetV(playerNo, &pos);
        HuPrcVSleep();
    }
    mbPlayerMotionShiftSet(playerNo, 1, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
    GwPlayer[playerNo].masuId = prevMasuId;
    mbPlayerPosGet(playerNo, &playerPos);
    mbMasuPosGet(masuId, &posA);
    VECSubtract(&posA, &playerPos, &dir);
    mbPlayerRotSet(playerNo, 0.0f, 180.0 * (atan2(dir.x, dir.z) / M_PI), 0.0f);
    mbPlayerMotionShiftSet(playerNo, 3, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
    for (i = 1; i <= 30.0f; i++) {
        t = i / 30.0f;
        pos.x = playerPos.x + t * (posA.x - playerPos.x);
        pos.y = playerPos.y + t * (posA.y - playerPos.y);
        pos.z = playerPos.z + t * (posA.z - playerPos.z);
        mbPlayerPosSetV(playerNo, &pos);
        HuPrcVSleep();
    }
    mbPlayerMotionShiftSet(playerNo, 1, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
    GwPlayer[playerNo].masuId = masuId;
    mbPlayerColSnapPlayerSet(playerNo, TRUE);
    mbPlayerRotateStart(playerNo, 0, 15);
    while (!mbPlayerRotateCheck(playerNo)) {
        HuPrcVSleep();
    }
    fn_1_76A4(1, &posB, &rot, NULL);
    mbPlayerRotGet(playerNo, &posA);
    VECSubtract(&posA, &posB, &dir);
    rotY = rot.y;
    angle = 180.0 * (atan2(dir.x, dir.z) / M_PI);
    for (i = 0; i <= 20; i++) {
        mbObjRotSet(objId, 0.0f, mbev_CapAngleSumLerp(i / 20.0f, rotY, rotY), 0.0f);
        HuPrcVSleep();
    }
    mbAudFXPlay(0x3A8);
    mbObjMotionShiftSet(objId, 6, 0.0f, 8.0f, 0);
    {
        int mess;
        if (!GwSystem.curTime) {
            mess = 0x330005;
        } else {
            mess = 0x33000B;
        }
        mbWinCreate(2, mess, mbGuideSpeakerNoGet());
    }
    mbWinTopWait();
    mbMusBoardFadeOut(0, 0, 1000, 1000, -1, FALSE);
    mbWipeSpecialFadeInCreate(3, 1);
    mbObjMotionTimeSet(work->unk178, 0.0f);
    mbObjMotionSpeedSet(work->unk178, 0.0f);
    fn_1_80D4(-1, 0);
    lbl_1_bss_4->state = 2;
    fn_1_3308(1);
    fn_1_3540();
    for (i = 0; i < 4; i++) {
        mbPlayerDispSet(i, TRUE);
    }
    mbev_PlayerColMasu(playerNo, GwPlayer[playerNo].masuId, TRUE);
    mbObjKill(objId);
    mbWipeSpecialFadeOutCreate(3, 60);
    mbMoveNumDispSet(playerNo, TRUE);
}

/* @@PART3@@ */
void fn_1_5900(int playerNo)
{
    W05_WORK *work = lbl_1_bss_8;
    s32 statId;
    int objId;
    int camObj;
    OMOBJ *obj;
    int i;
    int masuId;
    s32 seNo;
    float t;
    float maxTime;
    HuVecF playerPos;
    HuVecF pos;
    HuVecF pos2;
    HuVecF dir;
    HuVecF rot;
    HuVecF ctrl;
    HuVecF prevPos;
    HuVecF tmp;
    HuVecF hookPos;
    HuVecF hookRot;
    GXColor color;
    Mtx mtx;
    int motTbl[16];

    mbMoveNumDispSet(playerNo, FALSE);
    mbPlayerMotionShiftSet(playerNo, 1, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
    statId = mbBGRead(DATANUM(DATA_capsulechar1, 0));
    if (statId != -1) {
        mbBGReadWait(statId);
    }
    motTbl[0] = DATANUM(DATA_capsulechar1, 0x01);
    motTbl[1] = DATANUM(DATA_capsulechar1, 0x03);
    motTbl[2] = DATANUM(DATA_capsulechar1, 0x04);
    motTbl[3] = DATANUM(DATA_capsulechar1, 0x08);
    motTbl[4] = DATANUM(DATA_capsulechar1, 0x0A);
    motTbl[5] = -1;
    objId = mbObjCreate(DATANUM(DATA_capsulechar1, 0), motTbl, FALSE);
    mbObjMotionSet(objId, 1, HU3D_MOTATTR_LOOP);
    mbObjDispSet(objId, FALSE);
    mbObjLayerSet(objId, 3);
    HuPrcVSleep();
    mbPlayerPosGet(playerNo, &playerPos);
    fn_1_7AF8(0, &pos, NULL, NULL);
    fn_1_7AF8(1, &pos2, NULL, NULL);
    mbPlayerColSnapPlayerSet(playerNo, FALSE);
    VECSubtract(&pos, &playerPos, &dir);
    mbPlayerRotSet(playerNo, 0.0f, HuAtan(dir.x, dir.z), 0.0f);
    mbPlayerMotionShiftSet(playerNo, 4, 0.0f, 8.0f, HU3D_MOTATTR_NONE);
    for (i = 0; i <= 30.0f; i++) {
        t = i / 30.0f;
        fn_1_7AF8(0, &pos, NULL, NULL);
        tmp.x = playerPos.x + t * (pos.x - playerPos.x);
        tmp.y = playerPos.y + t * (pos.y - playerPos.y) + 200.0 * HuSin(180.0f * t);
        tmp.z = playerPos.z + t * (pos.z - playerPos.z);
        mbPlayerPosSetV(playerNo, &tmp);
        HuPrcVSleep();
    }
    mbPlayerMotionShiftSet(playerNo, 1, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
    fn_1_80FC(playerNo, 0);
    work->unk1D8 = 1.0f;
    mbMusBoardFadeOut(0, 0, 1000, 1000, 28, FALSE);
    camObj = mbObjCreate(DATANUM(DATA_capsule, 0x44), NULL, FALSE);
    mbObjDispSet(camObj, FALSE);
    mbObjPosSetV(camObj, &pos);
    tmp.x = tmp.z = 0.0f;
    tmp.y = 100.0f;
    mbCameraMoveObj(camObj, NULL, &tmp, 2000.0f, -1.0f, 12);
    mbCameraMoveWait();
    VECSubtract(&pos2, &pos, &dir);
    mbev_CapPlayerRotate(playerNo, HuAtan(dir.x, dir.z));
    mbAudFXPlay(0x5E8);
    mbObjDispSet(objId, TRUE);
    for (i = 0; i <= mbObjMotionMaxTimeGet(work->unk180); i++) {
        mbObjMotionTimeSet(work->unk180, i);
        fn_1_7AF8(0, &pos, NULL, NULL);
        fn_1_7AF8(1, &pos2, NULL, NULL);
        VECSubtract(&pos, &pos2, &dir);
        mbPlayerPosSetV(playerNo, &pos);
        mbObjPosSetV(objId, &pos2);
        mbObjRotSet(objId, 0.0f, HuAtan(dir.x, dir.z), 0.0f);
        HuPrcVSleep();
    }
    fn_1_8124(objId, 1);
    mbAudFXDelaySet(30);
    mbAudFXPlay(0x3CB);
    if (mbPlayerStarGet(playerNo) >= 1) {
        mbev_CapPlayerMotShiftSet(objId, 2, HU3D_MOTATTR_NONE, TRUE);
        mbObjMotionShiftSet(objId, 1, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
        mbWinCreate(2, 0x33000C, 13);
        mbWinTopWait();
    } else {
        mbev_CapPlayerMotShiftSet(objId, 2, HU3D_MOTATTR_NONE, TRUE);
        mbObjMotionShiftSet(objId, 1, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
        mbWinCreate(2, 0x33000D, 13);
        mbWinTopWait();
        mbAudFXDelaySet(30);
        mbAudFXPlay(0x3CC);
        mbObjMotionShiftSet(objId, 5, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
        mbWinCreate(2, 0x33000E, 13);
        mbWinTopWait();
        mbAudFXDelaySet(30);
        mbAudFXPlay(0x3CB);
        mbObjMotionShiftSet(objId, 2, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
        mbWinCreate(2, 0x330010, 13);
        mbWinTopWait();
    }
    mbWinCreate(2, 0x33000F, 13);
    mbWinTopWait();
    mbAudFXDelaySet(30);
    mbAudFXPlay(0x3CD);
    mbObjMotionShiftSet(objId, 3, 0.0f, 8.0f, HU3D_MOTATTR_NONE);
    mbZtarGetExec(playerNo);
    mbMusPlay(0, 28, 127, 0);
    mbAudFXDelaySet(30);
    mbAudFXPlay(0x3CB);
    mbObjMotionShiftSet(objId, 2, 0.0f, 8.0f, HU3D_MOTATTR_NONE);
    mbWinCreate(2, 0x330011, 13);
    mbWinTopWait();
    mbAudFXDelaySet(30);
    mbAudFXPlay(0x3CD);
    mbev_CapPlayerMotShiftSet(objId, 3, HU3D_MOTATTR_NONE, TRUE);
    mbPlayerMotionShiftSet(playerNo, 9, 0.0f, 8.0f, HU3D_MOTATTR_NONE);
    HuPrcSleep(6);
    mbAudFXPlay(0x5F3);
    mbObjMotionTimeSet(work->unk18C, 0.0f);
    mbObjMotionSpeedSet(work->unk18C, 1.0f);
    if (GwPlayer[playerNo].metalF) {
        mbPlayerEffectSet(playerNo, FALSE);
    }
    do {
        fn_1_7AF8(0, &pos, &rot, NULL);
        mbPlayerPosSetV(playerNo, &pos);
        mbPlayerRotSetV(playerNo, &rot);
        HuPrcVSleep();
    } while (mbObjMotionTimeGet(work->unk18C) < mbObjMotionMaxTimeGet(work->unk18C));
    mbObjMotionShiftSet(objId, 2, 0.0f, 8.0f, HU3D_MOTATTR_NONE);
    mbObjPosGet(camObj, &playerPos);
    pos.x = 100.0f + playerPos.x;
    pos.y = 300.0f + playerPos.y;
    pos.z = playerPos.z - 300.0f;
    for (i = 1; i < 60.0f; i++) {
        t = i / 60.0f;
        mbev_CapVecChase(t, &playerPos, &pos, &tmp);
        mbObjPosSetV(camObj, &tmp);
        HuPrcVSleep();
    }
    mbCameraMoveWait();
    HuPrcSleep(60);
    mbObjMotionShiftSet(objId, 1, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
    fn_1_80FC(-1, 0);
    mbPlayerMotionSet(playerNo, 1, HU3D_MOTATTR_NONE);
    obj = omAddObjEx(mbObjMan, 0x8000, 0, 0, -1, fn_1_814C);
    obj->work[0] = 0;
    obj->work[1] = 0;
    obj->work[2] = 0;
    obj->work[3] = playerNo;
    HuPrcSleep(30);
    seNo = mbAudFXPlay(0x5E9);
    maxTime = mbObjMotionMaxTimeGet(work->unk184);
    for (i = 1; i <= 105.0f; i++) {
        t = i / 105.0f;
        mbObjMotionTimeSet(work->unk184, (maxTime / 2) + ((maxTime / 5.0f) * HuSin(360.0f * t)));
        HuPrcVSleep();
    }
    if (seNo != 0) {
        mbAudFXStop(seNo);
    }
    HuPrcSleep(6);
    seNo = mbAudFXPlay(0x5E9);
    maxTime = mbObjMotionMaxTimeGet(work->unk188);
    for (i = 1; i <= 120.0f; i++) {
        t = i / 120.0f;
        mbObjMotionTimeSet(work->unk188, (maxTime / 3.0f) + ((maxTime / 2) * HuSin(360.0f * t)) + ((maxTime / 4) * HuSin(90.0f * t)));
        HuPrcVSleep();
    }
    if (seNo != 0) {
        mbAudFXStop(seNo);
    }
    mbAudFXPlay(0x5F2);
    HuPrcSleep(6);
    mbev_CapPlayerMotShiftSet(objId, 3, HU3D_MOTATTR_NONE, TRUE);
    mbObjMotionTimeSet(work->unk194, 0.0f);
    mbObjMotionSpeedSet(work->unk194, 2.0f);
    while (mbObjMotionTimeGet(work->unk194) < mbObjMotionMaxTimeGet(work->unk194)) {
        HuPrcVSleep();
    }
    mbAudFXPlay(0x5EA);
    mbCameraShakeSet(12, 50.0f);
    obj->work[0]++;
    fn_1_7AF8(3, NULL, &hookRot, NULL);
    fn_1_7AF8(4, &hookPos, NULL, NULL);
    hookPos.x += 0.5 * (100.0 * (HuCos(hookRot.x) * HuSin(hookRot.y)));
    hookPos.y += 0.5 * (100.0 * HuSin(hookRot.x));
    hookPos.z += 0.5 * (100.0 * (HuCos(hookRot.x) * HuCos(hookRot.y)));
    fn_1_1F57C(hookPos, hookRot, 16);
    omVibrate(playerNo, 20, 20, 0);
    work->unk1DC = 0.0f;
    work->unk1E0 = -1.0f;
    if (GwPlayer[playerNo].metalF) {
        mbPlayerEffectSet(playerNo, TRUE);
    }
    HuPrcSleep(60);
    mbWipeSpecialFadeInCreate(3, 1);
    fn_1_8124(-1, 0);
    for (i = 1; i < mbMasuNumGet(); i++) {
        if (mbMasuAttrGet(i) == 0x8000) {
            masuId = i;
            break;
        }
    }
    if (i >= mbMasuNumGet()) {
        masuId = GwPlayer[playerNo].masuId;
    }
    mbMasuPosGet(masuId, &pos);
    mbObjPosSetV(camObj, &pos);
    mbCameraMoveOnSet(FALSE);
    mbCameraMoveWait();
    mbCameraMoveOnSet(TRUE);
    playerPos.x = 1000.0f + pos.x;
    playerPos.y = 1000.0f + pos.y;
    playerPos.z = pos.z - 1000.0f;
    ctrl.x = pos.x;
    ctrl.y = 1000.0f + pos.y;
    ctrl.z = pos.z;
    prevPos = playerPos;
    mbev_PlayerColMasuSet(playerNo, masuId, TRUE);
    mbObjMotionTimeSet(work->unk180, 0.0f);
    mbObjMotionSpeedSet(work->unk180, 0.0f);
    mbObjMotionTimeSet(work->unk184, mbObjMotionMaxTimeGet(work->unk184) / 2);
    mbObjMotionTimeSet(work->unk188, mbObjMotionMaxTimeGet(work->unk188) / 3.0f);
    mbObjMotionTimeSet(work->unk18C, 0.0f);
    mbObjMotionSpeedSet(work->unk18C, 0.0f);
    mbObjDispSet(objId, FALSE);
    lbl_1_bss_4->state = 0;
    fn_1_3308(1);
    fn_1_3540();
    mbWipeSpecialFadeOutCreate(3, 60);
    for (i = 0; i <= 30.0f; i++) {
        t = i / 30.0f;
        mtxRot(mtx, 0.0f, 1440.0f * t, 0.0f);
        mbev_CapBezierGetV(t, (float *)&playerPos, (float *)&ctrl, (float *)&pos, (float *)&tmp);
        VECSubtract(&tmp, &prevPos, &dir);
        rot.x = 90.0 + HuAtan(-dir.y, W05Sqrtf(dir.x * dir.x + dir.z * dir.z));
        rot.y = HuAtan(dir.x, dir.z);
        rot.z = 0.0f;
        mbPlayerPosSetV(playerNo, &tmp);
        mbPlayerRotSetV(playerNo, &rot);
        mbPlayerMtxSet(playerNo, &mtx);
        prevPos = tmp;
        dir.x = dir.y = dir.z = 0.0f;
        color.a = 0xC0;
        fn_1_1EE80(tmp, dir, 100.0f * (0.5f + (0.5f * W05_RANDF())), 10.0f * (-0.5f + W05_RANDF()), 0.5f + (0.3f * W05_RANDF()), color);
        if (i == 27) {
            fn_1_1F090(&pos, 200.0f, 100.0f, 16);
        }
        HuPrcVSleep();
    }
    mbPlayerMotionShiftSet(playerNo, 1, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
    mbAudFXPlay(0x5EB);
    mbCameraShakeSet(75, 150.0f);
    omVibrate(playerNo, 20, 20, 0);
    for (i = 0; i < 4; i++) {
        if (i != playerNo && masuId == GwPlayer[i].masuId) {
            omVibrate(i, 20, 20, 0);
        }
    }
    fn_1_1F090(&pos, 300.0f, 150.0f, 20);
    HuPrcSleep(6);
    fn_1_1F090(&pos, 300.0f, 150.0f, 24);
    HuPrcSleep(6);
    fn_1_1F090(&pos, 400.0f, 200.0f, 28);
    HuPrcSleep(6);
    fn_1_1F090(&pos, 400.0f, 200.0f, 32);
    HuPrcSleep(6);
    fn_1_1F090(&pos, 500.0f, 250.0f, 32);
    HuPrcSleep(6);
    mbPlayerPosSetV(playerNo, &pos);
    mbPlayerRotSet(playerNo, 0.0f, 0.0f, 0.0f);
    MTXIdentity(mtx);
    mbPlayerMtxSet(playerNo, &mtx);
    mbPlayerScaleSet(playerNo, 1.0f, 1.0f, 1.0f);
    GwPlayer[playerNo].masuId = masuId;
    mbPlayerColSnapPlayerSet(playerNo, TRUE);
    mbCameraPlayerViewSet(GwSystem.turnPlayerNo, 2);
    for (i = 0; i < 4; i++) {
        if (masuId == GwPlayer[i].masuId) {
            mbPlayerMotionShiftSet(i, 6, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
        }
    }
    HuPrcSleep(120);
    mbMusBoardFadeOut(0, 0, 1000, 1000, -1, FALSE);
    HuPrcSleep(60);
    for (i = 0; i < 4; i++) {
        if (masuId == GwPlayer[i].masuId) {
            mbPlayerMotionShiftSet(i, 1, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
        }
    }
    mbObjKill(objId);
    mbObjKill(camObj);
    mbMoveNumDispSet(playerNo, TRUE);
}

void fn_1_757C(int no)
{
    W05_WORK *work = lbl_1_bss_8;

    if (work->unk1A4 != -1) {
        mbObjHookReset(work->unk198[work->unk1A4]);
    }
    work->unk1A4 = no;
    mbObjHookSet(work->unk198[no], lbl_1_data_40[no][0], work->unk178);
}

void fn_1_7610(int no)
{
    W05_WORK *work = lbl_1_bss_8;

    if (work->unk1A8 != -1) {
        mbObjHookReset(work->unk198[work->unk1A8]);
    }
    work->unk1A8 = no;
    mbObjHookSet(work->unk198[no], lbl_1_data_40[no][0], work->unk180);
}

HuVecF lbl_1_data_4EC = { 0.0f, 0.0f, 1.0f };

void fn_1_76A4(int type, HuVecF *pos, HuVecF *rot, Mtx mtx)
{
    W05_WORK *work = lbl_1_bss_8;
    int hookNo = work->unk1A4;
    Mtx baseMtx;
    Mtx hookMtx;
    HuVecF dir;

    if (work->unk1AC == 0) {
        switch (lbl_1_bss_4->state) {
            case 0:
                Hu3DMotionCalc(mbObjModelIDGet(work->unk198[1]));
                Hu3DModelObjMtxGet(mbObjModelIDGet(work->unk198[1]), lbl_1_data_40[1][1], baseMtx);
                break;
            default:
                Hu3DMotionCalc(mbObjModelIDGet(work->unk198[1]));
                Hu3DModelObjMtxGet(mbObjModelIDGet(work->unk198[1]), lbl_1_data_40[1][0], baseMtx);
                break;
        }
    } else {
        switch (lbl_1_bss_4->state) {
            case 0:
                Hu3DMotionCalc(mbObjModelIDGet(work->unk198[0]));
                Hu3DModelObjMtxGet(mbObjModelIDGet(work->unk198[0]), lbl_1_data_40[0][1], baseMtx);
                break;
            default:
                Hu3DMotionCalc(mbObjModelIDGet(work->unk198[0]));
                Hu3DModelObjMtxGet(mbObjModelIDGet(work->unk198[0]), lbl_1_data_40[0][0], baseMtx);
                break;
        }
    }
    Hu3DMotionCalc(mbObjModelIDGet(work->unk178));
    switch (type) {
        case 0:
            Hu3DModelObjMtxGet(mbObjModelIDGet(work->unk178), "DKchrhook", hookMtx);
            MTXConcat(baseMtx, hookMtx, hookMtx);
            break;
        case 2:
            Hu3DModelObjMtxGet(mbObjModelIDGet(work->unk178), "DKsplash", hookMtx);
            MTXConcat(baseMtx, hookMtx, hookMtx);
            break;
        case 5:
            Hu3DModelObjMtxGet(mbObjModelIDGet(work->unk178), "chihook", hookMtx);
            MTXConcat(baseMtx, hookMtx, hookMtx);
            break;
        default:
            Hu3DModelObjMtxGet(mbObjModelIDGet(work->unk178), "DKhook", hookMtx);
            MTXConcat(baseMtx, hookMtx, hookMtx);
            break;
    }
    if (mtx != NULL) {
        MTXCopy(hookMtx, mtx);
    }
    if (pos != NULL) {
        pos->x = hookMtx[0][3];
        pos->y = hookMtx[1][3];
        pos->z = hookMtx[2][3];
    }
    if (rot != NULL) {
        hookMtx[0][3] = hookMtx[1][3] = hookMtx[2][3] = 0.0f;
        MTXMultVec(hookMtx, &lbl_1_data_4EC, &dir);
        rot->x = HuAtan(-dir.y, W05Sqrtf(dir.x * dir.x + dir.z * dir.z));
        rot->y = HuAtan(dir.x, dir.z);
        rot->z = 0.0f;
    }
}

HuVecF lbl_1_data_51C = { 0.0f, 0.0f, 1.0f };

void fn_1_7AF8(int type, HuVecF *pos, HuVecF *rot, Mtx mtx)
{
    W05_WORK *work = lbl_1_bss_8;
    int hookNo = work->unk1A8;
    Mtx baseMtx;
    Mtx hookMtx;
    Mtx mtx2;
    Mtx mtx3;
    HuVecF dir;

    if (work->unk1AC == 0) {
        switch (lbl_1_bss_4->state) {
            case 0:
                Hu3DMotionCalc(mbObjModelIDGet(work->unk198[1]));
                Hu3DModelObjMtxGet(mbObjModelIDGet(work->unk198[1]), lbl_1_data_40[1][0], baseMtx);
                break;
            default:
                Hu3DMotionCalc(mbObjModelIDGet(work->unk198[1]));
                Hu3DModelObjMtxGet(mbObjModelIDGet(work->unk198[1]), lbl_1_data_40[1][1], baseMtx);
                break;
        }
    } else {
        switch (lbl_1_bss_4->state) {
            case 0:
                Hu3DMotionCalc(mbObjModelIDGet(work->unk198[0]));
                Hu3DModelObjMtxGet(mbObjModelIDGet(work->unk198[0]), lbl_1_data_40[0][0], baseMtx);
                break;
            default:
                Hu3DMotionCalc(mbObjModelIDGet(work->unk198[0]));
                Hu3DModelObjMtxGet(mbObjModelIDGet(work->unk198[0]), lbl_1_data_40[0][1], baseMtx);
                break;
        }
    }
    Hu3DMotionCalc(mbObjModelIDGet(work->unk180));
    switch (type) {
        case 0:
            Hu3DModelObjMtxGet(mbObjModelIDGet(work->unk180), "yukahook", mtx3);
            MTXConcat(baseMtx, mtx3, mtx3);
            Hu3DMotionCalc(mbObjModelIDGet(work->unk18C));
            Hu3DModelObjMtxGet(mbObjModelIDGet(work->unk18C), "kochrhook", hookMtx);
            MTXConcat(mtx3, hookMtx, hookMtx);
            break;
        case 2:
            Hu3DModelObjMtxGet(mbObjModelIDGet(work->unk180), "KPsplash", hookMtx);
            MTXConcat(baseMtx, hookMtx, hookMtx);
            break;
        case 1:
            Hu3DModelObjMtxGet(mbObjModelIDGet(work->unk180), "koopahook", hookMtx);
            MTXConcat(baseMtx, hookMtx, hookMtx);
            break;
        case 3:
            Hu3DMotionCalc(mbObjModelIDGet(work->unk184));
            Hu3DMotionCalc(mbObjModelIDGet(work->unk188));
            Hu3DModelObjMtxGet(mbObjModelIDGet(work->unk180), "daihook", mtx2);
            MTXConcat(baseMtx, mtx2, mtx2);
            Hu3DModelObjMtxGet(mbObjModelIDGet(work->unk184), "canonhook", mtx3);
            MTXConcat(mtx2, mtx3, mtx3);
            Hu3DModelObjMtxGet(mbObjModelIDGet(work->unk188), "chrhook", hookMtx);
            MTXConcat(mtx3, hookMtx, hookMtx);
            break;
        default:
            Hu3DMotionCalc(mbObjModelIDGet(work->unk184));
            Hu3DMotionCalc(mbObjModelIDGet(work->unk188));
            Hu3DModelObjMtxGet(mbObjModelIDGet(work->unk180), "daihook", mtx2);
            MTXConcat(baseMtx, mtx2, mtx2);
            Hu3DModelObjMtxGet(mbObjModelIDGet(work->unk184), "canonhook", mtx3);
            MTXConcat(mtx2, mtx3, mtx3);
            Hu3DModelObjMtxGet(mbObjModelIDGet(work->unk188), "bullethook", hookMtx);
            MTXConcat(mtx3, hookMtx, hookMtx);
            break;
    }
    if (mtx != NULL) {
        MTXCopy(hookMtx, mtx);
    }
    if (pos != NULL) {
        pos->x = hookMtx[0][3];
        pos->y = hookMtx[1][3];
        pos->z = hookMtx[2][3];
    }
    if (rot != NULL) {
        hookMtx[0][3] = hookMtx[1][3] = hookMtx[2][3] = 0.0f;
        MTXMultVec(hookMtx, &lbl_1_data_51C, &dir);
        rot->x = HuAtan(-dir.y, W05Sqrtf(dir.x * dir.x + dir.z * dir.z));
        rot->y = HuAtan(dir.x, dir.z);
        rot->z = 0.0f;
    }
}

void fn_1_80AC(int a, int b)
{
    W05_WORK *work = lbl_1_bss_8;

    work->unk1F0 = a;
    work->unk1F4 = b;
}

void fn_1_80D4(int a, int b)
{
    W05_WORK *work = lbl_1_bss_8;

    work->unk1F8 = a;
    work->unk1FC = b;
}

void fn_1_80FC(int a, int b)
{
    W05_WORK *work = lbl_1_bss_8;

    work->unk200 = a;
    work->unk204 = b;
}

void fn_1_8124(int a, int b)
{
    W05_WORK *work = lbl_1_bss_8;

    work->unk208 = a;
    work->unk20C = b;
}

float lbl_1_data_558[14] = { 1.0f, 1.0f, 1.0f, 1.0f, 0.7f, 1.0f, 0.65f, 1.0f, 0.7f, 0.7f, 1.0f, 0.7f, 0.7f, 0.7f };
float lbl_1_data_590[14] = { 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.4f, 1.0f, 1.4f, 1.4f, 1.4f };

void fn_1_814C(OMOBJ *obj)
{
    W05_WORK *work = lbl_1_bss_8;
    int playerNo = obj->work[3];
    float t;
    HuVecF pos;
    HuVecF rot;
    HuVecF scale;
    HuVecF vel;
    GXColor color;
    Mtx mtx;
    Mtx rotMtx;

    if (mbExitCheck() || obj->work[2] != 0) {
        omDelObjEx(mbObjMan, obj);
        return;
    }
    switch (obj->work[0]) {
        case 0:
            t = ++obj->work[1] / 30.0f;
            scale.x = scale.z = lbl_1_data_558[GwPlayer[playerNo].charNo];
            scale.y = t * lbl_1_data_590[GwPlayer[playerNo].charNo];
            fn_1_7AF8(3, &pos, &rot, NULL);
            mbPlayerPosSetV(playerNo, &pos);
            mbPlayerRotSetV(playerNo, &rot);
            mbPlayerScaleSetV(playerNo, &scale);
            if (t >= 1.0f) {
                obj->work[0]++;
                obj->work[1] = 0;
            }
            break;
        case 1:
            fn_1_7AF8(3, &pos, &rot, NULL);
            mbPlayerPosSetV(playerNo, &pos);
            mbPlayerRotSetV(playerNo, &rot);
            break;
        case 2:
            t = ++obj->work[1] / 60.0f;
            mtxRot(rotMtx, 0.0f, 1440.0f * t, 0.0f);
            fn_1_7AF8(3, &pos, &rot, mtx);
            mtx[0][3] = mtx[1][3] = mtx[2][3] = 0.0f;
            vel.x = 0.0f;
            vel.y = 1.0f;
            vel.z = 0.0f;
            MTXMultVec(mtx, &vel, &vel);
            VECScale(&vel, &vel, 2000.0f * t);
            VECAdd(&pos, &vel, &pos);
            mbPlayerPosSetV(playerNo, &pos);
            mbPlayerRotSetV(playerNo, &rot);
            mbPlayerMtxSet(playerNo, &rotMtx);
            vel.x = vel.y = vel.z = 0.0f;
            color.a = 0x80;
            fn_1_1EE80(pos, vel, 100.0f * (0.5f + (0.5f * W05_RANDF())), 10.0f * (-0.5f + W05_RANDF()), 0.5f + (0.3f * W05_RANDF()), color);
            if (t >= 1.0f) {
                obj->work[0]++;
                obj->work[1] = 0;
            }
            break;
        default:
            omDelObjEx(mbObjMan, obj);
            return;
    }
}

void fn_1_8670(OMOBJ *obj)
{
    W05_WORK *work = lbl_1_bss_8;
    int objId = work->unk190;
    float t;
    HuVecF pos;
    HuVecF rot;
    HuVecF vel;
    GXColor color;
    Mtx mtx;
    Mtx rotMtx;

    if (mbExitCheck() || obj->work[2] != 0) {
        omDelObjEx(mbObjMan, obj);
        return;
    }
    switch (obj->work[0]) {
        case 0:
            t = ++obj->work[1] / 24.0f;
            mtxRot(rotMtx, 0.0f, 1440.0f * t, 0.0f);
            fn_1_7AF8(3, &pos, &rot, mtx);
            mtx[0][3] = mtx[1][3] = mtx[2][3] = 0.0f;
            vel.x = 0.0f;
            vel.y = 1.0f;
            vel.z = 0.0f;
            MTXMultVec(mtx, &vel, &vel);
            VECScale(&vel, &vel, 800.0f * t);
            VECAdd(&pos, &vel, &pos);
            mbObjPosSetV(objId, &pos);
            mbObjDispSet(objId, TRUE);
            vel.x = vel.y = vel.z = 0.0f;
            color.a = 0x80;
            fn_1_1EE80(pos, vel, 100.0f * (0.5f + (0.5f * W05_RANDF())), 10.0f * (-0.5f + W05_RANDF()), 0.5f + (0.3f * W05_RANDF()), color);
            if (t >= 1.0f) {
                obj->work[0]++;
                obj->work[1] = 0;
            }
            break;
        default:
            mbObjDispSet(objId, FALSE);
            obj->work[2] = 1;
            break;
    }
}

void fn_1_8A2C(HuVecF *target, int maxTime)
{
    HuVecF pos;
    OMOBJ *obj;

    fn_1_7AF8(3, &pos, NULL, NULL);
    obj = omAddObjEx(mbObjMan, 0x8000, 0, 0, -1, fn_1_8B58);
    obj->trans.x = pos.x;
    obj->trans.y = pos.y;
    obj->trans.z = pos.z;
    obj->rot.x = pos.x + ((target->x - pos.x) / 2);
    obj->rot.y = 1000.0f + target->y;
    obj->rot.z = pos.z + ((target->z - pos.z) / 2);
    obj->scale.x = target->x;
    obj->scale.y = target->y;
    obj->scale.z = target->z;
    obj->work[0] = 0;
    obj->work[1] = 0;
    obj->work[2] = maxTime;
    obj->work[3] = 0;
}

void fn_1_8B58(OMOBJ *obj)
{
    W05_WORK *work = lbl_1_bss_8;
    int objId = work->unk190;
    float chance;
    float t;
    HuVecF pos;
    HuVecF vel;
    GXColor color;

    if (mbExitCheck() || obj->work[3] != 0) {
        omDelObjEx(mbObjMan, obj);
        return;
    }
    switch (obj->work[0]) {
        case 0:
            t = 0.6f + (0.4f * (++obj->work[1] / (float)obj->work[2]));
            mbev_CapBezierGetV(t, (float *)&obj->trans, (float *)&obj->rot, (float *)&obj->scale, (float *)&pos);
            mbObjPosSetV(objId, &pos);
            mbObjDispSet(objId, TRUE);
            vel.x = vel.y = vel.z = 0.0f;
            color.a = 0x80;
            fn_1_1EE80(pos, vel, 100.0f * (0.5f + (0.5f * W05_RANDF())), 10.0f * (-0.5f + W05_RANDF()), 0.5f + (0.3f * W05_RANDF()), color);
            if (obj->work[1] >= obj->work[2]) {
                mbCameraShakeSet(75, 30.000002f);
                mbObjDispSet(objId, FALSE);
                mbObjPosSetV(work->unk88, &pos);
                mbObjMotionTimeSet(work->unk88, 0.0f);
                mbObjMotionSpeedSet(work->unk88, 1.0f);
                mbObjDispSet(work->unk88, TRUE);
                if (!GwSystem.curTime) {
                    chance = 0.15f;
                } else {
                    chance = 0.1f;
                }
                if (W05_RANDF() < chance) {
                    work->unk84 = 1;
                }
                obj->work[0]++;
                obj->work[1] = 0;
            }
            break;
        case 1:
            if (++obj->work[1] >= 5) {
                obj->work[0]++;
                obj->work[1] = 0;
            }
            break;
        default:
            obj->work[3] = 1;
            break;
    }
}

void fn_1_8FC0(int playerNo, int masuId)
{
    W05_WORK *work = lbl_1_bss_8;
    s16 linkMasu;
    s16 linkMasu2;
    int npcObj;
    s32 statId;
    int objId;
    int i;
    float t;
    float scale;
    int motTbl[16];
    HuVecF playerPos;
    HuVecF masuPos;
    HuVecF linkPos;
    HuVecF dir;
    HuVecF pos;

    if (!GwSystem.curTime) {
        mbev_CapCallTeresa(playerNo, masuId);
    } else {
        linkMasu = mbMasuAttrFindLink(masuId, 0x2000);
        mbMasuPosGet(linkMasu, &masuPos);
        linkMasu2 = mbMasuAttrFindLink((s32)linkMasu, 0x2000);
        mbMasuPosGet(linkMasu2, &linkPos);
        mbPlayerPosGet(playerNo, &playerPos);
        if (work->masuId[0] == masuId) {
            npcObj = work->masuObj[0];
        } else if (work->masuId[1] == masuId) {
            npcObj = work->masuObj[1];
        } else {
            npcObj = work->unk40;
        }
        statId = mbBGRead(DATANUM(DATA_capsuleshop, 0));
        if (statId != -1) {
            mbBGReadWait(statId);
        }
        motTbl[0] = DATANUM(DATA_capsuleshop, 0x09);
        motTbl[1] = DATANUM(DATA_capsuleshop, 0x0B);
        motTbl[2] = DATANUM(DATA_capsuleshop, 0x0A);
        motTbl[3] = -1;
        objId = mbObjCreate(DATANUM(DATA_capsuleshop, 0x08), motTbl, TRUE);
        mbObjMotionSet(objId, 1, HU3D_MOTATTR_LOOP);
        mbObjPosSetV(objId, &linkPos);
        VECSubtract(&masuPos, &linkPos, &dir);
        mbObjRotSet(objId, 0.0f, HuAtan(dir.x, dir.z), 0.0f);
        mbObjScaleSet(objId, 2.0f, 2.0f, 2.0f);
        mbObjLayerSet(objId, 3);
        mbev_CapTeresaFadeCreate(objId);
        mbev_CapTeresaFadeSet(0.0f);
        mbAudFXPlay(0x5E3);
        mbObjMotionSpeedSet(npcObj, 1.0f);
        omVibrate(playerNo, 20, 7, 3);
        VECSubtract(&masuPos, &linkPos, &dir);
        mbPlayerRotateStart(playerNo, 180.0 + HuAtan(dir.x, dir.z), 15);
        while (!mbPlayerRotateCheck(playerNo)) {
            HuPrcVSleep();
        }
        while (!mbObjMotionEndCheck(npcObj)) {
            HuPrcVSleep();
        }
        mbPlayerMotionShiftSet(playerNo, 9, 0.0f, 8.0f, HU3D_MOTATTR_NONE);
        mbAudFXPlay(0x47A);
        for (i = 0; i <= 60.0f; i++) {
            t = i / 60.0f;
            scale = 2.0 * HuSin(90.0f * (t * t));
            pos.x = linkPos.x + (t * (masuPos.x - linkPos.x));
            pos.y = 120.00001f + (linkPos.y + (t * (masuPos.y - linkPos.y)));
            pos.z = linkPos.z + (t * (masuPos.z - linkPos.z));
            mbObjPosSetV(objId, &pos);
            mbObjScaleSet(objId, scale, scale, scale);
            mbev_CapTeresaFadeSet(255.0f * t);
            HuPrcVSleep();
        }
        mbPlayerMotionShiftSet(playerNo, 1, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
        mbWipeDissolveFadeOutTime(1);
        mbev_CapTeresaFadeKill(objId);
        mbObjKill(objId);
        mbev_CapCallTeresa(playerNo, masuId);
        mbAudFXPlay(0x5E4);
        mbObjMotionSpeedSet(npcObj, -1.0f);
        mbWipeDissolveFadeIn();
    }
}

/* @@PART4@@ */
void fn_1_94B4(void)
{
    fn_1_35F0(0, 1, 0);
}

void fn_1_94E0(int inF)
{
    if (inF) {
        mbWipeSpecialFadeInCreate(1, 1);
    } else {
        mbWipeSpecialFadeOutCreate(1, 60);
    }
}

HuVecF lbl_1_data_5C8[3][2] = {
    { { -1403.0f, 406.0f, -1309.0f }, { -1453.0f, 406.0f, -1300.0f } },
    { { -629.0f, 423.0f, -939.0f }, { -553.0f, 432.0f, -919.0f } },
    { { 286.0f, 248.0f, -641.0f }, { 286.0f, 248.0f, -691.0f } }
};
HuVecF lbl_1_data_610[3] = {
    { 0.0f, -150.0f, 0.0f },
    { 0.0f, -150.0f, -50.0f },
    { 0.0f, -50.0f, -150.0f }
};

void fn_1_9528(int playerNo, int masuId)
{
    W05_WORK *work = lbl_1_bss_8;
    Mtx mtx;
    int motFile[16];
    HuVecF posB;
    HuVecF posC;
    HuVecF posC2;
    HuVecF posD;
    HuVecF posE;
    HuVecF posA;
    HuVecF playerPos;
    HuVecF pos;
    HuVecF rot;
    HuVecF diff;
    HuVecF camRot;
    int motB;
    int motA;
    int masuB;
    int masuC;
    int masuE;
    int statId;
    int choice;
    int comCoin;
    int successF = FALSE;
    int effF = FALSE;
    int fadeF = FALSE;
    int zoomF = FALSE;
    int doneF = FALSE;
    int rideF = FALSE;
    int i;
    int masuD;
    int seNo;
    int vibCnt;
    int objId;
    OMOBJ *obj;
    float t;
    float rotY;
    float angle;
    float zoom;
    float rate;

    mbMasuPosGet(masuId, &posA);
    masuB = (s16)mbMasuAttrFindLink(masuId, 0x2000);
    mbMasuPosGet(masuB, &posB);
    masuC = (s16)mbMasuAttrFindLink(masuB, 0x2000);
    mbMasuPosGet(masuC, &posC);
    posC2 = posC;
    posC2.x -= 200.0f;
    for (i = 1; i < mbMasuNumGet(); i++) {
        if (mbMasuMAttrGet(i) & 0x40) {
            masuD = i;
            break;
        }
    }
    mbMasuPosGet(masuD, &posD);
    masuE = masuD;
    mbMasuPosGet(masuE, &posE);
    mbCameraPlayerViewSet(playerNo, 0);
    mbPlayerPosGet(playerNo, &playerPos);
    PSVECSubtract(&posB, &playerPos, &diff);
    mbPlayerRotateStart(playerNo, HuAtan(diff.x, diff.z), 15);
    HuPrcVSleep();
    mbCameraMoveWait();
    statId = mbBGRead(DATANUM(DATA_capsuleshop, 0));
    if (statId != -1) {
        mbBGReadWait(statId);
    }
    motFile[0] = DATANUM(DATA_capsuleshop, 1);
    motFile[1] = DATANUM(DATA_capsuleshop, 2);
    motFile[2] = DATANUM(DATA_capsuleshop, 3);
    motFile[3] = -1;
    objId = mbObjCreate(DATANUM(DATA_capsuleshop, 0), motFile, TRUE);
    mbObjMotionSet(objId, 1, 0x40000001);
    mbObjLayerSet(objId, 3);
    HuDataDirClose(DATANUM(DATA_capsuleshop, 0));
    HuPrcVSleep();
    obj = omAddObjEx(mbObjMan, 0x8000, 0, 0, -1, fn_1_B304);
    obj->work[0] = obj->work[1] = obj->work[2] = obj->work[3] = 0;
    work->unk6C = 0;
    work->unk70 = 0;
    work->unk74 = 0.0f;
    work->unk78 = 0.0f;
    work->unk7C = 0.5f;
    work->unk80 = TRUE;
    work->unk84 = FALSE;
    HuPrcVSleep();
    motA = mbPlayerMotionCreate(playerNo, DATANUM(DATA_mario, 0xD6));
    HuPrcVSleep();
    motB = mbPlayerMotionCreate(playerNo, DATANUM(DATA_mariomot, 0x22));
    HuPrcVSleep();
    PSVECSubtract(&posC2, &posC, &diff);
    mbObjRotSet(objId, 0.0f, HuAtan(diff.x, diff.z), 0.0f);
    mbObjMotionShiftSet(objId, 3, 0.0f, 8.0f, 0x40000001);
    for (i = 0; i <= 15.0f; i++) {
        t = i / 15.0f;
        mbev_CapVecChase(t, &posC, &posC2, &diff);
        mbObjPosSetV(objId, &diff);
        HuPrcVSleep();
    }
    PSVECSubtract(&posB, &posC2, &diff);
    mbObjRotSet(objId, 0.0f, HuAtan(diff.x, diff.z), 0.0f);
    mbObjMotionShiftSet(objId, 3, 0.0f, 8.0f, 0x40000001);
    for (i = 0; i <= 30.0f; i++) {
        t = i / 30.0f;
        mbev_CapVecChase(t, &posC2, &posB, &diff);
        diff.y += 3.0 * (100.0 * HuSin(180.0f * t));
        mbObjPosSetV(objId, &diff);
        HuPrcVSleep();
    }
    mbObjPosSetV(objId, &posB);
    PSVECSubtract(&posA, &posB, &diff);
    mbObjRotGet(objId, &rot);
    rotY = rot.y;
    angle = HuAtan(diff.x, diff.z);
    mbObjMotionShiftSet(objId, 2, 0.0f, 8.0f, 0x40000001);
    for (i = 0; i <= 12.0f; i++) {
        t = i / 12.0f;
        rot.x = rot.z = 0.0f;
        rot.y = mbev_CapAngleSumLerp(t, rotY, angle);
        mbObjRotSetV(objId, &rot);
        HuPrcVSleep();
    }
    mbObjRotSet(objId, 0.0f, angle, 0.0f);
    mbObjMotionShiftSet(objId, 1, 0.0f, 8.0f, 0x40000001);
    if (mbPlayerCoinGet(playerNo) >= 10) {
        do {
            mbAudFXPlay(961);
            mbWinCreateChoice(1, 0x330013, 9, 0);
            if (GwPlayer[playerNo].comF) {
                comCoin = mbPlayerCoinGet(playerNo) - (GwPlayer[playerNo].comDif * 10) * W05_RANDF();
                if ((3 - GwPlayer[playerNo].comDif) * 10 < 100.0f * W05_RANDF() && lbl_1_bss_4->state) {
                    comCoin = 0;
                }
                if (comCoin >= 1) {
                    mbComChoiceUpSet();
                } else {
                    mbComChoiceDownSet();
                }
            }
            mbWinTopWait();
            choice = mbWinTopChoiceGet();
            if (choice == 0) {
                mbCoinAddExec(playerNo, -10);
                mbAudFXPlay(960);
                mbWinCreate(2, 0x330015, 9);
                mbWinTopWait();
                successF = TRUE;
            } else if (choice == 1 || choice == -1) {
                mbAudFXPlay(962);
                mbWinCreate(2, 0x330016, 9);
                mbWinTopWait();
                successF = FALSE;
            } else {
                mbev_Scroll(playerNo, FALSE);
                mbStatusDispSetAll(TRUE);
            }
        } while (choice == 2);
    } else {
        mbAudFXPlay(962);
        mbWinCreate(2, 0x330014, 9);
        mbWinTopWait();
        successF = FALSE;
    }
    if (!successF) {
        PSVECSubtract(&posC2, &posB, &diff);
        mbObjRotSet(objId, 0.0f, HuAtan(diff.x, diff.z), 0.0f);
        mbObjMotionShiftSet(objId, 3, 0.0f, 8.0f, 0x40000001);
        for (i = 0; i <= 30.0f; i++) {
            t = i / 30.0f;
            mbev_CapVecChase(t, &posB, &posC2, &diff);
            diff.y += 3.0 * (100.0 * HuSin(180.0f * t));
            mbObjPosSetV(objId, &diff);
            HuPrcVSleep();
        }
        PSVECSubtract(&posC, &posC2, &diff);
        mbObjRotSet(objId, 0.0f, HuAtan(diff.x, diff.z), 0.0f);
        mbObjMotionShiftSet(objId, 3, 0.0f, 8.0f, 0x40000001);
        for (i = 0; i <= 15.0f; i++) {
            t = i / 15.0f;
            mbev_CapVecChase(t, &posC2, &posC, &diff);
            mbObjPosSetV(objId, &diff);
            HuPrcVSleep();
        }
        mbPlayerRotateStart(playerNo, 0, 15);
        while (!mbPlayerRotateCheck(playerNo)) {
            HuPrcVSleep();
        }
        mbCameraPlayerViewSet(playerNo, 2);
        mbCameraMoveWait();
        doneF = TRUE;
    } else {
        rideF = TRUE;
        mbWipeSpecialFadeInCreate(1, 1);
        for (i = 0; i < 4; i++) {
            if (playerNo != i) {
                mbPlayerDispSet(i, FALSE);
            }
        }
        fn_1_B078(&pos, &rot, NULL);
        mbPlayerPosGet(playerNo, &playerPos);
        mbPlayerRotSetV(playerNo, &rot);
        mbPlayerMotionShiftSet(playerNo, 3, 0.0f, 8.0f, 0x40000001);
        mbPlayerPosSetV(playerNo, &pos);
        mbCameraPlayerViewSet(playerNo, 0);
        mbCameraMoveWait();
        mbPlayerMotionShiftSet(playerNo, motA, 0.0f, 8.0f, 0);
        mbAudFXPlay(1506);
        mbWipeSpecialFadeOutCreate(1, 60);
        obj->work[0]++;
        omVibrate(playerNo, 240, 4, 4);
        mbCameraRotGet(&camRot);
        zoom = mbCameraZoomGet();
        rate = 0.0f;
        fadeF = FALSE;
        zoomF = FALSE;
        seNo = mbAudFXPlay(1504);
        vibCnt = 0;
        while (!obj->work[2]) {
            fn_1_B078(&playerPos, &rot, mtx);
            mtx[0][3] = mtx[1][3] = mtx[2][3] = 0.0f;
            mbPlayerMtxSet(playerNo, &mtx);
            mbPlayerPosSetV(playerNo, &playerPos);
            mbPlayerRotSet(playerNo, 0.0f, 0.0f, 0.0f);
            if (work->unk74 > 0.15f && !fadeF) {
                rate += 0.033333335f;
                if (rate > 1.0f) {
                    rate = 1.0f;
                }
                rot.x = -27.0f;
                rot.y += 180.0f;
                rot.z = 0.0f;
                rot.x = mbev_CapAngleSumLerp(rate, camRot.x, rot.x);
                rot.y = mbev_CapAngleSumLerp(rate, camRot.y, rot.y);
                mbCameraRotSetV(&rot);
                mbCameraZoomSet(zoom + rate * (650.0f - zoom));
                if (work->unk74 >= 0.35f) {
                    fadeF = TRUE;
                    mbWipeDissolveFadeOutTime(1);
                    work->unk80 = FALSE;
                    if (W05_RANDF() > 0.2f && !lbl_1_bss_4->state) {
                        fn_1_C398(playerNo);
                        effF = TRUE;
                    }
                    work->unk7C = 0.0f;
                    i = mbObjMotionTimeGet(work->unk68);
                    mbObjMotionTimeSet(work->unk68, i + 1);
                    mbCameraEyeSetV(&playerPos);
                    mbCameraMoveWait();
                    mbCameraRotSetV(&camRot);
                    mbCameraZoomSet(zoom);
                    mbWipeDissolveFadeInTime(5);
                    work->unk80 = TRUE;
                }
            } else if (effF) {
                if (work->unk74 >= 0.46f && work->unk78 < 0.46f) {
                    fn_1_8A2C(&lbl_1_data_5C8[0][(frand() & 0x7FFF) % 2], 10);
                    mbAudFXPlay(1515);
                } else if (work->unk74 >= 0.51f && work->unk78 < 0.51f) {
                    fn_1_8A2C(&lbl_1_data_5C8[1][(frand() & 0x7FFF) % 2], 10);
                    mbAudFXPlay(1515);
                } else if (work->unk74 >= 0.57f && work->unk78 < 0.57f) {
                    fn_1_8A2C(&lbl_1_data_5C8[2][(frand() & 0x7FFF) % 2], 25);
                    mbAudFXPlay(1515);
                }
                if (work->unk84) {
                    if (work->unk74 < 0.51) {
                        fn_1_D390(playerNo, masuD, motB, seNo, &lbl_1_data_610[0]);
                    } else if (work->unk74 < 0.57) {
                        fn_1_D390(playerNo, masuD, motB, seNo, &lbl_1_data_610[1]);
                    } else {
                        fn_1_D390(playerNo, masuD, motB, seNo, &lbl_1_data_610[2]);
                    }
                    seNo = -1;
                    doneF = TRUE;
                    GwPlayer[playerNo].moveNum = 1;
                    goto end;
                }
            }
            if (work->unk74 > 0.35f) {
                vibCnt++;
                if (vibCnt % 20 == 1) {
                    omVibrate(playerNo, 20, 7, 3);
                }
            } else if (work->unk74 > 0.75f) {
                vibCnt++;
                if (vibCnt % 20 == 1) {
                    omVibrate(playerNo, 20, 4, 4);
                }
            }
            if (!zoomF && work->unk74 >= 0.8f) {
                zoom = mbCameraZoomGet();
                zoomF = TRUE;
            } else if (work->unk74 >= 0.8f) {
                rate = (work->unk74 - 0.8f) / 0.2f;
                mbCameraZoomSet(zoom + rate * (1800.0f - zoom));
                camRot.y = 33.0f * rate;
                mbCameraRotSetV(&camRot);
            }
            HuPrcVSleep();
        }
        if (seNo != -1) {
            mbAudFXStop(seNo);
        }
        PSVECSubtract(&posD, &playerPos, &diff);
        fn_1_B078(&playerPos, &rot, NULL);
        mbPlayerPosSetV(playerNo, &playerPos);
        mbPlayerRotSetV(playerNo, &rot);
        PSMTXIdentity(mtx);
        mbPlayerMtxSet(playerNo, &mtx);
        mbPlayerPosGet(playerNo, &playerPos);
        mbPlayerRotSet(playerNo, 0.0f, HuAtan(diff.x, diff.z), 0.0f);
        GwPlayer[playerNo].masuIdNext = masuD;
        mbPlayerMotionShiftSet(playerNo, 4, 0.0f, 8.0f, 0);
        for (i = 0; i <= 30.0f; i++) {
            t = i / 30.0f;
            diff.x = playerPos.x + t * (posD.x - playerPos.x);
            diff.y = playerPos.y + t * (posD.y - playerPos.y) + 3.0 * (100.0 * HuSin(180.0f * t));
            diff.z = playerPos.z + t * (posD.z - playerPos.z);
            mbPlayerPosSetV(playerNo, &diff);
            HuPrcVSleep();
        }
        GwPlayer[playerNo].masuId = masuD;
        masuId = masuD;
        mbev_CapPlayerMotShiftWait(playerNo, 1, 0x40000001, TRUE);
        mbCameraMoveWait();
    }
end:
    if (!doneF) {
        mbWipeSpecialFadeInCreate(1, 1);
        mbCameraPlayerViewSetFast(playerNo, 2);
        mbCameraMoveWait();
    }
    obj->work[3] = 1;
    mbPlayerColSnapPlayerSet(playerNo, FALSE);
    mbPlayerMotionKill(playerNo, motA);
    mbPlayerMotionKill(playerNo, motB);
    mbObjDispSet(work->unk88, FALSE);
    mbObjKill(objId);
    for (i = 0; i < 4; i++) {
        mbPlayerDispSet(i, TRUE);
    }
    mbPlayerMotionSet(playerNo, 1, 0x40000001);
    if (!doneF) {
        mbCameraPlayerViewSetFast(playerNo, 2);
    } else {
        mbCameraPlayerViewSet(playerNo, 2);
    }
    mbCameraMoveWait();
    if (!doneF) {
        mbWipeSpecialFadeOutCreate(1, 60);
    }
    mbMoveNumDispSet(playerNo, TRUE);
    if (rideF && GwPlayer[playerNo].moveNum <= 1 && !_CheckFlag(0x20001)) {
        mbMoveNumDispSet(playerNo, FALSE);
    }
}

HuVecF lbl_1_data_634 = { 0.0f, 0.0f, 1.0f };

void fn_1_B078(HuVecF *pos, HuVecF *rot, Mtx mtx)
{
    Mtx hookMtx;
    Mtx playerMtx;
    HuVecF dir;
    W05_WORK *work = lbl_1_bss_8;

    Hu3DModelObjMtxGet(mbObjModelIDGet(work->unk68), "ikadahook", hookMtx);
    Hu3DModelObjMtxGet(mbObjModelIDGet(work->unk64), "playerhook", playerMtx);
    PSMTXConcat(hookMtx, playerMtx, playerMtx);
    if (mtx != NULL) {
        PSMTXCopy(playerMtx, mtx);
    }
    if (pos != NULL) {
        pos->x = playerMtx[0][3];
        pos->y = playerMtx[1][3];
        pos->z = playerMtx[2][3];
    }
    if (rot != NULL) {
        playerMtx[0][3] = playerMtx[1][3] = playerMtx[2][3] = 0.0f;
        PSMTXMultVec(playerMtx, &lbl_1_data_634, &dir);
        rot->x = HuAtan(-dir.y, W05Sqrtf(dir.x * dir.x + dir.z * dir.z));
        rot->y = HuAtan(dir.x, dir.z);
        rot->z = 0.0f;
    }
}

void fn_1_B304(OMOBJ *obj)
{
    W05_WORK *work = lbl_1_bss_8;
    int modelId;
    float speed;
    float time;
    float maxTime;
    float rate;
    float t;
    float prev;
    HuVecF pos;
    HuVecF rot;

    if (mbExitCheck() || obj->work[3]) {
        omDelObjEx(mbObjMan, obj);
        return;
    }
    modelId = mbObjModelIDGet(work->unk68);
    time = mbObjMotionTimeGet(work->unk68);
    maxTime = mbObjMotionMaxTimeGet(work->unk68);
    speed = mbObjMotionSpeedGet(work->unk68);
    rate = time / maxTime;
    work->unk6C = time;
    work->unk70 = maxTime;
    work->unk78 = work->unk74;
    work->unk74 = rate;
    if (!work->unk80) {
        MBOBJID objId = work->unk68;
        mbObjAttrSet(objId, 0x40000002);
        return;
    } else {
        MBOBJID objId = work->unk68;
        mbObjAttrReset(objId, 0x40000002);
    }
    switch (obj->work[0]) {
        case 0:
            mbObjMotionTimeSet(work->unk68, 0.0f);
            mbObjMotionSpeedSet(work->unk68, 0.0f);
            obj->work[1] = 0;
            break;
        case 1:
            if (rate < 0.15f) {
                mbObjMotionSpeedSet(work->unk68, 1.0f);
            } else if (rate < 0.32f) {
                t = (rate - 0.15f) / 0.15f;
                if (t > 1.0f) {
                    t = 1.0f;
                }
                mbObjMotionSpeedSet(work->unk68, 1.0f + t * work->unk7C);
            } else if (rate < 0.9f) {
                mbObjMotionSpeedSet(work->unk68, 1.0f + work->unk7C);
            } else {
                t = (rate - 0.9f) / 0.1f;
                mbObjMotionSpeedSet(work->unk68, 1.0 + work->unk7C * HuCos(90.0f * t));
            }
            fn_1_B078(&pos, &rot, NULL);
            if (rate >= 0.0f && rate < 0.15f) {
                t = rate / 0.15f;
                fn_1_BB68(1, t, FALSE);
            } else if (rate > 0.85f) {
                t = (rate - 0.85) / 0.15f;
                fn_1_BB68(1, HuCos(90.0f * t), FALSE);
            } else if ((rate >= 0.39f && rate < 0.41) || (rate >= 0.57f && rate < 0.6) || (rate >= 0.68f && rate < 0.72)) {
            } else if ((rate >= 0.41 && rate < 0.45) || (rate >= 0.6 && rate < 0.65) || (rate >= 0.72 && rate < 0.76)) {
                prev = work->unk78;
                if ((prev >= 0.4 && prev < 0.41) || (prev >= 0.59 && prev < 0.6) || (prev >= 0.71 && prev < 0.72)) {
                    mbAudFXPlay(1506);
                }
                fn_1_BB68(3, 1.2f, TRUE);
            } else {
                fn_1_BB68(2, 1.0f, FALSE);
            }
            if (rate >= 1.0f) {
                obj->work[2] = 1;
                obj->work[0]++;
            }
            break;
        case 2:
            break;
        default:
            omDelObjEx(mbObjMan, obj);
            break;
    }
}

void fn_1_BB68(int num, float scale, int flag)
{
    HuVecF pos;
    Mtx mtx;
    int i;

    fn_1_B078(NULL, NULL, mtx);
    scale *= 0.75f;
    for (i = 0; i < num * 2; i++) {
        pos.x = 2.0f * (100.0f * (-0.5f + W05_RANDF()));
        pos.y = scale * (0.5f * (100.0f * W05_RANDF()));
        pos.z = 100.0f * (1.5f + 0.5f * W05_RANDF());
        PSMTXMultVec(mtx, &pos, &pos);
        fn_1_19A90(&pos, scale);
        if (flag) {
            pos.x = 2.0f * (100.0f * (-0.5f + W05_RANDF()));
            pos.y = scale * (0.5f * (100.0f * W05_RANDF()));
            pos.z = -(100.0f * (1.0f + W05_RANDF()));
            PSMTXMultVec(mtx, &pos, &pos);
            fn_1_19A90(&pos, scale);
        }
    }
    for (i = 0; i < num; i++) {
        pos.x = 100.0f * (1.0f + 0.5f * W05_RANDF());
        pos.y = scale * (0.5f * (100.0f * W05_RANDF()));
        pos.z = 2.5f * (100.0f * (-0.5f + W05_RANDF()));
        PSMTXMultVec(mtx, &pos, &pos);
        fn_1_19A90(&pos, scale);
        pos.x = -(100.0f * (1.0f + 0.5f * W05_RANDF()));
        pos.y = scale * (0.5f * (100.0f * W05_RANDF()));
        pos.z = 2.0f * (100.0f * (-0.5f + W05_RANDF()));
        PSMTXMultVec(mtx, &pos, &pos);
        fn_1_19A90(&pos, scale);
    }
}

HuVecF lbl_1_data_64C = { -791.0f, 488.0f, 1690.0f };
HuVecF lbl_1_data_658 = { 322.0f, 0.0f, 0.0f };
float lbl_1_data_664 = 2400.0f;
float lbl_1_data_668[3][2] = { { -0.2f, 0.6f }, { 0.2f, 0.6f }, { 0.2f, -0.6f } };
float lbl_1_data_680[3][2] = { { 0.3f, 0.3f }, { 0.0f, 0.3f }, { 0.0f, 0.2f } };
float lbl_1_data_698[3] = { 190.0f, 160.0f, 120.0f };
float lbl_1_data_6A4[3] = { -1.0f, 0.0f, 1.0f };
float lbl_1_data_6B0[3] = { -1.0f, -1.0f, -1.0f };

void fn_1_C398(int playerNo)
{
    W05_WORK *work = lbl_1_bss_8;
    int i;
    int j;
    int seNo;
    int camObj;
    int objId;
    float t;
    float maxTime;
    float time;
    HuVecF eye;
    HuVecF pos;
    HuVecF rot;
    HuVecF effPos;
    HuVecF effRot;
    int motFile[16];

    mbCameraEyeGet(&eye);
    camObj = mbObjCreate(DATANUM(DATA_capsule, 0x44), NULL, FALSE);
    mbObjDispSet(camObj, FALSE);
    mbObjPosSetV(camObj, &lbl_1_data_64C);
    mbCameraMoveObj(camObj, &lbl_1_data_658, NULL, lbl_1_data_664, -1.0f, -1);
    mbCameraMoveWait();
    motFile[0] = DATANUM(DATA_capsulechar1, 1);
    motFile[1] = DATANUM(DATA_capsulechar1, 2);
    motFile[2] = DATANUM(DATA_capsulechar1, 3);
    motFile[3] = DATANUM(DATA_capsulechar1, 4);
    motFile[4] = DATANUM(DATA_capsulechar1, 8);
    motFile[5] = DATANUM(DATA_capsulechar1, 10);
    motFile[6] = -1;
    objId = mbObjCreate(DATANUM(DATA_capsulechar1, 0), motFile, FALSE);
    mbObjMotionSet(objId, 1, 0x40000001);
    mbObjLayerSet(objId, 3);
    mbObjMotionTimeSet(work->unk180, mbObjMotionMaxTimeGet(work->unk180));
    Hu3DMotionCalc(mbObjModelIDGet(work->unk180));
    HuPrcVSleep();
    fn_1_7AF8(0, &pos, NULL, NULL);
    mbObjPosSetV(objId, &pos);
    fn_1_8124(objId, 0);
    mbWipeDissolveFadeInTime(5);
    mbWinCreate(2, 0x330017, -1);
    mbWinTopWait();
    mbAudFXDelaySet(30);
    mbAudFXPlay(971);
    mbev_CapPlayerMotShiftSet(objId, 3, 0, TRUE);
    for (i = 0; i < 3; i++) {
        if (i == 0) {
            mbObjMotionShiftSet(objId, 2, 0.0f, 8.0f, 0x40000001);
            mbObjRotGet(objId, &rot);
            for (j = 1; j <= 60.0f; j++) {
                t = j / 60.0f;
                mbObjRotSet(objId, 0.0f, mbev_CapAngleSumLerp(t, rot.y, lbl_1_data_698[i]), 0.0f);
                HuPrcVSleep();
            }
            mbObjMotionShiftSet(objId, 1, 0.0f, 8.0f, 0x40000001);
        }
        seNo = mbAudFXPlay(1513);
        maxTime = mbObjMotionMaxTimeGet(work->unk184);
        time = mbObjMotionTimeGet(work->unk184);
        for (j = 1; j <= 60.0f; j++) {
            t = j / 60.0f;
            mbObjMotionTimeSet(work->unk184, time + maxTime * lbl_1_data_680[i][0] * HuSin(180.0f * t) + maxTime * lbl_1_data_668[i][0] * HuSin(90.0f * t));
            HuPrcVSleep();
        }
        if (seNo != -1) {
            mbAudFXStop(seNo);
        }
        HuPrcSleep(6);
        if (i == 0) {
            seNo = mbAudFXPlay(1513);
            maxTime = mbObjMotionMaxTimeGet(work->unk188);
            time = mbObjMotionTimeGet(work->unk188);
            for (j = 1; j <= 60.0f; j++) {
                t = j / 60.0f;
                mbObjMotionTimeSet(work->unk188, time + maxTime * lbl_1_data_680[i][1] * HuSin(180.0f * t) + maxTime * lbl_1_data_668[i][1] * HuSin(90.0f * t));
                HuPrcVSleep();
            }
            if (seNo != -1) {
                mbAudFXStop(seNo);
            }
            HuPrcSleep(6);
        }
        mbAudFXPlay(1522);
        mbAudFXDelaySet(30);
        mbAudFXPlay(973);
        mbev_CapPlayerMotShiftSet(objId, 4, 0, TRUE);
        mbObjMotionTimeSet(work->unk194, 0.0f);
        mbObjMotionSpeedSet(work->unk194, 2.0f);
        while (mbObjMotionTimeGet(work->unk194) < mbObjMotionMaxTimeGet(work->unk194)) {
            HuPrcVSleep();
        }
        mbAudFXPlay(1514);
        mbCameraShakeSet(12, 50.0f);
        fn_1_7AF8(3, NULL, &effRot, NULL);
        fn_1_7AF8(4, &effPos, NULL, NULL);
        effPos.x += 0.5 * (100.0 * (HuCos(effRot.x) * HuSin(effRot.y)));
        effPos.y += 0.5 * (100.0 * HuSin(effRot.x));
        effPos.z += 0.5 * (100.0 * (HuCos(effRot.x) * HuCos(effRot.y)));
        fn_1_1F57C(effPos, effRot, 16);
        omAddObjEx(mbObjMan, 0x8000, 0, 0, -1, fn_1_8670);
        work->unk1DC = lbl_1_data_6A4[i];
        work->unk1E0 = lbl_1_data_6B0[i];
        HuPrcSleep(30);
    }
    mbAudFXDelaySet(30);
    mbAudFXPlay(971);
    mbev_CapPlayerMotShiftSet(objId, 3, 0x40000001, TRUE);
    HuPrcSleep(120);
    mbWipeDissolveFadeOutTime(1);
    mbObjMotionTimeSet(work->unk180, 0.0f);
    mbObjMotionSpeedSet(work->unk180, 0.0f);
    mbObjMotionTimeSet(work->unk184, 0.5f * mbObjMotionMaxTimeGet(work->unk184));
    mbObjMotionTimeSet(work->unk188, mbObjMotionMaxTimeGet(work->unk188) / 3.0f);
    mbObjMotionTimeSet(work->unk18C, 0.0f);
    mbObjMotionSpeedSet(work->unk18C, 0.0f);
    fn_1_8124(-1, 0);
    mbObjKill(objId);
    mbCameraFocusPlayerSet(playerNo);
    mbCameraEyeSetV(&eye);
    mbCameraMoveOnSet(FALSE);
    mbCameraMoveWait();
    mbCameraMoveOnSet(TRUE);
    mbObjKill(camObj);
}
/* @@PART5@@ */
void fn_1_CE08(int playerNo, u32 mAttr, int time)
{
    W05_WORK *work = lbl_1_bss_8;
    int i;
    int masuId;
    float dist;
    float t;
    Mtx mtx;
    HuVecF playerPos;
    HuVecF pos;
    HuVecF vel;
    HuVecF masuPos;
    HuVecF rot;
    HuVecF diff;
    GXColor color;

    for(i = 1; i < mbMasuNumGet(); i++) {
        if(mbMasuMAttrGet(i) & mAttr) {
            break;
        }
    }
    masuId = i;
    mbMasuPosGet(masuId, &masuPos);
    mbPlayerPosGet(playerNo, &playerPos);
    PSVECSubtract(&masuPos, &playerPos, &diff);
    dist = PSVECMag(&diff);
    PSMTXIdentity(mtx);
    mbPlayerMtxSet(playerNo, &mtx);
    mbPlayerMotionSet(playerNo, 9, 0);
    work->unk80 = 0;
    mbObjMotionSpeedSet(work->unk64, 1.0f);
    GwPlayer[playerNo].masuIdNext = masuId;
    for(i = 1; i <= time; i++) {
        if(i == (int)(0.33f*time)) {
            mbPlayerMotionShiftSet(playerNo, 6, 0.0f, 8.0f, 0x40000001);
        }
        t = (float)i/time;
        mbev_CapVecChase(t, &playerPos, &masuPos, &pos);
        pos.y += dist*HuSin(180.0f*t);
        rot.x = -720.0*HuSin(90.0f*t);
        rot.y = 360.0*HuSin(90.0f*t);
        rot.z = 0.0f;
        mbPlayerPosSetV(playerNo, &pos);
        mbPlayerRotSetV(playerNo, &rot);
        vel.x = vel.y = vel.z = 0.0f;
        color.a = 128;
        fn_1_1EE80(pos, vel, 100.0f*(0.5f+(0.5f*W05_RANDF())), 10.0f*(-0.5f+W05_RANDF()), 0.5f+(0.3f*W05_RANDF()), color);
        HuPrcVSleep();
    }
    GwPlayer[playerNo].masuId = masuId;
    mbPlayerColSnapPlayerSet(playerNo, TRUE);
    mbCameraMoveWait();
    mbCameraPlayerViewSet(playerNo, 0);
    mbCameraMoveWait();
    mbObjMotionSpeedSet(work->unk64, 0.0f);
    mbObjMotionTimeSet(work->unk64, 0.0f);
    mbObjMotionSpeedSet(work->unk68, 0.0f);
    mbObjMotionTimeSet(work->unk68, mbObjMotionMaxTimeGet(work->unk68));
    HuPrcSleep(90);
}

void fn_1_D390(int playerNo, int masuId, int motNo, int seNo, HuVecF *ofs)
{
    W05_WORK *work = lbl_1_bss_8;
    int coinNum;
    int time;
    int i;
    int j;
    float t;
    Mtx mtx;
    HuVecF playerPos;
    HuVecF endPos;
    HuVecF pos;
    HuVecF vel;
    HuVecF masuPos;
    HuVecF rot;
    HuVecF diff;
    GXColor color;
    float dist;

    mbMasuPosGet(masuId, &masuPos);
    mbPlayerPosGet(playerNo, &playerPos);
    endPos = playerPos;
    PSVECAdd(&endPos, ofs, &endPos);
    PSVECSubtract(&masuPos, &playerPos, &diff);
    dist = PSVECMag(&diff);
    PSMTXIdentity(mtx);
    mbPlayerMtxSet(playerNo, &mtx);
    mbPlayerMotionSet(playerNo, 9, 0);
    mbPlayerMotionSpeedSet(playerNo, 0.5f);
    work->unk80 = 0;
    mbObjMotionTimeSet(work->unk64, 0.0f);
    mbObjMotionSpeedSet(work->unk64, 1.0f);
    coinNum = mbPlayerCoinGet(playerNo);
    if(coinNum > 5) {
        coinNum = 5;
    }
    mbCoinAddDispExec(playerNo, -coinNum, FALSE, TRUE);
    diff = playerPos;
    diff.y += 250.0f;
    if(coinNum >= 1) {
        mbCoinDispCreate(&diff, -coinNum, -1, TRUE);
    }
    time = 60;
    for(i = 1; i <= time; i++) {
        if(i == (int)(0.33f*time)) {
            mbPlayerMotionShiftSet(playerNo, 6, 0.0f, 8.0f, 0x40000001);
        }
        t = (float)i/time;
        mbev_CapVecChase(t, &playerPos, &endPos, &pos);
        pos.y += 600.0*HuSin(180.0f*t);
        rot.x = -720.0*HuSin(90.0f*t);
        rot.y = 360.0*HuSin(90.0f*t);
        rot.z = 0.0f;
        mbPlayerPosSetV(playerNo, &pos);
        mbPlayerRotSetV(playerNo, &rot);
        vel.x = vel.y = vel.z = 0.0f;
        color.a = 128;
        fn_1_1EE80(pos, vel, 100.0f*(0.5f+(0.5f*W05_RANDF())), 10.0f*(-0.5f+W05_RANDF()), 0.5f+(0.3f*W05_RANDF()), color);
        if(t >= 0.5f && pos.y <= playerPos.y) {
            for(j = 0; j < 6; j++) {
                diff.x = playerPos.x+(2.0f*(100.0f*(-0.5f+W05_RANDF())));
                diff.y = (playerPos.y+(100.0f*(-0.5f+W05_RANDF())))-100.0f;
                diff.z = playerPos.z+(2.0f*(100.0f*(-0.5f+W05_RANDF())));
                fn_1_19A90(&diff, 1.0f+W05_RANDF());
            }
        }
        HuPrcVSleep();
    }
    mbPlayerMotionShiftSet(playerNo, motNo, 0.0f, 8.0f, 0x40000001);
    mbCameraFocusReset();
    rot.x = rot.y = rot.z = 0.0f;
    t = 0.0f;
    for(i = 0; i < 120.0f; i++) {
        mbObjMotionTimeSet(work->unk68, mbObjMotionTimeGet(work->unk68)+0.5f);
        Hu3DModelObjMtxGet(mbObjModelIDGet(work->unk68), "ikadahook", mtx);
        pos.x = mtx[0][3];
        pos.y = mtx[1][3];
        pos.z = mtx[2][3];
        PSVECAdd(&pos, ofs, &pos);
        endPos = pos;
        t += 0.02f;
        if(t > 1.0f) {
            t = 1.0f;
        }
        pos.y -= 100.0*HuSin(180.0f*t);
        rot.y += 5.0f;
        mbPlayerPosSetV(playerNo, &pos);
        mbPlayerRotSetV(playerNo, &rot);
        for(j = 0; j < 5; j++) {
            diff.x = endPos.x+(2.0f*(100.0f*(-0.5f+W05_RANDF())));
            diff.y = endPos.y+(100.0f*(-0.5f+W05_RANDF()));
            diff.z = endPos.z+(2.0f*(100.0f*(-0.5f+W05_RANDF())));
            fn_1_19A90(&diff, 0.5f+W05_RANDF());
        }
        HuPrcVSleep();
    }
    mbAudFXStop(seNo);
    mbWipeSpecialFadeInCreate(1, 1);
    mbPlayerPosSetV(playerNo, &masuPos);
    mbPlayerRotSet(playerNo, 0.0f, 0.0f, 0.0f);
    GwPlayer[playerNo].masuId = masuId;
    mbPlayerDispSet(playerNo, TRUE);
    mbPlayerMotionSet(playerNo, 6, 0x40000001);
    mbCameraPlayerViewSetFast(playerNo, 0);
    mbCameraMoveWait();
    mbObjMotionSpeedSet(work->unk64, 0.0f);
    mbObjMotionTimeSet(work->unk64, 0.0f);
    mbObjMotionSpeedSet(work->unk68, 0.0f);
    mbObjMotionTimeSet(work->unk68, mbObjMotionMaxTimeGet(work->unk68));
    mbWipeSpecialFadeOutCreate(1, 30);
    HuPrcSleep(90);
    mbPlayerMotionShiftSet(playerNo, 1, 0.0f, 8.0f, 0x40000001);
    HuPrcSleep(10);
}

HuVecF lbl_1_data_6BC[9] = {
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

int fn_1_DFB0(int playerNo, int masuId, int *slot, HuVecF *out, BOOL skipCenterF)
{
    int i;
    int j;
    HuVecF playerPos;
    HuVecF pos;
    HuVecF masuPos;

    mbMasuPosGet(masuId, &masuPos);
    slot[playerNo] = -1;
    for(i = 0; i < 9; i++) {
        if(skipCenterF && i == 0) {
            continue;
        }
        for(j = 0; j < 4; j++) {
            if(j != playerNo && i == slot[j]) {
                break;
            }
        }
        if(j < 4) {
            continue;
        }
        for(j = 0; j < 4; j++) {
            if(j != playerNo && masuId == GwPlayer[j].masuId) {
                mbPlayerPosGet(j, &playerPos);
                PSVECAdd(&masuPos, &lbl_1_data_6BC[i], &pos);
                PSVECSubtract(&playerPos, &pos, &pos);
                if(PSVECMag(&pos) < 75.0f) {
                    break;
                }
            }
        }
        if(j >= 4) {
            break;
        }
    }
    slot[playerNo] = i;
    PSVECAdd(&masuPos, &lbl_1_data_6BC[i], out);
    return i;
}

void fn_1_E120(OMOBJ *obj)
{
    W05_WORK *work = lbl_1_bss_8;
    s32 *objId = obj->data;
    HuVecF pos;
    HuVecF rot;

    if(mbExitCheck() || obj->work[3]) {
        if(obj->work[3]) {
            mbObjMotionTimeSet(work->unk68, mbObjMotionMaxTimeGet(work->unk68));
        }
        omDelObjEx(mbObjMan, obj);
        return;
    }
    switch(obj->work[0]) {
        case 0:
            mbObjMotionTimeSet(work->unk68, 4770.0f);
            mbObjMotionSpeedSet(work->unk68, 5.0f);
            obj->work[0]++;
            break;
        case 1:
            fn_1_B078(&pos, &rot, NULL);
            mbObjPosSetV(*objId, &pos);
            mbObjRotSetV(*objId, &rot);
            mbObjDispSet(*objId, TRUE);
            break;
    }
}

void fn_1_E4A0(int playerNo, int masuId)
{
    W05_WORK *work = lbl_1_bss_8;
    int masuNo;
    int linkId;
    s32 statId;
    int objId;
    int camObjId;
    int i;
    int choice;
    int winId;
    int mesId;
    int timer;
    int doneA;
    int doneB;
    int doneC;
    float angle;
    float t;
    float rotEnd;
    int motDataNum[16];
    HuVecF end;
    HuVecF start;
    HuVecF dir;
    HuVecF camRot;
    HuVecF pos;
    HuVecF masuPos;
    HuVecF linkPos;
    HuVec2f winPos;

    masuNo = masuId;
    mbMasuPosGet(masuNo, &masuPos);
    linkId = mbMasuAttrFindLink(masuNo, 0x2000);
    mbMasuPosGet(linkId, &linkPos);
    PSVECSubtract(&linkPos, &masuPos, &dir);
    work->unkBC = linkPos;
    angle = -150.0f;
    work->unkE0 = fmod(180.0f+angle, 360.0);
    work->unkC8 = work->unkBC;
    work->unkC8.x += 600.0*HuSin(angle-90.0f);
    work->unkC8.z += 600.0*HuCos(angle-90.0f);
    work->unkE4 = work->unkE0-90.0f;
    work->unkD4 = work->unkBC;
    work->unkD4.x += 600.0*HuSin(90.0f+angle);
    work->unkD4.z += 600.0*HuCos(90.0f+angle);
    work->unkE8 = 90.0f+work->unkE0;
    mbPlayerRotateStart(playerNo, HuAtan(dir.x, dir.z), 15);
    statId = mbBGRead(DATA_capsulechar3);
    if(statId != -1) {
        mbBGReadWait(statId);
    }
    motDataNum[0] = DATANUM(DATA_capsulechar3, 7);
    motDataNum[1] = DATANUM(DATA_capsulechar3, 8);
    motDataNum[2] = DATANUM(DATA_capsulechar3, 9);
    motDataNum[3] = DATANUM(DATA_capsulechar3, 10);
    motDataNum[4] = -1;
    objId = mbObjCreate(DATANUM(DATA_capsulechar3, 6), motDataNum, FALSE);
    mbObjMotionSet(objId, 1, 0x40000001);
    mbObjPosSetV(objId, &linkPos);
    HuDataDirClose(DATA_capsulechar3);
    mbObjLayerSet(objId, 3);
    camObjId = mbObjCreate(DATANUM(DATA_capsule, 68), NULL, TRUE);
    mbObjDispSet(camObjId, FALSE);
    mbObjPosSetV(camObjId, &linkPos);
    mbAudFXPlay(0x5DD);
    end = linkPos;
    start = work->shipPos[1];
    PSVECSubtract(&end, &start, &dir);
    angle = HuAtan(dir.x, dir.z);
    mbObjRotSet(objId, 0.0f, angle, 0.0f);
    mbObjMotionShiftSet(objId, 3, 0.0f, 8.0f, 0);
    for(i = 0; i <= 30.0f; i++) {
        t = i/30.0f;
        mbev_CapVecChase(t, &start, &end, &pos);
        pos.y += 3.0*(100.0*HuSin(180.0f*t));
        mbObjPosSetV(objId, &pos);
        HuPrcVSleep();
    }
    mbObjMotionShiftSet(objId, 1, 0.0f, 8.0f, 0x40000001);
    PSVECSubtract(&masuPos, &linkPos, &dir);
    rotEnd = HuAtan(dir.x, dir.z);
    for(i = 0; i <= 6.0f; i++) {
        t = i/6.0f;
        mbObjRotSet(objId, 0.0f, mbev_CapAngleSumLerp(HuSin(90.0f*t), angle, rotEnd), 0.0f);
        HuPrcVSleep();
    }
    mbWipeSpecialFadeInCreate(1, 1);
    mbCameraStackPush();
    PSVECSubtract(&linkPos, &masuPos, &dir);
    camRot.x = 352.0f;
    camRot.y = 30.0f;
    camRot.z = 0.0f;
    pos.x = 0.0f;
    pos.y = 300.0f;
    pos.z = 0.0f;
    mbCameraMoveObj(camObjId, &camRot, &pos, 2258.0f, -1.0f, -1);
    mbCameraMoveWait();
    for(i = 0; i < 4; i++) {
        if(i != playerNo) {
            mbPlayerDispSet(i, FALSE);
        }
    }
    mbWipeSpecialFadeOutCreate(1, 60);
    do {
        mbAudFXPlay(999);
        mbWinCreateChoice(1, 0x330018, 16, 0);
        if(GwPlayer[playerNo].comF) {
            mbComChoiceLeftSet();
        }
        mbWinTopWait();
        choice = mbWinTopChoiceGet();
        switch(choice) {
            case 0:
                break;
            case -1:
            case 1:
                mbAudFXPlay(1000);
                mbWinCreate(2, 0x33001A, 16);
                mbWinTopWait();
                break;
            default:
                mbev_Scroll(playerNo, FALSE);
                mbStatusDispSetAll(TRUE);
                break;
        }
    } while(choice == 2);
    if(choice == 0) {
        mbAudFXPlay(0x5DD);
        mbObjRotSet(objId, 0.0f, 180.0f+angle, 0.0f);
        mbObjMotionShiftSet(objId, 3, 0.0f, 8.0f, 0);
        for(i = 0; i <= 30.0f; i++) {
            t = i/30.0f;
            mbev_CapVecChase(t, &end, &start, &pos);
            pos.y += 3.0*(100.0*HuSin(180.0f*t));
            mbObjPosSetV(objId, &pos);
            HuPrcVSleep();
        }
        mbObjMotionShiftSet(objId, 1, 0.0f, 8.0f, 0x40000001);
        angle = fmod(180.0f+angle, 360.0);
        PSVECSubtract(&end, &start, &dir);
        rotEnd = HuAtan(dir.x, dir.z);
        for(i = 0; i <= 6.0f; i++) {
            t = i/6.0f;
            mbObjRotSet(objId, 0.0f, mbev_CapAngleSumLerp(HuSin(90.0f*t), angle, rotEnd), 0.0f);
            HuPrcVSleep();
        }
        mbev_CapStatusDispSetAll(FALSE, FALSE);
        end = masuPos;
        start = linkPos;
        mbPlayerMotionShiftSet(playerNo, 4, 0.0f, 8.0f, 0);
        for(i = 0; i <= 30.0f; i++) {
            t = i/30.0f;
            mbev_CapVecChase(t, &end, &start, &pos);
            pos.y += 2.0*(100.0*HuSin(180.0f*t));
            mbPlayerPosSetV(playerNo, &pos);
            HuPrcVSleep();
        }
        mbPlayerMotionShiftSet(playerNo, 1, 0.0f, 8.0f, 0x40000001);
        mbCameraMoveWait();
        PSVECSubtract(&masuPos, &linkPos, &dir);
        mbPlayerRotateStart(playerNo, HuAtan(dir.x, dir.z), 15);
        mbAudFXPlay(999);
        mbWinCreate(2, 0x330019, 16);
        mbWinTopWait();
        work->unkF8 = 0;
        fn_1_F5C4(playerNo);
        fn_1_10A18(objId);
        fn_1_11538();
        winId = mbWinCreateHelp(0x33001D);
        mbWinPosGet(winId, &winPos);
        mbWinPosSet(winId, winPos.x, 64.0f+winPos.y);
        timer = 600;
        mesId = GameMesCreate(1, timer/60, -1, -1);
        HuSprGrpDrawNoSet(GameMesGet(mesId)->grpId[0], 32);
        do {
            doneA = fn_1_F87C(timer);
            doneB = fn_1_10B90(timer);
            doneC = fn_1_115CC(timer);
            HuPrcVSleep();
            if(mesId >= 0) {
                GameMesDispSet(mesId, 1, (timer+59)/60);
            }
            if(timer < 0 && mesId >= 0) {
                GameMesDispSet(mesId, 2, -1);
                mesId = -1;
            }
        } while(--timer >= 0 || !doneA || !doneB || !doneC);
        mbWinKill(winId);
        fn_1_101F8();
        fn_1_114E4();
        fn_1_12288();
        mbPlayerPosGet(playerNo, &end);
        PSVECSubtract(&linkPos, &end, &dir);
        t = PSVECMag(&dir)/10.0f;
        if(t > 1.0f) {
            mbPlayerMoveExec(playerNo, NULL, &start, t, NULL, TRUE);
        }
        PSVECSubtract(&masuPos, &linkPos, &dir);
        mbPlayerRotateStart(playerNo, HuAtan(dir.x, dir.z), 15);
        while(!mbPlayerRotateCheck(playerNo)) {
            HuPrcVSleep();
        }
        mbCoinAddDispExec(playerNo, work->unkF8, FALSE, TRUE);
        mbev_CapCoinDisp(playerNo, work->unkF8, TRUE, TRUE);
        if(work->unkF8 > 0) {
            mbAudFXPlay(999);
            mbObjMotionShiftSet(objId, 2, 0.0f, 8.0f, 0x40000001);
            mbWinCreate(2, 0x33001B, 16);
        } else {
            mbAudFXPlay(1000);
            mbWinCreate(2, 0x33001C, 16);
        }
        mbWinTopWait();
    }
    mbWipeSpecialFadeInCreate(1, 1);
    mbev_CapStatusDispSetAll(TRUE, FALSE);
    for(i = 0; i < 4; i++) {
        mbPlayerDispSet(i, TRUE);
    }
    mbPlayerPosSetV(playerNo, &masuPos);
    mbPlayerRotSet(playerNo, 0.0f, 0.0f, 0.0f);
    mbPlayerMotionSet(playerNo, 1, 0x40000001);
    mbCameraPlayerViewSetFast(playerNo, 0);
    mbCameraMoveWait();
    mbWipeSpecialFadeOutCreate(1, 60);
    mbObjKill(camObjId);
    mbObjKill(objId);
}

void fn_1_F5C4(int playerNo)
{
    W05_WORK *work = lbl_1_bss_8;
    W05_RAFTPLAYER *raft;

    raft = W05Malloc(sizeof(W05_RAFTPLAYER));
    work->unkEC = raft;
    memset(raft, 0, sizeof(W05_RAFTPLAYER));
    raft->playerNo = playerNo;
    raft->mode = 0;
    raft->unk08 = 0;
    raft->unk0C = raft->unk10 = 0;
    raft->stkX = 0;
    raft->stkY = 0;
    raft->btn = 0;
    raft->btnDown = 0;
    raft->speedNo = 0;
    raft->pos.x = raft->pos.y = raft->pos.z = 0.0f;
    raft->vel.x = raft->vel.y = raft->vel.z = 0.0f;
    raft->rot.x = raft->rot.y = raft->rot.z = 0.0f;
    raft->unk70 = 120.0f+((45.0f*GwPlayer[playerNo].comDif)+(45.0f*W05_RANDF()));
    raft->unk74 = 20-(GwPlayer[playerNo].comDif*4);
    raft->unk78 = 0;
    raft->unk7C = (30.0f*GwPlayer[playerNo].comDif)+(60.0f*W05_RANDF());
    raft->unk80 = 20-(GwPlayer[playerNo].comDif*4);
}

int fn_1_F87C(int time)
{
    W05_WORK *work = lbl_1_bss_8;
    W05_RAFTPLAYER *raft = work->unkEC;
    int result = FALSE;
    int i;
    float speed;
    float sum;
    float t;
    HuVecF pos;
    HuVecF rot;

    if(time > 0) {
        if(!GwPlayer[raft->playerNo].comF) {
            raft->stkX = HuPadStkX[GwPlayer[raft->playerNo].padNo];
            raft->stkY = HuPadStkY[GwPlayer[raft->playerNo].padNo];
            raft->btn = HuPadBtn[GwPlayer[raft->playerNo].padNo];
            raft->btnDown = HuPadBtnDown[GwPlayer[raft->playerNo].padNo];
        } else {
            fn_1_1024C();
        }
    } else {
        raft->stkX = 0;
        raft->stkY = 0;
        raft->btn = 0;
        raft->btnDown = 0;
    }
    switch(raft->mode) {
        case 0:
        case 1:
            if(fabs(raft->stkX) > 8.0) {
                speed = 0.22f*raft->stkX;
            } else {
                speed = 0.0f;
            }
            raft->speed[raft->speedNo] = speed;
            if(++raft->speedNo >= 8) {
                raft->speedNo = 0;
            }
            for(i = 0, sum = 0.0f; i < 8; i++) {
                sum += raft->speed[i];
            }
            sum *= 0.125f;
            raft->pos.x += sum;
            if(speed < 0.0f) {
                raft->dir = -1.0f;
            } else if(speed > 0.0f) {
                raft->dir = 1.0f;
            }
            if(raft->btnDown & PAD_BUTTON_A) {
                raft->mode = 2;
                raft->vel.y = 35.0f;
                raft->unk0C = 10;
                mbPlayerMotionShiftSet(raft->playerNo, 4, 0.0f, 8.0f, 0);
            } else if(fabs(sum) <= 0.1f) {
                mbPlayerMotionShiftSet(raft->playerNo, 1, 0.0f, 8.0f, 0x40000001);
            } else if(fabs(sum) <= 7.5000005f) {
                mbPlayerMotionShiftSet(raft->playerNo, 2, 0.0f, 8.0f, 0x40000001);
            } else {
                mbPlayerMotionShiftSet(raft->playerNo, 3, 0.0f, 8.0f, 0x40000001);
            }
            raft->rot.y += 20.0f*raft->dir;
            result = TRUE;
            break;
        case 2:
            raft->pos.y += raft->vel.y;
            if((raft->btn & PAD_BUTTON_A) && --raft->unk0C > 0) {
                raft->vel.y -= 1.6333334f;
            } else {
                raft->vel.y -= 3.266667f;
                raft->unk0C = 0;
            }
            if(fabs(raft->stkX) > 8.0) {
                speed = 0.22f*raft->stkX;
            } else {
                speed = 0.0f;
            }
            if(raft->dir*speed < 0.0f) {
                speed *= 0.5f;
            }
            raft->speed[raft->speedNo] = speed;
            if(++raft->speedNo >= 8) {
                raft->speedNo = 0;
            }
            for(i = 0, sum = 0.0f; i < 8; i++) {
                sum += raft->speed[i];
            }
            sum *= 0.125f;
            raft->pos.x += sum;
            if(raft->pos.y <= 0.0f) {
                raft->mode = 0;
            }
            break;
        case 3:
            if(raft->unk08 == 0) {
                mbPlayerMotionShiftSet(raft->playerNo, 9, 0.0f, 8.0f, 0);
                raft->vel.y = 35.0f;
                raft->unk10 = 0;
                raft->unk08 = 60;
            }
            raft->pos.y += raft->vel.y;
            raft->vel.y -= 3.266667f;
            if(raft->pos.y <= 0.0f) {
                mbPlayerMotionShiftSet(raft->playerNo, 6, 0.0f, 8.0f, 0x40000001);
                raft->pos.y = 0.0f;
                raft->mode = 5;
            }
            break;
        case 5:
            if(--raft->unk08 <= 0) {
                raft->mode = 0;
                raft->unk08 = 0;
            }
            result = TRUE;
            break;
    }
    if(raft->pos.x > 600.0f) {
        raft->pos.x = 600.0f;
    }
    if(raft->pos.x < -600.0f) {
        raft->pos.x = -600.0f;
    }
    if(raft->pos.y < 0.0f) {
        raft->pos.y = 0.0f;
    }
    if(raft->rot.y < -90.0f) {
        raft->rot.y = -90.0f;
    }
    if(raft->rot.y > 90.0f) {
        raft->rot.y = 90.0f;
    }
    t = fabs((1.0f/600.0f)*raft->pos.x);
    if(raft->pos.x < 0.0f) {
        mbev_CapVecChase(t, &work->unkBC, &work->unkD4, &pos);
    } else {
        mbev_CapVecChase(t, &work->unkBC, &work->unkC8, &pos);
    }
    pos.y += raft->pos.y;
    rot = raft->rot;
    rot.y += work->unkE0;
    mbPlayerPosSetV(raft->playerNo, &pos);
    mbPlayerRotSetV(raft->playerNo, &rot);
    return result;
}

/* @@PART6@@ */
void fn_1_101F8(void)
{
    W05_WORK *work = lbl_1_bss_8;
    W05_RAFTPLAYER *com = work->unkEC;

    W05Free(work->unkEC);
    work->unkEC = NULL;
}

void fn_1_1024C(void)
{
    W05_WORK *work = lbl_1_bss_8;
    W05_RAFTPLAYER *com = work->unkEC;
    W05_ITEM *item = work->unkF4;
    float stick = 1.0f;
    int playerNo;
    int comDif;
    int j;
    int skipF;
    int num;
    int i;
    float stkX;
    float rate;
    HuVecF playerPos;
    HuVecF diff;
    W05_ITEM temp;
    W05_ITEM cand[32];

    com->stkX = 0;
    com->stkY = 0;
    com->btn = 0;
    com->btnDown = 0;
    mbPlayerPosGet(com->playerNo, &playerPos);
    comDif = GwPlayer[com->playerNo].comDif;
    playerNo = com->playerNo;
    if (!work->unkF4) {
        return;
    }
    item = work->unkF4;
    for (i = 0, num = 0; i < 32; i++, item++) {
        skipF = FALSE;
        if (item->objId == -1 || item->mode != 2 || item->type != 0) {
            continue;
        }
        if (item->pos.y > 500.0f + work->unkBC.y + 100.0f * comDif) {
            skipF = TRUE;
        }
        switch (comDif) {
            case 0:
                break;
            case 1:
                if (item->pos.y < 100.0f + work->unkBC.y) {
                    skipF = TRUE;
                }
                break;
            case 2:
                if (item->pos.y < 200.0f + work->unkBC.y) {
                    skipF = TRUE;
                }
                break;
            default:
                VECSubtract(&playerPos, &item->pos, &diff);
                if (item->pos.y < 300.0f + work->unkBC.y && fabs(diff.x) > 300.0) {
                    skipF = TRUE;
                }
                break;
        }
        if (!skipF) {
            memcpy(&cand[num], item, sizeof(W05_ITEM));
            num++;
        }
    }
    if (num <= 0) {
        item = work->unkF4;
        for (i = 0, num = 0; i < 32; i++, item++) {
            skipF = FALSE;
            if (item->objId == -1 || item->mode > 2 || item->type != 0) {
                continue;
            }
            memcpy(&cand[num], item, sizeof(W05_ITEM));
            num++;
        }
        stick = 0.3f * (0.1f * comDif);
    }
    if (num <= 0) {
        return;
    }
    for (i = 0; i < num - 1; i++) {
        for (j = i + 1; j < num; j++) {
            if (cand[i].pos.y > cand[j].pos.y) {
                temp = cand[j];
                cand[j] = cand[i];
                cand[i] = temp;
            }
        }
    }
    VECSubtract(&cand[0].pos, &playerPos, &diff);
    if (fabs(diff.x) > 20.0) {
        if (diff.x > 0.0f) {
            com->stkX = 64.0f * stick;
        }
        if (diff.x < 0.0f) {
            com->stkX = -64.0f * stick;
        }
    } else if (com->mode == 0 || com->mode == 1) {
        if (num > 5 && 100.0f * W05_RANDF() > comDif * 30) {
            com->btnDown = PAD_BUTTON_A;
        }
    } else if (com->mode == 2) {
        com->btn = PAD_BUTTON_A;
    }
    if (--com->unk70 <= 0) {
        if (com->unk70 == 0) {
            com->btnDown = PAD_BUTTON_A;
        }
        com->btn = PAD_BUTTON_A;
        if (--com->unk74 <= 0) {
            com->unk70 = 45.0f * GwPlayer[playerNo].comDif + 45.0f * W05_RANDF();
            com->unk74 = 20 - GwPlayer[playerNo].comDif * 4;
        }
    }
    rate = 0.35f + 0.2f * GwPlayer[playerNo].comDif;
    stkX = com->unk78 + rate * ((float)com->stkX - com->unk78);
    com->stkX = com->unk78 = stkX;
}

void fn_1_10A18(int objId)
{
    W05_WORK *work = lbl_1_bss_8;
    W05_MOVER *mover;

    mover = work->unkF0 = W05Malloc(sizeof(W05_MOVER));
    memset(mover, 0, sizeof(W05_MOVER));
    mover->objId = objId;
    mover->mode = 0;
    mover->time = 0;
    mover->maxTime = 0;
    mover->posNo = 1;
    mover->nextPosNo = 0;
    mover->rotStart = mover->rotEnd = 0.0f;
    mover->throwTime = 60.0f * (3.0f + 2.0f * W05_RANDF());
    mbObjPosGet(objId, &mover->pos);
    mover->vel.x = mover->vel.y = mover->vel.z = 0.0f;
    mbObjRotGet(objId, &mover->rot);
    mover->target.x = mover->target.y = mover->target.z = 0.0f;
}

/* lbl_1_data_728: the throw direction range per thrower position */
float lbl_1_data_728[4][2] = {
    { -1.0f, -0.0f },
    { -0.7f, 0.3f },
    { -0.3f, 0.7f },
    { 0.0f, 1.0f }
};

int fn_1_10B90(int time)
{
    W05_WORK *work = lbl_1_bss_8;
    W05_MOVER *mover = work->unkF0;
    int ret = FALSE;
    int posNo;
    float t;
    float dirX;
    HuVecF dir;
    HuVecF pos;

    if (mover->throwTime > 0) {
        mover->throwTime--;
    }
    switch (mover->mode) {
        case 0:
            if (++mover->time >= mover->maxTime && time > 0) {
                mover->time = 0;
                mover->maxTime = 0;
                mover->mode = 1;
            }
            ret = TRUE;
            break;
        case 1:
            do {
                mover->nextPosNo = (frand() & 0x7FFF) % 4;
            } while (mover->posNo == mover->nextPosNo);
            if (time < 30.0f) {
                mover->time = 0;
                mover->maxTime = 60;
                mover->mode = 0;
            } else {
                mover->time = 0;
                mover->maxTime = 24;
                mover->mode = 2;
            }
            ret = TRUE;
            break;
        case 2:
            if (mover->time == 0) {
                mover->pos = work->shipPos[mover->posNo];
                if (mover->nextPosNo > mover->posNo) {
                    posNo = mover->posNo + 1;
                } else if (mover->nextPosNo < mover->posNo) {
                    posNo = mover->posNo - 1;
                }
                mover->target = work->shipPos[posNo];
                VECSubtract(&mover->target, &mover->pos, &dir);
                mbObjRotSet(mover->objId, 0.0f, HuAtan(dir.x, dir.z), 0.0f);
                mbAudFXPlay(0x5DD);
                mbObjMotionShiftSet(mover->objId, 3, 0.0f, 8.0f, 0);
            }
            t = (float)++mover->time / mover->maxTime;
            mbev_CapVecChase(t, &mover->pos, &mover->target, &pos);
            pos.y += 3.0 * (100.0 * HuSin(180.0f * t));
            mbObjPosSetV(mover->objId, &pos);
            if (t >= 1.0f) {
                if (mover->nextPosNo > mover->posNo) {
                    mover->posNo++;
                } else if (mover->nextPosNo < mover->posNo) {
                    mover->posNo--;
                }
                mbObjMotionShiftSet(mover->objId, 1, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
                if (mover->nextPosNo == mover->posNo) {
                    mover->time = 0;
                    mover->maxTime = 12;
                    mover->mode = 3;
                } else {
                    mover->time = 0;
                    mover->maxTime = 24;
                }
            }
            break;
        case 3:
            if (mover->time == 0) {
                mbObjMotionShiftSet(mover->objId, 1, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
                mbObjRotGet(mover->objId, &pos);
                mover->rotStart = pos.y;
                VECSubtract(&work->unkBC, &work->shipPos[mover->posNo], &dir);
                mover->rotEnd = HuAtan(dir.x, dir.z);
            }
            t = (float)++mover->time / mover->maxTime;
            mbObjRotSet(mover->objId, 0.0f, mbev_CapAngleSumLerp(t, mover->rotStart, mover->rotEnd), 0.0f);
            if (t >= 1.0f) {
                mover->time = 0;
                mover->maxTime = 24;
                mover->mode = 4;
                mbObjMotionShiftSet(mover->objId, 4, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
            }
            break;
        case 4:
            t = (float)++mover->time / mover->maxTime;
            if ((mover->time & 3) == 0) {
                mbAudFXPlay(0x5DE);
                mbObjPosGet(mover->objId, &pos);
                pos.y += 100.0f;
                dirX = lbl_1_data_728[mover->posNo][0] + (lbl_1_data_728[mover->posNo][1] - lbl_1_data_728[mover->posNo][0]) * W05_RANDF();
                if (GwSystem.curTime == 0) {
                    if ((frand() & 7) == 0) {
                        fn_1_122DC(1, &pos, dirX, t);
                    } else {
                        fn_1_122DC(0, &pos, dirX, t);
                    }
                } else if (mover->throwTime <= 0) {
                    fn_1_122DC(2, &pos, dirX, t);
                    mover->throwTime = 60.0f * (3.0f + 2.0f * W05_RANDF());
                } else if ((frand() & 3) == 0) {
                    fn_1_122DC(1, &pos, dirX, t);
                } else {
                    fn_1_122DC(0, &pos, dirX, t);
                }
            }
            if (t >= 1.0f || time < 30.0f) {
                mover->time = 0;
                mover->maxTime = 60.0f * (0.1f + 0.1f * W05_RANDF());
                mover->mode = 0;
                mbObjMotionShiftSet(mover->objId, 1, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
            }
            ret = TRUE;
            break;
    }
    return ret;
}

void fn_1_114E4(void)
{
    W05_WORK *work = lbl_1_bss_8;
    W05_MOVER *mover = work->unkF0;

    W05Free(work->unkF0);
    work->unkF0 = NULL;
}

void fn_1_11538(void)
{
    W05_WORK *work = lbl_1_bss_8;
    W05_ITEM *item;
    int i;

    item = W05Malloc(32 * sizeof(W05_ITEM));
    work->unkF4 = item;
    memset(item, 0, 32 * sizeof(W05_ITEM));
    for (i = 0; i < 32; i++, item++) {
        item->objId = -1;
    }
}

int fn_1_115CC(int time)
{
    W05_WORK *work = lbl_1_bss_8;
    W05_ITEM *item = work->unkF4;
    int num = 0;
    int i = 0;
    float t;
    float speed;
    float angle;
    HuVecF pos;
    HuVecF effVel;
    HuVecF effPos;
    GXColor color;

    for (; i < 32; i++, item++) {
        if (item->objId == -1) {
            continue;
        }
        switch (item->mode) {
            case 0:
                t = (float)++item->time / item->maxTime;
                mbev_CapVecChase(t, &item->pos, &item->target, &pos);
                pos.y += 3.0 * (100.0 * HuSin(180.0f * t));
                switch (item->type) {
                    case 0:
                        item->rot.y += 5.0f;
                        break;
                    case 1:
                        break;
                    case 2:
                        effPos.x = pos.x + 100.0f * (-0.5f + W05_RANDF());
                        effPos.y = pos.y + 100.0f * (-0.5f + W05_RANDF());
                        effPos.z = pos.z + 100.0f * (-0.5f + W05_RANDF());
                        effVel.x = effVel.y = effVel.z = 0.0f;
                        color.r = 255;
                        color.g = 255;
                        color.b = 0;
                        color.a = 255;
                        fn_1_1DCE4(effPos, effVel, 100.0f * (0.5f + 0.3f * W05_RANDF()), 60.0f * (0.5f + 0.25f * W05_RANDF()), 0.0f, 0.0f, color);
                        break;
                }
                mbObjPosSetV(item->objId, &pos);
                mbObjRotSetV(item->objId, &item->rot);
                if (t >= 1.0f) {
                    item->pos = pos;
                    item->vel.x = item->vel.y = item->vel.z = 0.0f;
                    item->time = 0;
                    item->maxTime = 0;
                    item->mode = 1;
                }
                break;
            case 1:
                if (time <= 0) {
                    mbObjKill(item->objId);
                    item->objId = -1;
                }
                if (++item->time >= item->waitTime) {
                    item->time = 0;
                    item->maxTime = 0;
                    item->mode = 2;
                }
                break;
            case 2:
                VECAdd(&item->pos, &item->vel, &item->pos);
                item->vel.y -= item->gravity;
                item->vel.y *= 0.95f;
                switch (item->type) {
                    case 0:
                        item->rot.y += 4.0f + 2.5f * W05_RANDF();
                        break;
                    case 1:
                        item->rot.x += 4.0f + 2.5f * W05_RANDF();
                        break;
                    case 2:
                        effPos.x = item->pos.x + 100.0f * (-0.5f + W05_RANDF());
                        effPos.y = item->pos.y + 100.0f * (-0.5f + W05_RANDF());
                        effPos.z = item->pos.z + 100.0f * (-0.5f + W05_RANDF());
                        effVel.x = effVel.y = effVel.z = 0.0f;
                        color.r = 255;
                        color.g = 255;
                        color.b = 0;
                        color.a = 255;
                        fn_1_1DCE4(effPos, effVel, 100.0f * (0.5f + 0.3f * W05_RANDF()), 60.0f * (0.5f + 0.25f * W05_RANDF()), 0.0f, 0.0f, color);
                        break;
                }
                mbObjPosSetV(item->objId, &item->pos);
                mbObjRotSetV(item->objId, &item->rot);
                if (item->pos.y <= 50.0f + work->unkBC.y) {
                    item->pos.y = 50.0f + work->unkBC.y;
                    mbObjPosSetV(item->objId, &item->pos);
                    speed = 100.0f * (0.1f + 0.05f * W05_RANDF());
                    angle = 360.0f * W05_RANDF();
                    item->vel.x = speed * HuSin(angle);
                    item->vel.z = speed * HuCos(angle);
                    item->vel.y = 100.0f * (0.2f + 0.1f * W05_RANDF());
                    item->time = 0;
                    item->maxTime = 18;
                    item->mode = 3;
                    mbObjKill(item->objId);
                    item->objId = -1;
                }
                if (time <= 0 && item->objId >= 0) {
                    mbObjKill(item->objId);
                    item->objId = -1;
                    fn_1_1E6D0(&item->pos);
                }
                if (time >= 0) {
                    fn_1_12720(i);
                }
                break;
            case 3:
                VECAdd(&item->pos, &item->vel, &item->pos);
                item->vel.y -= item->gravity;
                if (item->type == 0) {
                    item->rot.y += 10.0f;
                }
                mbObjPosSetV(item->objId, &item->pos);
                mbObjRotSetV(item->objId, &item->rot);
                if (item->blinkTime <= 0) {
                    if (item->time & 1) {
                        mbObjDispSet(item->objId, FALSE);
                    } else {
                        mbObjDispSet(item->objId, TRUE);
                    }
                } else {
                    item->blinkTime--;
                }
                if (++item->time >= item->maxTime) {
                    mbObjKill(item->objId);
                    item->objId = -1;
                }
                break;
            case 4:
                break;
        }
        num++;
    }
    if (num > 0) {
        return FALSE;
    }
    return TRUE;
}

void fn_1_12288(void)
{
    W05_WORK *work = lbl_1_bss_8;
    W05_ITEM *item = work->unkF4;

    W05Free(work->unkF4);
    work->unkF4 = NULL;
}

void fn_1_122DC(int type, HuVecF *pos, float dirX, float t)
{
    W05_WORK *work = lbl_1_bss_8;
    W05_ITEM *item = work->unkF4;
    int i;
    float rate;

    for (i = 0; i < 32; i++, item++) {
        if (item->objId == -1) {
            break;
        }
    }
    if (i >= 32) {
        return;
    }
    item->objId = mbObjCreate(W05DataNumGet(lbl_1_data_50[type]), NULL, TRUE);
    mbObjLayerSet(item->objId, 3);
    mbObjPosSetV(item->objId, pos);
    item->mode = 0;
    item->type = type;
    item->time = 0;
    item->maxTime = 60.0 * (0.8 + 0.2f * W05_RANDF());
    item->waitTime = 30.0f * t;
    item->blinkTime = 0;
    item->gravity = 0.98f;
    item->pos = *pos;
    item->vel.x = item->vel.y = item->vel.z = 0.0f;
    item->rot.x = item->rot.y = item->rot.z = 0.0f;
    switch (item->type) {
        case 0:
            item->rot.y = 360.0f * W05_RANDF();
            break;
        case 1:
            item->rot.x = 360.0f * W05_RANDF();
            item->rot.y = 360.0f * W05_RANDF();
            item->rot.z = 360.0f * W05_RANDF();
            break;
    }
    rate = fabs(dirX);
    if (dirX < 0.0f) {
        mbev_CapVecChase(rate, &work->unkBC, &work->unkD4, &item->target);
    } else {
        mbev_CapVecChase(rate, &work->unkBC, &work->unkC8, &item->target);
    }
    item->target.y += 100.0f * (10.0f + 2.0f * t);
}

int fn_1_12720(int itemNo)
{
    W05_WORK *work = lbl_1_bss_8;
    W05_RAFTPLAYER *com = work->unkEC;
    W05_ITEM *item = &work->unkF4[itemNo];
    int ret = FALSE;
    float dist;
    float angle;
    HuVecF itemPos;
    HuVecF playerPos;
    HuVecF diff;
    HuVecF rot;

    if (item->objId == -1) {
        return FALSE;
    }
    if (com->unk08 != 0) {
        return FALSE;
    }
    mbPlayerPosGet(com->playerNo, &playerPos);
    mbObjPosGet(item->objId, &itemPos);
    VECSubtract(&playerPos, &itemPos, &diff);
    dist = W05Sqrtf(diff.x * diff.x + diff.z * diff.z);
    switch (item->type) {
        case 0:
            if (dist < 150.0f && itemPos.y < 200.0f + playerPos.y && itemPos.y > playerPos.y - 30.000002f) {
                mbCoinEffCreate(&itemPos);
                mbObjKill(item->objId);
                item->objId = -1;
                work->unkF8++;
                ret = TRUE;
            }
            break;
        case 2:
            if (dist < 150.0f && itemPos.y < 200.0f + playerPos.y && itemPos.y > playerPos.y - 30.000002f) {
                mbCoinEffCreate(&itemPos);
                mbObjKill(item->objId);
                item->objId = -1;
                work->unkF8 += 5;
                ret = TRUE;
            }
            break;
        case 1:
            if (dist < 100.0f && itemPos.y < 200.0f + playerPos.y && itemPos.y > playerPos.y - 30.000002f) {
                dist = 100.0f * (0.1f + 0.05f * W05_RANDF());
                angle = 360.0f * W05_RANDF();
                item->vel.x = dist * HuSin(angle);
                item->vel.z = dist * HuCos(angle);
                item->vel.y = 100.0f * (0.2f + 0.1f * W05_RANDF());
                item->time = 0;
                item->maxTime = 30;
                item->mode = 3;
                item->blinkTime = 18;
                rot.x = 90.0f * (-0.5f + W05_RANDF());
                rot.y = 360.0f * (-0.5f + W05_RANDF());
                rot.z = 0.0f;
                fn_1_1DF14(&itemPos, &rot);
                omVibrate(com->playerNo, 20, 7, 3);
                mbAudFXPlay(0x5DF);
                com->mode = 3;
                ret = TRUE;
            }
            break;
    }
    return ret;
}

/* lbl_1_data_748: the capsules fn_1_12D20 gives */
s32 lbl_1_data_748[3] = { 1, 2, 3 };
/* lbl_1_data_754: fn_1_12D20's two NPCs */
HuVecF lbl_1_data_754[2] = {
    { 2550.0f, 135.0f, 2755.0f },
    { 3220.0f, 135.0f, 2755.0f }
};

void fn_1_12D20(int playerNo, int masuId)
{
    W05_WORK *work = lbl_1_bss_8;
    int motTbl[16];
    int capsuleNo;
    int seNo = -1;
    int i;
    int objId;
    int coinNum;
    OMOBJ *coinEff;
    int motId;
    int statId;
    s16 linkMasuId;
    float t;
    HuVecF npcPos[2];
    HuVecF npcRot[2];
    char str[32];
    HuVecF playerPos;
    HuVecF masuPos;
    HuVecF rot;
    HuVecF dir;
    HuVecF pos;
    int npcObj[2];

    linkMasuId = mbMasuAttrFindLink(masuId, 0x2000);
    mbMasuPosGet(linkMasuId, &masuPos);
    mbPlayerPosGet(playerNo, &playerPos);
    mbPlayerMotionShiftSet(playerNo, 1, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
    statId = mbBGRead(0x100000);
    if (statId != -1) {
        mbBGReadWait(statId);
    }
    motId = mbPlayerMotionCreate(playerNo, 0x930031);
    mbWipeSpecialFadeInCreate(1, 1);
    objId = mbObjCreate(0xC0044, NULL, TRUE);
    pos = playerPos;
    pos.z -= 200.0f;
    mbObjDispSet(objId, FALSE);
    mbObjPosSetV(objId, &pos);
    pos.x = pos.z = 0.0f;
    pos.y = 200.0f;
    rot.x = -20.0f;
    rot.y = -25.0f;
    rot.z = 0.0f;
    mbCameraMoveObj(objId, &rot, &pos, 1750.0f, -1.09f, -1);
    VECSubtract(&masuPos, &playerPos, &dir);
    mbPlayerRotSet(playerNo, 0.0f, HuAtan(dir.x, dir.z), 0.0f);
    for (i = 0; i < 4; i++) {
        if (i != playerNo) {
            mbPlayerDispSet(i, FALSE);
        }
    }
    for (i = 0; i < 2; i++) {
        motTbl[0] = 0x10000C;
        motTbl[1] = 0x10000D;
        motTbl[2] = 0x10000E;
        motTbl[3] = -1;
        npcObj[i] = mbObjCreate(0x10000B, motTbl, FALSE);
        mbObjMotionSet(npcObj[i], 1, HU3D_MOTATTR_LOOP);
        mbObjLayerSet(npcObj[i], 3);
        npcPos[i] = lbl_1_data_754[i];
        VECSubtract(&playerPos, &npcPos[i], &dir);
        npcRot[i].x = npcRot[i].z = 0.0f;
        npcRot[i].y = HuAtan(dir.x, dir.z);
        mbObjPosSetV(npcObj[i], &npcPos[i]);
        mbObjRotSetV(npcObj[i], &npcRot[i]);
    }
    HuDataDirClose(0x100000);
    mbCameraMoveWait();
    mbWipeSpecialFadeOutCreate(1, 60);
    mbObjMotionShiftSet(npcObj[0], 3, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
    mbAudFXPosPlay(0x3C0, &npcPos[0]);
    mbWinCreate(2, 0x33001E, 15);
    mbWinTopInsertMesSet(mbPlayerNameMesGet(playerNo), 0);
    mbWinTopWait();
    mbObjMotionShiftSet(npcObj[0], 1, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
    mbObjMotionShiftSet(npcObj[1], 3, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
    mbAudFXPosPlay(0x3C1, &npcPos[1]);
    mbWinCreate(2, 0x33001F, 15);
    mbWinTopWait();
    mbObjMotionShiftSet(npcObj[0], 1, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
    mbObjMotionShiftSet(npcObj[1], 1, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
    mbWinCreateChoice(2, 0x330020, -1, 0);
    if (GwPlayer[playerNo].comF) {
        mbComChoiceLeftSet();
    }
    mbWinTopWait();
    if (mbWinTopChoiceGet() == 0) {
        mbPlayerMotionShiftSet(playerNo, motId, 0.0f, 8.0f, 0);
        mbObjMotionShiftSet(npcObj[0], 2, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
        mbObjMotionShiftSet(npcObj[1], 2, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
        for (i = 1; i <= 102.0f; i++) {
            t = i / 102.0f;
            t = HuSin(90.0f * (t * t));
            mbObjRotSet(npcObj[0], npcRot[0].x, npcRot[0].y + 360.0f * t, npcRot[0].z);
            mbObjRotSet(npcObj[1], npcRot[1].x, npcRot[1].y - 360.0f * t, npcRot[1].z);
            HuPrcVSleep();
        }
        mbObjMotionShiftSet(npcObj[0], 3, 0.0f, 8.0f, 0);
        mbObjMotionShiftSet(npcObj[1], 3, 0.0f, 8.0f, 0);
        HuPrcSleep(60);
        mbObjMotionShiftSet(npcObj[0], 1, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
        mbObjMotionShiftSet(npcObj[1], 1, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
        mbAudFXPlay(0x5EE);
        omVibrate(playerNo, 20, 7, 3);
        mbCameraShakeSet(60, 100.0f);
        HuPrcSleep(62);
        mbPlayerMotionShiftSet(playerNo, 9, 0.0f, 8.0f, 0);
        omVibrate(playerNo, 20, 7, 3);
        mbCameraShakeSet(12, 150.0f);
        HuPrcSleep(12);
        seNo = mbAudFXPlay(0x5E5);
        work->unk154 = 0;
        work->unk150 = 0;
        work->unk158 = 0;
        work->unk15C = 0;
        omAddObjEx(mbObjMan, 0x8000, 0, 0, -1, fn_1_15558);
        HuPrcSleep(30);
        mbPlayerMotionShiftSet(playerNo, 1, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
        capsuleNo = lbl_1_data_748[(frand() & 0x7FFF) % 3];
        while (work->unk154 < 1) {
            HuPrcVSleep();
        }
        if (frand() & 0x1F) {
            mbObjMotionShiftSet(npcObj[0], 3, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
            mbAudFXPosPlay(0x3C0, &npcPos[0]);
            mbWinCreate(2, 0x330021, 15);
            mbWinTopWait();
            mbObjMotionShiftSet(npcObj[0], 1, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
            mbObjMotionShiftSet(npcObj[1], 3, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
            mbAudFXPosPlay(0x3C0, &npcPos[1]);
            mbWinCreate(2, 0x330022, 15);
            mbWinTopWait();
            mbObjMotionShiftSet(npcObj[1], 1, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
            if (mbPlayerCapsuleNumGet(playerNo) < mbPlayerCapsuleMaxGet() && (mbRandMod(0x8000) & 3)) {
                mbCapCapsuleGet(playerNo, capsuleNo);
                mbPlayerCapsuleAdd(playerNo, capsuleNo);
                mbPlayerWinLoseVoicePlay(playerNo, 12, 0x243);
                mbPlayerMotionShiftSet(playerNo, 12, 0.0f, 8.0f, 0);
                mbWinCreate(2, 0x330025, -1);
                mbWinTopInsertMesSet(mbCapUseMesGet(capsuleNo), 0);
                mbWinTopWait();
            } else {
                coinNum = mbRandMod(6) + GwPlayer[playerNo].comDif * 3 + 6;
                for (i = 0; i < mbPlayerCapsuleNumGet(playerNo); i++) {
                    if (mbPlayerCapsuleGet(playerNo, i) < 0 || mbPlayerCapsuleGet(playerNo, i) > 3) {
                        break;
                    }
                }
                if (i >= mbPlayerCapsuleNumGet(playerNo)) {
                    coinNum += 10;
                }
                coinEff = mbev_CapEffCoinCreate();
                mbev_CapCoinAdd(coinEff, playerNo, coinNum, 800);
                mbev_CapEffCoinKill(coinEff);
                sprintf(str, "%d", coinNum);
                mbWinCreate(2, 0x330027, -1);
                mbWinTopInsertMesSet((u32)str, 0);
                mbWinTopWait();
            }
            work->unk154++;
            while (work->unk158 == 0) {
                HuPrcVSleep();
            }
            HuPrcSleep(30);
        } else {
            work->unk154++;
            while (work->unk158 == 0) {
                HuPrcVSleep();
            }
            HuPrcSleep(30);
            mbObjMotionShiftSet(npcObj[0], 3, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
            mbAudFXPosPlay(0x3C2, &npcPos[0]);
            mbWinCreate(2, 0x330023, 15);
            mbWinTopWait();
            mbObjMotionShiftSet(npcObj[0], 1, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
            mbObjMotionShiftSet(npcObj[1], 3, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
            mbAudFXPosPlay(0x3C2, &npcPos[1]);
            mbWinCreate(2, 0x330024, 15);
            mbWinTopWait();
            mbObjMotionShiftSet(npcObj[1], 1, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
            mbPlayerMotionShiftSet(playerNo, 13, 0.0f, 8.0f, 0);
            mbWinCreate(2, 0x330026, -1);
            mbWinTopWait();
        }
    }
    mbWipeSpecialFadeInCreate(1, 1);
    if (seNo != -1) {
        mbAudFXStop(seNo);
    }
    rot.x = -35.0f;
    rot.y = rot.z = 0.0f;
    pos.x = pos.z = 0.0f;
    pos.y = 100.0f;
    mbCameraMovePlayer(playerNo, &rot, &pos, 2000.0f, -1.0f, -1);
    mbPlayerRotSet(playerNo, 0.0f, 0.0f, 0.0f);
    mbPlayerMotionShiftSet(playerNo, 1, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
    mbCameraMoveWait();
    for (i = 0; i < 4; i++) {
        mbPlayerDispSet(i, TRUE);
    }
    mbPlayerMotionKill(playerNo, motId);
    mbObjKill(objId);
    for (i = 0; i < 2; i++) {
        mbObjKill(npcObj[i]);
    }
    mbWipeSpecialFadeOutCreate(1, 60);
}

/* @@PART7@@ */
HuVecF lbl_1_data_770[2] = {
    { 2550.0f, 135.0f, 2755.0f },
    { 3220.0f, 135.0f, 2755.0f }
};
HuVecF lbl_1_data_788[14] = {
    { 0.0f, 120.0f, 0.0f },
    { 0.0f, 133.0f, 0.0f },
    { 0.0f, 140.0f, 0.0f },
    { 0.0f, 110.0f, 0.0f },
    { 0.0f, 133.0f, 0.0f },
    { 0.0f, 140.0f, 0.0f },
    { 0.0f, 170.0f, 0.0f },
    { 0.0f, 60.0f, 0.0f },
    { 0.0f, 120.0f, 0.0f },
    { 0.0f, 115.0f, 0.0f },
    { 0.0f, 60.0f, 0.0f },
    { 0.0f, 115.0f, 0.0f },
    { 0.0f, 115.0f, 0.0f },
    { 0.0f, 115.0f, 0.0f }
};

void fn_1_13C3C(int playerNo, int masuId)
{
    s16 linkId;
    W05_WORK *work = lbl_1_bss_8;
    int seNo;
    int shift;
    BOOL cancelF;
    s32 statId;
    int i;
    int camObj;
    int boatObj;
    int j;
    int curPlayer;
    int nextPlayer;
    float t;
    int motId[16];
    int mdlTbl[16];
    int mdlTbl2[16];
    HuVecF objPos[2];
    HuVecF objRot[2];
    HuVecF playerPos;
    HuVecF masuPos;
    HuVecF rot;
    HuVecF dir;
    HuVecF pos;
    HuVecF boatPos;
    int masuTbl[4];
    int motTbl[4];
    int objId[2];

    seNo = -1;
    cancelF = FALSE;
    linkId = (s16)mbMasuAttrFindLink(masuId, 0x2000);
    mbMasuPosGet(linkId, &masuPos);
    mbPlayerPosGet(playerNo, &playerPos);
    mbPlayerMotionShiftSet(playerNo, 1, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
    if ((statId = mbBGRead(0x100000)) != -1) {
        mbBGReadWait(statId);
    }
    mbWipeSpecialFadeInCreate(1, 1);
    motId[0] = mbPlayerMotionCreate(playerNo, 0x930031);
    motId[1] = mbPlayerMotionCreate(playerNo, 0x930017);
    motId[2] = mbPlayerMotionCreate(playerNo, 0x930019);
    for (i = 0; i < 4; i++) {
        motTbl[i] = mbPlayerMotionCreate(i, 0x8E00D8);
    }
    camObj = mbObjCreate(0xC0044, NULL, TRUE);
    pos = playerPos;
    pos.z -= 200.0f;
    mbObjDispSet(camObj, FALSE);
    mbObjPosSetV(camObj, &pos);
    pos.x = pos.z = 0.0f;
    pos.y = 200.0f;
    rot.x = -20.0f;
    rot.y = -25.0f;
    rot.z = 0.0f;
    mbCameraMoveObj(camObj, &rot, &pos, 1750.0f, -1.09f, -1);
    PSVECSubtract(&masuPos, &playerPos, &dir);
    mbPlayerRotSet(playerNo, 0.0f, HuAtan(dir.x, dir.z), 0.0f);
    for (i = 0; i < 4; i++) {
        if (i != playerNo) {
            mbPlayerDispSet(i, FALSE);
        }
    }
    for (i = 0; i < 2; i++) {
        mdlTbl[0] = 0x10000C;
        mdlTbl[1] = 0x10000D;
        mdlTbl[2] = 0x10000E;
        mdlTbl[3] = -1;
        objId[i] = mbObjCreate(0x10000B, mdlTbl, FALSE);
        mbObjMotionSet(objId[i], 1, HU3D_MOTATTR_LOOP);
        mbObjLayerSet(objId[i], 3);
        objPos[i] = lbl_1_data_770[i];
        PSVECSubtract(&playerPos, &objPos[i], &dir);
        objRot[i].x = objRot[i].z = 0.0f;
        objRot[i].y = HuAtan(dir.x, dir.z);
        mbObjPosSetV(objId[i], &objPos[i]);
        mbObjRotSetV(objId[i], &objRot[i]);
    }
    mbCameraMoveWait();
    mbWipeSpecialFadeOutCreate(1, 60);
    mbObjMotionShiftSet(objId[0], 3, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
    mbAudFXPosPlay(0x3C0, &objPos[0]);
    mbWinCreate(2, 0x33002E, 15);
    mbWinTopInsertMesSet(mbPlayerNameMesGet(playerNo), 0);
    mbWinTopWait();
    mbObjMotionShiftSet(objId[0], 1, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
    mbObjMotionShiftSet(objId[1], 3, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
    mbAudFXPosPlay(0x3C1, &objPos[1]);
    mbWinCreate(2, 0x33001F, 15);
    mbWinTopWait();
    mbObjMotionShiftSet(objId[0], 1, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
    mbObjMotionShiftSet(objId[1], 1, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
    mbWinCreateChoice(2, 0x330020, -1, 0);
    if (GwPlayer[playerNo].comF) {
        mbComChoiceLeftSet();
    }
    mbWinTopWait();
    if (mbWinTopChoiceGet() != 0) {
        cancelF = TRUE;
    } else {
        mbPlayerMotionShiftSet(playerNo, motId[0], 0.0f, 8.0f, 0);
        mbObjMotionShiftSet(objId[0], 2, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
        mbObjMotionShiftSet(objId[1], 2, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
        for (i = 1; i <= 102.0f; i++) {
            t = i / 102.0f;
            t = HuSin(90.0f * (t * t));
            mbObjRotSet(objId[0], objRot[0].x, objRot[0].y + (360.0f * t), objRot[0].z);
            mbObjRotSet(objId[1], objRot[1].x, objRot[1].y - (360.0f * t), objRot[1].z);
            HuPrcVSleep();
        }
        mbObjMotionShiftSet(objId[0], 3, 0.0f, 8.0f, 0);
        mbObjMotionShiftSet(objId[1], 3, 0.0f, 8.0f, 0);
        HuPrcSleep(60);
        mbObjMotionShiftSet(objId[0], 1, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
        mbObjMotionShiftSet(objId[1], 1, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
        mbAudFXPlay(0x5EE);
        omVibrate(playerNo, 20, 7, 3);
        mbCameraShakeSet(60, 100.0f);
        HuPrcSleep(62);
        mbPlayerMotionShiftSet(playerNo, 9, 0.0f, 8.0f, 0);
        omVibrate(playerNo, 20, 7, 3);
        mbCameraShakeSet(12, 150.0f);
        HuPrcSleep(12);
    }
    if (!cancelF) {
        seNo = mbAudFXPlay(0x5E5);
        work->unk154 = 0;
        work->unk150 = 0;
        work->unk158 = 0;
        work->unk15C = 0;
        omAddObjEx(mbObjMan, 0x8000, 0, 0, -1, fn_1_15558);
        HuPrcSleep(30);
        mbPlayerMotionShiftSet(playerNo, 1, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
        while (work->unk154 < 1) {
            HuPrcVSleep();
        }
        mbObjMotionShiftSet(objId[0], 3, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
        mbAudFXPosPlay(0x3C0, &objPos[0]);
        mbWinCreate(2, 0x330028, 15);
        mbWinTopWait();
        mbObjMotionShiftSet(objId[0], 1, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
        mbObjMotionShiftSet(objId[1], 3, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
        mbAudFXPosPlay(0x3C0, &objPos[1]);
        mbWinCreate(2, 0x330029, 15);
        mbWinTopWait();
        mbObjMotionShiftSet(objId[0], 1, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
        mbObjMotionShiftSet(objId[1], 1, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
    } else {
        mbObjMotionShiftSet(objId[0], 3, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
        mbAudFXPosPlay(0x3C2, &objPos[0]);
        mbWinCreate(2, 0x33002A, 15);
        mbWinTopWait();
        mbObjMotionShiftSet(objId[0], 1, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
        mbObjMotionShiftSet(objId[1], 3, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
        mbAudFXPosPlay(0x3C2, &objPos[1]);
        mbWinCreate(2, 0x33002B, 15);
        mbWinTopWait();
        mbObjMotionShiftSet(objId[0], 1, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
        mbObjMotionShiftSet(objId[1], 1, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
    }
    mbPlayerRotateStart(playerNo, 0, 15);
    mdlTbl2[0] = 0x100010;
    mdlTbl2[1] = -1;
    boatObj = mbObjCreate(0x10000F, mdlTbl2, FALSE);
    mbObjMotionSet(boatObj, 1, HU3D_MOTATTR_LOOP);
    mbObjDispSet(boatObj, FALSE);
    mbObjLayerSet(boatObj, 3);
    HuDataDirClose(0x100000);
    while (!mbPlayerRotateCheck(playerNo)) {
        HuPrcVSleep();
    }
    mbPlayerMotionShiftSet(playerNo, motId[1], 0.0f, 8.0f, 0);
    HuPrcSleep(60);
    mbObjDispSet(boatObj, TRUE);
    for (i = 1; i <= 90.0f; i++) {
        t = i / 90.0f;
        mbPlayerPosGet(playerNo, &playerPos);
        PSVECAdd(&playerPos, &lbl_1_data_788[GwPlayer[playerNo].charNo], &boatPos);
        boatPos.y += 8.0 * (100.0 * HuCos(90.0f * t));
        mbObjPosSetV(boatObj, &boatPos);
        if (i == 60) {
            mbPlayerMotionShiftSet(playerNo, motId[2], 0.0f, 8.0f, 0);
        }
        HuPrcVSleep();
    }
    mbPlayerMotionShiftSet(playerNo, motTbl[playerNo], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
    HuPrcSleep(8);
    for (i = 1; i <= 120.0f; i++) {
        t = i / 120.0f;
        pos = playerPos;
        pos.y += 8.0 * (100.0 * HuCos(90.0f * (1.0f - t)));
        mbPlayerPosSetV(playerNo, &pos);
        PSVECAdd(&pos, &lbl_1_data_788[GwPlayer[playerNo].charNo], &boatPos);
        mbObjPosSetV(boatObj, &boatPos);
        HuPrcVSleep();
    }
    mbWipeSpecialFadeInCreate(1, 1);
    for (i = 0; i < 4; i++) {
        mbPlayerDispSet(i, FALSE);
        masuTbl[i] = GwPlayer[i].masuId;
    }
    mbObjDispSet(boatObj, FALSE);
    if (mbRandMod(0x8000) & 1) {
        shift = mbRandMod(3) + 1;
    } else {
        shift = -(mbRandMod(3) + 1);
    }
    for (j = 0; j < 4; j++) {
        curPlayer = playerNo + j;
        if (curPlayer >= 4) {
            curPlayer -= 4;
        } else if (curPlayer < 0) {
            curPlayer += 4;
        }
        nextPlayer = curPlayer + shift;
        if (nextPlayer >= 4) {
            nextPlayer -= 4;
        } else if (nextPlayer < 0) {
            nextPlayer += 4;
        }
        GwPlayer[curPlayer].masuId = masuTbl[nextPlayer];
        mbMasuPosGet(masuTbl[nextPlayer], &playerPos);
        mbPlayerPosSetV(curPlayer, &playerPos);
        mbPlayerRotSet(curPlayer, 0.0f, 0.0f, 0.0f);
        mbPlayerColSnapPlayerSet(curPlayer, TRUE);
        mbev_PlayerColMasu(curPlayer, masuTbl[nextPlayer], TRUE);
        pos.x = pos.z = 0.0f;
        pos.y = 100.0f;
        rot.x = -30.0f;
        rot.z = 0.0f;
        rot.y = 0.0f;
        mbCameraMoveMasu(masuTbl[nextPlayer], &rot, &pos, -1.0f, -1.0f, -1);
        mbCameraMoveWait();
        mbWipeSpecialFadeOutCreate(1, 60);
        mbObjDispSet(boatObj, TRUE);
        mbPlayerPosSetV(curPlayer, &playerPos);
        mbPlayerDispSet(curPlayer, TRUE);
        mbPlayerColSnapPlayerSet(curPlayer, FALSE);
        mbPlayerMotionSet(curPlayer, motTbl[curPlayer], HU3D_MOTATTR_LOOP);
        for (i = 1; i <= 120.0f; i++) {
            t = i / 120.0f;
            pos = playerPos;
            pos.y += 8.0 * (100.0 * HuCos(90.0f * t));
            mbPlayerPosSetV(curPlayer, &pos);
            PSVECAdd(&pos, &lbl_1_data_788[GwPlayer[curPlayer].charNo], &boatPos);
            mbObjPosSetV(boatObj, &boatPos);
            HuPrcVSleep();
        }
        mbPlayerColSnapPlayerSet(curPlayer, FALSE);
        mbPlayerMotionShiftSet(curPlayer, 1, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
        for (i = 1; i <= 120.0f; i++) {
            t = i / 120.0f;
            pos = playerPos;
            pos.y += 8.0 * (100.0 * HuCos(90.0f * (1.0f - t)));
            PSVECAdd(&pos, &lbl_1_data_788[GwPlayer[playerNo].charNo], &boatPos);
            mbObjPosSetV(boatObj, &boatPos);
            HuPrcVSleep();
        }
        mbObjDispSet(boatObj, FALSE);
        mbWipeSpecialFadeInCreate(1, 1);
        mbPlayerDispSet(curPlayer, FALSE);
        mbev_PlayerColMasu(curPlayer, masuTbl[nextPlayer], TRUE);
    }
    pos.x = pos.z = 0.0f;
    pos.y = 200.0f;
    rot.x = -20.0f;
    rot.y = -25.0f;
    rot.z = 0.0f;
    mbCameraMoveObj(camObj, &rot, &pos, 1750.0f, -1.09f, -1);
    mbCameraMoveWait();
    mbev_PlayerColMasu(playerNo, GwPlayer[playerNo].masuId, TRUE);
    for (i = 0; i < 4; i++) {
        mbPlayerDispSet(i, FALSE);
    }
    mbWipeSpecialFadeOutCreate(1, 60);
    mbAudFXPosPlay(0x3C0, &objPos[0]);
    mbObjMotionShiftSet(objId[0], 3, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
    mbWinCreate(2, 0x33002C, 15);
    mbWinTopWait();
    mbObjMotionShiftSet(objId[0], 1, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
    mbObjMotionShiftSet(objId[1], 3, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
    mbAudFXPosPlay(0x3C1, &objPos[1]);
    mbWinCreate(2, 0x33002D, 15);
    mbWinTopWait();
    mbObjMotionShiftSet(objId[0], 1, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
    mbObjMotionShiftSet(objId[1], 1, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
    mbWipeSpecialFadeInCreate(1, 1);
    work->unk15C = 1;
    if (seNo != -1) {
        mbAudFXStop(seNo);
    }
    rot.x = -35.0f;
    rot.y = rot.z = 0.0f;
    pos.x = pos.z = 0.0f;
    pos.y = 100.0f;
    mbCameraMovePlayer(playerNo, &rot, &pos, 2000.0f, -1.0f, -1);
    mbPlayerRotSet(playerNo, 0.0f, 0.0f, 0.0f);
    mbPlayerMotionShiftSet(playerNo, 1, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
    mbCameraMoveWait();
    for (i = 0; i < 4; i++) {
        mbPlayerDispSet(i, TRUE);
    }
    mbPlayerMotionKill(playerNo, motId[0]);
    mbPlayerMotionKill(playerNo, motId[1]);
    mbPlayerMotionKill(playerNo, motId[2]);
    for (i = 0; i < 4; i++) {
        mbPlayerMotionKill(i, motTbl[i]);
    }
    mbObjKill(camObj);
    for (i = 0; i < 2; i++) {
        mbObjKill(objId[i]);
    }
    mbObjKill(boatObj);
    mbWipeSpecialFadeOutCreate(1, 60);
}
void fn_1_15558(OMOBJ *obj)
{
    W05_WORK *work = lbl_1_bss_8;
    float scale;
    float t;

    if (mbExitCheck() || work->unk158) {
        omDelObjEx(mbObjMan, obj);
        return;
    }
    if (work->unk15C) {
        mbObjPosSetV(work->unk48, &lbl_1_data_0);
        mbObjMotionSpeedSet(work->unk48, 0.0f);
        mbObjMotionTimeSet(work->unk48, 0.0f);
        mbObjPosSetV(work->unk4C, &lbl_1_data_C);
        mbObjDispSet(work->unk4C, FALSE);
        work->unk158 = 1;
        return;
    }
    switch (work->unk154) {
        case 0:
            t = ++work->unk150 / 60.0f;
            mbObjPosSet(work->unk48, lbl_1_data_0.x, lbl_1_data_0.y + (200.0 * HuSin(90.0f * t)), lbl_1_data_0.z);
            mbObjMotionSpeedSet(work->unk48, 1.0f);
            mbObjPosSet(work->unk4C, lbl_1_data_C.x, lbl_1_data_C.y + (200.0 * HuSin(90.0f * t)), lbl_1_data_C.z);
            if ((scale = t * t) < 0.001) {
                scale = 0.001f;
            }
            mbObjScaleSet(work->unk4C, scale, scale, scale);
            mbObjDispSet(work->unk4C, TRUE);
            if (t >= 1.0f) {
                work->unk150 = 0;
                work->unk154++;
            }
            break;
        case 1:
            if ((work->unk150 += 2.0f + (2.0f * W05_RANDF())) > 360) {
                work->unk150 -= 360;
            }
            mbObjPosSet(work->unk48, lbl_1_data_0.x, (200.0f + lbl_1_data_0.y) + (0.5 * (100.0 * HuSin(work->unk150))), lbl_1_data_0.z);
            mbObjPosSet(work->unk4C, lbl_1_data_C.x, (200.0f + lbl_1_data_C.y) + (0.5 * (100.0 * HuSin(work->unk150))), lbl_1_data_C.z);
            break;
        case 2:
            mbObjPosGet(work->unk48, &work->unk160);
            mbObjPosGet(work->unk4C, &work->unk16C);
            work->unk150 = 0;
            work->unk154++;
            break;
        default:
            t = ++work->unk150 / 30.0f;
            work->unk160.y -= 10.0f * (1.0f + (2.0f * t));
            mbObjPosSetV(work->unk48, &work->unk160);
            mbObjMotionSpeedSet(work->unk48, -1.0f);
            work->unk16C.y -= 10.0f * (1.0f + (2.0f * t));
            mbObjPosSetV(work->unk4C, &work->unk16C);
            if ((scale = (1.0f - t) * (1.0f - t)) < 0.001f) {
                scale = 0.001f;
            }
            mbObjScaleSet(work->unk4C, scale, scale, scale);
            if (work->unk160.y <= lbl_1_data_0.y) {
                mbObjPosSetV(work->unk48, &lbl_1_data_0);
                mbObjPosSetV(work->unk4C, &lbl_1_data_C);
                mbObjDispSet(work->unk4C, FALSE);
                work->unk158 = 1;
                mbAudFXPlay(0x5E6);
                if (GwSystem.turnPlayerNo >= 0) {
                    omVibrate(GwSystem.turnPlayerNo, 20, 7, 3);
                }
                mbCameraShakeSet(24, 150.0f);
            }
            break;
    }
}

char lbl_1_data_830[] = "ukiwahook";
char lbl_1_data_83A[] = "lamphook";
char lbl_1_data_843[] = "punchhook";

void fn_1_15C98(void)
{
    W05_WORK *work = lbl_1_bss_8;
    int masuId;
    int num;
    int id;
    int linkId;
    int objId;
    HuVecF pos;
    HuVecF linkPos;
    HuVecF dir;

    objId = mbObjCreate(W05_DATANUM(0x23), NULL, FALSE);
    work->unk24C = objId;
    mbObjMotionSpeedSet(objId, 0.0f);
    if (lbl_1_bss_4->state == 0) {
        mbObjMotionTimeSet(objId, 0.0f);
    } else {
        mbObjMotionTimeSet(objId, mbObjMotionMaxTimeGet(objId) / 2.0f);
    }
    work->unk254 = 1;
    objId = mbObjCreate(W05_DATANUM(0x24), NULL, FALSE);
    work->unk250 = objId;
    mbObjMotionSpeedSet(objId, 0.0f);
    mbObjAttrSet(objId, HU3D_MOTATTR_LOOP);
    for (masuId = 1, num = 0; masuId < mbMasuNumGet(); masuId++) {
        if (mbMasuMAttrGet(masuId) & 0x2000) {
            id = masuId;
            linkId = (s16)mbMasuAttrFindLink(id, 0x2000);
            mbMasuPosGet(id, &pos);
            mbMasuPosGet(linkId, &linkPos);
            PSVECSubtract(&pos, &linkPos, &dir);
            objId = mbObjCreate(W05_DATANUM(0x22), NULL, TRUE);
            work->unk210[num] = objId;
            mbObjPosSetV(objId, &linkPos);
            objId = mbObjCreate(W05_DATANUM(0x25), NULL, TRUE);
            work->unk224[num] = objId;
            mbObjRotSet(objId, 0.0f, HuAtan(dir.x, dir.z), 0.0f);
            mbObjMotionSpeedSet(objId, 0.0f);
            mbObjHookSet(work->unk210[num], lbl_1_data_830, work->unk24C);
            mbObjHookSet(work->unk210[num], lbl_1_data_83A, work->unk250);
            mbObjHookSet(work->unk210[num], lbl_1_data_843, work->unk224[num]);
            work->unk238[num] = masuId;
            num++;
        }
    }
}

float lbl_1_data_850[14][2] = {
    { -180.0f, 400.0f }, { -200.0f, 400.0f }, { -230.0f, 400.0f }, { -220.0f, 400.0f },
    { -220.0f, 400.0f }, { -230.0f, 400.0f }, { -230.0f, 400.0f }, { -180.0f, 400.0f },
    { -220.0f, 370.0f }, { -209.99998f, 400.0f }, { -180.0f, 400.0f }, { -209.99998f, 400.0f },
    { -209.99998f, 400.0f }, { -209.99998f, 400.0f }
};

void fn_1_160E4(int playerNo, int masuId)
{
    W05_WORK *work = lbl_1_bss_8;
    int i;
    int idx;
    int id;
    int linkId;
    int objId;
    float t;
    float endTime;
    int motId[8];
    HuVecF masuPos;
    HuVecF linkPos;
    HuVecF dir;
    HuVecF target;
    HuVecF rot;
    HuVecF pos;

    for (i = 0; i < 5; i++) {
        if (work->unk238[i] == masuId) {
            break;
        }
    }
    idx = i;
    id = masuId;
    linkId = (s16)mbMasuAttrFindLink(id, 0x2000);
    mbMasuPosGet(id, &masuPos);
    mbMasuPosGet(linkId, &linkPos);
    PSVECSubtract(&linkPos, &masuPos, &dir);
    mbPlayerMotionShiftSet(playerNo, 1, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
    mbCameraPlayerViewSet(playerNo, 0);
    mbCameraMoveWait();
    motId[0] = mbPlayerMotionCreate(playerNo, 0x930038);
    motId[1] = mbPlayerMotionCreate(playerNo, 0x930008);
    if (PSVECMag(&dir) > 0.0f) {
        PSVECNormalize(&dir, &pos);
    }
    PSVECScale(&pos, &pos, lbl_1_data_850[GwPlayer[playerNo].charNo][0]);
    PSVECAdd(&linkPos, &pos, &target);
    target.y += lbl_1_data_850[GwPlayer[playerNo].charNo][1];
    mbPlayerRotateStart(playerNo, HuAtan(dir.x, dir.z), 15);
    while (!mbPlayerRotateCheck(playerNo)) {
        HuPrcVSleep();
    }
    CharFXPlay(GwPlayer[playerNo].charNo, 0x251);
    mbPlayerMotionShiftSet(playerNo, 4, 0.0f, 8.0f, 0);
    for (i = 1; i <= 36.0f; i++) {
        t = i / 36.0f;
        mbev_CapVecChase(t, &masuPos, &target, &pos);
        pos.y += 2.0 * (100.0 * HuSin(180.0f * t));
        mbPlayerPosSetV(playerNo, &pos);
        if (i == 27) {
            mbPlayerMotionShiftSet(playerNo, motId[0], 0.0f, 8.0f, 0);
        }
        HuPrcVSleep();
    }
    objId = work->unk224[idx];
    mbObjMotionTimeSet(objId, 0.0f);
    mbObjMotionSpeedSet(objId, 1.0f);
    mbAudFXPlay(0x5EC);
    pos.x = pos.z = 0.0f;
    pos.y = 300.0f;
    mbCameraMoveMasu(linkId, NULL, &pos, -1.0f, -1.0f, 30);
    if (PSVECMag(&dir) > 0.0f) {
        PSVECNormalize(&dir, &pos);
    }
    PSVECScale(&pos, &pos, -130.0f);
    PSVECAdd(&linkPos, &pos, &pos);
    pos.y += 475.0f;
    rot.x = 90.0f + (10.0f * (-0.5f + W05_RANDF()));
    rot.y = HuAtan(dir.x, dir.z);
    rot.z = 0.0f;
    fn_1_1DF14(&pos, &rot);
    omVibrate(playerNo, 20, 7, 3);
    mbPlayerMotionShiftSet(playerNo, motId[1], 999.0f, 8.0f, 0x40000004);
    for (i = 1; i <= 45.0f; i++) {
        t = i / 45.0f;
        mbev_CapVecChase(t, &target, &masuPos, &pos);
        pos.y += 4.0 * (100.0 * HuSin(180.0f * t));
        mbPlayerPosSetV(playerNo, &pos);
        if (i == 39) {
            mbPlayerMotionShiftSet(playerNo, 5, 0.0f, 8.0f, 0);
        }
        HuPrcVSleep();
    }
    mbPlayerMotionShiftSet(playerNo, 1, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
    objId = work->unk250;
    mbObjMotionSpeedSet(objId, 1.0f);
    mbAudFXPlay(0x5ED);
    objId = work->unk24C;
    if (lbl_1_bss_4->state == 0) {
        mbObjMotionTimeSet(objId, 0.0f);
        endTime = mbObjMotionMaxTimeGet(objId) / 2.0f;
    } else {
        mbObjMotionTimeSet(objId, mbObjMotionMaxTimeGet(objId) / 2.0f);
        endTime = mbObjMotionMaxTimeGet(objId);
    }
    mbObjMotionSpeedSet(objId, 1.0f);
    while (mbObjMotionTimeGet(objId) < endTime) {
        HuPrcVSleep();
    }
    mbObjMotionSpeedSet(objId, 0.0f);
    mbCameraMoveWait();
    mbWipeSpecialFadeInCreate(1, 1);
    fn_1_35F0(0, 1, 0);
    mbCameraPlayerViewSetFast(playerNo, 0);
    mbCameraMoveWait();
    mbPlayerPosSetV(playerNo, &masuPos);
    mbPlayerRotSet(playerNo, 0.0f, 0.0f, 0.0f);
    mbPlayerMotionShiftSet(playerNo, 1, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
    objId = work->unk250;
    mbObjMotionSpeedSet(objId, 0.0f);
    mbPlayerMotionKill(playerNo, motId[0]);
    mbPlayerMotionKill(playerNo, motId[1]);
    mbWipeSpecialFadeOutCreate(1, 60);
}
/* @@PART8@@ */
void fn_1_1698C(void)
{
    W05_WORK *work;
    HU3D_MODEL *modelP;
    HSF_DATA *hsf;
    HSF_BUFFER *faceBuf;
    HSF_BUFFER *vtxBuf;
    HSF_FACE *face;
    HuVecF *vtx;
    HuVec2f *st;
    HuVec2f *stBase;
    GXColor *color;
    HuVecF *vtxP;
    W05_WAVE *wave;
    int i;
    int j;
    int num;
    int hookId;
    int objId;
    int modelId;
    int pointNum;
    int lineNum;
    int triNum;
    int quadNum;
    int otherNum;
    float minX;
    float minZ;
    float maxX;
    float maxZ;
    float w;
    float d;
    float zRate;
    void *dlBegin;
    void *dlBuf;

    work = lbl_1_bss_8;
    work->unk50 = objId = mbObjCreate(W05_DATANUM(4), NULL, FALSE);
    mbObjDispSet(objId, FALSE);
    modelId = mbObjModelIDGet(objId);
    modelP = &Hu3DData[modelId];
    hsf = modelP->hsf;
    faceBuf = hsf->face;
    vtxBuf = hsf->vertex;
    pointNum = lineNum = triNum = quadNum = otherNum = 0;
    for (i = 0; i < hsf->faceNum; i++, faceBuf++) {
        face = faceBuf->data;
        for (j = 0; j < faceBuf->count; j++, face++) {
            switch (face->type & 7) {
                case 0:
                    pointNum++;
                    break;
                case 1:
                    lineNum++;
                    break;
                case 2:
                    triNum++;
                    break;
                case 3:
                    quadNum++;
                    break;
                default:
                    otherNum++;
                    break;
            }
        }
    }
    num = vtxBuf->count;
    work->waterVtxNum = num;
    work->waterSt = st = HuMemDirectMallocNum(HEAP_MODEL, num * sizeof(HuVec2f), modelP->mallocNo);
    memset(work->waterSt, 0, num * sizeof(HuVec2f));
    work->waterStBase = stBase = HuMemDirectMallocNum(HEAP_MODEL, num * sizeof(HuVec2f), modelP->mallocNo);
    memset(work->waterStBase, 0, num * sizeof(HuVec2f));
    work->waterStScroll = HuMemDirectMallocNum(HEAP_MODEL, num * sizeof(HuVec2f), modelP->mallocNo);
    memset(work->waterStScroll, 0, num * sizeof(HuVec2f));
    work->unk280 = 0.0f;
    work->unk284 = 0.0f;
    work->unk288 = work->unk28C = 0;
    work->unk290 = 0.0f;
    work->unk294 = 0.0f;
    work->unk298 = work->unk29C = 0.0f;
    work->waterColor = color = HuMemDirectMallocNum(HEAP_MODEL, num * sizeof(GXColor), modelP->mallocNo);
    memset(color, 0, num * sizeof(GXColor));
    work->waterVtx = vtx = HuMemDirectMallocNum(HEAP_MODEL, num * sizeof(HuVecF), modelP->mallocNo);
    memset(vtx, 0, num * sizeof(HuVecF));
    work->wave = wave = HuMemDirectMallocNum(HEAP_MODEL, num * sizeof(W05_WAVE), modelP->mallocNo);
    memset(wave, 0, num * sizeof(W05_WAVE));
    work->unk2BC = 0;
    work->waterAnim = HuSprAnimRead(HuDataReadNum(W05_DATANUM(0x2C), HU_MEMNUM_OVL));
    work->waterIndAnim = HuSprAnimRead(HuDataReadNum(W05_DATANUM(0x2D), HU_MEMNUM_OVL));
    vtxP = vtxBuf->data;
    for (i = 0; i < num; i++, wave++, vtxP++) {
        wave->angle.x = 360.0f * W05_RANDF();
        wave->angle.y = 360.0f * W05_RANDF();
        wave->angle.z = 360.0f * W05_RANDF();
        if (vtxP->z > -1000.0f) {
            zRate = 1.0f;
        } else if (vtxP->z < -2000.0f) {
            zRate = 0.0f;
        } else {
            zRate = (2000.0f + vtxP->z) / 1000.0f;
        }
        wave->amp.x = 0.3f * (100.0f * W05_RANDF());
        wave->amp.y = zRate * (0.6f * (100.0f * W05_RANDF()));
        wave->amp.z = 0.3f * (100.0f * W05_RANDF());
        wave->speed.x = 0.5f + W05_RANDF();
        wave->speed.y = 0.5f + W05_RANDF();
        wave->speed.z = 0.5f + W05_RANDF();
        wave->base.x = vtxP->x;
        wave->base.y = vtxP->y;
        wave->base.z = vtxP->z;
    }
    memcpy(work->waterVtx, vtxBuf->data, num * sizeof(HuVecF));
    vtxP = vtxBuf->data;
    minX = maxX = vtxP->x;
    minZ = maxZ = vtxP->z;
    work->unk2A4 = vtxP->y;
    for (i = 0; i < num; i++, vtxP++) {
        if (minX > vtxP->x) {
            minX = vtxP->x;
        }
        if (maxX < vtxP->x) {
            maxX = vtxP->x;
        }
        if (minZ > vtxP->z) {
            minZ = vtxP->z;
        }
        if (maxZ < vtxP->z) {
            maxZ = vtxP->z;
        }
    }
    w = maxX - minX;
    d = maxZ - minZ;
    work->unk2A0 = minX;
    work->unk2A8 = minZ;
    work->unk2AC = w;
    work->unk2B0 = 0.0f;
    work->unk2B4 = d;
    vtxP = vtxBuf->data;
    for (i = 0; i < num; i++, vtxP++, st++, stBase++, color++) {
        st->x = (vtxP->x - minX) / w;
        st->y = (vtxP->z - minZ) / d;
        stBase->x = (vtxP->x - minX) / (0.05f * w);
        stBase->y = (vtxP->z - minZ) / (0.05f * d);
        color->r = color->g = color->b = color->a = 255;
    }
    DCFlushRange(work->waterSt, num * sizeof(HuVec2f));
    DCFlushRange(work->waterStBase, num * sizeof(HuVec2f));
    DCFlushRange(work->waterColor, num * sizeof(GXColor));
    DCFlushRange(work->waterVtx, num * sizeof(GXColor));
    dlBegin = dlBuf = W05Malloc(0x10000);
    DCFlushRange(dlBuf, 0x10000);
    GXBeginDisplayList(dlBegin, 0x10000);
    GXBegin(GX_TRIANGLES, GX_VTXFMT0, triNum * 3);
    faceBuf = hsf->face;
    for (i = 0; i < hsf->faceNum; i++, faceBuf++) {
        face = faceBuf->data;
        for (j = 0; j < faceBuf->count; j++, face++) {
            switch (face->type & 7) {
            case 2:
                GXPosition1x16(face->index[0].vertex);
                GXColor1x16(face->index[0].vertex);
                GXTexCoord1x16(face->index[0].vertex);
                GXTexCoord1x16(face->index[0].vertex);
                GXPosition1x16(face->index[2].vertex);
                GXColor1x16(face->index[2].vertex);
                GXTexCoord1x16(face->index[2].vertex);
                GXTexCoord1x16(face->index[2].vertex);
                GXPosition1x16(face->index[1].vertex);
                GXColor1x16(face->index[1].vertex);
                GXTexCoord1x16(face->index[1].vertex);
                GXTexCoord1x16(face->index[1].vertex);
                break;
            }
        }
    }
    GXEnd();
    work->waterDlSize = GXEndDisplayList();
    work->waterDl = W05ModelMalloc(work->waterDlSize, modelP->mallocNo);
    memcpy(work->waterDl, dlBuf, work->waterDlSize);
    DCFlushRange(work->waterDl, work->waterDlSize);
    HuMemDirectFree(dlBuf);
    work->unk54 = hookId = Hu3DHookFuncCreate(fn_1_1761C);
    Hu3DModelCameraSet(hookId, HU3D_CAM0);
    work->unk58 = Hu3DHookFuncCreate(fn_1_17A84);
    Hu3DModelCameraSet(work->unk58, HU3D_CAM0);
    Hu3DModelLayerSet(work->unk58, 7);
}

GXColor lbl_1_data_8C0 = { 255, 255, 255, 255 };
GXColor lbl_1_data_8C4 = { 255, 255, 255, 255 };
GXColor lbl_1_data_8C8 = { 127, 127, 127, 24 };
float lbl_1_data_8CC[2][3] = {
    { 0.0f, 0.0f, 0.5f },
    { 0.0f, 0.5f, 0.0f }
};

void fn_1_1761C(HU3D_MODEL *modelP, Mtx *mtx)
{
    W05_WORK *work;
    HU3D_MODEL *mapModelP;
    HSF_DATA *hsf;
    HSF_BUFFER *faceBuf;
    HSF_BUFFER *vtxBuf;
    int modelId;
    int bmpFmt;

    work = lbl_1_bss_8;
    modelId = mbObjModelIDGet(work->unk50);
    mapModelP = &Hu3DData[modelId];
    hsf = mapModelP->hsf;
    faceBuf = hsf->face;
    vtxBuf = hsf->vertex;
    GXLoadPosMtxImm(*mtx, GX_PNMTX0);
    GXSetNumTevStages(1);
    GXSetNumTexGens(2);
    GXSetNumChans(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXSetTexCoordGen2(GX_TEXCOORD1, GX_TG_MTX2x4, GX_TG_TEX1, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevOrder(GX_TEVSTAGE1, GX_TEXCOORD1, GX_TEXMAP1, GX_COLOR0A0);
    GXSetTevColor(GX_TEVREG2, lbl_1_data_8C8);
    GXSetChanAmbColor(GX_COLOR0A0, lbl_1_data_8C0);
    GXSetChanMatColor(GX_COLOR0A0, lbl_1_data_8C4);
    bmpFmt = work->waterAnim->bmp->dataFmt & 0xF;
    GXSetTevKAlphaSel(GX_TEVSTAGE0, GX_TEV_KASEL_1);
    if (bmpFmt == 7 || bmpFmt == 8) {
        GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_TEXA, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO);
    } else {
        GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_TEXC, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO);
    }
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_KONST, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    HuSprTexLoad(work->waterAnim, 0, GX_TEXMAP0, GX_MIRROR, GX_MIRROR, GX_LINEAR);
    if (work->unk2BC == 0) {
        GXSetTexCoordGen2(GX_TEXCOORD1, GX_TG_MTX2x4, GX_TG_TEX1, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
        GXSetNumIndStages(1);
        GXSetIndTexOrder(GX_INDTEXSTAGE0, GX_TEXCOORD1, GX_TEXMAP1);
        GXSetIndTexCoordScale(GX_INDTEXSTAGE0, GX_ITS_1, GX_ITS_1);
        GXSetTevIndWarp(GX_TEVSTAGE0, GX_INDTEXSTAGE0, GX_TRUE, GX_FALSE, GX_ITM_1);
        GXSetIndTexMtx(GX_ITM_1, lbl_1_data_8CC, -1);
        HuSprTexLoad(work->waterIndAnim, 0, GX_TEXMAP1, GX_REPEAT, GX_REPEAT, GX_LINEAR);
    }
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL, GX_DF_CLAMP, GX_AF_NONE);
    GXSetAlphaCompare(GX_GEQUAL, 1, GX_AOP_AND, GX_GEQUAL, 1);
    GXSetZCompLoc(GX_TRUE);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_TRUE);
    GXSetBlendMode(GX_BM_NONE, GX_BL_ONE, GX_BL_ZERO, GX_LO_NOOP);
    GXSetCullMode(GX_CULL_BACK);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_INDEX16);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetArray(GX_VA_POS, work->waterVtx, sizeof(HuVecF));
    GXSetVtxDesc(GX_VA_CLR0, GX_INDEX16);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetArray(GX_VA_CLR0, work->waterColor, sizeof(GXColor));
    GXSetVtxDesc(GX_VA_TEX0, GX_INDEX16);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXSetArray(GX_VA_TEX0, work->waterSt, sizeof(HuVec2f));
    GXSetVtxDesc(GX_VA_TEX1, GX_INDEX16);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX1, GX_TEX_ST, GX_F32, 0);
    GXSetArray(GX_VA_TEX1, work->waterStScroll, sizeof(HuVec2f));
    GXCallDisplayList(work->waterDl, work->waterDlSize);
    GXSetNumIndStages(0);
    GXSetTevDirect(GX_TEVSTAGE0);
    GXSetTevDirect(GX_TEVSTAGE1);
}

HuVecF lbl_1_data_8E4 = { -9.0f, 905.0f, -1570.0f };
HuVecF lbl_1_data_8F0 = { -1124.0f, 615.0f, -2222.0f };
HuVecF lbl_1_data_8FC = { -62.0f, 210.0f, -636.0f };
HuVecF lbl_1_data_908 = { 1267.0f, -170.0f, -422.0f };

void fn_1_17A84(HU3D_MODEL *modelP, Mtx *mtx)
{
    W05_WORK *work;
    HU3D_MODEL *mapModelP;
    HSF_DATA *hsf;
    HSF_BUFFER *faceBuf;
    HSF_BUFFER *vtxBuf;
    HuVecF *vtx;
    W05_WAVE *wave;
    HuVec2f *stBase;
    HuVec2f *stScroll;
    int modelId;
    int i;
    float t;
    float angle;
    float decay2;
    float decay3;
    float sinY;
    float sinT;
    float sinX;
    float sinZ;
    float sinT3;
    HuVecF pos;

    work = lbl_1_bss_8;
    if (mbExitCheck()) {
        return;
    }
    modelId = mbObjModelIDGet(work->unk50);
    mapModelP = &Hu3DData[modelId];
    hsf = mapModelP->hsf;
    faceBuf = hsf->face;
    vtxBuf = hsf->vertex;
    vtx = work->waterVtx;
    wave = work->wave;
    for (i = 0; i < work->waterVtxNum; i++) {
        if (!omPauseChk()) {
            if ((wave->angle.x += wave->speed.x) >= 360.0f) {
                wave->angle.x -= 360.0f;
            }
            if ((wave->angle.y += wave->speed.y) >= 360.0f) {
                wave->angle.y -= 360.0f;
            }
            if ((wave->angle.z += wave->speed.z) >= 360.0f) {
                wave->angle.z -= 360.0f;
            }
        }
        vtx->x = wave->base.x + wave->amp.x * W05SinDeg(wave->angle.x);
        vtx->y = (wave->base.y - wave->amp.y) + wave->amp.y * W05SinDeg(wave->angle.y);
        vtx->z = wave->base.z + wave->amp.z * W05SinDeg(wave->angle.z);
        wave++;
        vtx++;
    }
    stBase = work->waterStBase;
    stScroll = work->waterStScroll;
    if (!omPauseChk()) {
        if (++work->unk288 >= work->unk28C) {
            work->unk288 = 0;
            work->unk28C = 60.0f * (10.0f + 10.0f * W05_RANDF());
            work->unk294 = 20.0f + 20.0f * W05_RANDF();
            work->unk298 = 0.002f;
            work->unk29C = 0.002f;
        }
        t = (float)work->unk288 / work->unk28C;
        work->unk290 = 45.0 + work->unk294 * W05_SIND(180.0f * t);
        angle = 0.7f + 0.3 * W05_SIND(180.0f * t);
        work->unk280 -= angle * (work->unk298 * W05_SIND(work->unk290));
        work->unk284 -= angle * (work->unk29C * W05_COSD(work->unk290));
    }
    for (i = 0; i < work->waterVtxNum; i++) {
        stScroll->x = stBase->x + work->unk280;
        stScroll->y = stBase->y + work->unk284;
        stBase++;
        stScroll++;
    }
    DCFlushRangeNoSync(work->waterSt, work->waterVtxNum * sizeof(HuVec2f));
    DCFlushRangeNoSync(work->waterStScroll, work->waterVtxNum * sizeof(HuVec2f));
    DCFlushRangeNoSync(work->waterVtx, work->waterVtxNum * sizeof(HuVecF));
    PPCSync();
    if (work->unk1B0 == 0 && work->unk1E4 != 0) {
        for (i = 0; i < 5; i++) {
            angle = 230.0f * (-0.5f + W05_RANDF());
            t = 100.0f * (1.5f + 0.5f * W05EffRandSF());
            pos.x = lbl_1_data_8E4.x + t * W05SinDeg(angle);
            pos.y = lbl_1_data_8E4.y;
            pos.z = lbl_1_data_8E4.z + t * W05CosDeg(angle);
            fn_1_19A90(&pos, 1.3f + 0.2f * (-0.5f + W05_RANDF()));
        }
        for (i = 0; i < 3; i++) {
            angle = -150.0f;
            t = 100.0f * (6.0f * W05EffRandSF());
            pos.x = lbl_1_data_8F0.x + t * W05SinDeg(angle);
            pos.y = lbl_1_data_8F0.y;
            pos.z = lbl_1_data_8F0.z + t * W05CosDeg(angle);
            fn_1_19A90(&pos, 1.0f + 0.3f * (-0.5f + W05_RANDF()));
        }
        for (i = 0; i < 3; i++) {
            angle = 160.0f;
            t = 100.0f * (4.0f * W05EffRandSF());
            pos.x = lbl_1_data_8FC.x + t * W05SinDeg(angle);
            pos.y = lbl_1_data_8FC.y;
            pos.z = lbl_1_data_8FC.z + t * W05CosDeg(angle);
            fn_1_19A90(&pos, 1.0f + 0.3f * (-0.5f + W05_RANDF()));
        }
    }
    if ((work->unk1AC != 0 || work->unk1B0 == 0) && work->unk1E4 != 0) {
        for (i = 0; i < 5; i++) {
            angle = 165.0f;
            t = 100.0f * (4.5f * W05EffRandSF());
            pos.x = lbl_1_data_908.x + t * W05SinDeg(angle);
            pos.y = lbl_1_data_908.y;
            pos.z = lbl_1_data_908.z + t * W05CosDeg(angle);
            fn_1_19A90(&pos, 1.3f + 0.2f * (-0.5f + W05_RANDF()));
        }
        angle = 165.0f;
        t = -225.0f;
        pos.x = lbl_1_data_908.x + t * W05SinDeg(angle);
        pos.y = lbl_1_data_908.y;
        pos.z = lbl_1_data_908.z + t * W05CosDeg(angle);
        fn_1_19A90(&pos, 1.3f + 0.2f * (-0.5f + W05_RANDF()));
    }
    if (work->unk1E4 != 0) {
        fn_1_1E3C0(12);
    }
    if (GwSystem.curTime) {
        if (work->unk14C != 0) {
            if (work->unk148 < 1.0f) {
                if ((work->unk148 += 0.1f) > 1.0f) {
                    work->unk148 = 1.0f;
                }
                for (i = 0; i < 2; i++) {
                    mbObjAlphaSet(work->masuObj2[i], 255.0f * work->unk148);
                    mbObjDispSet(work->masuObj2[i], TRUE);
                }
            }
        } else if (work->unk148 > 0.0f) {
            if ((work->unk148 -= 0.1f) < 0.0f) {
                work->unk148 = 0.0f;
                for (i = 0; i < 2; i++) {
                    mbObjDispSet(work->masuObj2[i], FALSE);
                }
            }
            for (i = 0; i < 2; i++) {
                mbObjAlphaSet(work->masuObj2[i], 255.0f * work->unk148);
            }
        }
    }
    if (work->unk1EC != 0) {
        if (--work->unk1E8 <= 0) {
            fn_1_76A4(5, &pos, NULL, NULL);
            pos.y += 100.0f;
            W05SplashCreate(pos);
            work->unk1E8 = 18.0f * (1.0f + 0.1f * W05_RANDF());
        }
    }
    if (work->unk1B0 != 0) {
        fn_1_1A13C();
        fn_1_1C0AC();
    }
    t = work->unk1D4 *= 0.99f;
    sinY = W05SinDeg(work->unk1C0);
    mbObjPosSet(work->unk178, 0.0f, 5.0f * sinY, 0.0f);
    sinT = mbSinDeg(360.0f * t);
    sinX = W05SinDeg(work->unk1C4);
    sinZ = W05SinDeg(work->unk1BC);
    mbObjRotSet(work->unk178, sinX + 10.0f * sinT, 0.0f, sinZ);
    if ((work->unk1BC += 3.0f * W05EffRandF()) >= 360.0f) {
        work->unk1BC -= 360.0f;
    }
    if ((work->unk1C0 += 3.0f * W05EffRandF()) >= 360.0f) {
        work->unk1C0 -= 360.0f;
    }
    if ((work->unk1C4 += 3.0f * W05EffRandF()) >= 360.0f) {
        work->unk1C4 -= 360.0f;
    }
    t = work->unk1D8 *= 0.99f;
    decay2 = work->unk1DC *= 0.98f;
    decay3 = work->unk1E0 *= 0.98f;
    sinY = W05SinDeg(work->unk1CC);
    mbObjPosSet(work->unk180, 0.0f, 5.0f * sinY, 0.0f);
    sinT = mbSinDeg(360.0f * t);
    sinZ = W05SinDeg(work->unk1D0);
    sinT3 = mbSinDeg(360.0f * decay3);
    sinX = W05SinDeg(work->unk1C8);
    mbObjRotSet(work->unk180, sinX + 5.0 * W05_SIND(360.0f * decay2), 0.0f, 5.0f * sinT3 + (sinZ + 10.0f * sinT));
    if ((work->unk1C8 += 3.0f * W05EffRandF()) >= 360.0f) {
        work->unk1C8 -= 360.0f;
    }
    if ((work->unk1CC += 3.0f * W05EffRandF()) >= 360.0f) {
        work->unk1CC -= 360.0f;
    }
    if ((work->unk1D0 += 3.0f * W05EffRandF()) >= 360.0f) {
        work->unk1D0 -= 360.0f;
    }
    if (work->unk1F0 >= 0) {
        fn_1_76A4(work->unk1F4, &pos, NULL, NULL);
        mbPlayerPosSetV(work->unk1F0, &pos);
    }
    if (work->unk1F8 >= 0) {
        fn_1_76A4(work->unk1FC, &pos, NULL, NULL);
        mbObjPosSetV(work->unk1F8, &pos);
    }
    if (work->unk200 >= 0) {
        fn_1_7AF8(work->unk204, &pos, NULL, NULL);
        mbPlayerPosSetV(work->unk200, &pos);
    }
    if (work->unk208 >= 0) {
        fn_1_7AF8(work->unk20C, &pos, NULL, NULL);
        mbObjPosSetV(work->unk208, &pos);
    }
}

void fn_1_19460(void)
{
    OMOBJ *obj;
    W05_SPLASHWORK *work;
    HU3D_MODEL *modelP;
    MBPARTICLE *particleP;
    MBPARTICLEDATA *data;
    int i;
    int j;
    int mdlId;
    ANIMDATA *anim;

    obj = lbl_1_bss_C = omAddObjEx(mbObjMan, 32768, 0, 0, -1, fn_1_1964C);
    work = obj->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(W05_SPLASHWORK), HU_MEMNUM_OVL);
    memset(work, 0, sizeof(W05_SPLASHWORK));
    work->anim = anim = HuSprAnimRead(HuDataReadNum(W05_DATANUM(0x2B), HU_MEMNUM_OVL));
    for (i = 0; i < 2; i++) {
        work->modelId[i] = mdlId = mbParticleCreate(anim, 512);
        modelP = &Hu3DData[work->modelId[i]];
        particleP = modelP->hookData;
        for (data = particleP->data, j = 0; j < particleP->num; j++, data++) {
            data->dispF = FALSE;
        }
        if (j == 0) {
            Hu3DModelLayerSet(work->modelId[i], 5);
            particleP->blendMode = MB_PARTICLE_BLEND_NORMAL;
        } else {
            Hu3DModelLayerSet(work->modelId[i], 6);
            particleP->blendMode = MB_PARTICLE_BLEND_ADDCOL;
        }
        mbParticleAttrSet(work->modelId[i], MB_PARTICLE_ATTR_STOPCNT);
        work->num[i] = 0;
    }
}

void fn_1_1964C(OMOBJ *obj)
{
    W05_SPLASHWORK *work = obj->data;
    HU3D_MODEL *modelP;
    MBPARTICLE *particleP;
    MBPARTICLEDATA *data;
    int i;
    int j;
    float rate;

    if (mbExitCheck() || lbl_1_bss_C == NULL) {
        for (i = 0; i < 2; i++) {
            if (work->modelId[i] != -1) {
                mbParticleKill(work->modelId[i]);
            }
            work->modelId[i] = -1;
        }
        omDelObjEx(mbObjMan, obj);
        lbl_1_bss_C = NULL;
        return;
    }
    for (i = 0; i < 2; i++) {
        modelP = &Hu3DData[work->modelId[i]];
        particleP = modelP->hookData;
        for (data = particleP->data, j = 0; j < particleP->num; j++, data++) {
            if (data->dispF == 0) {
                continue;
            }
            PSVECAdd(&data->pos, &data->vel, &data->pos);
            data->vel.y -= data->accel.y;
            rate = data->speedDecay -= data->colorIdx;
            data->color.a = data->accel.z * rate;
            if (rate <= 0.0f) {
                data->dispF = FALSE;
                work->num[i]--;
            }
        }
    }
}

void fn_1_197F8(void)
{
    lbl_1_bss_C = NULL;
}

int fn_1_1980C(void)
{
    OMOBJ *obj = lbl_1_bss_C;
    W05_SPLASHWORK *work;

    if (lbl_1_bss_C == NULL) {
        return 0;
    }
    work = obj->data;
    return work->num[0] + work->num[1];
}

void fn_1_19864(HuVecF *pos, HuVecF *vel, float scale, float rotZ, float accel, GXColor color, int time, int type)
{
    OMOBJ *obj = lbl_1_bss_C;
    W05_SPLASHWORK *work = obj->data;
    HU3D_MODEL *modelP;
    MBPARTICLE *particleP;
    MBPARTICLEDATA *data;
    int i;
    int no;

    if (lbl_1_bss_C == NULL) {
        return;
    }
    if (type == 0) {
        modelP = &Hu3DData[work->modelId[0]];
    } else {
        modelP = &Hu3DData[work->modelId[1]];
    }
    particleP = modelP->hookData;
    for (data = particleP->data, i = 0; i < particleP->num; i++, data++) {
        if (data->dispF == 0) {
            break;
        }
    }
    if (i >= particleP->num) {
        return;
    }
    data->time = data->aliveF = time;
    data->pos = *pos;
    data->scale = scale;
    data->color = color;
    data->rot.z = rotZ;
    data->animBank = 0;
    data->animNo = 0;
    data->animSpeed = 0.0f;
    data->animTime = 0.0f;
    data->dispF = TRUE;
    if (vel == NULL) {
        data->vel.x = data->vel.y = data->vel.z = 0.0f;
    } else {
        data->vel = *vel;
    }
    data->accel.y = accel;
    data->accel.z = color.a;
    data->speedDecay = 1.0f;
    data->colorIdx = 1.0f / time;
    if (type == 0) {
        no = 0;
    } else {
        no = 1;
    }
    work->num[no]++;
}

void fn_1_19A90(HuVecF *pos, float scale)
{
    HuVecF vel;
    GXColor color;
    float t;
    float s;
    int type;

    vel.x = 0.0f;
    vel.y = 5.0f * (0.8f + (0.3f * W05EffRandF()));
    vel.z = 0.0f;
    t = W05EffRandF();
    color.r = 150.0f + (63.0f * t);
    color.g = 150.0f + (63.0f * t);
    color.b = 190.0f + (63.0f * t);
    color.a = (96.0f + (63.0f * W05EffRandF())) - (64.0f * scale);
    s = scale * (1.0f + (0.25f * W05_RANDF()));
    if (W05_RANDF() < 0.7f) {
        type = 0;
    } else {
        type = 1;
    }
    fn_1_19864(pos, &vel, s * (100.0f * (0.75f + (0.5f * W05EffRandF()))), 360.0f * W05EffRandF(), 0.8166667f, color, 60.0f * (0.25f + (0.05f * W05EffRandF())), type);
}

/* @@PART9@@ */

void fn_1_1A13C(void)
{
    W05_WORK *work;
    int i;
    float radius;
    HuVecF rot;
    HuVecF ofs;
    HuVecF pos;
    Mtx mtx;
    work = lbl_1_bss_8;
    if(!(work->unk1B4 <= 0.0f)) {
        fn_1_76A4(2, &rot, &ofs, mtx);
        for(i=0; i<4; i++) {
            radius = 4.0f*(100.0f*W05_RANDF());
            pos.x = 100.0+(radius*sin(-0.7853981633974483));
            pos.y = 50.0f+(0.5f*(100.0f*(-0.5f+W05_RANDF())));
            pos.z = radius*cos(-0.7853981633974483);
            PSMTXMultVec(mtx, &pos, &pos);
            fn_1_19A90(&pos, 1.5f*work->unk1B4);
            radius = 4.0f*(100.0f*W05_RANDF());
            pos.x = 100.0+(radius*sin(-2.356194490192345));
            pos.y = 50.0f+(0.5f*(100.0f*(-0.5f+W05_RANDF())));
            pos.z = radius*cos(-2.356194490192345);
            PSMTXMultVec(mtx, &pos, &pos);
            fn_1_19A90(&pos, 1.5f*work->unk1B4);
            pos.x = -800.0f+(3.0f*(100.0f*W05_RANDF()));
            pos.y = 50.0f+(0.5f*(100.0f*(-0.5f+W05_RANDF())));
            pos.z = 300.0f+(0.5f*(100.0f*W05_RANDF()));
            PSMTXMultVec(mtx, &pos, &pos);
            fn_1_19A90(&pos, 1.5f*work->unk1B4);
            pos.x = -800.0f+(3.0f*(100.0f*W05_RANDF()));
            pos.y = 50.0f+(0.5f*(100.0f*(-0.5f+W05_RANDF())));
            pos.z = -300.0f+(0.5f*(100.0f*W05_RANDF()));
            PSMTXMultVec(mtx, &pos, &pos);
            fn_1_19A90(&pos, 1.5f*work->unk1B4);
        }
    }
}

void fn_1_1C0AC(void)
{
    W05_WORK *work;
    int i;
    float radius;
    HuVecF rot;
    HuVecF ofs;
    HuVecF pos;
    Mtx mtx;
    work = lbl_1_bss_8;
    if(!(work->unk1B8 <= 0.0f)) {
        fn_1_7AF8(2, &rot, &ofs, mtx);
        for(i=0; i<4; i++) {
            radius = 4.0f*(100.0f*W05_RANDF());
            pos.x = 100.0+(radius*sin(-0.7853981633974483));
            pos.y = 50.0f+(0.5f*(100.0f*(-0.5f+W05_RANDF())));
            pos.z = radius*cos(-0.7853981633974483);
            PSMTXMultVec(mtx, &pos, &pos);
            fn_1_19A90(&pos, 1.5f*work->unk1B8);
            radius = 4.0f*(100.0f*W05_RANDF());
            pos.x = 100.0+(radius*sin(-2.356194490192345));
            pos.y = 50.0f+(0.5f*(100.0f*(-0.5f+W05_RANDF())));
            pos.z = radius*cos(-2.356194490192345);
            PSMTXMultVec(mtx, &pos, &pos);
            fn_1_19A90(&pos, 1.5f*work->unk1B8);
            pos.x = -900.0f+(100.0f*W05_RANDF());
            pos.y = 50.0f+(0.5f*(100.0f*(-0.5f+W05_RANDF())));
            pos.z = 100.0f*W05_RANDF();
            PSMTXMultVec(mtx, &pos, &pos);
            fn_1_19A90(&pos, 1.5f*work->unk1B8);
        }
    }
}
/* @@PART10@@ */
void fn_1_1D82C(void)
{
    OMOBJ *obj;
    W05_SPARKWORK *work;
    ANIMDATA *anim;
    void *mem;
    MBPARTICLE *particleP;
    HU3D_MODEL *modelP;
    MBPARTICLEDATA *dataP;
    int i;
    int modelId;
    obj = lbl_1_bss_10 = omAddObjEx(mbObjMan, 32768, 0, 0, -1, fn_1_1D95C);
    obj->data = mem = HuMemDirectMallocNum(HEAP_HEAP, sizeof(W05_SPARKWORK), HU_MEMNUM_OVL);
    work = mem;
    memset(work, 0, sizeof(W05_SPARKWORK));
    work->anim = anim = HuSprAnimRead(HuDataReadNum(DATANUM(DATA_capsule, 41), HU_MEMNUM_OVL));
    work->modelId = modelId = mbParticleCreate(anim, 512);
    Hu3DModelLayerSet(work->modelId, 5);
    work->num = 0;
    modelP = &Hu3DData[work->modelId];
    particleP = modelP->hookData;
    dataP = particleP->data;
    for(i=0; i<particleP->num; i++, dataP++) {
        dataP->dispF = FALSE;
    }
    mbParticleAttrSet(work->modelId, MB_PARTICLE_ATTR_STOPCNT);
}

void fn_1_1D95C(OMOBJ *obj)
{
    W05_SPARKWORK *work;
    MBPARTICLEDATA *dataP;
    MBPARTICLE *particleP;
    HU3D_MODEL *modelP;
    int i;
    float t;
    float s;
    work = obj->data;
    if(mbExitCheck() || lbl_1_bss_10 == NULL) {
        mbParticleKill(work->modelId);
        omDelObjEx(mbObjMan, obj);
        lbl_1_bss_10 = NULL;
        return;
    }
    if(work->num <= 0) {
        Hu3DModelDispOff(work->modelId);
        return;
    }
    Hu3DModelDispOn(work->modelId);
    modelP = &Hu3DData[work->modelId];
    particleP = modelP->hookData;
    dataP = particleP->data;
    for(i=0; i<particleP->num; i++, dataP++) {
        if(!dataP->dispF) {
            continue;
        }
        PSVECAdd(&dataP->pos, &dataP->vel, &dataP->pos);
        if(dataP->colorIdx) {
            dataP->vel.y -= dataP->colorIdx;
        }
        if(dataP->time == 0) {
            dataP->scale = dataP->accel.x*dataP->accel.y;
            dataP->accel.y -= dataP->accel.z;
        } else {
            if(dataP->accel.y > 0.8f) {
                t = 5.0f*(dataP->accel.y-0.8f);
                s = W05CosDeg(90.0f*t);
            } else {
                t = 1.25f*dataP->accel.y;
                s = W05SinDeg(90.0f*t);
            }
            dataP->scale = s*dataP->accel.x;
            dataP->accel.y -= dataP->accel.z;
        }
        dataP->rot.z += dataP->scaleBase;
        if(dataP->accel.y <= 0.0f) {
            dataP->time = 0;
            dataP->scale = 0.0f;
            dataP->dispF = FALSE;
            work->num--;
        }
    }
}

void fn_1_1DC08(void)
{
    lbl_1_bss_10 = NULL;
}

int fn_1_1DC1C(void)
{
    OMOBJ *obj = lbl_1_bss_10;
    W05_SPARKWORK *work;
    if(lbl_1_bss_10 == NULL) {
        return 0;
    }
    work = obj->data;
    return work->num;
}

void fn_1_1DC6C(int blendMode)
{
    OMOBJ *obj = lbl_1_bss_10;
    W05_SPARKWORK *work;
    MBPARTICLE *particleP;
    HU3D_MODEL *modelP;
    if(lbl_1_bss_10 != NULL) {
        work = obj->data;
        modelP = &Hu3DData[work->modelId];
        particleP = modelP->hookData;
        particleP->blendMode = blendMode;
    }
}

int fn_1_1DCE4(HuVecF pos, HuVecF vel, float scale, float speed, float rotSpeed, float gravity, GXColor color)
{
    MBPARTICLEDATA *dataP;
    MBPARTICLE *particleP;
    int i;
    OMOBJ *obj;
    W05_SPARKWORK *work;
    HU3D_MODEL *modelP;
    if(lbl_1_bss_10 == NULL) {
        return -1;
    }
    obj = lbl_1_bss_10;
    work = obj->data;
    modelP = &Hu3DData[work->modelId];
    particleP = modelP->hookData;
    dataP = particleP->data;
    for(i=0; i<particleP->num; i++, dataP++) {
        if(dataP->scale <= 0.0f) {
            break;
        }
    }
    if(i >= particleP->num) {
        return -1;
    }
    dataP->dispF = TRUE;
    dataP->time = dataP->aliveF = 0;
    dataP->pos.x = pos.x;
    dataP->pos.y = pos.y;
    dataP->pos.z = pos.z;
    dataP->vel.x = vel.x;
    dataP->vel.y = vel.y;
    dataP->vel.z = vel.z;
    dataP->accel.x = scale;
    dataP->accel.y = 1.0f;
    if(speed) {
        dataP->accel.z = 1.0f/speed;
    } else {
        dataP->accel.z = 1.0f;
    }
    dataP->colorIdx = gravity;
    dataP->scaleBase = rotSpeed;
    dataP->scale = scale;
    dataP->color = color;
    dataP->rot.z = 360.0f*W05_RANDF();
    dataP->time = 0;
    work->num++;
    return i;
}

void fn_1_1DF14(HuVecF *pos, HuVecF *rot)
{
    int i;
    float angleY;
    float angleX;
    float speed;
    HuVecF vel;
    GXColor color;
    Mtx mtx;
    if(rot != NULL) {
        mtxRot(mtx, rot->x, rot->y, rot->z);
    } else {
        PSMTXIdentity(mtx);
    }
    for(i=0; i<16; i++) {
        angleY = (45.0f*i)+(10.0f*(-0.5f+W05_RANDF()));
        if(i & 1) {
            angleX = 10.0f*W05_RANDF();
        } else {
            angleX = -10.0f*W05_RANDF();
        }
        speed = 5.0f*(0.5f+W05_RANDF());
        vel.x = speed*(cos(M_PI*angleX/180.0)*sin(M_PI*angleY/180.0));
        vel.y = speed*sin(M_PI*angleX/180.0);
        vel.z = speed*(cos(M_PI*angleX/180.0)*cos(M_PI*angleY/180.0));
        PSMTXMultVec(mtx, &vel, &vel);
        color.r = 255;
        color.g = 255;
        color.b = 0;
        color.a = 255;
        fn_1_1DCE4(*pos, vel, 100.0f*(0.5f+(0.3f*W05_RANDF())), 60.0f*(0.5f+(0.25f*W05_RANDF())), 0.0f, 0.16333334f, color);
    }
}

void fn_1_1E3C0(int num)
{
    W05_WORK *boardWork = lbl_1_bss_8;
    int i;
    int no;
    HuVecF pos;
    HuVecF vel;
    GXColor color;
    for(i=0; i<num; i++) {
        pos.x = 300.0f+boardWork->unk2A0+((boardWork->unk2AC-600.0f)*W05_RANDF());
        pos.y = 20.0f+(boardWork->unk2A4+(boardWork->unk2B0*W05_RANDF()));
        pos.z = boardWork->unk2A8+(boardWork->unk2B4*W05_RANDF());
        vel.x = vel.y = vel.z = 0.0f;
        color.r = color.g = color.b = color.a = 255;
        no = fn_1_1DCE4(pos, vel, 100.0f*(0.2f+(0.05f*W05_RANDF())), 60.0f*(0.2f+(0.1f*W05_RANDF())), 0.0f, 0.0f, color);
        if(no >= 0) {
            fn_1_1EA60(no);
        }
    }
}

void fn_1_1E6D0(HuVecF *pos)
{
    int i;
    float angle;
    float speed;
    HuVecF vel;
    GXColor color;
    angle = 360.0f*W05_RANDF();
    for(i=0; i<16; i++) {
        speed = 5.0f*(0.5f+W05_RANDF());
        angle += (22.5f*i)+(10.0f*(-0.5f+W05_RANDF()));
        vel.x = speed*sin(M_PI*angle/180.0);
        vel.y = speed*cos(M_PI*angle/180.0);
        vel.z = 0.0f;
        color.r = 255;
        color.g = 255;
        color.b = 0;
        color.a = 255;
        fn_1_1DCE4(*pos, vel, 100.0f*(0.5f+(0.3f*W05_RANDF())), 60.0f*(0.5f+(0.25f*W05_RANDF())), 0.0f, 0.0f, color);
    }
}

void fn_1_1EA60(int no)
{
    OMOBJ *obj;
    W05_SPARKWORK *work;
    MBPARTICLE *particleP;
    HU3D_MODEL *modelP;
    MBPARTICLEDATA *dataP;
    if(lbl_1_bss_10 != NULL) {
        obj = lbl_1_bss_10;
        work = obj->data;
        modelP = &Hu3DData[work->modelId];
        particleP = modelP->hookData;
        dataP = &particleP->data[no];
        dataP->time = 1;
        dataP->scale = 0.00001f;
    }
}

void fn_1_1EAF4(void)
{
    OMOBJ *obj;
    W05_EXPLODEWORK *work;
    ANIMDATA *anim;
    void *mem;
    MBPARTICLE *particleP;
    HU3D_MODEL *modelP;
    int modelId;
    obj = lbl_1_bss_14 = omAddObjEx(mbObjMan, 32768, 0, 0, -1, fn_1_1EC00);
    obj->data = mem = HuMemDirectMallocNum(HEAP_HEAP, sizeof(W05_EXPLODEWORK), HU_MEMNUM_OVL);
    work = mem;
    memset(work, 0, sizeof(W05_EXPLODEWORK));
    work->anim = anim = HuSprAnimRead(HuDataReadNum(DATANUM(DATA_capsule, 46), HU_MEMNUM_OVL));
    work->modelId = modelId = mbParticleCreate(anim, 512);
    Hu3DModelLayerSet(work->modelId, 5);
    work->num = 0;
    modelP = &Hu3DData[work->modelId];
    particleP = modelP->hookData;
    particleP->blendMode = MB_PARTICLE_BLEND_NORMAL;
    mbParticleColorCreate(work->modelId);
}

void fn_1_1EC00(OMOBJ *obj)
{
    W05_EXPLODEWORK *work;
    MBPARTICLEDATA *dataP;
    MBPARTICLE *particleP;
    HU3D_MODEL *modelP;
    int i;
    work = obj->data;
    if(mbExitCheck() || lbl_1_bss_14 == NULL) {
        mbParticleKill(work->modelId);
        lbl_1_bss_14 = NULL;
        omDelObjEx(mbObjMan, obj);
        return;
    }
    if(work->num <= 0) {
        Hu3DModelDispOff(work->modelId);
        return;
    }
    Hu3DModelDispOn(work->modelId);
    modelP = &Hu3DData[work->modelId];
    particleP = modelP->hookData;
    dataP = particleP->data;
    for(i=0; i<particleP->num; i++, dataP++) {
        if(dataP->scale <= 0.0f) {
            continue;
        }
        dataP->pos.x += dataP->vel.x;
        dataP->pos.y += dataP->vel.y;
        dataP->pos.z += dataP->vel.z;
        dataP->rot.z += dataP->accel.z;
        if(dataP->rot.z >= 360.0f) {
            dataP->rot.z -= 360.0f;
        }
        dataP->speedDecay += dataP->colorIdx;
        dataP->color.a = dataP->scaleBase*(1.0f-(dataP->speedDecay/16.0f));
        if(dataP->speedDecay >= 16.0f) {
            dataP->dispF = FALSE;
            dataP->pauseF = FALSE;
            dataP->time = 0;
            dataP->scale = 0.0f;
            work->num--;
        }
    }
}

void fn_1_1EE24(void)
{
    lbl_1_bss_14 = NULL;
}

int fn_1_1EE38(void)
{
    W05_EXPLODEWORK *work;
    if(lbl_1_bss_14 == NULL) {
        return 0;
    }
    work = lbl_1_bss_14->data;
    return work->num;
}

int fn_1_1EE80(HuVecF pos, HuVecF vel, float scale, float rotSpeed, float fadeSpeed, GXColor color)
{
    MBPARTICLEDATA *dataP;
    MBPARTICLE *particleP;
    int i;
    OMOBJ *obj;
    W05_EXPLODEWORK *work;
    HU3D_MODEL *modelP;
    obj = lbl_1_bss_14;
    work = obj->data;
    modelP = &Hu3DData[work->modelId];
    particleP = modelP->hookData;
    dataP = particleP->data;
    for(i=0; i<particleP->num; i++, dataP++) {
        if(dataP->scale <= 0.0f) {
            break;
        }
    }
    if(i >= particleP->num) {
        return -1;
    }
    dataP->time = dataP->aliveF = 0;
    dataP->dispF = TRUE;
    dataP->pauseF = FALSE;
    dataP->pos.x = pos.x;
    dataP->pos.y = pos.y;
    dataP->pos.z = pos.z;
    dataP->vel.x = vel.x;
    dataP->vel.y = vel.y;
    dataP->vel.z = vel.z;
    dataP->accel.z = rotSpeed;
    dataP->scale = scale;
    dataP->color = color;
    dataP->color.r = dataP->color.g = dataP->color.b = 255;
    dataP->rot.z = 360.0f*W05_RANDF();
    dataP->time = 0;
    dataP->animTime = 0.0f;
    dataP->animSpeed = 0.0f;
    dataP->speedDecay = 0.0f;
    dataP->colorIdx = fadeSpeed;
    dataP->scaleBase = dataP->color.a;
    work->num++;
    return i;
}

void fn_1_1F090(HuVecF *pos, float radius, float height, int num)
{
    int i;
    float angle;
    float dist;
    float t;
    float c;
    HuVecF effPos;
    HuVecF vel;
    GXColor color;
    for(i=0; i<num; i++) {
        angle = 360.0f*W05_RANDF();
        t = W05_RANDF();
        dist = t*radius;
        effPos.x = pos->x+(dist*sin(M_PI*angle/180.0));
        effPos.y = 50.0+(pos->y+((height*W05_RANDF())*cos(M_PI*(90.0f*t)/180.0)));
        effPos.z = pos->z+(dist*cos(M_PI*angle/180.0));
        vel.x = vel.y = vel.z = 0.0f;
        c = 63.0f*W05_RANDF();
        color.r = 192.0f+c;
        color.g = 192.0f+c;
        color.b = 192.0f+c;
        color.a = 192.0f+(63.0f*W05_RANDF());
        fn_1_1EE80(effPos, vel, 100.0f*(3.0f+W05_RANDF()), 10.0f*(-0.5f+W05_RANDF()), 0.33f+(0.2f*W05_RANDF()), color);
    }
}

void fn_1_1F57C(HuVecF pos, HuVecF rot, int num)
{
    int i;
    int angle;
    int c;
    HuVecF basePos;
    HuVecF vel;
    GXColor color;
    Mtx mtx;
    mtxRot(mtx, rot.x, rot.y, rot.z);
    for(i=0; i<num; i++) {
        basePos.x = pos.x;
        basePos.y = pos.y;
        basePos.z = pos.z;
        angle = (360.0f/num)*i;
        vel.x = 0.075f*(100.0f*W05SinDeg(angle))*(0.9f+(0.1f*W05_RANDF()));
        vel.y = 0.0f;
        vel.z = 0.075f*(100.0f*W05CosDeg(angle))*(0.9f+(0.1f*W05_RANDF()));
        PSMTXMultVec(mtx, &vel, &vel);
        c = 63.0f*W05_RANDF();
        color.r = c+192;
        color.g = c+192;
        color.b = c+192;
        color.a = 192.0f+(63.0f*W05_RANDF());
        fn_1_1EE80(basePos, vel, 200.0f, 10.0f*(-0.5f+W05_RANDF()), 0.33f, color);
    }
}

void fn_1_1F9B0(HuVecF *pos, int num)
{
    int i;
    int angle;
    int c;
    HuVecF basePos;
    HuVecF vel;
    GXColor color;
    for(i=0; i<num; i++) {
        basePos.x = pos->x;
        basePos.y = pos->y;
        basePos.z = pos->z;
        angle = (360.0f/num)*i;
        vel.x = 0.05f*(100.0f*W05SinDeg(angle))*(0.9f+(0.1f*W05_RANDF()));
        vel.y = 5.0f*(0.9f+(0.1f*W05_RANDF()));
        vel.z = 0.05f*(100.0f*W05CosDeg(angle))*(0.9f+(0.1f*W05_RANDF()));
        c = 63.0f*W05_RANDF();
        color.r = c+192;
        color.g = c+192;
        color.b = c+192;
        color.a = 192.0f+(63.0f*W05_RANDF());
        fn_1_1EE80(basePos, vel, 100.0f, 10.0f*(-0.5f+W05_RANDF()), 0.33f, color);
    }
}
/* @@END@@ */
