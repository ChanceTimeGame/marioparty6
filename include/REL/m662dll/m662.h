#ifndef _REL_M662DLL_M662_H
#define _REL_M662DLL_M662_H

#include "game/audio.h"
#include "game/charman.h"
#include "game/data.h"
#include "game/frand.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/memory.h"
#include "game/mgtimer.h"
#include "game/object.h"
#include "game/pad.h"
#include "game/printfunc.h"
#include "game/seqman.h"
#include "game/sprite.h"
#include "game/flag.h"
#include "string.h"
#include "dolphin.h"

#include "datadir_enum.h"

/* One pad's state, copied each frame (fn_1_984). */
typedef struct M662Pad_s {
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
} M662_PAD; /* size 0x14 */

/* The two players (lbl_1_bss_2F4). */
typedef struct M662Player_s {
    M662_PAD pad; /* 0x00 */
    s8 playerNo; /* 0x14 */
    s8 no; /* 0x15 */
    s8 charNo; /* 0x16 */
    s8 padNo; /* 0x17 */
    s8 grpNo; /* 0x18 */
    s8 comF; /* 0x19 */
    s8 comDif; /* 0x1A */
    s8 unk1B; /* 0x1B */
    s8 unk1C; /* 0x1C */
    u8 unk1D[3]; /* 0x1D */
    s32 unk20; /* 0x20 */
    u8 unk24[4]; /* 0x24 */
    s32 unk28; /* 0x28 */
    s32 timer; /* 0x2C */
    HuVecF pos; /* 0x30 */
    HuVecF unk3C; /* 0x3C */
    HuVecF rot; /* 0x48 */
    s16 unk54; /* 0x54 */
    s16 laneMove; /* 0x56 */
    s16 dir; /* 0x58 */
    s16 unk5A; /* 0x5A */
    float rotYEnd; /* 0x5C */
    float unk60; /* 0x60 */
    float unk64; /* 0x64 */
    float unk68; /* 0x68 */
    s16 unk6C; /* 0x6C */
    s16 unk6E; /* 0x6E */
    float velY; /* 0x70 */
    float gravity; /* 0x74 */
    s16 comMode; /* 0x78 */
    s16 comTimer; /* 0x7A */
    s16 unk7C; /* 0x7C */
    s16 unk7E; /* 0x7E */
} M662_PLAYER; /* size 0x80 */

/* Each player's motions (lbl_1_bss_3F4). */
typedef struct M662Motion_s {
    HU3D_MOTIONID motId[6]; /* 0x00 */
    s16 no; /* 0x0C */
    s16 curNo; /* 0x0E */
    float speed; /* 0x10 */
    float curSpeed; /* 0x14 */
    float time; /* 0x18 */
    float curTime; /* 0x1C */
    float maxTime; /* 0x20 */
    u32 attr; /* 0x24 */
    u32 curAttr; /* 0x28 */
    u32 attrReset; /* 0x2C */
    s32 endF; /* 0x30 */
    s16 nextF; /* 0x34 */
    s16 nextNo; /* 0x36 */
    float nextTime; /* 0x38 */
    u32 nextAttr; /* 0x3C */
    u32 nextAttrReset; /* 0x40 */
    s16 shiftMode; /* 0x44 */
    s16 shiftNo; /* 0x46 */
    u32 shiftAttr; /* 0x48 */
    float shiftStart; /* 0x4C */
    float shiftEnd; /* 0x50 */
    float shiftTime; /* 0x54 */
    float shiftMaxTime; /* 0x58 */
    u8 unk5C[4]; /* 0x5C */
} M662_MOTION; /* size 0x60 */

/* The model table (lbl_1_bss_4B4): 0-1 the players. */
typedef struct M662Model_s {
    HU3D_MODELID mdlId; /* 0x00 */
    s16 unk02; /* 0x02 */
    s16 unk04; /* 0x04 */
    s16 unk06; /* 0x06 */
    HuVecF pos; /* 0x08 */
    HuVecF rot; /* 0x14 */
} M662_MODEL; /* size 0x20 */

#define M662_MODEL_MAX 46

/* Pan (by x) and volume (by z) of a sound from where it is (fn_1_48E8, fn_1_5008). */
typedef struct M662Sound_s {
    s16 min; /* 0x00 */
    s16 max; /* 0x02 */
    s16 mid; /* 0x04 */
    s16 pad06; /* 0x06 */
    float posMin; /* 0x08 */
    float posMax; /* 0x0C */
} M662_SOUND; /* size 0x10 */

/* The particle effect's work, one per particle (fn_1_3F94, fn_1_4470). */
typedef struct M662PartWork_s {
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
} M662_PARTWORK; /* size 0x3C */

/* lbl_1_bss_A74 */
typedef struct M662Particle_s {
    HU3D_MODELID id[1]; /* 0x00 */
    s16 num[1]; /* 0x02 */
    M662_PARTWORK *work[1]; /* 0x04 */
} M662_PARTICLE; /* size 0x08 */

/* The game's shared state (lbl_1_bss_210). */
typedef struct M662Game_s {
    u8 unk00[8]; /* 0x00 */
    s16 unk08; /* 0x08 */
    s16 unk0A; /* 0x0A */
    s16 unk0C; /* 0x0C */
    s16 unk0E; /* 0x0E */
    s16 unk10; /* 0x10 */
    s16 unk12; /* 0x12 */
    s16 unk14; /* 0x14 */
    s16 unk16; /* 0x16 */
    M662_PAD pad[4]; /* 0x18 */
    MGTIMER *timer; /* 0x68 */
    u8 unk6C[4]; /* 0x6C */
    s16 time; /* 0x70 */
    s16 unk72; /* 0x72 */
    s16 unk74; /* 0x74 */
    s16 unk76; /* 0x76 */
    s16 unk78[2]; /* 0x78 */
    s16 unk7C; /* 0x7C */
    s16 unk7E; /* 0x7E */
    s16 unk80[4]; /* 0x80 */
    s16 unk88[4]; /* 0x88 */
    float unk90; /* 0x90 */
    u8 unk94[4]; /* 0x94 */
    s32 bgmNo; /* 0x98 */
    s32 bgmId; /* 0x9C */
    s32 jingleNo; /* 0xA0 */
    s32 jingleId; /* 0xA4 */
    u8 unkA8[4]; /* 0xA8 */
    s32 seNo[4]; /* 0xAC */
    s16 seF[4]; /* 0xBC */
    M662_SOUND sound[2]; /* 0xC4 */
} M662_GAME; /* size 0xE4 */

/* The cameras (lbl_1_bss_B08). */
typedef struct M662Camera_s {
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
} M662_CAMERA; /* size 0x50 */

typedef struct M662CameraInit_s {
    HuVecF center; /* 0x00 */
    HuVecF rot; /* 0x0C */
    float zoom; /* 0x18 */
    float aspect; /* 0x1C */
    float vpX; /* 0x20 */
    float vpY; /* 0x24 */
    float vpW; /* 0x28 */
    float vpH; /* 0x2C */
    float fov; /* 0x30 */
} M662_CAMERAINIT; /* size 0x34 */

typedef struct M662CameraWork_s {
    M662_CAMERA cam[4]; /* 0x000 */
    u8 unk140[8]; /* 0x140 */
} M662_CAMERAWORK; /* size 0x148 */

/* The global light (lbl_1_bss_ACC). */
typedef struct M662Light_s {
    HU3D_LIGHTID id; /* 0x00 */
    s16 pad02; /* 0x02 */
    HuVecF pos; /* 0x04 */
    HuVecF rot; /* 0x10 */
    HuVecF target; /* 0x1C */
    HuVecF dir; /* 0x28 */
    float dist; /* 0x34 */
    GXColor color; /* 0x38 */
} M662_LIGHT; /* size 0x3C */

/* The shadow camera (lbl_1_bss_A7C). */
typedef struct M662Shadow_s {
    HuVecF pos; /* 0x00 */
    HuVecF rot; /* 0x0C */
    HuVecF target; /* 0x18 */
    HuVecF unk24; /* 0x24 */
    HuVecF up; /* 0x30 */
    HuVecF unk3C; /* 0x3C */
    float dist; /* 0x48 */
    float tpLvl; /* 0x4C */
} M662_SHADOW; /* size 0x50 */

/* One of the four eyes' movement steps (M662_EYE.route). */
typedef struct M662Route_s {
    s16 path; /* 0x00 */
    s16 type; /* 0x02 */
} M662_ROUTE; /* size 0x04 */

/* The four eyes (lbl_1_bss_D0): mdlA the eye, mdlB its stand. */
typedef struct M662Eye_s {
    s16 mode; /* 0x00 */
    s16 unk02; /* 0x02 */
    s16 mdlA; /* 0x04 */
    s16 mdlB; /* 0x06 */
    s16 timer; /* 0x08 */
    s16 pad0A; /* 0x0A */
    char *objName; /* 0x0C */
    s16 type; /* 0x10 */
    s16 path; /* 0x12 */
    u8 unk14[4]; /* 0x14 */
    float angle; /* 0x18 */
    M662_ROUTE route[12]; /* 0x1C */
    float ofsZ; /* 0x4C */
} M662_EYE; /* size 0x50 */

/* The thirteen hit spots (lbl_1_bss_0). */
typedef struct M662Ball_s {
    HuVecF pos; /* 0x00 */
    float radius; /* 0x0C */
} M662_BALL; /* size 0x10 */

/* An arc path (lbl_1_data_150). */
typedef struct M662Arc_s {
    float speed; /* 0x00 */
    HuVecF center; /* 0x04 */
    float angleStart; /* 0x10 */
    float angleEnd; /* 0x14 */
    float radius; /* 0x18 */
} M662_ARC; /* size 0x1C */

/* A straight path (lbl_1_data_32C). */
typedef struct M662Line_s {
    float speed; /* 0x00 */
    HuVecF start; /* 0x04 */
    HuVecF end; /* 0x10 */
} M662_LINE; /* size 0x1C */

typedef struct M662Work_s {
    OMOBJMAN *objman; /* 0x00 */
    u8 unk04[4]; /* 0x04 */
} M662_WORK; /* size 0x08 */

void ObjectSetup(void);
void fn_1_130(s16 mode, s16 frameNo);
void fn_1_260(s16 mode, s16 frameNo);
void fn_1_28C(s16 mode, s16 frameNo);
void fn_1_2B8(s16 mode, s16 frameNo);
void fn_1_2E4(s16 mode, s16 frameNo);
void fn_1_310(s16 mode, s16 frameNo);
void fn_1_33C(s16 mode, s16 frameNo);
void fn_1_368(s16 mode, s16 frameNo);
void fn_1_394(s16 mode, s16 frameNo);
void fn_1_3C0(OMOBJ *obj);
void fn_1_3C4(void);
void fn_1_808(void);
void fn_1_984(void);
void fn_1_F44(void);
void fn_1_1918(s16 no);
void fn_1_1DC8(s16 no);
void fn_1_1DFC(void);
void fn_1_1FD0(void);
void fn_1_223C(void);
void fn_1_234C(void);
void fn_1_2670(void);
s16 fn_1_2DA0(float *value, float div, float start, float end);
MGTIMER *fn_1_2EC0(int type, int maxTime, int endTime, float x, float y);
void fn_1_2F34(MGTIMER *timer);
BOOL fn_1_2F60(MGTIMER *timer);
void fn_1_2F88(MGTIMER *timer);
void fn_1_2FC0(s16 padNo, s16 min, s16 max);
void fn_1_3258(s16 padNo, s16 no);
s16 fn_1_3AC4(s16 mdlId, s16 lightId);
s16 fn_1_3BDC(s16 mdlId, s16 lightId);
float fn_1_3C74(float max);
void fn_1_3CEC(void);
void fn_1_3F94(HuVecF *pos);
s16 fn_1_4270(s16 no, s16 parManId, HuVecF pos, HuVecF vel, float scale, s16 time, M662_PARTWORK *work);
void fn_1_4470(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx);
void fn_1_48E8(M662_PLAYER *player, s16 type);
void fn_1_4D04(void);
void fn_1_4E48(void);
void fn_1_4EAC(void);
void fn_1_4EFC(s16 bgmF, s16 speed);
void fn_1_4FA8(s16 bgmF);
void fn_1_5008(s16 no, s16 type, HuVecF *pos);
void fn_1_5468(s16 no, s16 pan);
void fn_1_54F8(s16 no, s16 pitch);
void fn_1_5588(s16 no, s16 vol);
void fn_1_5618(s16 no);
void fn_1_56E0(s16 no);
void fn_1_57A8(void);
s32 fn_1_57C8(void);
void fn_1_5884(void);
s16 fn_1_58B0(void);

/* Part 2 (0x5A5C-) */
void fn_1_5A5C(void);
s16 fn_1_795C(M662_EYE *eye);
s16 fn_1_7AF8(void);
void fn_1_7DE8(void);
s16 fn_1_8754(void);
void fn_1_887C(void);
s32 fn_1_8B34(void);
/* fn_1_8B8C and fn_1_8BCC (s16) are called unprototyped by m662.c's hooks: not declared here */
void fn_1_8C08(void);
void fn_1_90AC(void);
void fn_1_9910(void);
/* fn_1_9C1C (s16) is called unprototyped by fn_1_8B8C/8BCC: not declared here */
s16 fn_1_A170(void);
s32 fn_1_A430(void);
/* fn_1_A474 (s16) is called unprototyped by fn_1_310: not declared here */
s32 fn_1_A4B0(void);
s32 fn_1_A758(void);
s32 fn_1_A780(void);
/* fn_1_A7A4 (s16) is called unprototyped by fn_1_A430/A474: not declared here */
void fn_1_AC88(void);
void fn_1_AD68(void);
void fn_1_ADD8(M662_PLAYER *player);

extern s16 lbl_1_bss_C60;
extern s16 lbl_1_bss_C58;
extern M662_WORK lbl_1_bss_C50;
extern M662_CAMERAWORK lbl_1_bss_B08;
extern M662_LIGHT lbl_1_bss_ACC;
extern M662_SHADOW lbl_1_bss_A7C;
extern M662_PARTICLE lbl_1_bss_A74;
extern M662_MODEL lbl_1_bss_4B4[M662_MODEL_MAX];
extern M662_MOTION lbl_1_bss_3F4[2];
extern M662_PLAYER lbl_1_bss_2F4[2];
extern M662_GAME lbl_1_bss_210;
extern M662_EYE lbl_1_bss_D0[4];
extern M662_BALL lbl_1_bss_0[13];

/* Start a motion shift (M662_MOTION.shift*). */
#define M662_MOTSET(no, mot, start, shift, attr, attrReset_) \
    lbl_1_bss_3F4[no].shiftMode = 1;                         \
    lbl_1_bss_3F4[no].shiftNo = mot;                         \
    lbl_1_bss_3F4[no].shiftStart = start;                    \
    lbl_1_bss_3F4[no].shiftEnd = shift;                    \
    lbl_1_bss_3F4[no].shiftAttr = attr;                      \
    lbl_1_bss_3F4[no].attrReset = attrReset_

#endif
