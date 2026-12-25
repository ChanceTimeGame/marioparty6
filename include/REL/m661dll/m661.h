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

/* The two players (lbl_1_bss_1C04). */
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
    s16 wallTimer; /* 0x66 */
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
    s16 comActMode; /* 0xA6 */
    s16 unkA8; /* 0xA8 */
    s16 comPointNo; /* 0xAA */
    s16 comWaitTimer; /* 0xAC */
    s16 comStopTimer; /* 0xAE */
    s16 comStuckF; /* 0xB0 */
    s16 comBallNo; /* 0xB2 */
    s16 comRouteCnt; /* 0xB4 */
    s16 comScoreMax; /* 0xB6 */
    s16 comAwayRate; /* 0xB8 */
} M661_PLAYER; /* size 0xBC */

typedef struct M661Motion_s {
    HU3D_MOTIONID motId[5];
    s16 no;
    s16 curNo;
    float speed;
    float curSpeed;
    float time;
    float curTime;
    float maxTime;
    u32 attr;
    u32 curAttr;
    u32 attrReset;
    s32 endF;
    s16 nextF;
    s16 nextNo;
    float nextTime;
    u32 nextAttr;
    u32 nextAttrReset;
    s16 shiftMode;
    s16 shiftNo;
    u32 shiftAttr;
    float shiftStart;
    float shiftEnd;
    float shiftTime;
    float shiftMaxTime;
    u8 unk5C[4];
} M661_MOTION; /* size 0x60 */

/* The model table (lbl_1_bss_1E3C): 0-1 the players. */
typedef struct M661Model_s {
    HU3D_MODELID mdlId; /* 0x00 */
    s16 mode; /* 0x02 */
    HuVecF pos; /* 0x04 */
    HuVecF unk10; /* 0x10 */
    HuVecF rot; /* 0x1C */
} M661_MODEL; /* size 0x28 */

#define M661_MODEL_MAX 113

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


/* The game's shared state (lbl_1_bss_196C). */
typedef struct M661Game_s {
    u8 unk00[8]; /* 0x00 */
    s16 unk08; /* 0x08 */
    s16 unk0A; /* 0x0A */
    float unk0C; /* 0x0C */
    float unk10; /* 0x10 */
    s16 unk14; /* 0x14 */
    s16 unk16; /* 0x16 */
    s16 unk18; /* 0x18 */
    s16 unk1A; /* 0x1A */
    s16 unk1C; /* 0x1C */
    s16 unk1E; /* 0x1E */
    s16 unk20; /* 0x20 */
    M661_PAD pad[4]; /* 0x24 */
    MGTIMER *timer; /* 0x74 */
    s32 playFrame; /* 0x78 frames played */
    s16 unk7C; /* 0x7C */
    s16 time; /* 0x7E */
    s16 objNo; /* 0x80 */
    HuVecF unk84; /* 0x84 */
    HuVecF unk90; /* 0x90 */
    float unk9C; /* 0x9C */
    float unkA0; /* 0xA0 */
    HuVecF areaPos[16]; /* 0xA4: the balls in each sixteenth of the field */
    HuVecF areaSize; /* 0x164 */
    s16 areaNum[16]; /* 0x170 */
    float areaRate[16]; /* 0x190 */
    HuVecF sidePos[4]; /* 0x1D0: in each quarter */
    HuVecF sideSize; /* 0x200 */
    s16 sideNum[4]; /* 0x20C */
    float sideRate[4]; /* 0x214 */
    HuVecF goalPos[2]; /* 0x224: in front of each goal */
    HuVecF goalSize; /* 0x23C */
    s16 goalNum[2]; /* 0x248 */
    float goalRate[2]; /* 0x24C */
    u8 unk254[4]; /* 0x254 */
    s32 bgmNo; /* 0x258 */
    s32 bgmId; /* 0x25C */
    s32 jingleNo; /* 0x260 */
    s32 jingleId; /* 0x264 */
    u8 unk268[4]; /* 0x268 */
    s32 seNo[3]; /* 0x26C */
    s16 seF[3]; /* 0x278 */
    s16 panMin; /* 0x27E */
    s16 panMax; /* 0x280 */
    float panPosMin; /* 0x284 */
    float panPosMax; /* 0x288 */
    s16 volMin; /* 0x28C */
    s16 volMax; /* 0x28E */
    float volPosMin; /* 0x290 */
    float volPosMax; /* 0x294 */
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

/* The three point lights (lbl_1_bss_1870). */
typedef struct M661PointLight_s {
    s16 unk00; /* 0x00 */
    s16 unk02; /* 0x02 */
    HU3D_LLIGHTID lightId; /* 0x04 */
    HU3D_MODELID mdlId; /* 0x06 */
    s16 unk08; /* 0x08 */
    s16 unk0A; /* 0x0A */
    s16 type; /* 0x0C */
    HuVecF pos; /* 0x10 */
    HuVecF unk1C; /* 0x1C */
    HuVecF rot; /* 0x28 */
    HuVecF dir; /* 0x34 */
    GXColor color; /* 0x40 */
    float dist; /* 0x44 */
    float unk48; /* 0x48 */
    float unk4C; /* 0x4C */
} M661_POINTLIGHT; /* size 0x50 */

/* The creatures the players push to their goals (lbl_1_bss_10): models 35-112. */
typedef struct M661Obj_s {
    s16 dispF; /* 0x00 */
    s16 mode; /* 0x02 */
    s16 unk04; /* 0x04 */
    s16 side; /* 0x06 */
    s16 motId[2]; /* 0x08 */
    s16 motNo; /* 0x0C */
    s16 motNoPrev; /* 0x0E */
    s8 nearF[2]; /* 0x10 */
    s8 nearFPrev[2]; /* 0x12 */
    HuVecF dir[2]; /* 0x14 */
    float dist[2]; /* 0x2C */
    float speed; /* 0x34 */
    s16 timer; /* 0x38 */
    float walkSpeed; /* 0x3C */
    float angle; /* 0x40 */
    float angleStart; /* 0x44 */
    s16 wallF; /* 0x48 */
    s16 pushF[2]; /* 0x4A */
    s16 stopF; /* 0x4E */
} M661_OBJ; /* size 0x50 */

#define M661_OBJ_MAX 78

/* The two players' score boxes (lbl_1_bss_0). */
typedef struct M661Score_s {
    s16 id; /* 0x00 */
    MGSCORE *score; /* 0x04 */
} M661_SCORE; /* size 0x08 */

/* A computer player's way through the balls (lbl_1_bss_31D0); the point after the last has wait -1. */
typedef struct M661Route_s {
    HuVecF pos[20]; /* 0x000 */
    float speed[20]; /* 0x0F0 */
    s16 wait[20]; /* 0x140 */
} M661_ROUTE; /* size 0x168 */

#define M661_ROUTE_MAX 16

/* m661.c (0x0-) */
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
void fn_1_F98(void);
void fn_1_1790(s16 no);
void fn_1_1C40(s16 no);
void fn_1_1C74(void);
void fn_1_1E48(void);
void fn_1_20B4(void);
void fn_1_21C4(void);
void fn_1_24E8(void);
void fn_1_2B58(void);
s16 fn_1_2EA4(float *value, float div, float start, float end);
MGTIMER *fn_1_2FC4(int type, int maxTime, int endTime, float x, float y);
void fn_1_3038(MGTIMER *timer);
BOOL fn_1_3064(MGTIMER *timer);
void fn_1_308C(MGTIMER *timer);
void fn_1_30C4(s16 padNo, s16 min, s16 max);
void fn_1_335C(s16 padNo, s16 no);
s16 fn_1_3B54(s16 mdlId, s16 lightId);
s16 fn_1_3C6C(s16 mdlId, s16 lightId);
float fn_1_3D04(float max);
void fn_1_3D7C(void);
void fn_1_400C(HuVecF *pos);
s16 fn_1_42E8(s16 no, s16 parManId, HuVecF pos, HuVecF vel, float scale, s16 time, M661_PARTWORK *work);
void fn_1_44F8(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx);
void fn_1_4918(M661_PLAYER *player, s16 type);
void fn_1_4D1C(void);
void fn_1_4E60(void);
void fn_1_4EC4(void);
void fn_1_4F14(s16 bgmF, s16 speed);
void fn_1_4FC0(s16 bgmF);
void fn_1_5020(s16 no, s16 type, HuVecF *pos);
void fn_1_5444(s16 no, s16 pan);
void fn_1_54D4(s16 no, s16 pitch);
void fn_1_5564(s16 no, s16 vol);
void fn_1_55F4(s16 no);
void fn_1_56BC(s16 no);
void fn_1_5784(void);

/* game.c (0x57A4-): fn_1_57A4 (s32) is called unprototyped by m661.c: not declared here */
void fn_1_58DC(void);
s16 fn_1_5954(void);
void fn_1_59F0(void);
void fn_1_5A7C(void);
void fn_1_67DC(void);
int fn_1_68A8(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b);
void fn_1_6928(MGACTOR *actor, int param);
void fn_1_695C(void);

/* stage.c (0x88B8-): fn_1_8DD4 and fn_1_8E14 are called unprototyped by m661.c: not declared here */
s32 fn_1_88B8(void);
void fn_1_8E50(void);
void fn_1_949C(void);
void fn_1_A6C0(void);
s16 fn_1_AAB4(void);

/* end.c (0xBA38-): the hooks (s32) are called unprototyped by m661.c: not declared here */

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

extern s32 lbl_1_data_100[35];

extern M661_ROUTE lbl_1_bss_31D0[M661_ROUTE_MAX][2];
extern s16 lbl_1_bss_31C8;
extern OMOBJMAN *lbl_1_bss_31C0;
extern M661_CAMERAWORK lbl_1_bss_3078;
extern M661_LIGHT lbl_1_bss_303C;
extern M661_SHADOW lbl_1_bss_2FEC;
extern M661_PARTICLE lbl_1_bss_2FE4;
extern M661_MODEL lbl_1_bss_1E3C[M661_MODEL_MAX];
extern M661_MOTION lbl_1_bss_1D7C[2];
extern M661_PLAYER lbl_1_bss_1C04[2];
extern M661_GAME lbl_1_bss_196C;
extern M661_ACTOR lbl_1_bss_1960;
extern M661_POINTLIGHT lbl_1_bss_1870[3];
extern M661_OBJ lbl_1_bss_10[M661_OBJ_MAX];
extern M661_SCORE lbl_1_bss_0[2];

/* Start a motion shift (M661_MOTION.shift*). */
#define M661_MOTSET(no, mot, start, shift, attr, attrReset_) \
    lbl_1_bss_1D7C[no].shiftMode = 1;                         \
    lbl_1_bss_1D7C[no].shiftNo = mot;                         \
    lbl_1_bss_1D7C[no].shiftStart = start;                    \
    lbl_1_bss_1D7C[no].shiftEnd = shift;                    \
    lbl_1_bss_1D7C[no].shiftAttr = attr;                      \
    lbl_1_bss_1D7C[no].attrReset = attrReset_

#endif
