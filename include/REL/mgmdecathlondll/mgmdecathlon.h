#ifndef _REL_MGMDECATHLONDLL_H
#define _REL_MGMDECATHLONDLL_H

#include "dolphin.h"
#include "datadir_enum.h"
#include "game/data.h"
#include "game/gamework.h"
#include "game/hsfex.h"
#include "game/hu3d.h"
#include "game/memory.h"
#include "game/window.h"
#include "game/sprite.h"
#include "game/object.h"
#include "game/process.h"
#include "game/animdata.h"
#include "game/mgdata.h"

/* Minigame Mode's ten-event decathlon: retail files camera.c, window.c,
   stage.c, guide.c, player.c, score.c and main.c */

#define DECA_MG_MAX 10
#define DECA_FIREWORK_MAX 10
#define DECA_MOTATTR_PAUSE_ALL \
    (HU3D_MOTATTR_PAUSE | HU3D_MOTATTR_SHIFT_PAUSE | HU3D_MOTATTR_SHAPE_PAUSE | HU3D_MOTATTR_OVL_PAUSE)

/* lbl_1_bss_18: the message window */
typedef struct DecaWin_s {
    HUWINID winId; //0x00
    float w; //0x04
    float h; //0x08
} DECA_WIN; //size 0xC

/* stage.c: lbl_1_bss_88->data */
typedef struct DecaFirework_s {
    HuVecF pos; //0x00
    HuVecF rot; //0x0C
    s16 time; //0x18 frames to its start, -1 running, -1000 done
} DECA_FIREWORK; //size 0x1C

/* guide.c: lbl_1_bss_9C->data */
typedef struct DecaSign_s {
    ANIMDATA *anim[DECA_MG_MAX]; //0x00
    HU3D_ANIMID animId; //0x28
} DECA_SIGN; //size 0x2C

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

/* main.c: the ten events */
typedef struct MgdMg_s {
    s16 mgNo; //0x00
    MG_DATA *data; //0x04
} MGD_MG; //size 0x8

/* camera.c */
extern s16 lbl_1_bss_0;
extern HU3D_MODELID lbl_1_bss_2[4];
extern HU3D_MOTIONID lbl_1_bss_A[4];
void fn_1_0(void);
void fn_1_184(void);
void fn_1_188(s16 no);
void fn_1_264(HU3D_MODELID modelId, s16 cameraBit, float maxTime, s16 mode);
void fn_1_310(HU3D_MODELID modelId, s16 cameraBit, HuVecF *pos, HuVecF *up, HuVecF *target, float maxTime, s16 mode);

/* window.c */
extern DECA_WIN lbl_1_bss_18;
extern char lbl_1_bss_24[4][21];
void fn_1_1D80(HUWINID winId, s16 insertNo);
void fn_1_1DD8(HUWINID winId);
void fn_1_1E70(s16 no);
void fn_1_1EB0(s16 no, u32 mess);
void fn_1_1FD4(s16 no);
char *fn_1_20A4(s16 no);
void fn_1_20D8(void);
void fn_1_21DC(void);
void fn_1_220C(void);
void fn_1_22C0(void);
s16 fn_1_22E0(void);
void fn_1_2704(void);
s16 fn_1_28E8(void);
void fn_1_2CF0(HUWINID winId, s16 mgNo);
void fn_1_337C(void);
void fn_1_3878(HUWINID winId, s16 mgNo, s16 playerNo, s16 newLineF);
s16 fn_1_4130(void);
s16 fn_1_50E4(s16 mgNo, s32 score1, s32 score2);
void fn_1_5130(void);
s16 fn_1_567C(void);
void fn_1_57F4(HUWINID winId, u32 mess, s16 c);
void fn_1_58D0(s16 pan);

/* stage.c */
extern OMOBJ *lbl_1_bss_78[4];
extern OMOBJ *lbl_1_bss_88;
extern OMOBJ *lbl_1_bss_8C;
void fn_1_5900(void);
void fn_1_5AFC(void);
void fn_1_5BCC(OMOBJ *obj);
void fn_1_5C50(void);
void fn_1_5DF8(void);
s16 fn_1_6188(void);
void fn_1_6224(OMOBJ *obj);
void fn_1_65A0(s16 playerNo);
void fn_1_68C0(OMOBJ *obj);

/* guide.c */
extern OMOBJ *lbl_1_bss_90;
extern HU3D_MOTIONID lbl_1_bss_94;
extern HU3D_MOTIONID lbl_1_bss_96;
extern HU3D_MODELID lbl_1_bss_98;
extern OMOBJ *lbl_1_bss_9C;
extern OMOBJ *lbl_1_bss_A0;
extern s32 lbl_1_data_3C0[8];
extern s32 lbl_1_data_3E0[8][2];
extern HuVecF lbl_1_data_420[8];
void fn_1_6960(void);
void fn_1_6DC4(u16 dispF);
void fn_1_6E38(void);
void fn_1_6E50(void);
void fn_1_6E68(void);
void fn_1_6E80(OMOBJ *obj);
void fn_1_75C4(void);
void fn_1_78DC(void);
s16 fn_1_7A6C(void);
void fn_1_7A94(OMOBJ *obj);
void fn_1_7BF8(void);
void fn_1_8708(void);
void fn_1_8778(u16 onF);
void fn_1_87EC(void);
void fn_1_8818(OMOBJ *obj);

/* player.c */
extern OMOBJ *lbl_1_bss_A8[4];
extern s32 lbl_1_data_4A8[8];
extern HuVecF lbl_1_data_4C8[4];
extern MGD_MOTION lbl_1_data_4F8[9];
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
extern OMOBJ *lbl_1_bss_B8;
extern s16 lbl_1_bss_BC;
extern s16 lbl_1_bss_BE;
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
extern OMOBJMAN *lbl_1_bss_C0;
extern s32 lbl_1_data_C70;
extern s32 lbl_1_data_C74;
extern s32 lbl_1_data_C78[5];
extern s32 lbl_1_data_C8C;
extern s32 lbl_1_data_C90;
extern s32 lbl_1_data_C94;
extern s32 lbl_1_data_C98[14];
extern MGD_MG lbl_1_data_CD0[10];
void ObjectSetup(void);
void fn_1_ED78(void);
void fn_1_F0D8(void);
void fn_1_F184(void);
s32 fn_1_FB2C(HuVecF *src, HuVecF *dst);
void fn_1_FC84(float rotX, float rotY, float rotZ, HuVecF src, HuVecF *dst);
double fn_1_FD44(HuVecF a, HuVecF b);

#endif
