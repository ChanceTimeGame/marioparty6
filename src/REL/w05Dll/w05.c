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

/* part 4 */
static inline void W05ThrowEffCreate(HuVecF pos, HuVecF rot)
{
    HuVecF *posP = &pos;
    HuVecF *rotP = &rot;
    fn_1_1F57C(posP, rotP, 16);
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
/* @@PART3@@ */
/* @@PART4@@ */
/* @@PART5@@ */
/* @@PART6@@ */
/* @@PART7@@ */
/* @@PART8@@ */
/* @@PART9@@ */
/* @@PART10@@ */
/* @@END@@ */
