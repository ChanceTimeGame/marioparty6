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
char *lbl_1_data_1EC[4] = { "gun1p_null", "gun2p_null", "gun3p_null", "gun4p_null" };
s32 lbl_1_data_1FC[4] = { DATANUM(DATA_m646, 0x0E), DATANUM(DATA_m646, 0x0F), DATANUM(DATA_m646, 0x10), DATANUM(DATA_m646, 0x11) };
s32 lbl_1_data_20C[4] = { DATANUM(DATA_m646, 0x16), DATANUM(DATA_m646, 0x17), DATANUM(DATA_m646, 0x18), DATANUM(DATA_m646, 0x19) };
u8 lbl_1_data_21C[14] = { 0, 0, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0 };
u8 lbl_1_data_22A[14] = { 0 };
s32 lbl_1_data_238[7] = { 1, 0, 0, 0, 0, 1, 1 };
s32 lbl_1_data_254[7] = { DATANUM(DATA_mariomot, 0x00), DATANUM(DATA_mariomot, 0x06), DATANUM(DATA_mariomot, 0x07), DATANUM(DATA_mario, 0x25), DATANUM(DATA_mario, 0x26), DATANUM(DATA_mario, 0x27), DATANUM(DATA_mariomot, 0x01) };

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
    if (MgSeqTimerValueGet() == 0) {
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
    M646PLAYERSUB *sub;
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
                    sub = player->unkC0;
                    if (sub) {
                        sub->unkAC = 0;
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

OMOBJ *fn_1_23D0(HuVecF *pos, HuVecF *vel, OMOBJ *owner)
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

/* @@PART2@@ */
/* @@END@@ */
