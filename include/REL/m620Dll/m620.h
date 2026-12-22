#ifndef _REL_M620DLL_M620_H
#define _REL_M620DLL_M620_H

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

/* One camera of the camera object (fn_1_192C), one per camera bit (size 0xA8) */
typedef struct M620Camera_s {
    s32 motF; /* 0x00: a camera motion runs (fn_1_26F8) */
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
} M620_CAMERA;

typedef void (*M620_CAMHOOK)(OMOBJ *obj, s32 bit, u32 no);

/* The camera object's work (fn_1_192C) (size 0xAA0) */
typedef struct M620CamWork_s {
    u32 bits; /* 0x00 */
    float shadowDist; /* 0x04: > 0 recreates the shadow every frame */
    float shadowFov; /* 0x08 */
    HuVecF shadowDir; /* 0x0C */
    GXColor shadowCol; /* 0x18 */
    M620_CAMHOOK hook; /* 0x1C */
    M620_CAMERA cam[16]; /* 0x20 */
} M620_CAMWORK;

/* The global light object's work (fn_1_1244) (size 0x30) */
typedef struct M620Light_s {
    s16 lightId; /* 0x00 */
    OMOBJ_FUNC hook; /* 0x04 */
    HuVecF pos; /* 0x08 */
    HuVecF target; /* 0x14 */
    HuVecF dir; /* 0x20 */
    GXColor color; /* 0x2C */
} M620_LIGHT;

/* A fog table entry (fn_1_1660), the table ends with layer -1 (size 0x18) */
typedef struct M620Fog_s {
    s32 layer; /* 0x00 */
    s32 camBit; /* 0x04 */
    s32 type; /* 0x08 */
    float start; /* 0x0C */
    float end; /* 0x10 */
    GXColor color; /* 0x14 */
} M620_FOG;

/* The fog object's work (fn_1_1660) (size 0xC) */
typedef struct M620FogWork_s {
    M620_FOG *fogTbl; /* 0x00 */
    OMOBJ_FUNC hook; /* 0x04 */
    float time; /* 0x08 */
} M620_FOGWORK;

/* A sound area entry (lbl_1_data_38), the table ends with bits 0 (size 0x24) */
typedef struct M620SndParam_s {
    u32 bits; /* 0x00: camera bits */
    s32 panMin; /* 0x04 */
    s32 panMax; /* 0x08 */
    s32 volMin; /* 0x0C */
    s32 volMid; /* 0x10 */
    s32 volMax; /* 0x14 */
    float far; /* 0x18 */
    float mid; /* 0x1C */
    float near; /* 0x20 */
} M620_SNDPARAM;

/* A followed sound effect (fn_1_42B4) (size 0x18) */
typedef struct M620Snd_s {
    s32 seId; /* 0x00 */
    s32 seNo; /* 0x04 */
    u32 bits; /* 0x08 */
    s32 panF; /* 0x0C */
    s32 volF; /* 0x10 */
    HuVecF *pos; /* 0x14 */
} M620_SND;

/* The sound object's work (fn_1_2D7C) (size 0x608) */
typedef struct M620SndWork_s {
    M620_SNDPARAM *paramTbl; /* 0x00 */
    OMOBJ_FUNC hook; /* 0x04 */
    M620_SND snd[64]; /* 0x08 */
} M620_SNDWORK;

/* The camera fit parameters (fn_1_2834) */
typedef struct M620Fit_s {
    HuVecF dir; /* 0x00 */
    HuVecF up; /* 0x0C */
    float fov; /* 0x18 */
    s32 w; /* 0x1C */
    s32 h; /* 0x20 */
    s32 marginX; /* 0x24 */
    s32 marginY; /* 0x28 */
} M620_FIT;

/* A sphere to keep in view (fn_1_2834) (size 0x10) */
typedef struct M620Sphere_s {
    HuVecF pos; /* 0x00 */
    float radius; /* 0x0C */
} M620_SPHERE;

/* The player parameters (lbl_1_data_17C) (size 0x30) */
typedef struct M620PlayerParam_s {
    float radius; /* 0x00 */
    float height; /* 0x04 */
    float speed; /* 0x08 */
    s32 standMot; /* 0x0C */
    s32 runMot; /* 0x10 */
    float runSpeed; /* 0x14 */
    s32 unk18; /* 0x18 */
    float unk1C; /* 0x1C */
    s32 readyMot; /* 0x20 */
    s32 pushMot; /* 0x24 */
    s32 winMot; /* 0x28 */
    s32 loseMot; /* 0x2C */
} M620_PLAYERPARAM;

typedef union M620Hit_u M620_HIT;
typedef BOOL (*M620_HITHOOK)(M620_HIT *hit, M620_HIT *other);

/* A cylinder (type 1) of the hit list (fn_1_FFCC) (size 0x38) */
typedef struct M620HitCyl_s {
    u32 type; /* 0x00 */
    u32 mask; /* 0x04 */
    u32 kind; /* 0x08: with no, the key of fn_1_10118 */
    s32 no; /* 0x0C */
    s32 attr; /* 0x10 */
    OMOBJ *obj; /* 0x14 */
    OMOBJ *unk18; /* 0x18: never hits this object */
    OMOBJ_FUNC hook; /* 0x1C */
    HuVecF *pos; /* 0x20 */
    float bottom; /* 0x24 */
    float height; /* 0x28 */
    float radius; /* 0x2C */
    float range; /* 0x30 */
    s32 unk34; /* 0x34 */
} M620_HITCYL;

/* An ellipse (attr 11) of the hit list (fn_1_FC68) (size 0x38) */
typedef struct M620HitOval_s {
    s32 type; /* 0x00 */
    u32 mask; /* 0x04 */
    u32 kind; /* 0x08 */
    s32 no; /* 0x0C */
    s32 attr; /* 0x10 */
    OMOBJ *obj; /* 0x14 */
    OMOBJ *unk18; /* 0x18: never hits this object */
    OMOBJ_FUNC hook; /* 0x1C */
    HuVecF pos; /* 0x20 */
    float radiusX; /* 0x2C */
    float radiusZ; /* 0x30 */
    s32 insideF; /* 0x34: keeps the balls inside */
} M620_HITOVAL;

/* A ball (type 0) of the hit list (fn_1_FF54) (size 0x40) */
typedef struct M620HitBall_s {
    u32 type; /* 0x00 */
    u32 mask; /* 0x04 */
    u32 kind; /* 0x08 */
    s32 no; /* 0x0C */
    s32 attr; /* 0x10 */
    OMOBJ *obj; /* 0x14 */
    OMOBJ *unk18; /* 0x18: never hits this object */
    OMOBJ_FUNC hook; /* 0x1C */
    M620_HITHOOK hitHook; /* 0x20 */
    HuVecF *pos; /* 0x24 */
    HuVecF *vel; /* 0x28 */
    HuVecF oldPos; /* 0x2C */
    float radius; /* 0x38 */
    float unk3C; /* 0x3C */
} M620_HITBALL;

union M620Hit_u {
    M620_HITCYL cyl;
    M620_HITBALL ball;
    M620_HITOVAL oval;
};

/* The common head of a player's and an object's work (size 0x10C) */
typedef struct M620Obj_s {
    M620_HIT hit; /* 0x00 */
    u32 camNo; /* 0x40 */
    s32 unk44; /* 0x44 */
    s32 unk48; /* 0x48 */
    s32 padF; /* 0x4C: reads its pad */
    HuVecF pos; /* 0x50 */
    HuVecF vel; /* 0x5C */
    HuVecF rot; /* 0x68 */
    float moveDist; /* 0x74: distance since the last step sound (fn_1_8FC8) */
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
    u8 unkA0[0x10]; /* 0xA0 */
    s32 unkB0; /* 0xB0: frame counter (fn_1_4BD0) */
    s32 comF; /* 0xB4 */
    u32 comDif; /* 0xB8 */
    s32 comMode; /* 0xBC */
    s32 comTime; /* 0xC0 */
    s32 shiftF; /* 0xC4 */
    s32 unkC8; /* 0xC8 */
    u8 unkCC[8]; /* 0xCC */
    s32 pushF; /* 0xD4: the player has pushed its button (fn_1_5FFC) */
    s32 actTime; /* 0xD8 */
    M620_PLAYERPARAM param; /* 0xDC */
} M620_OBJ;

/* A player's work (fn_1_4D68) (size 0x124) */
typedef struct M620Player_s {
    M620_OBJ obj; /* 0x00 */
    u32 playerNo; /* 0x10C */
    s32 charNo; /* 0x110 */
    s32 mode; /* 0x114 */
    s32 unk118; /* 0x118 */
    s32 time; /* 0x11C: frame counter (fn_1_5B60) */
    s32 voiceF; /* 0x120 */
} M620_PLAYER;

/* A character motion of a player (lbl_1_data_E8) (size 0xC) */
typedef struct M620CharMot_s {
    u16 no; /* 0x00 */
    s16 ovlNo; /* 0x02: overlaid motion, -1 none */
    float shift; /* 0x04 */
    u32 attr; /* 0x08 */
} M620_CHARMOT;

/* A COM parameter set (lbl_1_data_1AC) (size 0x10) */
typedef struct M620ComParam_s {
    s32 waitMin; /* 0x00 */
    s32 waitRange; /* 0x04 */
    float rate; /* 0x08 */
    s32 num; /* 0x0C: pushes at once with more objects than this under its block */
} M620_COMPARAM;

/* A model motion of an object definition (size 0xC) */
typedef struct M620MotDef_s {
    s32 dataNum; /* 0x00: -1 none, -2 ends */
    float shift; /* 0x04 */
    u32 attr; /* 0x08 */
} M620_MOTDEF;

/* An object definition (lbl_1_data_280), the table ends with num -1 (size 0x2C) */
typedef struct M620ObjDef_s {
    s32 num; /* 0x00 */
    s32 loadF; /* 0x04 */
    s32 type; /* 0x08 */
    s16 index; /* 0x0C */
    s16 layer; /* 0x0E */
    u32 attr; /* 0x10 */
    s32 shadow; /* 0x14 */
    s32 dataNum; /* 0x18 */
    M620_MOTDEF *mot; /* 0x1C */
    HuVecF *pos; /* 0x20 */
    float rotY; /* 0x24 */
    OMOBJ_FUNC func; /* 0x28 */
} M620_OBJDEF;

/* A shadow drawn under a model (fn_1_E4E0) (size 0x10) */
typedef struct M620Shadow_s {
    s32 dispF; /* 0x00 */
    s32 type; /* 0x04 */
    float radius; /* 0x08 */
    HuVecF *pos; /* 0x0C */
} M620_SHADOW;

/* An object's work (fn_1_65FC) (size 0x210) */
typedef struct M620Work_s {
    M620_OBJ obj; /* 0x00 */
    M620_OBJDEF *def; /* 0x10C */
    s32 index; /* 0x110 */
    s32 motCnt; /* 0x114 */
    HuVecF startPos; /* 0x118 */
    s32 mode; /* 0x124 */
    s32 unk128; /* 0x128 */
    s32 time; /* 0x12C */
    s32 unk130; /* 0x130 */
    s32 state; /* 0x134: a block's push request; an animal's fate: -1 none, 0 under a block, 1 counted */
    s32 stateNo; /* 0x138: a block's landed flag; the block over an animal */
    s32 unk13C; /* 0x13C */
    s32 unk140; /* 0x140 */
    union {
        HuVecF rope[2]; /* 0x144: a block's rope ends */
        struct {
            float texX; /* 0x144: the water's texture position */
            float texY; /* 0x148 */
        };
    };
    u8 unk15C[0x84]; /* 0x15C */
    float effTime; /* 0x1E0 */
    s32 score; /* 0x1E4 */
    float unk1E8; /* 0x1E8 */
    float unk1EC; /* 0x1EC */
    s32 shadowMapF; /* 0x1F0 */
    M620_SHADOW shadow; /* 0x1F4 */
    s32 ropeId[2]; /* 0x204 */
    s32 seF; /* 0x20C */
} M620_WORK;

/* The object group's work (fn_1_64A8) (size 8) */
typedef struct M620ObjMan_s {
    s32 mode; /* 0x00 */
    s32 time; /* 0x04 */
} M620_OBJMAN;

/* The shadow model's hook data (fn_1_BF14) (size 0x10C) */
typedef struct M620ShadowWork_s {
    M620_SHADOW *list[35]; /* 0x00 */
    float sinTbl[16]; /* 0x8C */
    float cosTbl[16]; /* 0xCC */
} M620_SHADOWWORK;

/* A point of a rope (size 0x24) */
typedef struct M620Node_s {
    HuVecF pos; /* 0x00 */
    HuVecF oldPos; /* 0x0C */
    HuVecF vel; /* 0x18 */
} M620_NODE;

/* A rope (fn_1_C9D0) (size 0x494) */
typedef struct M620Rope_s {
    s32 type; /* 0x00: texture, -1 unused */
    s32 stiffF; /* 0x04: keeps the length of each piece both ways */
    s32 ringNo; /* 0x08: the ring it hangs over, -1 none */
    float length; /* 0x0C */
    s32 endF; /* 0x10: the last point is held */
    M620_NODE node[32]; /* 0x14 */
} M620_ROPE;

/* The rope model's hook data (fn_1_C358) (size 0x24B0) */
typedef struct M620RopeWork_s {
    ANIMDATA *anim[4]; /* 0x00 */
    M620_ROPE rope[8]; /* 0x10 */
} M620_ROPEWORK;

/* The collision object's work (fn_1_F0F4) (size 0xC4) */
typedef struct M620HitWork_s {
    M620_HIT *actor[39]; /* 0x00 */
    M620_HIT *fixed[10]; /* 0x9C */
} M620_HITWORK;

/* A player's score display (size 0xC) */
typedef struct M620ScoreEntry_s {
    s32 value; /* 0x00 */
    s16 boxId; /* 0x04 */
    MGSCORE *score; /* 0x08 */
} M620_SCOREENTRY;

/* The score object's work (fn_1_ECB4) (size 0x34) */
typedef struct M620ScoreWork_s {
    s32 mode; /* 0x00 */
    M620_SCOREENTRY entry[4]; /* 0x04 */
} M620_SCOREWORK;

/* m620.c */
extern OM_CAMERA_VIEW lbl_1_bss_0;
extern float lbl_1_bss_1C;
extern float lbl_1_bss_20;
extern s16 lbl_1_bss_24[4];
extern s16 lbl_1_bss_2C[4];
extern s16 lbl_1_bss_34[4];
extern s16 lbl_1_bss_3C[4];
extern s32 lbl_1_bss_44;
extern s32 lbl_1_bss_48;
extern s32 lbl_1_bss_4C;
extern s32 lbl_1_bss_50;
extern s32 lbl_1_bss_54;
extern s32 lbl_1_bss_58;
extern s32 lbl_1_bss_5C;
extern s32 lbl_1_bss_60;
extern s32 lbl_1_bss_64;
extern s32 lbl_1_bss_68;
extern OMOBJMAN *lbl_1_bss_6C;
extern OM_CAMERA_VIEW lbl_1_data_0;
extern HuVecF lbl_1_data_1C;
extern HuVecF lbl_1_data_28;
extern GXColor lbl_1_data_34;
extern M620_SNDPARAM lbl_1_data_38[2];
extern MGSEQ_PARAM lbl_1_data_80;
extern HuVecF lbl_1_data_A8;
extern HuVecF lbl_1_data_B4;

/* lib.c */
extern s32 lbl_1_bss_70[80];
extern s32 lbl_1_bss_1B0[80];
extern OMOBJ *lbl_1_bss_2F0;
extern OMOBJ *lbl_1_bss_2F4;
extern OMOBJ *lbl_1_bss_2F8;
extern OMOBJ *lbl_1_bss_2FC;
extern OMOBJ *lbl_1_bss_300;
extern HuVecF lbl_1_data_C0;
extern GXColor lbl_1_data_CC;

/* player.c */
extern s32 lbl_1_bss_308;
extern s32 lbl_1_bss_30C;
extern M620_OBJ *lbl_1_bss_310[4];
extern OMOBJ *lbl_1_bss_320[4];
extern OMOBJ *lbl_1_bss_330;
extern s32 lbl_1_data_D0[6];
extern M620_CHARMOT lbl_1_data_E8[6];
extern HuVecF lbl_1_data_130[4];
extern float lbl_1_data_160[7];
extern M620_PLAYERPARAM lbl_1_data_17C;
extern M620_COMPARAM lbl_1_data_1AC[4];

/* object.c: 4 blocks, 35 animals */
extern M620_HIT lbl_1_bss_338[1];
extern s32 lbl_1_bss_378; /* sound effect waits, 378 to 384 */
extern s32 lbl_1_bss_37C;
extern s32 lbl_1_bss_380;
extern s32 lbl_1_bss_384;
extern HuVecF lbl_1_bss_388; /* the animals' centre */
extern s32 lbl_1_bss_394[4];
extern s32 lbl_1_bss_3A4;
extern s32 lbl_1_bss_3A8;
extern OMOBJ *lbl_1_bss_3AC[35];
extern OMOBJ *lbl_1_bss_438[4];
extern OMOBJ *lbl_1_bss_448[128];
extern OMOBJ *lbl_1_bss_648;
extern HuVecF lbl_1_data_1F0;
extern M620_MOTDEF lbl_1_data_1FC[5];
extern M620_MOTDEF lbl_1_data_238[5];
extern M620_OBJDEF lbl_1_data_280[14];
extern HuVecF lbl_1_data_4E8[2];
extern GXColor lbl_1_data_500;
extern float lbl_1_data_504[2][3];
extern float lbl_1_data_51C[4];
extern HuVecF lbl_1_data_52C[4];
extern HuVecF lbl_1_data_55C[4];
extern HuVecF lbl_1_data_58C[4];
extern HuVecF lbl_1_data_5BC[4];
extern HuVecF lbl_1_data_5EC[4];
extern HuVecF lbl_1_data_61C[4];
extern HuVecF lbl_1_data_64C[5];
extern HuVecF lbl_1_data_688[2];
extern HuVecF lbl_1_data_6A0;

void ObjectSetup(void);
void fn_1_2E8(s16 mode, s16 frameNo);
void fn_1_324(s16 mode, s16 frameNo);
void fn_1_5C8(s16 mode, s16 frameNo);
void fn_1_600(s16 mode, s16 frameNo);
void fn_1_638(s16 mode, s16 frameNo);
void fn_1_684(s16 mode, s16 frameNo);
void fn_1_708(s16 mode, s16 frameNo);
void fn_1_9E0(s16 mode, s16 frameNo);
void fn_1_AB8(s16 mode, s16 frameNo);
void fn_1_AF0(s16 mode, s16 frameNo);
s32 fn_1_B1C(s16 mode, s16 frameNo);
void fn_1_B24(void);
void fn_1_B58(OM_CAMERA_VIEW *a, OM_CAMERA_VIEW *b, OM_CAMERA_VIEW *out, float t);
void fn_1_BF0(OMOBJ *obj, s32 bit, u32 no);
s32 fn_1_FB8(s32 fileNo);
s32 fn_1_FC0(void);
s32 fn_1_FD0(void);
s32 fn_1_FE0(void);
s32 fn_1_1000(s32 playerNo);
s32 fn_1_1018(u32 no);
void fn_1_10D4(u32 playerNo, s32 no, s32 charNo);
void fn_1_110C(u32 playerNo);
s32 fn_1_112C(void);
void fn_1_117C(OMOBJMAN *objman);
void fn_1_123C(void);
void fn_1_1240(OMOBJ *obj);
void fn_1_1244(OMOBJMAN *objman, HuVecF *pos, HuVecF *target, GXColor *color);
void fn_1_134C(OMOBJ *obj);
void fn_1_13A4(void);
void fn_1_14BC(OMOBJ_FUNC hook);
void fn_1_14E4(HuVecF *pos);
void fn_1_154C(HuVecF *dir);
HuVecF *fn_1_15B4(void);
void fn_1_15DC(s32 r, s32 g, s32 b, s32 a);
void fn_1_1660(OMOBJMAN *objman, M620_FOG *fogTbl);
void fn_1_1760(OMOBJ *obj);
void fn_1_17B8(s16 layerNo);
void fn_1_18AC(OMOBJ_FUNC hook);
void fn_1_18EC(float time);
void fn_1_192C(OMOBJMAN *objman, u32 bits, float fov, float near, float far, float shadowDist, OM_CAMERA_VIEW *view);
void fn_1_1C88(OMOBJ *obj);
void fn_1_1EAC(OMOBJ *obj, s32 bit, u32 no);
void fn_1_2320(HuVecF *dir, HuVecF *target, float fov, float dist);
s32 fn_1_24B0(u32 bits);
void fn_1_24F4(M620_CAMHOOK hook);
void fn_1_251C(u32 bits, float aspect);
void fn_1_2590(u32 bits, float x, float y, float w, float h);
void fn_1_2610(float fov);
void fn_1_2640(HuVecF *dir);
HuVecF *fn_1_2690(void);
void fn_1_26C0(u8 r, u8 g, u8 b);
void fn_1_26F8(u32 bits, void *data);
s32 fn_1_27B0(u32 bits);
double fn_1_2834(M620_FIT *fit, M620_SPHERE *sphere, s32 num, HuVecF *out);
void fn_1_2D7C(OMOBJMAN *objman, M620_SNDPARAM *paramTbl);
void fn_1_2E18(OMOBJ *obj);
void fn_1_2E80(OMOBJ *obj);
void fn_1_2ED8(OMOBJ *obj);
void fn_1_2FA8(OMOBJ_FUNC hook);
s32 fn_1_2FE8(float x);
s32 fn_1_3014(u32 bits, float x);
s32 fn_1_3130(HuVecF *pos);
s32 fn_1_315C(u32 bits, HuVecF *pos);
s32 fn_1_3350(HuVecF *pos);
s32 fn_1_337C(u32 bits, HuVecF *pos);
s32 fn_1_35E0(s32 seNo, HuVecF *pos);
s32 fn_1_3614(u32 bits, s32 seNo, HuVecF *pos);
s32 fn_1_3AB4(s32 seNo, HuVecF *pos);
s32 fn_1_3AE8(u32 bits, s32 seNo, HuVecF *pos);
s32 fn_1_3D28(s32 seNo, HuVecF *pos, s32 panF, s32 volF);
s32 fn_1_3D6C(u32 bits, s32 seNo, HuVecF *pos, s32 panF, s32 volF);
void fn_1_4268(s32 seNo, s32 seId, HuVecF *pos, s32 panF, s32 volF);
void fn_1_42B4(u32 bits, s32 seNo, s32 seId, HuVecF *pos, s32 panF, s32 volF);
void fn_1_432C(void);
s32 fn_1_4384(s32 dataNum);
s32 fn_1_4408(s32 dataNum);
s32 fn_1_4510(s32 modelId, s32 dataNum);
float fn_1_4620(float start, float end, float t);
float fn_1_473C(float start, float end);
float fn_1_47F0(HuVecF *a, HuVecF *b);
float fn_1_488C(HuVecF *a, HuVecF *b);
void fn_1_49F8(HuVecF *a, HuVecF *b, float t, HuVecF *out);
void fn_1_4A50(OMOBJMAN *objman);
void fn_1_4B4C(void);
void fn_1_4B70(OMOBJ *obj);
void fn_1_4BD0(OMOBJ *obj);
void fn_1_4C98(M620_OBJ *work);
void fn_1_4C9C(M620_OBJ *work);
void fn_1_4D68(OMOBJ *obj);
void fn_1_502C(OMOBJ *obj);
s32 fn_1_516C(M620_OBJ *work);
s32 fn_1_52CC(M620_OBJ *work);
s32 fn_1_5724(M620_OBJ *work);
s32 fn_1_5A50(M620_OBJ *work);
void fn_1_5B60(OMOBJ *obj);
void fn_1_5BE4(OMOBJ *obj, s32 seNo);
void fn_1_5C68(OMOBJ *obj);
void fn_1_5CC4(M620_OBJ *work);
void fn_1_5CE0(M620_OBJ *work, s32 motNo, float speed);
void fn_1_5CEC(OMOBJ *obj);
void fn_1_5D54(OMOBJ *obj, s32 motNo);
BOOL fn_1_5F30(OMOBJ *obj);
void fn_1_5FFC(M620_OBJ *work);
void fn_1_6094(M620_OBJ *work);
void fn_1_6314(M620_OBJ *work);
void fn_1_6348(M620_OBJ *work, s32 modelId);
void fn_1_63A0(u32 playerNo, HuVecF *pos);
void fn_1_6434(s32 playerNo);
void fn_1_64A8(OMOBJMAN *objman);
void fn_1_65C0(void);
void fn_1_65C4(OMOBJ *obj);
void fn_1_65D4(OMOBJ *obj);
void fn_1_65FC(OMOBJMAN *objman, M620_OBJDEF *def);
void fn_1_68A0(OMOBJ *obj);
OMOBJ *fn_1_68F4(s32 type, s32 index);
void fn_1_697C(OMOBJ *obj, s32 motNo);
BOOL fn_1_6A88(OMOBJ *obj);
BOOL fn_1_6AF0(s32 type, s32 index, char *name, HuVecF *pos, HuVecF *rot);
void fn_1_6C2C(OMOBJ *obj);
void fn_1_6C64(OMOBJ *obj);
void fn_1_6D20(OMOBJ *obj);
void fn_1_6DCC(OMOBJ *obj);
void fn_1_6DD0(OMOBJ *obj);
void fn_1_6EB0(OMOBJ *obj);
void fn_1_6EB4(OMOBJ *obj);
void fn_1_6F84(OMOBJ *obj);
void fn_1_7008(OMOBJ *obj);
void fn_1_7018(OMOBJ *obj);
void fn_1_7090(OMOBJ *obj);
void fn_1_70D0(OMOBJ *obj);
void fn_1_7130(OMOBJ *obj);
void fn_1_73A0(OMOBJ *obj);
void fn_1_7868(OMOBJ *obj);
void fn_1_78C0(OMOBJ *obj);
void fn_1_7AB8(OMOBJ *obj);
void fn_1_7B64(OMOBJ *obj);
void fn_1_7BC4(void);
void fn_1_7E98(void);
s32 fn_1_80F8(void);
void fn_1_8270(void);
void fn_1_8374(OMOBJ *obj);
void fn_1_89BC(M620_OBJ *work);
void fn_1_8A10(M620_OBJ *work);
void fn_1_8A64(OMOBJ *obj);
void fn_1_8B00(OMOBJ *obj);
void fn_1_8D4C(OMOBJ *obj);
void fn_1_8FC8(OMOBJ *obj);

/* object.c, second half */
s32 fn_1_9AB4(OMOBJ *obj);
s32 fn_1_9F88(OMOBJ *obj);
s32 fn_1_A618(OMOBJ *obj);
s32 fn_1_A95C(OMOBJ *obj);
void fn_1_B254(OMOBJ *obj);
BOOL fn_1_B3A0(M620_HIT *hit, M620_HIT *other);
void fn_1_B48C(s32 playerNo);
s32 fn_1_B4D8(void);
BOOL fn_1_B534(s32 playerNo);
s32 fn_1_B590(s32 playerNo);
s32 fn_1_B7C4(void);

/* effect.c */
extern OMOBJ *lbl_1_bss_650;
extern OMOBJMAN *lbl_1_bss_654;
extern s32 lbl_1_data_6D0[4];
void fn_1_B7D4(OMOBJMAN *objman);
void fn_1_B894(void);
void fn_1_B898(OMOBJ *obj);
void fn_1_B8A8(OMOBJ *obj);
void fn_1_B8D0(OMOBJ *obj);
void fn_1_B9F0(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx);
void fn_1_BC04(OMOBJ *obj);
void fn_1_BD10(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx);
void fn_1_BF14(OMOBJ *obj);
void fn_1_C050(HU3D_MODEL *model, Mtx *mtx);
void fn_1_C358(OMOBJ *obj);
void fn_1_C458(OMOBJ *obj);
void fn_1_C4E0(HU3D_MODEL *model, Mtx *mtx);
void fn_1_C564(HU3D_MODEL *model, Mtx *mtx);
void fn_1_C5E8(M620_ROPE *rope, s32 num);
void fn_1_C9D0(M620_ROPE *rope, HuVecF *start, HuVecF *end, float length, s32 type, s32 stiffF, s32 ringNo);
void fn_1_CC84(M620_NODE *node, HuVecF *pos);
void fn_1_CCE8(M620_NODE *node, HuVecF *pos, float rate);
void fn_1_CD58(M620_NODE *node);
void fn_1_CDAC(M620_NODE *node);
BOOL fn_1_CE14(M620_ROPE *rope, HuVecF *pos, HuVecF *out);
void fn_1_CF8C(M620_ROPE *rope);
void fn_1_D014(M620_ROPE *rope, s32 num);
void fn_1_D0B4(M620_ROPE *rope, s32 num);
void fn_1_D194(M620_ROPE *rope);
void fn_1_D45C(Mtx *mtx, M620_ROPEWORK *work, M620_ROPE *rope);
void fn_1_D56C(void);
void fn_1_D60C(void);
void fn_1_D70C(Mtx *mtx, M620_ROPE *rope);
void fn_1_DC54(HuVecF *pos, HuVecF *vel);
void fn_1_DD18(HuVecF *pos, float radius, s32 num);
void fn_1_E148(HuVecF *pos);
void fn_1_E1F4(HuVecF *pos, float radius, s32 num);
void fn_1_E4E0(M620_SHADOW *shadow);
s32 fn_1_E570(HuVecF *start, HuVecF *end, float length, u32 type, s32 stiffF, s32 ringNo);
void fn_1_E640(s32 no, HuVecF *pos);
BOOL fn_1_E6D0(s32 no, HuVecF *pos, HuVecF *out);
void fn_1_E8A8(s32 no, float rate);
void fn_1_EB28(s32 no, float speed);

/* score.c */
extern OMOBJ *lbl_1_bss_658;
extern HuVecF lbl_1_data_6E0[4];
void fn_1_ECB4(OMOBJMAN *objman);
void fn_1_ED3C(void);
void fn_1_ED40(OMOBJ *obj);
void fn_1_ED7C(OMOBJ *obj);
void fn_1_EDA4(OMOBJ *obj);
void fn_1_EF00(OMOBJ *obj);
void fn_1_EFF4(s32 playerNo, s32 value);
void fn_1_F070(void);
s32 fn_1_F0B4(s32 playerNo);
s32 fn_1_F0EC(void);

/* hit.c */
extern OMOBJ *lbl_1_bss_660;
void fn_1_F0F4(OMOBJMAN *objman);
void fn_1_F17C(void);
void fn_1_F180(OMOBJ *obj);
void fn_1_F190(OMOBJ *obj);
BOOL fn_1_F3DC(M620_HITBALL *hit, M620_HITBALL *other);
BOOL fn_1_F78C(M620_HITBALL *hit, M620_HITCYL *ring);
BOOL fn_1_FC68(M620_HITBALL *hit, M620_HITOVAL *oval);
s32 fn_1_FF54(M620_HIT *hit);
s32 fn_1_FFCC(M620_HIT *hit);
void fn_1_10044(s32 no);
M620_HIT *fn_1_100A8(s32 no);
M620_HIT *fn_1_10118(u32 kind, s32 no);
void Hu3DModelShadowMapReset(HU3D_MODELID modelId); /* hu3d.h has no prototype */

void HuSprTexLoad(ANIMDATA *anim, s16 bmpNo, s16 texMapId, GXTexWrapMode wrapS, GXTexWrapMode wrapT, GXTexFilter filter);

#endif
