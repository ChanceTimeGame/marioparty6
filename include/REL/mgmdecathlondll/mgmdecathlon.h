#ifndef _REL_MGMDECATHLON_H
#define _REL_MGMDECATHLON_H

#include "dolphin.h"
#include "datadir_enum.h"
#include "game/animdata.h"
#include "game/data.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/hsfex.h"
#include "game/memory.h"
#include "game/mgdata.h"
#include "game/object.h"
#include "game/process.h"
#include "game/sprite.h"
#include "game/window.h"

/* OMOBJ.data of the four player objects */
typedef struct MgdPlayer_s {
    s16 no; //0x00
    s16 charNo; //0x02
    s16 padNo; //0x04
    s16 grpNo; //0x06
    s32 type; //0x08
    s16 comDif; //0x0C
    s16 mode; //0x0E
    s16 motNo; //0x10
    HuVecF pos; //0x14
    HuVecF rot; //0x20
    float height; //0x2C
    HuVecF targetPos; //0x30
} MGD_PLAYER; //size 0x3C

typedef struct MgdMotion_s {
    s16 motNo; //0x00
    float shiftTime; //0x04
    u32 attr; //0x08
    BOOL voiceF; //0x0C
} MGD_MOTION; //size 0x10

typedef struct MgdScore_s {
    BOOL validF; //0x00
    s32 value; //0x04
    s32 score; //0x08
} MGD_SCORE; //size 0xC

/* one player's row of the score board: lbl_1_bss_B8->data is an array of four */
typedef struct MgdBoard_s {
    s16 rank; //0x00
    s16 nextRank; //0x02
    s16 prevRank; //0x04
    s16 pos; //0x06 row from the top
    s16 nextPos; //0x08
    s16 prevPos; //0x0A
    HU3D_MODELID rankMdl[4]; //0x0C
    HU3D_MODELID charMdl; //0x14
    HU3D_MODELID scoreMdl[5][10]; //0x16
    HU3D_MODELID plusMdl; //0x7A
    HU3D_MODELID pointMdl[4][10]; //0x7C
} MGD_BOARD; //size 0xCC

typedef struct MgdMg_s {
    s16 mgNo; //0x00
    MG_DATA *data; //0x04
} MGD_MG; //size 0x8

extern OMOBJ *lbl_1_bss_90;
extern s16 lbl_1_bss_94;
extern s16 lbl_1_bss_96;
extern s16 lbl_1_bss_98;
extern OMOBJ *lbl_1_bss_9C;
extern OMOBJ *lbl_1_bss_A0;
extern OMOBJ *lbl_1_bss_A8[4];
extern OMOBJ *lbl_1_bss_B8;
extern s16 lbl_1_bss_BC;
extern s16 lbl_1_bss_BE;
extern OMOBJMAN *lbl_1_bss_C0;

extern s32 lbl_1_data_3C0[8];
extern s32 lbl_1_data_3E0[8][2];
extern HuVecF lbl_1_data_420[8];
extern s32 lbl_1_data_4A8[8];
extern HuVecF lbl_1_data_4C8[4];
extern MGD_MOTION lbl_1_data_4F8[9];
extern s32 lbl_1_data_5D8;
extern HuVecF lbl_1_data_5DC[4];
extern s32 lbl_1_data_60C[4];
extern HuVecF lbl_1_data_61C[4];
extern s32 lbl_1_data_64C[14];
extern HuVecF lbl_1_data_684[4];
extern s32 lbl_1_data_6B4[10];
extern float lbl_1_data_6DC[5];
extern float lbl_1_data_6F0[4];
extern float lbl_1_data_700;
extern float lbl_1_data_704[4];
extern float lbl_1_data_714[4];
extern float lbl_1_data_724;
extern MGD_SCORE lbl_1_data_744[10][11];
extern s32 lbl_1_data_C70;
extern s32 lbl_1_data_C74;
extern s32 lbl_1_data_C78[5];
extern s32 lbl_1_data_C8C;
extern s32 lbl_1_data_C90;
extern s32 lbl_1_data_C94;
extern s32 lbl_1_data_C98[14];
extern MGD_MG lbl_1_data_CD0[10];

/* files before mine */
void fn_1_0(void);
void fn_1_184(void);
void fn_1_188(s16 no);
void fn_1_20D8(void);
void fn_1_21DC(void);
s16 fn_1_22E0(void);
void fn_1_2704(void);
s16 fn_1_28E8(void);
void fn_1_337C(void);
void fn_1_4130(void);
void fn_1_5130(void);
s16 fn_1_567C(void);
void fn_1_5900(void);
void fn_1_5AFC(void);
void fn_1_5DF8(void);
s16 fn_1_6188(void);
void fn_1_65A0(s16 playerNo);

/* guide.c */
void fn_1_6960(void);
void fn_1_6DC4(u16 onF);
void fn_1_6E38(void);
void fn_1_6E50(void);
void fn_1_6E68(void);
void fn_1_75C4(void);
void fn_1_78DC(void);
s16 fn_1_7A6C(void);
void fn_1_7BF8(void);
void fn_1_8708(void);
void fn_1_8778(u16 onF);
void fn_1_87EC(void);
void fn_1_8818(OMOBJ *obj);

/* player.c */
void fn_1_90DC(OMOBJ *obj, s16 motNo);
void fn_1_92B8(void);
void fn_1_9688(void);
s16 fn_1_9744(s16 playerNo); /* its character */
s16 fn_1_9784(s16 playerNo); /* its COM flag */
s16 fn_1_97BC(s16 playerNo); /* its pad */
void fn_1_97F0(void);
void fn_1_98F4(void);
void fn_1_9A5C(s16 playerNo, s16 winF);
/* fn_1_9AAC(s16 playerNo, s16 winF): score.c calls it unprototyped */
void fn_1_9AFC(void);
void fn_1_9CD0(void);
void fn_1_9DA0(void);
void fn_1_9DF8(void);
void fn_1_9E50(HuVecF *pos); /* the players' mean position */
void fn_1_9F30(OMOBJ *obj);

/* score.c */
void fn_1_BC00(void);
void fn_1_C2FC(void);
void fn_1_C344(s16 dispF);
void fn_1_C3DC(void);
void fn_1_C428(void);
void fn_1_C46C(void);
void fn_1_C4C4(void);
s16 fn_1_C51C(void);
void fn_1_C540(void);
void fn_1_C5FC(void);
void fn_1_C6C8(OMOBJ *obj);
void fn_1_D484(s16 *rank);
void fn_1_D518(s16 playerNo, s16 posNo);
void fn_1_D788(s16 playerNo);
void fn_1_DAEC(s16 playerNo);
void fn_1_DB94(s16 playerNo);
void fn_1_DCF8(void);
void fn_1_DE84(s16 playerNo);
void fn_1_DFB0(void);
void fn_1_E058(s16 *order, s16 *rank);
s32 fn_1_E23C(s16 mgNo, s16 playerNo);
void fn_1_E64C(s16 mgNo, s16 playerNo);
void fn_1_E7A4(void);
void fn_1_E870(s16 playerNo);

/* main.c */
void ObjectSetup(void);
void fn_1_ED78(void);
void fn_1_F0D8(void);
void fn_1_F184(void);
s32 fn_1_FB2C(HuVecF *src, HuVecF *dst);
void fn_1_FC84(float rotX, float rotY, float rotZ, HuVecF src, HuVecF *dst);
double fn_1_FD44(HuVecF a, HuVecF b);

#endif
