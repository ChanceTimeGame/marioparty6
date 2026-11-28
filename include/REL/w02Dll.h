#ifndef _REL_W02DLL_H
#define _REL_W02DLL_H

#include "dolphin.h"
#include "humath.h"
#include "game/object.h"
#include "game/process.h"
#include "game/hu3d.h"
#include "game/gamework.h"
#include "game/board/board.h"
#include "game/board/object.h"
#include "game/board/effect.h"
#include "game/board/masu.h"
#include "game/board/player.h"
#include "datadir_enum.h"

/* Every model/motion/data number of this board comes from the day (w02) or night (w02n)
   directory: retail passes DATANUM(DATA_w02, file) through this inline. */
static inline u32 W02DataNumGet(u32 dataNum)
{
    dataNum = FILENUM(dataNum);
    if (GwSystem.curTime == 0) {
        dataNum |= DATA_w02;
    } else {
        dataNum |= DATA_w02n;
    }
    return dataNum;
}

#define W02_DATANUM(file) W02DataNumGet(DATANUM(DATA_w02, (file)))

/* lbl_1_bss_4: GwSystem.boardWork */
typedef struct W02BoardWork_s {
    /* 0x00 */ u8 unk0;
    /* 0x01 */ u8 unk1;
    /* 0x02 */ u8 unk2;
    /* 0x03 */ u8 unk3;
    /* 0x04 */ u8 unk4;
    /* 0x05 */ u8 unk5;
    /* 0x06 */ u8 unk6[8];
    /* 0x0E */ u8 unkE;
} W02_BOARDWORK;

/* Part 4: work->unk11A0 */
typedef struct W02Item11A0_s {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ s32 unk8;
} W02_ITEM11A0;

/* Part 4: work->unk1218, 64 hopping effect objects (fn_1_D4D0, fn_1_D8EC) */
typedef struct W02Fx1218_s {
    /* 0x00 */ s32 objId;
    /* 0x04 */ s32 no;
    /* 0x08 */ s32 mode;
    /* 0x0C */ s32 time;
    /* 0x10 */ s32 maxTime;
    /* 0x14 */ float height;
    /* 0x18 */ float rotSpeed;
    /* 0x1C */ HuVecF start;
    /* 0x28 */ HuVecF end;
    /* 0x34 */ HuVecF mid;
    /* 0x40 */ HuVecF rot;
} W02_FX1218; /* size 0x4C */

/* Part 7: star throw (W02_WORK.unk12B4 points into an array of these) */
typedef struct W02StarThrow_s {
    /* 0x00 */ int doneF;
    /* 0x04 */ int playerNo;
    /* 0x08 */ int masuId;
    /* 0x0C */ int maxTime;
    /* 0x10 */ HuVecF start;
    /* 0x1C */ HuVecF pos;
    /* 0x28 */ HuVecF end;
    /* 0x34 */ HuVecF chaseStart;
    /* 0x40 */ HuVecF chaseEnd;
} W02_STARTHROW; /* size 0x4C */

/* Part 2: the hook objects of the rotating map (work->hook[], "ghook00".."ghook13") */
typedef struct W02HookObj_s {
    /* 0x00 */ Mtx mtx;
    /* 0x30 */ HuVecF pos;
} W02_HOOKOBJ; /* size 0x3C */

/* Part 2: a space that rides a hook (work->hookMasu[]) */
typedef struct W02HookMasu_s {
    /* 0x00 */ s16 masuId;
    /* 0x02 */ s16 hookNo;
} W02_HOOKMASU;

/* Part 7: the board's particle model (Hu3DData[].hookData of fn_1_15E30's model) */
typedef struct W02EffData_s {
    /* 0x00 */ s16 time;
    /* 0x02 */ s16 maxTime;
    /* 0x04 */ u8 unk04[4];
    /* 0x08 */ HuVecF vel;
    /* 0x14 */ u8 unk14[8];
    /* 0x1C */ float rotSpeed;
    /* 0x20 */ u8 unk20[0xC];
    /* 0x2C */ float animTime;
    /* 0x30 */ float animSpeed;
    /* 0x34 */ float scale;
    /* 0x38 */ HuVecF pos;
    /* 0x44 */ HuVecF rot;
    /* 0x50 */ GXColor color;
    /* 0x54 */ int no;
} W02_EFFDATA; /* size 0x58 */

typedef struct W02Effect_s W02_EFFECT;
typedef void (*W02_EFFHOOK)(HU3D_MODEL *modelP, W02_EFFECT *effP, Mtx *mtx);

struct W02Effect_s {
    /* 0x00 */ s16 mode;
    /* 0x02 */ s16 time;
    /* 0x04 */ u8 unk04[0x1C];
    /* 0x20 */ u8 blendMode;
    /* 0x21 */ u8 attr;
    /* 0x22 */ u8 dispAttr;
    /* 0x23 */ u8 unk23;
    /* 0x24 */ s16 unk24;
    /* 0x26 */ s16 num;
    /* 0x28 */ u32 count;
    /* 0x2C */ u32 prevCounter;
    /* 0x30 */ u32 prevCount;
    /* 0x34 */ u32 dlSize;
    /* 0x38 */ ANIMDATA *anim;
    /* 0x3C */ W02_EFFDATA *data;
    /* 0x40 */ HuVecF *vertex;
    /* 0x44 */ HuVec2f *st;
    /* 0x48 */ void *dl;
    /* 0x4C */ W02_EFFHOOK hook;
    /* 0x50 */ HuVec2f *gridSt;
    /* 0x54 */ HuVecF *basePos;
    /* 0x58 */ HU3D_MODEL *hookMdlP;
}; /* size 0x5C */

#define W02_EFF_ATTR_COUNTER_RESET (1 << 0)
#define W02_EFF_ATTR_COUNTER_UPDATE (1 << 1)
#define W02_EFF_DISPATTR_ZBUF_OFF (1 << 0)
#define W02_EFF_DISPATTR_NOANIM (1 << 1)
#define W02_EFF_DISPATTR_CAMERA_ROT (1 << 2)
#define W02_EFF_DISPATTR_ROT3D (1 << 3)
#define W02_EFF_DISPATTR_ST_DONE (1 << 4)
#define W02_EFF_DISPATTR_CULL_OFF (1 << 5)

/* Parts 2/3: a moving row of spaces (work->row[], 5 of them; part 3's layout) */
typedef struct W02Row_s {
    /* 0x000 */ s32 objId;
    /* 0x004 */ s32 modelId;
    /* 0x008 */ s32 masuNum;
    /* 0x00C */ s32 effNum;
    /* 0x010 */ float len;
    /* 0x014 */ float ofs; /* distance moved, 0 to len */
    /* 0x018 */ HuVecF start;
    /* 0x024 */ HuVecF end;
    /* 0x030 */ HuVecF endPos; /* where a rider gets off */
    /* 0x03C */ HuVecF pos[32];
    /* 0x1BC */ s32 masuId[32];
    /* 0x23C */ s32 type[32];
} W02_ROW; /* size 0x2BC */

/* Parts 5, 6: work->fly (32) and work->coin, fn_1_10D20 sets one up */
typedef struct W02Fly_s {
    /* 0x00 */ s32 objId;
    /* 0x04 */ s32 no;
    /* 0x08 */ s32 time;
    /* 0x0C */ s32 maxTime;
    /* 0x10 */ s32 delay;
    /* 0x14 */ s32 trailF;
    /* 0x18 */ s32 activeF;
    /* 0x1C */ HuVecF pos;
    /* 0x28 */ HuVecF prevPos;
    /* 0x34 */ HuVecF rot;
    /* 0x40 */ HuVecF hist[4];
    /* 0x70 */ HuVecF start;
    /* 0x7C */ HuVecF ctrl;
    /* 0x88 */ HuVecF end;
    /* 0x94 */ float angle;
    /* 0x98 */ float angleAccel;
    /* 0x9C */ float swayScale;
    /* 0xA0 */ float radius;
    /* 0xA4 */ float angleSpeed;
} W02_FLY; /* size 0xA8 */

/* Part 6: one particle of the REL particle model (fn_1_15E30), 0x58 each */
typedef struct W02ParticleData_s {
    /* 0x00 */ s16 alphaMax;
    /* 0x02 */ s16 alphaSpeed;
    /* 0x04 */ u8 unk04[0x30];
    /* 0x34 */ float scale;
    /* 0x38 */ HuVecF pos;
    /* 0x44 */ HuVecF rot;
    /* 0x50 */ GXColor color;
    /* 0x54 */ s32 animNo;
} W02_PARTICLEDATA; /* size 0x58 */

/* Part 6: Hu3DData[fn_1_15E30 model].hookData (part 7 owns the full layout) */
typedef struct W02Particle_s {
    /* 0x00 */ u8 unk00[0x22];
    /* 0x22 */ u8 attr;
    /* 0x23 */ u8 unk23[0x19];
    /* 0x3C */ W02_PARTICLEDATA *data;
} W02_PARTICLE;

/* Part 6: obj->data of fn_1_12AC8 / fn_1_12CB8 (a player blown back and returned) */
typedef struct W02Blow_s {
    /* 0x00 */ s32 playerNo;
    /* 0x04 */ s32 masuId;
    /* 0x08 */ s32 mode;
    /* 0x0C */ s32 time;
    /* 0x10 */ s32 maxTime;
    /* 0x14 */ float dist;
    /* 0x18 */ HuVecF start;
    /* 0x24 */ HuVecF end;
    /* 0x30 */ s32 motId[3];
} W02_BLOW; /* size 0x3C */

/* Part 3: fn_1_7A4C's jump (an OMOBJ's data) */
typedef struct W02Jump_s {
    /* 0x00 */ s32 playerNo;
    /* 0x04 */ s32 masuId;
    /* 0x08 */ s32 time;
    /* 0x0C */ s32 maxTime;
    /* 0x10 */ float rotY;
    /* 0x14 */ float height;
    /* 0x18 */ s32 noSpinF;
    /* 0x1C */ HuVecF start;
    /* 0x28 */ HuVecF end;
} W02_JUMP; /* size 0x34 */

/* Part 3: fn_1_838C's 64 coins (lbl_1_bss_10's data) */
typedef struct W02Coin_s {
    /* 0x00 */ s32 activeF;
    /* 0x04 */ s32 coinId;
    /* 0x08 */ s32 mode;
    /* 0x0C */ s32 time;
    /* 0x10 */ s32 maxTime;
    /* 0x14 */ s32 playerNo;
    /* 0x18 */ float rotSpeed;
    /* 0x1C */ HuVecF pos;
    /* 0x28 */ HuVecF rot;
    /* 0x34 */ HuVecF vel;
    /* 0x40 */ HuVecF start;
    /* 0x4C */ HuVecF end;
} W02_COIN; /* size 0x58 */

/* lbl_1_bss_8: the board's work block (HuMemDirectMallocNum 0x1384, cleared). Fields are named
   by offset until their part names them; 0x3D8..0x1184 are five 0x2BC blocks. */
typedef struct W02Work_s {
    /* 0x0000 */ s32 mapObjId; /* MBOBJID, the rotating map (part 2) */
    /* 0x0004 */ s32 mapObjId2; /* MBOBJID (part 2) */
    /* 0x0008 */ s32 hookMasuNum;
    /* 0x000C */ s32 rotateF; /* fn_1_4020 running */
    /* 0x0010 */ W02_HOOKOBJ hook[14];
    /* 0x0358 */ W02_HOOKMASU hookMasu[32];
    /* 0x03D8 */ W02_ROW row[5];
    /* 0x1184 */ s32 unk1184;
    /* 0x1188 */ s32 unk1188;
    /* 0x118C */ s32 effModelId[4]; /* part 3 (fn_1_762C) */
    /* 0x119C */ s32 coinNum; /* coins row 3 pays out (part 2) */
    /* 0x11A0 */ W02_ITEM11A0 unk11A0[3];
    /* 0x11C4 */ s32 unk11C4; /* unk11A0 count */
    /* 0x11C8 */ s32 unk11C8;
    /* 0x11CC */ s32 unk11CC;
    /* 0x11D0 */ s32 unk11D0;
    /* 0x11D4 */ s32 unk11D4;
    /* 0x11D8 */ s32 unk11D8;
    /* 0x11DC */ s32 unk11DC[3]; /* MBOBJID, indexed (part 4) */
    /* 0x11E8 */ s32 unk11E8; /* MBOBJID */
    /* 0x11EC */ s32 unk11EC; /* playerNo whose materials are saved */
    /* 0x11F0 */ HSF_MATERIAL *unk11F0;
    /* 0x11F4 */ HSF_PALETTE *unk11F4;
    /* 0x11F8 */ u32 *unk11F8;
    /* 0x11FC */ s32 unk11FC[5]; /* MBOBJID; [0..2] are indexed in fn_1_B570 */
    /* 0x1210 */ s32 unk1210;
    /* 0x1214 */ OMOBJ *unk1214;
    /* 0x1218 */ W02_FX1218 *unk1218; /* [64] */
    /* 0x121C */ s32 unk121C;
    /* 0x1220 */ s32 unk1220;
    /* 0x1224 */ s32 unk1224;
    /* 0x1228 */ s32 unk1228;
    /* 0x122C */ s32 unk122C;
    /* 0x1230 */ s32 unk1230;
    /* 0x1234 */ s32 unk1234;
    /* 0x1238 */ s32 unk1238;
    /* 0x123C */ s32 unk123C;
    /* 0x1240 */ s32 unk1240;
    /* 0x1244 */ s32 unk1244;
    /* 0x1248 */ s32 unk1248;
    /* 0x124C */ s32 unk124C;
    /* 0x1250 */ s32 unk1250;
    /* 0x1254 */ HuVecF unk1254; /* fly start (part 6: fn_1_112B4) */
    /* 0x1260 */ HuVecF unk1260; /* fly end */
    /* 0x126C */ OMOBJ *flyObj; /* part 6: 32 flying objects */
    /* 0x1270 */ W02_FLY *fly;
    /* 0x1274 */ BOOL flyInitF;
    /* 0x1278 */ OMOBJ *coinObj; /* part 6: 32 flying coins */
    /* 0x127C */ W02_FLY *coin;
    /* 0x1280 */ BOOL coinInitF;
    /* 0x1284 */ s32 unk1284;
    /* 0x1288 */ s32 unk1288;
    /* 0x128C */ s32 unk128C;
    /* 0x1290 */ OMOBJ *unk1290; /* part 6: 256 particle trails */
    /* 0x1294 */ W02_FLY *unk1294;
    /* 0x1298 */ ANIMDATA *unk1298;
    /* 0x129C */ s32 unk129C; /* HU3D_MODELID */
    /* 0x12A0 */ float unk12A0;
    /* 0x12A4 */ s32 unk12A4; /* MBOBJID (part 6: fn_1_135B0) */
    /* 0x12A8 */ s32 unk12A8; /* MBOBJID, hooked to unk12A4's "cpmac" */
    /* 0x12AC */ s32 unk12AC;
    /* 0x12B0 */ s32 unk12B0;
    /* 0x12B4 */ W02_STARTHROW *unk12B4; /* &W02_STARTHROW[unk12B0] (part 7) */
    /* 0x12B8 */ s32 unk12B8;
    /* 0x12BC */ s32 unk12BC[3];
    /* 0x12C8 */ s32 unk12C8;
    /* 0x12CC */ s32 unk12CC;
    /* 0x12D0 */ s32 unk12D0;
    /* 0x12D4 */ s32 unk12D4[5];
    /* 0x12E8 */ float unk12E8[5];
    /* 0x12FC */ float unk12FC[5];
    /* 0x1310 */ float unk1310[5];
    /* 0x1324 */ float unk1324;
    /* 0x1328 */ HuVecF unk1328[4];
    /* 0x1358 */ s32 unk1358[4];
    /* 0x1368 */ s32 unk1368[4];
    /* 0x1378 */ s32 unk1378;
    /* 0x137C */ s32 unk137C;
    /* 0x1380 */ s32 unk1380;
} W02_WORK; /* size 0x1384 */

/* .bss (definitions in w02.c HEAD) */
extern OMOBJ *lbl_1_bss_0;
extern W02_BOARDWORK *lbl_1_bss_4;
extern W02_WORK *lbl_1_bss_8;
extern OMOBJ *lbl_1_bss_C;
extern OMOBJ *lbl_1_bss_10;
extern s16 lbl_1_bss_14;
extern HUPROCESS *lbl_1_bss_18[5];
extern s32 lbl_1_bss_2C[4];
extern s32 lbl_1_bss_3C[4];
extern OMOBJ *lbl_1_bss_4C[4];
extern MBOBJID lbl_1_bss_5C;

/* Part 1 */
void ObjectSetup(void);
void fn_1_F4(void);
void fn_1_1B70(void);
void fn_1_1BD8(OMOBJ *obj);
void fn_1_30F4(void);
void fn_1_312C(int mapObjId);
void fn_1_31D8(void);

/* Parts 2-7 (from their committed definitions; fn_1_10D20 and fn_1_112B4 take part 5/6 types
   and are declared in those parts) */
void fn_1_3754(void);
void fn_1_37C0(void);
void fn_1_3878(void);
int fn_1_387C(int playerNo, s16 masuId);
int fn_1_39E4(void);
int fn_1_39EC(int playerNo, s16 masuId);
int fn_1_39F4(int playerNo, s16 masuId);
int fn_1_3AF4(s16 masuId, u32 mAttr, s16 *linkTbl, int hookF);
void fn_1_3AFC(int playerNo);
void fn_1_3B44(BOOL startF);
void fn_1_3CC8(void);
void fn_1_3FB8(void);
void fn_1_4020(void);
int fn_1_4470(void);
void fn_1_4494(void);
void fn_1_45A4(void);
int fn_1_46D0(int masuId);
void fn_1_471C(void);
void fn_1_4FB0(void);
void fn_1_544C(void);
void fn_1_58E8(void);
void fn_1_5D6C(void);
void fn_1_6378(void);
void fn_1_6CA0(void);
void fn_1_6CFC(int no);
void fn_1_6D68(void);
BOOL fn_1_6DCC(void);
void fn_1_6E28(int no, int *masuTbl, BOOL effF);
void fn_1_71B4(int no);
void fn_1_7280(int no);
void fn_1_7418(OMOBJ *obj);
void fn_1_7548(int no);
void fn_1_762C(void);
void fn_1_774C(OMOBJ *obj);
void fn_1_7814(void);
int fn_1_786C(int *playerTbl, u32 mAttr);
void fn_1_7A4C(int playerNo, int masuId);
void fn_1_7FD4(OMOBJ *obj);
BOOL fn_1_8338(void);
void fn_1_838C(void);
void fn_1_8440(OMOBJ *obj);
void fn_1_8738(void);
int fn_1_874C(void);
void fn_1_87D0(HuVecF *pos, HuVecF *vel, int playerNo, int maxTime);
void fn_1_89A8(void);
int fn_1_A4B4(int no);
int fn_1_A51C(int no);
void fn_1_A554(int playerNo);
void fn_1_A7BC(int playerNo);
void fn_1_A914(void);
void fn_1_AA04(int no);
void fn_1_AB78(int no);
void fn_1_AC34(int no);
void fn_1_ACF4(int no);
void fn_1_AD84(void);
void fn_1_B11C(int playerNo);
void fn_1_B334(int playerNo);
void fn_1_B570(int playerNo, int mode, int arg);
void fn_1_D410(void);
int fn_1_D4D0(HuVecF *start, HuVecF *end);
void fn_1_D8EC(OMOBJ *obj);
int fn_1_DC70(void);
void fn_1_DCF0(void);
void fn_1_DD5C(void);
void fn_1_E074(int playerNo);
void fn_1_FEB4(HuVecF *a, HuVecF *b);
void fn_1_FF6C(HuVecF *pos);
void fn_1_10034(OMOBJ *obj);
void fn_1_100A8(int playerNo, int time, int otherNo);
void fn_1_10954(void);
void fn_1_10D20(W02_FLY *fly, HuVecF *pos, float time, float scale);
int fn_1_10AC0(HuVecF *pos, int type);
void fn_1_1119C(OMOBJ *obj);
int fn_1_117E8(void);
void fn_1_112B4(W02_FLY *fly);
void fn_1_11868(void);
void fn_1_11904(void);
void fn_1_11A54(OMOBJ *obj);
void fn_1_12030(void);
void fn_1_120B4(HuVecF *pos, BOOL delayF);
void fn_1_125C0(void);
int fn_1_126AC(HuVecF *pos, BOOL delayF);
void fn_1_128A8(OMOBJ *obj);
int fn_1_129C0(void);
void fn_1_12A2C(void);
OMOBJ *fn_1_12AC8(int playerNo, HuVecF *pos);
void fn_1_12CB8(OMOBJ *obj);
void fn_1_135B0(void);
void fn_1_13708(int playerNo, int masuId);
void fn_1_14F9C(OMOBJ *obj);
void fn_1_150F0(OMOBJ *obj);
void fn_1_154E8(void);
void fn_1_1557C(void);
void fn_1_1560C(void);
void fn_1_15794(void);
void fn_1_159FC(int masuId);
int fn_1_15DE4(int masuId);
HU3D_MODELID fn_1_15E30(ANIMDATA *anim, s16 num);
void fn_1_16300(HU3D_MODEL *modelP, Mtx *mtx);
void fn_1_16E44(HU3D_MODELID modelId, HuVecF *basePos, HuVec2f *gridSt);
void fn_1_16E84(HU3D_MODELID modelId, int w, int h, BOOL flipF);
void fn_1_172E8(HU3D_MODELID modelId);
void fn_1_1735C(void);
void fn_1_17474(OMOBJ *obj);
void fn_1_17688(void);
int fn_1_1769C(void);
int fn_1_176E4(HuVecF pos, HuVecF vel, float scale, float rotSpeed, float animSpeed, GXColor color);
void fn_1_17894(HuVecF *pos, HuVecF *rot, int num);

#endif
