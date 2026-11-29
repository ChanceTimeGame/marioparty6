#ifndef _REL_W04DLL_H
#define _REL_W04DLL_H

#include "dolphin.h"
#include "humath.h"
#include "game/object.h"
#include "game/process.h"
#include "game/hu3d.h"
#include "game/gamework.h"
#include "game/sprite.h"
#include "game/board/board.h"
#include "game/board/object.h"
#include "game/board/effect.h"
#include "game/board/masu.h"
#include "game/board/player.h"
#include "game/board/coin.h"
#include "datadir_enum.h"

/* Every model/motion/data number of this board comes from the day (w04) or night (w04n)
   directory (as w01: the inline's result is spilled to the stack). */
static inline BOOL mbTimeDayCheck(void)
{
    return GwSystem.curTime == 0;
}

#define W04_DIR (mbTimeDayCheck() ? DATA_w04 : DATA_w04n)
#define W04_DATANUM(file) (W04_DIR | (file))

/* GWTeamGet must be an inline function (a macro adds a clrlwi) */
static inline BOOL GWTeamGet(void)
{
    return GwSystem.tagF;
}

/* w01's W01_CURVEFUNC: part 4's curve helpers (fn_1_DF78..fn_1_EBA4) */
typedef float (*W04_CURVEFUNC)(HuVecF *a, HuVecF *b, HuVecF *c, HuVecF *d, float t);

/* lbl_1_bss_7280: the board's map and objects */
typedef struct W04Work_s {
    /* 0x00 */ MBOBJID mapObj;
    /* 0x02 */ MBOBJID obj[64]; /* fn_1_F4 fills them in order */
    /* 0x82 */ MBOBJID shadowObj; /* the shadow-map object (obj[1]) */
    /* 0x84 */ GXColor lightColor; /* Hu3DGlobalLight[1].color saved by fn_1_EC4 */
} W04_WORK; /* size 0x88 */

/* lbl_1_bss_7308: &GwSystem.boardWork (fn_1_F4 clears 8 bytes) */
typedef struct W04BoardWork_s {
    /* 0x00 */ u8 unk0[4];
    /* 0x04 */ u8 unk4_7 : 1; /* fn_1_C04: when set, fn_1_4B54 is skipped */
    /* 0x04 */ u8 unk4_0 : 7;
    /* 0x05 */ u8 unk5[3];
} W04_BOARDWORK; /* size 0x8 */

/* lbl_1_bss_7270: the day/night change (fn_1_143C, fn_1_1738) */
typedef struct W04TimeChange_s {
    /* 0x00 */ s32 startF;
    /* 0x04 */ s32 endF;
    /* 0x08 */ ANIMDATA *anim;
    /* 0x0C */ s16 particleId;
} W04_TIMECHANGE; /* size 0x10 */

/* lbl_1_bss_726C: one per 0x380 masu (dice NPC: pay coins, roll, move; fn_1_1D74, fn_1_21EC, fn_1_29F4) */
typedef struct W04DiceNpc_s {
    /* 0x00 */ u8 moveF : 1; /* 0x80: fn_1_3618 jumps/rides (fn_1_438C skips its landing dust) */
    /* 0x00 */ u8 landF : 1; /* 0x40: fn_1_438C plays the landing dust and clears it */
    /* 0x00 */ u8 hitF : 1; /* 0x20: fn_1_3618 lands on players */
    /* 0x02 */ MBOBJID objId;
    /* 0x04 */ MBOBJID baseObjId;
    /* 0x06 */ MBOBJID effObjId;
    /* 0x08 */ MBOBJID capObjId;
    /* 0x0A */ s16 masuId;
    /* 0x0C */ s16 linkMasuId;
    /* 0x10 */ float rotY;
    /* 0x14 */ s32 no;
    /* 0x18 */ s32 playerNo;
    /* 0x1C */ s32 unk1C;
    /* 0x20 */ s32 unk20;
    /* 0x24 */ OMOBJ *diceNumObj;
} W04_DICENPC; /* size 0x28 */

/* fn_1_3618: a player holding capsule 30 (the Chain Chomp capsule counters the NPC) */
typedef struct W04CapsulePlayer_s {
    s32 playerNo;
    s32 capsuleIdx;
} W04_CAPSULEPLAYER;

/* lbl_1_bss_7248: one object per MAttr 0x10 masu, placed on its MAttr 0x20 link (fn_1_495C) */
typedef struct W04Flag_s {
    /* 0x00 */ MBOBJID objId;
    /* 0x02 */ s16 masuId;
} W04_FLAG;

/* lbl_1_bss_1218: the rolling snowball (fn_1_5B14, fn_1_5C64, fn_1_6064) */
typedef struct W04Ball_s {
    /* 0x00 */ MBOBJID objId;
    /* 0x02 */ MBOBJID objId2; /* shown where the ball stops */
    /* 0x04 */ HuVecF pos;
    /* 0x10 */ s32 state; /* 0 drop, 1 rolling, 2 stopped */
} W04_BALL; /* size 0x14 */

/* fn_1_6064: one player caught by the snowball */
typedef struct W04BallPlayer_s {
    /* 0x00 */ s32 mode;
    /* 0x04 */ s32 activeF;
    /* 0x08 */ HuVecF ofs;
    /* 0x14 */ Mtx mtx;
    /* 0x44 */ s16 time;
    /* 0x46 */ s16 maxTime;
} W04_BALLPLAYER; /* size 0x48 */

/* lbl_1_bss_1244: a snowflake (fn_1_4C48, fn_1_4F6C, fn_1_53E4) */
typedef struct W04Snow_s {
    /* 0x00 */ HuVecF pos;
    /* 0x0C */ HuVecF vel;
    /* 0x18 */ float angle;
    /* 0x1C */ float sinAngle;
    /* 0x20 */ float cosAngle;
    /* 0x24 */ float swing;
    /* 0x28 */ float swingVel;
    /* 0x2C */ float scale;
} W04_SNOW; /* size 0x30 */

/* fn_1_6980..fn_1_6DC0: a cell of lbl_1_bss_D94 */
typedef struct W04Point_s {
    s32 x;
    s32 y;
} W04_POINT;

/* lbl_1_bss_D94: a 12x12 grid (dist from a flood fill, val < 0 is blocked) */
typedef struct W04Grid_s {
    s32 dist;
    float val;
} W04_GRID;

/* part 3 (types part 1 must add) */
static inline int GWPlayerTeamGet(int playerNo)
{
    return GwPlayer[playerNo].team;
}

/* lbl_1_bss_590: the coins a hit player drops (fn_1_A170, fn_1_A660) */
typedef struct W04Coin_s {
    /* 0x00 */ s32 activeF;
    /* 0x04 */ HuVecF pos;
    /* 0x10 */ HuVecF vel;
    /* 0x1C */ HuVecF rot;
    /* 0x28 */ float unk28;
    /* 0x2C */ float rotSpeed;
    /* 0x30 */ float unk30;
    /* 0x34 */ MBCOINID coinId;
    /* 0x36 */ MBOBJID shadowId;
    /* 0x38 */ s16 time;
} W04_COIN; /* size 0x3C */

/* lbl_1_bss_950: thrown snowballs (fn_1_9878..fn_1_9DFC) */
typedef struct W04Snowball_s {
    /* 0x00 */ s32 activeF;
    /* 0x04 */ s32 hitF;
    /* 0x08 */ MBOBJID objId;
    /* 0x0A */ MBOBJID breakObjId;
    /* 0x0C */ HuVecF pos;
    /* 0x18 */ HuVecF vel;
    /* 0x24 */ s32 playerNo;
    /* 0x28 */ float startY;
    /* 0x2C */ s16 time;
    /* 0x2E */ s16 maxTime;
} W04_SNOWBALL; /* size 0x30 */

/* lbl_1_bss_C50: a player in fn_1_709C's snowball fight */
typedef struct W04SnowPlayer_s {
    /* 0x00 */ HuVecF pos;
    /* 0x0C */ HuVecF vel;
    /* 0x18 */ s16 mode;
    /* 0x1C */ float rotY;
    /* 0x20 */ s16 time;
    /* 0x22 */ s16 maxTime;
    /* 0x24 */ s16 blinkTime;
    /* 0x26 */ s16 motId[3];
    /* 0x2C */ s32 unk2C;
    /* 0x30 */ W04_POINT cell;
    /* 0x38 */ s32 targetNo;
    /* 0x3C */ HuVecF targetOfs;
    /* 0x48 */ s32 targetTime;
} W04_SNOWPLAYER; /* size 0x4C */

/* Part 4, lbl_1_bss_420: a player of the second coin game (fn_1_AC10) */
typedef struct W04CoinPlayer_s {
    /* 0x00 */ s32 hitF;
    /* 0x04 */ HuVecF pos;
    /* 0x10 */ HuVecF vel;
    /* 0x1C */ s16 mode;
    /* 0x20 */ float rotY;
    /* 0x24 */ s16 time;
    /* 0x26 */ s16 maxTime;
    /* 0x28 */ s16 blinkTime;
    /* 0x2A */ s16 motId[3];
    /* 0x30 */ s16 unk30;
    /* 0x32 */ MBOBJID objId[2]; /* hooked to the player's hands */
    /* 0x38 */ W04_POINT cell;
    /* 0x40 */ s32 unk40;
    /* 0x44 */ u8 unk44[0x10];
} W04_COINPLAYER; /* size 0x54 */

/* Part 4, lbl_1_bss_50 (fn_1_D4F8..fn_1_D618) */
typedef struct W04Bss50_s {
    /* 0x00 */ s32 activeF;
    /* 0x04 */ MBOBJID objId;
    /* 0x06 */ s16 masuId;
} W04_BSS50;

/* Part 4, lbl_1_bss_44 (fn_1_D674, fn_1_D7C8) */
typedef struct W04Bss44_s {
    /* 0x00 */ MBOBJID objId;
    /* 0x02 */ MBOBJID ballObjId;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ float rotY;
} W04_BSS44;

/* Part 4, lbl_1_bss_8 (fn_1_DB84..fn_1_DD1C) */
typedef struct W04Bss8_s {
    /* 0x00 */ s32 activeF;
    /* 0x04 */ MBOBJID objId;
    /* 0x08 */ s32 no;
} W04_BSS8;

/* Part 4, lbl_1_bss_0 (fn_1_DDB8..fn_1_DEDC) */
typedef struct W04Bss0_s {
    /* 0x00 */ s32 activeF;
    /* 0x04 */ MBOBJID objId;
} W04_BSS0;

/* .bss (definitions in w04.c HEAD; types marked "provisional" are by size only: the owning
   part tells part 1 the real type) */
extern W04_BSS0 lbl_1_bss_0[1];
extern W04_BSS8 lbl_1_bss_8[4];
extern MBOBJID lbl_1_bss_38[6];
extern W04_BSS44 lbl_1_bss_44;
extern W04_BSS50 lbl_1_bss_50;
extern MBOBJID lbl_1_bss_58[4];
extern W04_COIN lbl_1_bss_60[16];
extern W04_COINPLAYER lbl_1_bss_420[4];
extern int lbl_1_bss_570[4];
extern int lbl_1_bss_580[4];
extern W04_COIN lbl_1_bss_590[16];
extern W04_SNOWBALL lbl_1_bss_950[16];
extern W04_SNOWPLAYER lbl_1_bss_C50[4];
extern int lbl_1_bss_D80[4]; /* coins (or team coins) at the start of fn_1_709C */
extern s32 lbl_1_bss_D90; /* fn_1_709C: time is up */
extern W04_GRID lbl_1_bss_D94[12][12];
extern s16 lbl_1_bss_1214; /* the snowball's start masu */
extern W04_BALL lbl_1_bss_1218;
extern s32 lbl_1_bss_122C; /* snow drawn */
extern float lbl_1_bss_1230; /* snow alpha */
extern ANIMDATA *lbl_1_bss_1234; /* snow texture */
extern s32 lbl_1_bss_1238; /* snow display list size */
extern void *lbl_1_bss_123C; /* snow display list */
extern HU3D_MODELID lbl_1_bss_1240; /* snow hook model */
extern W04_SNOW lbl_1_bss_1244[512];
extern s32 lbl_1_bss_7244; /* number of W04_FLAG */
extern W04_FLAG *lbl_1_bss_7248;
extern HU3D_MODELID lbl_1_bss_724C[8]; /* fn_1_1D74's particles (hook fn_1_44B8) */
extern s32 lbl_1_bss_725C; /* players fn_1_3618 landed on (bit per player) */
extern s32 lbl_1_bss_7260; /* fn_1_47BC: players get up */
extern ANIMDATA *lbl_1_bss_7264; /* fn_1_1D74's particle animation */
extern s32 lbl_1_bss_7268; /* number of W04_DICENPC */
extern W04_DICENPC *lbl_1_bss_726C;
extern W04_TIMECHANGE lbl_1_bss_7270;
extern W04_WORK lbl_1_bss_7280;
extern W04_BOARDWORK *lbl_1_bss_7308;
extern OSTick lbl_1_bss_730C; /* fn_1_102BC, fn_1_102E8 */
extern float *lbl_1_bss_7310; /* fn_1_F45C, fn_1_F9D0 (w01's lbl_1_bss_1620: the knot table) */

/* .data defined in HEAD that later parts use */
extern HuVecF lbl_1_data_F0[32];

/* Part 1 */
void ObjectSetup(void);
void fn_1_F4(void);
void fn_1_9DC(void);
void fn_1_A04(void);
void fn_1_B5C(OMOBJ *obj);
int fn_1_BA8(int playerNo, s16 masuId);
int fn_1_C04(int playerNo, s16 masuId);
int fn_1_D3C(int playerNo, s16 masuId);
void fn_1_DF4(int playerNo);
void fn_1_E28(int playerNo);
void fn_1_EC4(void);
void fn_1_1010(void);
void fn_1_1014(int objId);
int fn_1_1140(int playerNo, int linkNum, s16 *linkTbl, BOOL partyF);
void fn_1_1338(BOOL inF);
void fn_1_1388(BOOL mapF);
void fn_1_143C(void);
void fn_1_1738(void);
void fn_1_19EC(HU3D_MODEL *modelP, MBPARTICLE *particleP, Mtx mtx);
void fn_1_1D74(void);
void fn_1_215C(void);
int fn_1_21EC(int playerNo, s16 masuId, int no);
int fn_1_2748(int playerNo, s16 masuId);
s16 fn_1_2810(s16 masuId);
s16 fn_1_28EC(s16 masuId, int num);
void fn_1_29F4(W04_DICENPC *npc, int num);

/* Parts 2-4 (from part 1's calls; each part corrects its own) */
void fn_1_3618(W04_DICENPC *npc, s16 masuId, s16 nextId);
void fn_1_438C(void);
void fn_1_44B8(HU3D_MODEL *modelP, MBPARTICLE *particleP, Mtx mtx);
void fn_1_47BC(void);
void fn_1_495C(void);
void fn_1_4ACC(void);
MBOBJID fn_1_4B28(int no);
void fn_1_4B54(int playerNo, s16 masuId);
void fn_1_4C48(void);
void fn_1_4EA8(void);
void fn_1_4F6C(void);
void fn_1_53E4(HU3D_MODEL *modelP, Mtx *mtx);
s32 fn_1_57D8(void **dlP);
int fn_1_5A20(HuVecF *pos);
void fn_1_5AF4(float alpha);
void fn_1_5B04(BOOL flag);
void fn_1_5B14(void);
void fn_1_5C64(int playerNo, s16 masuId);
void fn_1_6064(void);
void fn_1_67D8(void);
void fn_1_6980(W04_POINT *start);
int fn_1_6BB0(W04_POINT *out);
void fn_1_6DC0(W04_POINT *start, W04_POINT *goal, W04_POINT *out);
void fn_1_707C(void);
void fn_1_709C(int playerNo, s16 masuId);
void fn_1_8004(int playerNo);
u16 fn_1_8ACC(int playerNo, HuVecF *stick);
void fn_1_91AC(int playerNo);
void fn_1_9578(void);
s32 fn_1_95BC(void);
void fn_1_9878(void); /* part 3: fn_1_707C calls it */
void fn_1_99BC(void);
void fn_1_9C18(int no);
s32 fn_1_9CA0(int playerNo);
void fn_1_9DFC(void);
void fn_1_A170(void);
s32 fn_1_A80C(int playerNo, int num);
void fn_1_A9E0(int no);
void fn_1_AA44(void);
void fn_1_D7C8(void); /* part 3: fn_1_5C64 calls it */
void fn_1_AC0C(void);
void fn_1_AC10(int playerNo, s16 masuId);
void fn_1_B7CC(int playerNo);
void fn_1_BF98(int playerNo, HuVecF *dir);
void fn_1_C080(void);
int fn_1_C0C4(void);
void fn_1_C52C(void);
void fn_1_C810(void);
void fn_1_C99C(int no);
void fn_1_CA00(void);
u16 fn_1_CB6C(int playerNo, HuVecF *stk);
void fn_1_D020(int playerNo);
void fn_1_D3EC(void);
void fn_1_D4F8(void);
void fn_1_D5B0(void);
void fn_1_D618(void);
void fn_1_D674(void);
void fn_1_DA4C(void);
void fn_1_DB18(int no);
void fn_1_DB84(void);
void fn_1_DC8C(int no);
void fn_1_DD1C(void);
void fn_1_DDB8(void);
void fn_1_DE74(int no);
void fn_1_DEDC(void);

/* Part 4: w01's curve helpers (fn_1_14108..fn_1_16478 there) */
float fn_1_DF78(W04_CURVEFUNC func, HuVecF *a, HuVecF *b, HuVecF *c, HuVecF *d, float t);
float fn_1_E120(W04_CURVEFUNC func, HuVecF *a, HuVecF *b, HuVecF *c, HuVecF *d, float t);
float fn_1_E330(W04_CURVEFUNC func, HuVecF *a, HuVecF *b, HuVecF *c, HuVecF *d, float t, float len, int maxIter);
float fn_1_E64C(W04_CURVEFUNC func, HuVecF *a, HuVecF *b, HuVecF *c, HuVecF *d, float t, float len, int maxIter);
float fn_1_E900(HuVecF *a, HuVecF *b, HuVecF *c, HuVecF *d, float t);
float fn_1_E9A4(HuVecF *a, HuVecF *b, HuVecF *c, HuVecF *d, float t);
float fn_1_EA60(HuVecF *a, HuVecF *b, HuVecF *c, HuVecF *d, float t);
float fn_1_EB1C(float a, float b, float c, float d, float t);
float fn_1_EBA4(float a, float b, float c, float d, float t);
void fn_1_EC7C(HuVecF *a, HuVecF *b, HuVecF *c, HuVecF *d, HuVecF *dst, float t);
void fn_1_EF3C(HuVecF *a, HuVecF *b, HuVecF *c, HuVecF *d, HuVecF *dst, float t);
void fn_1_F2EC(HuVecF *src, int num, HuVecF *dst, float t);
float fn_1_F45C(int i, int k, float t);
void fn_1_F9D0(HuVecF *ctrl, int num, HuVecF *dst, float t);
void fn_1_FC8C(HuVecF *list, int idx, int num, HuVecF *p0, HuVecF *p1, HuVecF *p2, HuVecF *p3);
void fn_1_FE68(HuVecF *list, int idx, int num, HuVecF *p0, HuVecF *p1, HuVecF *t0, HuVecF *t1);
void fn_1_FFB8(HuVecF *a, HuVecF *b, HuVecF *dst, float t);
void fn_1_1001C(int playerNo, HuVecF *target, float rotY, float height, int time);
void fn_1_102BC(void);
OSTick fn_1_102E8(void);

#endif
