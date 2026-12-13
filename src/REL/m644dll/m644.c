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
        work->unk34 = 0;
        work->unk36 = 0;
        work->unk38 = -1;
        work->unk40 = lbl_1_data_178[work->comDif];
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
    if (lbl_1_bss_78[no].unk38 == lbl_1_bss_78[no].partner->unk38) {
        lbl_1_bss_78[no].partner->unk38 = -1;
    }
    lbl_1_bss_78[no].unk38 = -1;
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
    work->player = MgPlayerCreate(work->no, &param, 4, camBit[work->grpNo], ~MGPLAYER_ACTFLAG_HIPDROP, lbl_1_data_188);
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
        fn_1_1EA8(no >> 1, &target, work->mtx);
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

/* @@END@@ */
