/* @@HEAD@@ */
#include "game/actman.h"
#include "game/audio.h"
#include "game/charman.h"
#include "game/data.h"
#include "game/esprite.h"
#include "game/frand.h"
#include "game/gamemes.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/mgscore.h"
#include "game/object.h"
#include "game/pad.h"
#include "game/wipe.h"
#include "math.h"
#include "string.h"
#include "dolphin.h"

#include "datadir_enum.h"

#define M679_CELL(pos) ((s32)((pos) / 300.0f))
#define M679_CELLPOS(no) (150.0f + 300.0f * (no))

typedef struct M679Wall_s {
    u8 dir[4]; /* z-, z+, x-, x+ */
} M679_WALL;

typedef struct M679Cell_s {
    s16 x;
    s16 z;
} M679_CELLNO;

typedef struct M679Stage_s {
    s16 no;                 /* 0x000 */
    HU3D_MODELID mdlId;     /* 0x002 */
    HU3D_MODELID wallMdlId; /* 0x004 */
    u8 size;                /* 0x006 */
    M679_WALL wall[16 * 16]; /* 0x007 */
    s16 unk408;
    s16 unk40A;
    s16 goalX;  /* 0x40C */
    s16 goalZ;  /* 0x40E */
    s16 startX; /* 0x410 */
    s16 startZ; /* 0x412 */
    s16 npcX;   /* 0x414 */
    s16 npcZ;   /* 0x416 */
} M679_STAGE;

typedef struct M679Player_s {
    s16 playerNo;       /* 0x00 */
    HU3D_MODELID mdlId; /* 0x02 */
    s16 charNo;         /* 0x04 */
    s16 padNo;          /* 0x06 */
    u8 unk08[0x20];
    MGPLAYER *player; /* 0x28 */
    s16 timer;        /* 0x2C */
    float shiftTime;  /* 0x30 */
    float shadowLvl;  /* 0x34 */
    s32 clearF;       /* 0x38 */
    s32 moveF;        /* 0x3C */
    s32 unk40;        /* 0x40 */
    s32 unk44;        /* 0x44 */
    s16 stageNo;      /* 0x48 */
    s16 npcNum;       /* 0x4A */
    s32 getF[5];      /* 0x4C */
    s16 score;        /* 0x60 */
    s16 unk62;        /* 0x62 */
    s16 unk64;        /* 0x64 */
} M679_PLAYER;

typedef struct M679Npc_s {
    s16 no;                /* 0x00 */
    HU3D_MODELID mdlId;    /* 0x02 */
    HU3D_MOTIONID motId[4]; /* 0x04 */
    s16 sprId;             /* 0x0C */
    s16 stageNo;           /* 0x0E */
    s16 orderNo;           /* 0x10 */
    s32 state;             /* 0x14 */
    s16 timer;             /* 0x18 */
    s16 unk1A;             /* 0x1A */
    M679_PLAYER *target;   /* 0x1C */
    s16 targetNo;          /* 0x20 */
    HU3D_MODELID targetMdlId; /* 0x22 */
    s16 unk24;             /* 0x24 */
    s32 avoidF;            /* 0x28 */
    s16 cellX;             /* 0x2C */
    s16 cellZ;             /* 0x2E */
    HuVecF avoidPos;       /* 0x30 */
    s16 historyNo;         /* 0x3C */
} M679_NPC;

typedef struct M679History_s {
    HuVecF pos;
    HuVecF rot;
    M679_CELLNO cell;
    s32 unk1C;
} M679_HISTORY;

typedef struct M679Timer_s {
    HUSPR_GROUPID boxId; /* 0x00 */
    s16 time;            /* 0x02 */
    s32 onF;             /* 0x04 */
    s16 blinkMax;        /* 0x08 */
    s16 blinkTime;       /* 0x0A */
    s16 blinkSpeed;      /* 0x0C */
    s16 blinkCol;        /* 0x0E */
    s32 blinkDir;        /* 0x10 */
    MGSCORE *minScore;   /* 0x14 */
    MGSCORE *secScore;   /* 0x18 */
} M679_TIMER;

M679_PLAYER lbl_1_bss_7E6C;
M679_NPC lbl_1_bss_7D2C[5];
M679_STAGE lbl_1_bss_68B4[5];
M679_TIMER lbl_1_bss_6160;
s16 lbl_1_bss_6100[10];
s16 lbl_1_bss_60EC[10];
M679_HISTORY lbl_1_bss_E4[6][128];
HU3D_MODELID lbl_1_bss_E2;
HU3D_MODELID lbl_1_bss_DE;
s32 lbl_1_bss_14;
s32 lbl_1_bss_10;

unsigned int lbl_1_data_30[17] = {
    0x930017, 0x930001, 0x930002, 0x930003, 0x930004, 0x930005, 0x930038, 0x930024, 0x930007,
    0x930000, 0x93000F, 0x930010, 0x930011, 0x930012, 0x930016, 0x930016, 0,
};
s32 lbl_1_data_74[5][4] = {
    { 0x8A001D, 0x8A001E, 0x8A001F, 0x8A0020 },
    { 0x8A0022, 0x8A0023, 0x8A0024, 0x8A0025 },
    { 0x8A0027, 0x8A0028, 0x8A0029, 0x8A002A },
    { 0x8A002C, 0x8A002D, 0x8A002E, 0x8A002F },
    { 0x8A0031, 0x8A0032, 0x8A0033, 0x8A0034 },
};
s32 lbl_1_data_C4 = 1;
s32 lbl_1_data_C8 = 1;
s32 lbl_1_data_CC = -1;

int rand8(void);
int abs(int);

OMOBJMAN *fn_1_A0(void);
void fn_1_3FA4(OMOBJ *obj);
void fn_1_50D4(s32 no);
s32 fn_1_5DF0(MGACTOR *actor, HuVecF *pos);

/* @@PART1@@ */
/* @@PART2@@ */
void fn_1_6BD0(MGACTOR *actor);
s32 fn_1_6E48(void);
void fn_1_6E50(OMOBJ *obj);
void fn_1_6EB4(OMOBJ *obj);
void fn_1_70EC(OMOBJ *obj);
void fn_1_7270(OMOBJ *obj);
void fn_1_732C(OMOBJ *obj);
void fn_1_742C(OMOBJ *obj);
void fn_1_74EC(OMOBJ *obj);
s32 fn_1_7798(void);
s32 fn_1_7AF4(s32 no, HuVecF *pos, HuVecF *rot);
void fn_1_7D94(void);
void fn_1_7E38(OMOBJ *obj);
void fn_1_8DC8(OMOBJ *obj);
void fn_1_9430(OMOBJ *obj);
void fn_1_95A4(void);
void fn_1_96F4(s32 no, HuVecF *pos);
s32 fn_1_97CC(s32 no, M679_CELLNO *cell, HuVecF *pos);
void fn_1_9AA0(M679_NPC *npc, s16 motNo, u32 attr);
float fn_1_9B04(M679_NPC *npc);
s32 fn_1_9C18(HuVecF *in, HuVecF *out);
s32 fn_1_9D70(M679_NPC *npc, HuVecF *target, float speed, float radius);
void fn_1_A09C(OMOBJ *obj);
void fn_1_AB08(OMOBJ *obj);
s32 fn_1_AB9C(s32 x, s32 z);
s32 fn_1_AD40(s32 no);
void fn_1_B1F8(M679_NPC *npc);
void fn_1_C100(M679_NPC *npc);
void fn_1_C7C4(OMOBJ *obj);
void fn_1_C89C(OMOBJ *obj);
void fn_1_C8C0(OMOBJ *obj);
void fn_1_CDD0(void);
void fn_1_D0B0(void);
void fn_1_D144(void);
void fn_1_D37C(OMOBJ *obj);
void fn_1_D6A0(void);
void fn_1_D6B4(void);
s32 fn_1_D6C8(void);
void fn_1_D700(void);
void fn_1_D750(void);
void fn_1_D7A0(void);
void fn_1_D7E0(void);
s32 fn_1_D820(void);
s32 fn_1_D830(void);

static inline void WallGet(s32 x, s32 z, M679_WALL *wall)
{
    *wall = lbl_1_bss_68B4[lbl_1_bss_7E6C.stageNo].wall[x + z * 16];
}

void fn_1_6BD0(MGACTOR *actor)
{
    HuVecF norm;
    HuVecF pos;
    u32 code;
    M679_WALL wall;
    s32 x;
    s32 z;

    MgActorPosGet(actor, &pos);
    x = M679_CELL(pos.x);
    z = M679_CELL(pos.z);
    if (MgActorColCodeGet(actor, &code) && (code & 0x100)) {
        WallGet(x, z, &wall);
        MgActorColNormalGet(actor, &norm);
        if ((1.0f == norm.x && wall.dir[2] == 0) || (-1.0f == norm.x && wall.dir[3] == 0)) {
            if (M679_CELLPOS(z) < pos.z) {
                actor->velWorld.z = -4.0f;
            }
            else {
                actor->velWorld.z = 4.0f;
            }
        }
        if ((1.0f == norm.z && wall.dir[0] == 0) || (-1.0f == norm.z && wall.dir[1] == 0)) {
            if (M679_CELLPOS(x) < pos.x) {
                actor->velWorld.x = -4.0f;
            }
            else {
                actor->velWorld.x = 4.0f;
            }
        }
    }
}

s32 fn_1_6E48(void)
{
    return 1;
}

void fn_1_6E50(OMOBJ *obj)
{
    if (lbl_1_data_C8 == 0) {
        fn_1_50D4(0);
        lbl_1_data_CC = HuAudSStreamPlay(91);
        obj->objFunc = fn_1_7270;
    }
}

void fn_1_6EB4(OMOBJ *obj)
{
    s32 i;

    if (fn_1_D6C8() == 1) {
        if (lbl_1_data_CC != -1) {
            HuAudSStreamFadeOut(lbl_1_data_CC, 1000);
            lbl_1_data_CC = -1;
        }
        WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 60);
        obj->objFunc = fn_1_70EC;
    }
    else {
        if (lbl_1_bss_7E6C.timer == 0) {
            MgPlayerDespawn(lbl_1_bss_7E6C.player);
            CharMotionShiftSet(lbl_1_bss_7E6C.charNo, lbl_1_bss_7E6C.player->omObj->mtnId[7], 0.0f, 30.0f, HU3D_MOTATTR_NONE);
            lbl_1_bss_7E6C.shiftTime = Hu3DMotionShiftMaxTimeGet(lbl_1_bss_7E6C.mdlId);
            for (i = 0; i < 5; i++) {
                lbl_1_bss_7D2C[i].state = 5;
            }
            Hu3DModelAttrReset(lbl_1_bss_60EC[6], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrReset(lbl_1_bss_60EC[6], HU3D_MOTATTR_PAUSE);
        }
        if (lbl_1_bss_7E6C.shiftTime < lbl_1_bss_7E6C.timer && lbl_1_bss_7E6C.timer > 30.0f + lbl_1_bss_7E6C.shiftTime) {
            WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 60);
            obj->objFunc = fn_1_70EC;
        }
        lbl_1_bss_7E6C.timer++;
    }
}

void fn_1_70EC(OMOBJ *obj)
{
    s32 score;
    s32 i;
    s32 j;
    s32 time;

    if (WipeCheck() != 1) {
        if (lbl_1_bss_7E6C.clearF == 1) {
            lbl_1_bss_7E6C.stageNo++;
        }
        lbl_1_data_C8 = 1;
        fn_1_D750();
        Hu3DModelAttrSet(lbl_1_bss_7E6C.mdlId, HU3D_ATTR_DISPOFF);
        score = lbl_1_bss_7E6C.stageNo;
        if (lbl_1_bss_7E6C.stageNo == 5) {
            score += lbl_1_bss_7E6C.npcNum;
            if (lbl_1_bss_7E6C.npcNum == 5) {
                time = 18000 - lbl_1_bss_6160.time;
                for (i = 0; i < 5; i++) {
                    if (time > 18000 - (i + 1) * 1800) {
                        break;
                    }
                }
                score += i;
            }
        }
        lbl_1_bss_7E6C.score = score;
        Hu3DModelAttrSet(lbl_1_bss_7E6C.mdlId, HU3D_ATTR_DISPOFF);
        for (j = 0; j < 5; j++) {
            Hu3DModelAttrSet(lbl_1_bss_7D2C[j].mdlId, HU3D_ATTR_DISPOFF);
            espDispOff(lbl_1_bss_7D2C[j].sprId);
        }
        obj->objFunc = NULL;
    }
}

void fn_1_7270(OMOBJ *obj)
{
    HuVecF push = { 0.0f, 80.0f, 0.0f };

    lbl_1_bss_7E6C.moveF = 1;
    lbl_1_bss_7E6C.unk40 = 1;
    fn_1_7D94();
    MgPlayerModeSet(lbl_1_bss_7E6C.player, MGPLAYER_MODE_JUMP);
    MgActorPushSet(lbl_1_bss_7E6C.player->actor, &push);
    Hu3DModelAttrReset(lbl_1_bss_E2, HU3D_MOTATTR_PAUSE);
    obj->objFunc = fn_1_732C;
}

void fn_1_732C(OMOBJ *obj)
{
    HuVecF pos;
    HuVecF rot;

    if (36.0f == Hu3DMotionTimeGet(lbl_1_bss_E2)) {
        HuAudFXPlay(0x8FD);
    }
    if (lbl_1_bss_7E6C.player->mode != MGPLAYER_MODE_JUMP) {
        fn_1_D700();
        fn_1_D6A0();
        MgPlayerComStkOff(lbl_1_bss_7E6C.player);
        MgActorPosGet(lbl_1_bss_7E6C.player->actor, &pos);
        Hu3DModelRotGet(lbl_1_bss_7E6C.mdlId, &rot);
        fn_1_7AF4(0, &pos, &rot);
        lbl_1_bss_7E6C.unk40 = 0;
        obj->objFunc = fn_1_7E38;
    }
    else {
        MgPlayerPadSet(lbl_1_bss_7E6C.player, 0, 0, 0, 0x100);
    }
}

void fn_1_742C(OMOBJ *obj)
{
    HuVecF pos;
    s32 stageNo;

    stageNo = lbl_1_bss_7E6C.stageNo;
    Hu3DModelPosGet(lbl_1_bss_7E6C.mdlId, &pos);
    if (lbl_1_bss_7E6C.getF[stageNo] != 1 || lbl_1_bss_7D2C[stageNo].state == 4) {
        MgPlayerSpawn(lbl_1_bss_7E6C.player, &pos);
        MgPlayerPosSet(lbl_1_bss_7E6C.player, &pos);
        fn_1_D6A0();
        obj->objFunc = fn_1_7E38;
    }
}

void fn_1_74EC(OMOBJ *obj)
{
    HuVecF pos;

    if (lbl_1_bss_7E6C.timer < 3) {
        Hu3DModelPosGet(lbl_1_bss_7D2C[lbl_1_bss_7E6C.stageNo].mdlId, &pos);
        MgPlayerVecChase(lbl_1_bss_7E6C.player, &pos, 1.0f, 0.0f);
    }
    if (lbl_1_bss_7E6C.timer == 3) {
        MgPlayerComStkOff(lbl_1_bss_7E6C.player);
        MgPlayerDespawn(lbl_1_bss_7E6C.player);
        CharMotionShiftSet(lbl_1_bss_7E6C.charNo, lbl_1_bss_7E6C.player->omObj->mtnId[7], 0.0f, 20.0f, HU3D_MOTATTR_NONE);
        lbl_1_bss_7E6C.shiftTime = Hu3DMotionShiftMaxTimeGet(lbl_1_bss_7E6C.mdlId);
    }
    lbl_1_bss_7E6C.timer++;
    if (lbl_1_bss_7E6C.timer >= 3 && lbl_1_bss_7E6C.shiftTime < lbl_1_bss_7E6C.timer) {
        if (lbl_1_bss_7E6C.timer > lbl_1_bss_7E6C.shiftTime && lbl_1_bss_7E6C.player->omObj->mtnId[0] != CharMotionShiftIDGet(lbl_1_bss_7E6C.charNo)) {
            CharMotionShiftSet(lbl_1_bss_7E6C.charNo, lbl_1_bss_7E6C.player->omObj->mtnId[0], 0.0f, 4.0f, HU3D_MOTATTR_NONE);
        }
        if (lbl_1_bss_7E6C.timer > 10.0f + lbl_1_bss_7E6C.shiftTime) {
            obj->objFunc = fn_1_742C;
        }
    }
}

s32 fn_1_7798(void)
{
    HuVecF pos;
    HuVecF npcPos;
    HuVecF modelPos;
    s32 x;
    s32 z;
    s32 npcX;
    s32 npcZ;
    float dist;

    if (lbl_1_bss_7D2C[lbl_1_bss_7E6C.stageNo].state != 1) {
        return 0;
    }
    MgActorPosGet(lbl_1_bss_7E6C.player->actor, &pos);
    x = M679_CELL(pos.x);
    z = M679_CELL(pos.z);
    Hu3DModelPosGet(lbl_1_bss_7D2C[lbl_1_bss_7E6C.stageNo].mdlId, &npcPos);
    npcX = M679_CELL(npcPos.x);
    npcZ = M679_CELL(npcPos.z);
    dist = VECDistance(&pos, &npcPos);
    if (dist < 140.0) {
        MgPlayerComStkOn(lbl_1_bss_7E6C.player);
        MgPlayerVecChase(lbl_1_bss_7E6C.player, &npcPos, 1.0f, 0.0f);
        lbl_1_bss_7D2C[lbl_1_bss_7E6C.stageNo].state = 2;
        lbl_1_bss_7D2C[lbl_1_bss_7E6C.stageNo].cellX = -1;
        lbl_1_bss_7D2C[lbl_1_bss_7E6C.stageNo].cellZ = -1;
        lbl_1_bss_7D2C[lbl_1_bss_7E6C.stageNo].unk24 = -1;
        lbl_1_bss_7E6C.timer = 0;
        lbl_1_bss_7E6C.moveF = 0;
        Hu3DModelPosGet(lbl_1_bss_7E6C.mdlId, &modelPos);
        lbl_1_bss_7D2C[lbl_1_bss_7E6C.stageNo].orderNo = lbl_1_bss_7E6C.npcNum;
        lbl_1_bss_7D2C[lbl_1_bss_7E6C.stageNo].target = &lbl_1_bss_7E6C;
        lbl_1_bss_7D2C[lbl_1_bss_7E6C.stageNo].targetMdlId = lbl_1_bss_7E6C.mdlId;
        lbl_1_bss_7D2C[lbl_1_bss_7E6C.stageNo].targetNo = 0;
        lbl_1_bss_7E6C.npcNum++;
        lbl_1_bss_7E6C.getF[lbl_1_bss_7E6C.stageNo] = 1;
        espDispOn(lbl_1_bss_7D2C[lbl_1_bss_7E6C.stageNo].sprId);
        return 1;
    }
    return 0;
}

s32 fn_1_7AF4(s32 no, HuVecF *pos, HuVecF *rot)
{
    M679_HISTORY history;
    M679_CELLNO cell;
    s32 i;

    cell.x = M679_CELL(pos->x);
    cell.z = M679_CELL(pos->z);
    history.pos = *pos;
    if (rot == NULL) {
        history.rot.x = 0.0f;
        history.rot.y = 0.0f;
        history.rot.z = 0.0f;
    }
    else {
        history.rot = *rot;
    }
    history.cell = cell;
    if (fabs(history.pos.x - lbl_1_bss_E4[no][0].pos.x) >= 4.0 || fabs(history.pos.z - lbl_1_bss_E4[no][0].pos.z) >= 4.0) {
        for (i = 127; i >= 1; i--) {
            lbl_1_bss_E4[no][i] = lbl_1_bss_E4[no][i - 1];
        }
        lbl_1_bss_E4[no][0] = history;
        return 1;
    }
    return 0;
}

void fn_1_7D94(void)
{
    HuVecF up = { 0.0f, 1.0f, 0.0f };
    HuVecF target;
    HuVecF pos;

    MgActorPosGet(lbl_1_bss_7E6C.player->actor, &pos);
    target = pos;
    pos.z -= 100.0f;
    pos.y = 3000.0f;
    Hu3DShadowPosSet(&pos, &up, &target);
}

void fn_1_7E38(OMOBJ *obj)
{
    s32 hitF;

    hitF = 0;
    lbl_1_bss_7E6C.player->actor->velWorld.x = 0.0f;
    lbl_1_bss_7E6C.player->actor->velWorld.y = 0.0f;
    lbl_1_bss_7E6C.player->actor->velWorld.z = 0.0f;
    if (fn_1_D6C8() == 1) {
        lbl_1_data_C4 = 1;
        lbl_1_bss_7E6C.moveF = 0;
        MgPlayerComStkOn(lbl_1_bss_7E6C.player);
        obj->objFunc = fn_1_6EB4;
        return;
    }
    if (HuPadBtnDown[lbl_1_bss_7E6C.playerNo] & 0x2000) {
        fn_1_D7E0();
        if (lbl_1_data_C4 == 1) {
            MgPlayerComStkOff(lbl_1_bss_7E6C.player);
            MgPlayerAttrReset(lbl_1_bss_7E6C.player, MGPLAYER_ATTR_MOVEOFF);
        }
        else {
            HuVecF up = { 0.0f, 0.0f, -1.0f };
            HuVecF target;
            HuVecF camPos;

            Hu3DModelPosGet(lbl_1_bss_68B4[lbl_1_bss_7E6C.stageNo].mdlId, &camPos);
            target = camPos;
            camPos.y = 6000.0f;
            Hu3DShadowPosSet(&camPos, &up, &target);
            MgPlayerComStkOn(lbl_1_bss_7E6C.player);
            MgPlayerAttrSet(lbl_1_bss_7E6C.player, MGPLAYER_ATTR_MOVEOFF);
            lbl_1_bss_7E6C.moveF = 0;
        }
    }
    if (lbl_1_data_C4 != 0) {
        HuVecF pos;
        HuVecF rot;
        HuVecF stk;
        HuVecF actorPos;
        s32 x;
        s32 z;
        s32 playerX;
        s32 playerZ;
        float scale;

        fn_1_7D94();
        fn_1_AD40(0);
        if (lbl_1_bss_7E6C.player->motNo == 0) {
            lbl_1_bss_7E6C.moveF = 0;
        }
        else {
            stk.x = HuPadStkXf[lbl_1_bss_7E6C.padNo];
            stk.z = HuPadStkYf[lbl_1_bss_7E6C.padNo];
            stk.y = 0.0f;
            if (VECMag(&stk) < 0.8f) {
                scale = 0.8f / VECMag(&stk);
                VECScale(&stk, &stk, scale);
                if (stk.x > 1.0f) {
                    stk.x = 1.0f;
                }
                if (stk.z > 1.0f) {
                    stk.z = 1.0f;
                }
                MgPlayerPadSet(lbl_1_bss_7E6C.player, 56.0f * stk.x, 56.0f * stk.z, 0, 0);
            }
            lbl_1_bss_7E6C.moveF = 1;
            MgActorPosGet(lbl_1_bss_7E6C.player->actor, &pos);
            Hu3DModelRotGet(lbl_1_bss_7E6C.mdlId, &rot);
            x = M679_CELL(pos.x);
            z = M679_CELL(pos.z);
            hitF = fn_1_5DF0(lbl_1_bss_7E6C.player->actor, &pos);
            MgActorPosSetRaw(lbl_1_bss_7E6C.player->actor, &pos);
            fn_1_6BD0(lbl_1_bss_7E6C.player->actor);
            if (fn_1_7AF4(0, &pos, &rot) == 0) {
                lbl_1_bss_7E6C.moveF = 0;
            }
        }
        MgActorPosGet(lbl_1_bss_7E6C.player->actor, &actorPos);
        playerX = M679_CELL(actorPos.x);
        playerZ = M679_CELL(actorPos.z);
        if (playerX == lbl_1_bss_68B4[lbl_1_bss_7E6C.stageNo].goalX && playerZ == lbl_1_bss_68B4[lbl_1_bss_7E6C.stageNo].goalZ) {
            lbl_1_bss_7E6C.player->actor->velWorld.x = 0.0f;
            lbl_1_bss_7E6C.player->actor->velWorld.y = 0.0f;
            lbl_1_bss_7E6C.player->actor->velWorld.z = 0.0f;
            lbl_1_bss_7E6C.unk44 = 0;
            lbl_1_bss_7E6C.moveF = 0;
            fn_1_D6B4();
            MgPlayerComStkOn(lbl_1_bss_7E6C.player);
            MgActorGravitySet((MGACTOR *)lbl_1_bss_7E6C.player, 450.0f);
            MgPlayerModeSet(lbl_1_bss_7E6C.player, MGPLAYER_MODE_JUMP);
            CharModelVoiceFlagSet(lbl_1_bss_7E6C.charNo, FALSE);
            if (lbl_1_bss_7E6C.getF[lbl_1_bss_7E6C.stageNo] == 1) {
                OSReport("npc change state\n");
                lbl_1_bss_7D2C[lbl_1_bss_7E6C.stageNo].state = 5;
            }
            if (lbl_1_bss_7E6C.stageNo == 4) {
                lbl_1_bss_7E6C.clearF = 1;
                Hu3DModelAttrReset(lbl_1_bss_60EC[6], HU3D_ATTR_DISPOFF);
                Hu3DModelAttrReset(lbl_1_bss_60EC[6], HU3D_MOTATTR_PAUSE);
                HuAudFXPlay(0x90A);
                if (lbl_1_data_CC != -1) {
                    HuAudSStreamFadeOut(lbl_1_data_CC, 1000);
                    lbl_1_data_CC = -1;
                }
            }
            obj->objFunc = fn_1_8DC8;
        }
        else if (fn_1_7798() == 1) {
            fn_1_D6B4();
            obj->objFunc = fn_1_74EC;
            return;
        }
    }
}

void fn_1_8DC8(OMOBJ *obj)
{
    HuVecF goalPos;
    HuVecF pos;

    if (15.0f == Hu3DMotionTimeGet(lbl_1_bss_60EC[6]) || 26.0f == Hu3DMotionTimeGet(lbl_1_bss_60EC[6])) {
        HuAudFXPlay(0x90A);
    }
    if (lbl_1_bss_14 == 1 && lbl_1_bss_10 == 1) {
        Hu3DShadowTPLvlSet(lbl_1_bss_7E6C.shadowLvl);
        lbl_1_bss_7E6C.shadowLvl -= 0.02f;
        if (lbl_1_bss_7E6C.shadowLvl < 0.0f) {
            lbl_1_bss_7E6C.shadowLvl = 0.0f;
        }
    }
    if (lbl_1_bss_14 == 1 && lbl_1_bss_10 == 0 && Hu3DMotionTimeGet(lbl_1_bss_6100[0]) > 25.0f) {
        if (lbl_1_bss_7E6C.player->omObj->mtnId[3] != CharMotionShiftIDGet(lbl_1_bss_7E6C.charNo)) {
            CharMotionShiftSet(lbl_1_bss_7E6C.charNo, lbl_1_bss_7E6C.player->omObj->mtnId[3], 0.0f, 10.0f, HU3D_MOTATTR_NONE);
            if (lbl_1_bss_7E6C.stageNo == 4) {
                WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 60);
            }
            else {
                WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 24);
            }
            lbl_1_bss_10 = 1;
            HuAudFXPlay(0x907);
        }
    }
    if (lbl_1_bss_14 == 0) {
        goalPos.x = M679_CELLPOS(lbl_1_bss_68B4[lbl_1_bss_7E6C.stageNo].goalX);
        goalPos.y = 135.0f;
        goalPos.z = M679_CELLPOS(lbl_1_bss_68B4[lbl_1_bss_7E6C.stageNo].goalZ);
        MgPlayerVecChase(lbl_1_bss_7E6C.player, &goalPos, 4.0f, 10.0f);
        Hu3DModelPosGet(lbl_1_bss_7E6C.mdlId, &pos);
        if (lbl_1_bss_7E6C.player->actor->velY < 0.0f && lbl_1_bss_7E6C.player->omObj->mtnId[4] != CharMotionShiftIDGet(lbl_1_bss_7E6C.charNo)) {
            CharMotionShiftSet(lbl_1_bss_7E6C.charNo, lbl_1_bss_7E6C.player->omObj->mtnId[4], 0.0f, 8.0f, HU3D_MOTATTR_NONE);
        }
        if (pos.y < 135.0f && lbl_1_bss_7E6C.player->actor->velY < 0.0f) {
            CharEffectLayerSet(6);
            CharModelLandDustCreate(lbl_1_bss_7E6C.charNo, &goalPos);
            MgPlayerDespawn(lbl_1_bss_7E6C.player);
            Hu3DModelPosSet(lbl_1_bss_7E6C.mdlId, 0.0f, 0.0f, 0.0f);
            Hu3DModelHookSet(lbl_1_bss_6100[8], "meiro-PCjamphook", lbl_1_bss_7E6C.mdlId);
            Hu3DModelAttrReset(lbl_1_bss_6100[0], HU3D_MOTATTR_PAUSE);
            Hu3DModelAttrReset(lbl_1_bss_6100[2], HU3D_MOTATTR_PAUSE);
            Hu3DModelAttrReset(lbl_1_bss_6100[8], HU3D_MOTATTR_PAUSE);
            lbl_1_bss_14 = 1;
        }
    }
    if (WipeCheck() == 0 && lbl_1_bss_10 == 1) {
        if (lbl_1_bss_7E6C.stageNo == 4) {
            obj->objFunc = fn_1_70EC;
        }
        else {
            MgActorGravitySet((MGACTOR *)lbl_1_bss_7E6C.player, 150.0f);
            Hu3DModelAttrSet(lbl_1_bss_6100[0], HU3D_MOTATTR_PAUSE);
            Hu3DModelAttrSet(lbl_1_bss_6100[2], HU3D_MOTATTR_PAUSE);
            Hu3DModelAttrSet(lbl_1_bss_6100[8], HU3D_MOTATTR_PAUSE);
            Hu3DMotionTimeSet(lbl_1_bss_6100[0], 0.0f);
            Hu3DMotionTimeSet(lbl_1_bss_6100[2], 0.0f);
            Hu3DMotionTimeSet(lbl_1_bss_6100[8], 0.0f);
            CharModelVoiceFlagSet(lbl_1_bss_7E6C.charNo, TRUE);
            CharEffectLayerSet(3);
            lbl_1_bss_7E6C.stageNo++;
            fn_1_50D4(lbl_1_bss_7E6C.stageNo);
            WipeCreate(WIPE_MODE_IN, WIPE_TYPE_NORMAL, 30);
            obj->objFunc = fn_1_7270;
        }
    }
}

void fn_1_9430(OMOBJ *obj)
{
    MGACTOR_PARAM param;
    HuVecF pos = { 0.0f, 0.0f, 0.0f };
    MGPLAYER *player;

    player = NULL;
    param.height = 150.0f;
    param.radius = 35.0f;
    param.param = 0;
    param.type = 0;
    param.attr = 0;
    param.correctHookParam = 0;
    param.narrowHook = NULL;
    param.correctHook = NULL;
    player = MgPlayerCreate(lbl_1_bss_7E6C.playerNo, &param, 8, 1, ~0x1E, lbl_1_data_30);
    lbl_1_bss_7E6C.player = player;
    MgActorPosSet(player->actor, &pos);
    MgPlayerVibrateCreate(player);
    MgActorColMaskSet(player->actor, 0x1F);
    Hu3DModelLayerSet(player->actor->mdlId, 1);
    CharEffectLayerSet(3);
    Hu3DModelCameraSet(player->actor->mdlId, HU3D_CAM0);
    Hu3DModelAttrSet(player->actor->mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelShadowSet(player->actor->mdlId);
    lbl_1_bss_7E6C.mdlId = player->actor->mdlId;
    obj->objFunc = fn_1_6E50;
}

void fn_1_95A4(void)
{
    OMOBJ *obj;
    s32 i;

    obj = omAddObjEx(fn_1_A0(), 400, 0, 0, 0, fn_1_9430);
    for (i = 0; i < 4; i++) {
        if (GwPlayerConf[i].grpNo == 0) {
            break;
        }
    }
    lbl_1_bss_7E6C.playerNo = i;
    lbl_1_bss_7E6C.charNo = GwPlayerConf[i].charNo;
    lbl_1_bss_7E6C.padNo = GwPlayerConf[i].padNo;
    OSReport("pad no : %d\n", lbl_1_bss_7E6C.padNo);
    lbl_1_bss_7E6C.player = NULL;
    lbl_1_bss_7E6C.score = 0;
    lbl_1_bss_7E6C.clearF = 0;
    lbl_1_bss_7E6C.npcNum = 0;
    for (i = 0; i < 5; i++) {
        lbl_1_bss_7E6C.getF[i] = 0;
    }
}

void fn_1_96F4(s32 no, HuVecF *pos)
{
    s32 i;

    for (i = 0; i < 128; i++) {
        lbl_1_bss_E4[no][i].cell.x = M679_CELL(pos->x);
        lbl_1_bss_E4[no][i].cell.z = M679_CELL(pos->z);
        lbl_1_bss_E4[no][i].pos = *pos;
    }
}

s32 fn_1_97CC(s32 no, M679_CELLNO *cell, HuVecF *pos)
{
    s32 i = 0;

    for (i = 0; i < 128; i++) {
        if (cell->x == lbl_1_bss_E4[no][i].cell.x && cell->z == lbl_1_bss_E4[no][i].cell.z) {
            if (i > 0) {
                i--;
            }
            OSReport(" %d : ( %d : %d ), ( %d, %d )\n", i, lbl_1_bss_E4[no][i].cell.x, cell->x, lbl_1_bss_E4[no][i].cell.z, cell->z);
            pos->x = M679_CELLPOS(lbl_1_bss_E4[no][i].cell.x);
            pos->y = 0.0f;
            pos->z = M679_CELLPOS(lbl_1_bss_E4[no][i].cell.z);
            return 1;
        }
    }
    OSReport("No History.\n");
    pos->x = M679_CELLPOS(lbl_1_bss_E4[no][0].cell.x);
    pos->y = 0.0f;
    pos->z = M679_CELLPOS(lbl_1_bss_E4[no][0].cell.z);
    return 0;
}

void fn_1_9AA0(M679_NPC *npc, s16 motNo, u32 attr)
{
    Hu3DMotionShiftSet(npc->mdlId, npc->motId[motNo], 0.0f, 30.0f, attr);
}

float fn_1_9B04(M679_NPC *npc)
{
    if (lbl_1_bss_7E6C.player->motNo == 1) {
        if (npc->motId[1] != Hu3DMotionShiftIDGet(npc->mdlId) && npc->motId[1] != Hu3DMotionIDGet(npc->mdlId)) {
            Hu3DMotionShiftSet(npc->mdlId, npc->motId[1], 0.0f, 30.0f, HU3D_MOTATTR_LOOP);
        }
        return 6.0f;
    }
    if (npc->motId[2] != Hu3DMotionShiftIDGet(npc->mdlId) && npc->motId[2] != Hu3DMotionIDGet(npc->mdlId)) {
        Hu3DMotionShiftSet(npc->mdlId, npc->motId[2], 0.0f, 30.0f, HU3D_MOTATTR_LOOP);
    }
    return 10.0f;
}

s32 fn_1_9C18(HuVecF *in, HuVecF *out)
{
    s32 result;

    if (VECSquareMag(in) < 0.000001) {
        out->x = 0.01f * (frandmod(20) - 10.0f);
        out->z = 0.01f * (frandmod(20) - 10.0f);
        out->y = frandmod(1) ? 0.01f : -0.01f;
        VECNormalize(out, out);
        result = FALSE;
    }
    else {
        VECNormalize(in, out);
        result = TRUE;
    }
    return result;
}

s32 fn_1_9D70(M679_NPC *npc, HuVecF *target, float speed, float radius)
{
    HuVecF pos;
    HuVecF dir;
    float angle;

    radius = 0.001 + radius * radius;
    Hu3DModelPosGet(npc->mdlId, &pos);
    VECSubtract(target, &pos, &dir);
    dir.y = 0.0f;
    if (VECSquareMag(&dir) < radius) {
        return 1;
    }
    fn_1_9C18(&dir, &dir);
    if (dir.z > 1.0f) {
        dir.z = 1.0f;
    }
    else if (dir.z < -1.0f) {
        dir.z = -1.0f;
    }
    pos.x += speed * dir.x;
    pos.y += speed * dir.y;
    pos.z += speed * dir.z;
    angle = acosf(dir.z);
    if (dir.x < 0.0f) {
        angle = -angle;
    }
    angle = (180.0f * angle) / M_PI;
    Hu3DModelPosSetV(npc->mdlId, &pos);
    Hu3DModelRotSet(npc->mdlId, 0.0f, angle, 0.0f);
    return 0;
}

void fn_1_A09C(OMOBJ *obj)
{
    HuVecF dir;
    HuVecF pos;
    HuVecF targetPos;
    HuVecF historyPos;
    M679_CELLNO cell;
    M679_NPC *npc;
    s32 endF;
    s32 historyNo;
    float radius;

    endF = 0;
    npc = obj->data;
    radius = 2756.251f;
    historyNo = npc->historyNo;
    Hu3DModelPosGet(npc->mdlId, &pos);
    Hu3DModelPosGet(npc->target->mdlId, &targetPos);
    cell.x = M679_CELL(pos.x);
    cell.z = M679_CELL(pos.z);
    historyPos = lbl_1_bss_E4[0][historyNo].pos;
    if (fn_1_9D70(npc, &historyPos, 10.0f, 35.0f) == 1) {
        npc->historyNo += 4;
        if (npc->historyNo > 128) {
            npc->historyNo = 127;
            endF = 1;
        }
    }
    if (endF == 1) {
        fn_1_9D70(npc, &lbl_1_bss_E4[0][0].pos, 0.0f, 0.0f);
        npc->state = 4;
        obj->objFunc = fn_1_C8C0;
    }
    else if (npc->historyNo > 14) {
        VECSubtract(&targetPos, &pos, &dir);
        dir.y = 0.0f;
        if (VECSquareMag(&dir) > radius) {
            fn_1_9D70(npc, &lbl_1_bss_E4[0][0].pos, 0.0f, 0.0f);
            npc->state = 4;
            obj->objFunc = fn_1_C8C0;
            return;
        }
    }
}

void fn_1_AB08(OMOBJ *obj)
{
    M679_NPC *npc;

    npc = obj->data;
    if (Hu3DMotionEndCheck(npc->mdlId) == 1) {
        npc->state = 3;
        npc->historyNo = 0;
        Hu3DMotionShiftSet(npc->mdlId, npc->motId[2], 0.0f, 30.0f, HU3D_MOTATTR_LOOP);
        npc->state = 4;
        obj->objFunc = fn_1_C8C0;
    }
}

s32 fn_1_AB9C(s32 x, s32 z)
{
    if (x == lbl_1_bss_68B4[lbl_1_bss_7E6C.stageNo].goalX && z == lbl_1_bss_68B4[lbl_1_bss_7E6C.stageNo].goalZ) {
        return 1;
    }
    return 0;
}

void fn_1_ABFC(HuVecF *pos)
{
    pos->x = -50.0f;
    pos->z = -50.0f;
}

void fn_1_AC20(HuVecF *pos)
{
    pos->x = 0.0f;
    pos->z = -50.0f;
}

void fn_1_AC44(HuVecF *pos)
{
    pos->x = 50.0f;
    pos->z = -50.0f;
}

void fn_1_AC68(HuVecF *pos)
{
    pos->x = -50.0f;
    pos->z = 0.0f;
}

void fn_1_AC8C(HuVecF *pos)
{
    pos->x = 0.0f;
    pos->z = 0.0f;
}

void fn_1_ACB0(HuVecF *pos)
{
    pos->x = 50.0f;
    pos->z = 0.0f;
}

void fn_1_ACD4(HuVecF *pos)
{
    pos->x = -50.0f;
    pos->z = 50.0f;
}

void fn_1_ACF8(HuVecF *pos)
{
    pos->x = 0.0f;
    pos->z = 50.0f;
}

void fn_1_AD1C(HuVecF *pos)
{
    pos->x = 50.0f;
    pos->z = 50.0f;
}

s32 fn_1_AD40(s32 no)
{
    HuVecF corner[4];
    HuVecF playerPos;
    HuVecF npcPos;
    HuVecF dir;
    HuVecF avoidPos;
    s32 stageNo;
    s32 x;
    s32 z;
    s32 playerIdx;
    s32 npcIdx;
    float radius;
    float centerX;
    float centerZ;

    stageNo = lbl_1_bss_7E6C.stageNo;
    radius = 87.501f;
    radius = radius * radius;
    if (lbl_1_bss_7E6C.getF[stageNo] == 0) {
        return 0;
    }
    Hu3DModelPosGet(lbl_1_bss_7E6C.mdlId, &playerPos);
    Hu3DModelPosGet(lbl_1_bss_7D2C[stageNo].mdlId, &npcPos);
    VECSubtract(&playerPos, &npcPos, &dir);
    dir.y = 0.0f;
    if (VECSquareMag(&dir) >= radius) {
        return 0;
    }
    if (lbl_1_bss_7D2C[stageNo].avoidF == 1) {
        return 0;
    }
    x = M679_CELL(playerPos.x);
    z = M679_CELL(playerPos.z);
    centerX = M679_CELLPOS(x);
    centerZ = M679_CELLPOS(z);
    npcIdx = 0;
    playerIdx = 0;
    corner[0].x = centerX - 75.0f;
    corner[0].z = centerZ - 75.0f;
    corner[1].x = 75.0f + centerX;
    corner[1].z = centerZ - 75.0f;
    corner[2].x = centerX - 75.0f;
    corner[2].z = 75.0f + centerZ;
    corner[3].x = 75.0f + centerX;
    corner[3].z = 75.0f + centerZ;
    if (centerX < npcPos.x) {
        npcIdx += 1;
    }
    if (centerZ < npcPos.z) {
        npcIdx += 2;
    }
    if (centerX < playerPos.x) {
        playerIdx += 1;
    }
    if (centerZ < playerPos.z) {
        playerIdx += 2;
    }
    OSReport("pc index : %d, npc index : %d\n", playerIdx, npcIdx);
    switch (npcIdx) {
        case 0:
        case 3:
            switch (playerIdx) {
                case 0:
                case 3:
                    avoidPos = (rand8() % 100 < 50) ? corner[1] : corner[2];
                    break;
                case 1:
                    avoidPos = corner[2];
                    break;
                case 2:
                    avoidPos = corner[1];
                    break;
            }
            break;
        case 1:
        case 2:
            switch (playerIdx) {
                case 1:
                case 2:
                    avoidPos = (rand8() % 100 < 50) ? corner[0] : corner[3];
                    break;
                case 0:
                    avoidPos = corner[3];
                    break;
                case 3:
                    avoidPos = corner[0];
                    break;
            }
            break;
    }
    avoidPos.y = 0.0f;
    lbl_1_bss_7D2C[stageNo].avoidF = 1;
    lbl_1_bss_7D2C[stageNo].avoidPos = avoidPos;
}

void fn_1_B1F8(M679_NPC *npc)
{
    HuVecF playerPos;
    HuVecF pos;
    HuVecF rot;
    s32 unused;
    s32 historyNo;
    float speed;
    float dist;

    speed = 0.0f;
    unused = 0;
    historyNo = 10;
    Hu3DModelPosGet(npc->mdlId, &pos);
    Hu3DModelPosGet(lbl_1_bss_7E6C.mdlId, &playerPos);
    if (npc->avoidF == 1) {
        if ((M679_CELL(playerPos.x) != M679_CELL(pos.x) || M679_CELL(playerPos.z) != M679_CELL(pos.z)) && lbl_1_bss_7E6C.moveF == 1) {
            npc->avoidF = 0;
        }
        else {
            speed = fn_1_9B04(npc);
            if (fn_1_9D70(npc, &npc->avoidPos, speed, 8.75f) == 1) {
                fn_1_9D70(npc, &playerPos, 0.0f, 0.0f);
                npc->avoidF = 0;
            }
            return;
        }
    }
    if (lbl_1_bss_7E6C.moveF == 1) {
        dist = VECDistance(&lbl_1_bss_E4[npc->targetNo][historyNo].pos, &pos);
        if (dist > 84.0f) {
            speed = fn_1_9B04(npc);
            fn_1_9D70(npc, &lbl_1_bss_E4[npc->targetNo][historyNo].pos, speed, 35.0f);
            Hu3DModelPosGet(npc->mdlId, &pos);
            Hu3DModelRotGet(npc->mdlId, &rot);
            fn_1_7AF4(npc->no + 1, &pos, &rot);
        }
        npc->avoidF = 0;
    }
    else if (npc->motId[0] != Hu3DMotionShiftIDGet(npc->mdlId) && npc->motId[0] != Hu3DMotionIDGet(npc->mdlId)) {
        Hu3DMotionShiftSet(npc->mdlId, npc->motId[0], 0.0f, 30.0f, HU3D_MOTATTR_LOOP);
    }
}

static inline void WallPosGet(HuVecF *pos, M679_WALL *wall)
{
    s32 stageNo;
    s32 x;
    s32 z;

    stageNo = lbl_1_bss_7E6C.stageNo;
    x = M679_CELL(pos->x);
    z = M679_CELL(pos->z);
    *wall = lbl_1_bss_68B4[stageNo].wall[x + z * 16];
}

void fn_1_C100(M679_NPC *npc)
{
    HuVecF pos;
    M679_WALL wall;
    s32 x;
    s32 z;
    s32 dir;
    s32 stageNo;
    s32 i;

    stageNo = lbl_1_bss_7E6C.stageNo;
    Hu3DModelPosGet(npc->mdlId, &pos);
    if (npc->cellX == -1 || npc->cellZ == -1) {
        WallPosGet(&pos, &wall);
        do {
            x = M679_CELL(pos.x);
            z = M679_CELL(pos.z);
            dir = rand8() % 4;
            for (i = 0; i < 4; i++) {
                M679_WALL check = wall;

                if (check.dir[dir] == 0) {
                    break;
                }
                dir = (dir + 1) % 4;
            }
            switch (dir) {
                case 0:
                    z--;
                    break;
                case 1:
                    z++;
                    break;
                case 2:
                    x--;
                    break;
                case 3:
                    x++;
                    break;
            }
        } while (abs(lbl_1_bss_68B4[stageNo].npcX - x) > 3 || abs(lbl_1_bss_68B4[stageNo].npcZ - z) > 3
            || (x == lbl_1_bss_68B4[stageNo].goalX && z == lbl_1_bss_68B4[stageNo].goalZ));
        npc->cellX = x;
        npc->cellZ = z;
        npc->timer = 50;
    }
    else {
        pos.x = M679_CELLPOS(npc->cellX);
        pos.y = 0.0f;
        pos.z = M679_CELLPOS(npc->cellZ);
        if (npc->motId[1] != Hu3DMotionShiftIDGet(npc->mdlId) && npc->motId[1] != Hu3DMotionIDGet(npc->mdlId)) {
            Hu3DMotionShiftSet(npc->mdlId, npc->motId[1], 0.0f, 30.0f, HU3D_MOTATTR_LOOP);
        }
        npc->timer--;
        if (fn_1_9D70(npc, &pos, 6.0f, 87.5f) == 1 || npc->timer == 0) {
            npc->cellX = -1;
            npc->cellZ = -1;
        }
    }
}

void fn_1_C7C4(OMOBJ *obj)
{
    M679_NPC *npc = obj->data;
    HuVecF pos = { 0.0f, 0.0f, 0.0f };

    pos.x = 300.0f;
    pos.z = 300.0f;
    Hu3DModelPosSetV(npc->mdlId, &pos);
    Hu3DModelLayerSet(npc->mdlId, 1);
    CharEffectLayerSet(3);
    Hu3DModelCameraSet(npc->mdlId, HU3D_CAM0);
    Hu3DModelAttrSet(npc->mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelShadowSet(npc->mdlId);
    npc->cellX = -1;
    npc->cellZ = -1;
    npc->unk1A = 0;
    obj->objFunc = fn_1_C89C;
}

void fn_1_C89C(OMOBJ *obj)
{
    if (lbl_1_data_C8 == 0) {
        obj->objFunc = fn_1_C8C0;
    }
}

void fn_1_C8C0(OMOBJ *obj)
{
    HuVecF pos;
    M679_NPC *npc;

    npc = obj->data;
    if (lbl_1_data_C8 == 1) {
        Hu3DModelAttrSet(npc->mdlId, HU3D_ATTR_DISPOFF);
        obj->objFunc = NULL;
        return;
    }
    if (npc->state == 0) {
        return;
    }
    if (npc->state == 1 && npc->stageNo < lbl_1_bss_7E6C.stageNo) {
        Hu3DModelAttrSet(npc->mdlId, HU3D_ATTR_DISPOFF);
        obj->objFunc = NULL;
        return;
    }
    switch (npc->state) {
        case 0:
            return;
        case 1:
            if (npc->stageNo < lbl_1_bss_7E6C.stageNo) {
                Hu3DModelAttrSet(npc->mdlId, HU3D_ATTR_DISPOFF);
                obj->objFunc = NULL;
            }
            else {
                fn_1_C100(npc);
            }
            break;
        case 2: {
            npc->timer = 0;
            MgActorPosGet(lbl_1_bss_7E6C.player->actor, &pos);
            fn_1_9D70(npc, &pos, 0.0f, 0.0f);
            Hu3DMotionShiftSet(npc->mdlId, npc->motId[3], 0.0f, 30.0f, HU3D_MOTATTR_NONE);
            {
                s32 seId[5] = { 0x3D5, 0x3E7, 0x3C0, 0x3E0, 0x3DA };
                HuAudFXPlay(seId[npc->no]);
            }
            obj->objFunc = fn_1_AB08;
            break;
        }
        case 4:
            fn_1_B1F8(npc);
            break;
        case 5:
            Hu3DMotionShiftSet(npc->mdlId, npc->motId[3], 0.0f, 30.0f, HU3D_MOTATTR_LOOP);
            obj->objFunc = NULL;
            break;
        case 3:
            break;
    }
}

void fn_1_CDD0(void)
{
    s32 mdlFile[5] = { DATANUM(DATA_m679, 28), DATANUM(DATA_m679, 33), DATANUM(DATA_m679, 38), DATANUM(DATA_m679, 43), DATANUM(DATA_m679, 48) };
    s32 sprFile[5] = { DATANUM(DATA_m679, 68), DATANUM(DATA_m679, 69), DATANUM(DATA_m679, 70), DATANUM(DATA_m679, 71), DATANUM(DATA_m679, 72) };
    OMOBJ *obj;
    s32 i;
    s32 j;

    for (i = 0; i < 5; i++) {
        obj = omAddObjEx(fn_1_A0(), 400, 0, 0, 0, fn_1_C7C4);
        obj->data = &lbl_1_bss_7D2C[i];
        lbl_1_bss_7D2C[i].no = i;
        lbl_1_bss_7D2C[i].stageNo = i;
        lbl_1_bss_7D2C[i].state = 0;
        lbl_1_bss_7D2C[i].mdlId = Hu3DModelCreateData(mdlFile[i]);
        lbl_1_bss_7D2C[i].sprId = espEntry(sprFile[i], 81, 0);
        espPosSet(lbl_1_bss_7D2C[i].sprId, 368.0f + 42.0f * i, 64.0f);
        espDispOff(lbl_1_bss_7D2C[i].sprId);
        for (j = 0; j < 4; j++) {
            lbl_1_bss_7D2C[i].motId[j] = Hu3DJointMotionData(lbl_1_bss_7D2C[i].mdlId, lbl_1_data_74[i][j]);
            Hu3DMotionSet(lbl_1_bss_7D2C[i].mdlId, lbl_1_bss_7D2C[i].motId[0]);
            Hu3DModelAttrSet(lbl_1_bss_7D2C[i].mdlId, HU3D_MOTATTR_LOOP);
        }
        Hu3DModelAttrSet(lbl_1_bss_7D2C[i].mdlId, HU3D_ATTR_DISPOFF);
    }
}

void fn_1_D0B0(void)
{
    HU3D_LIGHTID lightId;

    lightId = Hu3DGLightCreate(0.0f, 2000.0f, 1000.0f, 0.0f, -1.0f, -1.0f, 255, 255, 255);
    Hu3DGLightStaticSet(lightId, TRUE);
    Hu3DGLightInfinitytSet(lightId);
}

void fn_1_D144(void)
{
    OMOBJ *obj;

    obj = omAddObjEx(fn_1_A0(), 400, 0, 0, 0, fn_1_D37C);
    lbl_1_bss_6160.boxId = MgScoreBoxCreate(90, 48);
    MgScoreBoxDispSet(lbl_1_bss_6160.boxId, TRUE);
    MgScoreBoxPosSet(lbl_1_bss_6160.boxId, 286.0f, 64.0f);
    lbl_1_bss_6160.time = 18000;
    lbl_1_bss_6160.onF = 0;
    lbl_1_bss_6160.minScore = MgScoreCreate(DATANUM(DATA_mgconst, 63), DATANUM(DATA_mgconst, 63), FALSE);
    MgScoreUnitBankSet(lbl_1_bss_6160.minScore, 10);
    MgScoreMaxDigitSet(lbl_1_bss_6160.minScore, 1);
    MgScorePosSet(lbl_1_bss_6160.minScore, 264.0f, 64.0f);
    MgScoreColorSet(lbl_1_bss_6160.minScore, 255, 255, 255);
    lbl_1_bss_6160.secScore = MgScoreCreate(DATANUM(DATA_mgconst, 63), -1, TRUE);
    MgScoreMaxDigitSet(lbl_1_bss_6160.secScore, 2);
    MgScorePosSet(lbl_1_bss_6160.secScore, 294.0f, 64.0f);
    MgScoreColorSet(lbl_1_bss_6160.secScore, 255, 255, 255);
    MgScoreValueSet(lbl_1_bss_6160.minScore, 0);
    MgScoreValueSet(lbl_1_bss_6160.secScore, 5);
    fn_1_D750();
    lbl_1_bss_6160.blinkMax = 4;
    lbl_1_bss_6160.blinkTime = 4;
    lbl_1_bss_6160.blinkCol = 255;
    lbl_1_bss_6160.blinkDir = 0;
    lbl_1_bss_6160.blinkSpeed = 4;
}

void fn_1_D37C(OMOBJ *obj)
{
    s32 min;
    s32 sec;
    s32 frame;

    if (lbl_1_bss_6160.onF != 0) {
        if (lbl_1_bss_6160.time > 0) {
            lbl_1_bss_6160.time--;
        }
        min = (lbl_1_bss_6160.time + 59) / 3600;
        sec = (lbl_1_bss_6160.time + 59 - min * 3600) / 60;
        frame = (lbl_1_bss_6160.time - min * 3600) % 60;
        MgScoreValueSet(lbl_1_bss_6160.minScore, min);
        MgScoreValueSet(lbl_1_bss_6160.secScore, sec);
        if (min == 0) {
            if (sec % 10 == 0 && sec != 0 && frame == 0) {
                lbl_1_bss_6160.blinkSpeed += 2;
            }
            lbl_1_bss_6160.blinkTime--;
            if (lbl_1_bss_6160.blinkTime == 0) {
                lbl_1_bss_6160.blinkMax--;
                if (lbl_1_bss_6160.blinkMax < 1) {
                    lbl_1_bss_6160.blinkMax = 1;
                }
                lbl_1_bss_6160.blinkTime = lbl_1_bss_6160.blinkMax;
                if (lbl_1_bss_6160.blinkDir == 1) {
                    lbl_1_bss_6160.blinkCol += lbl_1_bss_6160.blinkSpeed;
                    if (lbl_1_bss_6160.blinkCol > 255) {
                        lbl_1_bss_6160.blinkDir = 0;
                        lbl_1_bss_6160.blinkCol = 255;
                    }
                }
                else {
                    lbl_1_bss_6160.blinkCol -= lbl_1_bss_6160.blinkSpeed;
                    if (lbl_1_bss_6160.blinkCol < 0) {
                        lbl_1_bss_6160.blinkDir = 1;
                        lbl_1_bss_6160.blinkCol = 0;
                    }
                }
            }
            MgScoreColorSet(lbl_1_bss_6160.minScore, 255, lbl_1_bss_6160.blinkCol, lbl_1_bss_6160.blinkCol);
            MgScoreColorSet(lbl_1_bss_6160.secScore, 255, lbl_1_bss_6160.blinkCol, lbl_1_bss_6160.blinkCol);
        }
    }
}

void fn_1_D6A0(void)
{
    lbl_1_bss_6160.onF = 1;
}

void fn_1_D6B4(void)
{
    lbl_1_bss_6160.onF = 0;
}

s32 fn_1_D6C8(void)
{
    return (lbl_1_bss_6160.time == 0) ? 1 : 0;
}

void fn_1_D700(void)
{
    MgScoreBoxDispSet(lbl_1_bss_6160.boxId, TRUE);
    MgScoreDispOn(lbl_1_bss_6160.minScore);
    MgScoreDispOn(lbl_1_bss_6160.secScore);
}

void fn_1_D750(void)
{
    MgScoreBoxDispSet(lbl_1_bss_6160.boxId, FALSE);
    MgScoreDispOff(lbl_1_bss_6160.minScore);
    MgScoreDispOff(lbl_1_bss_6160.secScore);
}

void fn_1_D7A0(void)
{
    OMOBJ *obj;

    obj = omAddObjEx(fn_1_A0(), 400, 0, 0, 0, fn_1_3FA4);
}

void fn_1_D7E0(void)
{
    lbl_1_data_C4 = (lbl_1_data_C4 == 1) ? 0 : 1;
}

s32 fn_1_D820(void)
{
    return lbl_1_data_C4;
}

s32 fn_1_D830(void)
{
    return lbl_1_data_C8;
}

/* @@END@@ */
/* stubs for part 1's functions, for scoring only */
OMOBJMAN *fn_1_A0(void) { return NULL; }
void fn_1_3FA4(OMOBJ *obj) {}
void fn_1_50D4(s32 no) {}
s32 fn_1_5DF0(MGACTOR *actor, HuVecF *pos) { return 0; }
