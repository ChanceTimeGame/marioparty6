#ifndef _REL_OPTIONDLL_OPTION_H
#define _REL_OPTIONDLL_OPTION_H

/* The options screen. Retail files, in link order:
   option.c (the menu), record.c (the records), sound.c (the sound test), mic.c (the
   microphone test) and model.c (models, sprites and the panel textures). */

#include "dolphin.h"
#include "game/animdata.h"
#include "game/audio.h"
#include "game/data.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/memory.h"
#include "game/mgdata.h"
#include "game/mic.h"
#include "game/object.h"
#include "game/pad.h"
#include "game/process.h"
#include "game/sprite.h"
#include "game/window.h"
#include "game/wipe.h"
#include "humath.h"
#include "string.h"

#include "datadir_enum.h"
#include "messdir_enum.h"

#define OPT_MESS(no) MESSNUM(MESS_OPTION_MESS, no)
#define OPT_GUIDE_MESS(no) MESSNUM(MESS_SYS_GUIDE, no)

#define OPT_PANEL_MAX 7 /* entries of the main menu */
#define OPT_SPR_MAX 105 /* members of the sprite group lbl_1_bss_5D4 */
#define OPT_WIN_MAX 7 /* lines of a record list */
#define OPT_PRIZE_MAX 42
#define OPT_MODEL_MAX 25
#define OPT_ANIM_MAX 60
#define OPT_PANEL_NUM 17 /* models with an entry in lbl_1_bss_5D6 */

/* members of the sprite group lbl_1_bss_5D4 */
#define OPT_SPR_UP 2
#define OPT_SPR_DOWN 3
#define OPT_SPR_BOARD 4
#define OPT_SPR_LEFT 5
#define OPT_SPR_RIGHT 6
#define OPT_SPR_CURSOR 7
#define OPT_SPR_DIGIT 19
#define OPT_SPR_RANK 69
#define OPT_SPR_EVENT 79
#define OPT_SPR_TOTAL 89
#define OPT_SPR_CHAR 94

/* lbl_1_data_0: the Miracle Book entries bought with stars */
typedef struct OptPrizeData_s {
    s16 no; /* 0x00 -1: a heading */
    s16 type; /* 0x02 -1 ends the table */
    u32 name; /* 0x04 */
    u32 mess; /* 0x08 */
    s16 num; /* 0x0C */
} OPT_PRIZE_DATA; /* size 0x10 */

/* One Decathlon result */
typedef struct OptDeca_s {
    s16 charNo; /* 0x00 */
    s16 finalScore; /* 0x02 */
    s16 mgScore[10]; /* 0x04 */
} OPT_DECA; /* size 0x18 */

/* lbl_1_bss_8: the settings and records read from the save data */
typedef struct OptWork_s {
    s16 vibrate; /* 0x000 */
    s16 mic; /* 0x002 */
    s16 sound; /* 0x004 */
    s16 boardPlayNum[6]; /* 0x006 */
    s16 charPlayNum[6][11]; /* 0x012 */
    OPT_DECA deca[10]; /* 0x096 */
    s32 prizeF[OPT_PRIZE_MAX]; /* 0x188 */
    s16 prizeNum[OPT_PRIZE_MAX]; /* 0x230 */
    u32 prizeName[OPT_PRIZE_MAX]; /* 0x284 */
    u32 prizeMess[OPT_PRIZE_MAX]; /* 0x32C */
    s32 mgUnlock[100]; /* 0x3D4 */
    u8 renshoNum; /* 0x564 */
    u8 rensho[100]; /* 0x565 */
} OPT_WORK; /* size 0x5CC */

/* A cube's two texture animations and its model */
typedef struct OptPanel_s {
    HU3D_ANIMID animFront; /* 0x00 */
    HU3D_ANIMID animBack; /* 0x02 */
    HU3D_MODELID modelId; /* 0x04 */
} OPT_PANEL; /* size 0x06 */

/* The choices of a submenu (fn_1_3318) */
typedef struct OptSelect_s {
    s16 no; /* 0x00 */
    s16 num; /* 0x02 */
    s16 anim[10]; /* 0x04 */
    s16 bank[14]; /* 0x18 */
} OPT_SELECT; /* size 0x34 */

/* Retail calls Hu3D2Dto3D unprototyped: game/hsfex.h stays out of these files */
int Hu3D2Dto3D();

/* option.c */
extern OPT_WORK lbl_1_bss_8;
extern HUSPR_GROUPID lbl_1_bss_5D4;
extern OPT_PANEL lbl_1_bss_5D6[OPT_PANEL_NUM];
extern HU3D_MOTIONID lbl_1_bss_63C[OPT_MODEL_MAX];
extern HU3D_MODELID lbl_1_bss_66E[OPT_MODEL_MAX];
extern HUWINID lbl_1_bss_6A0; /* the key guide */
extern HUWINID lbl_1_bss_6A2; /* the messages */

void ObjectSetup(void);
void fn_1_804(void);
void fn_1_FDC(void);
void fn_1_1044(void);
void fn_1_1084(void);
void fn_1_18B8(s16 layerNo);
void fn_1_18D8(void);
void fn_1_19B8(s32 mode);
void fn_1_19E0(void);
s16 fn_1_1DF0(s16 no);
s16 fn_1_3318(HU3D_MODELID modelId, OPT_SELECT *select, u32 *messTbl);
void fn_1_3AE0(HU3D_MODELID modelId, s16 animFront, s16 bankFront, s16 animBack, s16 bankBack);
void fn_1_3BD8(OMOBJ *obj);

/* record.c */
extern u32 lbl_1_bss_848[100];
extern char lbl_1_bss_9D8[5][4];
extern HUWINID lbl_1_bss_9EC[OPT_WIN_MAX][2];
extern char lbl_1_bss_A08[OPT_WIN_MAX][30];

void fn_1_4738(void);
void fn_1_5620(void);
void fn_1_6504(s16 no);
void fn_1_6590(s16 top);
void fn_1_6898(void);
void fn_1_7728(s16 top);
void fn_1_7A74(void);
void fn_1_85E4(s16 no, float t);
void fn_1_879C(void);
void fn_1_8CA4(s16 no);
void fn_1_930C(u32 *mess, s16 num, u32 titleMess);
void fn_1_9F74(void);
void fn_1_B02C(s16 top, s16 num);
void fn_1_B1A0(s16 packFlag, s16 type);
s16 fn_1_C324(s16 packFlag, s16 type);
void fn_1_C3FC(s16 no);

/* sound.c */
void fn_1_C484(void);

/* mic.c */
void fn_1_E6F8(void);
void fn_1_EA6C(void);

/* model.c */
extern ANIMDATA *lbl_1_bss_BF8[OPT_ANIM_MAX];

void fn_1_F1D8(void);
void fn_1_F394(void);
void fn_1_F410(HU3D_MODELID modelId, s16 animFront, s16 bankFront, s16 animBack, s16 bankBack);
BOOL fn_1_F544(HU3D_MODELID modelId, s16 animFront, s16 bankFront, s16 animBack, s16 bankBack);
float fn_1_F684(HUSPR_GROUPID grpId, s16 memberNo);

#endif
