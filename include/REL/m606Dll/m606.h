#ifndef _REL_M606DLL_M606_H
#define _REL_M606DLL_M606_H

#include "game/audio.h"
#include "game/actman.h"
#include "game/charman.h"
#include "game/data.h"
#include "game/esprite.h"
#include "game/flag.h"
#include "game/gamemes.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/init.h"
#include "game/memory.h"
#include "game/mgscore.h"
/* Retail calls MgTimerDispOff unprototyped: its result is copied as an int (fn_1_B20C) */
#define MgTimerDispOff MgTimerDispOff_proto
#include "game/mgtimer.h"
#undef MgTimerDispOff
int MgTimerDispOff();
#include "game/object.h"
#include "game/pad.h"
#include "game/printfunc.h"
#include "game/seqman.h"
#include "game/sprite.h"
#include "game/wipe.h"
#include "string.h"
#include "dolphin.h"

#include "datadir_enum.h"

int rand8(void);

/* Player work (obj->data, 0x9C bytes: fn_1_FF2C) */
typedef struct M606Work_s {
    s32 no; /* 0x00: index into lbl_1_bss_A0EC / lbl_1_bss_A100 / lbl_1_rodata_30 */
    s32 playerNo; /* 0x04 */
    s32 unk08; /* 0x08: charNo, at most 9 */
    s32 charNo; /* 0x0C */
    s32 padNo; /* 0x10: -1 = computer */
    s32 dif; /* 0x14: computer difficulty */
    s32 lightId; /* 0x18: fn_1_3144 */
    s32 winLightId; /* 0x1C: light id of the winner model */
    s32 unk20; /* 0x20 */
    s32 unk24; /* 0x24: 3 = trans/scale no longer follow the actor */
    s32 unk28; /* 0x28 */
    s32 unk2C; /* 0x2C */
    s32 unk30; /* 0x30 */
    s32 unk34; /* 0x34 */
    s32 unk38; /* 0x38 */
    s32 hitTime; /* 0x3C: frames since the last hit, 0x7FFF at most */
    s32 pattern; /* 0x40: section of the ring the player is in, 0-7 (row of lbl_1_rodata_40) */
    s32 unk44; /* 0x44: laps */
    s32 unk48; /* 0x48 */
    s32 unk4C; /* 0x4C */
    s32 unk50; /* 0x50 */
    s32 unk54; /* 0x54 */
    float unk58; /* 0x58: x */
    float unk5C; /* 0x5C: z */
    s32 unk60; /* 0x60 */
    s32 unk64; /* 0x64 */
    s32 unk68; /* 0x68 */
    s32 unk6C; /* 0x6C: Decathlon, 1 finished, 2 time up; the pad is ignored while set */
    s32 comOfs; /* 0x70: computer, random radius offset */
    s32 comEnemy; /* 0x74: the enemy of the section that hit the player, -1 none */
    s32 unk78; /* 0x78 */
    s32 unk7C; /* 0x7C */
    s32 comTime; /* 0x80 */
    s32 stkX; /* 0x84 */
    s32 oldStkX; /* 0x88 */
    s32 stkY; /* 0x8C */
    s32 oldStkY; /* 0x90 */
    s32 comTurn; /* 0x94: computer, frames left of a random turn */
    s32 comSame; /* 0x98: computer, frames with the same stick */
} M606_WORK;

/* An enemy of a player's field (lbl_1_bss_A168[4][19], 0x60 bytes) */
typedef struct M606Enemy_s {
    s32 type; /* 0x00: 0 none, 1 still, 2 on a line, 3 drifting */
    s32 unk04; /* 0x04 */
    s32 pattern; /* 0x08: row of lbl_1_rodata_40 */
    float x; /* 0x0C */
    float z; /* 0x10 */
    float unk14; /* 0x14 */
    float unk18; /* 0x18 */
    float velX; /* 0x1C */
    float velZ; /* 0x20 */
    float baseX; /* 0x24: line start */
    float baseZ; /* 0x28 */
    float dirX; /* 0x2C: line vector */
    float dirZ; /* 0x30 */
    float t; /* 0x34: place on the line, 0 to 1 */
    float speed; /* 0x38 */
    s32 unk3C; /* 0x3C: 1 hit by a player (or the other enemy), 2 hit an enemy */
    float unk40; /* 0x40: x of the hit direction */
    float unk44; /* 0x44: z of the hit direction */
    s32 time; /* 0x48 */
    s32 state; /* 0x4C */
    s32 unk50; /* 0x50 */
    s32 unk54; /* 0x54 */
    s32 effectNo; /* 0x58: -1 none */
    float unk5C; /* 0x5C: below 1 while it jumps in */
} M606_ENEMY;

/* How to place an enemy (lbl_1_rodata_40[8][12], 0x18 bytes) */
typedef struct M606Place_s {
    float type; /* 0x00: M606_ENEMY.type */
    float unk04; /* 0x04: M606_ENEMY.unk50 */
    float x; /* 0x08 */
    float z; /* 0x0C */
    float x2; /* 0x10: end of the line of type 2 */
    float z2; /* 0x14 */
} M606_PLACE;

/* A sound that is played while something asks for it (lbl_1_bss_A118[10]) */
typedef struct M606Se_s {
    s32 num;
    s32 seNo;
} M606_SE;

/* esprite.c's private tables */
typedef struct M606Esprite_s {
    s16 memberNo;
    s16 animNo;
} M606_ESPRITE;

typedef struct M606Espanim_s {
    unsigned int dataNum;
    u16 useCnt;
    ANIMDATA *anim;
} M606_ESPANIM;

extern M606_ESPRITE esprite[];
extern M606_ESPANIM espanim[];

void HuSprTexLoad(ANIMDATA *anim, s16 bmpNo, s16 texMapId, GXTexWrapMode wrapS, GXTexWrapMode wrapT, GXTexFilter filter);

float fn_1_0(float x, float y);
void fn_1_134(float *x, float *y, float max);
void fn_1_2DC(s32 *x, s32 *y, float max);
void fn_1_5CC(void);
void fn_1_BD0(HU3D_MODEL *modelP, Mtx *mtx);
void fn_1_112C(HU3D_MODEL *modelP, Mtx *mtx);
s32 fn_1_3144(s32 mdlId);
s32 fn_1_3210(float x1, float z1, float x2, float z2, float x3, float z3, float x4, float z4, float *outX, float *outZ, float *outSide);
void fn_1_33E8(MGPLAYER *player);
void fn_1_3450(MGPLAYER *player);
void fn_1_34DC(MGPLAYER *player);
void fn_1_354C(MGPLAYER *player);
void fn_1_35B8(OMOBJ *obj);
float fn_1_58F8(float t, float accel, float flat, float decel);
void fn_1_5ABC(s32 no, s32 pattern);
void fn_1_6BE0(s32 src, s32 dst);
void fn_1_6DBC(s32 no, s32 step, float *x, float *z);
void fn_1_7110(OMOBJ *obj);
void fn_1_B1C4(s16 mode, s16 frameNo);
void fn_1_B1C8(s16 mode, s16 frameNo);
void fn_1_B1CC(s16 mode, s16 frameNo);
void fn_1_B1D0(s16 mode, s16 frameNo);
void fn_1_B1D4(s16 mode, s16 frameNo);
void fn_1_B1D8(s16 mode, s16 frameNo);
void fn_1_B1DC(s16 mode, s16 frameNo);
void fn_1_B20C(OMOBJ *obj);
void fn_1_DEBC(OMOBJ *obj);
void fn_1_EF90(OMOBJ *obj);
void fn_1_F63C(OMOBJ *obj);
void ObjectSetup(void);
void fn_1_FF2C(s16 mode, s16 frameNo);
void fn_1_10078(s16 mode, s16 frameNo);

#endif
