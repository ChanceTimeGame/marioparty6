/* The course and its objects (0x101C0-0x120E0) */
/* Retail keeps include/math.h out of this file: its .rodata has no sqrtf statics. */
#define _MATH_H
#define M_PI 3.141592653589793
double sin(double x);
double cos(double x);
#include "REL/mikeactdll.h"
#include "string.h"

#include "datadir_enum.h"
#include "messdir_enum.h"

HU3D_MODELID lbl_1_bss_33BE; /* ground */
HU3D_MODELID lbl_1_bss_33BC; /* broken star block */
s16 lbl_1_bss_33BA; /* collision maps */
HU3D_MODELID lbl_1_bss_31BA[256];
s16 lbl_1_bss_31B8; /* objects in use */
MIKE_BLOCK lbl_1_bss_1B8[MIKE_BLOCK_MAX];
s16 lbl_1_bss_1B4; /* the goal's object */
HU3D_MOTIONID lbl_1_bss_1AE[3];
s16 lbl_1_bss_1AC;
s16 lbl_1_bss_1AA;
s16 lbl_1_bss_1A8;

const int lbl_1_rodata_368[MIKE_MAP_MAX] = { DATANUM(DATA_mikeact, 21), DATANUM(DATA_mikeact, 45), DATANUM(DATA_mikeact, 76) };
const int lbl_1_rodata_374[MIKE_MAP_MAX] = { DATANUM(DATA_mikeact, 22), DATANUM(DATA_mikeact, 46), DATANUM(DATA_mikeact, 77) };
const int lbl_1_rodata_380[MIKE_MAP_MAX] = { DATANUM(DATA_mikeact, 23), DATANUM(DATA_mikeact, 47), DATANUM(DATA_mikeact, 78) };
const int lbl_1_rodata_38C[MIKE_MAP_MAX] = { 0, 2, 2 };

MIKE_MAP_FUNC lbl_1_data_958[MIKE_MAP_MAX] = { fn_1_12804, fn_1_1698C, fn_1_1CDEC };
MIKE_MAP_FUNC lbl_1_data_964[MIKE_MAP_MAX] = { fn_1_12E48, fn_1_17B5C, fn_1_1D594 };

/* The pieces of the ground, by x */
char *lbl_1_data_B28[55] = {
    "blk01_A", "blk01_B", "blk01_C", "blk01_D", "blk01_E",
    "blk02_A", "blk02_B", "blk02_C", "blk02_D", "blk02_E",
    "blk03_A", "blk03_B", "blk03_C", "blk03_D", "blk03_E",
    "blk04_A", "blk04_B", "blk04_C", "blk04_D", "blk04_E",
    "blk05_A", "blk05_B", "blk05_C", "blk05_D", "blk05_E",
    "blk06_A", "blk06_B", "blk06_C", "blk06_D", "blk06_E",
    "blk07_A", "blk07_B", "blk07_C", "blk07_D", "blk07_E",
    "blk08_A", "blk08_B", "blk08_C", "blk08_D", "blk08_E",
    "blk09_A", "blk09_B", "blk09_C", "blk09_D", "blk09_E",
    "blk10_A", "blk10_B", "blk10_C", "blk10_D", "blk10_E",
    "blk11_A", "blk11_B", "blk11_C", "blk11_D", "blk11_E",
};

void fn_1_101C0(s16 mapNo)
{
    HU3D_MODELID mdlId;
    int i;

    HuAudAUXSet(lbl_1_rodata_38C[mapNo], -1);
    lbl_1_bss_1AC = 55;
    lbl_1_bss_33BA = 0;
    memset(&lbl_1_bss_1B8, 0, sizeof(lbl_1_bss_1B8));
    lbl_1_bss_33BE = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_rodata_368[mapNo], HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelLayerSet(lbl_1_bss_33BE, 3);
    Hu3DModelShadowMapSet(lbl_1_bss_33BE);
    mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_rodata_374[mapNo], HU_MEMNUM_OVL, HEAP_MODEL));
    fn_1_107EC(mdlId);
    mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_rodata_380[mapNo], HU_MEMNUM_OVL, HEAP_MODEL));
    switch (mapNo) {
        case 0:
            break;
        case 1:
            mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mikeact, 48), HU_MEMNUM_OVL, HEAP_MODEL));
            mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mikeact, 49), HU_MEMNUM_OVL, HEAP_MODEL));
            Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
            Hu3DModelShadowMapObjReset(lbl_1_bss_33BE, "side03_C");
            Hu3DModelShadowMapObjReset(lbl_1_bss_33BE, "side03_D");
            Hu3DModelShadowMapObjReset(lbl_1_bss_33BE, "wall09_B");
            break;
        case 2:
            Hu3DModelLayerSet(mdlId, 1);
            Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
            mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mikeact, 79), HU_MEMNUM_OVL, HEAP_MODEL));
            Hu3DModelLayerSet(mdlId, 0);
            Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
            mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mikeact, 80), HU_MEMNUM_OVL, HEAP_MODEL));
            Hu3DModelLayerSet(mdlId, 2);
            Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
            Hu3DModelShadowMapObjReset(lbl_1_bss_33BE, "gate");
            Hu3DModelShadowMapObjReset(lbl_1_bss_33BE, "tile_wall1");
            Hu3DModelShadowMapObjReset(lbl_1_bss_33BE, "tile_wall2");
            Hu3DModelShadowMapObjReset(lbl_1_bss_33BE, "tile_wall3");
            Hu3DModelShadowMapObjReset(lbl_1_bss_33BE, "tile_wall4");
            Hu3DModelShadowMapObjReset(lbl_1_bss_33BE, "tile_wall5");
            Hu3DModelShadowMapObjReset(lbl_1_bss_33BE, "tile_wall6");
            break;
    }
    mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mikeact, 1), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelPosSet(mdlId, -800.0f, 0.0f, 0.0f);
    fn_1_107EC(mdlId);
    fn_1_105FC();
    lbl_1_data_958[mapNo]();
    MgActorColMapInit(lbl_1_bss_31BA, lbl_1_bss_33BA, 128);
    for (i = 0; i < lbl_1_bss_33BA; i++) {
        MgActorColMapMaskSet(i, 7);
    }
    MgActorColMapMaskSet(1, 1);
    lbl_1_data_964[mapNo]();
    lbl_1_bss_1AA = 2;
    lbl_1_bss_1A8 = -2;
    fn_1_11B44();
}

/* The goal */
void fn_1_105FC(void)
{
    HuVecF pos = { 49000.0f, 50.0f, -500.0f };
    HU3D_MODELID mdlId;

    mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mikeact, 8), HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_1AE[0] = Hu3DJointMotion(mdlId, HuDataSelHeapReadNum(DATANUM(DATA_mikeact, 9), HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_1AE[1] = Hu3DJointMotion(mdlId, HuDataSelHeapReadNum(DATANUM(DATA_mikeact, 10), HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_1AE[2] = Hu3DJointMotion(mdlId, HuDataSelHeapReadNum(DATANUM(DATA_mikeact, 11), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelShadowSet(mdlId);
    pos.y += (lbl_1_bss_34 == 2) ? 300.0f : 0.0f;
    lbl_1_bss_1B4 = fn_1_10CFC(mdlId, &pos);
    Hu3DMotionSet(mdlId, lbl_1_bss_1AE[1]);
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
}

void fn_1_10770(s16 motNo)
{
    Hu3DMotionShiftSet(lbl_1_bss_1B8[lbl_1_bss_1B4].mdlId, lbl_1_bss_1AE[motNo], 0.0f, 10.0f, HU3D_MOTATTR_LOOP);
}

/* Adds a collision map */
s16 fn_1_107EC(HU3D_MODELID mdlId)
{
    lbl_1_bss_31BA[lbl_1_bss_33BA++] = mdlId;
    Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
    return lbl_1_bss_33BA - 1;
}

s16 fn_1_10868(void)
{
    s16 i;
    for (i = 0; i < MIKE_BLOCK_MAX; i++) {
        if (!(lbl_1_bss_1B8[i].flag & 1)) {
            memset(&lbl_1_bss_1B8[i], 0, sizeof(MIKE_BLOCK));
            lbl_1_bss_1B8[i].flag = 1;
            lbl_1_bss_31B8++;
            return i;
        }
    }
    return -1;
}

s16 fn_1_1092C(MGACTOR *actorP, HuVecF *pos)
{
    s16 blockNo = fn_1_10868();
    if (blockNo == -1) {
        return -1;
    }
    lbl_1_bss_1B8[blockNo].actor = actorP;
    lbl_1_bss_1B8[blockNo].type = MIKE_BLOCK_ACTOR;
    lbl_1_bss_1B8[blockNo].pos = *pos;
    lbl_1_bss_1B8[blockNo].mdlId = actorP->mdlId;
    Hu3DModelPosSetV(actorP->mdlId, pos);
    MgActorPosSet(actorP, pos);
    MgPlayerColDisable(actorP);
    Hu3DModelAttrSet(lbl_1_bss_1B8[blockNo].mdlId, HU3D_ATTR_DISPOFF);
    return blockNo;
}

s16 fn_1_10AE0(HU3D_MODELID mdlId, HU3D_MODELID mapMdlId, HuVecF *pos)
{
    s16 blockNo = fn_1_10868();
    if (blockNo == -1) {
        return -1;
    }
    lbl_1_bss_1B8[blockNo].type = MIKE_BLOCK_MAP;
    lbl_1_bss_1B8[blockNo].pos = *pos;
    lbl_1_bss_1B8[blockNo].mdlId = mdlId;
    lbl_1_bss_1B8[blockNo].mapMdlId = mapMdlId;
    lbl_1_bss_1B8[blockNo].mapNo = fn_1_107EC(mapMdlId);
    Hu3DModelPosSetV(mdlId, pos);
    Hu3DModelPosSetV(mapMdlId, pos);
    Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
    lbl_1_bss_1B8[blockNo].mask = 7;
    return blockNo;
}

s16 fn_1_10CFC(HU3D_MODELID mdlId, HuVecF *pos)
{
    s16 blockNo = fn_1_10868();
    if (blockNo == -1) {
        return -1;
    }
    lbl_1_bss_1B8[blockNo].type = MIKE_BLOCK_MODEL;
    lbl_1_bss_1B8[blockNo].pos = *pos;
    lbl_1_bss_1B8[blockNo].mdlId = mdlId;
    Hu3DModelPosSetV(mdlId, pos);
    Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
    return blockNo;
}

void fn_1_10E64(s16 blockNo)
{
    MIKE_BLOCK *blockP = &lbl_1_bss_1B8[blockNo];
    if (blockP->flag & 1) {
        switch (blockP->type) {
            case MIKE_BLOCK_ACTOR:
                MgActorKill(blockP->actor);
                Hu3DModelKill(blockP->mdlId);
                break;
            case MIKE_BLOCK_MAP:
                Hu3DModelKill(blockP->mdlId);
                MgActorColMapMaskSet(blockP->mapNo, 0);
                break;
            case MIKE_BLOCK_MODEL:
                Hu3DModelKill(blockP->mdlId);
                break;
        }
        lbl_1_bss_31B8--;
        memset(blockP, 0, sizeof(MIKE_BLOCK));
    }
}

void fn_1_10F38(s16 blockNo, HuVecF *pos)
{
    *pos = lbl_1_bss_1B8[blockNo].pos;
}

void fn_1_10F68(s16 blockNo, HuVecF *pos)
{
    lbl_1_bss_1B8[blockNo].pos = *pos;
}

void fn_1_10F98(s16 blockNo, u32 mask)
{
    lbl_1_bss_1B8[blockNo].mask = mask;
}

/* The object is hit: the camera no longer shows or hides it */
void fn_1_10FB4(s16 blockNo)
{
    MIKE_BLOCK *blockP = &lbl_1_bss_1B8[blockNo];
    lbl_1_bss_1B8[blockNo].flag |= 2;
    switch (blockP->type) {
        case MIKE_BLOCK_ACTOR:
            MgPlayerColDisable(lbl_1_bss_1B8[blockNo].actor);
            break;
        case MIKE_BLOCK_MAP:
            MgActorColMapMaskSet(blockP->mapNo, 0);
            break;
        case MIKE_BLOCK_MODEL:
            break;
    }
}

/* The object of an actor */
s16 fn_1_1106C(u32 actorNo)
{
    s16 i;
    for (i = 0; i < MIKE_BLOCK_MAX; i++) {
        if (lbl_1_bss_1B8[i].flag && lbl_1_bss_1B8[i].type == MIKE_BLOCK_ACTOR && actorNo == lbl_1_bss_1B8[i].actor->no) {
            return i;
        }
    }
    return -1;
}

/* The object of a collision map */
s16 fn_1_1110C(s16 mapNo)
{
    s16 i;
    for (i = 0; i < MIKE_BLOCK_MAX; i++) {
        if (lbl_1_bss_1B8[i].flag && lbl_1_bss_1B8[i].type == MIKE_BLOCK_MAP && mapNo == lbl_1_bss_1B8[i].mapNo) {
            return i;
        }
    }
    return -1;
}

/* The breakable blocks */
void fn_1_111A8(HuVecF *posTbl, s32 num)
{
    HU3D_MODELID mdlId;
    HU3D_MODELID mapMdlId;
    HU3D_MODELID baseMdlId;
    HU3D_MODELID baseMapMdlId;
    int i;

    mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mikeact, 5), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
    lbl_1_bss_33BC = mdlId;
    for (i = 0; i < num; i++) {
        if (i == 0) {
            baseMdlId = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mikeact, 4), HU_MEMNUM_OVL, HEAP_MODEL));
            baseMapMdlId = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mikeact, 6), HU_MEMNUM_OVL, HEAP_MODEL));
            mdlId = baseMdlId;
            mapMdlId = baseMapMdlId;
        } else {
            mdlId = Hu3DModelLink(baseMdlId);
            mapMdlId = Hu3DModelLink(baseMapMdlId);
        }
        Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
        Hu3DModelLayerSet(mdlId, 4);
        Hu3DModelShadowMapSet(mdlId);
        fn_1_10AE0(mdlId, mapMdlId, &posTbl[i]);
    }
}

void fn_1_114A8(s16 mapNo)
{
    HU3D_MODELID mdlId;
    MIKE_BLOCK *blockP;
    s16 blockNo = fn_1_1110C(mapNo);
    if (blockNo != -1) {
        blockP = &lbl_1_bss_1B8[blockNo];
        mdlId = Hu3DModelLinkDieCreate(lbl_1_bss_33BC);
        Hu3DModelAttrSet(mdlId, HU3D_ATTR_DIE);
        Hu3DModelAttrReset(mdlId, HU3D_MOTATTR_PAUSE);
        Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelLayerSet(mdlId, 6);
        Hu3DModelPosSetV(mdlId, &blockP->pos);
        Hu3DModelShadowMapSet(mdlId);
        fn_1_10E64(blockNo);
    }
}

/* The items that make the player invincible */
void fn_1_11690(HuVecF *posTbl, s32 num)
{
    HU3D_MODELID mdlId;
    HU3D_MODELID baseMdlId;
    OMOBJ *obj;
    int i;

    for (i = 0; i < num; i++) {
        if (i == 0) {
            baseMdlId = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mikeact, 2), HU_MEMNUM_OVL, HEAP_MODEL));
            mdlId = baseMdlId;
        } else {
            mdlId = Hu3DModelLink(baseMdlId);
        }
        Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
        Hu3DModelLayerSet(mdlId, 6);
        Hu3DMotionStartEndSet(mdlId, 0.0f, 60.0f);
        obj = omAddObjEx(lbl_1_bss_6C, 0x2F00, 0, 0, OM_GRP_NONE, fn_1_118CC);
        obj->work[0] = fn_1_10CFC(mdlId, &posTbl[i]);
        obj->work[1] = 0;
    }
}

void fn_1_118CC(OMOBJ *obj)
{
    HuVecF pos;

    switch (obj->work[1]) {
        case 0:
            if (lbl_1_bss_B8) {
                MgActorPosGet(lbl_1_bss_B8->mgPlayer->actor, &pos);
                PSVECSubtract(&lbl_1_bss_1B8[obj->work[0]].pos, &pos, &pos);
                pos.y = 0.0f;
                if (PSVECMag(&pos) < 100.0f) {
                    obj->work[1] = 1;
                    fn_1_4D6C(lbl_1_bss_B8, 1);
                    fn_1_5BC8(lbl_1_bss_B8, 1);
                    Hu3DModelAttrReset(lbl_1_bss_1B8[obj->work[0]].mdlId, HU3D_MOTATTR_LOOP);
                    Hu3DMotionStartEndSet(lbl_1_bss_1B8[obj->work[0]].mdlId, 0.0f, 120.0f);
                    MgActorPosGet(lbl_1_bss_B8->mgPlayer->actor, &pos);
                    fn_1_317C(106);
                    fn_1_30A0(&pos, 1356);
                }
            }
            break;
        case 1:
            if (Hu3DMotionEndCheck(lbl_1_bss_1B8[obj->work[0]].mdlId)) {
                fn_1_10E64(obj->work[0]);
                omDelObjEx(HuPrcCurrentGet(), obj);
            }
            break;
        case 2:
            break;
    }
}

/* Shows only the ground and the objects near the camera */
void fn_1_11B44(void)
{
    HSF_OBJECT *objP;
    int i;
    int start;
    int end;
    HuVecF pos;

    for (i = 0; i < lbl_1_bss_1AC; i++) {
        objP = Hu3DModelObjPtrGet(lbl_1_bss_33BE, lbl_1_data_B28[i]);
        objP->mesh.base.scale.x = objP->mesh.base.scale.y = objP->mesh.base.scale.z = 0.0f;
    }
    end = (s32)((1000.0f + Center.x) / 1000.0f) + lbl_1_bss_1AA;
    start = (s32)((1000.0f + Center.x) / 1000.0f) + lbl_1_bss_1A8;
    if (end >= lbl_1_bss_1AC) {
        end = lbl_1_bss_1AC - 1;
    }
    if (start <= 0) {
        start = 0;
    }
    for (i = start; i <= end; i++) {
        objP = Hu3DModelObjPtrGet(lbl_1_bss_33BE, lbl_1_data_B28[i]);
        objP->mesh.base.scale.x = objP->mesh.base.scale.y = objP->mesh.base.scale.z = 1.0f;
    }
    for (i = 0; i < MIKE_BLOCK_MAX; i++) {
        if ((lbl_1_bss_1B8[i].flag & 1) && !(lbl_1_bss_1B8[i].flag & 2)) {
            switch (lbl_1_bss_1B8[i].type) {
                case MIKE_BLOCK_ACTOR:
                    MgActorPosGet(lbl_1_bss_1B8[i].actor, &pos);
                    if (pos.x >= 1000.0f * start - 1000.0f && pos.x < 1000.0f * end) {
                        MgPlayerColEnable(lbl_1_bss_1B8[i].actor, &pos);
                        Hu3DModelAttrReset(lbl_1_bss_1B8[i].mdlId, HU3D_ATTR_DISPOFF);
                    } else {
                        MgPlayerColDisable(lbl_1_bss_1B8[i].actor);
                        Hu3DModelAttrSet(lbl_1_bss_1B8[i].mdlId, HU3D_ATTR_DISPOFF);
                    }
                    break;
                case MIKE_BLOCK_MAP:
                    pos = lbl_1_bss_1B8[i].pos;
                    if (pos.x >= 1000.0f * start - 1000.0f && pos.x < 1000.0f * end) {
                        Hu3DModelAttrReset(lbl_1_bss_1B8[i].mdlId, HU3D_ATTR_DISPOFF);
                        MgActorColMapMaskSet(lbl_1_bss_1B8[i].mapNo, lbl_1_bss_1B8[i].mask);
                    } else {
                        Hu3DModelAttrSet(lbl_1_bss_1B8[i].mdlId, HU3D_ATTR_DISPOFF);
                        MgActorColMapMaskSet(lbl_1_bss_1B8[i].mapNo, 0);
                    }
                    break;
                case MIKE_BLOCK_MODEL:
                    pos = lbl_1_bss_1B8[i].pos;
                    if (pos.x >= 1000.0f * start - 1000.0f && pos.x < 1000.0f * end) {
                        Hu3DModelAttrReset(lbl_1_bss_1B8[i].mdlId, HU3D_ATTR_DISPOFF);
                    } else {
                        Hu3DModelAttrSet(lbl_1_bss_1B8[i].mdlId, HU3D_ATTR_DISPOFF);
                    }
                    break;
            }
        }
    }
}
