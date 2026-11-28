#ifndef _REL_W03DLL_H
#define _REL_W03DLL_H

#include "dolphin.h"
#include "humath.h"
#include "game/object.h"
#include "game/process.h"
#include "game/hu3d.h"
#include "game/gamework.h"
#include "game/board/board.h"
#include "game/board/object.h"
#include "game/board/effect.h"
#include "game/board/masu.h"
#include "game/board/player.h"
#include "datadir_enum.h"

/* Every model/motion/data number of this board comes from the day (w03) or night (w03n)
   directory (as w01: the inline's result is spilled to the stack). */
static inline BOOL mbTimeDayCheck(void)
{
    return GwSystem.curTime == 0;
}

#define W03_DIR (mbTimeDayCheck() ? DATA_w03 : DATA_w03n)
#define W03_DATANUM(file) (W03_DIR | (file))

/* GWTeamGet must be an inline function (a macro adds a clrlwi) */
static inline BOOL GWTeamGet(void)
{
    return GwSystem.tagF;
}

/* lbl_1_bss_468: part 3's lifts */
typedef struct W03Lift_s {
    /* 0x00 */ HuVecF pos;
    /* 0x0C */ float angle;
} W03_LIFT;

/* lbl_1_bss_4D0: &GwSystem.boardWork */
typedef struct W03BoardWork_s {
    /* 0x00 */ u8 unk0;
    /* 0x01 */ u8 unk1;
    /* 0x02 */ u16 unk2;
    /* 0x04 */ u8 unk4[3];
    /* 0x07 */ u8 unk7; /* the star price (fn_1_1F20 sets it from the dice) */
} W03_BOARDWORK;

/* lbl_1_bss_4D4: the board's objects (model ids kept as s32) */
typedef struct W03Work_s {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ s32 unkC;
    /* 0x10 */ s32 unk10;
    /* 0x14 */ s32 unk14;
    /* 0x18 */ s32 unk18; /* sprite */
    /* 0x1C */ s32 unk1C[4]; /* sprites */
    /* 0x2C */ s32 unk2C[4][3]; /* sprites */
    /* 0x5C */ s32 unk5C;
    /* 0x60 */ s32 unk60[6];
    /* 0x78 */ s32 unk78[4];
    /* 0x88 */ s32 unk88;
    /* 0x8C */ s32 unk8C;
    /* 0x90 */ s32 unk90;
    /* 0x94 */ s32 unk94;
    /* 0x98 */ s32 unk98;
    /* 0x9C */ s32 unk9C;
    /* 0xA0 */ s32 unkA0;
    /* 0xA4 */ s32 unkA4;
    /* 0xA8 */ s32 unkA8;
    /* 0xAC */ ANIMDATA *unkAC[10];
    /* 0xD4 */ s16 unkD4[3]; /* HU3DANIMID */
    /* 0xDC */ s32 unkDC; /* sprite */
    /* 0xE0 */ s32 unkE0; /* sprite */
    /* 0xE4 */ s32 unkE4[3]; /* sprites */
} W03_WORK; /* size 0xF0 */

/* lbl_1_bss_10: 16 entries (fn_1_F4 clears them, fn_1_E00C fills one) */
typedef struct W03Bss10_s {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ HuVecF unk4;
    /* 0x10 */ HuVecF unk10;
    /* 0x1C */ HuVecF unk1C;
    /* 0x28 */ s16 unk28;
    /* 0x2C */ s32 unk2C;
    /* 0x30 */ s32 unk30;
    /* 0x34 */ s32 unk34;
    /* 0x38 */ s32 unk38;
    /* 0x3C */ s32 unk3C;
    /* 0x40 */ s32 unk40;
} W03_BSS10; /* size 0x44 */

/* lbl_1_bss_4C8: the help-window skip state (fn_1_1D64, fn_1_1F20) */
typedef struct W03Skip_s {
    /* 0x00 */ s32 activeF;
    /* 0x04 */ s32 skipF;
} W03_SKIP;

/* Part 6, fn_1_109C8: one bought star's animation */
typedef struct W03StarBuy_s {
    /* 0x00 */ int objId;
    /* 0x04 */ HuVecF pos;
    /* 0x10 */ HuVecF rot;
    /* 0x1C */ HuVecF scale;
    /* 0x28 */ int activeF;
    /* 0x2C */ int time;
    /* 0x30 */ int delay;
    /* 0x34 */ int mode;
    /* 0x38 */ int seNo;
} W03_STARBUY; /* size 0x3C */

/* .bss (definitions in w03.c HEAD; types of 8, C, 450, 468, 4C8 still provisional) */
extern OMOBJ *lbl_1_bss_0;
extern s32 lbl_1_bss_4;
extern s32 lbl_1_bss_8;
extern s32 lbl_1_bss_C;
extern W03_BSS10 lbl_1_bss_10[16];
extern s32 lbl_1_bss_450[6];
extern W03_LIFT lbl_1_bss_468[6];
extern W03_SKIP lbl_1_bss_4C8;
extern W03_BOARDWORK *lbl_1_bss_4D0;
extern W03_WORK lbl_1_bss_4D4;
extern MBOBJID lbl_1_bss_5C4;

/* Part 1 */
void ObjectSetup(void);
void fn_1_F4(void);
void fn_1_1790(void);
void fn_1_1BB4(OMOBJ *obj);
void fn_1_1BB8(void);
void fn_1_1C2C(void);
int fn_1_1C30(int playerNo, s16 masuId);
int fn_1_1CC4(void);
int fn_1_1CCC(int playerNo, s16 masuId);
int fn_1_1CD4(int playerNo, s16 masuId);
int fn_1_1D5C(s16 masuId, u32 mAttr, s16 *linkTbl, int hookF);
void fn_1_1D64(void);
void fn_1_1F20(void);
u16 fn_1_2490(int playerNo);
void fn_1_24C4(int playerNo);

/* Parts 2-6 (from each part's committed C; part 2 pending) */
void fn_1_2718(int playerNo, s16 masuId);
void fn_1_5900(int playerNo, s16 masuId);
void fn_1_8154(int dir);
void fn_1_8758(void);
void fn_1_8F60(int playerNo, s16 masuId);
void fn_1_B148(int playerNo, int coinNum, HuVecF pos);
void fn_1_B770(int playerNo, int starNum, HuVecF pos);
void fn_1_BD88(int playerNo, s16 masuId);
void fn_1_C59C(int playerNo, s16 masuId);
HSF_OBJECT *fn_1_D150(HU3D_MODEL *modelP, char *name);
HSF_OBJECT *fn_1_D198(HU3D_MODEL *modelP, char *name, HSF_OBJECT *obj);
void fn_1_D9E0(int objA, int objB, float rotY, float rotOfs, HuVecF from, HuVecF to, int mode);
void fn_1_DE88(int no);
void fn_1_E00C(int coinNum);
void fn_1_E7A8(HU3D_MODEL *modelP, MBPARTICLE *particleP, Mtx mtx);
void fn_1_ECC8(HU3D_MODEL *modelP, MBPARTICLE *particleP, Mtx mtx);
void fn_1_F1E8(HU3D_MODEL *modelP, MBPARTICLE *particleP, Mtx mtx);
void fn_1_F704(HU3D_MODEL *modelP, MBPARTICLE *particleP, Mtx mtx);
void fn_1_FCB4(HU3D_MODEL *modelP, MBPARTICLE *particleP, Mtx mtx);
void fn_1_100CC(HU3D_MODEL *modelP, MBPARTICLE *particleP, Mtx mtx);
void fn_1_104FC(HU3D_MODEL *modelP, MBPARTICLE *particleP, Mtx mtx);
void fn_1_1097C(void); /* part 6: registered with mbPlayerTurnInitHookSet */
void fn_1_109C8(void);
s16 fn_1_12220(int playerNo);
int fn_1_12268(int playerNo, int linkNum, s16 *linkTbl, BOOL partyF);
void fn_1_124FC(void);
void fn_1_126C0(void);
int fn_1_12A14(int seNo);

#endif
