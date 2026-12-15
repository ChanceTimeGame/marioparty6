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

/* retail: defined old-style, so every caller passes (HuVecF pos, 0.3, HuVecF vel, OMOBJ *owner) unchecked */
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

void fn_1_4DD0(M646COLLCYL *b)
{
    void *obj = b->obj;
    HuVecF pos;

    Hu3DModelObjPosGet(b->mdlId, b->name, &pos);
    b->xf.pos.x = pos.x;
    b->xf.pos.y = pos.y;
    b->xf.pos.z = pos.z;
}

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

#pragma push
#pragma dont_inline on
/* retail: fn_1_23D0 lives in another file, so it is called, not inlined */
void fn_1_589C(s16 playerNo)
{
    OMOBJ *obj = lbl_1_bss_70[playerNo];
    M646PLAYERWORK *work = obj->data;

    fn_1_5A64(obj, 4);
    fn_1_23D0(work->shotPos, 0.3, work->shotVel, obj);
    fn_1_B3C0(&work->shotPos, 0x7C1);
}
#pragma pop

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

    if (work->unkB8 && work->unkBC) {
        fn_1_680C(obj);
    }
    fn_1_5BD4(obj);
    fn_1_5C98(obj);
    fn_1_6158(obj);
}

/* @@PART2@@ */
/* @@END@@ */
