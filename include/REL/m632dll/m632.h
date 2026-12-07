#ifndef _REL_M632DLL_M632_H
#define _REL_M632DLL_M632_H

#include "game/audio.h"
#include "game/charman.h"
#include "game/data.h"
#include "game/flag.h"
#include "game/frand.h"
#include "game/gamemes.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/actman.h"
#include "game/memory.h"
#include "game/mgtimer.h"
#include "game/object.h"
#include "game/pad.h"
#include "game/seqman.h"
#include "game/wipe.h"
#include "string.h"
#include "dolphin.h"

#include "datadir_enum.h"

/* The whole of .bss: one work struct (every access is lbl_1_bss_0 + offset) */
typedef struct M632Work_s {
    OMOBJMAN *objman; /* 0x000 */
    s16 mode; /* 0x004: start sequence step (fn_1_5A8) */
    s16 unk006; /* 0x006 */
    u32 time; /* 0x008 */
    s16 unk00C[5]; /* 0x00C */
    s16 unk016[5]; /* 0x016: camera motion models */
    s16 unk020[2]; /* 0x020 */
    s16 unk024[4]; /* 0x024: per-player hakoniwa models */
    s16 unk02C; /* 0x02C */
    s16 unk02E[3]; /* 0x02E */
    s16 unk034; /* 0x034 */
    s16 unk036; /* 0x036 */
    s16 unk038; /* 0x038 */
    s16 unk03A; /* 0x03A */
    s16 unk03C[12]; /* 0x03C */
    MGACTOR *unk054[10]; /* 0x054: balls */
    s32 unk07C; /* 0x07C: number of balls */
    s16 unk080[10]; /* 0x080 */
    s32 unk094; /* 0x094 */
    float unk098[10]; /* 0x098 */
    s16 unk0C0; /* 0x0C0 */
    s16 unk0C2; /* 0x0C2 */
    MGPLAYER *player[4]; /* 0x0C4 */
    s32 charNo[4]; /* 0x0D4 */
    s32 padNo[4]; /* 0x0E4 */
    s32 unk0F4[4]; /* 0x0F4 */
    s32 unk104[4]; /* 0x104 */
    HuVecF unk114[4]; /* 0x114 */
    s32 unk144[4]; /* 0x144 */
    s32 unk154[4]; /* 0x154 */
    HuVecF unk164[4]; /* 0x164 */
    float unk194; /* 0x194 */
    float unk198; /* 0x198 */
    s32 unk19C; /* 0x19C */
    HuVecF unk1A0[4]; /* 0x1A0 */
    HuVecF unk1D0; /* 0x1D0 */
    HuVecF unk1DC; /* 0x1DC */
    MGTIMER *timer; /* 0x1E8 */
    s32 unk1EC; /* 0x1EC */
    s32 unk1F0; /* 0x1F0: player bits */
    s32 unk1F4[64]; /* 0x1F4 */
    s32 unk2F4[64]; /* 0x2F4 */
    s32 streamNo; /* 0x3F4 */
    s32 unk3F8; /* 0x3F8 */
    s32 unk3FC; /* 0x3FC */
    s32 unk400; /* 0x400 */
    struct {
        s32 unk0;
        s32 unk4;
    } unk404[10]; /* 0x404 */
    s32 unk454[10]; /* 0x454 */
} M632_WORK; /* size 0x47C */

/* A candidate cell for the computer's move (fn_1_604C) */
typedef struct M632Cell_s {
    s32 x;
    s32 z;
    float dist;
    s32 score;
} M632_CELL;

extern M632_WORK lbl_1_bss_0;
extern unsigned int lbl_1_data_78[5];
extern s32 lbl_1_data_8C[5];
extern unsigned int lbl_1_data_A0[4];
extern unsigned int lbl_1_data_B0[3];
extern char *lbl_1_data_108[4];
extern s32 lbl_1_data_118[4];
extern HuVecF lbl_1_data_128[4];
extern unsigned int lbl_1_data_158[16];
extern s32 lbl_1_data_198[4];
extern s8 lbl_1_data_1A8[64];
extern s8 lbl_1_data_1E8[64];
extern s8 lbl_1_data_228[64];
extern s8 lbl_1_data_268[64];
extern s8 *lbl_1_data_2A8[4];

s32 fn_1_A0(s32 streamNo, s32 bgmNo);
void fn_1_104(s32 streamNo);
void fn_1_140(s32 playerNo, s32 camNo);
void fn_1_21C(s16 mode, s16 frameNo);
void fn_1_240(OMOBJ *obj);
void fn_1_3E0(OMOBJ *obj);
void fn_1_5A8(s16 mode, s16 frameNo);
void fn_1_173C(s16 mode, s16 frameNo);
void fn_1_17C0(s16 mode, s16 frameNo);
void fn_1_2368(s16 mode, s16 frameNo);
void fn_1_2574(s16 mode, s16 frameNo);
void fn_1_2E04(s16 mode, s16 frameNo);
void fn_1_2F88(s16 mode, s16 frameNo);
void fn_1_2F8C(s16 mode, s16 frameNo);
void fn_1_2F90(void);
void fn_1_3510(MGACTOR *actorP, int param);
int fn_1_353C(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b);
void ObjectSetup(void);
void fn_1_4C8C(HU3D_MODEL *modelP, Mtx *mtx);
void fn_1_4C90(void);
void fn_1_4D48(void);
void fn_1_50A0(s32 playerNo);
void fn_1_535C(void);
void fn_1_5400(s32 playerNo);
void fn_1_597C(s32 playerNo);
void fn_1_5D34(s32 playerNo);
int fn_1_5FE4(const void *a, const void *b);
s32 fn_1_604C(s32 playerNo, s32 x, s32 z, s32 *outX, s32 *outZ);
void fn_1_6574(void *a, size_t n, size_t es, int (*cmp)(const void *, const void *));

#endif
