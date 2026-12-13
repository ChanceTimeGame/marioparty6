#include "dolphin.h"
#include "humath.h"
#include "datadir_enum.h"
#include "game/audio.h"
#include "game/data.h"
#include "game/frand.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/memory.h"
#include "game/object.h"
#include "game/process.h"
#include "game/sprite.h"
#include "game/board/audio.h"
#include "game/board/board.h"
#include "game/board/camera.h"
#include "game/board/effect.h"
#include "game/board/masu.h"
#include "game/board/math.h"
#include "game/board/object.h"
#include "game/board/opening.h"
#include "game/board/pause.h"
#include "game/board/player.h"
#include "game/board/scroll.h"
#include "game/board/single.h"
#include "game/board/telop.h"
#include "game/board/wipe.h"
#include "math.h"

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

/* lbl_1_bss_1C.item: the two item boxes the ? spaces open */
typedef struct S02Item_s {
    /* 0x00 */ int objId;
    /* 0x04 */ int unk4;
    /* 0x08 */ int coverObj;
    /* 0x0C */ int hookObj;
} S02_ITEM; /* size 0x10 */

/* lbl_1_bss_1C: the board's objects (model ids kept in ints) */
typedef struct S02Work_s {
    /* 0x00 */ int obj[3];
    /* 0x0C */ int obj3;
    /* 0x10 */ int liftObj;
    /* 0x14 */ int obj5;
    /* 0x18 */ int obj6;
    /* 0x1C */ int pathObj[12];
    /* 0x4C */ int obj4C;
    /* 0x50 */ int unk50;
    /* 0x54 */ int unk54;
    /* 0x58 */ int obj58;
    /* 0x5C */ int obj5C;
    /* 0x60 */ int obj60;
    /* 0x64 */ int obj64;
    /* 0x68 */ S02_ITEM item[2];
    /* 0x88 */ int itemObj;
    /* 0x8C */ int obj8C;
} S02_WORK; /* size 0x90 */

void ObjectSetup(void);
void fn_1_F4(void);
void fn_1_268(void);
void fn_1_26C(OMOBJ *obj);
int fn_1_390(int playerNo, s16 masuId);
int fn_1_3EC(int playerNo, s16 masuId);
int fn_1_3F4(int playerNo, s16 masuId);
void fn_1_450(int playerNo);
void fn_1_454(int playerNo);
void fn_1_474(void);
void fn_1_4B0(void);
void fn_1_4B4(BOOL startF);
void fn_1_4B8(int playerNo, s16 masuId);
void fn_1_928(void);
void fn_1_1120(int playerNo, s16 masuId);
void fn_1_1C0C(void);
void fn_1_1DC0(void);
void fn_1_1DC4(void);
void fn_1_1DC8(HU3D_MODEL *modelP, MBPARTICLE *particleP, Mtx mtx);
void fn_1_22C8(void);
void fn_1_22CC(void);

/* .bss is laid out in reverse definition order */
S02_WORK lbl_1_bss_1C;
int lbl_1_bss_10[3];
HuVecF lbl_1_bss_4;
MBOBJID lbl_1_bss_0;

char lbl_1_data_0[2][16] = { "itemhook_6", "itemhook_7" };
char lbl_1_data_20[4][16] = { "itemhook", "itemhook_2", "itemhook_6", "itemhook_7" };
HuVecF lbl_1_data_60 = { 0.0f, 0.0f, 300.0f };
HuVecF lbl_1_data_6C = { -46.0f, 0.0f, 0.0f };
HuVecF lbl_1_data_78 = { 1000.0f, 1500.0f, 3100.0f };
float lbl_1_data_84 = 7500.0f;
HuVecF lbl_1_data_88 = { 4906.0f, -3125.0f, -2167.0f };
HuVecF lbl_1_data_94 = { -5880.0f, -3125.0f, 2640.0f };
HuVecF lbl_1_data_A0 = { -10.0f, 0.0f, 0.0f };
int lbl_1_data_AC[2] = { 0x930017, 0x930022 };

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
    mbObjectSetup(7, fn_1_F4, fn_1_268);
}

void fn_1_F4(void)
{
    MBOBJID *mapObj = &lbl_1_bss_0;
    int boardNo = mbBoardNoGet();

    mbMasuInit(DATA_s02);
    *mapObj = mbObjCreate(DATA_s02 | 2, NULL, FALSE);
    mbObjAttrSet(*mapObj, 0x40000001);
    mbScrollInit(DATA_s02 | 1);
    mbLightFuncSet(fn_1_474, fn_1_4B0);
    mbPlayerTurnInitHookSet(fn_1_450);
    mbPlayerTurnCloseHookSet(fn_1_454);
    mbev_MasuMoveEndSet(fn_1_3EC);
    mbev_MasuMoveStartSet(fn_1_390);
    mbev_MasuHatenaSet(fn_1_3F4);
    mbMapCameraSet(NULL, &lbl_1_data_60, 9800.0f);
    mbMapHookSet(fn_1_4B4);
    omAddObjEx(mbObjMan, 0x200C, 0, 0, -1, fn_1_26C);
    fn_1_928();
    mbCameraNearFarSet(100.0f, 80000.0f);
    mbOpeningViewSet(&lbl_1_data_6C, &lbl_1_data_78, lbl_1_data_84);
    HuAudSndGrpSet(29);
    HuDataDirClose(DATA_s02);
}

void fn_1_268(void)
{
}

void fn_1_26C(OMOBJ *obj)
{
    int i;
    HuVecF pos;

    for (i = 0; i < 12; i++) {
        mbObjPosGet(lbl_1_bss_1C.pathObj[i], &pos);
        pos.x += lbl_1_bss_4.x;
        pos.z += lbl_1_bss_4.z;
        if (pos.x >= 1500.0f + lbl_1_data_88.x) {
            pos = lbl_1_data_94;
            pos.x += 1500.0f;
            pos.z += 200.0f;
        }
        mbObjPosSetV(lbl_1_bss_1C.pathObj[i], &pos);
    }
}

int fn_1_390(int playerNo, s16 masuId)
{
    u32 attr = mbMasuMAttrGet(masuId);
    if (attr & 0x10) {
        fn_1_4B8(playerNo, masuId);
    }
    return 0;
}

int fn_1_3EC(int playerNo, s16 masuId)
{
    return 0;
}

int fn_1_3F4(int playerNo, s16 masuId)
{
    u32 attr = mbMasuMAttrGet(masuId);
    if (attr & 5) {
        fn_1_1120(playerNo, masuId);
    }
    return 0;
}

void fn_1_450(int playerNo)
{
}

void fn_1_454(int playerNo)
{
    fn_1_1C0C();
}

void fn_1_474(void)
{
    MBOBJID *mapObj = &lbl_1_bss_0;

    Hu3DModelLightInfoSet(mbObjModelIDGet(*mapObj), 1);
}

void fn_1_4B0(void)
{
}

void fn_1_4B4(BOOL startF)
{
}

void fn_1_4B8(int playerNo, s16 masuId)
{
    int i;
    int ofsY = 0;
    HU3D_MODELID modelId;
    int seNo;
    Mtx hookMtx;
    Mtx mtx;
    int motId[2];
    int unused = 0;

    mbPauseDisableSet(TRUE);
    for (i = 0; i < 2; i++) {
        motId[i] = mbPlayerMotionCreate(playerNo, lbl_1_data_AC[i]);
    }
    mbMoveNumDispSet(playerNo, FALSE);
    omVibrate(playerNo, 20, 7, 3);
    mbPlayerMasuMove(playerNo, TRUE);
    mbPlayerRotateStart(playerNo, 0, 15);
    while (!mbPlayerRotateCheck(playerNo)) {
        HuPrcVSleep();
    }
    HuPrcSleep(30);
    mbPlayerMotionShiftSet(playerNo, motId[0], 0.0f, 8.0f, 0x40000001);
    mbCameraMovePlayer(playerNo, &lbl_1_data_A0, NULL, 2400.0f, -1.0f, 90);
    mbCameraMoveWait();
    mbObjMotionSpeedSet(lbl_1_bss_1C.obj60, 2.0f);
    HuPrcSleep(10);
    mbObjMotionSpeedSet(lbl_1_bss_1C.liftObj, 1.5f);
    seNo = mbAudFXPlay(0x611);
    omVibrate(playerNo, 200, 4, 4);
    while (mbObjMotionTimeGet(lbl_1_bss_1C.liftObj) <= 500.0f) {
        if (mbObjMotionTimeGet(lbl_1_bss_1C.liftObj) == 300.0f) {
            omVibrate(playerNo, 80, 7, 3);
        }
        if (mbObjMotionTimeGet(lbl_1_bss_1C.liftObj) == 381.0f) {
            mbPlayerRotateStart(playerNo, -180, 7);
            while (!mbPlayerRotateCheck(playerNo)) {
                HuPrcVSleep();
            }
            mbPlayerMotionShiftSet(playerNo, 9, 0.0f, 5.0f, 0);
            mbCameraFocusPlayerSet(-1);
        } else if (mbObjMotionTimeGet(lbl_1_bss_1C.liftObj) == 420.0f) {
            mbWipeSpecialCreate(1, 6, 108);
            mbPlayerMotionShiftSet(playerNo, motId[1], 0.0f, 8.0f, 0x40000001);
            mbPlayerRotSet(playerNo, 45.0f, 180.0f, 0.0f);
            mbCameraShakeSet(18, 100.0f);
            omVibrate(playerNo, 20, 0, 0);
            mbMusFadeOutSpeed(0, 1000);
        } else if (mbObjMotionTimeGet(lbl_1_bss_1C.liftObj) >= 420.0f) {
            modelId = mbObjModelIDGet(lbl_1_bss_1C.liftObj);
            Hu3DModelObjMtxGet(modelId, "itemhook_8", hookMtx);
            PSMTXTransApply(hookMtx, mtx, 0.0f, -60.0f + ofsY, 130.0f);
            mbPlayerPosSet(playerNo, mtx[0][3], mtx[1][3], mtx[2][3]);
            ofsY += 2;
        }
        HuPrcVSleep();
    }
    mbCameraShakeReset();
    mbAudFXStop(seNo);
    mbWipeSpecialWait();
    mbWipeFadeOutTime(1);
    mbWipeSpecialKill();
    for (i = 0; i < 2; i++) {
        mbPlayerMotionKill(playerNo, motId[i]);
    }
    mbSingleReturnWrite();
}

int lbl_1_data_C0[2] = { DATA_s02 | 6, DATA_s02 | 8 };
int lbl_1_data_C8[2] = { DATA_s02 | 7, DATA_s02 | 9 };
HuVecF lbl_1_data_D0[2] = {
    { -230.0f, 100.0f, -800.0f },
    { 990.0f, 100.0f, 2860.0f }
};
HuVecF lbl_1_data_E8[12] = {
    { 4906.0f, -3125.0f, -2167.0f },
    { 4000.0f, -3125.0f, -1700.0f },
    { 3232.0f, -3125.0f, -1215.0f },
    { 2283.0f, -3125.0f, -500.0f },
    { 1310.0f, -3125.0f, -300.0f },
    { 460.0f, -3125.0f, 190.0f },
    { -520.0f, -3125.0f, 595.0f },
    { -1382.0f, -3125.0f, 1006.0f },
    { -2311.0f, -3125.0f, 1480.0f },
    { -3335.0f, -3125.0f, 1700.0f },
    { -4012.0f, -3125.0f, 1992.0f },
    { -5013.0f, -3125.0f, 2255.0f }
};
HuVecF lbl_1_data_178[12] = {
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 10.0f, 0.0f },
    { 0.0f, -65.0f, 0.0f },
    { 0.0f, -238.0f, 0.0f },
    { 0.0f, -375.0f, 0.0f },
    { -95.0f, -333.0f, 0.0f },
    { -65.0f, -375.0f, -60.0f },
    { 17.0f, -375.0f, -75.0f },
    { 22.0f, -318.0f, -40.0f },
    { 63.0f, -366.0f, -10.0f },
    { 120.0f, 0.0f, 150.0f },
    { 0.0f, -300.0f, 0.0f }
};
HuVecF lbl_1_data_208[2] = {
    { 612.6f, -143.0f, -355.0f },
    { 1409.6f, -143.0f, 1449.0f }
};
HuVecF lbl_1_data_220[3] = {
    { 0.0f, -59.0f, 0.0f },
    { 0.0f, -59.0f, 0.0f },
    { 55.1f, 0.0f, 25.0f }
};

void fn_1_928(void)
{
    int i;
    int objId;
    HuVecF pos;

    for (i = 0; i < 3; i++) {
        objId = mbObjCreate(DATA_s02 + 3 + i, NULL, FALSE);
        lbl_1_bss_1C.obj[i] = objId;
        mbObjMotionTimeSet(objId, 0.0f);
        mbObjMotionSpeedSet(objId, 1.0f);
        mbObjAttrSet(objId, 0x40000001);
    }
    objId = mbObjCreate(DATA_s02 | 0xB, NULL, FALSE);
    lbl_1_bss_1C.obj3 = objId;
    mbObjMotionTimeSet(objId, 0.0f);
    mbObjMotionSpeedSet(objId, 1.0f);
    mbObjAttrSet(objId, 0x40000001);
    objId = mbObjCreate(DATA_s02 | 0xC, NULL, FALSE);
    lbl_1_bss_1C.liftObj = objId;
    mbObjMotionTimeSet(objId, 0.0f);
    mbObjMotionSpeedSet(objId, 0.0f);
    objId = mbObjCreate(DATA_s02 | 0xD, NULL, FALSE);
    lbl_1_bss_1C.obj5 = objId;
    mbObjMotionTimeSet(objId, 0.0f);
    mbObjMotionSpeedSet(objId, 1.0f);
    mbObjAttrSet(objId, 0x40000001);
    objId = mbObjCreate(DATA_s02 | 0xE, NULL, FALSE);
    lbl_1_bss_1C.obj5C = objId;
    mbObjMotionTimeSet(objId, 0.0f);
    mbObjMotionSpeedSet(objId, 1.0f);
    mbObjAttrSet(objId, 0x40000001);
    objId = mbObjCreate(DATA_s02 | 0xF, NULL, FALSE);
    lbl_1_bss_1C.obj60 = objId;
    mbObjMotionTimeSet(objId, 0.0f);
    mbObjMotionSpeedSet(objId, 0.0f);
    mbObjHookSet(lbl_1_bss_1C.obj5C, "m12hook", lbl_1_bss_1C.obj60);
    objId = mbObjCreate(DATA_s02 | 0x10, NULL, FALSE);
    lbl_1_bss_1C.obj64 = objId;
    mbObjMotionTimeSet(objId, 0.0f);
    mbObjMotionSpeedSet(objId, 0.0f);
    mbObjAttrSet(objId, 0x40000001);
    objId = mbObjCreate(DATA_s02 | 0x11, NULL, FALSE);
    lbl_1_bss_1C.obj6 = objId;
    mbObjMotionTimeSet(objId, 0.0f);
    mbObjMotionSpeedSet(objId, 1.0f);
    mbObjAttrSet(objId, 0x40000001);
    mbObjDispSet(objId, FALSE);
    for (i = 0; i < 12; i++) {
        objId = mbObjCreate(DATA_s02 | 0x12, NULL, TRUE);
        lbl_1_bss_1C.pathObj[i] = objId;
        mbObjMotionTimeSet(objId, 0.0f);
        mbObjMotionSpeedSet(objId, 1.0f);
        mbObjAttrSet(objId, 0x40000001);
        pos = lbl_1_data_E8[i];
        pos.x += 1500.0f;
        pos.z += 200.0f;
        mbObjPosSetV(objId, &pos);
        mbObjRotSetV(objId, &lbl_1_data_178[i]);
    }
    lbl_1_bss_4.x = (1500.0f + ((1500.0f + lbl_1_data_E8[0].x) - lbl_1_data_E8[11].x)) / 6000.0f;
    lbl_1_bss_4.z = (200.0f + ((200.0f + lbl_1_data_E8[0].z) - lbl_1_data_E8[11].z)) / 6000.0f;
    objId = mbObjCreate(DATA_s02 | 0x13, NULL, FALSE);
    lbl_1_bss_1C.obj4C = objId;
    mbObjMotionTimeSet(objId, 0.0f);
    mbObjMotionSpeedSet(objId, 1.0f);
    mbObjAttrSet(objId, 0x40000001);
    objId = mbObjCreate(DATA_s02 | 0x15, NULL, FALSE);
    lbl_1_bss_1C.obj58 = objId;
    mbObjMotionTimeSet(objId, 0.0f);
    mbObjMotionSpeedSet(objId, 1.0f);
    mbObjAttrSet(objId, 0x40000001);
    for (i = 0; i < 2; i++) {
        objId = mbObjCreate(DATA_s02 + 0x16 + i, NULL, FALSE);
        lbl_1_bss_1C.item[i].objId = objId;
        mbObjMotionTimeSet(objId, 0.0f);
        mbObjMotionSpeedSet(objId, 0.0f);
        mbObjPosSetV(objId, &lbl_1_data_208[i]);
        mbObjRotSetV(objId, &lbl_1_data_220[i]);
        objId = mbObjCreate(lbl_1_data_C8[i], NULL, FALSE);
        lbl_1_bss_1C.item[i].coverObj = objId;
        mbObjMotionTimeSet(objId, 0.0f);
        mbObjMotionSpeedSet(objId, 1.0f);
        mbObjAttrSet(objId, 0x40000001);
        objId = mbObjCreate(DATA_s02 | 0xA, NULL, TRUE);
        lbl_1_bss_1C.item[i].hookObj = objId;
        mbObjMotionTimeSet(objId, 0.0f);
        mbObjMotionSpeedSet(objId, 0.0f);
        mbObjHookSet(lbl_1_bss_1C.item[i].objId, lbl_1_data_20[i], lbl_1_bss_1C.item[i].hookObj);
    }
    objId = mbObjCreate(mbBoardDataNumGet(0x5005B), NULL, FALSE);
    lbl_1_bss_1C.itemObj = objId;
    mbObjPosSet(objId, 0.0f, 0.0f, 0.0f);
    mbObjDispSet(objId, FALSE);
    objId = mbObjCreate(DATA_s02 | 6, NULL, FALSE);
    lbl_1_bss_1C.obj8C = objId;
    mbObjMotionTimeSet(objId, 0.0f);
    mbObjMotionSpeedSet(objId, 1.0f);
    mbObjAttrSet(objId, 0x40000001);
}

/* an inline: its argument gets a saved register of its own */
static inline void S02ObjLoopSet(MBOBJID objId)
{
    mbObjAttrSet(objId, 0x40000001);
}

int lbl_1_data_24C[2] = { 2, 8 };
int lbl_1_data_254[3] = { 0x930012, 0x930023, 0x930017 };
HuVecF lbl_1_data_260[2] = {
    { 612.6f, -143.0f, -355.0f },
    { 1409.6f, -143.0f, 1449.0f }
};

void fn_1_1120(int playerNo, s16 masuId)
{
    s16 nextMasu;
    int side;
    u32 attr;
    ANIMDATA *anim;
    MBCAMERA *camera;
    int i;
    HU3D_MODELID particle1;
    HU3D_MODELID particle2;
    float t;
    float t2;
    float scale;
    Mtx mtx;
    int motId[3];
    HuVecF dist;
    HuVecF vel;
    HuVecF objPos;
    HuVecF effPos;
    HuVecF masuPos;
    HuVecF pos2D;
    HuVecF pos3D;
    S02_ITEM item;

    camera = mbCameraGet();
    attr = mbMasuMAttrGet(masuId);
    if (attr & 1) {
        side = 0;
    } else if (attr & 4) {
        side = 1;
    }
    item = lbl_1_bss_1C.item[side];
    nextMasu = mbMasuFind_MAttrIdGet(-1, lbl_1_data_24C[side]);
    for (i = 0; i < 3; i++) {
        motId[i] = mbPlayerMotionCreate(playerNo, lbl_1_data_254[i]);
    }
    anim = HuSprAnimRead(HuDataReadNum(DATANUM(DATA_effect, 3), HU_MEMNUM_OVL));
    lbl_1_bss_10[0] = 0;
    mbPlayerRotateStart(playerNo, 0, 15);
    while (!mbPlayerRotateCheck(playerNo)) {
        HuPrcVSleep();
    }
    mbPlayerMotionShiftSet(playerNo, motId[2], 0.0f, 8.0f, 0x40000001);
    HuPrcSleep(30);
    mbObjMotionSpeedSet(item.objId, 1.0f);
    mbPlayerMotionShiftSet(playerNo, 9, 0.0f, 8.0f, 0);
    while (!mbPlayerMotionEndCheck(playerNo)) {
        HuPrcVSleep();
    }
    while (!mbObjMotionEndCheck(item.objId)) {
        HuPrcVSleep();
    }
    mbMasuDispMAttrSet(attr);
    mbMasuNextSet(nextMasu);
    particle1 = mbParticleCreate(anim, 128);
    mbParticleHookSet(particle1, fn_1_1DC8);
    Hu3DModelLayerSet(particle1, 5);
    effPos = lbl_1_data_260[side];
    effPos.y += 50.0f;
    Hu3DModelPosSetV(particle1, &effPos);
    lbl_1_bss_10[0] = 1;
    mbPlayerMotionShiftSet(playerNo, 1, 0.0f, 8.0f, 0x40000001);
    mbPlayerDispSet(playerNo, FALSE);
    mbObjMotionSpeedSet(item.hookObj, 1.0f);
    mbCameraShakeSet(66, 50.0f);
    omVibrate(playerNo, 90, 4, 4);
    mbAudFXPlay(0x610);
    HuPrcSleep(6);
    particle2 = mbParticleCreate(anim, 128);
    mbParticleHookSet(particle2, fn_1_1DC8);
    Hu3DModelLayerSet(particle2, 5);
    Hu3DModelPosSetV(particle2, &effPos);
    HuPrcSleep(60);
    vel.x = vel.y = vel.z = 0.0f;
    mbObjPosGet(item.objId, &objPos);
    omVibrate(playerNo, 90, 7, 3);
    for (i = 0; i < 120U; i++) {
        if (mbObjMotionEndCheck(item.hookObj)) {
            mbObjMotionTimeSet(item.hookObj, 120.0f);
            mbObjMotionStartEndSet(item.hookObj, 120, 150);
            S02ObjLoopSet(item.hookObj);
        }
        vel.y += -16.333334f;
        objPos.y -= 0.016666668f * vel.y;
        mbObjPosSetV(item.objId, &objPos);
        Hu3DModelPosSetV(particle1, &effPos);
        Hu3DModelPosSetV(particle2, &effPos);
        if (i == 60U) {
            lbl_1_bss_10[0] = 0;
        }
        HuPrcVSleep();
    }
    mbCameraShakeReset();
    mbCameraMoveMasu(nextMasu, NULL, NULL, -1.0f, -1.0f, 60);
    mbCameraMoveWait();
    mbMasuPosGet(nextMasu, &masuPos);
    GwPlayer[playerNo].masuIdPrev = masuId;
    GwPlayer[playerNo].masuId = nextMasu;
    mbPlayerPosSetV(playerNo, &masuPos);
    mbPlayerRotYSet(playerNo, 0.0f);
    effPos = masuPos;
    effPos.x -= 1000.0f;
    effPos.y += 1000.0f;
    mbObjPosSetV(item.objId, &effPos);
    mbObjRotSet(item.objId, 0.0f, 0.0f, 225.0f);
    mbObjScaleSet(item.objId, 0.8f, 0.8f, 0.8f);
    dist.x = (masuPos.x - 100.0f) - effPos.x;
    dist.y = (100.0f + masuPos.y) - effPos.y;
    dist.z = masuPos.z - effPos.z;
    for (i = 0; i < 32U; i++) {
        if (i == 27U) {
            omVibrate(playerNo, 30, 20, 0);
        }
        t = i / 42.0f;
        mbObjPosSet(item.objId, effPos.x + dist.x * HuSin(90.0f * t), effPos.y + dist.y * HuSin(90.0f * t), effPos.z + dist.z * HuSin(90.0f * t));
        HuPrcVSleep();
    }
    mbObjDispSet(item.objId, FALSE);
    mbPlayerDispSet(playerNo, TRUE);
    mbPlayerMotionShiftSet(playerNo, 6, 0.0f, 1.0f, 0x40000001);
    pos2D.x = 288.0f;
    pos2D.y = 240.0f;
    pos2D.z = 500.0f;
    mbPos2Dto3D(&pos2D, &pos3D);
    C_MTXLookAt(mtx, &camera->pos, &camera->up, &pos3D);
    PSMTXInverse(mtx, mtx);
    mtx[0][3] = mtx[1][3] = mtx[2][3] = 0.0f;
    mbObjMtxSet(lbl_1_bss_1C.itemObj, mtx);
    mbObjPosSetV(lbl_1_bss_1C.itemObj, &pos3D);
    mbObjAlphaSet(lbl_1_bss_1C.itemObj, 255);
    mbObjDispSet(lbl_1_bss_1C.itemObj, TRUE);
    mbAudFXPlay(0x459);
    mbCameraShakeSet(30, 30.000002f);
    for (i = 0; i < 30; i++) {
        t2 = i / 30.0f;
        scale = 1.0f + 5.0f * t2 + 0.5 * HuSin(16.0f * (360.0f * t2));
        scale *= 0.4f;
        mbObjScaleSet(lbl_1_bss_1C.itemObj, scale, scale, scale);
        if (i >= 25) {
            mbObjAlphaSet(lbl_1_bss_1C.itemObj, 255.0 * HuCos(90.0f * ((i - 25) / 5.0f)));
        }
        HuPrcVSleep();
    }
    mbCameraShakeReset();
    mbObjDispSet(lbl_1_bss_1C.itemObj, FALSE);
    HuPrcSleep(120);
    for (i = 0; i < 3; i++) {
        mbPlayerMotionKill(playerNo, motId[i]);
    }
    mbMasuDispMAttrReset(attr);
    mbParticleKill(particle1);
    mbParticleKill(particle2);
    HuDataDirClose(DATA_effect);
    mbWipeFadeOut();
}

HuVecF lbl_1_data_278[2] = {
    { 612.6f, -143.0f, -355.0f },
    { 1409.6f, -143.0f, 1449.0f }
};
HuVecF lbl_1_data_290[2] = {
    { 0.0f, -59.0f, 0.0f },
    { 0.0f, -59.0f, 0.0f }
};

void fn_1_1C0C(void)
{
    int i;

    for (i = 0; i < 2; i++) {
        mbObjDispSet(lbl_1_bss_1C.item[i].objId, TRUE);
        mbObjMotionTimeSet(lbl_1_bss_1C.item[i].objId, 0.0f);
        mbObjMotionSpeedSet(lbl_1_bss_1C.item[i].objId, 0.0f);
        mbObjPosSetV(lbl_1_bss_1C.item[i].objId, &lbl_1_data_278[i]);
        mbObjRotSetV(lbl_1_bss_1C.item[i].objId, &lbl_1_data_290[i]);
        mbObjScaleSet(lbl_1_bss_1C.item[i].objId, 1.0f, 1.0f, 1.0f);
        mbObjMotionTimeSet(lbl_1_bss_1C.item[i].hookObj, 0.0f);
        mbObjMotionSpeedSet(lbl_1_bss_1C.item[i].hookObj, 0.0f);
        mbObjMotionStartEndSet(lbl_1_bss_1C.item[i].hookObj, 0, 150);
    }
}

void fn_1_1DC0(void)
{
}

void fn_1_1DC4(void)
{
}

void fn_1_1DC8(HU3D_MODEL *modelP, MBPARTICLE *particleP, Mtx mtx)
{
    MBPARTICLEDATA *data;
    int i;
    int num;
    float angle;
    float speed;
    GXColor color = { 255, 255, 255, 192 };

    if (particleP->unk00 == 0) {
        data = particleP->data;
        for (i = 0; i < particleP->num; i++, data++) {
            data->aliveF = 60.0f * (0.2f + (0.1f * ((1.0f / 65536.0f) * (u16)frand())));
            angle = 360.0f * frandf();
            speed = 100.0f * frandf();
            data->pos.x = speed * HuCos(angle);
            data->pos.y = 0.0f;
            data->pos.z = speed * HuSin(angle);
            data->vel.x = 100.0 * (10.0 * HuCos(angle));
            data->vel.y = 0.0f;
            data->vel.z = 100.0 * (10.0 * HuSin(angle));
            data->scale = 100.0f + (20.0f * frandf());
            data->color = color;
            data->color.a = 20.0f + (80.0f * ((1.0f / 65536.0f) * (u16)frand()));
        }
        particleP->unk00 = 1;
    }
    num = 0;
    data = particleP->data;
    for (i = 0; i < particleP->num; i++, data++) {
        if (data->aliveF) {
            data->pos.x += 0.016666668f * data->vel.x;
            data->pos.y += 0.016666668f * data->vel.y;
            data->pos.z += 0.016666668f * data->vel.z;
            data->vel.x *= 0.9f;
            data->vel.y *= 0.9f;
            data->vel.z *= 0.9f;
            data->color.a -= 10;
            if (data->color.a <= 0) {
                data->color.a = 0;
            }
            data->scale -= 0.7f;
            if (data->scale <= 0.0f) {
                data->scale = 0.0f;
            }
            num++;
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
        }
    }
    if (lbl_1_bss_10[0] && num == 0) {
        particleP->unk00 = 0;
    }
}

void fn_1_22C8(void)
{
}

void fn_1_22CC(void)
{
}
