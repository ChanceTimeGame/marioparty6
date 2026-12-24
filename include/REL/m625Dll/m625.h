#ifndef REL_M625DLL_M625_H
#define REL_M625DLL_M625_H

#include "game/audio.h"
#include "game/charman.h"
#include "game/data.h"
#include "game/gamemes.h"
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

#define M625_FILE(no) DATANUM(DATA_m625, no)

typedef struct M625Camera_s {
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
    /* 0x2C */ HuVecF pos;
    /* 0x38 */ HuVecF up;
    /* 0x44 */ HuVecF target;
} M625CAMERA; /* size 0x50 */

typedef struct M625CameraPos_s {
    /* 0x00 */ HuVecF pos;
    /* 0x0C */ HuVecF up;
    /* 0x18 */ HuVecF target;
} M625CAMERAPOS; /* size 0x24 */

typedef struct M625Light_s {
    /* 0x00 */ s16 lightId;
    /* 0x04 */ HuVecF pos;
    /* 0x10 */ HuVecF dir;
    /* 0x1C */ GXColor color;
} M625LIGHT; /* size 0x20 */

/* A sea plant of the background that moves when the solo player passes */
typedef struct M625PlantData_s {
    /* 0x00 */ s32 dataNum;
    /* 0x04 */ f32 posX;
    /* 0x08 */ f32 range;
} M625PLANTDATA; /* size 0xC */

typedef struct M625Stage_s {
    /* 0x00 */ s16 mdlId;
    /* 0x02 */ s16 plantMdlId[5];
    /* 0x0C */ f32 plantPosX[5];
    /* 0x20 */ f32 plantRange[5];
} M625STAGE; /* size 0x34 */

/* The water surface: its model, the frame buffer copy drawn on it and the ripples */
typedef struct M625Water_s {
    /* 0x00 */ s16 mdlId;
    /* 0x04 */ void *texBuf;
    /* 0x08 */ ANIMDATA *indAnim;
    /* 0x0C */ ANIMDATA *anim;
    /* 0x10 */ f32 scroll;
    /* 0x14 */ f32 ripplePosX[32];
    /* 0x94 */ f32 rippleHeight[32];
    /* 0x114 */ f32 rippleRadius[32];
} M625WATER; /* size 0x194 */

typedef struct M625Motion_s {
    /* 0x00 */ s16 motNo;
    /* 0x02 */ s16 overlayMotNo;
    /* 0x04 */ f32 shiftTime;
    /* 0x08 */ u32 attr;
} M625MOTION; /* size 0xC */

typedef struct M625Player_s {
    /* 0x00 */ s16 playerNo;
    /* 0x02 */ s16 charNo;
    /* 0x04 */ s16 padNo;
    /* 0x06 */ s16 grpNo;
    /* 0x08 */ s32 type;
    /* 0x0C */ s16 comDif;
    /* 0x0E */ s16 mode;
    /* 0x10 */ s16 state;
    /* 0x12 */ s16 mdlId;
    /* 0x14 */ s16 motId[12];
    /* 0x2C */ s16 motNo;
    /* 0x30 */ HuVecF pos;
    /* 0x3C */ HuVecF rot;
    /* 0x48 */ HuVecF scale;
    /* 0x54 */ s16 lightId;
    /* 0x58 */ HuVecF vel;
    /* 0x64 */ f32 radius;
    /* 0x68 */ f32 height;
    /* 0x6C */ s8 stkX;
    /* 0x6D */ s8 stkY;
    /* 0x6E */ u16 btn;
    /* 0x70 */ u16 btnDown;
    /* 0x72 */ s16 ballMdlId;
    /* 0x74 */ f32 ballScale;
    /* 0x78 */ s16 air;
    /* 0x7A */ s16 unk7A;
    /* 0x7C */ HuVecF accel;
    /* 0x88 */ f32 unk88;
    /* 0x8C */ f32 unk8C;
    /* 0x90 */ HuVecF unk90;
    /* 0x9C */ s32 unk9C;
    /* 0xA0 */ HuVecF comPos;
    /* 0xAC */ s32 comMode;
    /* 0xB0 */ s16 comTimer;
    /* 0xB2 */ s16 timer;
    /* 0xB4 */ s16 turnDir;
} M625PLAYER; /* size 0xB8 */

/* A spiked ball the solo player drops into the water */
typedef struct M625Ball_s {
    /* 0x00 */ s16 mdlId;
    /* 0x02 */ s16 effMdlId;
    /* 0x04 */ s16 mode;
    /* 0x08 */ HuVecF pos;
    /* 0x14 */ HuVecF vel;
    /* 0x20 */ f32 speed;
    /* 0x24 */ HuVecF hitOfs;
    /* 0x30 */ f32 radius;
    /* 0x34 */ s32 waterF;
    /* 0x38 */ s16 bubbleTime;
    /* 0x3A */ s16 effTime;
} M625BALL; /* size 0x3C */

/* The air left to a diver, shown beside the face */
typedef struct M625Gauge_s {
    /* 0x00 */ s16 grpId;
    /* 0x04 */ s32 dispF;
    /* 0x08 */ s16 dispTime;
    /* 0x0A */ s16 boxId;
    /* 0x0C */ f32 tpLvl;
    /* 0x10 */ GXColor color;
    /* 0x14 */ s16 air;
} M625GAUGE; /* size 0x18 */

extern M625CAMERA lbl_1_data_0;
extern M625CAMERAPOS lbl_1_data_50;
extern M625CAMERAPOS lbl_1_data_74[2];
extern M625CAMERAPOS lbl_1_data_BC[2];
extern M625PLANTDATA lbl_1_data_108[2][5];
extern M625LIGHT lbl_1_data_180[2];
extern GXColor lbl_1_data_1C0;
extern f32 lbl_1_data_1C4[2][3];
extern s32 lbl_1_data_1E8[12];
extern HuVecF lbl_1_data_218[4];
extern HuVecF lbl_1_data_248[4];
extern M625LIGHT lbl_1_data_278[2];
extern M625MOTION lbl_1_data_2B8[11];
extern s16 lbl_1_data_36C[4];
extern M625WATER lbl_1_bss_0;
extern M625STAGE lbl_1_bss_194;
extern s16 lbl_1_bss_1C8;
extern s32 lbl_1_bss_1CC;
extern s32 lbl_1_bss_1D0;
extern s32 lbl_1_bss_1D4;
extern M625PLAYER lbl_1_bss_1D8[4];
extern M625BALL lbl_1_bss_4B8[13];
extern s16 lbl_1_bss_7C4;
extern M625GAUGE lbl_1_bss_7C8[3];
extern OMOBJMAN *lbl_1_bss_810;
extern s16 lbl_1_bss_814;
extern s16 lbl_1_bss_816;
extern s32 lbl_1_bss_818;

/* camera.c */
HuVecF fn_1_0(HuVecF start, HuVecF end, s16 maxTime, s16 time);
void fn_1_1B0(void);
u8 fn_1_41C(s16 time);
void fn_1_CB0(void);
u8 fn_1_CB4(s16 time);
HuVecF fn_1_1398(HuVecF pos, f32 z);

/* stage.c */
void fn_1_15C8(void);
void fn_1_1BAC(void);
void fn_1_1BB0(HuVecF pos);
void fn_1_1C58(f32 posX, f32 velX);
void fn_1_1E80(void);
void fn_1_1FEC(HuVecF pos);
void fn_1_20AC(void);
void fn_1_2528(HU3D_DRAW_OBJ *drawObj, HSF_MATERIAL *material);

/* player.c */
void fn_1_296C(s16 no, s16 motNo);
HuVecF fn_1_2C60(s16 no);
void fn_1_2D48(void);
u8 fn_1_3E8C(s16 time);
void fn_1_3F6C(s16 no, s16 time);
void fn_1_4078(s16 no, s16 time);
void fn_1_4E60(void);
void fn_1_4E80(void);
void fn_1_5108(void);
void fn_1_6CE0(s16 no);
void fn_1_860C(s16 no);
HuVecF fn_1_B530(s16 no);
void fn_1_B958(s16 no);
void fn_1_BF54(void);
s16 fn_1_C19C(void);
void fn_1_C270(s16 winF);
u8 fn_1_C438(void);
void fn_1_DE68(void);
void fn_1_EB00(void);
void fn_1_EE94(void);
s16 fn_1_EF24(s16 no);
void fn_1_EF40(void);
void fn_1_EF54(void);
void fn_1_EFC4(void);
void fn_1_F07C(void);
void fn_1_F174(s16 no);
void fn_1_F900(s16 no);
void fn_1_10BD4(void);
void fn_1_10D74(HU3D_MODEL *modelP, HU3D_PARTICLE *particleP, Mtx mtx);
void fn_1_10E90(HuVecF pos, f32 scale, f32 speed, f32 maxY);

/* ball.c */
void fn_1_11040(void);
void fn_1_11470(HuVecF pos);
void fn_1_11698(void);
void fn_1_11700(void);
s32 fn_1_12254(HuVecF pos, HuVecF *vel, f32 radius);
void fn_1_12464(s16 no);
void fn_1_12560(void);
s16 fn_1_12700(void);
s16 fn_1_12760(void);
s32 fn_1_12768(s16 no);
void fn_1_127B0(s16 no, HuVecF *pos);

/* gauge.c */
void fn_1_1284C(void);
void fn_1_12C80(void);
void fn_1_12D7C(s16 playerNo);
void fn_1_12EA8(void);
void fn_1_12F98(s16 playerNo, s16 air);
void fn_1_131BC(s16 no, f32 tpLvl);

/* vec.c */
s32 fn_1_13318(HuVecF pos1, f32 radius1, HuVecF pos2, f32 radius2);
s32 fn_1_133A4(HuVecF pos, HuVecF *vel, f32 radius, HuVecF planePos, HuVecF normal, f32 rate);
s32 fn_1_137DC(HuVecF pos1, HuVecF prev1, HuVecF *vel1, f32 radius1, f32 height1, HuVecF pos2, HuVecF prev2, HuVecF *vel2, f32 radius2, f32 height2);
s32 fn_1_13AA8(HuVecF pos, f32 top, f32 bottom, f32 left, f32 right);

/* main.c */
void fn_1_13B88(void);
void fn_1_13C04(s16 mode, s16 frameNo);
void fn_1_13D30(s16 mode, s16 frameNo);
void fn_1_13DAC(s16 mode, s16 frameNo);
void fn_1_13E14(s16 mode, s16 frameNo);
void fn_1_13E58(s16 mode, s16 frameNo);
void fn_1_13EF8(s16 mode, s16 frameNo);
void fn_1_13F64(s16 mode, s16 frameNo);
void fn_1_13FEC(s16 mode, s16 frameNo);
void fn_1_14020(s16 mode, s16 frameNo);

#endif
