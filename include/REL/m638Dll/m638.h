#ifndef _REL_M638DLL_M638_H
#define _REL_M638DLL_M638_H

#include "game/audio.h"
#include "game/charman.h"
#include "game/data.h"
#include "game/esprite.h"
#include "game/flag.h"
#include "game/frand.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/memory.h"
#include "game/mgtimer.h"
#include "game/object.h"
#include "game/seqman.h"
#include "dolphin.h"

/* One model with a motion played on cue (size 0x14) */
typedef struct M638Item_s {
    HuVecF pos; /* 0x00 */
    s16 mdlId; /* 0x0C */
    s16 mode; /* 0x0E */
    s16 unk10; /* 0x10 */
} M638_ITEM;

/* The boat: its rotation, speed and the models that ride with it (size 0x34) */
typedef struct M638Boat_s {
    HuVecF rot; /* 0x00 */
    float speed; /* 0x0C */
    float unk10; /* 0x10 */
    float unk14; /* 0x14 */
    float unk18; /* 0x18 */
    s32 moveF; /* 0x1C */
    s32 waveTime; /* 0x20 */
    s32 leverTime; /* 0x24 */
    s16 posNo; /* 0x28 */
    s16 baseMdlId; /* 0x2A */
    s16 mdlId; /* 0x2C */
    s16 lLeverMdlId; /* 0x2E */
    s16 rLeverMdlId; /* 0x30 */
} M638_BOAT;

/* Course scenery (part 2's: fn_1_5814) (size 0x174) */
typedef struct M638Course_s {
    M638_ITEM item[14]; /* 0x000 */
    M638_ITEM item2[4]; /* 0x118 */
    s32 unk168; /* 0x168 */
    s32 unk16C; /* 0x16C */
    s32 unk170; /* 0x170 */
} M638_COURSE;

/* A team's stage (size 0x280) */
typedef struct M638Stage_s {
    M638_ITEM fish[2][2]; /* 0x000 */
    s32 fishNo[2]; /* 0x050 */
    M638_COURSE course; /* 0x058 */
    s16 unk1CC; /* 0x1CC */
    s16 waterMdlId; /* 0x1CE */
    s16 riverMdlId; /* 0x1D0 */
    s16 unk1D2; /* 0x1D2 */
    s16 unk1D4[20]; /* 0x1D4 */
    s16 unk1FC[10]; /* 0x1FC */
    s16 unk210[9]; /* 0x210 */
    s16 unk222[40]; /* 0x222 */
    s16 unk272[5]; /* 0x272 */
    s32 unk27C; /* 0x27C */
} M638_STAGE;

typedef struct M638Splash_s {
    s32 unk0; /* 0x00 */
    s16 mode; /* 0x04 */
    s16 mdlId; /* 0x06 */
} M638_SPLASH;

struct M638Team_s;

typedef struct M638Player_s {
    OMOBJ *obj; /* 0x00 */
    struct M638Team_s *team; /* 0x04 */
    float unk8; /* 0x08 */
    float speed; /* 0x0C */
    float unk10; /* 0x10 */
    HuVecF pos; /* 0x14 */
    HuVecF rot; /* 0x20 */
    s32 unk2C; /* 0x2C */
    s32 unk30; /* 0x30 */
    s16 mdlId; /* 0x34 */
    s16 unk36; /* 0x36 */
    s16 unk38; /* 0x38 */
    s16 winMotId; /* 0x3A */
    s16 loseMotId; /* 0x3C */
    s16 unk3E; /* 0x3E */
    s16 playerNo; /* 0x40 */
    s16 charNo; /* 0x42 */
    s16 unk44; /* 0x44 */
    s16 unk46; /* 0x46 */
    s16 unk48; /* 0x48 */
    s16 unk4A; /* 0x4A */
    s16 unk4C; /* 0x4C */
    s16 comF; /* 0x4E */
    s16 unk50; /* 0x50 */
    s16 leverMdlId; /* 0x52 */
    s16 unk54; /* 0x54 */
    s16 mode; /* 0x56 */
    s16 unk58; /* 0x58 */
    s16 unk5A; /* 0x5A */
    s16 unk5C; /* 0x5C */
} M638_PLAYER;

typedef struct M638Team_s {
    M638_PLAYER *player[2]; /* 0x000 */
    M638_BOAT boat; /* 0x008 */
    M638_STAGE stage; /* 0x03C */
    M638_SPLASH splash; /* 0x2BC */
    M638_ITEM wave[2]; /* 0x2C4 */
    HuVecF wakePos; /* 0x2EC */
    s16 wakeMdlId; /* 0x2F8 */
    float unk2FC; /* 0x2FC */
    float speed; /* 0x300 */
    float unk304; /* 0x304 */
    float unk308; /* 0x308 */
    s32 mode; /* 0x30C */
    s16 activeF; /* 0x310 */
    s16 side; /* 0x312 */
    s16 count; /* 0x314 */
    s16 rowTime; /* 0x316 */
    s16 waveNo; /* 0x318 */
    u16 cameraBit; /* 0x31A */
    float camZoom; /* 0x31C */
    float unk320; /* 0x320 */
    s16 espId[5]; /* 0x324 */
    s32 blinkTime; /* 0x330 */
    s32 blinkNo; /* 0x334 */
    s16 teamNo; /* 0x338 */
    s32 seNo; /* 0x33C */
    s32 unk340; /* 0x340 */
} M638_TEAM;

typedef struct M638Camera_s {
    float unk0; /* 0x00 */
    float split; /* 0x04 */
} M638_CAMERA;

typedef struct M638Work_s {
    M638_TEAM team[2]; /* 0x000 */
    M638_CAMERA camera; /* 0x688 */
    MGTIMER *timer; /* 0x690 */
    float time; /* 0x694 */
    float winTime; /* 0x698 */
    s32 record; /* 0x69C */
    s32 timerValue; /* 0x6A0 */
    s32 recordF; /* 0x6A4 */
    HuVecF lightPos; /* 0x6A8 */
    HuVecF lightTarget; /* 0x6B4 */
    float countTime[11]; /* 0x6C0 */
    s16 nightF; /* 0x6EC */
    s16 mainMode; /* 0x6EE */
    s16 fadeInMode; /* 0x6F0 */
    s16 startMode; /* 0x6F2 */
    s16 preWinnerMode; /* 0x6F4 */
    s16 finishMode; /* 0x6F6 */
    s16 winnerMode; /* 0x6F8 */
    s16 winTeam; /* 0x6FA */
    s16 countSide[11]; /* 0x6FC */
    s16 mdlId[73]; /* 0x712 */
    s16 unk7A4[1]; /* 0x7A4 */
    s16 espId[3]; /* 0x7A6 */
} M638_WORK;

typedef struct M638Record_s {
    s32 mode; /* 0x00 */
    MGTIMER *timer; /* 0x04 */
} M638_RECORD;

typedef s32 (*M638_TASKFUNC)(void *arg);

struct M638TaskList_s;

/* A queued per-frame task: func(arg) runs each frame until it returns nonzero (size 0x14) */
typedef struct M638Task_s {
    struct M638TaskList_s *list; /* 0x00 */
    struct M638Task_s *prev; /* 0x04 */
    struct M638Task_s *next; /* 0x08 */
    M638_TASKFUNC func; /* 0x0C */
    void *arg; /* 0x10 */
} M638_TASK;

typedef struct M638TaskList_s {
    M638_TASK *free; /* 0x00 */
    M638_TASK *active; /* 0x04 */
    M638_TASK *pool; /* 0x08 */
} M638_TASKLIST;

/* Part 1 */
void ObjectSetup(void);
void fn_1_1EC(s16 mode, s16 frameNo);
void fn_1_284(s16 mode, s16 frameNo);
void fn_1_528(s16 mode, s16 frameNo);
void fn_1_598(s16 mode, s16 frameNo);
void fn_1_77C(s16 mode, s16 frameNo);
void fn_1_A28(s16 mode, s16 frameNo);
void fn_1_D84(s16 mode, s16 frameNo);
void fn_1_11EC(s16 mode, s16 frameNo);
void fn_1_11F0(s16 mode, s16 frameNo);
void fn_1_1294(void);
void fn_1_13B4(M638_WORK *work);
void fn_1_1470(M638_WORK *work);
void fn_1_165C(M638_CAMERA *camera);
void fn_1_16AC(M638_CAMERA *camera);
void fn_1_1988(OMOBJ *obj);
void fn_1_19C0(OMOBJ *obj);
void fn_1_1CD4(M638_WORK *work);
void fn_1_1E58(M638_WORK *work);
void fn_1_1F18(M638_TEAM *team, s32 teamNo);
void fn_1_2288(M638_TEAM *team);
void fn_1_2CDC(M638_TEAM *team);
s32 fn_1_2ED0(void *arg);
s32 fn_1_2F94(void *arg);
void fn_1_309C(M638_BOAT *boat, s32 teamNo);
void fn_1_3518(M638_BOAT *boat, s32 activeF, float speed);
s32 fn_1_368C(void *arg);
void fn_1_3804(M638_WORK *work);

/* Part 2 */
void fn_1_386C(M638_STAGE *stage, s32 teamNo);
void fn_1_4948(M638_STAGE *stage);
void fn_1_4B4C(M638_STAGE *stage);
void fn_1_4D68(M638_WORK *work);
void fn_1_4E48(M638_WORK *work);
void fn_1_5378(M638_WORK *work);
void fn_1_5528(M638_SPLASH *splash, s32 teamNo);
void fn_1_56B4(M638_SPLASH *splash);
void fn_1_5760(M638_SPLASH *splash, float scale);
void fn_1_5814(M638_COURSE *course, s32 teamNo);
s32 fn_1_6374(void *arg);
s32 fn_1_647C(void *arg);
s32 fn_1_66C0(void *arg);
s32 fn_1_6790(void *arg);
void fn_1_67EC(OMOBJ *obj);
s32 fn_1_6FE4(void *arg);
void fn_1_7554(M638_PLAYER *player);
void fn_1_75BC(void);
s32 fn_1_7660(M638_TASKFUNC func, void *arg);
void fn_1_7754(void);

#endif
