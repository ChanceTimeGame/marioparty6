#ifndef _REL_M609DLL_M609_H
#define _REL_M609DLL_M609_H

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

/* One pad's state, copied each frame. */
typedef struct M609Pad_s {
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
} M609_PAD; /* size 0x14 */

/* The four players (lbl_1_bss_24C). */
typedef struct M609Player_s {
    M609_PAD pad; /* 0x00 */
    s8 playerNo; /* 0x14 */
    s8 charNo; /* 0x15 */
    s8 padNo; /* 0x16 */
    s8 grpNo; /* 0x17 */
    s8 comF; /* 0x18 */
    s8 comDif; /* 0x19 */
    s8 unk1A; /* 0x1A */
    s8 unk1B; /* 0x1B */
    s16 unk1C; /* 0x1C */
    s16 unk1E; /* 0x1E */
    s16 unk20; /* 0x20 */
    HuVecF pos; /* 0x24 */
    HuVecF unk30; /* 0x30 */
    HuVecF rot; /* 0x3C */
    HuVecF unk48; /* 0x48 */
    float unk54; /* 0x54 */
    float unk58; /* 0x58 */
    float unk5C; /* 0x5C */
    HuVecF unk60; /* 0x60 */
    s8 unk6C; /* 0x6C */
    s8 unk6D; /* 0x6D */
    s8 unk6E; /* 0x6E */
    s8 unk6F; /* 0x6F */
    s16 unk70; /* 0x70 */
    s8 unk72; /* 0x72 */
    s8 unk73; /* 0x73 */
    s8 unk74; /* 0x74 */
    s8 unk75; /* 0x75 */
    s16 unk76; /* 0x76 */
    s16 unk78; /* 0x78 */
    s16 unk7A[22]; /* 0x7A */
    int comBtn; /* 0xA8 */
    int comBtnDown; /* 0xAC */
    int comStkX; /* 0xB0 */
    int comStkY; /* 0xB4 */
    u8 unkB8[4]; /* 0xB8 */
    s16 unkBC; /* 0xBC */
    HuVecF unkC0; /* 0xC0 */
    float unkCC; /* 0xCC */
    float unkD0; /* 0xD0 */
    s16 unkD4; /* 0xD4 */
    s16 unkD6; /* 0xD6 */
    u8 unkD8[0x10]; /* 0xD8 */
    float unkE8; /* 0xE8 */
    float unkEC; /* 0xEC */
    s16 unkF0; /* 0xF0 */
    u8 unkF2[0x2A]; /* 0xF2 */
    s16 unk11C; /* 0x11C */
    s16 unk11E; /* 0x11E */
    s16 unk120; /* 0x120 */
    s16 unk122; /* 0x122 */
    s16 unk124; /* 0x124 */
    s16 unk126; /* 0x126 */
    s16 unk128; /* 0x128 */
    s16 unk12A; /* 0x12A */
    s16 unk12C; /* 0x12C */
} M609_PLAYER; /* size 0x130 */

/* Each player's motions (lbl_1_bss_70C). */
typedef struct M609Motion_s {
    HU3D_MOTIONID motId[11]; /* 0x00 */
    s16 no; /* 0x16 */
    s16 curNo; /* 0x18 */
    float speed; /* 0x1C */
    float curSpeed; /* 0x20 */
    float time; /* 0x24 */
    float curTime; /* 0x28 */
    float maxTime; /* 0x2C */
    u32 attr; /* 0x30 */
    u32 curAttr; /* 0x34 */
    u32 attrReset; /* 0x38 */
    s32 endF; /* 0x3C */
    s16 nextF; /* 0x40 */
    s16 nextNo; /* 0x42 */
    float nextTime; /* 0x44 */
    u32 nextAttr; /* 0x48 */
    u32 nextAttrReset; /* 0x4C */
    s16 shiftMode; /* 0x50 */
    s16 shiftNo; /* 0x52 */
    u32 shiftAttr; /* 0x54 */
    float shiftStart; /* 0x58 */
    float shiftEnd; /* 0x5C */
    float shiftTime; /* 0x60 */
    float shiftMaxTime; /* 0x64 */
    u8 unk68[4]; /* 0x68 */
} M609_MOTION; /* size 0x6C */

/* The model table (lbl_1_bss_8BC): 0-3 the players. */
typedef struct M609Model_s {
    HU3D_MODELID mdlId; /* 0x00 */
    s16 unk02; /* 0x02 */
    s16 unk04; /* 0x04 */
    s16 unk06; /* 0x06 */
    s16 unk08; /* 0x08 */
    s16 unk0A; /* 0x0A */
    s16 unk0C; /* 0x0C */
    s16 unk0E; /* 0x0E */
    HU3D_MOTIONID motId[4]; /* 0x10 */
    s16 unk18[6]; /* 0x18 */
    HuVecF pos; /* 0x24 */
    HuVecF unk30; /* 0x30 */
    HuVecF rot; /* 0x3C */
    HuVecF unk48; /* 0x48 */
    HuVecF unk54; /* 0x54 */
    HuVecF unk60; /* 0x60 */
    HuVecF unk6C; /* 0x6C */
    HuVecF unk78; /* 0x78 */
    HuVecF unk84; /* 0x84 */
    s8 unk90; /* 0x90 */
    float unk94; /* 0x94 */
    float unk98; /* 0x98 */
    float unk9C; /* 0x9C */
    float unkA0; /* 0xA0 */
} M609_MODEL; /* size 0xA4 */

#define M609_MODEL_MAX 154

/* The particle effect's work, one per particle. */
typedef struct M609PartWork_s {
    s32 unk00; /* 0x00 */
    GXColor color; /* 0x04 */
    GXColor colorEnd; /* 0x08 */
    HuVecF velMul; /* 0x0C */
    float gravity; /* 0x18 */
    float rotSpeed; /* 0x1C */
    float scaleSpeed; /* 0x20 */
    float scaleMul; /* 0x24 */
    float alphaSpeed; /* 0x28 */
    float colorSpeed; /* 0x2C */
} M609_PARTWORK; /* size 0x30 */

#define M609_PARTICLE_MAX 1

/* lbl_1_bss_6B64 */
typedef struct M609Particle_s {
    HU3D_MODELID id[M609_PARTICLE_MAX]; /* 0x00 */
    s16 num[M609_PARTICLE_MAX]; /* 0x02 */
    M609_PARTWORK *work[M609_PARTICLE_MAX]; /* 0x04 */
} M609_PARTICLE; /* size 0x08 */

/* The game's shared state (lbl_1_bss_30). */
typedef struct M609Game_s {
    u8 unk00[8]; /* 0x00 */
    s16 unk08; /* 0x08 */
    s16 unk0A; /* 0x0A */
    s16 unk0C; /* 0x0C */
    s16 unk0E; /* 0x0E */
    s16 unk10; /* 0x10 */
    s16 unk12; /* 0x12 */
    M609_PAD pad[4]; /* 0x14 */
    MGTIMER *timer; /* 0x64 */
    s8 unk68; /* 0x68 */
    s8 unk69; /* 0x69 */
    s8 unk6A; /* 0x6A */
    s8 unk6B[4]; /* 0x6B */
    HuVecF unk70[4][4]; /* 0x70 */
    s16 unk130[8]; /* 0x130 */
    float unk140[8]; /* 0x140 */
    s16 time; /* 0x160 */
    float unk164; /* 0x164 */
    float unk168; /* 0x168 */
    float unk16C; /* 0x16C */
    float unk170; /* 0x170 */
    float unk174; /* 0x174 */
    float unk178; /* 0x178 */
    float unk17C; /* 0x17C */
    float unk180; /* 0x180 */
    float unk184; /* 0x184 */
    float unk188; /* 0x188 */
    s8 unk18C; /* 0x18C */
    s8 unk18D; /* 0x18D */
    s8 unk18E; /* 0x18E */
    s16 unk190; /* 0x190 */
    s16 unk192[4][4]; /* 0x192 */
    s8 unk1B2; /* 0x1B2 */
    s32 unk1B4; /* 0x1B4 */
    s32 bgmNo; /* 0x1B8 */
    s32 bgmId; /* 0x1BC */
    s32 jingleNo; /* 0x1C0 */
    s32 jingleId; /* 0x1C4 */
    u8 unk1C8[4]; /* 0x1C8 */
    s32 seNo[9]; /* 0x1CC */
    s16 seF[9]; /* 0x1F0 */
    s16 panMin; /* 0x202 */
    s16 panMax; /* 0x204 */
    float panPosMin; /* 0x208 */
    float panPosMax; /* 0x20C */
    s16 volMin; /* 0x210 */
    s16 volMax; /* 0x212 */
    float volPosMin; /* 0x214 */
    float volPosMax; /* 0x218 */
} M609_GAME; /* size 0x21C */

/* The cameras (lbl_1_bss_6C34). */
typedef struct M609Camera_s {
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
} M609_CAMERA; /* size 0x50 */

typedef struct M609CameraInit_s {
    HuVecF center; /* 0x00 */
    HuVecF rot; /* 0x0C */
    float zoom; /* 0x18 */
    float aspect; /* 0x1C */
    float vpX; /* 0x20 */
    float vpY; /* 0x24 */
    float vpW; /* 0x28 */
    float vpH; /* 0x2C */
    float fov; /* 0x30 */
} M609_CAMERAINIT; /* size 0x34 */

typedef struct M609CameraWork_s {
    M609_CAMERA cam[4]; /* 0x000 */
    u8 unk140[8]; /* 0x140 */
} M609_CAMERAWORK; /* size 0x148 */

/* The global light (lbl_1_bss_6BF8). */
typedef struct M609Light_s {
    HU3D_LIGHTID id; /* 0x00 */
    s16 pad02; /* 0x02 */
    HuVecF pos; /* 0x04 */
    HuVecF rot; /* 0x10 */
    HuVecF target; /* 0x1C */
    HuVecF dir; /* 0x28 */
    float dist; /* 0x34 */
    GXColor color; /* 0x38 */
} M609_LIGHT; /* size 0x3C */

/* The shadow camera (lbl_1_bss_6B6C). */
typedef struct M609Shadow_s {
    HuVecF pos; /* 0x00 */
    HuVecF rot; /* 0x0C */
    HuVecF target; /* 0x18 */
    HuVecF unk24; /* 0x24 */
    HuVecF up; /* 0x30 */
    HuVecF unk3C; /* 0x3C */
    float dist; /* 0x48 */
    float tpLvl; /* 0x4C */
} M609_SHADOW; /* size 0x50 */

/* The players' actors (lbl_1_bss_4). */
typedef struct M609Actor_s {
    HU3D_MODELID colMdlId[14]; /* 0x00 */
    MGPLAYER *player[4]; /* 0x1C */
} M609_ACTOR; /* size 0x2C */

/* lbl_1_bss_0 */
typedef struct M609Unk0_s {
    s16 unk00; /* 0x00 */
    s16 unk02; /* 0x02 */
} M609_UNK0; /* size 0x04 */

/* What stands on a stage piece (lbl_1_data_140). */
typedef struct M609Obstacle_s {
    HuVecF pos; /* 0x00 */
    s16 mdlNo; /* 0x0C */
} M609_OBSTACLE; /* size 0x10 */

/* Start a motion shift (M609_MOTION.shift*). */
#define M609_MOTSET(no, mot, start, shift, attr, attrReset_) \
    lbl_1_bss_70C[no].shiftMode = 1;                         \
    lbl_1_bss_70C[no].shiftNo = mot;                         \
    lbl_1_bss_70C[no].shiftStart = start;                    \
    lbl_1_bss_70C[no].shiftEnd = shift;                      \
    lbl_1_bss_70C[no].shiftAttr = attr;                      \
    lbl_1_bss_70C[no].attrReset = attrReset_

/* m609.c (0x0-) */
void ObjectSetup(void);
void fn_1_118(s16 mode, s16 frameNo);
void fn_1_25C(s16 mode, s16 frameNo);
void fn_1_288(s16 mode, s16 frameNo);
void fn_1_2B4(s16 mode, s16 frameNo);
void fn_1_2E0(s16 mode, s16 frameNo);
void fn_1_30C(s16 mode, s16 frameNo);
void fn_1_338(s16 mode, s16 frameNo);
void fn_1_364(s16 mode, s16 frameNo);
void fn_1_390(s16 mode, s16 frameNo);
void fn_1_3BC(OMOBJ *obj);
void fn_1_3C0(void);
void fn_1_670(void);
void fn_1_C30(void);
void fn_1_10FC(void);
void fn_1_120C(void);
void fn_1_19D0(s16 no);
void fn_1_1E80(s16 no);
void fn_1_1EB4(void);
void fn_1_20E0(void);
void fn_1_234C(void);
void fn_1_245C(void);
void fn_1_2780(void);
void fn_1_2DF4(void);
s16 fn_1_30D8(float *value, float div, float start, float end);
float fn_1_31F8(float max);
MGTIMER *fn_1_3270(int type, int maxTime, int endTime, float x, float y);
void fn_1_32E4(MGTIMER *timer);
BOOL fn_1_3310(MGTIMER *timer);
void fn_1_3338(MGTIMER *timer);
void fn_1_3370(s16 padNo, s16 no);
void fn_1_35D8(void);
void fn_1_3860(HuVecF *pos);
s16 fn_1_3A48(s16 no, HuVecF pos, HuVecF vel, float scale, s16 time, M609_PARTWORK *work);
void fn_1_3BCC(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx);
void fn_1_3FF0(M609_PLAYER *player, s16 type);
void fn_1_43F4(void);
void fn_1_4538(void);
void fn_1_459C(void);
void fn_1_45EC(s16 bgmF, s16 speed);
void fn_1_4698(s16 bgmF);
void fn_1_46F8(s16 no, s16 type, HuVecF *pos);
void fn_1_4B48(s16 no, s16 pan);
void fn_1_4BD8(s16 no, s16 pitch);
void fn_1_4C68(s16 no, s16 vol);
void fn_1_4CF8(s16 no, s16 speed);
void fn_1_4DC8(s16 no);
void fn_1_4E90(void);

/* game.c (0x4EB0-): fn_1_4EB0 (s32) is called by m609.c without a prototype: not declared here */
void fn_1_4F98(void);
void fn_1_4FC0(void);
void fn_1_52B4(MGPLAYER *player);
void fn_1_52B8(void);
void fn_1_6974(void);
void fn_1_7150(M609_MODEL *model);
void fn_1_7E10(void);
void fn_1_8670(void);
s16 fn_1_89E0(float z);
void fn_1_8C54(void);
void fn_1_8EE4(void);
void fn_1_C9A8(void);
void fn_1_CA6C(void);

/* stage.c (0xD1CC-) */

/* com.c (0x11E2C-) */
s16 fn_1_126F0(M609_PLAYER *player, s16 flag);

extern OMOBJMAN *lbl_1_bss_6D7C;
extern M609_CAMERAWORK lbl_1_bss_6C34;
extern M609_LIGHT lbl_1_bss_6BF8;
extern M609_LIGHT lbl_1_bss_6BBC;
extern M609_SHADOW lbl_1_bss_6B6C;
extern M609_PARTICLE lbl_1_bss_6B64;
extern M609_MODEL lbl_1_bss_8BC[M609_MODEL_MAX];
extern M609_MOTION lbl_1_bss_70C[4];
extern M609_PLAYER lbl_1_bss_24C[4];
extern M609_GAME lbl_1_bss_30;
extern M609_ACTOR lbl_1_bss_4;
extern M609_UNK0 lbl_1_bss_0;

#endif
