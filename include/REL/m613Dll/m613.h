#ifndef REL_M613DLL_M613_H
#define REL_M613DLL_M613_H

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

#define M613_FILE(no) DATANUM(DATA_m613, no)

typedef struct M613Light_s {
    HU3D_LIGHTID lightId;
    HuVecF pos;
    HuVecF dir;
    GXColor color;
} M613LIGHT;

/* The glass floor: models and the texels left in each cell of its 10x10 grid */
typedef struct M613Stage_s {
    /* 0x00 */ HU3D_MODELID mdlId[5];
    /* 0x0A */ s16 cell[10][10];
    /* 0xD4 */ s32 flushNo;
    /* 0xD8 */ s32 unkD8;
} M613STAGE; /* size 0xDC */

typedef struct M613Point_s {
    s16 x;
    s16 y;
} M613POINT;

typedef struct M613Motion_s {
    s16 motNo;
    f32 shiftTime;
    u32 attr;
} M613MOTION;

typedef struct M613Player_s {
    /* 0x00 */ s16 playerNo;
    /* 0x02 */ s16 charNo;
    /* 0x04 */ s16 padNo;
    /* 0x06 */ s16 grpNo;
    /* 0x08 */ s32 type;
    /* 0x0C */ s16 comDif;
    /* 0x0E */ s16 mode;
    /* 0x10 */ s16 state;
    /* 0x14 */ HuVecF vel;
    /* 0x20 */ HuVecF accel;
    /* 0x2C */ s32 unk2C;
    /* 0x30 */ s32 unk30;
    /* 0x34 */ s32 unk34;
    /* 0x38 */ HU3D_MODELID modelId;
    /* 0x3A */ HU3D_MOTIONID motId[5];
    /* 0x44 */ s16 motNo;
    /* 0x48 */ HuVecF hookPos;
    /* 0x54 */ f32 radius;
    /* 0x58 */ f32 height;
    /* 0x5C */ s16 unk5C;
    /* 0x5E */ HU3D_MODELID cartMdlId;
    /* 0x60 */ HU3D_MODELID cartMdlId2;
    /* 0x64 */ HuVecF pos;
    /* 0x70 */ HuVecF rot;
    /* 0x7C */ f32 unk7C;
    /* 0x80 */ HuVecF bladePosA;
    /* 0x8C */ HuVecF bladePosB;
    /* 0x98 */ s8 stkX;
    /* 0x99 */ s8 stkY;
    /* 0x9A */ u16 btn;
    /* 0x9C */ u16 btnDown;
    /* 0x9E */ s16 unk9E;
    /* 0xA0 */ s32 comMode;
    /* 0xA4 */ HuVecF comPos;
    /* 0xB0 */ s16 unkB0;
    /* 0xB2 */ s16 unkB2;
    /* 0xB4 */ s16 unkB4;
    /* 0xB6 */ s16 unkB6;
} M613PLAYER; /* size 0xB8 */

typedef struct M613Camera_s {
    s32 bit; //0x00
    f32 fov; //0x04
    f32 near; //0x08
    f32 far; //0x0C
    f32 aspect; //0x10
    f32 vpX; //0x14
    f32 vpY; //0x18
    f32 vpW; //0x1C
    f32 vpH; //0x20
    f32 vpNearZ; //0x24
    f32 vpFarZ; //0x28
    HuVecF pos; //0x2C
    HuVecF up; //0x38
    HuVecF target; //0x44
} M613CAMERA;

typedef struct M613CameraPos_s {
    HuVecF pos; //0x00
    HuVecF up; //0x0C
    HuVecF target; //0x18
} M613CAMERAPOS;

typedef struct M613Gauge_s {
    s16 mdlId; //0x00
    s16 resultMdlId; //0x02
    s32 value; //0x04
    f32 height; //0x08
    s32 startValue; //0x0C
} M613GAUGE;

int frandmod();

extern s16 lbl_1_bss_0;
extern s16 lbl_1_bss_F8;
extern s32 lbl_1_bss_FC[4];
extern s32 lbl_1_bss_10C[4];
extern M613PLAYER lbl_1_bss_11C[4];
extern HuVecF lbl_1_data_BC[4];
extern M613MOTION lbl_1_data_FC[6];
extern s16 lbl_1_bss_125C;
extern s16 lbl_1_bss_125E;

s32 fn_1_0(HuVecF pos1, f32 radius1, HuVecF pos2, f32 radius2);
s32 fn_1_8C(HuVecF *pos, HuVecF *vel, f32 radius1, HuVecF *center, f32 radius2, f32 rate);
s32 fn_1_28C(HuVecF pos1, HuVecF *vel1, f32 radius1, HuVecF pos2, HuVecF *vel2, f32 radius2);
s32 fn_1_70C(HuVecF pos1, f32 angle, f32 radius1, HuVecF vel1, HuVecF pos2, f32 radius2, HuVecF *vel2);
s32 fn_1_CFC(HuVecF *pos1, HuVecF *dir1, HuVecF *pos2, HuVecF *dir2, f32 *t1, f32 *t2);
s32 fn_1_E8C(HuVecF *pos1, HuVecF *vel1, f32 radius1, HuVecF *pos2, HuVecF *vel2, f32 radius2, f32 *t);
void fn_1_1138(f32 rotX, f32 rotY, f32 rotZ, HuVecF src, HuVecF *dst);
void fn_1_11F8(void);
void fn_1_18FC(void);
void fn_1_1A7C(void);
void fn_1_1C24(s16 x, s16 y);
s16 fn_1_1D7C(void);
s16 fn_1_1D84(void);
s16 fn_1_1D8C(f32 z);
s16 fn_1_1E64(f32 x);
s16 fn_1_1EF4(s16 row, s16 col);
void fn_1_1F54(s16 row, s16 col, HuVecF *pos);
s32 fn_1_20D0(HuVecF pos1, HuVecF pos2, HuVecF pos3, HuVecF pos4);
s32 fn_1_2434(HSF_BITMAP *bitmap, s16 x1, s16 y1, s16 x2, s16 y2, s16 x3, s16 y3, s16 x4, s16 y4, s16 mode);
s32 fn_1_3578(HSF_BITMAP *bitmap, s16 x, s16 y, s16 mode);
s32 fn_1_3894(HSF_BITMAP *bitmap, s16 mode);
void fn_1_3948(void);
void fn_1_3984(void);
void fn_1_3998(s16 x, s16 y);
s16 fn_1_3A10(void);
s16 fn_1_3A9C(void);
s16 fn_1_3B28(s16 y);
s16 fn_1_3BD4(s16 y);
void fn_1_3C80(s16 playerNo, s16 motNo);
void fn_1_3EB0(s16 playerNo);
void fn_1_3FFC(f32 rotX, f32 rotY, f32 rotZ, HuVecF src, HuVecF *dst);
void fn_1_40BC(HuVecF pos1, HuVecF pos2, HuVecF unused, HuVecF pos3, HuVecF *out);
void fn_1_4208(void);
u8 fn_1_4D38(s16 frameNo);
void fn_1_5038(void);
void fn_1_5058(void);
void fn_1_5178(void);

s32 fn_1_96E8(HuVecF *pos, HuVecF *vel, f32 radius);
f32 fn_1_99A4(HuVecF pos, HuVecF vel, f32 radius, u8 wallNo);
void fn_1_9C7C(s16 no);
void fn_1_B4A8(void);
void fn_1_C2AC(void);
void fn_1_C4E4(s16 winF);
u8 fn_1_C850(s16 time);
void fn_1_D0C8(void);
void fn_1_DE20(s16 no);
void fn_1_F048(void);
u8 fn_1_F23C(s16 time);
void fn_1_F2A0(void);
void fn_1_F2A4(void);
void fn_1_F3C4(void);
void fn_1_F568(void);
void fn_1_F620(s16 no, s32 value);
void fn_1_F6E0(s16 no, HuVecF *pos);
void fn_1_F84C(void);
void fn_1_F850(void);
s16 fn_1_FA48(void);
void fn_1_FC40(void);
void fn_1_FE58(void);
void fn_1_10104(HU3D_MODEL *modelP, HU3D_PARTICLE *particleP, Mtx mtx);
void fn_1_1054C(HuVecF from, HuVecF to, s16 no, s32 value);
void fn_1_106C0(void);
void fn_1_10814(void);
void fn_1_10890(s16 mode, s16 frameNo);
void fn_1_109BC(s16 mode, s16 frameNo);
void fn_1_10A40(s16 mode, s16 frameNo);
void fn_1_10AB0(s16 mode, s16 frameNo);
void fn_1_10AF0(s16 mode, s16 frameNo);
void fn_1_10B2C(s16 mode, s16 frameNo);
void fn_1_10B88(s16 mode, s16 frameNo);
void fn_1_10BE0(s16 mode, s16 frameNo);
void fn_1_10C14(s16 mode, s16 frameNo);
void fn_1_10C48(s16 mode, s16 frameNo);
BOOL fn_1_10C5C(HuVecF *src, HuVecF *dst);
BOOL fn_1_10DB4(f32 a, f32 b, f32 *dst);
f64 fn_1_10E3C(f64 x, f64 y);
void fn_1_D61C(void);
void fn_1_DAE8(void);
void fn_1_DBDC(s16 no);
void fn_1_DCF4(s16 no);
void fn_1_DD54(void);

#endif
