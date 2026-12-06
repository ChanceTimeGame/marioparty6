/* @@HEAD@@ */
#include "REL/mdminidll.h"
#include "game/armem.h"
/* Retail calls these unprototyped (extsh on s16 arguments) */
#define HuAudFXPanning HuAudFXPanning_proto
#define HuAudFXVolSet HuAudFXVolSet_proto
#define HuAudFXPlayPan HuAudFXPlayPan_proto
#define HuAudFXPlayVolPan HuAudFXPlayVolPan_proto
#include "game/audio.h"
#undef HuAudFXPanning
#undef HuAudFXVolSet
#undef HuAudFXPlayPan
#undef HuAudFXPlayVolPan
void HuAudFXPanning();
s32 HuAudFXVolSet();
int HuAudFXPlayPan();
int HuAudFXPlayVolPan();
#define CharMotionAMemPGet CharMotionAMemPGet_proto
#include "game/charman.h"
#undef CharMotionAMemPGet
/* compared with li 0 + cmplw: retail sees a pointer result */
void *CharMotionAMemPGet(s16 charNo);
#include "game/data.h"
#include "game/flag.h"
#include "game/gamework.h"
#include "game/memory.h"
#include "game/pad.h"
#include "game/printfunc.h"
#include "game/wipe.h"
#include "humath.h"
#include "string.h"
#include "stdio.h"
#include "dolphin.h"

#include "datadir_enum.h"

/* frandmod and rand8 are called unprototyped: game/frand.h stays out of this unit */

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

/* .bss is laid out in reverse definition order */
s32 lbl_1_bss_864[5];
HU3D_LIGHTID lbl_1_bss_860[2];
HUWINID lbl_1_bss_858[4];
MDMINI_CAMERA lbl_1_bss_808;
MDMINI_RULE lbl_1_bss_804;
MDMINI_PLAYER lbl_1_bss_7CC[4];
ANIMDATA *lbl_1_bss_764[26];
HUSPR_GROUPID lbl_1_bss_752[9];
HUSPRID lbl_1_bss_71C[27];
ANIMDATA *lbl_1_bss_6C8[21];
MDMINI_MODEL lbl_1_bss_230[21];
MDMINI_PATH lbl_1_bss_1D0[2];
MDMINI_PATH lbl_1_bss_170[2];
MDMINI_PATH lbl_1_bss_B0[4];
HuVecF lbl_1_bss_80[4];
HuVecF lbl_1_bss_50[4];
float lbl_1_bss_38[6];
s16 lbl_1_bss_34;
OMOBJ *lbl_1_bss_30;
s16 lbl_1_bss_2C;
s16 lbl_1_bss_2A;
s16 lbl_1_bss_28;
OMOBJ *lbl_1_bss_24;
OMOBJ *lbl_1_bss_1C[2];
OMOBJ *lbl_1_bss_18;
OMOBJ *lbl_1_bss_14;
OMOBJ *lbl_1_bss_10;
OMOBJ *lbl_1_bss_C;
OMOBJ *lbl_1_bss_8;
OMOBJMAN *lbl_1_bss_4;
s16 lbl_1_bss_0;

s16 lbl_1_data_0[23] = { 601, 602, 603, 604, 605, 606, 607, 608, 609, 610, 611, 612, 613, 614, 615, 616, 618, 619, 620, 621, 648, 650, -1 };
s16 lbl_1_data_2E[11] = { 625, 626, 627, 628, 629, 630, 631, 632, 633, 634, -1 };
s16 lbl_1_data_44[12] = { 635, 636, 637, 638, 639, 640, 641, 643, 644, 645, 668, -1 };
s16 lbl_1_data_5C[16] = { 617, 624, 651, 652, 653, 654, 655, 656, 657, 658, 659, 660, 661, 662, 663, -1 };
s16 lbl_1_data_7C[11] = { 601, 604, 606, 608, 615, 621, 648, 650, 646, 649, -1 };
s32 lbl_1_data_94 = -1;
s32 lbl_1_data_98[26] = {
    DATANUM(DATA_mdmini, 22), DATANUM(DATA_mdmini, 4), DATANUM(DATA_mdmini, 5), DATANUM(DATA_mdmini, 6),
    DATANUM(DATA_mdmini, 7), DATANUM(DATA_mdmini, 8), DATANUM(DATA_mdmini, 9), DATANUM(DATA_mdmini, 16),
    DATANUM(DATA_mdmini, 17), DATANUM(DATA_mdmini, 10), DATANUM(DATA_mdmini, 11), DATANUM(DATA_mdmini, 12),
    DATANUM(DATA_mdmini, 13), DATANUM(DATA_mdmini, 14), DATANUM(DATA_mdmini, 15), DATANUM(DATA_mdmini, 24),
    DATANUM(DATA_mdmini, 24), DATANUM(DATA_mdmini, 24), DATANUM(DATA_mdmini, 24), DATANUM(DATA_mdmini, 24),
    DATANUM(DATA_mdmini, 24), DATANUM(DATA_mdmini, 21), DATANUM(DATA_mdmini, 19), DATANUM(DATA_mdmini, 18),
    DATANUM(DATA_mdmini, 23), DATANUM(DATA_mdmini, 93),
};
s16 lbl_1_data_100[10] = { 2, 6, 6, 4, 2, 2, 2, 2, 1, 0 };
MDMINI_SPRDATA lbl_1_data_114[27] = {
    { 0, 0, 0, 10, 0, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f },
    { 1, 0, 15, 0, 0, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f },
    { 1, 1, 15, 0, 1, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f },
    { 1, 2, 15, 0, 5, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f },
    { 1, 3, 15, 0, 2, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f },
    { 1, 4, 15, 0, 3, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f },
    { 1, 5, 15, 0, 4, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f },
    { 2, 0, 21, 0, 0, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f },
    { 2, 1, 21, 0, 2, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f },
    { 2, 2, 21, 0, 5, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f },
    { 2, 3, 21, 0, 7, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f },
    { 2, 4, 21, 0, 4, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f },
    { 2, 5, 21, 0, 6, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f },
    { 3, 0, 22, 0, 0, 0.0f, 0.0f, 0.8f, 0.8f, 0.0f },
    { 3, 1, 22, 0, 0, 0.0f, 0.0f, 0.8f, 0.8f, 0.0f },
    { 3, 2, 22, 0, 0, 0.0f, 0.0f, 0.8f, 0.8f, 0.0f },
    { 3, 3, 22, 0, 0, 0.0f, 0.0f, 0.8f, 0.8f, 0.0f },
    { 4, 0, 22, 9, 0, 22.0f, -24.0f, 1.0f, 1.0f, 0.0f },
    { 4, 1, 23, 10, 0, 22.0f, -24.0f, 1.0f, 1.0f, 0.0f },
    { 5, 0, 22, 9, 0, 22.0f, -24.0f, 1.0f, 1.0f, 0.0f },
    { 5, 1, 23, 10, 0, 22.0f, -24.0f, 1.0f, 1.0f, 0.0f },
    { 6, 0, 22, 9, 0, 22.0f, -24.0f, 1.0f, 1.0f, 0.0f },
    { 6, 1, 23, 10, 0, 22.0f, -24.0f, 1.0f, 1.0f, 0.0f },
    { 7, 0, 22, 9, 0, 22.0f, -24.0f, 1.0f, 1.0f, 0.0f },
    { 7, 1, 23, 10, 0, 22.0f, -24.0f, 1.0f, 1.0f, 0.0f },
    { 0, 1, 24, 0, 0, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f },
    { 8, 0, 25, 0, 0, 288.0f, 240.0f, 10.0f, 10.0f, 0.0f },
};
s32 lbl_1_data_474[21] = {
    DATANUM(DATA_mdmini, 28), DATANUM(DATA_mdmini, 29), DATANUM(DATA_mdmini, 30), DATANUM(DATA_mdmini, 31),
    DATANUM(DATA_mdmini, 32), DATANUM(DATA_mdmini, 33), DATANUM(DATA_mdmini, 34), DATANUM(DATA_mdmini, 35),
    DATANUM(DATA_mdmini, 36), DATANUM(DATA_mdmini, 37), DATANUM(DATA_mdmini, 38), DATANUM(DATA_mdmini, 39),
    DATANUM(DATA_mdmini, 40), DATANUM(DATA_mdmini, 41), DATANUM(DATA_mdmini, 45), DATANUM(DATA_mdmini, 42),
    DATANUM(DATA_mdmini, 43), DATANUM(DATA_mdmini, 44), DATANUM(DATA_mdmini, 26), DATANUM(DATA_mdmini, 27),
    DATANUM(DATA_mdmini, 46),
};
HuVecF lbl_1_data_4C8[38] = {
    { 0.0f, 275.0f, 0.0f },
    { -200.0f, 325.0f, 0.0f },
    { -120.0f, 225.0f, 0.0f },
    { -40.0f, 325.0f, 0.0f },
    { 40.0f, 225.0f, 0.0f },
    { 120.0f, 325.0f, 0.0f },
    { 200.0f, 225.0f, 0.0f },
    { -200.0f, 275.0f, 0.0f },
    { -120.0f, 275.0f, 0.0f },
    { -40.0f, 275.0f, 0.0f },
    { 40.0f, 275.0f, 0.0f },
    { 120.0f, 275.0f, 0.0f },
    { 200.0f, 275.0f, 0.0f },
    { 0.0f, 275.0f, -800.0f },
    { -195.0f, 380.0f, 0.0f },
    { -65.0f, 380.0f, 0.0f },
    { 65.0f, 380.0f, 0.0f },
    { 195.0f, 380.0f, 0.0f },
    { -130.0f, 240.0f, 0.0f },
    { 0.0f, 240.0f, 0.0f },
    { 130.0f, 240.0f, 0.0f },
    { -195.0f, 100.0f, 0.0f },
    { -65.0f, 100.0f, 0.0f },
    { 65.0f, 100.0f, 0.0f },
    { 195.0f, 100.0f, 0.0f },
    { -180.0f, 60.0f, 0.0f },
    { -60.0f, 60.0f, 0.0f },
    { 60.0f, 60.0f, 0.0f },
    { 180.0f, 60.0f, 0.0f },
    { -180.0f, 125.0f, 0.0f },
    { -60.0f, 125.0f, 0.0f },
    { 60.0f, 125.0f, 0.0f },
    { 180.0f, 125.0f, 0.0f },
    { -180.0f, 275.0f, 0.0f },
    { -60.0f, 275.0f, 0.0f },
    { 60.0f, 275.0f, 0.0f },
    { 180.0f, 275.0f, 0.0f },
    { 0.0f, 125.0f, 0.0f },
};
s32 lbl_1_data_690 = -1;

/* @@PART1@@ */

/* @@PART2@@ */
/* @@PART3@@ */
/* @@PART4@@ */
/* @@PART5@@ */
/* @@END@@ */
