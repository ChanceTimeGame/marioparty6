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
    /* 0x00 */ s16 unk0;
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

/* .bss (definitions in w04.c HEAD; types marked "provisional" are by size only: the owning
   part tells part 1 the real type) */
extern u8 lbl_1_bss_0[8]; /* provisional, part 4 */
extern u8 lbl_1_bss_8[0x30]; /* provisional, part 4 */
extern HuVecF lbl_1_bss_38; /* provisional, part 4 */
extern HuVecF lbl_1_bss_44; /* provisional, part 4 */
extern u8 lbl_1_bss_50[8]; /* provisional, part 4 */
extern u8 lbl_1_bss_58[8]; /* provisional, part 4 */
extern u8 lbl_1_bss_60[0x3C0]; /* provisional, part 4 */
extern u8 lbl_1_bss_420[0x150]; /* provisional, part 4 */
extern u8 lbl_1_bss_570[0x10]; /* provisional, part 3 */
extern u8 lbl_1_bss_580[0x10]; /* provisional, part 3 */
extern u8 lbl_1_bss_590[0x3C0]; /* provisional, part 3 */
extern u8 lbl_1_bss_950[0x300]; /* provisional, part 3 */
extern u8 lbl_1_bss_C50[0x130]; /* provisional, part 3 */
extern u8 lbl_1_bss_D80[0x10]; /* provisional, part 3 */
extern s32 lbl_1_bss_D90; /* provisional, part 3 */
extern u8 lbl_1_bss_D94[0x480]; /* provisional, part 2 */
extern s16 lbl_1_bss_1214; /* provisional, part 2 */
extern u8 lbl_1_bss_1218[0x14]; /* provisional, part 2 */
extern s32 lbl_1_bss_122C; /* provisional, part 2 */
extern s32 lbl_1_bss_1230; /* provisional, part 2 */
extern s32 lbl_1_bss_1234; /* provisional, part 2 */
extern s32 lbl_1_bss_1238; /* provisional, part 2 */
extern s32 lbl_1_bss_123C; /* provisional, part 2 */
extern s16 lbl_1_bss_1240; /* provisional, part 2 */
extern u8 lbl_1_bss_1244[0x6000]; /* provisional, part 2 */
extern s32 lbl_1_bss_7244; /* provisional, part 2 */
extern s32 lbl_1_bss_7248; /* provisional, part 2 */
extern HU3D_MODELID lbl_1_bss_724C[8]; /* fn_1_1D74's particles (hook fn_1_44B8) */
extern s32 lbl_1_bss_725C; /* provisional, parts 1/2 */
extern s32 lbl_1_bss_7260; /* provisional, parts 1/2 */
extern ANIMDATA *lbl_1_bss_7264; /* fn_1_1D74's particle animation */
extern s32 lbl_1_bss_7268; /* number of W04_DICENPC */
extern W04_DICENPC *lbl_1_bss_726C;
extern W04_TIMECHANGE lbl_1_bss_7270;
extern W04_WORK lbl_1_bss_7280;
extern W04_BOARDWORK *lbl_1_bss_7308;
extern OSTick lbl_1_bss_730C; /* fn_1_102BC, fn_1_102E8 */
extern float *lbl_1_bss_7310; /* fn_1_F45C, fn_1_F9D0 (w01's lbl_1_bss_1620: the knot table) */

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
void fn_1_5AF4(float scale);
void fn_1_5B04(BOOL flag);
void fn_1_5B14(void);
void fn_1_5C64(int playerNo, s16 masuId);
void fn_1_707C(void);
void fn_1_709C(int playerNo, s16 masuId);
void fn_1_AC0C(void);
void fn_1_AC10(int playerNo, s16 masuId);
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
