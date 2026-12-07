#ifndef _REL_M640DLL_M640_H
#define _REL_M640DLL_M640_H

#include "game/audio.h"
#include "game/charman.h"
#include "game/data.h"
#include "game/flag.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/memory.h"
#include "game/object.h"
#include "game/pad.h"
#include "game/seqman.h"
#include "string.h"
#include "dolphin.h"

#include "datadir_enum.h"

/* frandmod is called unprototyped: game/frand.h stays out of this REL */

typedef struct M640MotData_s {
    u32 dataNum; /* 0x00 */
    u32 attr; /* 0x04 */
} M640_MOTDATA; /* size 0x08 */

typedef struct M640Work_s {
    s16 mode; /* 0x00 */
    s16 time; /* 0x02 */
    float camTime; /* 0x04 */
    s16 winnerNum; /* 0x08 */
    s16 winTeam; /* 0x0A */
    s16 jackpotF; /* 0x0C */
    s16 unkE; /* 0x0E */
    s32 streamNo; /* 0x10 */
} M640_WORK; /* size 0x14 */

typedef struct M640Player_s {
    HU3D_MODELID model; /* 0x00 */
    HU3D_MOTIONID motId[5]; /* 0x02 */
    s16 playerNo; /* 0x0C */
    s16 charNo; /* 0x0E */
    s16 team; /* 0x10 */
    s16 slot; /* 0x12 */
    s16 padNo; /* 0x14 */
    s16 comDif; /* 0x16 */
    s16 unk18; /* 0x18 */
    s16 unk1A; /* 0x1A */
    s16 unk1C; /* 0x1C */
    HU3D_MODELID model1E; /* 0x1E */
    HU3D_MODELID model20; /* 0x20 */
    s32 unk24; /* 0x24 */
    s32 unk28; /* 0x28 */
    HU3D_MODELID model2C; /* 0x2C */
    float unk30; /* 0x30 */
    s16 unk34; /* 0x34 */
    s16 unk36; /* 0x36 */
    s16 unk38; /* 0x38 */
    s16 unk3A; /* 0x3A */
} M640_PLAYER; /* size 0x3C */

typedef struct M640Team_s {
    HU3D_MODELID modelBase; /* 0x00 */
    HU3D_MODELID model2; /* 0x02 */
    HU3D_MODELID model4; /* 0x04 */
    HU3D_MODELID model6; /* 0x06 */
    HU3D_MODELID model8; /* 0x08 */
    HU3D_MODELID modelA; /* 0x0A */
    HU3D_MODELID itemModel[4]; /* 0x0C */
    HU3D_MODELID itemModel2[4]; /* 0x14 */
    HU3D_MODELID model1C; /* 0x1C */
    s16 unk1E; /* 0x1E */
    M640_PLAYER *player[2]; /* 0x20 */
    s16 reel[4]; /* 0x28 */
    s16 unk30; /* 0x30 */
    s16 unk32; /* 0x32 */
    s16 unk34[2]; /* 0x34 */
} M640_TEAM; /* size 0x38 (GameCube) */

typedef struct M640Item_s {
    HuVecF unk0; /* 0x00 */
    float unkC; /* 0x0C */
    HU3D_MODELID model; /* 0x10 */
    HU3D_MOTIONID motId[2]; /* 0x12 */
    HU3D_MOTIONID unk16[4]; /* 0x16 */
    s16 unk1E; /* 0x1E */
    s16 unk20; /* 0x20 */
    s16 unk22; /* 0x22 */
    s16 unk24; /* 0x24 */
} M640_ITEM; /* size 0x28 */

extern M640_TEAM lbl_1_bss_4FC[2];
extern M640_WORK lbl_1_bss_4E8;
extern M640_PLAYER lbl_1_bss_3F8[4];
extern M640_ITEM lbl_1_bss_C[12][2];
extern OMOBJMAN *lbl_1_bss_4;
extern s32 lbl_1_bss_0;

extern M640_MOTDATA lbl_1_data_44[5];

void ObjectSetup(void);
void fn_1_F0(s16 mode, s16 frameNo);
void fn_1_114(s16 mode, s16 frameNo);
void fn_1_13C(s16 mode, s16 frameNo);
void fn_1_170(s16 mode, s16 frameNo);
void fn_1_1B8(s16 mode, s16 frameNo);
void fn_1_220(s16 mode, s16 frameNo);
void fn_1_240(s16 mode, s16 frameNo);
void fn_1_268(s16 mode, s16 frameNo);
void fn_1_26C(s16 mode, s16 frameNo);
void fn_1_270(s16 frameNo);
void fn_1_60C(void);
void fn_1_868(s16 frameNo);
void fn_1_86C(void);
void fn_1_8D4(void);
s32 fn_1_BEC(void);
s16 fn_1_EC8(void);
s16 fn_1_112C(s16 time);
void fn_1_15C8(void);
s32 fn_1_1C48(s16 time);
void fn_1_26B8(s16 playerNo, s16 motNo);
void fn_1_2820(void);
s16 fn_1_2FF8(void);
void fn_1_3090(void);

void fn_1_351C(s16 team, s16 slot);
void fn_1_355C(void);
void fn_1_4CD8(void);
void fn_1_519C(s16 team, s16 slot);
void fn_1_5A28(void);
void fn_1_5DF0(void);

#endif
