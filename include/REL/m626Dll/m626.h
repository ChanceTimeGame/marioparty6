#ifndef _REL_M626DLL_M626_H
#define _REL_M626DLL_M626_H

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

/* One camera of the camera object (fn_1_11B8), one per camera bit (size 0xA8) */
typedef struct M626Camera_s {
    s32 motF; /* 0x00: a camera motion runs (fn_1_1F84) */
    s32 motId; /* 0x04 */
    s32 modelId; /* 0x08: the motion's camera model */
    OM_CAMERA_VIEW view; /* 0x0C */
    OM_CAMERA_VIEW viewTarget; /* 0x28 */
    HuVecF pos; /* 0x44 */
    HuVecF up; /* 0x50 */
    HuVecF target; /* 0x5C */
    float fov; /* 0x68 */
    float near; /* 0x6C */
    float far; /* 0x70 */
    float aspect; /* 0x74 */
    float vpX; /* 0x78 */
    float vpY; /* 0x7C */
    float vpW; /* 0x80 */
    float vpH; /* 0x84 */
    s32 state; /* 0x88 */
    s32 time; /* 0x8C */
    u8 unk90[0x18]; /* 0x90 */
} M626_CAMERA;

typedef void (*M626_CAMHOOK)(OMOBJ *obj, s32 bit, u32 no);

/* The camera object's work (fn_1_11B8) (size 0xAA0) */
typedef struct M626CamWork_s {
    u32 bits; /* 0x00 */
    float shadowDist; /* 0x04: > 0 recreates the shadow every frame */
    float shadowFov; /* 0x08 */
    HuVecF shadowDir; /* 0x0C */
    GXColor shadowCol; /* 0x18 */
    M626_CAMHOOK hook; /* 0x1C */
    M626_CAMERA cam[16]; /* 0x20 */
} M626_CAMWORK;

/* The global light object's work (fn_1_AD0) (size 0x30) */
typedef struct M626Light_s {
    s16 lightId; /* 0x00 */
    OMOBJ_FUNC hook; /* 0x04 */
    HuVecF pos; /* 0x08 */
    HuVecF target; /* 0x14 */
    HuVecF dir; /* 0x20 */
    GXColor color; /* 0x2C */
} M626_LIGHT;

/* A fog table entry (fn_1_EEC), the table ends with layer -1 (size 0x18) */
typedef struct M626Fog_s {
    s32 layer; /* 0x00 */
    s32 camBit; /* 0x04 */
    s32 type; /* 0x08 */
    float start; /* 0x0C */
    float end; /* 0x10 */
    GXColor color; /* 0x14 */
} M626_FOG;

/* The fog object's work (fn_1_EEC) (size 0xC) */
typedef struct M626FogWork_s {
    M626_FOG *fogTbl; /* 0x00 */
    OMOBJ_FUNC hook; /* 0x04 */
    float time; /* 0x08 */
} M626_FOGWORK;

/* A sound area entry (lbl_1_data_C8), the table ends with bits 0 (size 0x24) */
typedef struct M626SndParam_s {
    u32 bits; /* 0x00: camera bits */
    s32 panMin; /* 0x04 */
    s32 panMax; /* 0x08 */
    s32 volMin; /* 0x0C */
    s32 volMid; /* 0x10 */
    s32 volMax; /* 0x14 */
    float far; /* 0x18 */
    float mid; /* 0x1C */
    float near; /* 0x20 */
} M626_SNDPARAM;

/* A followed sound effect (fn_1_3B40) (size 0x18) */
typedef struct M626Snd_s {
    s32 seId; /* 0x00 */
    s32 seNo; /* 0x04 */
    u32 bits; /* 0x08 */
    s32 panF; /* 0x0C */
    s32 volF; /* 0x10 */
    HuVecF *pos; /* 0x14 */
} M626_SND;

/* The sound object's work (fn_1_2608) (size 0x608) */
typedef struct M626SndWork_s {
    M626_SNDPARAM *paramTbl; /* 0x00 */
    OMOBJ_FUNC hook; /* 0x04 */
    M626_SND snd[64]; /* 0x08 */
} M626_SNDWORK;

/* The camera fit parameters (fn_1_20C0) */
typedef struct M626Fit_s {
    HuVecF dir; /* 0x00 */
    HuVecF up; /* 0x0C */
    float fov; /* 0x18 */
    s32 w; /* 0x1C */
    s32 h; /* 0x20 */
    s32 marginX; /* 0x24 */
    s32 marginY; /* 0x28 */
} M626_FIT;

/* A sphere to keep in view (fn_1_20C0) (size 0x10) */
typedef struct M626Sphere_s {
    HuVecF pos; /* 0x00 */
    float radius; /* 0x0C */
} M626_SPHERE;

/* The player parameters (lbl_1_data_364) (size 0x5C) */
typedef struct M626PlayerParam_s {
    float radius; /* 0x00 */
    float height; /* 0x04 */
    float scaleX; /* 0x08: of the flattened model */
    float scaleY; /* 0x0C */
    float speed; /* 0x10 */
    float maxSpeed; /* 0x14 */
    float minSpeed; /* 0x18 */
    s32 standMot; /* 0x1C */
    s32 runMot; /* 0x20 */
    float runSpeed; /* 0x24 */
    s32 mot28; /* 0x28 */
    float speed2C; /* 0x2C */
    s32 mot30; /* 0x30 */
    s32 mot34; /* 0x34 */
    float speed38; /* 0x38 */
    s32 mot3C; /* 0x3C */
    float speed40; /* 0x40 */
    s32 mot44; /* 0x44 */
    s32 mot48; /* 0x48 */
    s32 mot4C; /* 0x4C */
    s32 mot50; /* 0x50 */
    s32 winMot; /* 0x54 */
    s32 loseMot; /* 0x58 */
} M626_PLAYERPARAM;

typedef union M626Hit_u M626_HIT;
typedef BOOL (*M626_HITHOOK)(M626_HIT *hit, M626_HIT *other);

/* A capsule of the hit list (fn_1_10598); a player's and an object's work start with one (size 0x68) */
typedef struct M626HitCap_s {
    u32 type; /* 0x00: 1 active, 2 passes the fixed list */
    u32 mask; /* 0x04 */
    u32 kind; /* 0x08 */
    s32 no; /* 0x0C */
    s32 attr; /* 0x10 */
    OMOBJ *obj; /* 0x14 */
    OMOBJ *skipObj; /* 0x18 */
    OMOBJ_FUNC hook; /* 0x1C */
    M626_HITHOOK hitHook; /* 0x20 */
    HuVecF *pos; /* 0x24 */
    HuVecF *vel; /* 0x28 */
    HuVecF center; /* 0x2C: the middle of the ends (fn_1_F190) */
    HuVecF oldPos; /* 0x38 */
    Mtx *mtx; /* 0x44: turns the ends */
    HuVecF end[2]; /* 0x48 */
    float radius; /* 0x60 */
    float weight; /* 0x64: 0 is not pushed */
} M626_HITCAP;

/* An ellipse (attr 10) of the fixed hit list (fn_1_E994) (size 0x38) */
typedef struct M626HitOval_s {
    u32 type; /* 0x00 */
    u32 mask; /* 0x04 */
    u32 kind; /* 0x08 */
    s32 no; /* 0x0C */
    s32 attr; /* 0x10 */
    OMOBJ *obj; /* 0x14 */
    OMOBJ *skipObj; /* 0x18 */
    OMOBJ_FUNC hook; /* 0x1C */
    HuVecF pos; /* 0x20 */
    float radiusX; /* 0x2C */
    float radiusZ; /* 0x30 */
    s32 insideF; /* 0x34: stay inside, else outside */
} M626_HITOVAL;

/* A box (attr 11) of the fixed hit list (fn_1_EC80) (size 0x38) */
typedef struct M626HitBox_s {
    u32 type; /* 0x00 */
    u32 mask; /* 0x04 */
    u32 kind; /* 0x08 */
    s32 no; /* 0x0C */
    s32 attr; /* 0x10 */
    OMOBJ *obj; /* 0x14 */
    OMOBJ *skipObj; /* 0x18 */
    OMOBJ_FUNC hook; /* 0x1C */
    HuVecF min; /* 0x20 */
    HuVecF max; /* 0x2C */
} M626_HITBOX;

/* A mesh edge before its object's transform (fn_1_1075C) (size 0x1C) */
typedef struct M626HitEdge_s {
    HuVecF v0; /* 0x00 */
    HuVecF v1; /* 0x0C */
    Mtx *mtx; /* 0x18 */
} M626_HITEDGE;

/* A transformed mesh edge (fn_1_10AA8) (size 0x28) */
typedef struct M626HitSeg_s {
    HuVecF v0; /* 0x00 */
    HuVecF v1; /* 0x0C */
    HuVecF nrm; /* 0x18 */
    float dist; /* 0x24: nrm . p + dist = 0 */
} M626_HITSEG;

/* A model's edges (attr 12) in the fixed hit list (fn_1_10A1C) (size 0x44) */
typedef struct M626HitMesh_s {
    u32 type; /* 0x00 */
    u32 mask; /* 0x04 */
    u32 kind; /* 0x08 */
    s32 no; /* 0x0C */
    s32 attr; /* 0x10 */
    OMOBJ *obj; /* 0x14 */
    OMOBJ *skipObj; /* 0x18 */
    OMOBJ_FUNC hook; /* 0x1C */
    M626_HITHOOK hitHook; /* 0x20 */
    s32 edgeNum; /* 0x24 */
    M626_HITSEG *seg; /* 0x28 */
    M626_HITSEG *oldSeg; /* 0x2C */
    M626_HITEDGE *edge; /* 0x30 */
    s32 objNum; /* 0x34 */
    HSF_TRANSFORM **xf; /* 0x38 */
    Mtx *mtx; /* 0x3C */
    M626_HITSEG *hitSeg; /* 0x40: last hit */
} M626_HITMESH;

union M626Hit_u {
    M626_HITCAP cap;
    M626_HITOVAL oval;
    M626_HITBOX box;
    M626_HITMESH mesh;
};

/* The common head of a player's and an object's work (size 0x224) */
typedef struct M626Obj_s M626_OBJ;
typedef void (*M626_COMFUNC)(M626_OBJ *work);
struct M626Obj_s {
    M626_HIT hit; /* 0x000 */
    u32 team; /* 0x068: 0 the one, 1 the three */
    u32 teamNo; /* 0x06C: number in the team of three */
    s32 posNo; /* 0x070 */
    s32 padF; /* 0x074: a player, not a thrown object */
    Mtx mtx; /* 0x078: the lean of a flattened model (fn_1_85A4) */
    HuVecF axis; /* 0x0A8: it falls around */
    float angle; /* 0x0B4 */
    s32 downF; /* 0x0B8 */
    HuVecF pos; /* 0x0BC */
    HuVecF vel; /* 0x0C8 */
    HuVecF rot; /* 0x0D4 */
    float moveDist; /* 0x0E0 */
    u32 btnDown; /* 0x0E4 */
    u32 btn; /* 0x0E8 */
    float stkAngle; /* 0x0EC */
    float stkMag; /* 0x0F0 */
    s32 motNo; /* 0x0F4 */
    s32 motTime; /* 0x0F8 */
    s32 nextMotNo; /* 0x0FC */
    float nextMotSpeed; /* 0x100 */
    s32 mode; /* 0x104 */
    s32 time; /* 0x108 */
    HuVecF targetPos; /* 0x10C */
    float targetRotY; /* 0x118 */
    s32 unk11C; /* 0x11C: frame counter (fn_1_4548) */
    s32 comF; /* 0x120 */
    u32 comDif; /* 0x124 */
    s32 comMode; /* 0x128 */
    s32 comTime; /* 0x12C */
    s32 unk130; /* 0x130 */
    s32 unk134; /* 0x134 */
    s32 unk138; /* 0x138 */
    s32 unk13C; /* 0x13C */
    M626_COMFUNC comFunc; /* 0x140 */
    s32 comFuncMode; /* 0x144 */
    s32 comFuncTime; /* 0x148 */
    float unk14C; /* 0x14C */
    s32 comWait; /* 0x150 */
    s32 comDir; /* 0x154 */
    s32 unk158; /* 0x158 */
    s32 unk15C; /* 0x15C */
    s32 unk160; /* 0x160 */
    float unk164; /* 0x164 */
    s32 shiftF; /* 0x168 */
    s32 unk16C; /* 0x16C */
    s32 unk170; /* 0x170 */
    s32 unk174; /* 0x174 */
    s32 unk178; /* 0x178 */
    s32 unk17C; /* 0x17C */
    s32 unk180; /* 0x180 */
    HuVecF oldPos; /* 0x184 */
    float walkDist; /* 0x190 */
    float unk194; /* 0x194 */
    float unk198; /* 0x198 */
    s32 unk19C; /* 0x19C */
    s32 unk1A0; /* 0x1A0 */
    s32 stepNo; /* 0x1A4 */
    s32 hitF; /* 0x1A8: knocked down (fn_1_7050) */
    s32 seF; /* 0x1AC */
    s16 mdlId; /* 0x1B0: shown while it is down */
    float mdlRotY; /* 0x1B4 */
    float mdlScale; /* 0x1B8 */
    s32 itemF; /* 0x1BC: holds the item */
    s32 itemId; /* 0x1C0: the item's model */
    float itemScale; /* 0x1C4 */
    M626_PLAYERPARAM param; /* 0x1C8 */
};

/* A player's work (fn_1_4EA8) (size 0x23C) */
typedef struct M626Player_s {
    M626_OBJ obj; /* 0x000 */
    s32 playerNo; /* 0x224 */
    u32 charNo; /* 0x228 */
    s32 mode; /* 0x22C */
    s32 unk230; /* 0x230 */
    s32 time; /* 0x234: frame counter (fn_1_5FA4) */
    s32 voiceF; /* 0x238 */
} M626_PLAYER;

/* A character motion of a player (lbl_1_data_170) (size 0xC) */
typedef struct M626CharMot_s {
    u16 no; /* 0x00 */
    s16 ovlNo; /* 0x02: overlaid motion, -1 none */
    float shift; /* 0x04 */
    u32 attr; /* 0x08 */
} M626_CHARMOT;

/* A character's scale (lbl_1_data_2E4) (size 8) */
typedef struct M626CharScale_s {
    float x; /* 0x00 */
    float y; /* 0x04 */
} M626_CHARSCALE;

/* A COM parameter set (lbl_1_data_400) (size 0x10) */
typedef struct M626ComParam_s {
    float unk0; /* 0x00 */
    float unk4; /* 0x04 */
    float unk8; /* 0x08 */
    float unkC; /* 0x0C */
} M626_COMPARAM;

/* A model motion of an object definition (size 0xC) */
typedef struct M626MotDef_s {
    s32 dataNum; /* 0x00: -1 none, -2 ends */
    float shift; /* 0x04 */
    u32 attr; /* 0x08 */
} M626_MOTDEF;

/* An object definition (lbl_1_data_684), the table ends with num -1 (size 0x2C) */
typedef struct M626ObjDef_s {
    s32 num; /* 0x00 */
    s32 loadF; /* 0x04 */
    s32 type; /* 0x08 */
    s16 index; /* 0x0C */
    s16 layer; /* 0x0E */
    u32 attr; /* 0x10 */
    s32 shadow; /* 0x14 */
    s32 dataNum; /* 0x18 */
    M626_MOTDEF *mot; /* 0x1C */
    HuVecF *pos; /* 0x20 */
    float rotY; /* 0x24 */
    OMOBJ_FUNC func; /* 0x28 */
} M626_OBJDEF;

/* A shadow drawn under a model (fn_1_E1D8) (size 0xC) */
typedef struct M626Shadow_s {
    s32 dispF; /* 0x00 */
    float radius; /* 0x04 */
    HuVecF *pos; /* 0x08 */
} M626_SHADOW;

/* An object's work (fn_1_8D7C) (size 0x304) */
typedef struct M626Work_s {
    M626_OBJ obj; /* 0x000 */
    M626_OBJDEF *def; /* 0x224 */
    s32 index; /* 0x228 */
    s32 motCnt; /* 0x22C */
    HuVecF startPos; /* 0x230 */
    s32 mode; /* 0x23C */
    s32 time; /* 0x240 */
    s32 effNo; /* 0x244: next light of fn_1_9614 */
    u8 unk248[0x14]; /* 0x248 */
    HuVecF unk25C; /* 0x25C */
    HuVecF unk268; /* 0x268 */
    u8 unk274[0x84]; /* 0x274 */
    M626_SHADOW shadow; /* 0x2F8 */
} M626_WORK;

/* The object group's work (fn_1_8C50) (size 4) */
typedef struct M626ObjMan_s {
    s32 unk0; /* 0x00 */
} M626_OBJMAN;

/* The draw object's work (fn_1_BA34) (size 0x4) */
typedef struct M626DrawWork_s {
    GXColor color; /* 0x00 */
} M626_DRAWWORK;

/* The shadows' work (fn_1_CB70) (size 0xC8) */
typedef struct M626ShadowWork_s {
    M626_SHADOW *shadow[30]; /* 0x00 */
    float sinTbl[10]; /* 0x78 */
    float cosTbl[10]; /* 0xA0 */
} M626_SHADOWWORK;

/* A mark on the ground (fn_1_E114) (size 0x1C) */
typedef struct M626Mark_s {
    s32 mode; /* 0x00: 0 free, 2 grows, 3 shrinks */
    float radius; /* 0x04 */
    float alpha; /* 0x08 */
    u32 color; /* 0x0C */
    HuVecF pos; /* 0x10 */
} M626_MARK;

/* The marks' work (fn_1_C5D0) (size 0x4650) */
typedef struct M626MarkWork_s {
    M626_MARK mark[640]; /* 0x0000 */
    float sinTbl[10]; /* 0x4600 */
    float cosTbl[10]; /* 0x4628 */
} M626_MARKWORK;

/* A falling star (fn_1_CF84) (size 0x20) */
typedef struct M626Star_s {
    s32 mode; /* 0x00 */
    s32 time; /* 0x04 */
    HuVecF pos; /* 0x08 */
    HuVecF vel; /* 0x14 */
} M626_STAR;

/* The stars' work (fn_1_CF84) (size 0x4004) */
typedef struct M626StarWork_s {
    M626_STAR star[512]; /* 0x0000 */
    float rot; /* 0x4000 */
} M626_STARWORK;

/* The hit object's work (fn_1_E268) (size 0xC0) */
typedef struct M626HitWork_s {
    M626_HIT *actor[38]; /* 0x00 */
    M626_HIT *fixed[10]; /* 0x98 */
} M626_HITWORK;

/* m626.c */
extern s16 lbl_1_bss_0[4];
extern s16 lbl_1_bss_8[4];
extern s16 lbl_1_bss_10[4];
extern s16 lbl_1_bss_18[4];
extern s32 lbl_1_bss_20;
extern s32 lbl_1_bss_24;
extern s32 lbl_1_bss_28;
extern s32 lbl_1_bss_2C;
extern s32 lbl_1_bss_30;
extern OMOBJMAN *lbl_1_bss_34;

extern OM_CAMERA_VIEW lbl_1_data_0;
extern HuVecF lbl_1_data_1C;
extern HuVecF lbl_1_data_28;
extern GXColor lbl_1_data_34;
extern M626_FOG lbl_1_data_38[3]; /* day */
extern M626_FOG lbl_1_data_80[3]; /* night */
extern M626_SNDPARAM lbl_1_data_C8[2];
extern MGSEQ_PARAM lbl_1_data_110;

/* lib.c */
extern s32 lbl_1_bss_38[80];
extern s32 lbl_1_bss_178[80];
extern OMOBJ *lbl_1_bss_2B8;
extern OMOBJ *lbl_1_bss_2BC;
extern OMOBJ *lbl_1_bss_2C0;
extern OMOBJ *lbl_1_bss_2C4;
extern OMOBJ *lbl_1_bss_2C8;
extern HuVecF lbl_1_data_138;
extern GXColor lbl_1_data_144;

/* player.c */
extern s32 lbl_1_bss_2D0;
extern M626_OBJ *lbl_1_bss_2D4[8];
extern OMOBJ *lbl_1_bss_2F4[4];
extern OMOBJ *lbl_1_bss_304;
extern s32 lbl_1_data_148[10];
extern M626_CHARMOT lbl_1_data_170[12];
extern HuVecF lbl_1_data_200[12];
extern float lbl_1_data_290[15];
extern HuVecF lbl_1_data_2CC[2];
extern M626_CHARSCALE lbl_1_data_2E4[16];
extern M626_PLAYERPARAM lbl_1_data_364;
extern HuVecF lbl_1_data_3C0[2];
extern HuVecF lbl_1_data_3F4;
extern M626_COMPARAM lbl_1_data_400[6];
extern HuVecF lbl_1_data_460;

/* object.c */
extern s32 lbl_1_bss_308;
extern s32 lbl_1_bss_30C;
extern M626_HIT lbl_1_bss_310[3];
extern OMOBJ *lbl_1_bss_448[30];
extern OMOBJ *lbl_1_bss_4C0[128];
extern OMOBJ *lbl_1_bss_6C0;
extern M626_PLAYERPARAM lbl_1_data_470[2];
extern M626_MOTDEF lbl_1_data_528[14];
extern M626_MOTDEF lbl_1_data_5D0[15];
extern M626_OBJDEF lbl_1_data_684[8];
extern HuVecF lbl_1_data_7E4;
extern HuVecF lbl_1_data_80C[3];

/* draw.c, hit.c */
extern OMOBJ *lbl_1_bss_6C8;
extern OMOBJMAN *lbl_1_bss_6CC;
extern OMOBJ *lbl_1_bss_6D0;

/* m626.c */
void ObjectSetup(void);
void fn_1_2C4(s16 mode, s16 frameNo);
void fn_1_300(s16 mode, s16 frameNo);
void fn_1_374(s16 mode, s16 frameNo);
void fn_1_3AC(s16 mode, s16 frameNo);
void fn_1_3E4(s16 mode, s16 frameNo);
void fn_1_4A8(s16 mode, s16 frameNo);
void fn_1_52C(s16 mode, s16 frameNo);
void fn_1_6EC(s16 mode, s16 frameNo);
void fn_1_7C4(s16 mode, s16 frameNo);
void fn_1_7FC(s16 mode, s16 frameNo);
s32 fn_1_824(s16 mode, s16 frameNo);
void fn_1_82C(void);
s32 fn_1_830(s32 fileNo);
s32 fn_1_86C(void);
s32 fn_1_88C(s32 playerNo);
s32 fn_1_8A4(u32 no);
void fn_1_960(u32 playerNo, s32 no, s32 charNo);
void fn_1_998(u32 playerNo);
s32 fn_1_9B8(void);

/* lib.c */
void fn_1_A08(OMOBJMAN *objman);
void fn_1_AC8(void);
void fn_1_ACC(OMOBJ *obj);
void fn_1_AD0(OMOBJMAN *objman, HuVecF *pos, HuVecF *target, GXColor *color);
void fn_1_BD8(OMOBJ *obj);
void fn_1_C30(void);
void fn_1_D48(OMOBJ_FUNC hook);
void fn_1_D70(HuVecF *pos);
void fn_1_DD8(HuVecF *dir);
HuVecF *fn_1_E40(void);
void fn_1_E68(s32 r, s32 g, s32 b, s32 a);
void fn_1_EEC(OMOBJMAN *objman, M626_FOG *fogTbl);
void fn_1_FEC(OMOBJ *obj);
void fn_1_1044(s16 layerNo);
void fn_1_1138(OMOBJ_FUNC hook);
void fn_1_1178(float time);
void fn_1_11B8(OMOBJMAN *objman, u32 bits, float fov, float near, float far, float shadowDist, OM_CAMERA_VIEW *view);
void fn_1_1514(OMOBJ *obj);
void fn_1_1738(OMOBJ *obj, s32 bit, u32 no);
void fn_1_1BAC(HuVecF *dir, HuVecF *target, float fov, float dist);
s32 fn_1_1D3C(u32 bits);
void fn_1_1D80(M626_CAMHOOK hook);
void fn_1_1DA8(u32 bits, float aspect);
void fn_1_1E1C(u32 bits, float x, float y, float w, float h);
void fn_1_1E9C(float fov);
void fn_1_1ECC(HuVecF *dir);
HuVecF *fn_1_1F1C(void);
void fn_1_1F4C(u8 r, u8 g, u8 b);
void fn_1_1F84(u32 bits, void *data);
s32 fn_1_203C(u32 bits);
double fn_1_20C0(M626_FIT *fit, M626_SPHERE *sphere, s32 num, HuVecF *out);
void fn_1_2608(OMOBJMAN *objman, M626_SNDPARAM *paramTbl);
void fn_1_26A4(OMOBJ *obj);
void fn_1_270C(OMOBJ *obj);
void fn_1_2764(OMOBJ *obj);
void fn_1_2834(OMOBJ_FUNC hook);
s32 fn_1_2874(float x);
s32 fn_1_28A0(u32 bits, float x);
s32 fn_1_29BC(HuVecF *pos);
s32 fn_1_29E8(u32 bits, HuVecF *pos);
s32 fn_1_2BDC(HuVecF *pos);
s32 fn_1_2C08(u32 bits, HuVecF *pos);
s32 fn_1_2E6C(s32 seNo, HuVecF *pos);
s32 fn_1_2EA0(u32 bits, s32 seNo, HuVecF *pos);
s32 fn_1_3340(s32 seNo, HuVecF *pos);
s32 fn_1_3374(u32 bits, s32 seNo, HuVecF *pos);
s32 fn_1_35B4(s32 seNo, HuVecF *pos, s32 panF, s32 volF);
s32 fn_1_35F8(u32 bits, s32 seNo, HuVecF *pos, s32 panF, s32 volF);
void fn_1_3AF4(s32 seNo, s32 seId, HuVecF *pos, s32 panF, s32 volF);
void fn_1_3B40(u32 bits, s32 seNo, s32 seId, HuVecF *pos, s32 panF, s32 volF);
void fn_1_3BB8(void);
s32 fn_1_3C10(s32 dataNum);
s32 fn_1_3C94(s32 dataNum);
s32 fn_1_3D9C(s32 modelId, s32 dataNum);
float fn_1_3EAC(float start, float end, float t);
float fn_1_3FC8(float start, float end);
float fn_1_407C(HuVecF *a, HuVecF *b);
float fn_1_4118(HuVecF *a, HuVecF *b);
void fn_1_4284(HuVecF *a, HuVecF *b, float t, HuVecF *out);

/* player.c */
void fn_1_42DC(OMOBJMAN *objman);
void fn_1_44D4(void);
void fn_1_44F8(OMOBJ *obj);
void fn_1_4548(OMOBJ *obj);
void fn_1_45F8(M626_OBJ *work);
void fn_1_48C4(M626_OBJ *work);
void fn_1_4B90(M626_OBJ *work);
void fn_1_4CC8(M626_OBJ *work);
void fn_1_4CE0(M626_OBJ *work);
void fn_1_4CE4(M626_OBJ *work);
void fn_1_4EA8(OMOBJ *obj);
void fn_1_53F4(OMOBJ *obj);
s32 fn_1_552C(M626_OBJ *work);
s32 fn_1_57A8(M626_OBJ *work);
s32 fn_1_5C20(M626_OBJ *work);
s32 fn_1_5E88(M626_OBJ *work);
void fn_1_5FA4(OMOBJ *obj);
void fn_1_6040(OMOBJ *obj, s32 seNo);
void fn_1_60C4(OMOBJ *obj);
void fn_1_6120(M626_OBJ *work);
void fn_1_613C(M626_OBJ *work, s32 motNo, float speed);
void fn_1_6148(OMOBJ *obj);
void fn_1_61CC(OMOBJ *obj, s32 motNo);
BOOL fn_1_63A8(OMOBJ *obj);
BOOL fn_1_6414(OMOBJ *obj);
void fn_1_6474(M626_OBJ *work);
s32 fn_1_6728(M626_OBJ *work, HuVecF *pos, float rotY, float speed);
void fn_1_6D28(M626_OBJ *work);
BOOL fn_1_7050(M626_HIT *hit, M626_HIT *other);
void fn_1_71AC(M626_OBJ *work);
void fn_1_723C(M626_OBJ *work, M626_COMFUNC func);
s32 fn_1_7264(M626_OBJ *work, HuVecF *pos, float rotY, float mag);
void fn_1_7648(M626_OBJ *work);
void fn_1_7708(M626_OBJ *work);
void fn_1_7808(M626_OBJ *work);
void fn_1_78DC(M626_OBJ *work);
s32 fn_1_797C(M626_OBJ *work);
s32 fn_1_7C44(M626_OBJ *work);
s32 fn_1_7F30(M626_OBJ *work, float x);
void fn_1_8570(M626_OBJ *work);
void fn_1_85A4(M626_OBJ *work, s32 modelId);
M626_OBJ *fn_1_879C(u32 team, M626_OBJ *work, HuVecF *pos, float angle, float range, float dist, u32 flag);
s32 fn_1_8ADC(u32 team);
s32 fn_1_8B58(s32 playerNo);
s32 fn_1_8B90(s32 playerNo);
s32 fn_1_8BD0(u32 team);

/* object.c */
void fn_1_8C50(OMOBJMAN *objman);
void fn_1_8D40(void);
void fn_1_8D44(OMOBJ *obj);
void fn_1_8D54(OMOBJ *obj);
void fn_1_8D7C(OMOBJMAN *objman, M626_OBJDEF *def);
void fn_1_9020(OMOBJ *obj);
OMOBJ *fn_1_9074(s32 type, s32 index);
void fn_1_90FC(OMOBJ *obj, s32 motNo);
BOOL fn_1_9208(OMOBJ *obj);
BOOL fn_1_9270(s32 type, s32 index, char *name, HuVecF *pos, HuVecF *rot);
void fn_1_93AC(OMOBJ *obj);
void fn_1_93E4(OMOBJ *obj);
void fn_1_94B4(OMOBJ *obj);
void fn_1_9560(OMOBJ *obj);
void fn_1_9564(OMOBJ *obj);
void fn_1_9614(OMOBJ *obj);
void fn_1_97A8(OMOBJ *obj);
void fn_1_9970(OMOBJ *obj);
void fn_1_9974(OMOBJ *obj);
void fn_1_9A80(OMOBJ *obj);
void fn_1_9A84(OMOBJ *obj);
void fn_1_9BA0(OMOBJ *obj);
void fn_1_9CD4(OMOBJ *obj);
void fn_1_9D24(OMOBJ *obj);
void fn_1_9DB8(OMOBJ *obj);
void fn_1_9E18(OMOBJ *obj);
void fn_1_9FF8(OMOBJ *obj);
void fn_1_A17C(OMOBJ *obj, s32 num);
BOOL fn_1_A218(M626_HIT *hit, M626_HIT *other);
void fn_1_A2AC(OMOBJ *obj);
void fn_1_A318(OMOBJ *obj);
void fn_1_A398(OMOBJ *obj);
void fn_1_A680(OMOBJ *obj);
s32 fn_1_A87C(OMOBJ *obj);
void fn_1_B288(OMOBJ *obj);
void fn_1_B494(OMOBJ *obj);
void fn_1_B55C(u32 team, HuVecF *pos, HuVecF *vel, OMOBJ *skipObj);
s32 fn_1_B62C(u32 team, HuVecF *pos, float rotY, float range, float dist);
M626_WORK *fn_1_B998(s32 no);
s32 fn_1_BA10(void);

/* draw.c */
void fn_1_BA34(OMOBJMAN *objman);
void fn_1_BADC(void);
void fn_1_BAE0(OMOBJ *obj);
void fn_1_BB3C(OMOBJ *obj);
void fn_1_BB74(OMOBJ *obj);
void fn_1_BC80(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx);
void fn_1_BE74(OMOBJ *obj);
void fn_1_BF80(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx);
void fn_1_C0FC(OMOBJ *obj);
void fn_1_C278(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx);
void fn_1_C5D0(OMOBJ *obj);
void fn_1_C70C(OMOBJ *obj);
void fn_1_C8B0(HU3D_MODEL *model, Mtx *mtx);
void fn_1_CB70(OMOBJ *obj);
void fn_1_CCAC(HU3D_MODEL *model, Mtx *mtx);
void fn_1_CF84(OMOBJ *obj);
void fn_1_D1D8(OMOBJ *obj);
void fn_1_D7AC(HU3D_MODEL *model, Mtx *mtx);
void fn_1_DBC0(HuVecF *pos, HuVecF *vel);
void fn_1_DC84(HuVecF *pos, HuVecF *vel);
void fn_1_DD48(s32 num, float radius, HuVecF *pos);
void fn_1_E068(HuVecF *pos);
void fn_1_E114(HuVecF *pos, float radius);
void fn_1_E1D8(M626_SHADOW *shadow);

/* hit.c */
void fn_1_E268(OMOBJMAN *objman);
void fn_1_E2F0(void);
void fn_1_E2F4(OMOBJ *obj);
void fn_1_E304(OMOBJ *obj);
BOOL fn_1_E56C(M626_HITCAP *col, M626_HITCAP *other);
BOOL fn_1_E994(M626_HITCAP *col, M626_HITOVAL *field);
BOOL fn_1_EC80(M626_HITCAP *col, M626_HITBOX *field);
BOOL fn_1_ED80(M626_HITCAP *col, M626_HITMESH *mesh);
void fn_1_F190(M626_HITCAP *col);
BOOL fn_1_F264(HuVecF *start, HuVecF *end, HuVecF *otherStart, HuVecF *otherEnd, HuVecF *out, HuVecF *otherOut);
void fn_1_F598(HuVecF *start, HuVecF *dir, HuVecF *pos, s32 lineF, HuVecF *out, float *t);
void fn_1_F73C(HuVecF *start, HuVecF *end, HuVecF *dir, HuVecF *otherStart, HuVecF *otherEnd, HuVecF *otherDir, HuVecF *out, HuVecF *otherOut);
void fn_1_FC4C(HuVecF *start, HuVecF *dir, HuVecF *otherStart, HuVecF *otherDir, float t, float otherT, HuVecF *out, HuVecF *otherOut);
s32 fn_1_10598(M626_HIT *hit);
s32 fn_1_10610(M626_HIT *hit);
void fn_1_10688(s32 no);
M626_HIT *fn_1_106EC(s32 no);
void fn_1_1075C(M626_HITMESH *mesh, HSF_OBJECT *objs, s32 num);
void fn_1_10A1C(M626_HITMESH *mesh, s16 modelId);
void fn_1_10A74(M626_HITMESH *mesh, HSF_OBJECT *obj);
void fn_1_10AA8(M626_HITMESH *mesh);
BOOL fn_1_10EA0(M626_HITMESH *mesh, HuVecF *pos);

#endif
