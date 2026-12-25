#ifndef _REL_MDSINGDLL_EFFECT_H
#define _REL_MDSINGDLL_EFFECT_H

#include "game/hu3d.h"
#include "game/window.h"
#include "game/sprite.h"
#include "game/object.h"
#include "game/process.h"
#include "game/animdata.h"

/* Solo Mode's effects (effect.c); the same file as mdminidll's with a few functions added. */

/* lbl_1_bss_1428: wave (screen ripple) work */
typedef struct MdSingWave_s {
    float indMtx[2][3]; //0x00
    GXColor color; //0x18
    float scroll; //0x1C
    float scrollSpeed; //0x20
    float time; //0x24
} MDSING_WAVE; //size 0x28

/* lbl_1_bss_13CE: particle model ids of one effect group */
typedef struct MdSingWork88E_s {
    s16 unk0[5]; //0x00
} MDSING_WORK88E; //size 0xA

extern ANIMDATA *lbl_1_bss_1478[9];
extern MDSING_WAVE lbl_1_bss_1428[2];
extern s16 lbl_1_bss_1426;
extern s16 lbl_1_bss_141E[4];
extern s16 lbl_1_bss_141C;
extern s16 lbl_1_bss_1414[4];
extern s16 lbl_1_bss_1412;
extern s16 lbl_1_bss_140E[2];
extern s16 lbl_1_bss_140A[2];
extern MDSING_WORK88E lbl_1_bss_13CE[6];
extern s16 lbl_1_bss_13CC;
extern void *lbl_1_bss_13C8;
extern ANIMDATA *lbl_1_bss_13C4;
extern ANIMDATA *lbl_1_bss_13C0;
extern OMOBJ *lbl_1_bss_13BC;
extern OMOBJMAN *lbl_1_bss_13B8;
extern s32 lbl_1_data_CD8[9];

float fn_1_2CF38(float start, float end, float time, float maxTime);
float fn_1_2D020(float start, float end, float time, float maxTime);
float fn_1_2D0FC(float start, float end, float time, float maxTime);
float fn_1_2D140(float cur, float target, float speed);
void fn_1_2D170(s16 layerNo);
void fn_1_2D1DC(HU3D_DRAW_OBJ *drawObj, HSF_MATERIAL *material);
void fn_1_2D65C(OMOBJ *obj);
void fn_1_2D75C(s16 no, HuVecF *pos);
void fn_1_2D850(OMOBJ *obj);
void fn_1_2DA34(OMOBJ *obj);
void fn_1_2DAE4(void);
void fn_1_2DB34(void);
void fn_1_2DC10(HuVecF *pos);
void fn_1_2DCD0(s16 layerNo);
void fn_1_2E68C(void);
void fn_1_2E6B8(void);
void fn_1_2E6DC(s16 no, HuVecF *pos, GXColor color, float maxTime, float scale);
void fn_1_2E7DC(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx);
void fn_1_2EA9C(void);
void fn_1_2EBB0(void);
void fn_1_2EBDC(s16 no, float maxTime, HuVecF *pos, GXColor color);
void fn_1_2ECC4(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx);
void fn_1_2F20C(void);
void fn_1_2F3CC(void);
void fn_1_2F424(void);
void fn_1_2F4C4(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx);
void fn_1_2FC50(void);
void fn_1_2FD50(void);
void fn_1_2FD7C(s16 no, float maxTime, HuVecF *pos);
void fn_1_2FE48(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx);
void fn_1_30730(void);
void fn_1_308C4(void);
void fn_1_3091C(HuVecF *pos, GXColor *color, float maxTime, float scale);
void fn_1_30A40(float maxTime, float speed, HuVecF *pos, GXColor *color);
void fn_1_30BE0(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx);
void fn_1_31088(void);
void fn_1_3116C(void);
void fn_1_31198(s16 no, s16 dispF);
void fn_1_31214(s16 no, HuVecF *pos, GXColor *color);
void fn_1_31318(s16 no);
void fn_1_313A0(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx);
void fn_1_31818(void);
void fn_1_31984(void);
void fn_1_319DC(s16 no, s16 dispF);
void fn_1_31A58(s16 no, HuVecF *pos, GXColor *color);
void fn_1_31B90(s16 no);
void fn_1_31BE4(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx);
void fn_1_321E4(void);
void fn_1_32350(void);
void fn_1_323A8(s16 no, HuVecF *pos, s16 mode);
void fn_1_3276C(s16 grpNo, s16 dispF);
void fn_1_32820(s16 grpNo, HuVecF *pos, GXColor *color);
void fn_1_32988(s16 grpNo);
void fn_1_32A08(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx);
void fn_1_32FB4(void);
void fn_1_331E0(void);
void fn_1_33264(OMOBJMAN *objman);
void fn_1_33D84(void);
void fn_1_33FC0(HuVecF *pos);
void fn_1_341B8(s16 no, HuVecF *pos, s16 dif);
void fn_1_344B4(s16 playerNo, HuVecF *pos, s16 dif, s16 mode);
void fn_1_34958(void);
void fn_1_34A18(HuVecF *pos);
void fn_1_34FA4(s16 playerNo, HuVecF *pos, s16 mode, s16 dif);

#endif
