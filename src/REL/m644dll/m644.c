/* @@HEAD@@ */
/* Provisional HEAD (part 2): replaced by part 1's on a splice. */
#include "game/actman.h"
#include "game/audio.h"
#include "game/charman.h"
#include "game/data.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/hsfex.h"
#include "game/memory.h"
#include "game/object.h"
#include "game/process.h"
#include "game/seqman.h"
#include "game/sprite.h"
#include "game/wipe.h"
#include "game/esprite.h"
#include "dolphin.h"
#include "string.h"
#include "math.h"

#include "datadir_enum.h"

typedef struct M644Player_s M644_PLAYER;

/* One player (lbl_1_bss_78[4]); size 0xD8. */
struct M644Player_s {
    s16 no;
    s16 grpNo;
    s16 grpIdx;
    s32 type;
    s16 comDif;
    s16 padNo;
    MGPLAYER *player;
    s16 unk14;
    s16 unk16;
    s32 unk18;
    s32 unk1C;
    s16 unk20;
    HuVecF unk24;
    M644_PLAYER *partner;
    s16 unk34;
    s16 unk36;
    s16 unk38;
    s32 unk3C;
    float unk40;
    float unk44[3];
    u8 unk50[0xC];
    HuVecF unk5C[3];
    HuVecF unk80[3];
    float unkA4;
    Mtx mtx;
};

extern OMOBJMAN *lbl_1_bss_0;
extern M644_PLAYER lbl_1_bss_78[4];

float lbl_1_data_178[4] = { 10.0f, 10.0f, 11.0f, 14.0f };
unsigned int lbl_1_data_188[] = {
    DATANUM(DATA_mariomot, 0x00), DATANUM(DATA_mariomot, 0x01), DATANUM(DATA_mariomot, 0x02),
    DATANUM(DATA_mariomot, 0x03), DATANUM(DATA_mariomot, 0x04), DATANUM(DATA_mariomot, 0x05),
    DATANUM(DATA_mariomot, 0x38), DATANUM(DATA_mario, 0xCB), DATANUM(DATA_mariomot, 0x07),
    DATANUM(DATA_mario, 0xCA), DATANUM(DATA_mariomot, 0x0F), DATANUM(DATA_mariomot, 0x10),
    DATANUM(DATA_mariomot, 0x11), DATANUM(DATA_mariomot, 0x12), DATANUM(DATA_mariomot, 0x16),
    DATANUM(DATA_mariomot, 0x16), 0
};
s32 lbl_1_data_1CC = -1;

OMOBJMAN *fn_1_A0(void);
void fn_1_1EA8(s32 no, HuVecF *pos, Mtx mtx);
BOOL fn_1_213C(COL_NARROW_PARAM *param1, COL_NARROW_PARAM *param2);
void fn_1_24D4(M644_PLAYER *work);
void fn_1_4940(OMOBJ *obj);

/* @@PART1@@ */
/* Provisional copies of part 1's functions that part 2 inlines; replaced on a splice. */
void fn_1_20E4(MGPLAYER *playerP)
{
    MgPlayerAttrSet(playerP, 1);
}

void fn_1_2110(MGPLAYER *playerP)
{
    MgPlayerAttrReset(playerP, 1);
}

void fn_1_21B8(M644_PLAYER *work);

void fn_1_215C(M644_PLAYER *work)
{
    if (work->type != 0) {
        work->unk34 = 0;
        work->unk36 = 0;
        work->unk38 = -1;
        fn_1_21B8(work);
        fn_1_24D4(work);
    }
}

s32 fn_1_9124(s32 grpNo);
s32 fn_1_6588(s32 no);
float fn_1_65A4(s32 grpNo, s32 no, s32 i);
void fn_1_6684(s32 no, s32 i, HuVecF *pos);
void fn_1_671C(s32 no, s32 i, HuVecF *pos);
float fn_1_6768(s32 no, s32 i);

void fn_1_21B8(M644_PLAYER *work)
{
    s32 no;
    s32 i;
    s32 num;
    HuVecF pos;

    no = fn_1_9124(work->grpNo);
    num = fn_1_6588(no);
    fn_1_1EA8(no >> 1, &pos, work->mtx);
    for (i = 0; i < 3; i++) {
        work->unk44[i] = fn_1_65A4(work->grpNo, no, i);
        fn_1_6684(no, i, &work->unk5C[i]);
        fn_1_671C(no, i, &work->unk80[i]);
    }
    work->unkA4 = fn_1_6768(no, 0);
}

/* @@PART2@@ */
#include "game/wipe.h"
#include "game/esprite.h"
#include "game/charman.h"
void fn_1_58A8(OMOBJ *obj);
void fn_1_5AE4(OMOBJ *obj);
void fn_1_5C04(OMOBJ *obj);
void fn_1_5F50(OMOBJ *obj);
void fn_1_60E0(OMOBJ *obj);
void fn_1_6250(OMOBJ *obj);
void fn_1_6394(OMOBJ *obj);
void fn_1_7E5C(HU3D_MODELID mdlId, s32 grpNo, s32 grpIdx);
void fn_1_7F8C(HU3D_MODELID mdlId, s32 grpNo, s32 grpIdx);
void fn_1_7FF4(s32 grpNo, s32 grpIdx, HuVecF *pos);
void fn_1_8064(s32 grpNo, s32 grpIdx, Mtx mtx);

M644_PLAYER lbl_1_bss_78[4];

static inline void PlayerMotionShift(MGPLAYER *playerP, s32 motNo, u32 attr)
{
    CharMotionShiftSet(playerP->charNo, playerP->omObj->mtnId[motNo], 0.0f, 15.0f, attr);
}

static inline void PlayerModeSet(MGPLAYER *playerP, s32 mode)
{
    MgPlayerModeSet(playerP, mode);
}

s32 fn_1_4E84(void)
{
    s32 i = 0;
    s32 grpIdx[2] = { 0, 0 };
    OMOBJ *obj;
    M644_PLAYER *work;
    s32 j;

    grpIdx[0] = rand8() % 2;
    grpIdx[1] = rand8() % 2;
    for (i = 0; i < 4; i++) {
        obj = omAddObjEx(fn_1_A0(), 0x200, 0, 0, 0, fn_1_58A8);
        obj->data = &lbl_1_bss_78[i];
        memset(obj->data, 0, sizeof(M644_PLAYER));
        work = obj->data;
        work->no = i;
        work->grpNo = GwPlayerConf[i].grpNo;
        work->grpIdx = grpIdx[work->grpNo];
        grpIdx[work->grpNo] = 1 - grpIdx[work->grpNo];
        work->type = GwPlayerConf[i].type;
        work->comDif = GwPlayerConf[i].comDif;
        work->unk18 = 0;
        work->unk1C = 1;
        work->padNo = GwPlayerConf[i].padNo;
        work->comMode = 0;
        work->comTimer = 0;
        work->comTarget = -1;
        work->comSpeed = lbl_1_data_178[work->comDif];
    }
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            if (i != j && lbl_1_bss_78[i].grpNo == lbl_1_bss_78[j].grpNo) {
                lbl_1_bss_78[i].partner = &lbl_1_bss_78[j];
                break;
            }
        }
    }
}

/* Retail calls these from its later files; one file here, so keep them out of line. */
#pragma auto_inline off
void fn_1_50E0(s32 no)
{
    if (lbl_1_bss_78[no].comTarget == lbl_1_bss_78[no].partner->comTarget) {
        lbl_1_bss_78[no].partner->comTarget = -1;
    }
    lbl_1_bss_78[no].comTarget = -1;
}

MGPLAYER *fn_1_5150(s32 no)
{
    return lbl_1_bss_78[no].player;
}

s32 fn_1_5168(s32 no)
{
    return lbl_1_bss_78[no].unk18;
}

void fn_1_5180(s32 no)
{
    lbl_1_bss_78[no].unk18 = 0;
}

s32 fn_1_519C(s32 no)
{
    return lbl_1_bss_78[no].grpNo;
}

void fn_1_51B4(s32 grpNo, s32 mode)
{
    s32 i = 0;

    for (i = 0; i < 4; i++) {
        if (grpNo == lbl_1_bss_78[i].grpNo) {
            lbl_1_bss_78[i].unk1C = mode;
        }
    }
}

s32 fn_1_5210(s32 grpNo)
{
    s32 result = 0;
    s32 i;

    for (i = 0; i < 4; i++) {
        if (grpNo == lbl_1_bss_78[i].grpNo && lbl_1_bss_78[i].unk20 != 0) {
            result = 1;
        }
    }
    return result;
}

void fn_1_5284(s32 grpNo)
{
    s32 i = 0;

    for (i = 0; i < 4; i++) {
        if (grpNo == lbl_1_bss_78[i].grpNo) {
            PlayerMotionShift(lbl_1_bss_78[i].player, 9, HU3D_MOTATTR_LOOP);
            PlayerModeSet(lbl_1_bss_78[grpNo * 2].player, 0);
        }
    }
}

void fn_1_5364(s32 grpNo)
{
    s32 i = 0;

    for (i = 0; i < 4; i++) {
        if (grpNo == lbl_1_bss_78[i].grpNo) {
            PlayerMotionShift(lbl_1_bss_78[i].player, 0, HU3D_MOTATTR_LOOP);
            PlayerModeSet(lbl_1_bss_78[grpNo * 2].player, 0);
        }
    }
}

void fn_1_5444(s32 grpNo)
{
    s32 i = 0;

    for (i = 0; i < 4; i++) {
        if (grpNo == lbl_1_bss_78[i].grpNo) {
            PlayerMotionShift(lbl_1_bss_78[i].player, 3, 0);
        }
    }
}

void fn_1_54F0(s32 grpNo)
{
    s32 i = 0;

    for (i = 0; i < 4; i++) {
        if (grpNo == lbl_1_bss_78[i].grpNo) {
            PlayerMotionShift(lbl_1_bss_78[i].player, 4, 0);
        }
    }
}

void fn_1_559C(s32 grpNo)
{
    s32 i = 0;
    MGPLAYER *playerP;

    for (i = 0; i < 4; i++) {
        if (grpNo == lbl_1_bss_78[i].grpNo) {
            playerP = lbl_1_bss_78[i].player;
            CharMotionShiftSet(playerP->charNo, playerP->omObj->mtnId[7], 0.0f, 15.0f, HU3D_MOTATTR_LOOP);
            Hu3DMotionAttrSet(playerP->omObj->mtnId[7], 1);
        }
    }
}

void fn_1_5660(s32 grpNo)
{
    s32 i = 0;

    for (i = 0; i < 4; i++) {
        if (grpNo == lbl_1_bss_78[i].grpNo) {
            omVibrate(i, 20, 20, 0);
        }
    }
}

void fn_1_56D4(s32 grpNo)
{
    s32 i = 0;

    for (i = 0; i < 4; i++) {
        if (grpNo == lbl_1_bss_78[i].grpNo) {
            PlayerMotionShift(lbl_1_bss_78[i].player, 8, 0);
        }
    }
}

#pragma auto_inline reset

void fn_1_5780(OMOBJ *obj, HuVecF *posOut)
{
    M644_PLAYER *work = obj->data;
    HuVecF rot;
    HuVecF pos;
    Mtx mtx;

    pos.x = 150.0f * work->grpIdx;
    pos.y = 0.0f;
    pos.z = -200.0f;
    fn_1_8064(work->grpNo, work->grpIdx, mtx);
    Hu3DMtxTransGet(mtx, &pos);
    MgActorPosSetRaw(work->player->actor, &pos);
    Hu3DModelPosSetV(work->player->actor->mdlId, &pos);
    Hu3DMtxRotGet(mtx, &rot);
    Hu3DModelRotSetV(work->player->actor->mdlId, &rot);
    if (posOut != NULL) {
        *posOut = pos;
    }
}

void fn_1_58A8(OMOBJ *obj)
{
    M644_PLAYER *work = obj->data;
    s32 camBit[2] = { 1, 2 };
    MGACTOR_PARAM param;

    param.height = 150.0f;
    param.radius = 40.0f;
    param.param = work->no;
    param.type = 0;
    param.attr = 0;
    param.correctHookParam = 0;
    param.narrowHook = fn_1_213C;
    param.correctHook = NULL;
    work->player = MgPlayerCreate(work->no, &param, 4, camBit[work->grpNo], ~MGPLAYER_ACTFLAG_HIPDROP, (unsigned int *)lbl_1_data_188);
    {
        HuVecF pos = { 0.0f, 0.0f, 89000.0f };
        fn_1_7FF4(work->grpNo, work->grpIdx, &pos);
        MgActorPosSet(work->player->actor, &pos);
    }
    Hu3DModelLayerSet(work->player->actor->mdlId, 4);
    CharEffectLayerSet(5);
    CharModelVoiceFlagSet(work->player->charNo, TRUE);
    MgPlayerVibrateCreate(work->player);
    MgActorColMaskSet(work->player->actor, work->grpNo * 0x21 + 0x21);
    Hu3DModelCameraSet(work->player->actor->mdlId, camBit[work->grpNo]);
    Hu3DModelAttrReset(work->player->actor->mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelShadowSet(work->player->actor->mdlId);
    MgPlayerComStkOn(work->player);
    MgActorColAttrSet(work->player->actor, 6);
    MgActorGravitySet(work->player->actor, 0.0f);
    fn_1_7E5C(work->player->actor->mdlId, work->grpNo, work->grpIdx);
    Hu3DMotionSet(work->player->actor->mdlId, work->player->omObj->mtnId[9]);
    MgPlayerDespawn(work->player);
    obj->objFunc = fn_1_5AE4;
}

void fn_1_5AE4(OMOBJ *obj)
{
    M644_PLAYER *work = obj->data;

    if (MgSeqModeGet() == 5) {
        fn_1_215C(work);
        obj->objFunc = fn_1_5C04;
    }
}

void fn_1_5C04(OMOBJ *obj)
{
    M644_PLAYER *work = obj->data;
    HuVecF pos;
    HuVecF target;
    s32 no;

    if (work->unk1C == 2) {
        work->unk20 = 1;
        if (lbl_1_data_1CC == -1) {
            lbl_1_data_1CC = work->grpNo;
        }
        fn_1_5780(obj, &pos);
        fn_1_2110(work->player);
        MgPlayerSpawn(work->player, &pos);
        fn_1_7F8C(work->player->actor->mdlId, work->grpNo, work->grpIdx);
        MgPlayerComStkOff(work->player);
        MgActorColAttrReset(work->player->actor, 6);
        MgActorGravitySet(work->player->actor, 150.0f);
        MgPlayerModeSet(work->player, 0);
        CharMotionShiftSet(work->player->charNo, work->player->omObj->mtnId[0], 0.0f, 15.0f, HU3D_MOTATTR_LOOP);
        CharModelVoiceFlagSet(work->player->charNo, TRUE);
        CharModelLandDustCreate(work->player->charNo, &pos);
        no = fn_1_9124(work->grpNo);
        fn_1_1EA8(no >> 1, &target, work->comMtx);
        MgActorVecChase(work->player->actor, &target, 0.0f, 0.0f);
        if (work->type == 1) {
            fn_1_215C(work);
        }
        obj->objFunc = fn_1_5F50;
    }
}

void fn_1_5F50(OMOBJ *obj)
{
    M644_PLAYER *work = obj->data;
    MGPLAYER *playerP = work->player;
    s32 mode;
    s32 time;
    HuVecF pos;

    if (playerP->mode == MGPLAYER_MODE_PUNCH || playerP->mode == MGPLAYER_MODE_KICK) {
        switch (playerP->mode) {
            case MGPLAYER_MODE_PUNCH:
                mode = 0;
                time = 10;
                break;
            case MGPLAYER_MODE_KICK:
                mode = 1;
                time = 10;
                break;
        }
        work->unk14 = mode;
        if (work->unk16 == time) {
            work->unk18 = 1;
        }
        else {
            work->unk18 = 0;
        }
        work->unk16++;
    }
    else {
        work->unk14 = 4;
        work->unk16 = 0;
    }
    if (MgPlayerVibAttrCheck(work->player, MGPLAYER_VIBATTR_SQUISH)) {
        CharFXPlay(work->player->charNo, 0x24C);
    }
    if (work->type == 1) {
        fn_1_4940(obj);
    }
    if (work->unk1C == 3) {
        MgPlayerComStkOn(work->player);
        fn_1_7FF4(work->grpNo, work->grpIdx, &pos);
        work->unk24 = pos;
        MgActorColAttrSet(work->player->actor, 4);
        obj->objFunc = fn_1_60E0;
    }
    if (MgSeqModeGet() == 6 || MgSeqModeGet() == 7 || MgSeqModeGet() == 8) {
        MgPlayerComStkOn(work->player);
        obj->objFunc = NULL;
    }
}

void fn_1_60E0(OMOBJ *obj)
{
    M644_PLAYER *work = obj->data;

    if (MgSeqModeGet() == 6 || MgSeqModeGet() == 7 || MgSeqModeGet() == 8) {
        MgPlayerComStkOn(work->player);
        obj->objFunc = NULL;
        return;
    }
    if (work->unk20 != 0) {
        fn_1_20E4(work->player);
        if (work->player->stunType != 0 || MgPlayerModeAttrCheck(work->player, MGPLAYER_MODEATTR_AIR) || work->player->mode != 0) {
            return;
        }
        if (MgPlayerVecChase(work->player, &work->unk24, 12.0f, 60.0f)) {
            work->player->actor->gravity = 0.0f;
            work->unk20 = 0;
        }
    }
    if (work->unk1C == 4) {
        work->unk14 = 4;
        CharModelVoiceFlagSet(work->player->charNo, FALSE);
        MgPlayerDespawn(work->player);
        fn_1_7E5C(work->player->actor->mdlId, work->grpNo, work->grpIdx);
        obj->objFunc = fn_1_6250;
    }
}

void fn_1_6250(OMOBJ *obj)
{
    M644_PLAYER *work = obj->data;

    if (MgSeqModeGet() == 6 || MgSeqModeGet() == 7 || MgSeqModeGet() == 8) {
        MgPlayerComStkOn(work->player);
        obj->objFunc = NULL;
        return;
    }
    if (work->unk1C == 1) {
        CharMotionShiftSet(work->player->charNo, work->player->omObj->mtnId[9], 0.0f, 15.0f, HU3D_MOTATTR_LOOP);
        CharModelVoiceFlagSet(work->player->charNo, TRUE);
        lbl_1_data_1CC = -1;
        obj->objFunc = fn_1_5C04;
    }
    if (work->unk1C == 5) {
        CharMotionShiftSet(work->player->charNo, work->player->omObj->mtnId[9], 0.0f, 15.0f, HU3D_MOTATTR_LOOP);
        CharModelVoiceFlagSet(work->player->charNo, TRUE);
        obj->objFunc = fn_1_6394;
    }
}

void fn_1_6394(OMOBJ *obj)
{
}

/* Second retail file (0x6398-0x7CB8): the rocks. */
typedef struct M644RockDef_s {
    HuVecF pos;
    HuVecF colPos;
    HuVecF ofs;
    HuVecF colOfs;
    s32 type;
} M644_ROCKDEF;

typedef struct M644Rock_s {
    s16 no;
    s16 grp;
    s16 mdlId;
    s16 breakMdlId;
    s16 grpNo;
    float life;
    s16 type;
    MGACTOR *actor;
} M644_ROCK;

typedef struct M644RockParam_s {
    s16 life;
    float unk4;
    float radius;
    float scale;
    float height;
} M644_ROCKPARAM;

typedef struct M644RockGrp_s {
    s16 num;
    s16 no[3];
} M644_ROCKGRP;

void fn_1_7548(OMOBJ *obj);
void fn_1_7BCC(OMOBJ *obj);
int fn_1_6FBC(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b);

unsigned int lbl_1_data_2C0[8] = {
    DATANUM(DATA_m644, 0x2C), DATANUM(DATA_m644, 0x2D), DATANUM(DATA_m644, 0x2E), DATANUM(DATA_m644, 0x2F),
    DATANUM(DATA_m644, 0x30), DATANUM(DATA_m644, 0x31), DATANUM(DATA_m644, 0x32), DATANUM(DATA_m644, 0x33)
};
HU3D_MOTIONID lbl_1_data_2E0[8] = { HU3D_MOTIONID_NONE };
HU3D_MODELID lbl_1_data_2F0 = HU3D_MODELID_NONE;
HU3D_MODELID lbl_1_data_2F2 = HU3D_MODELID_NONE;
HU3D_MOTIONID lbl_1_data_2F4 = HU3D_MOTIONID_NONE;
unsigned int lbl_1_data_2F8[4] = {
    DATANUM(DATA_m644, 0x3E), DATANUM(DATA_m644, 0x3F), DATANUM(DATA_m644, 0x40), DATANUM(DATA_m644, 0x41)
};
unsigned int lbl_1_data_308[4] = {
    DATANUM(DATA_m644, 0x42), DATANUM(DATA_m644, 0x43), DATANUM(DATA_m644, 0x44), DATANUM(DATA_m644, 0x45)
};
HU3D_MODELID lbl_1_data_318[4] = { HU3D_MODELID_NONE };
M644_ROCKPARAM lbl_1_data_320[3] = {
    { 4, 125.0f, 74.0f, 1.0f, 162.5f },
    { 8, 200.0f, 230.0f, 1.6f, 400.0f },
    { 16, 500.0f, 400.0f, 4.0f, 1000.0f },
};
M644_ROCKGRP lbl_1_data_35C[5] = {
    { 2, { 1, 2, -1 } },
    { 1, { 0, -1, -1 } },
    { 3, { 3, 4, 5 } },
    { 2, { 6, 7, -1 } },
    { 1, { 8, -1, -1 } },
};

M644_ROCKDEF lbl_1_bss_3D8[9];
M644_ROCK lbl_1_bss_5AC[18];

void fn_1_6398(s32 no, HuVecF *pos, HuVecF *colPos)
{
    s32 grp = no / 9;
    s32 idx = no - grp * 9;

    pos->x += lbl_1_bss_3D8[idx].ofs.x;
    pos->y += lbl_1_bss_3D8[idx].ofs.y;
    pos->z += lbl_1_bss_3D8[idx].ofs.z;
    colPos->x += lbl_1_bss_3D8[idx].colOfs.x;
    colPos->y += lbl_1_bss_3D8[idx].colOfs.y;
    colPos->z += lbl_1_bss_3D8[idx].colOfs.z;
}

float fn_1_6494(s32 no)
{
    s32 grp = no / 9;

    return lbl_1_bss_3D8[no - grp * 9].type;
}

s16 fn_1_6500(s32 type)
{
    return lbl_1_data_320[type].life;
}

s16 fn_1_6518(s32 type)
{
    return lbl_1_data_320[type].radius;
}

s16 fn_1_6544(s32 type)
{
    return lbl_1_data_320[type].height;
}

float fn_1_6570(s32 type)
{
    return lbl_1_data_320[type].scale;
}

/* Called from the third retail file: keep out of line. */
#pragma auto_inline off
s32 fn_1_6588(s32 no)
{
    return lbl_1_data_35C[no >> 1].num;
}

float fn_1_65A4(s32 grpNo, s32 no, s32 i)
{
    s32 grpIdx = no >> 1;
    s32 base = grpNo * 9;
    s32 rockNo = base + lbl_1_data_35C[grpIdx].no[i];

    if (lbl_1_data_35C[grpIdx].no[i] == -1) {
        return -1.0f;
    }
    return lbl_1_bss_5AC[rockNo].life;
}

void fn_1_6638(s32 no, s32 i, HuVecF *pos)
{
    *pos = lbl_1_bss_3D8[lbl_1_data_35C[no >> 1].no[i]].pos;
}

void fn_1_6684(s32 no, s32 i, HuVecF *pos)
{
    *pos = lbl_1_bss_3D8[lbl_1_data_35C[no >> 1].no[i]].colPos;
}

void fn_1_66D0(s32 no, s32 i, HuVecF *pos)
{
    *pos = lbl_1_bss_3D8[lbl_1_data_35C[no >> 1].no[i]].ofs;
}

void fn_1_671C(s32 no, s32 i, HuVecF *pos)
{
    *pos = lbl_1_bss_3D8[lbl_1_data_35C[no >> 1].no[i]].colOfs;
}

float fn_1_6768(s32 no, s32 i)
{
    s32 rockNo = lbl_1_data_35C[no >> 1].no[i];
    s32 type = lbl_1_bss_3D8[rockNo].type;

    return lbl_1_data_320[type].radius;
}

s32 fn_1_67CC(s32 no, s32 i)
{
    s32 rockNo = lbl_1_data_35C[no >> 1].no[i];

    return lbl_1_bss_3D8[rockNo].type;
}

s16 fn_1_6814(s32 no, s32 i)
{
    return lbl_1_data_35C[no >> 1].no[i];
}

#pragma auto_inline reset

s32 fn_1_6838(void)
{
    s32 i = 0;
    M644_ROCKDEF rockDef[9] = {
        { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, -70.0f }, { 0.0f, 0.0f, 0.0f }, 0 },
        { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 125.0f, 0.0f, -70.0f }, { 125.0f, 0.0f, 0.0f }, 0 },
        { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { -125.0f, 0.0f, -70.0f }, { -125.0f, 0.0f, 0.0f }, 0 },
        { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { -250.0f, 0.0f, -70.0f }, { -250.0f, 0.0f, 0.0f }, 0 },
        { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, -70.0f }, { 0.0f, 0.0f, 0.0f }, 0 },
        { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 250.0f, 0.0f, -70.0f }, { 250.0f, 0.0f, 0.0f }, 0 },
        { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { -240.00002f, 0.0f, -54.0f }, { -240.00002f, 0.0f, -80.0f }, 1 },
        { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 240.00002f, 0.0f, -54.0f }, { 240.00002f, 0.0f, -80.0f }, 1 },
        { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, -54.0f }, { 0.0f, 0.0f, 0.0f }, 2 },
    };
    s16 rockGrpNo[9];
    s32 num;
    s32 idx;
    s32 grpNum;
    s32 j;
    s32 defNo;
    OMOBJ *obj;
    M644_ROCK *rock;
    HU3D_MOTIONID motId;
    s32 grpNo;

    num = 0;
    idx = 0;
    for (i = 0; i < 5; i++) {
        grpNum = lbl_1_data_35C[i].num;
        for (j = 0; j < grpNum; j++) {
            defNo = lbl_1_data_35C[i].no[j];
            lbl_1_bss_3D8[num] = rockDef[defNo];
            num++;
            lbl_1_data_35C[i].no[j] = idx;
            rockGrpNo[idx] = i;
            idx++;
        }
    }
    for (i = 0; i < 18; i++) {
        obj = omAddObjEx(fn_1_A0(), 0x180, 0, 0, 0, fn_1_7548);
        obj->data = &lbl_1_bss_5AC[i];
        memset(obj->data, 0, sizeof(M644_ROCK));
        rock = obj->data;
        rock->no = i;
        rock->grp = i / 9;
        rock->type = fn_1_6494(i);
        rock->life = fn_1_6500(rock->type);
        rock->grpNo = rockGrpNo[i % 9];
    }
    for (i = 0; i < 4; i++) {
        s32 camBit[2] = { 1, 2 };
        lbl_1_data_318[i] = Hu3DModelCreateData(lbl_1_data_2F8[i]);
        motId = Hu3DJointMotionData(lbl_1_data_318[i], lbl_1_data_308[i]);
        Hu3DModelLayerSet(lbl_1_data_318[i], 6);
        Hu3DModelAttrSet(lbl_1_data_318[i], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(lbl_1_data_318[i], HU3D_MOTATTR_LOOP);
        Hu3DMotionSet(lbl_1_data_318[i], motId);
        grpNo = fn_1_519C(i);
        Hu3DModelCameraSet(lbl_1_data_318[i], camBit[grpNo]);
    }
}

s32 fn_1_6C90(s32 no, s32 mode)
{
    float damage = (mode == 3) ? 1.2f : 0.7f;

    lbl_1_bss_5AC[no].life -= damage;
    if (lbl_1_bss_5AC[no].life < 0.0f) {
        OSReport("life = %f\n", lbl_1_bss_5AC[no].life);
        Hu3DModelAttrSet(lbl_1_bss_5AC[no].mdlId, HU3D_ATTR_DISPOFF);
        MgActorColAttrSet(lbl_1_bss_5AC[no].actor, 0xC);
        Hu3DModelAttrReset(lbl_1_bss_5AC[no].breakMdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(lbl_1_bss_5AC[no].breakMdlId, HU3D_MOTATTR_PAUSE);
        Hu3DMotionTimeSet(lbl_1_bss_5AC[no].breakMdlId, 0.0f);
        Hu3DMotionSpeedSet(lbl_1_bss_5AC[no].breakMdlId, 1.0f);
        return 1;
    }
    else {
        s16 motTbl[3][16] = {
            { 5, 5, 5 },
            { 7, 7, 7, 5, 5, 3, 3 },
            { 7, 7, 7, 6, 6, 5, 5, 4, 4, 3, 3, 2, 2, 1, 1 },
        };
        s16 life = lbl_1_bss_5AC[no].life;
        s16 motNo = motTbl[lbl_1_bss_5AC[no].type][life];
        HU3D_MODELID mdlId = lbl_1_bss_5AC[no].mdlId;

        if (lbl_1_data_2E0[motNo] != Hu3DMotionIDGet(mdlId)) {
            if (lbl_1_bss_5AC[no].type == 2) {
                HuAudFXPlayPan(0x7B3, lbl_1_bss_5AC[no].grp * 32 + 48);
            }
            else {
                HuAudFXPlayPan(0x7B2, lbl_1_bss_5AC[no].grp * 32 + 48);
            }
        }
        Hu3DMotionSet(mdlId, lbl_1_data_2E0[motNo]);
        Hu3DModelAttrReset(mdlId, HU3D_MOTATTR_LOOP | HU3D_MOTATTR_PAUSE);
        Hu3DMotionTimeSet(mdlId, 0.0f);
        return 0;
    }
}

int fn_1_6FBC(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b)
{
    s32 rockNo;
    s32 playerNo;
    s32 no;
    HuVecF pos;
    HuVecF rockPos;

    if ((a->paramB & 0x80) && (b->paramB & 0x80)) {
        return 0;
    }
    if ((b->paramB & 0x100) && fn_1_5168(b->paramB - 0x100)) {
        rockNo = a->paramB - 0x80;
        playerNo = b->paramB - 0x100;
        if (fn_1_6C90(rockNo, b->type) == 1) {
            fn_1_50E0(playerNo);
            fn_1_5660(lbl_1_bss_5AC[rockNo].grp);
            if (rockNo == 8 || rockNo == 17) {
                HuAudFXPlayPan(0x7B5, lbl_1_bss_5AC[rockNo].grp * 32 + 48);
            }
            else {
                HuAudFXPlayPan(0x7B4, lbl_1_bss_5AC[rockNo].grp * 32 + 48);
            }
        }
        else {
            OSReport("rock group : %d\n", lbl_1_bss_5AC[rockNo].grp);
            if (rockNo == 8 || rockNo == 17) {
                s32 seNo[2] = { 0x7B0, 0x7B1 };
                HuAudFXPlay(seNo[lbl_1_bss_5AC[rockNo].grp]);
            }
            else {
                s32 seNo[2] = { 0x7AE, 0x7AF };
                HuAudFXPlay(seNo[lbl_1_bss_5AC[rockNo].grp]);
            }
            omVibrate(playerNo, 20, 4, 4);
        }
        fn_1_5180(playerNo);
        no = b->paramB - 0x100;
        pos = b->point;
        rockPos = a->point;
        pos.y += 70.0f;
        Hu3DModelPosSetV(lbl_1_data_318[no], &pos);
        Hu3DModelAttrReset(lbl_1_data_318[no], HU3D_ATTR_DISPOFF);
        Hu3DMotionTimeSet(lbl_1_data_318[no], 0.0f);
        return 0;
    }
    return 0;
}

void fn_1_7548(OMOBJ *obj)
{
    M644_ROCK *rock = obj->data;
    s32 grp = rock->grp;
    s32 camBit[2] = { 1, 2 };
    HU3D_MODELID mdlId;
    HU3D_MODELID breakMdlId;
    s32 i;
    float scale;
    MGACTOR_PARAM param;
    HuVecF pos;
    HuVecF colPos;
    HuVecF rot;
    Mtx mtx;

    if (lbl_1_data_2F0 == HU3D_MODELID_NONE) {
        if (GWMgTimeGet() == 0) {
            mdlId = Hu3DModelCreateData(DATANUM(DATA_m644, 0x2A));
            breakMdlId = Hu3DModelCreateData(DATANUM(DATA_m644, 0x35));
        }
        else {
            mdlId = Hu3DModelCreateData(DATANUM(DATA_m644, 0x2B));
            breakMdlId = Hu3DModelCreateData(DATANUM(DATA_m644, 0x34));
        }
        for (i = 0; i < 8; i++) {
            lbl_1_data_2E0[i] = Hu3DJointMotionData(mdlId, lbl_1_data_2C0[i]);
        }
        lbl_1_data_2F4 = Hu3DJointMotionData(breakMdlId, DATANUM(DATA_m644, 0x36));
        lbl_1_data_2F0 = mdlId;
        lbl_1_data_2F2 = breakMdlId;
    }
    else {
        mdlId = Hu3DModelLink(lbl_1_data_2F0);
        breakMdlId = Hu3DModelLink(lbl_1_data_2F2);
    }
    rock->mdlId = mdlId;
    rock->breakMdlId = breakMdlId;
    Hu3DModelCameraSet(mdlId, camBit[grp]);
    if (rock->grpNo == 0 || rock->grpNo == 9) {
        Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
    }
    else {
        Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
    }
    Hu3DMotionSet(mdlId, lbl_1_data_2E0[0]);
    Hu3DMotionTimeSet(mdlId, 0.0f);
    scale = fn_1_6570(rock->type);
    Hu3DModelScaleSet(mdlId, scale, scale, scale);
    Hu3DModelLayerSet(mdlId, 3);
    Hu3DModelCameraSet(breakMdlId, camBit[grp]);
    Hu3DModelAttrSet(breakMdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(breakMdlId, HU3D_MOTATTR_PAUSE);
    Hu3DMotionSet(breakMdlId, lbl_1_data_2F4);
    Hu3DModelScaleSet(breakMdlId, scale, scale, scale);
    Hu3DModelLayerSet(breakMdlId, 3);
    param.height = fn_1_6544(rock->type);
    param.radius = fn_1_6518(rock->type);
    param.param = rock->no + 0x80;
    param.type = 5;
    param.attr = 0;
    param.correctHookParam = 0;
    param.narrowHook = fn_1_6FBC;
    param.correctHook = NULL;
    rock->actor = MgActorCreate(&param, -1);
    fn_1_1EA8(rock->grpNo, &pos, mtx);
    Hu3DMtxRotGet(mtx, &rot);
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    colPos.x = 0.0f;
    colPos.y = 0.0f;
    colPos.z = 0.0f;
    fn_1_6398(rock->no, &pos, &colPos);
    PSMTXMultVec(mtx, &pos, &pos);
    PSMTXMultVec(mtx, &colPos, &colPos);
    if (rock->no < 9) {
        lbl_1_bss_3D8[rock->no].pos = pos;
        lbl_1_bss_3D8[rock->no].colPos = colPos;
    }
    OSReport("after: index = %d, pos.x = %f, pos.y = %f, pos.z = %f\n", rock->no, colPos.x, colPos.y, colPos.z);
    MgActorPosSet(rock->actor, &colPos);
    Hu3DModelPosSetV(rock->mdlId, &pos);
    Hu3DModelPosSetV(breakMdlId, &pos);
    Hu3DModelRotSetV(rock->mdlId, &rot);
    rot.y += 180.0f;
    Hu3DModelRotSetV(breakMdlId, &rot);
    Hu3DModelShadowSet(rock->mdlId);
    Hu3DModelShadowSet(breakMdlId);
    MgActorColMaskSet(rock->actor, rock->grp + 0x81);
    obj->objFunc = fn_1_7BCC;
}

void fn_1_7BCC(OMOBJ *obj)
{
    M644_ROCK *rock = obj->data;

    if (Hu3DMotionEndCheck(rock->breakMdlId)) {
        Hu3DModelAttrSet(rock->breakMdlId, HU3D_ATTR_DISPOFF);
        obj->objFunc = NULL;
    }
}

#pragma auto_inline off
void fn_1_7C24(s32 grp, s32 grpNo)
{
    s32 base = grp * 9;
    s32 i;

    for (i = 0; i < 9; i++) {
        if (grpNo == lbl_1_bss_5AC[base + i].grpNo) {
            Hu3DModelAttrReset(lbl_1_bss_5AC[base + i].mdlId, HU3D_ATTR_DISPOFF);
        }
    }
}

#pragma auto_inline reset

/* Third retail file (0x7CB8-0x9190): the carts and their NPCs. */
typedef struct M644Grp_s {
    s32 no;
    s32 stage;
    s16 mdlId;
    s16 npcMdlId;
    s16 npc2MdlId;
    s16 hookMdlId[2];
    s16 state;
    s32 unk14;
    s16 unk18;
    s32 unk1C;
    float speed;
    s32 seNo;
    s32 pitch;
} M644_GRP;

void fn_1_1FB4(s32 no, s32 stage);
void fn_1_205C(s32 no);
void fn_1_20A0(s32 no);
void fn_1_B0(s16 no);
s32 fn_1_7C8(s32 stage);
void fn_1_690(s32 no, s32 arg1);
void fn_1_1510(void);
void fn_1_836C(OMOBJ *obj);
void fn_1_8760(OMOBJ *obj);
void fn_1_8A70(OMOBJ *obj);
void fn_1_8B40(OMOBJ *obj);
void fn_1_8BDC(OMOBJ *obj);
void fn_1_8E5C(OMOBJ *obj);
void fn_1_8FFC(OMOBJ *obj);
int abs(int x);

unsigned int lbl_1_data_3D8[12] = {
    DATANUM(DATA_m644, 0x07), DATANUM(DATA_m644, 0x0C), DATANUM(DATA_m644, 0x08), DATANUM(DATA_m644, 0x0D),
    DATANUM(DATA_m644, 0x09), DATANUM(DATA_m644, 0x0E), DATANUM(DATA_m644, 0x0A), DATANUM(DATA_m644, 0x0F),
    DATANUM(DATA_m644, 0x0B), DATANUM(DATA_m644, 0x10), DATANUM(DATA_m644, 0x11), DATANUM(DATA_m644, 0x12)
};
HU3D_MOTIONID lbl_1_data_408[12] = { HU3D_MOTIONID_NONE };

s16 lbl_1_bss_760;
M644_GRP lbl_1_bss_764[2];

void fn_1_7CB8(M644_GRP *work)
{
    HuVecF up = { 0.0f, 0.0f, 1.0f };
    s32 camBit[2] = { 1, 2 };
    HuVecF target;
    HuVecF pos;
    Mtx mtx;

    fn_1_1EA8(work->stage >> 1, &pos, mtx);
    target = pos;
    pos.y += 3000.0f;
    pos.x -= 200.0f;
    Hu3DShadowMultiPosSet(&pos, &up, &target, camBit[work->no]);
}

s32 fn_1_7D98(void)
{
    s32 i = 0;
    OMOBJ *obj;
    M644_GRP *work;

    for (i = 0; i < 2; i++) {
        obj = omAddObjEx(fn_1_A0(), 0x160, 0, 0, 0, fn_1_836C);
        obj->data = &lbl_1_bss_764[i];
        memset(obj->data, 0, sizeof(M644_GRP));
        work = obj->data;
        work->no = i;
        work->stage = 0;
        work->unk18 = 0;
        work->speed = 1.0f;
        work->seNo = -1;
    }
}

void fn_1_7E5C(HU3D_MODELID mdlId, s32 grpNo, s32 grpIdx)
{
    char *hookName[2] = { "no644douro-P1", "no644douro-P2" };

    lbl_1_bss_764[grpNo].hookMdlId[grpIdx] = mdlId;
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelHookSet(lbl_1_bss_764[grpNo].mdlId, hookName[grpIdx], mdlId);
}

void fn_1_7F50(s16 grpNo)
{
    Hu3DModelHookReset(lbl_1_bss_764[grpNo].mdlId);
}

void fn_1_7F8C(HU3D_MODELID mdlId, s32 grpNo, s32 grpIdx)
{
    char *hookName[2] = { "no644douro-P1", "no644douro-P2" };

    Hu3DModelHookObjReset(lbl_1_bss_764[grpNo].mdlId, hookName[grpIdx]);
}

void fn_1_7FF4(s32 grpNo, s32 grpIdx, HuVecF *pos)
{
    char *hookName[2] = { "no644douro-P1", "no644douro-P2" };

    Hu3DModelObjPosGet(lbl_1_bss_764[grpNo].mdlId, hookName[grpIdx], pos);
}

void fn_1_8064(s32 grpNo, s32 grpIdx, Mtx mtx)
{
    char *hookName[2] = { "no644douro-P1", "no644douro-P2" };

    Hu3DModelObjMtxGet(lbl_1_bss_764[grpNo].mdlId, hookName[grpIdx], mtx);
}

void fn_1_80D4(s32 grpNo, Mtx mtx)
{
    Hu3DModelObjMtxGet(lbl_1_bss_764[grpNo].mdlId, "no644douro-NPC01", mtx);
}

HSF_OBJECT *fn_1_8120(s32 grpNo, s32 grpIdx)
{
    char *hookName[2] = { "no644douro-P1", "no644douro-P2" };
    s32 idx = grpIdx & 1;

    return Hu3DModelObjPtrGet(lbl_1_bss_764[grpNo].mdlId, hookName[idx]);
}

void fn_1_8194(s32 grpNo)
{
    lbl_1_bss_764[grpNo].unk18--;
}

void fn_1_81B4(HU3D_MODELID mdlId, HU3D_MOTIONID motId, BOOL lagF)
{
    s32 grpNo = 0;

    if (mdlId == lbl_1_bss_764[0].mdlId) {
        grpNo = 0;
    }
    else {
        grpNo = 1;
    }
    if (lagF == TRUE) {
        switch (lbl_1_bss_764[grpNo].state) {
            case 0:
                lbl_1_bss_764[grpNo].state = 1;
                fn_1_5444(grpNo);
                break;
            case 1:
                fn_1_54F0(grpNo);
                lbl_1_bss_764[grpNo].state = 2;
                break;
            case 2:
                break;
        }
    }
}

void fn_1_8290(HU3D_MODELID mdlId, HU3D_MOTIONID motId, BOOL lagF)
{
    s32 grpNo = 0;

    if (lagF == TRUE) {
        if (mdlId == lbl_1_bss_764[0].mdlId) {
            grpNo = 0;
        }
        else {
            grpNo = 1;
        }
        switch (lbl_1_bss_764[grpNo].state) {
            case 0:
                lbl_1_bss_764[grpNo].state = 1;
                fn_1_5444(grpNo);
                break;
            case 1:
                lbl_1_bss_764[grpNo].state = 2;
                fn_1_54F0(grpNo);
                break;
            case 2:
                break;
        }
    }
}

static inline void GrpSeStart(M644_GRP *work)
{
    work->pitch = 0;
    if (work->no == 0) {
        work->seNo = HuAudFXPlay(0x7AA);
        HuAudFXPitchSet(work->seNo, work->pitch);
    }
    else {
        work->seNo = HuAudFXPlay(0x7AC);
        HuAudFXPitchSet(work->seNo, work->pitch);
    }
}

void fn_1_836C(OMOBJ *obj)
{
    M644_GRP *work = obj->data;
    s32 no = work->no;
    s32 camBit[2] = { 1, 2 };
    HU3D_MODELID npcMdlId;
    HU3D_MODELID npc2MdlId;
    HU3D_MODELID mdlId;
    s32 i;

    if (no == 0) {
        npcMdlId = Hu3DModelCreateData(DATANUM(DATA_m644, 0x4C));
        npc2MdlId = Hu3DModelCreateData(DATANUM(DATA_m644, 0x4B));
        if (GWMgTimeGet() == 0) {
            mdlId = Hu3DModelCreateData(DATANUM(DATA_m644, 0x13));
        }
        else {
            mdlId = Hu3DModelCreateData(DATANUM(DATA_m644, 0x15));
        }
        for (i = 0; i < 12; i++) {
            lbl_1_data_408[i] = Hu3DJointMotionData(mdlId, lbl_1_data_3D8[i]);
        }
    }
    else {
        if (GWMgTimeGet() == 0) {
            mdlId = Hu3DModelCreateData(DATANUM(DATA_m644, 0x14));
        }
        else {
            mdlId = Hu3DModelCreateData(DATANUM(DATA_m644, 0x16));
        }
        npcMdlId = Hu3DModelLink(lbl_1_bss_764[0].npcMdlId);
        npc2MdlId = Hu3DModelLink(lbl_1_bss_764[0].npc2MdlId);
    }
    work->mdlId = mdlId;
    work->npcMdlId = npcMdlId;
    work->npc2MdlId = npc2MdlId;
    Hu3DMotionSet(mdlId, lbl_1_data_408[0]);
    Hu3DMotionSpeedSet(mdlId, 1.0f);
    Hu3DModelCameraSet(npcMdlId, camBit[no]);
    Hu3DModelCameraSet(npc2MdlId, camBit[no]);
    Hu3DModelCameraSet(mdlId, camBit[no]);
    Hu3DModelLayerSet(mdlId, 4);
    Hu3DModelAttrReset(mdlId, HU3D_MOTATTR_LOOP);
    Hu3DModelAttrSet(npcMdlId, HU3D_MOTATTR_LOOP);
    Hu3DModelAttrSet(npc2MdlId, HU3D_MOTATTR_LOOP);
    Hu3DModelPosSet(npc2MdlId, 420.0f, -1645.0f, -52500.0f);
    Hu3DModelShadowSet(npc2MdlId);
    work->state = 0;
    Hu3DMotionTimingHookSet(mdlId, fn_1_81B4);
    Hu3DModelHookSet(work->mdlId, "no644douro-NPC01", npcMdlId);
    work->unk18 = fn_1_6588(work->stage);
    fn_1_7CB8(work);
    GrpSeStart(work);
    obj->objFunc = fn_1_8760;
}

void fn_1_8760(OMOBJ *obj)
{
    M644_GRP *work = obj->data;
    s32 no = work->no;
    float time;
    float pitchTime;
    s16 pitch;
    float slowTime;
    HU3D_MOTIONID motId;

    if (work->stage == 2) {
        time = Hu3DMotionTimeGet(work->mdlId);
        if (129.0f < time && time < 131.0f) {
            fn_1_7C24(work->no, work->stage >> 1);
        }
    }
    pitchTime = Hu3DMotionTimeGet(work->mdlId);
    pitch = 8191 - abs((s16)(8191.0f * (pitchTime - 130.0f) / 130.0f));
    if (pitch < 0) {
        pitch = 0;
    }
    if (pitch > 8191) {
        pitch = 8191;
    }
    HuAudFXPitchSet(work->seNo, pitch);
    if (Hu3DMotionTimeGet(work->mdlId) == 260.0f) {
        if (work->no == 0) {
            HuAudFXPlay(0x7AB);
        }
        else {
            HuAudFXPlay(0x7AD);
        }
    }
    if (Hu3DMotionEndCheck(work->mdlId)) {
        fn_1_51B4(work->no, 2);
        obj->objFunc = fn_1_8A70;
    }
    if (work->unk1C == 1) {
        slowTime = Hu3DMotionTimeGet(work->mdlId);
        motId = Hu3DMotionIDGet(work->mdlId);
        if ((motId == lbl_1_data_408[0] || motId == lbl_1_data_408[2] || motId == lbl_1_data_408[4] || motId == lbl_1_data_408[6]
                || motId == lbl_1_data_408[8] || motId == lbl_1_data_408[10])
            && slowTime < 249.0f) {
            Hu3DMotionSpeedSet(work->mdlId, work->speed);
            work->speed -= 0.02f;
            if (work->seNo != -1) {
                HuAudFXVolSet(work->seNo, 127.0f * work->speed);
            }
            if (work->speed < 0.0f) {
                work->speed = 0.0f;
                HuAudFXStop(work->seNo);
                work->seNo = -1;
            }
        }
        fn_1_205C(work->no);
    }
}

void fn_1_8A70(OMOBJ *obj)
{
    M644_GRP *work = obj->data;

    if (fn_1_65A4(work->no, work->stage, 0) <= 0.0f && fn_1_65A4(work->no, work->stage, 1) <= 0.0f
        && fn_1_65A4(work->no, work->stage, 2) <= 0.0f) {
        work->stage++;
        fn_1_51B4(work->no, 3);
        obj->objFunc = fn_1_8B40;
    }
}

void fn_1_8B40(OMOBJ *obj)
{
    M644_GRP *work = obj->data;

    if (fn_1_5210(work->no) == 0) {
        Hu3DMotionSet(work->mdlId, lbl_1_data_408[work->stage]);
        work->state = 0;
        Hu3DMotionTimingHookSet(work->mdlId, fn_1_8290);
        fn_1_51B4(work->no, 4);
        work->state = 0;
        obj->objFunc = fn_1_8BDC;
    }
}

void fn_1_8BDC(OMOBJ *obj)
{
    M644_GRP *work = obj->data;

    if (Hu3DMotionEndCheck(work->mdlId)) {
        work->stage++;
        work->unk18 = fn_1_6588(work->stage);
        Hu3DMotionSet(work->mdlId, lbl_1_data_408[work->stage]);
        Hu3DMotionTimeSet(work->mdlId, 0.0f);
        fn_1_690(work->no, fn_1_7C8(work->stage));
        if (work->stage == 10) {
            fn_1_51B4(work->no, 5);
            GrpSeStart(work);
            obj->objFunc = fn_1_8E5C;
        }
        else {
            fn_1_1FB4(work->no, work->stage);
            fn_1_51B4(work->no, 1);
            Hu3DMotionTimingHookSet(work->mdlId, fn_1_81B4);
            work->state = 0;
            fn_1_7CB8(work);
            GrpSeStart(work);
            if (work->stage != 2) {
                fn_1_7C24(work->no, work->stage >> 1);
            }
            obj->objFunc = fn_1_8760;
        }
    }
}

void fn_1_8E5C(OMOBJ *obj)
{
    M644_GRP *work = obj->data;
    float time;

    if (work->unk1C == 1) {
        time = Hu3DMotionTimeGet(work->mdlId);
        if (time < 249.0f) {
            Hu3DMotionSpeedSet(work->mdlId, work->speed);
            work->speed -= 0.02f;
            if (work->seNo != -1) {
                HuAudFXVolSet(work->seNo, 127.0f * work->speed);
            }
            if (work->speed < 0.0f) {
                work->speed = 0.0f;
                HuAudFXStop(work->seNo);
                work->seNo = -1;
            }
        }
        fn_1_205C(work->no);
    }
    else if (Hu3DMotionTimeGet(work->mdlId) == 160.0f) {
        if (work->no == 0) {
            HuAudFXPlay(0x7AB);
        }
        else {
            HuAudFXPlay(0x7AD);
        }
    }
    if (MgSeqModeGet() == 5 && Hu3DMotionTimeGet(work->mdlId) >= 180.0f) {
        lbl_1_bss_760 = 1;
        fn_1_B0(work->no);
        obj->objFunc = fn_1_8FFC;
        MgSeqModeNext();
    }
}

void fn_1_8FFC(OMOBJ *obj)
{
    M644_GRP *work = obj->data;

    if (MgSeqModeGet() == 7) {
        if (MgSeqFrameNoGet() == 0) {
            HuAudFXAllStop();
            WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 60);
        }
        if (MgSeqFrameNoGet() == 60) {
            fn_1_1510();
            WipeCreate(WIPE_MODE_IN, 5, 60);
            OSReport("Set.\n");
            Hu3DModelPosSet(work->npc2MdlId, 0.0f, 0.0f, 0.0f);
            Hu3DModelHookSet(work->mdlId, "no644douro-NPC02B", work->npc2MdlId);
            Hu3DMotionSet(work->mdlId, lbl_1_data_408[11]);
            Hu3DMotionTimeSet(work->mdlId, 0.0f);
            fn_1_690(work->no, fn_1_7C8(work->stage + 1));
            fn_1_20A0(work->no);
        }
    }
}

s16 fn_1_9114(void)
{
    return lbl_1_bss_760;
}

s32 fn_1_9124(s32 grpNo)
{
    return lbl_1_bss_764[grpNo].stage;
}

void fn_1_913C(s32 grpNo)
{
    lbl_1_bss_764[grpNo].unk1C = 1;
    lbl_1_bss_764[grpNo].speed = 1.0f;
}

float fn_1_9178(s32 grpNo)
{
    return lbl_1_bss_764[grpNo].speed;
}


/* Fourth retail file (0x9190-0x96B4): the progress gauge. */
typedef struct M644Gauge_s {
    s16 espId[20];
    s32 count[2];
} M644_GAUGE;

void fn_1_91F4(OMOBJ *obj);
void fn_1_9614(void);

unsigned int lbl_1_data_468[19] = {
    DATANUM(DATA_m644, 0x49), DATANUM(DATA_m644, 0x4A), DATANUM(DATA_m644, 0x46), DATANUM(DATA_m644, 0x48),
    DATANUM(DATA_m644, 0x47), DATANUM(DATA_m644, 0x47), DATANUM(DATA_m644, 0x47), DATANUM(DATA_m644, 0x47),
    DATANUM(DATA_m644, 0x47), DATANUM(DATA_m644, 0x47), DATANUM(DATA_m644, 0x47), DATANUM(DATA_m644, 0x47),
    DATANUM(DATA_m644, 0x47), DATANUM(DATA_m644, 0x47), DATANUM(DATA_m644, 0x47), DATANUM(DATA_m644, 0x47),
    DATANUM(DATA_m644, 0x47), DATANUM(DATA_m644, 0x47), DATANUM(DATA_m644, 0x47)
};
s32 lbl_1_data_4B4[19] = {
    30000 - 2, 30000 - 2, 30000 - 1, 30000 - 1, 30000, 30000, 30000, 30000, 30000, 30000,
    30000, 30000, 30000, 30000, 30000, 30000, 30000, 30000, 30000
};

M644_GAUGE lbl_1_bss_7C0;

void fn_1_9190(void)
{
    OMOBJ *obj = omAddObjEx(fn_1_A0(), 0x210, 0, 0, 0, fn_1_91F4);
    obj->data = &lbl_1_bss_7C0;
    memset(obj->data, 0, sizeof(M644_GAUGE));
}

void fn_1_91F4(OMOBJ *obj)
{
    M644_GAUGE *work = obj->data;
    s32 i;

    for (i = 0; i < 19; i++) {
        work->espId[i] = espEntry(lbl_1_data_468[i], lbl_1_data_4B4[i], 0);
    }
    espPosSet(work->espId[2], 288.0f, 416.0f);
    espPosSet(work->espId[3], 288.0f, 98.0f);
    for (i = 0; i < 15; i++) {
        espPosSet(work->espId[i + 4], 288.0f, 16.0f + 32.0f * i);
    }
    espPosSet(work->espId[0], 274.0f, 432.0f);
    espPosSet(work->espId[1], 302.0f, 432.0f);
    fn_1_9614();
    obj->objFunc = NULL;
}

void fn_1_9380(OMOBJ *obj)
{
    M644_GAUGE *work = obj->data;
    float posY;

    posY = 432.0f - 328.0f * (work->count[0] / 1500.0f);
    espPosSet(work->espId[0], 274.0f, posY);
    posY = 432.0f - 328.0f * (work->count[1] / 1500.0f);
    espPosSet(work->espId[1], 302.0f, posY);
}

void fn_1_94A4(s32 grpNo)
{
    float posY0;
    float posY1;

    lbl_1_bss_7C0.count[grpNo]++;
    if (grpNo == 0) {
        posY0 = 432.0f - 328.0f * (lbl_1_bss_7C0.count[0] / 1500.0f);
        espPosSet(lbl_1_bss_7C0.espId[0], 274.0f, posY0);
    }
    else {
        posY1 = 432.0f - 328.0f * (lbl_1_bss_7C0.count[1] / 1500.0f);
        espPosSet(lbl_1_bss_7C0.espId[1], 302.0f, posY1);
    }
}

void fn_1_9614(void)
{
    s32 i;

    for (i = 0; i < 19; i++) {
        espDispOff(lbl_1_bss_7C0.espId[i]);
    }
}

void fn_1_9664(void)
{
    s32 i;

    for (i = 0; i < 19; i++) {
        espDispOn(lbl_1_bss_7C0.espId[i]);
    }
}

s32 fn_1_96B4(s32 grpNo)
{
    return lbl_1_bss_7C0.count[grpNo];
}

/* @@END@@ */
