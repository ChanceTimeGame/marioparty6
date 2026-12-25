#ifndef _REL_MIKEACTDLL_H
#define _REL_MIKEACTDLL_H

#include "game/actman.h"
#include "game/audio.h"
#include "game/charman.h"
#include "game/data.h"
#include "game/gamemes.h"
#include "game/gamework.h"
#include "game/hsfex.h"
#include "game/hu3d.h"
#include "game/memory.h"
#include "game/mgtimer.h"
#include "game/mic.h"
#include "game/object.h"
#include "game/pad.h"
#include "game/process.h"
#include "game/sprite.h"
#include "game/window.h"
#include "game/wipe.h"
#include "dolphin.h"

/* frandmod was called without a prototype: game/frand.h stays out of these files */
int frandmod();
u32 frand(void);

#define MIKE_PLAYER_MAX 4
#define MIKE_LANE_MAX 3
#define MIKE_BLOCK_MAX 256
#define MIKE_MAP_MAX 3

/* MIKE_PLAYER.flag */
#define MIKE_PLAYER_STAR 0x1       /* holds the star */
#define MIKE_PLAYER_DEAD 0x2
#define MIKE_PLAYER_INV 0x4        /* invincible (star block) */
#define MIKE_PLAYER_DASH 0x8       /* top speed */
#define MIKE_PLAYER_ACT 0x1000     /* walking for an action */
#define MIKE_PLAYER_STOP 0x2000    /* takes no commands */

/* MIKE_BLOCK.type */
#define MIKE_BLOCK_ACTOR 0         /* an actor */
#define MIKE_BLOCK_MAP 1           /* a model with a collision map */
#define MIKE_BLOCK_MODEL 2         /* a model only */

typedef struct MikePlayer_s MIKE_PLAYER;
typedef void (*MIKE_PLAYER_FUNC)(MIKE_PLAYER *playerP);

/* A player (size 0x5C) */
struct MikePlayer_s {
    MGPLAYER *mgPlayer; /* 0x00 */
    s16 no; /* 0x04 */
    s16 charNo; /* 0x06 */
    s16 flag; /* 0x08 */
    s16 walk; /* 0x0A: 0 standing, 1 forward, 2 back */
    s16 level; /* 0x0C: speed level */
    float speed; /* 0x10 */
    float angle; /* 0x14 */
    s16 levelCnt; /* 0x18 */
    u32 idleTime; /* 0x1C */
    s16 dashTime; /* 0x20 */
    s16 invTime; /* 0x22 */
    s16 lane; /* 0x24 */
    s16 laneNext; /* 0x26 */
    HuVecF pos; /* 0x28: last frame's position */
    s32 stopTime; /* 0x34 */
    s16 mode; /* 0x38 */
    MIKE_PLAYER_FUNC func; /* 0x3C */
    s32 modeTime; /* 0x40 */
    s16 modeStep; /* 0x44 */
    u16 btnDown; /* 0x46 */
    u16 btn; /* 0x48 */
    u32 dustTime; /* 0x4C: when the last dust came up */
    s32 unk50[3]; /* 0x50 */
};

/* The star (size 0x1C) */
typedef struct MikeStar_s {
    MGACTOR *actor; /* 0x00 */
    MIKE_PLAYER *player; /* 0x04: who holds it, or NULL */
    HuVecF pos; /* 0x08 */
    s16 state; /* 0x14: 1 held, 2 dropped */
    s32 unk18; /* 0x18 */
} MIKE_STAR;

/* A stage object (size 0x30) */
typedef struct MikeBlock_s {
    s16 type; /* 0x00: MIKE_BLOCK_... */
    s16 flag; /* 0x02: 1 used */
    HU3D_MODELID mdlId; /* 0x04 */
    HuVecF pos; /* 0x08 */
    MGACTOR *actor; /* 0x14 */
    s16 mapNo; /* 0x18: number of the collision map */
    HU3D_MODELID mapMdlId; /* 0x1A */
    u32 mask; /* 0x1C: collision map mask */
    s32 hit; /* 0x20 */
    s32 param; /* 0x24 */
    s32 unk28; /* 0x28 */
    s32 unk2C; /* 0x2C */
} MIKE_BLOCK;

/* One player motion (size 0xC) */
typedef struct MikeMotion_s {
    u16 motNo; /* 0x00 */
    u16 overlayNo; /* 0x02: or -1 */
    float shiftTime; /* 0x04 */
    u32 attr; /* 0x08 */
} MIKE_MOTION;

/* An enemy that jumps out of the ground, map 1 (fn_1_131A4) (size 0x28) */
typedef struct MikeEnemy_s {
    MGACTOR *actor; /* 0x00 */
    s16 state; /* 0x04 */
    HuVecF pos; /* 0x08 */
    float ofsY; /* 0x14 */
    s16 blockNo; /* 0x18 */
    s16 actorBlockNo; /* 0x1A */
    HU3D_MODELID mdlId; /* 0x1C */
    s16 motId[2]; /* 0x1E */
    HU3D_MODELID holeMdlId; /* 0x22 */
    HU3D_MODELID effMdlId; /* 0x24 */
    s16 effTime; /* 0x26 */
} MIKE_ENEMY;

/* A cannon that follows the players, map 3 (fn_1_20808) (size 0x28) */
typedef struct MikeCannon_s {
    s16 baseBlockNo; /* 0x00 */
    s16 blockNo; /* 0x02 */
    HU3D_MODELID wheelMdlId[4]; /* 0x04 */
    s16 state; /* 0x0C */
    s16 lane; /* 0x0E */
    s16 time; /* 0x10 */
    float wheelRot; /* 0x14 */
    float endX; /* 0x18 */
    float oldX; /* 0x1C */
    s32 moveSe; /* 0x20 */
    s32 turnSe; /* 0x24 */
} MIKE_CANNON;

/* One puff of a cannon ball's trail (size 0xC) */
typedef struct MikeSmoke_s {
    HU3D_MODELID mdlId; /* 0x00 */
    s16 state; /* 0x02 */
    float scale; /* 0x04 */
    float tpLvl; /* 0x08 */
} MIKE_SMOKE;

/* A cannon ball, map 3 (fn_1_20188) (size 0x18C) */
typedef struct MikeShot_s {
    HU3D_MODELID mdlId; /* 0x00 */
    float dist; /* 0x04 */
    s16 state; /* 0x08 */
    s16 time; /* 0x0A */
    MIKE_SMOKE smoke[32]; /* 0x0C */
} MIKE_SHOT;

/* One fire ball of a burner (size 0x2C) */
typedef struct MikeFire_s {
    HU3D_MODELID mdlId; /* 0x00 */
    HuVecF pos; /* 0x04 */
    HuVecF vel; /* 0x10 */
    float scale; /* 0x1C */
    float tpLvl; /* 0x20 */
    u32 time; /* 0x24 */
    s16 state; /* 0x28 */
} MIKE_FIRE;

/* A burner, map 3 (fn_1_21304) (size 0x388) */
typedef struct MikeBurner_s {
    s16 state; /* 0x00 */
    s16 blockNo; /* 0x02 */
    s16 blockNo2; /* 0x04 */
    s16 type; /* 0x06 */
    s32 breakF; /* 0x08 */
    s32 hitF; /* 0x0C */
    MIKE_FIRE fire[20]; /* 0x10 */
    s16 fireNum; /* 0x380 */
    s16 time; /* 0x382 */
    s32 seNo; /* 0x384 */
} MIKE_BURNER;

/* One icon of the counter (size 0xC) */
typedef struct MikeIcon_s {
    s32 state; /* 0x00 */
    s32 unk04; /* 0x04 */
    s32 time; /* 0x08 */
} MIKE_ICON;

typedef void (*MIKE_MODE_FUNC)(void);
typedef void (*MIKE_MAP_FUNC)(void);

/* mikeact.c: main sequence, microphone, pause (0x0) */
extern s32 lbl_1_bss_30; /* frames since the start */
extern u16 lbl_1_bss_34; /* map number */
extern MGTIMER *lbl_1_bss_3C;
extern u16 lbl_1_bss_6A; /* game mode: 0 opening, 1 play, 2 goal, 3 lost, 4 and 5 leaving */
extern OMOBJMAN *lbl_1_bss_6C;

/* camera.c (0x3208) */
extern s32 lbl_1_bss_88; /* wide view */

/* player.c (0x3FC4) */
extern MIKE_PLAYER *lbl_1_bss_B8; /* the player who hears the commands */
extern MIKE_PLAYER *lbl_1_bss_C4[MIKE_PLAYER_MAX];
extern HuVecF lbl_1_data_2E0[MIKE_PLAYER_MAX]; /* where the players start */
extern MIKE_MOTION lbl_1_data_310[];
extern float lbl_1_data_42C[MIKE_LANE_MAX]; /* z of the lanes */

/* 0xC2C0 and later */
extern MIKE_STAR *lbl_1_bss_F0;
extern s16 lbl_1_bss_1AA;
extern s16 lbl_1_bss_1B4; /* a block that a player stands in front of at the end */
extern MIKE_BLOCK lbl_1_bss_1B8[MIKE_BLOCK_MAX];
extern HU3D_MODELID lbl_1_bss_31BA[256]; /* models of the collision maps */

void ObjectSetup(void);
void fn_1_1C0(void);
void fn_1_220(void);
void fn_1_250(OMOBJ *obj);
void fn_1_300(MIKE_MAP_FUNC func); /* called before the actors move */
void fn_1_310(MIKE_MAP_FUNC func); /* called after the actors moved */
void fn_1_320(void);
void fn_1_534(void);
void fn_1_598(void);
void fn_1_634(void);
void fn_1_A10(void);
void fn_1_AC8(void);
void fn_1_B4C(void);
void fn_1_17C4(HUMC_RESPONSE *resp);
void fn_1_1998(void);
void fn_1_1AE4(void);
void fn_1_1B40(s16 ctxNo, HUMC_CONTEXT_CALLBACK func); /* listen for a context's words */
void fn_1_1BF4(void); /* stop listening */
s16 fn_1_1C5C(void); /* the context listened for, or -1 */
void fn_1_1C6C(void); /* save the listener */
void fn_1_1CD0(void); /* restore it */
void fn_1_1E1C(u32 mesBase, s16 num); /* show the words */
void fn_1_1E78(void);
void fn_1_1F5C(void);
BOOL fn_1_1F70(void);
void fn_1_1F94(void);
void fn_1_1FD4(void);
void fn_1_20E8(void);
void fn_1_2164(BOOL enableF); /* allow the pause */
void fn_1_21A0(void); /* pause */
void fn_1_2220(void);
void fn_1_2390(void);
void fn_1_2548(void);
void fn_1_2FB4(HUMC_RESPONSE *resp);
s32 fn_1_3024(HuVecF *pos);
s32 fn_1_30A0(HuVecF *pos, s32 seId); /* sound effect at pos */
s32 fn_1_30E4(s32 seId);
void fn_1_3128(s32 seNo); /* stop a sound effect */
void fn_1_3150(s16 streamId);
void fn_1_317C(s16 streamId);
void fn_1_31C8(void);
void fn_1_3208(void);
void fn_1_34C0(void);
void fn_1_35A0(s16 time); /* shake the camera */
void fn_1_3608(void);
void fn_1_36E4(s16 mode); /* 1: the camera stays */
void fn_1_36F4(OMOBJ *obj);
void fn_1_3CE8(void);
void fn_1_3D50(Mtx mtx); /* rotation of the camera about y */
void fn_1_3FC4(void);
void fn_1_40A0(s16 playerNo);
void fn_1_4518(COL_NARROW_HOOK hook);
void fn_1_45A0(MGACTOR_CORRECT_HOOK hook);
void fn_1_45B0(MIKE_PLAYER *playerP, s32 flag); /* set */
void fn_1_45C4(MIKE_PLAYER *playerP, s32 flag); /* clear */
s32 fn_1_45D8(MIKE_PLAYER *playerP, s32 flag); /* test */
void fn_1_45E4(MIKE_PLAYER *playerP);
void fn_1_46B4(MIKE_PLAYER *playerP);
s16 fn_1_477C(MIKE_PLAYER *playerP); /* the lane the player is on, or -1 */
float fn_1_483C(MIKE_PLAYER *playerP, HuVecF *pos);
void fn_1_48B8(MIKE_PLAYER *playerP, HuVecF *pos); /* turn to pos */
MIKE_PLAYER *fn_1_495C(s16 charNo);
void fn_1_49D0(MIKE_PLAYER *playerP);
BOOL fn_1_4A20(void);
void fn_1_4A70(MIKE_PLAYER *playerP); /* the player is hit */
void fn_1_4BE4(MIKE_PLAYER *playerP, HuVecF *pos);
void fn_1_4C84(HuVecF *pos);
void fn_1_4D6C(MIKE_PLAYER *playerP, s32 onF);
void fn_1_4E78(OMOBJ *obj);
void fn_1_4F3C(MIKE_PLAYER *playerP);
void fn_1_4FAC(s32 onF);
void fn_1_4FB0(OMOBJ *obj);
void fn_1_50C8(MIKE_PLAYER *playerP);
void fn_1_52D8(MIKE_PLAYER *playerP);
void fn_1_5468(MIKE_PLAYER *playerP);
void fn_1_55E8(MIKE_PLAYER *playerP, s16 command);
void fn_1_5AD8(MIKE_PLAYER *playerP, s16 walk);
void fn_1_5B4C(MIKE_PLAYER *playerP, s16 walk);
void fn_1_5BC8(MIKE_PLAYER *playerP, s32 invF);
BOOL fn_1_5C0C(MIKE_PLAYER *playerP, s16 mode);
void fn_1_5E98(MIKE_PLAYER *playerP);
void fn_1_5F48(MIKE_PLAYER *playerP);
void fn_1_6000(MIKE_PLAYER *playerP);
void fn_1_60E4(MIKE_PLAYER *playerP);
void fn_1_6124(MGPLAYER *playerP, s16 motNo); /* set a motion of lbl_1_data_310 */
void fn_1_62D4(MGPLAYER *playerP, s16 motNo); /* the same, with the star's motions */
void fn_1_665C(MIKE_PLAYER *playerP, s16 motNo);
void fn_1_69EC(MIKE_PLAYER *playerP, s16 motNo);
BOOL fn_1_6A50(MIKE_PLAYER *playerP);
void fn_1_6AA8(MGPLAYER *playerP);
void fn_1_6AAC(MGPLAYER *playerP);
void fn_1_747C(MGPLAYER *playerP);
void fn_1_74D8(MGPLAYER *playerP);
void fn_1_9014(MGPLAYER *playerP);
float fn_1_9E68(float angle);
void fn_1_9F00(MGPLAYER *playerP);
void fn_1_A8F4(MGPLAYER *playerP);
void fn_1_AD6C(MGPLAYER *playerP);
void fn_1_B244(MGPLAYER *playerP);
void fn_1_B754(MGPLAYER *playerP);
void fn_1_BCF4(MGPLAYER *playerP);

/* stage and enemies; types other than the plain ones are a first reading */
void fn_1_C2C0(void);
void fn_1_C2E4(s16 no, HuVecF *pos);
void fn_1_C318(s16 no);
void fn_1_C348(s16 no);
float fn_1_C378(float start, float end, float time, float maxTime); /* linear, clamped */
float fn_1_C3BC(float value, float target, float weight); /* moves toward the target */
void fn_1_C3EC(s16 no, s16 dispF);
void fn_1_C468(s16 no, HuVecF *pos, GXColor *color);
void fn_1_CA6C(void);
void fn_1_CBE4(void);
void fn_1_CC3C(s16 no, s16 dispF);
void fn_1_D444(void);
void fn_1_D59C(void);
void fn_1_D5F4(s16 no, HuVecF *pos, s16 mode);
void fn_1_D950(void);
BOOL fn_1_D974(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b);
void fn_1_D990(MGACTOR *actorP, int param);
void fn_1_D994(void);
void fn_1_DB04(OMOBJ *obj);
void fn_1_DCEC(MIKE_PLAYER *playerP); /* the player takes the star */
void fn_1_DDFC(void); /* the star is dropped */
void fn_1_E0B8(s32 arg0);
float fn_1_E0C8(HuVecF *pos);
BOOL fn_1_E11C(MIKE_PLAYER *playerP); /* the player is near the star */
MIKE_PLAYER *fn_1_E1F8(void);
void fn_1_E208(void);
void fn_1_E2C8(void);
void fn_1_E308(void);
void fn_1_E648(s32 dispF);
void fn_1_E6AC(OMOBJ *obj);
void fn_1_E780(OMOBJ *obj);
void fn_1_EA08(s32 dispF);
void fn_1_EACC(void);
void fn_1_ED94(OMOBJ *obj);
void fn_1_F0B8(void);
s16 fn_1_F138(void);
void fn_1_F148(void);
void fn_1_F188(void);
void fn_1_F1F8(void);
void fn_1_F2D8(s32 dispF);
void fn_1_F328(void);
void fn_1_F370(u32 mess, u16 time);
void fn_1_F420(u32 mess, u16 time);
void fn_1_F4F4(u32 mess);
void fn_1_F598(void);
void fn_1_F5BC(void);
void fn_1_F630(OMOBJ *obj);
void fn_1_F968(OMOBJ *obj);
HUSPR_GROUPID fn_1_FC80(u32 mess);
void fn_1_FE94(s32 dispF);
void fn_1_FECC(void);
HUSPR_GROUPID fn_1_FF58(u32 nameMes);
void fn_1_101C0(s16 mapNo);
void fn_1_105FC(void);
void fn_1_10770(s16 mode);
s16 fn_1_107EC(HU3D_MODELID mdlId); /* add a collision map */
s16 fn_1_10868(void);
s16 fn_1_1092C(MGACTOR *actorP, HuVecF *pos);
s16 fn_1_10AE0(HU3D_MODELID mdlId, HU3D_MODELID mapMdlId, HuVecF *pos);
s16 fn_1_10CFC(HU3D_MODELID mdlId, HuVecF *pos);
void fn_1_10E64(s16 blockNo);
void fn_1_10F38(s16 blockNo, HuVecF *pos);
void fn_1_10F68(s16 blockNo, HuVecF *pos);
void fn_1_10F98(s16 blockNo, u32 mask);
void fn_1_10FB4(s16 blockNo);
s16 fn_1_1106C(u32 actorNo); /* the block of an actor */
s16 fn_1_1110C(s16 mapNo); /* the block of a collision map */
void fn_1_111A8(HuVecF *posTbl, s32 num);
void fn_1_114A8(s16 mapNo);
void fn_1_11690(HuVecF *posTbl, s32 num);
void fn_1_118CC(OMOBJ *obj);
void fn_1_11B44(void);
BOOL fn_1_120E0(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b);
int fn_1_120E8(MGACTOR *actorP, int param); /* returns nothing, but retail declares it int */
BOOL fn_1_12380(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b);
BOOL fn_1_12388(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b);
BOOL fn_1_12390(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b);
BOOL fn_1_124FC(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b);
void fn_1_12690(OMOBJ *obj);
void fn_1_1277C(HuVecF *pos);
void fn_1_12804(void); /* map 1: create */
void fn_1_12E48(void); /* map 1: the rest */
void fn_1_131A4(OMOBJ *obj);
void fn_1_1381C(void);
void fn_1_13A8C(void);
void fn_1_13AD8(void);
void fn_1_13F40(void);
void fn_1_14970(HUMC_RESPONSE *resp);
void fn_1_14B48(void);
void fn_1_14B68(void);
void fn_1_14C14(void);
void fn_1_151D4(HUMC_RESPONSE *resp);
HU3D_MODELID fn_1_15818(HuVecF *pos);
BOOL fn_1_15B9C(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b);
int fn_1_15BA4(MGACTOR *actorP, int param); /* the same */
BOOL fn_1_1632C(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b);
BOOL fn_1_16334(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b);
BOOL fn_1_16624(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b);
BOOL fn_1_1662C(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b);
void fn_1_16804(OMOBJ *obj);
void fn_1_1698C(void); /* map 2: create */
void fn_1_17B5C(void); /* map 2: the rest */
void fn_1_18C54(void);
void fn_1_1A230(void);
void fn_1_1A234(void);
void fn_1_1AED4(HUMC_RESPONSE *resp);
void fn_1_1AFB0(void);
void fn_1_1AFD0(void);
void fn_1_1B2B8(void);
void fn_1_1C53C(HUMC_RESPONSE *resp);
void fn_1_1C7B4(void);
void fn_1_1C7D4(void);
void fn_1_1CDEC(void); /* map 3: create */
void fn_1_1D594(void); /* map 3: the rest */
void fn_1_1DB7C(OMOBJ *obj);
void fn_1_1DCF4(MGACTOR *actorP, int param);
void fn_1_1DD38(s16 blockNo, HuVecF *pos1, HuVecF *pos2);
BOOL fn_1_1DEE0(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b);
void fn_1_1E0C4(OMOBJ *obj);
void fn_1_1E29C(void);
void fn_1_1E2F0(void);
void fn_1_1ED4C(HUMC_RESPONSE *resp);
void fn_1_1F18C(void);
void fn_1_1FFE8(HUMC_RESPONSE *resp);
void fn_1_20188(OMOBJ *obj);
void fn_1_204F0(HuVecF *pos);
void fn_1_205EC(MIKE_SHOT *shotP);
void fn_1_20808(OMOBJ *obj);
void fn_1_2116C(OMOBJ *obj);
void fn_1_21304(OMOBJ *obj);
void fn_1_21590(MIKE_BURNER *burnerP, s16 dir);
void fn_1_217BC(MIKE_BURNER *burnerP);
void fn_1_21954(MIKE_BURNER *burnerP);

#endif
