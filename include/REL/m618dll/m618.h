#ifndef _REL_M618DLL_M618_H
#define _REL_M618DLL_M618_H

#include "game/actman.h"
#include "game/audio.h"
#include "game/charman.h"
#include "game/data.h"
#include "game/flag.h"
#include "game/frand.h"
#include "game/gamework.h"
#include "game/hsfex.h"
#include "game/hu3d.h"
#include "game/memory.h"
#include "game/mgtimer.h"
#include "game/object.h"
#include "game/pad.h"
#include "game/process.h"
#include "game/seqman.h"
#include "dolphin.h"

#include "datadir_enum.h"

/* A player climbing the lifts (lbl_1_bss_114) */
typedef struct M618Player_s {
    MGPLAYER *player; /* 0x00 */
    s32 dir; /* 0x04, 1 right, -1 left */
    s32 mode; /* 0x08, 0 play, 1 on the hook, 2 falling, 3 next floor */
    s32 time; /* 0x0C */
    s32 step; /* 0x10 */
    s32 stepTime; /* 0x14 */
    s16 motId[4]; /* 0x18 */
    s16 hookMdlId; /* 0x20 */
    HuVecF hookPos; /* 0x24 */
    float hookAngle; /* 0x30 */
    s32 returnF; /* 0x34 */
    HuVecF returnPos; /* 0x38 */
    s32 comJump; /* 0x44, 1 jump, 2 to 4 jump and stop over 4st_lift00 to 02 */
    s32 comJumpTime; /* 0x48 */
    s32 unk4C; /* 0x4C */
    HuVecF comLiftPos; /* 0x50, 1st_lift01 in the last frame */
    s32 floor; /* 0x5C */
    s32 fallTime; /* 0x60 */
    float fallY; /* 0x64 */
} M618_PLAYER; /* size 0x68 */

/* A player's COM state (lbl_1_bss_84) */
typedef struct M618Com_s {
    s32 comDif; /* 0x00 */
    s32 comInRange; /* 0x04 */
    s32 comPassNum; /* 0x08, times the lift went by */
    s32 comPassMax; /* 0x0C */
    s32 stkX; /* 0x10 */
    s32 stkY; /* 0x14 */
    s32 btnDown; /* 0x18 */
    s32 btn; /* 0x1C */
    s32 stk; /* 0x20 */
} M618_COM; /* size 0x24 */

/* A lift and its collision model (lbl_1_bss_30C) */
typedef struct M618Lift_s {
    s16 mdlId; /* 0x00 */
    s16 colMdlId; /* 0x02 */
    float y; /* 0x04 */
    s32 unk08; /* 0x08 */
} M618_LIFT; /* size 0x0C */

/* m618.c */
void ObjectSetup(void);
void fn_1_DC(s16 mode, s16 frameNo);
void fn_1_1EC(s16 mode, s16 frameNo);
void fn_1_294(s16 mode, s16 frameNo);
void fn_1_2B4(s16 mode, s16 frameNo);
void fn_1_2F0(s16 mode, s16 frameNo);
void fn_1_310(s16 mode, s16 frameNo);
void fn_1_33C(s16 mode, s16 frameNo);
void fn_1_340(s16 mode, s16 frameNo);
void fn_1_344(s16 mode, s16 frameNo);

/* game.c */
extern s32 lbl_1_bss_558;
extern s32 lbl_1_bss_554;
extern s32 lbl_1_bss_550;
extern s32 lbl_1_bss_54C;
extern s32 lbl_1_bss_548;
extern MGTIMER *lbl_1_bss_544;
extern s16 lbl_1_bss_540[2];
extern s32 lbl_1_bss_53C;
extern OM_CAMERA_VIEW lbl_1_bss_4CC[4];
extern float lbl_1_bss_4C8;
extern M618_LIFT lbl_1_bss_30C[37];
extern s16 lbl_1_bss_2F4[4][3];
extern s16 lbl_1_bss_2CC[4][5];
extern s16 lbl_1_bss_2BC[4][2];
extern s16 lbl_1_bss_2B4[2][2];
extern M618_PLAYER lbl_1_bss_114[4];
extern M618_COM lbl_1_bss_84[4];
extern s32 lbl_1_bss_44[4][4];
extern s32 lbl_1_bss_40;
extern s32 lbl_1_bss_38[2];
extern HuVecF lbl_1_bss_8[4];

void fn_1_378(void);
s32 fn_1_570(void);
void fn_1_644(void);
void fn_1_84C(void);
void fn_1_910(void);
s32 fn_1_DA8(void);
void fn_1_1B40(s32 mode);
s32 fn_1_1CD8(void);
void fn_1_1CE0(void);
void fn_1_214C(void);
void fn_1_3294(s32 no);
void fn_1_44CC(s32 no);
void fn_1_4BE0(void);
void fn_1_52D0(void);
void fn_1_6298(void);
void fn_1_6704(s32 no);
void fn_1_6C0C(void);
void fn_1_796C(s32 no);
void fn_1_8180(s32 no);
void fn_1_C450(M618_COM *com, s32 stkX, s32 stkY, s32 btnDown, s32 btn);

#endif
