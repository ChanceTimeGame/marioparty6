#ifndef _REL_M601DLL_M601_H
#define _REL_M601DLL_M601_H

/* Retail calls HuAudFXPanning unprototyped (no extsh on the pan argument; fn_1_BC4) */
#define HuAudFXPanning HuAudFXPanning_proto
#include "game/audio.h"
#undef HuAudFXPanning
void HuAudFXPanning();
#include "game/actman.h"
#include "game/charman.h"
#include "game/data.h"
#include "game/flag.h"
#include "game/gamemes.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/init.h"
#include "game/memory.h"
#include "game/mgscore.h"
#include "game/object.h"
#include "game/pad.h"
#include "game/printfunc.h"
#include "game/seqman.h"
#include "game/wipe.h"
#include "string.h"
#include "dolphin.h"

#include "datadir_enum.h"

int rand8(void);

/* Player work (obj->data, 0x8C bytes: fn_1_A2AC) */
typedef struct M601Work_s {
    s32 no; /* 0x00: index into lbl_1_bss_158 / lbl_1_bss_16C / lbl_1_data_20 */
    s32 playerNo; /* 0x04 */
    s32 unk08; /* 0x08 */
    s32 charNo; /* 0x0C */
    s32 padNo; /* 0x10: -1 = computer */
    s32 dif; /* 0x14: computer difficulty */
    s32 unk18; /* 0x18: light id: Hu3DLLightCreate (fn_1_9574); recoloured by fn_1_2A3C */
    s32 unk1C; /* 0x1C: light id, Hu3DLLightColorSet in fn_1_EE4 */
    s32 colR; /* 0x20 */
    s32 colG; /* 0x24 */
    s32 colB; /* 0x28 */
    s32 unk2C; /* 0x2C */
    s32 unk30; /* 0x30: 3 = trans/scale no longer follow the actor (fn_1_EE4) */
    s32 unk34; /* 0x34 */
    s32 unk38; /* 0x38 */
    s32 unk3C; /* 0x3C */
    s32 unk40; /* 0x40 */
    s32 unk44; /* 0x44 */
    float unk48; /* 0x48 */
    s32 unk4C; /* 0x4C: score, panels stamped, at most 99 */
    float scoreScale; /* 0x50: score box pop, decays by 0.125 */
    s32 unk54; /* 0x54 */
    s32 unk58; /* 0x58: state, 0 play, 1 stopped (dizzy), 2 stopped for good */
    float unk5C; /* 0x5C: target x */
    float unk60; /* 0x60: target z */
    float unk64; /* 0x64 */
    float unk68; /* 0x68 */
    s32 unk6C; /* 0x6C */
    s32 unk70; /* 0x70 */
    s32 comMode; /* 0x74: 0 pick a panel, 1 idle, 2 walk to panel lbl_1_bss_244[comPanel] */
    s32 unk78; /* 0x78: computer timer */
    s32 comPanel; /* 0x7C */
    s32 unk80; /* 0x80: computer counter */
    s32 comJump; /* 0x84 */
    s32 unk88; /* 0x88 */
} M601_WORK;

/* A floor panel (lbl_1_bss_244[16], 0x20 bytes) */
typedef struct M601Tile_s {
    s32 state; /* 0x00: 0 off, 1 lit, 2 stamped, 3 blocked */
    s32 time; /* 0x04: counts down */
    s32 maxTime; /* 0x08 */
    s32 hit; /* 0x0C: a player stamped it this frame */
    float x; /* 0x10 */
    float z; /* 0x14 */
    float unk18; /* 0x18: size */
    s32 idle; /* 0x1C: frames since it was last lit */
} M601_TILE;

/* A queue of up to three sound positions (lbl_1_bss_184[6]) */
typedef struct M601Se_s {
    s32 num;
    float pan[3]; /* x positions */
    float vol[3]; /* z positions */
    s32 seNo; /* 0x1C */
} M601_SE;

/* lbl_1_bss_60: an identity matrix (GXLoadPosMtxImm) and 0x80 bytes nothing references */
typedef struct M601MtxBlk_s {
    Mtx mtx;
    u8 unk30[0x80];
} M601_MTXBLK;

float fn_1_0(float x, float y);
void fn_1_134(float *x, float *y, float max);
void fn_1_2DC(s32 *x, s32 *y, float max);
void fn_1_5CC(void);
void fn_1_BC4(int seNo, float x, float y);
void fn_1_D14(MGPLAYER *player);
void fn_1_D7C(MGPLAYER *player);
void fn_1_E08(MGPLAYER *player);
void fn_1_E78(MGPLAYER *player);
void fn_1_EE4(OMOBJ *obj);
float fn_1_2878(float t, float accel, float flat, float decel);
void fn_1_2A3C(OMOBJ *obj);
void fn_1_5610(s16 mode, s16 frameNo);
void fn_1_5614(s16 mode, s16 frameNo);
void fn_1_5618(s16 mode, s16 frameNo);
void fn_1_561C(s16 mode, s16 frameNo);
void fn_1_5620(s16 mode, s16 frameNo);
void fn_1_5624(s16 mode, s16 frameNo);
void fn_1_5628(s16 mode, s16 frameNo);
void fn_1_5658(OMOBJ *obj);
void fn_1_71E8(HU3D_MODEL *modelP, Mtx *mtx);
void fn_1_7888(HU3D_MODEL *modelP, Mtx *mtx);
void fn_1_7F8C(HU3D_MODEL *modelP, Mtx *mtx);
void fn_1_8634(s32 mdlId);
void fn_1_8798(OMOBJ *obj);
void fn_1_9574(OMOBJ *obj);
void fn_1_9F6C(OMOBJ *obj);
void ObjectSetup(void);
void fn_1_A2AC(s16 mode, s16 frameNo);
void fn_1_A3B0(s16 mode, s16 frameNo);

#endif
