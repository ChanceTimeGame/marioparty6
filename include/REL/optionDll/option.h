#ifndef _REL_OPTIONDLL_H
#define _REL_OPTIONDLL_H

#include "dolphin.h"
#include "datadir_enum.h"
#include "messdir_enum.h"
#include "game/animdata.h"
#include "game/data.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/memory.h"
#include "game/mgdata.h"
#include "game/pad.h"
#include "game/process.h"
#include "game/sprite.h"
#include "game/window.h"

/* The options screen: retail files option.c, record.c, sound.c, mic.c and
   model.c */

#define OPTION_SPR_MAX 105
#define OPTION_ANIM_MAX 60
#define OPTION_MDL_MAX 25
#define OPTION_TEXANIM_MAX 17
#define OPTION_RECORD_MAX 42
#define OPTION_MG_MAX 100

/* members of the sprite group lbl_1_bss_5D4 */
#define OPTION_SPR_UP 2
#define OPTION_SPR_DOWN 3
#define OPTION_SPR_BOARD 4
#define OPTION_SPR_LEFT 5
#define OPTION_SPR_RIGHT 6
#define OPTION_SPR_CURSOR 7
#define OPTION_SPR_DIGIT 19
#define OPTION_SPR_RANK 69
#define OPTION_SPR_EVENT 79
#define OPTION_SPR_TOTAL 89
#define OPTION_SPR_CHAR 94

/* one row of the decathlon ranking */
typedef struct OptionDeca_s {
    s16 charNo; //0x00
    s16 score; //0x02
    s16 mgScore[10]; //0x04
} OPTION_DECA; //size 0x18

typedef struct OptionData_s {
    u8 unk00[0x96]; //0x00
    OPTION_DECA deca[GW_DECA_SCORE_MAX]; //0x96
    s32 recordF[OPTION_RECORD_MAX]; //0x188
    s16 recordStar[OPTION_RECORD_MAX]; //0x230
    u32 recordMess[OPTION_RECORD_MAX]; //0x284
    u32 recordHelpMess[OPTION_RECORD_MAX]; //0x32C
    s32 mgF[OPTION_MG_MAX]; //0x3D4
    u8 renshoMgNum; //0x564
    u8 renshoMg[OPTION_MG_MAX]; //0x565
} OPTION_DATA; //size 0x5CC

/* the two face textures of a character model */
typedef struct OptionTexAnim_s {
    HU3D_ANIMID animId[2]; //0x00
    HU3D_MODELID modelId; //0x04
} OPTION_TEXANIM; //size 0x6

/* option.c */
extern OPTION_DATA lbl_1_bss_8;
extern HUSPR_GROUPID lbl_1_bss_5D4;
extern OPTION_TEXANIM lbl_1_bss_5D6[OPTION_TEXANIM_MAX];
extern HU3D_MOTIONID lbl_1_bss_63C[OPTION_MDL_MAX];
extern HU3D_MODELID lbl_1_bss_66E[OPTION_MDL_MAX];
extern HUWINID lbl_1_bss_6A0;
extern HUWINID lbl_1_bss_6A2;

/* record.c */
extern u32 lbl_1_bss_848[OPTION_MG_MAX];
extern char lbl_1_bss_9D8[5][4];
extern HUWINID lbl_1_bss_9EC[7][2];
extern char lbl_1_bss_A08[7][30];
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
extern ANIMDATA *lbl_1_bss_BF8[OPTION_ANIM_MAX];
void fn_1_F1D8(void);
void fn_1_F394(void);
void fn_1_F410(HU3D_MODELID modelId, s16 animNo1, s16 bank1, s16 animNo2, s16 bank2);
BOOL fn_1_F544(HU3D_MODELID modelId, s16 animNo1, s16 bank1, s16 animNo2, s16 bank2);
float fn_1_F684(HUSPR_GROUPID grpId, s16 memberNo);

#endif
