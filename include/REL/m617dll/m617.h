#ifndef _REL_M617DLL_M617_H
#define _REL_M617DLL_M617_H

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
typedef struct M617Pad_s {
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
} M617_PAD; /* size 0x14 */

/* The two players (lbl_1_bss_AB0). */
typedef struct M617Player_s {
    M617_PAD pad; /* 0x00 */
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
    u8 unk64[4]; /* 0x64 */
    char *itemHook; /* 0x68 */
    HuVecF torchPos; /* 0x6C */
    HuVecF torchPosPrev; /* 0x78 */
    HuVecF torchVel; /* 0x84 */
    s16 moveMode; /* 0x90 */
    float powerMax[3]; /* 0x94 */
    float powerMin[3]; /* 0xA0 */
    float scaleMax[3]; /* 0xAC */
    float scaleMin[3]; /* 0xB8 */
    float unkC4; /* 0xC4 */
    s16 score; /* 0xC8 */
    float torchDist; /* 0xCC */
    float torchAngle; /* 0xD0 */
    float torchY; /* 0xD4 */
    int comBtn; /* 0xD8 */
    int comBtnDown; /* 0xDC */
    int comStkX; /* 0xE0 */
    int comStkY; /* 0xE4 */
    s16 comStat; /* 0xE8 */
    s16 comMode; /* 0xEA */
    s16 comPickMode; /* 0xEC */
    s16 comDetourMode; /* 0xEE */
    s16 comTurnF; /* 0xF0 */
    s16 comDetourWait; /* 0xF2 */
    s16 comTurnStop; /* 0xF4 */
    s16 comModeTimer; /* 0xF6 */
    s16 comTurnTimer; /* 0xF8 */
    s16 comMoveMode; /* 0xFA */
    HuVecF comPos; /* 0xFC */
    HuVecF comOfs; /* 0x108 */
    float comSpeed; /* 0x114 */
    float comRadius; /* 0x118 */
    s16 comOfsF; /* 0x11C */
    s16 comGoalNo; /* 0x11E */
    s16 hitNo[2]; /* 0x120 */
    s16 hitNoPrev[2]; /* 0x124 */
    s16 hitSide[2]; /* 0x128 */
    s16 hitSidePrev[2]; /* 0x12C */
    HuVecF hitNormal[2]; /* 0x130 */
    s16 comDetourWall; /* 0x148 */
    s16 comDetourSide; /* 0x14A */
    s16 comDetourNo; /* 0x14C */
    float comTurnAngle; /* 0x150 */
    HuVecF comTurnPos; /* 0x154 */
    s16 cornerTimer; /* 0x160 */
    s16 comDetourStop; /* 0x162 */
    s16 standNo; /* 0x164 */
    s16 standNoPrev; /* 0x166 */
    s16 standTimer; /* 0x168 */
    s16 comWaitRate; /* 0x16A */
    s16 comWaitTime; /* 0x16C */
    s16 comRetryMax; /* 0x16E */
    s16 comForceF; /* 0x170 */
    s16 comStealRate; /* 0x172 */
    s16 comFastRate; /* 0x174 */
    float comRange[3]; /* 0x178 */
    s16 comTimeMax; /* 0x184 */
    s16 comTime; /* 0x186 */
} M617_PLAYER; /* size 0x188 */

/* Each player's motions (lbl_1_bss_DC0). */
typedef struct M617Motion_s {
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
} M617_MOTION; /* size 0x64 */

/* The model table (lbl_1_bss_60C): 0-1 the players. */
typedef struct M617Model_s {
    HU3D_MODELID mdlId; /* 0x00 */
    s16 mode; /* 0x02 */
    s16 unk04; /* 0x04 */
    s16 unk06; /* 0x06 */
    HuVecF pos; /* 0x08 */
    HuVecF unk14; /* 0x14 */
    HuVecF rot; /* 0x20 */
    HuVecF size; /* 0x2C */
    HuVecF normal[4]; /* 0x38 */
    float scaleSpeed; /* 0x68 */
} M617_MODEL; /* size 0x6C */

#define M617_MODEL_MAX 96

/* The particle effect's work, one per particle (fn_1_3F94, fn_1_4470). */
typedef struct M617PartWork_s {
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
} M617_PARTWORK; /* size 0x3C */

#define M617_PARTICLE_MAX 1

/* lbl_1_bss_2484 */
typedef struct M617Particle_s {
    HU3D_MODELID id[M617_PARTICLE_MAX]; /* 0x00 */
    s16 num[M617_PARTICLE_MAX]; /* 0x08 */
    M617_PARTWORK *work[M617_PARTICLE_MAX]; /* 0x10 */
} M617_PARTICLE; /* size 0x20 */

/* One of the nine stands (models 46-54): which of the thirteen spots it is on. */
typedef struct M617Stand_s {
    s16 spotNo; /* 0x00 */
    s16 mdlNo; /* 0x02 */
} M617_STAND; /* size 0x04 */

/* The game's shared state (lbl_1_bss_9C8). */
typedef struct M617Game_s {
    u8 unk00[8]; /* 0x00 */
    s16 unk08; /* 0x08 */
    s16 unk0A; /* 0x0A */
    s16 unk0C; /* 0x0C */
    s16 unk0E; /* 0x0E */
    s16 unk10; /* 0x10 */
    M617_PAD pad[4]; /* 0x14 */
    MGTIMER *timer; /* 0x64 */
    s32 timerNo; /* 0x68 */
    s16 unk6C; /* 0x6C */
    s16 time; /* 0x6E */
    s16 objNo; /* 0x70 */
    float unk74; /* 0x74 */
    s16 unk78; /* 0x78 */
    float unk7C; /* 0x7C */
    M617_STAND stand[9]; /* 0x80 */
    u8 unkA4[4]; /* 0xA4 */
    s32 bgmNo; /* 0xA8 */
    s32 bgmId; /* 0xAC */
    s32 jingleNo; /* 0xB0 */
    s32 jingleId; /* 0xB4 */
    u8 unkB8[4]; /* 0xB8 */
    s32 seNo[3]; /* 0xBC */
    s16 seF[3]; /* 0xC8 */
    s16 panMin; /* 0xCE */
    s16 panMax; /* 0xD0 */
    float panPosMin; /* 0xD4 */
    float panPosMax; /* 0xD8 */
    s16 volMin; /* 0xDC */
    s16 volMax; /* 0xDE */
    float volPosMin; /* 0xE0 */
    float volPosMax; /* 0xE4 */
} M617_GAME; /* size 0xE8 */

/* The cameras (lbl_1_bss_2530). */
typedef struct M617Camera_s {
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
} M617_CAMERA; /* size 0x50 */

/* size 0x50 */

typedef struct M617CameraInit_s {
    HuVecF center; /* 0x00 */
    HuVecF rot; /* 0x0C */
    float zoom; /* 0x18 */
    float aspect; /* 0x1C */
    float vpX; /* 0x20 */
    float vpY; /* 0x24 */
    float vpW; /* 0x28 */
    float vpH; /* 0x2C */
    float fov; /* 0x30 */
} M617_CAMERAINIT; /* size 0x34 */

/* size 0x34 */

typedef struct M617CameraWork_s {
    M617_CAMERA cam[4]; /* 0x000 */
    u8 unk140[8]; /* 0x140 */
} M617_CAMERAWORK; /* size 0x148 */

/* The global light (lbl_1_bss_24F4). */
typedef struct M617Light_s {
    HU3D_LIGHTID id; /* 0x00 */
    s16 pad02; /* 0x02 */
    HuVecF pos; /* 0x04 */
    HuVecF rot; /* 0x10 */
    HuVecF target; /* 0x1C */
    HuVecF dir; /* 0x28 */
    float dist; /* 0x34 */
    GXColor color; /* 0x38 */
} M617_LIGHT; /* size 0x3C */

/* The shadow camera (lbl_1_bss_24A4). */
typedef struct M617Shadow_s {
    HuVecF pos; /* 0x00 */
    HuVecF rot; /* 0x0C */
    HuVecF target; /* 0x18 */
    HuVecF unk24; /* 0x24 */
    HuVecF up; /* 0x30 */
    HuVecF unk3C; /* 0x3C */
    float dist; /* 0x48 */
    float tpLvl; /* 0x4C */
} M617_SHADOW; /* size 0x50 */

/* The players' actors (lbl_1_bss_1E8). */
typedef struct M617Actor_s {
    HU3D_MODELID colMdlId; /* 0x00 */
    MGPLAYER *player[2]; /* 0x04 */
} M617_ACTOR; /* size 0x0C */

/* The fifteen torches (lbl_1_bss_458): 0-1 the players', 2-10 models 46-54, 11-14 the corners. */
typedef struct M617Torch_s {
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
} M617_TORCH; /* size 0x5C */

#define M617_TORCH_MAX 15

/* Which sides of the walls (models 55-78) stop a player, in each of the two layouts (lbl_1_bss_398): -1 is open. */
typedef struct M617Wall_s {
    s8 side[4]; /* 0x00 */
} M617_WALL; /* size 0x04 */

#define M617_WALL_MAX 24

/* The score boards' sprites (lbl_1_bss_0): 0-9 and 10-19 a side's digits, 20-21 the boxes. */
typedef struct M617Unk0_s {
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
} M617_UNK0; /* size 0x28 */

/* The score boards' sprite groups (lbl_1_bss_370). */
typedef struct M617Unk370_s {
    s16 grpId; /* 0x00 */
    HuVec2f pos; /* 0x04 */
    HuVec2f scale; /* 0x0C */
} M617_UNK370; /* size 0x14 */

/* The ways around the walls (lbl_1_bss_38F0): models 55-78, four sides each. */
typedef struct M617Detour_s {
    s16 side; /* 0x00 */
    s16 num; /* 0x02 */
    HuVecF dir[2]; /* 0x04 */
    HuVecF pos[2]; /* 0x1C */
} M617_DETOUR; /* size 0x34 */

typedef struct M617DetourWall_s {
    s16 unk00; /* 0x00 */
    M617_DETOUR detour[4]; /* 0x04 */
} M617_DETOURWALL; /* size 0xD4 */

#define M617_DETOURWALL_MAX 24

/* m617.c (0x0-) */
void ObjectSetup(void);
void fn_1_118(s16 mode, s16 frameNo);
void fn_1_280(s16 mode, s16 frameNo);
void fn_1_2AC(s16 mode, s16 frameNo);
void fn_1_2D8(s16 mode, s16 frameNo);
void fn_1_304(s16 mode, s16 frameNo);
void fn_1_330(s16 mode, s16 frameNo);
void fn_1_35C(s16 mode, s16 frameNo);
void fn_1_388(s16 mode, s16 frameNo);
void fn_1_3B4(s16 mode, s16 frameNo);
void fn_1_3E0(OMOBJ *obj);
void fn_1_3E4(void);
void fn_1_730(void);
void fn_1_CF0(void);
void fn_1_ECC(void);
void fn_1_FBC(void);
void fn_1_1780(s16 no);
void fn_1_1C30(s16 no);
void fn_1_1C64(void);
void fn_1_1E38(void);
void fn_1_20A4(void);
void fn_1_21B4(void);
void fn_1_24D8(void);
void fn_1_2B48(void);
s16 fn_1_2E94(float *value, float div, float start, float end);
MGTIMER *fn_1_2FB4(int type, int maxTime, int endTime, float x, float y);
void fn_1_3028(MGTIMER *timer);
BOOL fn_1_3054(MGTIMER *timer);
void fn_1_307C(MGTIMER *timer);
void fn_1_30B4(s16 padNo, s16 min, s16 max);
void fn_1_33C0(s16 padNo, s16 no);
s16 fn_1_3BB8(s16 mdlId, s16 lightId);
s16 fn_1_3CD0(s16 mdlId, s16 lightId);
float fn_1_3D68(float max);
void fn_1_3DE0(void);
void fn_1_4070(HuVecF *pos);
void fn_1_435C(s16 no, HuVecF *pos);
s16 fn_1_463C(s16 no, s16 parManId, HuVecF pos, HuVecF vel, float scale, s16 time, M617_PARTWORK *work);
void fn_1_484C(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx);
void fn_1_4DB0(M617_PLAYER *player, s16 type);
void fn_1_51B4(void);
void fn_1_52F8(void);
void fn_1_535C(void);
void fn_1_53AC(s16 bgmF, s16 speed);
void fn_1_5458(s16 bgmF);
void fn_1_54B8(s16 no, s16 type, HuVecF *pos);
void fn_1_58DC(s16 no, s16 pan);
void fn_1_596C(s16 no, s16 pitch);
void fn_1_59FC(s16 no, s16 vol);
void fn_1_5A8C(s16 no);
void fn_1_5B54(s16 no);
void fn_1_5C1C(void);

/* game.c (0x5C3C-): fn_1_5C3C (s32) is called unprototyped by m617.c: not declared here */
void fn_1_5DB4(void);
s16 fn_1_5DE8(void);
void fn_1_5FC0(void);
void fn_1_6DEC(void);
void fn_1_7048(void);
int fn_1_780C(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b);
void fn_1_788C(MGACTOR *actor, int param);
void fn_1_78C0(void);

/* stage.c (0x93D0-): fn_1_A3BC and fn_1_A3FC (s16) are called unprototyped by m617.c: not declared here */
s32 fn_1_93D0(void);
void fn_1_A438(void);
void fn_1_AA84(void);
void fn_1_BA64(void);
s32 fn_1_CCB4(void);

/* end.c (0xD3CC-): the hooks (s32, fn_1_D424 s16) are called unprototyped by m617.c: not declared here */

/* com.c (0xE1F0-) */
void fn_1_E1F0(void);
void fn_1_16898(void);
s16 fn_1_16990(M617_PLAYER *player, s16 stopF);
s16 fn_1_16AD0(M617_PLAYER *player);
s16 fn_1_16CC0(M617_PLAYER *player);
s16 fn_1_16F88(M617_PLAYER *player);
s16 fn_1_17538(M617_PLAYER *player);
s16 fn_1_180E8(M617_PLAYER *player);
void fn_1_1817C(M617_PLAYER *player);

/* score.c (0x187C8-) */
void fn_1_187C8(void);
void fn_1_18BD4(void);

extern s32 lbl_1_data_118[51];

extern M617_DETOURWALL lbl_1_bss_38F0[M617_DETOURWALL_MAX];
extern OMOBJMAN *lbl_1_bss_38E4;
extern M617_CAMERAWORK lbl_1_bss_379C;
extern M617_LIGHT lbl_1_bss_3760;
extern M617_SHADOW lbl_1_bss_3710;
extern M617_PARTICLE lbl_1_bss_3708;
extern M617_MODEL lbl_1_bss_E88[M617_MODEL_MAX];
extern M617_MOTION lbl_1_bss_DC0[2];
extern M617_PLAYER lbl_1_bss_AB0[2];
extern M617_GAME lbl_1_bss_9C8;
extern M617_ACTOR lbl_1_bss_9BC;
extern M617_UNK370 lbl_1_bss_370[2];
extern M617_UNK0 lbl_1_bss_0[22];
extern M617_TORCH lbl_1_bss_458[M617_TORCH_MAX];
extern M617_WALL lbl_1_bss_398[M617_WALL_MAX][2];

/* Start a motion shift (M617_MOTION.shift*). */
#define M617_MOTSET(no, mot, start, shift, attr, attrReset_) \
    lbl_1_bss_DC0[no].shiftMode = 1;                         \
    lbl_1_bss_DC0[no].shiftNo = mot;                         \
    lbl_1_bss_DC0[no].shiftStart = start;                    \
    lbl_1_bss_DC0[no].shiftEnd = shift;                    \
    lbl_1_bss_DC0[no].shiftAttr = attr;                      \
    lbl_1_bss_DC0[no].attrReset = attrReset_

#endif
