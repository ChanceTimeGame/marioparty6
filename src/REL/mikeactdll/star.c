/* The star (0xD950-0xE308) */
/* Retail keeps include/math.h out of this file: its .rodata has no sqrtf statics. */
#define _MATH_H
#pragma cplusplus on
extern inline float sqrtf(float x)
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

#include "REL/mikeactdll.h"
#include "string.h"

#include "datadir_enum.h"
#include "messdir_enum.h"

void fn_1_DB04(OMOBJ *obj);

MIKE_STAR *lbl_1_bss_F0;
HU3D_PARMANID lbl_1_bss_EC;
s32 lbl_1_bss_E8; /* 1 while the star spins in the air */

/* .data 0x478 */
MGACTOR_PARAM lbl_1_data_478 = { 2.0f, 50.0f, 10, 5, fn_1_D974, 0xA0, (int)fn_1_D990, NULL };

HU3D_PARMAN_PARAM lbl_1_data_498 = {
    30, 0, 3.3f, 30.0f, 0.0f, { 0.0f, -0.05f, 0.0f }, 2.0f, 1.0f, 20.0f, 0.98f, 2,
    { { 255, 255, 255, 255 }, { 255, 255, 64, 255 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
    { { 255, 128, 128, 0 }, { 255, 64, 32, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
};

void fn_1_D950(void)
{
    fn_1_D994();
    fn_1_E208();
}

BOOL fn_1_D974(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b)
{
    if (b->paramB > 10) {
        return TRUE;
    }
    return FALSE;
}

void fn_1_D990(MGACTOR *actorP, int param)
{
}

void fn_1_D994(void)
{
    HuVecF pos = { -300.0f, 800.0f, 0.0f };
    HU3D_MODELID mdlId;
    OMOBJ *obj;
    MGACTOR *actorP;

    mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mikeact, 0), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelShadowSet(mdlId);
    Hu3DModelScaleSet(mdlId, 0.35f, 0.35f, 0.35f);
    obj = omAddObjEx(lbl_1_bss_6C, 0x2100, 0, 0, OM_GRP_NONE, fn_1_DB04);
    obj->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(MIKE_STAR), HU_MEMNUM_OVL);
    lbl_1_bss_F0 = obj->data;
    memset(lbl_1_bss_F0, 0, sizeof(MIKE_STAR));
    actorP = MgActorCreate(&lbl_1_data_478, mdlId);
    MgActorGravitySet(actorP, 10.0f);
    MgActorPosSet(actorP, &pos);
    lbl_1_bss_F0->actor = actorP;
    lbl_1_bss_F0->player = NULL;
    lbl_1_bss_E8 = 1;
}

void fn_1_DB04(OMOBJ *obj)
{
    char *hookName;
    HuVecF pos;
    float rotY;

    if (lbl_1_bss_F0->player) {
        MgActorPosGet(lbl_1_bss_F0->player->mgPlayer->actor, &lbl_1_bss_F0->pos);
        hookName = CharModelItemHookGet(lbl_1_bss_F0->player->charNo, 4, 0);
        Hu3DModelObjPosGet(lbl_1_bss_F0->player->mgPlayer->actor->mdlId, hookName, &pos);
    } else {
        MgActorPosGet(lbl_1_bss_F0->actor, &lbl_1_bss_F0->pos);
        MgActorPosGet(lbl_1_bss_F0->actor, &pos);
    }
    if (lbl_1_bss_EC != -1) {
        Hu3DParManPosSet(lbl_1_bss_EC, pos.x, 40.0f + pos.y, pos.z);
    }
    if (lbl_1_bss_E8) {
        if (lbl_1_bss_F0->actor->colGroundAttr & 0x7F) {
            lbl_1_bss_E8 = 0;
            MgActorRotYSet(lbl_1_bss_F0->actor, 0.0f);
        } else {
            MgActorRotYGet(lbl_1_bss_F0->actor, &rotY);
            rotY += 30.0f;
            MgActorRotYSet(lbl_1_bss_F0->actor, rotY);
        }
    }
}

/* The player takes the star */
void fn_1_DCEC(MIKE_PLAYER *playerP)
{
    char *hookName;
    HU3D_MODELID mdlId;

    if (!lbl_1_bss_F0->player) {
        lbl_1_bss_F0->player = playerP;
        fn_1_45B0(playerP, MIKE_PLAYER_STAR);
        MgPlayerColDisable(lbl_1_bss_F0->actor);
        hookName = CharModelItemHookGet(playerP->charNo, 4, 0);
        mdlId = lbl_1_bss_F0->actor->mdlId;
        Hu3DModelHookSet(playerP->mgPlayer->actor->mdlId, hookName, mdlId);
        Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
        fn_1_4F3C(playerP);
        lbl_1_bss_F0->state = 1;
    }
}

/* The star is dropped */
void fn_1_DDFC(void)
{
    HU3D_MODELID mdlId;
    char *hookName;
    HuVecF pos;

    if (lbl_1_bss_F0->player != NULL) {
        lbl_1_bss_F0->state = 2;
        mdlId = lbl_1_bss_F0->player->mgPlayer->actor->mdlId;
        hookName = CharModelItemHookGet(lbl_1_bss_F0->player->charNo, 4, 0);
        Hu3DModelObjPosGet(lbl_1_bss_F0->player->mgPlayer->actor->mdlId, hookName, &pos);
        MgPlayerColEnable(lbl_1_bss_F0->actor, &pos);
        Hu3DModelPosSetV(lbl_1_bss_F0->actor->mdlId, &pos);
        MgActorVelYSet(lbl_1_bss_F0->actor, 130.0f + 130.0f * ((-1.0f + sqrtf(1.0f + 160000.0f / 130.0f)) / 2.0f));
        lbl_1_bss_E8 = 1;
        Hu3DModelHookReset(mdlId);
        lbl_1_bss_F0->pos = pos;
        fn_1_45C4(lbl_1_bss_F0->player, MIKE_PLAYER_STAR);
        lbl_1_bss_F0->player = NULL;
        fn_1_4F3C(NULL);
    }
}

void fn_1_E0B8(s32 spinF)
{
    lbl_1_bss_E8 = spinF;
}

/* The distance to the star, the height left out */
float fn_1_E0C8(HuVecF *pos)
{
    HuVecF starPos;
    MgActorPosGet(lbl_1_bss_F0->actor, &starPos);
    starPos.y = pos->y;
    return PSVECDistance(pos, &starPos);
}

/* The player is near the star */
BOOL fn_1_E11C(MIKE_PLAYER *playerP)
{
    HuVecF pos;
    float dist;
    if (lbl_1_bss_F0->player) {
        return FALSE;
    }
    MgActorPosGet(playerP->mgPlayer->actor, &pos);
    dist = fn_1_E0C8(&pos);
    return dist <= 105.0f;
}

MIKE_PLAYER *fn_1_E1F8(void)
{
    return lbl_1_bss_C4[0];
}

void fn_1_E208(void)
{
    ANIMDATA *anim = HuSprAnimRead(HuDataSelHeapReadNum(DATANUM(DATA_effect, 1), HU_MEMNUM_OVL, HEAP_MODEL));
    HU3D_PARMANID parManId = Hu3DParManCreate(anim, 100, &lbl_1_data_498);
    Hu3DParManAttrSet(parManId, 0x64);
    Hu3DParticleBlendModeSet(Hu3DParManModelIDGet(parManId), HU3D_PARTICLE_BLEND_ADDCOL);
    Hu3DParManRotSet(parManId, 90.0f, 0.0f, 0.0f);
    Hu3DParManLayerSet(parManId, 7);
    lbl_1_bss_EC = parManId;
}

void fn_1_E2C8(void)
{
    Hu3DParManAttrSet(lbl_1_bss_EC, 1);
    lbl_1_bss_EC = -1;
}
