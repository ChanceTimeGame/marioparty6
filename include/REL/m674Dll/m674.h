#ifndef _REL_M674DLL_M674_H
#define _REL_M674DLL_M674_H

/* m674-2's provisional header: part 1 owns the final one. */

#include "game/audio.h"
#include "game/charman.h"
#include "game/data.h"
#include "game/flag.h"
#include "game/gamework.h"
#include "game/hsfex.h"
#include "game/hu3d.h"
#include "game/memory.h"
#include "game/object.h"
#include "game/seqman.h"
#include "dolphin.h"
#include "game/frand.h"
#include "game/gamemes.h"
#include "game/mgscore.h"
#include "game/pad.h"
#include "game/sprite.h"

/* A collision body, moving (coll.c) (size 0x44) */
typedef struct M674Coll_s M674_COLL;
typedef void (*M674_COLLHOOK)(OMOBJ *obj);
typedef s32 (*M674_HITHOOK)(M674_COLL *coll, M674_COLL *other);
struct M674Coll_s {
    u32 flag; /* 0x00: 1 active, 2 no field test, 4 no landing */
    u32 mask; /* 0x04 */
    s32 type; /* 0x08 */
    s32 index; /* 0x0C */
    s32 shape; /* 0x10: 0 body, 10 cylinder, 11 area */
    OMOBJ *obj; /* 0x14 */
    OMOBJ *ignoreObj; /* 0x18 */
    M674_COLLHOOK hook; /* 0x1C */
    M674_HITHOOK hitHook; /* 0x20 */
    HuVecF *pos; /* 0x24 */
    HuVecF *vel; /* 0x28 */
    HuVecF oldPos; /* 0x2C */
    float radius; /* 0x38 */
    float weight; /* 0x3C: 0 is not pushed */
    void *ground; /* 0x40: the cylinder it stands on */
};

/* The common head of the field shapes (size 0x20) */
typedef struct M674CollField_s {
    u32 flag; /* 0x00 */
    u32 mask; /* 0x04 */
    s32 type; /* 0x08 */
    s32 index; /* 0x0C */
    s32 shape; /* 0x10 */
    OMOBJ *obj; /* 0x14 */
    OMOBJ *ignoreObj; /* 0x18 */
    M674_COLLHOOK hook; /* 0x1C */
} M674_COLLFIELD;

/* Shape 10: an elliptic cylinder (size 0x44) */
typedef struct M674CollCyl_s {
    M674_COLLFIELD base; /* 0x00 */
    HuVecF pos; /* 0x20 */
    float ofsY; /* 0x2C */
    float height; /* 0x30 */
    float inX; /* 0x34 */
    float inZ; /* 0x38 */
    float outX; /* 0x3C */
    float outZ; /* 0x40 */
} M674_COLLCYL;

/* Shape 11: an elliptic area, kept in or out (size 0x38) */
typedef struct M674CollArea_s {
    M674_COLLFIELD base; /* 0x00 */
    HuVecF pos; /* 0x20 */
    float radiusX; /* 0x2C */
    float radiusZ; /* 0x30 */
    s32 insideF; /* 0x34 */
} M674_COLLAREA;

/* The collision object's work (fn_1_101B8) (size 0xAC) */
typedef struct M674CollWork_s {
    s32 mode; /* 0x00 */
    s32 time; /* 0x04 */
    M674_COLL *body[31]; /* 0x08 */
    M674_COLLFIELD *field[10]; /* 0x84 */
} M674_COLLWORK;

/* The common head of a player's and an object's work (size 0x1D0) */
typedef struct M674Obj_s {
    M674_COLL coll; /* 0x00 */
    s32 no; /* 0x44 */
    s32 unk48; /* 0x48 */
    s32 unk4C; /* 0x4C */
    s32 padF; /* 0x50 */
    HuVecF pos; /* 0x54 */
    HuVecF vel; /* 0x60 */
    HuVecF rot; /* 0x6C */
    u32 btnDown; /* 0x78 */
    u32 btn; /* 0x7C */
    float stkAngle; /* 0x80 */
    float stkMag; /* 0x84 */
    s32 motNo; /* 0x88 */
    s32 motTime; /* 0x8C */
    s32 nextMotNo; /* 0x90 */
    float nextMotSpeed; /* 0x94 */
    s32 mode; /* 0x98 */
    s32 time; /* 0x9C */
    s32 unkA0; /* 0xA0 */
    float angle; /* 0xA4: the angle turned to */
    HuVecF target; /* 0xA8: the point moved to */
    s32 actMode; /* 0xB4 */
    s32 actTime; /* 0xB8 */
    s32 unkBC; /* 0xBC */
    s32 moveMode; /* 0xC0 */
    s32 moveTime; /* 0xC4 */
    u8 unkC8[8]; /* 0xC8 */
    s32 comF; /* 0xD0 */
    s32 comDif; /* 0xD4 */
    s32 comMode; /* 0xD8 */
    u8 unkDC[0x24]; /* 0xDC */
    s32 unk100; /* 0x100 */
    s32 unk104; /* 0x104 */
    s32 shiftF; /* 0x108 */
    s32 unk10C; /* 0x10C */
    s32 unk110; /* 0x110 */
    s32 jumpF; /* 0x114 */
    s32 unk118; /* 0x118 */
    s32 unk11C; /* 0x11C */
    s32 unk120; /* 0x120 */
    s32 hitF; /* 0x124 */
    void *hitObj; /* 0x128 */
    s32 hitNo; /* 0x12C */
    u8 unk130[8]; /* 0x130 */
    float unk138; /* 0x138 */
    s32 unk13C; /* 0x13C */
    s32 unk140; /* 0x140 */
    s32 blinkTime; /* 0x144 */
    float unk148; /* 0x148 */
    float scaleY; /* 0x14C */
    s32 shadowF; /* 0x150 */
    s32 shadowMdlId; /* 0x154 */
    u8 unk158[0x78]; /* 0x158 */
} M674_OBJ;

/* A model motion of an object definition (size 0xC) */
typedef struct M674MotDef_s {
    s32 dataNum; /* 0x00: -1 none, -2 ends */
    float shift; /* 0x04 */
    u32 attr; /* 0x08 */
} M674_MOTDEF;

/* An object definition (lbl_1_data_330), the table ends with num -1 (size 0x2C) */
typedef struct M674ObjDef_s {
    s32 num; /* 0x00 */
    s32 loadF; /* 0x04 */
    s32 type; /* 0x08 */
    s16 index; /* 0x0C */
    s16 layer; /* 0x0E */
    u32 attr; /* 0x10 */
    s32 shadow; /* 0x14 */
    s32 dataNum; /* 0x18 */
    M674_MOTDEF *mot; /* 0x1C */
    HuVecF *pos; /* 0x20 */
    float rotY; /* 0x24 */
    OMOBJ_FUNC func; /* 0x28 */
} M674_OBJDEF;

/* A released model flying to its player's score box (size 0x4C) */
typedef struct M674Point_s {
    s32 mode; /* 0x00 */
    float t; /* 0x04 */
    float rotSpeed; /* 0x08 */
    s32 timer; /* 0x0C */
    s32 mdlId; /* 0x10 */
    s32 playerNo; /* 0x14 */
    float scale; /* 0x18 */
    HuVecF pos; /* 0x1C */
    HuVecF rot; /* 0x28 */
    HuVecF start; /* 0x34: the velocity in modes 10 on */
    HuVecF end; /* 0x40 */
} M674_POINT;

/* An object's work (fn_1_8BE4) (size 0x2A8) */
typedef struct M674Work_s {
    M674_OBJ obj; /* 0x00 */
    M674_OBJDEF *def; /* 0x1D0 */
    s32 index; /* 0x1D4 */
    s32 motCnt; /* 0x1D8 */
    HuVecF startPos; /* 0x1DC */
    s32 mode; /* 0x1E8 */
    s32 timer; /* 0x1EC */
    s32 time; /* 0x1F0 */
    s32 unk1F4; /* 0x1F4 */
    s32 actNo; /* 0x1F8 */
    u8 unk1FC[0xC]; /* 0x1FC */
    HuVecF angle; /* 0x208 */
    u8 unk214[0x8C]; /* 0x214 */
    M674_POINT *point; /* 0x2A0 */
    s32 mdlId; /* 0x2A4 */
} M674_WORK;

/* A light spot under an object (size 0x20) */
typedef struct M674Dust_s {
    s32 mode; /* 0x00 */
    u32 color; /* 0x04 */
    float size; /* 0x08 */
    float speed; /* 0x0C */
    float scale; /* 0x10 */
    HuVecF pos; /* 0x14 */
} M674_DUST;

/* The water surface (size 0x114) */
typedef struct M674Water_s {
    GXTexObj screenTex; /* 0x00 */
    GXTexObj bumpTex; /* 0x20 */
    void *copyBuf; /* 0x40 */
    void *bumpData; /* 0x44 */
    ANIMDATA *waveAnim; /* 0x48 */
    Mtx model; /* 0x4C */
    Mtx texMtxWave; /* 0x7C */
    Mtx texMtxBump; /* 0xAC */
    Mtx texMtxWave2; /* 0xDC */
    float scrollA; /* 0x10C */
    float scrollB; /* 0x110 */
} M674_WATER;

/* The draw object's work (fn_1_E0C4) (size 0x1120) */
typedef struct M674DrawWork_s {
    GXColor color; /* 0x00 */
    ANIMDATA *anim; /* 0x04 */
    M674_DUST dust[128]; /* 0x08 */
    s32 waterF; /* 0x1008 */
    M674_WATER water; /* 0x100C */
} M674_DRAWWORK;

/* A player's score display (size 0x1C) */
typedef struct M674ScoreEntry_s {
    s32 value; /* 0x00 */
    float x; /* 0x04 */
    float y; /* 0x08 */
    s16 boxId; /* 0x0C */
    s16 grpId; /* 0x0E */
    MGSCORE *score; /* 0x10 */
    s32 mode; /* 0x14 */
    float scale; /* 0x18 */
} M674_SCOREENTRY;

/* The score object's work (fn_1_FA48) (size 0x74) */
typedef struct M674ScoreWork_s {
    s32 mode; /* 0x00 */
    M674_SCOREENTRY entry[4]; /* 0x04 */
} M674_SCOREWORK;

/* lib.c */
s32 fn_1_E18(s32 fileNo);
s32 fn_1_E20(void);
s32 fn_1_F3C(void);
s32 fn_1_36BC(HuVecF *pos);
s32 fn_1_4040(s32 seNo, HuVecF *pos);
s32 fn_1_4994(s32 dataNum);
float fn_1_4BAC(float start, float end, float t);
float fn_1_4CC8(float start, float end);
float fn_1_4D7C(HuVecF *a, HuVecF *b);
float fn_1_4E18(HuVecF *a, HuVecF *b);
void fn_1_4F84(HuVecF *a, HuVecF *b, float t, HuVecF *out);
s32 fn_1_4FDC(HuVecF *a, HuVecF *b, float gravity, float height, HuVecF *vel);

/* player.c */
void fn_1_67B0(M674_OBJ *work);
void fn_1_67CC(M674_OBJ *work, s32 motNo, float speed);
s32 fn_1_7660(M674_COLL *coll, M674_COLL *other);
void fn_1_8894(M674_OBJ *work);
void fn_1_88C8(M674_OBJ *work, s32 modelId);

/* object.c */
void fn_1_A400(OMOBJ *obj);
void fn_1_A730(M674_WORK *work, s32 dataNo, s32 num);
void fn_1_A7CC(s32 playerNo, HuVecF *pos);
void fn_1_A83C(OMOBJ *obj);
void fn_1_A8FC(OMOBJ *obj);
void fn_1_AF30(OMOBJ *obj);
void fn_1_AFE0(OMOBJ *obj);
void fn_1_B27C(void);
void fn_1_B37C(OMOBJ *obj);
void fn_1_B6A4(OMOBJ *obj);
void fn_1_BD0C(OMOBJ *obj);
void fn_1_BDC8(OMOBJ *obj);
void fn_1_BFF0(OMOBJ *obj);
void fn_1_C11C(OMOBJ *obj);
s32 fn_1_C2E8(M674_OBJ *base);
s32 fn_1_C61C(M674_OBJ *base);
s32 fn_1_C7E0(M674_OBJ *base);
s32 fn_1_C8BC(M674_OBJ *base);
s32 fn_1_CB10(M674_OBJ *base);
s32 fn_1_CCCC(M674_OBJ *base);
s32 fn_1_D020(M674_OBJ *base, float rate);
s32 fn_1_D18C(M674_OBJ *base, float speed);
s32 fn_1_D5DC(M674_OBJ *base, float gravity, float height, s32 wait);
void fn_1_D8CC(OMOBJ *obj);
void fn_1_D9FC(OMOBJ *obj);
s32 fn_1_DB40(void);
void fn_1_DB50(s32 type, s32 playerNo, HuVecF *pos);
M674_OBJ *fn_1_DC2C(HuVecF *pos, float rotY, float range, float dist);
s32 fn_1_DF88(void);
s32 fn_1_E014(void);

/* draw.c */
void fn_1_E0C4(OMOBJMAN *objman);
void fn_1_E17C(void);
void fn_1_E180(OMOBJ *obj);
void fn_1_E190(OMOBJ *obj);
void fn_1_E1C8(OMOBJ *obj);
void fn_1_E300(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx);
void fn_1_E460(OMOBJ *obj);
void fn_1_E4DC(OMOBJ *obj);
void fn_1_E56C(HU3D_MODEL *model, Mtx *mtx);
void fn_1_E8B8(OMOBJ *obj);
void fn_1_E92C(OMOBJ *obj);
void fn_1_E980(HU3D_MODEL *model, Mtx *mtx);
void fn_1_E9D8(OMOBJ *obj, M674_WATER *water);
void fn_1_EB6C(HuVecF *pos, float *far);
void fn_1_EBDC(M674_WATER *water);
void fn_1_EE3C(M674_WATER *water, GXTexMapID map, u32 texMtx, Mtx mtx);
void fn_1_EF30(M674_WATER *water, GXTexMapID map, u32 texMtx);
void fn_1_EF7C(M674_WATER *water, GXTexMapID map, u32 texMtx);
void fn_1_EFD8(M674_WATER *water, GXIndTexStageID stage, GXTexMapID map, GXTexCoordID coord);
void fn_1_F028(M674_WATER *water, Mtx *mtx);
void fn_1_F5D8(M674_WATER *water);
void fn_1_F660(HuVecF *pos);
void fn_1_F9A4(HuVecF *pos, float size, float scale, float speed, u8 alpha);
void HuSprTexLoad(ANIMDATA *anim, s16 bmpNo, GXTexMapID texMapId, GXTexWrapMode wrapS, GXTexWrapMode wrapT, GXTexFilter filter);
void GXSetVtxAttrFmtv(GXVtxFmt vtxfmt, GXVtxAttrFmtList *list);

/* score.c */
void fn_1_FA48(OMOBJMAN *objman);
void fn_1_FAD0(void);
void fn_1_FAD4(OMOBJ *obj);
void fn_1_FB10(OMOBJ *obj);
void fn_1_FB38(OMOBJ *obj);
void fn_1_FDA0(OMOBJ *obj);
void fn_1_FF9C(M674_SCOREENTRY *entry);
void fn_1_10028(s32 playerNo, s32 value);
void fn_1_100A4(void);
s32 fn_1_100F8(s32 playerNo);
void fn_1_10150(s32 playerNo, float *x, float *y);
s32 fn_1_101B0(void);

/* coll.c */
void fn_1_101B8(OMOBJMAN *objman);
void fn_1_10240(void);
void fn_1_10244(OMOBJ *obj);
void fn_1_10254(OMOBJ *obj);
void fn_1_10308(OMOBJ *obj);
BOOL fn_1_105A0(M674_COLL *a, M674_COLL *b);
BOOL fn_1_10950(M674_COLL *coll, M674_COLLCYL *cyl);
BOOL fn_1_10F2C(M674_COLL *coll, M674_COLLAREA *area);
s32 fn_1_11218(M674_COLL *coll);
s32 fn_1_112A8(void *field);
void fn_1_11338(s32 no);
void *fn_1_113B8(s32 no);
void *fn_1_11444(u32 type, s32 index);

extern OMOBJ *lbl_1_bss_310[26];
extern s32 lbl_1_bss_378[26];
extern s32 lbl_1_bss_4AC;
extern s32 lbl_1_bss_4B0;
extern OMOBJ *lbl_1_bss_4B4;
extern OMOBJ *lbl_1_bss_4B8;
extern OMOBJ *lbl_1_bss_4BC[128];
extern OMOBJ *lbl_1_bss_6C0;
extern OMOBJMAN *lbl_1_bss_6C4;
extern OMOBJ *lbl_1_bss_6C8;
extern OMOBJ *lbl_1_bss_6D0;
extern HuVecF lbl_1_data_270[2];

#endif
