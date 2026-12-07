#ifndef _REL_M629DLL_M629_H
#define _REL_M629DLL_M629_H

/* Retail calls HuAudFXPanning unprototyped (no extsh on the pan argument; fn_1_336C) */
#define HuAudFXPanning HuAudFXPanning_proto
#include "game/audio.h"
#undef HuAudFXPanning
void HuAudFXPanning();
#include "game/charman.h"
#include "game/data.h"
#include "game/flag.h"
#include "game/gamemes.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/actman.h"
#include "game/memory.h"
#include "game/mgtimer.h"
#include "game/object.h"
#include "game/pad.h"
#include "game/seqman.h"
#include "string.h"
#include "dolphin.h"

#include "datadir_enum.h"

/* Player work (obj->data, 0x54 bytes) */
typedef struct M629Work_s {
    s32 no; /* 0x00: hammer side, 0 = the pounding player, 1-3 = the others */
    s32 playerNo; /* 0x04 */
    s32 unk08; /* 0x08 */
    s32 charNo; /* 0x0C */
    s32 padNo; /* 0x10: -1 = computer */
    s32 dif; /* 0x14: computer difficulty */
    s32 unk18; /* 0x18 */
    s32 time; /* 0x1C */
    s32 ballF; /* 0x20 */
    HuVecF ballPos; /* 0x24 */
    float ballVelY; /* 0x30 */
    float ballRotX; /* 0x34 */
    float ballScale; /* 0x38 */
    s32 mode; /* 0x3C */
    s32 modeTime; /* 0x40 */
    float vel; /* 0x44 */
    float jumpY; /* 0x48 */
    s32 comTimer; /* 0x4C */
    float comTarget; /* 0x50 */
} M629_WORK;

/* A pending hit: time counts up from 1 while active */
typedef struct M629Hit_s {
    s32 time;
    float power;
} M629_HIT;

/* A queue of up to three values */
typedef struct M629Queue_s {
    s32 num;
    float val[3];
    s32 seNo; /* 0x10: HuAudFXPlay handle (fn_1_336C) */
} M629_QUEUE;

float fn_1_0(float x, float y);
void fn_1_134(float *x, float *y, float max);
void fn_1_2DC(s32 *x, s32 *y, float max);
void fn_1_5CC(void);
void fn_1_940(s32 side, float power);
void fn_1_9E8(OMOBJ *obj);
float fn_1_1DCC(float t, float accel, float flat, float decel);
void fn_1_1F90(OMOBJ *obj);
void fn_1_3324(s16 mode, s16 frameNo);
void fn_1_3328(s16 mode, s16 frameNo);
void fn_1_332C(s16 mode, s16 frameNo);
void fn_1_3330(s16 mode, s16 frameNo);
void fn_1_3334(s16 mode, s16 frameNo);
void fn_1_3338(s16 mode, s16 frameNo);
void fn_1_333C(s16 mode, s16 frameNo);
void fn_1_336C(OMOBJ *obj);
void fn_1_3C8C(OMOBJ *obj);
void fn_1_4290(HU3D_MODEL *modelP, Mtx *mtx);
void fn_1_4368(HU3D_MODEL *modelP, Mtx *mtx);
void fn_1_444C(OMOBJ *obj);
void fn_1_53B8(OMOBJ *obj);
void ObjectSetup(void);
void fn_1_58BC(s16 mode, s16 frameNo);
void fn_1_5A08(s16 mode, s16 frameNo);

#endif
