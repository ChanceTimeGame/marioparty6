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

/* lbl_1_bss_8: the board's work block (HuMemDirectMallocNum 0x1384, cleared). Fields are named
   by offset until their part names them; 0x3D8..0x1184 are five 0x2BC blocks. */
typedef struct W02Work_s {
    /* 0x0000 */ s32 unk0;
    /* 0x0004 */ s32 unk4;
    /* 0x0008 */ s32 unk8;
    /* 0x000C */ s32 unkC;
    /* 0x0010 */ u8 unk10[0x348];
    /* 0x0358 */ u8 unk358[0x80];
    /* 0x03D8 */ u8 unk3D8[5][0x2BC];
    /* 0x1184 */ s32 unk1184;
    /* 0x1188 */ s32 unk1188[5];
    /* 0x119C */ s32 unk119C;
    /* 0x11A0 */ u8 unk11A0[0x24];
    /* 0x11C4 */ s32 unk11C4;
    /* 0x11C8 */ s32 unk11C8;
    /* 0x11CC */ s32 unk11CC;
    /* 0x11D0 */ s32 unk11D0;
    /* 0x11D4 */ s32 unk11D4;
    /* 0x11D8 */ s32 unk11D8;
    /* 0x11DC */ s32 unk11DC;
    /* 0x11E0 */ s32 unk11E0;
    /* 0x11E4 */ s32 unk11E4;
    /* 0x11E8 */ s32 unk11E8;
    /* 0x11EC */ s32 unk11EC;
    /* 0x11F0 */ s32 unk11F0;
    /* 0x11F4 */ s32 unk11F4;
    /* 0x11F8 */ s32 unk11F8;
    /* 0x11FC */ s32 unk11FC;
    /* 0x1200 */ s32 unk1200;
    /* 0x1204 */ s32 unk1204;
    /* 0x1208 */ s32 unk1208;
    /* 0x120C */ s32 unk120C;
    /* 0x1210 */ s32 unk1210;
    /* 0x1214 */ s32 unk1214;
    /* 0x1218 */ s32 unk1218;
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
    /* 0x1254 */ s32 unk1254;
    /* 0x1258 */ float unk1258;
    /* 0x125C */ s32 unk125C;
    /* 0x1260 */ s32 unk1260;
    /* 0x1264 */ float unk1264;
    /* 0x1268 */ s32 unk1268;
    /* 0x126C */ s32 unk126C;
    /* 0x1270 */ s32 unk1270;
    /* 0x1274 */ s32 unk1274;
    /* 0x1278 */ s32 unk1278;
    /* 0x127C */ s32 unk127C;
    /* 0x1280 */ s32 unk1280;
    /* 0x1284 */ s32 unk1284;
    /* 0x1288 */ s32 unk1288;
    /* 0x128C */ s32 unk128C;
    /* 0x1290 */ s32 unk1290;
    /* 0x1294 */ s32 unk1294;
    /* 0x1298 */ ANIMDATA *unk1298;
    /* 0x129C */ s32 unk129C;
    /* 0x12A0 */ float unk12A0;
    /* 0x12A4 */ s32 unk12A4;
    /* 0x12A8 */ s32 unk12A8;
    /* 0x12AC */ s32 unk12AC;
    /* 0x12B0 */ s32 unk12B0;
    /* 0x12B4 */ s32 unk12B4;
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
extern void *lbl_1_bss_18[5];
extern s32 lbl_1_bss_2C[4];
extern s32 lbl_1_bss_3C[4];
extern s32 lbl_1_bss_4C[4];
extern MBOBJID lbl_1_bss_5C;

/* Part 1 */
void ObjectSetup(void);
void fn_1_F4(void);
void fn_1_1B70(void);
void fn_1_1BD8(OMOBJ *obj);
void fn_1_30F4(void);
void fn_1_312C();
void fn_1_31D8(void);

/* Called from part 1; their parts own the definitions (signatures to confirm) */
int fn_1_3754(void);
void fn_1_37C0(void);
void fn_1_3878(void);
void fn_1_3CC8(void);
void fn_1_471C(void);
void fn_1_89A8(void);
void fn_1_AD84(void);
void fn_1_DD5C(void);
void fn_1_135B0(void);
void fn_1_154E8(void);
void fn_1_159FC(int arg0);

#endif
