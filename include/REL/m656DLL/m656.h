#ifndef _REL_M656DLL_M656_H
#define _REL_M656DLL_M656_H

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

/* A 4x4 matrix (row vectors, translation in row 3), copied as a whole */
typedef struct M656Mtx44_s {
    float m[4][4];
} M656_MTX44;

/* A homogeneous vector (size 0x10) */
typedef struct M656Vec4_s {
    float x;
    float y;
    float z;
    float w;
} M656_VEC4;

/* An axis-aligned box (size 0x18) */
typedef struct M656Box_s {
    HuVecF min; /* 0x00 */
    HuVecF max; /* 0x0C */
} M656_BOX;

/* A sphere (size 0x10) */
typedef struct M656Sphere_s {
    HuVecF pos; /* 0x00 */
    float radius; /* 0x0C */
} M656_SPHERE;

/* A segment: origin and direction, the end is origin + dir (size 0x18) */
typedef struct M656Seg_s {
    HuVecF origin; /* 0x00 */
    HuVecF dir; /* 0x0C */
} M656_SEG;

/* A capsule: a segment with a radius (size 0x1C) */
typedef struct M656Capsule_s {
    M656_SEG seg; /* 0x00 */
    float radius; /* 0x18 */
} M656_CAPSULE;

/* A triangle: origin and two edges (size 0x24) */
typedef struct M656Tri_s {
    HuVecF origin; /* 0x00 */
    HuVecF edge0; /* 0x0C */
    HuVecF edge1; /* 0x18 */
} M656_TRI;

/* An entry of a course table (lbl_1_data_7C) (size 0x10) */
typedef struct M656CourseItem_s {
    s16 type; /* 0x00 */
    HuVecF pos; /* 0x04 */
} M656_COURSEITEM;

/* The game object's work (fn_1_5050) (size 0xC) */
typedef struct M656Work_s {
    s32 unk0; /* 0x00 */
    s16 streamNo; /* 0x04 */
    s32 seNo; /* 0x08 */
} M656_WORK;

/* A player's object work (fn_1_6990, part 2) (size 0x60); fields part 1 sets */
typedef struct M656Player_s {
    s32 unk0; /* 0x00 */
    s16 unk4; /* 0x04 */
    s16 unk6; /* 0x06 */
    s16 unk8; /* 0x08 */
    s16 playerNo; /* 0x0A */
    u8 unkC[0x60 - 0xC];
} M656_PLAYER;

/* A course object's work (fn_1_8B4C, part 2) (size 0x4) */
typedef struct M656Course_s {
    s16 no; /* 0x00 */
    s16 courseNo; /* 0x02: lbl_1_data_7C row */
} M656_COURSE;

/* setup.c (0x0-0x214) */
void ObjectSetup(void);
void fn_1_F4(void);
void fn_1_118(s16 mode, s16 frameNo);
void fn_1_14C(s16 mode, s16 frameNo);
void fn_1_150(s16 mode, s16 frameNo);
void fn_1_154(s16 mode, s16 frameNo);
void fn_1_158(s16 mode, s16 frameNo);
void fn_1_15C(s16 mode, s16 frameNo);
void fn_1_160(s16 mode, s16 frameNo);
void fn_1_164(s16 mode, s16 frameNo);
void fn_1_168(s16 mode, s16 frameNo);
void *fn_1_16C(int prio, u32 size, OMOBJ_FUNC func);
void fn_1_20C(OMOBJ *obj, OMOBJ_FUNC func);

/* vecmath.c (0x214-0x2310) */
float fn_1_214(float min, float max);
float fn_1_25C(float x);
void fn_1_2E0(HuVecF *vec, float x, float y, float z);
float fn_1_2F0(HuVecF *vec);
float fn_1_410(HuVecF *vec);
float fn_1_440(HuVecF *a, HuVecF *b);
void fn_1_470(HuVecF *out, HuVecF *a, HuVecF *b);
void fn_1_4A8(HuVecF *out, HuVecF *a, HuVecF *b);
void fn_1_4E0(HuVecF *out, HuVecF *a, HuVecF *b);
float fn_1_518(HuVecF *out, HuVecF *in);
void fn_1_6F8(HuVecF *out, HuVecF *in, float scale);
void fn_1_730(HuVecF *out, HuVecF *in, Mtx mtx);
BOOL fn_1_7C4(Mtx out, HuVecF *from, HuVecF *to, HuVecF *up);
BOOL fn_1_EBC(HuVecF *rot, Mtx mtx);
void fn_1_1548(Mtx mtx, float angle);
void fn_1_1620(Mtx out, Mtx in, float scale);
void fn_1_1688(HuVecF *out, Mtx mtx, HuVecF *in);
void fn_1_16C0(Mtx out, Mtx in);
void fn_1_16F0(M656_VEC4 *out, M656_MTX44 *mtx, HuVecF *in);
BOOL fn_1_17D4(M656_MTX44 *out, HuVecF *eye, HuVecF *target, HuVecF *up);
BOOL fn_1_1D48(M656_MTX44 *out, float fovy, float aspect);
void fn_1_1E58(M656_MTX44 *out, M656_MTX44 *a, M656_MTX44 *b);
void fn_1_22FC(M656_VEC4 *vec, float x, float y, float z, float w);

/* col.c (0x2310-0x4F4C) */
void fn_1_2310(M656_BOX *box, M656_CAPSULE *capsule);
void fn_1_24C8(M656_BOX *box, M656_SPHERE *sphere);
void fn_1_255C(M656_BOX *box, M656_TRI *tri);
BOOL fn_1_27C0(M656_BOX *a, M656_BOX *b);
BOOL fn_1_2830(M656_SPHERE *a, HuVecF *velA, M656_SPHERE *b, HuVecF *velB, float maxT, float *t, HuVecF *hitPos);
float fn_1_2BE8(M656_SPHERE *a, M656_SPHERE *b);
float fn_1_2C8C(M656_SPHERE *a, M656_SPHERE *b);
float fn_1_2E18(HuVecF *point, M656_TRI *tri, float *s, float *t);
float fn_1_36BC(HuVecF *point, M656_TRI *tri, float *s, float *t);
float fn_1_37E8(M656_SEG *seg0, M656_SEG *seg1, float *s, float *t);
float fn_1_43E4(M656_SEG *seg0, M656_SEG *seg1, float *s, float *t);
float fn_1_4510(HuVecF *point, M656_SEG *seg);
float fn_1_4608(HuVecF *point, M656_SEG *seg);
float fn_1_47EC(M656_SPHERE *sphere, M656_SEG *seg);
float fn_1_4948(M656_SPHERE *sphere, M656_SEG *seg);
float fn_1_4B8C(M656_SPHERE *sphere, M656_CAPSULE *capsule);
float fn_1_4CF8(M656_SPHERE *sphere, M656_CAPSULE *capsule);

/* m656.c (0x4F4C-) */
M656_PLAYER *fn_1_4F4C(s32 no);
void *fn_1_4F64(s16 courseNo, s32 itemNo);
void *fn_1_4F88(s16 no);
void fn_1_4FA4(s16 *teamPlayer);
void fn_1_5050(OMOBJ *obj);
void fn_1_5338(OMOBJ *obj);
void fn_1_53C4(OMOBJ *obj);
void fn_1_5780(OMOBJ *obj);
void fn_1_5FF8(OMOBJ *obj);
void fn_1_6990(OMOBJ *obj);
void fn_1_8B4C(OMOBJ *obj);

extern OMOBJMAN *lbl_1_bss_0;
extern unsigned int lbl_1_data_28[5];
extern s32 lbl_1_data_3C[8];
extern float lbl_1_data_5C[8];
extern M656_COURSEITEM lbl_1_data_7C[4][16];

#endif
