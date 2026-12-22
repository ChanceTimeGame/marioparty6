#ifndef _REL_M619DLL_M619_H
#define _REL_M619DLL_M619_H

#include "game/audio.h"
#include "game/charman.h"
#include "game/data.h"
#include "game/flag.h"
#include "game/frand.h"
#include "game/gamework.h"
#include "game/hsfex.h"
#include "game/hu3d.h"
#include "game/memory.h"
#include "game/object.h"
#include "game/pad.h"
#include "game/seqman.h"
#include "game/sprite.h"
#include "game/wipe.h"
#include "dolphin.h"

struct M619Coll_s;
struct M619Player_s;

typedef void (*M619_COLLFUNC)(void *owner);
typedef s32 (*M619_COLLCHECK)(void *owner);
typedef void (*M619_COLLHIT)(struct M619Coll_s *coll, struct M619Coll_s *other, float dist);

/* M619_COLL.type */
#define M619_COLL_PLAYER 0
#define M619_COLL_LEG 1
#define M619_COLL_OBJ 3
#define M619_COLL_COM 4

/* A collision circle (size 0x48) */
typedef struct M619Coll_s {
    HuVecF *posP; /* 0x00 */
    HuVecF oldPos; /* 0x04 */
    HuVecF vel; /* 0x10 */
    HuVecF unk1C; /* 0x1C */
    float radius; /* 0x28 */
    s32 type; /* 0x2C */
    void *owner; /* 0x30 */
    M619_COLLFUNC func; /* 0x34 */
    M619_COLLCHECK check; /* 0x38 */
    M619_COLLHIT hit; /* 0x3C */
    struct M619Coll_s *prev; /* 0x40 */
    struct M619Coll_s *next; /* 0x44 */
} M619_COLL;

/* Three water rings that follow a position; the work keeps them in a list (size 0x40) */
typedef struct M619Ripple_s {
    HuVecF *posP; /* 0x00 */
    HuVecF pos[3]; /* 0x04 */
    HU3D_MODELID mdlId[3]; /* 0x28 */
    s32 time; /* 0x30 */
    s32 activeF; /* 0x34 */
    struct M619Ripple_s *next; /* 0x38 */
    struct M619Ripple_s *prev; /* 0x3C */
} M619_RIPPLE;

/* M619_EFFECT.mode */
#define M619_EFFECT_OFF 0
#define M619_EFFECT_START 0x10
#define M619_EFFECT_LOOP 0x11
#define M619_EFFECT_STOP 0x100

/* A particle effect (size 0x2C) */
typedef struct M619Effect_s {
    HuVecF pos; /* 0x00 */
    HuVecF rot; /* 0x0C */
    HuVecF *posP; /* 0x18 */
    HuVecF *rotP; /* 0x1C */
    s32 mode; /* 0x20 */
    s32 unk24; /* 0x24 */
    HU3D_MODELID mdlId; /* 0x28 */
} M619_EFFECT;

/* A splash: a model and its particles (size 0x3C) */
typedef struct M619Splash_s {
    HuVecF pos; /* 0x00 */
    M619_EFFECT effect; /* 0x0C */
    HU3D_MODELID mdlId; /* 0x38 */
} M619_SPLASH;

/* The float ring a player sits in (size 0x14) */
typedef struct M619Ring_s {
    HuVecF *posP; /* 0x00 */
    HuVecF *rotP; /* 0x04 */
    float angle; /* 0x08 */
    float time; /* 0x0C */
    HU3D_MODELID mdlId; /* 0x10 */
} M619_RING;

/* A COM player's target circle (size 0x68) */
typedef struct M619Com_s {
    HuVecF pos; /* 0x00 */
    HuVecF rot; /* 0x0C */
    M619_COLL coll; /* 0x18 */
    struct M619Player_s *player; /* 0x60 */
    s32 hitF; /* 0x64 */
} M619_COM;

/* A COM player's plan (size 0x18) */
typedef struct M619Ai_s {
    s32 mode; /* 0x00 */
    s32 turnTime; /* 0x04 */
    s32 turnTimeMax; /* 0x08 */
    s32 time; /* 0x0C */
    s32 timeMax; /* 0x10 */
    float angle; /* 0x14 */
} M619_AI;

typedef struct M619Player_s {
    OMOBJ *obj; /* 0x000 */
    M619_RING ring; /* 0x004 */
    M619_RIPPLE ripple; /* 0x018 */
    M619_COM com; /* 0x058 */
    M619_AI ai; /* 0x0C0 */
    M619_SPLASH splash; /* 0x0D8 */
    HuVecF pos; /* 0x114 */
    HuVecF rot; /* 0x120 */
    HuVecF target; /* 0x12C: where fn_1_C420 walks to */
    float angle; /* 0x138 */
    s32 walkTime; /* 0x13C */
    s32 activeF; /* 0x140 */
    s32 limitF; /* 0x144 */
    s32 downTime; /* 0x148 */
    s32 blinkTime; /* 0x14C */
    s32 outF; /* 0x150 */
    s32 readyF; /* 0x154 */
    HU3D_MODELID mdlId; /* 0x158 */
    HU3D_MOTIONID motId[8]; /* 0x15A */
    s16 playerNo; /* 0x16A */
    s16 charNo; /* 0x16C */
    s16 grpNo; /* 0x16E */
    s16 unk170; /* 0x170 */
    s16 padNo; /* 0x172 */
    s16 unk174; /* 0x174 */
    s16 unk176; /* 0x176 */
    s16 comF; /* 0x178 */
    s16 comDif; /* 0x17A */
    s16 mode; /* 0x17C */
    s16 moveF; /* 0x17E */
    M619_EFFECT effect[2]; /* 0x180 */
    HuVecF hookPos[2]; /* 0x1D8 */
    char *hookName[2]; /* 0x1F0 */
    s32 hookUpF[2]; /* 0x1F8 */
    M619_COLL coll; /* 0x200 */
} M619_PLAYER;

/* The tentacle that rises and grabs a player (size 0x2C) */
typedef struct M619Catch_s {
    M619_PLAYER *player; /* 0x00 */
    HuVecF pos; /* 0x04 */
    HuVecF rot; /* 0x10 */
    s32 mode; /* 0x1C */
    s32 time; /* 0x20 */
    float angle; /* 0x24 */
    HU3D_MODELID mdlId[2]; /* 0x28 */
} M619_CATCH;

/* A tentacle that strikes where a player is (size 0xFC) */
typedef struct M619Leg_s {
    M619_PLAYER *player; /* 0x00 */
    M619_RIPPLE ripple; /* 0x04 */
    M619_COLL coll; /* 0x44 */
    M619_SPLASH splash; /* 0x8C */
    HuVecF pos; /* 0xC8 */
    HuVecF rot; /* 0xD4 */
    s32 mode; /* 0xE0 */
    s32 time; /* 0xE4 */
    s32 type; /* 0xE8 */
    float radius; /* 0xEC */
    float angle; /* 0xF0 */
    HU3D_MODELID mdlId[2]; /* 0xF4 */
    s16 endF; /* 0xF8 */
} M619_LEG;

/* The Blooper in the middle (size 0x584) */
typedef struct M619Gesso_s {
    M619_CATCH catch[4]; /* 0x000 */
    M619_LEG leg[4]; /* 0x0B0 */
    M619_SPLASH splash; /* 0x4A0 */
    M619_EFFECT effect[3]; /* 0x4DC */
    HU3D_MODELID mdlId; /* 0x560 */
    s32 time; /* 0x564 */
    s32 mode; /* 0x568 */
    s32 type[2]; /* 0x56C */
    s32 moveTime; /* 0x574 */
    float mainTime; /* 0x578 */
    float posY; /* 0x57C */
    float scale; /* 0x580 */
} M619_GESSO;

/* Something that drifts towards the middle (size 0xE8) */
typedef struct M619Obj_s {
    HuVecF pos; /* 0x00 */
    HuVecF rot; /* 0x0C */
    HuVecF push; /* 0x18 */
    M619_RIPPLE ripple; /* 0x24 */
    M619_COLL coll; /* 0x64 */
    float rand; /* 0xAC */
    float angle; /* 0xB0 */
    float angleV; /* 0xB4 */
    float radius; /* 0xB8 */
    float speed; /* 0xBC */
    float velX; /* 0xC0 */
    float velZ; /* 0xC4 */
    float rotV; /* 0xC8 */
    s32 activeF; /* 0xCC */
    s32 type; /* 0xD0 */
    s32 time; /* 0xD4 */
    s32 inF; /* 0xD8 */
    s32 blinkTime; /* 0xDC */
    HU3D_MODELID mdlId[3]; /* 0xE0 */
} M619_OBJ;

/* Spawns the drifting objects (size 0x15EC) */
typedef struct M619Spawn_s {
    s32 time; /* 0x00 */
    s32 mode; /* 0x04 */
    s32 dir[4]; /* 0x08 */
    s32 type[3]; /* 0x18 */
    s32 dirNo; /* 0x24 */
    s32 typeNo; /* 0x28 */
    M619_OBJ obj[3][8]; /* 0x2C */
} M619_SPAWN;

/* Something thrown from the boat (size 0x48) */
typedef struct M619Drop_s {
    M619_EFFECT effect; /* 0x00 */
    HuVecF pos; /* 0x2C */
    s32 mode; /* 0x38 */
    s32 time; /* 0x3C */
    s32 no; /* 0x40 */
    HU3D_MODELID mdlId[2]; /* 0x44 */
} M619_DROP;

/* The boat that brings the players in the intro (size 0xCC) */
typedef struct M619Boat_s {
    HuVecF pos; /* 0x00 */
    HuVecF rot; /* 0x0C */
    M619_DROP drop[2]; /* 0x18 */
    float turn; /* 0xA8 */
    float angle; /* 0xAC */
    float radius; /* 0xB0 */
    float wave; /* 0xB4 */
    float flyY; /* 0xB8 */
    float waveY; /* 0xBC */
    float flyZ; /* 0xC0 */
    float baseZ; /* 0xC4 */
    HU3D_MODELID mdlId[2]; /* 0xC8 */
} M619_BOAT;

typedef struct M619Camera_s {
    HuVecF pos; /* 0x00 */
    HuVecF target; /* 0x0C */
    float angle; /* 0x18 */
    float quake; /* 0x1C */
} M619_CAMERA;

typedef struct M619Work_s {
    M619_PLAYER *player[4]; /* 0x0000 */
    M619_RIPPLE *ripple; /* 0x0010 */
    M619_GESSO gesso; /* 0x0014 */
    M619_SPAWN spawn; /* 0x0598 */
    M619_BOAT boat; /* 0x1B84 */
    s32 time; /* 0x1C50 */
    s32 stageF; /* 0x1C54 */
    s32 stageMode; /* 0x1C58 */
    s32 stageTime; /* 0x1C5C */
    s16 mainMode; /* 0x1C60 */
    s16 fadeInMode; /* 0x1C62 */
    s16 startMode; /* 0x1C64 */
    s16 preWinnerMode; /* 0x1C66 */
    s16 finishMode; /* 0x1C68 */
    s16 winnerMode; /* 0x1C6A */
    s16 winF[4]; /* 0x1C6C */
    s16 nightF; /* 0x1C74 */
    s16 flowF; /* 0x1C76 */
    s16 winNum; /* 0x1C78 */
    float alpha[4][10]; /* 0x1C7C */
    HU3D_MODELID mdlId[33]; /* 0x1D1C */
    HU3D_MODELID unk1D5E[1]; /* 0x1D5E */
    ANIMDATA *anim[1]; /* 0x1D60 */
    M619_CAMERA camera; /* 0x1D64 */
    s16 dropTime; /* 0x1D84 */
    s16 dropMode; /* 0x1D86 */
} M619_WORK;

typedef s32 (*M619_TASKFUNC)(void *arg);

struct M619TaskMan_s;

/* A queued per-frame task: func(arg) runs each frame until it returns nonzero (size 0x14) */
typedef struct M619Task_s {
    struct M619TaskMan_s *man; /* 0x00 */
    struct M619Task_s *prev; /* 0x04 */
    struct M619Task_s *next; /* 0x08 */
    M619_TASKFUNC func; /* 0x0C */
    void *arg; /* 0x10 */
} M619_TASK;

typedef struct M619TaskMan_s {
    M619_TASK *free; /* 0x00 */
    M619_TASK *head; /* 0x04 */
    M619_TASK *base; /* 0x08 */
} M619_TASKMAN;

/* m619.c, part 1 */
void ObjectSetup(void);
void fn_1_1E8(s16 mode, s16 frameNo);
void fn_1_250(s16 mode, s16 frameNo);
void fn_1_B60(s16 mode, s16 frameNo);
void fn_1_BD0(s16 mode, s16 frameNo);
void fn_1_D0C(s16 mode, s16 frameNo);
void fn_1_E84(s16 mode, s16 frameNo);
void fn_1_11A8(s16 mode, s16 frameNo);
void fn_1_12B4(s16 mode, s16 frameNo);
void fn_1_12B8(s16 mode, s16 frameNo);
void fn_1_12D8(M619_WORK *work);
void fn_1_1450(M619_WORK *work);
void fn_1_15CC(M619_WORK *work);
void fn_1_15D0(OMOBJ *obj);
void fn_1_1624(OMOBJ *obj);
void fn_1_1688(M619_WORK *work);
void fn_1_182C(M619_WORK *work);
void fn_1_1F60(M619_GESSO *gesso, M619_WORK *work);
void fn_1_2724(void *arg);
s32 fn_1_39E8(void *arg);
void fn_1_3A5C(M619_COLL *coll, M619_COLL *other, float dist);
void fn_1_3BFC(M619_LEG *leg, s32 type);
void fn_1_3C70(M619_WORK *work);
s32 fn_1_3CBC(void *arg);
void fn_1_4278(M619_GESSO *gesso);
void fn_1_449C(M619_GESSO *gesso, s32 type);
void fn_1_47A8(M619_WORK *work);
void fn_1_4900(M619_CAMERA *camera);
s32 fn_1_4B44(M619_WORK *work);
void fn_1_51EC(M619_RIPPLE *ripple, HuVecF *posP);
void fn_1_52E0(M619_RIPPLE *ripple);
void fn_1_535C(M619_WORK *work);
void fn_1_55BC(M619_RIPPLE *ripple, float scale, s32 type);
void fn_1_5774(M619_RIPPLE *ripple);
void fn_1_5780(M619_RIPPLE *ripple);
void fn_1_5794(HuVecF *pos);
void fn_1_5A80(M619_OBJ *obj, s32 type);
void fn_1_6140(M619_SPAWN *spawn);
void fn_1_61DC(M619_SPAWN *spawn);
void fn_1_6290(M619_SPAWN *spawn);
void fn_1_6344(M619_SPAWN *spawn);
void fn_1_69E8(M619_SPAWN *spawn);
void fn_1_6A8C(void *arg);

/* m619.c, part 2 */
s32 fn_1_7058(void *arg);
void fn_1_70E0(M619_COLL *coll, M619_COLL *other, float dist);
void fn_1_74E0(M619_OBJ *obj);
s32 fn_1_7640(void *arg);
void fn_1_7694(M619_WORK *work);
s32 fn_1_7748(void *arg);
void fn_1_77F4(M619_WORK *work);
void fn_1_792C(M619_COM *com, M619_PLAYER *player);
void fn_1_7A20(void *arg);
s32 fn_1_7D64(void *arg);
void fn_1_7D84(M619_COLL *coll, M619_COLL *other, float dist);
s32 fn_1_7F44(void *arg);
s32 fn_1_84D8(void *arg);
s32 fn_1_88F0(void *arg);
s32 fn_1_8A3C(void *arg);
void fn_1_8BC4(M619_BOAT *boat, M619_WORK *work);
void fn_1_9320(M619_BOAT *boat, float t);
void fn_1_9454(M619_BOAT *boat);
void fn_1_952C(M619_BOAT *boat);
void fn_1_962C(M619_BOAT *boat, float t);
void fn_1_9680(M619_BOAT *boat, float t);
void fn_1_9714(M619_WORK *work);
s32 fn_1_98F0(void *arg);
s32 fn_1_9C44(void *arg);
void fn_1_9EEC(M619_SPLASH *splash, s32 type);
void fn_1_A124(M619_SPLASH *splash, HuVecF pos);
s32 fn_1_A1F4(void *arg);

/* player.c (.text 0xA23C-0xC69C) */
void fn_1_A23C(OMOBJ *obj);
void fn_1_A614(OMOBJ *obj);
void fn_1_A674(M619_PLAYER *player);
void fn_1_A894(M619_PLAYER *player);
void fn_1_AEE4(M619_PLAYER *player);
void fn_1_B200(M619_PLAYER *player);
void fn_1_B3C0(M619_RING *ring, M619_PLAYER *player);
void fn_1_B3FC(M619_RING *ring, s32 upF);
void fn_1_B678(void *arg);
s32 fn_1_BADC(void *arg);
void fn_1_BB4C(M619_COLL *coll, M619_COLL *other, float dist);
void fn_1_C194(M619_PLAYER *player);
void fn_1_C1E8(M619_PLAYER *player, float angle);
s32 fn_1_C324(void *arg);
s32 fn_1_C3B4(void *arg);
s32 fn_1_C420(void *arg);
void fn_1_C628(M619_PLAYER *player);
void fn_1_C690(M619_AI *ai);

/* effect files (.text 0xC69C-0xE05C) */
void fn_1_C69C(M619_EFFECT *effect, HuVecF *posP, HuVecF *rotP);
HU3D_MODELID fn_1_C7E4(M619_EFFECT *effect, ANIMDATA *anim, s32 num);
void fn_1_C890(M619_EFFECT *effect);
void fn_1_C8CC(M619_EFFECT *effect);
void fn_1_C8D8(M619_EFFECT *effect, HuVecF pos);
void fn_1_C910(M619_EFFECT *effect, HuVecF rot);
void fn_1_C948(HU3D_MODEL *modelP, HU3D_PARTICLE *particleP, Mtx mtx);
void fn_1_CE20(M619_EFFECT *effect, HuVecF *posP, HuVecF *rotP);
void fn_1_D004(HU3D_MODEL *modelP, HU3D_PARTICLE *particleP, Mtx mtx);
void fn_1_D420(M619_EFFECT *effect, HuVecF *posP, HuVecF *rotP);
void fn_1_D604(HU3D_MODEL *modelP, HU3D_PARTICLE *particleP, Mtx mtx);
void fn_1_D9EC(M619_EFFECT *effect, HuVecF *posP, HuVecF *rotP);
void fn_1_DBD0(HU3D_MODEL *modelP, HU3D_PARTICLE *particleP, Mtx mtx);

/* coll.c (.text 0xE05C-0xE788) */
void fn_1_E05C(void);
void fn_1_E070(void);
void fn_1_E43C(M619_COLL *coll, void *owner, M619_COLLFUNC func, M619_COLLCHECK check, M619_COLLHIT hit, HuVecF *pos);
void fn_1_E4A4(M619_COLL *coll);
void fn_1_E508(M619_COLL *coll, float radius, s32 type);
void fn_1_E514(void);
M619_TASK *fn_1_E5B8(M619_TASKFUNC func, void *arg);
void fn_1_E620(M619_TASK **taskP);
void fn_1_E6AC(void);

#endif
