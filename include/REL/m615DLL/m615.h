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
#include "game/object.h"
#include "game/process.h"
#include "game/seqman.h"
#include "game/sprite.h"
#include "game/wipe.h"
#include "dolphin.h"

/* An axis-aligned box (size 0x18) */
typedef struct M615Box_s {
    HuVecF min; /* 0x00 */
    HuVecF max; /* 0x0C */
} M615_BOX;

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
    s32 unk0; /* 0x00 */
    s16 streamNo; /* 0x04 */
} M615_WORK;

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

/* m615.c (0x9500-) */
void fn_1_9620(OMOBJ *obj);

extern M615_WORK *lbl_1_bss_0;
extern OMOBJMAN *lbl_1_bss_4;

#endif
