#ifndef _REL_W05DLL_H
#define _REL_W05DLL_H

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
#include "game/board/telop.h"
#include "datadir_enum.h"

/* Every model/motion/data number of this board goes through mbBoardDataNumGet, then a w05
   (day) or w05n (night) number is moved to the current time's directory. */
static inline int W05DataNumGet(int dataNum)
{
    int dir;

    dataNum = mbBoardDataNumGet(dataNum);
    dir = dataNum & 0xFFFF0000;
    if (dir != DATA_w05 && dir != DATA_w05n) {
        return dataNum;
    }
    dataNum &= 0xFFFF;
    if (GwSystem.curTime == 0) {
        dataNum |= DATA_w05;
    } else {
        dataNum |= DATA_w05n;
    }
    return dataNum;
}

#define W05_DATANUM(file) W05DataNumGet(DATANUM(DATA_w05, (file)))

/* GWTeamGet must be an inline function (a macro adds a clrlwi) */
static inline BOOL GWTeamGet(void)
{
    return GwSystem.tagF;
}

/* lbl_1_bss_4: &GwSystem.boardWork */
typedef struct W05BoardWork_s {
    /* 0x00 */ u8 state; /* fn_1_2324 switches on it; cleared on a new save */
} W05_BOARDWORK;

/* part 5: a player on the raft (W05_WORK.unkEC, 0x84 bytes) */
typedef struct W05_RAFTPLAYER_s {
    /* 0x00 */ s32 playerNo;
    /* 0x04 */ s32 mode;
    /* 0x08 */ s32 unk08;
    /* 0x0C */ s32 unk0C;
    /* 0x10 */ s32 unk10;
    /* 0x14 */ s32 stkX;
    /* 0x18 */ s32 stkY;
    /* 0x1C */ s32 btn;
    /* 0x20 */ s32 btnDown;
    /* 0x24 */ float dir;
    /* 0x28 */ float speed[8];
    /* 0x48 */ s32 speedNo;
    /* 0x4C */ HuVecF pos;
    /* 0x58 */ HuVecF vel;
    /* 0x64 */ HuVecF rot;
    /* 0x70 */ s32 unk70, unk74, unk78, unk7C, unk80;
} W05_RAFTPLAYER; /* size 0x84 */

/* part 6: the thrower walking between W05_WORK.shipPos (W05_WORK.unkF0, fn_1_10A18, fn_1_10B90) */
typedef struct W05Mover_s {
    /* 0x00 */ s32 objId;
    /* 0x04 */ s32 mode;
    /* 0x08 */ s32 time;
    /* 0x0C */ s32 maxTime;
    /* 0x10 */ s32 posNo;
    /* 0x14 */ s32 nextPosNo;
    /* 0x18 */ float rotStart;
    /* 0x1C */ float rotEnd;
    /* 0x20 */ s32 throwTime;
    /* 0x24 */ HuVecF pos;
    /* 0x30 */ HuVecF vel;
    /* 0x3C */ HuVecF rot;
    /* 0x48 */ HuVecF target;
} W05_MOVER; /* size 0x54 */

/* part 6: a thrown item, 32 of them (W05_WORK.unkF4, fn_1_11538, fn_1_115CC, fn_1_122DC, fn_1_12720) */
typedef struct W05Item_s {
    /* 0x00 */ s32 objId; /* -1: free */
    /* 0x04 */ s32 mode;
    /* 0x08 */ s32 type; /* lbl_1_data_50 index */
    /* 0x0C */ s32 time;
    /* 0x10 */ s32 maxTime;
    /* 0x14 */ s32 waitTime;
    /* 0x18 */ s32 blinkTime;
    /* 0x1C */ float gravity;
    /* 0x20 */ HuVecF pos;
    /* 0x2C */ HuVecF vel;
    /* 0x38 */ HuVecF rot;
    /* 0x44 */ HuVecF target;
} W05_ITEM; /* size 0x50 */

/* lbl_1_bss_C's work (fn_1_19460: 0x14): two particle models, normal and additive */
typedef struct W05SplashWork_s {
    /* 0x00 */ int modelId[2]; /* int: the s16 result is stored with stw */
    /* 0x08 */ int num[2];
    /* 0x10 */ ANIMDATA *anim;
} W05_SPLASHWORK;

/* fn_1_1698C: one per water vertex */
typedef struct W05Wave_s {
    /* 0x00 */ HuVecF angle;
    /* 0x0C */ HuVecF amp;
    /* 0x18 */ HuVecF speed;
    /* 0x24 */ HuVecF base;
} W05_WAVE; /* size 0x30 */

/* lbl_1_bss_8: the board's work (0x2CC bytes, fn_1_F4 mallocs and clears it). Fields named
   unkXX are typed from the asm's access widths only (s32 unless only float accesses were seen):
   each part renames/retypes the ones it owns and tells part 1. */
typedef struct W05Work_s {
    /* 0x000 */ s32 obj0;
    /* 0x004 */ s32 unk4;
    /* 0x008 */ s32 unk8;
    /* 0x00C */ s32 unkC;
    /* 0x010 */ s32 unk10;
    /* 0x014 */ s32 unk14;
    /* 0x018 */ s32 unk18;
    /* 0x01C */ s32 unk1C;
    /* 0x020 */ s32 masuObj[2]; /* fn_1_F4: per MAttr 1 masu */
    /* 0x028 */ s32 masuId[2];
    /* 0x030 */ s32 masuObj2[2];
    /* 0x038 */ s32 unk38;
    /* 0x03C */ s32 unk3C;
    /* 0x040 */ s32 unk40;
    /* 0x044 */ s32 unk44;
    /* 0x048 */ s32 unk48;
    /* 0x04C */ s32 unk4C;
    /* 0x050 */ s32 unk50;
    /* 0x054 */ s32 unk54;
    /* 0x058 */ s32 unk58;
    /* 0x05C */ s32 unk5C;
    /* 0x060 */ s32 unk60;
    /* 0x064 */ s32 unk64;
    /* 0x068 */ s32 unk68;
    /* 0x06C */ s32 unk6C;
    /* 0x070 */ s32 unk70;
    /* 0x074 */ float unk74;
    /* 0x078 */ float unk78;
    /* 0x07C */ float unk7C;
    /* 0x080 */ s32 unk80;
    /* 0x084 */ s32 unk84;
    /* 0x088 */ s32 unk88;
    /* 0x08C */ HuVecF shipPos[4]; /* fn_1_F4: from the "ukyasihook" matrices */
    /* 0x0BC */ HuVecF unkBC; /* part 5: the raft centre */
    /* 0x0C8 */ HuVecF unkC8; /* part 5: the raft's ends */
    /* 0x0D4 */ HuVecF unkD4;
    /* 0x0E0 */ float unkE0;
    /* 0x0E4 */ float unkE4;
    /* 0x0E8 */ float unkE8;
    /* 0x0EC */ struct W05_RAFTPLAYER_s *unkEC; /* part 5 */
    /* 0x0F0 */ W05_MOVER *unkF0; /* part 6 */
    /* 0x0F4 */ W05_ITEM *unkF4; /* part 6: [32] */
    /* 0x0F8 */ s32 unkF8;
    /* 0x0FC */ s32 nightObj[3];
    /* 0x108 */ HuVecF lightPos; /* fn_1_1DBC: the light's position */
    /* 0x114 */ HuVecF lightDir; /* fn_1_1DBC: rotated into the light's direction */
    /* 0x120 */ s32 lightId; /* -1: none */
    /* 0x124 */ HuVecF lightRot; /* fn_1_1DBC: chases lightRotEnd */
    /* 0x130 */ HuVecF lightRotEnd; /* fn_1_20C0 */
    /* 0x13C */ s32 lightTime;
    /* 0x140 */ s32 lightMaxTime;
    /* 0x144 */ s32 lightMoveF;
    /* 0x148 */ float unk148;
    /* 0x14C */ s32 unk14C;
    /* 0x150 */ s32 unk150;
    /* 0x154 */ s32 unk154;
    /* 0x158 */ s32 unk158;
    /* 0x15C */ s32 unk15C;
    /* 0x160 */ HuVecF unk160; /* fn_1_15558: unk48's position */
    /* 0x16C */ HuVecF unk16C; /* fn_1_15558: unk4C's position */
    /* 0x178 */ s32 unk178;
    /* 0x17C */ s32 unk17C;
    /* 0x180 */ s32 unk180;
    /* 0x184 */ s32 unk184;
    /* 0x188 */ s32 unk188;
    /* 0x18C */ s32 unk18C;
    /* 0x190 */ s32 unk190;
    /* 0x194 */ s32 unk194;
    /* 0x198 */ s32 unk198[2]; /* the two ship objects (parts 2, 3) */
    /* 0x1A0 */ s32 unk1A0;
    /* 0x1A4 */ s32 unk1A4;
    /* 0x1A8 */ s32 unk1A8;
    /* 0x1AC */ s32 unk1AC;
    /* 0x1B0 */ s32 unk1B0;
    /* 0x1B4 */ float unk1B4;
    /* 0x1B8 */ float unk1B8;
    /* 0x1BC */ float unk1BC;
    /* 0x1C0 */ float unk1C0;
    /* 0x1C4 */ float unk1C4;
    /* 0x1C8 */ float unk1C8;
    /* 0x1CC */ float unk1CC;
    /* 0x1D0 */ float unk1D0;
    /* 0x1D4 */ float unk1D4;
    /* 0x1D8 */ float unk1D8;
    /* 0x1DC */ float unk1DC;
    /* 0x1E0 */ float unk1E0;
    /* 0x1E4 */ s32 unk1E4;
    /* 0x1E8 */ s32 unk1E8;
    /* 0x1EC */ s32 unk1EC;
    /* 0x1F0 */ s32 unk1F0;
    /* 0x1F4 */ s32 unk1F4;
    /* 0x1F8 */ s32 unk1F8;
    /* 0x1FC */ s32 unk1FC;
    /* 0x200 */ s32 unk200;
    /* 0x204 */ s32 unk204;
    /* 0x208 */ s32 unk208;
    /* 0x20C */ s32 unk20C;
    /* 0x210 */ s32 unk210[5]; /* fn_1_15C98: an object per 0x2000 masu */
    /* 0x224 */ s32 unk224[5]; /* fn_1_15C98: hooked on unk210[i] ("punchhook") */
    /* 0x238 */ s32 unk238[5]; /* fn_1_15C98: that masu's id */
    /* 0x24C */ s32 unk24C;
    /* 0x250 */ s32 unk250;
    /* 0x254 */ s32 unk254;
    /* 0x258 */ void *waterDl; /* fn_1_1698C: the water mesh's display list */
    /* 0x25C */ u32 waterDlSize;
    /* 0x260 */ HuVec2f *waterSt; /* per vertex, tex 0 */
    /* 0x264 */ ANIMDATA *waterAnim;
    /* 0x268 */ HuVec2f *waterStBase; /* per vertex, tex 1 before the scroll */
    /* 0x26C */ HuVec2f *waterStScroll; /* per vertex, tex 1 */
    /* 0x270 */ ANIMDATA *waterIndAnim;
    /* 0x274 */ GXColor *waterColor; /* per vertex */
    /* 0x278 */ HuVecF *waterVtx; /* per vertex */
    /* 0x27C */ s32 waterVtxNum;
    /* 0x280 */ float unk280;
    /* 0x284 */ float unk284;
    /* 0x288 */ s32 unk288;
    /* 0x28C */ s32 unk28C;
    /* 0x290 */ float unk290;
    /* 0x294 */ float unk294;
    /* 0x298 */ float unk298;
    /* 0x29C */ float unk29C;
    /* 0x2A0 */ float unk2A0;
    /* 0x2A4 */ float unk2A4;
    /* 0x2A8 */ float unk2A8;
    /* 0x2AC */ float unk2AC;
    /* 0x2B0 */ float unk2B0;
    /* 0x2B4 */ float unk2B4;
    /* 0x2B8 */ W05_WAVE *wave; /* per vertex */
    /* 0x2BC */ s32 unk2BC;
    /* 0x2C0 */ s32 unk2C0;
    /* 0x2C4 */ s32 unk2C4;
    /* 0x2C8 */ s32 unk2C8;
} W05_WORK; /* size 0x2CC */

/* .bss (definitions in w05.c HEAD) */
extern OMOBJ *lbl_1_bss_0; /* fn_1_1DBC's object */
extern W05_BOARDWORK *lbl_1_bss_4;
extern W05_WORK *lbl_1_bss_8;
extern OMOBJ *lbl_1_bss_C; /* fn_1_19460.. */
extern OMOBJ *lbl_1_bss_10; /* fn_1_1D82C.. */
extern OMOBJ *lbl_1_bss_14; /* fn_1_1EAF4.. */
extern MBOBJID lbl_1_bss_18; /* the map object */

/* .data defined in HEAD that later parts use */
extern char *lbl_1_data_40[2][2]; /* "shiphook1".."shiphook4" (fn_1_3308) */
extern int lbl_1_data_50[3]; /* data numbers (fn_1_F4, fn_1_12360) */

/* Part 1 */
void ObjectSetup(void);
void fn_1_F4(void);
void fn_1_1D50(void);
void fn_1_1DBC(OMOBJ *obj);
void fn_1_1FB8(void);
void fn_1_2010(void);
void fn_1_2094(void);
void fn_1_20C0(float x, float y, float z, int time);
int fn_1_20F8(int playerNo, s16 masuId);
void fn_1_21D8(int playerNo);
int fn_1_2228(void);
int fn_1_2230(int playerNo, s16 masuId);
int fn_1_2238(int playerNo, s16 masuId);
int fn_1_231C(s16 masuId, u32 mAttr, s16 *linkTbl, int hookF);
void fn_1_2324(BOOL startF);
void fn_1_246C(BOOL startF);
void fn_1_24C4(void);
void fn_1_285C(void);
int fn_1_28C8(int playerNo, int linkNum, s16 *linkTbl, BOOL partyF);
void fn_1_2B50(void);

/* Parts 2-10 (from part 1's calls; each part corrects its own) */
void fn_1_2B54(void);
void fn_1_3308(int no);
void fn_1_3540(void);
void fn_1_35F0(BOOL fadeF, BOOL specialF, BOOL messF);
void fn_1_42B4(int playerNo);
void fn_1_433C(int playerNo);
void fn_1_5900(int playerNo);
void fn_1_76A4(int no, HuVecF *a, HuVecF *b, Mtx mtx);
void fn_1_7AF8(int no, HuVecF *a, HuVecF *b, Mtx mtx);
void fn_1_80AC(int arg0, int arg1);
void fn_1_80D4(int arg0, int arg1);
void fn_1_80FC(int arg0, int arg1);
void fn_1_8124(int arg0, int arg1);
void fn_1_8FC0(int playerNo, int masuId);
void fn_1_9528(int playerNo, int masuId);
void fn_1_E4A0(int playerNo, int masuId);
void fn_1_F5C4(int playerNo);
int fn_1_F87C(int time);
void fn_1_101F8(void);
void fn_1_1024C(void);
void fn_1_10A18(int objId); /* retail passes the id with no extsh */
int fn_1_10B90(int time);
void fn_1_114E4(void);
void fn_1_11538(void);
int fn_1_115CC(int time);
void fn_1_12288(void);
void fn_1_12D20(int playerNo, int masuId);
void fn_1_13C3C(int playerNo, int masuId);
void fn_1_15C98(void);
void fn_1_160E4(int playerNo, int masuId);
void fn_1_1698C(void);
void fn_1_19460(void);
void fn_1_197F8(void);
/* floats before the by-value colour, or CW evaluates the args in the wrong order */
void fn_1_19864(HuVecF *pos, HuVecF *vel, float scale, float rotSpeed, float speed, GXColor color, int time, int type);
void fn_1_19A90(HuVecF *pos, float scale);
void fn_1_1D82C(void);
void fn_1_1EAF4(void);


/* part 3 */
void fn_1_757C(int no);
void fn_1_7610(int no);
void fn_1_814C(OMOBJ *obj);
void fn_1_8670(OMOBJ *obj);
void fn_1_8A2C(HuVecF *target, int maxTime);
void fn_1_8B58(OMOBJ *obj);
/* part 4 */
void fn_1_94B4(void);
void fn_1_94E0(BOOL inF);
void fn_1_B078(HuVecF *pos, HuVecF *rot, Mtx mtx);
void fn_1_B304(OMOBJ *obj);
void fn_1_BB68(int num, float scale, BOOL flag);
void fn_1_C398(int playerNo);
void fn_1_D390(int playerNo, int masuId, int motNo, int seNo, HuVecF *ofs);
/* part 6 */
void fn_1_122DC(int type, HuVecF *pos, float dirX, float t);
int fn_1_12720(int itemNo);
void fn_1_15558(OMOBJ *obj);
/* part 8 */
void fn_1_1761C(HU3D_MODEL *modelP, Mtx *mtx);
void fn_1_17A84(HU3D_MODEL *modelP, Mtx *mtx);
void fn_1_1964C(OMOBJ *obj);
int fn_1_1980C(void);
void fn_1_1A13C(void);
void fn_1_1C0AC(void);

/* part 10 (fn_1_1D82C..fn_1_1F9B0): its particle works and prototypes */
/* lbl_1_bss_10: the spark particles (fn_1_1D82C..fn_1_1EA60) */
typedef struct W05SparkWork_s {
    /* 0x00 */ int modelId;
    /* 0x04 */ int num;
    /* 0x08 */ ANIMDATA *anim;
} W05_SPARKWORK; /* size 0xC */

/* lbl_1_bss_14: the explosion particles (fn_1_1EAF4..fn_1_1F9B0) */
typedef struct W05ExplodeWork_s {
    /* 0x00 */ int modelId;
    /* 0x04 */ int num;
    /* 0x08 */ u32 unk08;
    /* 0x0C */ ANIMDATA *anim;
} W05_EXPLODEWORK; /* size 0x10 */

void fn_1_1D95C(OMOBJ *obj);
void fn_1_1DC08(void);
int fn_1_1DC1C(void);
void fn_1_1DC6C(int blendMode);
int fn_1_1DCE4(HuVecF pos, HuVecF vel, float scale, float speed, float rotSpeed, float gravity, GXColor color);
void fn_1_1DF14(HuVecF *pos, HuVecF *rot);
void fn_1_1E3C0(int num);
void fn_1_1E6D0(HuVecF *pos);
void fn_1_1EA60(int no);
void fn_1_1EC00(OMOBJ *obj);
void fn_1_1EE24(void);
int fn_1_1EE38(void);
int fn_1_1EE80(HuVecF pos, HuVecF vel, float scale, float rotSpeed, float fadeSpeed, GXColor color);
void fn_1_1F090(HuVecF *pos, float radius, float height, int num);
void fn_1_1F57C(HuVecF *pos, HuVecF *rot, int num);
void fn_1_1F9B0(HuVecF *pos, int num);

#endif
