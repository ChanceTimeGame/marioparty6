#ifndef _REL_M645DLL_M645_H
#define _REL_M645DLL_M645_H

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
#include "game/pad.h"
#include "game/process.h"
#include "game/seqman.h"
#include "game/sprite.h"
#include "game/wipe.h"
#include "dolphin.h"

/* An axis-aligned box (size 0x18) */
typedef struct M645Box_s {
    HuVecF min; /* 0x00 */
    HuVecF max; /* 0x0C */
} M645_BOX;

/* A sphere (size 0x10) */
typedef struct M645Sphere_s {
    HuVecF pos; /* 0x00 */
    float radius; /* 0x0C */
} M645_SPHERE;

/* A segment: origin and direction, the end is origin + dir (size 0x18) */
typedef struct M645Seg_s {
    HuVecF origin; /* 0x00 */
    HuVecF dir; /* 0x0C */
} M645_SEG;

/* A capsule: a segment with a radius (size 0x1C) */
typedef struct M645Capsule_s {
    M645_SEG seg; /* 0x00 */
    float radius; /* 0x18 */
} M645_CAPSULE;

/* A rectangle: origin and two edges (size 0x24) */
typedef struct M645Rect_s {
    HuVecF origin; /* 0x00 */
    HuVecF edge0; /* 0x0C */
    HuVecF edge1; /* 0x18 */
} M645_RECT;

#define M645_PANEL_MAX 25
#define M645_PANEL_ROW 5
#define M645_LADDER_ROW 5
#define M645_PLAYER_MOT_MAX 14

typedef struct M645Team_s M645_TEAM;

/* The game object's work (fn_1_2ABC) (size 0x8) */
typedef struct M645Work_s {
    s32 timer; /* 0x00 */
    s16 streamNo; /* 0x04 */
} M645_WORK;

/* The camera object's work (fn_1_32E8) (size 0x58) */
typedef struct M645Camera_s {
    s32 timer; /* 0x00 */
    float width; /* 0x04 */
    float height; /* 0x08 */
    HuVecF pos[2]; /* 0x0C */
    HuVecF target[2]; /* 0x24 */
    HuVecF up[2]; /* 0x3C */
    s32 unk54; /* 0x54 */
} M645_CAMERA;

/* The stage object's work (fn_1_3F38) (size 0x4) */
typedef struct M645Stage_s {
    HU3D_MODELID *mdlId; /* 0x00: two models */
} M645_STAGE;

/* A panel (fn_1_4A64) (size 0x1C) */
typedef struct M645Panel_s {
    M645_TEAM *team; /* 0x00 */
    s16 side; /* 0x04 */
    s16 no; /* 0x06 */
    HU3D_MODELID mdlId; /* 0x08 */
    HU3D_MODELID effMdlId; /* 0x0A */
    s32 state; /* 0x0C: 0 dirty, 2 and 3 wet, 5 wiped, 6 clean, 7 unused */
    s32 timer; /* 0x10 */
    HU3D_MOTIONID motId[4]; /* 0x14 */
} M645_PANEL;

/* A team's wall (fn_1_43C0) (size 0xDC) */
struct M645Team_s {
    struct M645TeamMan_s *man; /* 0x00 */
    M645_PANEL *panel[M645_PANEL_MAX]; /* 0x04 */
    s16 no; /* 0x68 */
    s16 panelNum; /* 0x6A: panels still dirty */
    s32 clearF; /* 0x6C */
    HU3D_MODELID mdlId[2]; /* 0x70 */
    HU3D_MODELID cleanMdlId; /* 0x74 */
    HU3D_MODELID cleanMdlId2; /* 0x76 */
    HU3D_MOTIONID cleanMotId; /* 0x78 */
    HU3D_MODELID lightMdlId[12]; /* 0x7A: night only */
    HU3D_MODELID windowMdlId[12]; /* 0x92: 0 where the panel is clean */
    HU3D_MOTIONID windowMotId[12][2]; /* 0xAA */
};

/* The teams (fn_1_405C) (size 0x8) */
typedef struct M645TeamMan_s {
    M645_TEAM *team[2]; /* 0x00 */
} M645_TEAMMAN;

/* A partition between two panel columns (size 0x3C) */
typedef struct M645Wall_s {
    M645_RECT rect; /* 0x00 */
    M645_BOX box; /* 0x24 */
} M645_WALL;

/* The collision object's work (fn_1_557C) (size 0x8) */
typedef struct M645WallMan_s {
    s16 num; /* 0x00 */
    M645_WALL *wall; /* 0x04 */
} M645_WALLMAN;

/* A node of the walking graph, one per panel (size 0xC) */
typedef struct M645Node_s {
    s32 num; /* 0x00 */
    struct M645Node_s **link; /* 0x04 */
    s32 no; /* 0x08 */
} M645_NODE;

/* A floor's partition places (size 0x18) */
typedef struct M645Floor_s {
    HuVecF left; /* 0x00 */
    HuVecF right; /* 0x0C */
} M645_FLOOR;

/* A player (fn_1_8738) (size 0x68) */
typedef struct M645Player_s {
    OMOBJ *obj; /* 0x00 */
    OMOBJ *toolObj; /* 0x04 */
    HU3D_MODELID markMdlId; /* 0x08: particle */
    HU3D_MODELID itemMdlId; /* 0x0A: held in the hand */
    s16 no; /* 0x0C */
    s16 side; /* 0x0E: team */
    s16 charNo; /* 0x10 */
    s16 motNo; /* 0x12 */
    float rotY; /* 0x14 */
    HuVecF pos; /* 0x18 */
    s32 state; /* 0x24: 0 walking, 1 on a ladder, 2 and 3 working */
    s32 toolNo; /* 0x28: 0 sprayer, 1 mop */
    s16 ladderNo; /* 0x2C: 0 left, 1 right */
    s16 row; /* 0x2E: 0 top, 4 ground */
    s16 panelNo; /* 0x30 */
    s16 timer; /* 0x32 */
    s16 partnerNo; /* 0x34 */
    s32 ovlF; /* 0x38 */
    HU3D_MODELID shadowMdlId; /* 0x3C */
    float height; /* 0x40 */
    s16 orderNo; /* 0x44: start position */
    HU3D_MODELID demoMdlId; /* 0x46 */
    HU3D_MODELID demoEffMdlId; /* 0x48 */
    HU3D_MOTIONID demoMotId[3]; /* 0x4A: retail also stores and reads a fourth entry, the first half of unk50 */
    s32 unk50; /* 0x50 */
    M645_NODE *nextNode; /* 0x54: next step */
    M645_NODE *goalNode; /* 0x58 */
    s32 hitF; /* 0x5C */
    s16 comWait; /* 0x60 */
    s16 comTimer; /* 0x62 */
    s16 comMode; /* 0x64 */
} M645_PLAYER;

/* A player's reflection in the windows (fn_1_649C) (size 0x10) */
typedef struct M645Mirror_s {
    M645_PLAYER *player; /* 0x00 */
    HU3D_MODELID mdlId; /* 0x04 */
    s32 ovlF; /* 0x08 */
    s16 motNo; /* 0x0C */
} M645_MIRROR;

/* setup.c (0x0-0x20C) */
void ObjectSetup(void);
void fn_1_F0(void);
void fn_1_110(s16 mode, s16 frameNo);
void fn_1_144(s16 mode, s16 frameNo);
void fn_1_148(s16 mode, s16 frameNo);
void fn_1_14C(s16 mode, s16 frameNo);
void fn_1_150(s16 mode, s16 frameNo);
void fn_1_154(s16 mode, s16 frameNo);
void fn_1_158(s16 mode, s16 frameNo);
void fn_1_15C(s16 mode, s16 frameNo);
void fn_1_160(s16 mode, s16 frameNo);
void *fn_1_164(int prio, u32 size, OMOBJ_FUNC func);
void fn_1_204(OMOBJ *obj, OMOBJ_FUNC func);

/* vecmath.c (0x20C-0x708) */
float fn_1_20C(float x);
void fn_1_2B8(HuVecF *vec, float x, float y, float z);
float fn_1_2C8(HuVecF *vec);
float fn_1_3E8(HuVecF *vec);
float fn_1_418(HuVecF *a, HuVecF *b);
void fn_1_448(HuVecF *out, HuVecF *a, HuVecF *b);
void fn_1_480(HuVecF *out, HuVecF *a, HuVecF *b);
void fn_1_4B8(HuVecF *out, HuVecF *a, HuVecF *b);
float fn_1_4F0(HuVecF *out, HuVecF *in);
void fn_1_6D0(HuVecF *out, HuVecF *in, float scale);

/* col.c (0x708-0x2970) */
void fn_1_708(M645_BOX *box, M645_CAPSULE *capsule);
void fn_1_8C0(M645_BOX *box, M645_RECT *rect);
void fn_1_B34(M645_BOX *box, M645_SPHERE *sphere);
BOOL fn_1_BC8(M645_BOX *a, M645_BOX *b);
float fn_1_C38(HuVecF *point, M645_RECT *rect, float *s, float *t);
float fn_1_E40(HuVecF *point, M645_RECT *rect, float *s, float *t);
float fn_1_F6C(M645_SPHERE *sphere, M645_RECT *rect, float *s, float *t);
float fn_1_FFC(M645_SPHERE *sphere, M645_RECT *rect, float *s, float *t);
float fn_1_1174(M645_SEG *seg0, M645_SEG *seg1, float *s, float *t);
float fn_1_1D70(M645_SEG *seg0, M645_SEG *seg1, float *s, float *t);
float fn_1_1E9C(HuVecF *point, M645_SEG *seg);
float fn_1_1F94(HuVecF *point, M645_SEG *seg);
float fn_1_2178(M645_SPHERE *sphere, const M645_SEG *seg);
float fn_1_22D4(M645_SPHERE *sphere, M645_SEG *seg);
float fn_1_2518(M645_SPHERE *a, M645_SPHERE *b);
float fn_1_25BC(M645_SPHERE *a, M645_SPHERE *b);
float fn_1_2748(M645_CAPSULE *a, M645_CAPSULE *b);
float fn_1_27E8(M645_CAPSULE *a, M645_CAPSULE *b);

/* m645.c (0x2970-0xFCE0) */
M645_NODE *fn_1_2970(s32 no);
s32 fn_1_2984(s32 no);
void fn_1_299C(s32 no, s32 value);
M645_PLAYER *fn_1_29B4(s32 no);
void fn_1_29CC(s32 *order);
void fn_1_2ABC(OMOBJ *obj);
void fn_1_2F3C(OMOBJ *obj);
void fn_1_2F9C(OMOBJ *obj);
void fn_1_2FFC(OMOBJ *obj);
void fn_1_3084(OMOBJ *obj);
void fn_1_30D4(OMOBJ *obj);
void fn_1_3224(OMOBJ *obj);
void fn_1_3278(OMOBJ *obj);
void fn_1_32E8(OMOBJ *obj);
void fn_1_35D8(OMOBJ *obj);
void fn_1_3634(OMOBJ *obj);
void fn_1_3698(OMOBJ *obj);
void fn_1_3B28(OMOBJ *obj);
void fn_1_3BA8(OMOBJ *obj);
void fn_1_3EC4(OMOBJ *obj);
void fn_1_3F38(OMOBJ *obj);
M645_PANEL *fn_1_401C(s16 side, s16 no);
void fn_1_405C(OMOBJ *obj);
void fn_1_40F4(OMOBJ *obj);
void fn_1_41F8(OMOBJ *obj);
void fn_1_420C(M645_TEAM *team, HuVecF *pos);
void fn_1_42C8(M645_TEAM *team, s32 no);
void fn_1_43C0(OMOBJ *obj);
void fn_1_49CC(OMOBJ *obj);
void fn_1_4A28(OMOBJ *obj);
void fn_1_4A3C(M645_PANEL *panel);
void fn_1_4A50(M645_PANEL *panel);
void fn_1_4A64(OMOBJ *obj);
void fn_1_4C80(OMOBJ *obj);
void fn_1_4D10(OMOBJ *obj);
void fn_1_4D90(OMOBJ *obj);
void fn_1_4E48(OMOBJ *obj);
void fn_1_5074(OMOBJ *obj);
void fn_1_5088(float radius);
void fn_1_53B4(M645_WALLMAN *work, float radius);
void fn_1_557C(OMOBJ *obj);
void fn_1_6284(OMOBJ *obj);
void fn_1_62F8(OMOBJ *obj);
void fn_1_630C(M645_MIRROR *work, s16 motNo, float shift, u32 attr);
void fn_1_649C(OMOBJ *obj);
void fn_1_65E8(OMOBJ *obj);
void fn_1_6884(OMOBJ *obj);
void fn_1_6B14(OMOBJ *obj);
void fn_1_6BA0(HU3D_MODEL *modelP, HU3D_PARTICLE *particleP, Mtx mtx);
void fn_1_6DC0(M645_PLAYER *player);
void fn_1_6F20(HU3D_MODEL *modelP, HU3D_PARTICLE *particleP, Mtx mtx);
s32 fn_1_7088(s32 no);
void fn_1_7160(M645_PLAYER *player, s16 motNo, float shift, u32 attr, s32 seF);
float fn_1_72FC(float from, float to, float div);
void fn_1_74C4(M645_PLAYER *player);
void fn_1_7694(M645_PLAYER *player);
void fn_1_780C(M645_PLAYER *player);
s32 fn_1_78F4(M645_PLAYER *player, HuVecF *stick, s32 panelF);
void fn_1_80CC(M645_PLAYER *player, HuVecF *stick);
void fn_1_8738(OMOBJ *obj);
void fn_1_8F98(OMOBJ *obj);
void fn_1_90B4(OMOBJ *obj);
void fn_1_A858(OMOBJ *obj);
void fn_1_AB2C(OMOBJ *obj);
void fn_1_AD20(OMOBJ *obj);
void fn_1_AF3C(OMOBJ *obj);
void fn_1_B090(OMOBJ *obj);
void fn_1_BAB0(OMOBJ *obj);
void fn_1_BD94(OMOBJ *obj);
void fn_1_BFCC(OMOBJ *obj);
void fn_1_C140(OMOBJ *obj);
void fn_1_C37C(OMOBJ *obj);
s32 fn_1_C594(M645_PLAYER *player, u32 state, M645_NODE *node, s32 depth, s32 *best, M645_NODE **next, M645_NODE **path);
M645_NODE *fn_1_C854(M645_PLAYER *player, u32 state, M645_NODE *node);
s32 fn_1_F1BC(M645_PLAYER *player);
s32 fn_1_FA1C(M645_PLAYER *player);
s32 fn_1_FAF8(M645_PLAYER *player);
s32 fn_1_FC04(M645_PLAYER *player);

extern OMOBJMAN *lbl_1_bss_0;

#endif
