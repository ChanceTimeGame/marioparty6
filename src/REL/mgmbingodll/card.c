/* @@HEAD@@ */
/* The four bingo cards on the stage */
#include "REL/mgmbingodll/mgmbingo.h"
#include "game/audio.h"
#include "game/data.h"
#include "game/frand.h"
#include "game/gamework.h"
#include "game/hsfformat.h"
#include "game/memory.h"
#include "game/pad.h"
#include "humath.h"
#include "string.h"

#include "datadir_enum.h"

/* lbl_1_bss_A30's models */
#define CARD_MODEL_MAX 71
#define CARD_MDL_STAGE 0
#define CARD_MDL_HOOK(playerNo) ((playerNo) + 3)
#define CARD_MDL_BACK(playerNo) ((playerNo) + 7)
#define CARD_MDL_FRONT(playerNo) ((playerNo) + 11)
#define CARD_MDL_OPEN(playerNo, no) ((playerNo) * 2 + (no) + 15)
#define CARD_MDL_REACH(playerNo, no) ((playerNo) * 12 + (no) + 23)

/* .bss comes out in reverse definition order */
HuVecF lbl_1_bss_A3C[4]; /* each card's center */
s16 lbl_1_bss_A34[4]; /* open effects started this frame */
OMOBJ *lbl_1_bss_A30;
HSF_OBJECT *lbl_1_bss_850[4][BINGO_SYMBOL_MAX];
HSF_OBJECT *lbl_1_bss_670[4][BINGO_SYMBOL_MAX];
s16 lbl_1_bss_57E[4][BINGO_SYMBOL_MAX];
s16 lbl_1_bss_48E[4][BINGO_SYMBOL_MAX];
s16 lbl_1_bss_39E[4][BINGO_SYMBOL_MAX];
HU3D_MODELID lbl_1_bss_39C;
OMOBJ *lbl_1_bss_398;
ANIMDATA *lbl_1_bss_388[4];
HU3D_ANIMID lbl_1_bss_37E[4];
s16 lbl_1_bss_2B6[4][BINGO_SQUARE_MAX];
s16 lbl_1_bss_2B4;
ANIMDATA *lbl_1_bss_28C[10];
HUSPR_GROUPID lbl_1_bss_288;
HUSPRID lbl_1_bss_274[10];
HU3D_MODELID lbl_1_bss_24C[20];
OMOBJ *lbl_1_bss_248;
HuVecF lbl_1_bss_1AC[13];
HuVecF lbl_1_bss_110[13];
s16 lbl_1_bss_F4[13];
s16 lbl_1_bss_F2;
s16 lbl_1_bss_F0;

s32 lbl_1_data_2A8[CARD_MODEL_MAX] = {
    DATANUM(DATA_mgmbingo, 2), DATANUM(DATA_mgmbingo, 0), DATANUM(DATA_mgmbingo, 1), DATANUM(DATA_mgmbingo, 5), DATANUM(DATA_mgmbingo, 6), DATANUM(DATA_mgmbingo, 7),
    DATANUM(DATA_mgmbingo, 8), DATANUM(DATA_mgmbingo, 4), DATANUM(DATA_mgmbingo, 4), DATANUM(DATA_mgmbingo, 4), DATANUM(DATA_mgmbingo, 4), DATANUM(DATA_mgmbingo, 3),
    DATANUM(DATA_mgmbingo, 3), DATANUM(DATA_mgmbingo, 3), DATANUM(DATA_mgmbingo, 3), DATANUM(DATA_mgmbingo, 10), DATANUM(DATA_mgmbingo, 10), DATANUM(DATA_mgmbingo, 10),
    DATANUM(DATA_mgmbingo, 10), DATANUM(DATA_mgmbingo, 10), DATANUM(DATA_mgmbingo, 10), DATANUM(DATA_mgmbingo, 10), DATANUM(DATA_mgmbingo, 10), DATANUM(DATA_mgmbingo, 11),
    DATANUM(DATA_mgmbingo, 11), DATANUM(DATA_mgmbingo, 11), DATANUM(DATA_mgmbingo, 11), DATANUM(DATA_mgmbingo, 11), DATANUM(DATA_mgmbingo, 12), DATANUM(DATA_mgmbingo, 12),
    DATANUM(DATA_mgmbingo, 12), DATANUM(DATA_mgmbingo, 12), DATANUM(DATA_mgmbingo, 12), DATANUM(DATA_mgmbingo, 13), DATANUM(DATA_mgmbingo, 13), DATANUM(DATA_mgmbingo, 11),
    DATANUM(DATA_mgmbingo, 11), DATANUM(DATA_mgmbingo, 11), DATANUM(DATA_mgmbingo, 11), DATANUM(DATA_mgmbingo, 11), DATANUM(DATA_mgmbingo, 12), DATANUM(DATA_mgmbingo, 12),
    DATANUM(DATA_mgmbingo, 12), DATANUM(DATA_mgmbingo, 12), DATANUM(DATA_mgmbingo, 12), DATANUM(DATA_mgmbingo, 13), DATANUM(DATA_mgmbingo, 13), DATANUM(DATA_mgmbingo, 11),
    DATANUM(DATA_mgmbingo, 11), DATANUM(DATA_mgmbingo, 11), DATANUM(DATA_mgmbingo, 11), DATANUM(DATA_mgmbingo, 11), DATANUM(DATA_mgmbingo, 12), DATANUM(DATA_mgmbingo, 12),
    DATANUM(DATA_mgmbingo, 12), DATANUM(DATA_mgmbingo, 12), DATANUM(DATA_mgmbingo, 12), DATANUM(DATA_mgmbingo, 13), DATANUM(DATA_mgmbingo, 13), DATANUM(DATA_mgmbingo, 11),
    DATANUM(DATA_mgmbingo, 11), DATANUM(DATA_mgmbingo, 11), DATANUM(DATA_mgmbingo, 11), DATANUM(DATA_mgmbingo, 11), DATANUM(DATA_mgmbingo, 12), DATANUM(DATA_mgmbingo, 12),
    DATANUM(DATA_mgmbingo, 12), DATANUM(DATA_mgmbingo, 12), DATANUM(DATA_mgmbingo, 12), DATANUM(DATA_mgmbingo, 13), DATANUM(DATA_mgmbingo, 13),
};

s32 lbl_1_data_3C4[3] = { DATANUM(DATA_mgmbingo, 16), DATANUM(DATA_mgmbingo, 18), DATANUM(DATA_mgmbingo, 17) };

char *lbl_1_data_400[4] = { "f-itemfook1", "f-itemfook2", "f-itemfook3", "f-itemfook4" };

char *lbl_1_data_440[4] = { "f-itemfook5", "f-itemfook6", "f-itemfook7", "f-itemfook8" };

char *lbl_1_data_51C[BINGO_SYMBOL_MAX] = {
    "f-ha1", "f-ha2", "f-ha3", "f-ha4", "f-ha5", "f-ha6",
    "f-ha7", "f-ha8", "f-ha9", "f-ha10", "f-ha11", "f-ha12",
    "f-ha13", "f-ha14", "f-ha15", "f-ha16", "f-ha17", "f-ha18",
    "f-ha19", "f-ha20", "f-ha21", "f-ha22", "f-ha23", "f-ha24",
    "f-ha25", "f-ha26", "f-ha27", "f-ha28", "f-ha29", "f-ha30",
};

char *lbl_1_data_5A0 = "f-ha_top";

/* the squares, from the card's center */
HuVecF lbl_1_data_5A4[BINGO_LINE_MAX][BINGO_LINE_MAX] = {
    { { -100.0f, 100.0f, 2.0f }, { -50.0f, 100.0f, 2.0f }, { 0.0f, 100.0f, 2.0f }, { 50.0f, 100.0f, 2.0f }, { 100.0f, 100.0f, 2.0f } },
    { { -100.0f, 50.0f, 2.0f }, { -50.0f, 50.0f, 2.0f }, { 0.0f, 50.0f, 2.0f }, { 50.0f, 50.0f, 2.0f }, { 100.0f, 50.0f, 2.0f } },
    { { -100.0f, 0.0f, 2.0f }, { -50.0f, 0.0f, 2.0f }, { 0.0f, 0.0f, 2.0f }, { 50.0f, 0.0f, 2.0f }, { 100.0f, 0.0f, 2.0f } },
    { { -100.0f, -50.0f, 2.0f }, { -50.0f, -50.0f, 2.0f }, { 0.0f, -50.0f, 2.0f }, { 50.0f, -50.0f, 2.0f }, { 100.0f, -50.0f, 2.0f } },
    { { -100.0f, -100.0f, 2.0f }, { -50.0f, -100.0f, 2.0f }, { 0.0f, -100.0f, 2.0f }, { 50.0f, -100.0f, 2.0f }, { 100.0f, -100.0f, 2.0f } },
};

/* @@PART1@@ */
/* @@PART2@@ */
/* @@END@@ */
