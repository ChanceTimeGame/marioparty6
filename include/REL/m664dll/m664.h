#ifndef _REL_M664DLL_M664_H
#define _REL_M664DLL_M664_H

#include "game/actman.h"
#include "game/audio.h"
#include "game/charman.h"
#include "game/data.h"
#include "game/frand.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/memory.h"
#include "game/object.h"
#include "game/pad.h"
#include "game/seqman.h"
#include "game/wipe.h"
#include "dolphin.h"

#include "datadir_enum.h"

/* Per-player COM state (lbl_1_bss_18, size 0x2C) */
typedef struct M664Com_s {
    s32 comDif; /* 0x00 */
    s32 type; /* 0x04 */
    s32 unk08; /* 0x08 */
    s32 unk0C; /* 0x0C */
    s32 unk10; /* 0x10 */
    s32 unk14; /* 0x14 */
    s32 unk18; /* 0x18 */
    s32 unk1C; /* 0x1C */
    s32 unk20; /* 0x20 */
    s32 unk24; /* 0x24 */
    s32 unk28; /* 0x28 */
} M664_COM;

/* A player (lbl_1_bss_C8, size 0x60) */
typedef struct M664Player_s {
    MGPLAYER *player; /* 0x00 */
    s16 charNo; /* 0x04 */
    s16 mdlId; /* 0x06 */
    s16 motId[7]; /* 0x08 */
    s16 unk16; /* 0x16 */
    s16 unk18; /* 0x18 */
    s32 unk1C; /* 0x1C */
    s32 unk20; /* 0x20 */
    s32 unk24; /* 0x24 */
    s32 unk28; /* 0x28 */
    s32 unk2C; /* 0x2C */
    float unk30; /* 0x30 */
    float unk34; /* 0x34 */
    HuVecF unk38; /* 0x38 */
    HuVecF unk44; /* 0x44 */
    float unk50; /* 0x50 */
    s32 padNo; /* 0x54 */
    s16 unk58; /* 0x58 */
    s16 unk5A; /* 0x5A */
    s32 unk5C; /* 0x5C */
} M664_PLAYER;

/* lbl_1_bss_248 (size 0xD8) */
typedef struct M664Obj248_s {
    s16 unk00; /* 0x00 */
    s32 unk04; /* 0x04 */
    HuVecF unk08; /* 0x08 */
    HuVecF unk14; /* 0x14 */
    HuVecF unk20; /* 0x20 */
    u8 unk2C[0xC]; /* 0x2C */
    s32 unk38; /* 0x38 */
    s32 unk3C; /* 0x3C */
    s32 unk40; /* 0x40 */
    s16 unk44; /* 0x44 */
    s16 unk46; /* 0x46 */
    u8 unk48[0x90]; /* 0x48 */
} M664_OBJ248;

/* lbl_1_bss_41C (size 0x38) */
typedef struct M664Obj41C_s {
    s16 unk00; /* 0x00 */
    s16 unk02; /* 0x02 */
    HuVecF unk04; /* 0x04 */
    HuVecF unk10; /* 0x10 */
    HuVecF unk1C; /* 0x1C */
    s32 unk28; /* 0x28 */
    s32 unk2C; /* 0x2C */
    float unk30; /* 0x30 */
    float unk34; /* 0x34 */
} M664_OBJ41C;

void ObjectSetup(void);
void fn_1_D8(s16 mode, s16 frameNo);
void fn_1_27C(s16 mode, s16 frameNo);
void fn_1_29C(s16 mode, s16 frameNo);
void fn_1_2BC(s16 mode, s16 frameNo);
void fn_1_2F8(s16 mode, s16 frameNo);
void fn_1_318(s16 mode, s16 frameNo);
void fn_1_34C(s16 mode, s16 frameNo);
void fn_1_36C(s16 mode, s16 frameNo);
void fn_1_38C(s16 mode, s16 frameNo);
void fn_1_3C0(void);
s32 fn_1_4C0(void);
void fn_1_560(void);
void fn_1_8DC(void);
void fn_1_A08(void);
s32 fn_1_B74(void);
void fn_1_13DC(void);
void fn_1_14C4(void);
void fn_1_1584(void);
void fn_1_1A70(void);
void fn_1_20B0(void);
void fn_1_2188(void);
void fn_1_2848(void);
void fn_1_2E08(void);
void fn_1_3868(void);
void fn_1_3E74(void);
void fn_1_4060(void);
s32 fn_1_420C(s16 *mdlId);
void fn_1_476C(void);
s32 fn_1_4848(s16 *mdlId);
void fn_1_4CC8(void);
void fn_1_4DD8(void);
void fn_1_5108(void);
void fn_1_5770(void);
void fn_1_5860(void);
s32 fn_1_58E8(s16 *mdlId);
void fn_1_5D3C(void);
void fn_1_5D90(void);
void fn_1_640C(void);
void fn_1_6704(void);
void fn_1_6D7C(void);
void fn_1_7E24(void);
void fn_1_8244(void);
void fn_1_8E44(void);
void fn_1_9704(void);
void fn_1_A428(void);
void fn_1_A8F0(void);
void fn_1_AC58(s32 playerNo);
void fn_1_B8FC(M664_COM *com, s32 a, s32 b, s32 c, s32 d);
s32 fn_1_B910(s32 seNo, s16 mdlId, s16 camNo);

#endif
