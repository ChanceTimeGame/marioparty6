#include "REL/m657Dll/m657.h"

/* file C: 0x2018 - */
s32 lbl_1_data_D8[10] = { 1, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
s32 lbl_1_data_100[10] = { DATANUM(DATA_mario, 0xA1), DATANUM(DATA_mario, 0x0A), DATANUM(DATA_mario, 0x0B), 0, 0, 0, 0, 0, 0, 0 };
s32 lbl_1_data_128[3] = { DATANUM(DATA_m657, 0x0C), DATANUM(DATA_m657, 0x0B), DATANUM(DATA_m657, 0x0A) };
M657SHADOW lbl_1_data_134 = { 30.0f, 1.0f, 13000.0f, { 0.0f, 10000.0f, 0.0f }, { 0.0f, -100.0f, 0.0f }, { 0.0f, 0.0f, 1.0f }, 0.7f, 240, { 25, 25, 25, 0 } };
s16 lbl_1_data_170 = -1;
HU3D_MOTIONID lbl_1_data_172[7] = { -1, -1, -1, -1, -1, -1, -1 };
OMOBJ *lbl_1_bss_30[2];

void fn_1_2018(OMOBJMAN *objman)
{
    OMOBJ *obj = NULL;
    M657PLAYERWORK *work = NULL;
    s32 i = 0;
    s32 grpNo = 0;
    M657SHADOW *shadow = &lbl_1_data_134;

    Hu3DShadowMultiCreate(shadow->fov, shadow->near, shadow->far, 3);
    Hu3DShadowMultiPosSet(&shadow->pos, &shadow->up, &shadow->target, 3);
    Hu3DShadowMultiTPLvlSet(shadow->tpLvl, 3);
    Hu3DShadowMultiSizeSet(shadow->size, 3);
    Hu3DShadowMultiColSet(shadow->color.r, shadow->color.g, shadow->color.b, 3);
    for (i = 0; i < 4; i++) {
        grpNo = GwPlayerConf[i].grpNo;
        if (grpNo == 0 || grpNo == 1) {
            obj = lbl_1_bss_30[grpNo] = omAddObjEx(objman, 110, 6, 10, -1, fn_1_31CC);
            work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M657PLAYERWORK), HU_MEMNUM_OVL);
            obj->data = work;
            memset(work, 0, sizeof(M657PLAYERWORK));
            work->playerNo = i;
            work->grpNo = grpNo;
            work->unk4C = -1;
            work->type = GwPlayerConf[i].type;
            work->comDif = -1;
            if (work->type != 0) {
                work->comDif = GwPlayerConf[i].comDif;
            }
        }
    }
}

void fn_1_21A8(void)
{
    CharModelKill(-1);
}

void fn_1_21CC(OMOBJ *obj)
{
    M657PLAYERWORK *data = obj->data;
    M657PLAYERWORK *work = data;
    M657SHADOW *shadow = &lbl_1_data_134;
    u16 cameraBit[2] = { 1, 2 };
    s32 grpNo;
    s16 charNo;
    HU3D_MODELID modelId;
    s16 i;

    grpNo = GwPlayerConf[work->playerNo].grpNo;
    work->cameraBit = cameraBit[work->grpNo];
    OSReport("grp : %d ( %d )\n", work->playerNo, work->cameraBit);
    work->charNo = charNo = GwPlayerConf[work->playerNo].charNo;
    work->unk30 = 0;
    work->unk40 = 0;
    modelId = obj->mdlId[0] = CharModelCreate(charNo, 2);
    for (i = 0; i < 10; i++) {
        obj->mtnId[i] = CharMotionCreate(charNo, lbl_1_data_100[i]);
    }
    Hu3DModelCameraSet(modelId, work->cameraBit);
    Hu3DModelAttrSet(modelId, HU3D_MOTATTR_LOOP);
    Hu3DModelLayerSet(modelId, 4);
    Hu3DModelShadowSet(modelId);
    CharMotionDataClose(charNo);
    fn_1_2840(obj, 0);
    data->padNo = GwPlayerConf[work->playerNo].padNo;
    data->unk54 = data->unk58 = 0.0f;
    work->pos.x = work->pos.y = work->pos.z = 0.0f;
    work->rot.x = work->rot.y = work->rot.z = 0.0f;
    work->pos.x = work->pos.z = 0.0f;
    work->pos.y = 2573.0f;
    omSetTra(obj, work->pos.x, work->pos.y, work->pos.z);
    omSetRot(obj, work->rot.x, work->rot.y, work->rot.z);
}

void fn_1_23F4(OMOBJ *obj)
{
    M657PLAYERWORK *work = obj->data;
    s16 i;
    HU3D_MODELID modelId;
    HU3D_MOTIONID motId;
    char *hookName;
    HU3D_MODELID rocketL;
    HU3D_MODELID rocketR;
    HU3D_MODELID rocketC;

    hookName = NULL;
    i = 0;
    modelId = obj->mdlId[1] = Hu3DModelCreateData(DATANUM(DATA_m657, 0x09));
    for (i = 0; i < 3; i++) {
        motId = obj->mtnId[i + 3] = Hu3DJointMotionData(modelId, lbl_1_data_128[i]);
        lbl_1_data_172[i] = motId;
    }
    Hu3DModelShadowSet(modelId);
    Hu3DMotionSet(modelId, motId);
    Hu3DMotionSpeedSet(modelId, 1.0f);
    Hu3DModelAttrSet(modelId, HU3D_MOTATTR_LOOP);
    Hu3DModelLayerSet(modelId, 7);
    hookName = CharModelItemHookGet(work->charNo, 2, 4);
    Hu3DModelHookSet(obj->mdlId[0], hookName, modelId);
    rocketL = obj->mdlId[2] = Hu3DModelCreateData(DATANUM(DATA_m657, 0x0D));
    Hu3DMotionSpeedSet(rocketL, 1.0f);
    Hu3DModelAttrSet(rocketL, HU3D_MOTATTR_LOOP);
    Hu3DModelAttrSet(rocketL, HU3D_ATTR_DISPOFF);
    Hu3DModelLayerSet(rocketL, 7);
    Hu3DModelHookSet(modelId, "rocket00-L_itemhook", rocketL);
    rocketR = obj->mdlId[3] = Hu3DModelCreateData(DATANUM(DATA_m657, 0x0D));
    Hu3DMotionSpeedSet(rocketR, 1.0f);
    Hu3DModelAttrSet(rocketR, HU3D_MOTATTR_LOOP);
    Hu3DModelAttrSet(rocketR, HU3D_ATTR_DISPOFF);
    Hu3DModelLayerSet(rocketR, 7);
    Hu3DModelHookSet(modelId, "rocket00-R_itemhook", rocketR);
    rocketC = obj->mdlId[4] = Hu3DModelCreateData(DATANUM(DATA_m657, 0x0E));
    Hu3DMotionSpeedSet(rocketC, 1.0f);
    Hu3DModelAttrSet(rocketC, HU3D_MOTATTR_LOOP);
    Hu3DModelAttrSet(rocketC, HU3D_ATTR_DISPOFF);
    Hu3DModelLayerSet(rocketC, 7);
    Hu3DModelHookSet(modelId, "rocket-Cs_itemhook", rocketC);
}

void fn_1_2694(OMOBJ *obj, s32 flag)
{
    HU3D_MODELID rocketL = obj->mdlId[2];
    HU3D_MODELID rocketR = obj->mdlId[3];
    HU3D_MODELID rocketC = obj->mdlId[4];

    if (flag) {
        Hu3DModelAttrSet(rocketL, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(rocketR, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(rocketC, HU3D_ATTR_DISPOFF);
    } else {
        Hu3DModelAttrSet(rocketL, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(rocketR, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(rocketC, HU3D_ATTR_DISPOFF);
    }
}

void fn_1_2748(OMOBJ *obj)
{
    M657PLAYERWORK *data = obj->data;
    M657PLAYERWORK *work = data;
    HU3D_MODELID modelId;
    HU3D_MOTIONID motId;

    modelId = obj->mdlId[5] = Hu3DModelCreateData(DATANUM(DATA_m657, 0x04));
    motId = obj->mtnId[9] = Hu3DJointMotionData(modelId, DATANUM(DATA_m657, 0x05));
    Hu3DMotionSet(modelId, motId);
    Hu3DMotionSpeedSet(modelId, 0.0f);
    Hu3DModelLayerSet(modelId, 1);
    Hu3DModelPosSet(modelId, 0.0f, 0.0f, 0.0f);
    Hu3DModelShadowMapSet(modelId);
    Hu3DModelCameraSet(modelId, work->cameraBit);
}

void fn_1_2840(OMOBJ *obj, s16 motNo)
{
    M657PLAYERWORK *work = obj->data;
    s16 charNo = work->charNo;
    HU3D_MODELID modelId = obj->mdlId[0];
    u32 attr = 0;

    if (lbl_1_data_D8[motNo]) {
        attr = HU3D_MOTATTR_LOOP;
    }
    if (work->motNo != motNo) {
        CharMotionShiftSet(charNo, obj->mtnId[motNo], 15.0f, 16.0f, attr);
    } else {
        CharMotionSet(charNo, obj->mtnId[motNo]);
    }
    switch (motNo) {
        case 0:
            Hu3DModelAttrSet(modelId, HU3D_MOTATTR_LOOP);
            break;
        default:
            Hu3DModelAttrReset(modelId, HU3D_MOTATTR_LOOP);
            break;
    }
    work->motNo = motNo;
}

void fn_1_294C(OMOBJ *obj)
{
    M657PLAYERWORK *work = obj->data;
    HU3D_MODELID modelId = obj->mdlId[1];
    HU3D_MOTIONID motId = 0;
    u32 attr = HU3D_MOTATTR_LOOP;
    HU3D_MODELID modelId2 = obj->mdlId[2];
    HU3D_MODELID modelId3 = obj->mdlId[3];
    HU3D_MODELID modelId4 = obj->mdlId[4];

    if (work->btn != work->btnOld) {
        if (work->btn & PAD_BUTTON_A) {
            motId = obj->mtnId[4];
            Hu3DModelAttrReset(modelId2, HU3D_ATTR_DISPOFF);
            Hu3DModelAttrReset(modelId3, HU3D_ATTR_DISPOFF);
            Hu3DModelAttrSet(modelId4, HU3D_ATTR_DISPOFF);
        } else {
            motId = obj->mtnId[5];
            Hu3DModelAttrSet(modelId2, HU3D_ATTR_DISPOFF);
            Hu3DModelAttrSet(modelId3, HU3D_ATTR_DISPOFF);
            Hu3DModelAttrReset(modelId4, HU3D_ATTR_DISPOFF);
        }
        Hu3DMotionShiftSet(modelId, motId, 0.0f, 8.0f, attr);
    }
}

void fn_1_2A50(OMOBJ *obj)
{
    HU3D_MODELID modelId = obj->mdlId[1];
    HU3D_MOTIONID motId = obj->mtnId[3];
    Hu3DMotionShiftSet(modelId, motId, 0.0f, 8.0f, 0);
    Hu3DModelAttrSet(obj->mdlId[2], HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(obj->mdlId[3], HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(obj->mdlId[4], HU3D_ATTR_DISPOFF);
}

BOOL fn_1_2AF0(OMOBJ *obj)
{
    M657PLAYERWORK *work = obj->data;
    HU3D_MODELID modelId = obj->mdlId[1];
    if (Hu3DMotionEndCheck(modelId)) {
        Hu3DModelAttrSet(modelId, HU3D_ATTR_DISPOFF);
        work->endF = TRUE;
        return TRUE;
    }
    return FALSE;
}

s32 fn_1_2B64(s16 no)
{
    M657PLAYERWORK *work = lbl_1_bss_30[no]->data;
    return work->endF;
}

void fn_1_2B98(OMOBJ *obj)
{
    HU3D_MODELID modelId = obj->mdlId[5];
    Hu3DMotionSpeedSet(modelId, 1.0f);
}

void fn_1_2BE4(s16 no, s32 value)
{
    OMOBJ *obj = lbl_1_bss_30[no];
    M657PLAYERWORK *work = obj->data;
    work->unk40 = value;
}

void fn_1_2C20(s32 flag)
{
    OMOBJ *obj = NULL;
    M657PLAYERWORK *work = NULL;
    M657PLAYERWORK *work2 = NULL;
    s32 i = 0;
    s32 motNo;

    for (i = 0; i < 2; i++) {
        obj = lbl_1_bss_30[i];
        work = obj->data;
        motNo = 2;
        work2 = work;
        if (work->unk40) {
            motNo = 1;
            CharFXPlay(work->charNo, 0x241);
            fn_1_2840(obj, motNo);
        } else if (!flag) {
            fn_1_2840(obj, motNo);
        }
    }
}

BOOL fn_1_2E78(s16 no)
{
    OMOBJ *obj = lbl_1_bss_30[no];
    M657PLAYERWORK *work = obj->data;
    HU3D_MODELID modelId = obj->mdlId[0];
    if (Hu3DMotionEndCheck(modelId)) {
        return TRUE;
    }
    return FALSE;
}

s32 fn_1_2EEC(s16 no)
{
    OMOBJ *obj = lbl_1_bss_30[no];
    M657PLAYERWORK *work2 = obj->data;
    M657PLAYERWORK *work = work2;
    if (work->mode == 0) {
        return 1;
    }
    return work->unk30;
}

float *fn_1_2F48(s16 no)
{
    OMOBJ *obj = lbl_1_bss_30[no];
    M657PLAYERWORK *work2 = obj->data;
    M657PLAYERWORK *work = work2;
    return &work->rate;
}

void fn_1_2F90(s16 no, u16 cameraBit)
{
    OMOBJ *obj = lbl_1_bss_30[no];
    M657PLAYERWORK *work2 = obj->data;
    M657PLAYERWORK *work = work2;
    HU3D_MODELID modelId = obj->mdlId[0];
    M657SHADOW *shadow;

    work->cameraBit = cameraBit;
    Hu3DModelCameraSet(modelId, work->cameraBit);
    Hu3DModelShadowSet(modelId);
    shadow = &lbl_1_data_134;
    Hu3DShadowMultiCreate(shadow->fov, shadow->near, shadow->far, work->cameraBit);
    Hu3DShadowMultiPosSet(&shadow->pos, &shadow->up, &shadow->target, work->cameraBit);
    Hu3DShadowMultiTPLvlSet(shadow->tpLvl, work->cameraBit);
    Hu3DShadowMultiSizeSet(shadow->size, work->cameraBit);
    Hu3DShadowMultiColSet(shadow->color.r, shadow->color.g, shadow->color.b, work->cameraBit);
}

void fn_1_306C(s16 no, HuVecF pos)
{
    OMOBJ *obj = lbl_1_bss_30[no];
    M657PLAYERWORK *work2 = obj->data;
    M657PLAYERWORK *work = work2;
    work->pos = pos;
    omSetTra(obj, work->pos.x, work->pos.y, work->pos.z);
}

void fn_1_30FC(s16 no)
{
    OMOBJ *obj = lbl_1_bss_30[no];
    M657PLAYERWORK *work2 = obj->data;
    M657PLAYERWORK *work = work2;
    work->mode = 0;
    obj->objFunc = fn_1_3B50;
}

s32 fn_1_3154(s16 no)
{
    OMOBJ *obj = lbl_1_bss_30[no];
    M657PLAYERWORK *work2 = obj->data;
    M657PLAYERWORK *work = work2;
    return work->unk48;
}

BOOL fn_1_319C(OMOBJ *obj)
{
    M657PLAYERWORK *work = obj->data;
    if (work->comMode < 2) {
        return TRUE;
    }
    return FALSE;
}

void fn_1_31CC(OMOBJ *obj)
{
    M657PLAYERWORK *work = obj->data;
    fn_1_21CC(obj);
    fn_1_23F4(obj);
    fn_1_2748(obj);
    M657ComPlayerSet(obj);
    work->unk48 = 0;
    obj->objFunc = fn_1_32F4;
}

void fn_1_32F4(OMOBJ *obj)
{
    M657PLAYERWORK *work2 = obj->data;
    M657PLAYERWORK *work = work2;
    float speed = 6.0f;

    switch (work->mode) {
        case 0:
            if (MgSeqModeGet() >= 2) {
                fn_1_1AD4();
                fn_1_2694(obj, 1);
                work->mode++;
            }
            break;
        case 1:
            if (fn_1_1B20()) {
                work->mode++;
            }
            break;
        case 2:
            work->pos.y -= speed;
            omSetTra(obj, work->pos.x, work->pos.y, work->pos.z);
            if (work->pos.y <= 2373.0f) {
                work->unk48 = 1;
                work->mode = 0;
                obj->objFunc = fn_1_3468;
            }
            break;
    }
    work->rate = (2573.0f - work->pos.y) / 2573.0f;
}

void fn_1_3468(OMOBJ *obj)
{
    M657PLAYERWORK *work2 = obj->data;
    M657PLAYERWORK *work = work2;
    float speed = 6.0f;
    HuVecF pos;
    M657SHADOW *shadow;

    pos = work->pos;
    shadow = &lbl_1_data_134;
    pos.y = 2500.0f + (3.8f * pos.y);
    Hu3DShadowMultiPosSet(&pos, &shadow->up, &shadow->target, work->cameraBit);
    switch (work->mode) {
        case 0:
            if (MgSeqModeGet() < 5) {
                work->pos.y -= speed;
                omSetTra(obj, work->pos.x, work->pos.y, work->pos.z);
            } else {
                fn_1_2694(obj, 1);
                work->unk30 = 1;
                work->mode++;
            }
            break;
        case 1:
            if (MgSeqModeGet() > 5) {
                work->mode = 4;
                break;
            }
            work2->btnOld = work2->btn;
            if (work2->type) {
                work2->btn = 0;
                if (fn_1_319C(obj)) {
                    work2->btn |= PAD_BUTTON_A;
                }
            } else {
                work2->btn = HuPadBtn[work2->padNo] & PAD_BUTTON_A;
            }
            fn_1_294C(obj);
            if (work2->btn & PAD_BUTTON_A) {
                s32 seTbl[2] = { 0x825, 0x826 };
                if (work2->btnOld != work2->btn) {
                    work2->unk4C = HuAudFXPlayPan(seTbl[work->grpNo], (work->grpNo * 32) + 48);
                }
                speed = 1.0f;
            } else if (work2->unk4C != -1) {
                HuAudFXStop(work2->unk4C);
                work2->unk4C = -1;
            }
            break;
        case 2:
            work2->btn = 0;
            fn_1_294C(obj);
            fn_1_2694(obj, 0);
            work->mode++;
            break;
        case 3:
            if (MgSeqModeGet() > 5) {
                work->mode = 4;
            }
            break;
        case 4:
            fn_1_2A50(obj);
            work->mode++;
            break;
        case 5:
            if (fn_1_2AF0(obj)) {
                work2->mode++;
            }
            break;
        case 6:
            if (MgSeqModeGet() == 8) {
                work2->mode++;
            }
            break;
    }
    if (work->unk30) {
        work->pos.y -= speed;
        if (work->pos.y <= 0.0f) {
            s32 seTbl2[2] = { 0x829, 0x82A };
            HuAudFXPlayPan(seTbl2[work->grpNo], (work->grpNo * 32) + 48);
            if (work2->unk4C != -1) {
                HuAudFXStop(work2->unk4C);
                work2->unk4C = -1;
            }
            work->pos.y = 0.0f;
            omVibrate(work->playerNo, 20, 7, 3);
            work->unk30 = 0;
            fn_1_3EA8(work->grpNo);
            fn_1_2B98(obj);
            if (work->mode != 5) {
                work->mode++;
            }
        }
        omSetTra(obj, work->pos.x, work->pos.y, work->pos.z);
    }
    work->rate = (2573.0f - work->pos.y) / 2573.0f;
}

void fn_1_3B50(OMOBJ *obj)
{
    M657PLAYERWORK *work2 = obj->data;
    M657PLAYERWORK *work = work2;
    HuVecF target;
    s32 range;
    s32 half;

    switch (work->mode) {
        case 0:
            if (!(frand() & 1)) {
                work->pos.x = 1000.0f;
                target.x = -1000.0f;
            } else {
                work->pos.x = -1000.0f;
                target.x = 1000.0f;
            }
            target.z = work->pos.z = -1000.0f;
            range = 550;
            half = range / 2;
            if (!(frand() & 1)) {
                work->pos.y = frand() % half;
                target.y = half + (frand() % range);
            } else {
                work->pos.y = half + (frand() % range);
                target.y = frand() % half;
            }
            VECSubtract(&target, &work2->pos, &work->dir);
            VECNormalize(&work->dir, &work->dir);
            work->rot.z = (180.0 * (atan2(work->dir.y, work->dir.x) / M_PI)) - 90.0;
            work->mode++;
        case 1:
            if (MgSeqModeGet() == 8) {
                work->mode++;
            }
            break;
        case 2:
            work->pos.x += 10.0f * work->dir.x;
            work->pos.y += 10.0f * work->dir.y;
            work->rot.y += 10.0f;
            break;
    }
    omSetTra(obj, work->pos.x, work->pos.y, work->pos.z);
    omSetRot(obj, work->rot.x, work->rot.y, work->rot.z);
}
