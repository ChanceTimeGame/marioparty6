/* @@HEAD@@ */
/* Provisional HEAD (part 2): replaced by part 1's on a splice. */
#include "game/audio.h"
#include "game/charman.h"
#include "game/data.h"
#include "game/esprite.h"
#include "game/frand.h"
#include "game/flag.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/memory.h"
#include "game/mgscore.h"
#include "game/object.h"
#include "game/pad.h"
#include "game/process.h"
#include "game/seqman.h"
#include "game/sprite.h"
#include "humath.h"
#include "string.h"
#include "math.h"
#include "dolphin.h"

#include "datadir_enum.h"

typedef struct M646Coll_s {
    /* 0x00 */ s32 active;
    /* 0x04 */ s32 type;
    /* 0x08 */ s32 score;
    /* 0x0C */ s32 no;
    /* 0x10 */ s32 unk10;
    /* 0x14 */ void *owner;
    /* 0x18 */ void *func18;
    /* 0x1C */ void *func1C;
    /* 0x20 */ HuVecF *posP;
    /* 0x24 */ HuVecF *rotP;
    /* 0x28 */ union {
        struct {
            HuVecF pos;
            float radius;
            float unk38;
        } sphere;
        struct {
            float unk28;
            float unk2C;
            HuVecF pos;
        } hit;
        struct {
            u32 unk28;
            u32 unk2C;
            u32 unk30;
            HuVecF **shape;
        } box;
    } u;
    /* 0x3C */ u8 unk3C[0x20];
    /* 0x5C */ s16 row;
    /* 0x5E */ s16 mdlId;
    /* 0x60 */ char name[0x40];
    /* 0xA0 */ s32 unkA0;
} M646COLL; /* size 0xA4 */

typedef struct M646Target_s {
    /* 0x00 */ s16 parentMdlId;
    /* 0x02 */ s16 mdlId;
    /* 0x04 */ s16 motId;
    /* 0x06 */ s16 hitCnt;
    /* 0x08 */ M646COLL coll;
    /* 0xAC */ s32 lockF;
    /* 0xB0 */ HuVecF pos;
} M646TARGET; /* size 0xBC */

typedef struct M646PlayerWork_s {
    /* 0x00 */ s16 no;
    /* 0x02 */ s16 charNo;
    /* 0x04 */ s16 motNo;
    /* 0x06 */ s16 motId[7];
    /* 0x14 */ HuVecF pos;
    /* 0x20 */ HuVecF vel;
    /* 0x2C */ HuVecF rot;
    /* 0x38 */ u32 mode;
    /* 0x3C */ s32 winF;
    /* 0x40 */ s32 rotF;
    /* 0x44 */ float rotStart;
    /* 0x48 */ float rotTime;
    /* 0x4C */ float headRot;
    /* 0x50 */ HuVecF aimPos;
    /* 0x5C */ HuVecF shotDir;
    /* 0x68 */ HuVecF shotPos;
    /* 0x74 */ HuVecF gunPos;
    /* 0x80 */ HuVecF gunRot;
    /* 0x8C */ float gunTime;
    /* 0x90 */ float gunMaxTime;
    /* 0x94 */ u8 unk94[0xC];
    /* 0xA0 */ s16 padNo;
    /* 0xA4 */ float stkX;
    /* 0xA8 */ float stkY;
    /* 0xAC */ u32 btnDown;
    /* 0xB0 */ s32 comF;
    /* 0xB4 */ s16 comDif;
    /* 0xB8 */ s32 comAimF;
    /* 0xBC */ s32 comMoveF;
    /* 0xC0 */ M646TARGET *comTarget;
    /* 0xC4 */ float comRange;
    /* 0xC8 */ float comOfsX;
    /* 0xCC */ float comOfsY;
    /* 0xD0 */ s16 comWait;
    /* 0xD2 */ s16 comShotNum;
    /* 0xD4 */ float comX;
    /* 0xD8 */ float comY;
    /* 0xDC */ M646COLL coll;
} M646PLAYERWORK; /* size 0x180 */

extern OMOBJ *lbl_1_bss_70[4];
extern HuVecF lbl_1_bss_84[4];
HuVecF lbl_1_data_190[4] = { { 356.0f, 0.0f, 0.0f }, { 119.0f, 0.0f, 0.0f }, { -119.0f, 0.0f, 0.0f }, { -356.0f, 0.0f, 0.0f } };
char lbl_1_data_1C0[] = "gun1p_null";
char lbl_1_data_1CB[] = "gun2p_null";
char lbl_1_data_1D6[] = "gun3p_null";
char lbl_1_data_1E1[] = "gun4p_null";
char *lbl_1_data_1EC[] = { lbl_1_data_1C0, lbl_1_data_1CB, lbl_1_data_1D6, lbl_1_data_1E1 };
u32 lbl_1_data_1FC[4] = { DATANUM(DATA_m646, 0xE), DATANUM(DATA_m646, 0xF), DATANUM(DATA_m646, 0x10), DATANUM(DATA_m646, 0x11) };
u32 lbl_1_data_20C[4] = { DATANUM(DATA_m646, 0x16), DATANUM(DATA_m646, 0x17), DATANUM(DATA_m646, 0x18), DATANUM(DATA_m646, 0x19) };
s8 lbl_1_data_21C[14] = { 0, 0, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0 };
s8 lbl_1_data_22A[14] = { 0 };
s32 lbl_1_data_238[7] = { 1, 0, 0, 0, 0, 1, 1 };
u32 lbl_1_data_254[7] = { DATANUM(DATA_mariomot, 0x0), DATANUM(DATA_mariomot, 0x6), DATANUM(DATA_mariomot, 0x7), DATANUM(DATA_mario, 0x25), DATANUM(DATA_mario, 0x26),
    DATANUM(DATA_mario, 0x27), DATANUM(DATA_mariomot, 0x1) };
char lbl_1_data_270[] = "ske_head";
char lbl_1_data_279[] = "ske_R_arm1";

void fn_1_1E4(s32 arg0);
s32 fn_1_2CC(void);
void fn_1_23D0(HuVecF *pos, HuVecF *dir, double speed, OMOBJ *obj);
float fn_1_2968(HuVecF a, HuVecF b);
s32 fn_1_3E80(M646COLL *coll);
s32 fn_1_3EF8(M646COLL *coll);
void fn_1_436C(M646COLL *coll, HSF_OBJECT *objPtr);
void fn_1_43A0(M646COLL *coll);
void fn_1_48DC(M646COLL *coll, HSF_OBJECT *objPtr, HU3D_MODELID mdlId, char *name);
void fn_1_4DD0(M646COLL *coll);
void fn_1_55A0(void);
void fn_1_5634(OMOBJ *obj);
s32 fn_1_5694(OMOBJ *obj);
s32 fn_1_57DC(s16 no);
void fn_1_5850(s16 no);
void fn_1_589C(s16 no);
void fn_1_5964(s16 no, s32 dispF);
void fn_1_59E0(s16 no, HuVecF *pos);
void fn_1_5A64(OMOBJ *obj, s16 motNo);
void fn_1_5BD4(OMOBJ *obj);
void fn_1_5C98(OMOBJ *obj);
void fn_1_5DAC(OMOBJ *obj);
void fn_1_5F80(OMOBJ *obj);

void fn_1_6158(OMOBJ *obj);
void fn_1_6658(OMOBJ *obj);
void fn_1_680C(OMOBJ *obj);
void fn_1_728C(OMOBJ *obj);
void fn_1_7858(OMOBJ *obj);
void fn_1_81FC(s16 no, HuVecF *pos);
s32 fn_1_9380(void);
void fn_1_A028(OMOBJ *obj);
void fn_1_B3C0(HuVecF *pos, s32 seNo);

/* Provisional copies of part 1's file-P helpers that retail inlines into part 2. */
s32 fn_1_57DC(s16 no)
{
    OMOBJ *obj = lbl_1_bss_70[no];
    M646PLAYERWORK *work = obj->data;
    HU3D_MODELID mdlId = obj->mdlId[0];
    if (Hu3DMotionEndCheck(mdlId)) {
        return TRUE;
    }
    else {
        return FALSE;
    }
}

void fn_1_589C(s16 no)
{
    OMOBJ *obj = lbl_1_bss_70[no];
    M646PLAYERWORK *work = obj->data;
    HuVecF dir;
    HuVecF pos;
    fn_1_5A64(obj, 4);
    dir = work->shotDir;
    pos = work->shotPos;
    fn_1_23D0(&pos, &dir, 0.3, obj);
    fn_1_B3C0(&work->shotPos, 0x7C1);
}

void fn_1_5A64(OMOBJ *obj, s16 motNo)
{
    M646PLAYERWORK *work = obj->data;
    s16 charNo = work->charNo;
    HU3D_MODELID mdlId = obj->mdlId[0];
    u32 attr = HU3D_MOTATTR_NONE;
    if (lbl_1_data_238[motNo]) {
        attr = HU3D_MOTATTR_LOOP;
    }
    if (work->motNo != motNo) {
        CharMotionShiftSet(charNo, work->motId[motNo], 0.0f, 16.0f, attr);
    }
    else {
        CharMotionSet(charNo, work->motId[motNo]);
    }
    switch (motNo) {
        case 0:
            Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
            break;
        case 5:
            Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
            break;
        case 3:
            Hu3DModelAttrReset(mdlId, HU3D_MOTATTR_LOOP);
            break;
        case 6:
            Hu3DModelAttrReset(mdlId, HU3D_MOTATTR_LOOP);
            break;
        default:
            Hu3DModelAttrReset(mdlId, HU3D_MOTATTR_LOOP);
            break;
    }
    work->motNo = motNo;
}

void fn_1_5BD4(OMOBJ *obj)
{
    M646PLAYERWORK *work = obj->data;
    HuVecF dir;
    float rotY;
    VECSubtract(&work->aimPos, &work->pos, &dir);
    VECNormalize(&dir, &dir);
    rotY = 90.0 - HuAtan(dir.z, dir.x);
    omSetRot(obj, 0.0f, rotY, 0.0f);
}

void fn_1_5C98(OMOBJ *obj)
{
    M646PLAYERWORK *work = obj->data;
    HU3D_MODELID mdlId = obj->mdlId[0];
    HuVecF dir;
    HuVecF pos;
    Hu3DModelObjPosGet(mdlId, lbl_1_data_1EC[work->no], &pos);
    dir.x = work->aimPos.x - pos.x;
    dir.y = work->aimPos.y - pos.y;
    dir.z = (120.0f + work->aimPos.z) - pos.z;
    VECNormalize(&dir, &dir);
    work->shotPos = pos;
    work->shotDir.x = 40.0f * dir.x;
    work->shotDir.y = 40.0f * dir.y;
    work->shotDir.z = 40.0f * dir.z;
}

void fn_1_5DAC(OMOBJ *obj)
{
    M646PLAYERWORK *work = obj->data;
    if (MgSeqModeGet() == 5) {
        fn_1_6658(obj);
    }
    fn_1_5BD4(obj);
    fn_1_5C98(obj);
    fn_1_6158(obj);
}

void fn_1_5F80(OMOBJ *obj)
{
    M646PLAYERWORK *work = obj->data;
    HU3D_MODELID mdlId = obj->mdlId[0];
    if (work->comAimF && work->comMoveF) {
        fn_1_680C(obj);
    }
    fn_1_5BD4(obj);
    fn_1_5C98(obj);
    fn_1_6158(obj);
}

/* @@PART1@@ */
/* @@PART2@@ */
/* Part 2 (0x6158 on). Retail files: player (part 1's 0x543C to 0x8158), target 0x8158-0x8E78,
   score 0x8E78-0x98E0, com 0x98E0-0xB3C0, sound 0xB3C0-0xB4E8. */

void mbObjRotGet();

void fn_1_6158(OMOBJ *obj)
{
    M646PLAYERWORK *work2 = obj->data;
    M646PLAYERWORK *work = work2;
    HU3D_MODELID mdlId = obj->mdlId[0];
    Mtx rotMtx;
    Mtx invMtx;
    HuVecF pos;
    HuVecF dir;
    HuVecF rot;

    Hu3DModelObjPosGet(mdlId, lbl_1_data_270, &pos);
    VECSubtract(&work2->aimPos, &pos, &dir);
    Hu3DModelRotGet(mdlId, &rot);
    mtxRot(rotMtx, rot.x, rot.y, rot.z);
    MTXInverse(rotMtx, invMtx);
    MTXMultVec(invMtx, &dir, &dir);
    if (lbl_1_data_21C[work->charNo] == 0) {
        work->headRot = HuAtan(dir.y, -dir.z);
        Hu3DMotionForceSet(mdlId, lbl_1_data_270, 0x200, work->headRot);
    }
    else {
        work->headRot = HuAtan(dir.z, dir.y);
        if (work->charNo == 2 || work->charNo == 5) {
            if (work->headRot < 80.0f) {
                work->headRot = 80.0f;
            }
        }
        Hu3DMotionForceSet(mdlId, lbl_1_data_270, 0x200, work->headRot);
    }
}

void fn_1_6308(OMOBJ *obj)
{
    M646PLAYERWORK *work = obj->data;
    HU3D_MODELID mdlId = obj->mdlId[0];
    Mtx rotMtx;
    Mtx invMtx;
    HuVecF pos;
    HuVecF dir;
    HuVecF rot;
    float rotX;
    float rotZ;

    Hu3DModelObjPosGet(mdlId, lbl_1_data_279, &pos);
    VECSubtract(&work->aimPos, &pos, &dir);
    mbObjRotGet(mdlId, &rot);
    mtxRot(rotMtx, rot.x, rot.y, rot.z);
    MTXInverse(rotMtx, invMtx);
    MTXMultVec(invMtx, &dir, &dir);
    if (lbl_1_data_22A[work->charNo] == 0) {
        rotX = -HuAtan(dir.x, dir.z);
        rotZ = -HuAtan(dir.y, dir.z);
        Hu3DMotionForceSet(mdlId, lbl_1_data_279, 0x100, rotZ);
    }
    else {
        rotX = HuAtan(dir.x, dir.z);
        rotZ = HuAtan(dir.z, dir.y);
        if (work->charNo == 2 || work->charNo == 5) {
            if (rotZ < 80.0f) {
                rotZ = 80.0f;
            }
        }
        Hu3DMotionForceSet(mdlId, lbl_1_data_279, 0x80, rotX);
        Hu3DMotionForceSet(mdlId, lbl_1_data_279, 0x200, rotZ);
    }
}

void fn_1_6538(OMOBJ *obj, u32 mode)
{
    M646PLAYERWORK *work = obj->data;
    work->mode = mode;
}

void fn_1_6554(OMOBJ *obj)
{
    M646PLAYERWORK *work = obj->data;
    HU3D_MODELID mdlId;

    mdlId = obj->mdlId[2] = Hu3DModelCreateData(lbl_1_data_20C[work->no]);
    Hu3DModelLayerSet(mdlId, 7);
    Hu3DModelAttrSet(obj->mdlId[2], HU3D_ATTR_DISPOFF);
    work->aimPos.x = 0.0f;
    work->aimPos.y = 0.0f;
    work->aimPos.z = lbl_1_bss_84[0].z - 120.0f;
    Hu3DModelScaleSet(mdlId, 1.0f, 1.0f, 1.0f);
    Hu3DModelPosSetV(mdlId, &work->aimPos);
}

void fn_1_6658(OMOBJ *obj)
{
    M646PLAYERWORK *work = obj->data;
    HU3D_MODELID mdlId = obj->mdlId[2];

    work->stkX = 0.15f * -HuPadStkX[work->padNo];
    work->stkY = 0.15f * HuPadStkY[work->padNo];
    work->aimPos.x += work->stkX;
    work->aimPos.y += work->stkY;
    if (work->aimPos.x > 425.0f) {
        work->aimPos.x = 425.0f;
    }
    if (work->aimPos.x < -420.0f) {
        work->aimPos.x = -420.0f;
    }
    if (work->aimPos.y > 620.0f) {
        work->aimPos.y = 620.0f;
    }
    if (work->aimPos.y < 176.0f) {
        work->aimPos.y = 176.0f;
    }
    Hu3DModelPosSetV(mdlId, &work->aimPos);
}

void fn_1_680C(OMOBJ *obj)
{
    M646PLAYERWORK *work = obj->data;
    M646TARGET *target = NULL;
    M646COLL *coll = NULL;
    HU3D_MODELID mdlId = obj->mdlId[2];
    HuVecF aim;
    HuVecF dir;
    HuVecF pos = { 0.0f, 0.0f, 0.0f };
    float range;
    float dist;

    target = work->comTarget;
    if (target) {
        coll = &work->comTarget->coll;
        pos.x = coll->u.hit.pos.x + work->comOfsX;
        pos.y = 50.0f + coll->u.hit.pos.y + work->comOfsY;
        pos.z = coll->u.hit.pos.z;
        if (coll->u.hit.pos.y > 560.0f) {
            work->comAimF = 0;
            work->comMoveF = 0;
            work->comWait = 0;
        }
        if (work->comTarget->hitCnt > 0) {
            work->comAimF = 0;
            work->comMoveF = 0;
            work->comWait = 0;
        }
        dir.x = pos.x - work->aimPos.x;
        dir.y = pos.y - work->aimPos.y;
        dir.z = pos.z - (120.0f + work->aimPos.z);
    }
    else {
        pos.x = work->comX;
        pos.y = work->comY;
        pos.z = 120.0f + work->aimPos.z;
        dir.x = pos.x - work->aimPos.x;
        dir.y = pos.y - work->aimPos.y;
        dir.z = 0.0f;
    }
    VECNormalize(&dir, &dir);
    dir.x *= 6.5f;
    dir.y *= 6.5f;
    dir.z *= 6.5f;
    work->aimPos.x += dir.x;
    work->aimPos.y += dir.y;
    if (work->aimPos.x > 425.0f) {
        work->aimPos.x = 425.0f;
    }
    if (work->aimPos.x < -420.0f) {
        work->aimPos.x = -420.0f;
    }
    if (work->aimPos.y > 620.0f) {
        work->aimPos.y = 620.0f;
    }
    if (work->aimPos.y < 176.0f) {
        work->aimPos.y = 176.0f;
    }
    aim.x = work->aimPos.x;
    aim.y = work->aimPos.y;
    aim.z = 120.0f + work->aimPos.z;
    range = 3.0f;
    range += work->comRange;
    dist = fn_1_2968(aim, pos);
    if (dist < range) {
        work->comMoveF = 0;
    }
    Hu3DModelPosSetV(mdlId, &work->aimPos);
}

void fn_1_6B84(OMOBJ *obj)
{
    M646PLAYERWORK *work = obj->data;
    HU3D_MODELID gunMdlId = obj->mdlId[1];
    char *hookName = NULL;
    HU3D_MODELID mdlId = obj->mdlId[0];
    s16 charNo = work->charNo;

    hookName = CharModelItemHookGet(charNo, 4, 0);
    work->gunTime = 0.0f;
    work->gunMaxTime = 60.0f;
    Hu3DModelObjPosGet(mdlId, hookName, &work->gunPos);
    Hu3DModelRotGet(mdlId, &work->gunRot);
    Hu3DModelHookReset(mdlId);
    Hu3DModelPosSetV(gunMdlId, &work->gunPos);
    Hu3DModelRotSet(gunMdlId, work->gunRot.x, work->gunRot.y, work->gunRot.z);
}

s32 fn_1_6C48(OMOBJ *obj)
{
    M646PLAYERWORK *work = obj->data;
    M646PLAYERWORK *player = work;
    HU3D_MODELID mdlId = obj->mdlId[0];
    HU3D_MODELID gunMdlId = obj->mdlId[1];
    float scale;
    float rot;

    scale = 1.0f - (work->gunTime / work->gunMaxTime);
    Hu3DModelScaleSet(gunMdlId, scale, scale, scale);
    work->gunPos.y += 1.5f;
    Hu3DModelPosSetV(gunMdlId, &work->gunPos);
    Hu3DModelRotSet(gunMdlId, work->gunRot.x, work->gunRot.y, work->gunRot.z);
    work->gunRot.x += 20.0f;
    if (0.0f == scale) {
        Hu3DModelAttrSet(gunMdlId, HU3D_ATTR_DISPOFF);
        return TRUE;
    }
    work->gunTime += 1.0f;
    if (lbl_1_data_21C[player->charNo] == 0) {
        rot = player->headRot + work->gunTime * ((180.0f - player->headRot) / work->gunMaxTime);
        Hu3DMotionForceSet(mdlId, lbl_1_data_270, 0x200, rot);
    }
    else {
        rot = player->headRot - work->gunTime * ((player->headRot - 90.0f) / work->gunMaxTime);
        Hu3DMotionForceSet(mdlId, lbl_1_data_270, 0x200, rot);
    }
    return FALSE;
}

void fn_1_6E20(OMOBJ *obj)
{
    M646PLAYERWORK *work = NULL;
    s32 i = 0;
    HU3D_MODELID mdlId;
    s16 charNo;
    s16 no;
    HU3D_MODELID gunMdlId;
    char *hookName;
    M646COLL *coll;

    work = obj->data;
    no = work->no;
    work->charNo = charNo = GwPlayerConf[no].charNo;
    work->padNo = GwPlayerConf[no].padNo;
    mdlId = obj->mdlId[0] = CharModelCreate(work->charNo, 4);
    for (i = 0; i < 7; i++) {
        work->motId[i] = CharMotionCreate(charNo, lbl_1_data_254[i]);
    }
    CharMotionDataClose(charNo);
    fn_1_5A64(obj, 5);
    work->stkX = work->stkY = 0.0f;
    work->pos.x = work->pos.y = work->pos.z = 0.0f;
    work->vel.x = work->vel.y = work->vel.z = 0.0f;
    work->rot.x = work->rot.y = work->rot.z = 0.0f;
    work->pos.x = lbl_1_data_190[work->no].x;
    work->pos.y = lbl_1_data_190[work->no].y;
    work->pos.z = lbl_1_data_190[work->no].z;
    omSetTra(obj, work->pos.x, work->pos.y, work->pos.z);
    omSetRot(obj, work->rot.x, work->rot.y, work->rot.z);
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
    Hu3DModelLayerSet(mdlId, 4);
    Hu3DModelShadowSet(mdlId);
    gunMdlId = obj->mdlId[1] = Hu3DModelCreateData(lbl_1_data_1FC[work->no]);
    hookName = CharModelItemHookGet(charNo, 4, 0);
    Hu3DModelHookSet(obj->mdlId[0], hookName, gunMdlId);
    Hu3DModelLayerSet(gunMdlId, 4);
    work->aimPos.x = work->aimPos.y = work->aimPos.z = 0.0f;
    fn_1_6554(obj);
    coll = &work->coll;
    coll->active = 1;
    coll->type = 7;
    coll->score = 0;
    coll->no = work->no;
    coll->unk10 = 0;
    coll->owner = obj;
    coll->func18 = NULL;
    coll->func1C = NULL;
    coll->posP = &work->pos;
    coll->rotP = &work->vel;
    coll->u.sphere.pos = *coll->posP;
    coll->u.sphere.radius = 40.0f;
    coll->u.sphere.unk38 = 0.5f;
    fn_1_3E80(coll);
    fn_1_A028(obj);
    if (work->comF == 0) {
        obj->objFunc = fn_1_728C;
    }
    else {
        obj->objFunc = fn_1_7858;
    }
}

void fn_1_728C(OMOBJ *obj)
{
    M646PLAYERWORK *work = obj->data;

    if (MgSeqModeGet() <= 5) {
        fn_1_5DAC(obj);
    }
    switch (work->mode) {
        case 0:
            if (MgSeqModeGet() == 3) {
                work->mode++;
            }
            break;
        case 1:
            if (MgSeqModeGet() != 5) {
                break;
            }
            work->mode++;
        case 2:
            if (MgSeqModeGet() == 5) {
                work->btnDown = HuPadBtnDown[work->padNo];
                if (work->btnDown & PAD_BUTTON_A) {
                    fn_1_589C(work->no);
                    work->mode++;
                }
            }
            else {
                work->mode = 4;
            }
            break;
        case 3:
            if (fn_1_57DC(work->no)) {
                work->mode--;
            }
            break;
        case 4:
            if (MgSeqModeGet() == 6) {
                fn_1_5A64(obj, 0);
                fn_1_6B84(obj);
                work->mode++;
            }
            break;
        case 5:
            if (fn_1_6C48(obj)) {
                work->mode++;
            }
            break;
        case 6:
            if (MgSeqModeGet() == 8) {
                work->mode++;
            }
            break;
    }
}

void fn_1_7858(OMOBJ *obj)
{
    M646PLAYERWORK *work = obj->data;

    if (MgSeqModeGet() <= 5) {
        fn_1_5F80(obj);
    }
    switch (work->mode) {
        case 0:
            if (MgSeqModeGet() == 3) {
                work->mode++;
            }
            break;
        case 1:
            if (MgSeqModeGet() != 5) {
                break;
            }
            work->mode++;
        case 2:
            if (MgSeqModeGet() == 5) {
                if (work->comAimF && !work->comMoveF) {
                    fn_1_589C(work->no);
                    work->comShotNum++;
                    work->mode++;
                }
            }
            else {
                work->mode = 4;
            }
            break;
        case 3:
            if (fn_1_57DC(work->no)) {
                work->comAimF = 0;
                work->mode--;
            }
            break;
        case 4:
            if (MgSeqModeGet() == 6) {
                fn_1_5A64(obj, 0);
                fn_1_6B84(obj);
                work->mode++;
            }
            break;
        case 5:
            if (fn_1_6C48(obj)) {
                work->mode++;
            }
            break;
        case 6:
            if (MgSeqModeGet() == 8) {
                work->mode++;
            }
            break;
    }
}

/* Retail file boundary: the target file (0x8158) starts here. */

typedef struct M646TargetRow_s {
    /* 0x00 */ char **names;
    /* 0x04 */ char **colNames;
    /* 0x08 */ s16 num;
    /* 0x0C */ s32 score;
} M646TARGETROW;

typedef struct M646TargetData_s {
    /* 0x00 */ u32 mdlFile;
    /* 0x04 */ u32 mdl2File;
    /* 0x08 */ char *hookName;
    /* 0x0C */ M646TARGETROW row[5];
} M646TARGETDATA; /* size 0x5C */

typedef struct M646TargetGrp_s {
    /* 0x0000 */ s16 mdlId;
    /* 0x0002 */ s16 mdlId2;
    /* 0x0004 */ s16 parentMdlId;
    /* 0x0008 */ u32 type;
    /* 0x000C */ M646TARGET target[5][12];
    /* 0x2C1C */ s16 num[5];
    /* 0x2C28 */ M646COLL coll;
} M646TARGETGRP; /* size 0x2CCC */

typedef struct M646TargetWork_s {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ u32 type[6];
    /* 0x1C */ M646TARGETGRP grp[6];
} M646TARGETWORK; /* size 0x10CE4 */

OMOBJ *lbl_1_bss_80;
HuVecF lbl_1_bss_84[4];

void fn_1_8270(OMOBJ *obj);
void fn_1_8380(OMOBJ *obj, s32 grpNo);
void fn_1_89EC(OMOBJ *obj);
void fn_1_8ACC(OMOBJ *obj);
void fn_1_8C88(OMOBJ *obj);
s32 fn_1_8DAC(M646COLL *coll);
void fn_1_8E74(void);

u32 lbl_1_data_2C0[4] = { DATANUM(DATA_m646, 0x4A), DATANUM(DATA_m646, 0x4C), DATANUM(DATA_m646, 0x4E), DATANUM(DATA_m646, 0x50) };
u32 lbl_1_data_2D0[4] = { DATANUM(DATA_m646, 0x4B), DATANUM(DATA_m646, 0x4D), DATANUM(DATA_m646, 0x4F), DATANUM(DATA_m646, 0x51) };
u32 lbl_1_data_2E0[5] = { DATANUM(DATA_m646, 0x52), DATANUM(DATA_m646, 0x54), DATANUM(DATA_m646, 0x56), DATANUM(DATA_m646, 0x58), DATANUM(DATA_m646, 0x5A) };
u32 lbl_1_data_2F4[5] = { DATANUM(DATA_m646, 0x53), DATANUM(DATA_m646, 0x55), DATANUM(DATA_m646, 0x57), DATANUM(DATA_m646, 0x59), DATANUM(DATA_m646, 0x5B) };
char lbl_1_data_308[7][0x1E] = {
    "no646matoate-n1_colA",
    "no646matoate-n2_colA",
    "no646matoate-n3_colA",
    "no646matoate-n4_colA",
    "no646matoate-n5_colA",
    "no646matoate-kaisi_colA",
    "no646matoate-luc_colA",
};
char lbl_1_data_3DA[] = "no646matoate-matkaisi_null";
char lbl_1_data_3F5[] = "no646matoate-matA_null";
char lbl_1_data_40C[] = "no646matoate-matB_null";
char lbl_1_data_423[] = "no646matoate-matC_null";
char lbl_1_data_43A[] = "no646matoate-matD_null";
char lbl_1_data_451[] = "no646matoate-matE_root";
char *lbl_1_data_468[] = { lbl_1_data_3DA, lbl_1_data_3F5, lbl_1_data_40C, lbl_1_data_423, lbl_1_data_43A, lbl_1_data_451 };
char lbl_1_data_480[] = "no646matoate-n1_nullR";
char lbl_1_data_496[] = "no646matoate-n1_nullD";
char lbl_1_data_4AC[] = "no646matoate-n1_nullE";
char lbl_1_data_4C2[] = "no646matoate-n1_nullF";
char lbl_1_data_4D8[] = "no646matoate-n1_nullG";
char *lbl_1_data_4F0[] = { lbl_1_data_496, lbl_1_data_4AC, lbl_1_data_4C2, lbl_1_data_4D8 };
char lbl_1_data_500[] = "no646matoate-n1_colD";
char lbl_1_data_515[] = "no646matoate-n1_colE";
char lbl_1_data_52A[] = "no646matoate-n1_colF";
char lbl_1_data_53F[] = "no646matoate-n1_colG";
char *lbl_1_data_554[] = { lbl_1_data_500, lbl_1_data_515, lbl_1_data_52A, lbl_1_data_53F };
char lbl_1_data_564[] = "no646matoate-n1_nullH";
char lbl_1_data_57A[] = "no646matoate-n1_nullI";
char lbl_1_data_590[] = "no646matoate-n1_nullJ";
char *lbl_1_data_5A8[] = { lbl_1_data_564, lbl_1_data_57A, lbl_1_data_590 };
char lbl_1_data_5B4[] = "no646matoate-n1_colH";
char lbl_1_data_5C9[] = "no646matoate-n1_colI";
char lbl_1_data_5DE[] = "no646matoate-n1_colJ";
char *lbl_1_data_5F4[] = { lbl_1_data_5B4, lbl_1_data_5C9, lbl_1_data_5DE };
char lbl_1_data_600[] = "no646matoate-n1_nullK";
char lbl_1_data_616[] = "no646matoate-n1_nullL";
char lbl_1_data_62C[] = "no646matoate-n1_nullM";
char *lbl_1_data_644[] = { lbl_1_data_600, lbl_1_data_616, lbl_1_data_62C };
char lbl_1_data_650[] = "no646matoate-n1_colK";
char lbl_1_data_665[] = "no646matoate-n1_colL";
char lbl_1_data_67A[] = "no646matoate-n1_colM";
char *lbl_1_data_690[] = { lbl_1_data_650, lbl_1_data_665, lbl_1_data_67A };
char lbl_1_data_69C[] = "no646matoate-n1_nullN";
char lbl_1_data_6B2[] = "no646matoate-n1_nullO";
char lbl_1_data_6C8[] = "no646matoate-n1_nullP";
char lbl_1_data_6DE[] = "no646matoate-n1_nullQ";
char *lbl_1_data_6F4[] = { lbl_1_data_69C, lbl_1_data_6B2, lbl_1_data_6C8, lbl_1_data_6DE };
char lbl_1_data_704[] = "no646matoate-n1_colN";
char lbl_1_data_719[] = "no646matoate-n1_colO";
char lbl_1_data_72E[] = "no646matoate-n1_colP";
char lbl_1_data_743[] = "no646matoate-n1_colQ";
char *lbl_1_data_758[] = { lbl_1_data_704, lbl_1_data_719, lbl_1_data_72E, lbl_1_data_743 };
char lbl_1_data_768[] = "no646matoate-n1_nullA";
char lbl_1_data_77E[] = "no646matoate-n1_nullB";
char lbl_1_data_794[] = "no646matoate-n1_nullC";
char *lbl_1_data_7AC[] = { lbl_1_data_768, lbl_1_data_77E, lbl_1_data_794 };
char lbl_1_data_7B8[] = "no646matoate-n1_colA";
char lbl_1_data_7CD[] = "no646matoate-n1_colB";
char lbl_1_data_7E2[] = "no646matoate-n1_colC";
char *lbl_1_data_7F8[] = { lbl_1_data_7B8, lbl_1_data_7CD, lbl_1_data_7E2 };
char lbl_1_data_804[] = "no646matoate-n2_nullR";
char lbl_1_data_81A[] = "no646matoate-n2_nullD";
char lbl_1_data_830[] = "no646matoate-n2_nullE";
char lbl_1_data_846[] = "no646matoate-n2_nullF";
char lbl_1_data_85C[] = "no646matoate-n2_nullG";
char *lbl_1_data_874[] = { lbl_1_data_81A, lbl_1_data_830, lbl_1_data_846, lbl_1_data_85C };
char lbl_1_data_884[] = "no646matoate-n2_colD";
char lbl_1_data_899[] = "no646matoate-n2_colE";
char lbl_1_data_8AE[] = "no646matoate-n2_colF";
char lbl_1_data_8C3[] = "no646matoate-n2_colG";
char *lbl_1_data_8D8[] = { lbl_1_data_884, lbl_1_data_899, lbl_1_data_8AE, lbl_1_data_8C3 };
char lbl_1_data_8E8[] = "no646matoate-n2_nullH";
char lbl_1_data_8FE[] = "no646matoate-n2_nullI";
char lbl_1_data_914[] = "no646matoate-n2_nullJ";
char *lbl_1_data_92C[] = { lbl_1_data_8E8, lbl_1_data_8FE, lbl_1_data_914 };
char lbl_1_data_938[] = "no646matoate-n2_colH";
char lbl_1_data_94D[] = "no646matoate-n2_colI";
char lbl_1_data_962[] = "no646matoate-n2_colJ";
char *lbl_1_data_978[] = { lbl_1_data_938, lbl_1_data_94D, lbl_1_data_962 };
char lbl_1_data_984[] = "no646matoate-n2_nullK";
char lbl_1_data_99A[] = "no646matoate-n2_nullL";
char lbl_1_data_9B0[] = "no646matoate-n2_nullM";
char *lbl_1_data_9C8[] = { lbl_1_data_984, lbl_1_data_99A, lbl_1_data_9B0 };
char lbl_1_data_9D4[] = "no646matoate-n2_colK";
char lbl_1_data_9E9[] = "no646matoate-n2_colL";
char lbl_1_data_9FE[] = "no646matoate-n2_colM";
char *lbl_1_data_A14[] = { lbl_1_data_9D4, lbl_1_data_9E9, lbl_1_data_9FE };
char lbl_1_data_A20[] = "no646matoate-n2_nullN";
char lbl_1_data_A36[] = "no646matoate-n2_nullO";
char lbl_1_data_A4C[] = "no646matoate-n2_nullP";
char lbl_1_data_A62[] = "no646matoate-n2_nullQ";
char *lbl_1_data_A78[] = { lbl_1_data_A20, lbl_1_data_A36, lbl_1_data_A4C, lbl_1_data_A62 };
char lbl_1_data_A88[] = "no646matoate-n2_colN";
char lbl_1_data_A9D[] = "no646matoate-n2_colO";
char lbl_1_data_AB2[] = "no646matoate-n2_colP";
char lbl_1_data_AC7[] = "no646matoate-n2_colQ";
char *lbl_1_data_ADC[] = { lbl_1_data_A88, lbl_1_data_A9D, lbl_1_data_AB2, lbl_1_data_AC7 };
char lbl_1_data_AEC[] = "no646matoate-n2_nullA";
char lbl_1_data_B02[] = "no646matoate-n2_nullB";
char lbl_1_data_B18[] = "no646matoate-n2_nullC";
char *lbl_1_data_B30[] = { lbl_1_data_AEC, lbl_1_data_B02, lbl_1_data_B18 };
char lbl_1_data_B3C[] = "no646matoate-n2_colA";
char lbl_1_data_B51[] = "no646matoate-n2_colB";
char lbl_1_data_B66[] = "no646matoate-n2_colC";
char *lbl_1_data_B7C[] = { lbl_1_data_B3C, lbl_1_data_B51, lbl_1_data_B66 };
char lbl_1_data_B88[] = "no646matoate-n3_nullR";
char lbl_1_data_B9E[] = "no646matoate-n3_nullD";
char lbl_1_data_BB4[] = "no646matoate-n3_nullE";
char lbl_1_data_BCA[] = "no646matoate-n3_nullF";
char lbl_1_data_BE0[] = "no646matoate-n3_nullG";
char *lbl_1_data_BF8[] = { lbl_1_data_B9E, lbl_1_data_BB4, lbl_1_data_BCA, lbl_1_data_BE0 };
char lbl_1_data_C08[] = "no646matoate-n3_colD";
char lbl_1_data_C1D[] = "no646matoate-n3_colE";
char lbl_1_data_C32[] = "no646matoate-n3_colF";
char lbl_1_data_C47[] = "no646matoate-n3_colG";
char *lbl_1_data_C5C[] = { lbl_1_data_C08, lbl_1_data_C1D, lbl_1_data_C32, lbl_1_data_C47 };
char lbl_1_data_C6C[] = "no646matoate-n3_nullH";
char lbl_1_data_C82[] = "no646matoate-n3_nullI";
char lbl_1_data_C98[] = "no646matoate-n3_nullJ";
char *lbl_1_data_CB0[] = { lbl_1_data_C6C, lbl_1_data_C82, lbl_1_data_C98 };
char lbl_1_data_CBC[] = "no646matoate-n3_colH";
char lbl_1_data_CD1[] = "no646matoate-n3_colI";
char lbl_1_data_CE6[] = "no646matoate-n3_colJ";
char *lbl_1_data_CFC[] = { lbl_1_data_CBC, lbl_1_data_CD1, lbl_1_data_CE6 };
char lbl_1_data_D08[] = "no646matoate-n3_nullK";
char lbl_1_data_D1E[] = "no646matoate-n3_nullL";
char lbl_1_data_D34[] = "no646matoate-n3_nullM";
char *lbl_1_data_D4C[] = { lbl_1_data_D08, lbl_1_data_D1E, lbl_1_data_D34 };
char lbl_1_data_D58[] = "no646matoate-n3_colK";
char lbl_1_data_D6D[] = "no646matoate-n3_colL";
char lbl_1_data_D82[] = "no646matoate-n3_colM";
char *lbl_1_data_D98[] = { lbl_1_data_D58, lbl_1_data_D6D, lbl_1_data_D82 };
char lbl_1_data_DA4[] = "no646matoate-n3_nullN";
char lbl_1_data_DBA[] = "no646matoate-n3_nullO";
char lbl_1_data_DD0[] = "no646matoate-n3_nullP";
char lbl_1_data_DE6[] = "no646matoate-n3_nullQ";
char *lbl_1_data_DFC[] = { lbl_1_data_DA4, lbl_1_data_DBA, lbl_1_data_DD0, lbl_1_data_DE6 };
char lbl_1_data_E0C[] = "no646matoate-n3_colN";
char lbl_1_data_E21[] = "no646matoate-n3_colO";
char lbl_1_data_E36[] = "no646matoate-n3_colP";
char lbl_1_data_E4B[] = "no646matoate-n3_colQ";
char *lbl_1_data_E60[] = { lbl_1_data_E0C, lbl_1_data_E21, lbl_1_data_E36, lbl_1_data_E4B };
char lbl_1_data_E70[] = "no646matoate-n3_nullA";
char lbl_1_data_E86[] = "no646matoate-n3_nullB";
char lbl_1_data_E9C[] = "no646matoate-n3_nullC";
char *lbl_1_data_EB4[] = { lbl_1_data_E70, lbl_1_data_E86, lbl_1_data_E9C };
char lbl_1_data_EC0[] = "no646matoate-n3_colA";
char lbl_1_data_ED5[] = "no646matoate-n3_colB";
char lbl_1_data_EEA[] = "no646matoate-n3_colC";
char *lbl_1_data_F00[] = { lbl_1_data_EC0, lbl_1_data_ED5, lbl_1_data_EEA };
char lbl_1_data_F0C[] = "no646matoate-n4_nullR";
char lbl_1_data_F22[] = "no646matoate-n4_nullD";
char lbl_1_data_F38[] = "no646matoate-n4_nullE";
char lbl_1_data_F4E[] = "no646matoate-n4_nullF";
char lbl_1_data_F64[] = "no646matoate-n4_nullG";
char *lbl_1_data_F7C[] = { lbl_1_data_F22, lbl_1_data_F38, lbl_1_data_F4E, lbl_1_data_F64 };
char lbl_1_data_F8C[] = "no646matoate-n4_colD";
char lbl_1_data_FA1[] = "no646matoate-n4_colE";
char lbl_1_data_FB6[] = "no646matoate-n4_colF";
char lbl_1_data_FCB[] = "no646matoate-n4_colG";
char *lbl_1_data_FE0[] = { lbl_1_data_F8C, lbl_1_data_FA1, lbl_1_data_FB6, lbl_1_data_FCB };
char lbl_1_data_FF0[] = "no646matoate-n4_nullH";
char lbl_1_data_1006[] = "no646matoate-n4_nullI";
char lbl_1_data_101C[] = "no646matoate-n4_nullJ";
char *lbl_1_data_1034[] = { lbl_1_data_FF0, lbl_1_data_1006, lbl_1_data_101C };
char lbl_1_data_1040[] = "no646matoate-n4_colH";
char lbl_1_data_1055[] = "no646matoate-n4_colI";
char lbl_1_data_106A[] = "no646matoate-n4_colJ";
char *lbl_1_data_1080[] = { lbl_1_data_1040, lbl_1_data_1055, lbl_1_data_106A };
char lbl_1_data_108C[] = "no646matoate-n4_nullK";
char lbl_1_data_10A2[] = "no646matoate-n4_nullL";
char lbl_1_data_10B8[] = "no646matoate-n4_nullM";
char *lbl_1_data_10D0[] = { lbl_1_data_108C, lbl_1_data_10A2, lbl_1_data_10B8 };
char lbl_1_data_10DC[] = "no646matoate-n4_colK";
char lbl_1_data_10F1[] = "no646matoate-n4_colL";
char lbl_1_data_1106[] = "no646matoate-n4_colM";
char *lbl_1_data_111C[] = { lbl_1_data_10DC, lbl_1_data_10F1, lbl_1_data_1106 };
char lbl_1_data_1128[] = "no646matoate-n4_nullN";
char lbl_1_data_113E[] = "no646matoate-n4_nullO";
char lbl_1_data_1154[] = "no646matoate-n4_nullP";
char lbl_1_data_116A[] = "no646matoate-n4_nullQ";
char *lbl_1_data_1180[] = { lbl_1_data_1128, lbl_1_data_113E, lbl_1_data_1154, lbl_1_data_116A };
char lbl_1_data_1190[] = "no646matoate-n4_colN";
char lbl_1_data_11A5[] = "no646matoate-n4_colO";
char lbl_1_data_11BA[] = "no646matoate-n4_colP";
char lbl_1_data_11CF[] = "no646matoate-n4_colQ";
char *lbl_1_data_11E4[] = { lbl_1_data_1190, lbl_1_data_11A5, lbl_1_data_11BA, lbl_1_data_11CF };
char lbl_1_data_11F4[] = "no646matoate-n4_nullA";
char lbl_1_data_120A[] = "no646matoate-n4_nullB";
char lbl_1_data_1220[] = "no646matoate-n4_nullC";
char *lbl_1_data_1238[] = { lbl_1_data_11F4, lbl_1_data_120A, lbl_1_data_1220 };
char lbl_1_data_1244[] = "no646matoate-n4_colA";
char lbl_1_data_1259[] = "no646matoate-n4_colB";
char lbl_1_data_126E[] = "no646matoate-n4_colC";
char *lbl_1_data_1284[] = { lbl_1_data_1244, lbl_1_data_1259, lbl_1_data_126E };
char lbl_1_data_1290[] = "no646matoate-n5_nullR";
char lbl_1_data_12A6[] = "no646matoate-n5_nullD";
char lbl_1_data_12BC[] = "no646matoate-n5_nullE";
char lbl_1_data_12D2[] = "no646matoate-n5_nullF";
char lbl_1_data_12E8[] = "no646matoate-n5_nullG";
char *lbl_1_data_1300[] = { lbl_1_data_12A6, lbl_1_data_12BC, lbl_1_data_12D2, lbl_1_data_12E8 };
char lbl_1_data_1310[] = "no646matoate-n5_colD";
char lbl_1_data_1325[] = "no646matoate-n5_colE";
char lbl_1_data_133A[] = "no646matoate-n5_colF";
char lbl_1_data_134F[] = "no646matoate-n5_colG";
char *lbl_1_data_1364[] = { lbl_1_data_1310, lbl_1_data_1325, lbl_1_data_133A, lbl_1_data_134F };
char lbl_1_data_1374[] = "no646matoate-n5_nullH";
char lbl_1_data_138A[] = "no646matoate-n5_nullI";
char lbl_1_data_13A0[] = "no646matoate-n5_nullJ";
char *lbl_1_data_13B8[] = { lbl_1_data_1374, lbl_1_data_138A, lbl_1_data_13A0 };
char lbl_1_data_13C4[] = "no646matoate-n5_colH";
char lbl_1_data_13D9[] = "no646matoate-n5_colI";
char lbl_1_data_13EE[] = "no646matoate-n5_colJ";
char *lbl_1_data_1404[] = { lbl_1_data_13C4, lbl_1_data_13D9, lbl_1_data_13EE };
char lbl_1_data_1410[] = "no646matoate-n5_nullK";
char lbl_1_data_1426[] = "no646matoate-n5_nullL";
char lbl_1_data_143C[] = "no646matoate-n5_nullM";
char *lbl_1_data_1454[] = { lbl_1_data_1410, lbl_1_data_1426, lbl_1_data_143C };
char lbl_1_data_1460[] = "no646matoate-n5_colK";
char lbl_1_data_1475[] = "no646matoate-n5_colL";
char lbl_1_data_148A[] = "no646matoate-n5_colM";
char *lbl_1_data_14A0[] = { lbl_1_data_1460, lbl_1_data_1475, lbl_1_data_148A };
char lbl_1_data_14AC[] = "no646matoate-n5_nullN";
char lbl_1_data_14C2[] = "no646matoate-n5_nullO";
char lbl_1_data_14D8[] = "no646matoate-n5_nullP";
char lbl_1_data_14EE[] = "no646matoate-n5_nullQ";
char *lbl_1_data_1504[] = { lbl_1_data_14AC, lbl_1_data_14C2, lbl_1_data_14D8, lbl_1_data_14EE };
char lbl_1_data_1514[] = "no646matoate-n5_colN";
char lbl_1_data_1529[] = "no646matoate-n5_colO";
char lbl_1_data_153E[] = "no646matoate-n5_colP";
char lbl_1_data_1553[] = "no646matoate-n5_colQ";
char *lbl_1_data_1568[] = { lbl_1_data_1514, lbl_1_data_1529, lbl_1_data_153E, lbl_1_data_1553 };
char lbl_1_data_1578[] = "no646matoate-n5_nullA";
char lbl_1_data_158E[] = "no646matoate-n5_nullB";
char lbl_1_data_15A4[] = "no646matoate-n5_nullC";
char *lbl_1_data_15BC[] = { lbl_1_data_1578, lbl_1_data_158E, lbl_1_data_15A4 };
char lbl_1_data_15C8[] = "no646matoate-n5_colA";
char lbl_1_data_15DD[] = "no646matoate-n5_colB";
char lbl_1_data_15F2[] = "no646matoate-n5_colC";
char *lbl_1_data_1608[] = { lbl_1_data_15C8, lbl_1_data_15DD, lbl_1_data_15F2 };
char lbl_1_data_1614[] = "no646matoate-kaisi_nullR";
char lbl_1_data_162D[] = "no646matoate-kaisi_nullA";
char lbl_1_data_1646[] = "no646matoate-kaisi_nullB";
char lbl_1_data_165F[] = "no646matoate-kaisi_nullC";
char lbl_1_data_1678[] = "no646matoate-kaisi_nullD";
char *lbl_1_data_1694[] = { lbl_1_data_162D, lbl_1_data_1646, lbl_1_data_165F, lbl_1_data_1678 };
char lbl_1_data_16A4[] = "no646matoate-kaisi_colA";
char lbl_1_data_16BC[] = "no646matoate-kaisi_colB";
char lbl_1_data_16D4[] = "no646matoate-kaisi_colC";
char lbl_1_data_16EC[] = "no646matoate-kaisi_colD";
char *lbl_1_data_1704[] = { lbl_1_data_16A4, lbl_1_data_16BC, lbl_1_data_16D4, lbl_1_data_16EC };
char lbl_1_data_1714[] = "no646matoate-luc_nullR";
char lbl_1_data_172B[] = "no646matoate-luc_nullF";
char lbl_1_data_1742[] = "no646matoate-luc_nullG";
char lbl_1_data_1759[] = "no646matoate-luc_nullH";
char lbl_1_data_1770[] = "no646matoate-luc_nullI";
char lbl_1_data_1787[] = "no646matoate-luc_nullJ";
char lbl_1_data_179E[] = "no646matoate-luc_nullK";
char lbl_1_data_17B5[] = "no646matoate-luc_nullL";
char lbl_1_data_17CC[] = "no646matoate-luc_nullM";
char lbl_1_data_17E3[] = "no646matoate-luc_nullN";
char lbl_1_data_17FA[] = "no646matoate-luc_nullO";
char lbl_1_data_1811[] = "no646matoate-luc_nullP";
char lbl_1_data_1828[] = "no646matoate-luc_nullQ";
char *lbl_1_data_1840[] = { lbl_1_data_172B, lbl_1_data_1742, lbl_1_data_1759, lbl_1_data_1770, lbl_1_data_1787, lbl_1_data_179E, lbl_1_data_17B5, lbl_1_data_17CC, lbl_1_data_17E3, lbl_1_data_17FA, lbl_1_data_1811, lbl_1_data_1828 };
char lbl_1_data_1870[] = "no646matoate-luc_colF";
char lbl_1_data_1886[] = "no646matoate-luc_colG";
char lbl_1_data_189C[] = "no646matoate-luc_colH";
char lbl_1_data_18B2[] = "no646matoate-luc_colI";
char lbl_1_data_18C8[] = "no646matoate-luc_colJ";
char lbl_1_data_18DE[] = "no646matoate-luc_colK";
char lbl_1_data_18F4[] = "no646matoate-luc_colL";
char lbl_1_data_190A[] = "no646matoate-luc_colM";
char lbl_1_data_1920[] = "no646matoate-luc_colN";
char lbl_1_data_1936[] = "no646matoate-luc_colO";
char lbl_1_data_194C[] = "no646matoate-luc_colP";
char lbl_1_data_1962[] = "no646matoate-luc_colQ";
char *lbl_1_data_1978[] = { lbl_1_data_1870, lbl_1_data_1886, lbl_1_data_189C, lbl_1_data_18B2, lbl_1_data_18C8, lbl_1_data_18DE, lbl_1_data_18F4, lbl_1_data_190A, lbl_1_data_1920, lbl_1_data_1936, lbl_1_data_194C, lbl_1_data_1962 };
char lbl_1_data_19A8[] = "no646matoate-luc_nullA";
char lbl_1_data_19BF[] = "no646matoate-luc_nullB";
char lbl_1_data_19D6[] = "no646matoate-luc_nullC";
char lbl_1_data_19ED[] = "no646matoate-luc_nullD";
char lbl_1_data_1A04[] = "no646matoate-luc_nullE";
char *lbl_1_data_1A1C[] = { lbl_1_data_19A8, lbl_1_data_19BF, lbl_1_data_19D6, lbl_1_data_19ED, lbl_1_data_1A04 };
char lbl_1_data_1A30[] = "no646matoate-luc_colA";
char lbl_1_data_1A46[] = "no646matoate-luc_colB";
char lbl_1_data_1A5C[] = "no646matoate-luc_colC";
char lbl_1_data_1A72[] = "no646matoate-luc_colD";
char lbl_1_data_1A88[] = "no646matoate-luc_colE";
char *lbl_1_data_1AA0[] = { lbl_1_data_1A30, lbl_1_data_1A46, lbl_1_data_1A5C, lbl_1_data_1A72, lbl_1_data_1A88 };
M646TARGETDATA lbl_1_data_1AB4[7] = {
    { DATANUM(DATA_m646, 0x3D), DATANUM(DATA_m646, 0x44), lbl_1_data_480,
        { { lbl_1_data_4F0, lbl_1_data_554, 4, 3 },
          { lbl_1_data_5A8, lbl_1_data_5F4, 3, 4 },
          { lbl_1_data_644, lbl_1_data_690, 3, 5 },
          { lbl_1_data_6F4, lbl_1_data_758, 4, 6 },
          { lbl_1_data_7AC, lbl_1_data_7F8, 3, 7 } } },
    { DATANUM(DATA_m646, 0x3E), DATANUM(DATA_m646, 0x45), lbl_1_data_804,
        { { lbl_1_data_874, lbl_1_data_8D8, 4, 3 },
          { lbl_1_data_92C, lbl_1_data_978, 3, 4 },
          { lbl_1_data_9C8, lbl_1_data_A14, 3, 5 },
          { lbl_1_data_A78, lbl_1_data_ADC, 4, 6 },
          { lbl_1_data_B30, lbl_1_data_B7C, 3, 7 } } },
    { DATANUM(DATA_m646, 0x3F), DATANUM(DATA_m646, 0x46), lbl_1_data_B88,
        { { lbl_1_data_BF8, lbl_1_data_C5C, 4, 3 },
          { lbl_1_data_CB0, lbl_1_data_CFC, 3, 4 },
          { lbl_1_data_D4C, lbl_1_data_D98, 3, 5 },
          { lbl_1_data_DFC, lbl_1_data_E60, 4, 6 },
          { lbl_1_data_EB4, lbl_1_data_F00, 3, 7 } } },
    { DATANUM(DATA_m646, 0x40), DATANUM(DATA_m646, 0x47), lbl_1_data_F0C,
        { { lbl_1_data_F7C, lbl_1_data_FE0, 4, 3 },
          { lbl_1_data_1034, lbl_1_data_1080, 3, 4 },
          { lbl_1_data_10D0, lbl_1_data_111C, 3, 5 },
          { lbl_1_data_1180, lbl_1_data_11E4, 4, 6 },
          { lbl_1_data_1238, lbl_1_data_1284, 3, 7 } } },
    { DATANUM(DATA_m646, 0x41), DATANUM(DATA_m646, 0x48), lbl_1_data_1290,
        { { lbl_1_data_1300, lbl_1_data_1364, 4, 3 },
          { lbl_1_data_13B8, lbl_1_data_1404, 3, 4 },
          { lbl_1_data_1454, lbl_1_data_14A0, 3, 5 },
          { lbl_1_data_1504, lbl_1_data_1568, 4, 6 },
          { lbl_1_data_15BC, lbl_1_data_1608, 3, 7 } } },
    { DATANUM(DATA_m646, 0x3C), DATANUM(DATA_m646, 0x43), lbl_1_data_1614,
        { { lbl_1_data_1694, lbl_1_data_1704, 4, 8 },
          { 0x00000000, 0x00000000, 0, 4294967295 },
          { 0x00000000, 0x00000000, 0, 4294967295 },
          { 0x00000000, 0x00000000, 0, 4294967295 },
          { 0x00000000, 0x00000000, 0, 4294967295 } } },
    { DATANUM(DATA_m646, 0x42), DATANUM(DATA_m646, 0x49), lbl_1_data_1714,
        { { 0x00000000, 0x00000000, 0, 4294967295 },
          { 0x00000000, 0x00000000, 0, 4294967295 },
          { 0x00000000, 0x00000000, 0, 4294967295 },
          { lbl_1_data_1840, lbl_1_data_1978, 12, 6 },
          { lbl_1_data_1A1C, lbl_1_data_1AA0, 5, 7 } } },
};
u32 lbl_1_data_1D38[6] = { DATANUM(DATA_m646, 0x30), DATANUM(DATA_m646, 0x32), DATANUM(DATA_m646, 0x34), DATANUM(DATA_m646, 0x36), DATANUM(DATA_m646, 0x38), DATANUM(DATA_m646, 0x3A) };
u32 lbl_1_data_1D50[6] = { DATANUM(DATA_m646, 0x31), DATANUM(DATA_m646, 0x33), DATANUM(DATA_m646, 0x35), DATANUM(DATA_m646, 0x37), DATANUM(DATA_m646, 0x39), DATANUM(DATA_m646, 0x3B) };

void fn_1_8158(OMOBJMAN *objman)
{
    OMOBJ *obj;
    M646TARGETWORK *work;

    obj = omAddObjEx(objman, 30, 6, 6, -1, fn_1_8ACC);
    lbl_1_bss_80 = obj;
    obj->stat |= OM_STAT_MODELPAUSE;
    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M646TARGETWORK), HU_MEMNUM_OVL);
    obj->data = work;
    memset(work, 0, sizeof(M646TARGETWORK));
}

void fn_1_81F8(void) { }

void fn_1_81FC(s16 no, HuVecF *pos)
{
    M646TARGETWORK *work = lbl_1_bss_80->data;
    pos->x = lbl_1_bss_84[no].x;
    pos->y = lbl_1_bss_84[no].y;
    pos->z = lbl_1_bss_84[no].z;
}

void fn_1_8270(OMOBJ *obj)
{
    M646TARGETWORK *work = obj->data;
    HU3D_MODELID mdlId = 0;
    HU3D_MOTIONID motId;
    s32 i;

    fn_1_89EC(obj);
    for (i = 0; i < 6; i++) {
        mdlId = obj->mdlId[i] = Hu3DModelCreateData(lbl_1_data_1D38[i]);
        motId = obj->mtnId[i] = Hu3DJointMotionData(mdlId, lbl_1_data_1D50[i]);
        Hu3DMotionSet(mdlId, motId);
        Hu3DMotionSpeedSet(mdlId, 0.0f);
        Hu3DModelLayerSet(mdlId, 6);
        fn_1_8380(obj, i);
    }
}

#pragma dont_inline on
void fn_1_8380(OMOBJ *obj, s32 grpNo)
{
    M646TARGETWORK *work = obj->data;
    M646TARGETGRP *grp = NULL;
    M646TARGETDATA *data = NULL;
    M646TARGETROW *rowData = NULL;
    u32 type;
    HU3D_MODELID mdlId;
    HU3D_MODELID mdlId2;
    HU3D_MODELID parentMdlId;
    M646TARGET *target;
    HU3D_MODELID targetMdlId;
    s16 j;
    s32 row;
    HU3D_MOTIONID motId;
    HSF_OBJECT *objPtr;
    HSF_OBJECT *collObjPtr;
    M646COLL *coll;
    M646COLL *grpColl;

    grp = &work->grp[grpNo];
    memset(grp, 0, sizeof(M646TARGETGRP));
    type = work->type[grpNo];
    grp->type = type;
    data = &lbl_1_data_1AB4[type];
    mdlId = grp->mdlId = Hu3DModelCreateData(data->mdlFile);
    Hu3DModelLayerSet(mdlId, 4);
    parentMdlId = obj->mdlId[grpNo];
    Hu3DModelHookSet(parentMdlId, lbl_1_data_468[grpNo], mdlId);
    grp->parentMdlId = parentMdlId;
    mdlId2 = grp->mdlId2 = Hu3DModelCreateData(data->mdl2File);
    Hu3DModelHookSet(mdlId, data->hookName, mdlId2);
    Hu3DModelLayerSet(mdlId2, 4);
    Hu3DModelAttrSet(mdlId2, HU3D_ATTR_DISPOFF);
    for (row = 0; row < 5; row++) {
        rowData = &data->row[row];
        for (j = 0; j < rowData->num; j++) {
            target = &grp->target[row][j];
            if (type == 5 && row == 0) {
                targetMdlId = Hu3DModelCreateData(lbl_1_data_2C0[j]);
                motId = target->motId = Hu3DJointMotionData(targetMdlId, lbl_1_data_2D0[j]);
                Hu3DMotionSet(targetMdlId, motId);
                Hu3DMotionSpeedSet(targetMdlId, 0.0f);
            }
            else {
                targetMdlId = Hu3DModelCreateData(lbl_1_data_2E0[row]);
                motId = target->motId = Hu3DJointMotionData(targetMdlId, lbl_1_data_2F4[row]);
                Hu3DMotionSet(targetMdlId, motId);
                Hu3DMotionSpeedSet(targetMdlId, 0.0f);
            }
            target->mdlId = targetMdlId;
            target->hitCnt = 0;
            Hu3DModelHookSet(mdlId, rowData->names[j], targetMdlId);
            target->parentMdlId = mdlId;
            Hu3DModelLayerSet(targetMdlId, 5);
            objPtr = Hu3DModelObjPtrGet(mdlId2, rowData->colNames[grp->num[row]]);
            if (objPtr != NULL) {
                coll = &grp->target[row][j].coll;
                coll->owner = &grp->target[row][j];
                coll->active = 1;
                coll->type = 10;
                coll->unk10 = 11;
                coll->func18 = fn_1_8E74;
                coll->func1C = fn_1_8DAC;
                coll->row = row;
                if (type == 5) {
                    coll->score = rowData->score + j;
                }
                else {
                    coll->score = rowData->score;
                }
                if (type == 5) {
                    Hu3DModelObjPosGet(parentMdlId, rowData->names[j], &lbl_1_bss_84[j]);
                }
                fn_1_48DC(coll, objPtr, parentMdlId, rowData->names[j]);
            }
            grp->num[row]++;
        }
    }
    collObjPtr = Hu3DModelObjPtrGet(mdlId2, lbl_1_data_308[type]);
    if (collObjPtr != NULL) {
        grpColl = &grp->coll;
        grpColl->active = 1;
        grpColl->type = 4;
        grpColl->score = 12;
        grpColl->no = 0;
        grpColl->unk10 = 10;
        grpColl->owner = obj;
        grpColl->func18 = NULL;
        grpColl->func1C = NULL;
        fn_1_436C(grpColl, collObjPtr);
        fn_1_43A0(grpColl);
        fn_1_3EF8(grpColl);
    }
}
#pragma dont_inline reset

void fn_1_8800(OMOBJ *obj)
{
    M646TARGETWORK *work = obj->data;
    M646TARGETGRP *grp = NULL;
    M646TARGETDATA *data = NULL;
    M646TARGETROW *rowData = NULL;
    s32 i = 0;
    s32 row = 0;
    s32 j = 0;
    HuVecF pos;

    for (i = 0; i < 6; i++) {
        grp = &work->grp[i];
        data = &lbl_1_data_1AB4[grp->type];
        Hu3DModelPosGet(obj->mdlId[i], &pos);
        (*grp->coll.u.box.shape)->x = pos.x;
        (*grp->coll.u.box.shape)->y = pos.y;
        (*grp->coll.u.box.shape)->z = pos.z;
        for (row = 0; row < 5; row++) {
            rowData = &data->row[row];
            for (j = 0; j < rowData->num; j++) {
                fn_1_4DD0(&grp->target[row][j].coll);
            }
        }
    }
}

void fn_1_8914(void)
{
    s32 i;
    HU3D_MODELID mdlId;
    for (i = 0; i < 6; i++) {
        mdlId = lbl_1_bss_80->mdlId[i];
        Hu3DMotionSpeedSet(mdlId, 0.0f);
    }
}

void fn_1_8980(void)
{
    s32 i;
    HU3D_MODELID mdlId;
    for (i = 0; i < 6; i++) {
        mdlId = lbl_1_bss_80->mdlId[i];
        Hu3DMotionSpeedSet(mdlId, 1.0f);
    }
}

void fn_1_89EC(OMOBJ *obj)
{
    M646TARGETWORK *work = obj->data;
    s32 unused = 0;
    u32 mask = 0;
    u32 bit = 0;
    u32 n = 0;
    s32 i = 0;

    work->type[i] = 5;
    i++;
    while (mask != 0x1F) {
        n = frand() % 5;
        bit = 1 << n;
        if (!(mask & bit)) {
            work->type[i] = n;
            mask |= bit;
            i++;
        }
    }
    n = frand() % 3;
    work->type[n + 2] = 6;
}

void fn_1_8ACC(OMOBJ *obj)
{
    M646TARGETWORK *work = obj->data;
    M646TARGETWORK *work2 = obj->data;
    HU3D_MODELID mdlId = 0;
    HU3D_MOTIONID motId;
    s32 i;

    fn_1_89EC(obj);
    for (i = 0; i < 6; i++) {
        mdlId = obj->mdlId[i] = Hu3DModelCreateData(lbl_1_data_1D38[i]);
        motId = obj->mtnId[i] = Hu3DJointMotionData(mdlId, lbl_1_data_1D50[i]);
        Hu3DMotionSet(mdlId, motId);
        Hu3DMotionSpeedSet(mdlId, 0.0f);
        Hu3DModelLayerSet(mdlId, 6);
        fn_1_8380(obj, i);
    }
    obj->objFunc = fn_1_8C88;
}

void fn_1_8C88(OMOBJ *obj)
{
    M646TARGETWORK *work = obj->data;
    s32 unused = 0;
    fn_1_8800(obj);
}

s32 fn_1_8DAC(M646COLL *coll)
{
    M646TARGETWORK *work = lbl_1_bss_80->data;
    M646TARGET *target = coll->owner;

    if (target->hitCnt == 0) {
        target->pos.x = coll->u.hit.pos.x;
        target->pos.y = coll->u.hit.pos.y;
        target->pos.z = coll->u.hit.pos.z;
        Hu3DModelHookObjReset(target->parentMdlId, coll->name);
        target->parentMdlId = -1;
        Hu3DModelPosSetV(target->mdlId, &target->pos);
        switch (coll->score) {
            case 3:
            case 4:
            case 5:
            case 6:
            case 7:
            case 8:
            case 9:
            case 10:
            case 11:
                Hu3DMotionSpeedSet(target->mdlId, 1.0f);
                break;
        }
    }
    target->hitCnt++;
    return TRUE;
}

void fn_1_8E74(void) { }

/* Retail file boundary: the score file (0x8E78) starts here. */

typedef struct M646ScoreEntry_s {
    /* 0x00 */ s32 score;
    /* 0x04 */ HUSPR_GROUPID boxId;
    /* 0x08 */ MGSCORE *scoreP;
    /* 0x0C */ s16 charNo;
    /* 0x10 */ s32 espId;
    /* 0x14 */ s32 unk14;
} M646SCOREENTRY; /* size 0x18 */

typedef struct M646ScoreWork_s {
    /* 0x00 */ s32 mode;
    /* 0x04 */ float tpLvl;
    /* 0x08 */ s32 best;
    /* 0x0C */ u16 winMask;
    /* 0x10 */ s32 total;
    /* 0x14 */ s32 newF;
    /* 0x18 */ M646SCOREENTRY entry[5];
} M646SCOREWORK; /* size 0x90 */

typedef struct M646Rank_s {
    s32 no;
    s32 score;
    s32 rank;
} M646RANK;

OMOBJ *lbl_1_bss_B8;

void fn_1_93E0(OMOBJ *obj);
void fn_1_9764(OMOBJ *obj);

float lbl_1_data_1D68[5][2] = { { 70.0f, 60.0f }, { 186.0f, 60.0f }, { 384.0f, 60.0f }, { 500.0f, 60.0f }, { 290.0f, 422.0f } };
u32 lbl_1_data_1D90[14] = { DATANUM(DATA_mgconst, 0x20), DATANUM(DATA_mgconst, 0x21), DATANUM(DATA_mgconst, 0x22), DATANUM(DATA_mgconst, 0x23),
    DATANUM(DATA_mgconst, 0x24), DATANUM(DATA_mgconst, 0x25), DATANUM(DATA_mgconst, 0x26), DATANUM(DATA_mgconst, 0x28), DATANUM(DATA_mgconst, 0x27),
    DATANUM(DATA_mgconst, 0x29), DATANUM(DATA_mgconst, 0x2A), DATANUM(DATA_mgconst, 0x2B), DATANUM(DATA_mgconst, 0x2C), DATANUM(DATA_mgconst, 0x2D) };

void fn_1_8E78(OMOBJMAN *objman)
{
    OMOBJ *obj;
    M646SCOREWORK *work;

    obj = omAddObjEx(objman, 70, 0, 0, -1, fn_1_93E0);
    lbl_1_bss_B8 = obj;
    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M646SCOREWORK), HU_MEMNUM_OVL);
    obj->data = work;
    memset(work, 0, sizeof(M646SCOREWORK));
}

void fn_1_8F00(void) { }

void fn_1_8F04(s32 no, s32 score)
{
    M646SCOREWORK *work;
    M646SCOREENTRY *entry;
    if (no < 4) {
        work = lbl_1_bss_B8->data;
        entry = &work->entry[no];
        score += entry->score;
        if (score > 9999) {
            score = 9999;
        }
        entry->score = score;
    }
}

void fn_1_8F5C(s32 no)
{
    M646SCOREWORK *work;
    M646SCOREENTRY *entry;
    if (no < 4) {
        work = lbl_1_bss_B8->data;
        entry = &work->entry[no];
        entry->score = 0;
    }
}

s32 fn_1_8FA4(s32 no)
{
    M646SCOREWORK *work = lbl_1_bss_B8->data;
    return work->entry[no].score;
}

u16 fn_1_8FD4(void)
{
    M646SCOREWORK *work = lbl_1_bss_B8->data;
    return work->winMask;
}

s32 fn_1_8FFC(void)
{
    M646SCOREWORK *work = lbl_1_bss_B8->data;
    return work->total;
}

s32 fn_1_9024(void)
{
    M646SCOREWORK *work = lbl_1_bss_B8->data;
    s32 i;
    s32 score;

    for (i = 0; i < 4; i++) {
        score = fn_1_8FA4(i);
        if (score >= work->best && score > 0) {
            if (score == work->best) {
                work->winMask |= (1 << i);
            }
            else {
                work->winMask = (1 << i);
                work->newF = 0;
            }
            work->best = score;
        }
    }
    if (work->newF) {
        work->total = work->entry[4].score = work->best;
        MgScoreValueSet(work->entry[4].scoreP, work->entry[4].score);
    }
    return work->newF;
}

void fn_1_9118(void)
{
    M646SCOREWORK *work = lbl_1_bss_B8->data;
    M646RANK rank[4];
    s32 i;
    s32 k;
    s32 j;
    s32 score;
    s32 rankNo;
    s32 no;
    s32 rankPlayer;
    s16 rankS;
    s32 mgPlayer;
    s32 mgScore;

    for (k = 0; k < 4; k++) {
        rank[k].no = k;
        rank[k].score = fn_1_8FA4(k);
        rank[k].rank = 3;
    }
    for (i = 0; i < 4; i++) {
        for (j = i; j < 4; j++) {
            if (i != j && rank[i].score < rank[j].score) {
                no = rank[i].no;
                score = rank[i].score;
                rank[i] = rank[j];
                rank[j].no = no;
                rank[j].score = score;
            }
        }
    }
    if (rank[0].score > 0) {
        rankNo = 0;
        score = -1;
        for (i = 0; i < 4; i++) {
            if (score > rank[i].score) {
                rankNo++;
            }
            rank[i].rank = rankNo;
            score = rank[i].score;
        }
    }
    for (i = 0; i < 4; i++) {
        rankS = rank[i].rank;
        rankPlayer = rank[i].no;
        if (!_CheckFlag(FLAG_MG_PRACTICE)) {
            GwPlayer[rankPlayer].mgCoinBonus = rankS;
        }
        if (_CheckFlag(0x30002)) {
            mgScore = rank[i].score;
            mgPlayer = rank[i].no;
            GwPlayer[mgPlayer].mgScore = mgScore;
        }
    }
}

s32 fn_1_9380(void)
{
    s32 i;
    for (i = 0; i < 4; i++) {
        if (fn_1_8FA4(i)) {
            return FALSE;
        }
    }
    return TRUE;
}

void fn_1_93E0(OMOBJ *obj)
{
    M646SCOREWORK *work = obj->data;
    float scale = 0.7f;
    s32 i;
    M646SCOREENTRY *entry;
    HUSPR_GROUPID boxId;
    MGSCORE *score;
    float digitW;

    for (i = 0; i < 5; i++) {
        entry = &work->entry[i];
        if (i < 4) {
            entry->charNo = GwPlayerConf[i].charNo;
            boxId = MgScoreBoxCreateChar(108, 40, entry->charNo);
            entry->boxId = boxId;
            MgScoreBoxPosSet(boxId, lbl_1_data_1D68[i][0], lbl_1_data_1D68[i][1]);
            MgScoreBoxColorSet(boxId, 64, 64, 64);
            MgScoreBoxDispSet(boxId, FALSE);
            score = MgScoreCreate(DATANUM(DATA_mgconst, 0x31), -1, TRUE);
            entry->scoreP = score;
            MgScoreMaxDigitSet(score, 4);
            MgScoreDispOff(score);
            MgScorePosSet(score, lbl_1_data_1D68[i][0] - 3.0f, 1.0f + lbl_1_data_1D68[i][1]);
            MgScoreColorSet(score, 255, 216, 21);
            MgScorePriSet(score, 10);
            MgScoreDigitWidthGet(score, &digitW);
            MgScoreDigitWidthSet(score, digitW * scale);
            MgScoreDigitScaleSet(score, scale, 1.0f);
        }
        else {
            entry->charNo = -1;
            boxId = MgScoreBoxCreate(158, 40);
            entry->boxId = boxId;
            MgScoreBoxPosSet(boxId, lbl_1_data_1D68[i][0], lbl_1_data_1D68[i][1]);
            MgScoreBoxColorSet(boxId, 64, 64, 64);
            score = MgScoreCreate(DATANUM(DATA_mgconst, 0x31), -1, TRUE);
            entry->scoreP = score;
            MgScoreMaxDigitSet(score, 4);
            work->total = entry->score = 0;
            MgScoreValueSet(score, entry->score);
            MgScorePosSet(score, lbl_1_data_1D68[i][0] - 19.0f, lbl_1_data_1D68[i][1]);
            MgScoreColorSet(score, 66, 255, 122);
            MgScorePriSet(score, 10);
            work->entry[i].espId = espEntry(DATANUM(DATA_mgconst, 0x45), 0, 0);
            espAttrSet(entry->espId, HUSPR_ATTR_NOANIM);
            espBankSet(entry->espId, 0);
            espPosSet(entry->espId, lbl_1_data_1D68[i][0] - 41.0f, lbl_1_data_1D68[i][1]);
            MgScoreBoxDispSet(boxId, FALSE);
            espDispOff(entry->espId);
            MgScoreDispOff(score);
        }
    }
    obj->objFunc = fn_1_9764;
}

void fn_1_9764(OMOBJ *obj)
{
    M646SCOREWORK *work = obj->data;
    s32 i;
    M646SCOREENTRY *entry;

    switch (work->mode) {
        case 0:
            if (MgSeqModeGet() != 5) {
                break;
            }
            work->mode++;
            work->tpLvl = 0.0f;
            for (i = 0; i < 4; i++) {
                entry = &work->entry[i];
                MgScoreBoxDispSet(entry->boxId, TRUE);
                MgScoreDispOn(entry->scoreP);
            }
        case 1:
            if ((work->tpLvl += 0.1) >= 1.0) {
                work->mode++;
            }
            for (i = 0; i < 4; i++) {
                entry = &work->entry[i];
                MgScoreBoxTPLvlSet(entry->boxId, work->tpLvl);
                MgScoreTPLvlSet(entry->scoreP, work->tpLvl);
            }
            break;
        case 2:
            break;
    }
    for (i = 0; i < 4; i++) {
        entry = &work->entry[i];
        if (entry->score > 9999) {
            entry->score = 9999;
        }
        MgScoreValueSet(entry->scoreP, entry->score);
    }
}

/* Retail file boundary: the com file (0x98E0) starts here. */

typedef struct M646Com_s {
    /* 0x00 */ OMOBJ *obj;
    /* 0x04 */ s32 comF;
} M646COM;

typedef struct M646ComTarget_s {
    /* 0x00 */ M646TARGET *target;
    /* 0x04 */ s16 row;
    /* 0x08 */ float x;
    /* 0x0C */ float y;
} M646COMTARGET;

typedef struct M646ComWork_s {
    /* 0x000 */ M646COM *com[4];
    /* 0x010 */ s16 mode;
    /* 0x014 */ s32 timer;
    /* 0x018 */ M646COMTARGET target[17];
    /* 0x128 */ s32 targetNum;
    /* 0x12C */ M646COMTARGET *rowTarget[5][12];
    /* 0x21C */ s32 rowNum[5];
    /* 0x230 */ s32 lockNum;
    /* 0x234 */ s32 demoEndF;
    /* 0x238 */ s32 endF;
} M646COMWORK; /* size 0x23C */

typedef struct M646ComParam_s {
    /* 0x00 */ s16 rangeMul;
    /* 0x02 */ s16 wait;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ s32 unk8;
} M646COMPARAM;

OMOBJ *lbl_1_bss_C0;

void fn_1_9978(OMOBJ *obj);
void fn_1_99A4(OMOBJ *obj);
void fn_1_9CD8(OMOBJ *obj);
void fn_1_9E3C(OMOBJ *obj);
void fn_1_9F80(OMOBJ *obj);
void fn_1_A124(void);
void fn_1_A158(void);
s32 fn_1_A34C(M646COM *com);
void fn_1_A4E8(M646COM *com);
void fn_1_A85C(M646COM *com, M646COMTARGET *comTarget);
M646COMTARGET *fn_1_A8E0(M646COM *com);
M646COMTARGET *fn_1_ABB0(M646COM *com);
M646COMTARGET *fn_1_AE64(M646COM *com);
M646COMTARGET *fn_1_B07C(M646COM *com);
float fn_1_B2BC(M646COM *com);
int abs(int x);

M646COMPARAM lbl_1_data_1DC8[4] = { { 50, 40, 560, 0 }, { 60, 30, 720, 0 }, { 60, 10, 1661, 0 }, { 50, 5, 2350, 0 } };

void fn_1_98E0(OMOBJMAN *objman)
{
    OMOBJ *obj;
    M646COMWORK *work;

    obj = lbl_1_bss_C0 = omAddObjEx(objman, 70, 0, 0, -1, fn_1_9978);
    obj->stat |= OM_STAT_MODELPAUSE;
    work = obj->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M646COMWORK), HU_MEMNUM_OVL);
    memset(work, 0, sizeof(M646COMWORK));
}

void fn_1_9978(OMOBJ *obj)
{
    M646COMWORK *work = obj->data;
    work->mode = 0;
    obj->objFunc = fn_1_99A4;
}

#pragma dont_inline on
void fn_1_99A4(OMOBJ *obj)
{
    M646COMWORK *work = obj->data;
    s16 i;
    HuVecF pos;

    switch (work->mode) {
        case 0:
            if (MgSeqModeGet() == 2) {
                work->demoEndF = 0;
                work->mode++;
            }
            break;
        case 1:
            fn_1_1E4(0);
            for (i = 0; i < 4; i++) {
                fn_1_81FC(i, &pos);
                fn_1_59E0(i, &pos);
            }
            work->timer = 0;
            work->mode++;
            break;
        case 2:
            if (fn_1_2CC()) {
                work->mode++;
            }
            break;
        case 3:
            fn_1_5850(0);
            work->mode++;
            break;
        case 4:
            if (fn_1_57DC(0)) {
                fn_1_5964(0, 1);
                work->mode++;
            }
            break;
        case 5:
            fn_1_589C(0);
            work->timer = 0;
            work->mode++;
            break;
        case 6:
            if (work->timer > 22) {
                work->mode++;
            }
            break;
        case 7:
            fn_1_5850(1);
            work->mode++;
            break;
        case 8:
            if (fn_1_57DC(1)) {
                fn_1_5964(1, 1);
                work->mode++;
            }
            break;
        case 9:
            fn_1_589C(1);
            work->timer = 0;
            work->mode++;
            break;
        case 10:
            if (work->timer > 22) {
                work->mode++;
            }
            break;
        case 11:
            fn_1_5850(2);
            work->mode++;
            break;
        case 12:
            if (fn_1_57DC(2)) {
                fn_1_5964(2, 1);
                work->mode++;
            }
            break;
        case 13:
            fn_1_589C(2);
            work->timer = 0;
            work->mode++;
            break;
        case 14:
            if (work->timer > 22) {
                work->mode++;
            }
            break;
        case 15:
            fn_1_5850(3);
            work->mode++;
            break;
        case 16:
            if (fn_1_57DC(3)) {
                fn_1_5964(3, 1);
                work->mode++;
            }
            break;
        case 17:
            fn_1_589C(3);
            work->timer = 0;
            work->mode++;
            break;
        case 18:
            if (work->timer > 32) {
                work->mode++;
            }
            break;
        case 19:
            work->demoEndF = 1;
            work->mode++;
            break;
        case 20:
            if (MgSeqModeGet() == 3) {
                work->mode = 0;
                obj->objFunc = fn_1_9CD8;
            }
            break;
    }
    work->timer++;
}
#pragma dont_inline reset

void fn_1_9CD8(OMOBJ *obj)
{
    M646COMWORK *work = obj->data;
    M646COM **com = NULL;
    s32 i = 0;

    if (MgSeqModeGet() > 5) {
        work->mode = 0;
        obj->objFunc = fn_1_9E3C;
    }
    switch (work->mode) {
        case 0:
            if (MgSeqModeGet() == 5) {
                work->mode++;
            }
            break;
        case 1:
            fn_1_A124();
            fn_1_A158();
            work->mode++;
            break;
        case 2:
            for (i = 0; i < 4; i++) {
                com = &work->com[i];
                if ((*com)->comF && fn_1_A34C(*com)) {
                    fn_1_A4E8(*com);
                }
            }
            work->mode++;
            break;
        case 3:
            for (i = 0; i < 4; i++) {
                com = &work->com[i];
                if ((*com)->comF && fn_1_A34C(*com)) {
                    work->mode = 1;
                }
            }
            break;
    }
}

#pragma dont_inline on
void fn_1_9E3C(OMOBJ *obj)
{
    M646COMWORK *work = obj->data;
    M646COM **com = NULL;
    s32 i;
    s32 num;

    switch (work->mode) {
        case 0:
            work->endF = 0;
            if (MgSeqModeGet() == 7) {
                for (i = 0; i < 4; i++) {
                    com = &work->com[i];
                    fn_1_5634((*com)->obj);
                }
                work->mode++;
            }
            break;
        case 1:
            num = 0;
            for (i = 0; i < 4; i++) {
                com = &work->com[i];
                if (!fn_1_5694((*com)->obj)) {
                    num++;
                }
            }
            if (num == 4) {
                work->mode++;
            }
            break;
        case 2:
            for (i = 0; i < 4; i++) {
                com = &work->com[i];
                fn_1_5A64((*com)->obj, 0);
            }
            work->endF = 1;
            work->mode = 0;
            obj->objFunc = fn_1_9F80;
            break;
    }
}

void fn_1_9F80(OMOBJ *obj)
{
    M646COMWORK *work = obj->data;
    s32 i = 0;

    switch (work->mode) {
        case 0:
            if (MgSeqModeGet() == 8) {
                if (!_CheckFlag(0x30002)) {
                    fn_1_55A0();
                    if (!fn_1_9380()) {
                        HuAudJinglePlay(67);
                    }
                    else {
                        HuAudJinglePlay(69);
                    }
                }
                work->mode++;
            }
            break;
        case 1:
            break;
    }
}
#pragma dont_inline reset

void fn_1_A028(OMOBJ *obj)
{
    M646PLAYERWORK *player = obj->data;
    s32 *comF = &player->comF;
    M646COMWORK *work = lbl_1_bss_C0->data;
    M646COM **com = &work->com[player->no];

    if (work->mode == 0) {
        *com != NULL;
        *com = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M646COM), HU_MEMNUM_OVL);
        if (*com) {
            (*com)->obj = obj;
            (*com)->comF = *comF;
        }
    }
}

s32 fn_1_A0D4(void)
{
    M646COMWORK *work = lbl_1_bss_C0->data;
    return work->demoEndF;
}

s32 fn_1_A0FC(void)
{
    M646COMWORK *work = lbl_1_bss_C0->data;
    return work->endF;
}

void fn_1_A124(void)
{
    M646COMWORK *work = lbl_1_bss_C0->data;
    work->targetNum = 0;
    work->lockNum = 0;
}

void fn_1_A158(void)
{
    M646TARGETWORK *tgtWork = lbl_1_bss_80->data;
    M646TARGETGRP *grp = NULL;
    M646TARGETDATA *data = NULL;
    M646TARGETROW *rowData = NULL;
    M646COLL *coll = NULL;
    M646COMWORK *work = lbl_1_bss_C0->data;
    M646COMTARGET *comTarget = NULL;
    s32 loopF = TRUE;
    s16 grpNo;
    s32 row;
    s16 j;
    M646TARGET *target;

    memset(work->rowTarget, 0, sizeof(work->rowTarget));
    memset(work->rowNum, 0, sizeof(work->rowNum));
    while (loopF) {
        for (grpNo = 1; grpNo < 6; grpNo++) {
            grp = &tgtWork->grp[grpNo];
            data = &lbl_1_data_1AB4[grp->type];
            for (row = 0; row < 5; row++) {
                rowData = &data->row[row];
                for (j = 0; j < grp->num[row]; j++) {
                    target = &grp->target[row][j];
                    if (target->hitCnt != 0 || target->lockF != 0) {
                        continue;
                    }
                    comTarget = &work->target[work->targetNum];
                    comTarget->target = target;
                    coll = &target->coll;
                    if (coll->u.hit.pos.y > 620.0f || coll->u.hit.pos.y < 176.0f) {
                        continue;
                    }
                    comTarget->row = row;
                    comTarget->target->lockF = 0;
                    work->targetNum++;
                    work->rowTarget[row][work->rowNum[row]] = comTarget;
                    work->rowNum[row]++;
                    if (work->targetNum >= 17) {
                        loopF = FALSE;
                        break;
                    }
                }
            }
        }
        loopF = FALSE;
    }
}

s32 fn_1_A34C(M646COM *com)
{
    M646COMWORK *work = lbl_1_bss_C0->data;
    M646PLAYERWORK *player;

    if (com->comF) {
        player = com->obj->data;
        if (!player->comAimF && !player->comMoveF) {
            return TRUE;
        }
    }
    return FALSE;
}

void fn_1_A3AC(M646COM *com, M646COMTARGET *comTarget)
{
    M646PLAYERWORK *player = com->obj->data;
    s32 range;

    comTarget->target = NULL;
    comTarget->row = 0;
    range = 813;
    comTarget->x = frand() % range;
    comTarget->x += -404.0f;
    range = 412;
    comTarget->y = frand() % range;
    comTarget->y += 192.0f;
    player->comWait = lbl_1_data_1DC8[player->comDif].wait;
    player->comOfsX = player->comOfsY = 0.0f;
    player->comRange = 10.0f;
}

void fn_1_A4E8(M646COM *com)
{
    M646COMTARGET *result = NULL;
    M646PLAYERWORK *player = com->obj->data;
    M646COMTARGET local = { 0 };
    s16 n;

    switch (player->comDif) {
        case 0:
            if (player->comWait > 0) {
                player->comWait--;
                result = NULL;
            }
            n = player->comShotNum % 5;
            if (n == 0) {
                fn_1_A3AC(com, &local);
                result = &local;
            }
            else {
                result = fn_1_A8E0(com);
            }
            break;
        case 1:
            if (player->comWait > 0) {
                player->comWait--;
                result = NULL;
            }
            n = player->comShotNum % 3;
            if (n == 0) {
                fn_1_A3AC(com, &local);
                result = &local;
            }
            else {
                result = fn_1_ABB0(com);
            }
            break;
        case 2:
            result = fn_1_AE64(com);
            break;
        case 3:
            result = fn_1_B07C(com);
            break;
    }
    if (result) {
        fn_1_A85C(com, result);
    }
}

void fn_1_A85C(M646COM *com, M646COMTARGET *comTarget)
{
    M646COMWORK *work = lbl_1_bss_C0->data;
    M646PLAYERWORK *player = com->obj->data;
    M646TARGET *target = comTarget->target;

    player->comTarget = comTarget->target;
    player->comAimF = 1;
    player->comMoveF = 1;
    player->comX = comTarget->x;
    player->comY = comTarget->y;
    if (target) {
        target->lockF = 1;
    }
    work->lockNum++;
}

M646COMTARGET *fn_1_A8E0(M646COM *com)
{
    M646COMWORK *work = lbl_1_bss_C0->data;
    M646COMTARGET *best = NULL;
    M646PLAYERWORK *player = com->obj->data;
    M646COLL *coll = NULL;
    s16 row = 0;
    s16 j = 0;
    double minDist = 10000.0;
    s16 k;
    s16 num = 0;
    s16 odd = player->comShotNum % 2;
    M646COMTARGET *list[12];
    HuVecF aim;
    HuVecF pos;
    float dist;

    if (player->comWait > 0) {
        return NULL;
    }
    aim.x = player->aimPos.x;
    aim.y = player->aimPos.y;
    aim.z = player->aimPos.z;
    for (row = 0; row < 4; row++) {
        best = NULL;
        for (j = 0; j < work->rowNum[row]; j++) {
            list[num] = work->rowTarget[row][j];
            if (list[num]->target->lockF == 0) {
                num++;
            }
        }
        for (k = 0; k < num; k++) {
            coll = &list[k]->target->coll;
            pos.x = coll->u.hit.pos.x;
            pos.y = coll->u.hit.pos.y;
            pos.z = coll->u.hit.pos.z;
            dist = fn_1_2968(pos, aim);
            if (dist < minDist) {
                minDist = dist;
                best = list[k];
            }
        }
        if (best) {
            player->comRange = fn_1_B2BC(com);
            player->comWait = lbl_1_data_1DC8[player->comDif].wait;
            player->comOfsX = frand() % 50;
            player->comOfsY = frand() % 40;
            return best;
        }
    }
    return NULL;
}

M646COMTARGET *fn_1_ABB0(M646COM *com)
{
    M646COMWORK *work = lbl_1_bss_C0->data;
    M646COMTARGET *best = NULL;
    M646PLAYERWORK *player = com->obj->data;
    M646COLL *coll = NULL;
    s16 row = 0;
    s16 j = 0;
    double minDist = 10000.0;
    s16 k;
    s16 num = 0;
    M646COMTARGET *list[12];
    HuVecF aim;
    HuVecF pos;
    float dist;

    if (player->comWait > 0) {
        return NULL;
    }
    aim.x = player->aimPos.x;
    aim.y = player->aimPos.y;
    aim.z = player->aimPos.z;
    for (row = 0; row < 4; row++) {
        best = NULL;
        for (j = 0; j < work->rowNum[row]; j++) {
            list[num] = work->rowTarget[row][j];
            if (list[num]->target->lockF == 0) {
                num++;
            }
        }
        for (k = 0; k < num; k++) {
            coll = &list[k]->target->coll;
            pos.x = coll->u.hit.pos.x;
            pos.y = coll->u.hit.pos.y;
            pos.z = coll->u.hit.pos.z;
            dist = fn_1_2968(pos, aim);
            if (dist < minDist) {
                minDist = dist;
                best = list[k];
            }
        }
        if (best) {
            player->comRange = fn_1_B2BC(com);
            player->comWait = lbl_1_data_1DC8[player->comDif].wait;
            player->comOfsX = frand() % 30;
            player->comOfsY = frand() % 30;
            return best;
        }
    }
    return NULL;
}

M646COMTARGET *fn_1_AE64(M646COM *com)
{
    M646COMWORK *work = lbl_1_bss_C0->data;
    M646COMTARGET *best = NULL;
    M646PLAYERWORK *player = com->obj->data;
    HuVecF zero = { 0.0f, 0.0f, 0.0f };
    s16 row = 0;
    s16 j = 0;
    M646COLL *coll = NULL;
    double minDist = 10000.0;
    M646COMTARGET *comTarget;
    HuVecF pos;
    float dist;

    if (player->comWait > 0) {
        player->comWait--;
        if (player->comWait < 0) {
            player->comWait = 0;
        }
        return NULL;
    }
    for (row = 3; row >= 0; row--) {
        for (j = 0; j < work->rowNum[row]; j++) {
            comTarget = work->rowTarget[row][j];
            if (comTarget->target->lockF == 0) {
                coll = &comTarget->target->coll;
                pos.x = coll->u.hit.pos.x;
                pos.y = coll->u.hit.pos.y;
                pos.z = coll->u.hit.pos.z;
                dist = fn_1_2968(pos, zero);
                if (dist < minDist) {
                    minDist = dist;
                    best = comTarget;
                }
            }
        }
    }
    if (best) {
        player->comRange = fn_1_B2BC(com);
        player->comWait = lbl_1_data_1DC8[player->comDif].wait;
        player->comOfsX = 0.0f;
        player->comOfsY = 0.0f;
        return best;
    }
    return NULL;
}

M646COMTARGET *fn_1_B07C(M646COM *com)
{
    M646COMWORK *work = lbl_1_bss_C0->data;
    M646COMTARGET *best = NULL;
    M646PLAYERWORK *player = com->obj->data;
    M646COLL *coll = NULL;
    s16 row = 0;
    s16 j = 0;
    double minDist = 10000.0;
    s16 k;
    s16 num = 0;
    M646COMTARGET *list[12];
    HuVecF aim;
    HuVecF pos;
    float dist;

    aim.x = player->aimPos.x;
    aim.y = player->aimPos.y;
    aim.z = player->aimPos.z;
    for (row = 3; row >= 0; row--) {
        best = NULL;
        for (j = 0; j < work->rowNum[row]; j++) {
            list[num] = work->rowTarget[row][j];
            if (list[num]->target->lockF == 0) {
                num++;
            }
        }
        for (k = 0; k < num; k++) {
            coll = &list[k]->target->coll;
            pos.x = coll->u.hit.pos.x;
            pos.y = coll->u.hit.pos.y;
            pos.z = coll->u.hit.pos.z;
            dist = fn_1_2968(pos, aim);
            if (dist < minDist) {
                minDist = dist;
                best = list[k];
            }
        }
        if (best) {
            player->comRange = fn_1_B2BC(com);
            player->comWait = lbl_1_data_1DC8[player->comDif].wait;
            player->comOfsX = 0.0f;
            player->comOfsY = 0.0f;
            return best;
        }
    }
    return NULL;
}

float fn_1_B2BC(M646COM *com)
{
    M646PLAYERWORK *player = com->obj->data;
    s32 rnd;
    float range;
    float rate;

    rnd = abs(frand());
    rnd = rnd % 10;
    rate = 0.1f * rnd;
    range = rate * lbl_1_data_1DC8[player->comDif].rangeMul;
    return range;
}

/* Retail file boundary: the sound file (0xB3C0) starts here. */

void fn_1_B3C0(HuVecF *pos, s32 seNo)
{
    s16 vol;
    s16 camBit;
    s16 pan;
    HuVecF pos2D;
    float t;

    camBit = 1;
    Hu3D3Dto2D(pos, camBit, &pos2D);
    if (pos2D.x > 608.0f) {
        pan = 80;
    }
    else if (pos2D.x < 32.0f) {
        pan = 48;
    }
    else {
        t = (pos2D.x - 32.0f) / 576.0f;
        pan = (int)(32.0f * t) + 48;
    }
    vol = 127;
    HuAudFXPlayVolPan(seNo, vol, pan);
}

int fn_1_B4BC(s32 seNo)
{
    return HuAudFXPlayVolPan(seNo, 127, 64);
}

/* @@END@@ */
