#ifndef _REL_M647DLL_M647_H
#define _REL_M647DLL_M647_H

#include "game/audio.h"
#include "game/charman.h"
#include "game/data.h"
#include "game/flag.h"
#include "game/frand.h"
#include "game/gamemes.h"
#include "game/gamework.h"
#include "game/hsfex.h"
#include "game/hu3d.h"
#include "game/memory.h"
#include "game/mgscore.h"
#include "game/mgtimer.h"
#include "game/object.h"
#include "game/pad.h"
#include "game/process.h"
#include "game/seqman.h"
#include "game/sprite.h"
#include "game/wipe.h"
#include "game/window.h"
#include "dolphin.h"

#include "datadir_enum.h"

typedef void (*M647_PLAYERFUNC)(s16 playerNo);

/* Game state (size 0x34) */
typedef struct M647Game_s {
    s16 unk0; /* 0x00 */
    s16 unk2; /* 0x02 */
    s16 unk4; /* 0x04 */
    s16 unk6; /* 0x06 */
    s16 unk8; /* 0x08 */
    s16 unkA; /* 0x0A */
    s16 unkC; /* 0x0C */
    s16 unkE; /* 0x0E */
    s16 unk10[4]; /* 0x10 */
    s16 unk18; /* 0x18 */
    s16 unk1A; /* 0x1A */
    s16 unk1C; /* 0x1C */
    s16 unk1E; /* 0x1E */
    s16 unk20; /* 0x20 */
    s16 unk22; /* 0x22 */
    s16 unk24; /* 0x24 */
    s16 unk26; /* 0x26 */
    s16 unk28; /* 0x28 */
    s16 unk2A; /* 0x2A */
    s32 unk2C; /* 0x2C */
    s32 unk30; /* 0x30 */
} M647_GAME;

/* Camera move (size 0x20) */
typedef struct M647Camera_s {
    OM_CAMERA_VIEW view; /* 0x00 */
    s16 unk1C; /* 0x1C */
    s16 unk1E; /* 0x1E */
} M647_CAMERA;

/* Player (size 0x48) */
typedef struct M647Player_s {
    HU3D_MODELID modelId; /* 0x00 */
    HU3D_MOTIONID motId[9]; /* 0x02 */
    s16 playerNo; /* 0x14 */
    s16 unk16; /* 0x16 */
    s16 charNo; /* 0x18 */
    s16 padNo; /* 0x1A */
    s16 comDif; /* 0x1C */
    s16 unk1E; /* 0x1E */
    s16 unk20; /* 0x20 */
    s16 unk22; /* 0x22 */
    float unk24; /* 0x24 */
    float unk28; /* 0x28 */
    float unk2C; /* 0x2C */
    MGTIMER *timer; /* 0x30 */
    M647_PLAYERFUNC unk34; /* 0x34 */
    s16 unk38; /* 0x38 */
    s16 unk3A; /* 0x3A */
    s16 unk3C; /* 0x3C */
    s16 motNo; /* 0x3E */
    s16 unk40; /* 0x40 */
    s16 unk42; /* 0x42 */
    s16 unk44; /* 0x44 */
    s16 unk46; /* 0x46 */
} M647_PLAYER;

extern OMOBJ *lbl_1_bss_0;
extern OMOBJMAN *lbl_1_bss_4;
extern ANIMDATA *lbl_1_bss_8;
extern float lbl_1_bss_C;
extern s32 lbl_1_bss_10;
extern s16 lbl_1_bss_14[2];
extern s16 lbl_1_bss_18;
extern s16 lbl_1_bss_1A[4];
extern s16 lbl_1_bss_22[5];
extern float lbl_1_bss_2C[2];
extern M647_CAMERA lbl_1_bss_34;
extern M647_PLAYER lbl_1_bss_54[4];
extern M647_GAME lbl_1_bss_174;
extern s16 lbl_1_data_1E4[24][4];

void ObjectSetup(void);
void fn_1_F0(s16 mode, s16 frameNo);
void fn_1_170(s16 mode, s16 frameNo);
void fn_1_19C(s16 mode, s16 frameNo);
void fn_1_1C0(s16 mode, s16 frameNo);
void fn_1_218(s16 mode, s16 frameNo);
void fn_1_2EC(s16 mode, s16 frameNo);
void fn_1_368(s16 mode, s16 frameNo);
void fn_1_3EC(s16 mode, s16 frameNo);
void fn_1_420(s16 mode, s16 frameNo);
void fn_1_440(s16 frameNo);
void fn_1_73C(void);
void fn_1_A74(OMOBJ *obj);
void fn_1_A94(void);
void fn_1_B04(void);
void fn_1_B50(void);
void fn_1_C4C(void);
void fn_1_DA8(void);
void fn_1_1018(OMOBJMAN *objman);
float fn_1_12D8(void);
void fn_1_14B0(void);
void fn_1_15A4(s16 layerNo);
void fn_1_15F4(void);
void fn_1_17C4(s16 layerNo);
void fn_1_1814(void);
void fn_1_185C(void);
void fn_1_1908(void);
void fn_1_1978(float x);
void fn_1_1C04(float x);
void fn_1_1C9C(void);
void fn_1_1EB8(void);
void fn_1_1FAC(void);
void fn_1_2094(void);
void fn_1_28C8(void);
s16 fn_1_2B30(s16 playerNo);
s16 fn_1_2B4C(s16 playerNo);
s16 fn_1_2B68(s16 playerNo);
void fn_1_2B84(s16 playerNo, s16 motNo);
void fn_1_2C2C(s16 playerNo, HuVecF *ofs);
void fn_1_2CD0(void);
void fn_1_32F4(s16 playerNo);
void fn_1_341C(s16 playerNo);
s16 fn_1_3468(s16 playerNo);
s16 fn_1_3484(s16 playerNo);
s16 fn_1_34A0(s16 type);
void fn_1_353C(void);
void fn_1_366C(s16 playerNo);
void fn_1_370C(s16 playerNo);
void fn_1_37C4(s16 playerNo);
void fn_1_381C(void);
s16 fn_1_3A44(void);
s16 fn_1_3AB4(s16 start, s16 dir);
void fn_1_3B54(M647_PLAYER *player, HuVecF *pos);
void fn_1_4204(void);
void fn_1_5430(void);
void fn_1_57C0(void);

/* Part 2 */
void fn_1_6ED0(s16 no, float speed);
void fn_1_AC40(s16 no);
void fn_1_6484(s16 lane);
void fn_1_64A4(void);
HU3D_MODELID fn_1_8648(void);
HU3D_MODELID fn_1_A518(s16 type);
void fn_1_5978(void);
void fn_1_5F08(void);
s16 fn_1_62B8(void);
void fn_1_62FC(s16 arg0);
void fn_1_6414(void);
void fn_1_64C4(void);
void fn_1_66BC(void);
void fn_1_6A2C(void);
void fn_1_7230(s16 playerNo);
void fn_1_7D68(s16 playerNo);
void fn_1_8A40(s16 playerNo);
void fn_1_98CC(s16 playerNo);
void fn_1_A534(void);
s16 fn_1_A740(void);
float fn_1_A790(void);
float fn_1_A854(void);
void fn_1_A8C4(void);
void fn_1_AA64(void);
s32 fn_1_AE58(s16 arg0);
s32 fn_1_AF18(s16 arg0);
void fn_1_B108(void);
void fn_1_B234(void);
void fn_1_B38C(HuVecF *pos, s32 count);
void fn_1_B350(void);

#endif
