#ifndef _REL_M614DLL_M614_H
#define _REL_M614DLL_M614_H

#include "game/audio.h"
#include "game/actman.h"
#include "game/charman.h"
#include "game/data.h"
#include "game/esprite.h"
#include "game/flag.h"
#include "game/gamemes.h"
#include "game/gamework.h"
#include "game/hsfex.h"
#include "game/hu3d.h"
#include "game/init.h"
#include "game/memory.h"
#include "game/mgscore.h"
#include "game/object.h"
#include "game/pad.h"
#include "game/printfunc.h"
#include "game/seqman.h"
#include "game/sprite.h"
#include "game/wipe.h"
#include "string.h"
#include "dolphin.h"

#include "datadir_enum.h"

int rand8(void);

/* A thrown item (M614_WORK.item[6], 0x24 bytes) */
typedef struct M614Item_s {
    s32 state; /* 0x00: 0 none, 1 flying, 2 burst */
    HuVecF pos; /* 0x04 */
    float time; /* 0x10 */
    HuVecF vel; /* 0x14 */
    float gravity; /* 0x20 */
} M614_ITEM;

/* A hit effect (M614_WORK.effect[6], 0x14 bytes) */
typedef struct M614Effect_s {
    s32 time; /* 0x00 */
    HuVecF pos; /* 0x04 */
    float scale; /* 0x10 */
} M614_EFFECT;

/* Player work (obj->data, 0x200 bytes: HuMemDirectMallocNum in fn_1_A38C) */
typedef struct M614Work_s {
    s32 unk0; /* 0x00: player index (lbl_1_bss_A0EC) */
    s32 unk4; /* 0x04: omVibrate player */
    s32 unk8; /* 0x08: charNo */
    s32 unkC; /* 0x0C */
    s32 unk10; /* 0x10: pad, -1 = computer */
    s32 unk14; /* 0x14: computer difficulty */
    s32 unk18; /* 0x18 */
    s32 unk1C; /* 0x1C */
    s32 unk20; /* 0x20 */
    s32 unk24; /* 0x24: frames since the last throw */
    s32 unk28; /* 0x28: frames since the last hit */
    M614_ITEM item[6]; /* 0x2C */
    M614_EFFECT effect[6]; /* 0x104 */
    s32 unk17C; /* 0x17C: hits scored */
    s32 unk180[5]; /* 0x180: per-hit sprite timers */
    s32 unk194; /* 0x194 */
    s32 unk198; /* 0x198: throwing hand */
    s32 unk19C; /* 0x19C */
    s32 unk1A0; /* 0x1A0 */
    HuVecF pos; /* 0x1A4 */
    float unk1B0; /* 0x1B0: velocity x */
    float unk1B4; /* 0x1B4: velocity z */
    float unk1B8; /* 0x1B8: turn speed */
    float unk1BC; /* 0x1BC */
    float unk1C0; /* 0x1C0 */
    HuVecF rot; /* 0x1C4 */
    float unk1D0; /* 0x1D0 */
    char *unk1D4; /* 0x1D4: hook name */
    s32 unk1D8; /* 0x1D8: computer target player, -1 none */
    s32 unk1DC; /* 0x1DC: computer mode */
    s32 unk1E0; /* 0x1E0: computer mode timer */
    s32 unk1E4; /* 0x1E4: computer timer */
    float unk1E8; /* 0x1E8: computer target x */
    float unk1EC; /* 0x1EC: computer target z */
    float unk1F0; /* 0x1F0: computer target angle */
    float unk1F4; /* 0x1F4: bob angle */
    float unk1F8; /* 0x1F8: bob speed */
    s32 unk1FC; /* 0x1FC */
} M614_WORK;

/* Sound requests (lbl_1_bss_A104[20]) */
typedef struct M614Se_s {
    s32 count;
    s32 seNo;
} M614_SE;

/* lbl_1_bss_A1B8[5] */
typedef struct M614Mark_s {
    s32 time;
    float x;
    float z;
    float radius;
} M614_MARK;


float fn_1_0(float x, float y);
void fn_1_134(float *x, float *y, float max);
void fn_1_2DC(s32 *x, s32 *y, float max);
void fn_1_5CC(void);
void fn_1_E14(MGPLAYER *player);
void fn_1_E7C(MGPLAYER *player);
void fn_1_F08(MGPLAYER *player);
void fn_1_F78(MGPLAYER *player);
float fn_1_FE4(float a, float b, float max, float min);
void fn_1_11AC(OMOBJ *obj);
float fn_1_53DC(float t, float accel, float flat, float decel);
void fn_1_55A0(OMOBJ *obj);
void fn_1_6524(s16 mode, s16 frameNo);
void fn_1_6528(s16 mode, s16 frameNo);
void fn_1_652C(s16 mode, s16 frameNo);
void fn_1_6530(s16 mode, s16 frameNo);
void fn_1_6534(s16 mode, s16 frameNo);
void fn_1_6538(s16 mode, s16 frameNo);
void fn_1_653C(s16 mode, s16 frameNo);
void fn_1_656C(OMOBJ *obj);
void fn_1_8180(OMOBJ *obj);
void fn_1_91E8(OMOBJ *obj);
void fn_1_9D78(OMOBJ *obj);
void ObjectSetup(void);
void fn_1_A38C(s16 mode, s16 frameNo);
void fn_1_A4D8(s16 mode, s16 frameNo);
void fn_1_A574(HU3D_MODEL *modelP, Mtx *mtx);
void fn_1_ABF4(HU3D_MODEL *modelP, Mtx *mtx);

#endif
