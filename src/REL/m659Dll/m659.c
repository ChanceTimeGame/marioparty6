/* @@HEAD@@ */
#include "REL/m659Dll/m659.h"
#include "math.h"

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

/* CodeWarrior emits .bss in reverse definition order. 0x3C - 0x64 are part 2's (types to be confirmed by it). */
OMOBJ *lbl_1_bss_60;
s32 lbl_1_bss_5C;
OMOBJ *lbl_1_bss_58;
OMOBJ *lbl_1_bss_54;
s32 lbl_1_bss_50;
OMOBJ *lbl_1_bss_4C;
HU3D_MODELID lbl_1_bss_3C[8];
OMOBJ *lbl_1_bss_2C[4];
HU3D_MODELID lbl_1_bss_28;
M659WORK lbl_1_bss_4;
HU3D_LIGHTID lbl_1_bss_0;

/* file A: text 0x0 - 0x1454, .rodata 0x0 - 0xC8, .data 0x0 - 0x70 */
M659WORK *lbl_1_data_0 = &lbl_1_bss_4;
s32 lbl_1_data_4[2] = { 1, 2 };
float lbl_1_data_C[2][4] = { { 0.0f, 0.0f, 318.0f, 480.0f }, { 0.0f, 322.0f, 318.0f, 480.0f } };
MGSEQ_PARAM lbl_1_data_2C = { 30, 0, fn_1_B2C, fn_1_BF0, fn_1_C40, fn_1_C44, fn_1_D4C, fn_1_EF8, fn_1_1408, fn_1_144C, fn_1_1450 };

/* @@PART1@@ */
void fn_1_0(void)
{
    memset(&lbl_1_bss_4, 0, sizeof(M659WORK));
    lbl_1_data_0->streamNo = -1;
    lbl_1_data_0->state = 0;
}

void fn_1_58(void) { }

void fn_1_5C(void)
{
    lbl_1_data_0->objman = omInitObjMan(200, 0x20000);
    omGameSysInit(lbl_1_data_0->objman);
}

void fn_1_A8(void)
{
    M659CAMWORK *work = lbl_1_data_0->camObj[0]->data;
    HuVecF target = { 0.0f, 0.0f, -800.0f };

    Hu3DCameraCreate(1);
    Hu3DCameraPerspectiveSet(1, 90.0f, 20.0f, 100000.0f, 1.2f);
    Hu3DCameraViewportSet(1, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    work->pos.x = 0.0f;
    work->pos.y = 191.0f;
    work->pos.z = -434.0f;
    work->center.x = 0.0f;
    work->center.y = 0.0f;
    work->center.z = 1000.0f;
    Hu3DCameraPosSet(work->cameraBit, work->pos.x, work->pos.y, work->pos.z, 0.0f, 1.0f, 0.0f, work->center.x, work->center.y, work->center.z);
    lbl_1_data_0->camObj[0]->objFunc = fn_1_558;
}

void fn_1_254(OMOBJMAN *objman)
{
    M659CAMWORK *work = NULL;
    OMOBJ *obj = NULL;
    s32 i = 0;
    float *vp;

    for (i = 0; i < 2; i++) {
        vp = lbl_1_data_C[i];
        obj = lbl_1_data_0->camObj[i] = omAddObjEx(objman, 0x7FDA, 0, 0, -1, fn_1_408);
        work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M659CAMWORK), HU_MEMNUM_OVL);
        obj->data = work;
        memset(work, 0, sizeof(M659CAMWORK));
        work->cameraBit = lbl_1_data_4[i];
        Hu3DCameraCreate(work->cameraBit);
        Hu3DCameraPerspectiveSet(work->cameraBit, 90.0f, 20.0f, 50000.0f, 0.6f);
        Hu3DCameraViewportSet(work->cameraBit, vp[1], vp[0], vp[2], vp[3], 0.0f, 1.0f);
        Hu3DCameraScissorSet(work->cameraBit, vp[1], vp[0], 318, 480);
    }
}

void fn_1_3CC(void) { }

void fn_1_3D0(s16 grpNo, OMOBJ *target)
{
    M659CAMWORK *work = lbl_1_data_0->camObj[grpNo]->data;
    work->target = target;
}

void fn_1_408(OMOBJ *obj)
{
    M659CAMWORK *work = obj->data;

    work->pos.x = 0.0f;
    work->pos.y = 600.0f;
    work->pos.z = -650.0f;
    work->center.x = 0.0f;
    work->center.y = -5000.0f;
    work->center.z = 2000.0f;
    obj->objFunc = fn_1_48C;
}

void fn_1_48C(OMOBJ *obj)
{
    M659CAMWORK *work = obj->data;
    M659PLAYERWORK *data = work->target->data;
    M659PLAYERWORK *player = data;
    M659SHIP *ship = &data->ship;
    s16 camNo = work->cameraBit - 1;
    float unused[2] = { 0.0f, 0.0f };

    Hu3DCameraPosSet(work->cameraBit, ship->target.x, work->pos.y, work->pos.z, 0.0f, 1.0f, 0.0f, work->center.x, work->center.y, 17000.0f);
}

void fn_1_558(OMOBJ *obj) { }

void fn_1_55C(void)
{
    GXColor color = { 255, 255, 255, 255 };
    HuVecF pos = { 0.0f, 1000.0f, -500.0f };
    HuVecF dir = { 0.3f, -0.8f, 0.3f };
    HuVecF target = { 20.0f, 45.0f, 1000.0f };
    HU3D_LIGHTID lightId;

    lightId = lbl_1_data_0->lightId = Hu3DGLightCreateV(&pos, &dir, &color);
    Hu3DGLightPointSet(lightId, 6000.0f, 0.5f, GX_DA_MEDIUM);
    Hu3DGLightStaticSet(lightId, TRUE);
}

void fn_1_65C(void) { }

void fn_1_660(void)
{
    Hu3DLightAllKill();
    {
        GXColor color = { 255, 255, 255, 255 };
        HuVecF pos = { 0.0f, 1000.0f, -500.0f };
        HuVecF dir = { 0.0f, -0.8f, 0.0f };

        lbl_1_bss_0 = Hu3DGLightCreateV(&pos, &dir, &color);
        Hu3DGLightPointSet(lbl_1_bss_0, 1000.0f, 1.0f, GX_DA_MEDIUM);
        Hu3DGLightStaticSet(lbl_1_bss_0, TRUE);
        Hu3DGLightColorSet(lbl_1_bss_0, color.r, color.g, color.b, color.a);
    }
}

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
    fn_1_0();
    fn_1_5C();
    fn_1_254(lbl_1_data_0->objman);
    fn_1_55C();
    fn_1_1454(lbl_1_data_0->objman);
    fn_1_41F4(lbl_1_data_0->objman);
    fn_1_4E68(lbl_1_data_0->objman);
    fn_1_5944(lbl_1_data_0->objman);
    MgSeqCreate(&lbl_1_data_2C);
}

void fn_1_B2C(s16 mode, s16 frameNo)
{
    s16 i;
    s16 grpNo;

    for (i = 0; i < 4; i++) {
        grpNo = GwPlayerConf[i].grpNo;
        if (grpNo == 0 || grpNo == 1) {
            fn_1_3D0(grpNo, lbl_1_bss_2C[grpNo]);
        }
    }
    MgSeqModeNext();
}

void fn_1_BF0(s16 mode, s16 frameNo)
{
    if (MgSeqFrameNoGet() == 0) {
        lbl_1_data_0->streamNo = HuAudSStreamPlay(0x57);
    }
    if (MgSeqFrameNoGet() == 80) {
        MgSeqModeNext();
    }
}

void fn_1_C40(s16 mode, s16 frameNo) { }

void fn_1_C44(s16 mode, s16 frameNo)
{
    s16 i = 0;
    s16 num = 0;

    lbl_1_data_0->winSide[0] = -1;
    lbl_1_data_0->winSide[1] = -1;
    lbl_1_data_0->result = 0;
    if ((u32)MgSeqTimerValueGet() == 0) {
        MgSeqModeNext();
        return;
    }
    for (i = 0; i < 2; i++) {
        if (fn_1_1840(i)) {
            num++;
        } else {
            lbl_1_data_0->winSide[lbl_1_data_0->result] = i;
            lbl_1_data_0->result++;
        }
    }
    if (num > 0) {
        MgSeqModeNext();
        return;
    }
}

void fn_1_D4C(s16 mode, s16 frameNo)
{
    s16 i;
    M659PLAYERWORK *work;
    u16 winner;

    if (MgSeqFrameNoGet() == 0) {
        if (lbl_1_data_0->streamNo != -1) {
            HuAudSStreamFadeOut(lbl_1_data_0->streamNo, 100);
            lbl_1_data_0->streamNo = -1;
        }
        for (i = 0; i < 2; i++) {
            fn_1_16A8(i, 0);
            if (!fn_1_1840(i)) {
                fn_1_16A8(i, 1);
            } else {
                fn_1_16A8(i, 0);
                lbl_1_data_0->winner = i;
            }
        }
        switch (lbl_1_data_0->result) {
            case 0:
            case 2:
                winner = MgSeqWinnerSet(-1, -1, -1, -1);
                break;
            case 1:
                work = lbl_1_bss_2C[lbl_1_data_0->winSide[0]]->data;
                winner = MgSeqWinnerSet(work->charNo, -1, -1, -1);
                GWMgCoinBonusSet(work->playerNo, 10);
                break;
        }
    }
}

void fn_1_EF8(s16 mode, s16 frameNo)
{
    s16 i = 0;
    s16 num = 0;
    s32 j;

    if (lbl_1_data_0->result == 0 && lbl_1_data_0->state < 5) {
        lbl_1_data_0->timer = 30;
        lbl_1_data_0->state = 5;
    }
    switch (lbl_1_data_0->state) {
        case 0:
            lbl_1_data_0->state++;
            break;
        case 1:
            WipeCreate(2, 0, 60);
            for (j = 0; j < 60; j++) {
                HuPrcVSleep();
            }
            Hu3DCameraKill(2);
            lbl_1_data_0->state++;
            break;
        case 2:
            fn_1_A8();
            fn_1_3328();
            fn_1_57BC();
            fn_1_660();
            for (j = 0; j < 2; j++) {
                fn_1_1610(j, 1);
            }
            if (lbl_1_data_0->result == 1) {
                fn_1_1790(lbl_1_data_0->winSide[0]);
                fn_1_17E8(lbl_1_data_0->winner);
            }
            lbl_1_data_0->state++;
            break;
        case 3:
            WipeCreate(1, 5, 60);
            for (j = 0; j < 60; j++) {
                HuPrcVSleep();
            }
            lbl_1_data_0->state++;
            break;
        case 4:
            lbl_1_data_0->timer = 0;
            lbl_1_data_0->state++;
        case 5:
            if (lbl_1_data_0->timer > 60.0f) {
                lbl_1_data_0->state++;
            }
            lbl_1_data_0->timer++;
            break;
        case 6:
            MgSeqModeNext();
            break;
    }
}

void fn_1_1408(s16 mode, s16 frameNo)
{
    if (MgSeqFrameNoGet() == 0 && lbl_1_data_0->result != 0) {
        fn_1_16E4();
    }
}

void fn_1_144C(s16 mode, s16 frameNo) { }

void fn_1_1450(s16 mode, s16 frameNo) { }

/* file B: text 0x1454 - 0x3328, .rodata 0xC8 - 0x150, .data 0x70 - 0x178 */
float lbl_1_data_70[8] = { 1200.0f, 800.0f, 400.0f, 0.0f, -1200.0f, -1200.0f, 0.0f, 0.0f };
s32 lbl_1_data_90[2] = { 1, 2 };
s32 lbl_1_data_98[3] = { DATANUM(DATA_m659, 0x07), DATANUM(DATA_m659, 0x08), DATANUM(DATA_m659, 0x09) };
s32 lbl_1_data_A4[2] = { DATANUM(DATA_m659, 0x0C), DATANUM(DATA_m659, 0x0B) };
s32 lbl_1_data_AC[10] = { 1, 0, 0, 1, 0, 0, 0, 0, 0, 0 };
s32 lbl_1_data_D4[10] = { DATANUM(DATA_mario, 0x20), DATANUM(DATA_mario, 0x7F), DATANUM(DATA_mario, 0x0B), DATANUM(DATA_mario, 0x04), 0, 0, 0, 0, 0, 0 };
s16 lbl_1_data_FC[14] = { 0, 0, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0 };
char *lbl_1_data_130[2] = { "ship-stbox", "ship-stbox1" };

void fn_1_1454(OMOBJMAN *objman)
{
    OMOBJ *obj = NULL;
    M659PLAYERWORK *work = NULL;
    s32 i = 0;
    s32 grpNo = 0;

    for (i = 0; i < 4; i++) {
        grpNo = GwPlayerConf[i].grpNo;
        if (grpNo == 0 || grpNo == 1) {
            obj = lbl_1_bss_2C[grpNo] = omAddObjEx(objman, 110, 5, 10, -1, fn_1_2648);
            work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M659PLAYERWORK), HU_MEMNUM_OVL);
            obj->data = work;
            memset(work, 0, sizeof(M659PLAYERWORK));
            work->playerNo = i;
            work->grpNo = grpNo;
            work->seNo = -1;
            work->com.type = GwPlayerConf[i].type;
            work->com.comDif = -1;
            if (work->com.type != 0) {
                work->com.comDif = GwPlayerConf[i].comDif;
            }
        }
    }
    lbl_1_bss_28 = Hu3DModelCreateData(DATANUM(DATA_m659, 0x14));
    Hu3DModelAttrSet(lbl_1_bss_28, 0x40000002);
    Hu3DModelAttrReset(lbl_1_bss_28, 0x40000001);
}

void fn_1_15EC(void)
{
    CharModelKill(-1);
}

void fn_1_1610(s16 grpNo, u16 cameraBit)
{
    OMOBJ *obj = lbl_1_bss_2C[grpNo];
    M659PLAYERWORK *work2 = obj->data;
    M659PLAYERWORK *work = work2;
    s16 i;
    HU3D_MODELID modelId;

    work->cameraBit = cameraBit;
    for (i = 0; i < 5; i++) {
        modelId = obj->mdlId[i];
        Hu3DModelCameraSet(modelId, work->cameraBit);
    }
}

void fn_1_16A8(s16 grpNo, s32 value)
{
    OMOBJ *obj = lbl_1_bss_2C[grpNo];
    M659PLAYERWORK *work = obj->data;
    work->unk18 = value;
}

void fn_1_16E4(void)
{
    OMOBJ *obj = NULL;
    M659PLAYERWORK *work = NULL;
    s32 i = 0;
    s32 motNo;
    HU3D_MODELID modelId;

    for (i = 0; i < 2; i++) {
        obj = lbl_1_bss_2C[i];
        work = obj->data;
        motNo = -1;
        modelId = obj->mdlId[1];
        if (work->unk18) {
            motNo = 1;
            fn_1_19DC(obj, motNo);
            CharFXPlay(work->charNo, 0x241);
        }
    }
}

void fn_1_1790(s16 grpNo)
{
    OMOBJ *obj = lbl_1_bss_2C[grpNo];
    M659PLAYERWORK *work2 = obj->data;
    M659PLAYERWORK *work = work2;
    work->mode = 0;
    obj->objFunc = fn_1_2D0C;
}

void fn_1_17E8(s16 grpNo)
{
    OMOBJ *obj = lbl_1_bss_2C[grpNo];
    M659PLAYERWORK *work2 = obj->data;
    M659PLAYERWORK *work = work2;
    work->mode = 0;
    obj->objFunc = fn_1_2FE0;
}

s32 fn_1_1840(s16 grpNo)
{
    OMOBJ *obj = lbl_1_bss_2C[grpNo];
    M659PLAYERWORK *work = obj->data;
    M659SHIP *ship = &work->ship;
    return ship->endF;
}

void fn_1_1888(OMOBJ *obj)
{
    M659PLAYERWORK *work2 = obj->data;
    M659PLAYERWORK *work = work2;
    s16 charNo;
    HU3D_MODELID modelId;
    s16 i;

    work->cameraBit = lbl_1_data_90[work->grpNo];
    work->charNo = charNo = GwPlayerConf[work->playerNo].charNo;
    work->unkC = 1;
    modelId = obj->mdlId[0] = CharModelCreate(charNo, 4);
    Hu3DModelCameraSet(modelId, work->cameraBit);
    for (i = 0; i < 10; i++) {
        obj->mtnId[i] = CharMotionCreate(charNo, lbl_1_data_D4[i]);
    }
    Hu3DModelAttrSet(modelId, 0x40000001);
    Hu3DModelLayerSet(modelId, 7);
    Hu3DModelShadowSet(modelId);
    CharMotionDataClose(charNo);
    fn_1_19DC(obj, 0);
    work2->padNo = GwPlayerConf[work->playerNo].padNo;
    work2->unk90 = work2->unk94 = 0.0f;
}

void fn_1_19DC(OMOBJ *obj, s16 motNo)
{
    M659PLAYERWORK *work = obj->data;
    s16 charNo = work->charNo;
    HU3D_MODELID modelId = obj->mdlId[0];
    u32 attr = 0;

    if (lbl_1_data_AC[motNo]) {
        attr = 0x40000001;
    }
    if (work->motNo != motNo) {
        CharMotionShiftSet(charNo, obj->mtnId[motNo], 0.0f, 8.0f, attr);
    } else {
        CharMotionSet(charNo, obj->mtnId[motNo]);
    }
    switch (motNo) {
        case 0:
        case 3:
            Hu3DModelAttrSet(modelId, 0x40000001);
            break;
        default:
            Hu3DModelAttrReset(modelId, 0x40000001);
            break;
    }
    work->motNo = motNo;
}

void fn_1_1AF4(OMOBJ *obj)
{
    M659PLAYERWORK *work2 = obj->data;
    M659PLAYERWORK *work = work2;
    M659SHIP *ship = &work2->ship;
    HU3D_MODELID charModel = obj->mdlId[0];
    s32 unused = 0;
    s32 group[2] = { 1, 2 };
    HU3D_MODELID modelId;
    HU3D_MODELID modelId2;
    HU3D_MOTIONID motId;
    HU3D_MOTIONID motId2;
    s16 i;
    s16 j;
    s16 k;
    M659COLL *coll;

    modelId = obj->mdlId[1] = Hu3DModelCreateData(DATANUM(DATA_m659, 0x06));
    for (i = 4; i < 7; i++) {
        motId = obj->mtnId[i] = Hu3DJointMotionData(modelId, lbl_1_data_98[i - 4]);
    }
    Hu3DMotionSet(modelId, motId);
    Hu3DModelAttrSet(modelId, 0x40000001);
    Hu3DMotionSpeedSet(modelId, 1.0f);
    Hu3DModelLayerSet(modelId, 7);
    Hu3DModelHookSet(modelId, lbl_1_data_130[lbl_1_data_FC[work->charNo]], charModel);
    Hu3DModelCameraSet(modelId, work->cameraBit);
    {
        char *hookName[2] = { "ship-burnerhookL", "ship-burnerhookR" };
        for (k = 2; k < 4; k++) {
            modelId2 = obj->mdlId[k] = Hu3DModelCreateData(DATANUM(DATA_m659, 0x0A));
            for (j = 7; j < 9; j++) {
                motId2 = obj->mtnId[j] = Hu3DJointMotionData(modelId2, lbl_1_data_A4[j - 7]);
            }
            Hu3DMotionSet(modelId2, motId2);
            Hu3DModelAttrSet(modelId2, 0x40000001);
            Hu3DMotionSpeedSet(modelId2, 1.0f);
            Hu3DModelLayerSet(modelId2, 7);
            Hu3DModelHookSet(obj->mdlId[1], hookName[k - 2], modelId2);
            Hu3DModelCameraSet(modelId2, work->cameraBit);
        }
    }
    coll = &work2->coll;
    coll->active = 1;
    coll->group = group[work->grpNo];
    coll->unk8 = 0;
    coll->unkC = 0;
    coll->unk10 = 0;
    coll->obj = obj;
    coll->func = NULL;
    coll->hook = fn_1_2578;
    coll->pos = &ship->target;
    coll->unk24 = &ship->unk44;
    coll->unk28 = ship->target;
    coll->radius = 150.0f;
    coll->unk38 = 1.0f;
    fn_1_4CA4(coll);
    ship->moveF = 0;
    ship->lane = 3;
    ship->pos.x = ship->pos.y = ship->pos.z = 0.0f;
    ship->unk44.x = ship->unk44.y = ship->unk44.z = 0.0f;
    ship->endF = 0;
    ship->input = ship->inputOld = -1;
}

void fn_1_1E80(OMOBJ *obj)
{
    M659PLAYERWORK *work = obj->data;
    M659SHIP *ship = &work->ship;
    HU3D_MODELID shipModel = obj->mdlId[1];
    HU3D_MODELID modelId = obj->mdlId[4];
    u16 btn;

    if (ship->moveF) {
        switch (ship->state) {
            case 0:
                if (!fn_1_1840(0) && !fn_1_1840(1)) {
                    if (fn_1_2384(work->grpNo)) {
                        ship->state++;
                    }
                    Hu3DModelObjPosGet(shipModel, "ship-Ship", &ship->target);
                } else {
                    Hu3DModelObjPosGet(shipModel, "ship-Ship", &ship->pos);
                    Hu3DModelPosSetV(shipModel, &work->ship.pos);
                    fn_1_220C(obj, 6);
                    ship->input = -1;
                    ship->state = 0;
                    ship->moveF = 1;
                }
                break;
            case 1:
                ship->target.x = lbl_1_data_70[ship->lane];
                ship->pos = ship->target;
                Hu3DModelPosSetV(shipModel, &work->ship.pos);
                fn_1_220C(obj, 6);
                ship->input = -1;
                ship->state = 0;
                ship->moveF = 0;
                if (work->com.type) {
                    work->com.comInputF = 0;
                    work->com.unkAC = 0;
                }
                break;
        }
    } else {
        if (work->com.type) {
            if (work->com.comInputF) {
                ship->input = work->com.comInput;
                work->com.comInput = -1;
            } else {
                work->com.comInput = -1;
                ship->input = -1;
            }
        } else {
            btn = HuPadBtnDown[work->padNo] & (PAD_BUTTON_TRIGGER_L | PAD_BUTTON_TRIGGER_R);
            ship->input = -1;
            if (btn != (PAD_BUTTON_TRIGGER_L | PAD_BUTTON_TRIGGER_R)) {
                if (btn & PAD_BUTTON_TRIGGER_L) {
                    ship->input = 0;
                }
                if (btn & PAD_BUTTON_TRIGGER_R) {
                    ship->input = 1;
                }
            }
        }
        if (ship->input != ship->inputOld) {
            switch (ship->input) {
                case 0:
                    ship->lane--;
                    if (ship->lane < 0) {
                        ship->lane = 0;
                    } else {
                        fn_1_220C(obj, 4);
                        ship->moveF = 1;
                        ship->state = 0;
                        {
                            s32 seNo[2] = { 0x839, 0x83A };
                            HuAudFXPlayPan(seNo[work->grpNo], work->grpNo * 32 + 48);
                        }
                    }
                    break;
                case 1:
                    ship->lane++;
                    if (ship->lane > 6) {
                        ship->lane = 6;
                    } else {
                        fn_1_220C(obj, 5);
                        ship->moveF = 1;
                        ship->state = 0;
                        {
                            s32 seNo[2] = { 0x839, 0x83A };
                            HuAudFXPlayPan(seNo[work->grpNo], work->grpNo * 32 + 48);
                        }
                    }
                    break;
            }
        }
    }
    ship->inputOld = ship->input;
}

void fn_1_220C(OMOBJ *obj, s16 motNo)
{
    M659PLAYERWORK *work = obj->data;
    HU3D_MODELID shipModel = obj->mdlId[1];
    HU3D_MODELID burnerL = obj->mdlId[2];
    HU3D_MODELID burnerR = obj->mdlId[3];
    s32 unused = 0;

    if (motNo == 6) {
        Hu3DMotionSet(shipModel, obj->mtnId[motNo]);
        Hu3DModelAttrSet(shipModel, 0x40000001);
        Hu3DMotionSet(burnerL, obj->mtnId[7]);
        Hu3DModelAttrSet(burnerL, 0x40000001);
        Hu3DMotionSet(burnerR, obj->mtnId[7]);
        Hu3DModelAttrSet(burnerR, 0x40000001);
    } else {
        Hu3DMotionSet(shipModel, obj->mtnId[motNo]);
        Hu3DModelAttrReset(shipModel, 0x40000001);
        Hu3DMotionSet(burnerL, obj->mtnId[8]);
        Hu3DModelAttrSet(burnerL, 0x40000001);
        Hu3DMotionSet(burnerR, obj->mtnId[8]);
        Hu3DModelAttrSet(burnerR, 0x40000001);
    }
    Hu3DMotionSpeedSet(shipModel, 1.5f);
    Hu3DMotionSpeedSet(burnerL, 1.0f);
    Hu3DMotionSpeedSet(burnerR, 1.0f);
}

s32 fn_1_2384(s16 grpNo)
{
    OMOBJ *obj = lbl_1_bss_2C[grpNo];
    HU3D_MODELID modelId = obj->mdlId[1];

    if (Hu3DMotionEndCheck(modelId)) {
        return TRUE;
    } else {
        return FALSE;
    }
}

void fn_1_23F0(OMOBJ *obj)
{
    M659PLAYERWORK *work2 = obj->data;
    M659PLAYERWORK *work = work2;
    HU3D_MODELID modelId;
    HU3D_MOTIONID motId;

    modelId = obj->mdlId[4] = Hu3DModelCreateData(DATANUM(DATA_m659, 0x12));
    motId = obj->mtnId[9] = Hu3DJointMotionData(modelId, DATANUM(DATA_m659, 0x13));
    Hu3DMotionSet(modelId, motId);
    Hu3DModelAttrSet(modelId, 1);
    Hu3DMotionSpeedSet(modelId, 0.0f);
    Hu3DModelLayerSet(modelId, 7);
    Hu3DModelCameraSet(modelId, work->cameraBit);
}

void fn_1_24C0(OMOBJ *obj)
{
    HU3D_MODELID modelId = obj->mdlId[4];

    Hu3DModelAttrReset(modelId, 1);
    Hu3DMotionSpeedSet(modelId, 1.0f);
}

s32 fn_1_2518(OMOBJ *obj)
{
    HU3D_MODELID modelId = obj->mdlId[4];

    if (Hu3DMotionEndCheck(modelId)) {
        Hu3DModelAttrSet(modelId, 1);
        return TRUE;
    } else {
        return FALSE;
    }
}

s32 fn_1_2578(M659COLL *coll, M659COLL *other)
{
    OMOBJ *obj = coll->obj;
    M659PLAYERWORK *work = obj->data;
    M659SHIP *ship = &work->ship;
    s32 seNo[2] = { 0x83B, 0x83C };

    HuAudFXPlayPan(seNo[work->grpNo], work->grpNo * 32 + 48);
    HuAudFXStop(work->seNo);
    ship->endF = 1;
    coll->active = 0;
    fn_1_24C0(obj);
    omVibrate(work->playerNo, 20, 20, 0);
    return TRUE;
}

void fn_1_2648(OMOBJ *obj)
{
    M659PLAYERWORK *work = obj->data;

    fn_1_1888(obj);
    fn_1_1AF4(obj);
    fn_1_23F0(obj);
    fn_1_5CB0(obj);
    fn_1_220C(obj, 6);
    obj->objFunc = fn_1_29B0;
}

static inline void fn_1_ShipLand(OMOBJ *obj)
{
    HU3D_MODELID shipModel;
    M659PLAYERWORK *work = obj->data;
    M659SHIP *ship = &work->ship;
    HU3D_MODELID modelId;

    shipModel = obj->mdlId[1];
    modelId = obj->mdlId[4];
    Hu3DModelObjPosGet(shipModel, "ship-Ship", &ship->pos);
    Hu3DModelPosSetV(shipModel, &work->ship.pos);
    fn_1_220C(obj, 6);
    ship->input = -1;
    ship->state = 0;
    ship->moveF = 1;
}

static inline void fn_1_ShipSink(OMOBJ *obj, M659PLAYERWORK *work)
{
    HU3D_MODELID shipModel = obj->mdlId[1];
    HU3D_MODELID modelId = obj->mdlId[4];

    fn_1_2518(obj);
    work->ship.pos.y += 8.0f;
    work->ship.pos.z -= 8.0f;
    work->ship.rot.x -= 20.0f;
    Hu3DModelPosSetV(shipModel, &work->ship.pos);
    Hu3DModelRotSetV(shipModel, &work->ship.rot);
    Hu3DModelPosSetV(modelId, &work->ship.target);
}

void fn_1_29B0(OMOBJ *obj)
{
    M659PLAYERWORK *work2 = obj->data;
    M659PLAYERWORK *work = work2;
    M659SHIP *ship = &work2->ship;
    HU3D_MODELID burnerL;
    HU3D_MODELID burnerR;
    HU3D_MODELID shipModel;

    switch (work->mode) {
        case 0:
            if (work->seNo == -1) {
                s32 seNo[2] = { 0x83D, 0x83E };
                work->seNo = HuAudFXPlayPan(seNo[work2->grpNo], work2->grpNo * 32 + 48);
            }
            if (MgSeqModeGet() >= 5) {
                work->mode++;
            }
            break;
        case 1:
            if (MgSeqModeGet() > 5) {
                burnerL = obj->mdlId[2];
                burnerR = obj->mdlId[3];
                Hu3DMotionSet(burnerL, obj->mtnId[7]);
                Hu3DModelAttrSet(burnerL, 0x40000001);
                Hu3DMotionSet(burnerR, obj->mtnId[7]);
                Hu3DModelAttrSet(burnerR, 0x40000001);
                fn_1_ShipLand(obj);
                work->mode++;
            } else {
                fn_1_1E80(obj);
            }
            break;
        case 2:
            break;
    }
    shipModel = obj->mdlId[1];
    ship->pos.y = 20.0 * sin(ship->angle);
    if (ship->moveF == 0) {
        ship->angle += 0.1f;
    }
    Hu3DModelPosSetV(shipModel, &work2->ship.pos);
    if (ship->endF) {
        fn_1_ShipSink(obj, work2);
    }
}

void fn_1_2D0C(OMOBJ *obj)
{
    M659PLAYERWORK *work2 = obj->data;
    M659PLAYERWORK *work = work2;
    M659SHIP *ship = &work2->ship;
    HU3D_MODELID charModel = obj->mdlId[0];
    HU3D_MODELID shipModel = obj->mdlId[1];
    Mtx mtx;
    HuVecF pos;
    HuVecF rot;

    switch (ship->state) {
        case 0:
            ship->pos.x = 0.0f;
            ship->pos.y = 0.0f;
            ship->pos.z = 0.0f;
            ship->rot.x = 0.0f;
            ship->rot.y = 90.0f;
            ship->rot.z = 0.0f;
            ship->state++;
            Hu3DModelPosSet(shipModel, 0.0f, 0.0f, 0.0f);
            Hu3DModelAttrReset(lbl_1_bss_28, 1);
            Hu3DModelAttrReset(shipModel, 1);
            Hu3DModelAttrReset(lbl_1_bss_28, 0x40000002);
            work->unk1C.x = work->unk1C.y = work->unk1C.z = 0.0f;
            work->unk28.x = work->unk28.z = 0.0f;
            work->unk28.y = 180.0f;
            work->unk1C.z = -100.0f;
            work->unk1C.x = -50.0f;
            fn_1_220C(obj, 6);
            HuAudFXStop(work2->seNo);
            break;
        case 1:
            if (Hu3DMotionEndCheck(charModel)) {
                Hu3DMotionTimeSet(charModel, 10.0f);
            }
            Hu3DModelObjMtxGet(lbl_1_bss_28, "ENDmot-grid1", mtx);
            Hu3DMtxTransGet(mtx, &pos);
            Hu3DMtxRotGet(mtx, &rot);
            Hu3DModelPosSetV(shipModel, &pos);
            Hu3DModelRotSetV(shipModel, &rot);
            break;
    }
}

void fn_1_2FE0(OMOBJ *obj)
{
    M659PLAYERWORK *work = obj->data;
    M659SHIP *ship = &work->ship;
    s32 range;
    HU3D_MODELID shipModel = obj->mdlId[1];
    HuVecF target;

    switch (ship->state) {
        case 0:
            if ((frand() & 1) == 0) {
                ship->pos.x = 3000.0f;
                target.x = -3000.0f;
            } else {
                ship->pos.x = -3000.0f;
                target.x = 3000.0f;
            }
            target.z = ship->pos.z = 4000.0f;
            range = 6000;
            ship->pos.y = -3000.0f + frand() % range;
            target.y = -3000.0f + frand() % range;
            PSVECSubtract(&target, &work->ship.pos, &ship->dir);
            PSVECNormalize(&ship->dir, &ship->dir);
            fn_1_220C(obj, 6);
            ship->state++;
        case 1:
            ship->pos.x += 40.0f * ship->dir.x;
            ship->pos.y += 40.0f * ship->dir.y;
            ship->rot.x -= 20.0f;
            ship->rot.y = 90.0f;
            break;
    }
    Hu3DModelPosSetV(shipModel, &work->ship.pos);
    Hu3DModelRotSetV(shipModel, &work->ship.rot);
}

void fn_1_329C(OMOBJMAN *objman)
{
    OMOBJ *obj;
    M659EFFWORK *work;

    obj = omAddObjEx(objman, 30, 5, 1, -1, fn_1_39A8);
    lbl_1_bss_4C = obj;
    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M659EFFWORK), HU_MEMNUM_OVL);
    obj->data = work;
    memset(work, 0, sizeof(M659EFFWORK));
}

void fn_1_3324(void) { }

/* @@PART2@@ */
/* --- part 2 provisional declarations (part 1 owns these; see report) --- */

/* One floating part of the course. */
typedef struct M659Part_s {
    /* 0x00 */ HU3D_MODELID mdlId;
    /* 0x04 */ HuVecF pos;
    /* 0x10 */ HuVecF vel;
    /* 0x1C */ HuVecF rot;
    /* 0x28 */ HuVecF rotSpeed;
    /* 0x34 */ M659COLL coll;
    /* 0x70 */ s32 dispF;
    /* 0x74 */ float tpLvl;
} M659_PART; /* size 0x78 */

typedef struct M659Row_s {
    /* 0x00 */ M659_PART *part[7];
    /* 0x1C */ s16 num;
    /* 0x1E */ u16 mask;
} M659_ROW; /* size 0x20 */

/* Course object work (lbl_1_bss_4C->data). */
typedef struct M659StageWork_s {
    /* 0x0000 */ M659_ROW row[22];
    /* 0x02C0 */ M659_PART part[154];
    /* 0x4AF0 */ s32 partNum;
    /* 0x4AF4 */ s16 mode;
    /* 0x4AF8 */ float speed;
    /* 0x4AFC */ s16 rowNo;
    /* 0x4AFE */ s16 rowNo2;
} M659_STAGEWORK; /* size 0x4B00 */

/* Collision registry work (lbl_1_bss_54->data). */
typedef struct M659ColWork_s {
    /* 0x000 */ M659COLL *ent[200];
    /* 0x320 */ M659COLL *box[130];
} M659_COLWORK; /* size 0x528 */

/* Ship object work (lbl_1_bss_58->data). */
typedef struct M659ShipWork_s {
    /* 0x00 */ u8 unk0[0x28];
    /* 0x28 */ HuVecF pos;
    /* 0x34 */ float scale;
    /* 0x38 */ float z;
    /* 0x3C */ float zSpeed;
} M659_SHIPWORK; /* size 0x40 */

typedef struct M659Com_s {
    /* 0x00 */ OMOBJ *obj;
    /* 0x04 */ s32 comF;
    /* 0x08 */ s32 wait;
} M659_COM;

typedef struct M659ComWork_s {
    /* 0x00 */ M659_COM *com[2];
    /* 0x08 */ s16 mode;
    /* 0x0C */ s32 unkC;
    /* 0x10 */ s32 unk10;
} M659_COMWORK; /* size 0x14 */


void fn_1_3510(OMOBJ *obj);
void fn_1_3898(M659_PART *part);
void fn_1_38E8(M659_PART *part);
void fn_1_4094(OMOBJ *obj);
void fn_1_4280(OMOBJ *obj);
void fn_1_4290(OMOBJ *obj);
s32 fn_1_450C(M659COLL *a, M659COLL *b);
void fn_1_530C(OMOBJ *obj);
void fn_1_564C(OMOBJ *obj);
void fn_1_59E0(OMOBJ *obj);
void fn_1_5A14(OMOBJ *obj);
void fn_1_5B58(OMOBJ *obj);
void fn_1_5CAC(OMOBJ *obj);
BOOL fn_1_5DB4(M659_COM *com);
void fn_1_5E08(M659_COM *com);
void fn_1_5E9C(M659_COM *com);
void fn_1_64B0(M659_COM *com);
void fn_1_6714(M659_COM *com, s16 dir);

/* --- part 2 functions --- */


void fn_1_3328(void)
{
    M659_STAGEWORK *work = lbl_1_bss_4C->data;
    M659_PART *part = NULL;
    s16 i;

    for (i = 0; i < work->partNum; i++) {
        part = &work->part[i];
        part->coll.active = 0;
        Hu3DModelAttrSet(part->mdlId, HU3D_ATTR_DISPOFF);
    }
}

s16 fn_1_33B0(void)
{
    M659_STAGEWORK *work = lbl_1_bss_4C->data;
    return work->rowNo;
}

void fn_1_33D8(OMOBJ *obj)
{
    M659_STAGEWORK *work = obj->data;
    HU3D_MODELID mdlId = 0;
    s16 unk = 0;
    s32 i;

    for (i = 0; i < 5; i++) {
        u32 dataTbl[5] = { DATANUM(DATA_m659, 0x0D), DATANUM(DATA_m659, 0x0E), DATANUM(DATA_m659, 0x0F), DATANUM(DATA_m659, 0x10),
            DATANUM(DATA_m659, 0x11) };
        mdlId = obj->mdlId[i] = Hu3DModelCreateData(dataTbl[i]);
        Hu3DModelLayerSet(mdlId, 3);
        Hu3DModelCameraSet(mdlId, 3);
        Hu3DModelPosSet(mdlId, -1000.0f, 0.0f, 0.0f);
        Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
        Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
    }
}

void fn_1_3510(OMOBJ *obj)
{
    M659_STAGEWORK *work = obj->data;
    M659_ROW *row = NULL;
    M659_PART *part = NULL;
    s16 i = 0;
    s16 j = 0;

    for (i = 0; i < 22; i++) {
        row = &work->row[i];
        for (j = 0; j < 7; j++) {
            part = row->part[j];
            if (part != NULL) {
                if (part->pos.z < -500.0f && part->dispF == 0) {
                    continue;
                }
                part->pos.z -= 25.0f + work->speed / 66.0f;
                if (part->dispF == 0) {
                    if (part->pos.z < 11000.0f) {
                        fn_1_3898(part);
                        work->rowNo2 = i;
                    }
                } else if (part->pos.z < -500.0f) {
                    fn_1_38E8(part);
                    work->rowNo = i + 1;
                } else if (part->tpLvl < 1.0f) {
                    part->tpLvl += 0.01f;
                    if (part->tpLvl > 1.0f) {
                        part->tpLvl = 1.0f;
                    }
                    Hu3DModelTPLvlSet(part->mdlId, part->tpLvl);
                }
            }
        }
    }
    work->speed += 0.88f;
}

void fn_1_36DC(OMOBJ *obj, s16 rowNo)
{
    M659_STAGEWORK *work = obj->data;
    M659_ROW *row = &work->row[rowNo];
    M659_ROW *prev = NULL;
    M659_PART *part = NULL;
    u16 mask = row->mask;
    u16 full = 0;
    u16 bit = 0;
    s16 i;
    s16 col;

    for (i = 0; i < 7; i++) {
        full |= (1 << i);
    }
    row->num = 5 - ((rowNo < 5) ? 1 : 0);
    OSReport("parts index : %d ( %d )\n", rowNo, row->num);
    if (rowNo - 1 >= 0) {
        prev = &work->row[rowNo - 1];
        mask |= prev->mask;
    }
    for (i = 0; i < row->num; i++) {
        do {
            if (prev && (mask ^ full) == 0) {
                mask ^= prev->mask;
            }
            col = frand() % 7;
        } while (mask & (1 << col));
        bit = 1 << col;
        mask |= bit;
        row->mask |= bit;
        part = row->part[col] = &work->part[work->partNum];
        work->partNum++;
    }
}

void fn_1_3894(void)
{
}

void fn_1_3898(M659_PART *part)
{
    part->coll.active = 1;
    part->dispF = 1;
    Hu3DModelAttrReset(part->mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelTPLvlSet(part->mdlId, part->tpLvl);
}

void fn_1_38E8(M659_PART *part)
{
    part->coll.active = 0;
    part->dispF = 0;
    Hu3DModelAttrSet(part->mdlId, HU3D_ATTR_DISPOFF);
}

s32 fn_1_392C(void)
{
    s32 no = rand8() % 16;
    s32 mdlTbl[17] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 2, 2, 2 };
    return mdlTbl[no];
}

void fn_1_39A8(OMOBJ *obj)
{
    M659_STAGEWORK *work = obj->data;
    M659_PART *part = NULL;
    s32 unk18 = 0;
    s32 unk14 = 0;
    M659_ROW *row;
    M659COLL *col;
    s16 i;
    s16 j;
    s32 k;

    fn_1_33D8(obj);
    memset(work, 0, sizeof(work->row));
    work->partNum = 0;
    for (i = 0; i < 22; i++) {
        fn_1_36DC(obj, i);
        for (j = 0; j < 7; j++) {
            row = &work->row[i];
            if (row->mask & (1 << j)) {
                part = row->part[j];
                part->mdlId = Hu3DModelLink(obj->mdlId[fn_1_392C()]);
                Hu3DModelAttrReset(part->mdlId, HU3D_ATTR_DISPOFF);
                Hu3DModelLayerSet(part->mdlId, 6);
                part->pos.x = lbl_1_data_70[j] = 1200.0f - 400.0f * j;
                part->pos.y = 0.0f;
                part->pos.z = (11000.0f + 3050.0f * i) - ((rand8() % 200 - 100) * 4);
                part->rotSpeed.x = 0.1f * (frand() % 10);
                part->rotSpeed.y = 0.1f * (frand() % 10);
                Hu3DModelPosSetV(part->mdlId, &part->pos);
                Hu3DModelCameraSet(part->mdlId, 3);
                if (part->pos.z > 11000.0f) {
                    fn_1_38E8(part);
                }
                col = &part->coll;
                col->active = 1;
                col->group = 3;
                col->unk8 = 1;
                col->unkC = 0;
                col->unk10 = 0;
                col->obj = obj;
                col->func = NULL;
                col->hook = NULL;
                col->pos = &part->pos;
                col->unk24 = &part->vel;
                col->unk28 = part->pos;
                col->radius = 150.0f;
                col->unk38 = 1.0f;
                fn_1_4CA4(col);
            }
        }
    }
    work->mode = 0;
    lbl_1_bss_3C[0] = Hu3DModelCreateData(DATANUM(DATA_m659, 0x15));
    lbl_1_bss_3C[7] = Hu3DModelLink(lbl_1_bss_3C[0]);
    lbl_1_bss_3C[1] = Hu3DModelCreateData(DATANUM(DATA_m659, 0x16));
    for (k = 2; k < 7; k++) {
        lbl_1_bss_3C[k] = Hu3DModelLink(lbl_1_bss_3C[1]);
    }
    for (k = 0; k < 8; k++) {
        Hu3DModelPosSet(lbl_1_bss_3C[k], 1400.0f - 400.0f * k, 0.0f, (k == 0 || k == 7) ? 0.0f : -3000.0f);
        Hu3DModelAttrReset(lbl_1_bss_3C[k], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(lbl_1_bss_3C[k], HU3D_MOTATTR_LOOP);
        Hu3DMotionSpeedSet(lbl_1_bss_3C[k], 2.0f);
        Hu3DModelLayerSet(lbl_1_bss_3C[k], 4);
    }
    obj->objFunc = fn_1_4094;
}

#pragma dont_inline on /* cross-file call: remove at the file split */
void fn_1_4094(OMOBJ *obj)
{
    M659_STAGEWORK *work = obj->data;
    M659_PART *part = NULL;
    s16 i;

    switch (work->mode) {
        case 0:
            work->speed = 0.0f;
            work->mode++;
            break;
        case 1:
            if (MgSeqModeGet() > 6) {
                work->mode++;
            } else if (!fn_1_1840(0) && !fn_1_1840(1)) {
                fn_1_3510(obj);
            }
            break;
        case 2:
            if (MgSeqModeGet() == 7) {
                work->mode++;
            }
            break;
        case 3:
            break;
    }
    for (i = 0; i < work->partNum; i++) {
        part = &work->part[i];
        part->rot.x += part->rotSpeed.x;
        part->rot.y += part->rotSpeed.y;
        if (part->dispF == 1) {
            Hu3DModelPosSetV(part->mdlId, &part->pos);
            Hu3DModelRotSetV(part->mdlId, &part->rot);
        }
    }
}
#pragma dont_inline reset

/* Unreferenced .data at 0x194 (after fn_1_36DC's string): may belong to the next file (see report). */
struct {
    s32 unk0[4];
    char name[5][10];
} lbl_1_data_194 = { { 0, 0, 0, 0 }, { "col", "post_R", "post_L", "post_R_C", "post_L_C" } };

/* file boundary (.rodata 0x200): collision registry */


/* MSL's __fpclassifyf (float.h); isnan() is fpclassify(x) == 1 */
static inline s32 fn_1_FpClassifyF(float value)
{
    switch (*(s32 *)&value & 0x7F800000) {
        case 0x7F800000:
            if ((*(s32 *)&value & 0x7FFFFF) != 0) {
                return 1;
            }
            return 2;
        case 0:
            if ((*(s32 *)&value & 0x7FFFFF) != 0) {
                return 5;
            }
            return 3;
    }
    return 4;
}

void fn_1_41F4(OMOBJMAN *objman)
{
    OMOBJ *obj;
    M659_COLWORK *work;
    obj = omAddObjEx(objman, 70, 0, 0, -1, fn_1_4280);
    lbl_1_bss_54 = obj;
    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M659_COLWORK), HU_MEMNUM_OVL);
    obj->data = work;
    memset(work, 0, sizeof(M659_COLWORK));
}

void fn_1_427C(void)
{
}

void fn_1_4280(OMOBJ *obj)
{
    obj->objFunc = fn_1_4290;
}

void fn_1_4290(OMOBJ *obj)
{
    M659_COLWORK *work = obj->data;
    M659COLL *a;
    M659COLL *pa;
    M659COLL *b;
    M659COLL *pb;
    M659COLL *pc;
    s32 i;
    s32 j;
    s32 hitF = 0;

    for (i = 0; i < 200; i++) {
        a = work->ent[i];
        if (a != NULL) {
            pa = a;
            if ((pa->active & 1) && pa->unk10 == 0) {
                for (j = i + 1; j < 200; j++) {
                    b = work->ent[j];
                    if (b != NULL) {
                        pb = b;
                        if ((pb->active & 1) && pb->unk10 == 0 && (pa->group & pb->group)) {
                            if (fn_1_450C(a, b) == 1) {
                                hitF = 1;
                            }
                        }
                    }
                }
            }
        }
    }
    if (hitF == 1) {
        lbl_1_bss_50 = 1;
    }
    for (i = 0; i < 200; i++) {
        a = work->ent[i];
        if (a != NULL) {
            pa = a;
            if (pa->unk10 == 0) {
                pc = a;
                if (fn_1_FpClassifyF(pc->pos->x) == 1 || fn_1_FpClassifyF(pc->pos->z) == 1) {
                    *pc->pos = pc->unk28;
                }
            }
            if (pa->func != NULL) {
                pa->func(pa->obj);
            }
        }
    }
}

s32 fn_1_450C(M659COLL *a, M659COLL *b)
{
    HuVecF *pa = a->pos;
    HuVecF *pb = b->pos;
    float dx = pa->x - pb->x;
    float dz = pa->z - pb->z;
    float dist = sqrtf(dx * dx + dz * dz);
    float sum = a->radius + b->radius;
    float k;
    HuVecF mid;

    if (sum > dist) {
        if (0.0 == dist) {
            dx = 0.0f;
            dz = -1.0f;
        } else {
            dx /= dist;
            dz /= dist;
        }
        mid.x = pa->x + 0.5 * (pb->x - pa->x);
        mid.z = pa->z + 0.5 * (pb->z - pa->z);
        dist = 0.5 * sum;
        pa->x = mid.x + dx * dist;
        pa->z = mid.z + dz * dist;
        pb->x = mid.x - dx * dist;
        pb->z = mid.z - dz * dist;
        if ((a->unk8 || b->unk8) && (b->unk8 || a->unk8)) {
            k = 0.1f;
            a->unk24->x = a->unk24->x + a->unk38 * (k * (dx * dist));
            a->unk24->z += a->unk38 * (k * (dz * dist));
            k = 0.1f;
            b->unk24->x = b->unk24->x - b->unk38 * (k * (dx * dist));
            b->unk24->z -= b->unk38 * (k * (dz * dist));
        }
        if (!lbl_1_bss_50) {
            if (a->hook != NULL) {
                a->hook(a, b);
            }
            if (b->hook != NULL) {
                b->hook(b, a);
            }
        }
        return 1;
    }
    return 0;
}

void fn_1_4918(HuVecF a, HuVecF b, HuVecF *out)
{
    out->x = a.x - b.x;
    out->z = a.z - b.z;
}

double fn_1_493C(HuVecF v)
{
    return sqrt(v.x * v.x + v.z * v.z);
}

double fn_1_4ABC(HuVecF a, HuVecF b)
{
    HuVecF d;
    fn_1_4918(a, b, &d);
    return fn_1_493C(d);
}

s32 fn_1_4CA4(M659COLL *coll)
{
    OMOBJ *obj = lbl_1_bss_54;
    M659_COLWORK *work = obj->data;
    M659COLL **slot = work->ent;
    s32 i;

    for (i = 0; i < 200; i++, slot++) {
        if (*slot == NULL) {
            *slot = coll;
            return i;
        }
    }
    return -1;
}

s32 fn_1_4D1C(M659COLL *box)
{
    OMOBJ *obj = lbl_1_bss_54;
    M659_COLWORK *work = obj->data;
    M659COLL **slot = work->box;
    s32 i;

    for (i = 0; i < 130; i++, slot++) {
        if (*slot == NULL) {
            *slot = box;
            return i + 200;
        }
    }
    return -1;
}

void fn_1_4D94(s32 idx)
{
    OMOBJ *obj = lbl_1_bss_54;
    M659_COLWORK *work = obj->data;

    if (idx >= 0) {
        if (idx < 200) {
            work->ent[idx] = NULL;
        }
        idx -= 200;
        if (idx < 130) {
            work->box[idx] = NULL;
        }
    }
}

M659COLL *fn_1_4DF8(s32 idx)
{
    OMOBJ *obj = lbl_1_bss_54;
    M659_COLWORK *work = obj->data;

    if (idx < 0) {
        return NULL;
    }
    if (idx < 200) {
        return work->ent[idx];
    }
    idx -= 200;
    if (idx < 130) {
        return work->box[idx];
    }
    return NULL;
}

/* file boundary (.rodata 0x228): ship */


#pragma dont_inline on /* cross-file call: remove at the file split */
void fn_1_4E68(OMOBJMAN *objman)
{
    OMOBJ *obj;
    M659_SHIPWORK *work;

    obj = omAddObjEx(objman, 30, 5, 3, -1, fn_1_530C);
    lbl_1_bss_58 = obj;
    obj->stat |= OM_STAT_MODELPAUSE;
    work = obj->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M659_SHIPWORK), HU_MEMNUM_OVL);
    memset(work, 0, sizeof(M659_SHIPWORK));
    work->scale = 0.6f;
    work->z = 7500.0f;
    work->zSpeed = work->z / 2040.0f;
    fn_1_329C(objman);
}
#pragma dont_inline reset

void fn_1_4F48(void)
{
}

void fn_1_4F4C(HuVecF *pos)
{
    M659_SHIPWORK *work = lbl_1_bss_58->data;
    pos->x = work->pos.x;
    pos->y = work->pos.y;
    pos->z = work->pos.z;
}

void fn_1_4F88(OMOBJ *obj)
{
    M659_SHIPWORK *work = obj->data;
    HU3D_MODELID mdlId = 0;
    HU3D_MOTIONID motId = 0;

    mdlId = obj->mdlId[0] = Hu3DModelCreateData(DATANUM(DATA_m659, 0x00));
    motId = obj->mtnId[0] = Hu3DJointMotionData(mdlId, DATANUM(DATA_m659, 0x01));
    Hu3DMotionSet(mdlId, motId);
    Hu3DMotionSpeedSet(mdlId, 1.0f);
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
    Hu3DModelLayerSet(mdlId, 3);
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 17000.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 5.0f);
    Hu3DModelScaleSet(mdlId, work->scale, work->scale, work->scale);
    Hu3DModelCameraSet(mdlId, 3);
    mdlId = obj->mdlId[1] = Hu3DModelCreateData(DATANUM(DATA_m659, 0x02));
    motId = obj->mtnId[1] = Hu3DJointMotionData(mdlId, DATANUM(DATA_m659, 0x03));
    Hu3DMotionSet(mdlId, motId);
    Hu3DMotionSpeedSet(mdlId, 1.0f);
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
    Hu3DModelLayerSet(mdlId, 5);
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 17000.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 5.0f);
    Hu3DModelScaleSet(mdlId, work->scale, work->scale, work->scale);
    Hu3DModelCameraSet(mdlId, 3);
    Hu3DZClearLayerSet(1);
    Hu3DBGColorSet(0, 0, 50);
}

void fn_1_51F0(OMOBJ *obj)
{
    M659_SHIPWORK *work = obj->data;
    HU3D_MODELID mdlId;
    HU3D_MOTIONID motId;

    mdlId = obj->mdlId[3] = Hu3DModelCreateData(DATANUM(DATA_m659, 0x04));
    motId = obj->mtnId[2] = Hu3DJointMotionData(mdlId, DATANUM(DATA_m659, 0x05));
    Hu3DMotionSet(mdlId, motId);
    Hu3DMotionSpeedSet(mdlId, 1.0f);
    Hu3DModelLayerSet(mdlId, 1);
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, work->z);
    Hu3DModelRotSet(mdlId, 0.0f, 180.0f, 0.0f);
    Hu3DModelCameraSet(mdlId, 3);
}

void fn_1_530C(OMOBJ *obj)
{
    fn_1_4F88(obj);
    fn_1_51F0(obj);
    obj->objFunc = fn_1_564C;
}

#pragma dont_inline on /* cross-file call: remove at the file split */
void fn_1_564C(OMOBJ *obj)
{
    M659_SHIPWORK *work = obj->data;
    float scale = work->scale;
    HU3D_MODELID mdlId;

    if (MgSeqModeGet() == 5 || MgSeqModeGet() == 3 || (MgSeqModeGet() == 6 && !fn_1_1840(0) && !fn_1_1840(1))) {
        mdlId = obj->mdlId[0];
        Hu3DModelScaleSet(mdlId, scale, scale, scale);
        mdlId = obj->mdlId[1];
        Hu3DModelScaleSet(mdlId, scale, scale, scale);
        work->scale += 0.0002f;
        if (work->scale > 1.0f) {
            work->scale = 1.0f;
        }
        mdlId = obj->mdlId[3];
        Hu3DModelPosSet(mdlId, 0.0f, 0.0f, work->z);
        work->z -= work->zSpeed;
        if (work->z < 0.0f) {
            work->z = 0.0f;
        }
    }
}
#pragma dont_inline reset

void fn_1_57BC(void)
{
    M659_SHIPWORK *work = lbl_1_bss_58->data;
    float scale = work->scale;
    HU3D_MODELID mdlId;

    mdlId = lbl_1_bss_58->mdlId[0];
    Hu3DModelScaleSet(mdlId, 1.0f, 1.0f, 1.0f);
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 12000.0f);
    mdlId = lbl_1_bss_58->mdlId[1];
    Hu3DModelScaleSet(mdlId, 1.0f, 1.0f, 1.0f);
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 12000.0f);
    mdlId = lbl_1_bss_58->mdlId[3];
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(mdlId, 0.7f, 0.7f, 1.0f);
}

/* file boundary (.rodata 0x258, .data 0x1D8): COM */

s32 lbl_1_data_1D8[4] = { 5, 3, 2, 2 };


void fn_1_5944(OMOBJMAN *objman)
{
    OMOBJ *obj;
    M659_COMWORK *work;
    obj = lbl_1_bss_60 = omAddObjEx(objman, 70, 0, 0, -1, fn_1_59E0);
    obj->stat |= OM_STAT_MODELPAUSE;
    work = obj->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M659_COMWORK), HU_MEMNUM_OVL);
    memset(work, 0, sizeof(M659_COMWORK));
}

void fn_1_59DC(void)
{
}

void fn_1_59E0(OMOBJ *obj)
{
    M659_COMWORK *work = obj->data;
    work->mode = 0;
    work->unkC = 0;
    obj->objFunc = fn_1_5A14;
}

void fn_1_5A14(OMOBJ *obj)
{
    M659_COMWORK *work = obj->data;
    M659_COM **com;
    s32 i;

    switch (work->mode) {
        case 0:
            if (MgSeqModeGet() >= 2) {
                work->unk10 = 0;
                work->mode++;
            }
            break;
        case 1:
            work->mode++;
            break;
        case 2:
            work->mode++;
            break;
        case 3:
            work->mode++;
            break;
        case 4:
            work->mode++;
            break;
        case 5:
            work->mode++;
            break;
        case 6:
            work->unk10 = 1;
            obj->objFunc = fn_1_5B58;
            work->mode = 0;
            work->unkC = 0;
            com = NULL;
            for (i = 0; i < 2; i++) {
                com = &work->com[i];
                if ((*com)->comF) {
                    fn_1_5E9C(*com);
                }
            }
            break;
    }
    work->unkC++;
}

void fn_1_5B58(OMOBJ *obj)
{
    M659_COMWORK *work = obj->data;
    M659_COM **com = NULL;
    s32 i = 0;

    switch (work->mode) {
        case 0:
            if (MgSeqModeGet() == 5) {
                work->mode++;
            }
            work->unkC = 0;
            break;
        case 1:
            for (i = 0; i < 2; i++) {
                com = &work->com[i];
                if ((*com)->comF && fn_1_5DB4(*com)) {
                    fn_1_64B0(*com);
                }
            }
            work->mode++;
            break;
        case 2:
            for (i = 0; i < 2; i++) {
                com = &work->com[i];
                if ((*com)->comF) {
                    fn_1_5E08(*com);
                    if (fn_1_5DB4(*com)) {
                        work->mode = 1;
                    }
                }
            }
            break;
    }
    work->unkC++;
}

void fn_1_5C9C(OMOBJ *obj)
{
    obj->objFunc = fn_1_5CAC;
}

void fn_1_5CAC(OMOBJ *obj)
{
}

void fn_1_5CB0(OMOBJ *obj)
{
    M659PLAYERWORK *player = obj->data;
    M659_COMWORK *work = lbl_1_bss_60->data;
    M659_COM **com = &work->com[player->grpNo];

    if (work->mode == 0) {
        if (*com != NULL) {
            OSReport("Error: M659ComPlayerSet() - !*com != NULL\n");
        }
        *com = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M659_COM), HU_MEMNUM_OVL);
        player->com.rowNo = -1;
        if (*com) {
            (*com)->obj = obj;
            (*com)->comF = player->com.type;
        } else {
            OSReport("Error: M659ComPlayerSet() - !omMalloc()\n");
        }
    }
}

s32 fn_1_5D8C(void)
{
    M659_COMWORK *work = lbl_1_bss_60->data;
    return work->unk10;
}

BOOL fn_1_5DB4(M659_COM *com)
{
    M659_COMWORK *work = lbl_1_bss_60->data;
    M659PLAYERWORK *player;
    if (com->comF) {
        player = com->obj->data;
        if (!player->com.comInputF) {
            return TRUE;
        }
    }
    return FALSE;
}

void fn_1_5E08(M659_COM *com)
{
    M659PLAYERWORK *player = com->obj->data;

    switch (player->com.unkAC) {
        case 0:
            player->com.unkAC++;
        case 1:
            player->com.unkAC++;
            break;
        case 2:
            player->com.unkAC++;
        case 3:
            player->com.unkAC++;
            break;
        case 4:
            player->com.comInputF = 0;
            player->com.unkAC = 0;
            break;
    }
}

#pragma dont_inline on /* cross-file call: remove at the file split */
void fn_1_5E9C(M659_COM *com)
{
    M659PLAYERWORK *player = com->obj->data;
    M659PLAYERCOM *info = &player->com;
    M659_STAGEWORK *stage = lbl_1_bss_4C->data;
    M659_ROW *curRow = &stage->row[stage->rowNo];
    s32 lastCol = 3;
    HuVecF start = { 0.0f, 0.0f, 5950.0f };
    M659_ROW *row;
    M659COMSTEP *step;
    s32 unk14;
    s16 i;
    s32 num;
    s16 j;
    double dist;
    double distTbl[3];
    s32 colTbl[3];
    HuVecF posTbl[3];
    s32 range;
    s16 wait;
    s32 sel;
    s32 lo;
    s32 hi;
    s32 k;

    if (info->type) {
        for (i = 0; i < 22; i++) {
            row = &stage->row[i];
            step = &info->step[i];
            unk14 = 0;
            num = 0;
            step->dist = 10000.0;
            distTbl[0] = 100000.0;
            distTbl[1] = 100000.0;
            distTbl[2] = 100000.0;
            colTbl[0] = 20;
            colTbl[1] = 20;
            colTbl[2] = 20;
            for (j = 0; j < 7; j++) {
                HuVecF *prev = NULL;
                HuVecF pos = { 0.0f, 0.0f, 0.0f };
                pos.x = lbl_1_data_70[j];
                pos.z = 9000.0f + 3050.0f * i;
                if (row->part[j] == NULL) {
                    if (i == 0) {
                        prev = &start;
                    } else {
                        prev = &info->step[i - 1].pos;
                    }
                    dist = fn_1_4ABC(pos, *prev);
                    distTbl[num] = dist;
                    colTbl[num] = j;
                    posTbl[num] = pos;
                    num++;
                }
            }
            switch (info->comDif) {
                case 0:
                    range = 3;
                    wait = rand8() % lbl_1_data_1D8[0] + 1;
                    break;
                case 1:
                    range = 2;
                    wait = rand8() % lbl_1_data_1D8[1] + 1;
                    break;
                case 2:
                    range = 1;
                    wait = rand8() % lbl_1_data_1D8[2];
                    break;
                case 3:
                    range = 1;
                    wait = rand8() % lbl_1_data_1D8[3];
                    break;
            }
            dist = 10000.0;
            sel = rand8() % num;
            lo = lastCol - range;
            hi = lastCol + range;
            if (lo < 0) {
                lo = 0;
            }
            if (hi > 7) {
                hi = 7;
            }
            if (lo <= colTbl[0] && colTbl[num] <= hi) {
                wait = rand8() % 10 + 1;
            } else {
                for (k = 0; k < num; k++) {
                    switch (info->comDif) {
                        case 0:
                            if (distTbl[k] < dist && rand8() % 100 < 50) {
                                sel = k;
                                dist = distTbl[k];
                            }
                            break;
                        case 1:
                            if (distTbl[k] < dist && rand8() % 100 < 70) {
                                sel = k;
                                dist = distTbl[k];
                            }
                            break;
                        case 2:
                            if (distTbl[k] < dist && rand8() % 100 < 80) {
                                sel = k;
                                dist = distTbl[k];
                            }
                            break;
                        case 3:
                            if (distTbl[k] < dist) {
                                sel = k;
                                dist = distTbl[k];
                            }
                            break;
                    }
                }
            }
            step->dist = distTbl[sel];
            step->lane = colTbl[sel];
            step->pos = posTbl[sel];
            if (abs(lastCol - colTbl[sel]) <= 1) {
                wait = rand8() % 10 + 1;
            }
            step->wait = wait;
            lastCol = colTbl[sel];
        }
    }
}
#pragma dont_inline reset

#pragma dont_inline on /* cross-file call: remove at the file split */
void fn_1_64B0(M659_COM *com)
{
    M659_COMWORK *work = lbl_1_bss_60->data;
    M659PLAYERWORK *player = com->obj->data;
    M659SHIP *ship = &player->ship;
    M659_STAGEWORK *stage = lbl_1_bss_4C->data;
    s32 unk18 = 0;
    s32 unk14 = 0;
    s32 unk10 = 0;
    M659_COM **comP = &work->com[player->grpNo];
    s16 level = player->com.comDif;
    float unkC = 1500.0f;
    s16 rowNo = fn_1_33B0();

    if (rowNo != player->com.rowNo) {
        (*comP)->wait = player->com.step[rowNo].wait;
        player->com.rowNo = rowNo;
    }
    if (rowNo < 22) {
        if ((*comP)->wait != 0) {
            (*comP)->wait--;
        } else if (ship->moveF == 0) {
            if (player->com.step[rowNo].lane > ship->lane) {
                if (rowNo == 0 || stage->row[rowNo - 1].part[ship->lane + 1] == NULL) {
                    fn_1_6714(com, 1);
                } else if (stage->row[rowNo - 1].part[ship->lane + 1]->pos.z < 0.0f) {
                    fn_1_6714(com, 1);
                }
            } else if (player->com.step[rowNo].lane < ship->lane) {
                if (rowNo == 0 || stage->row[rowNo - 1].part[ship->lane - 1] == NULL) {
                    fn_1_6714(com, 0);
                } else if (stage->row[rowNo - 1].part[ship->lane - 1]->pos.z < 0.0f) {
                    fn_1_6714(com, 0);
                }
            }
        }
    }
}
#pragma dont_inline reset

void fn_1_6714(M659_COM *com, s16 dir)
{
    M659PLAYERWORK *player = com->obj->data;
    player->com.comInput = dir;
    player->com.comInputF = 1;
    player->com.unkAC = 0;
}
/* @@END@@ */
