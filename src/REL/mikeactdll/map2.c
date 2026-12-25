/* Map 2 (0x15B9C-) */
/* Retail keeps include/math.h out of this file: its .rodata has no sqrtf statics. */
#define _MATH_H
#define M_PI 3.141592653589793
double sin(double x);
double cos(double x);
#include "REL/mikeactdll.h"
#include "string.h"

#include "datadir_enum.h"
#include "messdir_enum.h"

/* A gate of map 2 (size 0x20) */
typedef struct MikeGate_s {
    s16 mode; /* 0x00: 1 once a player went through */
    s16 time; /* 0x02 */
    s32 unk4; /* 0x04 */
    HuVecF pos; /* 0x08 */
    MIKE_BLOCK *blockP; /* 0x14 */
    HU3D_MODELID mdlId; /* 0x18 */
    HU3D_MODELID mapMdlId; /* 0x1A */
    HU3D_MODELID exitMdlId; /* 0x1C */
} MIKE_GATE;

/* An enemy of map 2 (size 0x20) */
typedef struct MikeRunner_s {
    MGACTOR *actor; /* 0x00 */
    s16 unk4; /* 0x04 */
    HuVecF pos; /* 0x08 */
    s32 unk14; /* 0x14 */
    MIKE_BLOCK *blockP; /* 0x18 */
    HU3D_MODELID mdlId; /* 0x1C */
} MIKE_RUNNER;

/* defined with the rest of the file (0x1698C and later) */
extern s32 lbl_1_bss_3400;
extern HU3D_MODELID lbl_1_bss_35E4[3];
extern HU3D_MODELID lbl_1_bss_35EA;
extern MIKE_GATE lbl_1_bss_363C[2][3];
extern MIKE_RUNNER lbl_1_bss_36FC[3];
extern HuVecF lbl_1_data_1254[];
extern s32 lbl_1_data_1838[2];
extern s32 lbl_1_data_1988; /* 1 while the steps of map 2 are on, -1 at first */

void fn_1_16718(s32 no, float posX);
void fn_1_16910(HuVecF *pos);

BOOL fn_1_15B9C(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b)
{
    return FALSE;
}

/* The players' correction hook of map 2 */
int fn_1_15BA4(MGACTOR *actorP, int param)
{
    HuVecF pos;
    HuVecF hitPos;
    HuVecF newPos;
    HuVecF hitPos2;
    OMOBJ *obj2;
    OMOBJ *obj;
    s16 blockNo;
    int i;
    float x;
    MIKE_PLAYER *playerP;

    if (actorP->param < 10 && lbl_1_bss_C4[actorP->param]->no == 0) {
        playerP = lbl_1_bss_C4[actorP->param];
        MgActorPosGet(actorP, &pos);
        if (actorP->colGroundAttr & 4) {
            if (lbl_1_data_1988 != 1) {
                CharModelStepSet(lbl_1_bss_C4[0]->charNo, 5);
                lbl_1_data_1988 = 1;
            }
        } else if (lbl_1_data_1988 != 0) {
            CharModelStepSet(lbl_1_bss_C4[0]->charNo, 0);
            lbl_1_data_1988 = 0;
        }
        if (actorP->colGroundAttr & 0x40) {
            for (i = 0; i < 2; i++) {
                x = lbl_1_bss_363C[i][0].pos.x;
                if (x - 200.0f < pos.x && pos.x < 200.0f + x && lbl_1_bss_363C[i][0].mode == 0) {
                    lbl_1_bss_363C[i][0].mode = 1;
                }
            }
        }
        if ((actorP->colGroundAttr & 0x210) && fn_1_45D8(playerP, MIKE_PLAYER_INV)) {
            blockNo = fn_1_1110C(actorP->colMesh);
            if (blockNo != -1) {
                if (lbl_1_bss_1B8[blockNo].hit == 3) {
                    fn_1_10F98(blockNo, 0);
                    Hu3DModelAttrReset(lbl_1_bss_1B8[blockNo].mdlId, HU3D_MOTATTR_PAUSE);
                    Hu3DModelPosGet(lbl_1_bss_1B8[blockNo].mdlId, &pos);
                    MgActorPosGet(actorP, &hitPos);
                    hitPos.x += (pos.x - hitPos.x > 0.0f) ? 50 : -50;
                    fn_1_16910(&hitPos);
                    HuAudFXPlay(1362);
                    obj = omAddObjEx(lbl_1_bss_6C, 0x2300, 1, 1, OM_GRP_NONE, fn_1_16804);
                    obj->work[0] = blockNo;
                    obj->work[3] = lbl_1_bss_1B8[blockNo].hit - 1;
                    obj->mdlId[0] = Hu3DModelLink(lbl_1_bss_35E4[obj->work[3]]);
                    obj->trans.x = pos.x;
                    obj->trans.y = pos.y;
                    obj->trans.z = pos.z;
                    obj->rot.y = lbl_1_bss_1B8[blockNo].param;
                    Hu3DModelAttrReset(obj->mdlId[0], HU3D_ATTR_DISPOFF);
                    Hu3DModelAttrReset(obj->mdlId[0], HU3D_MOTATTR_PAUSE);
                    Hu3DModelLayerSet(obj->mdlId[0], 7);
                    newPos.x = (lbl_1_bss_3400 / 3) * 100 - 900;
                    newPos.y = 0.0f;
                    newPos.z = (lbl_1_bss_3400 % 3) * 300 - 300;
                    Hu3DModelPosSetV(lbl_1_bss_1B8[blockNo].mdlId, &newPos);
                    Hu3DModelPosSetV(lbl_1_bss_1B8[blockNo].mapMdlId, &newPos);
                    fn_1_10F68(blockNo, &newPos);
                    lbl_1_bss_3400++;
                } else if (lbl_1_bss_1B8[blockNo].hit > 0) {
                    fn_1_10FB4(blockNo);
                    Hu3DModelAttrReset(lbl_1_bss_1B8[blockNo].mdlId, HU3D_MOTATTR_PAUSE);
                    Hu3DModelPosGet(lbl_1_bss_1B8[blockNo].mdlId, &pos);
                    MgActorPosGet(actorP, &hitPos2);
                    hitPos2.x += (pos.x - hitPos2.x > 0.0f) ? 50 : -50;
                    fn_1_16910(&hitPos2);
                    HuAudFXPlay((lbl_1_bss_1B8[blockNo].hit == 1) ? 1361 : 1350);
                    obj2 = omAddObjEx(lbl_1_bss_6C, 0x2300, 1, 1, OM_GRP_NONE, fn_1_16804);
                    obj2->work[0] = blockNo;
                    obj2->work[3] = lbl_1_bss_1B8[blockNo].hit - 1;
                    obj2->mdlId[0] = Hu3DModelLink(lbl_1_bss_35E4[obj2->work[3]]);
                    obj2->trans.x = pos.x;
                    obj2->trans.y = pos.y;
                    obj2->trans.z = pos.z;
                    obj2->rot.y = lbl_1_bss_1B8[blockNo].param;
                    if (obj2->work[3] == 1 && lbl_1_data_1254[3].x == pos.x) {
                        lbl_1_data_1838[0] = 0;
                    }
                    if (obj2->work[3] == 1 && lbl_1_data_1254[4].x == pos.x) {
                        lbl_1_data_1838[1] = 0;
                    }
                    Hu3DModelAttrReset(obj2->mdlId[0], HU3D_ATTR_DISPOFF);
                    Hu3DModelAttrReset(obj2->mdlId[0], HU3D_MOTATTR_PAUSE);
                    fn_1_10E64(blockNo);
                }
            }
        }
    }
}

BOOL fn_1_1632C(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b)
{
    return FALSE;
}

BOOL fn_1_16334(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b)
{
    HuVecF pos;
    HuVecF hitPos;
    s16 blockNo;
    OMOBJ *obj;

    if (b->paramB >= 0 && b->paramB < MIKE_PLAYER_MAX) {
        if (fn_1_45D8(lbl_1_bss_C4[b->paramB], MIKE_PLAYER_INV)) {
            blockNo = fn_1_1106C(a->paramA);
            if (blockNo != -1) {
                fn_1_10FB4(blockNo);
                Hu3DModelAttrReset(lbl_1_bss_1B8[blockNo].mdlId, HU3D_MOTATTR_PAUSE);
                Hu3DModelPosGet(lbl_1_bss_1B8[blockNo].mdlId, &pos);
                hitPos = b->point;
                hitPos.x += (pos.x - hitPos.x > 0.0f) ? 50 : -50;
                fn_1_16910(&hitPos);
                HuAudFXPlay((lbl_1_bss_1B8[blockNo].hit == 1) ? 1361 : 1350);
                obj = omAddObjEx(lbl_1_bss_6C, 0x2300, 1, 1, OM_GRP_NONE, fn_1_16804);
                obj->work[0] = blockNo;
                obj->work[3] = lbl_1_bss_1B8[blockNo].hit - 1;
                obj->mdlId[0] = Hu3DModelLink(lbl_1_bss_35E4[obj->work[3]]);
                obj->trans.x = pos.x;
                obj->trans.y = pos.y;
                obj->trans.z = pos.z;
                obj->rot.y = lbl_1_bss_1B8[blockNo].param;
                if (obj->work[3] == 1 && lbl_1_data_1254[3].x == pos.x) {
                    lbl_1_data_1838[0] = 0;
                }
                if (obj->work[3] == 1 && lbl_1_data_1254[4].x == pos.x) {
                    lbl_1_data_1838[1] = 0;
                }
                Hu3DModelAttrReset(obj->mdlId[0], HU3D_ATTR_DISPOFF);
                Hu3DModelAttrReset(obj->mdlId[0], HU3D_MOTATTR_PAUSE);
                fn_1_10E64(blockNo);
            }
        }
    }
    return FALSE;
}

BOOL fn_1_16624(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b)
{
    return FALSE;
}

BOOL fn_1_1662C(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b)
{
    s16 blockNo;

    if (b->paramB == 0) {
        blockNo = fn_1_1106C(a->paramA);
        if (lbl_1_bss_1B8[blockNo].hit) {
            return FALSE;
        }
        lbl_1_bss_1B8[blockNo].hit = 1;
        if (fn_1_45D8(lbl_1_bss_C4[b->paramB], MIKE_PLAYER_INV)) {
            fn_1_16910(&a->point);
        } else {
            fn_1_4A70(lbl_1_bss_C4[b->paramB]);
        }
    }
    return FALSE;
}

void fn_1_16718(s32 no, float posX)
{
    lbl_1_bss_36FC[no].pos.x = posX;
    lbl_1_bss_36FC[no].pos.y = 35.0f;
    MgActorPosSetRaw(lbl_1_bss_36FC[no].actor, &lbl_1_bss_36FC[no].pos);
    lbl_1_bss_36FC[no].blockP->hit = 0;
    lbl_1_bss_36FC[no].blockP->param = 0;
    Hu3DModelTPLvlSet(lbl_1_bss_36FC[no].mdlId, 0.0f);
}

/* A broken object: waits, blinks and goes away */
void fn_1_16804(OMOBJ *obj)
{
    HU3D_MODELID mdlId;

    Hu3DModelLayerSet(obj->mdlId[0], 7);
    switch (obj->work[1]) {
        case 0:
            obj->work[2]++;
            if (obj->work[2] == ((obj->work[3] == 2) ? 60 : 50)) {
                obj->work[1] = 1;
                obj->work[2] = 0;
            }
            break;
        case 1:
            obj->work[2]++;
            mdlId = obj->mdlId[0];
            if (obj->work[2] & 1) {
                Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
            } else {
                Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
            }
            if (obj->work[2] == 30) {
                Hu3DModelKill(obj->mdlId[0]);
                omDelObjEx(HuPrcCurrentGet(), obj);
            }
            break;
    }
}

void fn_1_16910(HuVecF *pos)
{
    HU3D_MODELID mdlId = Hu3DModelLinkDieCreate(lbl_1_bss_35EA);
    Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrReset(mdlId, HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrSet(mdlId, HU3D_ATTR_DIE);
    Hu3DModelLayerSet(mdlId, 7);
    Hu3DModelPosSetV(mdlId, pos);
}
