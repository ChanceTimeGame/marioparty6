#ifndef _REL_MDMINIDLL_H
#define _REL_MDMINIDLL_H

#include "game/hu3d.h"
#include "game/window.h"
#include "game/sprite.h"
#include "game/object.h"
#include "game/process.h"
#include "game/animdata.h"

/* @@EFFECT@@ effect.c section (mb01) */

/* lbl_1_bss_8E8: wave (screen ripple) work */
typedef struct MdMiniWave_s {
    float indMtx[2][3]; //0x00
    GXColor color; //0x18
    float scroll; //0x1C
    float scrollSpeed; //0x20
    float time; //0x24
} MDMINI_WAVE; //size 0x28

/* lbl_1_bss_88E: particle model ids of one effect group */
typedef struct MdMiniWork88E_s {
    s16 unk0[5]; //0x00
} MDMINI_WORK88E; //size 0xA

extern ANIMDATA *lbl_1_bss_938[9];
extern MDMINI_WAVE lbl_1_bss_8E8[2];
extern s16 lbl_1_bss_8E4;
extern s16 lbl_1_bss_8DC[4];
extern s16 lbl_1_bss_8DA;
extern s16 lbl_1_bss_8D2[4];
extern s16 lbl_1_bss_8CE[2];
extern s16 lbl_1_bss_8CA[2];
extern MDMINI_WORK88E lbl_1_bss_88E[6];
extern s16 lbl_1_bss_88C;
extern void *lbl_1_bss_888;
extern ANIMDATA *lbl_1_bss_884;
extern ANIMDATA *lbl_1_bss_880;
extern OMOBJ *lbl_1_bss_87C;
extern OMOBJMAN *lbl_1_bss_878;
extern s32 lbl_1_data_998[9];

float fn_1_1F3AC(float start, float end, float time, float maxTime);
float fn_1_1F494(float start, float end, float time, float maxTime);
float fn_1_1F4D8(float cur, float target, float speed);
void fn_1_1F508(s16 layerNo);
void fn_1_1F574(HU3D_DRAW_OBJ *drawObj, HSF_MATERIAL *material);
void fn_1_1F9F4(OMOBJ *obj);
void fn_1_1FAF4(s16 no, HuVecF *pos);
void fn_1_1FBE8(OMOBJ *obj);
void fn_1_1FDCC(OMOBJ *obj);
void fn_1_1FE7C(void);
void fn_1_1FECC(void);
void fn_1_1FFA8(HuVecF *pos);
void fn_1_20068(s16 layerNo);
void fn_1_20A24(void);
void fn_1_20A50(void);
void fn_1_20A74(s16 no, HuVecF *pos, GXColor color, float maxTime, float scale);
void fn_1_20B74(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx);
void fn_1_20E34(void);
void fn_1_20F48(void);
void fn_1_20F74(s16 no, float maxTime, HuVecF *pos, GXColor color);
void fn_1_2105C(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx);
void fn_1_215A4(void);
void fn_1_21764(void);
void fn_1_217BC(void);
void fn_1_2185C(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx);
void fn_1_21FE8(void);
void fn_1_220E8(void);
void fn_1_22114(s16 no, float maxTime, HuVecF *pos);
void fn_1_221E0(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx);
void fn_1_22AC8(void);
void fn_1_22C5C(void);
void fn_1_22CB4(s16 no, s16 dispF);
void fn_1_22D30(s16 no, HuVecF *pos, GXColor *color);
void fn_1_22E34(s16 no);
void fn_1_22EBC(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx);
void fn_1_23334(void);
void fn_1_234A0(void);
void fn_1_234F8(s16 no, s16 dispF);
void fn_1_23574(s16 no, HuVecF *pos, GXColor *color);
void fn_1_236AC(s16 no);
void fn_1_23700(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx);
void fn_1_23D00(void);
void fn_1_23E6C(void);
void fn_1_23EC4(s16 no, HuVecF *pos, s16 mode);
void fn_1_24288(s16 grpNo, s16 dispF);
void fn_1_2433C(s16 grpNo, HuVecF *pos, GXColor *color);
void fn_1_244A4(s16 grpNo);
void fn_1_24524(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx);
void fn_1_24AD0(void);
void fn_1_24CFC(void);
void fn_1_24D80(OMOBJMAN *objman);
void fn_1_257D0(void);
void fn_1_259FC(HuVecF *pos);
void fn_1_25BF4(s16 no, HuVecF *pos, s16 dif);
void fn_1_25EF0(s16 playerNo, HuVecF *pos, s16 dif, s16 mode);
void fn_1_26394(void);
void fn_1_26454(s16 playerNo, HuVecF *pos, s16 mode, s16 dif);

/* @@END@@ */

#endif
