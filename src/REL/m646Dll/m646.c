/* @@HEAD@@ */
#include "REL/m646Dll/m646.h"
#include "math.h"

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

/* Stage setup table (lbl_1_data_140, fn_1_4ED4). */
typedef struct M646StageData_s {
    s32 dataNum[2]; /* 0x00 */
    char objName[5][10]; /* 0x08 */
    s32 unk3C[5]; /* 0x3C */
} M646STAGEDATA; /* size 0x50 */

/* .bss */
M646WORK lbl_1_bss_0;
s16 lbl_1_bss_28[4];
OMOBJ *lbl_1_bss_30[4][3];
OMOBJ *lbl_1_bss_60;
OMOBJ *lbl_1_bss_68;
OMOBJ *lbl_1_bss_70[4];
OMOBJ *lbl_1_bss_80;
HuVecF lbl_1_bss_84[4];
OMOBJ *lbl_1_bss_B8;
OMOBJ *lbl_1_bss_C0;

/* .data: file A (0x0 - 0x38) */
M646WORK *lbl_1_data_0 = &lbl_1_bss_0;
s32 lbl_1_data_4[2] = { DATANUM(DATA_m646, 0x00), DATANUM(DATA_m646, 0x01) };
MGSEQ_PARAM lbl_1_data_C = { 30, 0, fn_1_858, fn_1_878, fn_1_8A4, fn_1_908, fn_1_934, fn_1_9A0, fn_1_AB4, fn_1_AF4, fn_1_AF8 };

/* .data: file B (0x38 - 0x108) */
HuVecF lbl_1_data_38 = { 0.0f, 0.0f, 0.0f };
HuVecF lbl_1_data_44 = { 0.0f, 0.0f, 0.0f };
s32 lbl_1_data_50[4] = { DATANUM(DATA_m646, 0x26), DATANUM(DATA_m646, 0x26), DATANUM(DATA_m646, 0x26), DATANUM(DATA_m646, 0x26) };
s32 lbl_1_data_60[4] = { DATANUM(DATA_m646, 0x2B), DATANUM(DATA_m646, 0x2B), DATANUM(DATA_m646, 0x2B), DATANUM(DATA_m646, 0x2B) };
s32 lbl_1_data_70[4] = { DATANUM(DATA_m646, 0x1A), DATANUM(DATA_m646, 0x1B), DATANUM(DATA_m646, 0x1C), DATANUM(DATA_m646, 0x1D) };
s32 lbl_1_data_80[4] = { DATANUM(DATA_m646, 0x1E), DATANUM(DATA_m646, 0x1F), DATANUM(DATA_m646, 0x20), DATANUM(DATA_m646, 0x21) };
s32 lbl_1_data_90[4] = { DATANUM(DATA_m646, 0x22), DATANUM(DATA_m646, 0x23), DATANUM(DATA_m646, 0x24), DATANUM(DATA_m646, 0x25) };
s32 lbl_1_data_A0[4] = { DATANUM(DATA_m646, 0x27), DATANUM(DATA_m646, 0x28), DATANUM(DATA_m646, 0x29), DATANUM(DATA_m646, 0x2A) };
s32 lbl_1_data_B0[4] = { DATANUM(DATA_m646, 0x2C), DATANUM(DATA_m646, 0x2D), DATANUM(DATA_m646, 0x2E), DATANUM(DATA_m646, 0x2F) };
s32 lbl_1_data_C0[4] = { DATANUM(DATA_m646, 0x12), DATANUM(DATA_m646, 0x13), DATANUM(DATA_m646, 0x14), DATANUM(DATA_m646, 0x15) };

/* .data: collision file (0x108 - 0x140) */
float lbl_1_data_108[5] = { 100.0f, 75.0f, 55.0f, 35.0f, 100.0f };
s32 lbl_1_data_11C[9] = { 0, 1, 3, 2, 0, 1, 3, 2, 0 };

/* .data: stage file (0x140 - 0x190) */
M646STAGEDATA lbl_1_data_140 = {
    { DATANUM(DATA_m646, 0x03), DATANUM(DATA_m646, 0x05) },
    { "col", "post_R", "post_L", "post_R_C", "post_L_C" },
    { 12, 8, 8, 4, 4 },
};

/* .data: player file (0x190 - 0x2C0); 0x190, 0x1FC - 0x22A and 0x254 are first used by part 2 */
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

/* @@PART1@@ */
void fn_1_0(void)
{
    memset(&lbl_1_bss_0, 0, sizeof(M646WORK));
    lbl_1_data_0->streamNo = -1;
    lbl_1_data_0->time = GWMgTimeGet();
    lbl_1_data_0->unk14 = 0;
    lbl_1_data_0->unk20 = 0;
}

void fn_1_90(void) { }

void fn_1_94(void)
{
    lbl_1_data_0->objman = omInitObjMan(160, 1000);
    omGameSysInit(lbl_1_data_0->objman);
}

void fn_1_E0(OMOBJMAN *objman)
{
    s32 i = 0;

    Hu3DCameraCreate(HU3D_CAM0);
    Hu3DCameraPerspectiveSet(HU3D_CAM0, 90.0f, 20.0f, 10000.0f, 1.2f);
    lbl_1_data_0->camObj = omAddObjEx(objman, 0x7FDA, 0, 0, -1, fn_1_310);
    for (i = 0; i < 2; i++) {
        lbl_1_data_0->camMotId[i] = Hu3DMotionCreate(HuDataSelHeapReadNum(lbl_1_data_4[i], HU_MEMNUM_OVL, HEAP_MODEL));
    }
    lbl_1_data_0->camMdlId = -1;
}

void fn_1_1E0(void) { }

void fn_1_1E4(s32 no)
{
    if (lbl_1_data_0->camMdlId != -1) {
        Hu3DModelKill(lbl_1_data_0->camMdlId);
    }
    lbl_1_data_0->camMdlId = Hu3DModelCameraCreate(lbl_1_data_0->camMotId[no], HU3D_CAM0);
    Hu3DCameraMotionStart(lbl_1_data_0->camMdlId, HU3D_CAM0);
    if (no == 0) {
        Hu3DMotionSpeedSet(lbl_1_data_0->camMdlId, 1.5f);
    }
    else {
        Hu3DMotionSpeedSet(lbl_1_data_0->camMdlId, 1.0f);
    }
}

BOOL fn_1_2CC(void)
{
    if (Hu3DMotionEndCheck(lbl_1_data_0->camMdlId)) {
        return TRUE;
    }
    return FALSE;
}

void fn_1_310(OMOBJ *obj) { }

void fn_1_314(void) { }

void fn_1_318(void)
{
    GXColor color = { 255, 255, 255, 255 };
    HuVecF pos = { 0.0f, 1010.0f, -100.0f };
    HuVecF dir = { 0.3f, -0.8f, 0.3f };
    HuVecF target = { 20.0f, 45.0f, 1000.0f };
    HU3D_LIGHTID lightId;

    lightId = lbl_1_data_0->lightId = Hu3DGLightCreateV(&pos, &dir, (GXColor *)&target);
    Hu3DGLightPointSet(lightId, 1000.0f, 1.0f, GX_DA_MEDIUM);
    Hu3DGLightStaticSet(lightId, TRUE);
    Hu3DGLightColorSet(lightId, color.r, color.g, color.b, color.a);
}

void fn_1_430(void) { }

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
    fn_1_94();
    fn_1_E0(lbl_1_data_0->objman);
    fn_1_318();
    fn_1_543C(lbl_1_data_0->objman);
    fn_1_2B50(lbl_1_data_0->objman);
    fn_1_4E28(lbl_1_data_0->objman);
    fn_1_AFC(lbl_1_data_0->objman, 0);
    fn_1_AFC(lbl_1_data_0->objman, 1);
    fn_1_AFC(lbl_1_data_0->objman, 2);
    fn_1_AFC(lbl_1_data_0->objman, 3);
    fn_1_8E78(lbl_1_data_0->objman);
    fn_1_98E0(lbl_1_data_0->objman);
    MgSeqCreate(&lbl_1_data_C);
}

void fn_1_858(s16 mode, s16 frameNo)
{
    MgSeqModeNext();
}

void fn_1_878(s16 mode, s16 frameNo)
{
    if (fn_1_A0D4()) {
        MgSeqModeNext();
    }
}

void fn_1_8A4(s16 mode, s16 frameNo)
{
    if (lbl_1_data_0->streamNo == -1 && (GameMesStatGet(MgSeqGameMesIdGet()) & GAMEMES_STAT_FXPLAY)) {
        lbl_1_data_0->streamNo = HuAudSStreamPlay(84);
    }
}

void fn_1_908(s16 mode, s16 frameNo)
{
    if ((u32)MgSeqTimerValueGet() == 0) {
        MgSeqModeNext();
    }
}

void fn_1_934(s16 mode, s16 frameNo)
{
    if (MgSeqFrameNoGet() == 0 && lbl_1_data_0->streamNo != -1) {
        HuAudSStreamFadeOut(lbl_1_data_0->streamNo, 100);
        lbl_1_data_0->streamNo = -1;
    }
}

void fn_1_9A0(s16 mode, s16 frameNo)
{
    s16 i;
    s16 num = 0;
    s16 charNo[4];
    s16 winBit;

    if (MgSeqFrameNoGet() == 0) {
        fn_1_9024();
        for (i = 0; i < 4; i++) {
            charNo[i] = -1;
            fn_1_5564(i, 0);
            fn_1_5964(i, 0);
        }
        winBit = fn_1_8FD4();
        for (i = 0; i < 4; i++) {
            if (winBit & (1 << i)) {
                charNo[num] = GwPlayerConf[i].charNo;
                fn_1_5564(i, 1);
                num++;
            }
        }
        fn_1_9118();
    }
    if (fn_1_A0FC()) {
        MgSeqModeNext();
    }
}

void fn_1_AB4(s16 mode, s16 frameNo)
{
    if (_CheckFlag(0x30002) && MgSeqFrameNoGet() == 90) {
        MgSeqModeNext();
    }
}

void fn_1_AF4(s16 mode, s16 frameNo) { }

void fn_1_AF8(s16 mode, s16 frameNo) { }

void fn_1_AFC(OMOBJMAN *objman, s16 playerNo)
{
    OMOBJ *obj;
    s32 i = 0;
    M646BALLWORK *work;

    for (i = 0; i < 3; i++) {
        obj = omAddObjEx(objman, 40, 6, 4, -1, fn_1_1630);
        lbl_1_bss_30[playerNo][i] = obj;
        obj->stat |= OM_STAT_MODELPAUSE;
        work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M646BALLWORK), HU_MEMNUM_OVL);
        obj->data = work;
        memset(work, 0, sizeof(M646BALLWORK));
        work->playerNo = playerNo;
    }
    lbl_1_bss_28[playerNo] = 0;
}

void fn_1_BF4(void) { }

void fn_1_BF8(OMOBJ *obj)
{
    M646BALLWORK *work = obj->data;
    HU3D_MODELID mdlId;
    M646COLL *coll;

    work->pos = lbl_1_data_38;
    work->vel = lbl_1_data_44;
    mdlId = obj->mdlId[0] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_C0[work->playerNo], HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, -10000.0f);
    Hu3DModelLayerSet(mdlId, 5);
    Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
    coll = &work->coll;
    coll->active = 0;
    coll->group = 10;
    coll->type = 1;
    coll->unkC = 0;
    coll->shape = 0;
    coll->obj = obj;
    coll->func = (void (*)(void *))fn_1_1F24;
    coll->hook = fn_1_1F80;
    coll->pos = &work->pos;
    coll->vel = &work->vel;
    coll->prevPos = work->pos;
    coll->radius = 40.0f;
    coll->push = 1.0f;
    fn_1_3E80(coll);
}

void fn_1_D8C(OMOBJ *obj)
{
    M646BALLWORK *work = obj->data;
    HU3D_MODELID mdlId;
    HU3D_MOTIONID motId;

    mdlId = obj->mdlId[2] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_50[work->playerNo], HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelLayerSet(mdlId, 7);
    Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
    motId = obj->mtnId[0] = Hu3DJointMotion(mdlId, HuDataSelHeapReadNum(lbl_1_data_60[work->playerNo], HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DMotionSpeedSet(mdlId, 0.0f);
    work->effF[0] = 0;
}

void fn_1_E98(OMOBJ *obj)
{
    M646BALLWORK *work = obj->data;
    float z = -40.0f + work->pos.z;
    HU3D_MODELID mdlId = obj->mdlId[2];
    HU3D_MOTIONID motId = obj->mtnId[0];

    Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelPosSet(mdlId, work->pos.x, -20.0f + work->pos.y, z);
    Hu3DMotionSet(mdlId, motId);
    Hu3DMotionSpeedSet(mdlId, 1.0f);
    work->effF[0] = 1;
}

void fn_1_F68(OMOBJ *obj)
{
    M646BALLWORK *work = obj->data;
    HU3D_MODELID mdlId;

    if (work->effF[0]) {
        mdlId = obj->mdlId[2];
        if (Hu3DMotionEndCheck(mdlId)) {
            Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
            work->effF[0] = 0;
        }
    }
}

void fn_1_FDC(OMOBJ *obj)
{
    M646BALLWORK *work = obj->data;
    HU3D_MODELID mdlId;
    HU3D_MOTIONID motId;

    mdlId = obj->mdlId[3] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_70[work->playerNo], HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelLayerSet(mdlId, 7);
    Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
    motId = obj->mtnId[1] = Hu3DJointMotion(mdlId, HuDataSelHeapReadNum(lbl_1_data_80[work->playerNo], HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DMotionSpeedSet(mdlId, 0.0f);
    work->effF[1] = 0;
    mdlId = obj->mdlId[4] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_90[work->playerNo], HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelLayerSet(mdlId, 7);
    Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
    motId = obj->mtnId[2] = Hu3DJointMotion(mdlId, HuDataSelHeapReadNum(lbl_1_data_A0[work->playerNo], HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DMotionSpeedSet(mdlId, 0.0f);
    work->effF[2] = 0;
    mdlId = obj->mdlId[5] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_B0[work->playerNo], HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelLayerSet(mdlId, 7);
    Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
    motId = obj->mtnId[3] = Hu3DJointMotion(mdlId, HuDataSelHeapReadNum(lbl_1_data_B0[work->playerNo], HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DMotionSpeedSet(mdlId, 0.0f);
    work->effF[3] = 0;
}

void fn_1_1290(OMOBJ *obj)
{
    M646BALLWORK *work = obj->data;
    float z = -40.0f + work->pos.z;
    HU3D_MODELID mdlId;
    HU3D_MOTIONID motId;

    mdlId = obj->mdlId[3];
    motId = obj->mtnId[1];
    Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelPosSet(mdlId, work->pos.x, -20.0f + work->pos.y, z);
    Hu3DMotionSet(mdlId, motId);
    Hu3DMotionSpeedSet(mdlId, 1.0f);
    mdlId = obj->mdlId[4];
    motId = obj->mtnId[2];
    Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelPosSet(mdlId, work->pos.x, -20.0f + work->pos.y, z);
    Hu3DMotionSet(mdlId, motId);
    Hu3DMotionSpeedSet(mdlId, 1.0f);
    mdlId = obj->mdlId[5];
    motId = obj->mtnId[3];
    Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelPosSet(mdlId, work->pos.x, -20.0f + work->pos.y, z);
    Hu3DMotionSet(mdlId, motId);
    Hu3DMotionSpeedSet(mdlId, 1.0f);
    work->effF[1] = 1;
    work->effF[2] = 1;
    work->effF[3] = 1;
}

void fn_1_1430(OMOBJ *obj)
{
    M646BALLWORK *work = obj->data;
    HU3D_MODELID mdlId;

    if (work->effF[1]) {
        mdlId = obj->mdlId[3];
        if (Hu3DMotionEndCheck(mdlId)) {
            Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
            work->effF[1] = 0;
        }
    }
    if (work->effF[2]) {
        mdlId = obj->mdlId[4];
        if (Hu3DMotionEndCheck(mdlId)) {
            Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
            work->effF[2] = 0;
        }
    }
    if (work->effF[3]) {
        mdlId = obj->mdlId[5];
        if (Hu3DMotionEndCheck(mdlId)) {
            Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
            work->effF[3] = 0;
        }
    }
}

void fn_1_1514(OMOBJ *obj)
{
    M646BALLWORK *work = obj->data;
    HU3D_MODELID mdlId = obj->mdlId[0];

    Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
    work->coll.active |= 1;
}

void fn_1_1570(OMOBJ *obj, s32 moveF)
{
    M646BALLWORK *work = obj->data;
    HU3D_MODELID mdlId = obj->mdlId[0];

    work->moveF = moveF;
    work->coll.active &= ~1;
}

void fn_1_15A4(OMOBJ *obj, s32 seId)
{
    M646BALLWORK *work = obj->data;
    float z = -40.0f + work->pos.z;
    HuVecF pos;

    pos.x = work->pos.x;
    pos.y = -20.0f + work->pos.y;
    pos.z = z;
    fn_1_B3C0(&pos, seId);
}

void fn_1_1630(OMOBJ *obj)
{
    fn_1_BF8(obj);
    fn_1_D8C(obj);
    fn_1_FDC(obj);
    obj->objFunc = fn_1_1B08;
}

void fn_1_1B08(OMOBJ *obj)
{
    M646BALLWORK *work = obj->data;
    s32 i;
    M646STAGEWORK *stage;
    M646STAGEPART *part;
    OMOBJ *owner;
    M646PLAYERWORK *player;
    M646TARGET *sub;
    HU3D_MODELID mdlId;

    switch (work->mode) {
        case 0:
            work->mode++;
        case 1:
            for (i = 0; i < 6; i++) {
                stage = lbl_1_bss_80->data;
                part = &stage->part[i];
                if (work->hitF == 0 && fn_1_48A4(&part->coll, &work->pos)) {
                    owner = work->owner;
                    player = owner->data;
                    sub = player->comTarget;
                    if (sub) {
                        sub->lockF = 0;
                    }
                    fn_1_E98(obj);
                    fn_1_15A4(obj, 0x7C5);
                    fn_1_1570(obj, 0);
                    if (work->unk14 == 0) {
                        Hu3DModelLayerSet(obj->mdlId[0], 7);
                        Hu3DModelAttrSet(obj->mdlId[0], HU3D_ATTR_ZCMP_OFF);
                    }
                    break;
                }
            }
            break;
        case 2:
            break;
    }
    if (work->moveF) {
        work->pos.x += work->vel.x;
        work->pos.y += work->vel.y;
        work->pos.z -= work->vel.z;
    }
    else {
        work->vel.x *= 0.99;
        work->vel.y -= 1.3333334028720856;
        work->vel.z *= 0.8;
        PSVECAdd(&work->pos, &work->vel, &work->pos);
        if (work->pos.y < -115.0f) {
            mdlId = obj->mdlId[0];
            work->vel.x = work->vel.y = work->vel.z = 0.0f;
            Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
            Hu3DModelPosSet(mdlId, 0.0f, -1000.0f, 0.0f);
        }
    }
    fn_1_F68(obj);
    fn_1_1430(obj);
}

void fn_1_1F24(OMOBJ *obj)
{
    M646BALLWORK *work = obj->data;

    Hu3DModelPosSetV(obj->mdlId[0], &work->pos);
    work->coll.prevPos = work->pos;
}

s32 fn_1_1F80(M646COLL *self, M646COLL *other)
{
    OMOBJ *obj = self->obj;
    M646BALLWORK *work = obj->data;
    OMOBJ *owner = work->owner;
    M646PLAYERWORK *player = NULL;
    s16 *target = other->obj;

    if (owner == NULL) {
        return 0;
    }
    player = owner->data;
    if (target[3] == 0) {
        switch (other->type) {
            case 12:
                work->hit12 = 1;
                break;
            case 2:
                work->hit2 = 1;
                break;
            case 8:
            case 9:
            case 10:
            case 11:
                work->hitF = 1;
                break;
            case 3:
                fn_1_8F04(player->playerNo, 10);
                work->hitF = 1;
                break;
            case 4:
                fn_1_8F04(player->playerNo, 30);
                work->hitF = 1;
                break;
            case 5:
                fn_1_8F04(player->playerNo, 50);
                work->hitF = 1;
                break;
            case 6:
                fn_1_8F04(player->playerNo, 100);
                work->hitF = 1;
                break;
            case 7:
                fn_1_8F5C(player->playerNo);
                work->hitF = 1;
                break;
        }
        switch (other->type) {
            case 3:
            case 4:
            case 5:
            case 8:
            case 9:
            case 10:
            case 11:
                fn_1_15A4(obj, 0x7C2);
                break;
            case 6:
                fn_1_15A4(obj, 0x7C3);
                break;
            case 7:
                fn_1_15A4(obj, 0x7C4);
                break;
        }
        Hu3DModelLayerSet(obj->mdlId[0], 7);
        Hu3DModelAttrSet(obj->mdlId[0], HU3D_ATTR_ZCMP_OFF);
        fn_1_1290(obj);
        fn_1_1570(obj, 1);
    }
    else {
        work->coll.active &= ~1;
        fn_1_1570(obj, 1);
        work->hitF = 1;
        work->unk14 = 1;
    }
    return 1;
}

/* retail: defined old-style, so every caller passes (HuVecF pos, 0.3, HuVecF vel, OMOBJ *owner) unchecked */
#pragma push
#pragma auto_inline off
OMOBJ *fn_1_23D0(pos, vel, owner)
HuVecF *pos;
HuVecF *vel;
OMOBJ *owner;
{
    OMOBJ *ownerObj = owner;
    M646PLAYERWORK *player = ownerObj->data;
    M646PLAYERWORK *p = player;
    OMOBJ *obj = lbl_1_bss_30[p->playerNo][lbl_1_bss_28[p->playerNo]];
    M646BALLWORK *work = obj->data;
    HU3D_MODELID mdlId = obj->mdlId[0];

    work->pos = *pos;
    Hu3DModelPosSetV(mdlId, &work->pos);
    if (vel != NULL) {
        work->vel = *vel;
        work->vel.z *= -1.0f;
    }
    work->owner = owner;
    lbl_1_bss_28[p->playerNo]++;
    if (lbl_1_bss_28[p->playerNo] >= 3) {
        lbl_1_bss_28[p->playerNo] = 0;
    }
    fn_1_1514(obj);
    work->moveF = 1;
    work->hit12 = 0;
    work->hit2 = 0;
    work->hitF = 0;
    work->unk14 = 0;
    Hu3DModelLayerSet(mdlId, 5);
    Hu3DModelAttrReset(mdlId, HU3D_ATTR_ZCMP_OFF);
    omVibrate(player->playerNo, 20, 4, 4);
    return work->owner;
}
#pragma pop

float fn_1_2594(HuVecF *a, HuVecF *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

float fn_1_25C4(HuVecF *a, HuVecF *n, HuVecF *b)
{
    HuVecF d;

    PSVECNormalize(n, n);
    PSVECSubtract(a, b, &d);
    return fn_1_2594(n, &d);
}

void fn_1_263C(HuVecF *p0, HuVecF *p1, HuVecF *n, HuVecF *q, HuVecF *out)
{
    HuVecF d;
    HuVecF dir;
    double num;
    double den;

    PSVECNormalize(n, n);
    num = fn_1_25C4(p0, n, q);
    PSVECSubtract(p1, p0, &dir);
    den = fn_1_2594(n, &dir);
    out->x = p0->x + dir.x * num / den;
    out->y = p0->y + dir.y * num / den;
    out->z = p0->z + dir.z * num / den;
}

/* Retail keeps include/math.h's sqrtf statics out of the collision code: sqrtf with its constants as literals. */
extern int __float_nan[];
extern int __float_huge[];

#pragma cplusplus on

static inline float fn_1_SqrtF(float x)
{
    volatile float y;
    if (x > 0.0f) {
        double guess = __frsqrte((double)x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        y = (float)(x * guess);
        return y;
    }
    return x;
}

#pragma cplusplus reset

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

void fn_1_27C4(HuVecF a, HuVecF b, HuVecF *out)
{
    out->x = a.x - b.x;
    out->y = a.y - b.y;
}

double fn_1_27E8(HuVecF v)
{
    return sqrt(v.x * v.x + v.y * v.y);
}

double fn_1_2968(HuVecF a, HuVecF b)
{
    HuVecF d;
    fn_1_27C4(a, b, &d);
    return fn_1_27E8(d);
}

void fn_1_2B50(OMOBJMAN *objman)
{
    OMOBJ *obj;
    M646COLLWORK *work;

    obj = omAddObjEx(objman, 70, 0, 0, -1, fn_1_2BDC);
    lbl_1_bss_60 = obj;
    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M646COLLWORK), HU_MEMNUM_OVL);
    obj->data = work;
    memset(work, 0, sizeof(M646COLLWORK));
}

void fn_1_2BD8(void) { }

void fn_1_2BDC(OMOBJ *obj)
{
    obj->objFunc = fn_1_2BEC;
}

void fn_1_2BEC(OMOBJ *obj)
{
    M646COLLWORK *work = obj->data;
    M646COLL *a;
    M646COLL *pa;
    M646COLL *b;
    M646COLL *pb;
    M646COLL *pc;
    s32 i;
    s32 j;

    for (i = 0; i < 30; i++) {
        a = work->actor[i];
        if (a != NULL) {
            pa = a;
            if ((pa->active & 1) && pa->shape == 0) {
                for (j = i + 1; j < 30; j++) {
                    b = work->actor[j];
                    if (b != NULL) {
                        pb = b;
                        if ((pb->active & 1) && pb->shape == 0) {
                            !(pa->group & pb->group); /* retail: the actor-vs-actor call (fn_1_2EE0) is gone, its test remains */
                        }
                    }
                }
                if (!(pa->active & 2)) {
                    for (j = 0; j < 130; j++) {
                        b = work->mesh[j];
                        if (b != NULL) {
                            pb = b;
                            if ((pb->active & 1) && (pa->active & 1) && (pa->group & pb->group)) {
                                switch (pb->shape) {
                                    case 10:
                                        fn_1_3350(a, (M646COLLOBJ *)b);
                                        break;
                                    case 11:
                                        fn_1_3894(a, (M646COLLCYL *)b);
                                        break;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    for (i = 0; i < 30; i++) {
        a = work->actor[i];
        if (a != NULL) {
            pa = a;
            if (pa->shape == 0) {
                pc = a;
                if (fn_1_FpClassifyF(pc->pos->x) == 1 || fn_1_FpClassifyF(pc->pos->z) == 1) {
                    *pc->pos = pc->prevPos;
                }
            }
            if (pa->func != NULL) {
                pa->func(pa->obj);
            }
        }
    }
}

s32 fn_1_2EE0(M646COLL *a, M646COLL *b)
{
    HuVecF *pa = a->pos;
    HuVecF *pb = b->pos;
    float dx = pa->x - pb->x;
    float dz = pa->z - pb->z;
    float dist = fn_1_SqrtF(dx * dx + dz * dz);
    float sum = a->radius + b->radius;
    float k;
    HuVecF mid;

    if (sum > dist) {
        if (0.0 == dist) {
            dx = 0.0f;
            dz = -1.0f;
        }
        else {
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
        if (!(a->type == 0 && b->type == 1 && (a->active & 0x10)) && !(b->type == 0 && a->type == 1 && (b->active & 0x10))) {
            k = 0.1f;
            if ((b->active & 4) && !(a->active & 8)) {
                k = 0.5f;
            }
            a->vel->x = a->vel->x + a->push * (k * (dx * dist));
            a->vel->z += a->push * (k * (dz * dist));
            k = 0.1f;
            if ((a->active & 4) && !(b->active & 8)) {
                k = 0.5f;
            }
            b->vel->x = b->vel->x - b->push * (k * (dx * dist));
            b->vel->z -= b->push * (k * (dz * dist));
        }
        if (a->hook != NULL) {
            a->hook(a, b);
        }
        if (b->hook != NULL) {
            b->hook(b, a);
        }
        return 1;
    }
    return 0;
}

s32 fn_1_3350(M646COLL *a, M646COLLOBJ *b)
{
    HuVecF *pos;
    HuVecF *prev;
    M646COLLSEG *seg;
    float d;
    float dPos;
    float dPrev;
    float radius;
    float e0x;
    float e0z;
    float e1x;
    float e1z;
    float scale;
    float mag;
    HuVecF t;
    s32 hit;
    s32 i;

    hit = 0;
    seg = b->seg;
    prev = &a->prevPos;
    pos = a->pos;
    radius = a->radius;
    for (i = 0; i < b->segNum; i++, seg++) {
        dPrev = seg->dist + (seg->normal.x * prev->x + seg->normal.z * prev->z);
        if (dPrev < 0.0f) {
            continue;
        }
        e0x = pos->x - seg->normal.x * radius;
        e0z = pos->z - seg->normal.z * radius;
        d = seg->dist + (seg->normal.x * e0x + seg->normal.z * e0z);
        dPos = seg->dist + (seg->normal.x * pos->x + seg->normal.z * pos->z);
        if (d >= 0.0f && dPos >= 0.0f) {
            continue;
        }
        dPos = -dPos;
        d = dPrev + dPos;
        if (0.0 == d) {
            continue;
        }
        t.x = pos->x + dPos * (prev->x - pos->x) / d;
        t.z = pos->z + dPos * (prev->z - pos->z) / d;
        e0x = t.x - seg->p0.x;
        e0z = t.z - seg->p0.z;
        e1x = t.x - seg->p1.x;
        e1z = t.z - seg->p1.z;
        if (e0x * e1x + e0z * e1z > 0.0f) {
            continue;
        }
        t.x = pos->x + 100.0 * (3.0 * seg->normal.x);
        t.z = pos->z + 100.0 * (3.0 * seg->normal.z);
        dPrev = seg->dist + (seg->normal.x * t.x + seg->normal.z * t.z);
        d = dPrev + dPos;
        if (0.0 == d) {
            continue;
        }
        pos->x = pos->x + (dPos * (t.x - pos->x) / d + seg->normal.x * radius);
        pos->z = pos->z + (dPos * (t.z - pos->z) / d + seg->normal.z * radius);
        hit = 1;
        if (a->hook != NULL) {
            a->hook(a, (M646COLL *)b);
        }
        if (b->hook != NULL) {
            b->hitSeg = seg;
            if (b->hook((M646COLL *)b, a)) {
                continue;
            }
        }
        mag = VECMag(a->vel);
        if (0.0 == mag) {
            continue;
        }
        if (mag > 100.00000521540642) {
            mag = 100.00001f;
        }
        VECReflect(a->vel, &seg->normal, &t);
        if (fn_1_FpClassifyF(t.x) == 1 || fn_1_FpClassifyF(t.z) == 1) {
            continue;
        }
        scale = 0.8 * mag;
        a->vel->x = t.x * scale;
        a->vel->z = t.z * scale;
    }
    return hit;
}

s32 fn_1_3894(M646COLL *a, M646COLLCYL *b)
{
    float scale;
    s32 hit = 0;
    double dist = 0.0;
    M646COLLSEG *seg = b->seg;
    HuVecF *prev = &a->prevPos;
    HuVecF *pos = a->pos;
    float radius = a->radius;
    float dPrev;
    float ex;
    float ey;
    float ez;
    float dz;
    float range;
    float mag;
    HuVecF t;
    HuVecF center;

    if (!(b->active & 1)) {
        return 0;
    }
    dPrev = seg->dist + (seg->normal.x * prev->x + seg->normal.y * prev->y + seg->normal.z * prev->z);
    if (dPrev < 0.0f) {
        return 0;
    }
    ex = pos->x - seg->normal.x * radius;
    ey = pos->y - seg->normal.y * radius;
    ez = pos->z - seg->normal.z * radius;
    center.x = b->xf.pos.x;
    center.y = b->xf.pos.y;
    center.z = b->xf.pos.z;
    dz = ez - center.z;
    if (dz < 0.0f) {
        return 0;
    }
    range = lbl_1_data_108[b->rangeNo];
    dist = fn_1_2968(*pos, center);
    if (dist > range) {
        return 0;
    }
    hit = 1;
    if (a->hook != NULL) {
        a->hook(a, (M646COLL *)b);
    }
    if (b->hook != NULL) {
        b->hitSeg = seg;
        if (b->hook((M646COLL *)b, a)) {
            return 0;
        }
    }
    mag = VECMag(a->vel);
    if (0.0 == mag) {
        return 0;
    }
    if (mag > 100.00000521540642) {
        mag = 100.00001f;
    }
    VECReflect(a->vel, &seg->normal, &t);
    if (fn_1_FpClassifyF(t.x) != 1 && fn_1_FpClassifyF(t.z) != 1) {
        scale = 0.8 * mag;
        a->vel->x = t.x * scale;
        a->vel->z = t.z * scale;
    }
    return hit;
}

#pragma push
#pragma auto_inline off
s32 fn_1_3E80(M646COLL *coll)
{
    OMOBJ *obj = lbl_1_bss_60;
    M646COLLWORK *work = obj->data;
    M646COLL **slot = work->actor;
    s32 i;

    for (i = 0; i < 30; i++, slot++) {
        if (*slot == NULL) {
            *slot = coll;
            return i;
        }
    }
    return -1;
}
#pragma pop

s32 fn_1_3EF8(M646COLL *coll)
{
    OMOBJ *obj = lbl_1_bss_60;
    M646COLLWORK *work = obj->data;
    M646COLL **slot = work->mesh;
    s32 i;

    for (i = 0; i < 130; i++, slot++) {
        if (*slot == NULL) {
            *slot = coll;
            return i + 30;
        }
    }
    return -1;
}

void fn_1_3F70(s32 idx)
{
    OMOBJ *obj = lbl_1_bss_60;
    M646COLLWORK *work = obj->data;

    if (idx >= 0) {
        if (idx < 30) {
            work->actor[idx] = NULL;
        }
        idx -= 30;
        if (idx < 130) {
            work->mesh[idx] = NULL;
        }
    }
}

M646COLL *fn_1_3FD4(s32 idx)
{
    OMOBJ *obj = lbl_1_bss_60;
    M646COLLWORK *work = obj->data;

    if (idx < 0) {
        return NULL;
    }
    if (idx < 30) {
        return work->actor[idx];
    }
    idx -= 30;
    if (idx < 130) {
        return work->mesh[idx];
    }
    return NULL;
}

void fn_1_4044(M646COLLOBJ *b, HSF_OBJECT *objs, s32 num)
{
    HSF_OBJECT *object;
    HSF_FACE *face;
    HuVecF *vtx;
    HuVecF *v0;
    HuVecF *v1;
    M646COLLEDGE *edge;
    HSF_TRANSFORM **xf;
    s32 size;
    s32 k;
    s32 n;
    Mtx *mtx;
    s32 k1;
    s32 quadNum;

    quadNum = 0;
    object = objs;
    n = num;
    while (n--) {
        if (object->type == HSF_OBJ_MESH) {
            face = object->mesh.face->data;
            size = object->mesh.face->count;
            while (size--) {
                if (face->type == HSF_FACE_QUAD) {
                    quadNum++;
                }
                face++;
            }
        }
        object++;
    }
    size = quadNum * sizeof(M646COLLEDGE);
    edge = HuMemDirectMallocNum(HEAP_HEAP, size, HU_MEMNUM_OVL);
    b->edge = edge;
    memset(edge, 0, size);
    size = quadNum * sizeof(M646COLLSEG);
    b->seg = HuMemDirectMallocNum(HEAP_HEAP, size, HU_MEMNUM_OVL);
    memset(b->seg, 0, size);
    b->segOld = HuMemDirectMallocNum(HEAP_HEAP, size, HU_MEMNUM_OVL);
    memset(b->segOld, 0, size);
    b->objNum = num;
    size = b->objNum * sizeof(HSF_TRANSFORM *);
    xf = HuMemDirectMallocNum(HEAP_HEAP, size, HU_MEMNUM_OVL);
    b->xform = xf;
    memset(xf, 0, size);
    size = b->objNum * sizeof(Mtx);
    mtx = HuMemDirectMallocNum(HEAP_HEAP, size, HU_MEMNUM_OVL);
    b->mtx = mtx;
    memset(mtx, 0, size);
    object = objs;
    n = num;
    b->segNum = 0;
    while (n--) {
        if (object->type == HSF_OBJ_MESH) {
            vtx = object->mesh.vertex->data;
            face = object->mesh.face->data;
            size = object->mesh.face->count;
            while (size--) {
                if (face->type == HSF_FACE_QUAD) {
                    for (k = 0; k < 4; k++) {
                        k1 = (k + 1) & 3;
                        v0 = &vtx[face->index[lbl_1_data_11C[k]].vertex];
                        v1 = &vtx[face->index[lbl_1_data_11C[k1]].vertex];
                        if (v0->y < 50.0 && v1->y < 50.0) {
                            edge->p0.x = v0->x;
                            edge->p0.y = v0->y;
                            edge->p0.z = v0->z;
                            edge->p1.x = v1->x;
                            edge->p1.y = v1->y;
                            edge->p1.z = v1->z;
                            edge->mtx = mtx;
                            edge++;
                            b->segNum++;
                            break;
                        }
                    }
                }
                face++;
            }
        }
        *xf = &object->mesh.base;
        xf++;
        mtx++;
        object++;
    }
}

void fn_1_4314(M646COLLOBJ *b, s16 mdlId)
{
    HSF_DATA *hsf = Hu3DData[mdlId].hsf;

    fn_1_4044(b, hsf->object, hsf->objectNum);
}

void fn_1_436C(M646COLLOBJ *b, HSF_OBJECT *obj)
{
    fn_1_4044(b, obj, 1);
}

void fn_1_43A0(M646COLLOBJ *b)
{
    Mtx tmp;
    Mtx rot;
    Mtx m;
    HSF_TRANSFORM **xf;
    Mtx *mtx;
    M646COLLEDGE *edge;
    M646COLLSEG *seg;
    double dz;
    double dx;
    double dy;
    double len;
    s32 i;

    xf = b->xform;
    mtx = b->mtx;
    edge = b->edge;
    seg = b->segOld;
    b->segOld = b->seg;
    b->seg = seg;
    for (i = 0; i < b->objNum; i++) {
        MTXRotRad(rot, 'z', MTXDegToRad((*xf)->rot.z));
        MTXRotRad(tmp, 'y', MTXDegToRad((*xf)->rot.y));
        MTXConcat(rot, tmp, m);
        MTXRotRad(rot, 'x', MTXDegToRad((*xf)->rot.x));
        MTXConcat(m, rot, tmp);
        MTXTrans(rot, (*xf)->pos.x, (*xf)->pos.y, (*xf)->pos.z);
        MTXConcat(rot, tmp, m);
        MTXScale(rot, (*xf)->scale.x, (*xf)->scale.y, (*xf)->scale.z);
        MTXConcat(m, rot, *mtx);
        xf++;
        mtx++;
    }
    for (i = 0; i < b->segNum; i++) {
        MTXMultVec(*edge->mtx, &edge->p0, &seg->p0);
        MTXMultVec(*edge->mtx, &edge->p1, &seg->p1);
        dz = seg->p1.z - seg->p0.z;
        dy = seg->p1.y - seg->p0.y;
        dx = seg->p1.x - seg->p0.x;
        len = sqrt(dz * dz + dy * dy + dx * dx);
        if (0.0 != len) {
            dz /= len;
            dy /= len;
            dx /= len;
        }
        seg->normal.x = -dz;
        seg->normal.y = dy;
        seg->normal.z = dx;
        seg->dist = -(-dz * seg->p0.x + dy * seg->p0.y + dx * seg->p0.z);
        seg++;
        edge++;
    }
}

s32 fn_1_4804(M646COLLOBJ *b, HuVecF *pos)
{
    M646COLLSEG *seg = b->seg;
    float d;
    s32 i;

    for (i = 0; i < b->segNum; i++, seg++) {
        d = seg->dist + (seg->normal.x * pos->x + seg->normal.y * pos->y + seg->normal.z * pos->z);
        if (d < 0.0f) {
            return 0;
        }
    }
    return 1;
}

s32 fn_1_48A4(M646COLLOBJ *b, HuVecF *pos)
{
    M646COLLSEG *seg = b->seg;

    if (pos->z < lbl_1_bss_84[0].z) {
        return 0;
    }
    return 1;
}

void fn_1_48DC(M646COLLCYL *b, HSF_OBJECT *objs, s16 mdlId, char *name)
{
    HSF_OBJECT *object;
    HSF_FACE *face;
    s32 size;
    s32 n;
    s32 quadNum = 0;
    Mtx *mtx;
    HuVecF pos;
    HSF_TRANSFORM xf;
    Mtx *curMtx;
    M646COLLSEG *seg;
    double dz;
    double dx;
    double dy;
    double len;
    OMOBJ *collObj;
    M646COLLWORK *work;
    M646COLL **slot;
    s32 i;

    b->mdlId = mdlId;
    memset(b->name, 0, sizeof(b->name));
    strcpy(b->name, name);
    object = objs;
    b->hsfObj = object;
    n = 1;
    while (n--) {
        if (object->type == HSF_OBJ_MESH) {
            face = object->mesh.face->data;
            size = object->mesh.face->count;
            while (size--) {
                if (face->type == HSF_FACE_QUAD) {
                    quadNum++;
                }
                face++;
            }
        }
        object++;
    }
    size = quadNum * sizeof(M646COLLSEG);
    b->seg = HuMemDirectMallocNum(HEAP_HEAP, size, HU_MEMNUM_OVL);
    memset(b->seg, 0, size);
    b->segOld = HuMemDirectMallocNum(HEAP_HEAP, size, HU_MEMNUM_OVL);
    memset(b->segOld, 0, size);
    b->objNum = 1;
    size = b->objNum * sizeof(Mtx);
    mtx = HuMemDirectMallocNum(HEAP_HEAP, size, HU_MEMNUM_OVL);
    b->mtx = mtx;
    memset(mtx, 0, size);
    Hu3DModelObjPosGet(mdlId, name, &pos);
    b->xf.pos.x = pos.x;
    b->xf.pos.y = pos.y;
    b->xf.pos.z = pos.z;
    b->xf.scale.x = b->xf.scale.y = b->xf.scale.z = 1.0f;
    xf = b->xf;
    curMtx = b->mtx;
    seg = b->segOld;
    b->segOld = b->seg;
    b->seg = seg;
    dz = seg->p1.z - seg->p0.z;
    dy = seg->p1.y - seg->p0.y;
    dx = seg->p1.x - seg->p0.x;
    len = sqrt(dz * dz + dy * dy + dx * dx);
    if (0.0 != len) {
        dz /= len;
        dy /= len;
        dx /= len;
    }
    seg->normal.x = -dz;
    seg->normal.y = dy;
    seg->normal.z = dx;
    seg->dist = -(-dz * seg->p0.x + dy * seg->p0.y + dx * seg->p0.z);
    fn_1_3EF8((M646COLL *)b);
}

#pragma push
#pragma auto_inline off
void fn_1_4DD0(M646COLLCYL *b)
{
    void *obj = b->obj;
    HuVecF pos;

    Hu3DModelObjPosGet(b->mdlId, b->name, &pos);
    b->xf.pos.x = pos.x;
    b->xf.pos.y = pos.y;
    b->xf.pos.z = pos.z;
}
#pragma pop

void fn_1_4E28(OMOBJMAN *objman)
{
    OMOBJ *obj;
    M646FIELDWORK *work;

    obj = omAddObjEx(objman, 30, 6, 2, -1, fn_1_52B4);
    lbl_1_bss_68 = obj;
    obj->stat |= OM_STAT_MODELPAUSE;
    work = obj->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M646FIELDWORK), HU_MEMNUM_OVL);
    memset(work, 0, sizeof(M646FIELDWORK));
    fn_1_8158(objman);
}

void fn_1_4ED0(void) { }

void fn_1_4ED4(OMOBJ *obj)
{
    M646FIELDWORK *work = obj->data;
    HU3D_MODELID mdlId;
    HU3D_MOTIONID motId;

    mdlId = obj->mdlId[0] = Hu3DModelCreateData(DATANUM(DATA_m646, 0x06));
    Hu3DModelLayerSet(mdlId, 1);
    mdlId = obj->mdlId[5] = Hu3DModelCreateData(DATANUM(DATA_m646, 0x09));
    Hu3DModelLayerSet(mdlId, 6);
    mdlId = obj->mdlId[1] = Hu3DModelCreateData(DATANUM(DATA_m646, 0x08));
    Hu3DModelLayerSet(mdlId, 6);
    work->shadowPos.x = 0.0f;
    work->shadowPos.y = 10000.0f;
    work->shadowPos.z = 0.0f;
    work->shadowUp.x = 0.0f;
    work->shadowUp.y = 0.0f;
    work->shadowUp.z = 1.0f;
    work->shadowTarget.x = 0.0f;
    work->shadowTarget.y = -100.0f;
    work->shadowTarget.z = 0.0f;
    Hu3DShadowCreate(30.0f, 1.0f, 13000.0f);
    Hu3DShadowPosSet(&work->shadowPos, &work->shadowUp, &work->shadowTarget);
    Hu3DShadowColSet(50, 50, 50);
    Hu3DShadowSizeSet(192);
    Hu3DShadowTPLvlSet(0.7f);
    Hu3DShadowColSet(50, 50, 50);
    Hu3DShadowSizeSet(240);
    Hu3DModelShadowMapSet(mdlId);
    mdlId = obj->mdlId[2] = Hu3DModelCreateData(DATANUM(DATA_m646, 0x02));
    motId = obj->mtnId[0] = Hu3DJointMotion(mdlId, HuDataSelHeapReadNum(lbl_1_data_140.dataNum[0], HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DMotionSet(mdlId, motId);
    Hu3DMotionSpeedSet(mdlId, 0.0f);
    Hu3DModelLayerSet(mdlId, 1);
    mdlId = obj->mdlId[3] = Hu3DModelCreateData(DATANUM(DATA_m646, 0x04));
    motId = obj->mtnId[1] = Hu3DJointMotion(mdlId, HuDataSelHeapReadNum(lbl_1_data_140.dataNum[1], HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DMotionSet(mdlId, motId);
    Hu3DMotionSpeedSet(mdlId, 0.0f);
    Hu3DModelLayerSet(mdlId, 1);
    Hu3DZClearLayerSet(1);
    Hu3DBGColorSet(178, 178, 178);
}

void fn_1_51D0(void)
{
    HU3D_MODELID mdlId = lbl_1_bss_68->mdlId[2];

    Hu3DMotionSpeedSet(mdlId, 1.0f);
}

void fn_1_521C(void)
{
    HU3D_MODELID mdlId = lbl_1_bss_68->mdlId[3];

    Hu3DMotionSpeedSet(mdlId, 1.0f);
}

void fn_1_5268(void)
{
    HU3D_MODELID mdlId = lbl_1_bss_68->mdlId[3];

    Hu3DMotionSpeedSet(mdlId, 0.0f);
}

void fn_1_52B4(OMOBJ *obj)
{
    fn_1_4ED4(obj);
    obj->objFunc = fn_1_52F0;
}

void fn_1_52F0(OMOBJ *obj)
{
    M646FIELDWORK *work = obj->data;
    HU3D_MODELID mdlId;

    switch (work->mode) {
        case 0:
            fn_1_51D0();
            work->mode++;
            break;
        case 1:
            mdlId = obj->mdlId[2];
            if (Hu3DMotionTimeGet(mdlId) == 30.0f) {
                fn_1_B4BC(0x7C7);
            }
            if (Hu3DMotionEndCheck(mdlId)) {
                work->mode++;
            }
            break;
        case 2:
            if (MgSeqModeGet() == 3) {
                fn_1_8980();
                fn_1_521C();
                work->mode++;
            }
            break;
        case 3:
            if (MgSeqModeGet() == 6) {
                fn_1_B4BC(0x7C6);
                work->mode++;
            }
            break;
    }
}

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

/* @@PART2@@ */
/* Part 2 (0x6158 on). Retail files: player (part 1's 0x543C to 0x8158), target 0x8158-0x8E78,
   score 0x8E78-0x98E0, com 0x98E0-0xB3C0, sound 0xB3C0-0xB4E8. */

void fn_1_6308(OMOBJ *obj);
void fn_1_6538(OMOBJ *obj, u32 mode);
void fn_1_6554(OMOBJ *obj);
void fn_1_6B84(OMOBJ *obj);
s32 fn_1_6C48(OMOBJ *obj);
void fn_1_728C(OMOBJ *obj);
void fn_1_7858(OMOBJ *obj);
void fn_1_81FC(s16 no, HuVecF *pos);
void fn_1_8270(OMOBJ *obj);
void fn_1_8380(OMOBJ *obj, s32 grpNo);
void fn_1_8800(OMOBJ *obj);
void fn_1_8914(void);
void fn_1_89EC(OMOBJ *obj);
void fn_1_8ACC(OMOBJ *obj);
void fn_1_8C88(OMOBJ *obj);
s32 fn_1_8DAC(M646COLLCYL *coll);
s32 fn_1_8FA4(s32 no);
s32 fn_1_8FFC(void);
s32 fn_1_9380(void);
void fn_1_93E0(OMOBJ *obj);
void fn_1_9764(OMOBJ *obj);
void fn_1_9978(OMOBJ *obj);
void fn_1_99A4(OMOBJ *obj);
void fn_1_9CD8(OMOBJ *obj);
void fn_1_9E3C(OMOBJ *obj);
void fn_1_9F80(OMOBJ *obj);
void fn_1_A028(OMOBJ *obj);
void fn_1_A124(void);
void fn_1_A158(void);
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


void fn_1_8270(OMOBJ *obj);
void fn_1_8380(OMOBJ *obj, s32 grpNo);
void fn_1_89EC(OMOBJ *obj);
void fn_1_8ACC(OMOBJ *obj);
void fn_1_8C88(OMOBJ *obj);
s32 fn_1_8DAC(M646COLLCYL *coll);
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
    M646STAGEWORK *work;

    obj = omAddObjEx(objman, 30, 6, 6, -1, fn_1_8ACC);
    lbl_1_bss_80 = obj;
    obj->stat |= OM_STAT_MODELPAUSE;
    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M646STAGEWORK), HU_MEMNUM_OVL);
    obj->data = work;
    memset(work, 0, sizeof(M646STAGEWORK));
}

void fn_1_81F8(void) { }

void fn_1_81FC(s16 no, HuVecF *pos)
{
    M646STAGEWORK *work = lbl_1_bss_80->data;
    pos->x = lbl_1_bss_84[no].x;
    pos->y = lbl_1_bss_84[no].y;
    pos->z = lbl_1_bss_84[no].z;
}

void fn_1_8270(OMOBJ *obj)
{
    M646STAGEWORK *work = obj->data;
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
    M646STAGEWORK *work = obj->data;
    M646STAGEPART *grp = NULL;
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
    M646COLLCYL *coll;
    M646COLLOBJ *grpColl;

    grp = &work->part[grpNo];
    memset(grp, 0, sizeof(M646STAGEPART));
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
                coll->obj = &grp->target[row][j];
                coll->active = 1;
                coll->group = 10;
                coll->shape = 11;
                coll->func = (void (*)(void *))fn_1_8E74;
                coll->hook = (M646COLL_HOOK)fn_1_8DAC;
                coll->rangeNo = row;
                if (type == 5) {
                    coll->type = rowData->score + j;
                }
                else {
                    coll->type = rowData->score;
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
        grpColl->group = 4;
        grpColl->type = 12;
        grpColl->unkC = 0;
        grpColl->shape = 10;
        grpColl->obj = obj;
        grpColl->func = NULL;
        grpColl->hook = NULL;
        fn_1_436C(grpColl, collObjPtr);
        fn_1_43A0(grpColl);
        fn_1_3EF8((M646COLL *)grpColl);
    }
}
#pragma dont_inline reset

void fn_1_8800(OMOBJ *obj)
{
    M646STAGEWORK *work = obj->data;
    M646STAGEPART *grp = NULL;
    M646TARGETDATA *data = NULL;
    M646TARGETROW *rowData = NULL;
    s32 i = 0;
    s32 row = 0;
    s32 j = 0;
    HuVecF pos;

    for (i = 0; i < 6; i++) {
        grp = &work->part[i];
        data = &lbl_1_data_1AB4[grp->type];
        Hu3DModelPosGet(obj->mdlId[i], &pos);
        (*grp->coll.xform)->pos.x = pos.x;
        (*grp->coll.xform)->pos.y = pos.y;
        (*grp->coll.xform)->pos.z = pos.z;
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
    M646STAGEWORK *work = obj->data;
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
    M646STAGEWORK *work = obj->data;
    M646STAGEWORK *work2 = obj->data;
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
    M646STAGEWORK *work = obj->data;
    s32 unused = 0;
    fn_1_8800(obj);
}

s32 fn_1_8DAC(M646COLLCYL *coll)
{
    M646STAGEWORK *work = lbl_1_bss_80->data;
    M646TARGET *target = coll->obj;

    if (target->hitCnt == 0) {
        target->pos.x = coll->xf.pos.x;
        target->pos.y = coll->xf.pos.y;
        target->pos.z = coll->xf.pos.z;
        Hu3DModelHookObjReset(target->parentMdlId, coll->name);
        target->parentMdlId = -1;
        Hu3DModelPosSetV(target->mdlId, &target->pos);
        switch (coll->type) {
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
    s32 *comF = &player->type;
    M646COMWORK *work = lbl_1_bss_C0->data;
    M646COM **com = &work->com[player->playerNo];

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
    M646STAGEWORK *tgtWork = lbl_1_bss_80->data;
    M646STAGEPART *grp = NULL;
    M646TARGETDATA *data = NULL;
    M646TARGETROW *rowData = NULL;
    M646COLLCYL *coll = NULL;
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
            grp = &tgtWork->part[grpNo];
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
                    if (coll->xf.pos.y > 620.0f || coll->xf.pos.y < 176.0f) {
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

#pragma push
#pragma dont_inline on
M646COMTARGET *fn_1_A8E0(M646COM *com)
{
    M646COMWORK *work = lbl_1_bss_C0->data;
    M646COMTARGET *best = NULL;
    M646PLAYERWORK *player = com->obj->data;
    M646COLLCYL *coll = NULL;
    s16 row = 0;
    s16 j = 0;
    double minDist = 10000.0;
    s16 k;
    s16 num = 0;
    s16 odd = player->comShotNum % 2;
    M646COMTARGET *list[12];
    HuVecF aim;
    HuVecF pos;
    double dist;

    if (player->comWait > 0) {
        return NULL;
    }
    aim.x = player->pos.x;
    aim.y = player->pos.y;
    aim.z = player->pos.z;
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
            pos.x = coll->xf.pos.x;
            pos.y = coll->xf.pos.y;
            pos.z = coll->xf.pos.z;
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
#pragma pop

#pragma push
#pragma dont_inline on
M646COMTARGET *fn_1_ABB0(M646COM *com)
{
    M646COMWORK *work = lbl_1_bss_C0->data;
    M646COMTARGET *best = NULL;
    M646PLAYERWORK *player = com->obj->data;
    M646COLLCYL *coll = NULL;
    s16 row = 0;
    s16 j = 0;
    double minDist = 10000.0;
    s16 k;
    s16 num = 0;
    M646COMTARGET *list[12];
    HuVecF aim;
    HuVecF pos;
    double dist;

    if (player->comWait > 0) {
        return NULL;
    }
    aim.x = player->pos.x;
    aim.y = player->pos.y;
    aim.z = player->pos.z;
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
            pos.x = coll->xf.pos.x;
            pos.y = coll->xf.pos.y;
            pos.z = coll->xf.pos.z;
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
#pragma pop

#pragma push
#pragma dont_inline on
M646COMTARGET *fn_1_AE64(M646COM *com)
{
    M646COMWORK *work = lbl_1_bss_C0->data;
    M646COMTARGET *best = NULL;
    M646PLAYERWORK *player = com->obj->data;
    HuVecF zero = { 0.0f, 0.0f, 0.0f };
    s16 row = 0;
    s16 j = 0;
    M646COLLCYL *coll = NULL;
    double minDist = 10000.0;
    M646COMTARGET *comTarget;
    HuVecF pos;
    double dist;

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
                pos.x = coll->xf.pos.x;
                pos.y = coll->xf.pos.y;
                pos.z = coll->xf.pos.z;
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
#pragma pop

#pragma push
#pragma dont_inline on
M646COMTARGET *fn_1_B07C(M646COM *com)
{
    M646COMWORK *work = lbl_1_bss_C0->data;
    M646COMTARGET *best = NULL;
    M646PLAYERWORK *player = com->obj->data;
    M646COLLCYL *coll = NULL;
    s16 row = 0;
    s16 j = 0;
    double minDist = 10000.0;
    s16 k;
    s16 num = 0;
    M646COMTARGET *list[12];
    HuVecF aim;
    HuVecF pos;
    double dist;

    aim.x = player->pos.x;
    aim.y = player->pos.y;
    aim.z = player->pos.z;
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
            pos.x = coll->xf.pos.x;
            pos.y = coll->xf.pos.y;
            pos.z = coll->xf.pos.z;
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
#pragma pop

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
    s32 camBit;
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
