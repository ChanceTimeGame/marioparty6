#ifndef _REL_M657DLL_M657_H
#define _REL_M657DLL_M657_H

#include "game/audio.h"
#include "game/charman.h"
#include "game/data.h"
#include "game/flag.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/memory.h"
#include "game/object.h"
#include "game/process.h"
#include "game/seqman.h"
#include "game/wipe.h"
#include "string.h"
#include "dolphin.h"

#include "datadir_enum.h"

/* The minigame's state (lbl_1_bss_0, reached through lbl_1_data_0). */
typedef struct M657Work_s {
    OMOBJMAN *objman; /* 0x00 */
    OMOBJ *camObj[2]; /* 0x04 one camera object per team */
    HU3D_LIGHTID lightId; /* 0x0C */
    s32 state; /* 0x10 fn_1_1090 (finish hook) step */
    s32 streamNo; /* 0x14 */
    s32 timer; /* 0x18 */
    s16 winSide[2]; /* 0x1C */
    s16 result; /* 0x20 0 draw/none, 1 one winner, 2 both */
    s16 winner; /* 0x22 */
} M657WORK; /* size 0x24 */

/* Camera object work (camObj[grp]->data). */
typedef struct M657CamWork_s {
    s32 unk0; /* 0x00 */
    s32 unk4; /* 0x04 */
    s32 cameraBit; /* 0x08 */
    OMOBJ *target; /* 0x0C player object followed */
    HuVecF pos; /* 0x10 */
} M657CAMWORK; /* size 0x1C */

/* Stage object work (lbl_1_bss_28->data). */
typedef struct M657StageWork_s {
    HuVecF pos; /* 0x00 */
    s32 unkC; /* 0x0C */
    u8 unk10[0xC]; /* 0x10 */
    s16 state; /* 0x1C */
    s16 unk1E; /* 0x1E */
} M657STAGEWORK; /* size 0x20 */

/* Player object work (lbl_1_bss_30[grp]->data). */
typedef struct M657PlayerWork_s {
    s16 cameraBit; /* 0x00 */
    s16 playerNo; /* 0x02 */
    s16 grpNo; /* 0x04 team, also the camera/side index */
    s16 charNo; /* 0x06 */
    s16 motNo; /* 0x08 */
    s16 unkA; /* 0x0A */
    HuVecF pos; /* 0x0C */
    HuVecF rot; /* 0x18 */
    u8 unk24[0xC]; /* 0x24 */
    s32 unk30; /* 0x30 */
    u8 unk34[0xC]; /* 0x34 */
    s32 unk40; /* 0x40 */
    u8 unk44[0x8]; /* 0x44 */
    s32 unk4C; /* 0x4C */
    s16 padNo; /* 0x50 */
    s16 unk52; /* 0x52 */
    float unk54; /* 0x54 */
    float unk58; /* 0x58 */
    u8 unk5C[0x20]; /* 0x5C */
    s32 type; /* 0x7C GwPlayerConf type (0 = player) */
    s16 comDif; /* 0x80 */
    u8 unk82[0x16]; /* 0x82 */
} M657PLAYERWORK; /* size 0x98 */

/* Shadow setup (lbl_1_data_134). */
typedef struct M657Shadow_s {
    float fov; /* 0x00 */
    float near; /* 0x04 */
    float far; /* 0x08 */
    HuVecF pos; /* 0x0C */
    HuVecF target; /* 0x18 */
    HuVecF up; /* 0x24 */
    float tpLvl; /* 0x30 */
    u16 size; /* 0x34 */
    GXColor color; /* 0x36 */
} M657SHADOW; /* size 0x3C */

extern M657WORK lbl_1_bss_0;
extern M657WORK *lbl_1_data_0;
extern OMOBJ *lbl_1_bss_28;
extern OMOBJ *lbl_1_bss_30[2];

/* part 1 */
void fn_1_0(void);
void fn_1_6C(void);
void fn_1_70(void);
void fn_1_BC(OMOBJMAN *objman);
void fn_1_258(void);
void fn_1_3EC(void);
void fn_1_3F0(s16 grpNo, OMOBJ *target);
void fn_1_428(OMOBJ *obj);
void fn_1_438(OMOBJ *obj);
void fn_1_5C4(OMOBJ *obj);
void fn_1_5C8(void);
void fn_1_6E0(void);
void ObjectSetup(void);
void fn_1_B10(s16 mode, s16 frameNo);
void fn_1_BD4(s16 mode, s16 frameNo);
void fn_1_C74(s16 mode, s16 frameNo);
void fn_1_CA0(s16 mode, s16 frameNo);
void fn_1_D28(s16 mode, s16 frameNo);
void fn_1_1090(s16 mode, s16 frameNo);
void fn_1_1564(s16 mode, s16 frameNo);
void fn_1_15B8(s16 mode, s16 frameNo);
void fn_1_15BC(s16 mode, s16 frameNo);
void fn_1_15C0(OMOBJMAN *objman);
void fn_1_1658(void);
void fn_1_165C(OMOBJ *obj);
void fn_1_1720(void);
void fn_1_1884(OMOBJ *obj);
void fn_1_19B4(OMOBJ *obj);
void fn_1_1AD4(void);
s32 fn_1_1B20(void);
void fn_1_1B84(OMOBJ *obj);
void fn_1_1F6C(OMOBJ *obj);
void fn_1_2018(OMOBJMAN *objman);
void fn_1_21A8(void);
void fn_1_21CC(OMOBJ *obj);
void fn_1_23F4(OMOBJ *obj);
void fn_1_2694(OMOBJ *obj, s32 flag);
void fn_1_2748(OMOBJ *obj);
void fn_1_2840(OMOBJ *obj, s16 motNo);

/* part 2 (provisional: part 2 fixes these) */
s32 fn_1_2B64(s16 no);
void fn_1_2BE4(s16 no, s32 flag);
void fn_1_2C20(s32 no);
s32 fn_1_2EEC(s16 no);
float *fn_1_2F48(s16 grpNo);
void fn_1_2F90(s16 no, s32 flag);
void fn_1_306C(s16 no, HuVecF pos);
void fn_1_30FC(s16 no);
s32 fn_1_3154(s32 no);
void fn_1_31CC(OMOBJ *obj);
void fn_1_3E1C(OMOBJMAN *objman);
s32 fn_1_3EEC(s32 no);
s32 fn_1_3F2C(void);
void fn_1_3F54(void);
void fn_1_4570(OMOBJMAN *objman);
void fn_1_4E58(OMOBJMAN *objman);
void fn_1_4EE4(s32 no);
void fn_1_5020(void);

#endif
