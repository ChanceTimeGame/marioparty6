#ifndef REL_M641DLL_M641_H
#define REL_M641DLL_M641_H

#include "game/audio.h"
#include "game/charman.h"
#include "game/data.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/memory.h"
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
s32 fn_1_820C(s16 mode);
s32 fn_1_8400(s16 side, s16 playerNo, HuVecF *pos, HuVecF *vel, f32 radius, f32 height, s16 *score, HuVecF *hitPos);
void fn_1_8A7C(void);
void fn_1_8D9C(s16 side);
s16 fn_1_9ABC(s16 type);
s32 fn_1_9B30(s16 side);
s32 fn_1_9C24(s16 side, s16 hole);
void fn_1_9CD0(s16 side, s16 hole, HuVecF *pos, s16 *kind);
void fn_1_9EC8(s16 side, HuVecF *pos);

/* player.c */
extern HuVecF lbl_1_bss_560[4];

s16 fn_1_A204(s16 playerNo);

/* main.c: 0 by day, 1 at night */
extern s16 lbl_1_bss_7DC;

/* vec.c */
BOOL fn_1_146B8(HuVecF *src, HuVecF *dst);

#endif
