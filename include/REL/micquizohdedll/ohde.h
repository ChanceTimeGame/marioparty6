#ifndef _REL_OHDE_H
#define _REL_OHDE_H

#include "dolphin.h"
#include "game/audio.h"
#include "game/data.h"
#include "game/disp.h"
#include "game/flag.h"
#include "game/frand.h"
#include "game/gamemes.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/init.h"
#include "game/main.h"
#include "game/memory.h"
#include "game/mgdata.h"
#include "game/mgscore.h"
#include "game/mic.h"
#include "game/object.h"
#include "game/pad.h"
#include "game/printfunc.h"
#include "game/process.h"
#include "game/sprite.h"
#include "game/window.h"
#include "game/wipe.h"

/* The quiz code is called unprototyped from game.c, so REL/micquiz/micquiz.h stays out of this header and that file; only what does not
   return an int has a prototype */
u8 mqFn_90D4(void);
float mqFn_9160(void);

/* The two quizzes: the picture is distorted, or it is hidden */
enum {
    OHDE_TYPE_DISTORT,
    OHDE_TYPE_HIDE
};

/* One of the eight effects of the hidden picture */
typedef struct OhdeEffect_s {
    s32 unk0; //0x00
    s32 unk4; //0x04
    s32 unk8; //0x08
    s32 unkC; //0x0C
    s32 unk10; //0x10
    s32 unk14; //0x14
    s32 unk18; //0x18
    s32 unk1C; //0x1C
} OHDE_EFFECT;

/* rand8 returns an int in this overlay, so game/frand.h does not declare it */
int rand8(void);

/* ohde.c */
int _prolog(void);
void _epilog(void);
void ObjectSetup(void);
void fn_1_548(OMOBJ *obj);
void fn_1_558(OMOBJ *obj);
void fn_1_6D8(OMOBJ *obj);
s32 fn_1_718(void);
s32 fn_1_760(s32 answer, s32 correct);
HUMC_CONTEXTID fn_1_778(char *path);

/* game.c */
void fn_1_12578(void);
s32 fn_1_12960(void);
void fn_1_129A8(HU3D_MODELID modelId, s32 scale);
void fn_1_12A84(f32 level);
void fn_1_12D08(void);
void fn_1_138E0(void);
void fn_1_144B0(void);
void fn_1_14F00(s32 x, s32 y, s32 w, s32 h, s32 format, f32 level);
void fn_1_157F8(s32 x, s32 y, s32 w, s32 h, s32 format, f32 level);
void fn_1_15F60(s32 x, s32 y, s32 w, s32 h, s32 format, f32 level);
void fn_1_16804(s32 x, s32 y, s32 w, s32 h, s32 format, f32 level);
void fn_1_17478(s32 x, s32 y, s32 w, s32 h, s32 format, f32 level);
void fn_1_17E20(s32 x, s32 y, s32 w, s32 h, s32 format, f32 level);
void fn_1_187F0(s32 x, s32 y, s32 w, s32 h, s32 format, f32 level);
void fn_1_195DC(s16 layerNo);
void fn_1_19AE4(s16 layerNo);
void fn_1_19B24(s16 layerNo);
void fn_1_1A550(s16 layerNo);
void fn_1_1AA0C(s16 layerNo);
void fn_1_1ADAC(s16 layerNo);
void fn_1_1AED4(s16 layerNo);
void fn_1_1AED8(s16 layerNo);
void fn_1_1BD68(HU3D_MODEL *modelP, Mtx *mtx);
void fn_1_1C088(HU3D_MODEL *modelP, Mtx *mtx);
void fn_1_1CB64(s16 layerNo);
void fn_1_1D488(void);
void fn_1_1D4AC(OMOBJ *obj);
s32 fn_1_2086C(s32 padNo);

/* ohde.c */
extern s32 lbl_1_data_388; /* whether the kind of quiz is random */
extern s32 lbl_1_data_4BC; /* the stream that plays, -1 for none */
extern OMOBJMAN *lbl_1_bss_60;
extern s32 lbl_1_bss_28[5]; /* [0]: the kind of quiz chosen in the select menu */
extern HUMC_RESPONSE *lbl_1_bss_1C; /* what the player said */
extern HU3D_MODELID lbl_1_bss_24; /* the character of the picture */

#endif
