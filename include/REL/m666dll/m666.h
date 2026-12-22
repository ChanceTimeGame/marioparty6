#ifndef _REL_M666DLL_M666_H
#define _REL_M666DLL_M666_H

#include "game/actman.h"
#include "game/audio.h"
#include "game/charman.h"
#include "game/data.h"
#include "game/flag.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/hsfex.h"
#include "game/memory.h"
#include "game/mic.h"
#include "game/object.h"
#include "game/pad.h"
#include "game/process.h"
#include "game/seqman.h"
#include "game/sprite.h"
#include "game/wipe.h"
#include "dolphin.h"

#include "datadir_enum.h"

/* no header declares these */
void HuMCListenerCreate(HUMC_CONTEXTID ctxId, HUMC_CONTEXT_CALLBACK cb, u8 flag);
void HuMCListenerKill(void);

/* A model or motion file and its attributes */
typedef struct M666File_s {
    s32 dataNum; /* 0x00 */
    u32 attr; /* 0x04 */
} M666_FILE;

/* A place on the edge of the field (lbl_1_data_728) */
typedef struct M666Place_s {
    HuVecF pos; /* 0x00 */
    float rotY; /* 0x0C */
    s16 side; /* 0x10 */
} M666_PLACE;

/* A bomb's start (lbl_1_data_2A0) */
typedef struct M666BombDef_s {
    HuVecF pos; /* 0x00 */
    float rotY; /* 0x0C */
    s16 type; /* 0x10 */
} M666_BOMBDEF;

/* One of the three field players (lbl_1_bss_8) */
typedef struct M666Player_s {
    MGPLAYER *player; /* 0x00 */
    s16 playerNo; /* 0x04 */
    s16 padNo; /* 0x06 */
    s16 charNo; /* 0x08 */
    s16 unk0A; /* 0x0A */
    s16 comDif; /* 0x0C: -1 for a human */
    s16 unk0E; /* 0x0E */
    s16 unk10; /* 0x10 */
    s16 unk12; /* 0x12 */
    float unk14; /* 0x14 */
    float unk18; /* 0x18 */
    s16 unk1C; /* 0x1C */
    s16 unk1E; /* 0x1E */
    s16 unk20; /* 0x20 */
    s16 unk22; /* 0x22 */
    s8 unk24_0 : 1; /* 0x24 */
    s8 unk24_1 : 1;
    s8 unk24_2 : 1;
    s8 unk24_3 : 1;
    s8 unk24_4 : 1;
    float unk28; /* 0x28 */
    float unk2C; /* 0x2C */
} M666_PLAYER;

/* The player who gives the orders by voice (lbl_1_bss_98) */
typedef struct M666Boss_s {
    s16 mdlId; /* 0x00 */
    s16 motId[6]; /* 0x02 */
    s16 playerNo; /* 0x0E */
    s16 comDif; /* 0x10: -1 for a human */
    s16 padNo; /* 0x12 */
    s16 charNo; /* 0x14 */
    s16 unk16; /* 0x16 */
    s16 unk18; /* 0x18 */
    s16 unk1A; /* 0x1A */
    u8 unk1C[0x28]; /* 0x1C */
} M666_BOSS;

/* A floor switch (lbl_1_bss_DC) */
typedef struct M666Switch_s {
    s16 mdlId; /* 0x00 */
    s16 unk02; /* 0x02 */
    s16 unk04; /* 0x04 */
    s32 unk08; /* 0x08: sound effect, -1 when none */
} M666_SWITCH;

typedef struct M666KillerSub_s {
    s16 unk00; /* 0x00 */
    s16 unk02; /* 0x02 */
    float unk04; /* 0x04 */
    float unk08; /* 0x08 */
} M666_KILLERSUB;

/* A killer, three lanes of three (lbl_1_bss_148) */
typedef struct M666Killer_s {
    MGACTOR *actor; /* 0x00 */
    s16 mdlId; /* 0x04 */
    M666_KILLERSUB unk08[8]; /* 0x08 */
    s16 unk68; /* 0x68 */
    s16 unk6A; /* 0x6A */
    s16 unk6C; /* 0x6C */
    float unk70; /* 0x70 */
    float unk74; /* 0x74 */
} M666_KILLER;

/* A launcher of eight bombs (lbl_1_bss_580) */
typedef struct M666Launcher_s {
    s16 mdlId; /* 0x00 */
    s16 unk02[8]; /* 0x02 */
    s16 unk12; /* 0x12 */
    s16 unk14; /* 0x14 */
} M666_LAUNCHER;

/* A bomb (lbl_1_bss_604) */
typedef struct M666Bomb_s {
    MGACTOR *actor; /* 0x00 */
    MGACTOR *blastActor; /* 0x04 */
    s16 mdlId; /* 0x08 */
    s16 unk0A; /* 0x0A */
    s16 motId[4]; /* 0x0C */
    s16 unk14; /* 0x14 */
    s16 unk16; /* 0x16 */
    s16 unk18; /* 0x18 */
    s16 unk1A; /* 0x1A */
    s16 unk1C; /* 0x1C */
    s16 unk1E; /* 0x1E */
    float unk20; /* 0x20 */
    float unk24; /* 0x24 */
} M666_BOMB;

/* A guard who runs to a switch (lbl_1_bss_D84) */
typedef struct M666Guard_s {
    s16 mdlId; /* 0x00 */
    s16 motId[7]; /* 0x02 */
    s16 unk10; /* 0x10 */
    s16 unk12; /* 0x12 */
    s16 unk14; /* 0x14 */
    s16 unk16; /* 0x16 */
    s16 unk18; /* 0x18 */
    s16 unk1A; /* 0x1A */
    float unk1C; /* 0x1C */
    float unk20; /* 0x20 */
} M666_GUARD;

/* lbl_1_bss_DF0 */
typedef struct M666Work_s {
    s16 unk00[11]; /* 0x00: models */
    s16 timeNo; /* 0x16: GwMgTime, 0 = day, 1 = night */
    s16 unk18; /* 0x18 */
    s16 unk1A; /* 0x1A */
    s16 unk1C; /* 0x1C */
    s32 bgmNo; /* 0x20 */
} M666_WORK;

/* A falling ball (lbl_1_bss_E3C) */
typedef struct M666Ball_s {
    MGACTOR *actor; /* 0x00 */
    s16 mdlId; /* 0x04 */
    s16 unk06; /* 0x06 */
    s16 unk08; /* 0x08 */
    s16 unk0A; /* 0x0A */
    s16 unk0C; /* 0x0C */
    s16 unk0E; /* 0x0E */
    s16 unk10; /* 0x10 */
    float unk14; /* 0x14 */
    float unk18; /* 0x18 */
} M666_BALL;

/* m666.c */
extern s16 lbl_1_bss_0;
extern u16 lbl_1_bss_2;
extern OMOBJMAN *lbl_1_bss_4;

/* game.c */
extern M666_PLAYER lbl_1_bss_8[3];
extern M666_BOSS lbl_1_bss_98;
extern M666_SWITCH lbl_1_bss_DC[9];
extern M666_KILLER lbl_1_bss_148[3][3];
extern M666_LAUNCHER lbl_1_bss_580[6];
extern M666_BOMB lbl_1_bss_604[6][8];
extern M666_GUARD lbl_1_bss_D84[3];
extern M666_WORK lbl_1_bss_DF0;
extern float lbl_1_bss_E14[9];
extern s16 lbl_1_bss_E38;
extern M666_BALL lbl_1_bss_E3C[3];
extern s32 lbl_1_bss_E90;
extern HuVecF lbl_1_bss_E94;
extern s16 lbl_1_bss_EA0[9];

extern HuVecF lbl_1_data_70;
extern HuVecF lbl_1_data_7C;
extern GXColor lbl_1_data_88[2];
extern s32 lbl_1_data_90[2];
extern s32 lbl_1_data_98[2];
extern s32 lbl_1_data_A0[2];
extern s32 lbl_1_data_A8[9][2];
extern HuVecF lbl_1_data_F0[9];
extern HuVecF lbl_1_data_15C[3];
extern float lbl_1_data_180[3];
extern float lbl_1_data_198[4];
extern HuVecF lbl_1_data_1A8[3];
extern float lbl_1_data_1CC[3];
extern M666_FILE lbl_1_data_1D8[7];
extern HuVecF lbl_1_data_210[9];
extern float lbl_1_data_27C[9];
extern M666_BOMBDEF lbl_1_data_2A0[48];
extern M666_FILE lbl_1_data_660[4];
extern M666_FILE lbl_1_data_680[6];
extern unsigned int lbl_1_data_6B0[16];
extern s32 lbl_1_data_6F0[14];
extern M666_PLACE lbl_1_data_728[9];
extern u16 lbl_1_data_7DC[11];

void ObjectSetup(void);
void fn_1_D8(s16 mode, s16 frameNo);
void fn_1_144(s16 mode, s16 frameNo);
void fn_1_190(s16 mode, s16 frameNo);
void fn_1_1D0(s16 mode, s16 frameNo);
void fn_1_244(s16 mode, s16 frameNo);
void fn_1_2B4(s16 mode, s16 frameNo);
void fn_1_2DC(s16 mode, s16 frameNo);
void fn_1_2FC(s16 mode, s16 frameNo);
void fn_1_300(s16 mode, s16 frameNo);
void fn_1_324(HUMC_RESPONSE *resp);
void fn_1_4AC(void);
void fn_1_78C(void);

void fn_1_8BC(void);
void fn_1_92C(void);
void fn_1_9D4(void);
void fn_1_B54(void);
void fn_1_F8C(void);
void fn_1_1004(s16 motNo, float shift);
s16 fn_1_1080(void);
void fn_1_1198(s16 type);
void fn_1_125C(s16 playerNo);
void fn_1_143C(void);
void fn_1_15F0(void);
void fn_1_1680(void);
void fn_1_17C8(s16 motNo, float shift, u32 attr);
void fn_1_1858(s16 type);
void fn_1_194C(s16 playerNo);
void fn_1_1CBC(s16 no);
void fn_1_2388(s16 no, s16 dir);
void fn_1_2458(s16 no);
void fn_1_3C9C(void);
void fn_1_40F8(s16 no, s16 type);
void fn_1_4378(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b);
void fn_1_4A40(void);
u16 fn_1_4C60(void);
void fn_1_4D20(void);
void fn_1_4F24(void);
void fn_1_51F4(s16 no);
void fn_1_5264(s16 no);
void fn_1_52EC(s16 no);
s16 fn_1_535C(s16 placeNo);
void fn_1_5580(s16 word);
void fn_1_5654(s16 word);
void fn_1_5A78(void);
void fn_1_6030(int no);

/* part 2 */
void fn_1_7CA0(void);
void fn_1_7D24(void);
void fn_1_7DA8(void);
void fn_1_7E9C(void);
void fn_1_80E0(void);
void fn_1_8164(void);
void fn_1_81E4(void);
void fn_1_84C4(void);
void fn_1_9ED8(void);
void fn_1_A1CC(void);
void fn_1_B30C(void);
void fn_1_B55C(void);
void fn_1_C630(void);
s16 fn_1_CB8C(s16 placeNo, s16 no);
void fn_1_D794(void);
s16 fn_1_D7DC(void);

#endif
