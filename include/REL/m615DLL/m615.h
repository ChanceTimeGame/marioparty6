#ifndef _REL_M615DLL_M615_H
#define _REL_M615DLL_M615_H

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
#include "game/mgscore.h"
#include "game/object.h"
#include "game/pad.h"
#include "game/process.h"
#include "game/seqman.h"
#include "game/sprite.h"
#include "game/wipe.h"
#include "dolphin.h"

#define M615_BALL_MAX 3
#define M615_BLOCK_MAX 26

/* An axis-aligned box (size 0x18) */
typedef struct M615Box_s {
    HuVecF min; /* 0x00 */
    HuVecF max; /* 0x0C */
} M615_BOX;

/* A sphere (size 0x10) */
typedef struct M615Sphere_s {
    HuVecF pos; /* 0x00 */
    float radius; /* 0x0C */
} M615_SPHERE;

/* A segment: origin and direction, the end is origin + dir (size 0x18) */
typedef struct M615Seg_s {
    HuVecF origin; /* 0x00 */
    HuVecF dir; /* 0x0C */
} M615_SEG;

/* A capsule: a segment with a radius (size 0x1C) */
typedef struct M615Capsule_s {
    M615_SEG seg; /* 0x00 */
    float radius; /* 0x18 */
} M615_CAPSULE;

/* A triangle: origin and two edges (size 0x24) */
typedef struct M615Tri_s {
    HuVecF origin; /* 0x00 */
    HuVecF edge0; /* 0x0C */
    HuVecF edge1; /* 0x18 */
} M615_TRI;

/* A rectangle: origin and two edges (size 0x24) */
typedef struct M615Rect_s {
    HuVecF origin; /* 0x00 */
    HuVecF edge0; /* 0x0C */
    HuVecF edge1; /* 0x18 */
} M615_RECT;

/* An oriented box: centre, axes and half sizes (size 0x3C) */
typedef struct M615Obb_s {
    HuVecF center; /* 0x00 */
    HuVecF axis[3]; /* 0x0C */
    float ext[3]; /* 0x30 */
} M615_OBB;

#define M615_HIT_NONE -1
#define M615_HIT_RECT 0
#define M615_HIT_TRI 1

/* A wall or floor of a hit list (size 0x4C) */
typedef struct M615Hit_s {
    s32 type; /* 0x00: M615_HIT_ */
    union {
        M615_RECT rect;
        M615_TRI tri;
    } shape; /* 0x04 */
    HuVecF normal; /* 0x28 */
    M615_BOX box; /* 0x34 */
} M615_HIT;

/* A hit list (fn_1_9140) (size 0x8) */
typedef struct M615HitList_s {
    s32 num; /* 0x00 */
    M615_HIT **hit; /* 0x04 */
} M615_HITLIST;

/* The game object's work (fn_1_9620) (size 0x8) */
typedef struct M615Work_s {
    s32 timer; /* 0x00 */
    s16 streamNo; /* 0x04 */
} M615_WORK;

/* The stage object's work (fn_1_A010) (size 0x4) */
typedef struct M615Stage_s {
    OMOBJ *obj; /* 0x00 */
} M615_STAGE;

/* A block of the wall around the stage (fn_1_A468) (size 0x5C) */
typedef struct M615Block_s {
    HU3D_MODELID mdlId; /* 0x00 */
    M615_OBB obb; /* 0x04 */
    M615_BOX box; /* 0x40 */
    float open; /* 0x58: 1 in place, 0 pushed out by a ball */
} M615_BLOCK;

/* The place of a block of the wall (size 0x18) */
typedef struct M615BlockData_s {
    HuVecF pos; /* 0x00 */
    HuVecF dir; /* 0x0C */
} M615_BLOCKDATA;

/* The object that creates and collides the balls (fn_1_AB58) (size 0x4) */
typedef struct M615BallMan_s {
    s32 unk0; /* 0x00 */
} M615_BALLMAN;

/* A ball (fn_1_B71C) (size 0x58) */
typedef struct M615Ball_s {
    OMOBJ *obj; /* 0x00 */
    u8 unk4[4]; /* 0x04 */
    HU3D_MODELID trailMdlId; /* 0x08 */
    HU3D_MODELID breakMdlId; /* 0x0A */
    HU3D_MODELID hitMdlId; /* 0x0C */
    HU3D_MODELID glowMdlId; /* 0x0E */
    HuVecF pos; /* 0x10 */
    float angle; /* 0x1C */
    float speed; /* 0x20 */
    float scale; /* 0x24 */
    float scaleX; /* 0x28 */
    float scaleY; /* 0x2C */
    s32 no; /* 0x30 */
    HuVecF dir; /* 0x34 */
    HuVecF push; /* 0x40 */
    HuVecF vel; /* 0x4C */
} M615_BALL;

/* The camera object's work (fn_1_CAC4) (size 0x28) */
typedef struct M615Camera_s {
    HU3D_MODELID mdlId; /* 0x00 */
    HuVecF pos; /* 0x04 */
    HuVecF up; /* 0x10 */
    HuVecF target; /* 0x1C */
} M615_CAMERA;

/* A player's score box (fn_1_D118) (size 0x10) */
typedef struct M615Score_s {
    s16 no; /* 0x00 */
    s16 charNo; /* 0x02 */
    s16 posNo; /* 0x04 */
    HUSPR_GROUPID sprGrpId; /* 0x06 */
    MGSCORE *score; /* 0x08 */
    s32 unkC; /* 0x0C */
} M615_SCORE;

/* The object that keeps the players apart (fn_1_D708) (size 0x4) */
typedef struct M615PlayerMan_s {
    s32 unk0; /* 0x00 */
} M615_PLAYERMAN;

/* A player (fn_1_DA90) (size 0x48) */
typedef struct M615Player_s {
    MGPLAYER *player; /* 0x00 */
    s16 no; /* 0x04 */
    s16 charNo; /* 0x06 */
    s16 posNo; /* 0x08 */
    HuVecF oldPos; /* 0x0C */
    HuVecF pos; /* 0x18 */
    s32 hitOnF[M615_BALL_MAX]; /* 0x24: the ball has been clear of the player */
    float hitDist[M615_BALL_MAX]; /* 0x30 */
    s32 activeF; /* 0x3C */
    s32 motNo; /* 0x40 */
    float comPosX; /* 0x44 */
} M615_PLAYER;

/* setup.c (0x0-0x398) */
void ObjectSetup(void);
void fn_1_26C(void);
void fn_1_290(s16 mode, s16 frameNo);
void fn_1_2D0(s16 mode, s16 frameNo);
void fn_1_2D4(s16 mode, s16 frameNo);
void fn_1_2D8(s16 mode, s16 frameNo);
void fn_1_2DC(s16 mode, s16 frameNo);
void fn_1_2E0(s16 mode, s16 frameNo);
void fn_1_2E4(s16 mode, s16 frameNo);
void fn_1_2E8(s16 mode, s16 frameNo);
void fn_1_2EC(s16 mode, s16 frameNo);
void *fn_1_2F0(int prio, u32 size, OMOBJ_FUNC func);
void fn_1_390(OMOBJ *obj, OMOBJ_FUNC func);

/* vecmath.c (0x398-0xA0C) */
float fn_1_398(float x);
void fn_1_444(HuVecF *vec, float x, float y, float z);
float fn_1_454(HuVecF *vec);
float fn_1_574(HuVecF *vec);
float fn_1_5A4(HuVecF *a, HuVecF *b);
void fn_1_5D4(HuVecF *out, HuVecF *a, HuVecF *b);
void fn_1_60C(HuVecF *out, HuVecF *a, HuVecF *b);
void fn_1_644(HuVecF *out, HuVecF *a, HuVecF *b);
float fn_1_67C(HuVecF *out, HuVecF *in);
void fn_1_85C(HuVecF *out, HuVecF *in, float scale);
float fn_1_894(HuVecF *point, HuVecF *start, HuVecF *end);

/* col.c (0xA0C-0x9140) */
void fn_1_A0C(M615_BOX *box, M615_CAPSULE *capsule);
void fn_1_BC4(M615_BOX *box, M615_RECT *rect);
void fn_1_E38(M615_BOX *box, M615_TRI *tri);
void fn_1_109C(M615_BOX *box, M615_OBB *obb);
BOOL fn_1_1478(M615_BOX *a, M615_BOX *b);
float fn_1_14E8(HuVecF *point, M615_RECT *rect, float *pS, float *pT);
float fn_1_16F0(HuVecF *point, M615_RECT *rect, float *pS, float *pT);
float fn_1_181C(M615_SEG *seg0, M615_SEG *seg1, float *pS, float *pT);
float fn_1_2418(M615_SEG *seg0, M615_SEG *seg1, float *pS, float *pT);
float fn_1_2544(M615_SEG *seg, M615_RECT *rect, float *pR, float *pS, float *pT);
float fn_1_4198(M615_SEG *seg, M615_RECT *rect, float *pR, float *pS, float *pT);
float fn_1_42CC(HuVecF *point, M615_TRI *tri, float *pS, float *pT);
float fn_1_4B70(HuVecF *point, M615_TRI *tri, float *pS, float *pT);
float fn_1_4C9C(M615_SEG *seg, M615_TRI *tri, float *pR, float *pS, float *pT);
float fn_1_6308(M615_SEG *seg, M615_TRI *tri, float *pR, float *pS, float *pT);
float fn_1_643C(HuVecF *point, M615_SEG *seg);
float fn_1_6534(HuVecF *point, M615_SEG *seg);
float fn_1_6718(HuVecF *point, M615_OBB *box, float *pX, float *pY, float *pZ);
float fn_1_6960(HuVecF *point, M615_OBB *box, float *pX, float *pY, float *pZ);
void fn_1_6A94(s32 i0, s32 i1, s32 i2, HuVecF *pnt, HuVecF *dir, M615_OBB *box, HuVecF *pmE, float *pT, float *sqrDist);
void fn_1_78B8(HuVecF *pnt, HuVecF *dir, M615_OBB *box, float *pT, float *sqrDist);
void fn_1_7AA0(s32 i0, s32 i1, s32 i2, HuVecF *pnt, HuVecF *dir, M615_OBB *box, float *pT, float *sqrDist);
void fn_1_7EC8(s32 i0, s32 i1, s32 i2, HuVecF *pnt, HuVecF *dir, M615_OBB *box, float *pT, float *sqrDist);
void fn_1_80B8(HuVecF *pnt, M615_OBB *box, float *sqrDist);
float fn_1_8230(M615_SEG *line, M615_OBB *box, float *pT, float *pX, float *pY, float *pZ);
float fn_1_8BCC(M615_SEG *line, M615_OBB *box, float *pT, float *pX, float *pY, float *pZ);
float fn_1_8D08(M615_SEG *seg, M615_OBB *box, float *pT, float *pX, float *pY, float *pZ);
float fn_1_8EB0(M615_SEG *seg, M615_OBB *box, float *pT, float *pX, float *pY, float *pZ);

/* hit.c (0x9140-0x9500) */
void fn_1_9140(M615_HITLIST **list, s32 num);
M615_HIT *fn_1_9228(M615_HITLIST *list, s32 no);
M615_HIT *fn_1_9238(M615_HITLIST *list, M615_CAPSULE *capsule);

/* m615.c (0x9500-0x10818) */
M615_PLAYER *fn_1_9500(s32 no);
M615_BALL *fn_1_9518(s32 no);
void fn_1_9530(s32 *team);
void fn_1_9620(OMOBJ *obj);
void fn_1_9884(OMOBJ *obj);
void fn_1_98E4(OMOBJ *obj);
void fn_1_9948(OMOBJ *obj);
void fn_1_99D0(OMOBJ *obj);
void fn_1_9C28(OMOBJ *obj);
void fn_1_9CDC(OMOBJ *obj);
s32 fn_1_9D18(HSF_OBJECT *obj);
void fn_1_9D3C(HSF_OBJECT *obj, s32 no, M615_TRI *tri);
void fn_1_9E04(M615_HITLIST *list, HSF_OBJECT *obj, s32 no, s32 hitNo);
void fn_1_9FCC(HSF_OBJECT *obj, s32 no, HuVecF *normal);
void fn_1_A010(OMOBJ *obj);
void fn_1_A454(OMOBJ *obj);
void fn_1_A468(OMOBJ *obj);
void fn_1_A6A4(OMOBJ *obj);
void fn_1_A9C8(OMOBJ *obj);
void fn_1_AB58(OMOBJ *obj);
void fn_1_ABF4(OMOBJ *obj);
void fn_1_AF3C(HU3D_MODEL *modelP, HU3D_PARTICLE *particleP, Mtx mtx);
void fn_1_AFB0(HU3D_MODEL *modelP, HU3D_PARTICLE *particleP, Mtx mtx);
void fn_1_B094(HU3D_MODEL *modelP, HU3D_PARTICLE *particleP, Mtx mtx);
void fn_1_B4F8(HU3D_MODEL *modelP, HU3D_PARTICLE *particleP, Mtx mtx);
void fn_1_B71C(OMOBJ *obj);
void fn_1_BCE8(OMOBJ *obj);
void fn_1_C9DC(OMOBJ *obj);
void fn_1_CAB0(OMOBJ *obj);
void fn_1_CAC4(OMOBJ *obj);
void fn_1_CB3C(OMOBJ *obj);
void fn_1_CBD0(OMOBJ *obj);
void fn_1_D118(OMOBJ *obj);
void fn_1_D270(OMOBJ *obj);
void fn_1_D2D8(OMOBJ *obj);
void fn_1_D32C(float radius);
void fn_1_D708(OMOBJ *obj);
void fn_1_D748(OMOBJ *obj);
void fn_1_D7A8(OMOBJ *obj);
void fn_1_D7E8(M615_PLAYER *work, s32 motNo, float shift, u32 attr);
void fn_1_D864(M615_PLAYER *work);
void fn_1_DA90(OMOBJ *obj);
void fn_1_DD08(OMOBJ *obj);
void fn_1_DDA0(OMOBJ *obj);
void fn_1_E02C(OMOBJ *obj);
void fn_1_E358(OMOBJ *obj);
void fn_1_E6BC(OMOBJ *obj);
void fn_1_E8EC(OMOBJ *obj);
void fn_1_EC50(OMOBJ *obj);
void fn_1_EFD4(OMOBJ *obj);
void fn_1_F058(OMOBJ *obj);
s32 fn_1_F170(M615_PLAYER *work, s32 *stkX);
s32 fn_1_F2D4(M615_PLAYER *work, s32 *stkX);
s32 fn_1_F554(M615_PLAYER *work, s32 *stkX);
s32 fn_1_F938(M615_PLAYER *work, s32 *stkX);

extern M615_WORK *lbl_1_bss_0;
extern OMOBJMAN *lbl_1_bss_4;
extern s32 lbl_1_bss_8; /* camera and players done with the result */
extern s32 lbl_1_bss_C[4]; /* result by player: 1 won, -1 lost, 0 nobody scored */
extern s32 lbl_1_bss_1C[4]; /* score by player */
extern M615_BALL *lbl_1_bss_2C[M615_BALL_MAX];
extern M615_PLAYER *lbl_1_bss_38[4];
extern M615_HITLIST *lbl_1_bss_48;

#endif
