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
#include "game/board/padall.h"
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
s8 lbl_1_data_2AC[] = { 12, 10, 22, 7, -1 };
HuVecF lbl_1_data_2B4 = { 11.8f, 2004.7f, -3524.3f };
HuVecF lbl_1_data_2C0 = { -5.0f, 0.0f, 0.0f };

void fn_1_3380(int playerNo, s16 masuId)
{
    HuVecF guidePos[2];
    HuVecF center;
    HuVecF rot;
    HuVecF playerPos;
    HuVecF objPos;
    HuVecF effPos;
    int timer;
    int i;
    int particle;
    int j;
    int winNo;
    GAMEMESID mesId;
    int state;
    int comTimer;
    int fade;
    int speaker;
    int messOfs;
    int cnt;
    s16 linkMasu;
    float speed1;
    float speed2;
    float target;
    float accel;
    float decel;
    float alpha;
    float t;
    float maxTime;
    float time1;
    float time2;
    float angle1;
    float zoom;
    int result;
    s16 guideMdl[2];
    float angle2;
    int endF;
    int doneF;
    int stopF;
    ANIMDATA *anim;
    int seNo;
    s16 masuPrev;

    comTimer = 0;
    target = 0.0f;
    speed1 = 0.0f;
    speed2 = 0.0f;
    decel = 0.0f;
    endF = 0;
    doneF = 0;
    stopF = 0;
    if (GwSystem.curTime == 0) {
        speaker = 6;
        messOfs = 0;
    } else {
        speaker = 7;
        messOfs = 1;
    }
    linkMasu = mbMasuTypeFindLink(masuId, 0);
    masuPrev = masuId;
    GwPlayer[playerNo].masuIdPrev = masuPrev;
    mbPlayerMasuMoveTo(playerNo, linkMasu, TRUE);
    GwPlayer[playerNo].masuId = linkMasu;
    mbPlayerPosGet(playerNo, &playerPos);
    mbPlayerRotateStart(playerNo, 180, 15);
    while (!mbPlayerRotateCheck(playerNo)) {
        HuPrcVSleep();
    }
    mbPlayerMotionShiftSet(playerNo, 1, 0.0f, 8.0f, 0x40000001);
    mbCameraCenterGet(&center);
    mbCameraRotGet(&rot);
    zoom = mbCameraZoomGet();
    mbCameraFocusPlayerSet(-1);
    mbCameraMovePos(&lbl_1_data_2B4, &lbl_1_data_2C0, NULL, 2000.0f, -1.0f, 30);
    mbCameraMoveWait();
    for (i = 0; i < 2; i++) {
        guidePos[i] = playerPos;
        guidePos[i].x = 200.0 * cos(M_PI * (180.0f * i) / 180.0);
        guidePos[i].x *= -1.0f;
        guidePos[i].y += 200.0f;
        guidePos[i].z += 300.0f;
    }
    if (GwSystem.curTime == 0) {
        for (i = 0; i < 2; i++) {
            lbl_1_data_0[i] = mbGuideCreate(i, &guidePos[i], NULL, lbl_1_data_2AC, 1.0f, 2);
            mbGuideMotionNextSet(lbl_1_data_0[i], 1);
            guideMdl[i] = mbGuideModelGet(lbl_1_data_0[i]);
        }
    } else {
        for (i = 1; i > -1; i--) {
            lbl_1_data_0[i] = mbGuideCreate(i, &guidePos[i], NULL, lbl_1_data_2AC, 1.0f, 2);
            mbGuideMotionNextSet(lbl_1_data_0[i], 1);
            guideMdl[i] = mbGuideModelGet(lbl_1_data_0[i]);
        }
    }
    HuPrcSleep(20);
    mbAudGuidePlay(0x3B5);
    mbGuideMotionShiftSet(lbl_1_data_0[mbGuideNoGet()], 12, TRUE);
    mbWinCreate(2, 0x340007 + messOfs, speaker);
    mbWinTopWait();
    mbAudGuidePlay(0x3B6);
    mbGuideMotionShiftSet(lbl_1_data_0[mbGuideNoGet()], 12, TRUE);
    mbWinCreate(2, 0x340009 + messOfs, speaker);
    mbWinTopWait();
    mbAudGuidePlay(0x3B5);
    mbGuideMotionShiftSet(lbl_1_data_0[mbGuideNoGet()], 12, TRUE);
    mbWinCreate(2, 0x34000B + messOfs, speaker);
    mbWinTopWait();
    mbPlayerRotateStart(playerNo, 0, 15);
    while (!mbPlayerRotateCheck(playerNo)) {
        HuPrcVSleep();
    }
    mbPlayerMotionShiftSet(playerNo, 1, 0.0f, 8.0f, 0x40000001);
    mbObjMotionSpeedSet(lbl_1_bss_404.unk48, 0.0f);
    mbObjMotionSpeedSet(lbl_1_bss_404.unk4C, 0.0f);
    target = 4.0f + mbRandMod(2);
    state = 1;
    accel = 0.15f;
    seNo = mbAudFXPlay(0x5F4);
    while (TRUE) {
        speed1 += accel;
        speed2 += accel;
        if (speed1 >= target && speed2 >= target) {
            speed1 = target;
            speed2 = target;
            state = 1;
            break;
        }
        mbObjMotionSpeedSet(lbl_1_bss_404.unk48, speed1);
        HuPrcVSleep();
    }
    anim = HuSprAnimRead(HuDataReadNum(DATANUM(DATA_effect, 3), HU_MEMNUM_OVL));
    mbPlayerPosGet(playerNo, &playerPos);
    objPos = playerPos;
    objPos.y += 240.00002f;
    mbObjDispSet(lbl_1_bss_404.unk80, TRUE);
    mbObjPosSetV(lbl_1_bss_404.unk80, &objPos);
    mbObjAlphaSet(lbl_1_bss_404.unk80, 0);
    particle = mbParticleCreate(anim, 64);
    mbParticleHookSet(particle, fn_1_D4C8);
    Hu3DModelLayerSet(particle, 5);
    effPos = objPos;
    effPos.y += 30.0;
    Hu3DModelPosSetV(particle, &effPos);
    for (i = 0; i < 35.0f; i++) {
        t = i / 35.0f;
        alpha = 1.5f * (255.0f * t);
        if (alpha >= 255.0f) {
            alpha = 255.0f;
        }
        mbObjAlphaSet(lbl_1_bss_404.unk80, (int)alpha);
        HuPrcVSleep();
    }
    HuPrcSleep(20);
    mbParticleKill(particle);
    particle = -1;
    winNo = mbWinCreateHelp(0x340013);
    mbWinPosSet(winNo, 240, 376);
    mbObjPosGet(lbl_1_bss_404.unk80, &objPos);
    comTimer = mbRandMod(60);
    timer = 600;
    mesId = GameMesCreate(GAMEMES_TYPE_TIMER, 10, -1, -1);
    HuSprGrpDrawNoSet(GameMesGet(mesId)->grpId[0], 32);
    if (GwPlayer[playerNo].comF) {
        comTimer = 30.0f + mbRandMod(90);
    }
    while (!endF || !doneF) {
        if (mesId == -1 && !stopF) {
            if (winNo != -1) {
                mbWinKill(winNo);
                winNo = -1;
            }
            decel = 0.01f * (mbRandMod(5) + 4);
            state = 2;
            stopF = TRUE;
            cnt = 0;
            fade = 0;
        }
        switch (state) {
            case 0:
                speed1 += accel;
                speed2 += accel;
                if (speed1 >= target && speed2 >= target) {
                    speed1 = target;
                    speed2 = target;
                    state = 1;
                    winNo = mbWinCreateHelp(0x340013);
                    mbWinPosSet(winNo, 240, 376);
                    if (GwPlayer[playerNo].comF) {
                        comTimer = mbRandMod(60);
                    }
                }
                break;
            case 1:
                if (GwPlayer[playerNo].comF) {
                    if (--comTimer <= 0.0f) {
                        HuPadBtnDown[GwPlayer[playerNo].padNo] |= PAD_BUTTON_A;
                    }
                }
                if (HuPadBtnDown[GwPlayer[playerNo].padNo] & PAD_BUTTON_A) {
                    mbPlayerMotionShiftSet(playerNo, 11, 10.0f, 5.0f, 0);
                    cnt = 0;
                    fade = 0;
                    decel = 0.02f * (mbRandMod(5) + 2);
                    state = 2;
                    if (winNo != -1) {
                        mbWinKill(winNo);
                        winNo = -1;
                    }
                }
                break;
            case 2:
                speed1 -= decel;
                speed2 -= decel;
                if (speed1 <= 0.0f && speed2 <= 0.0f) {
                    speed1 = 0.0f;
                    speed2 = 0.0f;
                    state = 3;
                }
                break;
            case 3:
                mbAudFXStop(seNo);
                mbAudFXPlay(0x5FD);
                endF = TRUE;
                break;
        }
        mbObjMotionSpeedSet(lbl_1_bss_404.unk48, speed1);
        if (state >= 2) {
            if (cnt++ > 14.0f) {
                if (particle == -1) {
                    omVibrate(playerNo, 20, 7, 3);
                    mbAudFXPlay(0x424);
                    anim = HuSprAnimRead(HuDataReadNum(DATANUM(DATA_effect, 3), HU_MEMNUM_OVL));
                    particle = mbParticleCreate(anim, 32);
                    mbParticleHookSet(particle, fn_1_D4C8);
                    Hu3DModelLayerSet(particle, 5);
                    effPos = objPos;
                    effPos.y += 30.0;
                    Hu3DModelPosSetV(particle, &effPos);
                }
                if (fade >= 20.0f) {
                    doneF = TRUE;
                } else {
                    fade++;
                    t = fade / 20.0f;
                    alpha = 255.0f - 255.0f * t;
                    mbObjAlphaSet(lbl_1_bss_404.unk80, alpha);
                    if (!stopF) {
                        mbObjPosSet(lbl_1_bss_404.unk80, objPos.x, objPos.y + 10.0 * sin(M_PI * (180.0f * t) / 180.0), objPos.z);
                    }
                }
            }
        }
        if (timer >= 0) {
            if (--timer >= 0) {
                GameMesTimerValueSet(mesId, (timer + 59) / 60);
            } else if (mesId >= 0) {
                GameMesTimerEnd(mesId);
                mesId = -1;
            }
        }
        HuPrcVSleep();
    }
    mbObjMotionSpeedSet(lbl_1_bss_404.unk48, 0.0f);
    if (mesId >= 0) {
        GameMesTimerEnd(mesId);
        mesId = -1;
    }
    mbParticleKill(particle);
    mbObjDispSet(lbl_1_bss_404.unk80, FALSE);
    maxTime = mbObjMotionMaxTimeGet(lbl_1_bss_404.unk48);
    time1 = mbObjMotionTimeGet(lbl_1_bss_404.unk48);
    angle1 = (360.0f / maxTime) * time1;
    maxTime = mbObjMotionMaxTimeGet(lbl_1_bss_404.unk4C);
    time2 = mbObjMotionTimeGet(lbl_1_bss_404.unk4C);
    angle2 = (360.0f / maxTime) * time2;
    if (angle1 < 180.0f) {
        result = 1;
    } else {
        result = 0;
    }
    switch (result) {
        case 0:
            mbAudFXPlay(0x3B5);
            mbGuideMotionShiftSet(lbl_1_data_0[0], 12, TRUE);
            mbWinCreate(2, 0x34000D, 6);
            mbWinTopWait();
            for (i = 0; i < 2; i++) {
                mbAudFXPlay(i + 0x5FF);
                mbObjMotionShiftSet(guideMdl[i], 10, 0.0f, 8.0f, 0);
            }
            if (GwSystem.curTime == 0) {
                HuPrcSleep(120);
                for (i = 0; i < 2; i++) {
                    mbGuideMotionNextSet(lbl_1_data_0[i], 1);
                }
                mbAudFXPlay(0x3B6);
                mbGuideMotionShiftSet(lbl_1_data_0[0], 12, TRUE);
                mbWinCreate(2, 0x34000E, 6);
                mbWinTopWait();
            } else {
                HuPrcSleep(60);
                for (j = 0; j < 4; j++) {
                    omVibrate(j, 20, 7, 3);
                }
                mbAudFXPlay(0x602);
                WipeCreate(2, 130, 60);
                WipeColorSet(255, 255, 255);
                HuPrcSleep(90);
                GwPlayer[playerNo].masuId = masuId;
                for (i = 0; i < 2; i++) {
                    mbGuideKill(lbl_1_data_0[i]);
                }
                mbChangeTime();
                fn_1_C1CC();
            }
            break;
        case 1:
            mbAudFXPlay(0x3AD);
            mbGuideMotionShiftSet(lbl_1_data_0[1], 12, TRUE);
            mbWinCreate(2, 0x34000F, 7);
            mbWinTopWait();
            for (i = 0; i < 2; i++) {
                mbAudFXPlay(i + 0x5FF);
                mbObjMotionShiftSet(guideMdl[i], 10, 0.0f, 8.0f, 0);
            }
            if (GwSystem.curTime != 0) {
                HuPrcSleep(120);
                for (i = 0; i < 2; i++) {
                    mbGuideMotionNextSet(lbl_1_data_0[i], 1);
                }
                mbAudFXPlay(0x3AE);
                mbGuideMotionShiftSet(lbl_1_data_0[1], 12, TRUE);
                mbWinCreate(2, 0x340010, 7);
                mbWinTopWait();
            } else {
                HuPrcSleep(60);
                for (j = 0; j < 4; j++) {
                    omVibrate(j, 20, 7, 3);
                }
                mbAudFXPlay(0x602);
                WipeCreate(2, 131, 60);
                WipeColorSet(0, 0, 0);
                HuPrcSleep(90);
                GwPlayer[playerNo].masuId = masuId;
                for (i = 0; i < 2; i++) {
                    mbGuideKill(lbl_1_data_0[i]);
                }
                mbChangeTime();
                fn_1_C1CC();
            }
            break;
    }
    mbAudGuidePlay(0x3B6);
    mbGuideMotionShiftSet(lbl_1_data_0[mbGuideNoGet()], 7, TRUE);
    mbWinCreate(2, 0x340011 + messOfs, speaker);
    mbWinTopWait();
    if (GwSystem.curTime == 0) {
        for (i = 1; i > -1; i--) {
            mbGuideEnd(lbl_1_data_0[i], TRUE);
        }
    } else {
        for (i = 0; i < 2; i++) {
            mbGuideEnd(lbl_1_data_0[i], TRUE);
        }
    }
    mbCameraMovePos(&center, &rot, NULL, zoom, -1.0f, 30);
    mbCameraMoveWait();
    mbCameraFocusPlayerSet(playerNo);
    masuPrev = linkMasu;
    GwPlayer[playerNo].masuIdPrev = masuPrev;
    mbPlayerMasuMoveTo(playerNo, masuId, TRUE);
    GwPlayer[playerNo].masuId = masuId;
    mbPlayerMotionShiftSet(playerNo, 1, 0.0f, 8.0f, 0x40000001);
    mbPlayerRotateStart(playerNo, 0, 15);
    while (!mbPlayerRotateCheck(playerNo)) {
        HuPrcVSleep();
    }
    mbPlayerMotionShiftSet(playerNo, 1, 0.0f, 8.0f, 0x40000001);
    mbObjMotionTimeSet(lbl_1_bss_404.unk48, 0.0f);
}

void fn_1_49AC(void)
{
    if (lbl_1_bss_404.unk44 != -1) {
        mbObjKill(lbl_1_bss_404.unk44);
    }
    if (lbl_1_bss_404.unk48 != -1) {
        mbObjKill(lbl_1_bss_404.unk48);
    }
    if (lbl_1_bss_404.unk4C != -1) {
        mbObjKill(lbl_1_bss_404.unk4C);
    }
}

void fn_1_4A40(void)
{
    int objId;

    objId = mbObjCreate(W06_DATANUM(29), NULL, FALSE);
    lbl_1_bss_404.unk50 = objId;
    mbObjMotionSpeedSet(objId, 0.0f);
    mbObjMotionTimeSet(objId, 0.0f);
    mbObjMotionStartEndSet(objId, 0, 240);
    objId = mbObjCreate(W06_DATANUM(33), NULL, FALSE);
    lbl_1_bss_404.unk54 = objId;
    mbObjDispSet(objId, FALSE);
    mbObjMotionTimeSet(objId, 0.0f);
    mbObjMotionSpeedSet(objId, 0.0f);
    mbObjAttrSet(objId, 0x40000001);
    objId = mbObjCreate(W06_DATANUM(35), NULL, FALSE);
    lbl_1_bss_404.unk58 = objId;
    mbObjDispSet(objId, FALSE);
    mbObjMotionTimeSet(objId, 0.0f);
    mbObjMotionSpeedSet(objId, 0.0f);
    mbObjAttrSet(objId, 0x40000001);
    mbObjHookSet(lbl_1_bss_404.unk54, "itemhook_c", objId);
    objId = mbObjCreate(W06_DATANUM(34), NULL, FALSE);
    lbl_1_bss_404.unk5C = objId;
    mbObjDispSet(objId, FALSE);
    mbObjMotionTimeSet(objId, 0.0f);
    mbObjMotionSpeedSet(objId, 0.0f);
}

float lbl_1_data_2D8[4] = { 75.0f, 80.0f, 85.0f, 90.0f };
s32 lbl_1_data_2E8[4] = { 2, 3, 22, 23 }; /* unreferenced */

void fn_1_4CC0(int playerNo, s16 masuId)
{
    HuVecF capPos[5];
    HuVecF capVel[5];
    int motId[5];
    int capColObj[5];
    int alpha[5];
    HuVecF masuPos;
    HuVecF playerPos;
    HuVecF objPos;
    HuVecF vel;
    HuVecF groundPos;
    HuVecF endPos;
    int i;
    int capNo;
    GAMEMESID mesId;
    int slot;
    int winNo;
    int delRes;
    int capNum;
    int hitF;
    int timer;
    int curMasu;
    int capObj;
    int nextMasu;
    int prevMasu;
    int rank;
    int capList[1];
    float t;
    float scale;
    float angle;
    float angle2;
    float dy;
    float gravity;
    float zoom;
    float zoomNear;

    capObj = -1;
    mbPlayerRotateStart(playerNo, 0, 15);
    while (!mbPlayerRotateCheck(playerNo)) {
        HuPrcVSleep();
    }
    mbWinCreate(2, 0x340002, -1);
    mbWinTopWait();
    mbWinCreate(2, 0x340003, -1);
    mbWinTopWait();
    mbWinCreateChoice(2, 0x340004, -1, 0);
    if (GwPlayer[playerNo].comF) {
        mbComChoiceUpSet();
    }
    mbWinTopWait();
    if (mbWinTopChoiceGet() == 1 || mbWinTopChoiceGet() == -1) {
        return;
    }
    for (i = 0; i < 5; i++) {
        capColObj[i] = -1;
        alpha[i] = 255;
    }
    capNum = mbPlayerCapsuleNumGet(playerNo);
    for (i = 0; i < capNum; i++) {
        capColObj[i] = mbCapObjColorCreate(mbPlayerCapsuleGet(playerNo, i), TRUE);
    }
    rank = GwPlayer[playerNo].rank;
    if (mbRandMod(100) < lbl_1_data_2D8[rank]) {
        hitF = FALSE;
    } else {
        hitF = TRUE;
    }
    if (hitF) {
        lbl_1_bss_64 = lbl_1_bss_404.unk54;
        mbObjDispSet(lbl_1_bss_404.unk54, TRUE);
    } else {
        mbCapRandomListGet(capList, 1);
        capNo = capList[0];
        capObj = mbCapObjCreate(capNo, 0);
        lbl_1_bss_64 = capObj;
    }
    lbl_1_bss_8 = 1;
    curMasu = masuId;
    while (TRUE) {
        if (mbMasuLinkNumGet(curMasu) == 0) {
            break;
        }
        nextMasu = mbMasuTypeFindLink(curMasu, 0);
        prevMasu = curMasu;
        GwPlayer[playerNo].masuIdPrev = (s16)prevMasu;
        mbPlayerMasuMoveTo(playerNo, nextMasu, TRUE);
        curMasu = nextMasu;
    }
    mbMasuPosGet(nextMasu, &masuPos);
    masuPos.y -= 250.0;
    motId[0] = mbPlayerMotionCreate(playerNo, DATANUM(DATA_mariomot, 8));
    motId[1] = mbPlayerMotionCreate(playerNo, DATANUM(DATA_mariomot, 9));
    motId[2] = mbPlayerMotionCreate(playerNo, DATANUM(DATA_mariomot, 25));
    motId[3] = mbPlayerMotionCreate(playerNo, DATANUM(DATA_mariomot, 70));
    motId[4] = mbPlayerMotionCreate(playerNo, DATANUM(DATA_mariomot, 71));
    mbPlayerRotateStart(playerNo, -135, 15);
    while (!mbPlayerRotateCheck(playerNo)) {
        HuPrcVSleep();
    }
    timer = 600;
    mesId = GameMesCreate(GAMEMES_TYPE_TIMER, 10, -1, -1);
    HuSprGrpDrawNoSet(GameMesGet(mesId)->grpId[0], 32);
    winNo = mbWinCreateHelp(0x340005);
    mbWinPosSet(winNo, 148, 376);
    while (TRUE) {
        if (mesId == -1) {
            if (winNo != -1) {
                mbWinKill(winNo);
                winNo = -1;
            }
            HuPadBtnDown[GwPlayer[playerNo].padNo] |= PAD_BUTTON_A;
        }
        if (GwPlayer[playerNo].comF) {
            HuPadBtnDown[GwPlayer[playerNo].padNo] |= PAD_BUTTON_A;
        }
        if (HuPadBtnDown[GwPlayer[playerNo].padNo] & PAD_BUTTON_A) {
            break;
        }
        if (timer >= 0) {
            if (--timer >= 0) {
                GameMesTimerValueSet(mesId, (timer + 59) / 60);
            } else if (mesId >= 0) {
                GameMesTimerEnd(mesId);
                mesId = -1;
            }
        }
        HuPrcVSleep();
    }
    if (winNo != -1) {
        mbWinKill(winNo);
        winNo = -1;
    }
    if (mesId >= 0) {
        GameMesTimerEnd(mesId);
        mesId = -1;
    }
    mbPlayerMotionShiftSet(playerNo, 4, 0.0f, 8.0f, 0);
    dy = 33.333332f;
    mbPlayerPosGet(playerNo, &playerPos);
    for (i = 0; i < 6U; i++) {
        playerPos.y += dy;
        mbPlayerPosSetV(playerNo, &playerPos);
        HuPrcVSleep();
    }
    mbPlayerMotionShiftSet(playerNo, motId[0], 0.0f, 8.0f, 0);
    while (!mbPlayerMotionEndCheck(playerNo)) {
        HuPrcVSleep();
    }
    mbPlayerMotionShiftSet(playerNo, motId[1], 0.0f, 8.0f, 0);
    mbPlayerPosGet(playerNo, &playerPos);
    dy = (playerPos.y - masuPos.y) / 9.0f;
    mbObjMotionSpeedSet(lbl_1_bss_404.unk50, 1.5f);
    mbAudFXPlay(0x5FA);
    omVibrate(playerNo, 20, 7, 3);
    for (i = 0; i < 9U; i++) {
        playerPos.y -= dy;
        mbPlayerPosSetV(playerNo, &playerPos);
        HuPrcVSleep();
    }
    CharEffectHipDropCreate(playerNo, &playerPos);
    HuPrcSleep(10);
    lbl_1_bss_8 = 0;
    mbPlayerMotionShiftSet(playerNo, 1, 0.0f, 16.0f, 0);
    HuPrcSleep(30);
    mbPlayerMasuMoveTo(playerNo, prevMasu, TRUE);
    mbPlayerRotateStart(playerNo, 0, 15);
    HuPrcSleep(10);
    if (hitF) {
        mbPlayerMotionShiftSet(playerNo, motId[2], 0.0f, 8.0f, 0);
    }
    HuPrcSleep(20);
    mbPlayerPosGet(playerNo, &playerPos);
    if (hitF) {
        mbPlayerMotionShiftSet(playerNo, motId[3], 0.0f, 8.0f, 0);
        mbObjDispSet(lbl_1_bss_404.unk54, TRUE);
        mbObjMotionTimeSet(lbl_1_bss_404.unk54, 0.0f);
        mbObjMotionSpeedSet(lbl_1_bss_404.unk54, 1.0f);
        mbObjDispSet(lbl_1_bss_404.unk58, TRUE);
        mbObjMotionTimeSet(lbl_1_bss_404.unk58, 0.0f);
        mbObjMotionSpeedSet(lbl_1_bss_404.unk58, 1.0f);
    }
    if (hitF) {
        for (i = 0; i < 40; i++) {
            t = i / 40.0f;
            objPos.x = playerPos.x;
            objPos.y = (100.0f + playerPos.y) + 1000.0 * cos(M_PI * (90.0f * t) / 180.0);
            objPos.z = 50.0f + playerPos.z;
            mbObjPosSetV(lbl_1_bss_64, &objPos);
            HuPrcVSleep();
        }
        mbAudFXPlay(0x3A1);
        mbObjPosSet(lbl_1_bss_64, 0.0f, 0.0f, 0.0f);
        mbObjHookSet(mbPlayerObjIDGet(playerNo), CharModelItemHookGet(GwPlayer[playerNo].charNo, 2, 0), lbl_1_bss_64);
        mbPlayerMotionShiftSet(playerNo, motId[4], 0.0f, 8.0f, 0);
        zoom = mbCameraZoomGet();
        zoomNear = zoom - 800.0f;
        mbCameraMovePos(NULL, NULL, NULL, zoomNear, -1.0f, 90);
        while (!mbPlayerMotionEndCheck(playerNo)) {
            HuPrcVSleep();
        }
        mbCameraShakeSet(50, 100.0f);
        omVibrate(playerNo, 20, 7, 3);
        mbAudFXPlay(0x430);
        mbObjHookReset(mbPlayerObjIDGet(playerNo));
        mbObjHookReset(lbl_1_bss_64);
        mbObjDispSet(lbl_1_bss_64, FALSE);
        mbObjDispSet(lbl_1_bss_404.unk58, FALSE);
        mbObjDispSet(lbl_1_bss_404.unk5C, TRUE);
        mbObjPosSetV(lbl_1_bss_404.unk5C, &objPos);
        mbObjScaleSet(lbl_1_bss_404.unk5C, 1.2f, 1.2f, 1.2f);
        mbObjMotionTimeSet(lbl_1_bss_404.unk5C, 5.0f);
        mbObjMotionSpeedSet(lbl_1_bss_404.unk5C, 1.0f);
        mbPlayerPosGet(playerNo, &playerPos);
        mbPlayerPosGet(playerNo, &groundPos);
        gravity = 7.84f;
        vel.z = vel.x = 0.0f;
        vel.y = 72.00001f;
        mbPlayerMotionSet(playerNo, 9, 0);
        for (i = 0; i < capNum; i++) {
            mbPlayerCapsuleRemove(playerNo, 0);
        }
        angle = 360.0f * (0.000015258789f * (frand() & 0xFFFF));
        for (i = 0; i < capNum; i++) {
            angle += 360.0f / capNum + 10.0f * (0.000015258789f * (frand() & 0xFFFF));
            capPos[i] = playerPos;
            capPos[i].y += 100.0f;
            angle2 = 70.0f + 15.0f * (0.000015258789f * (frand() & 0xFFFF));
            t = 1.2f * (65.0f * (0.8f + 0.3f * (0.000015258789f * (frand() & 0xFFFF))));
            capVel[i].x = t * (sin(M_PI * angle / 180.0) * cos(M_PI * angle2 / 180.0));
            capVel[i].z = t * (cos(M_PI * angle / 180.0) * cos(M_PI * angle2 / 180.0));
            capVel[i].y = t * sin(M_PI * angle2 / 180.0);
        }
        while (TRUE) {
            PSVECAdd(&playerPos, &vel, &playerPos);
            vel.y -= gravity;
            for (i = 0; i < capNum; i++) {
                PSVECAdd(&capPos[i], &capVel[i], &capPos[i]);
                capVel[i].y -= gravity;
                alpha[i] -= 15;
                if (alpha[i] <= 0) {
                    alpha[i] = 0;
                }
                mbCapObjColorAlphaSet(capColObj[i], alpha[i]);
                mbCapObjColorPosSetV(capColObj[i], &capPos[i]);
            }
            if (playerPos.y <= groundPos.y) {
                playerPos.y = groundPos.y;
                if (mbPlayerMotionGet(playerNo) != 0x40000001) {
                    mbPlayerMotionShiftSet(playerNo, 6, 0.0f, 8.0f, 0x40000001);
                }
                break;
            }
            mbPlayerPosSetV(playerNo, &playerPos);
            HuPrcVSleep();
        }
        mbCameraShakeReset();
        mbWinCreate(2, 0x340006, -1);
        mbWinTopWait();
    } else {
        scale = 1.0f;
        for (i = 0; i < 40; i++) {
            t = i / 40.0f;
            objPos.x = playerPos.x;
            objPos.y = (100.0f + playerPos.y) + 1000.0 * cos(M_PI * (90.0f * t) / 180.0);
            objPos.z = 50.0f + playerPos.z;
            if (i >= 35) {
                scale -= 0.1f;
            }
            mbObjPosSetV(lbl_1_bss_64, &objPos);
            mbObjScaleSet(lbl_1_bss_64, scale, scale, scale);
            HuPrcVSleep();
        }
        mbObjDispSet(lbl_1_bss_64, FALSE);
        delRes = -1;
        slot = -1;
        if (mbPlayerCapsuleMaxGet() <= mbPlayerCapsuleNumGet(playerNo)) {
            mbWinCreate(2, 0x3A0000, -1);
            mbWinTopInsertMesSet(mbCapUseMesGet(capNo), 0);
            mbWinTopWait();
            mbWinCreate(2, 0x3A0001, -1);
            mbWinTopInsertMesSet(mbCapUseMesGet(capNo), 0);
            mbWinTopWait();
            do {
                delRes = mbCapDelete(capNo, TRUE);
                switch (delRes) {
                    default:
                        if (delRes != capNo) {
                            for (i = 0; i < mbPlayerCapsuleMaxGet(); i++) {
                                if (delRes == mbPlayerCapsuleGet(playerNo, i)) {
                                    slot = i;
                                }
                            }
                            if (slot != -1) {
                                mbPlayerCapsuleRemove(playerNo, slot);
                            }
                        } else {
                            delRes = -1;
                            slot = -2;
                        }
                        break;
                    case -3:
                        mbev_ScrollCapsule(playerNo);
                        slot = -1;
                        break;
                    case -7:
                        slot = -2;
                        break;
                }
            } while (slot == -1);
            if (slot >= 0) {
                mbPlayerCapsuleAdd(playerNo, capNo);
                mbPlayerWinLoseVoicePlay(playerNo, 12, 0x243);
                mbPlayerMotionShiftSet(playerNo, 12, 0.0f, 8.0f, 0);
                mbWinCreate(2, 0x3A0003, -1);
                mbWinTopInsertMesSet(mbCapUseMesGet(delRes), 0);
                mbWinTopInsertMesSet(mbCapUseMesGet(capNo), 1);
                mbWinTopWait();
            } else {
                mbWinCreate(2, 0x3A0004, -1);
                mbWinTopInsertMesSet(mbCapUseMesGet(capNo), 0);
                mbWinTopWait();
            }
        } else {
            mbPlayerCapsuleAdd(playerNo, capNo);
            mbPlayerWinLoseVoicePlay(playerNo, 12, 0x243);
            mbPlayerMotionShiftSet(playerNo, 12, 0.0f, 8.0f, 0);
            mbWinCreate(2, 0x3A0000, -1);
            mbWinTopInsertMesSet(mbCapUseMesGet(capNo), 0);
            mbWinTopWait();
        }
    }
    mbPlayerMotionShiftSet(playerNo, 1, 0.0f, 16.0f, 0x40000001);
    HuPrcSleep(30);
    mbMasuPosGet(masuId, &endPos);
    mbWipeSpecialFadeInCreate(1, 60);
    mbPlayerPosSetV(playerNo, &endPos);
    GwPlayer[playerNo].masuId = masuId;
    mbev_PlayerColMasu(playerNo, masuId, TRUE);
    mbObjMotionTimeSet(lbl_1_bss_404.unk50, 0.0f);
    mbObjMotionSpeedSet(lbl_1_bss_404.unk50, 0.0f);
    mbCameraPlayerViewSetFast(playerNo, 1);
    mbWipeSpecialFadeOutCreate(1, 60);
    HuPrcVSleep();
    for (i = 0; i < 5; i++) {
        if (motId[i] != -1) {
            mbPlayerMotionKill(playerNo, motId[i]);
        }
    }
    for (i = 0; i < capNum; i++) {
        mbCapObjColorKill(capColObj[i]);
    }
    if (capObj != -1) {
        mbCapObjKill(capObj);
    }
    lbl_1_bss_64 = -1;
}

void fn_1_6308(void)
{
    if (lbl_1_bss_404.unk50 != -1) {
        mbObjKill(lbl_1_bss_404.unk50);
    }
    if (lbl_1_bss_404.unk54 != -1) {
        mbObjKill(lbl_1_bss_404.unk54);
    }
    if (lbl_1_bss_404.unk58 != -1) {
        mbObjKill(lbl_1_bss_404.unk58);
    }
    if (lbl_1_bss_404.unk5C != -1) {
        mbObjKill(lbl_1_bss_404.unk5C);
    }
}

void fn_1_63C4(void)
{
    int objId;

    objId = mbObjCreate(W06_DATANUM(30), NULL, FALSE);
    lbl_1_bss_404.unk60 = objId;
    mbObjDispSet(objId, FALSE);
    mbObjMotionTimeSet(objId, 0.0f);
    mbObjMotionSpeedSet(objId, 0.0f);
    objId = mbObjCreate(W06_DATANUM(31), NULL, FALSE);
    lbl_1_bss_404.unk64 = objId;
    mbObjDispSet(objId, FALSE);
}

s32 lbl_1_data_2F8[3] = { DATANUM(DATA_mario, 28), DATANUM(DATA_mariomot, 23), DATANUM(DATA_mariomot, 34) };

void fn_1_64D0(int playerNo, s16 masuId)
{
    Mtx mtx;
    int motId[3];
    HuVecF pos;
    HuVecF pos2;
    HuVecF rot;
    int i;
    int seNo;
    int modelId;
    int seNo2;
    MBOBJID objId;
    float t;
    float time;
    float zoom;
    float zoomFar;

    mbev_PlayerColMasuSet(playerNo, 3, TRUE);
    modelId = mbObjModelIDGet(lbl_1_bss_404.unk60);
    for (i = 0; i < 3; i++) {
        motId[i] = mbPlayerMotionCreate(playerNo, lbl_1_data_2F8[i]);
    }
    mbPlayerRotateStart(playerNo, 0, 15);
    while (!mbPlayerRotateCheck(playerNo)) {
        HuPrcVSleep();
    }
    mbPlayerMotionShiftSet(playerNo, 1, 0.0f, 8.0f, 0x40000001);
    HuPrcSleep(10);
    zoom = mbCameraZoomGet();
    zoomFar = 1000.0f + zoom;
    mbCameraMovePos(NULL, NULL, NULL, zoomFar, -1.0f, 90);
    mbObjDispSet(lbl_1_bss_404.unk60, TRUE);
    mbObjMotionTimeSet(lbl_1_bss_404.unk60, 0.0f);
    mbObjMotionSpeedSet(lbl_1_bss_404.unk60, 2.0f);
    seNo = mbAudFXPlay(0x5FB);
    while (TRUE) {
        time = mbObjMotionTimeGet(lbl_1_bss_404.unk60);
        if (time >= 418.0f) {
            break;
        }
        mbPlayerMotionShiftSet(playerNo, motId[1], 0.0f, 8.0f, 0x40000001);
        HuPrcVSleep();
    }
    mbObjMotionSpeedSet(lbl_1_bss_404.unk60, 0.0f);
    mbAudFXStop(seNo);
    mbPlayerMotionShiftSet(playerNo, 9, 0.0f, 8.0f, 0);
    while (!mbPlayerMotionEndCheck(playerNo)) {
        HuPrcVSleep();
    }
    mbPlayerMotionShiftSet(playerNo, 1, 0.0f, 8.0f, 0x40000001);
    Hu3DModelObjMtxGet(modelId, "ufo_fook", mtx);
    mbObjDispSet(lbl_1_bss_404.unk64, TRUE);
    mbObjPosSet(lbl_1_bss_404.unk64, mtx[0][3], mtx[1][3], mtx[2][3]);
    mbObjMotionTimeSet(lbl_1_bss_404.unk64, 0.0f);
    mbObjMotionSpeedSet(lbl_1_bss_404.unk64, 1.0f);
    objId = lbl_1_bss_404.unk64;
    mbObjAttrSet(objId, 0x40000001);
    seNo2 = mbAudFXPlay(0x5FC);
    HuPrcSleep(10);
    omVibrate(playerNo, 450, 4, 4);
    mbPlayerMotionShiftSet(playerNo, motId[2], 0.0f, 8.0f, 0x40000001);
    lbl_1_bss_10 = 1;
    mbPlayerPosGet(playerNo, &pos);
    for (i = 0; i < 75.0f; i++) {
        t = i / 75.0f;
        mbPlayerPosSet(playerNo, pos.x, pos.y + 300.0 * sin(M_PI * (90.0f * t) / 180.0), pos.z);
        HuPrcVSleep();
    }
    mbAudFXStop(seNo2);
    seNo = mbAudFXPlay(0x5FB);
    mbObjMotionSpeedSet(lbl_1_bss_404.unk60, 2.0f);
    while (TRUE) {
        time = mbObjMotionTimeGet(lbl_1_bss_404.unk60);
        if (time >= 726.0f) {
            break;
        }
        Hu3DModelObjMtxGet(modelId, "ufo_fook", mtx);
        mbPlayerPosSet(playerNo, mtx[0][3], mtx[1][3] - 300.0, mtx[2][3]);
        mbObjPosSet(lbl_1_bss_404.unk64, mtx[0][3], mtx[1][3], mtx[2][3]);
        HuPrcVSleep();
    }
    mbAudFXStop(seNo);
    mbObjMotionSpeedSet(lbl_1_bss_404.unk60, 0.0f);
    lbl_1_bss_10 = 0;
    mbPlayerRotGet(playerNo, &rot);
    while (TRUE) {
        if (rot.y >= 360.0f) {
            break;
        }
        rot.y += 3.0f;
        mbPlayerRotSetV(playerNo, &rot);
        HuPrcVSleep();
    }
    rot.y = 0.0f;
    mbPlayerRotSetV(playerNo, &rot);
    mbObjMotionTimeSet(lbl_1_bss_404.unk64, 0.0f);
    mbObjMotionSpeedSet(lbl_1_bss_404.unk64, 1.0f);
    mbObjDispSet(lbl_1_bss_404.unk64, FALSE);
    mbPlayerPosGet(playerNo, &pos2);
    omVibrate(playerNo, 20, 7, 3);
    for (i = 0; i < 15.000001f; i++) {
        t = i / 15.000001f;
        mbPlayerPosSet(playerNo, pos2.x, pos2.y - 300.0 * sin(M_PI * (90.0f * t) / 180.0), pos2.z);
        HuPrcVSleep();
    }
    CharEffectHipDropCreate(playerNo, &pos);
    mbPlayerPosGet(playerNo, &pos2);
    for (i = 0; i < 15.000001f; i++) {
        t = i / 15.000001f;
        mbPlayerPosSet(playerNo, pos2.x, pos2.y + 100.0 * sin(M_PI * (180.0f * t) / 180.0), pos2.z);
        HuPrcVSleep();
    }
    mbPlayerMotionShiftSet(playerNo, 6, 0.0f, 8.0f, 0x40000001);
    seNo = mbAudFXPlay(0x5FB);
    mbObjMotionSpeedSet(lbl_1_bss_404.unk60, 2.0f);
    while (!mbObjMotionEndCheck(lbl_1_bss_404.unk60)) {
        HuPrcVSleep();
    }
    mbObjMotionSpeedSet(lbl_1_bss_404.unk60, 0.0f);
    mbObjDispSet(lbl_1_bss_404.unk60, FALSE);
    mbAudFXStop(seNo);
    mbWinCreate(2, 0x340025, -1);
    mbWinTopWait();
    mbPlayerMotionShiftSet(playerNo, 1, 0.0f, 8.0f, 0x40000001);
    mbCameraMovePos(NULL, NULL, NULL, zoom, -1.0f, 30);
    mbCameraMoveWait();
    for (i = 0; i < 3; i++) {
        mbPlayerMotionKill(playerNo, motId[i]);
    }
    mbObjMotionTimeSet(lbl_1_bss_404.unk60, 0.0f);
    mbObjMotionSpeedSet(lbl_1_bss_404.unk60, 0.0f);
    mbObjMotionTimeSet(lbl_1_bss_404.unk64, 0.0f);
    mbObjMotionSpeedSet(lbl_1_bss_404.unk64, 0.0f);
    GwPlayer[playerNo].masuId = 3;
}
/* @@PART3@@ */
void fn_1_6F38(void)
{
    if (lbl_1_bss_404.unk60 != -1) {
        mbObjKill(lbl_1_bss_404.unk60);
    }
    if (lbl_1_bss_404.unk64 != -1) {
        mbObjKill(lbl_1_bss_404.unk64);
    }
}

void fn_1_6FA4(void)
{
    int i;
    int objId;
    for (i = 0; i < 2; i++) {
        objId = mbObjCreate(W06_DATANUM(FILENUM(DATANUM(DATA_w06, 0x26) + i)), NULL, FALSE);
        lbl_1_bss_404.unk68[i] = objId;
        mbObjDispSet(objId, FALSE);
        mbObjMotionTimeSet(objId, 0.0f);
        mbObjMotionSpeedSet(objId, 0.0f);
    }
    objId = mbObjCreate(W06_DATANUM(0x25), NULL, FALSE);
    lbl_1_bss_404.unk70 = objId;
    mbObjDispSet(objId, FALSE);
    mbObjMotionTimeSet(objId, 0.0f);
    mbObjMotionSpeedSet(objId, 0.0f);
}

s8 lbl_1_data_30D[] = { 12, 6, 7, -1 };
HuVecF lbl_1_data_314[4] = {
    { 2375.0f, 125.0f, 607.0f },
    { 2521.0f, 120.0f, 863.0f },
    { -2405.0f, 459.0f, 809.0f },
    { -2224.0f, 459.0f, 488.0f }
};
HuVecF lbl_1_data_344[2] = {
    { 2486.0f, 126.0f, 712.0f },
    { -2444.0f, 508.0f, 570.0f }
};
HuVecF lbl_1_data_35C[2] = {
    { 0.0f, -60.0f, 0.0f },
    { 0.0f, 30.0f, 0.0f }
};

void fn_1_7100(int playerNo, s16 masuId)
{
    HuVecF coinVel[10];
    HuVecF coinPos[10];
    int coinObjId[10];
    int coinDelay[10];
    int coinDoneF[10];
    float coinRotY[10];
    HuVecF ufoPos[2];
    char coinStr[16];
    HuVecF playerPos;
    HuVecF espTarget;
    HuVecF tmpPos;
    HuVecF espPos;
    HuVecF starPos;
    HuVecF playerPos3;
    HuVecF effPos;
    HuVecF guidePos;
    HuVecF delta;
    HuVecF camPos;
    HuVecF playerPos2;
    HuVecF coinEffPos;
    HuVecF camRot;
    int stkY;
    int btn;
    int comTimer;
    int comCount;
    int timer;
    int modelId;
    int starNo;
    int coinNum;
    int rnd;
    int coinDispId;
    int helpWinId;
    HU3D_MODELID effId[2];
    ANIMDATA *anim;
    u32 linkAttr;
    HU3D_MODEL *modelP;
    HSF_DATA *hsf;
    int seNo;
    s16 prevMasuId;
    s16 dstMasuId;
    s16 guideMdl;
    s16 killId;
    s16 objId;
    int i;
    int sel;
    int j;
    OMOBJ *guideObj;
    int espId;
    int speakerNo;
    s16 mesId;
    int delay;
    int stkX;
    HSF_MATERIAL *material;
    int nightF;
    int type;
    MASU *masuP;
    u32 mAttr;
    float t;
    float alpha;
    float scale;
    float rotY;
    float step;

    mAttr = mbMasuMAttrGet(masuId);
    if (W06TimeDayCheck()) {
        speakerNo = 6;
        nightF = 0;
    } else {
        speakerNo = 7;
        nightF = 1;
    }
    if (mAttr & 0x100) {
        mbPlayerRotateStart(playerNo, 125, 15);
        while (!mbPlayerRotateCheck(playerNo)) {
            HuPrcVSleep();
        }
        mbPlayerMotionShiftSet(playerNo, 1, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
        if (!W06TimeDayCheck()) {
            mbWinCreate(2, 0x340014, -1);
            mbWinTopWait();
            mbPlayerWinLoseVoicePlay(playerNo, 13, 0x249);
            mbPlayerMotionShiftSet(playerNo, 13, 0.0f, 8.0f, 0);
            while (!mbPlayerMotionEndCheck(playerNo)) {
                HuPrcVSleep();
            }
            mbPlayerMotionShiftSet(playerNo, 1, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
            HuPrcSleep(10);
            goto end;
        }
    } else {
        mbPlayerRotateStart(playerNo, -125, 15);
        while (!mbPlayerRotateCheck(playerNo)) {
            HuPrcVSleep();
        }
        mbPlayerMotionShiftSet(playerNo, 1, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
        if (W06TimeDayCheck()) {
            mbWinCreate(2, 0x340016, -1);
            mbWinTopWait();
            mbPlayerWinLoseVoicePlay(playerNo, 13, 0x249);
            mbPlayerMotionShiftSet(playerNo, 13, 0.0f, 8.0f, 0);
            while (!mbPlayerMotionEndCheck(playerNo)) {
                HuPrcVSleep();
            }
            mbPlayerMotionShiftSet(playerNo, 1, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
            HuPrcSleep(10);
            goto end;
        }
    }
    rnd = mbRandMod(10);
    if (rnd <= 2) {
        type = 0;
    } else {
        type = 1;
    }
    if (mAttr & 0x100) {
        guidePos = lbl_1_data_344[0];
    } else {
        guidePos = lbl_1_data_344[1];
    }
    espId = espEntry(mbBoardDataNumGet(0x50001), 0x400, 0);
    espDispOff(espId);
    espDrawNoSet(espId, 32);
    espAttrSet(espId, 1);
    espBankSet(espId, 0);
    masuP = mbMasuGet(masuId);
    for (i = 0; i < masuP->linkNum; i++) {
        linkAttr = mbMasuMAttrGet(masuP->linkTbl[i]);
        if (linkAttr & 0x2000) {
            dstMasuId = masuP->linkTbl[i];
        }
    }
    mbMasuPosGet(dstMasuId, &playerPos);
    camPos.x = (guidePos.x + playerPos.x) / 2.0f;
    camPos.y = (guidePos.y + playerPos.y) / 2.0f;
    camPos.z = (guidePos.z + playerPos.z) / 2.0f;
    camPos.y += 100.0f;
    mbCameraFocusPlayerSet(-1);
    mbCameraMovePos(&camPos, NULL, NULL, 1600.0f, -1.0f, 30);
    prevMasuId = masuId;
    GwPlayer[playerNo].masuIdPrev = prevMasuId;
    mbPlayerMasuMoveTo(playerNo, dstMasuId, TRUE);
    GwPlayer[playerNo].masuId = dstMasuId;
    mbPlayerMotionShiftSet(playerNo, 1, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
    HuPrcSleep(30);
    if (mAttr & 0x100) {
        guideObj = mbGuideCreate(0, &guidePos, &lbl_1_data_35C[0], lbl_1_data_30D, 1.0f, 2);
        mbGuideMotionNextSet(guideObj, 1);
        guideMdl = mbGuideModelGet(guideObj);
        mbAudGuidePlay(0x3B5);
        mbGuideMotionShiftSet(guideObj, 12, TRUE);
        mbWinCreate(2, 0x340015, speakerNo);
        mbWinTopWait();
    } else {
        guideObj = mbGuideCreate(1, &guidePos, &lbl_1_data_35C[1], lbl_1_data_30D, 1.0f, 0);
        guideMdl = mbGuideModelGet(guideObj);
        modelId = mbObjModelIDGet(guideMdl);
        modelP = &Hu3DData[modelId];
        hsf = modelP->hsf;
        material = hsf->material;
        modelP->hiliteIdx = 0;
        for (j = 0; j < hsf->materialNum; j++, material++) {
            material->litColor[0] = 192;
            material->litColor[1] = 192;
            material->litColor[2] = 192;
        }
        mbGuideFadeIn(guideObj);
        mbGuideMotionNextSet(guideObj, 1);
        mbAudGuidePlay(0x3B5);
        mbGuideMotionShiftSet(guideObj, 12, TRUE);
        mbWinCreate(2, 0x340017, speakerNo);
        mbWinTopWait();
    }
    mbAudGuidePlay(0x3B6);
    mbGuideMotionShiftSet(guideObj, 12, TRUE);
    mbWinCreate(2, nightF + 0x340018, speakerNo);
    mbWinTopWait();
    while (!mbGuideMotionCheck(guideObj)) {
        HuPrcVSleep();
    }
    mbObjMotionShiftSet(guideMdl, 6, 0.0f, 8.0f, 0);
    HuPrcSleep(60);
    anim = HuSprAnimRead(HuDataReadNum(DATANUM(DATA_effect, 3), HU_MEMNUM_OVL));
    mbPlayerPosGet(playerNo, &playerPos);
    for (i = 0; i < 2; i++) {
        if (mAttr & 0x100) {
            ufoPos[i] = lbl_1_data_314[i];
            rotY = -60.0f;
        } else {
            ufoPos[i] = lbl_1_data_314[i + 2];
            rotY = 60.0f;
        }
        mbObjDispSet(lbl_1_bss_404.unk68[i], TRUE);
        mbObjPosSetV(lbl_1_bss_404.unk68[i], &ufoPos[i]);
        mbObjRotSet(lbl_1_bss_404.unk68[i], 0.0f, rotY, 0.0f);
        mbObjScaleSet(lbl_1_bss_404.unk68[i], 0.5f, 0.5f, 0.5f);
        mbObjAlphaSet(lbl_1_bss_404.unk68[i], 255);
        mbObjMotionTimeSet(lbl_1_bss_404.unk68[i], 0.0f);
        mbObjMotionSpeedSet(lbl_1_bss_404.unk68[i], 0.0f);
        effId[i] = mbParticleCreate(anim, 128);
        mbParticleHookSet(effId[i], fn_1_D4C8);
        Hu3DModelLayerSet(effId[i], 5);
        effPos = ufoPos[i];
        effPos.y += 30.0;
        Hu3DModelPosSetV(effId[i], &effPos);
        mbAudFXPlay(0x419);
    }
    HuPrcSleep(30);
    mbAudGuidePlay(0x3B5);
    mbGuideMotionShiftSet(guideObj, 12, TRUE);
    mbWinCreate(2, nightF + 0x34001A, speakerNo);
    mbWinTopWait();
    for (i = 0; i < 2; i++) {
        mbParticleKill(effId[i]);
        effId[i] = -1;
    }
    comTimer = mbRandMod(20) + 30;
    comCount = 0;
    sel = 0;
    delay = 0;
    timer = 600;
    mesId = GameMesTimerCreate(10);
    HuSprGrpDrawNoSet(GameMesGet(mesId)->grpId[0], 32);
    espDispOn(espId);
    tmpPos = ufoPos[sel];
    tmpPos.x -= 50.0;
    tmpPos.y += 50.0;
    Hu3D3Dto2D(&tmpPos, 1, &espPos);
    espPosSet(espId, espPos.x, espPos.y);
    helpWinId = mbWinCreateHelp(0x340024);
    mbWinPosSet(helpWinId, 228, 360);
    while (TRUE) {
        if (mesId == -1) {
            break;
        }
        if (!GwPlayer[playerNo].comF) {
            if (delay <= 0) {
                stkX = mbPadStkXGet(GwPlayer[playerNo].padNo);
                stkY = mbPadStkYGet(GwPlayer[playerNo].padNo);
                btn = HuPadBtnDown[GwPlayer[playerNo].padNo];
            } else {
                stkY = btn = stkX = 0;
                delay--;
            }
            if (btn & PAD_BUTTON_A) {
                mbAudFXPlay(2);
                break;
            }
        } else {
            if (delay <= 0 && comTimer-- <= 0) {
                if (0.000015258789f * (frand() & 0xFFFF) >= 0.5f && comCount < 3) {
                    comTimer = mbRandMod(20) + 20;
                    comCount++;
                    if (sel <= 0) {
                        stkX = 10;
                    } else if (sel >= 1) {
                        stkX = -10;
                    } else if (0.000015258789f * (frand() & 0xFFFF) >= 0.3f) {
                        stkX = 10;
                    } else {
                        stkX = -10;
                    }
                } else {
                    btn | PAD_BUTTON_A;
                    mbAudFXPlay(2);
                    break;
                }
            } else {
                stkY = btn = stkX = 0;
                delay--;
            }
        }
        if (stkX < -8 && sel > 0) {
            sel--;
            delay = 16;
            mbAudFXPlay(0);
        } else if (stkX > 8 && sel < 1) {
            sel++;
            delay = 16;
            mbAudFXPlay(0);
        }
        if (sel < 0) {
            sel = 0;
        } else if (sel > 1) {
            sel = 1;
        }
        tmpPos = ufoPos[sel];
        tmpPos.x -= 50.0;
        tmpPos.y += 50.0;
        Hu3D3Dto2D(&tmpPos, 1, &espTarget);
        espPos.x += 0.1f * (espTarget.x - espPos.x);
        espPos.y += 0.1f * (espTarget.y - espPos.y);
        espPosSet(espId, espPos.x, espPos.y);
        if (timer >= 0) {
            timer--;
            if (timer >= 0) {
                GameMesTimerValueSet(mesId, (timer + 59) / 60);
            } else if (mesId >= 0) {
                GameMesTimerEnd(mesId);
                mesId = -1;
            }
        }
        HuPrcVSleep();
    }
    if (mesId >= 0) {
        GameMesTimerEnd(mesId);
        mesId = -1;
    }
    espDispOff(espId);
    mbWinKill(helpWinId);
    HuPrcSleep(30);
    for (i = 0; i < 2; i++) {
        if (sel != i) {
            anim = HuSprAnimRead(HuDataReadNum(DATANUM(DATA_effect, 3), HU_MEMNUM_OVL));
            effId[i] = mbParticleCreate(anim, 128);
            mbParticleHookSet(effId[i], fn_1_D4C8);
            Hu3DModelLayerSet(effId[i], 5);
            effPos = ufoPos[i];
            effPos.y += 30.0;
            Hu3DModelPosSetV(effId[i], &effPos);
        }
    }
    delta.x = (playerPos.x - ufoPos[sel].x) / 35.0f;
    delta.y = ((240.00002f + playerPos.y) - ufoPos[sel].y) / 35.0f;
    delta.z = (playerPos.z - ufoPos[sel].z) / 35.0f;
    mbAudFXPlay(0x419);
    for (i = 0; i < 35.0f; i++) {
        t = i / 35.0f;
        alpha = 255.0f - 2.0f * (255.0f * t);
        if (alpha <= 0.0f) {
            alpha = 0.0f;
        }
        for (j = 0; j < 2; j++) {
            if (j != sel) {
                mbObjAlphaSet(lbl_1_bss_404.unk68[j], (int)alpha);
            } else {
                ufoPos[j].x += delta.x;
                ufoPos[j].y += delta.y;
                ufoPos[j].z += delta.z;
                mbObjPosSetV(lbl_1_bss_404.unk68[j], &ufoPos[j]);
            }
        }
        HuPrcVSleep();
    }
    for (i = 0; i < 2; i++) {
        if (sel != i) {
            mbObjDispSet(lbl_1_bss_404.unk68[i], FALSE);
        }
    }
    HuPrcSleep(20);
    switch (type) {
        case 0:
            starNo = mbStarObjCreate();
            starPos = ufoPos[sel];
            break;
        case 1:
            for (i = 0; i < 10; i++) {
                objId = mbObjCreate(mbBoardDataNumGet(0x50004), NULL, TRUE);
                coinObjId[i] = objId;
                coinPos[i] = ufoPos[sel];
                coinDelay[i] = i * 2;
                coinVel[i].x = 100.0f * mbCosDeg(mbRandMod(180)) / 45.0f;
                coinVel[i].y = 0.15f * (100.0f + 100.0f * mbSinDeg(mbRandMod(90)));
                coinVel[i].z = 0.0f;
                coinRotY[i] = 360.0f * mbCosDeg(mbRandMod(90));
                coinDoneF[i] = FALSE;
                mbObjDispSet(coinObjId[i], FALSE);
                mbObjScaleSet(coinObjId[i], 0.75f, 0.75f, 0.75f);
                mbObjRotYSet(coinObjId[i], coinRotY[i]);
            }
            break;
    }
    mbPlayerMotionSet(playerNo, 11, 0);
    HuPrcSleep(24);
    mbAudFXPlay(0x3F8);
    omVibrate(playerNo, 20, 7, 3);
    mbObjMotionTimeSet(lbl_1_bss_404.unk68[sel], 0.0f);
    mbObjMotionSpeedSet(lbl_1_bss_404.unk68[sel], 3.0f);
    switch (type) {
        case 0:
            seNo = mbAudFXPlay(0x447);
            mbAudFXPlay(0x448);
            for (i = 0; i <= 50.0f; i++) {
                t = i / 50.0f;
                scale = 0.5f + 0.5f * t;
                mbStarObjPosSet(starNo, starPos.x, starPos.y + 100.0 * (3.0 * sin(M_PI * (170.0f * t) / 180.0)), starPos.z);
                mbStarObjRotSet(starNo, 0.0f, 720.0f * t, 0.0f);
                mbStarObjScaleSet(starNo, scale, scale, scale);
                if (t <= 0.5f) {
                    mbObjPosSet(lbl_1_bss_404.unk68[sel], ufoPos[sel].x, ufoPos[sel].y + 100.0 * sin(M_PI * (180.0f * (2.0f * t)) / 180.0), ufoPos[sel].z);
                } else {
                    alpha = 255.0f - 255.0f * (2.0f * t);
                    mbObjAlphaSet(lbl_1_bss_404.unk68[sel], (int)alpha);
                }
                HuPrcVSleep();
            }
            mbAudFXStop(seNo);
            mbPlayerMotionShiftSet(playerNo, 1, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
            break;
        case 1:
            mbPlayerPosGet(playerNo, &playerPos2);
            step = 0.02f;
            i = 0;
            t = 0.0f;
            alpha = 255.0f;
            while (i < 10) {
                t += step;
                if (t >= 1.0f) {
                    t == 1.0f;
                }
                scale = 0.5f + 0.5f * t;
                for (j = 0; j < 10; j++) {
                    if (--coinDelay[j] <= 0 && coinDoneF[j] == FALSE) {
                        if (coinDelay[j] == 0) {
                            mbObjPosGet(lbl_1_bss_404.unk68[sel], &coinPos[j]);
                        }
                        mbObjDispSet(coinObjId[j], TRUE);
                        coinVel[j].y += -1.6333334f;
                        coinPos[j].x += coinVel[j].x;
                        coinPos[j].y += coinVel[j].y;
                        coinPos[j].z += coinVel[j].z;
                        coinRotY[j] += 5.0f;
                        if (coinPos[j].y <= 150.0f + playerPos2.y) {
                            mbAudFXPlay(7);
                            coinEffPos = playerPos2;
                            coinEffPos.y += 150.0f;
                            mbCoinEffCreate(&coinEffPos);
                            mbObjDispSet(coinObjId[j], FALSE);
                            coinDoneF[j] = TRUE;
                            mbPlayerCoinAdd(playerNo, 1);
                            i++;
                        }
                        mbObjPosSetV(coinObjId[j], &coinPos[j]);
                        mbObjRotYSet(coinObjId[j], coinRotY[j]);
                    }
                }
                if (t <= 0.5f) {
                    mbObjPosSet(lbl_1_bss_404.unk68[sel], ufoPos[sel].x, ufoPos[sel].y + 100.0 * sin(M_PI * (180.0f * (2.0f * t)) / 180.0), ufoPos[sel].z);
                }
                alpha = 255.0f - 255.0f * (2.0f * t);
                if (alpha < 0.0f) {
                    alpha = 0.0f;
                }
                mbObjAlphaSet(lbl_1_bss_404.unk68[sel], (int)alpha);
                HuPrcVSleep();
            }
            mbAudFXPlay(15);
            coinNum = 10;
            mbPlayerPosGet(playerNo, &playerPos3);
            playerPos3.y += 250.0f;
            coinDispId = mbCoinDispCapsuleCreate(&playerPos3, coinNum);
            mbPlayerWinLoseVoicePlay(playerNo, 12, 0x243);
            mbPlayerMotionShiftSet(playerNo, 12, 0.0f, 8.0f, 0);
            while (!mbPlayerMotionEndCheck(playerNo) && !mbCoinDispKillCheck(coinDispId)) {
                HuPrcVSleep();
            }
            mbPlayerMotionShiftSet(playerNo, 1, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
            break;
    }
    mbObjAlphaSet(lbl_1_bss_404.unk68[sel], 0);
    HuPrcSleep(10);
    mbAudGuidePlay(0x3B5);
    mbGuideMotionShiftSet(guideObj, 12, TRUE);
    mbWinCreate(2, nightF + 0x34001C, speakerNo);
    mbWinTopWait();
    mbAudGuidePlay(0x3B6);
    switch (type) {
        case 0:
            mbStarObjPosGet(starNo, &starPos);
            mbGuideMotionShiftSet(guideObj, 12, TRUE);
            mbWinCreate(2, nightF + 0x340020, speakerNo);
            mbWinTopWait();
            break;
        case 1:
            sprintf(coinStr, "%d", coinNum);
            mbGuideMotionShiftSet(guideObj, 12, TRUE);
            mbWinCreate(2, nightF + 0x34001E, speakerNo);
            mbWinTopInsertMesSet((u32)coinStr, 0);
            mbWinTopWait();
            break;
    }
    HuPrcSleep(30);
    switch (type) {
        case 0:
            mbCameraRotGet(&camRot);
            mbCameraMovePlayer(playerNo, NULL, NULL, -1.0f, -1.0f, 30);
            mbPlayerRotateStart(playerNo, 0, 15);
            while (!mbPlayerRotateCheck(playerNo)) {
                HuPrcVSleep();
            }
            mbPlayerMotionShiftSet(playerNo, 1, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
            mbCameraMoveWait();
            mbStarChestCreate(starNo, playerNo);
            mbWipeFadeOut();
            mbPlayerMotionSet(playerNo, 1, HU3D_MOTATTR_LOOP);
            if (mAttr & 0x100) {
                mbPlayerRotYSet(playerNo, 125.0f);
            } else {
                mbPlayerRotYSet(playerNo, -125.0f);
            }
            mbCameraFocusPlayerSet(-1);
            mbCameraMovePos(&camPos, &camRot, NULL, 1600.0f, -1.0f, 1);
            mbWipeFadeIn();
            mbMusBoardPlay();
            break;
    }
    mbPlayerMotionShiftSet(playerNo, 1, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
    mbAudGuidePlay(0x3B5);
    mbGuideMotionSet(guideObj, 7, TRUE);
    mbWinCreate(2, nightF + 0x340022, speakerNo);
    mbWinTopWait();
    if (mAttr & 0x100) {
        mbGuideEnd(guideObj, TRUE);
    } else {
        mbGuideEnd(guideObj, TRUE);
    }
    mbCameraFocusPlayerSet(playerNo);
    prevMasuId = dstMasuId;
    GwPlayer[playerNo].masuIdPrev = prevMasuId;
    mbPlayerMasuMoveTo(playerNo, masuId, TRUE);
    GwPlayer[playerNo].masuId = masuId;
    espKill(espId);
    for (i = 0; i < 2; i++) {
        if (effId[i] != -1) {
            mbParticleKill(effId[i]);
        }
        effId[i] = -1;
    }
    switch (type) {
        case 0:
            break;
        case 1:
            for (i = 0; i < 10; i++) {
                killId = coinObjId[i];
                mbObjKill((int)killId);
            }
            break;
    }
    HuDataDirClose(DATANUM(DATA_effect, 0));
end:
    mbPlayerRotateStart(playerNo, 0, 15);
    while (!mbPlayerRotateCheck(playerNo)) {
        HuPrcVSleep();
    }
    mbPlayerMotionShiftSet(playerNo, 1, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
}

void fn_1_92C8(void)
{
    int i;
    for (i = 0; i < 2; i++) {
        if (lbl_1_bss_404.unk68[i] != -1) {
            mbObjKill(lbl_1_bss_404.unk68[i]);
        }
    }
    if (lbl_1_bss_404.unk70 != -1) {
        mbObjKill(lbl_1_bss_404.unk70);
    }
}

void fn_1_9360(HU3D_DRAW_OBJ *drawObj, HSF_MATERIAL *material)
{
    GXColor color = { 255, 255, 255, 255 };
    u32 tevStage;
    u32 tevStage2;
    GXColor oldColor;
    HuVecF dir = { 0.0f, 0.0f, 0.0f };
    HuVecF lightPos;
    HuVecF lightDir;
    Hu3DGLightParamGet(0, &lightPos, &lightDir, &oldColor);
    Hu3DGlobalLight[0].color = color;
    Hu3DGlobalLight[0].dir = dir;
    mbObjStarTevStageSet(drawObj, material, &tevStage, &tevStage2);
    Hu3DGLightColorSet(0, oldColor.r, oldColor.g, oldColor.b, oldColor.a);
    Hu3DGLightPosSetV(0, &lightPos, &lightDir);
    OSReport("guideLightSet\n");
}

int lbl_1_data_384[2] = { DATANUM(DATA_w06, 7), -1 };
int lbl_1_data_38C[6] = { DATANUM(DATA_w06n, 7), -1, DATANUM(DATA_w06, 9), -1, DATANUM(DATA_w06n, 9), -1 };

void fn_1_9474(void)
{
    int i;
    int j;
    int k;
    int objId;
    s16 masuId;
    HuVecF pos;
    k = 0;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            if (W06TimeDayCheck()) {
                if (k < 6) {
                    objId = mbObjCreate(W06_DATANUM(8), NULL, TRUE);
                    lbl_1_bss_2E4[i][j].unk0 = objId;
                    lbl_1_bss_2E4[i][j].unk4 = mbObjCreate(W06_DATANUM(9), NULL, TRUE);
                    mbObjDispSet(lbl_1_bss_2E4[i][j].unk4, FALSE);
                    mbObjMotionTimeSet(lbl_1_bss_2E4[i][j].unk4, 0.0f);
                    mbObjMotionSpeedSet(lbl_1_bss_2E4[i][j].unk4, 0.0f);
                    lbl_1_bss_2E4[i][j].unk14 = 1;
                } else {
                    objId = mbObjCreate(W06_DATANUM(6), lbl_1_data_384, TRUE);
                    lbl_1_bss_2E4[i][j].unk0 = objId;
                    lbl_1_bss_2E4[i][j].unk4 = -1;
                    mbObjMotionTimeSet(objId, 0.0f);
                    mbObjMotionSpeedSet(objId, 1.0f);
                    mbObjAttrSet(objId, 0x40000001);
                    lbl_1_bss_2E4[i][j].unk14 = 0;
                }
            } else {
                if (k < 6) {
                    objId = mbObjCreate(W06_DATANUM(6), lbl_1_data_38C, TRUE);
                    lbl_1_bss_2E4[i][j].unk0 = objId;
                    lbl_1_bss_2E4[i][j].unk4 = -1;
                    mbObjMotionTimeSet(objId, 0.0f);
                    mbObjMotionSpeedSet(objId, 1.0f);
                    mbObjAttrSet(objId, 0x40000001);
                    lbl_1_bss_2E4[i][j].unk14 = 0;
                } else {
                    objId = mbObjCreate(W06_DATANUM(8), NULL, TRUE);
                    lbl_1_bss_2E4[i][j].unk0 = objId;
                    lbl_1_bss_2E4[i][j].unk4 = mbObjCreate(W06_DATANUM(9), NULL, TRUE);
                    mbObjDispSet(lbl_1_bss_2E4[i][j].unk4, FALSE);
                    mbObjMotionTimeSet(lbl_1_bss_2E4[i][j].unk4, 0.0f);
                    mbObjMotionSpeedSet(lbl_1_bss_2E4[i][j].unk4, 0.0f);
                    lbl_1_bss_2E4[i][j].unk14 = 1;
                }
            }
            mbObjDispSet(objId, TRUE);
            masuId = mbMasuFind_MAttrIdGet(-1, lbl_1_data_13C[k]);
            mbMasuPosGet(masuId, &pos);
            mbObjPosSetV(objId, &pos);
            if (lbl_1_bss_2E4[i][j].unk14 == 1) {
                mbObjPosSetV(lbl_1_bss_2E4[i][j].unk4, &pos);
            }
            k++;
            lbl_1_bss_2E4[i][j].unk8 = 0.0f;
            lbl_1_bss_2E4[i][j].unkC = 0;
            lbl_1_bss_2E4[i][j].unk10 = 0;
        }
    }
    if (mbSaveNewF) {
        lbl_1_bss_4B0->unk8[1] = 1;
        lbl_1_bss_4B0->unk8[0] = 2;
    }
    switch (lbl_1_bss_4B0->unk8[W06TimeDayCheck()]) {
        case 0:
            mbBranchMAttrSet(0x80000);
            break;
        case 1:
            mbBranchMAttrSet(0x40000);
            break;
        case 2:
            mbBranchMAttrSet(0x20000);
            break;
        case 3:
            mbBranchMAttrSet(0x8000);
            break;
    }
    for (i = 0; i < 3; i++) {
        mbObjDispSet(lbl_1_bss_2E4[lbl_1_bss_4B0->unk8[W06TimeDayCheck()]][i].unk0, FALSE);
        mbObjDispSet(lbl_1_bss_2E4[lbl_1_bss_4B0->unk8[W06TimeDayCheck()]][i].unk4, FALSE);
    }
}

void fn_1_9C38(void)
{
    int i;
    int j;
    int k;
    int playerNo;
    u32 mAttr;
    int doneF;
    s16 playerMasuId;
    HU3D_MODELID modelId;
    s16 masuId;
    float ofs;
    HuVecF pos;
    Mtx mtx;
    doneF = FALSE;
    k = 0;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            if (lbl_1_bss_2E4[i][j].unk14 == 0 && lbl_1_bss_2E4[i][j].unkC != 0 && mbObjMotionEndCheck(lbl_1_bss_2E4[i][j].unk0)) {
                mbObjMotionShiftSet(lbl_1_bss_2E4[i][j].unk0, 0, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
                lbl_1_bss_2E4[i][j].unkC = 0;
            }
            if (lbl_1_bss_2E4[i][j].unk10 == 0) {
                ofs = 0.4f * sin(M_PI * lbl_1_bss_2E4[i][j].unk8 / 180.0);
                lbl_1_bss_2E4[i][j].unk8 += 2.0f;
                if (lbl_1_bss_2E4[i][j].unk8 >= 360.0f) {
                    lbl_1_bss_2E4[i][j].unk8 -= 360.0f;
                }
                mbObjPosGet(lbl_1_bss_2E4[i][j].unk0, &pos);
                mbObjPosSet(lbl_1_bss_2E4[i][j].unk0, pos.x, pos.y - ofs, pos.z);
                if (lbl_1_bss_2E4[i][j].unk14 == 1) {
                    mbObjPosGet(lbl_1_bss_2E4[i][j].unk4, &pos);
                    mbObjPosSet(lbl_1_bss_2E4[i][j].unk4, pos.x, pos.y - ofs, pos.z);
                }
            }
            modelId = mbObjModelIDGet(lbl_1_bss_2E4[i][j].unk0);
            Hu3DModelObjMtxGet(modelId, "hook", mtx);
            masuId = mbMasuFind_MAttrIdGet(-1, lbl_1_data_13C[k]);
            mbMasuMtxSet(masuId, mtx);
            k++;
        }
    }
    playerNo = GwSystem.turnPlayerNo;
    if (playerNo >= 0) {
        playerMasuId = GwPlayer[playerNo].masuId;
        mAttr = mbMasuMAttrGet(playerMasuId);
        if (mAttr & 0xFFF00000) {
            k = 0;
            for (i = 0; i < 4; i++) {
                for (j = 0; j < 3; j++) {
                    if (doneF == FALSE) {
                        if ((mAttr & lbl_1_data_13C[k]) && lbl_1_bss_2E4[i][j].unkC == 0) {
                            lbl_1_bss_2E4[i][j].unkC = 1;
                            if (lbl_1_bss_2E4[i][j].unk14 == 1) {
                                mbObjDispSet(lbl_1_bss_2E4[i][j].unk0, FALSE);
                                mbObjDispSet(lbl_1_bss_2E4[i][j].unk4, TRUE);
                                mbObjMotionSpeedSet(lbl_1_bss_2E4[i][j].unk4, 1.0f);
                                mbObjMotionTimeSet(lbl_1_bss_2E4[i][j].unk4, 0.0f);
                                mbAudFXPlay(0x600);
                            } else {
                                mbObjMotionSet(lbl_1_bss_2E4[i][j].unk0, 1, 0);
                            }
                            doneF = TRUE;
                            if (lbl_1_bss_2E4[i][j].unk14 == 1) {
                                lbl_1_bss_14++;
                            }
                        }
                        k++;
                    }
                }
            }
        }
    }
}

float lbl_1_data_3AC = 3000.0f;
HuVecF lbl_1_data_3B0[4] = {
    { -3700.0f, -100.0f, 1425.0f },
    { -1927.0f, -298.0f, 1564.0f },
    { 1964.0f, -140.0f, 1863.0f },
    { 3677.0f, -77.0f, 1819.0f }
};

void fn_1_A204(int playerNo, s16 masuId)
{
    int unused;
    HuVecF pos;
    HuVecF posTbl[3];
    int i;
    int from;
    int to;
    int n;
    float speed;
    s16 linkMasuId;
    unused = 0;
    mbMoveNumDispSet(playerNo, FALSE);
    mbPlayerMotionShiftSet(playerNo, 1, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
    HuPrcSleep(20);
    mbCameraMovePos(NULL, NULL, NULL, lbl_1_data_3AC, -1.0f, 30);
    mbCameraMoveWait();
    switch (lbl_1_bss_4B0->unk8[W06TimeDayCheck()]) {
        case 0:
            from = 0;
            to = 1;
            mbBranchMAttrReset(0x80000);
            mbBranchMAttrSet(0x40000);
            lbl_1_bss_4B0->unk8[W06TimeDayCheck()] = 1;
            break;
        case 1:
            from = 1;
            to = 0;
            mbBranchMAttrReset(0x40000);
            mbBranchMAttrSet(0x80000);
            lbl_1_bss_4B0->unk8[W06TimeDayCheck()] = 0;
            break;
        case 2:
            from = 2;
            to = 3;
            mbBranchMAttrReset(0x20000);
            mbBranchMAttrSet(0x8000);
            lbl_1_bss_4B0->unk8[W06TimeDayCheck()] = 3;
            break;
        case 3:
            from = 3;
            to = 2;
            mbBranchMAttrReset(0x8000);
            mbBranchMAttrSet(0x20000);
            lbl_1_bss_4B0->unk8[W06TimeDayCheck()] = 2;
            break;
    }
    for (i = 0; i < 3; i++) {
        mbObjDispSet(lbl_1_bss_2E4[to][i].unk0, FALSE);
        mbObjDispSet(lbl_1_bss_2E4[to][i].unk4, FALSE);
        mbObjMotionTimeSet(lbl_1_bss_2E4[to][i].unk4, 0.0f);
        mbObjMotionSpeedSet(lbl_1_bss_2E4[to][i].unk4, 0.0f);
        lbl_1_bss_2E4[to][i].unkC = 0;
    }
    mbCameraMovePos(&lbl_1_data_3B0[from], NULL, NULL, -1.0f, -1.0f, 60);
    mbCameraMoveWait();
    for (i = 0; i < 3; i++) {
        mbObjDispSet(lbl_1_bss_2E4[from][i].unk0, TRUE);
        mbObjDispSet(lbl_1_bss_2E4[from][i].unk4, FALSE);
        linkMasuId = mbMasuFind_MAttrIdGet(-1, lbl_1_data_13C[from * 3 + i]);
        mbMasuPosGet(linkMasuId, &posTbl[i]);
        mbObjPosSet(lbl_1_bss_2E4[from][i].unk0, posTbl[i].x, 100.0f * (10.0f + 2.0f * i) + posTbl[i].y, posTbl[i].z);
        mbObjPosSet(lbl_1_bss_2E4[from][i].unk4, posTbl[i].x, 100.0f * (10.0f + 2.0f * i) + posTbl[i].y, posTbl[i].z);
        lbl_1_bss_2E4[from][i].unk10 = 1;
    }
    speed = 16.666666f;
    n = 0;
    while (TRUE) {
        for (i = 0; i < 3; i++) {
            if (lbl_1_bss_2E4[from][i].unk10 != 0) {
                mbObjPosGet(lbl_1_bss_2E4[from][i].unk0, &pos);
                pos.y -= speed;
                if (pos.y <= posTbl[i].y) {
                    mbObjPosSetV(lbl_1_bss_2E4[from][i].unk0, &posTbl[i]);
                    mbObjPosSetV(lbl_1_bss_2E4[from][i].unk4, &posTbl[i]);
                    lbl_1_bss_2E4[from][i].unk10 = 0;
                    n++;
                } else {
                    mbObjPosSetV(lbl_1_bss_2E4[from][i].unk0, &pos);
                    mbObjPosSetV(lbl_1_bss_2E4[from][i].unk4, &pos);
                }
            }
        }
        if (n >= 3) {
            break;
        }
        HuPrcVSleep();
    }
    lbl_1_bss_14 = 0;
    HuPrcSleep(30);
    mbCameraMovePlayer(playerNo, NULL, NULL, -1.0f, -1.0f, 60);
    mbCameraMoveWait();
    HuPrcSleep(10);
    mbMoveNumDispSet(playerNo, TRUE);
}
/* @@PART4@@ */
void fn_1_A968(void)
{
    int i;
    int j;
    int k;

    k = 0;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; k++, j++) {
            if (k == 0 || k == 1) {
                mbObjKill(lbl_1_bss_2E4[i][j].unk0);
                if (lbl_1_bss_2E4[i][j].unk4 != -1) {
                    mbObjKill(lbl_1_bss_2E4[i][j].unk4);
                }
            }
        }
    }
}

char *lbl_1_data_578[37] = {
    "b06_hook00", "b06_hook01", "b06_hook02", "b06_hook03", "b06_hook04", "b06_hook05", "b06_hook06", "b06_hook07",
    "b06_hook08", "b06_hook09", "b06_hook10", "b06_hook11", "b06_hook12", "b06_hook13", "b06_hook14", "b06_hook15",
    "b06_hook16", "b06_hook17", "b06_hook18", "b06_hook19", "b06_hook20", "b06_hook21", "b06_hook22", "b06_hook23",
    "b06_hook24", "b06_hook25", "b06_hook26", "b06_hook27", "b06_hook28", "b06_hook29", "b06_hook30", "b06_hook31",
    "b06_hook32", "b06_hook33", "b06_hook34", "b06_hook35", "b06_hook36"
};
char *lbl_1_data_6FC[24] = {
    "ya_hook00", "ya_hook01", "ya_hook02", "ya_hook03", "ya_hook04", "ya_hook05", "ya_hook06", "ya_hook07",
    "ya_hook08", "ya_hook09", "ya_hook10", "ya_hook11", "ya_hook12", "ya_hook13", "ya_hook14", "ya_hook15",
    "ya_hook18", "ya_hook19", "ya_hook20", "ya_hook21", "ya_hook22", "ya_hook23", "ya_hook24", "ya_hook25"
};

void fn_1_AA48(void)
{
    int objId;
    int i;
    int hookNo;
    int mapId;

    hookNo = 0;
    mapId = mbObjCreate(W06_DATANUM(0x15), NULL, FALSE);
    lbl_1_bss_2AC[0] = mapId;
    objId = mbObjCreate(W06_DATANUM(0xA), NULL, FALSE);
    lbl_1_bss_2AC[2] = objId;
    mbObjAttrSet(objId, HU3D_MOTATTR_LOOP);
    mbObjMotionTimeSet(objId, 0.0f);
    mbObjMotionSpeedSet(objId, 1.0f);
    for (i = 0; i < 4; i++) {
        mbObjHookSet(mapId, lbl_1_data_578[hookNo++], objId);
    }
    objId = mbObjCreate(W06_DATANUM(0xB), NULL, FALSE);
    lbl_1_bss_2AC[3] = objId;
    mbObjAttrSet(objId, HU3D_MOTATTR_LOOP);
    mbObjMotionTimeSet(objId, 0.0f);
    mbObjMotionSpeedSet(objId, 1.0f);
    for (i = 0; i < 2; i++) {
        mbObjHookSet(mapId, lbl_1_data_578[hookNo++], objId);
    }
    objId = mbObjCreate(W06_DATANUM(0xC), NULL, FALSE);
    lbl_1_bss_2AC[4] = objId;
    mbObjAttrSet(objId, HU3D_MOTATTR_LOOP);
    mbObjMotionTimeSet(objId, 0.0f);
    mbObjMotionSpeedSet(objId, 1.0f);
    for (i = 0; i < 4; i++) {
        mbObjHookSet(mapId, lbl_1_data_578[hookNo++], objId);
    }
    objId = mbObjCreate(W06_DATANUM(0xD), NULL, FALSE);
    lbl_1_bss_2AC[5] = objId;
    for (i = 0; i < 5; i++) {
        mbObjHookSet(mapId, lbl_1_data_578[hookNo++], objId);
    }
    objId = mbObjCreate(W06_DATANUM(0xE), NULL, FALSE);
    lbl_1_bss_2AC[6] = objId;
    mbObjAttrSet(objId, HU3D_MOTATTR_LOOP);
    mbObjMotionTimeSet(objId, 0.0f);
    mbObjMotionSpeedSet(objId, 1.0f);
    for (i = 0; i < 2; i++) {
        mbObjHookSet(mapId, lbl_1_data_578[hookNo++], objId);
    }
    objId = mbObjCreate(W06_DATANUM(0xF), NULL, FALSE);
    lbl_1_bss_2AC[7] = objId;
    for (i = 0; i < 2; i++) {
        mbObjHookSet(mapId, lbl_1_data_578[hookNo++], objId);
    }
    objId = mbObjCreate(W06_DATANUM(0x10), NULL, FALSE);
    lbl_1_bss_2AC[8] = objId;
    mbObjAttrSet(objId, HU3D_MOTATTR_LOOP);
    mbObjMotionTimeSet(objId, 0.0f);
    mbObjMotionSpeedSet(objId, 1.0f);
    for (i = 0; i < 2; i++) {
        mbObjHookSet(mapId, lbl_1_data_578[hookNo++], objId);
    }
    objId = mbObjCreate(W06_DATANUM(0x11), NULL, FALSE);
    lbl_1_bss_2AC[9] = objId;
    for (i = 0; i < 4; i++) {
        mbObjHookSet(mapId, lbl_1_data_578[hookNo++], objId);
    }
    objId = mbObjCreate(W06_DATANUM(0x12), NULL, FALSE);
    lbl_1_bss_2AC[10] = objId;
    for (i = 0; i < 6; i++) {
        mbObjHookSet(mapId, lbl_1_data_578[hookNo++], objId);
    }
    objId = mbObjCreate(W06_DATANUM(0x13), NULL, FALSE);
    lbl_1_bss_2AC[11] = objId;
    mbObjAttrSet(objId, HU3D_MOTATTR_LOOP);
    mbObjMotionTimeSet(objId, 0.0f);
    mbObjMotionSpeedSet(objId, 1.0f);
    for (i = 0; i < 2; i++) {
        mbObjHookSet(mapId, lbl_1_data_578[hookNo++], objId);
    }
    objId = mbObjCreate(W06_DATANUM(0x14), NULL, FALSE);
    lbl_1_bss_2AC[12] = objId;
    mbObjAttrSet(objId, HU3D_MOTATTR_LOOP);
    mbObjMotionShapeSet(objId, 0, HU3D_MOTATTR_SHAPE_LOOP);
    mbObjMotionTimeSet(objId, 0.0f);
    mbObjMotionSpeedSet(objId, 1.0f);
    mbObjMotionShapeTimeSet(objId, 0.0f);
    mbObjMotionShapeSpeedSet(objId, 1.0f);
    for (i = 0; i < 4; i++) {
        mbObjHookSet(mapId, lbl_1_data_578[hookNo++], objId);
    }
    mapId = mbObjCreate(W06_DATANUM(0x16), NULL, FALSE);
    lbl_1_bss_2AC[1] = mapId;
    objId = mbObjCreate(W06_DATANUM(0x3), NULL, FALSE);
    lbl_1_bss_404.unk40 = objId;
    mbObjAttrReset(objId, HU3D_MOTATTR_LOOP);
    if (GwSystem.curTime == 0) {
        mbObjMotionTimeSet(objId, 0.0f);
    } else {
        mbObjMotionTimeSet(objId, 60.0f);
    }
    mbObjMotionSpeedSet(objId, 0.0f);
    for (i = 0; i < 24; i++) {
        mbObjHookSet(mapId, lbl_1_data_6FC[i], objId);
    }
}

void fn_1_B464(void)
{
    mbObjKill(lbl_1_bss_2AC[0]);
    mbObjKill(lbl_1_bss_2AC[2]);
    mbObjKill(lbl_1_bss_2AC[3]);
    mbObjKill(lbl_1_bss_2AC[4]);
    mbObjKill(lbl_1_bss_2AC[5]);
    mbObjKill(lbl_1_bss_2AC[6]);
    mbObjKill(lbl_1_bss_2AC[7]);
    mbObjKill(lbl_1_bss_2AC[8]);
    mbObjKill(lbl_1_bss_2AC[9]);
    mbObjKill(lbl_1_bss_2AC[10]);
    mbObjKill(lbl_1_bss_2AC[11]);
    mbObjKill(lbl_1_bss_2AC[12]);
    mbObjKill(lbl_1_bss_2AC[1]);
}

void fn_1_B584(void)
{
    int i;
    W06_OPENING *work;
    s16 winId;
    HUPROCESS *proc;

    work = &lbl_1_bss_74;
    for (i = 0; i < 4; i++) {
        mbPlayerDispSet(i, FALSE);
    }
    memset(work, 0, sizeof(W06_OPENING));
    proc = HuPrcChildCreate(fn_1_B820, 0x2007, 0x8000, 0, mbMainProc);
    winId = -1;
    do {
        if (work->skipEnableF) {
            if (winId < 0) {
                winId = mbWinCreateHelp(0x26000C);
                mbWinPosSet(winId, 228, 408);
            }
            for (i = 0; i < 4; i++) {
                if (!GwPlayer[i].comF && (HuPadBtnDown[GwPlayer[i].padNo] & PAD_BUTTON_START)) {
                    if (lbl_1_bss_60 != -1) {
                        mbWinKill(lbl_1_bss_60);
                        lbl_1_bss_60 = -1;
                    }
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
    if (GwSystem.curTime) {
        mbObjMotionTimeSet(lbl_1_bss_404.unk40, 60.0f);
    } else {
        mbObjMotionTimeSet(lbl_1_bss_404.unk40, 0.0f);
    }
    mbObjMotionSpeedSet(lbl_1_bss_404.unk40, 0.0f);
    if (lbl_1_bss_18 != NULL) {
        mbGuideKill(lbl_1_bss_18);
        lbl_1_bss_18 = NULL;
    }
    mbWinKill(winId);
    for (i = 0; i < 4; i++) {
        mbPlayerDispSet(i, TRUE);
    }
}

HuVecF lbl_1_data_75C[2] = {
    { 2486.0f, 126.0f, 712.0f },
    { -2444.0f, 508.0f, 570.0f }
};
HuVecF lbl_1_data_774[2][2] = {
    { { -50.0f, 20.0f, 0.0f }, { -30.0f, 0.0f, 0.0f } },
    { { -50.0f, -20.0f, 0.0f }, { -30.0f, 0.0f, 0.0f } }
};
s8 lbl_1_data_7A4[] = { 12, 6, 7, -1 };

void fn_1_B820(void)
{
    HuVecF pos1 = { 0.0f, 0.0f, 0.0f };
    HuVecF rot1 = { 329.0f, 0.0f, 0.0f };
    HuVecF camPos;
    HuVecF pos2 = { 0.0f, 75.0f, 3700.0f };
    HuVecF rot2[2] = { { -50.0f, 0.0f, 0.0f }, { -30.0f, 0.0f, 0.0f } };
    float zoom1 = 6000.0f;
    float zoom2 = 3000.0f;
    float zoom3 = 1600.0f;
    HuVecF masuPos;
    HuVecF guidePos = { 0.0f, 820.0f, 5000.0f };
    W06_OPENING *work;
    int i;
    s16 guideMdl;
    int speaker;
    int messOfs;
    s16 masuId;
    HuVec2f winPos;

    work = &lbl_1_bss_74;
    lbl_1_bss_60 = -1;
    lbl_1_bss_18 = NULL;
    lbl_1_bss_18 = mbGuideCreateFlag(&guidePos, lbl_1_data_7A4, FALSE, FALSE, FALSE);
    mbGuideMotionNextSet(lbl_1_bss_18, 1);
    guideMdl = mbGuideModelGet(lbl_1_bss_18);
    mbObjDispSet(guideMdl, FALSE);
    if (GwSystem.curTime == 0) {
        mbObjMotionTimeSet(lbl_1_bss_404.unk40, 60.0f);
    } else {
        mbObjMotionTimeSet(lbl_1_bss_404.unk40, 0.0f);
    }
    mbObjMotionSpeedSet(lbl_1_bss_404.unk40, 0.0f);
    mbCameraMovePos(&pos1, &rot1, NULL, 13500.0f, 30.0f, 0);
    mbWipeFadeIn();
    mbTelopTimeChangeCreate();
    while (mbTelopTimeChangeCheck()) {
        HuPrcVSleep();
    }
    mbWipeFadeOut();
    if (GwSystem.curTime == 0) {
        speaker = 6;
        messOfs = 0;
    } else {
        speaker = 7;
        messOfs = 1;
    }
    work->skipEnableF = TRUE;
    camPos = pos2;
    camPos.y += 1000.0f;
    mbCameraMovePos(&camPos, &rot2[0], NULL, zoom1, -1.0f, 1);
    HuPrcVSleep();
    mbCameraMovePos(&pos2, &rot2[1], NULL, zoom2, -1.0f, 120);
    mbCameraCurveTypeSet(1);
    mbWipeFadeIn();
    mbCameraMoveWait();
    mbObjDispSet(guideMdl, TRUE);
    mbGuideFadeIn(lbl_1_bss_18);
    mbAudGuidePlay(0x3B5);
    mbGuideMotionShiftSet(lbl_1_bss_18, 12, TRUE);
    lbl_1_bss_60 = mbWinCreate(2, 0x34002F + messOfs, speaker);
    mbWinPlayerDisable(lbl_1_bss_60, -1);
    mbWinTopPosGet(&winPos);
    winPos.y -= 40.0f;
    mbWinTopPosSet(winPos.x, winPos.y);
    mbWinTopWait();
    lbl_1_bss_60 = -1;
    while (!mbGuideMotionCheck(lbl_1_bss_18)) {
        HuPrcVSleep();
    }
    if (GwSystem.curTime == 0) {
        mbAudFXPlay(0x5FF);
    } else {
        mbAudFXPlay(0x5FE);
    }
    mbObjMotionShiftSet(guideMdl, 6, 0.0f, 8.0f, 0);
    HuPrcSleep(60);
    if (GwSystem.curTime == 0) {
        {
            MBOBJID objId = lbl_1_bss_404.unk40;
            mbObjAttrSet(objId, HU3D_MOTATTR_REV);
        }
        mbObjMotionSpeedSet(lbl_1_bss_404.unk40, 1.0f);
    } else {
        {
            MBOBJID objId = lbl_1_bss_404.unk40;
            mbObjAttrReset(objId, HU3D_MOTATTR_REV);
        }
        mbObjMotionSpeedSet(lbl_1_bss_404.unk40, 1.0f);
    }
    mbAudFXPlay(0x601);
    while (!mbObjMotionEndCheck(lbl_1_bss_404.unk40)) {
        HuPrcVSleep();
    }
    mbObjMotionSpeedSet(lbl_1_bss_404.unk40, 0.0f);
    HuPrcSleep(30);
    mbGuideMotionNextSet(lbl_1_bss_18, 1);
    mbWipeFadeOut();
    mbObjDispSet(guideMdl, FALSE);
    mbCameraRotSet(-35.0f, 0.0f, 0.0f);
    masuId = mbSNpcMasuGet();
    mbMasuPosGet(masuId, &masuPos);
    mbCameraMovePos(&masuPos, NULL, NULL, 3200.0f, -1.0f, 1);
    mbCameraMoveWait();
    mbWipeFadeIn();
    HuPrcSleep(20);
    mbCameraMovePos(NULL, NULL, NULL, 2400.0f, -1.0f, 30);
    mbCameraMoveWait();
    mbSNpcMotWinSet();
    mbAudGuidePlay(0x3B6);
    lbl_1_bss_60 = mbWinCreate(2, 0x340031 + messOfs, speaker);
    mbWinPlayerDisable(lbl_1_bss_60, -1);
    mbWinTopPosGet(&winPos);
    winPos.y -= 40.0f;
    mbWinTopPosSet(winPos.x, winPos.y);
    mbWinTopWait();
    lbl_1_bss_60 = -1;
    mbAudGuidePlay(0x3B6);
    lbl_1_bss_60 = mbWinCreate(2, 0x340033 + messOfs, speaker);
    mbWinPlayerDisable(lbl_1_bss_60, -1);
    mbWinTopPosGet(&winPos);
    winPos.y -= 40.0f;
    mbWinTopPosSet(winPos.x, winPos.y);
    mbWinTopWait();
    lbl_1_bss_60 = -1;
    mbWipeFadeOut();
    mbSNpcMotIdleSet();
    if (GwSystem.curTime == 0) {
        i = 0;
    } else {
        i = 1;
    }
    camPos = lbl_1_data_75C[i];
    camPos.y += 1000.0f;
    mbCameraMovePos(&camPos, &lbl_1_data_774[i][0], NULL, zoom1, -1.0f, 1);
    HuPrcVSleep();
    mbCameraMovePos(&lbl_1_data_75C[i], &lbl_1_data_774[i][1], NULL, zoom3, -1.0f, 180);
    mbCameraCurveTypeSet(1);
    mbWipeFadeIn();
    mbCameraMoveWait();
    mbGuideMotionSet(lbl_1_bss_18, 1, TRUE);
    mbObjPosSetV(guideMdl, &lbl_1_data_75C[i]);
    mbObjDispSet(guideMdl, TRUE);
    mbGuideFadeIn(lbl_1_bss_18);
    mbAudGuidePlay(0x3B5);
    mbGuideMotionShiftSet(lbl_1_bss_18, 12, TRUE);
    lbl_1_bss_60 = mbWinCreate(2, 0x340035 + messOfs, speaker);
    mbWinPlayerDisable(lbl_1_bss_60, -1);
    mbWinTopPosGet(&winPos);
    winPos.y -= 40.0f;
    mbWinTopPosSet(winPos.x, winPos.y);
    mbWinTopWait();
    lbl_1_bss_60 = -1;
    mbWipeFadeOut();
    mbGuideKill(lbl_1_bss_18);
    lbl_1_bss_18 = NULL;
    work->endF = TRUE;
    HuPrcEnd();
}

s8 lbl_1_data_7A8[] = { 12, 10, 22, 7, -1 };

void fn_1_C1CC(void)
{
    int i;
    int playerNo;
    int masuId;
    int speaker;
    int messOfs;
    int linkMasu;
    u32 mAttr;
    int prevMasu;
    HuVecF guidePos[2];
    s16 linkTbl[6];
    HuVecF playerPos;
    s16 guideMdl[2];

    playerNo = GwSystem.turnPlayerNo;
    masuId = GwPlayer[playerNo].masuId;
    mAttr = mbMasuMAttrGet(masuId);
    mbPlayerColSnapSet(FALSE);
    mbStatusDispForceSetAll(TRUE);
    mbev_PlayerColMasu(playerNo, masuId, TRUE);
    mbPlayerRotSet(playerNo, 0.0f, 180.0f, 0.0f);
    mbCameraMovePlayer(playerNo, NULL, NULL, -1.0f, -1.0f, 6);
    mbPlayerColSnapSet(TRUE);
    mbPlayerPosGet(playerNo, &playerPos);
    for (i = 0; i < 2; i++) {
        guidePos[i] = playerPos;
        guidePos[i].x = 200.0 * cos(M_PI * (180.0f * i) / 180.0);
        guidePos[i].x *= -1.0f;
        guidePos[i].y += 200.0f;
        guidePos[i].z -= 200.0f;
        lbl_1_data_0[i] = mbGuideCreate(i, &guidePos[i], NULL, lbl_1_data_7A8, 1.0f, 0);
        mbGuideMotionNextSet(lbl_1_data_0[i], 1);
        guideMdl[i] = mbGuideModelGet(lbl_1_data_0[i]);
    }
    if (GwSystem.curTime == 0) {
        speaker = 6;
        messOfs = 0;
        WipeCreate(1, 130, 60);
        HuPrcSleep(60);
    } else {
        speaker = 7;
        messOfs = 1;
        WipeCreate(1, 131, 60);
        HuPrcSleep(60);
    }
    mbGuideMotionShiftSet(lbl_1_data_0[mbGuideNoGet()], 7, TRUE);
    mbWinCreate(2, 0x340011 + messOfs, speaker);
    mbWinTopWait();
    for (i = 0; i < 2; i++) {
        mbGuideEnd(lbl_1_data_0[i], TRUE);
    }
    mbPlayerRotateStart(playerNo, 0, 15);
    while (!mbPlayerRotateCheck(playerNo)) {
        HuPrcVSleep();
    }
    mbPlayerMotionShiftSet(playerNo, 1, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
    if (mAttr & 0x10000) {
        mbMasuLinkParentGet(masuId, linkTbl);
        linkMasu = linkTbl[0];
        prevMasu = masuId;
        GwPlayer[playerNo].masuIdPrev = prevMasu;
        mbPlayerMasuMoveTo(playerNo, linkMasu, TRUE);
        GwPlayer[playerNo].masuId = linkMasu;
    }
}

s32 lbl_1_data_7B0[6][3] = {
    { 0, 1, 2 },
    { 0, 2, 1 },
    { 1, 0, 2 },
    { 1, 2, 0 },
    { 2, 0, 1 },
    { 2, 1, 0 }
};

void fn_1_C5D0(int mode)
{
    int idx;
    int j;
    int k;
    int perm;
    int base;

    switch (mode) {
        case 2:
            idx = 0;
            for (k = 0; k < 2; k++) {
                perm = mbRandMod(6);
                for (j = 0; j < 3; idx++, j++) {
                    base = k * 3;
                    lbl_1_bss_4B0->unk2[idx] = lbl_1_data_7B0[perm][j];
                    lbl_1_bss_404.unk0[idx].unk4 = lbl_1_bss_48[lbl_1_bss_4B0->unk2[idx] + base];
                    lbl_1_bss_404.unk0[idx].unk0 = lbl_1_bss_30[base + lbl_1_data_7B0[perm][j]];
                }
            }
            break;
        case 0:
            perm = mbRandMod(6);
            for (j = 0, idx = 3; j < 3; j++, idx++) {
                lbl_1_bss_4B0->unk2[idx] = lbl_1_data_7B0[perm][j];
                lbl_1_bss_404.unk0[idx].unk4 = lbl_1_bss_48[lbl_1_bss_4B0->unk2[idx] + 3];
                lbl_1_bss_404.unk0[idx].unk0 = lbl_1_bss_30[lbl_1_data_7B0[perm][j] + 3];
            }
            break;
        case 1:
            perm = mbRandMod(6);
            for (j = 0, idx = 0; j < 3; j++, idx++) {
                lbl_1_bss_4B0->unk2[idx] = lbl_1_data_7B0[perm][j];
                lbl_1_bss_404.unk0[idx].unk4 = lbl_1_bss_48[lbl_1_bss_4B0->unk2[idx]];
                lbl_1_bss_404.unk0[idx].unk0 = lbl_1_bss_30[lbl_1_data_7B0[perm][j]];
            }
            break;
    }
    for (k = 0; k < 6; k++) {
        mbObjPosSetV(lbl_1_bss_404.unk0[k].unk0, &lbl_1_data_C[k]);
    }
}

void fn_1_C92C(void)
{
    int i;
    s16 modelId;
    Mtx mtx;

    modelId = (int)mbObjModelIDGet(lbl_1_bss_404.unk50);
    Hu3DModelObjMtxGet(modelId, "z_sao_ito", mtx);
    for (i = 0; i < 20; i++) {
        lbl_1_bss_7C[i].pos.x = mtx[0][3];
        lbl_1_bss_7C[i].pos.y = mtx[1][3] - 60.0 * i;
        lbl_1_bss_7C[i].pos.z = mtx[2][3];
        lbl_1_bss_7C[i].vel.x = 0.0f;
        lbl_1_bss_7C[i].vel.y = 0.0f;
        lbl_1_bss_7C[i].vel.z = 0.0f;
        lbl_1_bss_7C[i].angle = 0.0f;
    }
    lbl_1_bss_68.x = mtx[0][3];
    lbl_1_bss_68.y = mtx[1][3] - 1140.0;
    lbl_1_bss_68.z = mtx[2][3];
    lbl_1_bss_64 = -1;
}

void fn_1_CAF0(void)
{
    s16 modelId;
    Mtx mtx;

    modelId = (int)mbObjModelIDGet(lbl_1_bss_404.unk50);
    Hu3DModelObjMtxGet(modelId, "z_sao_ito", mtx);
    lbl_1_bss_7C[0].pos.x = mtx[0][3];
    lbl_1_bss_7C[0].pos.y = mtx[1][3];
    lbl_1_bss_7C[0].pos.z = mtx[2][3];
    if (lbl_1_bss_8) {
        lbl_1_bss_68.x = lbl_1_bss_7C[18].pos.x;
        lbl_1_bss_68.y = lbl_1_bss_7C[18].pos.y;
        lbl_1_bss_68.z = lbl_1_bss_7C[18].pos.z;
        mbObjPosSetV(lbl_1_bss_64, &lbl_1_bss_68);
    }
}

void fn_1_CBE8(void)
{
    int i;
    float len;
    float stretch;
    float force;
    HuVecF prev;
    HuVecF dir;

    prev = lbl_1_bss_7C[0].pos;
    for (i = 1; i < 20; i++) {
        lbl_1_bss_7C[i].vel.y -= 65.33333674073221;
        PSVECSubtract(&lbl_1_bss_7C[i].pos, &prev, &dir);
        len = sqrt(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z);
        stretch = len - 60.0;
        force = (300.0f + i) * stretch;
        dir.x /= len;
        dir.y /= len;
        dir.z /= len;
        lbl_1_bss_7C[i].vel.x += 0.016666668f * (-dir.x * force);
        lbl_1_bss_7C[i].vel.y += 0.016666668f * (-dir.y * force);
        lbl_1_bss_7C[i].vel.z += 0.016666668f * (-dir.z * force);
        lbl_1_bss_7C[i].pos.x += 0.016666668f * lbl_1_bss_7C[i].vel.x;
        lbl_1_bss_7C[i].pos.y += 0.016666668f * lbl_1_bss_7C[i].vel.y;
        lbl_1_bss_7C[i].pos.z += 0.016666668f * lbl_1_bss_7C[i].vel.z;
        PSVECSubtract(&lbl_1_bss_7C[i].pos, &prev, &dir);
        len = PSVECMag(&dir);
        PSVECNormalize(&dir, &dir);
        lbl_1_bss_7C[i].pos.x = prev.x + 60.0 * dir.x;
        lbl_1_bss_7C[i].pos.y = prev.y + 60.0 * dir.y;
        lbl_1_bss_7C[i].pos.z = prev.z + 60.0 * dir.z;
        lbl_1_bss_7C[i].vel.x *= 0.92f;
        lbl_1_bss_7C[i].vel.y *= 0.92f;
        lbl_1_bss_7C[i].vel.z *= 0.92f;
        prev = lbl_1_bss_7C[i].pos;
    }
}

void fn_1_D184(void)
{
    W06_CHAIN *chain;
    W06_CHAIN *link;
    int j;
    int i;
    float angA;
    float angB;
    float diff;
    HuVecF dirA;
    HuVecF dirB;

    for (link = &lbl_1_bss_7C[18], j = 18; j >= 0; j--, link--) {
        for (chain = &lbl_1_bss_7C[1], i = 1; i < 20; i++, chain++) {
            chain->pos.x = (chain - 1)->pos.x + 60.0 * cos((chain - 1)->angle);
            chain->pos.y = (chain - 1)->pos.y + 60.0 * sin((chain - 1)->angle);
        }
        PSVECSubtract(&lbl_1_bss_7C[19].pos, &link->pos, &dirA);
        PSVECSubtract(&lbl_1_bss_68, &link->pos, &dirB);
        angA = atan2(dirA.y, dirA.x);
        angB = atan2(dirB.y, dirB.x);
        diff = angB - angA;
        link->angle += diff;
    }
}

void fn_1_D2E4(HU3D_MODEL *modelP, Mtx *mtx)
{
    int i;

    GXLoadPosMtxImm(*mtx, GX_PNMTX0);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetNumTevStages(1);
    GXSetNumTexGens(0);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
    GXSetZMode(GX_TRUE, GX_ALWAYS, GX_TRUE);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT0, GX_DF_CLAMP, GX_AF_SPOT);
    GXSetZCompLoc(GX_FALSE);
    GXSetBlendMode(GX_BM_NONE, GX_BL_ONE, GX_BL_ONE, GX_LO_NOOP);
    GXSetAlphaUpdate(GX_TRUE);
    GXBegin(GX_LINESTRIP, GX_VTXFMT0, 20);
    for (i = 0; i < 20; i++) {
        GXPosition3f32(lbl_1_bss_7C[i].pos.x, lbl_1_bss_7C[i].pos.y, lbl_1_bss_7C[i].pos.z);
        GXColor4u8(255, 255, 255, 255);
    }
}

void fn_1_D4C8(HU3D_MODEL *modelP, MBPARTICLE *particleP, Mtx mtx)
{
    MBPARTICLEDATA *data;
    int i;
    float angle;
    float t;
    HuVecF dir;

    if (particleP->count == 0) {
        data = particleP->data;
        for (i = 0; i < particleP->num; i++, data++) {
            data->time = 1;
            data->aliveF = 50.0f * (0.4f + 0.3f * (0.000015258789f * (frand() & 0xFFFF)));
            angle = 360.0f * (0.000030517578f * (frand() & 0xFFFF) - 1.0f);
            dir.x = sin(M_PI * angle / 180.0);
            dir.z = cos(M_PI * angle / 180.0);
            dir.y = 1.0 + sin(M_PI * (360.0f * (0.000015258789f * (frand() & 0xFFFF))) / 180.0);
            if (dir.y > 1.0f) {
                dir.y -= 2.0f;
            }
            t = 0.5f + 0.5f * dir.y;
            t *= 0.7f;
            PSVECScale(&dir, &data->pos, 100.0f * (0.8f * (0.5f + 0.5f * (0.000015258789f * (frand() & 0xFFFF)))));
            PSVECScale(&dir, &data->vel, 2.0f * (0.7f + 0.3f * (0.000015258789f * (frand() & 0xFFFF))));
            data->rot.z = 360.0f * (0.000015258789f * (frand() & 0xFFFF));
            data->scale = 60.0f + 60.0f * (0.000015258789f * (frand() & 0xFFFF));
            data->color.a = 20.0f + 80.0f * (0.000015258789f * (frand() & 0xFFFF));
            angle = 0.7f * t + 0.3f * (0.000015258789f * (frand() & 0xFFFF));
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

void fn_1_DACC(HU3D_MODEL *modelP, MBPARTICLE *particleP, Mtx mtx)
{
    GXColor colorTbl[5] = {
        { 0xFF, 0xFF, 0xFF, 0xFF },
        { 0xFF, 0xFF, 0x00, 0xFF },
        { 0x80, 0xFF, 0x00, 0xFF },
        { 0x80, 0xFF, 0xFF, 0xFF },
        { 0xFF, 0x80, 0xFF, 0xFF }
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
            data->pos.x = radius * cos(M_PI * angle / 180.0);
            data->pos.y = 0.0f;
            data->pos.z = radius * sin(M_PI * angle / 180.0);
            data->vel.x = cos(M_PI * angle / 180.0) * (3000.0 * (0.5 + sin(M_PI * tilt / 180.0)));
            data->vel.y = sin(M_PI * angle / 180.0) * (3000.0 * (0.5 + sin(M_PI * tilt / 180.0)));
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

void fn_1_E004(BOOL startF)
{
    int i;
    s16 masuId;
    int type;

    if (startF) {
        if (GwSystem.curTime == 0) {
            mbMapSprAdd(14, mbSNpcMasuGet());
        } else {
            mbMapSprAdd(15, mbSNpcMasuGet());
        }
        for (i = 0; i < 6; i++) {
            masuId = mbMasuFind_MAttrIdGet(-1, lbl_1_data_84[i]);
            type = lbl_1_bss_404.unk0[i].unk4;
            switch (type) {
                case 1:
                    mbMapSprAdd(16, masuId);
                    break;
                case 2:
                    mbMapSprAdd(17, masuId);
                    break;
            }
        }
    }
}

HuVecF lbl_1_data_804 = { 0.0f, 380.0f, 4681.0f };
HuVecF lbl_1_data_810 = { -35.0f, 0.0f, 0.0f };
float lbl_1_data_81C = 2400.0f;

void fn_1_E104(void)
{
    mbAudGuidePlay(0x3B8);
    mbWinCreate(2, 0x340026, 6);
    mbWinTopWait();
    mbAudGuidePlay(0x3B8);
    mbWinCreate(2, 0x340027, 6);
    mbWinTopWait();
    mbAudGuidePlay(0x3B8);
    mbWinCreate(2, 0x340028, 6);
    mbWinTopWait();
    mbAudGuidePlay(0x3B8);
    mbWinCreate(2, 0x340029, 6);
    mbWinTopWait();
    mbWipeDissolveFadeOutTime(1);
    mbCameraZoomSet(lbl_1_data_81C);
    mbCameraRotSetV(&lbl_1_data_810);
    mbCameraCenterSetV(&lbl_1_data_804);
    mbWipeDissolveFadeIn();
    mbAudGuidePlay(0x3B8);
    mbWinCreate(2, 0x34002A, 6);
    mbWinTopWait();
    mbAudGuidePlay(0x3B8);
    mbWinCreate(2, 0x34002B, 6);
    mbWinTopWait();
    mbWipeDissolveFadeOutTime(1);
    mbOpeningCameraPosRestore();
    mbWipeDissolveFadeIn();
}

void fn_1_E224(void)
{
    int i;
    int winId;
    s16 npcMasu;
    s16 masuId;
    HuVecF masuPos;
    HuVecF npcPos;

    mbWipeFadeOut();
    for (i = 0; i < 4; i++) {
        mbPlayerMotionShiftSet(i, 1, 0.0f, 1.0f, HU3D_MOTATTR_LOOP);
    }
    mbCameraZoomSet(2400.0f);
    mbCameraRotSet(-35.0f, 0.0f, 0.0f);
    masuId = mbMasuFind_AttrIdGet(-1, 0x8000);
    mbMasuPosGet(masuId, &masuPos);
    npcMasu = mbSNpcMasuGet();
    mbMasuPosGet(npcMasu, &npcPos);
    mbWipeFadeIn();
    HuPrcSleep(10);
    mbAudGuidePlay(0x3B8);
    winId = mbWinCreate(2, 0x34002C, 6);
    mbWinPause(winId);
    mbCameraMovePos(&npcPos, NULL, NULL, 3200.0f, -1.0f, 150);
    mbCameraMoveWait();
    mbWinKill(winId);
    HuPrcSleep(20);
    mbCameraMovePos(NULL, NULL, NULL, 2400.0f, -1.0f, 30);
    mbCameraMoveWait();
    mbSNpcMotWinSet();
    mbAudGuidePlay(0x3B8);
    mbWinCreate(2, 0x34002D, 6);
    mbWinTopWait();
    mbWipeFadeOut();
    mbSNpcMotIdleSet();
    mbOpeningGuidePosRestore();
    mbOpeningCameraPosRestore();
    mbWipeFadeIn();
}

int fn_1_E3EC(int playerNo, int linkNum, s16 *linkTbl, BOOL partyF)
{
    int i;
    int minStep;
    int maxStep;
    int minNo;
    int maxNo;
    s16 npcMasu;
    s16 step[8];

    npcMasu = mbSNpcMasuGet();
    for (i = 0; i < linkNum; i++) {
        step[i] = mbMasuFind_IdStepGet2(linkTbl[i], npcMasu, FALSE, TRUE);
    }
    if (GwSystem.curTime == 0) {
        minStep = 10000;
        minNo = -1;
        for (i = 0; i < linkNum; i++) {
            if (minStep > step[i]) {
                minStep = step[i];
                minNo = i;
            }
        }
        return minNo;
    } else {
        maxStep = -1;
        maxNo = -1;
        for (i = 0; i < linkNum; i++) {
            if (maxStep < step[i]) {
                maxStep = step[i];
                maxNo = i;
            }
        }
        return maxNo;
    }
}
/* @@END@@ */
