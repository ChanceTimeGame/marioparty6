#ifndef _REL_M674DLL_M674_H
#define _REL_M674DLL_M674_H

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

/* One camera of the camera object (fn_1_173C), one per camera bit (size 0xB8) */
typedef struct M674Camera_s {
    s32 motF; /* 0x00: a camera motion runs (fn_1_27E4) */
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
    float scX; /* 0x88 */
    float scY; /* 0x8C */
    float scW; /* 0x90 */
    float scH; /* 0x94 */
    s32 state; /* 0x98 */
    s32 time; /* 0x9C */
    u8 unkA0[0x18]; /* 0xA0 */
} M674_CAMERA;

typedef void (*M674_CAMHOOK)(OMOBJ *obj, s32 bit, u32 no);

/* The camera object's work (fn_1_173C) (size 0xBA8) */
typedef struct M674CamWork_s {
    u32 bits; /* 0x00 */
    float shadowDist; /* 0x04: > 0 recreates the shadow every frame */
    float shadowFov; /* 0x08 */
    HuVecF shadowDir; /* 0x0C */
    GXColor shadowCol; /* 0x18 */
    M674_CAMHOOK hook; /* 0x1C */
    M674_CAMERA cam[16]; /* 0x20 */
    s32 shadowInitF; /* 0xBA0 */
    s32 unkBA4; /* 0xBA4 */
} M674_CAMWORK;

/* The global light object's work (fn_1_1054) (size 0x30) */
typedef struct M674Light_s {
    s16 lightId; /* 0x00 */
    OMOBJ_FUNC hook; /* 0x04 */
    HuVecF pos; /* 0x08 */
    HuVecF target; /* 0x14 */
    HuVecF dir; /* 0x20 */
    GXColor color; /* 0x2C */
} M674_LIGHT;

/* A fog table entry (fn_1_1470), the table ends with layer -1 (size 0x18) */
typedef struct M674Fog_s {
    s32 layer; /* 0x00 */
    s32 camBit; /* 0x04 */
    s32 type; /* 0x08 */
    float start; /* 0x0C */
    float end; /* 0x10 */
    GXColor color; /* 0x14 */
} M674_FOG;

/* The fog object's work (fn_1_1470) (size 0xC) */
typedef struct M674FogWork_s {
    M674_FOG *fogTbl; /* 0x00 */
    OMOBJ_FUNC hook; /* 0x04 */
    float time; /* 0x08 */
} M674_FOGWORK;

/* A sound area entry (lbl_1_data_38), the table ends with bits 0 (size 0x24) */
typedef struct M674SndParam_s {
    u32 bits; /* 0x00: camera bits */
    s32 panMin; /* 0x04 */
    s32 panMax; /* 0x08 */
    s32 volMin; /* 0x0C */
    s32 volMid; /* 0x10 */
    s32 volMax; /* 0x14 */
    float far; /* 0x18 */
    float mid; /* 0x1C */
    float near; /* 0x20 */
} M674_SNDPARAM;

/* A followed sound effect (fn_1_4840) (size 0x18) */
typedef struct M674Snd_s {
    s32 seId; /* 0x00 */
    s32 seNo; /* 0x04 */
    u32 bits; /* 0x08 */
    s32 panF; /* 0x0C */
    s32 volF; /* 0x10 */
    HuVecF *pos; /* 0x14 */
} M674_SND;

/* The sound object's work (fn_1_3308) (size 0x608) */
typedef struct M674SndWork_s {
    M674_SNDPARAM *paramTbl; /* 0x00 */
    OMOBJ_FUNC hook; /* 0x04 */
    M674_SND snd[64]; /* 0x08 */
} M674_SNDWORK;

/* The camera fit parameters (fn_1_2DC0) */
typedef struct M674Fit_s {
    HuVecF dir; /* 0x00 */
    HuVecF up; /* 0x0C */
    float fov; /* 0x18 */
    s32 w; /* 0x1C */
    s32 h; /* 0x20 */
    s32 marginX; /* 0x24 */
    s32 marginY; /* 0x28 */
} M674_FIT;

/* A sphere to keep in view (fn_1_2DC0) (size 0x10) */
typedef struct M674Sphere_s {
    HuVecF pos; /* 0x00 */
    float radius; /* 0x0C */
} M674_SPHERE;

typedef struct M674Coll_s M674_COLL;

/* A collision hit callback: self, the actor or zone hit */
typedef s32 (*M674_COLLHOOK)(M674_COLL *self, M674_COLL *other);

/* A collision actor (fn_1_11218 registers it) (size 0x44) */
struct M674Coll_s {
    u32 attr; /* 0x00: 4 disables it for the others */
    u32 mask; /* 0x04 */
    u32 type; /* 0x08: 0 player */
    s32 no; /* 0x0C */
    s32 shape; /* 0x10 */
    OMOBJ *obj; /* 0x14 */
    void *unk18; /* 0x18 */
    OMOBJ_FUNC func; /* 0x1C: called once the actor has moved */
    M674_COLLHOOK hitFunc; /* 0x20 */
    HuVecF *pos; /* 0x24 */
    HuVecF *vel; /* 0x28 */
    HuVecF oldPos; /* 0x2C */
    float radius; /* 0x38 */
    float unk3C; /* 0x3C */
    M674_COLL *floor; /* 0x40: what the actor stands on */
};

/* A box zone (fn_1_112A8 registers it), shape 10 (size 0x44) */
typedef struct M674ZoneBox_s {
    u32 attr; /* 0x00 */
    u32 mask; /* 0x04 */
    u32 type; /* 0x08 */
    s32 no; /* 0x0C */
    s32 shape; /* 0x10 */
    OMOBJ *obj; /* 0x14 */
    void *unk18; /* 0x18 */
    M674_COLLHOOK hitFunc; /* 0x1C */
    HuVecF pos; /* 0x20 */
    float minY; /* 0x2C */
    float maxY; /* 0x30 */
    float w; /* 0x34 */
    float d; /* 0x38 */
    float outW; /* 0x3C */
    float outD; /* 0x40 */
} M674_ZONEBOX;

/* An elliptic zone, shape 11 (size 0x38) */
typedef struct M674ZoneRing_s {
    u32 attr; /* 0x00 */
    u32 mask; /* 0x04 */
    u32 type; /* 0x08 */
    s32 no; /* 0x0C */
    s32 shape; /* 0x10 */
    OMOBJ *obj; /* 0x14 */
    void *unk18; /* 0x18 */
    M674_COLLHOOK hitFunc; /* 0x1C */
    HuVecF pos; /* 0x20 */
    float w; /* 0x2C */
    float d; /* 0x30 */
    s32 unk34; /* 0x34 */
} M674_ZONERING;

/* The player parameters (lbl_1_data_1E4) (size 0x5C) */
typedef struct M674PlayerParam_s {
    float radius; /* 0x00 */
    float height; /* 0x04 */
    float speed; /* 0x08 */
    float jumpVel; /* 0x0C */
    float gravity; /* 0x10 */
    float dustSize; /* 0x14 */
    float pressY; /* 0x18: scale while stomped */
    float pressXZ; /* 0x1C */
    float pressRate; /* 0x20 */
    s32 idleMot; /* 0x24 */
    s32 walkMot; /* 0x28 */
    float walkSpeed; /* 0x2C */
    s32 runMot; /* 0x30 */
    float runSpeed; /* 0x34 */
    s32 downIdleMot; /* 0x38 */
    s32 downWalkMot; /* 0x3C */
    float downWalkSpeed; /* 0x40 */
    s32 downRunMot; /* 0x44 */
    float downRunSpeed; /* 0x48 */
    s32 jumpMot; /* 0x4C */
    s32 landMot; /* 0x50 */
    s32 winMot; /* 0x54 */
    s32 loseMot; /* 0x58 */
} M674_PLAYERPARAM;

typedef struct M674Obj_s M674_OBJ;
typedef void (*M674_COMFUNC)(M674_OBJ *work);

/* The common head of a player's and an object's work (size 0x1D0) */
struct M674Obj_s {
    M674_COLL coll; /* 0x00 */
    u32 camNo; /* 0x44: the player's number */
    s32 unk48; /* 0x48 */
    s32 posNo; /* 0x4C */
    s32 padF; /* 0x50: reads its pad */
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
    HuVecF target; /* 0xA8 */
    s32 actionMode; /* 0xB4 */
    s32 actionTime; /* 0xB8 */
    s32 unkBC; /* 0xBC */
    s32 moveMode; /* 0xC0 */
    s32 moveTime; /* 0xC4 */
    s32 unkC8; /* 0xC8 */
    s32 frame; /* 0xCC */
    s32 comF; /* 0xD0 */
    s32 comDif; /* 0xD4 */
    s32 comMode; /* 0xD8 */
    u8 unkDC[0x14]; /* 0xDC */
    M674_COMFUNC comFunc; /* 0xF0 */
    s32 comStep; /* 0xF4 */
    s32 comTime; /* 0xF8 */
    s32 comWait; /* 0xFC */
    s32 touchF; /* 0x100: touches another actor */
    float comAngle; /* 0x104 */
    s32 shiftF; /* 0x108 */
    s32 unk10C; /* 0x10C */
    s32 unk110; /* 0x110 */
    s32 jumpF; /* 0x114 */
    s32 bounceF; /* 0x118 */
    s32 downF; /* 0x11C: fell off */
    s32 stompF; /* 0x120: landed on another actor */
    s32 stompedF; /* 0x124: another actor landed on it */
    M674_OBJ *stompWork; /* 0x128 */
    s32 stompNo; /* 0x12C: the player that stomped it */
    s32 actTime; /* 0x130 */
    float pressY; /* 0x134 */
    float pressXZ; /* 0x138 */
    s32 pressMode; /* 0x13C */
    s32 pressTime; /* 0x140 */
    s32 flashTime; /* 0x144 */
    float speedScale; /* 0x148 */
    float scaleY; /* 0x14C */
    s32 edgeF; /* 0x150: outside the shadow map */
    s32 shadowMdlId; /* 0x154 */
    s32 areaF; /* 0x158 */
    float areaW; /* 0x15C */
    float areaD; /* 0x160 */
    float floatAmp; /* 0x164 */
    float floatAngle; /* 0x168 */
    s32 waitTime; /* 0x16C */
    s32 unk170; /* 0x170 */
    M674_PLAYERPARAM param; /* 0x174 */
};

/* A player's work (fn_1_56D4) (size 0x1E8) */
typedef struct M674Player_s {
    M674_OBJ obj; /* 0x000 */
    s32 playerNo; /* 0x1D0 */
    s32 charNo; /* 0x1D4 */
    s32 mode; /* 0x1D8 */
    s32 unk1DC; /* 0x1DC */
    s32 time; /* 0x1E0 */
    s32 voiceF; /* 0x1E4 */
} M674_PLAYER;

/* A motion of a player (lbl_1_data_F8) (size 0xC) */
typedef struct M674PlayerMot_s {
    u16 no; /* 0x00 */
    s16 ovlNo; /* 0x02 */
    float shift; /* 0x04 */
    u32 attr; /* 0x08 */
} M674_PLAYERMOT;

/* A COM parameter set (lbl_1_data_240) (size 0xC) */
typedef struct M674ComParam_s {
    float rate; /* 0x00 */
    s32 returnF; /* 0x04 */
    s32 score; /* 0x08 */
} M674_COMPARAM;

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
    M674_OBJ obj; /* 0x000 */
    M674_OBJDEF *def; /* 0x1D0 */
    s32 index; /* 0x1D4 */
    s32 motCnt; /* 0x1D8 */
    HuVecF startPos; /* 0x1DC */
    s32 mode; /* 0x1E8 */
    s32 unk1EC; /* 0x1EC */
    s32 time; /* 0x1F0 */
    s32 unk1F4; /* 0x1F4 */
    s32 hitF; /* 0x1F8 */
    s32 unk1FC; /* 0x1FC */
    float amp; /* 0x200 */
    float angle; /* 0x204 */
    HuVecF tilt; /* 0x208 */
    u8 unk214[0x8C]; /* 0x214 */
    M674_POINT *point; /* 0x2A0 */
    s32 mdlId; /* 0x2A4: the second model */
} M674_WORK;

/* The object group's work (fn_1_8ACC) (size 0x8) */
typedef struct M674ObjMan_s {
    s32 unk0; /* 0x00 */
    s32 unk4; /* 0x04 */
} M674_OBJMAN;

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

/* The collision object's work (fn_1_101B8) (size 0xAC) */
typedef struct M674CollWork_s {
    s32 mode; /* 0x00 */
    s32 time; /* 0x04 */
    M674_COLL *body[31]; /* 0x08 */
    M674_ZONEBOX *field[10]; /* 0x84 */
} M674_COLLWORK;

/* m674.c */
extern s32 lbl_1_bss_0;
extern s16 lbl_1_bss_4[4];
extern s16 lbl_1_bss_C[4];
extern s16 lbl_1_bss_14[4];
extern s16 lbl_1_bss_1C[4];
extern s32 lbl_1_bss_24;
extern s32 lbl_1_bss_28;
extern s32 lbl_1_bss_2C;
extern s32 lbl_1_bss_30;
extern s32 lbl_1_bss_34;
extern s32 lbl_1_bss_38;
extern s32 lbl_1_bss_3C;
extern OMOBJMAN *lbl_1_bss_40;
/* lib.c */
extern s32 lbl_1_bss_48[80];
extern s32 lbl_1_bss_188[80];
extern OMOBJ *lbl_1_bss_2C8;
extern OMOBJ *lbl_1_bss_2CC;
extern OMOBJ *lbl_1_bss_2D0;
extern OMOBJ *lbl_1_bss_2D4;
extern OMOBJ *lbl_1_bss_2D8;
/* player.c */
extern s32 lbl_1_bss_2E0;
extern s32 lbl_1_bss_2E4;
extern M674_OBJ *lbl_1_bss_2E8[5];
extern OMOBJ *lbl_1_bss_2FC[4];
extern OMOBJ *lbl_1_bss_30C;
/* object.c */
extern OMOBJ *lbl_1_bss_310[26];
extern M674_ZONEBOX lbl_1_bss_3E0[3];
extern s32 lbl_1_bss_378[26];
extern s32 lbl_1_bss_4AC;
extern s32 lbl_1_bss_4B0;
extern OMOBJ *lbl_1_bss_4B4;
extern OMOBJ *lbl_1_bss_4B8;
extern OMOBJ *lbl_1_bss_4BC[128];
extern OMOBJ *lbl_1_bss_6BC;
/* draw.c */
extern OMOBJ *lbl_1_bss_6C0;
extern OMOBJMAN *lbl_1_bss_6C4;
/* score.c */
extern OMOBJ *lbl_1_bss_6C8;
/* coll.c */
extern OMOBJ *lbl_1_bss_6D0;

extern OM_CAMERA_VIEW lbl_1_data_0;
extern HuVecF lbl_1_data_1C;
extern HuVecF lbl_1_data_28;
extern GXColor lbl_1_data_34;
extern M674_SNDPARAM lbl_1_data_38[2];
extern MGSEQ_PARAM lbl_1_data_80;
extern HuVecF lbl_1_data_C8;
extern GXColor lbl_1_data_D4;
extern s32 lbl_1_data_D8[8];
extern M674_PLAYERMOT lbl_1_data_F8[8];
extern HuVecF lbl_1_data_158[4];
extern float lbl_1_data_188[4];
extern HuVecF lbl_1_data_198[4];
extern float lbl_1_data_1C8[4];
extern HuVecF lbl_1_data_1D8;
extern M674_PLAYERPARAM lbl_1_data_1E4;
extern M674_COMPARAM lbl_1_data_240[4];
extern HuVecF lbl_1_data_270[2];
extern HuVecF lbl_1_data_288;
extern HuVecF lbl_1_data_294;
extern HuVecF lbl_1_data_2A0;
extern HuVecF lbl_1_data_2AC;
extern HuVecF lbl_1_data_2B8;
extern M674_MOTDEF lbl_1_data_2C4[9];
extern M674_OBJDEF lbl_1_data_330[14];
extern char lbl_1_data_598[];
extern HuVecF lbl_1_data_5A4[4];

/* m674.c */
void ObjectSetup(void);
void fn_1_2D4(s16 mode, s16 frameNo);
void fn_1_310(s16 mode, s16 frameNo);
void fn_1_4AC(s16 mode, s16 frameNo);
void fn_1_4E4(s16 mode, s16 frameNo);
void fn_1_520(s16 mode, s16 frameNo);
void fn_1_598(s16 mode, s16 frameNo);
void fn_1_62C(s16 mode, s16 frameNo);
void fn_1_8A0(s16 mode, s16 frameNo);
void fn_1_9B8(s16 mode, s16 frameNo);
void fn_1_A3C(s16 mode, s16 frameNo);
s32 fn_1_A68(s16 mode, s16 frameNo);
void fn_1_A70(OM_CAMERA_VIEW *a, OM_CAMERA_VIEW *b, OM_CAMERA_VIEW *out, float t);
void fn_1_B08(OMOBJ *obj, s32 bit, u32 no);
s32 fn_1_E18(s32 fileNo);
s32 fn_1_E20(void);
s32 fn_1_E30(void);
s32 fn_1_E50(s32 playerNo);
s32 fn_1_E68(u32 no);
void fn_1_EE4(u32 playerNo, u32 no, s32 charNo);
void fn_1_F1C(u32 playerNo);
s32 fn_1_F3C(void);

/* lib.c */
void fn_1_F8C(OMOBJMAN *objman);
void fn_1_104C(void);
void fn_1_1050(OMOBJ *obj);
void fn_1_1054(OMOBJMAN *objman, HuVecF *pos, HuVecF *target, GXColor *color);
void fn_1_115C(OMOBJ *obj);
void fn_1_11B4(void);
void fn_1_12CC(OMOBJ_FUNC hook);
void fn_1_12F4(HuVecF *pos);
void fn_1_135C(HuVecF *dir);
HuVecF *fn_1_13C4(void);
void fn_1_13EC(s32 r, s32 g, s32 b, s32 a);
void fn_1_1470(OMOBJMAN *objman, M674_FOG *fogTbl);
void fn_1_1570(OMOBJ *obj);
void fn_1_15C8(s16 layerNo);
void fn_1_16BC(OMOBJ_FUNC hook);
void fn_1_16FC(float time);
void fn_1_173C(OMOBJMAN *objman, u32 bits, float fov, float near, float far, float shadowDist, OM_CAMERA_VIEW *view);
void fn_1_1AA8(OMOBJ *obj);
void fn_1_1CCC(OMOBJ *obj, s32 bit, u32 no);
void fn_1_1DC4(OMOBJ *obj, s32 bit, u32 no);
void fn_1_21A8(u32 bits, HuVecF *dir, HuVecF *target, float fov, float dist);
s32 fn_1_2354(u32 bits);
void fn_1_2398(M674_CAMHOOK hook);
void fn_1_23C0(u32 bits, float aspect);
void fn_1_2434(s32 bit, float x, float y, float w, float h);
void fn_1_25FC(u32 bits, float x, float y, float w, float h);
void fn_1_267C(u32 bits, float x, float y, float w, float h);
void fn_1_26FC(float fov);
void fn_1_272C(HuVecF *dir);
HuVecF *fn_1_277C(void);
void fn_1_27AC(u8 r, u8 g, u8 b);
void fn_1_27E4(u32 bits, void *data);
void fn_1_289C(u32 bits);
s32 fn_1_2D3C(u32 bits);
double fn_1_2DC0(M674_FIT *fit, M674_SPHERE *sphere, s32 num, HuVecF *out);
void fn_1_3308(OMOBJMAN *objman, M674_SNDPARAM *paramTbl);
void fn_1_33A4(OMOBJ *obj);
void fn_1_340C(OMOBJ *obj);
void fn_1_3464(OMOBJ *obj);
void fn_1_3534(OMOBJ_FUNC hook);
s32 fn_1_3574(float x);
s32 fn_1_35A0(u32 bits, float x);
s32 fn_1_36BC(HuVecF *pos);
s32 fn_1_36E8(u32 bits, HuVecF *pos);
s32 fn_1_38DC(HuVecF *pos);
s32 fn_1_3908(u32 bits, HuVecF *pos);
s32 fn_1_3B6C(s32 seNo, HuVecF *pos);
s32 fn_1_3BA0(u32 bits, s32 seNo, HuVecF *pos);
s32 fn_1_4040(s32 seNo, HuVecF *pos);
s32 fn_1_4074(u32 bits, s32 seNo, HuVecF *pos);
s32 fn_1_42B4(s32 seNo, HuVecF *pos, s32 panF, s32 volF);
s32 fn_1_42F8(u32 bits, s32 seNo, HuVecF *pos, s32 panF, s32 volF);
void fn_1_47F4(s32 seNo, s32 seId, HuVecF *pos, s32 panF, s32 volF);
void fn_1_4840(u32 bits, s32 seNo, s32 seId, HuVecF *pos, s32 panF, s32 volF);
void fn_1_48B8(void);
s32 fn_1_4910(s32 dataNum);
s32 fn_1_4994(s32 dataNum);
s32 fn_1_4A9C(s32 modelId, s32 dataNum);
float fn_1_4BAC(float start, float end, float t);
float fn_1_4CC8(float start, float end);
float fn_1_4D7C(HuVecF *a, HuVecF *b);
float fn_1_4E18(HuVecF *a, HuVecF *b);
void fn_1_4F84(HuVecF *a, HuVecF *b, float t, HuVecF *out);
s32 fn_1_4FDC(HuVecF *from, HuVecF *to, float gravity, float height, HuVecF *vel);

/* player.c */
void fn_1_52FC(OMOBJMAN *objman);
void fn_1_53F8(void);
void fn_1_541C(OMOBJ *obj);
void fn_1_547C(OMOBJ *obj);
void fn_1_554C(M674_OBJ *work);
void fn_1_55CC(M674_OBJ *work);
void fn_1_55D0(M674_OBJ *work);
void fn_1_56D4(OMOBJ *obj);
void fn_1_5AB0(OMOBJ *obj);
s32 fn_1_5C04(M674_OBJ *work);
s32 fn_1_5C98(M674_OBJ *work);
s32 fn_1_5FC4(M674_OBJ *work);
s32 fn_1_6170(M674_OBJ *work);
void fn_1_6288(OMOBJ *obj);
void fn_1_6324(OMOBJ *obj, s32 seNo);
void fn_1_6398(OMOBJ *obj);
void fn_1_67B0(M674_OBJ *work);
void fn_1_67CC(M674_OBJ *work, s32 motNo, float speed);
void fn_1_67D8(OMOBJ *obj);
void fn_1_6840(OMOBJ *obj, s32 motNo);
BOOL fn_1_6A1C(OMOBJ *obj);
BOOL fn_1_6A88(OMOBJ *obj);
void fn_1_6AE0(M674_OBJ *work);
void fn_1_6DC0(M674_OBJ *work);
s32 fn_1_7660(M674_COLL *self, M674_COLL *other);
void fn_1_77F0(M674_OBJ *work);
void fn_1_7958(M674_OBJ *work);
void fn_1_7DB0(M674_OBJ *work);
void fn_1_7E28(M674_OBJ *work);
void fn_1_83C0(M674_OBJ *work);
void fn_1_8744(M674_OBJ *work);
void fn_1_8748(M674_OBJ *work, M674_COMFUNC func);
s32 fn_1_8778(M674_OBJ *work);
void fn_1_8894(M674_OBJ *work);
void fn_1_88C8(M674_OBJ *work, s32 modelId);
s32 fn_1_8A44(void);

/* object.c */
void fn_1_8ACC(OMOBJMAN *objman);
void fn_1_8BCC(void);
void fn_1_8BD0(OMOBJ *obj);
void fn_1_8BE0(OMOBJ *obj);
void fn_1_8BE4(OMOBJMAN *objman, M674_OBJDEF *def);
void fn_1_8EA4(OMOBJ *obj);
OMOBJ *fn_1_8EF8(s32 type, s32 index);
void fn_1_8F80(OMOBJ *obj, s32 motNo);
BOOL fn_1_908C(OMOBJ *obj);
BOOL fn_1_90F4(s32 type, s32 index, char *name, HuVecF *pos, HuVecF *rot);
void fn_1_9230(OMOBJ *obj);
void fn_1_9268(OMOBJ *obj);
void fn_1_9324(OMOBJ *obj);
void fn_1_93D0(OMOBJ *obj);
void fn_1_93D4(OMOBJ *obj);
void fn_1_9578(OMOBJ *obj);
void fn_1_957C(OMOBJ *obj);
void fn_1_95DC(OMOBJ *obj);
void fn_1_95E0(OMOBJ *obj);
void fn_1_95F0(OMOBJ *obj);
void fn_1_9720(OMOBJ *obj);
void fn_1_9780(OMOBJ *obj);
void fn_1_9B90(OMOBJ *obj);
void fn_1_9CF0(OMOBJ *obj);
void fn_1_9F44(OMOBJ *obj);
void fn_1_A2D8(OMOBJ *obj);
void fn_1_A400(OMOBJ *obj);
void fn_1_A730(M674_WORK *work, s32 dataNo, s32 num);
void fn_1_A7CC(s32 playerNo, HuVecF *pos);
void fn_1_A83C(OMOBJ *obj);
void fn_1_A8FC(OMOBJ *obj);
void fn_1_AF30(OMOBJ *obj);
void fn_1_AFE0(OMOBJ *obj);
void fn_1_B27C(OMOBJ *obj);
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
BOOL fn_1_10950(M674_COLL *coll, M674_ZONEBOX *cyl);
BOOL fn_1_10F2C(M674_COLL *coll, M674_ZONERING *area);
s32 fn_1_11218(M674_COLL *coll);
s32 fn_1_112A8(M674_ZONEBOX *zone);
void fn_1_11338(s32 no);
void *fn_1_113B8(s32 no);
M674_ZONEBOX *fn_1_11444(u32 type, s32 no);

#endif
