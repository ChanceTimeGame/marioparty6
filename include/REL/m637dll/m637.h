#ifndef _REL_M637DLL_M637_H
#define _REL_M637DLL_M637_H

#include "game/audio.h"
#include "game/charman.h"
#include "game/data.h"
#include "game/esprite.h"
#include "game/flag.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/memory.h"
#include "game/mgtimer.h"
#include "game/object.h"
#include "game/pad.h"
#include "game/process.h"
#include "game/seqman.h"
#include "string.h"
#include "dolphin.h"

#include "datadir_enum.h"

/* frandmod is called unprototyped: game/frand.h stays out of this REL */

typedef struct M637Player_s {
    s32 comDif; /* 0x00 */
    s32 unk04; /* 0x04 */
    s32 unk08; /* 0x08 */
    s32 unk0C; /* 0x0C */
    s32 unk10; /* 0x10 */
    s32 unk14; /* 0x14 */
    s32 unk18; /* 0x18 */
    s32 unk1C; /* 0x1C */
    s32 unk20; /* 0x20 */
    s32 unk24; /* 0x24 */
    s32 unk28; /* 0x28 */
} M637_PLAYER; /* size 0x2C */

typedef struct M637Effect_s {
    s16 unk00; /* 0x00 */
    s16 unk02; /* 0x02 */
    s16 unk04; /* 0x04 */
    float unk08; /* 0x08 */
    float unk0C; /* 0x0C */
    float unk10; /* 0x10 */
    s16 unk14[3]; /* 0x14 */
    s16 unk1A[3]; /* 0x1A */
} M637_EFFECT; /* size 0x20 */

typedef struct M637Board_s {
    HU3D_MODELID model[8][2]; /* 0x00 */
    float unk20[8]; /* 0x20 */
    float unk40; /* 0x40 */
    float unk44; /* 0x44 */
    s32 unk48; /* 0x48 */
    s32 unk4C; /* 0x4C */
    s32 unk50; /* 0x50 */
    s32 unk54; /* 0x54 */
    s32 unk58; /* 0x58 */
} M637_BOARD; /* size 0x5C */

typedef struct M637Team_s {
    HU3D_MODELID model[2][2]; /* 0x00 */
    float unk08[2]; /* 0x08 */
    float unk10[2]; /* 0x10 */
    s32 unk18[2]; /* 0x18 */
    s32 unk20[2]; /* 0x20 */
    s32 unk28[2]; /* 0x28 */
    float unk30[2]; /* 0x30 */
    HU3D_MODELID model38; /* 0x38 */
    HU3D_MODELID model3A; /* 0x3A */
    HU3D_MOTIONID mot3C[3]; /* 0x3C */
    s32 unk44; /* 0x44 */
    HU3D_MODELID model48[2]; /* 0x48 */
    HU3D_MOTIONID mot4C[2][2]; /* 0x4C */
    HU3D_MODELID model54[2]; /* 0x54 */
    HU3D_MOTIONID mot58[2]; /* 0x58 */
    HU3D_MODELID model5C; /* 0x5C */
    HU3D_MOTIONID mot5E; /* 0x5E */
} M637_TEAM; /* size 0x60 */

typedef struct M637Char_s {
    HU3D_MODELID model; /* 0x00 */
    HU3D_MOTIONID motId[9]; /* 0x02 */
    HU3D_MOTIONID curMot; /* 0x14 */
    s32 unk18; /* 0x18 */
    s32 unk1C; /* 0x1C */
    s32 unk20; /* 0x20 */
} M637_CHAR; /* size 0x24 */

extern s32 lbl_1_bss_374;
extern s32 lbl_1_bss_370;
extern s32 lbl_1_bss_36C;
extern s32 lbl_1_bss_368;
extern s32 lbl_1_bss_364;
extern s32 lbl_1_bss_360;
extern s32 lbl_1_bss_35C;
extern s32 lbl_1_bss_358;
extern s32 lbl_1_bss_354;
extern s32 lbl_1_bss_350;
extern MGTIMER *lbl_1_bss_34C;
extern OM_CAMERA_VIEW lbl_1_bss_330;
extern M637_CHAR lbl_1_bss_2A0[4];
extern s32 lbl_1_bss_290[4];
extern M637_TEAM lbl_1_bss_1D0[2];
extern M637_BOARD lbl_1_bss_118[2];
extern s32 lbl_1_bss_114;
extern s32 lbl_1_bss_110;
extern HU3D_MODELID lbl_1_bss_10E;
extern HU3D_MODELID lbl_1_bss_10C;
extern HU3D_MODELID lbl_1_bss_10A;
extern HU3D_MOTIONID lbl_1_bss_108;
extern s32 lbl_1_bss_104;
extern float lbl_1_bss_100;
extern float lbl_1_bss_F8[2];
extern M637_EFFECT lbl_1_bss_B8[2];
extern M637_PLAYER lbl_1_bss_8[4];
extern OMOBJMAN *lbl_1_bss_4;
extern s32 lbl_1_bss_0;

extern MGSEQ_PARAM lbl_1_data_0;
extern u32 lbl_1_data_28[9];
extern s32 lbl_1_data_4C[4];
extern s32 lbl_1_data_5C[3];
extern char lbl_1_data_68[];

void ObjectSetup(void);
void fn_1_F0(s16 mode, s16 frameNo);
void fn_1_334(s16 mode, s16 frameNo);
void fn_1_3B8(s16 mode, s16 frameNo);
void fn_1_3DC(s16 mode, s16 frameNo);
void fn_1_418(s16 mode, s16 frameNo);
void fn_1_488(s16 mode, s16 frameNo);
void fn_1_50C(s16 mode, s16 frameNo);
void fn_1_510(s16 mode, s16 frameNo);
void fn_1_514(s16 mode, s16 frameNo);
void fn_1_548(void);
s32 fn_1_65C(void);
void fn_1_A54(void);
void fn_1_B94(void);
void fn_1_E4C(void);
s32 fn_1_1110(s32 mode);
void fn_1_1464(s32 mode);
s32 fn_1_1814(void);
void fn_1_181C(void);
void fn_1_1CF0(void);
void fn_1_2D7C(void);
void fn_1_3460(void);
s32 fn_1_36E8(s32 arg0);
s32 fn_1_4C24(s32 arg0);
s32 fn_1_5444(s32 boardNo, s32 mode);
void fn_1_55A4(s32 arg0);
void fn_1_5914(s32 arg0);
void fn_1_5C98(s32 mode);
s32 fn_1_603C(void);
s32 fn_1_65A0(void);
void fn_1_67C4(void);
void fn_1_6BD4(void);

#endif
