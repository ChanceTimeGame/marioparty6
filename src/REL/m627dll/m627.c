/* @@HEAD@@ */
#define _MATH_H
#include "game/actman.h"
#include "game/audio.h"
#include "game/charman.h"
#include "game/data.h"
#include "game/flag.h"
#include "game/frand.h"
#include "game/gamemes.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/hsfex.h"
#include "game/memory.h"
#include "game/mgscore.h"
#include "game/object.h"
#include "game/process.h"
#include "game/seqman.h"
#include "game/wipe.h"
#include "game/pad.h"
#include "dolphin.h"
#include "string.h"

#include "datadir_enum.h"

#pragma auto_inline off

double sin(double x);
double cos(double x);
double atan2(double y, double x);

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

/* The camera object (fn_1_A64 and on), 0x6C bytes. */
typedef struct M627Camera_s {
    HuVecF pos[2]; /* 0x00 */
    HuVecF target[2]; /* 0x18 */
    u32 unk30; /* 0x30 */
    int timer; /* 0x34 */
    s16 histNo; /* 0x38 */
    float last[2]; /* 0x3C */
    float hist[2][5]; /* 0x44 */
} M627_CAMERA;

/* One floor tile (type 1) or block (type 2) of the grid, 0x18 bytes. */
typedef struct M627Tile_s {
    u16 camBit; /* 0x00 */
    s16 no; /* 0x02 */
    HuVecF pos; /* 0x04 */
    HU3D_MODELID mdlId; /* 0x10 */
    HU3D_MODELID colMdlId; /* 0x12 */
    HU3D_MODELID effMdlId[2]; /* 0x14 */
} M627_TILE;

/* One wall segment of the stage outline, 0x40 bytes. */
typedef struct M627Wall_s {
    int unk0; /* 0x00 */
    HuVecF start; /* 0x04 */
    HuVecF inner; /* 0x10 */
    HuVecF outer; /* 0x1C */
    HuVecF dir; /* 0x28 */
    HuVecF normal; /* 0x34 */
} M627_WALL;

/* The stage object (fn_1_2BF4), 0x24 bytes. */
typedef struct M627Stage_s {
    s16 tileNum; /* 0x00 */
    s16 blockNum; /* 0x02 */
    M627_TILE *tile; /* 0x04 */
    M627_TILE *block; /* 0x08 */
    HU3D_MODELID effMdlId; /* 0x0C */
    OMOBJ *obj; /* 0x10 */
    s16 timer; /* 0x14 */
    u8 unk16[6];
    s16 wallNum; /* 0x1C */
    M627_WALL *wall; /* 0x20 */
} M627_STAGE;

/* A player object (fn_1_39A8), 0x64 bytes. */
typedef struct M627Player_s {
    MGPLAYER *player; /* 0x00 */
    HuVecF pos; /* 0x04 */
    s16 winF; /* 0x10 */
    s16 playerNo; /* 0x12 */
    s16 posNo; /* 0x14 */
    s16 team; /* 0x16 */
    s16 charNo; /* 0x18 */
    int motNo; /* 0x1C */
    int seqTimer; /* 0x20 */
    s16 actState; /* 0x24 */
    s16 actTimer; /* 0x26 */
    HU3D_MODELID mdlId; /* 0x28 */
    float motSpeed; /* 0x2C */
    s16 comF; /* 0x30 */
    s16 comLevel; /* 0x32 */
    M627_TILE *target; /* 0x34 */
    HuVecF targetPos; /* 0x38 */
    s16 timer; /* 0x44 */
    s16 stuck; /* 0x46 */
    HuVecF lastPos; /* 0x48 */
    s16 wait; /* 0x54 */
    s16 unk56; /* 0x56 */
    s16 mode; /* 0x58 */
    M627_TILE *recent[2]; /* 0x5C */
} M627_PLAYER;

/* A ball object (fn_1_6CE0, part 2), 0x34 bytes. */
typedef struct M627Ball_s {
    MGACTOR *actor; /* 0x00 */
    s16 no; /* 0x04 */
    HU3D_MODELID mdlId; /* 0x06 */
    HU3D_MOTIONID motId; /* 0x08 */
    u32 unkC; /* 0x0C */
    HuVecF vel; /* 0x10 */
    HuVecF unk1C; /* 0x1C */
    s16 unk28; /* 0x28 */
    s16 seF; /* 0x2A */
    int seId; /* 0x2C */
    s16 unk30; /* 0x30 */
    s16 unk32; /* 0x32 */
} M627_BALL;

void *fn_1_A0(int prio, u32 size, OMOBJ_FUNC func);
void fn_1_140(OMOBJ *obj, OMOBJ_FUNC func);
void ObjectSetup(void);
void fn_1_2CC(void);
void fn_1_2F0(s16 mode, s16 frameNo);
void fn_1_368(s16 mode, s16 frameNo);
void fn_1_36C(s16 mode, s16 frameNo);
void fn_1_3C8(s16 mode, s16 frameNo);
void fn_1_3CC(s16 mode, s16 frameNo);
void fn_1_420(s16 mode, s16 frameNo);
void fn_1_424(s16 mode, s16 frameNo);
void fn_1_428(s16 mode, s16 frameNo);
void fn_1_42C(s16 mode, s16 frameNo);
int fn_1_430(s16 camBit, HuVecF *pos, s16 seNo);
void fn_1_5B8(s16 camBit, HuVecF *pos, int seNo);
void fn_1_73C(int seNo);
int fn_1_764(s16 pan, s16 seNo);
void fn_1_798(OMOBJ *obj);
void fn_1_8DC(OMOBJ *obj);
void fn_1_92C(OMOBJ *obj);
void fn_1_A64(OMOBJ *obj);
void fn_1_BE8(OMOBJ *obj);
void fn_1_C50(OMOBJ *obj);
void fn_1_DD8(OMOBJ *obj);
void fn_1_11F8(OMOBJ *obj);
s16 fn_1_12CC(M627_CAMERA *work, s16 no, float *out);
void fn_1_1508(OMOBJ *obj);
void fn_1_1C70(OMOBJ *obj);
void fn_1_21B8(OMOBJ *obj);
s16 fn_1_23F8(u8 *data, s16 *tileNum, s16 *blockNum);
void fn_1_24F8(M627_WALL *wall, HuVecF *start, HuVecF *end, int unk0);
void fn_1_25E4(u8 *data, M627_STAGE *work);
void fn_1_2B58(M627_STAGE *work);
void fn_1_2BF4(OMOBJ *obj);
void fn_1_30B0(OMOBJ *obj);
void fn_1_3184(OMOBJ *obj);
void fn_1_32A4(s16 side, M627_TILE *tile);
void fn_1_3590(MGPLAYER *player);
void fn_1_37C8(MGPLAYER *player);
void fn_1_3924(M627_PLAYER *work, int motNo, float shift, u32 attr);
int fn_1_39A0(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b);
void fn_1_39A8(OMOBJ *obj);
void fn_1_3D6C(OMOBJ *obj);
void fn_1_3DC8(OMOBJ *obj);
void fn_1_4070(OMOBJ *obj);
M627_TILE *fn_1_40CC(M627_PLAYER *work);
void fn_1_42D4(OMOBJ *obj);
void fn_1_492C(OMOBJ *obj);
void fn_1_49B8(OMOBJ *obj);
void fn_1_4B04(OMOBJ *obj);
void fn_1_4C80(OMOBJ *obj);
void fn_1_4D54(M627_PLAYER *work, M627_TILE *tile);
s16 fn_1_4DB4(M627_PLAYER *work, M627_TILE *tile);
void fn_1_4DDC(M627_PLAYER *work);
M627_TILE *fn_1_4DEC(M627_PLAYER *work);
M627_TILE *fn_1_4F24(M627_PLAYER *work, s16 side, float z);
M627_TILE *fn_1_5090(M627_PLAYER *work);
M627_TILE *fn_1_5248(M627_PLAYER *work);
void fn_1_5E9C(OMOBJ *obj);
void fn_1_6CE0(OMOBJ *obj);

MGSEQ_PARAM lbl_1_data_0 = {
    300, MGSEQ_TIMER_TOP,
    fn_1_2F0, fn_1_368, fn_1_36C, fn_1_3C8, fn_1_3CC, fn_1_420, fn_1_424, fn_1_428, fn_1_42C
};
s32 lbl_1_data_28[2] = { -1, 0 };
unsigned int lbl_1_data_30[7] = {
    DATANUM(DATA_m627, 1), DATANUM(DATA_m627, 2), DATANUM(DATA_m627, 3), DATANUM(DATA_m627, 4),
    DATANUM(DATA_m627, 5), DATANUM(DATA_m627, 6), DATANUM(DATA_m627, 0)
};
/* First used by part 2 (fn_1_6CE0). */
unsigned int lbl_1_data_4C[2] = { DATANUM(DATA_m627, 7), DATANUM(DATA_m627, 8) };
unsigned int lbl_1_data_54[2] = { DATANUM(DATA_m627, 9), DATANUM(DATA_m627, 10) };
u8 lbl_1_data_5C[10][30][11] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 1, 0, 1, 0, 1, 0,
    1, 1, 0, 0, 0, 1, 1, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 1,
    1, 1, 0, 0, 1, 0, 0, 0, 0, 0, 1, 1, 1, 0, 0, 1, 0, 0, 1, 0, 0, 1, 1, 1, 0, 0, 0, 1, 1, 0,
    1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 1, 1, 0, 0, 1, 0, 0, 1, 0, 1, 1, 1, 1, 0, 0, 1, 2, 2, 1, 1,
    1, 0, 1, 0, 0, 0, 1, 2, 2, 1, 0, 0, 0, 0, 0, 1, 0, 1, 0, 0, 1, 0, 0, 0, 1, 0, 1, 0, 0, 0,
    0, 1, 0, 0, 1, 0, 0, 1, 0, 0, 1, 0, 1, 0, 1, 0, 1, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 1, 0, 1,
    1, 0, 1, 0, 0, 1, 0, 0, 1, 0, 0, 1, 0, 0, 1, 1, 0, 1, 0, 0, 0, 0, 0, 0, 1, 1, 0, 1, 1, 0,
    1, 0, 1, 2, 2, 0, 1, 1, 0, 0, 0, 0, 1, 0, 2, 2, 0, 1, 0, 1, 1, 1, 0, 0, 0, 0, 0, 0, 1, 1,
    0, 0, 0, 1, 0, 0, 1, 0, 1, 0, 0, 1, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 1, 0, 1, 0, 0, 0, 0,
    0, 1, 0, 0, 0, 0, 0, 0, 1, 1, 0, 1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 1, 1, 0, 1, 0,
    0, 1, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 1, 1, 1, 0, 0, 1, 0, 0, 1, 1, 1, 0,
    0, 1, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 1, 0, 2, 2, 0, 0, 1, 0, 0, 1, 1, 0,
    1, 2, 2, 0, 0, 0, 0, 1, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0, 1, 1, 0, 1, 0, 1, 1,
    0, 0, 1, 0, 1, 0, 0, 1, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 1, 0, 0, 1, 1, 1, 0, 2, 2,
    0, 0, 1, 0, 1, 0, 1, 1, 0, 2, 2, 0, 0, 0, 1, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 1, 1,
    1, 0, 1, 1, 0, 1, 0, 0, 0, 1, 1, 0, 0, 1, 0, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0,
    1, 0, 1, 0, 0, 2, 2, 0, 0, 0, 0, 0, 1, 1, 0, 0, 2, 2, 1, 0, 0, 1, 0, 0, 1, 1, 0, 0, 0, 1,
    0, 0, 0, 0, 1, 1, 0, 0, 1, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 1, 0, 1, 0, 1, 0, 1, 1, 1, 1, 0,
    1, 0, 0, 0, 0, 0, 0, 1, 1, 1, 0, 1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 1, 0, 1, 0, 1, 0,
    1, 1, 0, 0, 0, 1, 0, 0, 1, 0, 1, 0, 1, 0, 0, 0, 0, 0, 0, 1, 1, 0, 1, 0, 0, 0, 1, 1, 0, 0,
    1, 0, 1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 1, 0, 0, 1, 0, 0, 2, 2, 0, 0, 1, 0, 1, 1, 0,
    1, 0, 2, 2, 0, 0, 0, 1, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 1, 1, 1, 1,
    1, 0, 1, 0, 1, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 1, 0, 1, 1, 0, 1, 0, 0, 0, 1, 0, 1, 0, 0, 1,
    0, 1, 0, 0, 1, 0, 1, 1, 0, 0, 1, 0, 1, 0, 1, 0, 1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 0, 1,
    0, 0, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 1, 0, 1, 0, 1, 0, 0, 1, 0, 1, 0, 0, 1, 1, 0,
    1, 0, 1, 0, 0, 1, 0, 1, 0, 0, 0, 1, 0, 1, 0, 0, 1, 0, 0, 1, 1, 1, 0, 0, 0, 2, 2, 1, 0, 1,
    0, 0, 0, 1, 0, 0, 2, 2, 1, 0, 0, 1, 0, 1, 0, 0, 0, 0, 0, 1, 0, 1, 0, 1, 0, 1, 0, 0, 0, 0,
    0, 1, 0, 0, 0, 0, 0, 1, 1, 1, 0, 1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 1, 0, 1, 0, 1, 0,
    1, 1, 0, 0, 0, 1, 1, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0, 1, 0,
    1, 1, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 1, 0, 0, 0, 0, 2, 2, 1, 0, 1, 1, 0,
    1, 0, 1, 0, 2, 2, 0, 1, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 1, 1, 1, 1,
    1, 0, 1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 1, 0, 1, 0, 2, 2,
    0, 1, 0, 0, 1, 0, 0, 1, 0, 2, 2, 0, 1, 0, 1, 0, 1, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 1, 0, 1,
    1, 0, 1, 0, 0, 1, 0, 0, 1, 0, 0, 0, 0, 1, 0, 1, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 1, 1, 0,
    1, 0, 1, 0, 0, 1, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 1, 1, 1, 0, 0, 2, 2, 1, 1, 0, 1,
    0, 0, 0, 1, 0, 2, 2, 0, 1, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 1, 0, 1, 0, 1, 0, 0,
    0, 1, 0, 0, 0, 0, 0, 1, 1, 1, 0, 1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 1, 0, 0, 1, 1, 0,
    1, 1, 0, 0, 0, 1, 1, 0, 0, 1, 1, 1, 0, 0, 0, 0, 0, 1, 0, 0, 1, 0, 0, 0, 0, 0, 1, 1, 0, 0,
    0, 0, 0, 0, 1, 0, 0, 0, 1, 0, 1, 0, 1, 0, 0, 1, 0, 0, 1, 1, 0, 0, 0, 1, 0, 0, 0, 1, 1, 0,
    1, 0, 0, 1, 1, 0, 0, 0, 0, 0, 1, 1, 0, 0, 1, 0, 0, 1, 0, 1, 1, 1, 1, 0, 0, 0, 2, 2, 1, 1,
    1, 0, 1, 0, 1, 0, 1, 2, 2, 1, 0, 0, 0, 0, 1, 0, 0, 1, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 1, 0,
    0, 1, 0, 0, 1, 0, 0, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 1, 0, 1,
    0, 0, 1, 0, 0, 1, 0, 0, 1, 0, 0, 1, 0, 0, 1, 0, 0, 1, 0, 1, 0, 0, 0, 0, 1, 1, 0, 1, 1, 0,
    1, 0, 0, 2, 2, 0, 1, 0, 0, 0, 0, 0, 1, 0, 2, 2, 0, 1, 0, 1, 1, 1, 0, 0, 0, 0, 0, 0, 1, 0,
    0, 0, 0, 1, 0, 0, 1, 0, 1, 0, 0, 1, 0, 0, 1, 0, 0, 0, 1, 0, 0, 1, 0, 1, 0, 1, 0, 1, 0, 0,
    0, 1, 0, 0, 0, 0, 0, 1, 1, 0, 0, 1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 0, 1, 1, 0, 1, 0, 1, 0,
    1, 0, 1, 0, 0, 1, 1, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 1,
    1, 1, 0, 0, 1, 0, 0, 1, 0, 0, 1, 1, 1, 0, 0, 0, 0, 1, 0, 0, 0, 1, 1, 1, 0, 0, 1, 0, 0, 1,
    0, 0, 0, 0, 0, 0, 1, 0, 1, 1, 0, 1, 0, 0, 1, 0, 0, 1, 1, 0, 1, 1, 1, 2, 2, 1, 0, 0, 1, 1,
    1, 0, 0, 1, 2, 2, 1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 1, 0, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0,
    1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 0, 1, 0, 0, 1, 0, 1, 0, 0, 0, 0, 1, 0, 0, 1, 0, 0, 1, 0, 0,
    1, 0, 1, 1, 0, 1, 0, 1, 0, 1, 1, 0, 0, 1, 0, 0, 1, 0, 1, 1, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0,
    0, 1, 1, 0, 2, 2, 1, 0, 1, 0, 1, 1, 0, 1, 0, 2, 2, 0, 1, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0,
    0, 1, 0, 1, 0, 0, 1, 0, 1, 0, 0, 1, 0, 1, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0,
    0, 0, 0, 1, 0, 0, 0, 1, 0, 1, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 1, 0, 1, 1,
    0, 0, 1, 0, 1, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 1, 0, 0, 1, 1, 1, 0, 0, 0, 0, 0, 1, 0, 0, 1,
    0, 0, 1, 1, 1, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 1, 0, 0, 2, 2, 0, 1, 0, 0, 1,
    0, 0, 0, 0, 2, 2, 1, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 1, 1, 0, 1, 0, 1, 1, 0, 1,
    0, 0, 1, 0, 0, 1, 0, 0, 1, 0, 1, 0, 0, 1, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 2, 2, 0,
    1, 1, 1, 0, 1, 0, 0, 0, 2, 2, 0, 1, 1, 0, 1, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 1, 0, 1,
    1, 0, 1, 1, 1, 0, 0, 0, 0, 1, 0, 1, 0, 0, 1, 1, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0,
    0, 0, 2, 2, 0, 0, 1, 0, 1, 0, 0, 0, 1, 2, 2, 0, 0, 1, 1, 0, 0, 0, 0, 1, 0, 0, 0, 1, 1, 0,
    0, 1, 0, 0, 1, 0, 1, 0, 0, 1, 1, 0, 0, 1, 0, 1, 0, 1, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0,
    1, 1, 1, 1, 0, 0, 0, 1, 0, 1, 0, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 0, 1, 1, 0, 1, 0, 1, 0,
    1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 0, 1, 0, 0, 0, 0, 1, 0, 1, 1, 0, 0, 0, 0, 0, 0, 1, 0, 1, 0,
    1, 0, 0, 1, 1, 0, 0, 1, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 1, 0, 0, 2, 2, 0, 0, 1, 0, 0, 1,
    0, 0, 0, 2, 2, 0, 1, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 1, 1, 1, 1, 1, 0, 0, 1, 1, 1,
    1, 0, 0, 0, 0, 1, 0, 0, 1, 0, 1, 0, 0, 0, 1, 0, 1, 1, 0, 1, 0, 0, 0, 0, 0, 1, 0, 1, 0, 0,
    1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 0, 1, 1, 0, 1, 0, 1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 0, 0,
    1, 0, 0, 1, 0, 0, 0, 1, 0, 1, 0, 1, 0, 0, 0, 0, 1, 0, 1, 1, 0, 0, 1, 0, 1, 0, 0, 1, 0, 0,
    0, 1, 0, 1, 0, 0, 1, 0, 1, 0, 1, 1, 0, 0, 1, 0, 0, 1, 0, 1, 0, 0, 0, 1, 0, 1, 2, 2, 0, 0,
    0, 1, 0, 1, 0, 0, 1, 2, 2, 0, 0, 1, 0, 1, 0, 1, 0, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0,
    0, 0, 0, 1, 0, 0, 0, 1, 0, 1, 0, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 0, 1, 1, 0, 1, 0, 1, 0,
    1, 0, 1, 0, 0, 0, 1, 1, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 1,
    1, 0, 1, 0, 1, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 1, 2, 2, 0, 0, 0, 0, 1, 0, 0, 1,
    0, 2, 2, 0, 1, 0, 1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 1, 1, 1, 1, 1, 0, 0, 1, 1, 1,
    1, 0, 0, 0, 0, 0, 0, 0, 1, 0, 1, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0, 2, 2, 0,
    1, 0, 1, 0, 1, 0, 1, 0, 2, 2, 0, 1, 0, 0, 1, 0, 1, 0, 0, 0, 0, 1, 0, 0, 1, 0, 0, 1, 0, 0,
    1, 0, 1, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 0, 0, 0, 1, 0, 1, 1, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0,
    0, 1, 0, 1, 0, 0, 1, 0, 1, 0, 1, 1, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 1, 1, 2, 2, 0,
    0, 1, 0, 1, 0, 0, 1, 0, 2, 2, 0, 1, 0, 1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0,
    0, 1, 0, 1, 0, 0, 0, 1, 0, 1, 0, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 0, 1, 1, 0, 1, 1, 0, 0,
    1, 0, 1, 0, 0, 1, 1, 1, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0,
    0, 0, 0, 1, 1, 0, 0, 1, 0, 0, 1, 0, 1, 0, 1, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 1, 1, 0, 0, 0,
    0, 0, 1, 1, 0, 0, 1, 0, 1, 1, 0, 1, 0, 0, 1, 0, 0, 1, 1, 0, 1, 1, 1, 2, 2, 0, 0, 0, 1, 1,
    1, 0, 0, 1, 2, 2, 1, 0, 1, 0, 1, 0, 0, 0, 1, 0, 0, 1, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 1, 0,
    0, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 0, 0, 1, 0, 1, 0, 0, 0, 0, 1, 0, 0, 1, 0, 0, 1, 0, 0,
    1, 0, 0, 1, 0, 1, 0, 1, 0, 0, 1, 0, 0, 1, 0, 0, 1, 0, 1, 1, 0, 1, 1, 0, 0, 0, 0, 1, 0, 0,
    0, 0, 1, 0, 2, 2, 0, 0, 1, 0, 1, 1, 0, 1, 0, 2, 2, 0, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0,
    0, 1, 0, 1, 0, 0, 1, 0, 1, 0, 0, 1, 0, 1, 0, 1, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0,
    0, 1, 0, 1, 0, 0, 0, 1, 0, 1, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};
s16 lbl_1_data_D40 = 10;
HuVecF lbl_1_data_D44[10] = {
    { -550.0f, 0.0f, -60.0f },
    { 550.0f, 0.0f, -60.0f },
    { 550.0f, 0.0f, 2842.9f },
    { 250.0f, 0.0f, 3131.57f },
    { 250.0f, 0.0f, 3416.47f },
    { 200.2f, 0.0f, 3600.0f },
    { -200.2f, 0.0f, 3600.0f },
    { -250.0f, 0.0f, 3416.47f },
    { -250.0f, 0.0f, 3131.57f },
    { -550.0f, 0.0f, 2842.9f },
};
s16 lbl_1_data_DBC[18] = { 9, 8, 8, 7, 7, 6, 5, 4, 4, 3, 3, 2, 2, 1, 1, 0, 0, 9 };
/* First used by part 2 (fn_1_7B98). */
float lbl_1_data_DE0[9] = { 0.0f, -1942.1f, 3292.98f, 0.0f, -2181.4f, 3292.98f, 300.0f, 200.0f, 22.6793f };
HuVecF lbl_1_data_E04 = { 0.0f, 2598.0762f, 1500.0f };
HuVecF lbl_1_data_E10 = { 0.0f, 1.0f, 0.0f };
HuVecF lbl_1_data_E1C = { 0.0f, 0.0f, 3000.0f };
HuVecF lbl_1_data_E28 = { 0.0f, 0.0f, 0.0f };
HuVecF lbl_1_data_E34 = { 0.0f, 0.0f, 3300.0f };
HuVecF lbl_1_data_E40 = { 0.0f, 0.0f, 1420.0f };
HuVecF lbl_1_data_E4C = { 0.0f, 766.044f, 642.7876f };
HuVecF lbl_1_data_E58[4] = {
    { -300.0f, 1.0f, 0.0f },
    { -450.0f, 1.0f, 0.0f },
    { -300.0f, 1.0f, 0.0f },
    { 450.0f, 1.0f, 0.0f },
};
HuVecF lbl_1_data_E88[4] = {
    { 0.0f, 1.0f, 1420.0f },
    { 0.0f, 1.0f, 1310.0f },
    { -135.0f, 1.0f, 1470.0f },
    { 135.0f, 1.0f, 1470.0f },
};
unsigned int lbl_1_data_EB8[7] = {
    DATANUM(DATA_mario, 0x5A), DATANUM(DATA_mario, 0x5B), DATANUM(DATA_mario, 0xA0),
    DATANUM(DATA_mariomot, 0x00), DATANUM(DATA_mariomot, 0x06), DATANUM(DATA_mariomot, 0x28), 0
};
MGPLAYER_MODE_FUNC lbl_1_data_ED4[MGPLAYER_MODE_MAX] = {
    fn_1_3590, NULL, NULL, fn_1_37C8
};
/* First used by part 2 (fn_1_6CE0). */
HuVecF lbl_1_data_F1C[2] = { { 0.0f, 0.0f, 200.0f }, { 0.0f, 0.0f, 200.0f } };
char *lbl_1_data_F68[4] = { "stnull-grid1", "stnull-grid4", "stnull-grid2", "stnull-grid3" };
/* First used by part 2 (fn_1_7020). */
char lbl_1_data_F78[] = "ball200cm";
char lbl_1_data_F82[] = "ball350cm";

OMOBJMAN *lbl_1_bss_0;
s32 lbl_1_bss_4;
M627_BALL *lbl_1_bss_8[2];
s16 lbl_1_bss_10;
s32 lbl_1_bss_14;
M627_PLAYER *lbl_1_bss_18[4];
s16 lbl_1_bss_28;
M627_STAGE *lbl_1_bss_2C;
s16 lbl_1_bss_30;

/* @@PART1@@ */
int _prolog(void)
{
    const VoidFunc *ctors = _ctors;
    while (*ctors != 0) {
        (**ctors)();
        ctors++;
    }
    ObjectSetup();
    return 0;
}

void _epilog(void)
{
    const VoidFunc *dtors = _dtors;
    while (*dtors != 0) {
        (**dtors)();
        dtors++;
    }
}

void *fn_1_A0(int prio, u32 size, OMOBJ_FUNC func)
{
    OMOBJ *obj = omAddObjEx(lbl_1_bss_0, prio, 0, 0, 0, func);
    if (size != 0) {
        obj->data = HuMemDirectMallocNum(HEAP_HEAP, size, HU_MEMNUM_OVL);
        memset(obj->data, 0, size);
    } else {
        obj->data = NULL;
    }
    return obj->data;
}

void fn_1_140(OMOBJ *obj, OMOBJ_FUNC func)
{
    obj->objFunc = func;
}

void ObjectSetup(void)
{
    HU3D_LIGHTID lightId;
    lbl_1_bss_0 = MgActorObjectSetup();
    lightId = Hu3DGLightCreate(0, 1000, 1000, -1, -1, -1, 255, 255, 255);
    Hu3DGLightInfinitytSet(lightId);
    {
        HuVecF pos = { -100.0f, 8000.0f, 0.0f };
        HuVecF up = { 0.0f, 1.0f, 0.0f };
        HuVecF target = { 0.0f, 0.0f, 0.0f };
        Hu3DShadowMultiCreate(24, 10, 10000, 3);
        Hu3DShadowMultiColSet(16, 16, 16, 3);
        Hu3DShadowMultiPosSet(&pos, &up, &target, 3);
        Hu3DShadowMultiTPLvlSet(0.3f, 3);
    }
    HuPrcChildCreate(fn_1_2CC, 100, 0x3000, 0, lbl_1_bss_0);
}

void fn_1_2CC(void)
{
    MgSeqCreate(&lbl_1_data_0);
    while (TRUE) {
        MgActorExec();
        HuPrcVSleep();
    }
}

void fn_1_2F0(s16 mode, s16 frameNo)
{
    OMOBJ *obj = omAddObjEx(lbl_1_bss_0, 100, 0, 0, 0, fn_1_798);
    obj->data = HuMemDirectMallocNum(HEAP_HEAP, 8, HU_MEMNUM_OVL);
    memset(obj->data, 0, 8);
    MgSeqModeNext();
}

void fn_1_368(s16 mode, s16 frameNo)
{
}

void fn_1_36C(s16 mode, s16 frameNo)
{
    if (lbl_1_data_28[0] == -1 && GameMesFXPlayCheck(MgSeqGameMesIdGet())) {
        lbl_1_data_28[0] = HuAudSStreamPlay(0x4E);
    }
}

void fn_1_3C8(s16 mode, s16 frameNo)
{
}

void fn_1_3CC(s16 mode, s16 frameNo)
{
    if (lbl_1_data_28[0] != -1) {
        HuAudSStreamFadeOut(lbl_1_data_28[0], 100);
        lbl_1_data_28[0] = -1;
    }
}

void fn_1_420(s16 mode, s16 frameNo)
{
}

void fn_1_424(s16 mode, s16 frameNo)
{
}

void fn_1_428(s16 mode, s16 frameNo)
{
}

void fn_1_42C(s16 mode, s16 frameNo)
{
}

#pragma auto_inline on
int fn_1_430(s16 camBit, HuVecF *pos, s16 seNo)
{
    HuVecF pos2D;
    s16 pan;
    Hu3D3Dto2D(pos, camBit, &pos2D);
    if (camBit == 1) {
        if (pos2D.x > 316.0f) {
            pan = 64;
        } else if (pos2D.x < 16.0f) {
            pan = 32;
        } else {
            pan = 32.0f + (32.0f * (pos2D.x - 16.0f)) / 300.0f;
        }
    } else {
        if (pos2D.x > 624.0f) {
            pan = 96;
        } else if (pos2D.x < 324.0f) {
            pan = 64;
        } else {
            pan = 64.0f + (32.0f * (pos2D.x - 324.0f)) / 300.0f;
        }
    }
    return HuAudFXPlayVolPan(seNo, 127, pan);
}

void fn_1_5B8(s16 camBit, HuVecF *pos, int seNo)
{
    HuVecF pos2D;
    s16 pan;
    Hu3D3Dto2D(pos, camBit, &pos2D);
    if (camBit == 1) {
        if (pos2D.x > 316.0f) {
            pan = 64;
        } else if (pos2D.x < 16.0f) {
            pan = 32;
        } else {
            pan = 32.0f + (32.0f * (pos2D.x - 16.0f)) / 300.0f;
        }
    } else {
        if (pos2D.x > 624.0f) {
            pan = 96;
        } else if (pos2D.x < 324.0f) {
            pan = 64;
        } else {
            pan = 64.0f + (32.0f * (pos2D.x - 324.0f)) / 300.0f;
        }
    }
    HuAudFXPanning(seNo, pan);
}

void fn_1_73C(int seNo)
{
    HuAudFXStop(seNo);
}

int fn_1_764(s16 pan, s16 seNo)
{
    return HuAudFXPlayVolPan(seNo, 127, pan);
}

#pragma auto_inline off

void fn_1_798(OMOBJ *obj)
{
    int i;
    fn_1_A0(10, sizeof(M627_CAMERA), fn_1_A64);
    lbl_1_bss_2C = fn_1_A0(10, 0x24, fn_1_2BF4);
    lbl_1_bss_14 = 1;
    for (i = 0; i < 4; i++) {
        lbl_1_bss_18[i] = fn_1_A0(20, 0x64, fn_1_39A8);
        lbl_1_bss_18[i]->playerNo = i;
    }
    for (i = 0; i < 2; i++) {
        lbl_1_bss_8[i] = fn_1_A0(20, 0x34, fn_1_6CE0);
        lbl_1_bss_8[i]->no = i;
    }
    Hu3DReflectNoSet(1);
    lbl_1_bss_10 = -1;
    fn_1_140(obj, fn_1_8DC);
}

void fn_1_8DC(OMOBJ *obj)
{
    void *work = obj->data;
    if (MgSeqModeGet() == MGSEQ_MODE_FADEIN) {
        fn_1_140(obj, fn_1_92C);
        return;
    }
}

void fn_1_92C(OMOBJ *obj)
{
    void *work = obj->data;
    int num;
    int i;
    if (MgSeqModeGet() == MGSEQ_MODE_FINISH) {
        int winner[4] = { -1, -1, -1, -1 };
        num = 0;
        for (i = 0; i < 4; i++) {
            if (lbl_1_bss_18[i]->winF == 1) {
                winner[num] = lbl_1_bss_18[i]->player->charNo;
                num++;
                if (!_CheckFlag(FLAG_MG_PRACTICE)) {
                    GwPlayer[i].mgCoinBonus = 10;
                }
            }
        }
        MgSeqWinnerSet(winner[0], winner[1], winner[2], winner[3]);
        fn_1_140(obj, NULL);
        return;
    }
}

void fn_1_A64(OMOBJ *obj)
{
    M627_CAMERA *work = obj->data;
    Hu3DCameraCreate(3);
    Hu3DCameraPerspectiveSet(3, 45.0f, 20.0f, 15000.0f, 1.2f);
    Hu3DCameraViewportSet(3, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    work->target[0].x = lbl_1_data_E1C.x;
    work->target[0].y = 0.0f;
    work->target[0].z = lbl_1_data_E1C.z;
    work->pos[0].x = work->target[0].x + lbl_1_data_E04.x;
    work->pos[0].y = work->target[0].y + lbl_1_data_E04.y;
    work->pos[0].z = work->target[0].z + lbl_1_data_E04.z;
    Hu3DCameraPosSetV(1, &work->pos[0], &lbl_1_data_E10, &work->target[0]);
    Hu3DCameraScissorSet(2, 0, 0, 0, 0);
    work->timer = 0;
    fn_1_140(obj, fn_1_BE8);
}

void fn_1_BE8(OMOBJ *obj)
{
    M627_CAMERA *work = obj->data;
    work->timer++;
    if (work->timer > 30) {
        work->timer = 0;
        fn_1_140(obj, fn_1_C50);
        return;
    }
}

void fn_1_C50(OMOBJ *obj)
{
    M627_CAMERA *work = obj->data;
    float t = work->timer / 90.0f;
    work->target[0].x = lbl_1_data_E1C.x + t * (lbl_1_data_E28.x - lbl_1_data_E1C.x);
    work->target[0].y = 0.0f;
    work->target[0].z = lbl_1_data_E1C.z + t * (lbl_1_data_E28.z - lbl_1_data_E1C.z);
    work->pos[0].x = work->target[0].x + lbl_1_data_E04.x;
    work->pos[0].y = work->target[0].y + lbl_1_data_E04.y;
    work->pos[0].z = work->target[0].z + lbl_1_data_E04.z;
    Hu3DCameraPosSetV(1, &work->pos[0], &lbl_1_data_E10, &work->target[0]);
    work->timer++;
    if (work->timer > 90) {
        work->timer = 0;
        fn_1_140(obj, fn_1_DD8);
        return;
    }
}

void fn_1_DD8(OMOBJ *obj)
{
    M627_CAMERA *work = obj->data;
    float t = work->timer / 60.0f;
    float scissorX = 640.0f + (-320.0f * t);
    float width = 640.0f * t;
    float vpX = (640.0f + (-304.0f * t)) / 2.0f - 320.0f;
    float vpX2 = 640.0f - 3.0f * width / 4.0f - 8.0f * t;
    if (work->timer == 0) {
        work->target[0].x = lbl_1_data_E28.x;
        work->target[0].y = 0.0f;
        work->target[0].z = lbl_1_data_E28.z;
        work->pos[0].x = work->target[0].x + lbl_1_data_E04.x;
        work->pos[0].y = work->target[0].y + lbl_1_data_E04.y;
        work->pos[0].z = work->target[0].z + lbl_1_data_E04.z;
        Hu3DCameraPosSetV(1, &work->pos[0], &lbl_1_data_E10, &work->target[0]);
        work->target[1].x = lbl_1_data_E28.x;
        work->target[1].y = 0.0f;
        work->target[1].z = lbl_1_data_E28.z;
        work->pos[1].x = work->target[1].x + lbl_1_data_E04.x;
        work->pos[1].y = work->target[1].y + lbl_1_data_E04.y;
        work->pos[1].z = work->target[1].z + lbl_1_data_E04.z;
        Hu3DCameraPosSetV(2, &work->pos[1], &lbl_1_data_E10, &work->target[1]);
    }
    Hu3DCameraViewportSet(1, vpX, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    if (scissorX > 2.0f) {
        Hu3DCameraScissorSet(1, 0, 0, (unsigned int)scissorX - 2, 480);
    } else {
        Hu3DCameraScissorSet(1, 0, 0, 0, 480);
    }
    if (work->timer >= 1) {
        Hu3DCameraViewportSet(2, vpX2, 0.0f, width, 480.0f, 0.0f, 1.0f);
        if (scissorX > 2.0f) {
            Hu3DCameraScissorSet(2, (unsigned int)scissorX + 2, 0, 638 - (unsigned int)scissorX, 480);
        } else {
            Hu3DCameraScissorSet(2, 0, 0, 0, 480);
        }
    }
    work->timer++;
    if (work->timer > 60) {
        work->timer = 0;
        fn_1_140(obj, fn_1_11F8);
        return;
    }
}

void fn_1_11F8(OMOBJ *obj)
{
    M627_CAMERA *work;
    int i;
    int j;
    if (MgSeqModeGet() == MGSEQ_MODE_MAIN) {
        work = obj->data;
        work->timer = 0;
        for (i = 0; i < 2; i++) {
            for (j = 0; j < 5; j++) {
                work->hist[i][j] = 0.0f;
            }
            work->last[i] = 0.0f;
            work->histNo = 0;
        }
        fn_1_140(obj, fn_1_1508);
        return;
    }
}

s16 fn_1_12CC(M627_CAMERA *work, s16 no, float *out)
{
    s16 dir = 0;
    float val = 0.0f;
    s16 i;
    s16 histNo;
    for (i = 0; i < 5; i++) {
        histNo = work->histNo - i;
        if (histNo < 0) {
            histNo += 5;
        }
        if (dir == 0) {
            if (work->hist[no][histNo] < 0.0f) {
                dir = -1;
                val = work->hist[no][histNo];
            } else if (work->hist[no][histNo] > 0.0f) {
                dir = 1;
                val = work->hist[no][histNo];
            }
        } else if (dir < 0) {
            if (work->hist[no][histNo] > 0.0f) {
                return 0;
            }
            if (work->hist[no][histNo] < val) {
                val = work->hist[no][histNo];
            }
        } else if (dir > 0) {
            if (work->hist[no][histNo] < 0.0f) {
                return 0;
            }
            if (work->hist[no][histNo] > val) {
                val = work->hist[no][histNo];
            }
        }
    }
    *out = val;
    return 1;
}

void fn_1_1508(OMOBJ *obj)
{
    M627_CAMERA *work = obj->data;
    int i;
    s16 j;
    float delta;
    HuVecF shadowPos;
    HuVecF up;
    HuVecF target;
    HuVecF target2Old;
    HuVecF pos2Old;
    HuVecF pos;
    HuVecF pos2D;
    float min;
    float max;
    float mid;

    if (MgSeqModeGet() == MGSEQ_MODE_FINISH) {
        if (lbl_1_bss_10 == -1) {
            fn_1_140(obj, NULL);
            return;
        }
        if (lbl_1_bss_10 == 0) {
            lbl_1_bss_28 = 1;
        } else {
            lbl_1_bss_28 = 2;
        }
        work->timer = 0;
        fn_1_140(obj, fn_1_1C70);
        return;
    }
    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_18[i]->team == 0) {
            work->hist[0][work->histNo] = lbl_1_bss_18[i]->player->actor->pos.z - work->last[0];
            work->last[0] = lbl_1_bss_18[i]->player->actor->pos.z;
            if (fn_1_12CC(work, 0, &delta)) {
                if (delta > 2.0f) {
                    work->target[0].z += (delta > 10.0f) ? 10.0f : delta;
                } else if (delta < -2.0f) {
                    work->target[0].z += (delta < -10.0f) ? -10.0f : delta;
                }
                work->pos[0].y = lbl_1_data_E04.y;
                work->pos[0].z = work->target[0].z + lbl_1_data_E04.z;
                Hu3DCameraPosSetV(1, &work->pos[0], &lbl_1_data_E10, &work->target[0]);
            }
            break;
        }
    }
    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    target = work->target[0];
    shadowPos.x = target.x - 100.0f;
    shadowPos.y = 8000.0f + target.y;
    shadowPos.z = target.z;
    Hu3DShadowMultiPosSet(&shadowPos, &up, &target, 1);
    target2Old = work->target[1];
    pos2Old = work->pos[1];
    min = 1e39f;
    max = -1e39f;
    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_18[i]->team != 0) {
            if (min > lbl_1_bss_18[i]->player->actor->pos.z) {
                min = lbl_1_bss_18[i]->player->actor->pos.z;
            }
            if (max < lbl_1_bss_18[i]->player->actor->pos.z) {
                max = lbl_1_bss_18[i]->player->actor->pos.z;
            }
        }
    }
    work->target[1].y = 0.0f;
    mid = (min + max) / 2.0f;
    work->hist[1][work->histNo] = mid - work->last[1];
    work->last[1] = mid;
    if (fn_1_12CC(work, 1, &delta)) {
        if (delta > 2.0f) {
            work->target[1].z += (delta > 10.0f) ? 10.0f : delta;
        } else if (delta < -2.0f) {
            work->target[1].z += (delta < -10.0f) ? -10.0f : delta;
        }
        work->pos[1].y = lbl_1_data_E04.y;
        work->pos[1].z = work->target[1].z + lbl_1_data_E04.z;
        Hu3DCameraPosSetV(2, &work->pos[1], &lbl_1_data_E10, &work->target[1]);
        for (j = 0; j < 4; j++) {
            if (lbl_1_bss_18[j]->team != 0) {
                MgActorPosGet(lbl_1_bss_18[j]->player->actor, &pos);
                Hu3D3Dto2D(&pos, 2, &pos2D);
                if ((delta < 0.0f && pos2D.y > 420.0f) || (delta > 0.0f && pos2D.y < 70.0f)) {
                    break;
                }
            }
        }
        if (j < 4) {
            work->target[1] = target2Old;
            work->pos[1] = pos2Old;
            Hu3DCameraPosSetV(2, &work->pos[1], &lbl_1_data_E10, &work->target[1]);
        }
    }
    work->histNo = (work->histNo + 1) % 5;
    target = work->target[1];
    shadowPos.x = target.x - 100.0f;
    shadowPos.y = 8000.0f + target.y;
    shadowPos.z = target.z;
    Hu3DShadowMultiPosSet(&shadowPos, &up, &target, 2);
}

void fn_1_1C70(OMOBJ *obj)
{
    M627_CAMERA *work = obj->data;
    float t = work->timer / 60.0f;
    float scissorX;
    float width1;
    float width2;
    float vpX1;
    float vpX2;
    HuVecF target;
    HuVecF pos;
    HuVecF dir;

    if (MgSeqModeGet() == MGSEQ_MODE_PREWIN) {
        work->timer = 0;
        fn_1_140(obj, fn_1_21B8);
        return;
    }
    if (t <= 1.0f) {
        if (lbl_1_bss_28 == 1) {
            t = 1.0f - t;
            scissorX = 640.0f + (-320.0f * t);
            width1 = 640.0f;
            width2 = 640.0f * t;
            vpX1 = (640.0f + (-304.0f * t)) / 2.0f - 320.0f;
            vpX2 = 640.0f * (1.0f - 3.0f * t / 4.0f) - 8.0f * t;
        } else {
            scissorX = 320.0f * (1.0f - t);
            width1 = 640.0f * (1.0f - t);
            width2 = 640.0f;
            vpX1 = -640.0f * ((1.0f - t) / 4.0f) + 8.0f * (1.0f - t);
            vpX2 = 640.0f * ((1.0f - t) / 4.0f) - 8.0f * (1.0f - t);
        }
        Hu3DCameraViewportSet(1, vpX1, 0.0f, width1, 480.0f, 0.0f, 1.0f);
        if (scissorX > 2.0f) {
            Hu3DCameraScissorSet(1, 0, 0, (unsigned int)scissorX - 2, 480);
        } else {
            Hu3DCameraScissorSet(1, 0, 0, 0, 0);
        }
        Hu3DCameraViewportSet(2, vpX2, 0.0f, width2, 480.0f, 0.0f, 1.0f);
        if (638 - (unsigned int)scissorX != 0) {
            Hu3DCameraScissorSet(2, (unsigned int)scissorX + 2, 0, 638 - (unsigned int)scissorX, 480);
        } else {
            Hu3DCameraScissorSet(2, 0, 0, 0, 0);
        }
    }
    work->timer++;
    if (work->target[lbl_1_bss_28 - 1].z < lbl_1_data_E34.z && work->timer <= 30) {
        PSVECSubtract(&lbl_1_data_E34, &work->target[lbl_1_bss_28 - 1], &dir);
        PSVECScale(&dir, &dir, work->timer / 30.0f);
        PSVECAdd(&work->target[lbl_1_bss_28 - 1], &dir, &target);
        PSVECAdd(&target, &lbl_1_data_E04, &pos);
        Hu3DCameraPosSetV(lbl_1_bss_28, &pos, &lbl_1_data_E10, &target);
    }
}

void fn_1_21B8(OMOBJ *obj)
{
    M627_CAMERA *work = obj->data;
    HuVecF target;
    HuVecF shadowPos;
    HuVecF up;

    work->timer++;
    if (work->timer == 30) {
        WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 30);
    } else if (work->timer == 140) {
        Hu3DCameraKill(2);
        Hu3DCameraViewportSet(1, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
        Hu3DCameraScissorSet(1, 0, 0, 640, 480);
        work->target[0].x = lbl_1_data_E40.x;
        work->target[0].y = lbl_1_data_E40.y;
        work->target[0].z = lbl_1_data_E40.z;
        work->pos[0].x = work->target[0].x + lbl_1_data_E4C.x;
        work->pos[0].y = work->target[0].y + lbl_1_data_E4C.y;
        work->pos[0].z = work->target[0].z + lbl_1_data_E4C.z;
        Hu3DCameraPosSetV(1, &work->pos[0], &lbl_1_data_E10, &work->target[0]);
        up.x = 0.0f;
        up.y = 1.0f;
        up.z = 0.0f;
        target = work->target[0];
        shadowPos.x = target.x - 100.0f;
        shadowPos.y = 8000.0f + target.y;
        shadowPos.z = target.z;
        Hu3DShadowMultiPosSet(&shadowPos, &up, &target, 1);
        Hu3DModelAttrSet(lbl_1_bss_8[0]->mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(lbl_1_bss_8[1]->mdlId, HU3D_ATTR_DISPOFF);
        WipeCreate(WIPE_MODE_IN, WIPE_TYPE_PREV, 30);
    }
}

#pragma auto_inline on
s16 fn_1_23F8(u8 *data, s16 *tileNum, s16 *blockNum)
{
    u8 (*grid)[11] = (u8 (*)[11])data;
    int tileCnt;
    int blockCnt;
    int i;
    int j;
    tileCnt = blockCnt = 0;
    for (i = 0; i < 30; i++) {
        for (j = 0; j < 11; j++) {
            switch (grid[i][j]) {
                case 1:
                    tileCnt++;
                    break;
                case 2:
                    if (i != 0 && grid[i - 1][j] == 2) {
                        break;
                    }
                    if (j != 0 && grid[i][j - 1] == 2) {
                        break;
                    }
                    blockCnt++;
                    break;
            }
        }
    }
    if (tileNum != NULL) {
        *tileNum = tileCnt;
    }
    if (blockNum != NULL) {
        *blockNum = blockCnt;
    }
    return tileCnt + blockCnt;
}

void fn_1_24F8(M627_WALL *wall, HuVecF *start, HuVecF *end, int unk0)
{
    HuVecF ofs;
    wall->unk0 = unk0;
    wall->start = *start;
    PSVECSubtract(end, start, &wall->dir);
    wall->normal.x = wall->dir.z;
    wall->normal.y = 0.0f;
    wall->normal.z = -wall->dir.x;
    PSVECNormalize(&wall->normal, &wall->normal);
    PSVECScale(&wall->normal, &ofs, 75.0f);
    PSVECAdd(&wall->start, &ofs, &wall->inner);
    PSVECScale(&wall->normal, &ofs, 175.0f);
    PSVECAdd(&wall->start, &ofs, &wall->outer);
}

#pragma auto_inline off

void fn_1_25E4(u8 *data, M627_STAGE *work)
{
    HU3D_MODELID mdl1;
    HU3D_MODELID mdl2;
    HU3D_MODELID colMdl1;
    HU3D_MODELID colMdl2;
    s16 total;
    s16 tileNum;
    s16 blockNum;
    u8 (*grid)[11] = (u8 (*)[11])data;
    M627_TILE *tile;
    M627_TILE *block;
    int tileNo;
    int blockNo;
    int i;
    int j;

    mdl1 = Hu3DModelCreateData(DATANUM(DATA_m627, 0x0D));
    mdl2 = Hu3DModelCreateData(DATANUM(DATA_m627, 0x0B));
    colMdl1 = Hu3DModelCreateData(DATANUM(DATA_m627, 0x0E));
    colMdl2 = Hu3DModelCreateData(DATANUM(DATA_m627, 0x0C));
    Hu3DModelAttrSet(mdl1, HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrSet(mdl1, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(mdl2, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(colMdl1, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(colMdl2, HU3D_ATTR_DISPOFF);
    total = fn_1_23F8((u8 *)grid, &tileNum, &blockNum);
    work->tileNum = tileNum;
    work->blockNum = blockNum;
    tile = work->tile = HuMemDirectMallocNum(HEAP_HEAP, tileNum * sizeof(M627_TILE), HU_MEMNUM_OVL);
    block = work->block = HuMemDirectMallocNum(HEAP_HEAP, blockNum * sizeof(M627_TILE), HU_MEMNUM_OVL);
    tileNo = blockNo = 0;
    for (i = 0; i < 30; i++) {
        for (j = 0; j < 11; j++) {
            switch (grid[i][j]) {
                case 1:
                    tile->camBit = 3;
                    tile->pos.x = 100.0f * (0.5f + j) - 550.0f;
                    tile->pos.y = 0.0f;
                    tile->pos.z = 129.8 + (300.0f + 100.0f * (0.5f + i));
                    tile->mdlId = Hu3DModelLink(mdl1);
                    tile->colMdlId = Hu3DModelLink(colMdl1);
                    tile->effMdlId[0] = tile->effMdlId[1] = 0;
                    Hu3DModelAttrSet(tile->mdlId, HU3D_MOTATTR_PAUSE);
                    Hu3DModelAttrReset(tile->mdlId, HU3D_ATTR_DISPOFF);
                    Hu3DModelPosSetV(tile->mdlId, &tile->pos);
                    Hu3DModelPosSetV(tile->colMdlId, &tile->pos);
                    Hu3DModelShadowMapSet(tile->mdlId);
                    tile->no = tileNo + 1;
                    work->obj->mdlId[tile->no + 6] = tile->colMdlId;
                    tileNo++;
                    tile++;
                    break;
                case 2:
                    if (i != 0 && grid[i - 1][j] == 2) {
                        break;
                    }
                    if (j != 0 && grid[i][j - 1] == 2) {
                        break;
                    }
                    block->camBit = 0;
                    block->pos.x = 100.0f * (1.0f + j) - 550.0f;
                    block->pos.y = 0.0f;
                    block->pos.z = 129.8 + (300.0f + 100.0f * (1.0f + i));
                    block->mdlId = Hu3DModelLink(mdl2);
                    block->colMdlId = Hu3DModelLink(colMdl2);
                    Hu3DModelAttrReset(block->mdlId, HU3D_ATTR_DISPOFF);
                    Hu3DModelPosSetV(block->mdlId, &block->pos);
                    Hu3DModelPosSetV(block->colMdlId, &block->pos);
                    Hu3DModelShadowMapSet(block->mdlId);
                    block->no = blockNo + (tileNum + 1);
                    work->obj->mdlId[block->no + 6] = block->colMdlId;
                    blockNo++;
                    block++;
                    break;
            }
        }
    }
}

#pragma auto_inline on
void fn_1_2B58(M627_STAGE *work)
{
    int i;
    MgActorColMapMaskSet(0, 3);
    for (i = 0; i < work->tileNum; i++) {
        MgActorColMapMaskSet(work->tile[i].no, 3);
    }
    for (i = 0; i < work->blockNum; i++) {
        MgActorColMapMaskSet(work->block[i].no, 3);
    }
}

#pragma auto_inline off

void fn_1_2BF4(OMOBJ *obj)
{
    M627_STAGE *work = obj->data;
    COL_ATTRPARAM param;
    s16 tileNum;
    s16 blockNum;
    s16 gridNo;
    s16 total;
    u8 (*grid)[11];
    OMOBJ *stageObj;
    int i;

    frandom(OSGetTick());
    gridNo = lbl_1_data_D40 * frandf();
    if (gridNo > lbl_1_data_D40 - 1) {
        gridNo = lbl_1_data_D40 - 1;
    }
    grid = lbl_1_data_5C[gridNo];
    total = fn_1_23F8((u8 *)grid, &tileNum, &blockNum);
    work->obj = omAddObjEx(lbl_1_bss_0, 0x7FDA, total + 7, 0, -1, NULL);
    work->effMdlId = Hu3DModelCreateData(DATANUM(DATA_m627, 0x0F));
    Hu3DModelAttrSet(work->effMdlId, HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrSet(work->effMdlId, HU3D_ATTR_DISPOFF);
    fn_1_25E4((u8 *)grid, work);
    for (i = 0; i < 7; i++) {
        work->obj->mdlId[i] = Hu3DModelCreateData(lbl_1_data_30[i]);
    }
    for (i = 0; i < 6; i++) {
        Hu3DModelAttrSet(work->obj->mdlId[i], HU3D_MOTATTR_LOOP);
    }
    Hu3DModelShadowMapSet(work->obj->mdlId[0]);
    Hu3DModelAttrSet(work->obj->mdlId[6], HU3D_ATTR_DISPOFF);
    MgActorColMapInit(&work->obj->mdlId[6], total + 1, 6);
    MgActorColAttrParamGet(&param, 1);
    param.yDeviate = 0.0f;
    MgActorColAttrParamSet(&param, 1);
    work->wallNum = 9;
    work->wall = HuMemDirectMallocNum(HEAP_HEAP, work->wallNum * sizeof(M627_WALL), HU_MEMNUM_OVL);
    for (i = 0; i < work->wallNum; i++) {
        fn_1_24F8(&work->wall[i], &lbl_1_data_D44[lbl_1_data_DBC[i * 2]], &lbl_1_data_D44[lbl_1_data_DBC[i * 2 + 1]], 0);
    }
    fn_1_2B58(work);
    fn_1_140(obj, fn_1_30B0);
}

void fn_1_30B0(OMOBJ *obj)
{
    M627_STAGE *work = obj->data;
    int i;
    int j;
    M627_TILE *tile;
    HU3D_MODELID mdlId;

    if (MgSeqModeGet() == MGSEQ_MODE_PREWIN) {
        work->timer = 0;
        fn_1_140(obj, fn_1_3184);
        return;
    }
    for (i = 0; i < work->tileNum; i++) {
        for (j = 0; j < 2; j++) {
            tile = &work->tile[i];
            mdlId = tile->effMdlId[j];
            if (mdlId != 0 && Hu3DMotionEndCheck(mdlId)) {
                Hu3DModelKill(mdlId);
                tile->effMdlId[j] = 0;
            }
        }
    }
}

void fn_1_3184(OMOBJ *obj)
{
    M627_STAGE *work = obj->data;
    int i;
    int j;
    M627_TILE *tile;
    M627_TILE *block;
    HU3D_MODELID mdlId;

    work->timer++;
    if (work->timer == 140) {
        if (lbl_1_bss_10 != -1) {
            for (i = 0; i < work->tileNum; i++) {
                tile = &work->tile[i];
                MgActorColMapMaskSet(tile->no, 0);
                Hu3DModelAttrSet(tile->mdlId, HU3D_ATTR_DISPOFF);
                for (j = 0; j < 2; j++) {
                    mdlId = tile->effMdlId[j];
                    if (mdlId != 0) {
                        Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
                    }
                }
            }
            for (i = 0; i < work->blockNum; i++) {
                block = &work->block[i];
                MgActorColMapMaskSet(block->no, 0);
                Hu3DModelAttrSet(block->mdlId, HU3D_ATTR_DISPOFF);
            }
        }
        fn_1_140(obj, NULL);
        return;
    }
}

#pragma auto_inline on
void fn_1_32A4(s16 side, M627_TILE *tile)
{
    s16 no = side;
    u32 mask;
    int camBit;

    tile->effMdlId[no] = Hu3DModelLink(lbl_1_bss_2C->effMdlId);
    Hu3DModelPosSetV(tile->effMdlId[no], &tile->pos);
    Hu3DModelAttrReset(tile->effMdlId[no], HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrReset(tile->effMdlId[no], HU3D_ATTR_DISPOFF);
    Hu3DMotionSet(tile->effMdlId[no], 0);
    Hu3DMotionCalc(tile->effMdlId[no]);
    if (no == 0) {
        camBit = 1;
    } else {
        camBit = 2;
    }
    Hu3DModelCameraSet(tile->effMdlId[no], camBit);
    mask = MgActorColMapMaskGet(tile->no);
    if (no == 0) {
        tile->camBit &= ~1;
        mask &= ~1;
    } else {
        tile->camBit &= ~2;
        mask &= ~2;
    }
    MgActorColMapMaskSet(tile->no, mask);
    if (tile->camBit != 0) {
        Hu3DModelCameraSet(tile->mdlId, tile->camBit);
    } else {
        Hu3DModelAttrSet(tile->mdlId, HU3D_ATTR_DISPOFF);
    }
    if (side == 0) {
        fn_1_430(1, &tile->pos, 0x710);
    } else {
        fn_1_430(2, &tile->pos, 0x711);
    }
}

void fn_1_3590(MGPLAYER *player)
{
    float speed;
    s16 motNo;

    if (player->actor->colGroundAttr & 0x407F) {
        if (!MgPlayerAttrCheck(player, 1) && (HuPadBtnDown[player->padNo] & PAD_BUTTON_A)) {
            MgPlayerModeSet(player, 3);
        } else if (player->actionFlag & 1) {
            speed = player->actor->vel.x * player->actor->vel.x + player->actor->vel.z * player->actor->vel.z;
            if (speed > 25.0f) {
                motNo = 1;
                lbl_1_bss_18[player->playerNo]->motSpeed = 1.5f;
            } else if (speed > 0.001) {
                motNo = 1;
                lbl_1_bss_18[player->playerNo]->motSpeed = 1.0f;
            } else {
                motNo = 0;
                lbl_1_bss_18[player->playerNo]->motSpeed = 1.0f;
            }
            if (player->motNo != motNo) {
                CharMotionShiftSet(player->charNo, player->omObj->mtnId[motNo], 0.0f, 5.0f, HU3D_MOTATTR_LOOP);
                player->motNo = motNo;
            }
        }
    }
    CharMotionSpeedSet(player->charNo, lbl_1_bss_18[player->playerNo]->motSpeed);
    Hu3DMotionSpeedSet(player->actor->mdlId, lbl_1_bss_18[player->playerNo]->motSpeed);
}

void fn_1_37C8(MGPLAYER *player)
{
    switch (player->subMode) {
        case 0:
            if (player->motNo != 2) {
                CharMotionShiftSet(player->charNo, player->omObj->mtnId[2], 0.0f, 5.0f, HU3D_MOTATTR_NONE);
                player->motNo = 2;
            }
            player->timer = 36.0f;
            MgPlayerAttrSet(player, 0x300);
            player->subMode = 1;
            break;
        case 1:
            if (player->timer > 0.0f) {
                player->timer -= 1.0f;
            } else {
                MgPlayerAttrReset(player, 0x300);
                player->subMode = 2;
            }
            break;
        case 2:
            if (player->motNo != 0) {
                CharMotionShiftSet(player->charNo, player->omObj->mtnId[0], 0.0f, 5.0f, HU3D_MOTATTR_LOOP);
                player->motNo = 0;
            }
            MgPlayerModeSet(player, 0);
            break;
    }
}

void fn_1_3924(M627_PLAYER *work, int motNo, float shift, u32 attr)
{
    if (work->motNo != motNo) {
        work->motNo = motNo;
        CharMotionShiftSet(work->charNo, work->player->omObj->mtnId[motNo], 0.0f, shift, attr);
    }
}

int fn_1_39A0(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b)
{
    return 1;
}

void fn_1_39A8(OMOBJ *obj)
{
    M627_PLAYER *work = obj->data;
    MGACTOR_PARAM param = { 0 };
    char *hookName;
    int camBit;

    work->seqTimer = 0;
    work->charNo = GwPlayerConf[work->playerNo].charNo;
    work->team = (GwPlayerConf[work->playerNo].grpNo == 0) ? 0 : 1;
    work->comLevel = GwPlayerConf[work->playerNo].comDif;
    work->actState = 0;
    work->winF = 0;
    camBit = (work->team == 0) ? 1 : 2;
    if (work->team == 0) {
        work->posNo = 0;
    } else {
        work->posNo = lbl_1_bss_14++;
    }
    param.height = 150.0f;
    param.radius = 40.0f;
    param.param = work->playerNo;
    param.type = 0;
    param.attr = 0;
    param.correctHookParam = 0;
    param.narrowHook = fn_1_39A0;
    param.correctHook = NULL;
    work->player = MgPlayerCreate(work->playerNo, &param, 4, camBit, 1, lbl_1_data_EB8);
    MgPlayerModeFuncSet(work->player, lbl_1_data_ED4);
    work->motSpeed = 1.0f;
    work->comF = GwPlayerConf[work->playerNo].type;
    work->target = NULL;
    work->unk56 = 0;
    work->mode = 0;
    work->recent[0] = work->recent[1] = NULL;
    MgPlayerComStkOn(work->player);
    MgActorColMaskSet(work->player->actor, (work->team == 0) ? 1 : 2);
    Hu3DModelCameraSet(work->player->actor->mdlId, camBit);
    hookName = CharModelItemHookGet(work->charNo, 4, 0);
    work->mdlId = Hu3DModelCreateData(DATANUM(DATA_m627, 0x10));
    Hu3DModelHookSet(work->player->actor->mdlId, hookName, work->mdlId);
    Hu3DModelShadowSet(work->player->actor->mdlId);
    Hu3DModelShadowSet(work->mdlId);
    MgActorPosSet(work->player->actor, &lbl_1_data_E58[work->posNo]);
    work->pos = lbl_1_data_E58[work->posNo];
    work->pos.y = 0.0f;
    if (work->playerNo == 0) {
        lbl_1_bss_30 = Hu3DModelCreateData(DATANUM(DATA_m627, 0x11));
        Hu3DModelAttrSet(lbl_1_bss_30, HU3D_MOTATTR_PAUSE);
    }
    work->player->actor->gravity = 0.0f;
    Hu3DModelAttrSet(work->player->actor->mdlId, HU3D_ATTR_DISPOFF);
    fn_1_140(obj, fn_1_3D6C);
}

void fn_1_3D6C(OMOBJ *obj)
{
    M627_PLAYER *work = obj->data;
    if (MgSeqModeGet() == MGSEQ_MODE_FADEIN) {
        work->seqTimer = 0;
        fn_1_140(obj, fn_1_3DC8);
        return;
    }
}

void fn_1_3DC8(OMOBJ *obj)
{
    M627_PLAYER *work = obj->data;
    HSF_OBJECT *hsfObj;
    HuVecF pos;

    work->seqTimer++;
    pos.x = pos.y = pos.z = 0.0f;
    if (work->seqTimer == 60) {
        MgActorColAttrSet(work->player->actor, 6);
        Hu3DModelAttrReset(lbl_1_bss_30, HU3D_MOTATTR_PAUSE);
        fn_1_3924(work, 1, 1.0f, HU3D_MOTATTR_LOOP);
    } else if (work->seqTimer > 60) {
        hsfObj = Hu3DModelObjPtrGet(lbl_1_bss_30, lbl_1_data_F68[work->posNo]);
        pos.x = hsfObj->mesh.curr.pos.x;
        pos.y = 10.0f + hsfObj->mesh.curr.pos.y;
        pos.z = hsfObj->mesh.curr.pos.z;
        MgActorPosSetRaw(work->player->actor, &pos);
        MgActorRotYSet(work->player->actor, hsfObj->mesh.curr.rot.y);
        Hu3DModelPosSetV(work->player->actor->mdlId, &pos);
        Hu3DModelRotSet(work->player->actor->mdlId, 0.0f, hsfObj->mesh.curr.rot.y, 0.0f);
        Hu3DModelAttrReset(work->player->actor->mdlId, HU3D_ATTR_DISPOFF);
        if (work->seqTimer == 260) {
            MgActorPosSetRaw(work->player->actor, &pos);
            Hu3DModelPosSetV(work->player->actor->mdlId, &pos);
            fn_1_3924(work, 0, 5.0f, HU3D_MOTATTR_LOOP);
        }
    }
    if (MgSeqModeGet() == MGSEQ_MODE_MAIN) {
        Hu3DModelAttrSet(lbl_1_bss_30, HU3D_ATTR_DISPOFF);
        MgActorColAttrReset(work->player->actor, 6);
        work->player->actor->gravity = 150.0f;
        work->seqTimer = 0;
        fn_1_140(obj, fn_1_4070);
        return;
    }
}

void fn_1_4070(OMOBJ *obj)
{
    M627_PLAYER *work = obj->data;
    if (MgSeqModeGet() == MGSEQ_MODE_MAIN) {
        MgPlayerComStkOff(work->player);
        fn_1_140(obj, fn_1_42D4);
        return;
    }
}

M627_TILE *fn_1_40CC(M627_PLAYER *work)
{
    HuVecF pos;
    HuVecF *actorPos;
    float rotY;
    M627_TILE *tile;
    int i;
    float dx;
    float dz;
    float dist;

    actorPos = &work->player->actor->pos;
    rotY = work->player->actor->rotY;
    pos.x = 80.0 * sin(3.141592653589793 * rotY / 180.0);
    pos.y = 0.0f;
    pos.z = 80.0 * cos(3.141592653589793 * rotY / 180.0);
    pos.x += actorPos->x;
    pos.y += actorPos->y;
    pos.z += actorPos->z;
    for (i = 0; i < lbl_1_bss_2C->tileNum; i++) {
        tile = &lbl_1_bss_2C->tile[i];
        if ((work->team == 0 && (tile->camBit & 1)) || (work->team != 0 && (tile->camBit & 2))) {
            dx = pos.x - tile->pos.x;
            dz = pos.z - tile->pos.z;
            dist = dx * dx + dz * dz;
            if (dist < 5625.0f) {
                return tile;
            }
        }
    }
    return NULL;
}

void fn_1_42D4(OMOBJ *obj)
{
    M627_PLAYER *work = obj->data;
    HuVecF pos;
    HuVecF pos2D;
    M627_TILE *tile;

    if (work->player->mode == 3) {
        if (work->actState == 0) {
            work->actState = 2;
            work->actTimer = 0;
        } else if (work->actState == 2) {
            if (work->actTimer == 18) {
                tile = fn_1_40CC(work);
                if (tile != NULL) {
                    fn_1_32A4(work->team, tile);
                    omVibrate(work->player->playerNo, 10, 7, 3);
                    work->actState = 1;
                }
            }
            work->actTimer++;
        }
    } else {
        work->actState = 0;
        work->actTimer = 0;
        if (work->comF != 0) {
            fn_1_5E9C(obj);
        }
        if (work->team != 0) {
            MgActorPosGet(work->player->actor, &pos);
            Hu3D3Dto2D(&pos, 2, &pos2D);
            if ((work->pos.z < pos.z && pos2D.y > 420.0f) || (work->pos.z > pos.z && pos2D.y < 70.0f)) {
                pos.z = work->pos.z;
                MgActorPosSetRaw(work->player->actor, &pos);
            } else {
                MgActorPosGet(work->player->actor, &work->pos);
            }
        } else {
            MgActorPosGet(work->player->actor, &work->pos);
        }
    }
    if (MgSeqModeGet() == MGSEQ_MODE_FINISH) {
        MgPlayerComStkOn(work->player);
        MgActorColAttrSet(work->player->actor, 4);
        fn_1_140(obj, fn_1_492C);
        return;
    }
}

void fn_1_492C(OMOBJ *obj)
{
    M627_PLAYER *work = obj->data;
    if (MgSeqModeGet() == MGSEQ_MODE_PREWIN) {
        MgPlayerComStkOn(work->player);
        work->seqTimer = 0;
        if (lbl_1_bss_10 != -1) {
            fn_1_140(obj, fn_1_49B8);
            return;
        } else {
            fn_1_140(obj, fn_1_4B04);
            return;
        }
    }
}

void fn_1_49B8(OMOBJ *obj)
{
    M627_PLAYER *work = obj->data;
    work->seqTimer++;
    if (work->seqTimer == 140) {
        if (work->winF != 0) {
            Hu3DModelCameraSet(work->player->actor->mdlId, 1);
            MgActorPosSet(work->player->actor, &lbl_1_data_E88[work->posNo]);
        } else {
            Hu3DModelCameraSet(work->player->actor->mdlId, 2);
        }
        Hu3DModelHookReset(work->player->actor->mdlId);
        Hu3DModelAttrSet(work->mdlId, HU3D_ATTR_DISPOFF);
        MgActorRotYSet(work->player->actor, 0.0f);
        fn_1_3924(work, 3, 1.0f, HU3D_MOTATTR_NONE);
    }
    if (MgSeqModeGet() == MGSEQ_MODE_WINNER) {
        fn_1_140(obj, fn_1_4C80);
        return;
    }
}

void fn_1_4B04(OMOBJ *obj)
{
    M627_PLAYER *work = obj->data;
    s16 dispF;

    work->seqTimer++;
    if (work->seqTimer < 30) {
        dispF = ((work->seqTimer / 5) % 2 == 0) ? 0 : 1;
        if (dispF) {
            Hu3DModelAttrReset(work->mdlId, HU3D_ATTR_DISPOFF);
        } else {
            Hu3DModelAttrSet(work->mdlId, HU3D_ATTR_DISPOFF);
        }
    } else if (MgSeqModeGet() == MGSEQ_MODE_WINNER) {
        fn_1_140(obj, fn_1_4C80);
    } else {
        Hu3DModelHookReset(work->player->actor->mdlId);
        Hu3DModelAttrSet(work->mdlId, HU3D_ATTR_DISPOFF);
        fn_1_3924(work, 3, 20.0f + 20.0f * frandf(), HU3D_MOTATTR_NONE);
    }
}

void fn_1_4C80(OMOBJ *obj)
{
    M627_PLAYER *work = obj->data;
    if (work->winF != 0) {
        fn_1_3924(work, 4, 4.0f, HU3D_MOTATTR_NONE);
    } else {
        fn_1_3924(work, 5, 4.0f, HU3D_MOTATTR_NONE);
    }
}

void fn_1_4D54(M627_PLAYER *work, M627_TILE *tile)
{
    if (work->recent[0] != NULL) {
        if (work->recent[1] != NULL) {
            work->recent[0] = work->recent[1];
            work->recent[1] = tile;
        } else {
            work->recent[1] = tile;
        }
    } else if (work->recent[1] != NULL) {
        work->recent[0] = work->recent[1];
        work->recent[1] = tile;
    } else {
        work->recent[0] = tile;
    }
}

s16 fn_1_4DB4(M627_PLAYER *work, M627_TILE *tile)
{
    if (work->recent[0] == tile || work->recent[1] == tile) {
        return 1;
    } else {
        return 0;
    }
}

void fn_1_4DDC(M627_PLAYER *work)
{
    work->recent[0] = work->recent[1] = NULL;
}

M627_TILE *fn_1_4DEC(M627_PLAYER *work)
{
    M627_TILE *tile = NULL;
    u16 camBit = (work->team == 0) ? 1 : 2;
    s16 i;
    s16 tileNo;

    for (i = 0; i < 32; i++) {
        tileNo = lbl_1_bss_2C->tileNum * frandf();
        if (tileNo < lbl_1_bss_2C->tileNum) {
            tile = &lbl_1_bss_2C->tile[tileNo];
            if (fn_1_4DB4(work, tile)) {
                tile = NULL;
            } else if (tile->camBit & camBit) {
                break;
            }
        }
    }
    return tile;
}

M627_TILE *fn_1_4F24(M627_PLAYER *work, s16 side, float z)
{
    M627_TILE *tile = NULL;
    s16 i;
    s16 tileNo;

    for (i = 0; i < 32; i++) {
        tileNo = lbl_1_bss_2C->tileNum * frandf();
        if (tileNo < lbl_1_bss_2C->tileNum) {
            tile = &lbl_1_bss_2C->tile[tileNo];
            if (fn_1_4DB4(work, tile)) {
                tile = NULL;
            } else if (((side == 0 && tile->pos.x < 0.0f) || (side != 0 && tile->pos.x >= 0.0f)) && tile->pos.z < z) {
                break;
            }
        }
    }
    return tile;
}

M627_TILE *fn_1_5090(M627_PLAYER *work)
{
    HuVecF dir;
    M627_TILE *best = NULL;
    M627_BALL *ball = lbl_1_bss_8[0];
    float min = 3.4028235e38f;
    s16 i;
    M627_TILE *tile;
    float dist;

    for (i = 0; i < lbl_1_bss_2C->tileNum; i++) {
        tile = &lbl_1_bss_2C->tile[i];
        if (!(tile->camBit & 1)) {
            continue;
        }
        if (work->target == tile) {
            continue;
        }
        if (work->comLevel >= 2 && tile->pos.z < lbl_1_bss_8[0]->actor->pos.z - 75.0f) {
            continue;
        }
        if (fn_1_4DB4(work, tile)) {
            continue;
        }
        PSVECSubtract(&tile->pos, &ball->actor->pos, &dir);
        dir.y = 0.0f;
        if (work->comLevel < 3) {
            dist = PSVECSquareMag(&dir);
        } else {
            dist = dir.x * dir.x + dir.z * dir.z / 3.0f;
        }
        if (dist < min) {
            min = dist;
            best = tile;
        }
    }
    return best;
}

#pragma auto_inline off

M627_TILE *fn_1_5248(M627_PLAYER *work)
{
    HuVecF enemyPos[2];
    HuVecF pos;
    HuVecF pos2D;
    HuVecF dirA;
    HuVecF dirB;
    HuVecF cross;
    M627_TILE *best = NULL;
    M627_TILE *best2 = NULL;
    s16 i;
    s16 num = 0;
    float max;
    float max2;
    M627_TILE *tile;
    s16 found;
    float dist;

    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_18[i]->team != 0 && work->playerNo != lbl_1_bss_18[i]->playerNo) {
            enemyPos[num] = lbl_1_bss_18[i]->player->actor->pos;
            enemyPos[num].y = 0.0f;
            num++;
        }
    }
    max = max2 = -3.4028235e38f;
    for (i = 0; i < lbl_1_bss_2C->tileNum; i++) {
        tile = &lbl_1_bss_2C->tile[i];
        if (!(tile->camBit & 2)) {
            continue;
        }
        pos = tile->pos;
        pos.y = 0.0f;
        if (fn_1_4DB4(work, tile)) {
            continue;
        }
        if (work->comLevel >= 2) {
            found = 0;
            for (num = 0; num < 4; num++) {
                if (lbl_1_bss_18[num]->team != 0 && work->playerNo != lbl_1_bss_18[num]->playerNo && lbl_1_bss_18[num]->target == tile) {
                    found = 1;
                    break;
                }
            }
            if (found) {
                continue;
            }
        }
        PSVECSubtract(&enemyPos[0], &pos, &dirA);
        PSVECSubtract(&enemyPos[1], &pos, &dirB);
        dirA.y = dirB.y = 0.0f;
        PSVECCrossProduct(&dirA, &dirB, &cross);
        PSVECSubtract(&pos, &lbl_1_bss_8[1]->actor->pos, &dirA);
        dirA.y = 0.0f;
        switch (work->comLevel) {
            case 0:
                dist = PSVECSquareMag(&cross);
                break;
            case 1:
                dist = PSVECSquareMag(&cross) - 3.0f * PSVECSquareMag(&dirA);
                break;
            case 2:
                dist = PSVECSquareMag(&cross) - 3.0f * PSVECSquareMag(&dirA);
                break;
            case 3:
                dist = PSVECSquareMag(&cross) - 3.0f * (dirA.x * dirA.x + dirA.z * dirA.z / 2.0f);
                break;
        }
        Hu3D3Dto2D(&pos, 2, &pos2D);
        if ((work->comLevel < 2 || pos.z >= lbl_1_bss_8[1]->actor->pos.z - 175.0f) && pos2D.y >= 50.0f && pos2D.y <= 420.0f) {
            if (dist > max) {
                best = tile;
                max = dist;
            }
        } else if (best == NULL && dist > max2) {
            best2 = tile;
            max2 = dist;
        }
    }
    if (best == NULL) {
        best = best2;
    }
    return best;
}

/* @@PART2@@ */
/* @@END@@ */
