#ifndef _REL_ENDINGDLL_EFFECT_H
#define _REL_ENDINGDLL_EFFECT_H

#include "game/hu3d.h"
#include "game/sprite.h"

float fn_1_DDF8(float start, float end, float time, float maxTime); /* linear */
float fn_1_DE3C(float start, float end, float time, float maxTime); /* half sine */
float fn_1_DF18(float cur, float target, float speed);
void fn_1_DF60(HuVecF *cur, HuVecF *target, float speed);
void fn_1_E0EC(HUSPR_GROUPID grpId, u32 attr); /* HuSprAttrSet on every member */
void fn_1_E16C(HUSPR_GROUPID grpId, u32 attr); /* HuSprAttrReset on every member */

/* floating sparks around a model */
void fn_1_E1EC(s16 dispF, HuVecF *pos);
void fn_1_E9A8(void);
void fn_1_EA8C(void);

/* glow */
void fn_1_EAB8(s16 dispF, HuVecF *pos);
void fn_1_EB54(s16 time);
void fn_1_EF58(void);
void fn_1_F03C(void);

/* fountains: type 0 rising, 1 burst, 2 falling over the whole stage */
void fn_1_F068(s16 no, s16 dispF, HuVecF *pos);
void fn_1_F11C(s16 no, s16 type);
void fn_1_F1B8(s16 dispF, HuVecF *pos);
void fn_1_F23C(s16 type);
void fn_1_F9B8(void);
void fn_1_FB74(void);

/* pointer glow and trail */
void fn_1_FBCC(s16 no, s16 dispF);
void fn_1_FC48(s16 no, HuVecF *pos, GXColor *color);
void fn_1_FD4C(s16 no);
void fn_1_1025C(void);
void fn_1_103C8(void);
void fn_1_10420(s16 no, s16 dispF);
void fn_1_1049C(s16 no, HuVecF *pos, GXColor *color);
void fn_1_105D4(s16 no);
void fn_1_10C28(void);
void fn_1_10D94(void);
void fn_1_10DEC(s16 no, HuVecF *pos, s16 mode);

/* lights placed one by one */
void fn_1_111B0(s16 dispF);
void fn_1_11208(s16 no, HuVecF *pos, s16 dispF);
void fn_1_11368(void);
void fn_1_1144C(void);

/* player effect groups */
void fn_1_11478(s16 grpNo, s16 dispF);
void fn_1_1152C(s16 grpNo, HuVecF *pos, GXColor *color);
void fn_1_11694(s16 grpNo);
void fn_1_11C94(void);
void fn_1_11EB0(void);
void fn_1_12988(s16 grpNo, HuVecF *pos, s16 mode, s16 colorNo);

void fn_1_11F34(void); /* create everything */
void fn_1_12838(void); /* kill everything */

#endif
