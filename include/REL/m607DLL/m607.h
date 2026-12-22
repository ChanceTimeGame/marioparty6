#ifndef _REL_M607DLL_M607_H
#define _REL_M607DLL_M607_H

#include "game/actman.h"
#include "game/audio.h"
#include "game/charman.h"
#include "game/data.h"
#include "game/flag.h"
#include "game/frand.h"
#include "game/gamemes.h"
#include "game/gamework.h"
#include "game/hsfex.h"
#include "game/hu3d.h"
#include "game/memory.h"
#include "game/mgscore.h"
#include "game/object.h"
#include "game/pad.h"
#include "game/process.h"
#include "game/seqman.h"
#include "game/sprite.h"
#include "game/wipe.h"
#include "dolphin.h"

#define M607_PLAYER_MAX 4
#define M607_NPC_MAX 10
#define M607_PLAYER_MOT_MAX 9

/* MGACTOR_PARAM.param values: a player's is its number */
#define M607_PARAM_BOSS 100
#define M607_PARAM_NPC 200

typedef struct M607Player_s M607_PLAYER;
typedef struct M607Npc_s M607_NPC;
typedef struct M607Boss_s M607_BOSS;

/* The game object's work (fn_1_B2C) (size 0x10) */
typedef struct M607Work_s {
    s32 unk0; /* 0x00 */
    s32 winnerNum; /* 0x04 */
    s16 streamNo; /* 0x08 */
    s32 seNo; /* 0x0C: the start sound, -1 before it plays */
} M607_WORK;

/* The stage object's work (fn_1_1180) (size 0x8) */
typedef struct M607Stage_s {
    OMOBJ *obj; /* 0x00: four models, the last two are the collision maps */
    s32 timer; /* 0x04 */
} M607_STAGE;

/* The camera object's work (fn_1_1354) (size 0x10) */
typedef struct M607Camera_s {
    HU3D_MOTIONID motId; /* 0x00: opening */
    HU3D_MODELID mdlId; /* 0x02 */
    float maxTime; /* 0x04 */
    s32 unk8; /* 0x08 */
    HU3D_MOTIONID endMotId; /* 0x0C: result */
} M607_CAMERA;

/* A player (fn_1_6318) (size 0x54) */
struct M607Player_s {
    MGPLAYER *player; /* 0x00 */
    HU3D_MOTIONID motId[M607_PLAYER_MOT_MAX]; /* 0x04 */
    s16 no; /* 0x16 */
    s16 posNo; /* 0x18: start position */
    s16 charNo; /* 0x1A */
    s32 motNo; /* 0x1C: index into the MGPLAYER's motions, -1 to restart one */
    s32 timer; /* 0x20 */
    HUSPR_GROUPID boxId; /* 0x24 */
    MGSCORE *scoreP; /* 0x28 */
    s32 unk2C; /* 0x2C */
    s32 state; /* 0x30: 0 walking, 1 picking up, 2 handing over */
    M607_NPC *npc; /* 0x34: the one carried */
    s32 score; /* 0x38 */
    s32 ovlF; /* 0x3C: carrying motion overlaid */
    float viewAngle; /* 0x40: degrees, computer player */
    float speed; /* 0x44: computer player */
    HuVecF targetPos; /* 0x48: random walk */
}; /* size 0x54 */

/* A thing to pick up (fn_1_D83C) (size 0x3C) */
struct M607Npc_s {
    OMOBJ *obj; /* 0x00 */
    MGACTOR *actor; /* 0x04 */
    s32 no; /* 0x08: 0 and 1 are worth three points */
    s32 state; /* 0x0C: 1 and 2 can be picked up, 3 carried, 4 touched */
    s32 timer; /* 0x10 */
    float swing; /* 0x14: -1 to 1 */
    float swingTo; /* 0x18 */
    float rotSpeed; /* 0x1C */
    HuVecF pos; /* 0x20: where it starts to fall */
    M607_PLAYER *player; /* 0x2C: carrier */
    s32 bigF; /* 0x30: number 0 or 1 */
    void *data; /* 0x34: particle animation */
    s16 seNo; /* 0x38: emitter sound of a big one */
}; /* size 0x3C */

/* The character that things are brought to (fn_1_90E0) (size 0x4C) */
struct M607Boss_s {
    OMOBJ *obj; /* 0x00 */
    MGACTOR *actor; /* 0x04 */
    s32 motNo; /* 0x08 */
    s32 timer; /* 0x0C */
    s32 side; /* 0x10: 1 or -1, the way round the stage */
    u8 unk14[0x18]; /* 0x14 */
    float angle; /* 0x2C: radians */
    HuVecF dir; /* 0x30 */
    s32 state; /* 0x3C: 0 free, 1 receiving */
    M607_PLAYER *player; /* 0x40 */
    OMOBJ *npcObj; /* 0x44 */
    M607_NPC *npc; /* 0x48 */
}; /* size 0x4C */

/* One of the flock that flies across the stage at the start (size 0x30) */
typedef struct M607Fly_s {
    HU3D_MODELID mdlId; /* 0x00 */
    HuVecF pos; /* 0x04 */
    float unk10; /* 0x10 */
    float velY; /* 0x14 */
    float unk18; /* 0x18 */
    float phase; /* 0x1C */
    float speed; /* 0x20 */
    float radius; /* 0x24 */
    float rotX; /* 0x28 */
    s32 timer; /* 0x2C */
} M607_FLY;

#define M607_FLY_MAX 150

/* The flock (fn_1_EA48) (size 0x1C28) */
typedef struct M607FlyMan_s {
    M607_FLY fly[M607_FLY_MAX]; /* 0x0000 */
    s32 timer; /* 0x1C20 */
    HU3D_MODELID effMdlId; /* 0x1C24: particle */
} M607_FLYMAN;

/* The falling things' object (fn_1_CEA8) (size 0xC10) */
typedef struct M607NpcMan_s {
    HuVecF pos[256]; /* 0x000: where one may fall */
    s32 posNum; /* 0xC00 */
    s32 bigF[2]; /* 0xC04: the big one has been dropped */
    s32 unkC0C; /* 0xC0C */
} M607_NPCMAN;

/* setup.c (0x0-0x364) */
void ObjectSetup(void);
void fn_1_238(void);
void fn_1_25C(s16 mode, s16 frameNo);
void fn_1_29C(s16 mode, s16 frameNo);
void fn_1_2A0(s16 mode, s16 frameNo);
void fn_1_2A4(s16 mode, s16 frameNo);
void fn_1_2A8(s16 mode, s16 frameNo);
void fn_1_2AC(s16 mode, s16 frameNo);
void fn_1_2B0(s16 mode, s16 frameNo);
void fn_1_2B4(s16 mode, s16 frameNo);
void fn_1_2B8(s16 mode, s16 frameNo);
void *fn_1_2BC(int prio, u32 size, OMOBJ_FUNC func);
void fn_1_35C(OMOBJ *obj, OMOBJ_FUNC func);

/* m607.c (0x364-0xF4FC) */
float fn_1_364(float x);
void fn_1_410(HuVecF *vec, float x, float y, float z);
float fn_1_420(HuVecF *vec);
float fn_1_540(HuVecF *vec);
float fn_1_570(HuVecF *a, HuVecF *b);
void fn_1_5A0(HuVecF *out, HuVecF *a, HuVecF *b);
void fn_1_5D8(HuVecF *out, HuVecF *a, HuVecF *b);
void fn_1_610(HuVecF *out, HuVecF *a, HuVecF *b);
float fn_1_648(HuVecF *out, HuVecF *in);
void fn_1_828(HuVecF *out, HuVecF *in, float scale);
void fn_1_860(s16 *a, s16 *b);
float fn_1_884(HuVecF *point, HuVecF *start, HuVecF *end);
M607_NPC *fn_1_9FC(s32 no);
M607_PLAYER *fn_1_A14(s32 no);
M607_BOSS *fn_1_A2C(void);
void fn_1_A3C(s32 *order);
void fn_1_B2C(OMOBJ *obj);
void fn_1_D7C(OMOBJ *obj);
void fn_1_EB4(OMOBJ *obj);
void fn_1_10C8(OMOBJ *obj);
void fn_1_1144(OMOBJ *obj);
void fn_1_1180(OMOBJ *obj);
void fn_1_12CC(OMOBJ *obj);
void fn_1_1354(OMOBJ *obj);
void fn_1_144C(OMOBJ *obj);
void fn_1_14A0(OMOBJ *obj);
void fn_1_1720(OMOBJ *obj);
void fn_1_1764(OMOBJ *obj);
void fn_1_17DC(OMOBJ *obj);
void fn_1_184C(s32 playerNo, s32 npcNo);
void fn_1_18B4(s32 playerNo);
s32 fn_1_1974(s32 playerNo);
M607_NPC *fn_1_19A0(s32 playerNo);
int fn_1_19CC(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b);
void fn_1_1D80(M607_PLAYER *player, s32 motNo, float shift, u32 attr);
void fn_1_1E90(M607_PLAYER *player, float angle, float speed);
BOOL fn_1_21F8(M607_PLAYER *player, float viewAngle, M607_NPC **npc);
float fn_1_2BEC(M607_PLAYER *player, float angle);
void fn_1_3048(M607_PLAYER *player);
void fn_1_3A8C(M607_PLAYER *player);
void fn_1_4878(M607_PLAYER *player);
void fn_1_6318(OMOBJ *obj);
void fn_1_6728(OMOBJ *obj);
void fn_1_6784(OMOBJ *obj);
void fn_1_6828(OMOBJ *obj);
void fn_1_6908(OMOBJ *obj);
void fn_1_69D4(OMOBJ *obj);
void fn_1_6A90(OMOBJ *obj);
void fn_1_6FC4(OMOBJ *obj);
void fn_1_74DC(OMOBJ *obj);
void fn_1_761C(OMOBJ *obj);
void fn_1_7740(OMOBJ *obj);
void fn_1_82D4(OMOBJ *obj);
void fn_1_8324(OMOBJ *obj);
void fn_1_8474(s32 playerNo);
BOOL fn_1_84C8(void);
void fn_1_84E4(M607_BOSS *boss, s32 motNo, float shift, u32 attr);
int fn_1_8564(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b);
void fn_1_90E0(OMOBJ *obj);
void fn_1_93D8(OMOBJ *obj);
void fn_1_9590(OMOBJ *obj);
void fn_1_964C(OMOBJ *obj);
void fn_1_9F24(OMOBJ *obj);
void fn_1_AD60(OMOBJ *obj);
void fn_1_B248(OMOBJ *obj);
void fn_1_B998(OMOBJ *obj);
void fn_1_C004(OMOBJ *obj);
void fn_1_C0A8(OMOBJ *obj);
void fn_1_CACC(OMOBJ *obj);
void fn_1_CEA8(OMOBJ *obj);
void fn_1_D16C(OMOBJ *obj);
void fn_1_D1C4(OMOBJ *obj);
void fn_1_D464(OMOBJ *obj);
void fn_1_D468(s32 npcNo, s32 playerNo);
void fn_1_D4C4(s32 npcNo);
void fn_1_D59C(s32 npcNo);
s32 fn_1_D630(s32 npcNo);
void fn_1_D83C(OMOBJ *obj);
void fn_1_DCCC(OMOBJ *obj);
void fn_1_DE2C(OMOBJ *obj);
void fn_1_E34C(OMOBJ *obj);
void fn_1_E4D0(OMOBJ *obj);
void fn_1_E544(OMOBJ *obj);
void fn_1_EA48(OMOBJ *obj);
void fn_1_F08C(OMOBJ *obj);
void fn_1_F1D4(OMOBJ *obj);

extern OMOBJMAN *lbl_1_bss_4;

#endif
