#ifndef _REL_M659DLL_M659_H
#define _REL_M659DLL_M659_H

#include "game/audio.h"
#include "game/charman.h"
#include "game/data.h"
#include "game/flag.h"
#include "game/frand.h"
#include "game/gamework.h"
#include "game/hsfex.h"
#include "game/hu3d.h"
#include "game/memory.h"
#include "game/object.h"
#include "game/pad.h"
#include "game/process.h"
#include "game/seqman.h"
#include "game/wipe.h"
#include "string.h"
#include "dolphin.h"

#include "datadir_enum.h"

/* The minigame's state (lbl_1_bss_4, reached through lbl_1_data_0). */
typedef struct M659Work_s {
    OMOBJMAN *objman; /* 0x00 */
    OMOBJ *camObj[2]; /* 0x04 one camera object per team */
    HU3D_LIGHTID lightId; /* 0x0C */
    s32 timer; /* 0x10 */
    s32 state; /* 0x14 fn_1_EF8 (finish hook) step */
    s32 streamNo; /* 0x18 */
    s16 winSide[2]; /* 0x1C teams still racing when the time ran out */
    s16 result; /* 0x20 number of winSide entries */
    s16 winner; /* 0x22 */
} M659WORK; /* size 0x24 */

/* Camera object work (camObj[grp]->data). */
typedef struct M659CamWork_s {
    s32 unk0; /* 0x00 */
    s32 unk4; /* 0x04 */
    s32 cameraBit; /* 0x08 */
    OMOBJ *target; /* 0x0C player object followed */
    HuVecF pos; /* 0x10 */
    HuVecF center; /* 0x1C */
} M659CAMWORK; /* size 0x28 */

/* Ship movement (M659PLAYERWORK.ship, at 0x38). */
typedef struct M659Ship_s {
    s32 moveF; /* 0x00 changing lane */
    s16 lane; /* 0x04 0..6 */
    s16 input; /* 0x06 -1 none, 0 left, 1 right */
    s16 inputOld; /* 0x08 */
    HuVecF pos; /* 0x0C */
    HuVecF rot; /* 0x18 */
    HuVecF dir; /* 0x24 flight direction after losing (fn_1_2FE0) */
    s16 state; /* 0x30 */
    s32 endF; /* 0x34 set by the collision hook (fn_1_2578) */
    HuVecF target; /* 0x38 */
    HuVecF unk44; /* 0x44 */
    float angle; /* 0x50 bobbing */
} M659SHIP; /* size 0x54 */

/* Collision entry registered with fn_1_4CA4 (M659PLAYERWORK.coll, M659PART.coll). */
typedef struct M659Coll_s M659COLL;
typedef s32 (*M659COLL_HOOK)(M659COLL *coll, M659COLL *other);
struct M659Coll_s {
    u32 active; /* 0x00 bit 0: collides */
    u32 group; /* 0x04 mask: two entries collide when their groups share a bit */
    u32 unk8; /* 0x08 a hit pushes unk24 (velocity) too */
    s32 unkC; /* 0x0C */
    s32 unk10; /* 0x10 shape, 0 circle (XZ) */
    OMOBJ *obj; /* 0x14 */
    void (*func)(OMOBJ *obj); /* 0x18 called each frame with obj */
    M659COLL_HOOK hook; /* 0x1C called on a hit (unless lbl_1_bss_50) */
    HuVecF *pos; /* 0x20 */
    HuVecF *unk24; /* 0x24 velocity */
    HuVecF unk28; /* 0x28 position restored when pos goes NaN */
    float radius; /* 0x34 */
    float unk38; /* 0x38 push weight */
}; /* size 0x3C */

/* COM route step, one per course row (fn_1_5E9C). */
typedef struct M659ComStep_s {
    HuVecF pos; /* 0x00 */
    s16 lane; /* 0x0C */
    double dist; /* 0x10 */
    s16 wait; /* 0x18 frames before steering */
} M659COMSTEP; /* size 0x20 */

/* COM state (M659PLAYERWORK.com, at 0xA0). */
typedef struct M659PlayerCom_s {
    s32 type; /* 0x00 GwPlayerConf type (0 = player) */
    s16 comDif; /* 0x04 */
    s16 unkA6; /* 0x06 */
    s32 comInputF; /* 0x08 */
    s32 unkAC; /* 0x0C fn_1_5E08 step */
    s32 unkB0; /* 0x10 */
    s16 comInput; /* 0x14 */
    s16 rowNo; /* 0x16 course row the route was last read for */
    M659COMSTEP step[22]; /* 0x18 */
} M659PLAYERCOM; /* size 0x2D8 */

/* Player object work (lbl_1_bss_2C[grp]->data). */
typedef struct M659PlayerWork_s {
    s16 cameraBit; /* 0x00 */
    s16 playerNo; /* 0x02 */
    s16 grpNo; /* 0x04 team */
    s16 charNo; /* 0x06 */
    s16 motNo; /* 0x08 */
    s16 unkA; /* 0x0A */
    s32 unkC; /* 0x0C */
    s32 mode; /* 0x10 objFunc step */
    s32 unk14; /* 0x14 */
    s32 unk18; /* 0x18 fn_1_16A8 */
    HuVecF unk1C; /* 0x1C */
    HuVecF unk28; /* 0x28 */
    s32 seNo; /* 0x34 looping SE (-1 none) */
    M659SHIP ship; /* 0x38 */
    s16 padNo; /* 0x8C */
    s16 unk8E; /* 0x8E */
    float unk90; /* 0x90 */
    float unk94; /* 0x94 */
    u8 unk98[0x8]; /* 0x98 */
    M659PLAYERCOM com; /* 0xA0 */
    M659COLL coll; /* 0x378 */
    u8 unk3B4[0x4]; /* 0x3B4 */
} M659PLAYERWORK; /* size 0x3B8 */

/* One floating part of the course. */
typedef struct M659Part_s {
    /* 0x00 */ HU3D_MODELID mdlId;
    /* 0x04 */ HuVecF pos;
    /* 0x10 */ HuVecF vel;
    /* 0x1C */ HuVecF rot;
    /* 0x28 */ HuVecF rotSpeed;
    /* 0x34 */ M659COLL coll;
    /* 0x70 */ s32 dispF;
    /* 0x74 */ float tpLvl;
} M659_PART; /* size 0x78 */

typedef struct M659Row_s {
    /* 0x00 */ M659_PART *part[7];
    /* 0x1C */ s16 num;
    /* 0x1E */ u16 mask;
} M659_ROW; /* size 0x20 */

/* Course object work (lbl_1_bss_4C->data). */
typedef struct M659StageWork_s {
    /* 0x0000 */ M659_ROW row[22];
    /* 0x02C0 */ M659_PART part[154];
    /* 0x4AF0 */ s32 partNum;
    /* 0x4AF4 */ s16 mode;
    /* 0x4AF8 */ float speed;
    /* 0x4AFC */ s16 rowNo;
    /* 0x4AFE */ s16 rowNo2;
} M659_STAGEWORK; /* size 0x4B00 */

/* Collision registry work (lbl_1_bss_54->data). */
typedef struct M659ColWork_s {
    /* 0x000 */ M659COLL *ent[200];
    /* 0x320 */ M659COLL *box[130];
} M659_COLWORK; /* size 0x528 */

/* Ship object work (lbl_1_bss_58->data). */
typedef struct M659ShipWork_s {
    /* 0x00 */ u8 unk0[0x28];
    /* 0x28 */ HuVecF pos;
    /* 0x34 */ float scale;
    /* 0x38 */ float z;
    /* 0x3C */ float zSpeed;
} M659_SHIPWORK; /* size 0x40 */

typedef struct M659Com_s {
    /* 0x00 */ OMOBJ *obj;
    /* 0x04 */ s32 comF;
    /* 0x08 */ s32 wait;
} M659_COM;

typedef struct M659ComWork_s {
    /* 0x00 */ M659_COM *com[2];
    /* 0x08 */ s16 mode;
    /* 0x0C */ s32 unkC;
    /* 0x10 */ s32 unk10;
} M659_COMWORK; /* size 0x14 */

extern M659WORK *lbl_1_data_0;
extern float lbl_1_data_70[8];
extern HU3D_MODELID lbl_1_bss_28;
extern OMOBJ *lbl_1_bss_2C[4];
extern OMOBJ *lbl_1_bss_4C;
extern HU3D_MODELID lbl_1_bss_3C[8];
extern s32 lbl_1_bss_50;
extern OMOBJ *lbl_1_bss_54;
extern OMOBJ *lbl_1_bss_58;
extern OMOBJ *lbl_1_bss_60;

/* m659.c, player.c */
void fn_1_0(void);
void fn_1_58(void);
void fn_1_5C(void);
void fn_1_A8(void);
void fn_1_254(OMOBJMAN *objman);
void fn_1_3CC(void);
void fn_1_3D0(s16 grpNo, OMOBJ *target);
void fn_1_408(OMOBJ *obj);
void fn_1_48C(OMOBJ *obj);
void fn_1_558(OMOBJ *obj);
void fn_1_55C(void);
void fn_1_65C(void);
void fn_1_660(void);
void ObjectSetup(void);
void fn_1_B2C(s16 mode, s16 frameNo);
void fn_1_BF0(s16 mode, s16 frameNo);
void fn_1_C40(s16 mode, s16 frameNo);
void fn_1_C44(s16 mode, s16 frameNo);
void fn_1_D4C(s16 mode, s16 frameNo);
void fn_1_EF8(s16 mode, s16 frameNo);
void fn_1_1408(s16 mode, s16 frameNo);
void fn_1_144C(s16 mode, s16 frameNo);
void fn_1_1450(s16 mode, s16 frameNo);
void fn_1_1454(OMOBJMAN *objman);
void fn_1_15EC(void);
void fn_1_1610(s16 grpNo, u16 cameraBit);
void fn_1_16A8(s16 grpNo, s32 value);
void fn_1_16E4(void);
void fn_1_1790(s16 grpNo);
void fn_1_17E8(s16 grpNo);
s32 fn_1_1840(s16 grpNo);
void fn_1_1888(OMOBJ *obj);
void fn_1_19DC(OMOBJ *obj, s16 motNo);
void fn_1_1AF4(OMOBJ *obj);
void fn_1_1E80(OMOBJ *obj);
void fn_1_220C(OMOBJ *obj, s16 motNo);
s32 fn_1_2384(s16 grpNo);
void fn_1_23F0(OMOBJ *obj);
void fn_1_24C0(OMOBJ *obj);
s32 fn_1_2518(OMOBJ *obj);
s32 fn_1_2578(M659COLL *coll, M659COLL *other);
void fn_1_2648(OMOBJ *obj);
void fn_1_29B0(OMOBJ *obj);
void fn_1_2D0C(OMOBJ *obj);
void fn_1_2FE0(OMOBJ *obj);

/* stage.c, coll.c, ship.c, com.c */
void fn_1_329C(OMOBJMAN *objman);
void fn_1_3324(void);
void fn_1_3328(void);
s16 fn_1_33B0(void);
void fn_1_39A8(OMOBJ *obj);
void fn_1_41F4(OMOBJMAN *objman);
double fn_1_4ABC(HuVecF a, HuVecF b);
s32 fn_1_4CA4(M659COLL *coll);
void fn_1_4E68(OMOBJMAN *objman);
void fn_1_57BC(void);
void fn_1_5944(OMOBJMAN *objman);
void fn_1_5CB0(OMOBJ *obj);

void fn_1_3510(OMOBJ *obj);
void fn_1_3898(M659_PART *part);
void fn_1_38E8(M659_PART *part);
void fn_1_4094(OMOBJ *obj);
void fn_1_4280(OMOBJ *obj);
void fn_1_4290(OMOBJ *obj);
s32 fn_1_450C(M659COLL *a, M659COLL *b);
void fn_1_530C(OMOBJ *obj);
void fn_1_564C(OMOBJ *obj);
void fn_1_59E0(OMOBJ *obj);
void fn_1_5A14(OMOBJ *obj);
void fn_1_5B58(OMOBJ *obj);
void fn_1_5CAC(OMOBJ *obj);
BOOL fn_1_5DB4(M659_COM *com);
void fn_1_5E08(M659_COM *com);
void fn_1_5E9C(M659_COM *com);
void fn_1_64B0(M659_COM *com);
void fn_1_6714(M659_COM *com, s16 dir);

#endif
