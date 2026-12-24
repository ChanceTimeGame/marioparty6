#ifndef _REL_ISHI_H
#define _REL_ISHI_H

#include "dolphin.h"
#include "game/audio.h"
#include "game/data.h"
#include "game/disp.h"
#include "game/flag.h"
#include "game/frand.h"
#include "game/gamemes.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/init.h"
#include "game/main.h"
#include "game/memory.h"
#include "game/mgdata.h"
#include "game/mgscore.h"
#include "game/mic.h"
#include "game/object.h"
#include "game/pad.h"
#include "game/printfunc.h"
#include "game/process.h"
#include "game/sprite.h"
#include "game/window.h"
#include "game/wipe.h"
#include "humath.h"

/* The shared quiz code (REL/micquiz/micquiz.h, which only ishi.c includes). mqFn_12B68 and mqFn_B4A0 are called unprototyped */
void mqFn_122C(s32 arg0);
void mqFn_123C(void);
void mqFn_1250(void);
s32 mqFn_1294(void);
void mqFn_261C(HUPROCESS *process);
u8 mqFn_90D4(void);
s32 mqFn_9134(void);
void mqFn_10FD0(void);
s32 mqFn_11308(s32 min, s32 max);

/* A place where an object of the counting quizzes can stand */
typedef struct IshiCell_s {
    s32 kind; //0x00 -1: free
    s32 no; //0x04
    s32 useF; //0x08
} ISHI_CELL;

/* An object of the counting quizzes */
typedef struct IshiCountWork_s {
    s32 startWait; //0x00
    s32 wait; //0x04
    float speed; //0x08
    HuVecF startPos; //0x0C
    HuVecF pos; //0x18
    HuVecF prevPos; //0x24
    HuVecF rot; //0x30
    s32 kind; //0x3C
    s32 motNo; //0x40
    s32 mode; //0x44
    s32 no; //0x48
    HU3D_MODELID mdlId; //0x4C
    HU3D_MOTIONID motId[4]; //0x4E
} ISHI_COUNT_WORK;

/* A character of the memory quiz */
typedef struct IshiMemoryWork_s {
    HuVecF dir; //0x00
    HuVecF vel; //0x0C
    s32 time; //0x18
    HuVecF *targetPos; //0x1C
    s32 targetNo; //0x20 the box it hides behind
    HuVecF pos; //0x24
    HuVecF prevPos; //0x30
    HuVecF rot; //0x3C
    s32 charNo; //0x48
    s32 motNo; //0x4C
    s32 mode; //0x50
    float sideX; //0x54
    s32 no; //0x58
    HU3D_MODELID mdlId; //0x5C
    HU3D_MOTIONID motId[4]; //0x5E
} ISHI_MEMORY_WORK;

/* The object behind the cubes */
typedef struct IshiCubeWork_s {
    s32 unk0; //0x00
    s32 kind; //0x04
    s32 motNo; //0x08
    s32 unkC; //0x0C
    HU3D_MODELID mdlId; //0x10
    HU3D_MOTIONID motId[5]; //0x12
} ISHI_CUBE_WORK;

/* The part of the picture that a cube shows */
typedef struct IshiCubeRect_s {
    s16 x; //0x00
    s16 y; //0x02
    s16 w; //0x04
    s16 h; //0x06
} ISHI_CUBE_RECT;

typedef struct IshiCubeRot_s {
    HuVecF rot; //0x00
    HuVecF speed; //0x0C
} ISHI_CUBE_ROT;

/* An object on one of the two wheels of the comparison quiz */
typedef struct IshiWheelWork_s {
    HuVecF pos; //0x00
    HuVecF hookPos; //0x0C
    float scaleSpeed; //0x18
    s32 time; //0x1C
    HuVecF rot; //0x20
    HuVecF scale; //0x2C
    HuVecF vel; //0x38
    HuVecF hintVel; //0x44
    s32 kind; //0x50
    s32 motNo; //0x54
    s32 hookNo; //0x58
    s32 side; //0x5C
    s32 mode; //0x60
    HU3D_MODELID mdlId; //0x64
    HU3D_MOTIONID motId[2]; //0x66
} ISHI_WHEEL_WORK;

/* ishi.c */
extern s32 lbl_1_bss_20;
extern s32 lbl_1_bss_24[20];
extern s32 lbl_1_bss_74[6];
extern float lbl_1_bss_8C;
extern s32 lbl_1_bss_90;
extern s32 lbl_1_bss_94;
extern s32 lbl_1_bss_98;
extern HU3D_MODELID lbl_1_bss_9C[2];
extern HU3D_MODELID lbl_1_bss_A0;
extern HU3D_MODELID lbl_1_bss_A2;
extern HU3D_MODELID lbl_1_bss_A4;
extern OMOBJ *lbl_1_bss_A8;
extern OMOBJ *lbl_1_bss_AC[20];
extern s32 lbl_1_bss_FC;
extern s32 lbl_1_bss_100;
extern float lbl_1_bss_104;
extern s32 lbl_1_bss_110;
extern OMOBJMAN *lbl_1_bss_114;
extern GAMEMESID lbl_1_bss_18C;
extern OM_CAMERA_VIEW lbl_1_data_388;
extern u32 lbl_1_data_3A4[6][4];
extern u32 lbl_1_data_404[6];
extern s32 lbl_1_data_41C[5][3];
extern s16 lbl_1_data_458[12];
extern HuVecF lbl_1_data_470;
extern HuVecF lbl_1_data_47C;
extern GXColor lbl_1_data_488;
extern u32 mqData_5C[17];
/* end */

int _prolog(void);
void _epilog(void);
void ObjectSetup(void);
void fn_1_224(OMOBJ *obj);
void fn_1_234(OMOBJ *obj);
void fn_1_7D8(OMOBJ *obj);
void fn_1_82C(HuVecF *vec, float x, float y, float z);

/* The first functions of the other quizzes and their main functions */
void fn_1_229E0(void);
void fn_1_24B40(OMOBJ *obj);
void fn_1_26810(void);
void fn_1_27CA0(OMOBJ *obj);
void fn_1_2A164(void);
void fn_1_2B290(OMOBJ *obj);
void fn_1_2C624(void);
void fn_1_2CEA4(OMOBJ *obj);
void fn_1_2EDB4(void);
void fn_1_2F2B8(OMOBJ *obj);
void fn_1_2F890(void);
void fn_1_2FFA4(OMOBJ *obj);

/* The messages of the quizzes */
void fn_1_83C(void);
void fn_1_A38(u32 mesNum);
void fn_1_C78(void);
void fn_1_E74(u32 mesNum);
void fn_1_10B4(u32 mesNum);
void fn_1_12F4(void);
void fn_1_14F0(u32 mesNum);
void fn_1_1730(void);
void fn_1_192C(void);
void fn_1_1B28(void);
void fn_1_1D24(void);
void fn_1_1F20(u32 mesNum);
void fn_1_2160(void);
void fn_1_235C(void);
void fn_1_2558(void);
void fn_1_2670(void);

void fn_1_2788(OMOBJ *obj, s32 motNo, float time, u32 attr);
void fn_1_2800(void);
s32 fn_1_29AC(s32 kind);
s32 fn_1_2A18(HuVecF *pos1, float r1, HuVecF *pos2, float r2);
s32 fn_1_2A78(HuVecF *pos1, float r1, HuVecF *pos2, float r2);
float fn_1_2AD8(float start, float end, float weight);
float fn_1_2BDC(float start, float end, s32 time);
void fn_1_2D18(HU3D_MODELID modelId, char *objName, HuVecF *pos);
void fn_1_2D70(void);

/* Counting quiz 1: the objects that run past */
void fn_1_14EE0(void);
s32 fn_1_15714(void);
void fn_1_15828(void);
void fn_1_15968(void);
void fn_1_1598C(OMOBJ *obj);
void fn_1_15F94(OMOBJ *obj);
void fn_1_161F8(void);
s32 fn_1_1626C(s32 row, s32 col, s32 kind, s32 no);
void fn_1_162F8(OMOBJ *obj);
void fn_1_164B8(HU3D_MODELID modelId, float speed, s32 kind);
s32 fn_1_16628(float x);
s32 fn_1_166D4(HuVecF *pos, s32 kind, s32 no);
void fn_1_16874(void);
s32 fn_1_168F4(void);
void fn_1_16960(void);
s32 fn_1_16BA8(s32 row, s32 col, s32 no);
void fn_1_16D74(void);
void fn_1_16E38(void);
s32 fn_1_16EFC(s32 speed);

/* Counting quiz 2: the objects in the spotlight */
void fn_1_1706C(void);
s32 fn_1_17974(void);
void fn_1_17A88(void);
void fn_1_17BC8(void);
void fn_1_17BEC(OMOBJ *obj);
void fn_1_1833C(OMOBJ *obj);
s32 fn_1_18578(s32 row, s32 col, s32 kind, s32 no);
void fn_1_18604(OMOBJ *obj);
s32 fn_1_18670(HuVecF *pos, s32 kind, s32 no);
void fn_1_18858(void);
void fn_1_18998(void);
s32 fn_1_18A5C(void);
s32 fn_1_18D3C(void);
void fn_1_1901C(void);
s32 fn_1_19280(void);
void fn_1_19560(void);

/* The memory quiz: the characters that hide behind boxes */
void fn_1_197D4(void);
void fn_1_19FB4(void);
void fn_1_19FD8(OMOBJ *obj);
s32 fn_1_1A48C(void);
void fn_1_1A4F8(OMOBJ *obj);
void fn_1_1A708(OMOBJ *obj);
s32 fn_1_1AE10(OMOBJ *obj, float x, float y, float z, float r1, float r2);
void fn_1_1AFC8(OMOBJ *obj);
void fn_1_1B2A4(OMOBJ *obj);
void fn_1_1B5FC(OMOBJ *obj, s32 motNo, float time, u32 attr);
void fn_1_1B67C(OMOBJ *obj, s32 motNo, float time, u32 attr);
void fn_1_1B6F0(void);
void fn_1_1BABC(void);
s32 fn_1_1BB8C(void);
void fn_1_1BBF8(void);
s32 fn_1_1BD00(s32 no);
void fn_1_1BD78(void);
s32 fn_1_1BE5C(s32 charNo);
void fn_1_1BEC8(void);
s32 fn_1_1BFA4(s32 no);
void fn_1_1C010(void);
void fn_1_1C14C(void);

/* The variety quiz with the turning cubes */
void fn_1_1C210(void);
void fn_1_1D578(void);
void fn_1_1D6BC(OMOBJ *obj);
void fn_1_1D82C(OMOBJ *obj);
void fn_1_1DA74(OMOBJ *obj);
void fn_1_1DB00(OMOBJ *obj);
void fn_1_1DB98(void);
void fn_1_1DBBC(OMOBJ *obj);
void fn_1_1E364(void);
void fn_1_1E460(void);
void fn_1_1E524(s16 layerNo);
void fn_1_1E600(s16 x, s16 y, s32 w, s32 h, s32 format, void *buf);
s32 fn_1_1E680(float value);
void fn_1_1E6B8(void);
float fn_1_1F644(float angle, s32 time);
void fn_1_1F690(void);

/* Comparison quiz 1: the two wheels */
void fn_1_1FB04(void);
void fn_1_20804(OMOBJ *obj);
void fn_1_20B70(void);
void fn_1_211C4(u8 value, u8 side);
void fn_1_21230(void);
void fn_1_21568(void);
void fn_1_21604(void);
void fn_1_216A0(void);
void fn_1_21764(OMOBJ *obj);
void fn_1_21B14(OMOBJ *obj);
void fn_1_21E00(void);
void fn_1_22058(void);
s32 fn_1_2233C(s32 kind, s32 side);
s32 fn_1_223B8(s32 no, s32 side);
void fn_1_22434(void);
void fn_1_22458(void);
void fn_1_225AC(HU3D_MODELID modelId, char *objName, HuVecF *pos);
void fn_1_22604(void);

#endif
