#ifndef _REL_ENDINGDLL_ENDING_H
#define _REL_ENDINGDLL_ENDING_H

#include "game/hu3d.h"
#include "game/window.h"
#include "game/sprite.h"
#include "game/object.h"
#include "game/process.h"

#define ENDING_PLAYER_NUM 10
#define ENDING_PLAYER_MOT_NUM 6
#define ENDING_GUIDE_MOT_NUM 6

/* one timed movement; the users differ in which fields they need */
typedef struct EndingMove_s {
    s16 activeF; //0x00
    float time; //0x04
    float maxTime; //0x08
    HuVecF pos; //0x0C
    HuVecF ctrl; //0x18
    HuVecF end; //0x24
    float startVal; //0x30
    float endVal; //0x34
    float unk38; //0x38
    float unk3C; //0x3C
} ENDING_MOVE; //size 0x40

/* .bss of ending.c (definition order is the reverse of memory order) */
extern s32 lbl_1_bss_1DDC; /* stream number */
extern s32 lbl_1_bss_1D5C[32]; /* sound effect numbers */
extern ENDING_MOVE lbl_1_bss_1ADC[ENDING_PLAYER_NUM]; /* characters */
extern ENDING_MOVE lbl_1_bss_1A5C[2]; /* the two guides */
extern HU3D_LIGHTID lbl_1_bss_1A56[2];
extern HU3D_LLIGHTID lbl_1_bss_1A52[2];
extern HUWINID lbl_1_bss_1A48[5];
extern ANIMDATA *lbl_1_bss_1A20[10];
extern HUSPR_GROUPID lbl_1_bss_1A1C[2];
extern HUSPRID lbl_1_bss_1A08[10];
extern s16 lbl_1_bss_19F4[ENDING_PLAYER_NUM]; /* start delays */
extern ENDING_MOVE lbl_1_bss_1834[7];
extern ENDING_MOVE lbl_1_bss_34[96];
extern s16 lbl_1_bss_30;
extern s16 lbl_1_bss_2E;
extern s16 lbl_1_bss_2C;
extern float lbl_1_bss_28;
extern s16 lbl_1_bss_26; /* set when the ending is skipped: no new sounds */
extern s16 lbl_1_bss_24;
extern OMOBJ *lbl_1_bss_20;
extern OMOBJ *lbl_1_bss_1C;
extern OMOBJ *lbl_1_bss_18;
extern OMOBJ *lbl_1_bss_14;
extern OMOBJ *lbl_1_bss_10;
extern OMOBJ *lbl_1_bss_C;
extern OMOBJ *lbl_1_bss_8;
extern OMOBJ *lbl_1_bss_4;
extern OMOBJMAN *lbl_1_bss_0;

/* .data */
extern s32 lbl_1_data_0; /* message last seen by the window callback */
extern s16 lbl_1_data_38; /* open window, -1 for none */

/* part 1 */
s32 fn_1_0(s32 seId);
s32 fn_1_44(s32 seId, s16 vol, s16 pan);
void fn_1_98(HUWINID winId, u32 mess, s16 no);
void fn_1_25C(OMOBJ *obj);
void fn_1_558(OMOBJ *obj);
void fn_1_664(void);
void fn_1_71C(void);
void fn_1_76C(void);
void fn_1_790(void);
void fn_1_7B4(void);
void fn_1_904(void);
void fn_1_924(void);
void fn_1_AC8(void);
void fn_1_B2C(void);
void fn_1_BE0(void);
void fn_1_C44(s16 winNo, u32 mess);
void fn_1_DAC(s16 winNo, u32 mess, s16 sleep);
void fn_1_F34(void);
void fn_1_1104(void);
void fn_1_1160(OMOBJ *obj);
void fn_1_12A8(s16 type);
void fn_1_14F4(void);
void fn_1_16D4(void);
void fn_1_1798(void);
void fn_1_189C(OMOBJ *obj);
void fn_1_193C(OMOBJ *obj);
void fn_1_1B20(void);
void fn_1_1C0C(s16 no, HU3D_MODELID mdlId, float maxTime);
void fn_1_1E3C(HU3D_MODELID mdlId, float maxTime);
void fn_1_1E90(s16 no, s16 motNo, float shift, u32 attr);
void fn_1_1F20(s16 motNo, float shift, u32 attr);
void fn_1_1FC4(void);
void fn_1_2034(s16 motNo, float shift, u32 attr, s16 time);
void fn_1_2208(s16 motNo, float shift, u32 attr, s16 unused, s16 time);
void fn_1_23D8(OMOBJ *obj);
void fn_1_26D4(OMOBJ *obj);
void fn_1_2790(HuVecF *vec, float x, float y, float z);
float fn_1_27A0(float a, float b, float c, float t);
void fn_1_27FC(HuVecF *out, float t, HuVecF *a, HuVecF *b, HuVecF *c);
float fn_1_2A04(float start, float end, float time, float maxTime);
void fn_1_2AEC(OMOBJ *obj);
void fn_1_31FC(void);
void fn_1_35F4(s16 no, s16 motNo, float shift, u32 attr);
void fn_1_36E0(OMOBJ *obj);
void fn_1_39AC(s16 no, float endVal, float maxTime);
void fn_1_3A7C(s16 no, float endVal, float maxTime);
void fn_1_3B4C(OMOBJ *obj);
void fn_1_3CD4(OMOBJ *obj);
void fn_1_3D5C(OMOBJ *obj);
void fn_1_3F20(OMOBJ *obj);
void fn_1_3FC0(void);
void fn_1_4058(void);
void fn_1_40F0(OMOBJ *obj);
void fn_1_45C0(OMOBJ *obj);
void fn_1_4A0C(OMOBJ *obj);
void fn_1_4AB4(void);
void fn_1_4B20(OMOBJ *obj);
void fn_1_4BC8(OMOBJ *obj);
void fn_1_4DAC(void);
void fn_1_4E5C(void);
void ObjectSetup(void);
void fn_1_5C70(void);
void fn_1_6AB4(s16 guideF1, s16 guideF2, s16 winNo, s32 mess, HU3D_MODELID mdlId, s16 time, s16 motNo, s16 sleep);
void fn_1_6EC4(void);
void fn_1_702C(void);

#endif
