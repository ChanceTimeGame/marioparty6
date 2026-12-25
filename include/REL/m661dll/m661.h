#ifndef _REL_M661DLL_M661_H
#define _REL_M661DLL_M661_H

#include "game/actman.h"
#include "game/audio.h"
#include "game/charman.h"
#include "game/data.h"
#include "game/frand.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/memory.h"
#include "game/mgscore.h"
#include "game/mgtimer.h"
#include "game/object.h"
#include "game/pad.h"
#include "game/printfunc.h"
#include "game/seqman.h"
#include "game/sprite.h"
#include "game/flag.h"
#include "game/gamemes.h"
#include "string.h"
#include "dolphin.h"

#include "datadir_enum.h"

/* One pad's state, copied each frame (fn_1_754). */
typedef struct M661Pad_s {
    s32 btn; /* 0x00 */
    s32 btnDown; /* 0x04 */
    u16 btnRep; /* 0x08 */
    s8 stkX; /* 0x0A */
    s8 stkY; /* 0x0B */
    s8 subStkX; /* 0x0C */
    s8 subStkY; /* 0x0D */
    u8 trigL; /* 0x0E */
    u8 trigR; /* 0x0F */
    u8 dStk; /* 0x10 */
    u8 dStkRep; /* 0x11 */
} M661_PAD; /* size 0x14 */

/* The two players (lbl_1_bss_AB0). */
typedef struct M661Player_s {
    M661_PAD pad; /* 0x00 */
    s8 playerNo; /* 0x14 */
    s8 no; /* 0x15 */
    s8 charNo; /* 0x16 */
    s8 padNo; /* 0x17 */
    s8 grpNo; /* 0x18 */
    s8 comF; /* 0x19 */
    s8 comDif; /* 0x1A */
    s8 unk1B; /* 0x1B */
    s8 unk1C; /* 0x1C */
    s32 unk20; /* 0x20 */
    u8 unk24[4]; /* 0x24 */
    s32 unk28; /* 0x28 */
    u8 unk2C[4]; /* 0x2C */
    s8 unk30; /* 0x30 */
    HuVecF pos; /* 0x34 */
    HuVecF unk40; /* 0x40 */
    HuVecF rot; /* 0x4C */
    s8 unk58; /* 0x58 */
    s16 unk5A; /* 0x5A */
    s16 unk5C; /* 0x5C */
    s16 unk5E; /* 0x5E */
    s16 unk60; /* 0x60 */
    s16 unk62; /* 0x62 */
    s16 score; /* 0x64 */
    s16 unk66; /* 0x66 */
    int comBtn; /* 0x68 */
    int comBtnDown; /* 0x6C */
    int comStkX; /* 0x70 */
    int comStkY; /* 0x74 */
    s16 comStat; /* 0x78 */
    s16 comMode; /* 0x7A */
    s16 unk7C; /* 0x7C */
    s16 comMoveMode; /* 0x7E */
    HuVecF comPos; /* 0x80 */
    HuVecF unk8C; /* 0x8C */
    float comSpeed; /* 0x98 */
    float comRadius; /* 0x9C */
    s16 unkA0; /* 0xA0 */
    s16 comRouteNo; /* 0xA2 */
    s16 comRouteSide; /* 0xA4 */
    s16 comMode2; /* 0xA6 */
    s16 unkA8; /* 0xA8 */
    s16 comPointNo; /* 0xAA */
    s16 comWaitTimer; /* 0xAC */
    s16 comStopTimer; /* 0xAE */
    s16 comHitF; /* 0xB0 */
    s16 comBallNo; /* 0xB2 */
    s16 comRouteCnt; /* 0xB4 */
    s16 comScoreMax; /* 0xB6 */
    s16 comAwayRate; /* 0xB8 */
} M661_PLAYER; /* size 0x188 */

/* Each player's motions (lbl_1_bss_DC0). */
typedef struct M661Motion_s {
    HU3D_MOTIONID motId[7]; /* 0x00 */
    s16 no; /* 0x10 */
    s16 curNo; /* 0x12 */
    float speed; /* 0x14 */
    float curSpeed; /* 0x18 */
    float time; /* 0x1C */
    float curTime; /* 0x20 */
    float maxTime; /* 0x24 */
    u32 attr; /* 0x28 */
    u32 curAttr; /* 0x2C */
    u32 attrReset; /* 0x30 */
    s32 endF; /* 0x34 */
    s16 nextF; /* 0x38 */
    s16 nextNo; /* 0x3A */
    float nextTime; /* 0x3C */
    u32 nextAttr; /* 0x40 */
    u32 nextAttrReset; /* 0x44 */
    s16 shiftMode; /* 0x48 */
    s16 shiftNo; /* 0x4A */
    u32 shiftAttr; /* 0x4C */
    float shiftStart; /* 0x50 */
    float shiftEnd; /* 0x54 */
    float shiftTime; /* 0x58 */
    float shiftMaxTime; /* 0x5C */
    u8 unk60[4]; /* 0x60 */
} M661_MOTION; /* size 0x64 */

/* The model table (lbl_1_bss_1E3C): 0-1 the players. */
typedef struct M661Model_s {
    HU3D_MODELID mdlId; /* 0x00 */
    s16 mode; /* 0x02 */
    HuVecF pos; /* 0x04 */
    HuVecF rot; /* 0x10 */
    HuVecF size; /* 0x1C */
} M661_MODEL; /* size 0x28 */

#define M661_MODEL_MAX 113

/* lbl_1_bss_10 */
typedef struct M661Unk10_s {
    s16 unk00; /* 0x00 */
    s16 unk02; /* 0x02 */
    u8 unk04[0x4C]; /* 0x04 */
} M661_UNK10; /* size 0x50 */

/* A computer player's way (lbl_1_bss_31D0): the points in order; the one after the last has wait -1. */
typedef struct M661Route_s {
    HuVecF pos[20]; /* 0x000 */
    float speed[20]; /* 0x0F0 */
    s16 wait[20]; /* 0x140 */
} M661_ROUTE; /* size 0x168 */

#define M661_ROUTE_MAX 16

/* A player's score board (lbl_1_bss_0) */
typedef struct M661Score_s {
    s16 boxId;
    MGSCORE *score;
} M661_SCORE;

/* The particle effect's work, one per particle (fn_1_3F94, fn_1_4470). */
typedef struct M661PartWork_s {
    s32 unk00; /* 0x00 */
    HuVecF unk04; /* 0x04 */
    GXColor color; /* 0x10 */
    GXColor colorEnd; /* 0x14 */
    HuVecF velMul; /* 0x18 */
    float gravity; /* 0x24 */
    float rotSpeed; /* 0x28 */
    float scaleSpeed; /* 0x2C */
    float scaleMul; /* 0x30 */
    float alphaSpeed; /* 0x34 */
    float colorSpeed; /* 0x38 */
} M661_PARTWORK; /* size 0x3C */

#define M661_PARTICLE_MAX 1

/* lbl_1_bss_2484 */
typedef struct M661Particle_s {
    HU3D_MODELID id[M661_PARTICLE_MAX]; /* 0x00 */
    s16 num[M661_PARTICLE_MAX]; /* 0x08 */
    M661_PARTWORK *work[M661_PARTICLE_MAX]; /* 0x10 */
} M661_PARTICLE; /* size 0x20 */

/* One of the nine stands (models 46-54): which of the thirteen spots it is on. */
typedef struct M661Stand_s {
    s16 spotNo; /* 0x00 */
    s16 mdlNo; /* 0x02 */
} M661_STAND; /* size 0x04 */

/* The game's shared state (lbl_1_bss_196C). */
typedef struct M661Game_s {
    u8 unk00[0x74]; /* 0x00 */
    s32 unk74; /* 0x74 */
    s32 unk78; /* 0x78 */
    u8 unk7C[0x28]; /* 0x7C */
    HuVecF areaPos[16]; /* 0xA4 */
    HuVecF areaSize; /* 0x164 */
    s16 areaNum[16]; /* 0x170 */
    float areaRate[16]; /* 0x190 */
    HuVecF sidePos[4]; /* 0x1D0 */
    HuVecF sideSize; /* 0x200 */
    s16 sideNum[4]; /* 0x20C */
    float sideRate[4]; /* 0x214 */
    HuVecF goalPos[2]; /* 0x224 */
    HuVecF goalSize; /* 0x23C */
    s16 goalNum[2]; /* 0x248 */
    float goalRate[2]; /* 0x24C */
    u8 unk254[0x44]; /* 0x254 */
} M661_GAME; /* size 0x298 */

/* The cameras (lbl_1_bss_2530). */
typedef struct M661Camera_s {
    s32 no; /* 0x00 */
    HuVecF pos; /* 0x04 */
    HuVecF rot; /* 0x10 */
    HuVecF center; /* 0x1C */
    HuVecF up; /* 0x28 */
    float zoom; /* 0x34 */
    float aspect; /* 0x38 */
    float vpX; /* 0x3C */
    float vpY; /* 0x40 */
    float vpW; /* 0x44 */
    float vpH; /* 0x48 */
    float fov; /* 0x4C */
} M661_CAMERA; /* size 0x50 */

/* size 0x50 */

typedef struct M661CameraInit_s {
    HuVecF center; /* 0x00 */
    HuVecF rot; /* 0x0C */
    float zoom; /* 0x18 */
    float aspect; /* 0x1C */
    float vpX; /* 0x20 */
    float vpY; /* 0x24 */
    float vpW; /* 0x28 */
    float vpH; /* 0x2C */
    float fov; /* 0x30 */
} M661_CAMERAINIT; /* size 0x34 */

/* size 0x34 */

typedef struct M661CameraWork_s {
    M661_CAMERA cam[4]; /* 0x000 */
    u8 unk140[8]; /* 0x140 */
} M661_CAMERAWORK; /* size 0x148 */

/* The global light (lbl_1_bss_24F4). */
typedef struct M661Light_s {
    HU3D_LIGHTID id; /* 0x00 */
    s16 pad02; /* 0x02 */
    HuVecF pos; /* 0x04 */
    HuVecF rot; /* 0x10 */
    HuVecF target; /* 0x1C */
    HuVecF dir; /* 0x28 */
    float dist; /* 0x34 */
    GXColor color; /* 0x38 */
} M661_LIGHT; /* size 0x3C */

/* The shadow camera (lbl_1_bss_24A4). */
typedef struct M661Shadow_s {
    HuVecF pos; /* 0x00 */
    HuVecF rot; /* 0x0C */
    HuVecF target; /* 0x18 */
    HuVecF unk24; /* 0x24 */
    HuVecF up; /* 0x30 */
    HuVecF unk3C; /* 0x3C */
    float dist; /* 0x48 */
    float tpLvl; /* 0x4C */
} M661_SHADOW; /* size 0x50 */

/* The players' actors (lbl_1_bss_1E8). */
typedef struct M661Actor_s {
    HU3D_MODELID colMdlId; /* 0x00 */
    MGPLAYER *player[2]; /* 0x04 */
} M661_ACTOR; /* size 0x0C */

/* The fifteen torches (lbl_1_bss_458): 0-1 the players', 2-10 models 46-54, 11-14 the corners. */
typedef struct M661Torch_s {
    u8 unk00[4]; /* 0x00 */
    s16 lightId; /* 0x04 */
    s16 mdlId; /* 0x06 */
    s16 mdlNo; /* 0x08 */
    s16 lightNo; /* 0x0A */
    HuVecF pos; /* 0x0C */
    HuVecF ofs; /* 0x18 */
    HuVecF unk24; /* 0x24 */
    HuVecF dir; /* 0x30 */
    GXColor color; /* 0x3C */
    float dist; /* 0x40 */
    float power; /* 0x44 */
    float powerSpeed; /* 0x48 */
    s16 onF; /* 0x4C */
    s16 timer; /* 0x4E */
    HuVecF firePos; /* 0x50 */
} M661_TORCH; /* size 0x5C */

#define M661_TORCH_MAX 15

/* Which sides of the walls (models 55-78) stop a player, in each of the two layouts (lbl_1_bss_398): -1 is open. */
typedef struct M661Wall_s {
    s8 side[4]; /* 0x00 */
} M661_WALL; /* size 0x04 */

#define M661_WALL_MAX 24

/* The score boards' sprites (lbl_1_bss_0): 0-9 and 10-19 a side's digits, 20-21 the boxes. */
typedef struct M661Unk0_s {
    s16 unk00; /* 0x00 */
    s16 unk02; /* 0x02 */
    s16 unk04; /* 0x04 */
    u8 unk06[6]; /* 0x06 */
    HuVec2f pos; /* 0x0C */
    s16 unk14; /* 0x14 */
    s16 unk16; /* 0x16 */
    float unk18; /* 0x18 */
    GXColor color; /* 0x1C */
    float tpLvl; /* 0x20 */
    s16 unk24; /* 0x24 */
    s16 unk26; /* 0x26 */
} M661_UNK0; /* size 0x28 */

/* The score boards' sprite groups (lbl_1_bss_370). */
typedef struct M661Unk370_s {
    s16 grpId; /* 0x00 */
    HuVec2f pos; /* 0x04 */
    HuVec2f scale; /* 0x0C */
} M661_UNK370; /* size 0x14 */

/* The ways around the walls (lbl_1_bss_38F0): models 55-78, four sides each. */
typedef struct M661Detour_s {
    s16 side; /* 0x00 */
    s16 num; /* 0x02 */
    HuVecF dir[2]; /* 0x04 */
    HuVecF pos[2]; /* 0x1C */
} M661_DETOUR; /* size 0x34 */

typedef struct M661DetourWall_s {
    s16 unk00; /* 0x00 */
    M661_DETOUR detour[4]; /* 0x04 */
} M661_DETOURWALL; /* size 0xD4 */

#define M661_DETOURWALL_MAX 24

float fn_1_3D04(float max);

/* com.c (0xC8D4-) */
void fn_1_C8D4(void);
void fn_1_20D74(void);
s16 fn_1_20E50(M661_PLAYER *player, s16 stopF);
s16 fn_1_20F90(M661_PLAYER *player);
s16 fn_1_21F24(M661_PLAYER *player, s16 nearF);
s16 fn_1_22C70(M661_PLAYER *player);
void fn_1_23248(void);
void fn_1_238E0(M661_PLAYER *player);
void fn_1_243E8(M661_PLAYER *player);
s16 fn_1_24470(HuVecF pos);

/* score.c (0x249A8-) */
void fn_1_249A8(void);

extern M661_ROUTE lbl_1_bss_31D0[M661_ROUTE_MAX][2];
extern M661_MODEL lbl_1_bss_1E3C[M661_MODEL_MAX];
extern M661_PLAYER lbl_1_bss_1C04[2];
extern M661_GAME lbl_1_bss_196C;
extern M661_ACTOR lbl_1_bss_1960;
extern M661_UNK10 lbl_1_bss_10[78];
extern M661_SCORE lbl_1_bss_0[2];

#endif
