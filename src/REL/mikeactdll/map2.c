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

/* The rest of map2.c (0x1698C-0x1CDEC): goes after fn_1_16910, which uses its .bss and .data. */
/* A crate of map 2 (size 0x8) */
typedef struct MikeCrate_s {
    MIKE_BLOCK *blockP; /* 0x00 */
    HU3D_MODELID mdlId; /* 0x04 */
    HU3D_MODELID mapMdlId; /* 0x06 */
} MIKE_CRATE;

/* Where a crate or wall of map 2 stands (size 0x10) */
typedef struct MikeCratePos_s {
    s32 area; /* 0x00: 1 and up */
    s32 x; /* 0x04 */
    s32 z; /* 0x08 */
    s32 rot; /* 0x0C: quarter turns */
} MIKE_CRATE_POS;

int rand8(void);
void fn_1_186D0(HU3D_MODEL *modelP, HU3D_PARTICLE *particleP, Mtx mtx);
void fn_1_18880(int stageNo);
BOOL fn_1_1B07C(void);
BOOL fn_1_1C880(void);

/* .bss comes out in reverse definition order */
s32 lbl_1_bss_375C[25];
MIKE_RUNNER lbl_1_bss_36FC[3];
MIKE_GATE lbl_1_bss_363C[2][3];
MIKE_CRATE lbl_1_bss_3624[3];
HU3D_MODELID lbl_1_bss_3622;
HU3D_MODELID lbl_1_bss_3618[5];
HU3D_MODELID lbl_1_bss_360C[6];
HU3D_MODELID lbl_1_bss_3606[3];
HU3D_MODELID lbl_1_bss_3600[3];
HU3D_MODELID lbl_1_bss_35FE;
HU3D_MODELID lbl_1_bss_35FC;
HU3D_MODELID lbl_1_bss_35FA;
HU3D_MODELID lbl_1_bss_35F8;
HU3D_MODELID lbl_1_bss_35F6;
HU3D_MODELID lbl_1_bss_35F4;
ANIMDATA *lbl_1_bss_35F0;
s16 lbl_1_bss_35EC;
HU3D_MODELID lbl_1_bss_35EA;
HU3D_MODELID lbl_1_bss_35E4[3];
HU3D_MODELID lbl_1_bss_35C4[16];
s16 lbl_1_bss_35A4[16];
HuVecF lbl_1_bss_34E4[16];
HuVecF lbl_1_bss_3424[16];
s16 lbl_1_bss_3422;
s16 lbl_1_bss_3420;
u32 lbl_1_bss_341C;
s16 lbl_1_bss_3418;
s16 lbl_1_bss_3416;
s16 lbl_1_bss_3414;
float lbl_1_bss_3410;
float lbl_1_bss_340C;
float lbl_1_bss_3408;
s32 lbl_1_bss_3404;
s32 lbl_1_bss_3400;

HuVecF lbl_1_data_1100 = { 0.0f, 5000.0f, 50000.0f };

HuVecF lbl_1_data_110C = { 0.1f, -1.0f, -0.8f };

GXColor lbl_1_data_1118 = { 96, 96, 120, 255 };

HuVecF lbl_1_data_111C[13] = {
    { 5300.0f, 0.0f, 0.0f },
    { 7000.0f, 0.0f, 300.0f },
    { 9000.0f, 0.0f, 0.0f },
    { 15900.0f, 0.0f, -300.0f },
    { 36300.0f, 0.0f, 300.0f },
    { 37500.0f, 0.0f, 0.0f },
    { 42200.0f, 0.0f, -300.0f },
    { 42200.0f, 0.0f, 0.0f },
    { 43400.0f, 0.0f, 0.0f },
    { 42200.0f, 0.0f, 300.0f },
    { 44700.0f, 0.0f, -300.0f },
    { 45800.0f, 0.0f, 0.0f },
    { 47300.0f, 0.0f, 300.0f },
};

HuVecF lbl_1_data_11B8[1] = {
    { 24000.0f, 0.0f, 0.0f },
};

HuVecF lbl_1_data_11C4[12] = {
    { 3200.0f, 0.0f, 300.0f },
    { 9900.0f, 0.0f, -300.0f },
    { 14700.0f, 0.0f, 300.0f },
    { 17200.0f, 0.0f, -300.0f },
    { 18200.0f, 0.0f, 300.0f },
    { 30200.0f, 0.0f, -300.0f },
    { 37300.0f, 0.0f, 300.0f },
    { 36300.0f, 0.0f, 0.0f },
    { 43400.0f, 0.0f, -300.0f },
    { 43400.0f, 0.0f, 300.0f },
    { 45800.0f, 0.0f, -300.0f },
    { 48300.0f, 0.0f, 300.0f },
};

HuVecF lbl_1_data_1254[6] = {
    { 9900.0f, 0.0f, 300.0f },
    { 16600.0f, 0.0f, 300.0f },
    { 28400.0f, 0.0f, 0.0f },
    { 31800.0f, 0.0f, 0.0f },
    { 32100.0f, 0.0f, 0.0f },
    { 46100.0f, 0.0f, 300.0f },
};

MGACTOR_PARAM lbl_1_data_129C = { 2000.0f, 149.9f, 12, 5, fn_1_16624, 0x20, 0, NULL };

HuVecF lbl_1_data_12BC[9] = {
    { 3200.0f, 0.0f, -300.0f },
    { 8100.0f, 0.0f, 0.0f },
    { 27600.0f, 0.0f, 0.0f },
    { 27600.0f, 0.0f, 300.0f },
    { 29800.0f, 0.0f, 0.0f },
    { 30700.0f, 0.0f, 0.0f },
    { 31000.0f, 0.0f, 300.0f },
    { 38500.0f, 0.0f, -300.0f },
    { 47000.0f, 0.0f, -300.0f },
};

MGACTOR_PARAM lbl_1_data_1328 = { 100.0f, 149.9f, 13, 5, fn_1_16334, 0x20, 0, NULL };

MIKE_CRATE_POS lbl_1_data_1348[3][25] = {
    {
        { 2, 20, 0, 0 },
        { 2, 30, 1, 0 },
        { 2, 10, 2, 0 },
        { -1, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
    },
    {
        { 5, 33, 0, 0 },
        { 5, 28, 1, 0 },
        { 5, 33, 1, 0 },
        { 5, 38, 1, 0 },
        { 5, 28, 2, 0 },
        { 5, 33, 0, 1 },
        { 5, 36, 0, 1 },
        { 5, 39, 0, 1 },
        { 5, 28, 3, 1 },
        { 5, 31, 3, 1 },
        { 5, 34, 3, 1 },
        { 5, 37, 3, 1 },
        { 6, 13, 1, 0 },
        { 6, 13, 2, 0 },
        { 6, 20, 0, 0 },
        { 6, 20, 1, 0 },
        { 6, 27, 1, 0 },
        { 6, 27, 2, 0 },
        { 7, 3, 1, 0 },
        { 7, 3, 1, 1 },
        { 7, 6, 1, 1 },
        { 7, 3, 2, 1 },
        { 7, 6, 2, 1 },
        { 8, 46, 2, 0 },
        { -1, 0, 0, 0 },
    },
    {
        { 9, 35, 0, 1 },
        { 9, 38, 0, 1 },
        { 9, 41, 0, 1 },
        { 9, 35, 1, 1 },
        { 9, 38, 1, 1 },
        { 9, 41, 1, 1 },
        { 9, 35, 2, 1 },
        { 9, 38, 2, 1 },
        { 9, 41, 2, 1 },
        { 9, 35, 3, 1 },
        { 9, 38, 3, 1 },
        { 9, 41, 3, 1 },
        { 10, 10, 1, 0 },
        { 10, 31, 1, 0 },
        { -1, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
    },
};

MGACTOR_PARAM lbl_1_data_17F8 = { 100.0f, 149.9f, 14, 5, fn_1_1632C, 0x20, 0, NULL };

MGACTOR_PARAM lbl_1_data_1818 = { 25.0f, 25.0f, 4, 5, fn_1_1662C, 0x22, 0, NULL };

s32 lbl_1_data_1838[2] = { 1, 1 };

float lbl_1_data_1840[2] = { 19500.0f, 34200.0f };

OM_CAMERA_VIEW lbl_1_data_1848 = { { 11740.0f, 353.5f, 148.0f }, { -30.0f, -3.0f, 0.0f }, 3544.0f };

HuVecF lbl_1_data_1864[4] = {
    { 10900.0f, 0.0f, 0.0f },
    { 10800.0f, 0.0f, -300.0f },
    { 11000.0f, 0.0f, -300.0f },
    { 11200.0f, 0.0f, -300.0f },
};

HuVecF lbl_1_data_1894[4] = {
    { 11200.0f, 0.0f, 0.0f },
    { 11440.0f, 100.0f, -300.0f },
    { 11440.0f, 100.0f, 0.0f },
    { 11440.0f, 100.0f, 300.0f },
};

OM_CAMERA_VIEW lbl_1_data_18C4 = { { 40101.0f, 352.0f, 120.0f }, { -21.0f, 0.0f, 0.0f }, 3670.0f };

HuVecF lbl_1_data_18E0[4] = {
    { 39400.0f, 0.0f, 0.0f },
    { 39260.0f, 0.0f, -254.0f },
    { 39420.0f, 0.0f, -254.0f },
    { 39580.0f, 0.0f, -254.0f },
};

HuVecF lbl_1_data_1910[4] = {
    { 39500.0f, 0.0f, 0.0f },
    { 39560.0f, 0.0f, -254.0f },
    { 39720.0f, 0.0f, -254.0f },
    { 39880.0f, 0.0f, -254.0f },
};

HuVecF lbl_1_data_1940[6] = {
    { 15510.0f, 0.0f, -590.0f },
    { 17410.0f, 0.0f, -590.0f },
    { 20510.0f, 0.0f, -590.0f },
    { 22410.0f, 0.0f, -590.0f },
    { 25510.0f, 0.0f, -590.0f },
    { 27410.0f, 0.0f, -590.0f },
};

s32 lbl_1_data_1988 = -1;

void fn_1_1698C(void)
{
    int i;
    s16 temp;
    s16 temp2;
    int j;
    s16 temp3;
    s16 temp4;
    int temp5;
    int temp6;
    s16 temp7;
    int temp8;
    HuVecF blockPos;

    for (i = 0; i < 13; i++) {
        lbl_1_data_111C[i].x += 150.0f;
    }
    for (i = 0; i < 1; i++) {
        lbl_1_data_11B8[i].x += 150.0f;
    }
    for (i = 0; i < 12; i++) {
        lbl_1_data_11C4[i].x += 250.0f;
    }
    for (i = 0; i < 6; i++) {
        lbl_1_data_1254[i].x += 150.0f;
    }
    for (i = 0; i < 9; i++) {
        lbl_1_data_12BC[i].x += 150.0f;
    }
    lbl_1_bss_35F6 = Hu3DGLightCreateV(&lbl_1_data_1100, &lbl_1_data_110C, &lbl_1_data_1118);
    Hu3DGLightStaticSet(lbl_1_bss_35F6, 1);
    Hu3DGLightInfinitytSet(lbl_1_bss_35F6);
    fn_1_111A8(lbl_1_data_111C, 13);
    fn_1_11690(lbl_1_data_11B8, 1);
    for (i = 0; i < 12; i++) {
        if (i == 0) {
            temp2 = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mikeact, 50), HU_MEMNUM_OVL, HEAP_MODEL));
            temp4 = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mikeact, 51), HU_MEMNUM_OVL, HEAP_MODEL));
            temp = temp2;
            temp3 = temp4;
        } else {
            temp = Hu3DModelLink(temp2);
            temp3 = Hu3DModelLink(temp4);
        }
        Hu3DModelShadowMapSet(temp);
        Hu3DModelLayerSet(temp, 6);
        Hu3DModelAttrSet(temp, HU3D_MOTATTR_LOOP);
        fn_1_10AE0(temp, temp3, &lbl_1_data_11C4[i]);
    }
    for (i = 0; i < 9; i++) {
        if (i == 0) {
            temp2 = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mikeact, 7), HU_MEMNUM_OVL, HEAP_MODEL));
            temp = temp2;
        } else {
            temp = Hu3DModelLink(temp2);
        }
        Hu3DModelPosSet(temp, lbl_1_data_12BC[i].x - 240.0f, 0.0f, lbl_1_data_12BC[i].z);
        fn_1_107EC(temp);
    }
    for (i = 0; i < 6; i++) {
        if (i == 0) {
            temp2 = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mikeact, 58), HU_MEMNUM_OVL, HEAP_MODEL));
            temp4 = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mikeact, 60), HU_MEMNUM_OVL, HEAP_MODEL));
            temp = temp2;
            temp3 = temp4;
        } else {
            temp = Hu3DModelLink(temp2);
            temp3 = Hu3DModelLink(temp4);
        }
        Hu3DModelShadowMapSet(temp);
        Hu3DModelLayerSet(temp, 6);
        temp5 = fn_1_10AE0(temp, temp3, &lbl_1_data_1254[i]);
        lbl_1_bss_1B8[temp5].hit = 2;
    }
    for (i = 0, j = 0; i < 24; i++) {
        if (i == 0) {
            temp2 = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mikeact, 52), HU_MEMNUM_OVL, HEAP_MODEL));
            temp4 = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mikeact, 54), HU_MEMNUM_OVL, HEAP_MODEL));
            temp = temp2;
            temp3 = temp4;
        } else {
            temp = Hu3DModelLink(temp2);
            temp3 = Hu3DModelLink(temp4);
        }
        Hu3DModelLayerSet(temp, 6);
        if (j > 0 || lbl_1_data_1348[0][i].area == -1) {
            blockPos.x = 59000.0f + (float)((j / 3) * 100);
            blockPos.y = 0.0f;
            blockPos.z = (float)((j % 3) * 300 - 300);
            j++;
        } else {
            blockPos.x = (float)((lbl_1_data_1348[0][i].area - 1) * 5000 - 1000 + lbl_1_data_1348[0][i].x * 100);
            blockPos.y = 0.0f;
            blockPos.z = (float)(lbl_1_data_1348[0][i].z * 300 - 450);
            if (lbl_1_data_1348[0][i].rot == 0) {
                blockPos.z += 150.0f;
            } else {
                blockPos.x += 150.0f;
                Hu3DModelRotSet(temp, 0.0f, 90.0f, 0.0f);
                Hu3DModelRotSet(temp3, 0.0f, 90.0f, 0.0f);
            }
        }
        Hu3DModelPosSetV(temp, &blockPos);
        Hu3DModelPosSetV(temp3, &blockPos);
        temp5 = fn_1_10AE0(temp, temp3, &blockPos);
        lbl_1_bss_1B8[temp5].hit = 3;
        lbl_1_bss_1B8[temp5].param = lbl_1_data_1348[0][i].rot * 90;
        lbl_1_bss_375C[i] = temp5;
    }
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 3; j++) {
            HuVecF gatePos = { 0.0f, 0.0f, 0.0f };

            if (i == 0 && j == 0) {
                temp2 = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mikeact, 61), HU_MEMNUM_OVL, HEAP_MODEL));
                temp7 = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mikeact, 63), HU_MEMNUM_OVL, HEAP_MODEL));
                temp4 = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mikeact, 62), HU_MEMNUM_OVL, HEAP_MODEL));
                temp = temp2;
                temp6 = temp7;
                temp3 = temp4;
            } else {
                temp = Hu3DModelLink(temp2);
                temp6 = Hu3DModelLink(temp7);
                temp3 = Hu3DModelLink(temp4);
            }
            Hu3DModelLayerSet(temp, 6);
            Hu3DMotionStartEndSet(temp, 0.0f, 60.0f);
            Hu3DModelAttrSet(temp, HU3D_MOTATTR_LOOP);
            Hu3DModelAttrReset(temp, HU3D_MOTATTR_PAUSE);
            gatePos.x = 150.0f + lbl_1_data_1840[i];
            gatePos.y = 0.0f;
            gatePos.z = (float)(j * 300 - 300);
            temp8 = fn_1_10AE0(temp, temp3, &gatePos);
            lbl_1_bss_363C[i][j].mode = 0;
            lbl_1_bss_363C[i][j].time = 0;
            lbl_1_bss_363C[i][j].pos = gatePos;
            lbl_1_bss_363C[i][j].blockP = &lbl_1_bss_1B8[temp8];
            lbl_1_bss_363C[i][j].mdlId = temp;
            lbl_1_bss_363C[i][j].mapMdlId = temp3;
            lbl_1_bss_363C[i][j].exitMdlId = temp6;
            gatePos.x += 900.0f;
            fn_1_10CFC(temp6, &gatePos);
            Hu3DMotionStartEndSet(temp6, 0.0f, 60.0f);
            Hu3DModelAttrSet(temp6, HU3D_MOTATTR_LOOP);
            Hu3DModelAttrReset(temp6, HU3D_MOTATTR_PAUSE);
            Hu3DModelLayerSet(temp6, 6);
        }
    }
    for (i = 0; i < 3; i++) {
        HuVecF boxPos = { -2000.0f, -1000.0f, 0.0f };

        if (i == 0) {
            temp2 = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mikeact, 4), HU_MEMNUM_OVL, HEAP_MODEL));
            temp4 = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mikeact, 6), HU_MEMNUM_OVL, HEAP_MODEL));
            temp = temp2;
            temp3 = temp4;
        } else {
            temp = Hu3DModelLink(temp2);
            temp3 = Hu3DModelLink(temp4);
        }
        lbl_1_bss_3624[i].mdlId = temp;
        lbl_1_bss_3624[i].mapMdlId = temp3;
        Hu3DModelAttrSet(temp, HU3D_MOTATTR_LOOP);
        Hu3DModelLayerSet(temp, 6);
        temp5 = fn_1_10AE0(temp, temp3, &boxPos);
        lbl_1_bss_3624[i].blockP = &lbl_1_bss_1B8[temp5];
    }
    lbl_1_bss_3622 = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mikeact, 71), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelAttrSet(lbl_1_bss_3622, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrReset(lbl_1_bss_3622, HU3D_MOTATTR_PAUSE);
    Hu3DModelLayerSet(lbl_1_bss_3622, 6);
    lbl_1_bss_35EA = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mikeact, 3), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelAttrSet(lbl_1_bss_35EA, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(lbl_1_bss_35EA, HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrSet(lbl_1_bss_35EA, HU3D_ATTR_ZCMP_OFF);
    for (i = 0; i < 3; i++) {
        u32 dataNum[3] = { DATANUM(DATA_mikeact, 56), DATANUM(DATA_mikeact, 59), DATANUM(DATA_mikeact, 53) };

        lbl_1_bss_35E4[i] = Hu3DModelCreate(HuDataSelHeapReadNum(dataNum[i], HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelAttrSet(lbl_1_bss_35E4[i], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(lbl_1_bss_35E4[i], HU3D_MOTATTR_PAUSE);
        Hu3DModelLayerSet(lbl_1_bss_35E4[i], 7);
    }
    for (i = 0; i < 5; i++) {
        HuVecF posTbl[5] = {
            { 31940.0f, 190.0f, -550.0f },
            { 34020.0f, 190.0f, -550.0f },
            { 36020.0f, 190.0f, -550.0f },
            { 38020.0f, 190.0f, -550.0f },
            { 39055.0f, 190.0f, -550.0f }
        };

        if (i == 0) {
            temp2 = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mikeact, 64), HU_MEMNUM_OVL, HEAP_MODEL));
            temp = temp2;
        } else {
            temp = Hu3DModelLink(temp2);
        }
        Hu3DModelAttrSet(temp, HU3D_MOTATTR_LOOP);
        Hu3DModelLayerSet(temp, 6);
        fn_1_10CFC(temp, &posTbl[i]);
        lbl_1_bss_3618[i] = temp;
    }
    for (i = 0; i < 6; i++) {
        if (i == 0) {
            temp2 = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mikeact, 65), HU_MEMNUM_OVL, HEAP_MODEL));
            temp = temp2;
        } else {
            temp = Hu3DModelLink(temp2);
        }
        Hu3DModelAttrSet(temp, HU3D_MOTATTR_PAUSE);
        Hu3DModelAttrSet(temp, HU3D_MOTATTR_LOOP);
        Hu3DModelLayerSet(temp, 6);
        fn_1_10CFC(temp, &lbl_1_data_1940[i]);
        lbl_1_bss_360C[i] = temp;
    }
    for (i = 0; i < 3; i++) {
        if (i == 0) {
            temp2 = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mikeact, 72), HU_MEMNUM_OVL, HEAP_MODEL));
            temp = temp2;
        } else {
            temp = Hu3DModelLink(temp2);
        }
        Hu3DModelAttrSet(temp, HU3D_ATTR_DISPOFF);
        Hu3DModelLayerSet(temp, 5);
        lbl_1_bss_3606[i] = temp;
    }
    for (i = 0; i < 3; i++) {
        HuVecF pos = lbl_1_data_1910[i + 1];

        if (i == 0) {
            temp2 = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mikeact, 68), HU_MEMNUM_OVL, HEAP_MODEL));
            temp = temp2;
        } else {
            temp = Hu3DModelLink(temp2);
        }
        Hu3DModelAttrSet(temp, HU3D_MOTATTR_PAUSE);
        Hu3DModelLayerSet(temp, 5);
        pos.y += 75.0f;
        pos.z += -75.0f;
        Hu3DModelPosSetV(temp, &pos);
        lbl_1_bss_3600[i] = temp;
    }
    for (i = 0; i < 4; i++) {
        HuVecF posTbl[4] = {
            { 11590.0f, 525.0f, 220.0f },
            { 39000.0f, 0.0f, 0.0f },
            { 40400.0f, 0.0f, 0.0f },
            { 40400.0f, 0.0f, 0.0f }
        };
        u32 dataNum[4] = { DATANUM(DATA_mikeact, 66), DATANUM(DATA_mikeact, 67), DATANUM(DATA_mikeact, 70), DATANUM(DATA_mikeact, 69) };

        temp = Hu3DModelCreate(HuDataSelHeapReadNum(dataNum[i], HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelAttrSet(temp, HU3D_MOTATTR_PAUSE);
        Hu3DModelLayerSet(temp, 6);
        fn_1_10CFC(temp, &posTbl[i]);
        if (i == 0) {
            lbl_1_bss_35FE = temp;
        } else if (i == 1) {
            lbl_1_bss_35FC = temp;
        } else if (i == 2) {
            lbl_1_bss_35FA = temp;
        } else if (i == 3) {
            lbl_1_bss_35F8 = temp;
        }
    }
    fn_1_300(fn_1_18C54);
    fn_1_310(fn_1_1A230);
    lbl_1_bss_3422 = 0;
    lbl_1_bss_3420 = 0;
}

void fn_1_17B5C(void)
{
    int i;
    s16 temp;
    s16 temp2;
    MGACTOR *temp3;
    int temp4;
    int temp5;
    float value;
    float value2;
    COL_ATTRPARAM colAttr;

    for (i = 0; i < 9; i++) {
        if (i == 0) {
            temp2 = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mikeact, 55), HU_MEMNUM_OVL, HEAP_MODEL));
            Hu3DModelAttrSet(temp2, HU3D_MOTATTR_PAUSE);
            temp = temp2;
        } else {
            temp = Hu3DModelLink(temp2);
        }
        temp3 = MgActorCreate(&lbl_1_data_1328, temp);
        Hu3DModelShadowMapSet(temp);
        MgActorColMaskSet(temp3, 4);
        temp4 = fn_1_1092C(temp3, &lbl_1_data_12BC[i]);
        lbl_1_bss_1B8[temp4].hit = 1;
    }
    value = -1000.0f;
    for (i = 0; i < 3; i++) {
        HuVecF push = { 0.0f, 0.0f, 6.0f };

        if (i == 0) {
            temp2 = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mikeact, 73), HU_MEMNUM_OVL, HEAP_MODEL));
            Hu3DModelAttrSet(temp2, HU3D_MOTATTR_PAUSE);
            temp = temp2;
        } else {
            temp = Hu3DModelLink(temp2);
        }
        Hu3DMotionSet(temp, Hu3DJointMotion(temp, HuDataSelHeapReadNum(DATANUM(DATA_mikeact, 74), HU_MEMNUM_OVL, HEAP_MODEL)));
        Hu3DModelShadowSet(temp);
        Hu3DModelAttrSet(temp, HU3D_MOTATTR_LOOP);
        Hu3DModelAttrReset(temp, HU3D_MOTATTR_PAUSE);
        Hu3DModelLayerSet(temp, 6);
        temp3 = MgActorCreate(&lbl_1_data_1818, temp);
        MgActorColMaskSet(temp3, 1);
        MgActorGravitySet(temp3, 0.0f);
        MgActorRotYSet(temp3, 270.0f);
        MgActorPushSet(temp3, &push);
        lbl_1_bss_36FC[i].pos.x = -2000.0f;
        lbl_1_bss_36FC[i].pos.y = 35.0f;
        lbl_1_bss_36FC[i].pos.z = (float)(i * 300 - 300);
        temp5 = fn_1_1092C(temp3, &lbl_1_bss_36FC[i].pos);
        lbl_1_bss_36FC[i].blockP = &lbl_1_bss_1B8[temp5];
        lbl_1_bss_36FC[i].mdlId = temp;
        lbl_1_bss_36FC[i].actor = temp3;
        lbl_1_bss_36FC[i].unk4 = 0;
    }
    for (i = 0; i < 16; i++) {
        do {
            value2 = 560.0f * ((float)rand8() / 255.0f) - 280.0f;
        } while (value - 50.0f < value2 && value2 < 50.0f + value);
        if (i == -1) {
            temp2 = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mikeact, 73), HU_MEMNUM_OVL, HEAP_MODEL));
            temp = temp2;
        } else {
            temp = Hu3DModelLink(temp2);
        }
        Hu3DMotionSet(temp, Hu3DJointMotion(temp, HuDataSelHeapReadNum(DATANUM(DATA_mikeact, 74), HU_MEMNUM_OVL, HEAP_MODEL)));
        lbl_1_bss_35C4[i] = temp;
        value = value2;
        lbl_1_bss_34E4[i].x = 40400.0f + 180.0f * ((float)(i % 4) - 1.5f) + 130.0f * ((float)rand8() / 255.0f - 0.5f);
        lbl_1_bss_34E4[i].y = 40.0f;
        lbl_1_bss_34E4[i].z = 200.0f * ((float)(i / 4) - 1.5f) + 150.0f * ((float)rand8() / 255.0f - 0.5f);
        Hu3DModelPosSetV(lbl_1_bss_35C4[i], &lbl_1_bss_34E4[i]);
        Hu3DModelRotSet(lbl_1_bss_35C4[i], 0.0f, (float)rand8() / 256.0f * 360.0f, 0.0f);
        Hu3DModelAttrSet(lbl_1_bss_35C4[i], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(lbl_1_bss_35C4[i], HU3D_MOTATTR_LOOP);
        Hu3DModelAttrReset(lbl_1_bss_35C4[i], HU3D_MOTATTR_PAUSE);
        Hu3DMotionTimeSet(lbl_1_bss_35C4[i], (float)rand8() / 256.0f * Hu3DMotionMaxTimeGet(lbl_1_bss_35C4[i]));
        Hu3DModelLayerSet(lbl_1_bss_35C4[i], 6);
        lbl_1_bss_35A4[i] = rand8() % 256 + 10;
        lbl_1_bss_3424[i].x = 40400.0f + 200.0f * ((float)(i % 4) - 1.5f) + 110.0f * ((float)rand8() / 255.0f - 0.5f);
        lbl_1_bss_3424[i].y = 40.0f;
        lbl_1_bss_3424[i].z = 200.0f * ((float)(i / 4) - 1.5f) + 133.0f * ((float)rand8() / 255.0f - 0.5f);
    }
    lbl_1_bss_35F0 = HuSprAnimRead(HuDataRead(0x210007));
    lbl_1_bss_35F4 = Hu3DParticleCreate(lbl_1_bss_35F0, 16);
    Hu3DModelPosSet(lbl_1_bss_35F4, 0.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(lbl_1_bss_35F4, 1.0f, 1.0f, 1.0f);
    Hu3DModelLayerSet(lbl_1_bss_35F4, 6);
    Hu3DParticleColSet(lbl_1_bss_35F4, 255, 255, 255);
    Hu3DParticleScaleSet(lbl_1_bss_35F4, 1.0f);
    Hu3DParticleHookSet(lbl_1_bss_35F4, fn_1_186D0);
    fn_1_4518(fn_1_15B9C);
    fn_1_45A0((MGACTOR_CORRECT_HOOK)fn_1_15BA4);
    lbl_1_bss_3414 = frandmod(3);
    lbl_1_bss_35EC = fn_1_FC80(lbl_1_bss_3414 + 0x25000f);
    MgActorColAttrParamGet(&colAttr, 1);
    colAttr.yDeviate = 0.0f;
    colAttr.speed = 1.0f;
    colAttr.maxDot = 1.0f;
    MgActorColAttrParamSet(&colAttr, 1);
    MgActorColAttrParamGet(&colAttr, 4);
    colAttr.speed = 0.4f;
    MgActorColAttrParamSet(&colAttr, 4);
}

void fn_1_186D0(HU3D_MODEL *modelP, HU3D_PARTICLE *particleP, Mtx mtx)
{
    HU3D_PARTICLE_DATA *dataP;
    s16 i;
    float height;

    dataP = particleP->data;
    for (i = 0; i < 16; i++, dataP++) {
        dataP->scale = 0.0f;
    }
    if (lbl_1_bss_3404 == 1) {
        particleP->count++;
    } else {
        particleP->count = 0;
    }
    dataP = particleP->data;
    if (particleP->count != 0) {
        for (i = 0; i < 16; dataP++, i++) {
            dataP->pos.x = lbl_1_bss_34E4[i].x;
            if (particleP->count <= 7) {
                height = (float)particleP->count / 7.0f;
            } else {
                height = 1.0f;
            }
            dataP->pos.y = 75.0f + 50.0f * height;
            dataP->pos.z = lbl_1_bss_34E4[i].z;
            dataP->vel.x = 0.0f;
            dataP->vel.y = 0.0f;
            dataP->vel.z = 0.0f;
            dataP->color.r = dataP->color.g = dataP->color.b = 255;
            dataP->scale = 50.0f;
        }
    }
}

void fn_1_18880(int stageNo)
{
    int i;
    int j;
    int no;
    int rot;
    HuVecF pos;

    lbl_1_bss_3400 = 0;
    for (i = 0, j = 0; i < 24; i++) {
        no = lbl_1_bss_375C[i];
        if (lbl_1_bss_3400 > 0 || lbl_1_data_1348[stageNo][i].area == -1) {
            pos.x = (float)((lbl_1_bss_3400 / 3) * 100 - 900);
            pos.y = 0.0f;
            pos.z = (float)((lbl_1_bss_3400 % 3) * 300 - 300);
            rot = 0;
            lbl_1_bss_3400++;
        } else {
            pos.x = (float)((lbl_1_data_1348[stageNo][i].area - 1) * 5000 - 1000 + lbl_1_data_1348[stageNo][i].x * 100);
            pos.y = 0.0f;
            pos.z = (float)(lbl_1_data_1348[stageNo][i].z * 300 - 450);
            rot = lbl_1_data_1348[stageNo][i].rot;
            fn_1_10F98(no, 7);
        }
        if (rot == 0) {
            pos.z += 150.0f;
        } else {
            pos.x += 150.0f;
        }
        lbl_1_bss_1B8[no].param = rot * 90;
        Hu3DModelPosSetV(lbl_1_bss_1B8[no].mdlId, &pos);
        Hu3DModelPosSetV(lbl_1_bss_1B8[no].mapMdlId, &pos);
        fn_1_10F68(no, &pos);
        Hu3DModelRotSet(lbl_1_bss_1B8[no].mdlId, 0.0f, (float)(rot * 90), 0.0f);
        Hu3DModelRotSet(lbl_1_bss_1B8[no].mapMdlId, 0.0f, (float)(rot * 90), 0.0f);
    }
}

double atan2(double y, double x);

#pragma cplusplus on
extern inline float sqrtf(float x)
{
    volatile float y;

    if (x > 0.0f) {
        double guess = __frsqrte((double)x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        y = (float)(x * guess);
        return y;
    }
    return x;
}
#pragma cplusplus reset

void fn_1_18C54(void)
{
    int i;
    int j;
    int temp;
    int temp2;
    int temp3;
    int temp4;
    float value;
    float value2;
    float value5;
    float value6;
    float value7;
    HuVecF playerPos;

    MgActorPosGet(lbl_1_bss_C4[0]->mgPlayer->actor, &playerPos);
    if (lbl_1_bss_3422 != 2 && playerPos.x >= 36000.0f) {
        if (lbl_1_bss_3422 != 1 || lbl_1_bss_3420 <= 0) {
            for (i = 0; i < 16; i++) {
                Hu3DModelAttrReset(lbl_1_bss_35C4[i], HU3D_ATTR_DISPOFF);
            }
            Hu3DModelAttrReset(lbl_1_bss_35F8, HU3D_ATTR_DISPOFF);
            Hu3DModelAttrSet(lbl_1_bss_35F8, HU3D_MOTATTR_PAUSE);
            Hu3DMotionTimeSet(lbl_1_bss_35F8, 0.0f);
        }
        for (i = 0; i < 16; i++) {
            if (lbl_1_bss_3404 == 0) {
                if (lbl_1_bss_35A4[i] > 0) {
                    lbl_1_bss_35A4[i]--;
                } else {
                    value7 = 2.0f;
                    value = lbl_1_bss_3424[i].x - lbl_1_bss_34E4[i].x;
                    value2 = lbl_1_bss_3424[i].z - lbl_1_bss_34E4[i].z;
                    value5 = sqrtf(value * value + value2 * value2);
                    if (value5 <= value7) {
                        value6 = 40.0f;
                        lbl_1_bss_34E4[i].x = lbl_1_bss_3424[i].x;
                        lbl_1_bss_34E4[i].z = lbl_1_bss_3424[i].z;
                        lbl_1_bss_35A4[i] = rand8() % 64 + 90;
                        do {
                            lbl_1_bss_3424[i].x = 40400.0f + 180.0f * ((float)(i % 4) - 1.5f) + 130.0f * ((float)rand8() / 255.0f - 0.5f);
                            lbl_1_bss_3424[i].y = 40.0f;
                            lbl_1_bss_3424[i].z = 200.0f * ((float)(i / 4) - 1.5f) + 150.0f * ((float)rand8() / 255.0f - 0.5f);
                            value = lbl_1_bss_3424[i].x - lbl_1_bss_34E4[i].x;
                            value2 = lbl_1_bss_3424[i].z - lbl_1_bss_34E4[i].z;
                            value5 = sqrtf(value * value + value2 * value2);
                            value6 -= (value6 > 1.0f);
                        } while (value5 < value6);
                    } else {
                        lbl_1_bss_34E4[i].x += value7 * (value / value5);
                        lbl_1_bss_34E4[i].z += value7 * (value2 / value5);
                        Hu3DModelRotSet(lbl_1_bss_35C4[i], 0.0f, 180.0 * (atan2(value, value2) / 3.141592653589793), 0.0f);
                    }
                    Hu3DModelPosSetV(lbl_1_bss_35C4[i], &lbl_1_bss_34E4[i]);
                }
            } else if (lbl_1_bss_3404 != 1 && lbl_1_bss_3404 == 2) {
                lbl_1_bss_34E4[i].y -= (lbl_1_bss_34E4[i].y > 10.0f) ? 0.4f : 0.0f;
                Hu3DModelPosSetV(lbl_1_bss_35C4[i], &lbl_1_bss_34E4[i]);
            }
        }
    }
    switch (lbl_1_bss_3422) {
        case 0:
            fn_1_1A234();
            break;
        case 1:
            fn_1_1B2B8();
            break;
    }
    for (i = 0; i < 3; i++) {
        HuVecF pushFront = { 0.0f, 0.0f, 3.0f };
        HuVecF pushUp = { 0.0f, 5.0f, 0.0f };
        HuVecF pos;
        int posTbl[3][3] = {
            { 494000, 494000, 494000 },
            { 18300, 33100, 494000 },
            { 16400, 33100, 494000 }
        };

        MgActorPosGet(lbl_1_bss_36FC[i].actor, &pos);
        if (lbl_1_bss_36FC[i].blockP->hit == 0 && pos.x > -1000.0f && lbl_1_bss_36FC[i].blockP->param == 40) {
            MgActorPushSet(lbl_1_bss_36FC[i].actor, &pushFront);
        }
        if (lbl_1_bss_36FC[i].blockP->hit == 0 && lbl_1_bss_36FC[i].blockP->param < 10) {
            MgActorPushSet(lbl_1_bss_36FC[i].actor, &pushUp);
        }
        for (j = 0; j < 3; j++) {
            if (lbl_1_bss_36FC[i].pos.x < (float)posTbl[i][j] && (float)posTbl[i][j] <= 1000.0f + playerPos.x && 800.0f + playerPos.x <= (float)(posTbl[i][j] + 1200)) {
                lbl_1_bss_36FC[i].pos.x = (float)posTbl[i][j];
                fn_1_16718(i, posTbl[i][j]);
                HuAudFXPlay(1354);
            }
        }
        temp2 = lbl_1_bss_36FC[i].blockP->param;
        switch (lbl_1_bss_36FC[i].blockP->hit) {
            case 0:
                temp2 += (temp2 < 40);
                Hu3DModelTPLvlSet(lbl_1_bss_36FC[i].mdlId, (temp2 > 10) ? 1.0f : (float)temp2 / 10.0f);
                if (((int)pos.z == 0 && lbl_1_data_1838[0] != 0 && lbl_1_data_1254[3].x - 180.0f < pos.x && pos.x < 180.0f + lbl_1_data_1254[3].x) || (int)pos.z == 0 && lbl_1_data_1838[1] != 0 && lbl_1_data_1254[4].x - 180.0f < pos.x && pos.x < 180.0f + lbl_1_data_1254[4].x) {
                    lbl_1_bss_36FC[i].blockP->hit = 1;
                }
                break;
            case 1:
                temp2 -= (temp2 > 0);
                Hu3DModelTPLvlSet(lbl_1_bss_36FC[i].mdlId, (float)temp2 / 40.0f);
                break;
        }
        lbl_1_bss_36FC[i].blockP->param = temp2;
    }
    for (j = 0; j < 2; j++) {
        if (lbl_1_bss_363C[j][0].mode == 1) {
            temp = (playerPos.z <= -150.0f) ? 0 : (playerPos.z > 150.0f) ? 2 : 1;
            temp4 = rand8() % 2;
            lbl_1_bss_363C[j][0].mode = 2;
            lbl_1_bss_363C[j][0].time = 0;
            HuAudFXPlay(1355);
            if (temp4 == 0) {
                fn_1_16718(temp, 900.0f + lbl_1_bss_363C[j][temp].pos.x);
                HuAudFXPlay(1354);
            } else {
                lbl_1_bss_3624[j].blockP->pos.x = 900.0f + lbl_1_bss_363C[j][temp].pos.x;
                lbl_1_bss_3624[j].blockP->pos.y = 0.0f;
                lbl_1_bss_3624[j].blockP->pos.z = (float)(temp * 300 - 300);
                Hu3DMotionTimeSet(lbl_1_bss_3622, 0.0f);
                Hu3DModelAttrReset(lbl_1_bss_3622, HU3D_ATTR_DISPOFF);
                Hu3DModelAttrReset(lbl_1_bss_3622, HU3D_MOTATTR_PAUSE);
                Hu3DModelPosSetV(lbl_1_bss_3622, &lbl_1_bss_3624[j].blockP->pos);
                Hu3DModelPosSetV(lbl_1_bss_3624[j].mdlId, &lbl_1_bss_3624[j].blockP->pos);
                Hu3DModelPosSetV(lbl_1_bss_3624[j].mapMdlId, &lbl_1_bss_3624[j].blockP->pos);
            }
            for (i = 0; i < 3; i++) {
                temp3 = (i != temp) ? 210 : (temp4 != 0) ? 70 : 140;
                Hu3DMotionTimeSet(lbl_1_bss_363C[j][i].mdlId, (float)temp3);
                Hu3DMotionStartEndSet(lbl_1_bss_363C[j][i].mdlId, (float)temp3, (float)(temp3 + 59));
                Hu3DModelAttrReset(lbl_1_bss_363C[j][i].mdlId, HU3D_MOTATTR_LOOP);
                Hu3DModelAttrReset(lbl_1_bss_363C[j][i].mdlId, HU3D_MOTATTR_PAUSE);
                if (i != temp) {
                    Hu3DMotionTimeSet(lbl_1_bss_363C[j][i].mdlId, 60.0f);
                    Hu3DMotionStartEndSet(lbl_1_bss_363C[j][i].exitMdlId, 60.0f, 120.0f);
                    Hu3DModelAttrReset(lbl_1_bss_363C[j][i].exitMdlId, HU3D_MOTATTR_LOOP);
                    Hu3DModelAttrReset(lbl_1_bss_363C[j][i].exitMdlId, HU3D_MOTATTR_PAUSE);
                }
            }
        } else if (lbl_1_bss_363C[j][0].mode == 2) {
            lbl_1_bss_363C[j][0].time++;
            if (lbl_1_bss_363C[j][0].time >= 60) {
                lbl_1_bss_363C[j][0].mode = 3;
                lbl_1_bss_363C[j][0].time = 0;
            }
        }
    }
    for (i = 0; i < 6; i++) {
        if (playerPos.x >= lbl_1_data_1940[i].x) {
            Hu3DModelAttrReset(lbl_1_bss_360C[i], HU3D_MOTATTR_PAUSE);
        }
    }
}

void fn_1_1A230(void)
{

}

void fn_1_1A234(void)
{
    int i;
    char* charNo;

    if (lbl_1_bss_B8 != NULL) {
        switch (lbl_1_bss_3420) {
            case 0:
                if (lbl_1_bss_F0->pos.x > 10750.0f) {
                    fn_1_49D0(lbl_1_bss_B8);
                    if (lbl_1_bss_B8->mgPlayer->actor->colGroundAttr & 0x407f) {
                        fn_1_45B0(lbl_1_bss_B8, 0x2000);
                        MgPlayerComStkOn(lbl_1_bss_B8->mgPlayer);
                        fn_1_EA08(0);
                        fn_1_1BF4();
                        lbl_1_bss_3420 = 1;
                    }
                }
                break;
            case 1:
                fn_1_665C(lbl_1_bss_B8, 1);
                if (MgPlayerVecChase(lbl_1_bss_B8->mgPlayer, lbl_1_data_1864, 5.0f, 5.0f) != 0) {
                    MgPlayerModeSet((MGPLAYER *)lbl_1_bss_B8, 0);
                    lbl_1_bss_B8->angle = 90.0f;
                    MgActorRotYSet(lbl_1_bss_B8->mgPlayer->actor, lbl_1_bss_B8->angle);
                    fn_1_F5BC();
                    lbl_1_bss_3420 = 2;
                }
                break;
            case 2:
                if (fn_1_1F70() != 0) {
                    fn_1_4C84(&lbl_1_data_1864[1]);
                    lbl_1_bss_3410 = 0.0f;
                    lbl_1_bss_3408 = 0.0f;
                    lbl_1_bss_341C = 0;
                    lbl_1_bss_3420 = 3;
                    fn_1_1BF4();
                }
                break;
            case 3:
                if (lbl_1_bss_341C++ == 240) {
                    lbl_1_bss_341C = 0;
                    lbl_1_bss_3420 = 4;
                }
                break;
            case 4:
                for (i = 1; i < 4; i++) {
                    MgPlayerVecChase(lbl_1_bss_C4[i]->mgPlayer, &lbl_1_data_1894[i], 5.0f, 5.0f);
                }
                if (lbl_1_bss_341C++ == 15) {
                    WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 30);
                    lbl_1_bss_3420 = 5;
                }
                break;
            case 5:
                if (WipeCheck()) {
                    for (i = 1; i < 4; i++) {
                        MgPlayerVecChase(lbl_1_bss_C4[i]->mgPlayer, &lbl_1_data_1894[i], 5.0f, 5.0f);
                    }
                } else {
                    MgPlayerPosSet(lbl_1_bss_C4[0]->mgPlayer, lbl_1_data_1894);
                    for (i = 1; i < 4; i++) {
                        MgPlayerPosSet(lbl_1_bss_C4[i]->mgPlayer, &lbl_1_data_1894[i]);
                        lbl_1_bss_C4[i]->angle = 90.0f;
                        MgActorRotYSet(lbl_1_bss_C4[i]->mgPlayer->actor, 90.0f);
                        MgPlayerModeSet(lbl_1_bss_C4[i]->mgPlayer, 10);
                        fn_1_665C(lbl_1_bss_C4[i], 19);
                    }
                    lbl_1_bss_1AA = 5;
                    fn_1_36E4(1);
                    omCameraViewSet(&lbl_1_data_1848);
                    fn_1_F370(0x240013, 0);
                    fn_1_1B40(1, fn_1_1AED4);
                    fn_1_1E1C(0x25000d, 1);
                    lbl_1_bss_3418 = 0;
                    for (i = 1; i < 4; i++) {
                        charNo = CharModelItemHookGet(lbl_1_bss_C4[i]->charNo, 4, 0);
                        if (charNo) {
                            Hu3DModelAttrReset(lbl_1_bss_3606[i - 1], HU3D_ATTR_DISPOFF);
                            Hu3DModelHookSet(lbl_1_bss_C4[i]->mgPlayer->actor->mdlId, charNo, lbl_1_bss_3606[i - 1]);
                        }
                    }
                    Hu3DModelPosSet(lbl_1_bss_35FE, 11740.0f, 525.0f, 220.0f);
                    for (i = 0; i < 4; i++) {
                        HuPrcVSleep();
                    }
                    for (i = 1; i < 4; i++) {
                        CharModelAttrSet(lbl_1_bss_C4[i]->charNo, HU3D_MOTATTR_PAUSE);
                        CharMotionTimeSet(lbl_1_bss_C4[i]->charNo, 0.0f);
                    }
                    WipeCreate(WIPE_MODE_IN, WIPE_TYPE_NORMAL, 30);
                    lbl_1_bss_3420 = 6;
                }
                break;
            case 6:
                if (WipeCheck()) {
                    for (i = 1; i < 4; i++) {
                        CharModelAttrSet(lbl_1_bss_C4[i]->charNo, HU3D_MOTATTR_PAUSE);
                        CharMotionTimeSet(lbl_1_bss_C4[i]->charNo, 0.0f);
                    }
                } else {
                    lbl_1_bss_3420 = 10;
                }
                break;
            case 10:
                fn_1_1B07C();
                if (lbl_1_bss_3418 >= 10) {
                    lbl_1_bss_3420 = 50;
                    Hu3DModelAttrReset(lbl_1_bss_35FE, HU3D_MOTATTR_PAUSE);
                    for (i = 1; i < 4; i++) {
                    }
                }
                break;
            case 50:
                lbl_1_bss_341C = 0;
                lbl_1_bss_3420++;
                fn_1_1BF4();
                HuAudFXPlay(1343);
                break;
            case 51:
                if (lbl_1_bss_341C++ == 120) {
                    WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 30);
                    lbl_1_bss_3420++;
                }
                break;
            case 52:
                if (!WipeCheck()) {
                    for (i = 1; i < 4; i++) {
                        Hu3DModelHookReset(lbl_1_bss_C4[i]->mgPlayer->actor->mdlId);
                    }
                    Hu3DModelScaleSet(lbl_1_bss_35FE, 0.0f, 0.0f, 0.0f);
                    for (i = 1; i < 4; i++) {
                        MgPlayerModeSet(lbl_1_bss_C4[i]->mgPlayer, 0);
                    }
                    fn_1_1AFD0();
                    WipeCreate(WIPE_MODE_IN, WIPE_TYPE_NORMAL, 30);
                    lbl_1_bss_3420++;
                }
                break;
            case 53:
                if (!WipeCheck()) {
                    MgPlayerComStkOff(lbl_1_bss_B8->mgPlayer);
                    lbl_1_bss_3422 = 1;
                    lbl_1_bss_3420 = 0;
                    fn_1_18880(lbl_1_bss_3422);
                }
                break;
        }
    }
}

void fn_1_1AED4(HUMC_RESPONSE *resp)
{
    int i;

    switch (lbl_1_bss_3420) {
        case 10:
            if (*resp->itemP == 0) {
                for (i = 1; i < 4; i++) {
                    if (0.0f == lbl_1_bss_3408) {
                        lbl_1_bss_3418 == 0;
                    }
                    CharFXPlay(lbl_1_bss_C4[i]->charNo, 593);
                }
                lbl_1_bss_3408 = 1.0f;
            }
            break;
    }
}

void fn_1_1AFB0(void)
{
    fn_1_1F94();
}

void fn_1_1AFD0(void)
{
    int i;

    fn_1_1FD4();
    fn_1_EA08(1);
    for (i = 1; i < 4; i++) {
        MgPlayerDespawn(lbl_1_bss_C4[i]->mgPlayer);
        fn_1_45B0(lbl_1_bss_C4[i], 0x2000);
        Hu3DModelAttrSet(lbl_1_bss_C4[i]->mgPlayer->actor->mdlId, HU3D_ATTR_DISPOFF);
    }
    fn_1_F598();
}

BOOL fn_1_1B07C(void)
{
    int i;

    if (0.0f == lbl_1_bss_3410 && lbl_1_bss_3408 > 0.0f) {
        HuAudFXPlay(1358);
    }
    lbl_1_bss_3410 += lbl_1_bss_3408;
    if (lbl_1_bss_3410 >= 30.0f) {
        lbl_1_bss_3410 = 0.0f;
        lbl_1_bss_3408 = 0.0f;
        lbl_1_bss_3418++;
    }
    if (0.0f != lbl_1_bss_3408 || lbl_1_bss_3418 != 0) {
        for (i = 1; i < 4; i++) {
            CharModelAttrSet(lbl_1_bss_C4[i]->charNo, HU3D_MOTATTR_PAUSE);
            CharMotionTimeSet(lbl_1_bss_C4[i]->charNo, 20.0f * lbl_1_bss_3410 / 30.0f);
        }
    }
    Hu3DMotionTimeSet(lbl_1_bss_35FE, 600.0f * (((float)lbl_1_bss_3418 + lbl_1_bss_3410 / 30.0f) / 10.0f));
    return 0;
}

void fn_1_1B2B8(void)
{
    int i;

    if (lbl_1_bss_B8 != NULL) {
        switch (lbl_1_bss_3420) {
            case 0:
                if (lbl_1_bss_F0->pos.x > lbl_1_data_18E0[0].x - 150.0f) {
                    fn_1_49D0(lbl_1_bss_B8);
                    if (lbl_1_bss_B8->mgPlayer->actor->colGroundAttr & 0x407f) {
                        fn_1_45B0(lbl_1_bss_B8, 0x2000);
                        MgPlayerComStkOn(lbl_1_bss_B8->mgPlayer);
                        fn_1_EA08(0);
                        fn_1_1BF4();
                        lbl_1_bss_3420 = 1;
                    }
                }
                break;
            case 1:
                fn_1_665C(lbl_1_bss_B8, 1);
                if (MgPlayerVecChase(lbl_1_bss_B8->mgPlayer, lbl_1_data_18E0, 5.0f, 5.0f) != 0) {
                    MgPlayerModeSet((MGPLAYER *)lbl_1_bss_B8, 0);
                    lbl_1_bss_B8->angle = 90.0f;
                    MgActorRotYSet(lbl_1_bss_B8->mgPlayer->actor, lbl_1_bss_B8->angle);
                    fn_1_F5BC();
                    lbl_1_bss_3420 = 2;
                }
                break;
            case 2:
                if (fn_1_1F70() != 0) {
                    fn_1_4C84(&lbl_1_data_18E0[1]);
                    for (i = 1; i < 4; i++) {
                        lbl_1_bss_C4[i]->angle = 0.0f;
                        MgActorRotYSet(lbl_1_bss_C4[i]->mgPlayer->actor, lbl_1_bss_C4[i]->angle);
                        Hu3DModelRotSet(lbl_1_bss_C4[i]->mgPlayer->actor->mdlId, 0.0f, lbl_1_bss_C4[i]->angle, 0.0f);
                        fn_1_665C(lbl_1_bss_C4[i], 0);
                    }
                    fn_1_1BF4();
                    lbl_1_bss_3410 = 0.0f;
                    lbl_1_bss_340C = 0.0f;
                    lbl_1_bss_3408 = 0.0f;
                    lbl_1_bss_341C = 0;
                    lbl_1_bss_3416 = 0;
                    lbl_1_bss_3420 = 3;
                }
                break;
            case 3:
                if (lbl_1_bss_341C++ == 240) {
                    lbl_1_bss_341C = 0;
                    lbl_1_bss_3420 = 4;
                }
                break;
            case 4:
                for (i = 1; i < 4; i++) {
                    MgPlayerVecChase(lbl_1_bss_C4[i]->mgPlayer, &lbl_1_data_1910[i], 5.0f, 5.0f);
                }
                if (lbl_1_bss_341C++ == 15) {
                    WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 30);
                    lbl_1_bss_3420 = 5;
                }
                break;
            case 5:
                if (WipeCheck()) {
                    for (i = 1; i < 4; i++) {
                        MgPlayerVecChase(lbl_1_bss_C4[i]->mgPlayer, &lbl_1_data_1910[i], 5.0f, 5.0f);
                    }
                } else {
                    for (i = 1; i < 4; i++) {
                        MgPlayerPosSet(lbl_1_bss_C4[i]->mgPlayer, &lbl_1_data_1910[i]);
                        lbl_1_bss_C4[i]->angle = 180.0f;
                        MgActorRotYSet(lbl_1_bss_C4[i]->mgPlayer->actor, lbl_1_bss_C4[i]->angle);
                        Hu3DModelRotSet(lbl_1_bss_C4[i]->mgPlayer->actor->mdlId, 0.0f, lbl_1_bss_C4[i]->angle, 0.0f);
                        MgPlayerModeSet(lbl_1_bss_C4[i]->mgPlayer, 10);
                        fn_1_665C(lbl_1_bss_C4[i], 17);
                        CharModelAttrSet(lbl_1_bss_C4[i]->charNo, HU3D_MOTATTR_PAUSE);
                        CharMotionTimeSet(lbl_1_bss_C4[i]->charNo, 0.0f);
                    }
                    lbl_1_bss_1AA = 5;
                    fn_1_36E4(1);
                    omCameraViewSet(&lbl_1_data_18C4);
                    fn_1_EACC();
                    fn_1_F370(0x240014, 0);
                    fn_1_1B40(1, fn_1_1C53C);
                    fn_1_1E1C(0x25000e, 1);
                    lbl_1_bss_3418 = 0;
                    WipeCreate(WIPE_MODE_IN, WIPE_TYPE_NORMAL, 30);
                    lbl_1_bss_3420 = 6;
                }
                break;
            case 6:
                HuPrcVSleep();
                MgPlayerDespawn(lbl_1_bss_C4[1]->mgPlayer);
                MgPlayerDespawn(lbl_1_bss_C4[2]->mgPlayer);
                MgPlayerDespawn(lbl_1_bss_C4[3]->mgPlayer);
                if (WipeCheck()) {
                    for (i = 1; i < 4; i++) {
                        CharModelAttrSet(lbl_1_bss_C4[i]->charNo, HU3D_MOTATTR_PAUSE);
                        CharMotionTimeSet(lbl_1_bss_C4[i]->charNo, 0.0f);
                    }
                } else {
                    lbl_1_bss_3420 = 110;
                }
                break;
            case 110:
                if (fn_1_1C880() == 0 && lbl_1_bss_3418 == 10) {
                    fn_1_1E1C(lbl_1_bss_3414 + 0x25000f, 1);
                    fn_1_FE94(1);
                    lbl_1_bss_341C = 0;
                    fn_1_F370(0x24000c, 0);
                    lbl_1_bss_3420++;
                }
                break;
            case 111:
                if (fn_1_1C880() == 0) {
                    if (lbl_1_bss_341C++ == 20) {
                        fn_1_F148();
                        lbl_1_bss_3420 = 120;
                    }
                }
                break;
            case 120:
                if (fn_1_1C880() == 0) {
                    lbl_1_bss_3418 = fn_1_F138();
                    if (lbl_1_bss_3418 == 0) {
                        fn_1_F188();
                        fn_1_F370(0x24000e, 0);
                        fn_1_FE94(0);
                        lbl_1_bss_341C = 0;
                        lbl_1_bss_3420 = 140;
                        HuAudFXPlay(1342);
                        fn_1_1BF4();
                    }
                }
                break;
            case 130:
                if (fn_1_1C880() == 0) {
                    fn_1_F188();
                    fn_1_FE94(0);
                    fn_1_F370(0x24000d, 0);
                    fn_1_1BF4();
                    for (i = 1; i < 4; i++) {
                        CharFXPlay(lbl_1_bss_C4[i]->charNo, 579);
                    }
                    HuAudFXPlay(1341);
                    lbl_1_bss_3420++;
                }
                break;
            case 131:
                fn_1_1C880();
                break;
            case 140:
                if (fn_1_1C880() == 0) {
                    if (lbl_1_bss_341C++ == 180) {
                    }
                }
                break;
            case 150:
                fn_1_1BF4();
                fn_1_F188();
                fn_1_FE94(0);
                for (i = 1; i < 4; i++) {
                    MgPlayerModeSet(lbl_1_bss_C4[i]->mgPlayer, 0);
                    fn_1_665C(lbl_1_bss_C4[i], 0);
                    CharModelAttrReset(lbl_1_bss_C4[i]->charNo, HU3D_MOTATTR_PAUSE);
                    CharModelAttrSet(lbl_1_bss_C4[i]->charNo, HU3D_MOTATTR_LOOP);
                    lbl_1_bss_C4[i]->angle = 90.0f;
                    MgActorRotYSet(lbl_1_bss_C4[i]->mgPlayer->actor, lbl_1_bss_C4[i]->angle);
                    Hu3DModelRotSet(lbl_1_bss_C4[i]->mgPlayer->actor->mdlId, 0.0f, lbl_1_bss_C4[i]->angle, 0.0f);
                }
                Hu3DModelAttrReset(lbl_1_bss_35FA, HU3D_MOTATTR_PAUSE);
                Hu3DModelAttrReset(lbl_1_bss_35FA, HU3D_MOTATTR_LOOP);
                Hu3DModelAttrReset(lbl_1_bss_35F8, HU3D_MOTATTR_PAUSE);
                Hu3DModelAttrReset(lbl_1_bss_35F8, HU3D_MOTATTR_LOOP);
                Hu3DMotionTimeSet(lbl_1_bss_35F8, 0.0f);
                Hu3DMotionSpeedSet(lbl_1_bss_35F8, 1.0f);
                HuAudFXPlay(1363);
                lbl_1_bss_341C = 0;
                lbl_1_bss_3420++;
                break;
            case 151:
                if (lbl_1_bss_341C == 75) {
                    HuAudFXPlay(926);
                }
                for (i = 0; i < 16; i++) {
                    if (lbl_1_bss_341C >= 45 && lbl_1_bss_341C < 75) {
                        lbl_1_bss_3404 = 1;
                        Hu3DModelAttrSet(lbl_1_bss_35C4[i], HU3D_MOTATTR_PAUSE);
                    }
                    if (lbl_1_bss_341C >= 75 && lbl_1_bss_341C < 135) {
                        lbl_1_bss_3404 = 2;
                        Hu3DModelTPLvlSet(lbl_1_bss_35C4[i], 1.0f - (float)(u32)(lbl_1_bss_341C - 75) / 60.0f);
                    }
                    if (lbl_1_bss_341C == 135) {
                        Hu3DModelScaleSet(lbl_1_bss_35C4[i], 0.0f, 0.0f, 0.0f);
                    }
                }
                if (lbl_1_bss_341C == 135) {
                    HuAudFXPlay(1343);
                }
                if (lbl_1_bss_341C++ == 195) {
                    WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 30);
                    lbl_1_bss_3420++;
                }
                break;
            case 152:
                if (!WipeCheck()) {
                    fn_1_1C7D4();
                    WipeCreate(WIPE_MODE_IN, WIPE_TYPE_NORMAL, 30);
                    lbl_1_bss_3420++;
                }
                break;
            case 153:
                if (!WipeCheck()) {
                    MgPlayerComStkOff(lbl_1_bss_B8->mgPlayer);
                    lbl_1_bss_3422 = 2;
                    lbl_1_bss_3420 = 0;
                    fn_1_18880(lbl_1_bss_3422);
                }
                break;
        }
    }
}

void fn_1_1C53C(HUMC_RESPONSE *resp)
{
    int i;
    int temp;

    temp = (HuMCMicGet() == 2) ? 0 : 1;
    switch (lbl_1_bss_3420) {
        case 110:
            if (*resp->itemP == temp) {
                for (i = 1; i < 4; i++) {
                    lbl_1_bss_3418 == 0;
                    lbl_1_bss_C4[i]->angle = 45.0f;
                    MgActorRotYSet(lbl_1_bss_C4[i]->mgPlayer->actor, lbl_1_bss_C4[i]->angle);
                    CharFXPlay(lbl_1_bss_C4[i]->charNo, 593);
                }
                if (0.0f == lbl_1_bss_3408) {
                    fn_1_F0B8();
                    lbl_1_bss_3418++;
                }
                lbl_1_bss_3408 = 60.0f;
            }
            break;
        case 140:
            if (*resp->itemP == temp) {
                for (i = 1; i < 4; i++) {
                    CharFXPlay(lbl_1_bss_C4[i]->charNo, 593);
                }
                if (lbl_1_bss_3418 < 10) {
                    lbl_1_bss_3418++;
                }
            }
            break;
        case 120:
            if (HuMCMicGet() == 2) {
                if (*resp->itemP == 0) {
                    lbl_1_bss_3420 = 130;
                }
            } else if (*resp->itemP == lbl_1_bss_3414 + 2) {
                lbl_1_bss_3420 = 130;
            }
            break;
    }
}

void fn_1_1C7B4(void)
{
    fn_1_1F94();
}

void fn_1_1C7D4(void)
{
    int i;

    fn_1_1FD4();
    fn_1_EA08(1);
    for (i = 1; i < 4; i++) {
        MgPlayerDespawn(lbl_1_bss_C4[i]->mgPlayer);
        fn_1_45B0(lbl_1_bss_C4[i], 0x2000);
        Hu3DModelAttrSet(lbl_1_bss_C4[i]->mgPlayer->actor->mdlId, HU3D_ATTR_DISPOFF);
    }
    fn_1_F598();
}

BOOL fn_1_1C880(void)
{
    int i;
    int temp;
    int temp2;
    int temp3;
    float value;

    temp2 = (int)lbl_1_bss_3408;
    temp3 = (int)lbl_1_bss_3410;
    if (0.0f != lbl_1_bss_3408) {
        if (lbl_1_bss_3420 != 130 && lbl_1_bss_3420 != 131) {
            lbl_1_bss_3408 = 60.0f;
        } else {
            lbl_1_bss_3408 = 5.0f;
        }
        lbl_1_bss_340C += 60.0f / lbl_1_bss_3408;
        if (lbl_1_bss_340C > 180.0f) {
            lbl_1_bss_340C -= 180.0f;
        }
        lbl_1_bss_3410 += 60.0f / lbl_1_bss_3408;
        if (temp3 < 30 && lbl_1_bss_3410 >= 30.0f) {
            if (lbl_1_bss_3416 % 2 != 0) {
                temp = 1359;
            } else {
                temp = 1360;
            }
            HuAudFXPlay(temp);
        }
        if (lbl_1_bss_3410 > 60.0f) {
            lbl_1_bss_3410 -= 60.0f;
            lbl_1_bss_3416++;
            if (lbl_1_bss_3420 == 110) {
                lbl_1_bss_3408 = 0.0f;
            }
        }
        value = 6.0f * ((float)lbl_1_bss_3416 + lbl_1_bss_3410 / 60.0f) / 43.0f;
        value -= (float)(int)value;
        value = (value < 0.5) ? 2.0f * value : 1.0 - 2.0 * (value - 0.5);
        value *= value * (value * (value * (value * (value * (value * value)))));
        Hu3DMotionTimeSet(lbl_1_bss_35F8, 30.0f * value);
        for (i = 1; i < 4; i++) {
            CharModelAttrSet(lbl_1_bss_C4[i]->charNo, HU3D_MOTATTR_PAUSE);
            CharMotionTimeSet(lbl_1_bss_C4[i]->charNo, lbl_1_bss_3410);
            Hu3DMotionTimeSet(lbl_1_bss_3600[i - 1], lbl_1_bss_3410);
        }
        Hu3DMotionTimeSet(lbl_1_bss_35FC, lbl_1_bss_340C);
    } else {
        for (i = 1; i < 4; i++) {
            CharModelAttrSet(lbl_1_bss_C4[i]->charNo, HU3D_MOTATTR_PAUSE);
            CharMotionTimeSet(lbl_1_bss_C4[i]->charNo, 0.0f);
        }
    }
    if (lbl_1_bss_3416 >= 30) {
        lbl_1_bss_3420 = 150;
        Hu3DMotionSpeedSet(lbl_1_bss_35FC, 60.0f / (float)temp2);
        return 1;
    } else {
        return 0;
    }
}
