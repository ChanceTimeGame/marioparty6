#ifndef _REL_MGMBINGODLL_H
#define _REL_MGMBINGODLL_H

#include "dolphin.h"
#include "game/hu3d.h"
#include "game/window.h"
#include "game/sprite.h"
#include "game/object.h"
#include "game/process.h"
#include "game/animdata.h"
#include "game/mgdata.h"

/* Minigame Mode's bingo: retail files movie.c, camera.c, window.c, card.c,
   player.c, guide.c, main.c and util.c */

/* The four cards of 25 squares in MgModeWork, after the minigame list.
   A square is its symbol's number, plus BINGO_OPEN once it is open. */
#define BINGO_LINE_MAX 5
#define BINGO_SQUARE_MAX (BINGO_LINE_MAX * BINGO_LINE_MAX)
#define BINGO_SQUARE_CENTER 12
#define BINGO_SYMBOL_MAX 30
#define BINGO_REACH_MAX 12 /* 5 columns, 5 rows, 2 diagonals */
#define BINGO_OPEN 0x80
#define BINGO_SYMBOL 0x7F
#define BINGO_CARD(playerNo, no) MgModeWork[101 + (playerNo) * BINGO_SQUARE_MAX + no]
#define BINGO_CARD_XY(playerNo, x, y) MgModeWork[101 + (playerNo) * BINGO_SQUARE_MAX + (y) * BINGO_LINE_MAX + (x)]

#define BINGO_MOTATTR_PAUSE_ALL \
    (HU3D_MOTATTR_PAUSE | HU3D_MOTATTR_SHIFT_PAUSE | HU3D_MOTATTR_SHAPE_PAUSE | HU3D_MOTATTR_OVL_PAUSE)

typedef struct BingoCameraView_s {
    HuVecF pos; //0x00
    HuVecF target; //0x0C
} BINGO_CAMERA_VIEW; //size 0x18

/* lbl_1_bss_C8: the message window and the help line */
typedef struct BingoWin_s {
    HUWINID winId; //0x00
    float w; //0x04
    float h; //0x08
    float x; //0x0C
    float y; //0x10
} BINGO_WIN; //size 0x14

/* OMOBJ.data of the four player objects */
typedef struct MgmBingoPlayer_s {
    s16 no; //0x00
    s16 charNo; //0x02
    s16 padNo; //0x04
    s16 grpNo; //0x06
    s32 type; //0x08
    s16 comDif; //0x0C
    s16 mode; //0x0E
    s16 motNo; //0x10 index into the motion table, -1 none
    HuVecF pos; //0x14
    HuVecF rot; //0x20
    s32 unk2C; //0x2C
    HuVecF vel; //0x30
    HuVecF targetPos; //0x3C
} MGMBINGO_PLAYER; //size 0x48

/* player motion table */
typedef struct MgmBingoMotion_s {
    s16 motNo; //0x00
    float shiftTime; //0x04
    u32 attr; //0x08
    BOOL voiceF; //0x0C
    s32 loopF; //0x10
} MGMBINGO_MOTION; //size 0x14

/* a computer player's button plan */
typedef struct MgmBingoComKey_s {
    s16 time; //0x00
    u16 btn; //0x02
} MGMBINGO_COMKEY; //size 0x4

/* movie.c: the monitor showing a minigame's picture or movie */
extern s16 lbl_1_bss_0;
extern u8 lbl_1_bss_2[128];
extern ANIMDATA *lbl_1_bss_84;
extern s16 lbl_1_bss_88;
extern ANIMDATA **lbl_1_bss_8C;
extern MG_DATA *lbl_1_bss_90;
extern void *lbl_1_bss_94;
extern ANIMDATA *lbl_1_bss_98;
extern ANIMDATA *lbl_1_bss_9C;
extern s16 lbl_1_bss_A0;
extern HUSPR_GROUPID lbl_1_bss_A2;
extern HU3D_MODELID lbl_1_bss_A4;
HU3D_MODELID fn_1_0(s16 mgNo, s16 time, HuVecF *pos);
void fn_1_2A4(s16 num, u8 *mgList);
void fn_1_43C(void);
void fn_1_4F8(void);
void fn_1_5E0(s16 mgNo, s16 time);
void fn_1_6F4(void);
void fn_1_7F0(void);
void fn_1_824(void);
void fn_1_854(s16 layerNo);
void fn_1_898(HU3D_MODEL *model, Mtx *mtx);

/* camera.c */
extern OMOBJ *lbl_1_bss_A8;
extern BINGO_CAMERA_VIEW lbl_1_bss_AC;
extern BINGO_CAMERA_VIEW lbl_1_data_0[6];
void fn_1_E9C(void);
void fn_1_1088(void);
void fn_1_108C(s16 viewNo, s16 time);
void fn_1_10CC(OMOBJ *obj);
void fn_1_1214(HU3D_CAMERA *cameraP, HuVecF *posStart, HuVecF *targetStart, HuVecF *posEnd, HuVecF *targetEnd, float maxTime, float time);

/* window.c */
extern BINGO_WIN lbl_1_bss_C8[2];
void fn_1_14B8(HUWINID winId, s16 insertNo);
void fn_1_1510(HUWINID winId);
char *fn_1_15A8(s16 num);
void fn_1_1720(void);
void fn_1_1970(void);
void fn_1_19B0(void);
void fn_1_1A64(s16 playerNo);
void fn_1_1AE8(void);
void fn_1_1B08(void);
void fn_1_1C14(void);
void fn_1_1D1C(void);
void fn_1_1D70(void);
s16 fn_1_1DA4(void);
void fn_1_1ED8(void);
void fn_1_2114(void);
s16 fn_1_26EC(void);
void fn_1_2B10(void);
void fn_1_2C20(void);
void fn_1_2DB4(void);
void fn_1_3074(void);
void fn_1_30C8(void);
void fn_1_311C(s16 playerNo);
void fn_1_32CC(s16 playerNo);
void fn_1_347C(void);
void fn_1_34B0(void);
s16 fn_1_38E4(void);
void fn_1_3A60(HUWINID winId, u32 mess, s16 c);
void fn_1_3B3C(s16 pan);

/* card.c: the bingo cards */
extern s16 lbl_1_bss_F0;
extern s16 lbl_1_bss_F2;
extern s16 lbl_1_bss_F4[13];
extern HuVecF lbl_1_bss_110[13];
extern HuVecF lbl_1_bss_1AC[13];
extern OMOBJ *lbl_1_bss_248;
extern HU3D_MODELID lbl_1_bss_24C[20];
extern HUSPRID lbl_1_bss_274[10];
extern HUSPR_GROUPID lbl_1_bss_288;
extern ANIMDATA *lbl_1_bss_28C[10];
extern s16 lbl_1_bss_2B4;
extern s16 lbl_1_bss_2B6[4][BINGO_SQUARE_MAX];
extern HU3D_ANIMID lbl_1_bss_37E[4];
extern ANIMDATA *lbl_1_bss_388[4];
extern OMOBJ *lbl_1_bss_398;
extern HU3D_MODELID lbl_1_bss_39C;
extern s16 lbl_1_bss_39E[4][BINGO_SYMBOL_MAX];
extern s16 lbl_1_bss_48E[4][BINGO_SYMBOL_MAX];
extern s16 lbl_1_bss_57E[4][BINGO_SYMBOL_MAX];
extern HSF_OBJECT *lbl_1_bss_670[4][BINGO_SYMBOL_MAX];
extern HSF_OBJECT *lbl_1_bss_850[4][BINGO_SYMBOL_MAX];
extern OMOBJ *lbl_1_bss_A30;
extern s16 lbl_1_bss_A34[4];
extern HuVecF lbl_1_bss_A3C[4];
extern char *lbl_1_data_5A0;
extern HuVecF lbl_1_data_5A4[BINGO_LINE_MAX][BINGO_LINE_MAX];
extern s16 lbl_1_data_83C[4];
void fn_1_3B6C(void);
void fn_1_4300(s16 keepF);
void fn_1_4DF8(s16 playerNo, s16 x, s16 y);
void fn_1_4FB4(s16 mode);
void fn_1_50B4(void);
void fn_1_50CC(void);
void fn_1_50E4(s16 playerNo, s16 no);
u8 fn_1_5358(s16 playerNo, s16 no);
void fn_1_5384(s16 playerNo, s16 no, HuVecF *pos);
void fn_1_54FC(s16 playerNo);
void fn_1_5F58(OMOBJ *obj);
void fn_1_6FE4(void);
void fn_1_70AC(s16 playerNo);
void fn_1_77F0(s16 playerNo, HU3D_MODELID modelId, char *bmpName);
void fn_1_799C(s16 onF);
void fn_1_79AC(OMOBJ *obj);
s16 fn_1_7AD0(s16 playerNo);
s16 fn_1_7E6C(s16 playerNo);
s16 fn_1_8250(s16 playerNo);
s16 fn_1_853C(s16 playerNo);
s16 fn_1_8838(s16 playerNo, s16 lineNo);
void fn_1_8BDC(s16 playerNo, s16 num, s16 *point);
s16 fn_1_8FA8(s16 *point);
s16 fn_1_901C(s16 *point);
void fn_1_90F4(void);
void fn_1_9554(void);
void fn_1_A2A4(void);
void fn_1_A3A0(void);
void fn_1_A704(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx);
void fn_1_AAC8(HuVecF pos);
void fn_1_AEE8(HuVecF pos);
void fn_1_B2F8(void);
void fn_1_B498(void);
void fn_1_B524(OMOBJ *obj);
void fn_1_BDB4(void);

/* player.c */
extern OMOBJ *lbl_1_bss_ACC[4];
void fn_1_BF3C(OMOBJ *obj, s16 no);
void fn_1_C168(void);
void fn_1_C578(void);
void fn_1_C848(void);
u16 fn_1_C8B8(s16 playerNo, s16 curNo);
s16 fn_1_CEF0(s16 playerNo);
s16 fn_1_CF30(s16 playerNo);
s16 fn_1_CF74(s16 playerNo);
void fn_1_CFA8(void);
void fn_1_D000(void);
void fn_1_D058(s16 playerNo, s16 winF);
void fn_1_D0A8(s16 playerNo, s16 winF);
void fn_1_D0F8(s16 playerNo, s16 winNum, s16 no);
void fn_1_D3D4(s16 playerNo);
s16 fn_1_D4A8(s16 playerNo);
void fn_1_D538(void);
void fn_1_D634(OMOBJ *obj);
void fn_1_EE18(s16 grpId, s16 no, float *x, float *y);
void fn_1_EE74(void);
s16 fn_1_F018(void);
void fn_1_F704(void);
void fn_1_FCF4(void);
void fn_1_FD14(void);

/* guide.c */
void fn_1_10548(void);
void fn_1_10970(u16 dispF);
void fn_1_109E4(void);
void fn_1_109FC(s16 onF);
void fn_1_10A64(s16 posNo, s16 maxTime);
void fn_1_10B04(OMOBJ *obj);
void fn_1_11138(HuVecF *out, HuVecF *p0, HuVecF *p1, HuVecF *p2, HuVecF *p3, float maxTime, float time);

/* main.c */
extern OMOBJMAN *lbl_1_bss_B00;
extern s16 lbl_1_bss_AFC;
extern HU3D_MODELID lbl_1_bss_AFA;
extern s16 lbl_1_bss_AF8;
extern s32 lbl_1_data_AC8;
extern s32 lbl_1_data_ACC;
extern s32 lbl_1_data_AD0;
extern s32 lbl_1_data_AD4;
extern s32 lbl_1_data_AD8;
void ObjectSetup(void);
void fn_1_11410(void);
void fn_1_11A60(void);
void fn_1_11B5C(void);
void fn_1_11CE8(void);
void fn_1_11D2C(void);
void fn_1_12038(void);
void fn_1_120E4(void);
void fn_1_1217C(void);

/* util.c */
s32 fn_1_12A88(HuVecF *src, HuVecF *dst);
void fn_1_12BE0(float rotX, float rotY, float rotZ, HuVecF src, HuVecF *dst);

#endif
