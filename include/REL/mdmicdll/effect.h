#ifndef _REL_MDMICDLL_EFFECT_H
#define _REL_MDMICDLL_EFFECT_H

#include "game/hu3d.h"
#include "game/window.h"
#include "game/sprite.h"
#include "game/object.h"
#include "game/process.h"
#include "game/animdata.h"

/* Mic Mode's effects (effect.c); the same file as mdminidll's. */

/* lbl_1_bss_AD0: wave (screen ripple) work */
typedef struct MdMicWave_s {
    float indMtx[2][3]; //0x00
    GXColor color; //0x18
    float scroll; //0x1C
    float scrollSpeed; //0x20
    float time; //0x24
} MDMIC_WAVE; //size 0x28

/* lbl_1_bss_A76: particle model ids of one effect group */
typedef struct MdMicWork88E_s {
    s16 unk0[5]; //0x00
} MDMIC_WORK88E; //size 0xA

extern ANIMDATA *lbl_1_bss_B20[9];
extern MDMIC_WAVE lbl_1_bss_AD0[2];
extern s16 lbl_1_bss_ACC;
extern s16 lbl_1_bss_AC4[4];
extern s16 lbl_1_bss_AC2;
extern s16 lbl_1_bss_ABA[4];
extern s16 lbl_1_bss_AB6[2];
extern s16 lbl_1_bss_AB2[2];
extern MDMIC_WORK88E lbl_1_bss_A76[6];
extern s16 lbl_1_bss_A74;
extern void *lbl_1_bss_A70;
extern ANIMDATA *lbl_1_bss_A6C;
extern ANIMDATA *lbl_1_bss_A68;
extern OMOBJ *lbl_1_bss_A64;
extern OMOBJMAN *lbl_1_bss_A60;
extern s32 lbl_1_data_FA0[9];

float fn_1_35A10(float start, float end, float time, float maxTime);
float fn_1_35AF8(float start, float end, float time, float maxTime);
float fn_1_35B3C(float cur, float target, float speed);
void fn_1_35B6C(s16 layerNo);
void fn_1_35BD8(HU3D_DRAW_OBJ *drawObj, HSF_MATERIAL *material);
void fn_1_36058(OMOBJ *obj);
void fn_1_36158(s16 no, HuVecF *pos);
void fn_1_3624C(OMOBJ *obj);
void fn_1_36430(OMOBJ *obj);
void fn_1_364E0(void);
void fn_1_36530(void);
void fn_1_3660C(HuVecF *pos);
void fn_1_366CC(s16 layerNo);
void fn_1_37088(void);
void fn_1_370B4(void);
void fn_1_370D8(s16 no, HuVecF *pos, GXColor color, float maxTime, float scale);
void fn_1_371D8(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx);
void fn_1_37498(void);
void fn_1_375AC(void);
void fn_1_375D8(s16 no, float maxTime, HuVecF *pos, GXColor color);
void fn_1_376C0(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx);
void fn_1_37C08(void);
void fn_1_37DC8(void);
void fn_1_37E20(void);
void fn_1_37EC0(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx);
void fn_1_3864C(void);
void fn_1_3874C(void);
void fn_1_38778(s16 no, float maxTime, HuVecF *pos);
void fn_1_38844(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx);
void fn_1_3912C(void);
void fn_1_392C0(void);
void fn_1_39318(s16 no, s16 dispF);
void fn_1_39394(s16 no, HuVecF *pos, GXColor *color);
void fn_1_39498(s16 no);
void fn_1_39520(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx);
void fn_1_39998(void);
void fn_1_39B04(void);
void fn_1_39B5C(s16 no, s16 dispF);
void fn_1_39BD8(s16 no, HuVecF *pos, GXColor *color);
void fn_1_39D10(s16 no);
void fn_1_39D64(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx);
void fn_1_3A364(void);
void fn_1_3A4D0(void);
void fn_1_3A528(s16 no, HuVecF *pos, s16 mode);
void fn_1_3A8EC(s16 grpNo, s16 dispF);
void fn_1_3A9A0(s16 grpNo, HuVecF *pos, GXColor *color);
void fn_1_3AB08(s16 grpNo);
void fn_1_3AB88(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx);
void fn_1_3B134(void);
void fn_1_3B360(void);
void fn_1_3B3E4(OMOBJMAN *objman);
void fn_1_3BE34(void);
void fn_1_3C060(HuVecF *pos);
void fn_1_3C258(s16 no, HuVecF *pos, s16 dif);
void fn_1_3C554(s16 playerNo, HuVecF *pos, s16 dif, s16 mode);
void fn_1_3C9F8(void);
void fn_1_3CAB8(s16 playerNo, HuVecF *pos, s16 mode, s16 dif);

#endif
