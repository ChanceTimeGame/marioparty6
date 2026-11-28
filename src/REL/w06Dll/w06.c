/* @@HEAD@@ */
/* Retail calls these with other types than the board headers declare: hide the header
   prototypes while including, then redeclare (part 2: colours by value; parts 3/6: results
   used without extsh) */
#define mbPlayerMetalColorSet mbPlayerMetalColorSet_ptr
#define mbMasuFind_TypeStepGet mbMasuFind_TypeStepGet_s16
#define mbPlayerMotionGet mbPlayerMotionGet_s16
#define mbSNpcMasuGet mbSNpcMasuGet_u8
#define CharEffectHipDropCreate CharEffectHipDropCreate_proto
#define mbMasuFind_IdStepGet2 mbMasuFind_IdStepGet2_s16
#include "REL/w06Dll.h"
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
#include "game/board/branch.h"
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
#include "game/board/status.h"
#include "game/board/snpc.h"
#include "game/board/telop.h"
#include "game/board/window.h"
#include "game/board/wipe.h"
#undef mbPlayerMetalColorSet
#undef mbMasuFind_TypeStepGet
#undef mbPlayerMotionGet
#undef mbSNpcMasuGet
#undef CharEffectHipDropCreate
#undef mbMasuFind_IdStepGet2
void mbPlayerMetalColorSet(GXColor shadow, GXColor hilite);
int mbMasuFind_TypeStepGet(s16 id, s16 type);
int mbPlayerMotionGet(int playerNo);
int mbSNpcMasuGet(void); /* fn_1_1FCC: the result gets an extsh */
void CharEffectHipDropCreate(); /* fn_1_4CC0, fn_1_64D0: called unprototyped */
int mbMasuFind_IdStepGet2(s16 id, s16 targetId, BOOL hookF, BOOL dispF); /* fn_1_1FCC: no extsh */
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
W06_CHAIN lbl_1_bss_7C[20];
W06_OPENING lbl_1_bss_74;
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

OMOBJ *lbl_1_data_0[3] = { NULL, NULL, (OMOBJ *)-1 };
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
int lbl_1_data_9C[2][16] = {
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
int lbl_1_data_11C[2] = { DATANUM(DATA_w06, 42), -1 }; /* unreferenced */
int lbl_1_data_124[2] = { DATANUM(DATA_w06, 44), -1 };
int lbl_1_data_12C[2] = { DATANUM(DATA_w06n, 42), -1 }; /* unreferenced */
int lbl_1_data_134[2] = { DATANUM(DATA_w06n, 44), -1 };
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

void fn_1_F4(void)
{
    int objId;
    int i;
    MBOBJID mapObjId;
    int boardNo;

    boardNo = mbBoardNoGet();
    HuAudSndGrpSetSet(27);
    lbl_1_bss_4B0 = (W06_BOARDWORK *)&GwSystem.boardWork[4];
    if (mbSaveNewF) {
        for (i = 0; i < 6; i++) {
            lbl_1_bss_4B0->unk2[i] = 0;
        }
        lbl_1_bss_4B0->unk0 = 0;
        lbl_1_bss_4B0->unk1 = 0;
    }
    mbMasuInit(W06_DIR);
    lbl_1_bss_4B4 = mbObjCreate(W06_DATANUM(1), NULL, FALSE);
    mbObjPosSet(lbl_1_bss_4B4, 0.0f, 0.0f, 0.0f);
    mapObjId = lbl_1_bss_4B4;
    mbObjAttrSet(mapObjId, 0x40000001);
    mbObjCullRadiusSet(lbl_1_bss_4B4, -1.0f);
    mbObjMotionSpeedSet(lbl_1_bss_4B4, 1.0f);
    mbObjMotionTimeSet(lbl_1_bss_4B4, 0.0f);
    mbObjAttrSet(W06MapObjGet(), 0x40000001);
    mbCameraNearFarSet(100.0f, 30000.0f);
    mbev_ShopInit(W06_DATANUM(2));
    mbev_NextTimeSet(fn_1_B584);
    for (i = 0; i < 2; i++) {
        objId = mbObjCreate(W06_DIR | FILENUM(i + DATANUM(DATA_w06, 4)), NULL, FALSE);
        lbl_1_bss_404.unk30[i] = objId;
        mbObjMotionTimeSet(objId, 0.0f);
        mbObjMotionSpeedSet(objId, 1.0f);
        mbObjAttrSet(objId, 0x40000001);
    }
    if (GwSystem.curTime == 0) {
        lbl_1_bss_404.unk38 = objId = mbObjCreate(W06_DATANUM(43), lbl_1_data_124, TRUE);
    } else {
        lbl_1_bss_404.unk38 = objId = mbObjCreate(W06_DATANUM(43), lbl_1_data_134, TRUE);
    }
    mbObjHookSet(lbl_1_bss_404.unk30[0], "hook00", lbl_1_bss_404.unk38);
    mbObjMotionSet(lbl_1_bss_404.unk38, 1, 0x40000001);
    if (GwSystem.curTime == 0) {
        lbl_1_bss_404.unk3C = objId = mbObjCreate(W06_DATANUM(43), lbl_1_data_124, TRUE);
    } else {
        lbl_1_bss_404.unk3C = objId = mbObjCreate(W06_DATANUM(43), lbl_1_data_134, TRUE);
    }
    mbObjHookSet(lbl_1_bss_404.unk30[1], "hook01", lbl_1_bss_404.unk3C);
    mbObjMotionSet(lbl_1_bss_404.unk3C, 1, 0x40000001);
    fn_1_1CDC();
    fn_1_318C();
    fn_1_4A40();
    fn_1_63C4();
    fn_1_6FA4();
    fn_1_9474();
    for (i = 0; i < 4; i++) {
        objId = mbObjCreate(W06_DATANUM(40), NULL, TRUE);
        lbl_1_bss_404.unk84[i] = objId;
        mbObjPosSetV(objId, &lbl_1_data_54[i]);
        mbObjScaleSet(objId, 0.75f, 0.75f, 0.75f);
        mbObjMotionTimeSet(objId, 0.0f);
        mbObjMotionSpeedSet(objId, 1.0f);
        mbObjAttrSet(objId, 0x40000001);
    }
    fn_1_AA48();
    mbBranchMAttrSet(0x2000);
    mbBranchMAttrSet(0x10000);
    mbBranchMAttrSet(0x3F);
    mbScrollInit(W06_DATANUM(45));
    mbLightFuncSet(fn_1_1160, fn_1_1228);
    mbCapThrowColCreate(W06_DATANUM(46));
    HuDataDirClose(W06_DIR);
    HuDataDirClose(DATA_capsulechar4);
    mbev_MasuMoveStartSet(fn_1_1364);
    mbev_MasuMoveEndSet((MASUEVHOOK)fn_1_1398);
    mbev_MasuHatenaSet(fn_1_1280);
    mbev_MasuLinkTblHookSet((MASULINKTBLHOOK)fn_1_1444);
    lbl_1_bss_0 = omAddObjEx(mbObjMan, 0x8000, 0, 0, -1, fn_1_AD0);
    mbOpeningViewSet(&lbl_1_data_16C, &lbl_1_data_178, lbl_1_data_184);
    mbMapCameraSet(NULL, &lbl_1_data_194, lbl_1_data_1A0);
    mbPlayerTurnInitHookSet((MBTURNHOOK)fn_1_124C);
    mbPlayerTurnCloseHookSet(fn_1_127C);
    fn_1_C92C();
    {
        HU3D_MODELID modelId = Hu3DHookFuncCreate((HU3D_MODEL_HOOK)fn_1_D2E4);
    }
    mbMapHookSet((MBMAPHOOK)fn_1_E004);
    mbBranchComStarHookSet((MBBRANCHCOMHOOK)fn_1_E3EC);
    mbOpeningInstHookSet(fn_1_E104);
    mbOpeningStarInstHookSet(fn_1_E224);
}

void fn_1_99C(void)
{
    int i;

    if (lbl_1_bss_4B4 >= 0) {
        mbObjKill(lbl_1_bss_4B4);
        lbl_1_bss_4B4 = -1;
    }
    for (i = 0; i < 2; i++) {
        mbObjKill(lbl_1_bss_404.unk30[i]);
        lbl_1_bss_404.unk30[i] = -1;
    }
    mbObjKill(lbl_1_bss_404.unk38);
    lbl_1_bss_404.unk38 = -1;
    mbObjKill(lbl_1_bss_404.unk3C);
    lbl_1_bss_404.unk3C = -1;
    fn_1_30E4();
    fn_1_49AC();
    fn_1_6308();
    fn_1_6F38();
    fn_1_92C8();
    fn_1_A968();
    for (i = 0; i < 4; i++) {
        mbObjKill(lbl_1_bss_404.unk84[i]);
    }
    fn_1_B464();
}

void fn_1_AD0(OMOBJ *obj)
{
    int playerNo;
    HuVecF rot;

    if (mbExitCheck() || lbl_1_bss_0 == NULL) {
        omDelObjEx(mbObjMan, obj);
        lbl_1_bss_0 = NULL;
        return;
    }
    fn_1_CAF0();
    fn_1_9C38();
    fn_1_CBE8();
    if (lbl_1_bss_10) {
        playerNo = GwSystem.turnPlayerNo;
        mbPlayerRotGet(playerNo, &rot);
        if ((rot.y += 3.0f) >= 360.0f) {
            rot.y -= 360.0f;
        }
        mbPlayerRotSetV(playerNo, &rot);
    }
}

void fn_1_BD4(void)
{
    static GXColor color = { 0, 0, 144, 192 };
    static char *names[3] = { "start", "end", "add" };
    int w;
    int h;
    int dStk;
    int btn;
    int num;
    int x;
    int y;
    int i;

    dStk = (u16)mbPadDStkRepGetAll();
    btn = HuPadBtnRep[0];
    if (btn & 0x8) {
        lbl_1_bss_20 ^= 1;
    }
    if (lbl_1_bss_20) {
        num = 3;
        x = 16;
        y = 160;
        w = 160;
        h = 12.0f + 1.5f * (num * 8);
        printWin(x, y, w, h, &color);
        for (i = 0; i < 3; i++) {
            if (lbl_1_bss_1C == i) {
                fontcolor = 12;
            } else {
                fontcolor = 14;
            }
            switch (i) {
                case 0:
                    print8(x + 22, y + 6 + i * 12, 1.5f, "start->%3.1f", 0.01f * lbl_1_bss_2C);
                    break;
                case 1:
                    print8(x + 22, y + 6 + i * 12, 1.5f, "end->%3.1f", 0.01f * lbl_1_bss_28);
                    break;
                case 2:
                    print8(x + 22, y + 6 + i * 12, 1.5f, "add->%3.1f", 0.01f * lbl_1_bss_24);
                    break;
            }
        }
        fontcolor = 15;
        print8(x + 6, y + 6 + lbl_1_bss_1C * 12, 1.5f, ">");
        if (btn & 0x20) {
            switch (lbl_1_bss_1C) {
                case 0:
                    lbl_1_bss_2C += lbl_1_bss_24;
                    break;
                case 1:
                    lbl_1_bss_28 += lbl_1_bss_24;
                    break;
                case 2:
                    lbl_1_bss_24 += 10.0f;
                    break;
            }
        }
        if (btn & 0x40) {
            switch (lbl_1_bss_1C) {
                case 0:
                    lbl_1_bss_2C -= lbl_1_bss_24;
                    break;
                case 1:
                    lbl_1_bss_28 -= lbl_1_bss_24;
                    break;
                case 2:
                    lbl_1_bss_24 -= 10.0f;
                    break;
            }
        }
        if (lbl_1_bss_2C <= 0.0f) {
            lbl_1_bss_2C = 0.0f;
        }
        if (lbl_1_bss_28 <= 0.0f) {
            lbl_1_bss_28 = 0.0f;
        }
        if (lbl_1_bss_24 <= 0.0f) {
            lbl_1_bss_24 = 0.0f;
        }
        if (dStk & 0x8) {
            if (--lbl_1_bss_1C < 0) {
                lbl_1_bss_1C = num - 1;
            }
        }
        if (dStk & 0x4) {
            if (++lbl_1_bss_1C >= num) {
                lbl_1_bss_1C = 0;
            }
        }
        Hu3DFogClear();
        Hu3DFogSet(lbl_1_bss_2C, lbl_1_bss_28, 200, 200, 200);
    }
}

void fn_1_1160(void)
{
    Hu3DBGColorSet(255, 255, 255);
    Hu3DModelLightInfoSet(mbObjModelIDGet(lbl_1_bss_4B4), 1);
    mbSNpcCreate((SNPCSAVEWORK *)GwSystem.boardWork, 0x1000);
    lbl_1_bss_2C = 12000.0f;
    lbl_1_bss_28 = 100000.0f;
    lbl_1_bss_24 = 10.0f;
    Hu3DFogSet(lbl_1_bss_2C, lbl_1_bss_28, 200, 200, 200);
}

void fn_1_1228(void)
{
    mbSNpcKill();
}

void fn_1_1248(void)
{
}

void fn_1_124C(int playerNo)
{
    s16 masuId = mbMasuFind_MAttrIdGet(-1, 0x100);
    mbSNpcMotReset();
}

void fn_1_127C(int playerNo)
{
}

int fn_1_1280(int playerNo, s16 masuId)
{
    u32 attr = mbMasuMAttrGet(masuId);

    if (attr & 0x4000) {
        fn_1_2AB8(playerNo, masuId);
    }
    if (attr & 0x40) {
        fn_1_3380(playerNo, masuId);
    }
    if (attr & 0x100) {
        fn_1_7100(playerNo, masuId);
    }
    if (attr & 0x80) {
        fn_1_7100(playerNo, masuId);
    }
    if (attr & 0x400) {
        fn_1_64D0(playerNo, masuId);
    }
    if (attr & 0x200) {
        fn_1_4CC0(playerNo, masuId);
    }
    return 1;
}

int fn_1_135C(void)
{
    return 0;
}

int fn_1_1364(int playerNo, s16 masuId)
{
    mbSNpcPlayerWalkSet(playerNo, masuId);
    return 0;
}

int fn_1_1398(int playerNo, s16 masuId)
{
    MASU *masuP = mbMasuGet(masuId);
    u32 attr = mbMasuMAttrGet(masuId);

    if (attr & 0x800) {
        fn_1_1FCC(playerNo, masuId);
    }
    if (lbl_1_bss_14 >= 3 && mbMasuTypeGet(masuId) == 0) {
        fn_1_A204(playerNo, masuId);
    }
    mbSNpcStarExec(playerNo, masuId);
    return 0;
}

int fn_1_1444(void)
{
    return -1;
}

HSF_OBJECT *fn_1_144C(HU3D_MODEL *modelP, char *name)
{
    HSF_DATA *hsf = modelP->hsf;
    return fn_1_1494(modelP, name, hsf->root);
}

HSF_OBJECT *fn_1_1494(HU3D_MODEL *modelP, char *name, HSF_OBJECT *obj)
{
    int i;
    HSF_OBJECT *meshObj;
    HSF_OBJECT *replicaObj;
    HSF_OBJECT *ret;

    switch (obj->type) {
        case HSF_OBJ_NULL1:
        case HSF_OBJ_MESH:
        case HSF_OBJ_ROOT:
        case HSF_OBJ_JOINT:
        case HSF_OBJ_NULL2:
        case HSF_OBJ_NULL3:
        case HSF_OBJ_MAP:
        {
            meshObj = obj;
            if (!strcmp(name, meshObj->name)) {
                return meshObj;
            }
            for (i = 0; i < meshObj->mesh.childNum; i++) {
                ret = fn_1_1494(modelP, name, meshObj->mesh.child[i]);
                if (ret) {
                    return ret;
                }
            }
        }
            break;

        case HSF_OBJ_REPLICA:
        {
            replicaObj = obj;
            if (!strcmp(name, replicaObj->name)) {
                return replicaObj;
            }
            for (i = 0; i < replicaObj->mesh.childNum; i++) {
                ret = fn_1_1494(modelP, name, replicaObj->mesh.child[i]);
                if (ret) {
                    return ret;
                }
            }
        }
            break;
    }
    return NULL;
}

s32 lbl_1_data_1F8[6] = { 2, 0, 1, 0, 2, 1 };
s32 lbl_1_data_210[2][3] = { { 1, 4, 4 }, { 1, 2, 4 } };
s32 lbl_1_data_228[2][3] = {
    { DATANUM(DATA_w06n, 23), DATANUM(DATA_w06n, 25), DATANUM(DATA_w06n, 25) },
    { DATANUM(DATA_w06, 23), DATANUM(DATA_w06, 24), DATANUM(DATA_w06, 25) }
};

void fn_1_1CDC(void)
{
    int i;
    int k;
    int j;
    int objId;
    int timeNo;
    int base;

    timeNo = 0;
    if (GwSystem.curTime == 0) {
        timeNo++;
    }
    if (mbSaveNewF) {
        for (i = 0; i < 6; i++) {
            lbl_1_bss_4B0->unk2[i] = lbl_1_data_1F8[i];
        }
    }
    k = 0;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 3; j++) {
            lbl_1_bss_30[k] = mbObjCreate(lbl_1_data_228[timeNo][j], NULL, TRUE);
            lbl_1_bss_48[k] = lbl_1_data_210[timeNo][j];
            k++;
        }
    }
    k = 0;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 3; j++) {
            base = i * 3;
            lbl_1_bss_404.unk0[k].unk0 = lbl_1_bss_30[lbl_1_bss_4B0->unk2[k] + base];
            lbl_1_bss_404.unk0[k].unk4 = lbl_1_bss_48[lbl_1_bss_4B0->unk2[k] + base];
            k++;
        }
    }
    for (i = 0; i < 6; i++) {
        mbObjPosSetV(lbl_1_bss_404.unk0[i].unk0, &lbl_1_data_C[i]);
    }
    for (i = 0; i < 6; i++) {
        objId = mbObjCreate(W06_DATANUM(26), NULL, TRUE);
        lbl_1_bss_404.unk94[i] = objId;
        mbObjPosSetV(objId, &lbl_1_data_C[i]);
        mbObjDispSet(objId, FALSE);
        mbObjMotionTimeSet(objId, 0.0f);
        mbObjMotionSpeedSet(objId, 0.0f);
    }
}

void fn_1_1FCC(int playerNo, s16 masuId)
{
    char mes[16];
    s16 linkTbl[5];
    HuVecF pos;
    HuVecF masuPos;
    HuVecF vel;
    HuVecF ofs;
    HuVecF endPos;
    HuVec2f winPos;
    u32 attr;
    u32 mask;
    MASU *masuP;
    int i;
    u32 no;
    s16 linkMasuId;
    u32 linkAttr;
    s16 destMasuId;
    s16 exitMasuId;
    s16 npcMasuId;
    int npcStep;
    int step;
    int moveNum;
    int type;
    int choice;
    int cost;
    float t;
    float zoom;
    float zoomOut;

    masuP = mbMasuGet(masuId);
    attr = mbMasuMAttrGet(masuId);
    linkMasuId = mbMasuTypeFindLink(masuId, 0);
    linkAttr = mbMasuMAttrGet(linkMasuId);
    for (i = 0; i < 6; i++) {
        if (linkAttr & lbl_1_data_84[i]) {
            no = i;
        }
    }
    type = lbl_1_bss_404.unk0[no].unk4;
    if (type == 4) {
        return;
    }
    if (GwSystem.curTime == 0) {
        cost = 5;
    } else {
        cost = 10;
    }
    if (no == 0) {
        mbPlayerRotateStart(playerNo, -90, 15);
    } else if (no == 2) {
        mbPlayerRotateStart(playerNo, 90, 15);
    } else {
        mbPlayerRotateStart(playerNo, 180, 15);
    }
    while (!mbPlayerRotateCheck(playerNo)) {
        HuPrcVSleep();
    }
    mbPlayerMotionShiftSet(playerNo, 1, 0.0f, 8.0f, 0x40000001);
    sprintf(mes, "%d", cost);
    do {
        mbWinCreateChoice(2, 0x340000, -1, 0);
        mbWinTopInsertMesSet((u32)mes, 0);
        mbWinTopPosGet(&winPos);
        winPos.y -= 21.0f;
        mbWinTopPosSet(winPos.x, winPos.y);
        if (GwPlayer[playerNo].comF) {
            npcMasuId = mbSNpcMasuGet();
            npcStep = mbMasuFind_IdStepGet2(masuId, npcMasuId, TRUE, TRUE);
            step = mbMasuFind_IdStepGet2(npcMasuId, masuId, TRUE, TRUE);
            moveNum = GwPlayer[playerNo].moveNum;
            if (GwSystem.curTime == 0) {
                if (npcStep <= moveNum + 5 || step <= 5) {
                    mbComChoiceDownSet();
                } else {
                    mbComChoiceUpSet();
                }
            } else {
                if (npcStep <= moveNum || step <= 5) {
                    mbComChoiceUpSet();
                } else {
                    mbComChoiceDownSet();
                }
            }
        }
        mbWinTopWait();
        choice = mbWinTopChoiceGet();
        switch (choice) {
            case -1:
                mbMoveNumDispSet(playerNo, TRUE);
                return;
            case 1:
                mbMoveNumDispSet(playerNo, TRUE);
                return;
            case 2:
                mbMoveNumDispSet(playerNo, FALSE);
                mbev_Scroll(playerNo, TRUE);
                mbStatusDispSetAll(TRUE);
                mbMoveNumDispSet(playerNo, TRUE);
                break;
        }
    } while (choice == 2);
    mbMoveNumDispSet(playerNo, FALSE);
    for (i = 0; i < 6; i++) {
        if (i != no && type == lbl_1_bss_404.unk0[i].unk4) {
            mask = lbl_1_data_84[i];
            break;
        }
    }
    exitMasuId = mbMasuFind_MAttrIdGet(-1, mask);
    mbMasuLinkParentGet(exitMasuId, linkTbl);
    destMasuId = linkTbl[0];
    mbMasuPosGet(linkMasuId, &masuPos);
    mbPlayerEffectSet(playerNo, FALSE);
    mbPlayerWinLoseVoicePlay(playerNo, 12, 0x243);
    mbPlayerMotionShiftSet(playerNo, 4, 0.0f, 8.0f, 0);
    mbPlayerPosGet(playerNo, &pos);
    masuPos.z -= 50.0f;
    vel.x = (masuPos.x - pos.x) / 25.0f;
    vel.z = (masuPos.z - pos.z) / 25.0f;
    for (i = 0; i < 25.0f; i++) {
        t = i / 25.0f;
        if (i == 10) {
            mbAudFXPlay(0x414);
            omVibrate(playerNo, 20, 7, 3);
        }
        pos.x += vel.x;
        pos.z += vel.z;
        mbPlayerPosSet(playerNo, pos.x, pos.y + 100.0 * (3.0 * sin(M_PI * (180.0f * t) / 180.0)), pos.z);
        HuPrcVSleep();
    }
    mbPlayerPosGet(playerNo, &pos);
    vel.y = 40.0f;
    for (i = 0; i < 5.0f; i++) {
        pos.y -= vel.y;
        mbPlayerPosSetV(playerNo, &pos);
        HuPrcVSleep();
    }
    ofs.y = fabs(masuPos.y - pos.y);
    mbPlayerMotionShiftSet(playerNo, 1, 0.0f, 8.0f, 0x40000001);
    mbMasuPosGet(exitMasuId, &endPos);
    endPos.y -= ofs.y;
    endPos.z -= 50.0f;
    HuPrcSleep(20);
    zoom = mbCameraZoomGet();
    zoomOut = 1000.0f + zoom;
    mbCameraMovePos(NULL, NULL, NULL, zoomOut, -1.0f, 30);
    mbCameraMoveWait();
    mbCameraFocusPlayerSet(-1);
    mbPlayerPosSetV(playerNo, &endPos);
    mbCameraMovePos(&endPos, NULL, NULL, -1.0f, -1.0f, 90);
    mbCameraMoveWait();
    mbCameraFocusPlayerSet(playerNo);
    mbCameraMovePos(NULL, NULL, NULL, zoom, -1.0f, 30);
    mbCameraMoveWait();
    linkAttr = mbMasuMAttrGet(exitMasuId);
    for (i = 0; i < 6; i++) {
        if (linkAttr & lbl_1_data_84[i]) {
            no = i;
        }
    }
    if (no == 0) {
        mbPlayerRotateStart(playerNo, 90, 1);
    } else if (no == 2) {
        mbPlayerRotateStart(playerNo, -90, 1);
    } else {
        mbPlayerRotateStart(playerNo, 0, 1);
    }
    mbPlayerMotionSet(playerNo, 1, 0x40000001);
    HuPrcSleep(20);
    mbMasuPosGet(destMasuId, &masuPos);
    mbPlayerPosGet(playerNo, &pos);
    vel.y = (masuPos.y - pos.y) / 5.0f;
    mbPlayerMotionShiftSet(playerNo, 4, 0.0f, 1.0f, 0);
    for (i = 0; i < 5.0f; i++) {
        pos.y += vel.y;
        mbPlayerPosSetV(playerNo, &pos);
        HuPrcVSleep();
    }
    mbAudFXPlay(0x414);
    omVibrate(playerNo, 20, 7, 3);
    mbPlayerPosGet(playerNo, &pos);
    vel.x = (masuPos.x - pos.x) / 25.0f;
    vel.z = (masuPos.z - pos.z) / 25.0f;
    for (i = 0; i < 25.0f; i++) {
        t = i / 25.0f;
        pos.x += vel.x;
        pos.z += vel.z;
        mbPlayerPosSet(playerNo, pos.x, pos.y + 100.0 * (3.0 * sin(M_PI * (180.0f * t) / 180.0)), pos.z);
        HuPrcVSleep();
    }
    mbPlayerMotionShiftSet(playerNo, 5, 0.0f, 0.0f, 0);
    GwPlayer[playerNo].masuId = destMasuId;
    mbPlayerEffectSet(playerNo, TRUE);
    mbMoveNumDispSet(playerNo, TRUE);
}

HuVecF lbl_1_data_244[2] = {
    { -2760.0f, 2100.0f, 367.0f },
    { -3180.0f, -1014.0f, 2197.0f }
};
HuVecF lbl_1_data_25C = { -30.0f, 0.0f, 0.0f };
float lbl_1_data_268[2] = { 2400.0f, 6000.0f };
HuVecF lbl_1_data_270[2] = {
    { 2760.0f, 2100.0f, 367.0f },
    { 3180.0f, -1014.0f, 2197.0f }
};
s32 lbl_1_data_288[6] = { 0, 140, 300, 0, 140, 300 };
HuVecF lbl_1_data_2A0 = { 0.0f, 2069.3f, -3990.8f }; /* unreferenced */

void fn_1_2AB8(int playerNo, s16 masuId)
{
    int flags[6];
    int partId[3];
    HuVecF playerPos;
    HuVecF objPos;
    ANIMDATA *anim[3];
    int unk14;
    int unk10;
    int unkC;
    int unk8;
    int i;
    int side;
    int j;
    int time;
    int count;
    int seNo;
    MBOBJID objId;

    unk14 = 0;
    unk10 = 0;
    unkC = 0;
    unk8 = 0;
    HuDataDirRead(DATA_effect);
    for (i = 0; i < 3; i++) {
        anim[i] = HuSprAnimRead(HuDataReadNum(DATANUM(DATA_effect, 1), HU_MEMNUM_OVL));
    }
    mbPlayerRotateStart(playerNo, 0, 15);
    while (!mbPlayerRotateCheck(playerNo)) {
        HuPrcVSleep();
    }
    mbPlayerMotionShiftSet(playerNo, 1, 0.0f, 8.0f, 0x40000001);
    mbWinCreate(2, 0x340001, -1);
    mbWinTopWait();
    mbWipeSpecialFadeInCreate(1, 60);
    mbPlayerPosGet(playerNo, &playerPos);
    if (playerPos.z >= 0.0f) {
        fn_1_C5D0(1);
        side = 1;
    } else {
        fn_1_C5D0(0);
        side = 0;
    }
    for (i = 0; i < 6; i++) {
        mbObjDispSet(lbl_1_bss_404.unk0[i].unk0, FALSE);
        mbObjDispSet(lbl_1_bss_404.unk94[i], TRUE);
        mbObjMotionTimeSet(lbl_1_bss_404.unk94[i], 0.0f);
        mbObjMotionSpeedSet(lbl_1_bss_404.unk94[i], 1.0f);
        objId = lbl_1_bss_404.unk94[i];
        mbObjAttrSet(objId, 0x40000001);
        flags[i] = 0;
    }
    mbCameraFocusPlayerSet(-1);
    mbCameraMovePos(&lbl_1_data_244[side], &lbl_1_data_25C, NULL, lbl_1_data_268[side], -1.0f, 0);
    mbWipeSpecialFadeOutCreate(1, 60);
    HuPrcVSleep();
    seNo = mbAudFXPlay(0x5F5);
    mbCameraMovePos(&lbl_1_data_244[side], &lbl_1_data_25C, NULL, lbl_1_data_268[side], -1.0f, 60);
    mbCameraMoveWait();
    mbCameraMovePos(&lbl_1_data_270[side], NULL, NULL, -1.0f, -1.0f, 300);
    time = 0;
    count = 0;
    while (1) {
        for (i = 0; i < 6; i++) {
            if (time >= lbl_1_data_288[i] && flags[i] == 0) {
                if (playerPos.z >= 0.0f) {
                    if (i < 3) {
                        partId[i] = mbParticleCreate(anim[i], 256);
                        mbParticleHookSet(partId[i], fn_1_DACC);
                        Hu3DModelLayerSet(partId[i], 5);
                        mbObjPosGet(lbl_1_bss_404.unk94[i], &objPos);
                        objPos.y += 200.0f;
                        Hu3DModelPosSetV(partId[i], &objPos);
                    }
                } else if (i >= 3) {
                    partId[i - 3] = mbParticleCreate(anim[i - 3], 256);
                    mbParticleHookSet(partId[i - 3], fn_1_DACC);
                    Hu3DModelLayerSet(partId[i - 3], 5);
                    mbObjPosGet(lbl_1_bss_404.unk94[i], &objPos);
                    objPos.y += 200.0f;
                    Hu3DModelPosSetV(partId[i - 3], &objPos);
                }
                mbAudFXPlay(0x5F6);
                mbObjMotionSpeedSet(lbl_1_bss_404.unk94[i], 0.0f);
                mbObjDispSet(lbl_1_bss_404.unk0[i].unk0, TRUE);
                mbObjDispSet(lbl_1_bss_404.unk94[i], FALSE);
                flags[i] = 1;
                count++;
                for (j = 0; j < 4; j++) {
                    omVibrate(j, 20, 4, 4);
                }
            }
        }
        if (count >= 6) {
            break;
        }
        time++;
        HuPrcVSleep();
    }
    mbAudFXStop(seNo);
    mbCameraMoveWait();
    HuPrcSleep(60);
    mbWipeSpecialFadeInCreate(1, 60);
    mbCameraPlayerViewSetFast(playerNo, 1);
    mbWipeSpecialFadeOutCreate(1, 60);
    HuPrcVSleep();
    for (i = 0; i < 3; i++) {
        if (partId[i] != -1) {
            mbParticleKill(partId[i]);
        }
    }
    HuDataDirClose(DATA_effect);
}

void fn_1_30E4(void)
{
    int i;

    for (i = 0; i < 6; i++) {
        if (lbl_1_bss_30[i] != -1) {
            mbObjKill(lbl_1_bss_30[i]);
        }
        if (lbl_1_bss_404.unk94[i] != -1) {
            mbObjKill(lbl_1_bss_404.unk94[i]);
        }
    }
}

void fn_1_318C(void)
{
    int objId;

    lbl_1_bss_404.unk44 = objId = mbObjCreate(W06_DATANUM(27), NULL, FALSE);
    lbl_1_bss_404.unk48 = objId = mbObjCreate(W06_DATANUM(28), NULL, FALSE);
    mbObjMotionSpeedSet(objId, 0.0f);
    mbObjMotionTimeSet(objId, 0.0f);
    mbObjAttrSet(objId, 0x40000001);
    lbl_1_bss_404.unk4C = objId = mbObjCreate(W06_DATANUM(28), NULL, FALSE);
    mbObjMotionSpeedSet(objId, 0.0f);
    mbObjMotionTimeSet(objId, 0.0f);
    mbObjAttrSet(objId, 0x40000001);
    mbObjDispSet(objId, FALSE);
    lbl_1_bss_404.unk80 = objId = mbObjCreate(W06_DATANUM(36), NULL, FALSE);
    mbObjDispSet(objId, FALSE);
}

/* @@PART2@@ */
/* @@PART3@@ */
/* @@PART4@@ */
/* @@END@@ */
