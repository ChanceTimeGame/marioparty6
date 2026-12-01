#ifndef _REL_MDBANKDLL_H
#define _REL_MDBANKDLL_H

#include "game/hu3d.h"
#include "game/sprite.h"
#include "game/animdata.h"

/* @@MDBANK@@ mdbank.c section (ba01) */

/* @@EFFECT@@ effect.c section (bb01) */

extern ANIMDATA *lbl_1_bss_19F0[2];
extern HU3D_MODELID lbl_1_bss_19EC;
extern HU3D_MODELID lbl_1_bss_19EA;
extern HU3D_MODELID lbl_1_bss_19E8;
extern s32 lbl_1_data_A20[2];

float fn_1_11064(float start, float end, float time, float maxTime);
void fn_1_1115C(HuVecF *out, float x, float y, float z);
float fn_1_1116C(float start, float end, float time, float maxTime);
float fn_1_111B0(float cur, float target, float speed);
void fn_1_111F8(HuVecF *cur, HuVecF *target, float speed);
float fn_1_11384(float start, float end, float time, float maxTime);
float fn_1_11458(float start, float end, float time, float maxTime);
float fn_1_11540(float start, float end, float time, float maxTime);
float fn_1_1161C(float a, float b, float c, float t);
void fn_1_11678(HuVecF *out, float t, HuVecF *a, HuVecF *b, HuVecF *c);
void fn_1_11880(HUSPR_GROUPID grpId, u32 attr);
void fn_1_11900(HUSPR_GROUPID grpId, u32 attr);
void fn_1_11980(float x, float y, float z);
void fn_1_119C4(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx);
void fn_1_12120(void);
void fn_1_12204(void);
void fn_1_12230(HuVecF *pos, GXColor *color, float maxTime, float scale);
void fn_1_12354(HuVecF *pos, GXColor *color, float maxTime, float speed);
void fn_1_124F4(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx);
void fn_1_12984(void);
void fn_1_12A68(void);
void fn_1_12A94(float x, float y, float z);
void fn_1_12AE8(s16 time);
void fn_1_12B60(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx);
void fn_1_12D98(void);
void fn_1_12E7C(void);
void fn_1_12EA8(void);
void fn_1_1317C(void);
void fn_1_131C8(HuVecF *pos);
void fn_1_13598(HuVecF *pos);
void fn_1_13764(s16 time);

/* @@END@@ */

#endif
