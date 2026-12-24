#ifndef _REL_M660DLL_M660_H
#define _REL_M660DLL_M660_H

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
typedef struct M660Pad_s {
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
} M660_PAD; /* size 0x14 */

/* The two players (lbl_1_bss_2DC). */
typedef struct M660Player_s {
    M660_PAD pad; /* 0x00 */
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
    u8 unk24[12]; /* 0x24 */
    s8 unk30; /* 0x30 */
    s8 unk31; /* 0x31 */
    HuVecF pos; /* 0x34 */
    HuVecF unk40; /* 0x40 */
    HuVecF rot; /* 0x4C */
    s8 unk58; /* 0x58 */
    s16 unk5A; /* 0x5A */
    s16 unk5C; /* 0x5C */
    s16 unk5E; /* 0x5E */
    s16 unk60; /* 0x60 */
    s16 unk62; /* 0x62 */
    HuVecF unk64; /* 0x64 */
    s16 unk70; /* 0x70 */
    int comBtn; /* 0x74 */
    int comBtnDown; /* 0x78 */
    int comStkX; /* 0x7C */
    int comStkY; /* 0x80 */
    s16 comStat; /* 0x84 */
    s16 comMode; /* 0x86 */
    s16 comDetourMode; /* 0x88 */
    s16 comSwapMode; /* 0x8A */
    s16 comDetourTimer; /* 0x8C */
    s16 unk8E; /* 0x8E */
    s16 comWait; /* 0x90 */
    s16 comMoveMode; /* 0x92 */
    HuVecF comPos; /* 0x94 */
    HuVecF comChasePos; /* 0xA0 */
    float comSpeed; /* 0xAC */
    float comRadius; /* 0xB0 */
    HuVecF comStart; /* 0xB4 */
    u8 unkC0[4]; /* 0xC0 */
    float comAngle; /* 0xC4 */
    float comAngleOfs; /* 0xC8 */
    float comAngleStart; /* 0xCC */
    float comDist; /* 0xD0 */
    HuVecF comGoal; /* 0xD4 */
    s16 unkE0; /* 0xE0 */
    s16 unkE2; /* 0xE2 */
    s16 unkE4; /* 0xE4 */
    s16 hitNo[2]; /* 0xE6 */
    s16 hitNoPrev[2]; /* 0xEA */
    s16 hitSide[2]; /* 0xEE */
    s16 hitSidePrev[2]; /* 0xF2 */
    HuVecF hitNormal[2]; /* 0xF8 */
    s16 comDetourWall; /* 0x110 */
    s16 comDetourSide; /* 0x112 */
    s16 comDetourNo; /* 0x114 */
    u8 unk116[0x12]; /* 0x116 */
    s16 comDetourStop; /* 0x128 */
    s16 comNode; /* 0x12A */
    s16 comCenterF; /* 0x12C */
    s16 comNodeRate; /* 0x12E */
    s16 comRandRate; /* 0x130 */
    s16 comTimer; /* 0x132 */
} M660_PLAYER; /* size 0x134 */

/* Each player's motions (lbl_1_bss_544). */
typedef struct M660Motion_s {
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
} M660_MOTION; /* size 0x64 */

/* The model table (lbl_1_bss_60C): 0-1 the players. */
typedef struct M660Model_s {
    HU3D_MODELID mdlId; /* 0x00 */
    s16 unk02; /* 0x02 */
    s16 unk04; /* 0x04 */
    s16 unk06; /* 0x06 */
    HuVecF pos; /* 0x08 */
    HuVecF unk14; /* 0x14 */
    HuVecF rot; /* 0x20 */
    HuVecF size; /* 0x2C */
    HuVecF normal[4]; /* 0x38 */
} M660_MODEL; /* size 0x68 */

#define M660_MODEL_MAX 75

/* Pan (by x) and volume (by z) of a sound from where it is (fn_1_601C, fn_1_67D4). */
typedef struct M660Sound_s {
    s16 min; /* 0x00 */
    s16 max; /* 0x02 */
    float posMin; /* 0x04 */
    float posMax; /* 0x08 */
} M660_SOUND; /* size 0x0C */

/* The particle effect's work, one per particle (fn_1_3F94, fn_1_4470). */
typedef struct M660PartWork_s {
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
} M660_PARTWORK; /* size 0x3C */

#define M660_PARTICLE_MAX 4

/* lbl_1_bss_2484 */
typedef struct M660Particle_s {
    HU3D_MODELID id[M660_PARTICLE_MAX]; /* 0x00 */
    s16 num[M660_PARTICLE_MAX]; /* 0x08 */
    M660_PARTWORK *work[M660_PARTICLE_MAX]; /* 0x10 */
} M660_PARTICLE; /* size 0x20 */

/* The game's shared state (lbl_1_bss_1F4). */
typedef struct M660Game_s {
    u8 unk00[8]; /* 0x00 */
    s16 unk08; /* 0x08 */
    s16 unk0A; /* 0x0A */
    s16 unk0C; /* 0x0C */
    s16 unk0E; /* 0x0E */
    s16 unk10; /* 0x10 */
    s16 unk12; /* 0x12 */
    s16 unk14; /* 0x14 */
    s16 unk16; /* 0x16 */
    M660_PAD pad[4]; /* 0x18 */
    MGTIMER *timer; /* 0x68 */
    u8 unk6C[4]; /* 0x6C */
    s16 time; /* 0x70 */
    s16 unk72; /* 0x72 */
    u8 unk74[4]; /* 0x74 */
    float unk78; /* 0x78 */
    float unk7C; /* 0x7C */
    float unk80; /* 0x80 */
    s16 unk84; /* 0x84 */
    s16 unk86; /* 0x86 */
    s16 unk88[10]; /* 0x88 */
    s16 unk9C; /* 0x9C */
    s16 unk9E; /* 0x9E */
    s16 unkA0; /* 0xA0 */
    s32 bgmNo; /* 0xA4 */
    s32 bgmId; /* 0xA8 */
    s32 jingleNo; /* 0xAC */
    s32 jingleId; /* 0xB0 */
    u8 unkB4[4]; /* 0xB4 */
    s32 seNo[4]; /* 0xB8 */
    s16 seF[4]; /* 0xC8 */
    M660_SOUND sound[2]; /* 0xD0 */
} M660_GAME; /* size 0xE8 */

/* The cameras (lbl_1_bss_2530). */
typedef struct M660Camera_s {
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
} M660_CAMERA; /* size 0x50 */

/* size 0x50 */

typedef struct M660CameraInit_s {
    HuVecF center; /* 0x00 */
    HuVecF rot; /* 0x0C */
    float zoom; /* 0x18 */
    float aspect; /* 0x1C */
    float vpX; /* 0x20 */
    float vpY; /* 0x24 */
    float vpW; /* 0x28 */
    float vpH; /* 0x2C */
    float fov; /* 0x30 */
} M660_CAMERAINIT; /* size 0x34 */

/* size 0x34 */

typedef struct M660CameraWork_s {
    M660_CAMERA cam[4]; /* 0x000 */
    u8 unk140[8]; /* 0x140 */
} M660_CAMERAWORK; /* size 0x148 */

/* The global light (lbl_1_bss_24F4). */
typedef struct M660Light_s {
    HU3D_LIGHTID id; /* 0x00 */
    s16 pad02; /* 0x02 */
    HuVecF pos; /* 0x04 */
    HuVecF rot; /* 0x10 */
    HuVecF target; /* 0x1C */
    HuVecF dir; /* 0x28 */
    float dist; /* 0x34 */
    GXColor color; /* 0x38 */
} M660_LIGHT; /* size 0x3C */

/* The shadow camera (lbl_1_bss_24A4). */
typedef struct M660Shadow_s {
    HuVecF pos; /* 0x00 */
    HuVecF rot; /* 0x0C */
    HuVecF target; /* 0x18 */
    HuVecF unk24; /* 0x24 */
    HuVecF up; /* 0x30 */
    HuVecF unk3C; /* 0x3C */
    float dist; /* 0x48 */
    float tpLvl; /* 0x4C */
} M660_SHADOW; /* size 0x50 */

/* The players' actors (lbl_1_bss_1E8). */
typedef struct M660Actor_s {
    HU3D_MODELID colMdlId; /* 0x00 */
    MGPLAYER *player[2]; /* 0x04 */
} M660_ACTOR; /* size 0x0C */

/* The nine moving hazards (lbl_1_bss_80): models 45, 54 (its fire) and 63 (its shadow) on. */
typedef struct M660Bomb_s {
    s16 mode; /* 0x00 */
    s16 unk02; /* 0x02 */
    s16 timer; /* 0x04 */
    s16 route; /* 0x06 */
    s16 type; /* 0x08 */
    s16 mdlB; /* 0x0A */
    s16 mdlC; /* 0x0C */
    HuVecF vel; /* 0x10 */
    float speed; /* 0x1C */
    float unk20; /* 0x20 */
    float time; /* 0x24 */
} M660_BOMB; /* size 0x28 */

/* Which sides of an obstacle stop a player (lbl_1_bss_0): -1 is open. */
typedef struct M660Wall_s {
    s8 side[4]; /* 0x00 */
} M660_WALL; /* size 0x04 */

#define M660_WALL_MAX 14

/* A route across the stage (lbl_1_data_100): the two ends and the angle from each. */
typedef struct M660Route_s {
    HuVecF pos[2]; /* 0x00 */
    float angle[2]; /* 0x18 */
} M660_ROUTE; /* size 0x20 */

/* The trail effect of each hazard type (fn_1_42E0). */
typedef struct M660Trail_s {
    s16 num; /* 0x00 */
    s16 alpha; /* 0x02 */
    float alphaSpeed; /* 0x04 */
    float ofs; /* 0x08 */
    float radius; /* 0x0C */
    float y; /* 0x10 */
    float scale; /* 0x14 */
    s16 alpha2; /* 0x18 */
    float ofs2; /* 0x1C */
    float width; /* 0x20 */
    float radius2; /* 0x24 */
    float scale2; /* 0x28 */
} M660_TRAIL; /* size 0x2C */

/* The point light of model 3 (lbl_1_bss_38). */
typedef struct M660PointLight_s {
    s16 unk00; /* 0x00 */
    s16 unk02; /* 0x02 */
    s16 id; /* 0x04 */
    HU3D_MODELID mdlId; /* 0x06 */
    s16 unk08; /* 0x08 */
    HU3D_LIGHTID lightId; /* 0x0A */
    HuVecF pos; /* 0x0C */
    HuVecF unk18; /* 0x18 */
    HuVecF rot; /* 0x24 */
    HuVecF dir; /* 0x30 */
    GXColor color; /* 0x3C */
    float dist; /* 0x40 */
    float unk44; /* 0x44 */
} M660_POINTLIGHT; /* size 0x48 */

/* One point of the players' grid (lbl_1_bss_2688). */
typedef struct M660Node_s {
    s16 flag; /* 0x00 */
    HuVecF pos; /* 0x04 */
} M660_NODE; /* size 0x10 */

#define M660_NODE_MAX 256

/* The grid (lbl_1_bss_3688). */
typedef struct M660Grid_s {
    s16 num; /* 0x00 */
    s16 numX; /* 0x02 */
    s16 numZ; /* 0x04 */
    HuVecF min; /* 0x08 */
    HuVecF max; /* 0x14 */
    HuVecF size; /* 0x20 */
    float radius; /* 0x2C */
} M660_GRID; /* size 0x30 */

/* The ways around the walls (lbl_1_bss_36B8): models 31-44, four sides each. */
typedef struct M660Detour_s {
    s16 side; /* 0x00 */
    s16 num; /* 0x02 */
    HuVecF dir[2]; /* 0x04 */
    HuVecF pos[2]; /* 0x1C */
} M660_DETOUR; /* size 0x34 */

typedef struct M660DetourWall_s {
    s16 unk00; /* 0x00 */
    M660_DETOUR detour[4]; /* 0x04 */
} M660_DETOURWALL; /* size 0xD4 */

/* m660.c (0x0-) */
void ObjectSetup(void);
void fn_1_118(s16 mode, s16 frameNo);
void fn_1_26C(s16 mode, s16 frameNo);
void fn_1_298(s16 mode, s16 frameNo);
void fn_1_2C4(s16 mode, s16 frameNo);
void fn_1_2F0(s16 mode, s16 frameNo);
void fn_1_31C(s16 mode, s16 frameNo);
void fn_1_348(s16 mode, s16 frameNo);
void fn_1_374(s16 mode, s16 frameNo);
void fn_1_3A0(s16 mode, s16 frameNo);
void fn_1_3CC(OMOBJ *obj);
void fn_1_3D0(void);
void fn_1_71C(void);
void fn_1_CDC(void);
void fn_1_EB8(void);
void fn_1_FA8(void);
void fn_1_176C(s16 no);
void fn_1_1C1C(s16 no);
void fn_1_1C50(void);
void fn_1_1E24(void);
void fn_1_2090(void);
void fn_1_21A0(void);
void fn_1_24C4(void);
void fn_1_2B34(void);
s16 fn_1_2E80(float *value, float div, float start, float end);
MGTIMER *fn_1_2FA0(int type, int maxTime, int endTime, float x, float y);
void fn_1_3014(MGTIMER *timer);
BOOL fn_1_3040(MGTIMER *timer);
void fn_1_3068(MGTIMER *timer);
void fn_1_30A0(s16 padNo, s16 min, s16 max);
void fn_1_3338(s16 padNo, s16 no);
s16 fn_1_3AA4(s16 mdlId, s16 lightId);
s16 fn_1_3BBC(s16 mdlId, s16 lightId);
float fn_1_3C54(float max);
void fn_1_3CCC(void);
void fn_1_4004(HuVecF *pos);
void fn_1_42E0(M660_MODEL *model, s16 type);
void fn_1_4B38(M660_MODEL *model);
void fn_1_4F64(HuVecF *pos, s16 type);
void fn_1_55DC(s16 mdlNo, s16 type);
s16 fn_1_57F8(s16 no, s16 parManId, HuVecF pos, HuVecF vel, float scale, s16 time, M660_PARTWORK *work);
void fn_1_59F8(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx);
void fn_1_5E70(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx);
void fn_1_601C(M660_PLAYER *player, s16 type);
void fn_1_64D0(void);
void fn_1_6614(void);
void fn_1_6678(void);
void fn_1_66C8(s16 bgmF, s16 speed);
void fn_1_6774(s16 bgmF);
void fn_1_67D4(s16 no, s16 type, HuVecF *pos);
void fn_1_6BF8(s16 no, s16 pan);
void fn_1_6C88(s16 no, s16 pitch);
void fn_1_6D18(s16 no, s16 vol);
void fn_1_6DA8(s16 no);
void fn_1_6E70(s16 no);
void fn_1_6F38(void);

/* game.c (0x6F58-): fn_1_6F58 (s16) is called unprototyped by m660.c: not declared here */
void fn_1_7008(void);
s16 fn_1_7080(void);
void fn_1_71F0(void);
void fn_1_7940(s16 type);
s16 fn_1_8084(void);
void fn_1_818C(void);
void fn_1_9050(void);
int fn_1_90A8(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b);
void fn_1_9128(MGACTOR *actor, int param);
void fn_1_915C(void);

/* stage.c (0xA3E4-): fn_1_A9B0 and fn_1_A9F0 are called unprototyped by m660.c: not declared here */
s32 fn_1_A3E4(void);
void fn_1_AA2C(void);
void fn_1_B050(void);
void fn_1_B9D4(void);

/* Part 2 (0xC594-): stage.c's last two */
void fn_1_C594(void);
s16 fn_1_C754(void);

/* end.c (0xD29C-) */
s32 fn_1_D29C(void);
/* fn_1_D2E8 (s16) is called unprototyped by m660.c: not declared here */
s32 fn_1_D328(void);
s32 fn_1_D57C(void);
s32 fn_1_D5A4(void);
s32 fn_1_D5C8(void);

/* com.c (0xE6F4-) */
void fn_1_E6F4(void);
void fn_1_11F50(void);
s16 fn_1_12030(M660_PLAYER *player, s16 stopF);
s16 fn_1_1265C(M660_PLAYER *player);
s16 fn_1_12CA8(M660_PLAYER *player);
s16 fn_1_131C8(M660_PLAYER *player, s16 farF, s16 centerF);
s16 fn_1_13810(M660_PLAYER *player, s16 centerF);
s16 fn_1_13B64(void);
void fn_1_13C6C(M660_PLAYER *player);
void fn_1_142F8(s16 type);
void fn_1_15484(s16 type);
void fn_1_15548(void);

extern M660_ROUTE lbl_1_data_100[28];
extern s32 lbl_1_data_480[36];

extern OMOBJMAN *lbl_1_bss_2678;
extern M660_DETOURWALL lbl_1_bss_36B8[M660_WALL_MAX];
extern M660_GRID lbl_1_bss_3688;
extern M660_NODE lbl_1_bss_2688[M660_NODE_MAX];
extern M660_POINTLIGHT lbl_1_bss_38;
extern M660_CAMERAWORK lbl_1_bss_2530;
extern M660_LIGHT lbl_1_bss_24F4;
extern M660_SHADOW lbl_1_bss_24A4;
extern M660_PARTICLE lbl_1_bss_2484;
extern M660_MODEL lbl_1_bss_60C[M660_MODEL_MAX];
extern M660_MOTION lbl_1_bss_544[2];
extern M660_PLAYER lbl_1_bss_2DC[2];
extern M660_GAME lbl_1_bss_1F4;
extern M660_ACTOR lbl_1_bss_1E8;
extern M660_BOMB lbl_1_bss_80[9];
extern M660_WALL lbl_1_bss_0[M660_WALL_MAX];

/* Start a motion shift (M660_MOTION.shift*). */
#define M660_MOTSET(no, mot, start, shift, attr, attrReset_) \
    lbl_1_bss_544[no].shiftMode = 1;                         \
    lbl_1_bss_544[no].shiftNo = mot;                         \
    lbl_1_bss_544[no].shiftStart = start;                    \
    lbl_1_bss_544[no].shiftEnd = shift;                    \
    lbl_1_bss_544[no].shiftAttr = attr;                      \
    lbl_1_bss_544[no].attrReset = attrReset_

#endif
