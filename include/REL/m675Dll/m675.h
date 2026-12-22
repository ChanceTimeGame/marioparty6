#ifndef _REL_M675DLL_M675_H
#define _REL_M675DLL_M675_H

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

/* One camera of the camera object (fn_1_136C), one per camera bit (size 0xB8) */
typedef struct M675Camera_s {
    s32 motF; /* 0x00: a camera motion runs (fn_1_2414) */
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
} M675_CAMERA;

typedef void (*M675_CAMHOOK)(OMOBJ *obj, s32 bit, u32 no);

/* The camera object's work (fn_1_136C) (size 0xBA8) */
typedef struct M675CamWork_s {
    u32 bits; /* 0x00 */
    float shadowDist; /* 0x04: > 0 recreates the shadow every frame */
    float shadowFov; /* 0x08 */
    HuVecF shadowDir; /* 0x0C */
    GXColor shadowCol; /* 0x18 */
    M675_CAMHOOK hook; /* 0x1C */
    M675_CAMERA cam[16]; /* 0x20 */
    s32 shadowInitF; /* 0xBA0 */
    s32 unkBA4; /* 0xBA4 */
} M675_CAMWORK;

/* The global light object's work (fn_1_C84) (size 0x30) */
typedef struct M675Light_s {
    s16 lightId; /* 0x00 */
    OMOBJ_FUNC hook; /* 0x04 */
    HuVecF pos; /* 0x08 */
    HuVecF target; /* 0x14 */
    HuVecF dir; /* 0x20 */
    GXColor color; /* 0x2C */
} M675_LIGHT;

/* A fog table entry (fn_1_10A0), the table ends with layer -1 (size 0x18) */
typedef struct M675Fog_s {
    s32 layer; /* 0x00 */
    s32 camBit; /* 0x04 */
    s32 type; /* 0x08 */
    float start; /* 0x0C */
    float end; /* 0x10 */
    GXColor color; /* 0x14 */
} M675_FOG;

/* The fog object's work (fn_1_10A0) (size 0xC) */
typedef struct M675FogWork_s {
    M675_FOG *fogTbl; /* 0x00 */
    OMOBJ_FUNC hook; /* 0x04 */
    float time; /* 0x08 */
} M675_FOGWORK;

/* A sound area entry, the table ends with bits 0 (size 0x24) */
typedef struct M675SndParam_s {
    u32 bits; /* 0x00: camera bits */
    s32 panMin; /* 0x04 */
    s32 panMax; /* 0x08 */
    s32 volMin; /* 0x0C */
    s32 volMid; /* 0x10 */
    s32 volMax; /* 0x14 */
    float far; /* 0x18 */
    float mid; /* 0x1C */
    float near; /* 0x20 */
} M675_SNDPARAM;

/* A followed sound effect (fn_1_4470) (size 0x18) */
typedef struct M675Snd_s {
    s32 seId; /* 0x00 */
    s32 seNo; /* 0x04 */
    u32 bits; /* 0x08 */
    s32 panF; /* 0x0C */
    s32 volF; /* 0x10 */
    HuVecF *pos; /* 0x14 */
} M675_SND;

/* The sound object's work (fn_1_2F38) (size 0x608) */
typedef struct M675SndWork_s {
    M675_SNDPARAM *paramTbl; /* 0x00 */
    OMOBJ_FUNC hook; /* 0x04 */
    M675_SND snd[64]; /* 0x08 */
} M675_SNDWORK;

/* The camera fit parameters (fn_1_29F0) */
typedef struct M675Fit_s {
    HuVecF dir; /* 0x00 */
    HuVecF up; /* 0x0C */
    float fov; /* 0x18 */
    s32 w; /* 0x1C */
    s32 h; /* 0x20 */
    s32 marginX; /* 0x24 */
    s32 marginY; /* 0x28 */
} M675_FIT;

/* A sphere to keep in view (fn_1_29F0) (size 0x10) */
typedef struct M675Sphere_s {
    HuVecF pos; /* 0x00 */
    float radius; /* 0x0C */
} M675_SPHERE;

/* A sphere in the hit list (fn_1_F118); a player's and an object's work start
   with one (fn_1_10170) (size 0x44) */
typedef struct M675Col_s M675_COL;
typedef s32 (*M675_COLHOOK)(M675_COL *col, M675_COL *other);
struct M675Col_s {
    u32 flag; /* 0x00: 1 active */
    u32 mask; /* 0x04 */
    u32 type; /* 0x08: 0 player, 5 stuns a player (fn_1_66EC) */
    s32 no; /* 0x0C */
    s32 unk10; /* 0x10 */
    OMOBJ *obj; /* 0x14 */
    OMOBJ *skipObj; /* 0x18: hits nothing of this object */
    OMOBJ_FUNC func; /* 0x1C: moves the models after a hit */
    M675_COLHOOK hook; /* 0x20 */
    HuVecF *pos; /* 0x24 */
    HuVecF *vel; /* 0x28 */
    HuVecF oldPos; /* 0x2C */
    float radius; /* 0x38 */
    float unk3C; /* 0x3C */
    s32 hitF; /* 0x40 */
};

/* A shadow drawn under a model (fn_1_E918) (size 0xC) */
typedef struct M675Shadow_s {
    s32 dispF; /* 0x00 */
    float radius; /* 0x04 */
    HuVecF *pos; /* 0x08 */
} M675_SHADOW;

/* The player parameters (lbl_1_data_364) (size 0x6C) */
typedef struct M675PlayerParam_s {
    float radius; /* 0x00 */
    float height; /* 0x04 */
    float speed; /* 0x08 */
    float unkC; /* 0x0C */
    float unk10; /* 0x10 */
    float unk14; /* 0x14 */
    float unk18; /* 0x18 */
    float unk1C; /* 0x1C */
    float unk20; /* 0x20 */
    s32 motStand; /* 0x24 */
    s32 motWalk; /* 0x28 */
    float walkSpeed; /* 0x2C */
    s32 motRun; /* 0x30 */
    float runSpeed; /* 0x34 */
    s32 unk38; /* 0x38 */
    s32 unk3C; /* 0x3C */
    float unk40; /* 0x40 */
    s32 unk44; /* 0x44 */
    float unk48; /* 0x48 */
    s32 motIdle; /* 0x4C */
    s32 motPunch; /* 0x50 */
    s32 motGuard; /* 0x54 */
    s32 motGuardHold; /* 0x58 */
    s32 motStun; /* 0x5C */
    s32 motWin; /* 0x60 */
    s32 motLose; /* 0x64 */
    s32 motEnd; /* 0x68 */
} M675_PLAYERPARAM;

/* The common head of a player's and an object's work (size 0x1B4) */
typedef struct M675Obj_s {
    M675_COL col; /* 0x00 */
    u32 camNo; /* 0x44: obj->work[1] */
    s32 unk48; /* 0x48 */
    s32 posNo; /* 0x4C: obj->work[2] */
    s32 padF; /* 0x50: reads its pad */
    HuVecF basePos; /* 0x54 */
    HuVecF pos; /* 0x60 */
    HuVecF vel; /* 0x6C */
    HuVecF rot; /* 0x78 */
    float baseRotY; /* 0x84 */
    u32 btnDown; /* 0x88 */
    u32 btn; /* 0x8C */
    float stkAngle; /* 0x90 */
    float stkMag; /* 0x94 */
    s32 motNo; /* 0x98 */
    s32 motTime; /* 0x9C */
    s32 nextMotNo; /* 0xA0 */
    float nextMotSpeed; /* 0xA4 */
    s32 mode; /* 0xA8 */
    s32 time; /* 0xAC */
    float timer; /* 0xB0 */
    float targetRotY; /* 0xB4 */
    HuVecF targetPos; /* 0xB8 */
    s32 subMode; /* 0xC4 */
    s32 subTime; /* 0xC8 */
    s32 seTime; /* 0xCC */
    s32 unkD0; /* 0xD0 */
    s32 actMode; /* 0xD4 */
    s32 actTime; /* 0xD8 */
    s32 unkDC; /* 0xDC */
    s32 unkE0; /* 0xE0 */
    s32 comF; /* 0xE4 */
    s32 comDif; /* 0xE8 */
    s32 comMode; /* 0xEC */
    s32 comTime; /* 0xF0 */
    s32 comDistTime; /* 0xF4 */
    float comDist; /* 0xF8 */
    s32 shiftF; /* 0xFC */
    s32 unk100; /* 0x100 */
    s32 moveF; /* 0x104 */
    s32 unk108; /* 0x108 */
    s32 hitF; /* 0x10C */
    s32 stunTime; /* 0x110 */
    s32 stunMode; /* 0x114 */
    s32 unk118; /* 0x118 */
    float unk11C; /* 0x11C */
    u8 unk120[8]; /* 0x120 */
    s32 rideF; /* 0x128: moves with the ship */
    HuVecF ofs; /* 0x12C */
    float walkDist; /* 0x138 */
    M675_SHADOW shadow; /* 0x13C */
    M675_PLAYERPARAM param; /* 0x148 */
} M675_OBJ;

/* A player's work (fn_1_527C) (size 0x1CC) */
typedef struct M675Player_s {
    M675_OBJ obj; /* 0x000 */
    s32 playerNo; /* 0x1B4 */
    s32 charNo; /* 0x1B8 */
    s32 mode; /* 0x1BC */
    s32 unk1C0; /* 0x1C0 */
    s32 unk1C4; /* 0x1C4: frame counter */
    s32 unk1C8; /* 0x1C8 */
} M675_PLAYER;

/* lbl_1_data_124 (size 0xC) */
typedef struct M675PlayerMot_s {
    u16 no; /* 0x00 */
    s16 ovlNo; /* 0x02 */
    float shift; /* 0x04 */
    u32 attr; /* 0x08 */
} M675_PLAYERMOT;

/* A COM parameter set (lbl_1_data_3EC) (size 0x10) */
typedef struct M675ComParam_s {
    float punchRate; /* 0x00 */
    float waitRate; /* 0x04 */
    float distRate; /* 0x08 */
    s32 lead; /* 0x0C */
} M675_COMPARAM;

/* A model motion of an object definition (size 0xC) */
typedef struct M675MotDef_s {
    s32 dataNum; /* 0x00: -1 none, -2 ends */
    float shift; /* 0x04 */
    u32 attr; /* 0x08 */
} M675_MOTDEF;

/* An object definition (lbl_1_data_55C), the table ends with num -1 (size 0x2C) */
typedef struct M675ObjDef_s {
    s32 num; /* 0x00 */
    s32 loadF; /* 0x04 */
    s32 type; /* 0x08 */
    s16 index; /* 0x0C */
    s16 layer; /* 0x0E */
    u32 attr; /* 0x10 */
    s32 shadow; /* 0x14 */
    s32 dataNum; /* 0x18 */
    M675_MOTDEF *mot; /* 0x1C */
    HuVecF *pos; /* 0x20 */
    float rotY; /* 0x24 */
    OMOBJ_FUNC func; /* 0x28 */
} M675_OBJDEF;

/* A thrown object (fn_1_D3DC, fn_1_D550) (size 0xB8) */
typedef struct M675Ball_s {
    s32 type; /* 0x00 */
    s32 fallF; /* 0x04: falls, not taken yet */
    s32 mode; /* 0x08: 0 free */
    float time; /* 0x0C */
    s32 unk10; /* 0x10 */
    s32 count; /* 0x14 */
    s32 modelId; /* 0x18 */
    s32 no; /* 0x1C: player */
    HuVecF pos; /* 0x20 */
    HuVecF rot; /* 0x2C */
    HuVecF vel; /* 0x38 */
    HuVecF rotVel; /* 0x44 */
    float scale; /* 0x50 */
    float ofsY; /* 0x54 */
    float height; /* 0x58 */
    HuVecF start; /* 0x5C */
    HuVecF target; /* 0x68 */
    M675_COL col; /* 0x74 */
} M675_BALL;

typedef void (*M675_BALLFUNC)(M675_BALL *ball);

/* An object's work (fn_1_7684) (size 0x2C0) */
typedef struct M675Work_s {
    M675_OBJ obj; /* 0x000 */
    M675_OBJDEF *def; /* 0x1B4 */
    s32 index; /* 0x1B8 */
    s32 motCnt; /* 0x1BC */
    HuVecF startPos; /* 0x1C0 */
    s32 mode; /* 0x1CC */
    s32 time; /* 0x1D0 */
    s32 unk1D4; /* 0x1D4 */
    s32 unk1D8; /* 0x1D8 */
    s32 unk1DC; /* 0x1DC: the path's frame count, or a hit request */
    s32 unk1E0; /* 0x1E0: the path's last frame */
    float unk1E4; /* 0x1E4 */
    float unk1E8; /* 0x1E8 */
    u8 unk1EC[0x98]; /* 0x1EC */
    union {
        void *data;
        HuVecF *path; /* two per frame: position, rotation (fn_1_81A8) */
        M675_BALL *ball;
    }; /* 0x284 */
    s32 seNo; /* 0x288 */
    s32 unk28C; /* 0x28C */
    s32 unk290; /* 0x290 */
    s32 unk294; /* 0x294 */
    float unk298; /* 0x298 */
    s32 unk29C; /* 0x29C */
    u8 unk2A0[0x14]; /* 0x2A0 */
    HuVecF shadowPos; /* 0x2B4 */
} M675_WORK;

/* The object group's work (fn_1_7554) (size 0x8) */
typedef struct M675ObjMan_s {
    s32 unk0; /* 0x00 */
    s32 unk4; /* 0x04 */
} M675_OBJMAN;

/* The particle colour (draw.c) (size 0x4) */
typedef struct M675DrawWork_s {
    GXColor color; /* 0x00 */
} M675_DRAWWORK;

/* The shadows' work (fn_1_DE14) (size 0x64) */
typedef struct M675ShadowWork_s {
    M675_SHADOW *shadow[5]; /* 0x00 */
    float sinTbl[10]; /* 0x14 */
    float cosTbl[10]; /* 0x3C */
} M675_SHADOWWORK;

/* A player's score display (size 0x1C) */
typedef struct M675ScoreEntry_s {
    s32 value; /* 0x00 */
    float x; /* 0x04 */
    float y; /* 0x08 */
    s16 boxId; /* 0x0C */
    s16 grpId; /* 0x0E */
    MGSCORE *score; /* 0x10 */
    s32 mode; /* 0x14 */
    float scale; /* 0x18 */
} M675_SCOREENTRY;

/* The score object's work (fn_1_E9A8) (size 0x74) */
typedef struct M675ScoreWork_s {
    s32 mode; /* 0x00 */
    M675_SCOREENTRY entry[4]; /* 0x04 */
} M675_SCOREWORK;

/* The field's border in the hit list (fn_1_10200): unk10 10 is a raised ring with an
   inner and an outer ellipse, 11 an ellipse to stay inside or outside of */
typedef struct M675Field_s {
    u32 flag; /* 0x00 */
    u32 mask; /* 0x04 */
    u32 type; /* 0x08 */
    s32 no; /* 0x0C */
    s32 unk10; /* 0x10 */
    OMOBJ *obj; /* 0x14 */
    OMOBJ *skipObj; /* 0x18 */
    OMOBJ_FUNC func; /* 0x1C */
    HuVecF pos; /* 0x20 */
    union {
        struct {
            float ofsY; /* 0x2C */
            float height; /* 0x30 */
            float inX; /* 0x34 */
            float inZ; /* 0x38 */
            float outX; /* 0x3C */
            float outZ; /* 0x40 */
        } ring;
        struct {
            float x; /* 0x2C */
            float z; /* 0x30 */
            s32 insideF; /* 0x34 */
        } wall;
    };
} M675_FIELD;

/* The hit object's work (fn_1_F118) (size 0x180) */
typedef struct M675HitWork_s {
    s32 mode; /* 0x00 */
    s32 time; /* 0x04 */
    M675_COL *col[84]; /* 0x08 */
    M675_FIELD *field[10]; /* 0x158 */
} M675_HITWORK;

/* m675.c */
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

extern OM_CAMERA_VIEW lbl_1_data_0;
extern HuVecF lbl_1_data_1C;
extern HuVecF lbl_1_data_28;
extern GXColor lbl_1_data_34;
extern M675_FOG lbl_1_data_38[2];
extern M675_SNDPARAM lbl_1_data_68[2];
extern MGSEQ_PARAM lbl_1_data_B0;
extern HuVecF lbl_1_data_D8;
extern HuVecF lbl_1_data_E4;

/* lib.c */
extern s32 lbl_1_bss_48[80];
extern s32 lbl_1_bss_188[80];
extern OMOBJ *lbl_1_bss_2C8;
extern OMOBJ *lbl_1_bss_2CC;
extern OMOBJ *lbl_1_bss_2D0;
extern OMOBJ *lbl_1_bss_2D4;
extern OMOBJ *lbl_1_bss_2D8;
extern HuVecF lbl_1_data_F0;
extern GXColor lbl_1_data_FC;

/* player.c */
extern s32 lbl_1_bss_2E0;
extern M675_OBJ *lbl_1_bss_2E4[5];
extern u32 lbl_1_bss_2F8;
extern u32 lbl_1_bss_2FC;
extern OMOBJ *lbl_1_bss_300[4];
extern OMOBJ *lbl_1_bss_310;
extern s32 lbl_1_data_100[9];
extern M675_PLAYERMOT lbl_1_data_124[11];
extern HuVecF lbl_1_data_1A8[4];
extern float lbl_1_data_1D8[4];
extern HuVecF lbl_1_data_1E8[4];
extern float lbl_1_data_218[4];
extern HuVecF lbl_1_data_228[4];
extern float lbl_1_data_258[4];
extern HuVecF lbl_1_data_268[4];
extern float lbl_1_data_298[4];
extern HuVecF lbl_1_data_2A8[11];
extern float lbl_1_data_32C[14];
extern M675_PLAYERPARAM lbl_1_data_364;
extern M675_COMPARAM lbl_1_data_3EC[4];

/* object.c */
extern s32 lbl_1_bss_318;
extern s32 lbl_1_bss_31C;
extern s32 lbl_1_bss_320;
extern OMOBJ *lbl_1_bss_324;
extern OMOBJ *lbl_1_bss_328;
extern OMOBJ *lbl_1_bss_32C;
extern OMOBJ *lbl_1_bss_330;
extern OMOBJ *lbl_1_bss_334[128];
extern OMOBJ *lbl_1_bss_534;
extern HuVecF lbl_1_data_43C;
extern HuVecF lbl_1_data_448;
extern HuVecF lbl_1_data_454;
extern HuVecF lbl_1_data_460;
extern M675_MOTDEF lbl_1_data_46C[];
extern M675_MOTDEF lbl_1_data_4E4[];
extern M675_OBJDEF lbl_1_data_55C[];
extern s32 lbl_1_data_740[4];
extern char lbl_1_data_750[];
extern char lbl_1_data_75A[];
extern HuVecF lbl_1_data_764[4];
extern OMOBJ **lbl_1_data_834[5];
extern OMOBJ **lbl_1_data_848[3];

/* draw.c, score.c, hit.c */
extern OMOBJ *lbl_1_bss_538;
extern OMOBJMAN *lbl_1_bss_53C;
extern OMOBJ *lbl_1_bss_540;
extern OMOBJ *lbl_1_bss_548;

/* m675.c */
void ObjectSetup(void);
void fn_1_2D4(s16 mode, s16 frameNo);
void fn_1_310(s16 mode, s16 frameNo);
void fn_1_4AC(s16 mode, s16 frameNo);
void fn_1_4E4(s16 mode, s16 frameNo);
void fn_1_520(s16 mode, s16 frameNo);
void fn_1_57C(s16 mode, s16 frameNo);
void fn_1_610(s16 mode, s16 frameNo);
void fn_1_6F4(s16 mode, s16 frameNo);
void fn_1_80C(s16 mode, s16 frameNo);
void fn_1_890(s16 mode, s16 frameNo);
s32 fn_1_8BC(s16 mode, s16 frameNo);
void fn_1_8C4(OM_CAMERA_VIEW *a, OM_CAMERA_VIEW *b, OM_CAMERA_VIEW *out, float t);
void fn_1_95C(OMOBJ *obj, s32 bit, u32 no);
s32 fn_1_A38(s32 fileNo);
s32 fn_1_A40(void);
s32 fn_1_A50(void);
s32 fn_1_A60(void);
s32 fn_1_A80(s32 playerNo);
s32 fn_1_A98(u32 no);
void fn_1_B14(u32 playerNo, s32 no, s32 charNo);
void fn_1_B4C(u32 playerNo);
s32 fn_1_B6C(void);

/* lib.c */
void fn_1_BBC(OMOBJMAN *objman);
void fn_1_C7C(void);
void fn_1_C80(OMOBJ *obj);
void fn_1_C84(OMOBJMAN *objman, HuVecF *pos, HuVecF *target, GXColor *color);
void fn_1_D8C(OMOBJ *obj);
void fn_1_DE4(void);
void fn_1_EFC(OMOBJ_FUNC hook);
void fn_1_F24(HuVecF *pos);
void fn_1_F8C(HuVecF *dir);
HuVecF *fn_1_FF4(void);
void fn_1_101C(s32 r, s32 g, s32 b, s32 a);
void fn_1_10A0(OMOBJMAN *objman, M675_FOG *fogTbl);
void fn_1_11A0(OMOBJ *obj);
void fn_1_11F8(s16 layerNo);
void fn_1_12EC(OMOBJ_FUNC hook);
void fn_1_132C(float time);
void fn_1_136C(OMOBJMAN *objman, u32 bits, float fov, float near, float far, float shadowDist, OM_CAMERA_VIEW *view);
void fn_1_16D8(OMOBJ *obj);
void fn_1_18FC(OMOBJ *obj, s32 bit, u32 no);
void fn_1_19F4(OMOBJ *obj, s32 bit, u32 no);
void fn_1_1DD8(u32 bits, HuVecF *dir, HuVecF *target, float fov, float dist);
s32 fn_1_1F84(u32 bits);
void fn_1_1FC8(M675_CAMHOOK hook);
void fn_1_1FF0(u32 bits, float aspect);
void fn_1_2064(s32 bit, float x, float y, float w, float h);
void fn_1_222C(u32 bits, float x, float y, float w, float h);
void fn_1_22AC(u32 bits, float x, float y, float w, float h);
void fn_1_232C(float fov);
void fn_1_235C(HuVecF *dir);
HuVecF *fn_1_23AC(void);
void fn_1_23DC(u8 r, u8 g, u8 b);
void fn_1_2414(u32 bits, void *data);
void fn_1_24CC(u32 bits);
s32 fn_1_296C(u32 bits);
double fn_1_29F0(M675_FIT *fit, M675_SPHERE *sphere, s32 num, HuVecF *out);
void fn_1_2F38(OMOBJMAN *objman, M675_SNDPARAM *paramTbl);
void fn_1_2FD4(OMOBJ *obj);
void fn_1_303C(OMOBJ *obj);
void fn_1_3094(OMOBJ *obj);
void fn_1_3164(OMOBJ_FUNC hook);
s32 fn_1_31A4(float x);
s32 fn_1_31D0(u32 bits, float x);
s32 fn_1_32EC(HuVecF *pos);
s32 fn_1_3318(u32 bits, HuVecF *pos);
s32 fn_1_350C(HuVecF *pos);
s32 fn_1_3538(u32 bits, HuVecF *pos);
s32 fn_1_379C(s32 seNo, HuVecF *pos);
s32 fn_1_37D0(u32 bits, s32 seNo, HuVecF *pos);
s32 fn_1_3C70(s32 seNo, HuVecF *pos);
s32 fn_1_3CA4(u32 bits, s32 seNo, HuVecF *pos);
s32 fn_1_3EE4(s32 seNo, HuVecF *pos, s32 panF, s32 volF);
s32 fn_1_3F28(u32 bits, s32 seNo, HuVecF *pos, s32 panF, s32 volF);
void fn_1_4424(s32 seNo, s32 seId, HuVecF *pos, s32 panF, s32 volF);
void fn_1_4470(u32 bits, s32 seNo, s32 seId, HuVecF *pos, s32 panF, s32 volF);
void fn_1_44E8(void);
s32 fn_1_4540(s32 dataNum);
s32 fn_1_45C4(s32 dataNum);
s32 fn_1_46CC(s32 modelId, s32 dataNum);
float fn_1_47DC(float start, float end, float t);
float fn_1_48F8(float start, float end);
float fn_1_49AC(HuVecF *a, HuVecF *b);
float fn_1_4A48(HuVecF *a, HuVecF *b);
void fn_1_4BB4(HuVecF *a, HuVecF *b, float t, HuVecF *out);
s32 fn_1_4C0C(HuVecF *start, HuVecF *end, float gravity, float height, HuVecF *vel);

/* player.c */
void fn_1_4F2C(OMOBJMAN *objman);
void fn_1_5048(void);
void fn_1_506C(OMOBJ *obj);
void fn_1_50BC(OMOBJ *obj);
void fn_1_516C(M675_OBJ *work);
void fn_1_5170(M675_OBJ *work);
void fn_1_527C(OMOBJ *obj);
void fn_1_55F4(OMOBJ *obj);
s32 fn_1_5740(M675_OBJ *work);
s32 fn_1_5998(M675_OBJ *work);
s32 fn_1_5CB4(M675_OBJ *work);
s32 fn_1_5EB4(M675_OBJ *work);
void fn_1_5FCC(OMOBJ *obj);
void fn_1_6068(OMOBJ *obj, s32 seNo);
void fn_1_60DC(M675_OBJ *work);
void fn_1_6198(OMOBJ *obj);
void fn_1_61F4(M675_OBJ *work);
void fn_1_6210(M675_OBJ *work, s32 motNo, float speed);
void fn_1_621C(OMOBJ *obj);
void fn_1_6284(OMOBJ *obj, s32 motNo);
BOOL fn_1_6460(OMOBJ *obj);
BOOL fn_1_64CC(OMOBJ *obj);
void fn_1_6524(M675_OBJ *work);
s32 fn_1_66EC(M675_COL *col, M675_COL *other);
void fn_1_67CC(M675_OBJ *work);
s32 fn_1_68B0(M675_OBJ *work, HuVecF *pos, float rotY, float speed);
void fn_1_6E78(M675_OBJ *work);
void fn_1_74C8(M675_OBJ *work);
void fn_1_74FC(M675_OBJ *work, s32 modelId);

/* object.c */
void fn_1_7554(OMOBJMAN *objman);
void fn_1_766C(void);
void fn_1_7670(OMOBJ *obj);
void fn_1_7680(OMOBJ *obj);
void fn_1_7684(OMOBJMAN *objman, M675_OBJDEF *def);
void fn_1_7944(OMOBJ *obj);
OMOBJ *fn_1_7998(s32 type, s32 index);
void fn_1_7A20(OMOBJ *obj, s32 motNo, s32 shapeF);
void fn_1_7B58(OMOBJ *obj, s32 motNo);
void fn_1_7C64(OMOBJ *obj, s32 motNo);
BOOL fn_1_7D88(OMOBJ *obj);
BOOL fn_1_7DF0(s32 type, s32 index, char *name, HuVecF *pos, HuVecF *rot);
void fn_1_7F2C(OMOBJ *obj);
void fn_1_7F64(OMOBJ *obj);
void fn_1_8020(OMOBJ *obj);
void fn_1_80CC(OMOBJ *obj);
void fn_1_80D0(OMOBJ *obj);
void fn_1_81A8(OMOBJ *obj);
void fn_1_8394(s32 frame, HuVecF *pos, HuVecF *rot);
void fn_1_84C4(OMOBJ *obj);
void fn_1_8624(OMOBJ *obj);
void fn_1_8634(OMOBJ *obj);
void fn_1_8AC4(s32 no);
void fn_1_8B64(OMOBJ *obj);
void fn_1_8CBC(OMOBJ *obj);
void fn_1_8FE0(OMOBJ *obj);
void fn_1_92A0(OMOBJ *obj);

void fn_1_9AF0(OMOBJ *obj, s32 dataNum, s32 type, float ofsY, float height);
void fn_1_9C3C(s32 playerNo, HuVecF *out);
void fn_1_9CAC(OMOBJ *obj);
void fn_1_9E18(OMOBJ *obj);
void fn_1_9F84(OMOBJ *obj);
void fn_1_A0F0(OMOBJ *obj);
void fn_1_A274(M675_BALL *ball);
void fn_1_A448(M675_BALL *ball);
void fn_1_A5B4(M675_BALL *ball);
void fn_1_A8EC(M675_BALL *ball);
void fn_1_AA48(M675_BALL *ball);
void fn_1_ACB0(M675_BALL *ball);
void fn_1_AD98(M675_BALL *ball);
void fn_1_ADDC(OMOBJ *obj);
void fn_1_AF38(OMOBJ *obj);
void fn_1_B114(OMOBJ *obj);
s32 fn_1_B330(M675_OBJ *work);
s32 fn_1_BA58(M675_OBJ *work);
s32 fn_1_BBDC(M675_OBJ *work);
s32 fn_1_BD84(M675_OBJ *work);
s32 fn_1_BE60(M675_OBJ *work);
s32 fn_1_C0B8(M675_OBJ *work);
s32 fn_1_C29C(M675_OBJ *work);
s32 fn_1_C7E0(M675_OBJ *work, float rate);
s32 fn_1_C94C(M675_OBJ *work, float speed);
s32 fn_1_CDF4(M675_OBJ *work, float gravity, float height, s32 wait, s32 turnF);
void fn_1_D148(OMOBJ *obj);
void fn_1_D278(OMOBJ *obj);
s32 fn_1_D3BC(void);
s32 fn_1_D3CC(void);
void fn_1_D3DC(s32 type, s32 no, HuVecF *pos);
void fn_1_D494(s32 no, s32 unk);
HuVecF *fn_1_D550(s32 type, s32 no);

/* draw.c */
void fn_1_D638(OMOBJMAN *objman);
void fn_1_D6F0(void);
void fn_1_D6F4(OMOBJ *obj);
void fn_1_D704(OMOBJ *obj);
void fn_1_D708(OMOBJ *obj);
void fn_1_D840(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx);
void fn_1_D9A4(OMOBJ *obj);
void fn_1_DAC4(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx);
void fn_1_DCD8(OMOBJ *obj);
void fn_1_DE14(HU3D_MODEL *model, Mtx *mtx);
void fn_1_E0F0(HuVecF *pos);
void fn_1_E434(HuVecF *pos, HuVecF *vel);
void fn_1_E4F8(HuVecF *pos, float radius, s32 num);
void fn_1_E918(M675_SHADOW *shadow);

/* score.c */
void fn_1_E9A8(OMOBJMAN *objman);
void fn_1_EA30(void);
void fn_1_EA34(OMOBJ *obj);
void fn_1_EA70(OMOBJ *obj);
void fn_1_EA98(OMOBJ *obj);
void fn_1_ED00(OMOBJ *obj);
void fn_1_EEFC(M675_SCOREENTRY *entry);
void fn_1_EF88(s32 playerNo, s32 value);
void fn_1_F004(void);
s32 fn_1_F058(s32 playerNo);
void fn_1_F0B0(s32 playerNo, float *x, float *y);
s32 fn_1_F110(void);

/* hit.c */
void fn_1_F118(OMOBJMAN *objman);
void fn_1_F1A0(void);
void fn_1_F1A4(OMOBJ *obj);
void fn_1_F1B4(OMOBJ *obj);
void fn_1_F268(OMOBJ *obj);
s32 fn_1_F4FC(M675_COL *col, M675_COL *other);
s32 fn_1_F8AC(M675_COL *col, M675_FIELD *field);
s32 fn_1_FE84(M675_COL *col, M675_FIELD *field);
s32 fn_1_10170(M675_COL *col);
s32 fn_1_10200(M675_FIELD *field);
void fn_1_10290(s32 no);
void *fn_1_10310(s32 no);
M675_FIELD *fn_1_1039C(u32 type, s32 no);

#endif
