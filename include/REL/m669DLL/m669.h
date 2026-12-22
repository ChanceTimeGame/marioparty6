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

/* A row-vector 4x4 matrix (size 0x40) */
typedef struct M669Mtx44_s {
    float m[4][4];
} M669_MTX44;

/* A 4-component vector (size 0x10) */
typedef struct M669Vec4_s {
    float x;
    float y;
    float z;
    float w;
} M669_VEC4;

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

/* A segment: origin and direction, the end is origin + dir (size 0x18) */
typedef struct M669Seg_s {
    HuVecF origin; /* 0x00 */
    HuVecF dir; /* 0x0C */
} M669_SEG;

/* A capsule: a segment with a radius (size 0x1C) */
typedef struct M669Capsule_s {
    M669_SEG seg; /* 0x00 */
    float radius; /* 0x18 */
} M669_CAPSULE;

/* A triangle: origin and two edges (size 0x24) */
typedef struct M669Tri_s {
    HuVecF origin; /* 0x00 */
    HuVecF edge0; /* 0x0C */
    HuVecF edge1; /* 0x18 */
} M669_TRI;

#define M669_BALL_MAX 36
#define M669_ZONE_MAX 16
#define M669_GROUP_MAX 3

/* States of the ball manager (M669_BALLMAN.state) */
enum {
    M669_STATE_INIT,
    M669_STATE_ENTER,
    M669_STATE_2,
    M669_STATE_READY
};

/* States of a ball (M669_BALL.state) */
enum {
    M669_BALL_ALIVE,
    M669_BALL_HIT,
    M669_BALL_OUT,
    M669_BALL_GONE
};

/* The game object's work (fn_1_50D8) (size 0x8) */
typedef struct M669Work_s {
    s32 timer; /* 0x00 */
    s16 streamNo; /* 0x04 */
} M669_WORK;

/* The stage object's work (fn_1_59F4) (size 0xC) */
typedef struct M669Stage_s {
    OMOBJ *obj; /* 0x00 */
    s32 seNo; /* 0x04 */
    s32 timer; /* 0x08 */
} M669_STAGE;

/* The camera object's work (fn_1_5C74) (size 0x34) */
typedef struct M669Camera_s {
    s16 timer; /* 0x00 */
    HuVecF posVel; /* 0x04 */
    HuVecF targetVel; /* 0x10 */
    HuVecF pos; /* 0x1C */
    HuVecF target; /* 0x28 */
} M669_CAMERA;

/* The ball manager (fn_1_5FA8) (size 0x40) */
typedef struct M669BallMan_s {
    s16 zoneNum[M669_ZONE_MAX]; /* 0x00: balls in each zone */
    s16 rangeNum[2]; /* 0x20: balls near and far from the centre */
    s16 sideZNum[2]; /* 0x24: balls behind and in front */
    s16 sideXNum[2]; /* 0x28: balls left and right */
    HuVecF center; /* 0x2C: average ball position */
    u32 state; /* 0x38 */
    ANIMDATA *anim; /* 0x3C */
} M669_BALLMAN;

/* What the group is doing (fn_1_6CC4) (size 0x42) */
typedef struct M669GroupMan_s {
    s16 zoneNum[M669_ZONE_MAX]; /* 0x00: players in each zone */
    s16 nearNo[M669_ZONE_MAX]; /* 0x20: player closest to each zone */
    s16 punchNum; /* 0x40 */
} M669_GROUPMAN;

/* A player of the group (fn_1_7308) (size 0x24) */
typedef struct M669Player_s {
    s16 no; /* 0x00 */
    s16 charNo; /* 0x02 */
    s16 grpNo; /* 0x04: 1 */
    s16 idx; /* 0x06 */
    MGPLAYER *player; /* 0x08 */
    s16 stunF; /* 0x0C */
    s16 stunTimer; /* 0x0E */
    s16 timer; /* 0x10 */
    s16 motNo; /* 0x12 */
    HuVecF vel; /* 0x14 */
    s32 punchF; /* 0x20 */
} M669_PLAYER;

/* The single player, who has the microphone (fn_1_EA4C) (size 0x14) */
typedef struct M669Solo_s {
    s16 no; /* 0x00 */
    s16 charNo; /* 0x02 */
    s16 grpNo; /* 0x04: 0 */
    MGPLAYER *player; /* 0x08 */
    s16 cmdNo; /* 0x0C: order given to the balls, -1 none */
    s16 timer; /* 0x0E */
    s16 motNo; /* 0x10 */
} M669_SOLO;

/* A ball: one of the small characters the single player commands (fn_1_9144) (size 0x88) */
typedef struct M669Ball_s {
    s16 no; /* 0x00 */
    u16 state; /* 0x02 */
    HU3D_MODELID mdlId; /* 0x04 */
    HU3D_MOTIONID motId[4]; /* 0x06 */
    HuVecF pos; /* 0x10 */
    HuVecF vel; /* 0x1C */
    HuVecF move; /* 0x28 */
    HuVecF walkVel; /* 0x34 */
    HuVecF hitVel; /* 0x40 */
    HuVecF gravity; /* 0x4C */
    float weight; /* 0x58 */
    float rotY; /* 0x5C: radians */
    float goalRotY; /* 0x60 */
    s16 motNo; /* 0x64 */
    s16 actNo; /* 0x66 */
    s32 maxTime; /* 0x68 */
    s32 timer; /* 0x6C */
    float speed; /* 0x70 */
    s32 readyF; /* 0x74 */
    HU3D_MODELID markMdlId; /* 0x78: particle */
    HU3D_MODELID hitMdlId; /* 0x7A */
    HU3D_MOTIONID hitMotId; /* 0x7C */
    s32 hitDispF; /* 0x80 */
    HU3D_MODELID shadowMdlId; /* 0x84 */
    s16 unk86; /* 0x86 */
} M669_BALL;

/* The order in which the shooters attack (fn_1_10C24) (size 0x10) */
typedef struct M669MarkMan_s {
    s16 order[M669_GROUP_MAX]; /* 0x00 */
    s16 no; /* 0x06 */
    s32 timer; /* 0x08 */
    s32 unkC; /* 0x0C */
} M669_MARKMAN;

struct M669Shot_s;

/* A shooter outside the arena (fn_1_11134) (size 0x34) */
typedef struct M669Mark_s {
    s16 no; /* 0x00 */
    HU3D_MODELID mdlId; /* 0x02 */
    HU3D_MOTIONID motId[6]; /* 0x04 */
    HuVecF pos; /* 0x10 */
    s16 attackF; /* 0x1C */
    s16 motNo; /* 0x1E */
    s32 timer; /* 0x20 */
    HuVecF move; /* 0x24 */
    struct M669Shot_s *shot; /* 0x30 */
} M669_MARK;

/* What a shooter shoots (fn_1_130C8) (size 0x5C) */
typedef struct M669Shot_s {
    M669_MARK *mark; /* 0x00 */
    HU3D_MODELID mdlId; /* 0x04 */
    s16 state; /* 0x06: 0 idle, 1 shot */
    HuVecF pos; /* 0x08 */
    HuVecF oldPos; /* 0x14 */
    HuVecF goal; /* 0x20 */
    HuVecF vel; /* 0x2C */
    HuVecF accel; /* 0x38 */
    HuVecF move; /* 0x44 */
    s32 timer; /* 0x50 */
    s32 hitF; /* 0x54 */
    s32 insideF; /* 0x58 */
} M669_SHOT;

/* setup.c (0x0-0x250) */
void ObjectSetup(void);
void fn_1_F0(void);
void fn_1_114(s16 mode, s16 frameNo);
void fn_1_16C(s16 mode, s16 frameNo);
void fn_1_170(s16 mode, s16 frameNo);
void fn_1_174(s16 mode, s16 frameNo);
void fn_1_178(s16 mode, s16 frameNo);
void fn_1_17C(s16 mode, s16 frameNo);
void fn_1_180(s16 mode, s16 frameNo);
void fn_1_184(s16 mode, s16 frameNo);
void fn_1_188(s16 mode, s16 frameNo);
void *fn_1_1A8(int prio, u32 size, OMOBJ_FUNC func);
void fn_1_248(OMOBJ *obj, OMOBJ_FUNC func);

/* vecmath.c (0x250-0x234C) */
float fn_1_250(float min, float max);
float fn_1_298(float x);
void fn_1_31C(HuVecF *vec, float x, float y, float z);
float fn_1_32C(HuVecF *vec);
float fn_1_44C(HuVecF *vec);
float fn_1_47C(HuVecF *a, HuVecF *b);
void fn_1_4AC(HuVecF *out, HuVecF *a, HuVecF *b);
void fn_1_4E4(HuVecF *out, HuVecF *a, HuVecF *b);
void fn_1_51C(HuVecF *out, const HuVecF *a, const HuVecF *b);
float fn_1_554(HuVecF *out, HuVecF *in);
void fn_1_734(HuVecF *out, HuVecF *in, float scale);
void fn_1_76C(HuVecF *out, HuVecF *in, Mtx mtx);
BOOL fn_1_800(Mtx out, HuVecF *from, HuVecF *to, HuVecF *up);
BOOL fn_1_EF8(HuVecF *rot, Mtx mtx);
void fn_1_1584(Mtx mtx, float angle);
void fn_1_165C(Mtx out, Mtx in, float scale);
void fn_1_16C4(HuVecF *out, Mtx mtx, HuVecF *in);
void fn_1_16FC(Mtx out, Mtx in);
void fn_1_172C(M669_VEC4 *out, M669_MTX44 *mtx, HuVecF *in);
BOOL fn_1_1810(M669_MTX44 *out, HuVecF *eye, HuVecF *target, HuVecF *up);
BOOL fn_1_1D84(M669_MTX44 *out, float fovy, float aspect);
void fn_1_1E94(M669_MTX44 *out, M669_MTX44 *a, M669_MTX44 *b);
void fn_1_2338(M669_VEC4 *vec, float x, float y, float z, float w);

/* col.c (0x234C-0x4F88) */
void fn_1_234C(M669_BOX *box, M669_CAPSULE *capsule);
void fn_1_2504(M669_BOX *box, M669_SPHERE *sphere);
void fn_1_2598(M669_BOX *box, M669_TRI *tri);
BOOL fn_1_27FC(M669_BOX *a, M669_BOX *b);
BOOL fn_1_286C(M669_SPHERE *a, HuVecF *velA, M669_SPHERE *b, HuVecF *velB, float maxT, float *t, HuVecF *hitPos);
float fn_1_2C24(M669_SPHERE *a, M669_SPHERE *b);
float fn_1_2CC8(M669_SPHERE *a, M669_SPHERE *b);
float fn_1_2E54(HuVecF *point, M669_TRI *tri, float *pS, float *pT);
float fn_1_36F8(HuVecF *point, M669_TRI *tri, float *pS, float *pT);
float fn_1_3824(M669_SEG *seg0, M669_SEG *seg1, float *pS, float *pT);
float fn_1_4420(M669_SEG *seg0, M669_SEG *seg1, float *pS, float *pT);
float fn_1_454C(HuVecF *point, M669_SEG *seg);
float fn_1_4644(HuVecF *point, M669_SEG *seg);
float fn_1_4828(M669_SPHERE *sphere, M669_SEG *seg);
float fn_1_4984(M669_SPHERE *sphere, M669_SEG *seg);
float fn_1_4BC8(M669_SPHERE *sphere, M669_CAPSULE *capsule);
float fn_1_4D34(M669_SPHERE *sphere, M669_CAPSULE *capsule);

/* m669.c (0x4F88-0x14990) */
M669_BALLMAN *fn_1_4F88(void);
M669_BALL *fn_1_4F98(s32 no);
M669_GROUPMAN *fn_1_4FB0(void);
M669_PLAYER *fn_1_4FC0(s32 no);
M669_SOLO *fn_1_4FD8(void);
M669_MARK *fn_1_4FE8(s32 no);
void fn_1_5000(s16 *order);
void fn_1_50D8(OMOBJ *obj);
void fn_1_5554(OMOBJ *obj);
void fn_1_55B4(OMOBJ *obj);
void fn_1_561C(OMOBJ *obj);
void fn_1_56A4(OMOBJ *obj);
void fn_1_5758(OMOBJ *obj);
void fn_1_5958(OMOBJ *obj);
void fn_1_59E0(OMOBJ *obj);
void fn_1_59F4(OMOBJ *obj);
void fn_1_5BAC(OMOBJ *obj);
void fn_1_5C14(OMOBJ *obj);
void fn_1_5C74(OMOBJ *obj);
void fn_1_5D34(OMOBJ *obj);
void fn_1_5E58(OMOBJ *obj);
void fn_1_5F6C(OMOBJ *obj);
void fn_1_5FA8(OMOBJ *obj);
void fn_1_60A0(OMOBJ *obj);
void fn_1_6CC4(OMOBJ *obj);
void fn_1_6D38(OMOBJ *obj);
void fn_1_6F90(M669_PLAYER *player, s16 motNo, float shift, u32 attr);
void fn_1_7018(M669_PLAYER *player);
void fn_1_7308(OMOBJ *obj);
void fn_1_7498(OMOBJ *obj);
void fn_1_7508(OMOBJ *obj);
void fn_1_77AC(OMOBJ *obj);
void fn_1_78D8(OMOBJ *obj);
void fn_1_7980(OMOBJ *obj);
void fn_1_7D0C(OMOBJ *obj);
void fn_1_80A0(OMOBJ *obj);
void fn_1_8168(OMOBJ *obj);
void fn_1_8354(OMOBJ *obj);
void fn_1_843C(OMOBJ *obj);
void fn_1_8790(OMOBJ *obj);
void fn_1_88A0(void);
void fn_1_8A70(M669_BALL *ball);
void fn_1_8B78(M669_BALL *ball);
void fn_1_8C24(HU3D_MODEL *modelP, HU3D_PARTICLE *particleP, Mtx mtx);
void fn_1_8E44(M669_BALL *ball);
void fn_1_8ED8(M669_BALL *ball, s16 motNo);
float fn_1_8F3C(M669_BALL *ball, float angle, float div);
void fn_1_9144(OMOBJ *obj);
void fn_1_9614(OMOBJ *obj);
void fn_1_9864(OMOBJ *obj);
void fn_1_9D24(OMOBJ *obj);
void fn_1_A3D8(OMOBJ *obj);
void fn_1_A7E4(OMOBJ *obj);
void fn_1_AAAC(OMOBJ *obj);
void fn_1_AD6C(OMOBJ *obj);
void fn_1_AF60(OMOBJ *obj);
void fn_1_B1C0(OMOBJ *obj);
void fn_1_B3D0(OMOBJ *obj);
void fn_1_B960(OMOBJ *obj);
void fn_1_BD8C(OMOBJ *obj);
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
void fn_1_10E64(M669_MARK *work, s16 motNo, float shift, u32 attr);
float fn_1_10EE4(M669_MARK *work, float rotY, float div);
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

extern OMOBJMAN *lbl_1_bss_0;

#endif
