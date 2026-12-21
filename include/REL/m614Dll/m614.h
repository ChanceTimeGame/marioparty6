#ifndef _REL_M614DLL_M614_H
#define _REL_M614DLL_M614_H

#include "game/audio.h"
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

/* Player work (obj->data, 0x200 bytes: HuMemDirectMallocNum in ObjectSetup's player setup) */
typedef struct M614Work_s {
    s32 unk0; /* 0x0 */
    s32 unk4; /* 0x4 */
    s32 unk8; /* 0x8 */
    s32 unkC; /* 0xC */
    s32 unk10; /* 0x10 */
    s32 unk14; /* 0x14 */
    s32 unk18; /* 0x18 */
    s32 unk1C; /* 0x1C */
    s32 unk20; /* 0x20 */
    s32 unk24; /* 0x24 */
    s32 unk28; /* 0x28 */
    s32 unk2C; /* 0x2C */
    s32 unk30; /* 0x30 */
    s32 unk34; /* 0x34 */
    s32 unk38; /* 0x38 */
    s32 unk3C; /* 0x3C */
    s32 unk40; /* 0x40 */
    s32 unk44; /* 0x44 */
    s32 unk48; /* 0x48 */
    s32 unk4C; /* 0x4C */
    s32 unk50; /* 0x50 */
    s32 unk54; /* 0x54 */
    s32 unk58; /* 0x58 */
    s32 unk5C; /* 0x5C */
    s32 unk60; /* 0x60 */
    s32 unk64; /* 0x64 */
    s32 unk68; /* 0x68 */
    s32 unk6C; /* 0x6C */
    s32 unk70; /* 0x70 */
    s32 unk74; /* 0x74 */
    s32 unk78; /* 0x78 */
    s32 unk7C; /* 0x7C */
    s32 unk80; /* 0x80 */
    s32 unk84; /* 0x84 */
    s32 unk88; /* 0x88 */
    s32 unk8C; /* 0x8C */
    s32 unk90; /* 0x90 */
    s32 unk94; /* 0x94 */
    s32 unk98; /* 0x98 */
    s32 unk9C; /* 0x9C */
    s32 unkA0; /* 0xA0 */
    s32 unkA4; /* 0xA4 */
    s32 unkA8; /* 0xA8 */
    s32 unkAC; /* 0xAC */
    s32 unkB0; /* 0xB0 */
    s32 unkB4; /* 0xB4 */
    s32 unkB8; /* 0xB8 */
    s32 unkBC; /* 0xBC */
    s32 unkC0; /* 0xC0 */
    s32 unkC4; /* 0xC4 */
    s32 unkC8; /* 0xC8 */
    s32 unkCC; /* 0xCC */
    s32 unkD0; /* 0xD0 */
    s32 unkD4; /* 0xD4 */
    s32 unkD8; /* 0xD8 */
    s32 unkDC; /* 0xDC */
    s32 unkE0; /* 0xE0 */
    s32 unkE4; /* 0xE4 */
    s32 unkE8; /* 0xE8 */
    s32 unkEC; /* 0xEC */
    s32 unkF0; /* 0xF0 */
    s32 unkF4; /* 0xF4 */
    s32 unkF8; /* 0xF8 */
    s32 unkFC; /* 0xFC */
    s32 unk100; /* 0x100 */
    s32 unk104; /* 0x104 */
    s32 unk108; /* 0x108 */
    s32 unk10C; /* 0x10C */
    s32 unk110; /* 0x110 */
    s32 unk114; /* 0x114 */
    s32 unk118; /* 0x118 */
    s32 unk11C; /* 0x11C */
    s32 unk120; /* 0x120 */
    s32 unk124; /* 0x124 */
    s32 unk128; /* 0x128 */
    s32 unk12C; /* 0x12C */
    s32 unk130; /* 0x130 */
    s32 unk134; /* 0x134 */
    s32 unk138; /* 0x138 */
    s32 unk13C; /* 0x13C */
    s32 unk140; /* 0x140 */
    s32 unk144; /* 0x144 */
    s32 unk148; /* 0x148 */
    s32 unk14C; /* 0x14C */
    s32 unk150; /* 0x150 */
    s32 unk154; /* 0x154 */
    s32 unk158; /* 0x158 */
    s32 unk15C; /* 0x15C */
    s32 unk160; /* 0x160 */
    s32 unk164; /* 0x164 */
    s32 unk168; /* 0x168 */
    s32 unk16C; /* 0x16C */
    s32 unk170; /* 0x170 */
    s32 unk174; /* 0x174 */
    s32 unk178; /* 0x178 */
    s32 unk17C; /* 0x17C */
    s32 unk180; /* 0x180 */
    s32 unk184; /* 0x184 */
    s32 unk188; /* 0x188 */
    s32 unk18C; /* 0x18C */
    s32 unk190; /* 0x190 */
    s32 unk194; /* 0x194 */
    s32 unk198; /* 0x198 */
    s32 unk19C; /* 0x19C */
    s32 unk1A0; /* 0x1A0 */
    HuVecF pos; /* 0x1A4 */
    float unk1B0; /* 0x1B0 */
    float unk1B4; /* 0x1B4 */
    float unk1B8; /* 0x1B8 */
    float unk1BC; /* 0x1BC */
    float unk1C0; /* 0x1C0 */
    HuVecF rot; /* 0x1C4 */
    float unk1D0; /* 0x1D0 */
    s32 unk1D4; /* 0x1D4 */
    s32 unk1D8; /* 0x1D8 */
    s32 unk1DC; /* 0x1DC */
    s32 unk1E0; /* 0x1E0 */
    s32 unk1E4; /* 0x1E4 */
    float unk1E8; /* 0x1E8 */
    float unk1EC; /* 0x1EC */
    float unk1F0; /* 0x1F0 */
    float unk1F4; /* 0x1F4 */
    float unk1F8; /* 0x1F8 */
    s32 unk1FC; /* 0x1FC */
} M614_WORK;

/* lbl_1_bss_A1B8[5] */
typedef struct M614Mark_s {
    s32 time;
    float x;
    float z;
    s32 unkC;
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
void fn_1_A574(OMOBJ *obj);
void fn_1_ABF4(OMOBJ *obj);
void fn_1_B78C(void);
void fn_1_B7B0(void);
void fn_1_B87C(void);

#endif
