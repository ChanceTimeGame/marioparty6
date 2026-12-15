#ifndef _REL_M646DLL_M646_H
#define _REL_M646DLL_M646_H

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
#include "game/wipe.h"
#include "string.h"
#include "dolphin.h"

#include "datadir_enum.h"

/* The minigame's state (lbl_1_bss_0, reached through lbl_1_data_0). */
typedef struct M646Work_s {
    OMOBJMAN *objman; /* 0x00 */
    OMOBJ *camObj; /* 0x04 */
    HU3D_MODELID camMdlId; /* 0x08 camera motion model, -1 none */
    HU3D_MOTIONID camMotId[2]; /* 0x0A */
    s16 unkE; /* 0x0E */
    HU3D_LIGHTID lightId; /* 0x10 */
    s32 unk14; /* 0x14 */
    s32 streamNo; /* 0x18 */
    s16 time; /* 0x1C GwMgTime at setup */
    s32 unk20; /* 0x20 */
} M646WORK; /* size 0x24 */

/* Collision record (m659 coll.c / MP5 m580 reflect.c layout). Actors are circles in the X/Z plane. */
typedef struct M646Coll_s M646COLL;
typedef s32 (*M646COLL_HOOK)(M646COLL *self, M646COLL *other);

/* One transformed collision segment (X/Z line with outward normal). */
typedef struct M646CollSeg_s {
    HuVecF p0; /* 0x00 */
    HuVecF p1; /* 0x0C */
    HuVecF normal; /* 0x18 */
    float dist; /* 0x24 n . p + d = 0 */
} M646COLLSEG; /* size 0x28 */

/* One source edge in model space, from an HSF quad. */
typedef struct M646CollEdge_s {
    HuVecF p0; /* 0x00 */
    HuVecF p1; /* 0x0C */
    Mtx *mtx; /* 0x18 owning object's matrix */
} M646COLLEDGE; /* size 0x1C */

struct M646Coll_s {
    u32 active; /* 0x00 bit 0 live, bit 1 skip meshes */
    u32 group; /* 0x04 collision mask */
    u32 type; /* 0x08 */
    s32 unkC; /* 0x0C */
    s32 shape; /* 0x10 0 actor, 10/11 mesh */
    void *obj; /* 0x14 argument handed to func */
    void (*func)(void *obj); /* 0x18 per-frame callback */
    M646COLL_HOOK hook; /* 0x1C hit callback */
    HuVecF *pos; /* 0x20 */
    HuVecF *vel; /* 0x24 */
    HuVecF prevPos; /* 0x28 restored when pos goes NaN */
    float radius; /* 0x34 */
    float push; /* 0x38 push-velocity scale */
    u8 unk3C[4]; /* 0x3C */
}; /* size 0x40 */

/* Collision mesh: same header as M646COLL, shape 10 or 11. */
typedef struct M646CollObj_s {
    u32 active; /* 0x00 */
    u32 group; /* 0x04 */
    u32 type; /* 0x08 */
    s32 unkC; /* 0x0C */
    s32 shape; /* 0x10 */
    void *obj; /* 0x14 */
    void (*func)(void *obj); /* 0x18 */
    M646COLL_HOOK hook; /* 0x1C */
    s32 segNum; /* 0x20 */
    M646COLLSEG *seg; /* 0x24 this frame's segments */
    M646COLLSEG *segOld; /* 0x28 last frame's segments */
    M646COLLEDGE *edge; /* 0x2C */
    s32 objNum; /* 0x30 */
    HSF_TRANSFORM **xform; /* 0x34 */
    Mtx *mtx; /* 0x38 */
    M646COLLSEG *hitSeg; /* 0x3C */
} M646COLLOBJ; /* size 0x40 */

/* Cylinder-like collision target: shape 11, one segment and a range from lbl_1_data_108. */
typedef struct M646CollCyl_s {
    u32 active; /* 0x00 */
    u32 group; /* 0x04 */
    u32 type; /* 0x08 */
    s32 unkC; /* 0x0C */
    s32 shape; /* 0x10 */
    void *obj; /* 0x14 */
    void (*func)(void *obj); /* 0x18 */
    M646COLL_HOOK hook; /* 0x1C */
    s32 unk20; /* 0x20 */
    M646COLLSEG *seg; /* 0x24 */
    M646COLLSEG *segOld; /* 0x28 */
    s32 objNum; /* 0x2C */
    HSF_TRANSFORM xf; /* 0x30 xf.pos is the centre */
    Mtx *mtx; /* 0x54 */
    M646COLLSEG *hitSeg; /* 0x58 */
    s16 rangeNo; /* 0x5C lbl_1_data_108 index */
    s16 mdlId; /* 0x5E */
    char name[0x40]; /* 0x60 */
    HSF_OBJECT *hsfObj; /* 0xA0 */
} M646COLLCYL; /* size 0xA4 */

/* Collision registry work (lbl_1_bss_60->data). */
typedef struct M646CollWork_s {
    M646COLL *actor[30]; /* 0x000 */
    M646COLL *mesh[130]; /* 0x078 */
} M646COLLWORK; /* size 0x280 */

/* Ball object work (lbl_1_bss_30[player][i]->data). */
typedef struct M646BallWork_s {
    s32 unk0; /* 0x00 */
    s32 unk4; /* 0x04 */
    s32 hit12; /* 0x08 */
    s32 hit2; /* 0x0C */
    s32 hitF; /* 0x10 */
    s32 unk14; /* 0x14 */
    s32 effF[4]; /* 0x18 effect model motion playing */
    HuVecF pos; /* 0x28 */
    HuVecF vel; /* 0x34 */
    s32 mode; /* 0x40 */
    s32 moveF; /* 0x44 */
    OMOBJ *owner; /* 0x48 */
    s16 playerNo; /* 0x4C */
    M646COLL coll; /* 0x50 */
    u8 unk90[0x64]; /* 0x90 */
} M646BALLWORK; /* size 0xF4 */

/* Player sub-record (M646PLAYERWORK.unkC0). */
typedef struct M646PlayerSub_s {
    u8 unk0[0xAC]; /* 0x00 */
    s32 unkAC; /* 0xAC */
} M646PLAYERSUB;

/* Player object work (lbl_1_bss_70[player]->data). */
typedef struct M646PlayerWork_s {
    s16 playerNo; /* 0x00 */
    s16 charNo; /* 0x02 */
    s16 motNo; /* 0x04 */
    s16 motId[7]; /* 0x06 */
    HuVecF target; /* 0x14 aim point */
    u8 unk20[0x1C]; /* 0x20 */
    s32 winF; /* 0x3C */
    s32 rotF; /* 0x40 turning round (fn_1_5694) */
    float rotStart; /* 0x44 */
    float rotTime; /* 0x48 */
    u8 unk4C[0x4]; /* 0x4C */
    HuVecF pos; /* 0x50 cursor position */
    HuVecF shotVel; /* 0x5C */
    HuVecF shotPos; /* 0x68 gun muzzle */
    u8 unk74[0x3C]; /* 0x74 */
    s32 type; /* 0xB0 GwPlayerConf type (0 = player) */
    s16 comDif; /* 0xB4 */
    s16 unkB6; /* 0xB6 */
    s32 unkB8; /* 0xB8 */
    s32 unkBC; /* 0xBC */
    M646PLAYERSUB *unkC0; /* 0xC0 */
    u8 unkC4[0xBC]; /* 0xC4 */
} M646PLAYERWORK; /* size 0x180 */

/* Field object work (lbl_1_bss_68->data). */
typedef struct M646FieldWork_s {
    u8 unk0[0x334]; /* 0x000 */
    s16 mode; /* 0x334 */
    HuVecF shadowPos; /* 0x338 */
    HuVecF shadowTarget; /* 0x344 */
    HuVecF shadowUp; /* 0x350 */
} M646FIELDWORK; /* size 0x35C */

/* One target lane of the stage (M646STAGEWORK.part). */
typedef struct M646StagePart_s {
    u8 unk0[0x2C28]; /* 0x0000 */
    M646COLLOBJ coll; /* 0x2C28 */
    u8 unk2C68[0x64]; /* 0x2C68 */
} M646STAGEPART; /* size 0x2CCC */

/* Stage object work (lbl_1_bss_80->data). */
typedef struct M646StageWork_s {
    u8 unk0[0x1C]; /* 0x00 */
    M646STAGEPART part[6]; /* 0x1C */
} M646STAGEWORK;

extern M646WORK lbl_1_bss_0;
extern M646WORK *lbl_1_data_0;
extern s16 lbl_1_bss_28[4];
extern OMOBJ *lbl_1_bss_30[4][3];
extern OMOBJ *lbl_1_bss_60;
extern OMOBJ *lbl_1_bss_68;
extern OMOBJ *lbl_1_bss_70[4];
extern OMOBJ *lbl_1_bss_80;
extern HuVecF lbl_1_bss_84[4];
extern OMOBJ *lbl_1_bss_B8;
extern OMOBJ *lbl_1_bss_C0;

/* part 1 */
void fn_1_0(void);
void fn_1_90(void);
void fn_1_94(void);
void fn_1_E0(OMOBJMAN *objman);
void fn_1_1E0(void);
void fn_1_1E4(s32 no);
BOOL fn_1_2CC(void);
void fn_1_310(OMOBJ *obj);
void fn_1_314(void);
void fn_1_318(void);
void fn_1_430(void);
void ObjectSetup(void);
void fn_1_858(s16 mode, s16 frameNo);
void fn_1_878(s16 mode, s16 frameNo);
void fn_1_8A4(s16 mode, s16 frameNo);
void fn_1_908(s16 mode, s16 frameNo);
void fn_1_934(s16 mode, s16 frameNo);
void fn_1_9A0(s16 mode, s16 frameNo);
void fn_1_AB4(s16 mode, s16 frameNo);
void fn_1_AF4(s16 mode, s16 frameNo);
void fn_1_AF8(s16 mode, s16 frameNo);
void fn_1_AFC(OMOBJMAN *objman, s16 playerNo);
void fn_1_BF4(void);
void fn_1_BF8(OMOBJ *obj);
void fn_1_D8C(OMOBJ *obj);
void fn_1_E98(OMOBJ *obj);
void fn_1_F68(OMOBJ *obj);
void fn_1_FDC(OMOBJ *obj);
void fn_1_1290(OMOBJ *obj);
void fn_1_1430(OMOBJ *obj);
void fn_1_1514(OMOBJ *obj);
void fn_1_1570(OMOBJ *obj, s32 moveF);
void fn_1_15A4(OMOBJ *obj, s32 seId);
void fn_1_1630(OMOBJ *obj);
void fn_1_1B08(OMOBJ *obj);
void fn_1_1F24(OMOBJ *obj);
s32 fn_1_1F80(M646COLL *self, M646COLL *other);
OMOBJ *fn_1_23D0(); /* old-style: callers pass (HuVecF pos, double, HuVecF vel, OMOBJ *owner) */
float fn_1_2594(HuVecF *a, HuVecF *b);
float fn_1_25C4(HuVecF *a, HuVecF *n, HuVecF *b);
void fn_1_263C(HuVecF *p0, HuVecF *p1, HuVecF *n, HuVecF *q, HuVecF *out);
void fn_1_27C4(HuVecF a, HuVecF b, HuVecF *out);
double fn_1_27E8(HuVecF v);
double fn_1_2968(HuVecF a, HuVecF b);
void fn_1_2B50(OMOBJMAN *objman);
void fn_1_2BD8(void);
void fn_1_2BDC(OMOBJ *obj);
void fn_1_2BEC(OMOBJ *obj);
s32 fn_1_2EE0(M646COLL *a, M646COLL *b);
s32 fn_1_3350(M646COLL *a, M646COLLOBJ *b);
s32 fn_1_3894(M646COLL *a, M646COLLCYL *b);
s32 fn_1_3E80(M646COLL *coll);
s32 fn_1_3EF8(M646COLL *coll);
void fn_1_3F70(s32 idx);
M646COLL *fn_1_3FD4(s32 idx);
void fn_1_4044(M646COLLOBJ *b, HSF_OBJECT *objs, s32 num);
void fn_1_4314(M646COLLOBJ *b, s16 mdlId);
void fn_1_436C(M646COLLOBJ *b, HSF_OBJECT *obj);
void fn_1_43A0(M646COLLOBJ *b);
s32 fn_1_4804(M646COLLOBJ *b, HuVecF *pos);
s32 fn_1_48A4(M646COLLOBJ *b, HuVecF *pos);
void fn_1_48DC(M646COLLCYL *b, HSF_OBJECT *objs, s16 mdlId, char *name);
void fn_1_4DD0(M646COLLCYL *b);
void fn_1_4E28(OMOBJMAN *objman);
void fn_1_4ED0(void);
void fn_1_4ED4(OMOBJ *obj);
void fn_1_51D0(void);
void fn_1_521C(void);
void fn_1_5268(void);
void fn_1_52B4(OMOBJ *obj);
void fn_1_52F0(OMOBJ *obj);
void fn_1_543C(OMOBJMAN *objman);
void fn_1_5540(void);
void fn_1_5564(s16 playerNo, s32 flag);
void fn_1_55A0(void);
void fn_1_5634(OMOBJ *obj);
s32 fn_1_5694(OMOBJ *obj);
BOOL fn_1_57DC(s16 playerNo);
void fn_1_5850(s16 playerNo);
void fn_1_589C(s16 playerNo);
void fn_1_5964(s16 playerNo, s32 flag);
void fn_1_59E0(s16 playerNo, HuVecF *pos);
void fn_1_5A64(OMOBJ *obj, s16 motNo);
void fn_1_5BD4(OMOBJ *obj);
void fn_1_5C98(OMOBJ *obj);
void fn_1_5DAC(OMOBJ *obj);
void fn_1_5F80(OMOBJ *obj);

/* part 2 (called from part 1) */
void fn_1_6158(OMOBJ *obj);
void fn_1_6658(OMOBJ *obj);
void fn_1_680C(OMOBJ *obj);
void fn_1_6E20(OMOBJ *obj);
void fn_1_8158(OMOBJMAN *objman);
void fn_1_8980(void);
void fn_1_8E78(OMOBJMAN *objman);
void fn_1_8F04(s32 playerNo, s32 score);
void fn_1_8F5C(s32 playerNo);
u16 fn_1_8FD4(void);
void fn_1_9024(void);
void fn_1_9118(void);
void fn_1_98E0(OMOBJMAN *objman);
s32 fn_1_A0D4(void);
s32 fn_1_A0FC(void);
void fn_1_B3C0(HuVecF *pos, s32 seId);
void fn_1_B4BC(s32 seId);

#endif
