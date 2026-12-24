#ifndef REL_M641DLL_M641_H
#define REL_M641DLL_M641_H

#include "game/audio.h"
#include "game/charman.h"
#include "game/data.h"
#include "game/gamemes.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/memory.h"
#include "game/mgscore.h"
#include "game/object.h"
#include "game/pad.h"
#include "game/seqman.h"
#include "game/sprite.h"
#include "game/wipe.h"
#include "dolphin.h"
#include "datadir_enum.h"

#define M641_FILE(no) DATANUM(DATA_m641, no)

#define M641_SIDE_MAX 2
#define M641_HOLE_MAX 7
#define M641_EVENT_MAX 60

/* What comes out of a hole: fn_1_3DA0, fn_1_4660, fn_1_9CD0 */
#define M641_KIND_TARGET 0
#define M641_KIND_TRAP 1
#define M641_KIND_BONUS 2

/* State of the thing in a hole */
#define M641_STATE_NONE 0
#define M641_STATE_START 1
#define M641_STATE_APPEAR 2
#define M641_STATE_WAIT 3
#define M641_STATE_LEAVE 4
#define M641_STATE_END 5
#define M641_STATE_SHOW 6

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

typedef struct M641Light_s {
    HU3D_LIGHTID lightId;
    HuVecF pos;
    HuVecF dir;
    GXColor color;
} M641LIGHT;

typedef struct M641Camera_s {
    /* 0x00 */ s32 bit;
    /* 0x04 */ f32 fov;
    /* 0x08 */ f32 near;
    /* 0x0C */ f32 far;
    /* 0x10 */ f32 aspect;
    /* 0x14 */ f32 vpX;
    /* 0x18 */ f32 vpY;
    /* 0x1C */ f32 vpW;
    /* 0x20 */ f32 vpH;
    /* 0x24 */ f32 vpNearZ;
    /* 0x28 */ f32 vpFarZ;
    /* 0x2C */ u32 scissorX;
    /* 0x30 */ u32 scissorY;
    /* 0x34 */ u32 scissorW;
    /* 0x38 */ u32 scissorH;
    /* 0x3C */ HuVecF pos;
    /* 0x48 */ HuVecF up;
    /* 0x54 */ HuVecF target;
} M641CAMERA; /* size 0x60 */

/* One team's side of the stage: seven holes and the list of what appears in them */
typedef struct M641Side_s {
    /* 0x000 */ HU3D_MODELID targetMdlId[M641_HOLE_MAX];
    /* 0x00E */ HU3D_MOTIONID targetMotId[M641_HOLE_MAX][2];
    /* 0x02A */ s16 targetState[M641_HOLE_MAX];
    /* 0x038 */ s16 targetTime[M641_HOLE_MAX];
    /* 0x046 */ s16 targetHitF[M641_HOLE_MAX];
    /* 0x054 */ HU3D_MODELID trapMdlId[M641_HOLE_MAX];
    /* 0x062 */ HU3D_MOTIONID trapMotId[M641_HOLE_MAX];
    /* 0x070 */ s16 trapState[M641_HOLE_MAX];
    /* 0x07E */ s16 trapTime[M641_HOLE_MAX];
    /* 0x08C */ s16 trapHitF[M641_HOLE_MAX][4];
    /* 0x0C4 */ s32 trapSeNo[M641_HOLE_MAX];
    /* 0x0E0 */ HU3D_MODELID bonusMdlId;
    /* 0x0E2 */ HU3D_MOTIONID bonusMotId[2];
    /* 0x0E6 */ HU3D_MODELID bonusEffMdlId;
    /* 0x0E8 */ s16 bonusState;
    /* 0x0EA */ s16 bonusTime;
    /* 0x0EC */ s16 bonusHole;
    /* 0x0EE */ s16 bonusHitF;
    /* 0x0F0 */ s16 eventTime[M641_EVENT_MAX];
    /* 0x168 */ s16 eventType[M641_EVENT_MAX];
    /* 0x1E0 */ s16 eventNo;
    /* 0x1E2 */ s16 waitType[M641_EVENT_MAX];
    /* 0x25A */ s16 waitNum;
} M641SIDE; /* size 0x25C */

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

/* m641.c */
extern HuVecF lbl_1_bss_C;
extern HuVecF lbl_1_bss_0;

s32 fn_1_0(HuVecF pos1, f32 radius1, HuVecF pos2, f32 radius2);
s32 fn_1_8C(HuVecF pos1, HuVecF *vel1, f32 radius1, HuVecF pos2, HuVecF *vel2, f32 radius2);
s32 fn_1_540(HuVecF pos1, f32 radius1, f32 height1, HuVecF *vel1, HuVecF pos2, f32 radius2, f32 height2, HuVecF *vel2);
s32 fn_1_8C8(HuVecF pos1, f32 radius1, f32 height1, HuVecF pos2, f32 radius2, f32 height2);
s32 fn_1_C80(HuVecF *pos1, HuVecF *dir1, HuVecF *pos2, HuVecF *dir2, f32 *t1, f32 *t2);
s32 fn_1_E10(HuVecF *pos1, HuVecF *vel1, f32 radius1, HuVecF *pos2, HuVecF *vel2, f32 radius2, f32 *t);

/* camera.c */
extern M641CAMERA lbl_1_data_0[2][2];

HuVecF fn_1_10BC(HuVecF *start, HuVecF *end, s16 maxTime, s16 time);
void fn_1_126C(void);

/* stage.c */
extern HuVecF lbl_1_data_180[2][M641_HOLE_MAX];
extern M641SIDE lbl_1_bss_84[M641_SIDE_MAX];
extern f32 lbl_1_bss_558;
extern HuVecF lbl_1_bss_30[M641_HOLE_MAX];
extern s16 lbl_1_bss_24[6];
extern f32 lbl_1_bss_20;
extern s16 lbl_1_bss_1E;

void fn_1_15FC(void);
void fn_1_1798(void);
void fn_1_1D7C(void);
f32 fn_1_1D80(void);
f32 fn_1_1DB4(void);
f32 fn_1_1DC4(void);
void fn_1_1DD4(void);
void fn_1_2DD8(void);
s32 fn_1_3DA0(s16 side, s16 hole, s16 kind, s16 time);
void fn_1_3F64(s16 side, s16 hole);
void fn_1_43C8(s16 side, s16 hole);
void fn_1_4660(s16 side, s16 hole, s16 kind);
void fn_1_682C(s16 time);
u8 fn_1_820C(s16 mode);
s16 fn_1_8400(s16 side, s16 playerNo, HuVecF pos, HuVecF *vel, f32 radius, f32 height, s16 *score, HuVecF *hitPos);
void fn_1_8A7C(void);
void fn_1_8D9C(s16 side);
s16 fn_1_9ABC(s16 type);
s16 fn_1_9B30(s16 side);
s32 fn_1_9C24(s16 side, s16 hole);
void fn_1_9CD0(s16 side, s16 hole, HuVecF *pos, s16 *kind);
void fn_1_9EC8(s16 side, HuVecF pos);

/* player.c */
extern HuVecF lbl_1_bss_560[4];
extern M641PLAYER lbl_1_bss_590[4];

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

/* score.c */
void fn_1_13D10(void);
void fn_1_13FC4(void);
void fn_1_1403C(s16 grpNo, s16 playerNo, s32 value);
void fn_1_14118(void);
s16 fn_1_14188(s16 grpNo);
s16 fn_1_141A4(s16 playerNo);
s16 fn_1_141C0(void);

/* main.c: lbl_1_bss_7DC is 0 by day, 1 at night; lbl_1_bss_7DE is the winning team, or -1 */
extern s16 lbl_1_bss_7DE;
extern s16 lbl_1_bss_7DC;

/* vec.c */
BOOL fn_1_146B8(HuVecF *src, HuVecF *dst);
void fn_1_14810(f32 rotX, f32 rotY, f32 rotZ, HuVecF src, HuVecF *dst);
f64 fn_1_148D0(f64 x, f64 y);

#endif
