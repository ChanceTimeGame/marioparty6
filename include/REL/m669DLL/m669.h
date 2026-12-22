#ifndef _REL_M669DLL_M669_H
#define _REL_M669DLL_M669_H

#include "game/actman.h"
#include "game/audio.h"
#include "game/charman.h"
#include "game/data.h"
#include "game/flag.h"
#include "game/frand.h"
#include "game/gamemes.h"
#include "game/gamework.h"
#include "game/hsfex.h"
#include "game/hu3d.h"
#include "game/memory.h"
#include "game/mic.h"
#include "game/object.h"
#include "game/pad.h"
#include "game/process.h"
#include "game/seqman.h"
#include "game/sprite.h"
#include "game/wipe.h"
#include "dolphin.h"

/* An axis-aligned box (size 0x18) */
typedef struct M669Box_s {
    HuVecF min; /* 0x00 */
    HuVecF max; /* 0x0C */
} M669_BOX;

/* A sphere (size 0x10) */
typedef struct M669Sphere_s {
    HuVecF pos; /* 0x00 */
    float radius; /* 0x0C */
} M669_SPHERE;

#define M669_PLAYER_MAX 3
#define M669_KID_MAX 36
#define M669_THWOMP_MAX 3
#define M669_AREA_MAX 16

/* The crowd's counts (size 0x3C) */
typedef struct M669Crowd_s {
    s16 areaNum[M669_AREA_MAX]; /* 0x00: kids in an area */
    s16 num20; /* 0x20 */
    s16 num22; /* 0x22 */
    s16 num24; /* 0x24 */
    s16 num26; /* 0x26 */
    s16 num28; /* 0x28 */
    s16 num2A; /* 0x2A */
    HuVecF center; /* 0x2C */
    s32 unk38; /* 0x38 */
} M669_CROWD;

/* The players' areas (fn_1_6D38) (size 0x44) */
typedef struct M669Area_s {
    s16 playerNum[M669_AREA_MAX]; /* 0x00: players near an area */
    s16 nearNo[M669_AREA_MAX]; /* 0x20: nearest player */
    s16 unk40; /* 0x40 */
} M669_AREA;

/* A member of the crowd (size 0x88) */
typedef struct M669Kid_s {
    s16 no; /* 0x00 */
    u16 state; /* 0x02 */
    HU3D_MODELID mdlId; /* 0x04 */
    HU3D_MOTIONID motId[5]; /* 0x06 */
    HuVecF pos; /* 0x10 */
    HuVecF unk1C; /* 0x1C */
    HuVecF unk28; /* 0x28 */
    HuVecF move; /* 0x34 */
    HuVecF unk40; /* 0x40 */
    HuVecF unk4C; /* 0x4C */
    s32 unk58; /* 0x58 */
    float rotY; /* 0x5C */
    float goalRotY; /* 0x60 */
    s16 motNo; /* 0x64 */
    s16 mode; /* 0x66 */
    s32 maxTime; /* 0x68 */
    s32 timer; /* 0x6C */
    float speed; /* 0x70 */
    s32 unk74; /* 0x74 */
    HU3D_MODELID particleMdlId; /* 0x78 */
    HU3D_MODELID effMdlId; /* 0x7A */
    HU3D_MOTIONID effMotId; /* 0x7C */
    s32 effF; /* 0x80 */
    HU3D_MODELID shadowMdlId; /* 0x84 */
} M669_KID;

/* One of the three players (fn_1_7308) (size 0x24) */
typedef struct M669Player_s {
    s16 no; /* 0x00 */
    s16 charNo; /* 0x02 */
    s16 side; /* 0x04 */
    s16 startNo; /* 0x06 */
    MGPLAYER *player; /* 0x08 */
    s16 hitF; /* 0x0C */
    s16 timer; /* 0x0E */
    s16 unk10; /* 0x10 */
    s16 motNo; /* 0x12 */
    HuVecF vel; /* 0x14 */
    s32 unk20; /* 0x20 */
} M669_PLAYER;

/* The microphone player (fn_1_EA4C) (size 0x14) */
typedef struct M669Solo_s {
    s16 no; /* 0x00 */
    s16 charNo; /* 0x02 */
    s16 side; /* 0x04 */
    MGPLAYER *player; /* 0x08 */
    s16 order; /* 0x0C: spoken order, -1 none */
    s16 timer; /* 0x0E */
    s16 motNo; /* 0x10 */
} M669_SOLO;

/* The thwomps' attack order (fn_1_10C24) (size 0xC) */
typedef struct M669ThwompMan_s {
    s16 order[M669_THWOMP_MAX]; /* 0x00 */
    s16 no; /* 0x06 */
    s32 timer; /* 0x08 */
} M669_THWOMPMAN;

struct M669Ball_s;

/* A thwomp (fn_1_11134) (size 0x34) */
typedef struct M669Thwomp_s {
    s16 no; /* 0x00 */
    HU3D_MODELID mdlId; /* 0x02 */
    HU3D_MOTIONID motId[6]; /* 0x04 */
    HuVecF pos; /* 0x10 */
    s16 attackF; /* 0x1C */
    s16 motNo; /* 0x1E */
    s32 timer; /* 0x20 */
    HuVecF move; /* 0x24 */
    struct M669Ball_s *ball; /* 0x30 */
} M669_THWOMP;

/* The ball it throws (fn_1_130C8) (size 0x5C) */
typedef struct M669Ball_s {
    M669_THWOMP *thwomp; /* 0x00 */
    HU3D_MODELID mdlId; /* 0x04 */
    s16 state; /* 0x06 */
    HuVecF pos; /* 0x08 */
    HuVecF oldPos; /* 0x14 */
    HuVecF goal; /* 0x20 */
    HuVecF vel; /* 0x2C */
    HuVecF accel; /* 0x38 */
    HuVecF move; /* 0x44 */
    s32 timer; /* 0x50 */
    s32 hitF; /* 0x54 */
    s32 insideF; /* 0x58 */
} M669_BALL;

void *fn_1_1A8(int prio, u32 size, OMOBJ_FUNC func);
void fn_1_248(OMOBJ *obj, OMOBJ_FUNC func);
float fn_1_298(float x);
void fn_1_31C(HuVecF *vec, float x, float y, float z);
float fn_1_32C(HuVecF *vec);
float fn_1_44C(HuVecF *vec);
float fn_1_47C(HuVecF *a, HuVecF *b);
void fn_1_4AC(HuVecF *out, HuVecF *a, HuVecF *b);
void fn_1_4E4(HuVecF *out, HuVecF *a, HuVecF *b);
void fn_1_51C(HuVecF *out, HuVecF *a, HuVecF *b);
float fn_1_554(HuVecF *out, HuVecF *in);
void fn_1_734(HuVecF *out, HuVecF *in, float scale);
void fn_1_2504(M669_BOX *box, M669_SPHERE *sphere);
BOOL fn_1_27FC(M669_BOX *a, M669_BOX *b);
BOOL fn_1_286C(M669_SPHERE *a, HuVecF *moveA, M669_SPHERE *b, HuVecF *moveB, float *time, HuVecF *hitPos, float max);
float fn_1_2C24(M669_SPHERE *a, M669_SPHERE *b);
M669_CROWD *fn_1_4F88(void);
M669_KID *fn_1_4F98(s32 no);
M669_AREA *fn_1_4FB0(void);
M669_PLAYER *fn_1_4FC0(s32 no);
M669_SOLO *fn_1_4FD8(void);
M669_THWOMP *fn_1_4FE8(s32 no);
void fn_1_88A0(void);
void fn_1_8A70(M669_KID *work);
void fn_1_8ED8(M669_KID *work, s16 motNo);
float fn_1_8F3C(M669_KID *work, float rotY, float div);
void fn_1_AAAC(OMOBJ *obj);
void fn_1_AD6C(OMOBJ *obj);
void fn_1_B1C0(OMOBJ *obj);
void fn_1_C040(OMOBJ *obj);
void fn_1_C2A8(OMOBJ *obj);
void fn_1_C59C(OMOBJ *obj);
void fn_1_C844(OMOBJ *obj);
void fn_1_CBB4(OMOBJ *obj);
void fn_1_D010(OMOBJ *obj);
void fn_1_D2EC(OMOBJ *obj);
void fn_1_D830(OMOBJ *obj);
void fn_1_DA54(OMOBJ *obj);
void fn_1_DC78(OMOBJ *obj);
void fn_1_DE9C(OMOBJ *obj);
void fn_1_E0C0(OMOBJ *obj);
void fn_1_E474(OMOBJ *obj);
void fn_1_E648(OMOBJ *obj);
void fn_1_E968(HUMC_RESPONSE *resp);
void fn_1_E9C4(M669_SOLO *work, s16 motNo, float shift, u32 attr);
void fn_1_EA4C(OMOBJ *obj);
void fn_1_EC3C(OMOBJ *obj);
void fn_1_EE80(OMOBJ *obj);
void fn_1_EF10(OMOBJ *obj);
void fn_1_EFB0(OMOBJ *obj);
void fn_1_FAFC(OMOBJ *obj);
void fn_1_1097C(OMOBJ *obj);
void fn_1_10A74(OMOBJ *obj);
void fn_1_10AB8(OMOBJ *obj);
void fn_1_10C24(OMOBJ *obj);
void fn_1_10D48(OMOBJ *obj);
void fn_1_10DE8(OMOBJ *obj);
void fn_1_10E64(M669_THWOMP *work, s16 motNo, float shift, u32 attr);
float fn_1_10EE4(M669_THWOMP *work, float rotY, float div);
void fn_1_11134(OMOBJ *obj);
void fn_1_11368(OMOBJ *obj);
void fn_1_113EC(OMOBJ *obj);
void fn_1_116C0(OMOBJ *obj);
void fn_1_1173C(OMOBJ *obj);
void fn_1_117D0(OMOBJ *obj);
void fn_1_11C04(OMOBJ *obj);
void fn_1_11C64(OMOBJ *obj);
void fn_1_11D04(OMOBJ *obj);
void fn_1_12138(OMOBJ *obj);
void fn_1_12198(OMOBJ *obj);
void fn_1_12238(OMOBJ *obj);
void fn_1_1268C(OMOBJ *obj);
void fn_1_126EC(OMOBJ *obj);
void fn_1_127A0(OMOBJ *obj);
void fn_1_12B8C(OMOBJ *obj);
void fn_1_12C58(OMOBJ *obj);
void fn_1_12CA8(OMOBJ *obj);
void fn_1_12FD0(OMOBJ *obj);
void fn_1_130C8(OMOBJ *obj);
void fn_1_1316C(OMOBJ *obj);
void fn_1_133B0(OMOBJ *obj);
void fn_1_137A0(OMOBJ *obj);
void fn_1_1384C(M669_PLAYER *work, float rotY, float rate, float speed);
BOOL fn_1_13BA0(M669_PLAYER *work);

#endif
