/* Map 1 and its two events (0x120E0-0x15B9C) */
/* Retail keeps include/math.h out of this file: its .rodata has no sqrtf statics. */
#define _MATH_H
/* game/frand.h stays out: retail calls frandmod and rand8 unprototyped here */
#define _GAME_FRAND_H
#define M_PI 3.141592653589793
double sin(double x);
double cos(double x);
#include "REL/mikeactdll.h"
#include "string.h"

#include "datadir_enum.h"
#include "messdir_enum.h"

u32 frand(void);

s32 fn_1_13C2C(void);
void fn_1_15328(HU3D_PARTICLE *particle);
void fn_1_15610(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx);

s16 lbl_1_bss_33FC;
ANIMDATA *lbl_1_bss_33F8;
HUSPR_GROUPID lbl_1_bss_33F6;
HU3D_MODELID lbl_1_bss_33F4; /* hole of the enemies */
HU3D_MODELID lbl_1_bss_33F2; /* broken hole */
HU3D_MODELID lbl_1_bss_33F0; /* dust of a fast player */
HU3D_MODELID lbl_1_bss_33EE; /* hit effect */
s16 lbl_1_bss_33EC;
s16 lbl_1_bss_33EA; /* event of the map */
s16 lbl_1_bss_33E8; /* step of the event */
u32 lbl_1_bss_33E4;
s16 lbl_1_bss_33E0; /* words heard */
s16 lbl_1_bss_33DE; /* the word to say, 0 to 2 */
s16 lbl_1_bss_33DC;
float lbl_1_bss_33D8;
HU3D_MODELID lbl_1_bss_33D4;
float lbl_1_bss_33D0;
HU3D_MODELID lbl_1_bss_33CC;
HU3D_MODELID lbl_1_bss_33CA;
s16 lbl_1_bss_33C8;
MGACTOR *lbl_1_bss_33C4; /* the ball that chases the players */
s32 lbl_1_bss_33C0;

/* .data 0xC68 */
HuVecF lbl_1_data_C68 = { 0.0f, 5000.0f, 0.0f };
HuVecF lbl_1_data_C74 = { 0.1f, -1.0f, -0.4f };
GXColor lbl_1_data_C80 = { 255, 255, 255, 255 };
HuVecF lbl_1_data_C84[8] = {
    { 21450.0f, 0.0f, -300.0f }, { 22450.0f, 0.0f, -300.0f }, { 21450.0f, 0.0f, 300.0f }, { 26050.0f, 0.0f, 300.0f },
    { 39850.0f, 0.0f, -300.0f }, { 41050.0f, 0.0f, 0.0f }, { 39850.0f, 0.0f, 300.0f }, { 47350.0f, 0.0f, 0.0f },
};
HuVecF lbl_1_data_CE4[1] = { { 29150.0f, 0.0f, 0.0f } };
HuVecF lbl_1_data_CF0[8] = {
    { 4000.0f, 0.0f, 0.0f }, { 5900.0f, 0.0f, -300.0f }, { 5900.0f, 0.0f, 300.0f }, { 22600.0f, 0.0f, 0.0f },
    { 28000.0f, 0.0f, -300.0f }, { 30800.0f, 0.0f, -300.0f }, { 30800.0f, 0.0f, 300.0f }, { 40900.0f, 0.0f, 300.0f },
};
HuVecF lbl_1_data_D50 = { 10350.0f, 150.0f, 0.0f };
MGACTOR_PARAM lbl_1_data_D5C = { 10.0f, 149.0f, 101, 5, fn_1_12380, 0, 0, NULL };
HuVecF lbl_1_data_D7C[5] = {
    { 7350.0f, 0.0f, 0.0f }, { 8650.0f, 0.0f, 0.0f }, { 20350.0f, 0.0f, -300.0f }, { 23850.0f, 0.0f, 0.0f }, { 46950.0f, 0.0f, 0.0f },
};
MGACTOR_PARAM lbl_1_data_DB8 = { 100.0f, 160.0f, 13, 5, fn_1_12388, 0x20, 0, NULL };
HuVecF lbl_1_data_DD8[10] = {
    { 25450.0f, 0.0f, 0.0f }, { 25750.0f, 0.0f, 0.0f }, { 26050.0f, 0.0f, 0.0f }, { 32550.0f, 0.0f, -300.0f }, { 30650.0f, 0.0f, 0.0f },
    { 30950.0f, 0.0f, 0.0f }, { 31750.0f, 0.0f, 0.0f }, { 32550.0f, 0.0f, 300.0f }, { 38150.0f, 0.0f, 0.0f }, { 38450.0f, 0.0f, 0.0f },
};
MGACTOR_PARAM lbl_1_data_E50 = { 2000.0f, 149.9f, 12, 5, fn_1_12390, 0x20, 0, NULL };
HuVecF lbl_1_data_E70[9] = {
    { 20050.0f, 0.0f, 0.0f }, { 21150.0f, 0.0f, 0.0f }, { 20850.0f, 0.0f, 300.0f }, { 24150.0f, 0.0f, 300.0f }, { 28050.0f, 0.0f, 300.0f },
    { 36950.0f, 0.0f, -300.0f }, { 35650.0f, 0.0f, 0.0f }, { 36950.0f, 0.0f, 0.0f }, { 35650.0f, 0.0f, 300.0f },
};
MGACTOR_PARAM lbl_1_data_EDC = { 80.0f, 50.0f, 102, 5, fn_1_124FC, 0x22, 0, NULL };
HuVecF lbl_1_data_EFC[4] = { { 17950.0f, 0.0f, 0.0f }, { 33450.0f, 0.0f, 0.0f }, { 34550.0f, 0.0f, 0.0f }, { 43350.0f, 0.0f, 0.0f } };
HuVecF lbl_1_data_F2C[6] = {
    { 2130.0f, 150.0f, -750.0f }, { 13000.0f, 530.0f, -850.0f }, { 17000.0f, 180.0f, -600.0f },
    { 22200.0f, 100.0f, -700.0f }, { 47300.0f, 100.0f, -700.0f }, { 50100.0f, 100.0f, -600.0f },
};
HuVecF lbl_1_data_F74 = { 45400.0f, 0.0f, 0.0f };
HuVecF lbl_1_data_F80 = { 44850.0f, -18.5f, -300.0f };
OM_CAMERA_VIEW lbl_1_data_F8C = { { 10140.0f, 302.18f, 148.0f }, { -21.62f, -50.0f, 0.0f }, 3350.0f };
HuVecF lbl_1_data_FA8[4] = { { 9700.0f, 0.0f, 0.0f }, { 9600.0f, 0.0f, -300.0f }, { 9800.0f, 0.0f, -300.0f }, { 10000.0f, 0.0f, -300.0f } };
HuVecF lbl_1_data_FD8[4] = { { 9950.0f, 0.0f, 0.0f }, { 10150.0f, 0.0f, -300.0f }, { 10150.0f, 0.0f, 0.0f }, { 10150.0f, 0.0f, 300.0f } };

BOOL fn_1_120E0(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b)
{
    return FALSE;
}

/* The players' correction hook of map 1 */
int fn_1_120E8(MGACTOR *actorP, int param)
{
    MIKE_PLAYER *playerP;
    HuVecF pos;
    HuVecF hitPos;
    HU3D_MODELID mdlId;
    s16 blockNo;
    OMOBJ *obj;

    if (actorP->param < 10) {
        playerP = lbl_1_bss_C4[actorP->param];
        if (actorP->colGroundAttr & 4) {
            if (!fn_1_45D8(playerP, 0x800)) {
                CharModelStepSet(playerP->charNo, 4);
                fn_1_45B0(playerP, 0x800);
            }
            if (lbl_1_bss_30 > playerP->dustTime + 30 && playerP->speed > 5.5f) {
                playerP->dustTime = lbl_1_bss_30;
                MgActorPosGet(actorP, &pos);
                mdlId = Hu3DModelLinkDieCreate(lbl_1_bss_33F0);
                Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
                Hu3DModelAttrReset(mdlId, HU3D_MOTATTR_PAUSE);
                Hu3DModelPosSetV(mdlId, &pos);
                Hu3DModelAttrSet(mdlId, HU3D_ATTR_DIE);
                Hu3DModelLayerSet(mdlId, 7);
            }
        } else if (fn_1_45D8(playerP, 0x800)) {
            CharModelStepSet(playerP->charNo, 0);
            fn_1_45C4(playerP, 0x800);
        }
        if ((actorP->colGroundAttr & 0x210) && fn_1_45D8(playerP, MIKE_PLAYER_INV)) {
            blockNo = fn_1_1110C(actorP->colMesh);
            if (blockNo != -1) {
                fn_1_10FB4(blockNo);
                Hu3DModelAttrReset(lbl_1_bss_1B8[blockNo].mdlId, HU3D_MOTATTR_PAUSE);
                obj = omAddObjEx(lbl_1_bss_6C, 0x2300, 0, 0, OM_GRP_NONE, fn_1_12690);
                obj->work[0] = blockNo;
                Hu3DModelPosGet(lbl_1_bss_1B8[blockNo].mdlId, &pos);
                MgActorPosGet(actorP, &hitPos);
                if (pos.x - hitPos.x > 0.0f) {
                    hitPos.x += 50.0f;
                } else {
                    hitPos.x -= 50.0f;
                }
                fn_1_30A0(&hitPos, 1351);
                fn_1_1277C(&hitPos);
            }
        }
    }
}

BOOL fn_1_12380(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b)
{
    return FALSE;
}

BOOL fn_1_12388(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b)
{
    return FALSE;
}

BOOL fn_1_12390(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b)
{
    s16 blockNo;
    HuVecF pos;
    OMOBJ *obj;

    if (b->paramB >= 0 && b->paramB < MIKE_PLAYER_MAX) {
        if (fn_1_45D8(lbl_1_bss_C4[b->paramB], MIKE_PLAYER_INV)) {
            blockNo = fn_1_1106C(a->paramA);
            if (blockNo != -1) {
                fn_1_10FB4(blockNo);
                Hu3DModelAttrReset(lbl_1_bss_1B8[blockNo].mdlId, HU3D_MOTATTR_PAUSE);
                obj = omAddObjEx(lbl_1_bss_6C, 0x2300, 0, 0, OM_GRP_NONE, fn_1_12690);
                obj->work[0] = blockNo;
                PSVECSubtract(&a->point, &b->point, &pos);
                pos.y = 0.0f;
                pos.z = 0.0f;
                PSVECScale(&pos, &pos, 0.5f);
                PSVECAdd(&b->point, &pos, &pos);
                fn_1_30A0(&pos, 1350);
                fn_1_1277C(&pos);
            }
        }
    }
    return FALSE;
}

BOOL fn_1_124FC(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b)
{
    HuVecF playerPos;
    HuVecF pos;
    s16 blockNo;

    if (b->paramB >= 0 && b->paramB < MIKE_PLAYER_MAX) {
        blockNo = fn_1_1106C(a->paramA);
        if (lbl_1_bss_1B8[blockNo].hit) {
            return FALSE;
        }
        if (fn_1_45D8(lbl_1_bss_C4[b->paramB], MIKE_PLAYER_INV)) {
            lbl_1_bss_1B8[blockNo].hit = 1;
            MgActorPosGet(lbl_1_bss_1B8[blockNo].actor, &pos);
            MgActorPosGet(lbl_1_bss_C4[b->paramB]->mgPlayer->actor, &playerPos);
            lbl_1_bss_1B8[blockNo].param = lbl_1_bss_C4[b->paramB]->angle;
        } else {
            fn_1_4A70(lbl_1_bss_C4[b->paramB]);
            lbl_1_bss_1B8[blockNo].hit = 2;
        }
    }
    return FALSE;
}

/* A broken object: waits, blinks and goes away. work[0] object, work[1] mode, work[2] time */
void fn_1_12690(OMOBJ *obj)
{
    HU3D_MODELID mdlId;

    switch (obj->work[1]) {
        case 0:
            obj->work[2]++;
            if (obj->work[2] == 30) {
                obj->work[1] = 1;
                obj->work[2] = 0;
            }
            break;
        case 1:
            obj->work[2]++;
            mdlId = lbl_1_bss_1B8[obj->work[0]].mdlId;
            if (obj->work[2] & 1) {
                Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
            } else {
                Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
            }
            if (obj->work[2] == 30) {
                fn_1_10E64(obj->work[0]);
                omDelObjEx(HuPrcCurrentGet(), obj);
            }
            break;
    }
}

void fn_1_1277C(HuVecF *pos)
{
    HU3D_MODELID mdlId = Hu3DModelLinkDieCreate(lbl_1_bss_33EE);
    Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrReset(mdlId, HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrSet(mdlId, HU3D_ATTR_DIE);
    Hu3DModelAttrSet(mdlId, HU3D_ATTR_ZCMP_OFF);
    Hu3DModelLayerSet(mdlId, 7);
    Hu3DModelPosSetV(mdlId, pos);
}

#define MIKE_MODEL_READ(file) Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mikeact, file), HU_MEMNUM_OVL, HEAP_MODEL))

void fn_1_12804(void)
{
    HU3D_MODELID mdlId;
    HU3D_MODELID baseMdlId;
    HU3D_MODELID mapMdlId;
    HU3D_MODELID baseMapMdlId;
    int i;

    lbl_1_bss_33FC = Hu3DGLightCreateV(&lbl_1_data_C68, &lbl_1_data_C74, &lbl_1_data_C80);
    Hu3DGLightStaticSet(lbl_1_bss_33FC, TRUE);
    Hu3DGLightInfinitytSet(lbl_1_bss_33FC);
    fn_1_111A8(lbl_1_data_C84, 8);
    fn_1_11690(lbl_1_data_CE4, 1);
    for (i = 0; i < 8; i++) {
        if (i == 0) {
            baseMdlId = MIKE_MODEL_READ(38);
            baseMapMdlId = MIKE_MODEL_READ(39);
            mdlId = baseMdlId;
            mapMdlId = baseMapMdlId;
        } else {
            mdlId = Hu3DModelLink(baseMdlId);
            mapMdlId = Hu3DModelLink(baseMapMdlId);
        }
        Hu3DModelLayerSet(mdlId, 6);
        fn_1_10AE0(mdlId, mapMdlId, &lbl_1_data_CF0[i]);
    }
    for (i = 0; i < 5; i++) {
        if (i == 0) {
            baseMdlId = MIKE_MODEL_READ(7);
            mdlId = baseMdlId;
        } else {
            mdlId = Hu3DModelLink(baseMdlId);
        }
        Hu3DModelPosSet(mdlId, lbl_1_data_D7C[i].x - 240.0f, lbl_1_data_D7C[i].y, lbl_1_data_D7C[i].z);
        fn_1_107EC(mdlId);
    }
    for (i = 0; i < 4; i++) {
        if (i == 0) {
            baseMdlId = MIKE_MODEL_READ(36);
            baseMapMdlId = MIKE_MODEL_READ(37);
            mdlId = baseMdlId;
            mapMdlId = baseMapMdlId;
        } else {
            mdlId = Hu3DModelLink(baseMdlId);
            mapMdlId = Hu3DModelLink(baseMapMdlId);
        }
        Hu3DModelShadowMapSet(mdlId);
        Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_PAUSE);
        Hu3DModelLayerSet(mdlId, 6);
        fn_1_10AE0(mdlId, mapMdlId, &lbl_1_data_EFC[i]);
    }
    mdlId = MIKE_MODEL_READ(28);
    Hu3DModelLayerSet(mdlId, 4);
    lbl_1_bss_33C8 = fn_1_10CFC(mdlId, &lbl_1_data_D50);
    mdlId = MIKE_MODEL_READ(30);
    lbl_1_bss_33EC = fn_1_107EC(mdlId);
    mdlId = MIKE_MODEL_READ(33);
    Hu3DModelShadowMapSet(mdlId);
    fn_1_10CFC(mdlId, &lbl_1_data_F74);
    lbl_1_bss_33D4 = mdlId;
    lbl_1_bss_33D0 = 315.0f;
    Hu3DModelRotSet(mdlId, 0.0f, lbl_1_bss_33D0, 0.0f);
    mdlId = MIKE_MODEL_READ(34);
    Hu3DModelShadowMapSet(mdlId);
    mapMdlId = MIKE_MODEL_READ(35);
    lbl_1_bss_33DC = fn_1_10AE0(mdlId, mapMdlId, &lbl_1_data_F80);
    lbl_1_bss_33D8 = 0.0f;
    lbl_1_bss_33F8 = HuSprAnimRead(HuDataSelHeapReadNum(DATANUM(DATA_effect, 2), HU_MEMNUM_OVL, HEAP_MODEL));
    HuSprAnimLock(lbl_1_bss_33F8);
    lbl_1_bss_33F0 = MIKE_MODEL_READ(40);
    Hu3DModelAttrSet(lbl_1_bss_33F0, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(lbl_1_bss_33F0, HU3D_MOTATTR_PAUSE);
    lbl_1_bss_33EE = MIKE_MODEL_READ(3);
    Hu3DModelAttrSet(lbl_1_bss_33EE, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(lbl_1_bss_33EE, HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrSet(lbl_1_bss_33EE, HU3D_ATTR_ZCMP_OFF);
    lbl_1_bss_33CC = MIKE_MODEL_READ(31);
    Hu3DModelAttrSet(lbl_1_bss_33CC, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(lbl_1_bss_33CC, HU3D_MOTATTR_PAUSE);
    Hu3DModelLayerSet(lbl_1_bss_33CC, 7);
    Hu3DModelAttrSet(lbl_1_bss_33CC, HU3D_MOTATTR_LOOP);
    Hu3DMotionStartEndSet(lbl_1_bss_33CC, 0.0f, 45.0f);
    lbl_1_bss_33CA = Hu3DModelDieCreate(HuDataSelHeapReadNum(DATANUM(DATA_mikeact, 32), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelAttrSet(lbl_1_bss_33CA, HU3D_ATTR_DIE);
    Hu3DModelAttrSet(lbl_1_bss_33CA, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(lbl_1_bss_33CA, HU3D_MOTATTR_PAUSE);
    Hu3DModelLayerSet(lbl_1_bss_33CA, 7);
    lbl_1_bss_33EA = 0;
    lbl_1_bss_33E8 = 0;
    fn_1_300(fn_1_13A8C);
    fn_1_310(fn_1_13AD8);
}

void fn_1_12E48(void)
{
    int i;
    HU3D_MODELID mdlId;
    HU3D_MODELID baseMdlId;
    MGACTOR *actorP;
    COL_ATTRPARAM param;

    mdlId = MIKE_MODEL_READ(0);
    Hu3DModelScaleSet(mdlId, 0.1f, 0.1f, 0.1f);
    Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
    lbl_1_bss_33C4 = MgActorCreate(&lbl_1_data_D5C, mdlId);
    MgActorPosSet(lbl_1_bss_33C4, &lbl_1_data_D50);
    MgActorColMaskSet(lbl_1_bss_33C4, 4);
    for (i = 0; i < 10; i++) {
        if (i == 0) {
            baseMdlId = MIKE_MODEL_READ(24);
            Hu3DModelAttrSet(baseMdlId, HU3D_MOTATTR_PAUSE);
            mdlId = baseMdlId;
        } else {
            mdlId = Hu3DModelLink(baseMdlId);
        }
        Hu3DModelLayerSet(mdlId, 7);
        actorP = MgActorCreate(&lbl_1_data_E50, mdlId);
        MgActorColMaskSet(actorP, 4);
        fn_1_1092C(actorP, &lbl_1_data_DD8[i]);
    }
    for (i = 0; i < 5; i++) {
        if (i == 0) {
            baseMdlId = MIKE_MODEL_READ(25);
            Hu3DModelAttrSet(baseMdlId, HU3D_MOTATTR_PAUSE);
            mdlId = baseMdlId;
        } else {
            mdlId = Hu3DModelLink(baseMdlId);
        }
        Hu3DModelShadowMapSet(mdlId);
        Hu3DModelLayerSet(mdlId, 4);
        actorP = MgActorCreate(&lbl_1_data_DB8, mdlId);
        MgActorColMaskSet(actorP, 4);
        fn_1_1092C(actorP, &lbl_1_data_D7C[i]);
    }
    fn_1_1381C();
    for (i = 0; i < 6; i++) {
        mdlId = MIKE_MODEL_READ(41);
        fn_1_10CFC(mdlId, &lbl_1_data_F2C[i]);
        Hu3DModelLayerSet(mdlId, 6);
        Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
    }
    fn_1_4518(fn_1_120E0);
    fn_1_45A0((MGACTOR_CORRECT_HOOK)fn_1_120E8);
    lbl_1_bss_33DE = frandmod(3);
    lbl_1_bss_33F6 = fn_1_FC80(MESSNUM(MESS_MICGOSUPORT, 9) + lbl_1_bss_33DE);
    MgActorColAttrParamGet(&param, 1);
    param.yDeviate = 0.0f;
    param.speed = 1.0f;
    param.maxDot = 1.0f;
    MgActorColAttrParamSet(&param, 1);
    MgActorColAttrParamGet(&param, 4);
    param.speed = 0.4f;
    MgActorColAttrParamSet(&param, 4);
    MgActorColMapMaskSet(lbl_1_bss_33EC, 1);
}

/* An enemy that jumps out of the ground */
void fn_1_131A4(OMOBJ *obj)
{
    MIKE_ENEMY *enemyP = obj->data;
    HuVecF pos;
    HuVecF dir;
    int i;

    switch (enemyP->state) {
        case 0:
            for (i = 0; i < MIKE_PLAYER_MAX; i++) {
                if (!(lbl_1_bss_C4[i]->flag & MIKE_PLAYER_DEAD)) {
                    MgActorPosGet(lbl_1_bss_C4[i]->mgPlayer->actor, &pos);
                    PSVECSubtract(&pos, &enemyP->pos, &dir);
                    dir.y = 0.0f;
                    if (PSVECMag(&dir) < 600.0f) {
                        fn_1_30A0(&enemyP->pos, 1346);
                        fn_1_10E64(enemyP->blockNo);
                        enemyP->holeMdlId = Hu3DModelLink(lbl_1_bss_33F2);
                        Hu3DModelLayerSet(enemyP->holeMdlId, 6);
                        enemyP->blockNo = fn_1_10CFC(enemyP->holeMdlId, &enemyP->pos);
                        Hu3DModelShadowMapSet(enemyP->holeMdlId);
                        enemyP->effMdlId = fn_1_15818(&enemyP->pos);
                        enemyP->effTime = 0;
                        Hu3DModelAttrReset(enemyP->mdlId, HU3D_ATTR_DISPOFF);
                        Hu3DMotionSet(enemyP->mdlId, enemyP->motId[0]);
                        enemyP->actor = MgActorCreate(&lbl_1_data_EDC, enemyP->mdlId);
                        enemyP->actor->gravity = 0.0f;
                        MgActorColMaskSet(enemyP->actor, 4);
                        enemyP->actorBlockNo = fn_1_1092C(enemyP->actor, &enemyP->pos);
                        pos = enemyP->pos;
                        pos.y += enemyP->ofsY;
                        Hu3DModelPosSetV(enemyP->mdlId, &pos);
                        enemyP->state = 1;
                        break;
                    }
                }
            }
            break;
        case 1:
            if (enemyP->ofsY < -30.0f) {
                enemyP->ofsY += 7.0f;
                pos = enemyP->pos;
                pos.y += enemyP->ofsY;
                MgActorPosSet(enemyP->actor, &pos);
            } else if (Hu3DMotionEndCheck(enemyP->mdlId)) {
                Hu3DMotionSet(enemyP->mdlId, enemyP->motId[1]);
                Hu3DModelAttrSet(enemyP->mdlId, HU3D_MOTATTR_LOOP);
                enemyP->state = 2;
            }
            break;
        case 2:
            if (lbl_1_bss_1B8[enemyP->actorBlockNo].hit) {
                Hu3DModelAttrReset(enemyP->holeMdlId, HU3D_MOTATTR_PAUSE);
                if (lbl_1_bss_1B8[enemyP->actorBlockNo].hit == 1) {
                    fn_1_30A0(&enemyP->pos, 1352);
                    enemyP->state = 3;
                    Hu3DModelShadowSet(enemyP->mdlId);
                } else if (lbl_1_bss_1B8[enemyP->actorBlockNo].hit == 2) {
                    enemyP->state = 4;
                    Hu3DMotionSet(enemyP->mdlId, enemyP->motId[0]);
                    Hu3DMotionTimeSet(enemyP->mdlId, 19.0f);
                    Hu3DModelAttrReset(enemyP->mdlId, HU3D_MOTATTR_LOOP);
                    Hu3DModelAttrSet(enemyP->mdlId, HU3D_MOTATTR_REV);
                }
            }
            break;
        case 3:
            enemyP->pos.x += 40.0 * sin(M_PI * lbl_1_bss_1B8[enemyP->actorBlockNo].param / 180.0);
            enemyP->pos.z += 40.0 * cos(M_PI * lbl_1_bss_1B8[enemyP->actorBlockNo].param / 180.0);
            enemyP->pos.y += 40.0f;
            MgActorPosSet(enemyP->actor, &enemyP->pos);
            if (enemyP->pos.y >= 1200.0f) {
                dir.y = 1.0f - 0.04f * ((enemyP->pos.y - 1200.0f) / 40.0f);
                if (dir.y <= 0.0f) {
                    dir.y = 0.0f;
                    enemyP->state = 6;
                }
                Hu3DModelScaleSet(lbl_1_bss_1B8[enemyP->actorBlockNo].mdlId, dir.y, dir.y, dir.y);
            }
            break;
        case 4:
            if (Hu3DMotionTimeGet(enemyP->mdlId) <= 10.0f) {
                if (enemyP->effMdlId == -1) {
                    enemyP->effMdlId = fn_1_15818(&enemyP->pos);
                    enemyP->effTime = 0;
                }
                if (enemyP->ofsY > -100.0f) {
                    enemyP->ofsY -= 7.0f;
                    pos = enemyP->pos;
                    pos.y += enemyP->ofsY;
                    MgActorPosSet(enemyP->actor, &pos);
                } else {
                    enemyP->state = 5;
                }
            }
            break;
        case 5:
            if (enemyP->effMdlId == -1) {
                enemyP->state = 6;
            }
            break;
        case 6:
            fn_1_10E64(enemyP->blockNo);
            fn_1_10E64(enemyP->actorBlockNo);
            omDelObjEx(HuPrcCurrentGet(), obj);
            break;
    }
    if (enemyP->effMdlId != -1) {
        enemyP->effTime++;
        if (enemyP->effTime == 40) {
            Hu3DModelKill(enemyP->effMdlId);
            enemyP->effMdlId = -1;
        }
    }
}

void fn_1_1381C(void)
{
    MIKE_ENEMY *enemyP;
    HU3D_MODELID mdlId;
    int i;
    OMOBJ *obj;

    lbl_1_bss_33F4 = MIKE_MODEL_READ(26);
    Hu3DModelAttrSet(lbl_1_bss_33F4, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(lbl_1_bss_33F4, HU3D_ATTR_NOCULL);
    lbl_1_bss_33F2 = MIKE_MODEL_READ(27);
    Hu3DModelAttrSet(lbl_1_bss_33F2, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(lbl_1_bss_33F2, HU3D_ATTR_NOCULL);
    Hu3DModelAttrSet(lbl_1_bss_33F2, HU3D_MOTATTR_PAUSE);
    for (i = 0; i < 9; i++) {
        obj = omAddObjEx(lbl_1_bss_6C, 0x1F00, 0, 0, OM_GRP_NONE, fn_1_131A4);
        obj->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(MIKE_ENEMY), HU_MEMNUM_OVL);
        enemyP = obj->data;
        memset(enemyP, 0, sizeof(MIKE_ENEMY));
        enemyP->effMdlId = -1;
        enemyP->pos = lbl_1_data_E70[i];
        mdlId = Hu3DModelLink(lbl_1_bss_33F4);
        Hu3DModelLayerSet(mdlId, 4);
        enemyP->holeMdlId = mdlId;
        enemyP->blockNo = fn_1_10CFC(mdlId, &enemyP->pos);
        mdlId = MIKE_MODEL_READ(42);
        Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(mdlId, HU3D_ATTR_NOCULL);
        Hu3DModelLayerSet(mdlId, 4);
        enemyP->ofsY = -100.0f;
        Hu3DModelPosSet(mdlId, enemyP->pos.x, enemyP->pos.y + enemyP->ofsY, enemyP->pos.z);
        enemyP->motId[0] = Hu3DJointMotion(mdlId, HuDataSelHeapReadNum(DATANUM(DATA_mikeact, 43), HU_MEMNUM_OVL, HEAP_MODEL));
        enemyP->motId[1] = Hu3DJointMotion(mdlId, HuDataSelHeapReadNum(DATANUM(DATA_mikeact, 44), HU_MEMNUM_OVL, HEAP_MODEL));
        enemyP->mdlId = mdlId;
    }
}

void fn_1_13A8C(void)
{
    switch (lbl_1_bss_33EA) {
        case 0:
            fn_1_13F40();
            break;
        case 1:
            fn_1_14C14();
            break;
    }
}

/* Rolls the ball */
void fn_1_13AD8(void)
{
    HuVecF rot;
    HuVecF pos;

    if (lbl_1_bss_33EA == 0 && lbl_1_bss_33E8 >= 10) {
        fn_1_10F38(lbl_1_bss_33C8, &rot);
        MgActorPosGet(lbl_1_bss_33C4, &pos);
        pos.y = 150.0f + pos.y;
        pos.z = 0.0f;
        fn_1_10F68(lbl_1_bss_33C8, &pos);
        Hu3DModelPosSetV(lbl_1_bss_1B8[lbl_1_bss_33C8].mdlId, &pos);
        pos.x -= rot.x;
        Hu3DModelRotGet(lbl_1_bss_1B8[lbl_1_bss_33C8].mdlId, &rot);
        rot.z -= 360.0 / (300.0 * M_PI) * pos.x;
        Hu3DModelRotSetV(lbl_1_bss_1B8[lbl_1_bss_33C8].mdlId, &rot);
    }
}

/* Moves the players and the ball; TRUE at the end of the slope */
s32 fn_1_13C2C(void)
{
    HuVecF ballPos;
    HuVecF pos;
    s16 speed;
    int i;

    speed = lbl_1_bss_33E0;
    if (speed == 0 && lbl_1_bss_33E8 >= 40) {
        speed = 1;
    }
    pos.x = pos.y = 0.0f;
    if (lbl_1_bss_33E8 == 30 || lbl_1_bss_33E8 == 31) {
        pos.z = 20.0f;
    } else {
        pos.z = 0.5f * speed;
    }
    for (i = 0; i < MIKE_PLAYER_MAX; i++) {
        MgActorPushSet(lbl_1_bss_C4[i]->mgPlayer->actor, &pos);
    }
    MgActorPosGet(lbl_1_bss_C4[2]->mgPlayer->actor, &pos);
    MgActorPosGet(lbl_1_bss_33C4, &ballPos);
    ballPos.x = 200.0f + pos.x;
    if (ballPos.x >= 15150.0) {
        ballPos.x = 15150.0f;
    }
    MgActorPosSetRaw(lbl_1_bss_33C4, &ballPos);
    Center.y = pos.y + (lbl_1_data_F8C.center.y - lbl_1_data_FD8[2].y);
    Center.x = pos.x + (lbl_1_data_F8C.center.x - lbl_1_data_FD8[2].x);
    if (lbl_1_bss_33E8 == 30 || lbl_1_bss_33E8 == 31) {
        Hu3DModelAttrReset(lbl_1_bss_33CC, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(lbl_1_bss_33CC, HU3D_MOTATTR_PAUSE);
        Hu3DModelPosSetV(lbl_1_bss_33CC, &ballPos);
    }
    if (ballPos.x >= 15050.0) {
        fn_1_3128(lbl_1_bss_33C0);
        lbl_1_bss_33E8 = 50;
        Hu3DMotionTimeSet(lbl_1_bss_33CC, 46.0f);
        Hu3DMotionStartEndSet(lbl_1_bss_33CC, 46.0f, 75.0f);
        Hu3DModelAttrReset(lbl_1_bss_33CC, HU3D_MOTATTR_LOOP);
        return 1;
    }
    return 0;
}

/* The first event: the players say words to push the ball */
void fn_1_13F40(void)
{
    HuVecF pos;
    int i;

    if (lbl_1_bss_B8 != NULL) {
        switch (lbl_1_bss_33E8) {
            case 0:
                if (lbl_1_bss_F0->pos.x > lbl_1_data_FA8[0].x - 150.0f) {
                    fn_1_49D0(lbl_1_bss_B8);
                    if (lbl_1_bss_B8->mgPlayer->actor->colGroundAttr & 0x407F) {
                        fn_1_45B0(lbl_1_bss_B8, MIKE_PLAYER_STOP);
                        MgPlayerComStkOn(lbl_1_bss_B8->mgPlayer);
                        fn_1_EA08(FALSE);
                        fn_1_1BF4();
                        lbl_1_bss_33E8 = 1;
                    }
                }
                break;
            case 1:
                fn_1_665C(lbl_1_bss_B8, 1);
                if (MgPlayerVecChase(lbl_1_bss_B8->mgPlayer, &lbl_1_data_FA8[0], 5.0f, 5.0f)) {
                    MgPlayerModeSet((MGPLAYER *)lbl_1_bss_B8, 0);
                    lbl_1_bss_B8->angle = 90.0f;
                    MgActorRotYSet(lbl_1_bss_B8->mgPlayer->actor, lbl_1_bss_B8->angle);
                    fn_1_F5BC();
                    lbl_1_bss_33E8 = 2;
                }
                break;
            case 2:
                if (fn_1_1F70()) {
                    fn_1_4C84(&lbl_1_data_FA8[1]);
                    fn_1_1BF4();
                    lbl_1_bss_33E4 = 0;
                    lbl_1_bss_33E8 = 3;
                }
                break;
            case 3:
                if (lbl_1_bss_33E4++ == 240) {
                    lbl_1_bss_33E4 = 0;
                    lbl_1_bss_33E8 = 4;
                }
                break;
            case 4:
                for (i = 1; i < MIKE_PLAYER_MAX; i++) {
                    MgPlayerVecChase(lbl_1_bss_C4[i]->mgPlayer, &lbl_1_data_FD8[i], 5.0f, 5.0f);
                }
                if (lbl_1_bss_33E4++ == 15) {
                    WipeCreate(WIPE_MODE_OUT, 0, 30);
                    lbl_1_bss_33E8 = 5;
                }
                break;
            case 5:
                if (WipeCheck()) {
                    for (i = 1; i < MIKE_PLAYER_MAX; i++) {
                        MgPlayerVecChase(lbl_1_bss_C4[i]->mgPlayer, &lbl_1_data_FD8[i], 5.0f, 5.0f);
                    }
                } else {
                    for (i = 1; i < MIKE_PLAYER_MAX; i++) {
                        MgPlayerPosSet(lbl_1_bss_C4[i]->mgPlayer, &lbl_1_data_FD8[i]);
                        lbl_1_bss_C4[i]->angle = 90.0f;
                        MgActorRotYSet(lbl_1_bss_C4[i]->mgPlayer->actor, 90.0f);
                        MgPlayerModeSet(lbl_1_bss_C4[i]->mgPlayer, 10);
                        fn_1_665C(lbl_1_bss_C4[i], 16);
                        MgActorColAttrSet(lbl_1_bss_C4[i]->mgPlayer->actor, 0x200);
                    }
                    MgActorColAttrSet(lbl_1_bss_B8->mgPlayer->actor, 0x200);
                    lbl_1_bss_1AA = 5;
                    fn_1_36E4(1);
                    omCameraViewSet(&lbl_1_data_F8C);
                    fn_1_EACC();
                    fn_1_F370(MESSNUM(MESS_MICGO, 15), 0);
                    fn_1_1B40(1, fn_1_14970);
                    fn_1_1E1C(MESSNUM(MESS_MICGOSUPORT, 8), 1);
                    lbl_1_bss_33E0 = 0;
                    WipeCreate(WIPE_MODE_IN, 0, 30);
                    lbl_1_bss_33E8 = 6;
                }
                break;
            case 6:
                if (!WipeCheck()) {
                    lbl_1_bss_33E8 = 10;
                }
                break;
            case 10:
                if (!fn_1_13C2C() && lbl_1_bss_33E0 == 10) {
                    fn_1_1E1C(MESSNUM(MESS_MICGOSUPORT, 9) + lbl_1_bss_33DE, 1);
                    fn_1_FE94(TRUE);
                    lbl_1_bss_33E4 = 0;
                    fn_1_F370(MESSNUM(MESS_MICGO, 12), 0);
                    lbl_1_bss_33E8++;
                }
                break;
            case 11:
                if (!fn_1_13C2C()) {
                    if (lbl_1_bss_33E4++ == 20) {
                        fn_1_F148();
                        lbl_1_bss_33E8 = 20;
                    }
                }
                break;
            case 20:
                if (!fn_1_13C2C()) {
                    lbl_1_bss_33E0 = fn_1_F138();
                    if (lbl_1_bss_33E0 == 0) {
                        fn_1_F188();
                        fn_1_F370(MESSNUM(MESS_MICGO, 14), 180);
                        fn_1_FE94(FALSE);
                        lbl_1_bss_33E4 = 0;
                        lbl_1_bss_33E8 = 40;
                        fn_1_30E4(1342);
                        fn_1_1E1C(MESSNUM(MESS_MICGOSUPORT, 8), 1);
                    }
                }
                break;
            case 30:
                if (!fn_1_13C2C()) {
                    for (i = 0; i < MIKE_PLAYER_MAX; i++) {
                        if (i != 0) {
                            CharFXPlay(lbl_1_bss_C4[i]->charNo, 579);
                        }
                        CharMotionSpeedSet(lbl_1_bss_C4[i]->charNo, 2.0f);
                    }
                    HuAudFXPitchSet(lbl_1_bss_33C0, 0x1FFF);
                    fn_1_30E4(1341);
                    fn_1_1BF4();
                    fn_1_F188();
                    fn_1_FE94(FALSE);
                    fn_1_F370(MESSNUM(MESS_MICGO, 13), 0);
                    lbl_1_bss_33E8++;
                }
                break;
            case 31:
                fn_1_13C2C();
                break;
            case 40:
                if (!fn_1_13C2C()) {
                    if (lbl_1_bss_33E4++ == 180) {
                        fn_1_F370(MESSNUM(MESS_MICGO, 15), 0);
                    }
                }
                break;
            case 50:
                for (i = 1; i < MIKE_PLAYER_MAX; i++) {
                    MgPlayerModeSet(lbl_1_bss_C4[i]->mgPlayer, 0);
                    MgActorColAttrReset(lbl_1_bss_C4[i]->mgPlayer->actor, 0x200);
                }
                for (i = 0; i < MIKE_PLAYER_MAX; i++) {
                    CharMotionSpeedSet(lbl_1_bss_C4[i]->charNo, 1.0f);
                }
                MgActorColAttrReset(lbl_1_bss_B8->mgPlayer->actor, 0x200);
                fn_1_1BF4();
                fn_1_F188();
                fn_1_FE94(FALSE);
                lbl_1_bss_33E4 = 0;
                lbl_1_bss_33E8++;
                break;
            case 51:
                MgActorPosGet(lbl_1_bss_33C4, &pos);
                if (pos.y < 320.0f) {
                    fn_1_30A0(&pos, 1348);
                    fn_1_30E4(1343);
                    pos.y = 0.0f;
                    Hu3DModelPosSetV(lbl_1_bss_33CA, &pos);
                    Hu3DModelAttrReset(lbl_1_bss_33CA, HU3D_ATTR_DISPOFF);
                    Hu3DModelAttrReset(lbl_1_bss_33CA, HU3D_MOTATTR_PAUSE);
                    fn_1_35A0(30);
                    lbl_1_bss_33E8++;
                }
                break;
            case 52:
                if (lbl_1_bss_33E4++ == 90) {
                    WipeCreate(WIPE_MODE_OUT, 0, 30);
                    lbl_1_bss_33E8++;
                }
                break;
            case 53:
                if (!WipeCheck()) {
                    fn_1_14B68();
                    WipeCreate(WIPE_MODE_IN, 0, 30);
                    lbl_1_bss_33E8++;
                }
                break;
            case 54:
                if (!WipeCheck()) {
                    MgPlayerComStkOff(lbl_1_bss_B8->mgPlayer);
                    lbl_1_bss_33EA++;
                    lbl_1_bss_33E8 = 0;
                }
                break;
        }
    }
}

/* The words of the first event */
void fn_1_14970(HUMC_RESPONSE *resp)
{
    s16 word;
    int i;

    switch (lbl_1_bss_33E8) {
        case 10:
            if (resp->itemP[0] == 0) {
                if (lbl_1_bss_33E0 == 0) {
                    lbl_1_bss_33C0 = fn_1_30A0(&lbl_1_bss_1B8[lbl_1_bss_33C8].pos, 1347);
                    for (i = 1; i < MIKE_PLAYER_MAX; i++) {
                        CharFXPlay(lbl_1_bss_C4[i]->charNo, 841);
                        CharModelAttrReset(lbl_1_bss_C4[i]->charNo, HU3D_MOTATTR_PAUSE);
                    }
                }
                fn_1_F0B8();
                lbl_1_bss_33E0++;
            }
            break;
        case 40:
            if (resp->itemP[0] == 0 && lbl_1_bss_33E0 < 10) {
                lbl_1_bss_33E0++;
            }
            break;
        case 20:
            word = (HuMCMicGet() == 2) ? 0 : lbl_1_bss_33DE + 1;
            if (resp->itemP[0] == word) {
                lbl_1_bss_33E8 = 30;
            }
            break;
    }
}

void fn_1_14B48(void)
{
    fn_1_1F94();
}

void fn_1_14B68(void)
{
    int i;

    fn_1_1FD4();
    fn_1_EA08(TRUE);
    for (i = 1; i < MIKE_PLAYER_MAX; i++) {
        MgPlayerDespawn(lbl_1_bss_C4[i]->mgPlayer);
        fn_1_45B0(lbl_1_bss_C4[i], MIKE_PLAYER_STOP);
        Hu3DModelAttrSet(lbl_1_bss_C4[i]->mgPlayer->actor->mdlId, HU3D_ATTR_DISPOFF);
    }
    fn_1_F598();
}

/* The second event: the player says words to turn the wheel of the bridge */
void fn_1_14C14(void)
{
    HuVecF pos;

    if (lbl_1_bss_B8 != NULL) {
        switch (lbl_1_bss_33E8) {
            case 0:
                if (lbl_1_bss_F0->pos.x > 44500.0f) {
                    fn_1_49D0(lbl_1_bss_B8);
                    if (lbl_1_bss_B8->mgPlayer->actor->colGroundAttr & 0x407F) {
                        fn_1_45B0(lbl_1_bss_B8, MIKE_PLAYER_STOP);
                        MgPlayerComStkOn(lbl_1_bss_B8->mgPlayer);
                        fn_1_10F98(lbl_1_bss_33DC, 0);
                        fn_1_1BF4();
                        fn_1_665C(lbl_1_bss_B8, 1);
                        lbl_1_bss_33E8 = 1;
                    }
                }
                break;
            case 1:
                pos = lbl_1_data_F80;
                pos.y = 0.0f;
                if (MgPlayerVecChase(lbl_1_bss_B8->mgPlayer, &pos, 5.0f, 200.0f)) {
                    MgPlayerModeSet(lbl_1_bss_B8->mgPlayer, 1);
                    lbl_1_bss_33E8 = 2;
                }
                break;
            case 2:
                pos = lbl_1_data_F80;
                pos.y = 0.0f;
                if (MgPlayerVecChase(lbl_1_bss_B8->mgPlayer, &pos, 5.0f, 5.0f)) {
                    lbl_1_bss_B8->angle = 90.0f;
                    MgActorRotYSet(lbl_1_bss_B8->mgPlayer->actor, lbl_1_bss_B8->angle);
                    fn_1_1B40(1, fn_1_151D4);
                    fn_1_1E1C(MESSNUM(MESS_MICGOSUPORT, 12), 1);
                    fn_1_F370(MESSNUM(MESS_MICGO, 18), 0);
                    fn_1_45B0(lbl_1_bss_B8, MIKE_PLAYER_STOP);
                    fn_1_665C(lbl_1_bss_B8, 0);
                    MgPlayerModeSet(lbl_1_bss_B8->mgPlayer, 10);
                    lbl_1_bss_33E8 = 3;
                }
                break;
            case 3:
                lbl_1_bss_33D0 -= 0.1 * lbl_1_bss_B8->level;
                lbl_1_bss_33D8 += lbl_1_bss_B8->level;
                if (lbl_1_bss_33D0 <= 180.0f) {
                    fn_1_F598();
                    lbl_1_bss_33D0 = 180.0f;
                    fn_1_1BF4();
                    fn_1_3128(lbl_1_bss_33C0);
                    lbl_1_bss_33E8 = 4;
                }
                Hu3DModelRotSet(lbl_1_bss_33D4, 0.0f, lbl_1_bss_33D0, 0.0f);
                Hu3DModelRotSet(lbl_1_bss_1B8[lbl_1_bss_33DC].mdlId, 0.0f, 0.0f, lbl_1_bss_33D8);
                break;
            case 4:
                pos = lbl_1_data_F80;
                pos.y = 0.0f;
                pos.z = 0.0f;
                if (MgPlayerVecChase(lbl_1_bss_B8->mgPlayer, &pos, 5.0f, 5.0f)) {
                    fn_1_49D0(lbl_1_bss_B8);
                    fn_1_45C4(lbl_1_bss_B8, MIKE_PLAYER_STOP);
                    MgPlayerModeSet(lbl_1_bss_B8->mgPlayer, 0);
                    fn_1_10F98(lbl_1_bss_33DC, 7);
                    fn_1_1B40(0, NULL);
                    fn_1_1E1C(MESSNUM(MESS_MICGOSUPORT, 1), 6);
                    fn_1_30E4(1343);
                    lbl_1_bss_33E8 = 5;
                }
                break;
            case 5:
                MgPlayerComStkOff(lbl_1_bss_B8->mgPlayer);
                lbl_1_bss_33EA++;
                break;
        }
    }
}

/* The words of the second event */
void fn_1_151D4(HUMC_RESPONSE *resp)
{
    HuVecF pos;
    s16 word = (HuMCMicGet() == 2) ? 0 : 4;

    if (resp->itemP[0] == word && lbl_1_bss_B8->level < 4) {
        if (lbl_1_bss_B8->level == 0) {
            lbl_1_bss_33C0 = fn_1_30A0(&lbl_1_bss_1B8[lbl_1_bss_33C8].pos, 1349);
        }
        lbl_1_bss_B8->level++;
        MgActorPosGet(lbl_1_bss_B8->mgPlayer->actor, &pos);
        fn_1_30A0(&pos, 1337);
        if (lbl_1_bss_B8->level == 1) {
            fn_1_665C(lbl_1_bss_B8, 1);
        } else {
            fn_1_665C(lbl_1_bss_B8, 2);
        }
    }
}

/* Starts the dust */
void fn_1_15328(HU3D_PARTICLE *particle)
{
    HU3D_PARTICLE_DATA *data = particle->data;
    int i;
    for (i = 0; i < particle->maxCnt; i++, data++) {
        data->vel.x = sin(0.017453292f * (360.0f * i / particle->maxCnt));
        data->vel.y = 0.27240694444444447 * (10.0f + frandmod(15));
        data->vel.z = cos(0.017453292f * (360.0f * i / particle->maxCnt));
        data->scale = 100.0f;
        data->pos.x = 100.0f * (0.01f * ((s32)(frand() & 63) - 31.0f));
        data->pos.y = 0.0f;
        data->pos.z = 100.0f * (0.01f * ((s32)(frand() & 63) - 31.0f));
        data->color.a = 0;
        data->time = 0;
        data->parManId = (frand() & 15) + 15;
        data->zRot = 0.017453292f * frandmod(360);
    }
}

void fn_1_15610(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx)
{
    HU3D_PARTICLE_DATA *data = particle->data;
    int i;
    float velOld;
    float velY;
    for (i = 0; i < particle->maxCnt; i++, data++) {
        if (data->time != 2) {
            if (data->time == 0) {
                data->color.a += data->parManId;
                if (data->color.a >= 220) {
                    data->color.a = 220;
                    data->time++;
                }
            } else if (data->color.a > 32) {
                data->color.a -= (u8)(0.5f * data->parManId);
            } else {
                data->color.a = 0;
                data->time++;
            }
            data->scale += 3.3333333333333335;
            velOld = data->vel.y;
            data->vel.y += -0.27240694444444447;
            velY = 0.5f * (velOld + data->vel.y);
            data->pos.x += 0.016666666666666666 * (100.0f * (2.0f * data->vel.x));
            data->pos.y += velY;
            data->pos.z += 0.016666666666666666 * (100.0f * (2.0f * data->vel.z));
        }
    }
}

HU3D_MODELID fn_1_15818(HuVecF *pos)
{
    HU3D_MODELID mdlId = Hu3DParticleCreate(lbl_1_bss_33F8, 6);
    HU3D_PARTICLE *particle = Hu3DData[mdlId].hookData;
    Hu3DParticleHookSet(mdlId, fn_1_15610);
    Hu3DParticleColSet(mdlId, 240, 224, 128);
    Hu3DParticleTPLvlSet(mdlId, 0.0f);
    Hu3DParticleBlendModeSet(mdlId, HU3D_PARTICLE_BLEND_NORMAL);
    Hu3DModelLayerSet(mdlId, 7);
    Hu3DModelPosSetV(mdlId, pos);
    fn_1_15328(particle);
    return mdlId;
}
