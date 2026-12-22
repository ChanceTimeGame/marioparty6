#ifndef _REL_MGMRENSHODLL_H
#define _REL_MGMRENSHODLL_H

#include "game/hu3d.h"
#include "game/window.h"
#include "game/sprite.h"
#include "game/object.h"
#include "game/process.h"
#include "game/animdata.h"
#include "game/mgdata.h"

/* Minigame Mode's Decathlon-style endurance run ("rensho", win streak): retail files
   screen.c, camera.c, window.c, stage.c, host.c and mgmrensho.c */

#define RENSHO_STAGE_MODEL_MAX 23

/* lbl_1_bss_B8: the message window */
typedef struct RenshoWin_s {
    HUWINID winId; //0x00
    float w; //0x04
    float h; //0x08
} RENSHO_WIN; //size 0xC

/* lbl_1_bss_104: the stage's fog */
typedef struct RenshoFog_s {
    BOOL onF; //0x00
    float start; //0x04
    float end; //0x08
    u8 r; //0x0C
    u8 g; //0x0D
    u8 b; //0x0E
} RENSHO_FOG; //size 0x10

/* screen.c: the monitor showing a minigame's picture or movie */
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
extern HU3D_MODELID lbl_1_bss_A8[4];
extern HU3D_MOTIONID lbl_1_bss_B0[4];
void fn_1_E9C(void);
void fn_1_1028(void);
void fn_1_102C(HuVecF *dir);
void fn_1_106C(s16 no);

/* window.c */
extern RENSHO_WIN lbl_1_bss_B8;
void fn_1_1250(HUWINID winId, s16 insertNo);
void fn_1_12A8(HUWINID winId);
char *fn_1_1340(s16 num);
void fn_1_14B8(void);
void fn_1_15CC(void);
void fn_1_15FC(void);
void fn_1_16B0(void);
void fn_1_16D0(void);
void fn_1_17DC(void);
void fn_1_1938(void);
s16 fn_1_1A78(void);
void fn_1_1E9C(void);
void fn_1_2038(void);
void fn_1_221C(void);
s16 fn_1_2A00(void);
void fn_1_2B7C(HUWINID winId, u32 mess, s16 c);
void fn_1_2C58(s16 pan);

/* stage.c */
extern s16 lbl_1_bss_C8;
extern s16 lbl_1_bss_CA;
extern s16 lbl_1_bss_CC;
extern s16 lbl_1_bss_CE[RENSHO_STAGE_MODEL_MAX];
extern OMOBJ *lbl_1_bss_FC;
extern float lbl_1_bss_100;
extern RENSHO_FOG lbl_1_bss_104;
void fn_1_2C88(s16 no, float posZ, BOOL shadowF);
void fn_1_2F9C(void);
void fn_1_3C14(void);
void fn_1_4984(s16 no, float ofsZ);
float fn_1_4A2C(void);
float fn_1_4ADC(void);
float fn_1_4C3C(void);
void fn_1_4C4C(void);
void fn_1_4C70(void);
void fn_1_4C84(void);
void fn_1_4CA8(void);
void fn_1_4CBC(void);
void fn_1_4CF0(void);
void fn_1_4D24(void);
void fn_1_4D58(void);
void fn_1_4D8C(void);
void fn_1_4DB0(void);
BOOL fn_1_4E00(void);
void fn_1_4E24(void);
BOOL fn_1_4E58(void);
void fn_1_4EB0(void);
void fn_1_4F0C(float ofsZ);
void fn_1_4F1C(OMOBJ *obj);

/* host.c */
extern OMOBJ *lbl_1_bss_124;
extern s16 lbl_1_bss_128;
extern HuVecF lbl_1_bss_12C;
extern s32 lbl_1_bss_138;
extern HuVecF lbl_1_data_298[5];
void fn_1_78FC(void);
/* part 2 */
void fn_1_7D7C(void);
void fn_1_7E84(OMOBJ *obj);

/* mgmrensho.c (part 2) */
extern OMOBJMAN *lbl_1_bss_158;
s16 fn_1_A00C(void); /* the playing player */
s16 fn_1_A01C(s16 playerNo); /* its character */
s16 fn_1_A05C(s16 playerNo); /* its COM flag */
s16 fn_1_A094(s16 playerNo); /* its pad */

#endif
