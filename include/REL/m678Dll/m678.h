#ifndef _REL_M678DLL_M678_H
#define _REL_M678DLL_M678_H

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

typedef struct M678Group_s M678_GROUP;
typedef struct M678Item_s M678_ITEM;

/* Player work (obj->data, 0x74 bytes: fn_1_12EB4) */
typedef struct M678Work_s {
    s32 no; /* 0x00 */
    s32 playerNo; /* 0x04 */
    s32 unk08; /* 0x08: charNo, at most 9 */
    s32 charNo; /* 0x0C */
    s32 padNo; /* 0x10: -1 = computer */
    s32 dif; /* 0x14: computer difficulty */
    float x; /* 0x18 */
    float y; /* 0x1C */
    float oldX; /* 0x20 */
    float oldY; /* 0x24 */
    s32 moveX; /* 0x28 */
    s32 moveY; /* 0x2C */
    s32 moveTime; /* 0x30 */
    s32 unk34; /* 0x34 */
    s32 unk38; /* 0x38 */
    s32 unk3C; /* 0x3C */
    s32 state; /* 0x40: 1 = holds a block, 3 or 4 = hits */
    s32 time; /* 0x44: frames in the state */
    float power; /* 0x48 */
    s32 unk4C; /* 0x4C */
    s32 unk50[2]; /* 0x50 */
    s32 unk58; /* 0x58: 1 = winner */
    s32 unk5C; /* 0x5C */
    s32 comMode; /* 0x60 */
    M678_ITEM *comItem; /* 0x64 */
    s32 comX; /* 0x68 */
    s32 comMove; /* 0x6C */
    s32 comTime; /* 0x70 */
} M678_WORK;

/* A block of a player's field (lbl_1_bss_70A8[2][102]) */
struct M678Item_s {
    s32 no; /* 0x00 */
    s32 color; /* 0x04 */
    s32 type; /* 0x08: 0 = none */
    s32 state; /* 0x0C: 5 = held, 6 = thrown */
    s32 unk10; /* 0x10 */
    s32 unk14; /* 0x14 */
    s32 unk18; /* 0x18 */
    s32 unk1C; /* 0x1C */
    float x; /* 0x20: column, 0 to 5 */
    float y; /* 0x24: row */
    float velY; /* 0x28 */
    float unk2C; /* 0x2C */
    float unk30; /* 0x30 */
    s32 unk34; /* 0x34 */
    s32 unk38; /* 0x38 */
    float unk3C; /* 0x3C */
    s32 unk40; /* 0x40 */
    M678_ITEM *unk44; /* 0x44 */
    M678_ITEM *unk48; /* 0x48 */
    M678_ITEM *unk4C; /* 0x4C */
    M678_ITEM *unk50; /* 0x50 */
    M678_ITEM *prev; /* 0x54: in its group (lbl_1_bss_2F88) */
    M678_ITEM *next; /* 0x58 */
    M678_GROUP *group; /* 0x5C */
    M678_ITEM *up; /* 0x60: in its column */
    M678_ITEM *down; /* 0x64 */
    M678_ITEM *comPrev[2]; /* 0x68: in its group (lbl_1_bss_2E0) */
    M678_ITEM *comNext[2]; /* 0x70 */
    M678_GROUP *comGroup[2]; /* 0x78 */
    s32 unk80; /* 0x80 */
    s32 unk84; /* 0x84 */
    s32 unk88; /* 0x88 */
    float unk8C; /* 0x8C: alpha, 0 to 1 */
};

/* Blocks of one color that touch (lbl_1_bss_2F88[2][102], lbl_1_bss_2E0[2][2][102]) */
struct M678Group_s {
    s32 no; /* 0x00 */
    M678_GROUP *parent; /* 0x04: the group it was joined to */
    s32 num; /* 0x08 */
    s32 unk0C; /* 0x0C */
    s32 unk10; /* 0x10 */
    M678_ITEM *first; /* 0x14 */
    M678_ITEM *last; /* 0x18 */
};

/* A star or ring that flies to the score (lbl_1_bss_45FC[2][10], lbl_1_bss_45D8) */
typedef struct M678Fly_s {
    s32 state; /* 0x00: 0 none, 1 flies, 2 arrived */
    s32 time; /* 0x04 */
    s32 timeMax; /* 0x08 */
    HuVecF pos; /* 0x0C */
    HuVecF base; /* 0x18 */
} M678_FLY;

/* The flash where a block vanished (lbl_1_bss_48CC[2][204]) */
typedef struct M678Flash_s {
    s32 time; /* 0x00: 1 to 40, 0 = none */
    float x; /* 0x04 */
    float y; /* 0x08 */
} M678_FLASH;

/* A sound that is played while something asks for it (lbl_1_bss_174[38]) */
typedef struct M678Se_s {
    s32 num;
    s32 seNo;
} M678_SE;

/* esprite.c's private tables */
typedef struct M678Esprite_s {
    s16 memberNo;
    s16 animNo;
} M678_ESPRITE;

typedef struct M678Espanim_s {
    unsigned int dataNum;
    u16 useCnt;
    ANIMDATA *anim;
} M678_ESPANIM;

extern M678_ESPRITE esprite[];
extern M678_ESPANIM espanim[];

void HuSprTexLoad(ANIMDATA *anim, s16 bmpNo, s16 texMapId, GXTexWrapMode wrapS, GXTexWrapMode wrapT, GXTexFilter filter);

float fn_1_0(float x, float y);
void fn_1_134(float *x, float *y, float max);
void fn_1_2DC(s32 *x, s32 *y, float max);
void fn_1_5CC(void);
void fn_1_70C(float *x, float *y, float *z);
s32 fn_1_78C(s32 no, M678_ITEM *(*field)[30], s32 mode, s32 groupNo, s32 *outMove);
void fn_1_1BC8(OMOBJ *obj);
float fn_1_4DEC(float t, float accel, float flat, float decel);
void fn_1_4FB0(OMOBJ *obj);
void fn_1_106B8(s16 mode, s16 frameNo);
void fn_1_106BC(s16 mode, s16 frameNo);
void fn_1_106C0(s16 mode, s16 frameNo);
void fn_1_106C4(s16 mode, s16 frameNo);
void fn_1_106C8(s16 mode, s16 frameNo);
void fn_1_106CC(s16 mode, s16 frameNo);
void fn_1_106D0(s16 mode, s16 frameNo);
void fn_1_10700(OMOBJ *obj);
void fn_1_10D7C(OMOBJ *obj);
void fn_1_11148(OMOBJ *obj);
void fn_1_129B0(OMOBJ *obj);
void ObjectSetup(void);
void fn_1_12EB4(s16 mode, s16 frameNo);
void fn_1_1300C(s16 mode, s16 frameNo);
void fn_1_130C4(s16 layerNo);
void fn_1_13118(s16 layerNo);
void fn_1_1332C(HU3D_MODEL *modelP, Mtx *mtx);
void fn_1_1350C(HU3D_MODEL *modelP, Mtx *mtx);

#endif
