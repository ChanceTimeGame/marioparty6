#ifndef _REL_M663DLL_M663_H
#define _REL_M663DLL_M663_H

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
typedef struct M663Pad_s {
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
} M663_PAD; /* size 0x14 */

/* The two players (lbl_1_bss_4F0). */
typedef struct M663Player_s {
    M663_PAD pad; /* 0x00 */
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
    s16 unk30; /* 0x30 */
    s8 unk32; /* 0x32 */
    HuVecF pos; /* 0x34 */
    HuVecF unk40; /* 0x40 */
    HuVecF rot; /* 0x4C */
    s8 unk58; /* 0x58 */
    s16 unk5A; /* 0x5A */
    s16 unk5C; /* 0x5C */
    s16 unk5E; /* 0x5E */
    s16 unk60; /* 0x60 */
    s16 unk62; /* 0x62 */
    char *unk64; /* 0x64 */
    s16 unk68; /* 0x68 */
    s16 unk6A; /* 0x6A */
    s16 unk6C; /* 0x6C */
    s16 unk6E; /* 0x6E */
    s16 unk70; /* 0x70 */
    s16 unk72; /* 0x72 */
    float unk74; /* 0x74 */
    float unk78; /* 0x78 */
    u32 dustCnt; /* 0x7C */
    int comBtn; /* 0x80 */
    int comBtnDown; /* 0x84 */
    int comStkX; /* 0x88 */
    int comStkY; /* 0x8C */
    s16 comStat; /* 0x90 */
    s16 comMode; /* 0x92 */
    s16 unk94; /* 0x94 */
    s16 comChaseMode; /* 0x96 */
    s16 comRoamMode; /* 0x98 */
    s16 comWait; /* 0x9A */
    s16 comMoveMode; /* 0x9C */
    s16 unk9E; /* 0x9E */
    HuVecF comPos; /* 0xA0 */
    float comSpeed; /* 0xAC */
    float comRadius; /* 0xB0 */
    s16 comReadyF; /* 0xB4 */
    s16 comDelay; /* 0xB6 */
    float comRange; /* 0xB8 */
    s16 comSlowRate; /* 0xBC */
    s16 unkBE; /* 0xBE */
    s16 comDelayMax; /* 0xC0 */
    s16 comRoamRate; /* 0xC2 */
    s16 comReadyMin; /* 0xC4 */
    s16 comReadyRange; /* 0xC6 */
    s16 comReadyTimer; /* 0xC8 */
    s16 unkCA; /* 0xCA */
} M663_PLAYER; /* size 0xCC */

/* Each player's motions (lbl_1_bss_688). */
typedef struct M663Motion_s {
    HU3D_MOTIONID motId[8]; /* 0x00 */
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
} M663_MOTION; /* size 0x64 */

/* The model table (lbl_1_bss_750): 0-1 the players. */
typedef struct M663Model_s {
    HU3D_MODELID mdlId; /* 0x00 */
    s16 unk02; /* 0x02 */
    s16 unk04; /* 0x04 */
    s16 unk06; /* 0x06 */
    HuVecF pos; /* 0x08 */
    HuVecF rot; /* 0x14 */
    float scale; /* 0x20 */
} M663_MODEL; /* size 0x24 */

#define M663_MODEL_MAX 86

/* Pan (by x) and volume (by z) of a sound from where it is (fn_1_584C, fn_1_6018). */
typedef struct M663Sound_s {
    s16 min; /* 0x00 */
    s16 max; /* 0x02 */
    s16 mid; /* 0x04 */
    s16 pad06; /* 0x06 */
    float posMin; /* 0x08 */
    float posMax; /* 0x0C */
} M663_SOUND; /* size 0x10 */

/* The particle effects' work, one per particle (fn_1_49F8, fn_1_5294). */
typedef struct M663PartWork_s {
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
} M663_PARTWORK; /* size 0x3C */

/* lbl_1_bss_1368 */
typedef struct M663Particle_s {
    HU3D_MODELID id[2]; /* 0x00 */
    s16 num[2]; /* 0x04 */
    M663_PARTWORK *work[2]; /* 0x08 */
} M663_PARTICLE; /* size 0x10 */

/* The game's shared state (lbl_1_bss_424). */
typedef struct M663Game_s {
    u8 unk00[8]; /* 0x00 */
    s16 unk08; /* 0x08 */
    s16 unk0A; /* 0x0A */
    s16 unk0C; /* 0x0C */
    s16 unk0E; /* 0x0E */
    s16 unk10; /* 0x10 */
    s16 unk12; /* 0x12 */
    s16 unk14; /* 0x14 */
    s16 unk16; /* 0x16 */
    M663_PAD pad[4]; /* 0x18 */
    MGTIMER *timer; /* 0x68 */
    s32 unk6C; /* 0x6C */
    s16 time; /* 0x70 */
    s16 unk72; /* 0x72 */
    float unk74; /* 0x74 */
    s16 unk78; /* 0x78 */
    s16 unk7A; /* 0x7A */
    u8 unk7C[4]; /* 0x7C */
    s32 bgmNo; /* 0x80 */
    s32 bgmId; /* 0x84 */
    s32 jingleNo; /* 0x88 */
    s32 jingleId; /* 0x8C */
    u8 unk90[4]; /* 0x90 */
    s32 seNo[4]; /* 0x94 */
    s16 seF[4]; /* 0xA4 */
    M663_SOUND sound[2]; /* 0xAC */
} M663_GAME; /* size 0xCC */

/* The cameras (lbl_1_bss_1428). */
typedef struct M663Camera_s {
    s32 no; /* 0x00 */
    HuVecF pos; /* 0x04 */
    HuVecF rot; /* 0x10 */
    HuVecF center; /* 0x1C */
    HuVecF up; /* 0x28 */
    HuVecF unk34; /* 0x34 */
    float zoom; /* 0x40 */
    float aspect; /* 0x44 */
    float vpX; /* 0x48 */
    float vpY; /* 0x4C */
    float vpW; /* 0x50 */
    float vpH; /* 0x54 */
    float fov; /* 0x58 */
} M663_CAMERA; /* size 0x5C */

typedef struct M663CameraInit_s {
    HuVecF center; /* 0x00 */
    HuVecF rot; /* 0x0C */
    float zoom; /* 0x18 */
    float aspect; /* 0x1C */
    float vpX; /* 0x20 */
    float vpY; /* 0x24 */
    float vpW; /* 0x28 */
    float vpH; /* 0x2C */
    float fov; /* 0x30 */
} M663_CAMERAINIT; /* size 0x34 */

typedef struct M663CameraWork_s {
    M663_CAMERA cam[4]; /* 0x000 */
    u8 unk170[8]; /* 0x170 */
} M663_CAMERAWORK; /* size 0x178 */

/* The global light (lbl_1_bss_13EC). */
typedef struct M663Light_s {
    HU3D_LIGHTID id; /* 0x00 */
    s16 pad02; /* 0x02 */
    HuVecF pos; /* 0x04 */
    HuVecF rot; /* 0x10 */
    HuVecF target; /* 0x1C */
    HuVecF dir; /* 0x28 */
    float dist; /* 0x34 */
    GXColor color; /* 0x38 */
} M663_LIGHT; /* size 0x3C */

/* The shadow camera (lbl_1_bss_139C). */
typedef struct M663Shadow_s {
    HuVecF pos; /* 0x00 */
    HuVecF rot; /* 0x0C */
    HuVecF target; /* 0x18 */
    HuVecF unk24; /* 0x24 */
    HuVecF up; /* 0x30 */
    HuVecF unk3C; /* 0x3C */
    float dist; /* 0x48 */
    float tpLvl; /* 0x4C */
} M663_SHADOW; /* size 0x50 */

/* The projected texture (lbl_1_bss_1378). */
typedef struct M663Projection_s {
    s16 id; /* 0x00 */
    HuVecF target; /* 0x04 */
    HuVecF rot; /* 0x10 */
    float dist; /* 0x1C */
    float tpLvl; /* 0x20 */
} M663_PROJECTION; /* size 0x24 */

/* The players' actors (lbl_1_bss_418). */
typedef struct M663Actor_s {
    HU3D_MODELID colMdlId; /* 0x00 */
    MGPLAYER *player[2]; /* 0x04 */
} M663_ACTOR; /* size 0x0C */

/* lbl_1_bss_378 */
typedef struct M663Bird_s {
    s16 unk00; /* 0x00 */
    s16 unk02; /* 0x02 */
    s16 unk04; /* 0x04 */
    s16 unk06; /* 0x06 */
    s16 unk08; /* 0x08 */
    char *objName; /* 0x0C */
    s16 unk10; /* 0x10 */
    float unk14; /* 0x14 */
    float unk18; /* 0x18 */
    s16 unk1C; /* 0x1C */
    s16 unk1E; /* 0x1E */
} M663_BIRD; /* size 0x20 */

/* lbl_1_bss_350 */
typedef struct M663Unk350_s {
    s16 grpId; /* 0x00 */
    HuVec2f pos; /* 0x04 */
    HuVec2f scale; /* 0x0C */
} M663_UNK350; /* size 0x14 */

/* lbl_1_bss_120 */
typedef struct M663Unk120_s {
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
} M663_UNK120; /* size 0x28 */

/* lbl_1_bss_0 */
typedef struct M663Unk0_s {
    s16 unk00; /* 0x00 */
    s16 unk02; /* 0x02 */
    s16 unk04; /* 0x04 */
    s16 unk06; /* 0x06 */
    s16 unk08; /* 0x08 */
    float unk0C; /* 0x0C */
    float unk10; /* 0x10 */
    float unk14; /* 0x14 */
    float unk18; /* 0x18 */
    float unk1C; /* 0x1C */
    float unk20; /* 0x20 */
    HuVecF unk24; /* 0x24 */
} M663_UNK0; /* size 0x30 */

/* m663.c (0x0-) */
void ObjectSetup(void);
void fn_1_124(s16 mode, s16 frameNo);
void fn_1_2A4(s16 mode, s16 frameNo);
void fn_1_2D0(s16 mode, s16 frameNo);
void fn_1_2FC(s16 mode, s16 frameNo);
void fn_1_328(s16 mode, s16 frameNo);
void fn_1_354(s16 mode, s16 frameNo);
void fn_1_380(s16 mode, s16 frameNo);
void fn_1_3AC(s16 mode, s16 frameNo);
void fn_1_3D8(s16 mode, s16 frameNo);
void fn_1_404(OMOBJ *obj);
void fn_1_408(void);
void fn_1_754(void);
void fn_1_D14(void);
void fn_1_EF0(void);
void fn_1_FE8(void);
void fn_1_17E0(s16 no);
void fn_1_1C90(s16 no);
void fn_1_1CC4(void);
void fn_1_1E98(void);
void fn_1_2104(void);
void fn_1_2214(void);
void fn_1_2538(void);
void fn_1_2700(void);
void fn_1_2A00(void);
void fn_1_3588(void);
s16 fn_1_38D4(float *value, float div, float start, float end);
MGTIMER *fn_1_39F4(int type, int maxTime, int endTime, float x, float y);
void fn_1_3A68(MGTIMER *timer);
BOOL fn_1_3A94(MGTIMER *timer);
void fn_1_3ABC(MGTIMER *timer);
void fn_1_3AF4(s16 padNo, s16 min, s16 max);
void fn_1_3D8C(s16 padNo, s16 no);
s16 fn_1_44F8(s16 mdlId, s16 lightId);
s16 fn_1_4610(s16 mdlId, s16 lightId);
float fn_1_46A8(float max);
void fn_1_4720(void);
void fn_1_49F8(HuVecF *pos, float angle);
void fn_1_4FA8(void);
s16 fn_1_5094(s16 no, s16 parManId, HuVecF pos, HuVecF vel, float scale, s16 time, M663_PARTWORK *work);
void fn_1_5294(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx);
void fn_1_54C8(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx);
void fn_1_56E8(HU3D_MODEL *model, Mtx *mtx);
/* fn_1_584C (void) is called unprototyped by game.c (fn_1_6CB8): not declared here */
void fn_1_5D14(void);
void fn_1_5E58(void);
void fn_1_5EBC(void);
void fn_1_5F0C(s16 bgmF, s16 speed);
void fn_1_5FB8(s16 bgmF);
void fn_1_6018(s16 no, s16 type, HuVecF *pos);
void fn_1_64A4(s16 no, s16 pan);
void fn_1_6534(s16 no, s16 pitch);
void fn_1_65C4(s16 no, s16 vol);
void fn_1_6654(s16 no);
void fn_1_671C(s16 no);
void fn_1_67E4(void);

/* game.c (0x6804-) */
s32 fn_1_6804(void);
s16 fn_1_6A20(void);
void fn_1_69E8(void);
void fn_1_6CB8(void);
void fn_1_7EFC(void);
void fn_1_8528(s16 mode);
void fn_1_8B04(M663_PLAYER *player);
void fn_1_900C(void);
void fn_1_91D8(void);
int fn_1_94E0(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b);
void fn_1_959C(MGACTOR *actor, int param);
s16 fn_1_95D0(M663_PLAYER *player);
void fn_1_987C(void);

/* stage.c (0x9EC8-) */
s32 fn_1_9EC8(void);
/* fn_1_A464 (s16) is called unprototyped by m663.c: not declared here */
s32 fn_1_A4A8(void);
void fn_1_A4E8(void);
void fn_1_A85C(void);
void fn_1_ABF0(void);
void fn_1_AEAC(void);
s32 fn_1_B590(void);

/* end.c (0xBCC8-) */
s32 fn_1_BCC8(void);
/* fn_1_BD14 (s16) is called unprototyped by m663.c: not declared here */
s32 fn_1_BD58(void);
s32 fn_1_BFC0(void);
s32 fn_1_BFE8(void);
s32 fn_1_C05C(void);

/* com.c (0xC4F8-) */
void fn_1_C4F8(void);
void fn_1_C744(void);
s16 fn_1_C820(M663_PLAYER *player, s16 stopF);
s16 fn_1_C974(M663_PLAYER *player);
s16 fn_1_CEB4(M663_PLAYER *player);
void fn_1_D2AC(M663_PLAYER *player);

/* score.c (0xD83C-) */
void fn_1_D83C(void);
void fn_1_DC48(void);

extern M663_CAMERAWORK lbl_1_bss_1428;
extern M663_LIGHT lbl_1_bss_13EC;
extern M663_SHADOW lbl_1_bss_139C;
extern M663_PROJECTION lbl_1_bss_1378;
extern M663_PARTICLE lbl_1_bss_1368;
extern M663_MODEL lbl_1_bss_750[M663_MODEL_MAX];
extern M663_MOTION lbl_1_bss_688[2];
extern M663_PLAYER lbl_1_bss_4F0[2];
extern M663_GAME lbl_1_bss_424;
extern M663_ACTOR lbl_1_bss_418;
extern M663_BIRD lbl_1_bss_378[5];
extern M663_UNK350 lbl_1_bss_350[2];
extern M663_UNK120 lbl_1_bss_120[14];
extern M663_UNK0 lbl_1_bss_0[6];

/* Start a motion shift (M663_MOTION.shift*). */
#define M663_MOTSET(no, mot, start, shift, attr, attrReset_) \
    lbl_1_bss_688[no].shiftMode = 1;                         \
    lbl_1_bss_688[no].shiftNo = mot;                         \
    lbl_1_bss_688[no].shiftStart = start;                    \
    lbl_1_bss_688[no].shiftEnd = shift;                    \
    lbl_1_bss_688[no].shiftAttr = attr;                      \
    lbl_1_bss_688[no].attrReset = attrReset_

#endif
