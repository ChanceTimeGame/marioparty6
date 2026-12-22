#ifndef _REL_MGMDECATHLONDLL_H
#define _REL_MGMDECATHLONDLL_H

#include "game/hu3d.h"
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

/* lbl_1_data_CD0: the ten events */
typedef struct DecaMg_s {
    s16 mgNo; //0x00
    MG_DATA *mgData; //0x04
} DECA_MG; //size 0x8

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

/* player.c */
extern OMOBJ *lbl_1_bss_A8[4];
s16 fn_1_9744(s16 no); /* its character */
s16 fn_1_9784(s16 no); /* its COM flag */
s16 fn_1_97BC(s16 no); /* its pad */

/* score.c */
void fn_1_D484(s16 *rank);
void fn_1_E058(s16 *playerNo, s16 *rank);

/* main.c */
extern OMOBJMAN *lbl_1_bss_C0;
extern s32 lbl_1_data_C70;
extern s32 lbl_1_data_C74;
extern s32 lbl_1_data_C8C;
extern s32 lbl_1_data_C90;
extern s32 lbl_1_data_C94;
extern DECA_MG lbl_1_data_CD0[DECA_MG_MAX];

#endif
