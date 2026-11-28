#ifndef _REL_W06DLL_H
#define _REL_W06DLL_H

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

/* Every model/motion/data number of this board comes from the day (w06) or night (w06n) directory. */
static inline BOOL W06TimeDayCheck(void)
{
    return GwSystem.curTime == 0;
}

#define W06_DIR (W06TimeDayCheck() ? DATA_w06 : DATA_w06n)
#define W06_DATANUM(file) (W06_DIR | (file))

/* lbl_1_bss_4B0: &GwSystem.boardWork[4] (the first 0x10 bytes are the SNPC save work) */
typedef struct W06BoardWork_s {
    /* 0x00 */ u8 unk0;
    /* 0x01 */ u8 unk1;
    /* 0x02 */ u8 unk2[6];
    /* 0x08 */ u8 unk8[2]; /* indexed by W06TimeDayCheck() */
} W06_BOARDWORK;

typedef struct W06WorkItem0_s {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s32 unk4;
} W06_WORKITEM0;

/* lbl_1_bss_404: the board's object ids (every field holds an MBOBJID widened to int) */
typedef struct W06Work_s {
    /* 0x00 */ W06_WORKITEM0 unk0[6]; /* part 2: fn_1_1CDC, fn_1_1FCC, fn_1_2AB8, fn_1_C5D0, fn_1_E004 */
    /* 0x30 */ s32 unk30[2];         /* map parts (w06 files 4, 5) */
    /* 0x38 */ s32 unk38;            /* hook objects on unk30[0] ("hook00") and unk30[1] ("hook01") */
    /* 0x3C */ s32 unk3C;
    /* 0x40 */ s32 unk40;            /* fn_1_AA48 */
    /* 0x44 */ s32 unk44;            /* fn_1_318C */
    /* 0x48 */ s32 unk48;
    /* 0x4C */ s32 unk4C;
    /* 0x50 */ s32 unk50;            /* fn_1_4A40 */
    /* 0x54 */ s32 unk54;
    /* 0x58 */ s32 unk58;
    /* 0x5C */ s32 unk5C;
    /* 0x60 */ s32 unk60;            /* fn_1_63C4 */
    /* 0x64 */ s32 unk64;
    /* 0x68 */ s32 unk68[2];         /* fn_1_6FA4 */
    /* 0x70 */ s32 unk70;
    /* 0x74 */ s32 unk74[3];         /* unreferenced */
    /* 0x80 */ s32 unk80;            /* fn_1_318C */
    /* 0x84 */ s32 unk84[4];         /* w06 file 0x28, at lbl_1_data_54[i] */
    /* 0x94 */ s32 unk94[6];         /* fn_1_1CDC */
} W06_WORK; /* size 0xAC */

/* lbl_1_bss_2E4[4][3] (fn_1_9474, fn_1_9C38, fn_1_A204, fn_1_A968) */
typedef struct W06Bss2E4_s {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s32 unk4; /* -1, unused */
    /* 0x08 */ float unk8;
    /* 0x0C */ s32 unkC;
    /* 0x10 */ s32 unk10;
    /* 0x14 */ u8 unk14;
} W06_BSS2E4; /* size 0x18 */

/* lbl_1_bss_7C[20] (part 4: fn_1_C92C, fn_1_CAF0, fn_1_CBE8, fn_1_D184, fn_1_D2E4): a hanging
   chain of 20 links; [0] follows the "z_sao_ito" hook of lbl_1_bss_404.unk50's model */
typedef struct W06Chain_s {
    /* 0x00 */ HuVecF pos;
    /* 0x0C */ HuVecF vel;
    /* 0x18 */ float angle;
} W06_CHAIN; /* size 0x1C */

/* lbl_1_bss_74 (part 4: fn_1_B584, fn_1_B820): the opening's skip state */
typedef struct W06Opening_s {
    /* 0x00 */ s32 skipEnableF;
    /* 0x04 */ s32 endF;
} W06_OPENING; /* size 0x8 */

/* .bss (definitions in w06.c HEAD) */
extern OMOBJ *lbl_1_bss_0;
extern s32 lbl_1_bss_8;
extern s32 lbl_1_bss_10;
extern s32 lbl_1_bss_14;
extern OMOBJ *lbl_1_bss_18;
extern s32 lbl_1_bss_1C;
extern s32 lbl_1_bss_20;
extern float lbl_1_bss_24;
extern float lbl_1_bss_28;
extern float lbl_1_bss_2C;
extern s32 lbl_1_bss_30[6];
extern s32 lbl_1_bss_48[6];
extern s16 lbl_1_bss_60;
extern s32 lbl_1_bss_64;
extern HuVecF lbl_1_bss_68;
extern W06_OPENING lbl_1_bss_74;
extern W06_CHAIN lbl_1_bss_7C[20];
extern s32 lbl_1_bss_2AC[14];
extern W06_BSS2E4 lbl_1_bss_2E4[4][3];
extern W06_WORK lbl_1_bss_404;
extern W06_BOARDWORK *lbl_1_bss_4B0;
extern MBOBJID lbl_1_bss_4B4;

/* Prototypes: part 1's are settled; the others are provisional (argument use read from the
   asm, return types unknown): the owning part fixes them. */

/* Part 1 */
void ObjectSetup(void);
void fn_1_F4(void);
void fn_1_99C(void);
void fn_1_AD0(OMOBJ *obj);
void fn_1_BD4(void);
void fn_1_1160(void);
void fn_1_1228(void);
void fn_1_1248(void);
void fn_1_124C(int playerNo);
void fn_1_127C(int playerNo);
int fn_1_1280(int playerNo, s16 masuId);
int fn_1_135C(void);
int fn_1_1364(int playerNo, s16 masuId);
int fn_1_1398(int playerNo, s16 masuId);
int fn_1_1444(void);
HSF_OBJECT *fn_1_144C(HU3D_MODEL *modelP, char *name);
HSF_OBJECT *fn_1_1494(HU3D_MODEL *modelP, char *name, HSF_OBJECT *obj);
void fn_1_1CDC(void);
void fn_1_1FCC(int playerNo, s16 masuId);
void fn_1_2AB8(int playerNo, s16 masuId);
void fn_1_30E4(void);
void fn_1_318C(void);

/* Part 2 */
void fn_1_3380(int playerNo, s16 masuId);
void fn_1_49AC(void);
void fn_1_4A40(void);
void fn_1_4CC0(int playerNo, s16 masuId);
void fn_1_6308(void);
void fn_1_63C4(void);
void fn_1_64D0(int playerNo, s16 masuId);

/* Part 3 */
void fn_1_6F38(void);
void fn_1_6FA4(void);
void fn_1_7100(int playerNo, s16 masuId);
void fn_1_92C8(void);
void fn_1_9360(HU3D_DRAW_OBJ *drawObj, HSF_MATERIAL *material);
void fn_1_9474(void);
void fn_1_9C38(void);
void fn_1_A204(int playerNo, s16 masuId);
void fn_1_A968(void);
void fn_1_AA48(void);
void fn_1_B464(void);
void fn_1_B584(void);
void fn_1_B820(void);
void fn_1_C1CC(void);
void fn_1_C5D0(int mode);
void fn_1_C92C(void);
void fn_1_CAF0(void);
void fn_1_CBE8(void);
void fn_1_D184(void);
void fn_1_D2E4(HU3D_MODEL *modelP, Mtx *mtx);
void fn_1_D4C8(HU3D_MODEL *modelP, MBPARTICLE *particleP, Mtx mtx);
void fn_1_DACC(HU3D_MODEL *modelP, MBPARTICLE *particleP, Mtx mtx);
void fn_1_E004(BOOL startF);
void fn_1_E104(void);
void fn_1_E224(void);
int fn_1_E3EC(int playerNo, int linkNum, s16 *linkTbl, BOOL partyF);

#endif
