#ifndef _REL_M680DLL_M680_H
#define _REL_M680DLL_M680_H

#include "game/audio.h"
#include "game/charman.h"
#include "game/data.h"
#include "game/flag.h"
#include "game/frand.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/memory.h"
#include "game/mgtimer.h"
#include "game/object.h"
#include "game/pad.h"
#include "game/seqman.h"
#include "dolphin.h"

/* A player (size 0x7C) */
typedef struct M680Player_s {
    OMOBJ *obj; /* 0x00 */
    HuVecF pos; /* 0x04 */
    HuVecF rot; /* 0x10 */
    HU3D_MODELID mdlId; /* 0x1C */
    HU3D_MOTIONID motId[10]; /* 0x1E */
    s16 playerNo; /* 0x32 */
    s16 charNo; /* 0x34 */
    s16 grpNo; /* 0x36 */
    s16 unk38; /* 0x38 */
    s16 padNo; /* 0x3A */
    s16 unk3C; /* 0x3C */
    s16 unk3E; /* 0x3E */
    s16 comF; /* 0x40 */
    s16 comDif; /* 0x42 */
    s16 unk44; /* 0x44 */
    s16 order; /* 0x46 */
    float angle; /* 0x48 */
    float unk4C; /* 0x4C */
    s32 mode; /* 0x50 */
    s32 time; /* 0x54 */
    HuVecF moveStart; /* 0x58 */
    HuVecF moveEnd; /* 0x64 */
    float moveTime; /* 0x70 */
    s32 unk74; /* 0x74 */
    s32 doneF; /* 0x78 */
} M680_PLAYER;

/* One step of an NPC's path over the grid (size 0xC) */
typedef struct M680Step_s {
    s32 x; /* 0x00 */
    s32 y; /* 0x04 */
    s32 dir; /* 0x08 */
} M680_STEP;

/* One of the ten NPCs on the grid, in two rows of five (size 0x7E4) */
typedef struct M680Npc_s {
    struct M680Npc_s *up; /* 0x000 */
    struct M680Npc_s *down; /* 0x004 */
    struct M680Npc_s *left; /* 0x008 */
    struct M680Npc_s *right; /* 0x00C */
    HuVecF pos; /* 0x010 */
    HuVecF rot; /* 0x01C */
    HuVecF moveStart; /* 0x028 */
    HuVecF moveEnd; /* 0x034 */
    s32 x; /* 0x040 */
    s32 y; /* 0x044 */
    s32 dir; /* 0x048 */
    M680_STEP path[156]; /* 0x04C */
    float rotY; /* 0x79C */
    HU3D_MODELID mdlId; /* 0x7A0 */
    HU3D_MOTIONID motId[8]; /* 0x7A2 */
    HU3D_MODELID lidMdlId; /* 0x7B2 */
    HU3D_MODELID hookMdlId; /* 0x7B4 */
    s16 mode; /* 0x7B6 */
    s16 time; /* 0x7B8 */
    s16 count; /* 0x7BA */
    s16 unk7BC; /* 0x7BC */
    s16 unk7BE; /* 0x7BE */
    s32 homeX; /* 0x7C0 */
    s32 homeY; /* 0x7C4 */
    s32 pathNo; /* 0x7C8 */
    s32 pathNum; /* 0x7CC */
    s32 doneF; /* 0x7D0 */
    s32 unk7D4; /* 0x7D4 */
    s32 unk7D8; /* 0x7D8 */
    s32 unk7DC; /* 0x7DC */
    s32 unk7E0; /* 0x7E0 */
} M680_NPC;

/* A grid cell (size 0x10) */
typedef struct M680Cell_s {
    HuVecF pos; /* 0x00 */
    s32 flag; /* 0x0C */
} M680_CELL;

/* A node of the player turn list (size 0xC) */
typedef struct M680Node_s {
    struct M680Node_s *prev; /* 0x00 */
    struct M680Node_s *next; /* 0x04 */
    M680_PLAYER *player; /* 0x08 */
} M680_NODE;

/* (size 0x5C) */
typedef struct M680Unk5D40_s {
    HuVecF pos; /* 0x00 */
    HuVecF rot; /* 0x0C */
    HuVecF unk18; /* 0x18 */
    HuVecF end; /* 0x24 */
    HU3D_MODELID mdlId[3]; /* 0x30 */
    s16 unk36; /* 0x36 */
    float unk38; /* 0x38 */
    float unk3C; /* 0x3C */
    float unk40; /* 0x40 */
    s32 mode; /* 0x44 */
    s32 time; /* 0x48 */
    s32 unk4C; /* 0x4C */
    u8 unk50[0xC]; /* 0x50 */
} M680_UNK5D40;

/* (size 0x1C) */
typedef struct M680Unk5DC4_s {
    HuVecF pos; /* 0x00 */
    HU3D_MODELID mdlId[3]; /* 0x0C */
    s16 unk12; /* 0x12 */
    s32 time; /* 0x14 */
    s32 seNo; /* 0x18 */
} M680_UNK5DC4;

/* A model whose motion is stepped by a task (size 0xC) */
typedef struct M680Anim_s {
    HU3D_MODELID mdlId; /* 0x00 */
    s16 unk2; /* 0x02 */
    s32 time; /* 0x04 */
    s32 frame; /* 0x08 */
} M680_ANIM;

/* (size 0x8) */
typedef struct M680Unk5E18_s {
    HU3D_MODELID mdlId[3]; /* 0x00 */
    s16 time; /* 0x06 */
} M680_UNK5E18;

/* (size 0xC) */
typedef struct M680Unk5E28_s {
    s32 time; /* 0x00 */
    s32 flag; /* 0x04 */
    HU3D_MODELID mdlId; /* 0x08 */
    s16 unkA; /* 0x0A */
} M680_UNK5E28;

/* The pad state the cursor reads, human or COM (size 0x6) */
typedef struct M680Pad_s {
    u16 btn; /* 0x00 */
    u16 btnDown; /* 0x02 */
    u16 btnPrev; /* 0x04 */
} M680_PAD;

typedef struct M680Work_s {
    M680_PLAYER *player[4]; /* 0x0000 */
    HU3D_MODELID mdlId[63]; /* 0x0010 */
    HU3D_MOTIONID motId[15]; /* 0x008E */
    s32 unkAC; /* 0x00AC */
    M680_NPC npc[10]; /* 0x00B0 */
    M680_NPC *npcHead; /* 0x4F98 */
    M680_NPC *npcCur; /* 0x4F9C */
    M680_CELL cell[14][15]; /* 0x4FA0 */
    s32 npcOrder[10]; /* 0x5CC0 */
    M680_NODE node[4]; /* 0x5CE8 */
    M680_NODE *nodeHead; /* 0x5D18 */
    M680_NODE *nodeTail; /* 0x5D1C */
    u8 unk5D20[0x20]; /* 0x5D20 */
    M680_UNK5D40 unk5D40; /* 0x5D40 */
    HU3D_MODELID unk5D9C[10]; /* 0x5D9C */
    HU3D_MODELID unk5DB0[8]; /* 0x5DB0 */
    HU3D_MODELID unk5DC0[2]; /* 0x5DC0 */
    M680_UNK5DC4 unk5DC4; /* 0x5DC4 */
    M680_ANIM anim[3]; /* 0x5DE0 */
    MGTIMER *timer; /* 0x5E04 */
    HuVecF unk5E08; /* 0x5E08 */
    HU3D_MODELID unk5E14; /* 0x5E14 */
    s16 unk5E16; /* 0x5E16 */
    M680_UNK5E18 unk5E18; /* 0x5E18 */
    M680_PAD pad; /* 0x5E20 */
    s16 unk5E26; /* 0x5E26 */
    M680_UNK5E28 unk5E28; /* 0x5E28 */
    s16 mainMode; /* 0x5E34 */
    s16 fadeInMode; /* 0x5E36 */
    s16 startMode; /* 0x5E38 */
    s16 preWinnerMode; /* 0x5E3A */
    s16 finishMode; /* 0x5E3C */
    s16 winnerMode; /* 0x5E3E */
    s16 nightF; /* 0x5E40 */
    s16 unk5E42; /* 0x5E42 */
    s32 time; /* 0x5E44 */
    s32 catchNum; /* 0x5E48 */
    s32 playerNum; /* 0x5E4C */
    s32 round; /* 0x5E50 */
    s32 rankPlayer[4]; /* 0x5E54 */
    s32 rankNum; /* 0x5E64 */
    s32 doneNum; /* 0x5E68 */
    HU3D_MODELID unk5E6C[5]; /* 0x5E6C */
    s16 unk5E76; /* 0x5E76 */
    s16 unk5E78; /* 0x5E78 */
    s16 unk5E7A; /* 0x5E7A */
    s32 unk5E7C; /* 0x5E7C */
    s32 unk5E80; /* 0x5E80 */
    s32 unk5E84; /* 0x5E84 */
    s32 unk5E88; /* 0x5E88 */
    s32 unk5E8C; /* 0x5E8C */
} M680_WORK; /* size 0x5E90 */

typedef s32 (*M680_TASKFUNC)(void *arg);

struct M680TaskMan_s;

/* A queued per-frame task: func(arg) runs each frame until it returns nonzero (size 0x14) */
typedef struct M680Task_s {
    struct M680TaskMan_s *man; /* 0x00 */
    struct M680Task_s *prev; /* 0x04 */
    struct M680Task_s *next; /* 0x08 */
    M680_TASKFUNC func; /* 0x0C */
    void *arg; /* 0x10 */
} M680_TASK;

typedef struct M680TaskMan_s {
    M680_TASK *free; /* 0x00 */
    M680_TASK *head; /* 0x04 */
    M680_TASK *base; /* 0x08 */
} M680_TASKMAN;

/* The rank/player pairs ObjectSetup sorts (size 0x8) */
typedef struct M680Rank_s {
    s32 rank; /* 0x00 */
    s32 playerNo; /* 0x04 */
} M680_RANK;

/* Part 1 */
void ObjectSetup(void);
void fn_1_280(s16 mode, s16 frameNo);
void fn_1_308(s16 mode, s16 frameNo);
void fn_1_3C8(s16 mode, s16 frameNo);
void fn_1_42C(s16 mode, s16 frameNo);
void fn_1_15C0(s16 mode, s16 frameNo);
void fn_1_16E8(s16 mode, s16 frameNo);
void fn_1_17E4(s16 mode, s16 frameNo);
void fn_1_1974(s16 mode, s16 frameNo);
void fn_1_1978(s16 mode, s16 frameNo);
void fn_1_19B4(M680_WORK *work);
void fn_1_1B0C(M680_WORK *work);
void fn_1_1BF8(M680_WORK *work);
void fn_1_1D10(M680_WORK *work);
void fn_1_1E2C(OMOBJ *obj);
void fn_1_1EA4(OMOBJ *obj);
void fn_1_1EEC(M680_WORK *work);
void fn_1_33D0(M680_WORK *work);
void fn_1_390C(M680_WORK *work);
void fn_1_395C(M680_NPC *npc);
void fn_1_39D0(M680_NPC *npc);

/* Part 2 */
void fn_1_613C(M680_NPC *npc);
s32 fn_1_62FC(M680_NPC *npc);
void fn_1_646C(M680_NPC *npc);
void fn_1_6538(M680_PLAYER *player, s32 order);
void fn_1_65FC(M680_WORK *work);
void fn_1_6624(M680_WORK *work);
void fn_1_6904(M680_WORK *work);
void fn_1_6AE0(HuVecF *pos, M680_STEP *step);
void fn_1_6B38(M680_NPC *npc);
s32 fn_1_6DCC(M680_NPC *npc);
s32 fn_1_700C(M680_NPC *npc, s32 x, s32 y);
s32 fn_1_70BC(M680_NPC *npc);
s32 fn_1_7140(M680_NPC *npc);
void fn_1_7340(M680_WORK *work);
void fn_1_73EC(M680_WORK *work);
void fn_1_7434(M680_WORK *work);
void fn_1_765C(M680_WORK *work);
void fn_1_76E8(M680_WORK *work, s32 keepF);
void fn_1_7724(M680_NPC *npc);
M680_NPC *fn_1_7730(M680_WORK *work);
void fn_1_7788(M680_WORK *work);
s32 fn_1_8288(void *arg);
void fn_1_8AAC(M680_WORK *work);
void fn_1_8B24(M680_WORK *work, M680_PLAYER *player);
s32 fn_1_8CAC(M680_WORK *work);
void fn_1_9400(M680_WORK *work);
void fn_1_9448(M680_WORK *work);
void fn_1_9580(M680_WORK *work);
void fn_1_95C0(M680_WORK *work);
void fn_1_9600(void);
void fn_1_9630(M680_WORK *work, s32 no);
void fn_1_9754(M680_WORK *work);
void fn_1_9898(M680_WORK *work, s32 no);
s32 fn_1_9944(M680_NPC *npc);
void fn_1_99B4(M680_ANIM *anim, s32 frame, s32 reverseF);
s32 fn_1_9A34(void *arg);
s32 fn_1_9B00(void *arg);
s32 fn_1_9BDC(void *arg);
s32 fn_1_9CA0(void *arg);
void fn_1_9D5C(M680_UNK5E18 *arg);
s32 fn_1_9D9C(void *arg);
s32 fn_1_9F18(void *arg);
s32 fn_1_A0E4(void *arg);
s32 fn_1_A234(void *arg);
void fn_1_A388(M680_UNK5DC4 *arg);
s32 fn_1_A490(void *arg);
void fn_1_A5F4(M680_UNK5E28 *arg, s32 flag);
s32 fn_1_A658(void *arg);
s32 fn_1_A708(void *arg);
void fn_1_A7E8(M680_WORK *work);
s32 fn_1_AABC(float x);
void fn_1_AB70(s32 num, M680_RANK *rank);
void fn_1_AD38(OMOBJ *obj);
void fn_1_AFF8(OMOBJ *obj);
void fn_1_B0A4(M680_PLAYER *player);
void fn_1_B0A8(M680_PLAYER *player);
void fn_1_B0AC(M680_PLAYER *player);
s32 fn_1_B26C(void *arg);
s32 fn_1_B6CC(void *arg);
void fn_1_B844(M680_PLAYER *player, s32 no, s32 flag);
void fn_1_BAF8(M680_PLAYER *player);
s32 fn_1_BB38(void *arg);
void fn_1_BCBC(M680_PLAYER *player);
s32 fn_1_BD1C(void *arg);
void fn_1_BD64(void);
M680_TASK *fn_1_BE08(M680_TASKFUNC func, void *arg);
void fn_1_BE70(M680_TASK **taskP);
void fn_1_BEFC(void);

#endif
