#ifndef REL_M641DLL_M641_H
#define REL_M641DLL_M641_H

#include "game/audio.h"
#include "game/charman.h"
#include "game/data.h"
#include "game/flag.h"
#include "game/gamemes.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/memory.h"
#include "game/mgscore.h"
#include "game/object.h"
#include "game/pad.h"
#include "game/seqman.h"
#include "game/sprite.h"
#include "dolphin.h"
#include "datadir_enum.h"

/* M641PLAYER.mode */
#define M641_MODE_WALK 1
#define M641_MODE_JUMP 2
#define M641_MODE_AIR 3
#define M641_MODE_LAND 4
#define M641_MODE_DROP 5
#define M641_MODE_DROP_FALL 6
#define M641_MODE_DROP_LAND 7
#define M641_MODE_STUN 8
#define M641_MODE_STUN_WAIT 9
#define M641_MODE_STUN_END 10
#define M641_MODE_HIT 11
#define M641_MODE_HIT_AIR 12
#define M641_MODE_HIT_LAND 13

/* M641PLAYER.winState */
#define M641_WIN_WAIT 14
#define M641_WIN_WALK 15
#define M641_WIN_TURN 16
#define M641_WIN_END 17

/* M641PLAYER.introState */
#define M641_INTRO_WAIT 18
#define M641_INTRO_WALK 19
#define M641_INTRO_JUMP 20
#define M641_INTRO_DROP 21
#define M641_INTRO_END 22

/* M641PLAYER.hitType */
#define M641_HIT_NORMAL 23
#define M641_HIT_STUN 24

/* index into lbl_1_data_344 */
#define M641_MOT_IDLE 0
#define M641_MOT_STAND 1
#define M641_MOT_WALK 2
#define M641_MOT_RUN 3
#define M641_MOT_JUMP 4
#define M641_MOT_LAND 5
#define M641_MOT_DROP 6
#define M641_MOT_DROP_LAND 7
#define M641_MOT_DROP_END 8
#define M641_MOT_HIT 9
#define M641_MOT_STUN 10
#define M641_MOT_STUN_END 11
#define M641_MOT_WIN 12
#define M641_MOT_LOSE 13
#define M641_MOT_MAX 14

typedef struct M641Motion_s {
    s16 motNo;
    f32 shiftTime;
    u32 attr;
    s32 voiceF;
} M641MOTION;

typedef struct M641Player_s {
    /* 0x00 */ s16 playerNo;
    /* 0x02 */ s16 charNo;
    /* 0x04 */ s16 padNo;
    /* 0x06 */ s16 grpNo;
    /* 0x08 */ s32 type;
    /* 0x0C */ s16 comDif;
    /* 0x0E */ s16 mode;
    /* 0x10 */ s16 introState;
    /* 0x12 */ s16 winState;
    /* 0x14 */ HuVecF vel;
    /* 0x20 */ HuVecF accel;
    /* 0x2C */ s16 dropWait;
    /* 0x2E */ s16 hitType;
    /* 0x30 */ HU3D_MODELID modelId;
    /* 0x32 */ HU3D_MOTIONID motId[13];
    /* 0x4C */ s16 motNo;
    /* 0x4E */ s16 motTime;
    /* 0x50 */ HuVecF pos;
    /* 0x5C */ HuVecF rot;
    /* 0x68 */ s16 turnDir;
    /* 0x6C */ f32 radius;
    /* 0x70 */ f32 height;
    /* 0x74 */ s8 stkX;
    /* 0x75 */ s8 stkY;
    /* 0x76 */ u16 btn;
    /* 0x78 */ u16 btnDown;
    /* 0x7A */ u16 btnAll;
    /* 0x7C */ u16 btnDownAll;
    /* 0x7E */ s16 comTime;
    /* 0x80 */ s16 comJumpTime;
    /* 0x82 */ s16 comTarget;
    /* 0x84 */ s16 comAct;
    /* 0x86 */ s16 comActTime;
    /* 0x88 */ s16 comTurnTime;
} M641PLAYER; /* size 0x8C */

typedef struct M641Score_s {
    s16 value;
    HUSPR_GROUPID boxId;
    MGSCORE *score;
} M641SCORE;

int frandmod();

extern f32 lbl_1_bss_20;
extern HuVecF lbl_1_bss_560[4];
extern M641PLAYER lbl_1_bss_590[4];
extern s16 lbl_1_bss_7DC;
extern s16 lbl_1_bss_7DE;

s32 fn_1_540(HuVecF pos1, f32 radius1, f32 height1, HuVecF *vel1, HuVecF pos2, f32 radius2, f32 height2, HuVecF *vel2);
void fn_1_126C(void);
void fn_1_1798(void);
void fn_1_1D7C(void);
f32 fn_1_1D80(void);
f32 fn_1_1DB4(void);
f32 fn_1_1DC4(void);
void fn_1_682C(s16 frameNo);
u8 fn_1_820C(s16 frameNo);
s16 fn_1_8400(s16 grpNo, s16 playerNo, HuVecF pos, HuVecF *vel, f32 radius, f32 height, s16 *score, HuVecF *hitPos);
void fn_1_8A7C(void);
void fn_1_8D9C(s16 winGrp);
s16 fn_1_9B30(s16 grpNo);
void fn_1_9CD0(s16 grpNo, s16 no, HuVecF *pos, s16 *type);
void fn_1_9EC8(s16 grpNo, HuVecF pos);

void fn_1_9F7C(s16 playerNo, s16 no);
s16 fn_1_A204(s16 playerNo);
void fn_1_A220(void);
u8 fn_1_ACE0(s16 frameNo);
void fn_1_B0C0(void);
void fn_1_B0E0(void);
void fn_1_B108(void);
void fn_1_C368(s16 playerNo);
void fn_1_FE64(s16 playerNo);
void fn_1_FF1C(s16 playerNo);
void fn_1_10278(void);
void fn_1_10530(void);
void fn_1_10550(s16 winGrp);
u8 fn_1_10844(s16 frameNo);
void fn_1_10D10(void);
void fn_1_1155C(void);
void fn_1_11AD8(void);
void fn_1_11BAC(void);
void fn_1_11C98(s16 playerNo);
void fn_1_12CA4(s16 playerNo);

void fn_1_13D10(void);
void fn_1_13FC4(void);
void fn_1_1403C(s16 grpNo, s16 playerNo, s32 value);
void fn_1_14118(void);
s16 fn_1_14188(s16 grpNo);
s16 fn_1_141A4(s16 playerNo);
s16 fn_1_141C0(void);

BOOL fn_1_146B8(HuVecF *src, HuVecF *dst);
void fn_1_14810(f32 rotX, f32 rotY, f32 rotZ, HuVecF src, HuVecF *dst);
f64 fn_1_148D0(f64 x, f64 y);

#endif
