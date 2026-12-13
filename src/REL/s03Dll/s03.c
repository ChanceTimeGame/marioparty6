#include "dolphin.h"
#include "humath.h"
#include "datadir_enum.h"
#include "game/audio.h"
#include "game/data.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/memory.h"
#include "game/object.h"
#include "game/process.h"
#include "game/board/audio.h"
#include "game/board/board.h"
#include "game/board/camera.h"
#include "game/board/capevent.h"
#include "game/board/exit.h"
#include "game/board/masu.h"
#include "game/board/math.h"
#include "game/board/object.h"
#include "game/board/opening.h"
#include "game/board/pause.h"
#include "game/board/scroll.h"
#include "game/board/single.h"
#include "game/board/wipe.h"
#define mbPlayerMotionKill mbPlayerMotionKill_proto
#include "game/board/player.h"
#undef mbPlayerMotionKill
/* retail calls it unprototyped (dead result copy after the call) */
int mbPlayerMotionKill();
#include "string.h"
#include "math.h"

#define CAP_RANDF() (0.0000000037252903f*mbRandMod(0x10000000))

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

/* lbl_1_bss_4->chain: one chain link */
typedef struct S03Chain_s {
    /* 0x00 */ s32 objId;
    /* 0x04 */ s32 no;
    /* 0x08 */ HuVecF pos;
    /* 0x14 */ HuVecF posPrev;
    /* 0x20 */ HuVecF rot;
    /* 0x2C */ HuVecF rotPrev;
    /* 0x38 */ HuVecF rotBase;
    /* 0x44 */ HuVecF top;
    /* 0x50 */ HuVecF bottom;
} S03_CHAIN; /* size 0x5C */

#define S03_CHAIN_NUM 1

/* lbl_1_bss_4: the board's objects and the cage event's state */
typedef struct S03Work_s {
    /* 0x00 */ s16 mapObj;
    /* 0x02 */ s16 gateObj[2];
    /* 0x06 */ s16 koopaObj;
    /* 0x08 */ s16 chainObj;
    /* 0x0A */ s16 cageObj;
    /* 0x0C */ s16 cageBaseObj;
    /* 0x0E */ s16 trapObj;
    /* 0x10 */ HuVecF cageHookPos; /* "ch_h1" */
    /* 0x1C */ HuVecF cageChainPos; /* "kusari_h2" */
    /* 0x28 */ s32 playerNo; /* the caged player, -1 for none */
    /* 0x2C */ s32 playerOfsF;
    /* 0x30 */ s32 swingMode;
    /* 0x34 */ HuVecF swingAngle;
    /* 0x40 */ HuVecF swingAmp;
    /* 0x4C */ HuVecF chainHookPos; /* "kusari_h1" */
    /* 0x58 */ OMOBJ *walkObj;
    /* 0x5C */ S03_CHAIN *chain;
    /* 0x60 */ float chainRotY;
    /* 0x64 */ HuVecF playerOfs;
    /* 0x70 */ u32 unk70;
} S03_WORK; /* size 0x74 */

/* lbl_1_bss_0->data: the player blown away by the trap */
typedef struct S03Blow_s {
    /* 0x00 */ s32 playerNo;
    /* 0x04 */ s32 time;
    /* 0x08 */ s32 maxTime;
    /* 0x0C */ s32 motTime;
    /* 0x10 */ HuVecF p0;
    /* 0x1C */ HuVecF p1;
    /* 0x28 */ HuVecF p2;
} S03_BLOW; /* size 0x34 */

void ObjectSetup(void);
void fn_1_F4(void);
void fn_1_5EC(void);
void fn_1_5F0(OMOBJ *obj);
void fn_1_634(void);
int fn_1_638(int playerNo, s16 masuId);
int fn_1_69C(int playerNo, s16 masuId);
int fn_1_6CC(int playerNo, s16 masuId);
void fn_1_728(void);
void fn_1_764(void);
void fn_1_768(BOOL startF);
void fn_1_76C(int playerNo, s16 masuId);
void fn_1_1238(OMOBJ *obj);
void fn_1_1450(int playerNo, s16 masuId);
void fn_1_22F8(OMOBJ *obj);
void fn_1_2670(void);
void fn_1_2858(HuVecF *pos, HuVecF *out);
void fn_1_2A20(OMOBJ *obj);

/* .bss is laid out in reverse definition order */
void *lbl_1_bss_78;
S03_WORK lbl_1_bss_4;
OMOBJ *lbl_1_bss_0;

HuVecF lbl_1_data_0 = { 327.0f, 5221.0f, 320.0f };
HuVecF lbl_1_data_C = { 0.0f, 0.0f, 300.0f };
HuVecF lbl_1_data_18[2] = {
    { 0.0f, 4500.0f, 636.0f },
    { 0.0f, 2500.0f, 636.0f }
};
HuVecF lbl_1_data_30 = { -51.0f, 0.0f, 0.0f };
HuVecF lbl_1_data_3C = { 1.0f, 7419.0f, 3655.0f };
float lbl_1_data_48 = 3898.0f;

int _prolog(void)
{
    const VoidFunc *ctors = _ctors;
    while (*ctors != 0) {
        (**ctors)();
        ctors++;
    }
    ObjectSetup();
    return 0;
}

void _epilog(void)
{
    const VoidFunc *dtors = _dtors;
    while (*dtors != 0) {
        (**dtors)();
        dtors++;
    }
}

void ObjectSetup(void)
{
    GwSystem.partyF = FALSE;
    mbObjectSetup(8, fn_1_F4, fn_1_5EC);
}

void fn_1_F4(void)
{
    int boardNo;
    char name[16];
    int motTbl[16];
    Mtx mtx;
    int i;
    int objId;
    int hookObjId;
    S03_WORK *work;

    work = &lbl_1_bss_4;
    boardNo = mbBoardNoGet();
    HuAudSndGrpSetSet(29);
    lbl_1_bss_78 = GwSystem.boardWork;
    mbMasuInit(DATANUM(DATA_s03, 0));
    memset(work, 0, 0x70);
    work->walkObj = NULL;
    work->chain = NULL;
    work->mapObj = mbObjCreate(DATANUM(DATA_s03, 2), NULL, FALSE);
    mbObjAttrSet(work->mapObj, 0x40000001);
    mbScrollInit(DATANUM(DATA_s03, 1));
    mbLightFuncSet(fn_1_728, fn_1_764);
    if (mbSaveNewF) {
        memset(lbl_1_bss_78, 0, 8);
    }
    objId = mbObjCreate(DATANUM(DATA_s03, 4), NULL, FALSE);
    mbObjMotionSpeedSet(objId, 0.5f);
    mbObjAttrSet(objId, 0x40000001);
    objId = mbObjCreate(DATANUM(DATA_s03, 5), NULL, FALSE);
    mbObjAttrSet(objId, 0x40000041);
    objId = mbObjCreate(DATANUM(DATA_s03, 6), NULL, FALSE);
    mbObjLayerSet(objId, 3);
    hookObjId = mbObjCreate(DATANUM(DATA_s03, 12), NULL, FALSE);
    mbObjAttrSet(hookObjId, 0x40000001);
    mbObjLayerSet(hookObjId, 3);
    mbObjScaleSet(hookObjId, 1.5f, 1.5f, 1.5f);
    for (i = 0; i < 10; i++) {
        sprintf(name, "b_h%d", i + 1);
        mbObjHookSet(objId, name, hookObjId);
    }
    for (i = 0; i < 2; i++) {
        objId = mbObjCreate(DATANUM(DATA_s03, 7), NULL, TRUE);
        work->gateObj[i] = objId;
        mbObjPosSetV(objId, &lbl_1_data_18[i]);
        mbObjMotionSpeedSet(objId, 0.0f);
    }
    motTbl[0] = DATANUM(DATA_s03, 14);
    motTbl[1] = DATANUM(DATA_s03, 15);
    motTbl[2] = -1;
    objId = mbObjCreate(DATANUM(DATA_s03, 13), motTbl, FALSE);
    work->trapObj = objId;
    mbObjDispSet(objId, FALSE);
    objId = mbObjCreate(DATANUM(DATA_s03, 11), NULL, FALSE);
    work->chainObj = objId;
    mbObjAttrSet(objId, 0x40000001);
    mbObjDispSet(objId, FALSE);
    Hu3DMotionCalc(mbObjModelIDGet(objId));
    Hu3DModelObjMtxGet(mbObjModelIDGet(objId), "kusari_h1", mtx);
    work->chainHookPos.x = mtx[0][3];
    work->chainHookPos.y = mtx[1][3];
    work->chainHookPos.z = mtx[2][3];
    objId = mbObjCreate(DATANUM(DATA_s03, 8), NULL, FALSE);
    work->cageBaseObj = objId;
    mbObjPosSetV(objId, &lbl_1_data_0);
    objId = mbObjCreate(DATANUM(DATA_s03, 9), NULL, FALSE);
    work->cageObj = objId;
    mbObjDispSet(objId, FALSE);
    Hu3DMotionCalc(mbObjModelIDGet(work->cageObj));
    Hu3DModelObjMtxGet(mbObjModelIDGet(work->cageObj), "ch_h1", mtx);
    work->cageHookPos.x = mtx[0][3];
    work->cageHookPos.y = mtx[1][3];
    work->cageHookPos.z = mtx[2][3];
    Hu3DModelObjMtxGet(mbObjModelIDGet(work->cageObj), "kusari_h2", mtx);
    work->cageChainPos.x = mtx[0][3];
    work->cageChainPos.y = mtx[1][3];
    work->cageChainPos.z = mtx[2][3];
    work->playerNo = -1;
    work->playerOfsF = 0;
    work->swingMode = 0;
    work->swingAngle.x = work->swingAngle.y = work->swingAngle.z = 0.0f;
    work->swingAmp.x = work->swingAmp.y = work->swingAmp.z = 5.0f;
    fn_1_2670();
    mbev_MasuMoveEndSet(fn_1_69C);
    mbev_MasuMoveStartSet(fn_1_638);
    mbev_MasuHatenaSet(fn_1_6CC);
    mbMapCameraSet(NULL, &lbl_1_data_C, 9800.0f);
    mbMapHookSet(fn_1_768);
    mbOpeningInstHookSet(fn_1_634);
    omAddObjEx(mbObjMan, 0x200C, 0, 0, -1, fn_1_5F0);
    HuDataDirClose(DATANUM(DATA_s03, 0));
    mbOpeningViewSet(&lbl_1_data_30, &lbl_1_data_3C, lbl_1_data_48);
}

void fn_1_5EC(void)
{
}

void fn_1_5F0(OMOBJ *obj)
{
    if (mbExitCheck()) {
        omDelObjEx(mbObjMan, obj);
        return;
    }
}

void fn_1_634(void)
{
}

int fn_1_638(int playerNo, s16 masuId)
{
    u32 mAttr = mbMasuMAttrGet(masuId);
    if (mAttr & 2) {
        mbPauseDisableSet(TRUE);
        fn_1_1450(playerNo, masuId);
    }
    return 0;
}

int fn_1_69C(int playerNo, s16 masuId)
{
    u32 mAttr = mbMasuMAttrGet(masuId);
    return 0;
}

int fn_1_6CC(int playerNo, s16 masuId)
{
    u32 mAttr = mbMasuMAttrGet(masuId);
    if (mAttr & 1) {
        fn_1_76C(playerNo, masuId);
    }
    return 0;
}

void fn_1_728(void)
{
    S03_WORK *work = &lbl_1_bss_4;
    Hu3DModelLightInfoSet(mbObjModelIDGet(work->mapObj), 1);
}

void fn_1_764(void)
{
}

void fn_1_768(BOOL startF)
{
}

void fn_1_76C(int playerNo, s16 masuId)
{
    Mtx mtx;
    Mtx rotX;
    Mtx rotY;
    HuVecF playerPos;
    HuVecF pos;
    HuVecF posA;
    HuVecF posB;
    HuVecF rot;
    HuVecF scale;
    GXColor color = { 255, 255, 127, 255 };
    float t;
    int i;
    int side;
    OMOBJ *ringEff;
    int masuNo;
    int linkMasu;
    int destMasu;
    void *explodeEff;
    S03_WORK *work;
    S03_BLOW *blow;

    work = &lbl_1_bss_4;
    ringEff = mbev_CapEffRingHitCreate();
    mbObjPosGet(work->gateObj[0], &posA);
    mbObjPosGet(work->gateObj[1], &posB);
    mbMasuPosGet(masuId, &pos);
    VECSubtract(&posA, &pos, &posA);
    VECSubtract(&posB, &pos, &posB);
    if (fabs(posA.y) < fabs(posB.y)) {
        side = 0;
    } else {
        side = 1;
    }
    masuNo = masuId;
    linkMasu = mbMasuAttrFindLink(masuNo, 0x2000);
    mbMasuPosGet(masuNo, &posA);
    mbMasuPosGet(linkMasu, &posB);
    mbObjPosSetV(work->trapObj, &posB);
    mbObjDispSet(work->trapObj, TRUE);
    mbObjMotionSet(work->trapObj, 1, 0x40000001);
    for (i = 1; i < mbMasuNumGet(); i++) {
        if (mbMasuAttrGet(i) & 0x8000) {
            break;
        }
    }
    destMasu = i;
    omVibrate(playerNo, 20, 4, 4);
    mbPlayerMotionShiftSet(playerNo, 1, 0.0f, 8.0f, 0x40000001);
    pos.x = pos.z = 0.0f;
    pos.y = 100.0f;
    mbCameraMovePlayer(playerNo, NULL, &pos, 1200.0f, -1.0f, 30);
    mbCameraMoveWait();
    mbAudFXPlay(0x612);
    mbObjMotionTimeSet(work->gateObj[side], 0.0f);
    mbObjMotionSpeedSet(work->gateObj[side], 1.0f);
    mbPlayerRotateStart(playerNo, 180, 15);
    HuPrcSleep(10);
    mbAudFXPlay(1001);
    mbObjMotionShiftSet(work->trapObj, 2, 0.0f, 8.0f, 0x40000001);
    for (i = 1; i <= 30.0f; i++) {
        t = i / 30.0f;
        mbev_CapVecChase(t, &posB, &posA, &pos);
        pos.y += 0.5 * (100.0 * HuSin(180.0f * t));
        mbObjPosSetV(work->trapObj, &pos);
        if (i == 6 || i == 12 || i == 18 || i == 24) {
            mbAudFXPlay(0x613);
        }
        if (i == 24) {
            lbl_1_bss_0 = omAddObjEx(mbObjMan, 0x200C, 0, 0, -1, fn_1_1238);
            mbPlayerMotionSet(playerNo, 9, 0);
            blow = lbl_1_bss_0->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(S03_BLOW), HU_MEMNUM_OVL);
            memset(blow, 0, sizeof(S03_BLOW));
            blow->playerNo = playerNo;
            blow->time = 0;
            blow->maxTime = 90;
            blow->motTime = 30;
            blow->p0 = posA;
            blow->p1.x = blow->p0.x;
            blow->p1.y = 1700.0f + blow->p0.y;
            blow->p1.z = 700.0f + blow->p0.z;
            blow->p2.x = blow->p0.x;
            blow->p2.y = blow->p0.y - 1000.0f;
            blow->p2.z = 1400.0f + blow->p0.z;
            pos.x = posA.x;
            pos.y = 100.0f + posA.y;
            pos.z = 120.00001f + posA.z;
            rot.x = rot.y = rot.z = 0.0f;
            scale.x = 0.5f;
            scale.y = 3.0f;
            scale.z = 100.0f * (1.0f + (0.25f * CAP_RANDF()));
            mbev_CapEffRingAdd(ringEff, pos, rot, scale, 1, 18, 2, color);
            mbAudFXPlay(0x614);
            omVibrate(playerNo, 20, 7, 3);
        }
        HuPrcVSleep();
    }
    mbObjMotionShiftSet(work->trapObj, 1, 0.0f, 8.0f, 0x40000001);
    while (lbl_1_bss_0 != NULL) {
        HuPrcVSleep();
    }
    mbWipeDissolveFadeOutTime(1);
    pos.x = pos.z = 0.0f;
    pos.y = 100.0f;
    mbCameraMoveMasu(destMasu, NULL, &pos, 1200.0f, -1.0f, -1);
    mbCameraMoveWait();
    mbMasuPosGet(destMasu, &posA);
    posB.x = posA.x;
    posB.y = 800.0f + posA.y;
    posB.z = posA.z - 200.0f;
    mbWipeDissolveFadeInTime(30);
    mbPlayerDispSet(playerNo, TRUE);
    for (i = 1; i < 30.0f; i++) {
        t = i / 30.0f;
        t = HuCos(90.0f * t);
        mbev_CapVecChase(t, &posA, &posB, &pos);
        mbPlayerPosSetV(playerNo, &pos);
        PSMTXRotRad(rotX, 'X', M_PI);
        MTXRotDeg(rotY, 'Y', 720.0f * t);
        PSMTXConcat(rotX, rotY, rotX);
        mbPlayerMtxSet(playerNo, (Mtx *)rotX);
        HuPrcVSleep();
    }
    omVibrate(playerNo, 20, 20, 0);
    mbAudFXPlay(0x3E3);
    explodeEff = mbev_CapEffExplodeCreate();
    mbMasuPosGet(destMasu, &posA);
    mbev_CapEffDustHeavyAdd(explodeEff, posA);
    mbMasuPosGet(destMasu, &playerPos);
    mbPlayerPosSetV(playerNo, &playerPos);
    mbPlayerRotSet(playerNo, 0.0f, 0.0f, 0.0f);
    PSMTXIdentity(mtx);
    mbPlayerMtxSet(playerNo, (Mtx *)mtx);
    GwPlayer[playerNo].masuId = destMasu;
    HuPrcSleep(30);
    while (mbev_CapEffExplodeAnimGet(explodeEff) > 0) {
        HuPrcVSleep();
    }
    mbev_CapEffExplodeKill(explodeEff);
    mbWipeFadeOut();
    mbMasuPosGet(destMasu, &playerPos);
    mbPlayerPosSetV(playerNo, &playerPos);
    mbPlayerRotSet(playerNo, 0.0f, 0.0f, 0.0f);
    PSMTXIdentity(mtx);
    mbPlayerMtxSet(playerNo, (Mtx *)mtx);
    GwPlayer[playerNo].masuId = destMasu;
    mbPlayerDispSet(playerNo, TRUE);
    mbObjMotionTimeSet(work->gateObj[side], 0.0f);
    mbObjMotionSpeedSet(work->gateObj[side], 0.0f);
    mbObjDispSet(work->trapObj, FALSE);
    mbev_CapEffRingKill(ringEff);
}

void fn_1_1238(OMOBJ *obj)
{
    HuVecF pos;
    Mtx rotX;
    Mtx rotY;
    float t;
    S03_BLOW *blow;

    blow = obj->data;
    if (mbExitCheck() || blow->time >= blow->maxTime) {
        lbl_1_bss_0 = NULL;
        omDelObjEx(mbObjMan, obj);
        return;
    }
    t = (float)++blow->time / blow->maxTime;
    mbev_CapBezierGetV(t, (float *)&blow->p0, (float *)&blow->p1, (float *)&blow->p2, (float *)&pos);
    mbPlayerPosSetV(blow->playerNo, &pos);
    MTXRotDeg(rotX, 'X', 180.0 * -HuSin(90.0f * t));
    MTXRotDeg(rotY, 'Y', 720.0f * t);
    PSMTXConcat(rotX, rotY, rotX);
    mbPlayerMtxSet(blow->playerNo, (Mtx *)rotX);
    if (blow->time == blow->motTime) {
        mbPlayerMotionShiftSet(blow->playerNo, 6, 0.0f, 8.0f, 0x40000001);
    }
    if (t >= 1.0f) {
        mbPlayerDispSet(blow->playerNo, FALSE);
    }
}

HuVecF lbl_1_data_6C[2] = {
    { -15.0f, 0.0f, 0.0f },
    { -90.0f, 0.0f, 0.0f }
};

void fn_1_1450(int playerNo, s16 masuId)
{
    int motId[16];
    HuVecF start;
    HuVecF end;
    HuVecF pos;
    HuVecF dir;
    HuVecF cagePos;
    HuVecF chainPos;
    HuVecF p0;
    HuVecF p1;
    HuVecF p2;
    float tmp;
    float t;
    float s;
    float angle;
    int i;
    s32 statId;
    int startMasu;
    void *explodeEff;
    OMOBJ *obj;
    S03_WORK *work;

    work = &lbl_1_bss_4;
    if (GwPlayer[playerNo].charNo == 2 || GwPlayer[playerNo].charNo == 5) {
        motId[0] = mbPlayerMotionCreate(playerNo, 0x93004D);
    } else {
        motId[0] = mbPlayerMotionCreate(playerNo, 0x930012);
    }
    motId[1] = mbPlayerMotionCreate(playerNo, 0x93002C);
    motId[2] = mbPlayerMotionCreate(playerNo, 0x930023);
    motId[3] = mbPlayerMotionCreate(playerNo, 0x930039);
    mbMoveNumDispSet(playerNo, FALSE);
    mbCameraMovePlayer(playerNo, &lbl_1_data_6C[0], NULL, 900.0f, -1.0f, 120);
    startMasu = GwPlayer[playerNo].masuId;
    mbMasuPosGet(startMasu, &start);
    mbMasuPosGet(masuId, &end);
    VECSubtract(&end, &start, &dir);
    angle = HuAtan(dir.x, dir.z);
    mbPlayerRotYSet(playerNo, angle);
    mbPlayerMotionShiftSet(playerNo, 2, 0.0f, 8.0f, 0x40000001);
    for (i = 0; i <= 60U; i++) {
        s = 0.4f * (i / 60.0f);
        pos.x = start.x + s * dir.x;
        pos.y = start.y;
        pos.z = start.z + s * dir.z;
        mbPlayerPosSetV(playerNo, &pos);
        if (i == 0 || i == 30 || i == 60 || i == 90 || i == 120) {
            omVibrate(playerNo, 20, 7, 3);
        }
        HuPrcVSleep();
    }
    mbPlayerMotionShiftSet(playerNo, 4, 0.0f, 8.0f, 0);
    for (i = 0; i <= 30U; i++) {
        t = i / 30.0f;
        s = 0.4f + 0.4f * t;
        pos.x = start.x + s * dir.x;
        pos.y = start.y + t * dir.y + 2.0f * (100.0 * HuSin(180.0f * t));
        pos.z = start.z + s * dir.z;
        mbPlayerPosSetV(playerNo, &pos);
        if (i == 20) {
            mbPlayerMotionShiftSet(playerNo, 5, 0.0f, 8.0f, 0);
        }
        if (i == 0 || i == 30 || i == 60 || i == 90 || i == 120) {
            omVibrate(playerNo, 20, 7, 3);
        }
        HuPrcVSleep();
    }
    mbPlayerMotionShiftSet(playerNo, 2, 0.0f, 8.0f, 0x40000001);
    for (i = 0; i <= 30U; i++) {
        t = i / 30.0f;
        s = 0.8f + 0.2f * t;
        pos.x = start.x + s * dir.x;
        pos.y = start.y + dir.y;
        pos.z = start.z + s * dir.z;
        mbPlayerPosSetV(playerNo, &pos);
        if (i == 0 || i == 30 || i == 60 || i == 90 || i == 120) {
            omVibrate(playerNo, 20, 7, 3);
        }
        HuPrcVSleep();
    }
    mbPlayerMotionShiftSet(playerNo, motId[1], 0.0f, 8.0f, 0x40000001);
    HuPrcSleep(120);
    mbCameraMoveWait();
    mbObjDispSet(work->cageObj, TRUE);
    for (i = 1; i <= 30U; i++) {
        s = i / 30.0f;
        cagePos = lbl_1_data_0;
        cagePos.y += 5.0f * (100.0 * HuCos(90.0f * s));
        VECSubtract(&cagePos, &work->cageHookPos, &cagePos);
        mbObjPosSetV(work->cageObj, &cagePos);
        HuPrcVSleep();
    }
    mbObjHookSet(work->cageObj, "ch_h1", work->cageBaseObj);
    mbAudFXPlay(0x615);
    explodeEff = mbev_CapEffExplodeCreate();
    mbev_CapEffDustHeavyAdd(explodeEff, end);
    omVibrate(playerNo, 20, 20, 0);
    mbev_CapPlayerMotShiftWait(playerNo, 9, 0, TRUE);
    mbCameraFocusObjSet(-1);
    mbPlayerMotionShiftSet(playerNo, motId[2], 0.0f, 8.0f, 0x40000001);
    obj = omAddObjEx(mbObjMan, 0x200C, 0, 0, -1, fn_1_22F8);
    work->walkObj = obj;
    obj->work[0] = playerNo;
    obj->work[1] = 0;
    obj->work[2] = 0;
    obj->work[3] = 0;
    obj->trans.x = obj->scale.x = end.x;
    obj->trans.y = obj->scale.y = end.y;
    obj->trans.z = obj->scale.z = end.z;
    obj->rot.x = 0.0f;
    obj->rot.y = angle;
    obj->rot.z = 0.0f;
    statId = mbBGRead(DATANUM(DATA_capsulechar1, 0));
    HuPrcSleep(180);
    mbBGReadWait(statId);
    work->koopaObj = mbObjCreate(DATANUM(DATA_capsulechar1, 0), NULL, FALSE);
    mbObjDispSet(work->koopaObj, FALSE);
    HuPrcVSleep();
    mbObjMotionCreate(work->koopaObj, DATANUM(DATA_capsulechar1, 1));
    HuPrcVSleep();
    mbObjMotionCreate(work->koopaObj, DATANUM(DATA_capsulechar1, 3));
    HuPrcVSleep();
    HuDataDirClose(DATANUM(DATA_capsulechar1, 0));
    mbObjMotionSet(work->koopaObj, 1, 0x40000001);
    mbObjHookSet(work->chainObj, "koopa_h", work->koopaObj);
    mbObjPosGet(work->cageObj, &cagePos);
    fn_1_2858(&cagePos, &chainPos);
    mbObjPosSetV(work->chainObj, &chainPos);
    mbObjDispSet(work->chainObj, TRUE);
    mbObjDispSet(work->koopaObj, TRUE);
    obj->work[2] = 1;
    while (work->walkObj) {
        HuPrcVSleep();
    }
    mbPlayerRotateStart(playerNo, 0, 15);
    while (!mbPlayerRotateCheck(playerNo)) {
        HuPrcVSleep();
    }
    mbPlayerMotionShiftSet(playerNo, motId[3], 0.0f, 8.0f, 0x40000001);
    HuPrcSleep(60);
    mbAudFXPlay(0x616);
    cagePos.x = cagePos.z = 0.0f;
    cagePos.y = 600.0f;
    mbCameraMoveMasu(masuId, &lbl_1_data_6C[0], &cagePos, 3000.0f, -1.0f, 90);
    work->playerNo = playerNo;
    HuPrcSleep(30);
    mbAudFXDelaySet(30);
    mbAudFXPlay(0x3CB);
    mbev_CapPlayerMotShiftSet(work->koopaObj, 2, 0, TRUE);
    mbObjMotionShiftSet(work->koopaObj, 1, 0.0f, 8.0f, 0x40000001);
    mbPlayerMotionShiftSet(playerNo, motId[0], 0.0f, 8.0f, 0);
    omVibrate(playerNo, 20, 7, 3);
    work->swingMode++;
    for (i = 1; i < 60U; i++) {
        t = i / 60.0f;
        cagePos.x = chainPos.x;
        cagePos.y = chainPos.y + 2.0f * (100.0 * HuSin(90.0f * t));
        cagePos.z = chainPos.z;
        mbObjPosSetV(work->chainObj, &cagePos);
        HuPrcVSleep();
    }
    mbObjPosGet(work->chainObj, &chainPos);
    for (i = 1; i < 120U; i++) {
        t = i / 120.0f;
        cagePos.x = chainPos.x;
        cagePos.y = chainPos.y + 0.1f * (100.0 * HuSin(720.0f * t));
        cagePos.z = chainPos.z;
        mbObjPosSetV(work->chainObj, &cagePos);
        mbObjRotSet(work->chainObj, 0.0f, 180.0 * HuSin(90.0f * t), 0.0f);
        HuPrcVSleep();
    }
    mbObjPosGet(work->chainObj, &p0);
    p1.x = 1500.0f + p0.x;
    p1.y = p0.y;
    p1.z = p0.z;
    p2.x = p0.x;
    p2.y = p0.y - 500.0f;
    p2.z = p0.z - 3000.0f;
    work->swingMode++;
    omVibrate(playerNo, 240, 4, 4);
    for (i = 1; i < 240U; i++) {
        t = i / 240.0f;
        tmp = i / 120.0f;
        s = HuSin(90.0f * (t * t));
        mbev_CapBezierGetV(s, (float *)&p0, (float *)&p1, (float *)&p2, (float *)&chainPos);
        chainPos.y += 0.1f * (100.0 * HuSin(720.0f * t));
        mbObjPosSetV(work->chainObj, &chainPos);
        if (i == 120) {
            mbWipeSpecialCreate(1, 6, 120);
        }
        if (i == 180) {
            mbMusFadeOutSpeed(0, 1000);
            mbMusFadeOutSpeed(1, 1000);
        }
        HuPrcVSleep();
    }
    mbWipeSpecialWait();
    mbWipeFadeOutTime(1);
    mbWipeSpecialKill();
    for (i = 0; i < 4; i++) {
        mbPlayerMotionKill(playerNo, motId[i]);
    }
    mbev_CapEffExplodeKill(explodeEff);
    mbSingleReturnWrite();
}

void fn_1_22F8(OMOBJ *obj)
{
    HuVecF base;
    HuVecF pos;
    HuVecF target;
    HuVecF dir;
    HuVecF rot;
    float angle;
    float diff;
    float speed;
    int playerNo;
    S03_WORK *work;

    work = &lbl_1_bss_4;
    if (mbExitCheck() || obj->work[3]) {
        work->walkObj = NULL;
        omDelObjEx(mbObjMan, obj);
        return;
    }
    playerNo = obj->work[0];
    mbPlayerPosGet(playerNo, &pos);
    target.x = obj->trans.x;
    target.y = obj->trans.y;
    target.z = obj->trans.z;
    base.x = obj->scale.x;
    base.y = obj->scale.y;
    base.z = obj->scale.z;
    VECSubtract(&target, &pos, &dir);
    if (VECMag(&dir) < 10.0f) {
        switch (obj->work[2]) {
            case 0:
                obj->trans.x = base.x + (100.0f * (-0.5f + CAP_RANDF()));
                obj->trans.y = base.y;
                obj->trans.z = base.z + (100.0f * (-0.5f + CAP_RANDF()));
                break;
            case 1:
                obj->trans.x = base.x;
                obj->trans.y = base.y;
                obj->trans.z = base.z;
                obj->work[2]++;
                break;
            case 2:
                obj->work[3] = 1;
                break;
        }
        target.x = obj->trans.x;
        target.y = obj->trans.y;
        target.z = obj->trans.z;
        VECSubtract(&target, &pos, &dir);
    }
    mbPlayerRotGet(playerNo, &rot);
    angle = HuAtan(dir.x, dir.z);
    diff = mbev_CapAngleWrap(angle, rot.y);
    speed = 10.0 * (1.0 - (fabs(diff) / 180.0));
    rot.y = mbev_CapAngleLerp(angle, rot.y, 10.0f);
    if (VECMag(&dir) > 0.0f) {
        VECNormalize(&dir, &dir);
    }
    VECScale(&dir, &dir, speed);
    VECAdd(&pos, &dir, &pos);
    mbPlayerPosSetV(playerNo, &pos);
    mbPlayerRotSetV(playerNo, &rot);
}

void fn_1_2670(void)
{
    S03_WORK *work;
    S03_CHAIN *chain;
    S03_CHAIN *mem;
    int i;

    work = &lbl_1_bss_4;
    mem = HuMemDirectMallocNum(HEAP_HEAP, sizeof(S03_CHAIN) * S03_CHAIN_NUM, HU_MEMNUM_OVL);
    work->chain = mem;
    chain = mem;
    memset(work->chain, 0, sizeof(S03_CHAIN) * S03_CHAIN_NUM);
    for (i = 0; i < S03_CHAIN_NUM; i++, chain++) {
        chain->objId = mbObjCreate(DATANUM(DATA_s03, 10), NULL, TRUE);
        mbObjDispSet(chain->objId, FALSE);
        chain->no = i;
        chain->pos.x = chain->pos.y = chain->pos.z = 0.0f;
        chain->posPrev = chain->pos;
        chain->rotBase.x = chain->rotBase.z = 0.0f;
        chain->rotBase.y = 90.0f * (i + 1);
        chain->rot = chain->rotBase;
        chain->rotPrev = chain->rotBase;
        chain->top = chain->pos;
        chain->bottom = chain->pos;
    }
    work->chainRotY = 90.0f * (4 - (i % 4));
}

void fn_1_2858(HuVecF *pos, HuVecF *out)
{
    S03_WORK *work;
    S03_CHAIN *chain;
    int i;

    work = &lbl_1_bss_4;
    chain = work->chain;
    for (i = 0; i < S03_CHAIN_NUM; i++) {
        chain = &work->chain[S03_CHAIN_NUM - 1 - i];
        chain->pos = *pos;
        chain->pos.y += -25.0f + (50.0f * (i + 1));
        chain->posPrev = chain->pos;
        chain->top = chain->pos;
        chain->top.y += 25.0f;
        chain->bottom = chain->pos;
        chain->bottom.y -= 25.0f;
        mbObjDispSet(chain->objId, TRUE);
        mbObjPosSetV(chain->objId, &chain->pos);
        mbObjRotSetV(chain->objId, &chain->rot);
    }
    *out = chain->top;
    VECSubtract(out, &work->chainHookPos, out);
    omAddObjEx(mbObjMan, 0x200C, 0, 0, -1, fn_1_2A20);
}

HuVecF lbl_1_data_8C[2] = {
    { 0.0f, -25.0f, 0.0f },
    { 0.0f, 50.0f, 0.0f }
};

void fn_1_2A20(OMOBJ *obj)
{
    Mtx mtx;
    HuVecF objPos;
    HuVecF basePos;
    HuVecF rot;
    HuVecF ofs;
    HuVecF playerPos;
    HuVecF pos;
    HuVecF rot2;
    int i;
    S03_CHAIN *chain;
    S03_WORK *work;

    work = &lbl_1_bss_4;
    chain = work->chain;
    mbObjPosGet(work->chainObj, &objPos);
    VECAdd(&objPos, &work->chainHookPos, &basePos);
    mbObjRotGet(work->chainObj, &rot);
    switch (work->swingMode) {
        case 0:
            break;
        case 1:
            if ((work->swingAngle.y += 3.0f * CAP_RANDF()) > 360.0f) {
                work->swingAngle.y -= 360.0f;
            }
            rot.y += work->swingAmp.y * HuSin(work->swingAngle.y);
            if ((work->swingAngle.z += 3.0f + (2.0f * CAP_RANDF())) > 360.0f) {
                work->swingAngle.z -= 360.0f;
            }
            rot.z += work->swingAmp.z * HuSin(work->swingAngle.z);
            break;
        case 2:
            work->swingAmp.x += 0.05f;
            work->swingAmp.y += 0.05f;
            work->swingAmp.z += 0.05f;
            if ((work->swingAngle.x += 3.0f + (2.0f * CAP_RANDF())) > 360.0f) {
                work->swingAngle.x -= 360.0f;
            }
            rot.x += work->swingAmp.x * HuSin(work->swingAngle.x);
            if ((work->swingAngle.y += 3.0f * CAP_RANDF()) > 360.0f) {
                work->swingAngle.y -= 360.0f;
            }
            rot.y += work->swingAmp.y * HuSin(work->swingAngle.y);
            if ((work->swingAngle.z += 3.0f + (2.0f * CAP_RANDF())) > 360.0f) {
                work->swingAngle.z -= 360.0f;
            }
            rot.z += work->swingAmp.z * HuSin(work->swingAngle.z);
            break;
    }
    pos = basePos;
    pos.y += 25.0f;
    rot2 = rot;
    for (i = 0; i < S03_CHAIN_NUM; i++, chain++) {
        VECAdd(&rot2, &chain->rotBase, &chain->rot);
        mtxRot(mtx, rot2.x, rot2.y, rot2.z);
        PSMTXMultVec(mtx, &lbl_1_data_8C[0], &ofs);
        chain->top = pos;
        VECAdd(&pos, &ofs, &chain->pos);
        VECAdd(&chain->pos, &ofs, &pos);
        chain->bottom = pos;
        mbObjPosSetV(chain->objId, &chain->pos);
        mbObjRotSetV(chain->objId, &chain->rot);
    }
    mtxRot(mtx, rot2.x, rot2.y + work->chainRotY, rot2.z);
    PSMTXMultVec(mtx, &lbl_1_data_8C[0], &ofs);
    VECAdd(&pos, &ofs, &pos);
    mbObjPosSetV(work->cageObj, &pos);
    mbObjRotSetV(work->cageObj, &rot2);
    if (work->playerNo >= 0) {
        if (work->playerOfsF == 0) {
            /* retail reads the flag (0) as the player number here */
            mbPlayerPosGet(work->playerOfsF, &work->playerOfs);
            Hu3DModelObjMtxGet(mbObjModelIDGet(work->cageObj), "ch_h1", mtx);
            work->playerOfs.x -= mtx[0][3];
            work->playerOfs.y -= mtx[1][3];
            work->playerOfs.z -= mtx[2][3];
            work->playerOfsF = 1;
        }
        Hu3DMotionCalc(mbObjModelIDGet(work->cageObj));
        Hu3DModelObjMtxGet(mbObjModelIDGet(work->cageObj), "ch_h1", mtx);
        PSMTXMultVec(mtx, &work->playerOfs, &playerPos);
        mtx[0][3] = mtx[1][3] = mtx[2][3] = 0.0f;
        mbPlayerMtxSet(work->playerNo, (Mtx *)mtx);
        mbPlayerPosSetV(work->playerNo, &playerPos);
        mbPlayerRotSet(work->playerNo, 0.0f, 0.0f, 0.0f);
        mbPlayerScaleSet(work->playerNo, 1.0f, 1.0f, 1.0f);
    }
}
