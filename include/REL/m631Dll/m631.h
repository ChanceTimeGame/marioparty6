#ifndef _REL_M631DLL_M631_H
#define _REL_M631DLL_M631_H

#include "game/audio.h"
#include "game/charman.h"
#include "game/data.h"
#include "game/flag.h"
#include "game/frand.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/memory.h"
#include "game/object.h"
#include "game/pad.h"
#include "game/seqman.h"
#include "game/wipe.h"
#include "dolphin.h"

struct M631Coll_s;

typedef void (*M631_COLLFUNC)(void *owner);
typedef s32 (*M631_COLLCHECK)(void *owner);
typedef void (*M631_COLLHIT)(struct M631Coll_s *coll, struct M631Coll_s *other, float dist);

/* A collision circle in the list fn_1_B004 returns (size 0x48) */
typedef struct M631Coll_s {
    HuVecF *posP; /* 0x00 */
    HuVecF oldPos; /* 0x04 */
    HuVecF vel; /* 0x10 */
    HuVecF unk1C; /* 0x1C */
    float radius; /* 0x28 */
    s32 type; /* 0x2C */
    void *owner; /* 0x30 */
    M631_COLLFUNC func; /* 0x34 */
    M631_COLLCHECK check; /* 0x38 */
    M631_COLLHIT hit; /* 0x3C */
    struct M631Coll_s *prev; /* 0x40 */
    struct M631Coll_s *next; /* 0x44 */
} M631_COLL;

/* The model a player's splash effect uses (size 0x10) */
typedef struct M631Effect_s {
    HuVecF pos; /* 0x00 */
    HU3D_MODELID mdlId; /* 0x0C */
} M631_EFFECT;

struct M631Man2_s;
struct M631Player_s;

/* A COM player's AI state; its circle steers the COM (size 0x98) */
typedef struct M631Com_s {
    M631_COLL coll; /* 0x00 (player 0x078) */
    HuVecF pos; /* 0x48 (player 0x0C0) */
    HuVecF vel; /* 0x54 (player 0x0CC) */
    HuVecF target; /* 0x60 (player 0x0D8) */
    s32 hitF; /* 0x6C (player 0x0E4) */
    s32 role; /* 0x70 (player 0x0E8) */
    s32 mode; /* 0x74 (player 0x0EC) */
    s32 ballF; /* 0x78 (player 0x0F0) */
    s32 time; /* 0x7C (player 0x0F4) */
    s32 unk80; /* 0x80 (player 0x0F8) */
    u8 unk84[8]; /* 0x84 (player 0x0FC) */
    float anglePrev; /* 0x8C (player 0x104) */
    float velScale; /* 0x90 (player 0x108) */
    struct M631Player_s *target2; /* 0x94 (player 0x10C) */
} M631_COM;

typedef struct M631Player_s {
    OMOBJ *obj; /* 0x000 */
    HuVecF pos; /* 0x004 */
    HuVecF rot; /* 0x010 */
    HuVecF vel; /* 0x01C */
    M631_COLL coll; /* 0x028 */
    HU3D_MODELID boatMdlId[2]; /* 0x070 */
    struct M631Man2_s *man2; /* 0x074 */
    M631_COM com; /* 0x078 */
    M631_EFFECT effect; /* 0x110 */
    s32 activeF; /* 0x120 */
    float angle; /* 0x124 */
    float unk128; /* 0x128 */
    float unk12C; /* 0x12C */
    HU3D_MODELID mdlId; /* 0x130 */
    HU3D_MOTIONID motId[8]; /* 0x132 */
    s16 playerNo; /* 0x142 */
    s16 charNo; /* 0x144 */
    s16 grpNo; /* 0x146 */
    s16 idx; /* 0x148 */
    s16 padNo; /* 0x14A */
    s16 unk14C; /* 0x14C */
    s16 unk14E; /* 0x14E */
    s16 comF; /* 0x150 */
    s16 comDif; /* 0x152 */
    s16 teamNo; /* 0x154 */
    s16 outF; /* 0x156 */
    s16 unk158; /* 0x158 */
    s16 unk15A; /* 0x15A */
    s16 unk15C; /* 0x15C */
    s16 unk15E; /* 0x15E */
    s16 unk160; /* 0x160 */
    s16 nightF; /* 0x162 */
} M631_PLAYER;

typedef struct M631Team_s {
    M631_PLAYER *player[3]; /* 0x00 */
    s32 num; /* 0x0C */
} M631_TEAM;

struct M631Man1_s;

/* Something that scrolls in from the right (16 in a pool) (size 0x70) */
typedef struct M631Node1_s {
    struct M631Man1_s *man; /* 0x00 */
    struct M631Node1_s *prev; /* 0x04 */
    struct M631Node1_s *next; /* 0x08 */
    M631_COLL coll; /* 0x0C */
    HuVecF pos; /* 0x54 */
    s32 type; /* 0x60 */
    s32 doneF; /* 0x64 */
    s16 unk68; /* 0x68 */
    s16 mode; /* 0x6A */
    s16 time; /* 0x6C */
    HU3D_MODELID mdlId; /* 0x6E */
} M631_NODE1;

typedef struct M631Man1_s {
    M631_NODE1 node[16]; /* 0x000 */
    M631_NODE1 *head; /* 0x700 */
    M631_NODE1 *free; /* 0x704 */
    s32 mode; /* 0x708 */
    s32 time; /* 0x70C */
    s32 count[5]; /* 0x710 */
} M631_MAN1;

/* Something that drops in with a splash (32 in a pool) (size 0x80) */
typedef struct M631Node2_s {
    struct M631Man2_s *man; /* 0x00 */
    struct M631Node2_s *prev; /* 0x04 */
    struct M631Node2_s *next; /* 0x08 */
    M631_COLL coll; /* 0x0C */
    HuVecF pos; /* 0x54 */
    HuVecF splashPos; /* 0x60 */
    s32 mode; /* 0x6C */
    s32 time; /* 0x70 */
    s32 splashType; /* 0x74 */
    HU3D_MODELID mdlId; /* 0x78 */
    HU3D_MODELID splashMdlId; /* 0x7A */
    s32 seNo; /* 0x7C */
} M631_NODE2;

typedef struct M631Man2_s {
    M631_NODE2 node[32]; /* 0x0000 */
    M631_NODE2 *head; /* 0x1000 */
    M631_NODE2 *free; /* 0x1004 */
} M631_MAN2;

/* A short-lived collision circle (wave push) (size 0x5C) */
typedef struct M631Node3_s {
    struct M631Node3_s *prev; /* 0x00 */
    struct M631Node3_s *next; /* 0x04 */
    HuVecF pos; /* 0x08 */
    M631_COLL coll; /* 0x14 */
} M631_NODE3;

/* Background scenery model (size 0x14) */
typedef struct M631Bg_s {
    HuVecF pos; /* 0x00 */
    float angle; /* 0x0C */
    HU3D_MODELID mdlId; /* 0x10 */
} M631_BG;

typedef struct M631Work_s {
    M631_PLAYER *player[4]; /* 0x0000 */
    M631_TEAM team[2]; /* 0x0010 */
    M631_MAN1 man1; /* 0x0030 */
    M631_MAN2 man2; /* 0x0754 */
    HU3D_MODELID mdlId[30]; /* 0x175C */
    HU3D_MODELID unk1798[1]; /* 0x1798 */
    s32 unk179C; /* 0x179C */
    M631_BG bg[5]; /* 0x17A0 */
    M631_NODE3 *head3; /* 0x1804 */
    M631_NODE3 *free3; /* 0x1808 */
    M631_NODE3 node3[32]; /* 0x180C */
    float rotA; /* 0x238C */
    float rotB; /* 0x2390 */
    float camAngle; /* 0x2394 */
    s32 camMoveF; /* 0x2398 */
    s32 camNo; /* 0x239C */
    s16 mainMode; /* 0x23A0 */
    s16 fadeInMode; /* 0x23A2 */
    s16 startMode; /* 0x23A4 */
    s16 preWinnerMode; /* 0x23A6 */
    s16 finishMode; /* 0x23A8 */
    s16 winnerMode; /* 0x23AA */
    s16 nightF; /* 0x23AC */
    s16 count; /* 0x23AE */
    s16 winTeam; /* 0x23B0 */
    s16 scrollF; /* 0x23B2 */
    s32 time; /* 0x23B4 */
    s16 unk23B8; /* 0x23B8 */
} M631_WORK;

typedef s32 (*M631_TASKFUNC)(void *arg);

struct M631TaskMan_s;

/* A queued per-frame task: func(arg) runs each frame until it returns nonzero (size 0x14) */
typedef struct M631Task_s {
    struct M631TaskMan_s *man; /* 0x00 */
    struct M631Task_s *prev; /* 0x04 */
    struct M631Task_s *next; /* 0x08 */
    M631_TASKFUNC func; /* 0x0C */
    void *arg; /* 0x10 */
} M631_TASK;

typedef struct M631TaskMan_s {
    M631_TASK *free; /* 0x00 */
    M631_TASK *head; /* 0x04 */
    M631_TASK *base; /* 0x08 */
} M631_TASKMAN;

/* Part 1 */
void ObjectSetup(void);
void fn_1_1F8(s16 mode, s16 frameNo);
void fn_1_248(s16 mode, s16 frameNo);
void fn_1_4FC(s16 mode, s16 frameNo);
void fn_1_560(s16 mode, s16 frameNo);
void fn_1_644(s16 mode, s16 frameNo);
void fn_1_990(s16 mode, s16 frameNo);
void fn_1_10A0(s16 mode, s16 frameNo);
void fn_1_1214(s16 mode, s16 frameNo);
void fn_1_1218(s16 mode, s16 frameNo);
void fn_1_121C(M631_WORK *work);
void fn_1_1374(M631_WORK *work);
void fn_1_14D0(M631_WORK *work);
void fn_1_162C(M631_WORK *work);
void fn_1_174C(OMOBJ *obj);
void fn_1_17C8(OMOBJ *obj);
void fn_1_1830(M631_WORK *work);
void fn_1_1F78(M631_WORK *work);
void fn_1_228C(HU3D_MODELID *mdlId);
float fn_1_2528(void);
void fn_1_2588(M631_MAN1 *man);
void fn_1_264C(M631_NODE1 *node);
M631_NODE1 *fn_1_2798(M631_MAN1 *man);
void fn_1_27E8(M631_NODE1 *node);
void fn_1_2868(void *arg);
s32 fn_1_2A84(void *arg);
void fn_1_2B60(M631_COLL *coll, M631_COLL *other, float dist);
void fn_1_2B64(M631_MAN1 *man);
M631_MAN2 *fn_1_2E9C(void);
void fn_1_2EC4(M631_MAN2 *man);
void fn_1_2F5C(M631_NODE2 *node);
M631_NODE2 *fn_1_31D8(M631_MAN2 *man);
void fn_1_3228(M631_NODE2 *node);
void fn_1_32C8(void *arg);
s32 fn_1_3690(void *arg);
void fn_1_3704(M631_NODE2 *node, s32 type);
s32 fn_1_37FC(void *arg);
void fn_1_38E8(M631_COLL *coll, M631_COLL *other, float dist);
void fn_1_3B44(M631_PLAYER *player);
void fn_1_3B7C(HuVecF *pos);
void fn_1_3BC4(void);
void fn_1_3BF4(M631_EFFECT *effect);
void fn_1_3D00(M631_WORK *work);
void fn_1_3E60(M631_WORK *work);
void fn_1_40BC(M631_BG *bg, s32 no);
void fn_1_449C(M631_WORK *work);
M631_PLAYER *fn_1_469C(HuVecF pos);
s32 fn_1_48D4(HuVecF *pos);
void fn_1_49B4(void);
void fn_1_4A34(HuVecF pos, float radius, M631_COLL *self);
void fn_1_4DD4(HuVecF pos, float radius);
void fn_1_4EA4(M631_NODE3 *node);
void fn_1_4F18(void *arg);
s32 fn_1_4F6C(void *arg);
void fn_1_5010(M631_COLL *coll, M631_COLL *other, float dist);
void fn_1_5014(HuVecF *pos);
void fn_1_5054(void);
void fn_1_5084(void);
s16 fn_1_50B4(void);
void fn_1_50DC(HuVecF *pos, float dist);
s32 fn_1_51D0(float x);
void fn_1_5284(OMOBJ *obj);
void fn_1_55CC(OMOBJ *obj);
void fn_1_56B0(M631_PLAYER *player);

/* Part 2 */
void fn_1_5870(M631_PLAYER *player);
void fn_1_5AAC(M631_PLAYER *player, s32 idx, s32 teamNo);
void fn_1_5BBC(M631_PLAYER *player);
void fn_1_5E5C(M631_PLAYER *player);
void fn_1_5F20(M631_PLAYER *player);
void fn_1_6090(M631_PLAYER *player);
void fn_1_636C(M631_PLAYER *player);
void fn_1_6694(M631_PLAYER *player);
void fn_1_66DC(M631_PLAYER *player);
void fn_1_6724(void *arg);
s32 fn_1_674C(void *arg);
void fn_1_6A14(M631_COLL *coll, M631_COLL *other, float dist);
void fn_1_6C2C(void *arg);
s32 fn_1_6C3C(void *arg);
void fn_1_6D80(M631_COLL *coll, M631_COLL *other, float dist);
void fn_1_738C(M631_PLAYER *player);
s32 fn_1_7448(void *arg);
s32 fn_1_749C(void *arg);
void fn_1_75D0(M631_PLAYER *player);
void fn_1_7738(M631_PLAYER *player);
void fn_1_80F8(M631_PLAYER *player);
void fn_1_954C(M631_PLAYER *player);
void fn_1_9A70(M631_PLAYER *player);
void fn_1_A2A4(void *arg);
void fn_1_A2F4(void *arg);
s32 fn_1_A334(void *arg);
s32 fn_1_A418(void *arg);
void fn_1_A4FC(M631_COLL *coll, M631_COLL *other, float dist);
void fn_1_A730(M631_COLL *coll, M631_COLL *other, float dist);
void fn_1_A8F0(M631_PLAYER *player);
s32 fn_1_A920(void *arg);
void fn_1_AA78(M631_PLAYER *player);
s32 fn_1_AAD8(void *arg);
void fn_1_AB4C(void);
void fn_1_AB60(void);
void fn_1_AF2C(M631_COLL *coll, void *owner, M631_COLLFUNC func, M631_COLLCHECK check, M631_COLLHIT hit, HuVecF *pos);
void fn_1_AF94(M631_COLL *coll);
void fn_1_AFF8(M631_COLL *coll, float radius, s32 type);
M631_COLL *fn_1_B004(void);
void fn_1_B014(void);
M631_TASK *fn_1_B0B8(M631_TASKFUNC func, void *arg);
void fn_1_B120(M631_TASK **taskP);
void fn_1_B1AC(void);

#endif
