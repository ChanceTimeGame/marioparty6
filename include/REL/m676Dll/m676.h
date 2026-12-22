#ifndef _REL_M676DLL_M676_H
#define _REL_M676DLL_M676_H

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
#include "game/mgtimer.h"
#include "game/pad.h"
#include "game/sprite.h"

/* One camera of the camera object (fn_1_1E50), one per camera bit (size 0xB8) */
typedef struct M676Camera_s {
    s32 motF; /* 0x00: a camera motion runs (fn_1_2EF8) */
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
    float rate; /* 0xA0 */
    float unkA4; /* 0xA4 */
    float swayAngle; /* 0xA8 */
    float sway; /* 0xAC */
    u8 unkB0[8]; /* 0xB0 */
} M676_CAMERA;

typedef void (*M676_CAMHOOK)(OMOBJ *obj, s32 bit, u32 no);

/* The camera object's work (fn_1_1E50) (size 0xBA8) */
typedef struct M676CamWork_s {
    u32 bits; /* 0x00 */
    float shadowDist; /* 0x04: > 0 recreates the shadow every frame */
    float shadowFov; /* 0x08 */
    HuVecF shadowDir; /* 0x0C */
    GXColor shadowCol; /* 0x18 */
    M676_CAMHOOK hook; /* 0x1C */
    M676_CAMERA cam[16]; /* 0x20 */
    s32 shadowInitF; /* 0xBA0 */
    s32 unkBA4; /* 0xBA4 */
} M676_CAMWORK;

/* The global light object's work (fn_1_1768) (size 0x30) */
typedef struct M676Light_s {
    s16 lightId; /* 0x00 */
    OMOBJ_FUNC hook; /* 0x04 */
    HuVecF pos; /* 0x08 */
    HuVecF target; /* 0x14 */
    HuVecF dir; /* 0x20 */
    GXColor color; /* 0x2C */
} M676_LIGHT;

/* A fog table entry (fn_1_1B84), the table ends with layer -1 (size 0x18) */
typedef struct M676Fog_s {
    s32 layer; /* 0x00 */
    s32 camBit; /* 0x04 */
    s32 type; /* 0x08 */
    float start; /* 0x0C */
    float end; /* 0x10 */
    GXColor color; /* 0x14 */
} M676_FOG;

/* The fog object's work (fn_1_1B84) (size 0xC) */
typedef struct M676FogWork_s {
    M676_FOG *fogTbl; /* 0x00 */
    OMOBJ_FUNC hook; /* 0x04 */
    float time; /* 0x08 */
} M676_FOGWORK;

/* A sound area entry, the table ends with bits 0 (size 0x24) */
typedef struct M676SndParam_s {
    u32 bits; /* 0x00: camera bits */
    s32 panMin; /* 0x04 */
    s32 panMax; /* 0x08 */
    s32 volMin; /* 0x0C */
    s32 volMid; /* 0x10 */
    s32 volMax; /* 0x14 */
    float far; /* 0x18 */
    float mid; /* 0x1C */
    float near; /* 0x20 */
} M676_SNDPARAM;

/* A followed sound effect (fn_1_4F54) (size 0x18) */
typedef struct M676Snd_s {
    s32 seId; /* 0x00 */
    s32 seNo; /* 0x04 */
    u32 bits; /* 0x08 */
    s32 panF; /* 0x0C */
    s32 volF; /* 0x10 */
    HuVecF *pos; /* 0x14 */
} M676_SND;

/* The sound object's work (fn_1_3A1C) (size 0x608) */
typedef struct M676SndWork_s {
    M676_SNDPARAM *paramTbl; /* 0x00 */
    OMOBJ_FUNC hook; /* 0x04 */
    M676_SND snd[64]; /* 0x08 */
} M676_SNDWORK;

/* The camera fit parameters (fn_1_34D4) */
typedef struct M676Fit_s {
    HuVecF dir; /* 0x00 */
    HuVecF up; /* 0x0C */
    float fov; /* 0x18 */
    s32 w; /* 0x1C */
    s32 h; /* 0x20 */
    s32 marginX; /* 0x24 */
    s32 marginY; /* 0x28 */
} M676_FIT;

/* A sphere to keep in view (fn_1_34D4) (size 0x10) */
typedef struct M676Sphere_s {
    HuVecF pos; /* 0x00 */
    float radius; /* 0x0C */
} M676_SPHERE;

/* A sphere in the hit list (fn_1_126A4); a player's and an object's work start
   with one (fn_1_13EC4) (size 0x44) */
typedef struct M676Col_s M676_COL;
typedef s32 (*M676_COLHOOK)(M676_COL *col, M676_COL *other);
struct M676Col_s {
    u32 flag; /* 0x00: 1 active */
    u32 mask; /* 0x04 */
    u32 type; /* 0x08: 0 player, a hook (fn_1_78B8) may look at it */
    s32 no; /* 0x0C */
    s32 unk10; /* 0x10 */
    OMOBJ *obj; /* 0x14 */
    OMOBJ *skipObj; /* 0x18: hits nothing of this object */
    OMOBJ_FUNC func; /* 0x1C: moves the models after a hit */
    M676_COLHOOK hook; /* 0x20 */
    HuVecF *pos; /* 0x24 */
    HuVecF *vel; /* 0x28 */
    HuVecF oldPos; /* 0x2C */
    float radius; /* 0x38 */
    float unk3C; /* 0x3C */
    s32 hitF; /* 0x40 */
    s32 hitNo; /* 0x44: the player that hit it */
};

/* A shadow drawn under a model (fn_1_11EA4) (size 0xC) */
typedef struct M676Shadow_s {
    s32 dispF; /* 0x00 */
    float radius; /* 0x04 */
    HuVecF *pos; /* 0x08 */
} M676_SHADOW;

/* The player parameters (lbl_1_data_23C) (size 0x3C) */
typedef struct M676PlayerParam_s {
    float radius; /* 0x00 */
    float height; /* 0x04 */
    float speed; /* 0x08 */
    float unkC; /* 0x0C */
    float gravity; /* 0x10 */
    s32 motStand; /* 0x14 */
    s32 motWalk; /* 0x18 */
    float walkSpeed; /* 0x1C */
    s32 motRun; /* 0x20 */
    float runSpeed; /* 0x24 */
    s32 motJump; /* 0x28 */
    s32 motLand; /* 0x2C */
    s32 unk30; /* 0x30 */
    s32 motWin; /* 0x34 */
    s32 motLose; /* 0x38 */
} M676_PLAYERPARAM;

/* The common head of a player's and an object's work (size 0x1A4) */
typedef struct M676Obj_s {
    M676_COL col; /* 0x000 */
    s32 camNo; /* 0x048: the player's number (obj->work[1]) */
    s32 unk4C; /* 0x04C */
    s32 posNo; /* 0x050: obj->work[2] */
    s32 padF; /* 0x054: reads its pad */
    HuVecF basePos; /* 0x058 */
    HuVecF pos; /* 0x064 */
    HuVecF vel; /* 0x070 */
    HuVecF rot; /* 0x07C */
    float baseRotY; /* 0x088 */
    u32 btnDown; /* 0x08C */
    u32 btn; /* 0x090 */
    float stkAngle; /* 0x094 */
    float stkMag; /* 0x098 */
    s32 motNo; /* 0x09C */
    s32 motTime; /* 0x0A0 */
    s32 nextMotNo; /* 0x0A4 */
    float nextMotSpeed; /* 0x0A8 */
    s32 mode; /* 0x0AC */
    s32 time; /* 0x0B0 */
    float timer; /* 0x0B4 */
    float targetRotY; /* 0x0B8 */
    HuVecF targetPos; /* 0x0BC */
    s32 subMode; /* 0x0C8 */
    s32 subTime; /* 0x0CC */
    s32 unkD0; /* 0x0D0 */
    s32 actMode; /* 0x0D4 */
    s32 actTime; /* 0x0D8 */
    s32 unkDC; /* 0x0DC */
    s32 unkE0; /* 0x0E0: frame counter */
    s32 comF; /* 0x0E4 */
    s32 comDif; /* 0x0E8 */
    s32 comMode; /* 0x0EC */
    s32 comWait; /* 0x0F0 */
    s32 comTime; /* 0x0F4 */
    s32 comAvoidTime; /* 0x0F8 */
    s32 comLimit; /* 0x0FC */
    s32 comBall; /* 0x100: the ball to ride */
    float comAngle; /* 0x104 */
    float comTurn; /* 0x108 */
    float comMag; /* 0x10C */
    s32 shiftF; /* 0x110 */
    s32 unk114; /* 0x114 */
    s32 unk118; /* 0x118: moves by itself */
    s32 jumpF; /* 0x11C */
    s32 unk120; /* 0x120 */
    OMOBJ *hitObj; /* 0x124: the player it touches (fn_1_78B8) */
    s32 stunTime; /* 0x128 */
    s32 stunMode; /* 0x12C */
    s32 unk130; /* 0x130 */
    float speedScale; /* 0x134 */
    s32 unk138; /* 0x138 */
    s32 rideMode; /* 0x13C: fn_1_704C */
    s32 rideTime; /* 0x140 */
    s32 ballNo; /* 0x144: the ball it rides, -1 none */
    s32 order; /* 0x148: from the left (fn_1_5C58) */
    float walkDist; /* 0x14C */
    M676_SHADOW shadow; /* 0x150 */
    HuVecF shadowPos; /* 0x15C */
    M676_PLAYERPARAM param; /* 0x168 */
} M676_OBJ;

/* A player's work (fn_1_5ED8) (size 0x1C0) */
typedef struct M676Player_s {
    M676_OBJ obj; /* 0x000 */
    s32 playerNo; /* 0x1A4 */
    s32 charNo; /* 0x1A8 */
    s32 modelId; /* 0x1AC */
    s32 mode; /* 0x1B0 */
    s32 unk1B4; /* 0x1B4 */
    s32 unk1B8; /* 0x1B8: frame counter */
    s32 unk1BC; /* 0x1BC */
} M676_PLAYER;

/* lbl_1_data_124 (size 0xC) */
typedef struct M676PlayerMot_s {
    u16 no; /* 0x00 */
    s16 ovlNo; /* 0x02 */
    float shift; /* 0x04 */
    u32 attr; /* 0x08 */
} M676_PLAYERMOT;

/* A COM parameter set (lbl_1_data_2A4) (size 0x8) */
typedef struct M676ComParam_s {
    float rate; /* 0x00 */
    s32 rank; /* 0x04: the ball it goes for (fn_1_FE28) */
} M676_COMPARAM;

/* A model motion of an object definition (size 0xC) */
typedef struct M676MotDef_s {
    s32 dataNum; /* 0x00: -1 none, -2 ends */
    float shift; /* 0x04 */
    u32 attr; /* 0x08 */
} M676_MOTDEF;

/* An object definition (lbl_1_data_55C), the table ends with num -1 (size 0x2C) */
typedef struct M676ObjDef_s {
    s32 num; /* 0x00 */
    s32 loadF; /* 0x04 */
    s32 type; /* 0x08 */
    s16 index; /* 0x0C */
    s16 layer; /* 0x0E */
    u32 attr; /* 0x10 */
    s32 shadow; /* 0x14 */
    s32 dataNum; /* 0x18 */
    M676_MOTDEF *mot; /* 0x1C */
    HuVecF *pos; /* 0x20 */
    float rotY; /* 0x24 */
    OMOBJ_FUNC func; /* 0x28 */
} M676_OBJDEF;

/* A coin or a coin bag (fn_1_CB74, fn_1_10288) (size 0xBC) */
typedef struct M676Ball_s {
    s32 type; /* 0x00 */
    s32 mode; /* 0x04: 0 free */
    float time; /* 0x08 */
    s32 unkC; /* 0x0C */
    s32 count; /* 0x10 */
    s32 modelId; /* 0x14 */
    s32 no; /* 0x18: player */
    s32 slot; /* 0x1C: place in lbl_1_bss_4A8 */
    HuVecF pos; /* 0x20 */
    HuVecF rot; /* 0x2C */
    HuVecF vel; /* 0x38 */
    HuVecF rotVel; /* 0x44 */
    float scale; /* 0x50 */
    float ofsY; /* 0x54 */
    float height; /* 0x58 */
    HuVecF start; /* 0x5C */
    HuVecF target; /* 0x68 */
    M676_COL col; /* 0x74 */
} M676_BALL;

typedef void (*M676_BALLFUNC)(M676_BALL *ball);

/* An object's work (fn_1_8A58) (size 0x2A4) */
typedef struct M676Work_s {
    M676_OBJ obj; /* 0x000 */
    M676_OBJDEF *def; /* 0x1A4 */
    s32 index; /* 0x1A8 */
    s32 motCnt; /* 0x1AC */
    HuVecF startPos; /* 0x1B0 */
    s32 mode; /* 0x1BC */
    s32 unk1C0; /* 0x1C0 */
    s32 time; /* 0x1C4 */
    s32 unk1C8; /* 0x1C8 */
    s32 lane; /* 0x1CC: the gap a rider changes over, or the step of the referee */
    s32 unk1D0; /* 0x1D0 */
    float angle; /* 0x1D4: the angle turned to */
    float rollDir; /* 0x1D8 */
    HuVecF dir; /* 0x1DC */
    u8 unk1E8[0x8C]; /* 0x1E8 */
    union {
        void *data;
        M676_BALL *ball;
    }; /* 0x274 */
    s32 seNo; /* 0x278 */
    s32 mdlId; /* 0x27C: the second model */
    s32 moveF; /* 0x280: rolls along a rail */
    s32 waitTime; /* 0x284 */
    s32 stopTime; /* 0x288 */
    s32 breakF; /* 0x28C */
    s32 useF; /* 0x290: a player took it */
    s32 rideF; /* 0x294: a player rides it */
    s32 goalF; /* 0x298 */
    float targetX; /* 0x29C */
    float targetZ; /* 0x2A0 */
} M676_WORK;

/* A place on the way where the rails cross (lbl_1_bss_5EC) (size 0x18) */
typedef struct M676Cross_s {
    s32 side; /* 0x00: 0 none, 1 to the right, 2 to the left */
    s32 link; /* 0x04: the other end */
    u32 useBits; /* 0x08: one per ball */
    HuVecF pos; /* 0x0C */
} M676_CROSS;

/* A rail's place (lbl_1_bss_C7C) (size 0x10) */
typedef struct M676Rail_s {
    s32 useF; /* 0x00 */
    HuVecF pos; /* 0x04 */
} M676_RAIL;

/* The object group's work (fn_1_88C0) (size 0x8) */
typedef struct M676ObjMan_s {
    s32 unk0; /* 0x00 */
    s32 unk4; /* 0x04 */
    s32 unk8; /* 0x08 */
} M676_OBJMAN;

/* The water surface (size 0xF4) */
typedef struct M676Water_s {
    GXTexObj screenTex; /* 0x00 */
    void *copyBuf; /* 0x20 */
    ANIMDATA *bumpAnim; /* 0x24 */
    ANIMDATA *waveAnim; /* 0x28 */
    Mtx model; /* 0x2C */
    Mtx texMtxWave; /* 0x5C */
    Mtx texMtxBump; /* 0x8C */
    Mtx texMtxWave2; /* 0xBC */
    float scrollA; /* 0xEC */
    float scrollB; /* 0xF0 */
} M676_WATER;

/* The draw object's work (fn_1_1033C) (size 0xF8) */
typedef struct M676DrawWork_s {
    s32 waterF; /* 0x00 */
    M676_WATER water; /* 0x04 */
} M676_DRAWWORK;

/* The shadows' work (fn_1_108A0) (size 0x78) */
typedef struct M676ShadowWork_s {
    M676_SHADOW *shadow[10]; /* 0x00 */
    float sinTbl[10]; /* 0x28 */
    float cosTbl[10]; /* 0x50 */
} M676_SHADOWWORK;

/* A player's score display (size 0x1C) */
typedef struct M676ScoreEntry_s {
    s32 value; /* 0x00 */
    float x; /* 0x04 */
    float y; /* 0x08 */
    s16 boxId; /* 0x0C */
    s16 grpId; /* 0x0E */
    MGSCORE *score; /* 0x10 */
    s32 mode; /* 0x14 */
    float scale; /* 0x18 */
} M676_SCOREENTRY;

/* The score object's work (fn_1_11F34) (size 0x74) */
typedef struct M676ScoreWork_s {
    s32 mode; /* 0x00 */
    M676_SCOREENTRY entry[4]; /* 0x04 */
} M676_SCOREWORK;

/* The field's border in the hit list (fn_1_13F54): unk10 10 is a raised ring with an
   inner and an outer ellipse, 11 an ellipse to stay inside or outside of, 12 a box,
   13 a box to stay inside of */
typedef struct M676Ring_s {
    u32 flag; /* 0x00 */
    u32 mask; /* 0x04 */
    u32 type; /* 0x08 */
    s32 no; /* 0x0C */
    s32 unk10; /* 0x10 */
    OMOBJ *obj; /* 0x14 */
    OMOBJ *skipObj; /* 0x18 */
    OMOBJ_FUNC func; /* 0x1C */
    HuVecF pos; /* 0x20 */
    float ofsY; /* 0x2C */
    float height; /* 0x30 */
    float inX; /* 0x34 */
    float inZ; /* 0x38 */
    float outX; /* 0x3C */
    float outZ; /* 0x40 */
} M676_RING;

typedef struct M676Wall_s {
    u32 flag; /* 0x00 */
    u32 mask; /* 0x04 */
    u32 type; /* 0x08 */
    s32 no; /* 0x0C */
    s32 unk10; /* 0x10 */
    OMOBJ *obj; /* 0x14 */
    OMOBJ *skipObj; /* 0x18 */
    OMOBJ_FUNC func; /* 0x1C */
    HuVecF pos; /* 0x20 */
    float x; /* 0x2C */
    float z; /* 0x30 */
    s32 insideF; /* 0x34 */
} M676_WALL;

typedef struct M676Box_s {
    u32 flag; /* 0x00 */
    u32 mask; /* 0x04 */
    u32 type; /* 0x08 */
    s32 no; /* 0x0C */
    s32 unk10; /* 0x10 */
    OMOBJ *obj; /* 0x14 */
    OMOBJ *skipObj; /* 0x18 */
    OMOBJ_FUNC func; /* 0x1C */
    HuVecF min; /* 0x20 */
    HuVecF max; /* 0x2C */
} M676_BOX;

/* Any entry of the hit list (size 0x48) */
typedef union M676Field_u {
    struct {
        u32 flag; /* 0x00 */
        u32 mask; /* 0x04 */
        u32 type; /* 0x08 */
        s32 no; /* 0x0C */
        s32 unk10; /* 0x10 */
        OMOBJ *obj; /* 0x14 */
        OMOBJ *skipObj; /* 0x18 */
        OMOBJ_FUNC func; /* 0x1C */
        HuVecF pos; /* 0x20 */
    };
    M676_COL col;
    M676_RING ring;
    M676_WALL wall;
    M676_BOX box;
} M676_FIELD;

/* The hit object's work (fn_1_126A4) (size 0x180) */
typedef struct M676HitWork_s {
    s32 mode; /* 0x00 */
    s32 time; /* 0x04 */
    M676_COL *col[84]; /* 0x08 */
    M676_FIELD *field[10]; /* 0x158 */
} M676_HITWORK;

/* m676.c */
extern MGTIMER *lbl_1_bss_0;
extern M676_SPHERE lbl_1_bss_4[20];
extern s32 lbl_1_bss_144;
extern s32 lbl_1_bss_148;
extern s32 lbl_1_bss_14C;
extern s16 lbl_1_bss_150[4];
extern s16 lbl_1_bss_158[4];
extern s16 lbl_1_bss_160[4];
extern s16 lbl_1_bss_168[4];
extern s16 lbl_1_bss_170[4];
extern s32 lbl_1_bss_178;
extern s32 lbl_1_bss_17C;
extern s32 lbl_1_bss_180;
extern s32 lbl_1_bss_184;
extern s32 lbl_1_bss_188;
extern s32 lbl_1_bss_18C;
extern s32 lbl_1_bss_190;
extern s32 lbl_1_bss_194;
extern s32 lbl_1_bss_198;
extern OMOBJMAN *lbl_1_bss_19C;

extern OM_CAMERA_VIEW lbl_1_data_0[2];
extern HuVecF lbl_1_data_38;
extern HuVecF lbl_1_data_44;
extern GXColor lbl_1_data_50;
extern M676_FOG lbl_1_data_54[2];
extern M676_SNDPARAM lbl_1_data_84[2];
extern MGSEQ_PARAM lbl_1_data_CC;
extern HuVecF lbl_1_data_F4;

/* lib.c */
extern s32 lbl_1_bss_1A0[80];
extern s32 lbl_1_bss_2E0[80];
extern OMOBJ *lbl_1_bss_420;
extern OMOBJ *lbl_1_bss_424;
extern OMOBJ *lbl_1_bss_428;
extern OMOBJ *lbl_1_bss_42C;
extern OMOBJ *lbl_1_bss_430;
extern HuVecF lbl_1_data_120;
extern GXColor lbl_1_data_12C;

/* player.c */
extern s32 lbl_1_bss_438;
extern M676_OBJ *lbl_1_bss_43C[5];
extern u32 lbl_1_bss_450;
extern u32 lbl_1_bss_454;
extern s32 lbl_1_bss_458[4];
extern OMOBJ *lbl_1_bss_468[4];
extern OMOBJ *lbl_1_bss_478;
extern s32 lbl_1_data_130[8];
extern M676_PLAYERMOT lbl_1_data_150[8];
extern HuVecF lbl_1_data_1B0[4];
extern float lbl_1_data_1E0[4];
extern HuVecF lbl_1_data_1F0[4];
extern float lbl_1_data_220[7];
extern M676_PLAYERPARAM lbl_1_data_23C;
extern M676_COMPARAM lbl_1_data_2A4[4];
extern HuVecF lbl_1_data_2C4;

/* object.c */
extern s32 lbl_1_bss_480[5];
extern s32 lbl_1_bss_494[5];
extern s32 lbl_1_bss_4A8[15 * 5];
extern s32 lbl_1_bss_5D4;
extern OMOBJ *lbl_1_bss_5D8[5];
extern M676_CROSS lbl_1_bss_5EC[14 * 5];
extern M676_RAIL lbl_1_bss_C7C[7 * 4];
extern s32 lbl_1_bss_E3C;
extern M676_FIELD lbl_1_bss_E40[1];
extern const HuVecF lbl_1_rodata_46C[4];
extern s32 lbl_1_bss_E88;
extern s32 lbl_1_bss_E8C;
extern s32 lbl_1_bss_E90;
extern OMOBJ *lbl_1_bss_E94;
extern OMOBJ *lbl_1_bss_E98;
extern OMOBJ *lbl_1_bss_E9C;
extern OMOBJ *lbl_1_bss_EA0[128];
extern OMOBJ *lbl_1_bss_10A0;
extern HuVecF lbl_1_data_2D0[2];
extern HuVecF lbl_1_data_2E8;
extern HuVecF lbl_1_data_2F4;
extern M676_MOTDEF lbl_1_data_300[9];
extern M676_OBJDEF lbl_1_data_36C[19];

/* draw.c, score.c, hit.c */
extern OMOBJ *lbl_1_bss_10A8;
extern OMOBJMAN *lbl_1_bss_10AC;
extern OMOBJ *lbl_1_bss_10B0;
extern OMOBJ *lbl_1_bss_10B8;

/* m676.c */
void ObjectSetup(void);
void fn_1_348(s16 mode, s16 frameNo);
void fn_1_384(s16 mode, s16 frameNo);
void fn_1_5B0(s16 mode, s16 frameNo);
void fn_1_5E8(s16 mode, s16 frameNo);
void fn_1_648(s16 mode, s16 frameNo);
void fn_1_748(s16 mode, s16 frameNo);
void fn_1_7DC(s16 mode, s16 frameNo);
void fn_1_8D0(s16 mode, s16 frameNo);
void fn_1_9E8(s16 mode, s16 frameNo);
void fn_1_A20(s16 mode, s16 frameNo);
s32 fn_1_A4C(s16 mode, s16 frameNo);
void fn_1_A70(float x, float y, float z, float radius);
void fn_1_AD4(void);
void fn_1_AE8(OM_CAMERA_VIEW *a, OM_CAMERA_VIEW *b, OM_CAMERA_VIEW *out, float t);
void fn_1_BA8(OMOBJ *obj, s32 bit, u32 no);
s32 fn_1_1480(s32 fileNo);
s32 fn_1_1488(void);
s32 fn_1_1498(void);
s32 fn_1_14A8(void);
s32 fn_1_14F4(s32 playerNo);
s32 fn_1_150C(u32 no);
void fn_1_1588(u32 playerNo, s32 no, s32 charNo);
void fn_1_15C0(u32 playerNo);
s32 fn_1_15E0(void);
void fn_1_1630(u32 playerNo);
s32 fn_1_1650(void);

/* lib.c */
void fn_1_16A0(OMOBJMAN *objman);
void fn_1_1760(void);
void fn_1_1764(OMOBJ *obj);
void fn_1_1768(OMOBJMAN *objman, HuVecF *pos, HuVecF *target, GXColor *color);
void fn_1_1870(OMOBJ *obj);
void fn_1_18C8(void);
void fn_1_19E0(OMOBJ_FUNC hook);
void fn_1_1A08(HuVecF *pos);
void fn_1_1A70(HuVecF *dir);
HuVecF *fn_1_1AD8(void);
void fn_1_1B00(s32 r, s32 g, s32 b, s32 a);
void fn_1_1B84(OMOBJMAN *objman, M676_FOG *fogTbl);
void fn_1_1C84(OMOBJ *obj);
void fn_1_1CDC(s16 layerNo);
void fn_1_1DD0(OMOBJ_FUNC hook);
void fn_1_1E10(float time);
void fn_1_1E50(OMOBJMAN *objman, u32 bits, float fov, float near, float far, float shadowDist, OM_CAMERA_VIEW *view);
void fn_1_21BC(OMOBJ *obj);
void fn_1_23E0(OMOBJ *obj, s32 bit, u32 no);
void fn_1_24D8(OMOBJ *obj, s32 bit, u32 no);
void fn_1_28BC(u32 bits, HuVecF *dir, HuVecF *target, float fov, float dist);
s32 fn_1_2A68(u32 bits);
void fn_1_2AAC(M676_CAMHOOK hook);
void fn_1_2AD4(u32 bits, float aspect);
void fn_1_2B48(s32 bit, float x, float y, float w, float h);
void fn_1_2D10(u32 bits, float x, float y, float w, float h);
void fn_1_2D90(u32 bits, float x, float y, float w, float h);
void fn_1_2E10(float fov);
void fn_1_2E40(HuVecF *dir);
HuVecF *fn_1_2E90(void);
void fn_1_2EC0(u8 r, u8 g, u8 b);
void fn_1_2EF8(u32 bits, void *data);
void fn_1_2FB0(u32 bits);
s32 fn_1_3450(u32 bits);
double fn_1_34D4(M676_FIT *fit, M676_SPHERE *sphere, s32 num, HuVecF *out);
void fn_1_3A1C(OMOBJMAN *objman, M676_SNDPARAM *paramTbl);
void fn_1_3AB8(OMOBJ *obj);
void fn_1_3B20(OMOBJ *obj);
void fn_1_3B78(OMOBJ *obj);
void fn_1_3C48(OMOBJ_FUNC hook);
s32 fn_1_3C88(float x);
s32 fn_1_3CB4(u32 bits, float x);
s32 fn_1_3DD0(HuVecF *pos);
s32 fn_1_3DFC(u32 bits, HuVecF *pos);
s32 fn_1_3FF0(HuVecF *pos);
s32 fn_1_401C(u32 bits, HuVecF *pos);
s32 fn_1_4280(s32 seNo, HuVecF *pos);
s32 fn_1_42B4(u32 bits, s32 seNo, HuVecF *pos);
s32 fn_1_4754(s32 seNo, HuVecF *pos);
s32 fn_1_4788(u32 bits, s32 seNo, HuVecF *pos);
s32 fn_1_49C8(s32 seNo, HuVecF *pos, s32 panF, s32 volF);
s32 fn_1_4A0C(u32 bits, s32 seNo, HuVecF *pos, s32 panF, s32 volF);
void fn_1_4F08(s32 seNo, s32 seId, HuVecF *pos, s32 panF, s32 volF);
void fn_1_4F54(u32 bits, s32 seNo, s32 seId, HuVecF *pos, s32 panF, s32 volF);
void fn_1_4FCC(void);
s32 fn_1_5024(s32 dataNum);
s32 fn_1_50A8(s32 dataNum);
s32 fn_1_51B0(s32 modelId, s32 dataNum);
float fn_1_52C0(float start, float end, float t);
float fn_1_53DC(float start, float end);
float fn_1_5490(HuVecF *a, HuVecF *b);
float fn_1_552C(HuVecF *a, HuVecF *b);
void fn_1_5698(HuVecF *a, HuVecF *b, float t, HuVecF *out);
s32 fn_1_56F0(HuVecF *start, HuVecF *end, float gravity, float height, HuVecF *vel);

/* player.c */
void fn_1_5A10(OMOBJMAN *objman);
void fn_1_5B2C(void);
void fn_1_5B50(OMOBJ *obj);
void fn_1_5BA0(OMOBJ *obj);
void fn_1_5C54(M676_OBJ *work);
void fn_1_5C58(void);
void fn_1_5DC4(M676_OBJ *work);
void fn_1_5ED8(OMOBJ *obj);
void fn_1_62B8(OMOBJ *obj);
s32 fn_1_6404(M676_OBJ *work);
s32 fn_1_649C(M676_OBJ *work);
s32 fn_1_67F8(M676_OBJ *work);
s32 fn_1_6984(M676_OBJ *work);
void fn_1_6A9C(OMOBJ *obj);
void fn_1_6B98(OMOBJ *obj, s32 seNo);
void fn_1_6C0C(OMOBJ *obj);
void fn_1_6CA4(M676_OBJ *work);
void fn_1_6CC0(M676_OBJ *work, s32 motNo, float speed);
void fn_1_6CCC(OMOBJ *obj);
void fn_1_6D34(OMOBJ *obj, s32 motNo);
BOOL fn_1_6F10(OMOBJ *obj);
BOOL fn_1_6F7C(OMOBJ *obj);
void fn_1_6FD4(M676_OBJ *work);
void fn_1_704C(M676_OBJ *work);
void fn_1_767C(M676_OBJ *work);
s32 fn_1_78B8(M676_COL *col, M676_COL *other);
s32 fn_1_7920(M676_OBJ *work, HuVecF *pos, float rotY, float speed);
void fn_1_7EE8(M676_OBJ *work);
void fn_1_8690(M676_OBJ *work);
void fn_1_86C4(M676_OBJ *work, s32 modelId);
void fn_1_871C(void);
s32 fn_1_8808(void);
void fn_1_8888(s32 playerNo);

/* object.c */
void fn_1_88C0(OMOBJMAN *objman);
void fn_1_89F0(void);
void fn_1_89F4(OMOBJ *obj);
void fn_1_8A04(OMOBJ *obj);
void fn_1_8A58(OMOBJMAN *objman, M676_OBJDEF *def);
void fn_1_8D18(OMOBJ *obj);
OMOBJ *fn_1_8D6C(s32 type, s32 index);
void fn_1_8DF4(OMOBJ *obj, s32 motNo, s32 shapeF);
void fn_1_8F2C(OMOBJ *obj, s32 motNo);
void fn_1_9038(OMOBJ *obj, s32 motNo);
BOOL fn_1_915C(OMOBJ *obj);
BOOL fn_1_91C4(s32 type, s32 index, char *name, HuVecF *pos, HuVecF *rot);
void fn_1_9300(OMOBJ *obj);
void fn_1_9338(OMOBJ *obj);
void fn_1_93F4(OMOBJ *obj);
void fn_1_94A0(OMOBJ *obj);
void fn_1_94A4(OMOBJ *obj);
void fn_1_958C(OMOBJ *obj);
void fn_1_9650(OMOBJ *obj);
void fn_1_9688(OMOBJ *obj);
void fn_1_96A8(OMOBJ *obj);
void fn_1_9708(OMOBJ *obj);
void fn_1_9A94(OMOBJ *obj);
void fn_1_9C58(OMOBJ *obj);
void fn_1_9ED8(OMOBJ *obj);
void fn_1_A080(OMOBJ *obj);
void fn_1_A358(OMOBJ *obj);
void fn_1_A624(OMOBJ *obj);
void fn_1_AA3C(OMOBJ *obj);
void fn_1_AB10(OMOBJ *obj);
void fn_1_AC9C(OMOBJ *obj);
s32 fn_1_AE34(OMOBJ *obj, HuVecF *pos);
void fn_1_B4B4(OMOBJ *obj);
s32 fn_1_BE3C(M676_COL *col, M676_COL *other);
void fn_1_BFA4(OMOBJ *obj);
void fn_1_C1B8(void);
s32 fn_1_C2E4(HuVecF *pos, s32 num);
void fn_1_C4A4(HuVecF *pos, float ofs, float move);
void fn_1_C5D8(HuVecF *pos, float move);
void fn_1_CB74(OMOBJ *obj, s32 dataNum, s32 type, float ofsY, float height);
void fn_1_CCE0(s32 playerNo, HuVecF *out);
void fn_1_CE30(OMOBJ *obj);
void fn_1_D030(M676_BALL *ball);
void fn_1_D1E4(M676_BALL *ball);
void fn_1_D320(M676_BALL *ball);
void fn_1_D488(M676_BALL *ball);
void fn_1_D63C(M676_BALL *ball);
void fn_1_D724(M676_BALL *ball);
void fn_1_D768(M676_BALL *ball);
void fn_1_D8E4(OMOBJ *obj);
void fn_1_DA08(OMOBJ *obj);
s32 fn_1_DB74(M676_OBJ *base);
s32 fn_1_E024(M676_OBJ *base);
s32 fn_1_E184(M676_OBJ *base);
s32 fn_1_E260(M676_OBJ *base);
s32 fn_1_E4D4(M676_OBJ *base);
s32 fn_1_EAC8(M676_OBJ *base);
s32 fn_1_EC00(M676_OBJ *base, float rate);
s32 fn_1_ED6C(M676_OBJ *base, float speed);
s32 fn_1_F214(M676_OBJ *base, float gravity, float height, s32 wait, s32 turnF);
void fn_1_F548(OMOBJ *obj);
void fn_1_F678(OMOBJ *obj);
OMOBJ *fn_1_FF18(HuVecF *pos, float rotY, float range, float maxDist, OMOBJ *skipObj);
float fn_1_FCA0(void);
void fn_1_10288(s32 type, s32 no, HuVecF *pos, s32 slot);
void fn_1_AF20(OMOBJ *obj);
void fn_1_B228(OMOBJ *obj);
void fn_1_B284(OMOBJ *obj);
void fn_1_B2C4(OMOBJ *obj);
void fn_1_B2F4(OMOBJ *obj);
void fn_1_C110(OMOBJ *obj);
void fn_1_C800(OMOBJ *obj);
void fn_1_CD50(OMOBJ *obj);
void fn_1_CDC0(OMOBJ *obj);
void fn_1_D794(OMOBJ *obj);
s32 fn_1_F7BC(void);
s32 fn_1_F7CC(void);
s32 fn_1_F7DC(HuVecF *pos);
s32 fn_1_F828(void);
s32 fn_1_F8B4(void);
s32 fn_1_F940(s32 no, HuVecF *pos);
void fn_1_F9B0(s32 no, s32 playerNo, s32 charNo);
s32 fn_1_FA68(HuVecF *pos, float rotY);
s32 fn_1_FBCC(s32 no);
s32 fn_1_FC30(s32 no, HuVecF *pos);
float fn_1_FD64(void);
s32 fn_1_FE28(s32 rank);
void fn_1_10240(s32 no);

/* draw.c */
void fn_1_1033C(OMOBJMAN *objman);
void fn_1_103F4(void);
void fn_1_103F8(OMOBJ *obj);
void fn_1_10408(OMOBJ *obj);
void fn_1_10430(OMOBJ *obj);
void fn_1_10550(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx);
void fn_1_10764(OMOBJ *obj);
void fn_1_108A0(HU3D_MODEL *model, Mtx *mtx);
void fn_1_10B7C(OMOBJ *obj);
void fn_1_10C08(OMOBJ *obj);
void fn_1_10C5C(HU3D_MODEL *model, Mtx *mtx);
void fn_1_10CB4(HU3D_MODEL *model, Mtx *mtx);
void fn_1_10D0C(OMOBJ *obj, M676_WATER *water);
void fn_1_10E54(HuVecF *pos, float *far);
void fn_1_10EC4(M676_WATER *water);
void fn_1_11124(M676_WATER *water);
void fn_1_11184(M676_WATER *water, GXTexMapID map, u32 texMtx, Mtx mtx);
void fn_1_11238(M676_WATER *water, GXTexMapID map, u32 texMtx);
void fn_1_11294(M676_WATER *water, GXTexMapID map, u32 texMtx);
void fn_1_112F0(M676_WATER *water, GXIndTexStageID stage, GXTexMapID map, GXTexCoordID coord);
void fn_1_11340(M676_WATER *water, Mtx *mtx);
void fn_1_113A0(M676_WATER *water, Mtx *mtx);
void fn_1_11928(M676_WATER *water);
void fn_1_119B0(HuVecF *pos, HuVecF *vel);
void fn_1_11A74(HuVecF *pos, float radius, s32 num);
void fn_1_11EA4(M676_SHADOW *shadow);

/* score.c */
void fn_1_11F34(OMOBJMAN *objman);
void fn_1_11FBC(void);
void fn_1_11FC0(OMOBJ *obj);
void fn_1_11FFC(OMOBJ *obj);
void fn_1_12024(OMOBJ *obj);
void fn_1_1228C(OMOBJ *obj);
void fn_1_12488(M676_SCOREENTRY *entry);
void fn_1_12514(s32 playerNo, s32 value);
void fn_1_12590(void);
s32 fn_1_125E4(s32 playerNo);
void fn_1_1263C(s32 playerNo, float *x, float *y);
s32 fn_1_1269C(void);

/* hit.c */
void fn_1_126A4(OMOBJMAN *objman);
void fn_1_1272C(void);
void fn_1_12730(OMOBJ *obj);
void fn_1_12740(OMOBJ *obj);
s32 fn_1_12E04(M676_COL *col, M676_COL *other);
s32 fn_1_131B4(M676_COL *col, M676_FIELD *field);
s32 fn_1_1378C(M676_COL *col, M676_FIELD *field);
s32 fn_1_13A78(M676_COL *col, M676_FIELD *field);
s32 fn_1_13C5C(s32 axis, M676_COL *col, M676_FIELD *field, float t);
s32 fn_1_13E3C(M676_COL *col, M676_FIELD *field);
s32 fn_1_13EC4(M676_COL *col);
s32 fn_1_13F54(M676_FIELD *field);
void fn_1_13FE4(s32 no);
void *fn_1_14064(s32 no);
M676_FIELD *fn_1_140F0(u32 type, s32 no);

#endif
