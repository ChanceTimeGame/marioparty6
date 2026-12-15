/* Retail keeps include/math.h out of this file (no sqrtf statics in its .rodata). */
#define _MATH_H
#include "REL/m646Dll/m646.h"

#define M_PI 3.141592653589793

double atan2(double y, double x);

OMOBJ *lbl_1_bss_70[4];

HuVecF lbl_1_data_190[4] = { { 356.0f, 0.0f, 0.0f }, { 119.0f, 0.0f, 0.0f }, { -119.0f, 0.0f, 0.0f }, { -356.0f, 0.0f, 0.0f } };
char lbl_1_data_1C0[] = "gun1p_null";
char lbl_1_data_1CB[] = "gun2p_null";
char lbl_1_data_1D6[] = "gun3p_null";
char lbl_1_data_1E1[] = "gun4p_null";
char *lbl_1_data_1EC[4] = { lbl_1_data_1C0, lbl_1_data_1CB, lbl_1_data_1D6, lbl_1_data_1E1 };
s32 lbl_1_data_1FC[4] = { DATANUM(DATA_m646, 0x0E), DATANUM(DATA_m646, 0x0F), DATANUM(DATA_m646, 0x10), DATANUM(DATA_m646, 0x11) };
s32 lbl_1_data_20C[4] = { DATANUM(DATA_m646, 0x16), DATANUM(DATA_m646, 0x17), DATANUM(DATA_m646, 0x18), DATANUM(DATA_m646, 0x19) };
s8 lbl_1_data_21C[14] = { 0, 0, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0 };
s8 lbl_1_data_22A[14] = { 0 };
s32 lbl_1_data_238[7] = { 1, 0, 0, 0, 0, 1, 1 };
s32 lbl_1_data_254[7] = { DATANUM(DATA_mariomot, 0x00), DATANUM(DATA_mariomot, 0x06), DATANUM(DATA_mariomot, 0x07), DATANUM(DATA_mario, 0x25), DATANUM(DATA_mario, 0x26), DATANUM(DATA_mario, 0x27), DATANUM(DATA_mariomot, 0x01) };
char lbl_1_data_270[] = "ske_head";
char lbl_1_data_279[] = "ske_R_arm1";

void fn_1_543C(OMOBJMAN *objman)
{
    OMOBJ *obj = NULL;
    M646PLAYERWORK *work = NULL;
    s32 i = 0;

    for (i = 0; i < 4; i++) {
        obj = lbl_1_bss_70[i] = omAddObjEx(objman, 110, 3, 7, -1, fn_1_6E20);
        work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M646PLAYERWORK), HU_MEMNUM_OVL);
        obj->data = work;
        memset(work, 0, sizeof(M646PLAYERWORK));
        work->playerNo = i;
        work->type = GwPlayerConf[i].type;
        work->comDif = -1;
        if (work->type != 0) {
            work->comDif = GwPlayerConf[i].comDif;
        }
    }
}

void fn_1_5540(void)
{
    CharModelKill(-1);
}

void fn_1_5564(s16 playerNo, s32 flag)
{
    OMOBJ *obj = lbl_1_bss_70[playerNo];
    M646PLAYERWORK *work = obj->data;

    work->winF = flag;
}

void fn_1_55A0(void)
{
    OMOBJ *obj = NULL;
    M646PLAYERWORK *work = NULL;
    s32 i = 0;
    s32 motNo;

    for (i = 0; i < 4; i++) {
        obj = lbl_1_bss_70[i];
        work = obj->data;
        motNo = 2;
        if (work->winF) {
            motNo = 1;
        }
        fn_1_5A64(obj, motNo);
    }
}

void fn_1_5634(OMOBJ *obj)
{
    M646PLAYERWORK *work = obj->data;

    work->rotF = 1;
    work->rotStart = obj->rot.y;
    work->rotTime = 0.0f;
    fn_1_5A64(obj, 6);
}

s32 fn_1_5694(OMOBJ *obj)
{
    M646PLAYERWORK *work = obj->data;
    float start = work->rotStart;
    float rotY;

    if (work->rotF) {
        if (work->rotTime > 30.0f) {
            work->rotTime = 30.0f;
            work->rotF = 0;
        }
        if (work->rotStart < 0.0f) {
            rotY = start + (-180.0f - start) * (work->rotTime / 30.0f);
        }
        else {
            rotY = start + (180.0f - start) * (work->rotTime / 30.0f);
        }
        omSetRot(obj, 0.0f, rotY, 0.0f);
        work->rotTime += 1.0f;
    }
    return work->rotF;
}

BOOL fn_1_57DC(s16 playerNo)
{
    OMOBJ *obj = lbl_1_bss_70[playerNo];
    M646PLAYERWORK *work = obj->data;
    HU3D_MODELID mdlId = obj->mdlId[0];

    if (Hu3DMotionEndCheck(mdlId)) {
        return TRUE;
    }
    return FALSE;
}

void fn_1_5850(s16 playerNo)
{
    OMOBJ *obj = lbl_1_bss_70[playerNo];

    fn_1_5A64(obj, 3);
}

void fn_1_589C(s16 playerNo)
{
    OMOBJ *obj = lbl_1_bss_70[playerNo];
    M646PLAYERWORK *work = obj->data;

    fn_1_5A64(obj, 4);
    fn_1_23D0(work->shotPos, 0.3, work->shotVel, obj);
    fn_1_B3C0(&work->shotPos, 0x7C1);
}

void fn_1_5964(s16 playerNo, s32 flag)
{
    OMOBJ *obj = lbl_1_bss_70[playerNo];
    HU3D_MODELID mdlId = obj->mdlId[2];

    if (flag) {
        Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
    }
    else {
        Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
    }
}

void fn_1_59E0(s16 playerNo, HuVecF *pos)
{
    OMOBJ *obj = lbl_1_bss_70[playerNo];
    M646PLAYERWORK *work = obj->data;
    HU3D_MODELID mdlId = obj->mdlId[2];

    work->pos.x = pos->x;
    work->pos.y = pos->y;
    Hu3DModelPosSetV(mdlId, &work->pos);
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

    PSVECSubtract(&work->pos, &work->target, &dir);
    PSVECNormalize(&dir, &dir);
    rotY = 90.0 - 180.0 * (atan2(dir.z, dir.x) / M_PI);
    omSetRot(obj, 0.0f, rotY, 0.0f);
}

void fn_1_5C98(OMOBJ *obj)
{
    M646PLAYERWORK *work = obj->data;
    HU3D_MODELID mdlId = obj->mdlId[0];
    HuVecF dir;
    HuVecF pos;

    Hu3DModelObjPosGet(mdlId, lbl_1_data_1EC[work->playerNo], &pos);
    dir.x = work->pos.x - pos.x;
    dir.y = work->pos.y - pos.y;
    dir.z = (120.0f + work->pos.z) - pos.z;
    PSVECNormalize(&dir, &dir);
    work->shotPos = pos;
    work->shotVel.x = 40.0f * dir.x;
    work->shotVel.y = 40.0f * dir.y;
    work->shotVel.z = 40.0f * dir.z;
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
    VECSubtract(&work2->pos, &pos, &dir);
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
    VECSubtract(&work->pos, &pos, &dir);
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

    mdlId = obj->mdlId[2] = Hu3DModelCreateData(lbl_1_data_20C[work->playerNo]);
    Hu3DModelLayerSet(mdlId, 7);
    Hu3DModelAttrSet(obj->mdlId[2], HU3D_ATTR_DISPOFF);
    work->pos.x = 0.0f;
    work->pos.y = 0.0f;
    work->pos.z = lbl_1_bss_84[0].z - 120.0f;
    Hu3DModelScaleSet(mdlId, 1.0f, 1.0f, 1.0f);
    Hu3DModelPosSetV(mdlId, &work->pos);
}

void fn_1_6658(OMOBJ *obj)
{
    M646PLAYERWORK *work = obj->data;
    HU3D_MODELID mdlId = obj->mdlId[2];

    work->stkX = 0.15f * -HuPadStkX[work->padNo];
    work->stkY = 0.15f * HuPadStkY[work->padNo];
    work->pos.x += work->stkX;
    work->pos.y += work->stkY;
    if (work->pos.x > 425.0f) {
        work->pos.x = 425.0f;
    }
    if (work->pos.x < -420.0f) {
        work->pos.x = -420.0f;
    }
    if (work->pos.y > 620.0f) {
        work->pos.y = 620.0f;
    }
    if (work->pos.y < 176.0f) {
        work->pos.y = 176.0f;
    }
    Hu3DModelPosSetV(mdlId, &work->pos);
}

#pragma push
#pragma dont_inline on
void fn_1_680C(OMOBJ *obj)
{
    M646PLAYERWORK *work = obj->data;
    M646TARGET *target = NULL;
    M646COLLCYL *coll = NULL;
    HU3D_MODELID mdlId = obj->mdlId[2];
    HuVecF aim;
    HuVecF dir;
    HuVecF pos = { 0.0f, 0.0f, 0.0f };
    float range;
    double dist;

    target = work->comTarget;
    if (target) {
        coll = &work->comTarget->coll;
        pos.x = coll->xf.pos.x + work->comOfsX;
        pos.y = 50.0f + coll->xf.pos.y + work->comOfsY;
        pos.z = coll->xf.pos.z;
        if (coll->xf.pos.y > 560.0f) {
            work->comAimF = 0;
            work->comMoveF = 0;
            work->comWait = 0;
        }
        if (work->comTarget->hitCnt > 0) {
            work->comAimF = 0;
            work->comMoveF = 0;
            work->comWait = 0;
        }
        dir.x = pos.x - work->pos.x;
        dir.y = pos.y - work->pos.y;
        dir.z = pos.z - (120.0f + work->pos.z);
    }
    else {
        pos.x = work->comX;
        pos.y = work->comY;
        pos.z = 120.0f + work->pos.z;
        dir.x = pos.x - work->pos.x;
        dir.y = pos.y - work->pos.y;
        dir.z = 0.0f;
    }
    VECNormalize(&dir, &dir);
    dir.x *= 6.5f;
    dir.y *= 6.5f;
    dir.z *= 6.5f;
    work->pos.x += dir.x;
    work->pos.y += dir.y;
    if (work->pos.x > 425.0f) {
        work->pos.x = 425.0f;
    }
    if (work->pos.x < -420.0f) {
        work->pos.x = -420.0f;
    }
    if (work->pos.y > 620.0f) {
        work->pos.y = 620.0f;
    }
    if (work->pos.y < 176.0f) {
        work->pos.y = 176.0f;
    }
    aim.x = work->pos.x;
    aim.y = work->pos.y;
    aim.z = 120.0f + work->pos.z;
    range = 3.0f;
    range += work->comRange;
    dist = fn_1_2968(aim, pos);
    if (dist < range) {
        work->comMoveF = 0;
    }
    Hu3DModelPosSetV(mdlId, &work->pos);
}
#pragma pop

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
    no = work->playerNo;
    work->charNo = charNo = GwPlayerConf[no].charNo;
    work->padNo = GwPlayerConf[no].padNo;
    mdlId = obj->mdlId[0] = CharModelCreate(work->charNo, 4);
    for (i = 0; i < 7; i++) {
        work->motId[i] = CharMotionCreate(charNo, lbl_1_data_254[i]);
    }
    CharMotionDataClose(charNo);
    fn_1_5A64(obj, 5);
    work->stkX = work->stkY = 0.0f;
    work->target.x = work->target.y = work->target.z = 0.0f;
    work->vel.x = work->vel.y = work->vel.z = 0.0f;
    work->rot.x = work->rot.y = work->rot.z = 0.0f;
    work->target.x = lbl_1_data_190[work->playerNo].x;
    work->target.y = lbl_1_data_190[work->playerNo].y;
    work->target.z = lbl_1_data_190[work->playerNo].z;
    omSetTra(obj, work->target.x, work->target.y, work->target.z);
    omSetRot(obj, work->rot.x, work->rot.y, work->rot.z);
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
    Hu3DModelLayerSet(mdlId, 4);
    Hu3DModelShadowSet(mdlId);
    gunMdlId = obj->mdlId[1] = Hu3DModelCreateData(lbl_1_data_1FC[work->playerNo]);
    hookName = CharModelItemHookGet(charNo, 4, 0);
    Hu3DModelHookSet(obj->mdlId[0], hookName, gunMdlId);
    Hu3DModelLayerSet(gunMdlId, 4);
    work->pos.x = work->pos.y = work->pos.z = 0.0f;
    fn_1_6554(obj);
    coll = &work->coll;
    coll->active = 1;
    coll->group = 7;
    coll->type = 0;
    coll->unkC = work->playerNo;
    coll->shape = 0;
    coll->obj = obj;
    coll->func = NULL;
    coll->hook = NULL;
    coll->pos = &work->target;
    coll->vel = &work->vel;
    coll->prevPos = *coll->pos;
    coll->radius = 40.0f;
    coll->push = 0.5f;
    fn_1_3E80(coll);
    fn_1_A028(obj);
    if (work->type == 0) {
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
                    fn_1_589C(work->playerNo);
                    work->mode++;
                }
            }
            else {
                work->mode = 4;
            }
            break;
        case 3:
            if (fn_1_57DC(work->playerNo)) {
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
                    fn_1_589C(work->playerNo);
                    work->comShotNum++;
                    work->mode++;
                }
            }
            else {
                work->mode = 4;
            }
            break;
        case 3:
            if (fn_1_57DC(work->playerNo)) {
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
