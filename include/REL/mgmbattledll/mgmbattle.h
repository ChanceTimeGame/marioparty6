#ifndef _REL_MGMBATTLEDLL_H
#define _REL_MGMBATTLEDLL_H

#include "dolphin.h"
#include "game/animdata.h"
#include "game/hu3d.h"
#include "game/mgdata.h"
#include "game/object.h"
#include "game/process.h"
#include "game/sprite.h"
#include "game/window.h"

/* PROVISIONAL (part 3): replaced by part 1's header at the join */
void fn_1_7F0(void);
void fn_1_824(void);
void fn_1_E9C(void);
void fn_1_12A8(void);
void fn_1_1408(s16 no);
void fn_1_1528(s16 no);
s16 fn_1_1648(s16 no);
void fn_1_317C(void);
void fn_1_35A0(void);
void fn_1_3B78(HuVecF *pos);
void fn_1_409C(void);
void fn_1_44E0(void);
void fn_1_4548(s16 no);
void fn_1_ADA8(void);
void fn_1_B414(void);
float fn_1_B85C(void);
float fn_1_B8E0(void);
s16 fn_1_B964(void);
s16 fn_1_B9E8(void);
void fn_1_BB7C(void);
s16 fn_1_EE48(s16 playerNo);
void fn_1_125A0(void);
void fn_1_139BC(void);
void fn_1_13AAC(void);
void fn_1_148BC(void);
s16 fn_1_156CC(void);
void fn_1_169FC(void);
void fn_1_174FC(void);
void fn_1_175A0(void);
void fn_1_17740(void);
s16 fn_1_17A74(void);
void fn_1_17E40(void);

/* main.c */
extern OMOBJ *lbl_1_bss_678;
extern OMOBJMAN *lbl_1_bss_674;
extern s16 lbl_1_bss_672;
extern s16 lbl_1_bss_670;
extern float lbl_1_bss_66C;
extern s16 lbl_1_bss_66A;
extern s16 lbl_1_bss_668;
extern s32 lbl_1_data_8D8;
extern s32 lbl_1_data_8DC;
extern s32 lbl_1_data_8E0;
extern s32 lbl_1_data_8E4;
extern s32 lbl_1_data_8E8;
extern s32 lbl_1_data_8EC[4];
extern s32 lbl_1_data_8FC[4];
extern HuVecF lbl_1_data_938;
extern HuVecF lbl_1_data_944;
void ObjectSetup(void);
void fn_1_1A498(void);
void fn_1_1A738(void);
s32 fn_1_1AF5C(HuVecF *src, HuVecF *dst);
void fn_1_1B0AC(float rotX, float rotY, float rotZ, HuVecF src, HuVecF *dst);
double fn_1_1B16C(HuVecF a, HuVecF b);
s16 fn_1_1B324(void);
void fn_1_1B358(void);
void fn_1_1B380(void);
void fn_1_1B394(s16 jumpF);
void fn_1_1B3A4(OMOBJ *obj);
void fn_1_1B470(void);
void fn_1_1B51C(void);
void fn_1_1B95C(void);
void fn_1_1BE28(void);
void fn_1_1C2B8(OMOBJ *obj);

#endif
