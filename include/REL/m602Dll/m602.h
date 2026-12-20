#ifndef _REL_M602DLL_M602_H
#define _REL_M602DLL_M602_H

#include "game/audio.h"
#include "game/charman.h"
#include "game/data.h"
#include "game/flag.h"
#include "game/gamework.h"
#include "game/hsfex.h"
#include "game/hu3d.h"
#include "game/memory.h"
#include "game/object.h"
#include "game/seqman.h"
#include "dolphin.h"
#include "game/frand.h"
#include "game/gamemes.h"
#include "game/mgscore.h"
#include "game/mgtimer.h"
#include "game/pad.h"
#include "game/sprite.h"

/* A camera setup: bit, perspective, viewport, position (size 0x50) */
typedef struct M602Camera_s {
    s32 bit; /* 0x00 */
    float fov; /* 0x04 */
    float near; /* 0x08 */
    float far; /* 0x0C */
    float aspect; /* 0x10 */
    float vpX; /* 0x14 */
    float vpY; /* 0x18 */
    float vpW; /* 0x1C */
    float vpH; /* 0x20 */
    float vpNear; /* 0x24 */
    float vpFar; /* 0x28 */
    HuVecF pos; /* 0x2C */
    HuVecF up; /* 0x38 */
    HuVecF target; /* 0x44 */
} M602_CAMERA;

/* A camera position (size 0x24) */
typedef struct M602CamView_s {
    HuVecF pos; /* 0x00 */
    HuVecF up; /* 0x0C */
    HuVecF target; /* 0x18 */
} M602_CAMVIEW;

/* The global light (size 0x20) */
typedef struct M602Light_s {
    s16 id; /* 0x00 */
    HuVecF pos; /* 0x04 */
    HuVecF target; /* 0x10 */
    GXColor color; /* 0x1C */
} M602_LIGHT;

/* A card (size 0x54) */
typedef struct M602Card_s {
    s16 modelId[5]; /* 0x00 */
    s16 animId[5]; /* 0x0A */
    s32 face; /* 0x14 */
    s32 bank; /* 0x18 */
    HuVecF scale; /* 0x1C */
    HuVecF pos; /* 0x28 */
    HuVecF rot; /* 0x34 */
    s16 time; /* 0x40 */
    float speed; /* 0x44 */
    s32 unk48; /* 0x48 */
    s32 unk4C; /* 0x4C */
    s32 unk50; /* 0x50 */
} M602_CARD;

/* A round of the card table (size 0x8) */
typedef struct M602Round_s {
    s16 face; /* 0x00 */
    s16 bank[3]; /* 0x02 */
} M602_ROUND;

/* A player (size 0x58) */
typedef struct M602Player_s {
    s16 unk0; /* 0x00: player number */
    s16 charNo; /* 0x02 */
    s16 padNo; /* 0x04 */
    s16 grpNo; /* 0x06 */
    s16 comDif; /* 0x08: -1 for a human player */
    s16 mdlId; /* 0x0A */
    s16 motId[12]; /* 0x0C */
    s16 state; /* 0x24: motion number */
    s16 unk26; /* 0x26 */
    HuVecF pos; /* 0x28 */
    HuVecF rot; /* 0x34 */
    HuVecF scale; /* 0x40 */
    s16 llightId; /* 0x4C */
    s16 cardMdlId; /* 0x4E */
    s16 cardAnimId; /* 0x50 */
    s16 cardNo; /* 0x52: bank of the held card; 3 = none */
    s16 score; /* 0x54 */
    s16 btn; /* 0x56: card buttons this frame (0x200 B, 0x100 A, 0x20 X) */
} M602_PLAYER;

/* The COM players' plan: card and press time per round (size 0x28) */
typedef struct M602ComCard_s {
    s16 card[10]; /* 0x00 */
    s16 time[10]; /* 0x14 */
} M602_COMCARD;

void ObjectSetup(void);
void fn_1_10C(s16 mode, s16 frameNo);
void fn_1_210(s16 mode, s16 frameNo);
void fn_1_278(s16 mode, s16 frameNo);
void fn_1_2AC(s16 mode, s16 frameNo);
void fn_1_7B8(s16 mode, s16 frameNo);
void fn_1_8F0(s16 mode, s16 frameNo);
void fn_1_A5C(s16 mode, s16 frameNo);
void fn_1_AB8(s16 mode, s16 frameNo);
void fn_1_AD8(void);
u8 fn_1_D54(s16 frameNo);
void fn_1_1418(s16 time);
void fn_1_1428(void);
void fn_1_1770(void);
void fn_1_1774(void);
void fn_1_1778(s16 frameNo);
void fn_1_177C(void);
void fn_1_1780(void);
void fn_1_1784(void);
void fn_1_1788(void);
s16 fn_1_178C(void);
void fn_1_179C(void);
void fn_1_2250(s16 layerNo);
void fn_1_22A0(void);
void fn_1_22DC(void);
void fn_1_2998(void);
s16 fn_1_2B28(void);
void fn_1_2BB0(s16 time, s16 turns);
void fn_1_2C00(s16 no, s16 time, s16 turns);
void fn_1_2CBC(s16 round, s32 delay);
s16 fn_1_2D5C(void);
s16 fn_1_2E3C(s16 no);
void fn_1_2FDC(s16 time);
s32 fn_1_3000(s32 initF);
s16 fn_1_34A4(s16 frameNo);
void fn_1_3908(void);
void fn_1_39D0(void);
void fn_1_3FD0(s16 no, s16 face, s16 bank);
void fn_1_411C(void);
void fn_1_48B4(void);
void fn_1_4998(void);
s16 fn_1_4A80(void);
void fn_1_4A98(void);
void fn_1_4AAC(void);
void fn_1_4C84(void);
void fn_1_4CD0(s16 frameNo);
void fn_1_4CD4(void);
void fn_1_4D68(void);
void fn_1_4E48(void);
void fn_1_4EEC(void);
/* stage.c sees both as s32 (retail: it defines fn_1_4F90 as s32 and declares fn_1_4FE8 as s32) */
#ifndef M602_STAGE_C
s16 fn_1_4F90(void);
s16 fn_1_4FE8(s16 no);
#endif
s16 fn_1_502C(s16 no);
s16 fn_1_5048(void);
s16 fn_1_50D4(s16 no);
void fn_1_50F0(s16 no);
void fn_1_5150(s16 no);
s16 fn_1_5170(void);
s16 fn_1_51D4(void);
s16 fn_1_5238(s16 no);

void fn_1_5254(void);
u8 fn_1_5C7C(s16 frameNo);
void fn_1_6078(void);
void fn_1_61E0(void);
void fn_1_647C(void);
void fn_1_6C5C(void);
void fn_1_6DB8(void);
void fn_1_6F00(void);
s16 fn_1_6F14(void);
void fn_1_8D90(s16 no, s32 flag);
s16 fn_1_8E64(s16 frameNo);
void fn_1_90B4(void);
void fn_1_9378(void);
void fn_1_9480(s32 flag);
void fn_1_96EC(void);
void fn_1_9D10(void);
void fn_1_9ED8(void);
s32 fn_1_9EEC(void);
void fn_1_9F34(void);
s32 fn_1_9FD8(void);
void fn_1_A034(void);
void fn_1_A074(void);
void fn_1_A648(s16 frameNo);
void fn_1_A78C(void);
void fn_1_A81C(void);
void fn_1_A914(s16 no, s16 arg1);
s16 fn_1_AB40(s16 no);
s32 fn_1_AB5C(void);
void fn_1_AB64(void);
void fn_1_AB68(s32 flag);

/* Shared between the REL's files */
extern s16 lbl_1_bss_23C[3];
extern M602_ROUND lbl_1_bss_3C[10];

#endif
