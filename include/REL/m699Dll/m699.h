#ifndef _REL_M699DLL_M699_H
#define _REL_M699DLL_M699_H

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

/* One camera of the camera object (fn_1_1A68), one per camera bit (size 0xB8) */
typedef struct M699Camera_s {
    s32 motF; /* 0x00: a camera motion runs (fn_1_2B00) */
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
    u8 unkA4[8]; /* 0xA4 */
    HuVecF goal; /* 0xAC */
} M699_CAMERA;

typedef void (*M699_CAMHOOK)(OMOBJ *obj, s32 bit, u32 no);

/* The camera object's work (fn_1_1A68) (size 0xBA8) */
typedef struct M699CamWork_s {
    u32 bits; /* 0x00 */
    float shadowDist; /* 0x04: > 0 recreates the shadow every frame */
    float shadowFov; /* 0x08 */
    HuVecF shadowDir; /* 0x0C */
    GXColor shadowCol; /* 0x18 */
    M699_CAMHOOK hook; /* 0x1C */
    M699_CAMERA cam[16]; /* 0x20 */
    s32 shadowInitF; /* 0xBA0 */
    s32 unkBA4; /* 0xBA4 */
} M699_CAMWORK;

/* The global light object's work (fn_1_1380) (size 0x30) */
typedef struct M699Light_s {
    s16 lightId; /* 0x00 */
    OMOBJ_FUNC hook; /* 0x04 */
    HuVecF pos; /* 0x08 */
    HuVecF target; /* 0x14 */
    HuVecF dir; /* 0x20 */
    GXColor color; /* 0x2C */
} M699_LIGHT;

/* A fog table entry (fn_1_179C), the table ends with layer -1 (size 0x18) */
typedef struct M699Fog_s {
    s32 layer; /* 0x00 */
    s32 camBit; /* 0x04 */
    s32 type; /* 0x08 */
    float start; /* 0x0C */
    float end; /* 0x10 */
    GXColor color; /* 0x14 */
} M699_FOG;

/* The fog object's work (fn_1_179C) (size 0xC) */
typedef struct M699FogWork_s {
    M699_FOG *fogTbl; /* 0x00 */
    OMOBJ_FUNC hook; /* 0x04 */
    float time; /* 0x08 */
} M699_FOGWORK;

/* A sound area entry, the table ends with bits 0 (size 0x24) */
typedef struct M699SndParam_s {
    u32 bits; /* 0x00: camera bits */
    s32 panMin; /* 0x04 */
    s32 panMax; /* 0x08 */
    s32 volMin; /* 0x0C */
    s32 volMid; /* 0x10 */
    s32 volMax; /* 0x14 */
    float far; /* 0x18 */
    float mid; /* 0x1C */
    float near; /* 0x20 */
} M699_SNDPARAM;

/* A followed sound effect (fn_1_4B5C) (size 0x18) */
typedef struct M699Snd_s {
    s32 seId; /* 0x00 */
    s32 seNo; /* 0x04 */
    u32 bits; /* 0x08 */
    s32 panF; /* 0x0C */
    s32 volF; /* 0x10 */
    HuVecF *pos; /* 0x14 */
} M699_SND;

/* The sound object's work (fn_1_3624) (size 0x608) */
typedef struct M699SndWork_s {
    M699_SNDPARAM *paramTbl; /* 0x00 */
    OMOBJ_FUNC hook; /* 0x04 */
    M699_SND snd[64]; /* 0x08 */
} M699_SNDWORK;

/* The camera fit parameters (fn_1_30DC) */
typedef struct M699Fit_s {
    HuVecF dir; /* 0x00 */
    HuVecF up; /* 0x0C */
    float fov; /* 0x18 */
    s32 w; /* 0x1C */
    s32 h; /* 0x20 */
    s32 marginX; /* 0x24 */
    s32 marginY; /* 0x28 */
} M699_FIT;

/* A sphere to keep in view (fn_1_30DC) (size 0x10) */
typedef struct M699Sphere_s {
    HuVecF pos; /* 0x00 */
    float radius; /* 0x0C */
} M699_SPHERE;

/* A body in the hit list (fn_1_1B6E4): a sphere or, against the boxes, a box; a player's
   and an object's work start with one (fn_1_1D6BC) (size 0x6C) */
typedef struct M699Col_s M699_COL;
typedef s32 (*M699_COLHOOK)(M699_COL *col, M699_COL *other);
struct M699Col_s {
    u32 flag; /* 0x00: 1 active */
    u32 mask; /* 0x04 */
    u32 type; /* 0x08: 1 the ball, 2 a player */
    s32 no; /* 0x0C */
    s32 shape; /* 0x10: 0 here, the shapes of M699_FIELD */
    OMOBJ *obj; /* 0x14 */
    OMOBJ *skipObj; /* 0x18: hits nothing of this object */
    OMOBJ_FUNC func; /* 0x1C: moves the models after a hit */
    s32 unk20; /* 0x20 */
    M699_COLHOOK hook; /* 0x24 */
    HuVecF *pos; /* 0x28 */
    HuVecF *vel; /* 0x2C */
    HuVecF oldPos; /* 0x30 */
    float radius; /* 0x3C */
    float bottom; /* 0x40 */
    float top; /* 0x44 */
    float moveF; /* 0x48: is pushed away by another body */
    s32 hitF; /* 0x4C */
    s32 unk50; /* 0x50 */
    HuVecF boxMax; /* 0x54 */
    HuVecF boxMin; /* 0x60 */
};

/* A shadow drawn under a model (fn_1_E918) (size 0xC) */
typedef struct M699Shadow_s {
    s32 dispF; /* 0x00 */
    float radius; /* 0x04 */
    HuVecF *pos; /* 0x08 */
} M699_SHADOW;

/* The player parameters (lbl_1_data_370) (size 0x9C) */
typedef struct M699PlayerParam_s {
    float radius; /* 0x00 */
    float height; /* 0x04 */
    float speed; /* 0x08 */
    float jumpSpeed; /* 0x0C */
    float gravity; /* 0x10 */
    float passSpeed; /* 0x14 */
    float unk18; /* 0x18 */
    float unk1C; /* 0x1C */
    float unk20; /* 0x20 */
    float unk24; /* 0x24 */
    float unk28; /* 0x28 */
    float ballAngle; /* 0x2C */
    float ballDist; /* 0x30 */
    float ballOfsY; /* 0x34 */
    float ballPush; /* 0x38 */
    float ballHeight; /* 0x3C */
    float unk40; /* 0x40 */
    float dunkDist; /* 0x44 */
    s32 motStand; /* 0x48 */
    s32 motWalk; /* 0x4C */
    float walkSpeed; /* 0x50 */
    s32 motRun; /* 0x54 */
    float runSpeed; /* 0x58 */
    s32 motBallStand; /* 0x5C */
    s32 motBallWalk; /* 0x60 */
    float ballWalkSpeed; /* 0x64 */
    s32 motBallRun; /* 0x68 */
    float ballRunSpeed; /* 0x6C */
    s32 motJump; /* 0x70 */
    s32 motLand; /* 0x74 */
    s32 motSteal; /* 0x78 */
    s32 motCatch; /* 0x7C */
    s32 motPass; /* 0x80 */
    s32 motBallJump; /* 0x84 */
    s32 motShoot; /* 0x88 */
    s32 motDunk; /* 0x8C */
    s32 motDunkEnd; /* 0x90 */
    s32 motWin; /* 0x94 */
    s32 motLose; /* 0x98 */
} M699_PLAYERPARAM;

/* The character's own parameters (lbl_1_data_40C) (size 0x1C) */
typedef struct M699CharParam_s {
    float ballAngle; /* 0x00 */
    float ballDist; /* 0x04 */
    float ballOfsY; /* 0x08 */
    float ballPush; /* 0x0C */
    float ballHeight; /* 0x10 */
    float unk14; /* 0x14 */
    float dunkDist; /* 0x18 */
} M699_CHARPARAM;

/* The common head of a player's and a goalkeeper's work (size 0x288) */
typedef struct M699Obj_s M699_OBJ;
typedef void (*M699_COMFUNC)(M699_OBJ *work);
struct M699Obj_s {
    M699_COL col; /* 0x00 */
    u32 teamNo; /* 0x6C */
    u32 memberNo; /* 0x70 */
    s32 posNo; /* 0x74 */
    s32 padF; /* 0x78 */
    HuVecF pos; /* 0x7C */
    HuVecF vel; /* 0x88 */
    HuVecF rot; /* 0x94 */
    u32 btnDown; /* 0xA0 */
    u32 btn; /* 0xA4 */
    float stkAngle; /* 0xA8 */
    float stkMag; /* 0xAC */
    s32 motNo; /* 0xB0 */
    s32 motTime; /* 0xB4 */
    s32 nextMotNo; /* 0xB8 */
    float nextMotSpeed; /* 0xBC */
    s32 mode; /* 0xC0 */
    s32 time; /* 0xC4 */
    s32 comF; /* 0xC8 */
    u32 comDif; /* 0xCC */
    s32 comMode; /* 0xD0 */
    s32 unkD4; /* 0xD4 */
    s32 comTurnF; /* 0xD8 */
    HuVecF unkDC; /* 0xDC */
    float unkE8; /* 0xE8 */
    M699_COMFUNC comFunc; /* 0xEC */
    s32 comState; /* 0xF0 */
    s32 comTime; /* 0xF4 */
    float comTimer; /* 0xF8 */
    s32 comWork0; /* 0xFC */
    s32 comWork1; /* 0x100 */
    s32 comWork2; /* 0x104 */
    float unk108; /* 0x108 */
    float comAngle; /* 0x10C */
    float unk110; /* 0x110 */
    float unk114; /* 0x114 */
    float comMag; /* 0x118 */
    float unk11C; /* 0x11C */
    s32 unk120; /* 0x120 */
    s32 motLockF; /* 0x124 */
    s32 aimF; /* 0x128 */
    s32 autoF; /* 0x12C */
    s32 jumpF; /* 0x130 */
    s32 bumpF; /* 0x134 */
    s32 squashF; /* 0x138 */
    HuVecF targetPos; /* 0x13C */
    M699_OBJ *hitWork; /* 0x148 */
    s32 stunTime; /* 0x14C */
    float squashScale; /* 0x150 */
    float squashRate; /* 0x154 */
    s32 squashMode; /* 0x158 */
    s32 squashTime; /* 0x15C */
    s32 squashWait; /* 0x160 */
    float speedScale; /* 0x164 */
    float scaleY; /* 0x168 */
    s32 actMode; /* 0x16C */
    s32 actTime; /* 0x170 */
    float dunkAngle; /* 0x174 */
    s32 holdTime; /* 0x178 */
    s32 passNo; /* 0x17C */
    s32 lobF; /* 0x180 */
    s32 ballWait; /* 0x184 */
    s32 stealTime; /* 0x188 */
    M699_OBJ *partner[2]; /* 0x18C */
    s32 shadowF; /* 0x194 */
    s32 shadowMdlId; /* 0x198 */
    float shadowScale; /* 0x19C */
    s32 throwInF; /* 0x1A0 */
    s32 throwInReadyF; /* 0x1A4 */
    s32 throwInMode; /* 0x1A8 */
    s32 throwInTime; /* 0x1AC */
    HuVecF throwInPos; /* 0x1B0 */
    s32 returnF; /* 0x1BC */
    s32 returnMode; /* 0x1C0 */
    s32 returnTime; /* 0x1C4 */
    s32 itemF; /* 0x1C8 */
    s32 itemMdlId; /* 0x1CC */
    HuVecF itemPos; /* 0x1D0 */
    float unk1DC; /* 0x1DC */
    float dribbleAngle; /* 0x1E0 */
    float shootError; /* 0x1E4 */
    s32 hitTime; /* 0x1E8 */
    M699_PLAYERPARAM param; /* 0x1EC */
};

/* A player's work (fn_1_62CC) (size 0x2A8) */
typedef struct M699Player_s {
    M699_OBJ obj; /* 0x000 */
    s32 playerNo; /* 0x288 */
    s32 charNo; /* 0x28C */
    s32 mode; /* 0x290 */
    s32 unk294; /* 0x294 */
    s32 unk298; /* 0x298 */
    s32 unk29C; /* 0x29C */
    s32 unk2A0; /* 0x2A0 */
    s32 unk2A4; /* 0x2A4 */
} M699_PLAYER;

/* A COM parameter set (lbl_1_data_5F4) (size 0x18) */
typedef struct M699ComParam_s {
    float unk0; /* 0x00 */
    float unk4; /* 0x04 */
    float unk8; /* 0x08 */
    float unkC; /* 0x0C */
    float unk10; /* 0x10 */
    float unk14; /* 0x14 */
} M699_COMPARAM;

/* lbl_1_data_138 (size 0xC) */
typedef struct M699PlayerMot_s {
    u16 no; /* 0x00 */
    s16 ovlNo; /* 0x02 */
    float shift; /* 0x04 */
    u32 attr; /* 0x08 */
} M699_PLAYERMOT;

/* A model motion of an object definition (size 0xC) */
typedef struct M699MotDef_s {
    s32 dataNum; /* 0x00: -1 none, -2 ends */
    float shift; /* 0x04 */
    u32 attr; /* 0x08 */
} M699_MOTDEF;

/* An object definition (lbl_1_data_BBC), the table ends with num -1 (size 0x2C) */
typedef struct M699ObjDef_s {
    s32 num; /* 0x00 */
    s32 loadF; /* 0x04 */
    s32 type; /* 0x08 */
    s16 index; /* 0x0C */
    s16 layer; /* 0x0E */
    u32 attr; /* 0x10 */
    s32 shadow; /* 0x14 */
    s32 dataNum; /* 0x18 */
    M699_MOTDEF *mot; /* 0x1C */
    HuVecF *pos; /* 0x20 */
    float rotY; /* 0x24 */
    OMOBJ_FUNC func; /* 0x28 */
} M699_OBJDEF;

/* An object's work (fn_1_FED4) (size 0x39C) */
typedef struct M699Work_s {
    M699_OBJ obj; /* 0x000 */
    M699_OBJDEF *def; /* 0x288 */
    s32 index; /* 0x28C */
    s32 motCnt; /* 0x290 */
    HuVecF startPos; /* 0x294 */
    s32 mode; /* 0x2A0 */
    s32 unk2A4; /* 0x2A4 */
    s32 time; /* 0x2A8 */
    s32 unk2AC; /* 0x2AC */
    s32 count; /* 0x2B0: the bus: the next motion, a goal: frames until the next hit */
    u8 unk2B4[0xC]; /* 0x2B4 */
    HuVecF goalPos; /* 0x2C0 */
    u8 unk2CC[0xC]; /* 0x2CC */
    Mtx mtx; /* 0x2D8 */
    u8 unk308[0x30]; /* 0x308 */
    Quaternion quat; /* 0x338 */
    u8 unk348[0x14]; /* 0x348 */
    s32 seNo; /* 0x35C */
    float vol; /* 0x360 */
    s32 dispF; /* 0x364 */
    s32 lastTeam; /* 0x368 */
    s32 point; /* 0x36C */
    M699_OBJ *owner; /* 0x370: the player that has the ball */
    s32 ownerTime; /* 0x374 */
    s32 dribbleF; /* 0x378 */
    s32 unk37C; /* 0x37C */
    s32 unk380; /* 0x380 */
    float dribbleAngle; /* 0x384 */
    s32 seWait; /* 0x388 */
    s32 seF; /* 0x38C */
    s32 stopMode; /* 0x390 */
    s32 stopTime; /* 0x394 */
    M699_OBJ *homeWork; /* 0x398: the player the ball turns to */
} M699_WORK;

/* The object group's work (fn_1_FD3C) (size 0xC) */
typedef struct M699ObjMan_s {
    s32 unk0; /* 0x00 */
    s32 cheerTime; /* 0x04 */
    s32 mdlId; /* 0x08: the hooks of the audience */
} M699_OBJMAN;

/* The common head of the fixed shapes in the hit list (fn_1_1D734) (size 0x24) */
typedef struct M699Field_s {
    u32 flag; /* 0x00: 1 active */
    u32 mask; /* 0x04 */
    u32 type; /* 0x08: 4 a goal, 5 a goal's net */
    s32 no; /* 0x0C */
    s32 shape; /* 0x10: 10 to 14 */
    OMOBJ *obj; /* 0x14 */
    OMOBJ *skipObj; /* 0x18 */
    OMOBJ_FUNC func; /* 0x1C */
    s32 hitF; /* 0x20 */
} M699_FIELD;

/* An upright cylinder (fn_1_1C280) (size 0x38) */
typedef struct M699FieldCyl_s {
    u32 flag; /* 0x00: 1 active */
    u32 mask; /* 0x04 */
    u32 type; /* 0x08: 4 a goal, 5 a goal's net */
    s32 no; /* 0x0C */
    s32 shape; /* 0x10: 10 */
    OMOBJ *obj; /* 0x14 */
    OMOBJ *skipObj; /* 0x18 */
    OMOBJ_FUNC func; /* 0x1C */
    s32 hitF; /* 0x20 */
    HuVecF pos; /* 0x24 */
    float radius; /* 0x30 */
    float height; /* 0x34 */
} M699_FIELDCYL;

/* An ellipse to stay inside or outside of (fn_1_1C4D4) (size 0x3C) */
typedef struct M699FieldWall_s {
    u32 flag; /* 0x00: 1 active */
    u32 mask; /* 0x04 */
    u32 type; /* 0x08: 4 a goal, 5 a goal's net */
    s32 no; /* 0x0C */
    s32 shape; /* 0x10: 11 */
    OMOBJ *obj; /* 0x14 */
    OMOBJ *skipObj; /* 0x18 */
    OMOBJ_FUNC func; /* 0x1C */
    s32 hitF; /* 0x20 */
    HuVecF pos; /* 0x24 */
    float x; /* 0x30 */
    float z; /* 0x34 */
    s32 insideF; /* 0x38 */
} M699_FIELDWALL;

/* A box to stay outside (12, fn_1_1CA4C) or inside (13, fn_1_1CD80) of (size 0x3C) */
typedef struct M699FieldBox_s {
    u32 flag; /* 0x00: 1 active */
    u32 mask; /* 0x04 */
    u32 type; /* 0x08: 4 a goal, 5 a goal's net */
    s32 no; /* 0x0C */
    s32 shape; /* 0x10: 12 or 13 */
    OMOBJ *obj; /* 0x14 */
    OMOBJ *skipObj; /* 0x18 */
    OMOBJ_FUNC func; /* 0x1C */
    s32 hitF; /* 0x20 */
    HuVecF min; /* 0x24 */
    HuVecF max; /* 0x30 */
} M699_FIELDBOX;

/* A ring that lets the ball through (fn_1_1CE08) (size 0x34) */
typedef struct M699FieldRing_s {
    u32 flag; /* 0x00: 1 active */
    u32 mask; /* 0x04 */
    u32 type; /* 0x08: 4 a goal, 5 a goal's net */
    s32 no; /* 0x0C */
    s32 shape; /* 0x10: 14 */
    OMOBJ *obj; /* 0x14 */
    OMOBJ *skipObj; /* 0x18 */
    OMOBJ_FUNC func; /* 0x1C */
    s32 hitF; /* 0x20 */
    HuVecF *pos; /* 0x24 */
    float radius; /* 0x28 */
    float width; /* 0x2C */
    s32 passF; /* 0x30 */
} M699_FIELDRING;

/* The hit object's work (fn_1_1B6E4) (size 0xA0) */
typedef struct M699HitWork_s {
    M699_COL *col[20]; /* 0x00 */
    M699_FIELD *field[20]; /* 0x50 */
} M699_HITWORK;

/* A burst ring of the draw work (fn_1_18038) (size 0x24) */
typedef struct M699Burst_s {
    s32 mode; /* 0x00: 0 free */
    s32 unk4; /* 0x04 */
    float inRadius; /* 0x08 */
    float outRadius; /* 0x0C */
    float alpha; /* 0x10 */
    HuVecF pos; /* 0x14 */
    u32 color; /* 0x20: a GXColor */
} M699_BURST;

/* The marks along the ball's path (fn_1_1912C) (size 0x20) */
typedef struct M699Path_s {
    s32 mode; /* 0x00: 0 off */
    s32 time; /* 0x04 */
    HuVecF pos; /* 0x08 */
    HuVecF vel; /* 0x14 */
} M699_PATH;

/* The draw object's work (fn_1_15010) (size 0xB0) */
typedef struct M699DrawWork_s {
    M699_BURST burst[4]; /* 0x00 */
    M699_PATH path; /* 0x90 */
} M699_DRAWWORK;

/* The screen blur (fn_1_174AC) (size 0x1C) */
typedef struct M699Blur_s {
    s32 copyF; /* 0x00: the texture holds a frame */
    s32 dispF; /* 0x04 */
    float alpha; /* 0x08 */
    float targetAlpha; /* 0x0C */
    float scale; /* 0x10 */
    float targetScale; /* 0x14 */
    void *tex; /* 0x18 */
} M699_BLUR;

/* A knot of a goal's net (size 0x28) */
typedef struct M699NetPoint_s {
    s32 fixF; /* 0x00: hangs on the ring */
    HuVecF pos; /* 0x04 */
    HuVecF oldPos; /* 0x10 */
    HuVecF vel; /* 0x1C */
} M699_NETPOINT;

/* A string between two knots (size 0xC) */
typedef struct M699NetLink_s {
    M699_NETPOINT *start; /* 0x00 */
    M699_NETPOINT *end; /* 0x04 */
    float len; /* 0x08 */
} M699_NETLINK;

/* A goal's net (fn_1_166F8) (size 0x1A70) */
typedef struct M699Net_s {
    M699_NETPOINT point[9][12]; /* 0x0000 */
    M699_NETLINK link[(8 * 2 + 1) * 12]; /* 0x10E0: the last 12 are the lower edge, not drawn */
} M699_NET;

/* A team's score display (size 0xC) */
typedef struct M699ScoreTeam_s {
    s32 score; /* 0x00: 999 at most */
    s16 boxId; /* 0x04 */
    MGSCORE *disp; /* 0x08 */
} M699_SCORETEAM;

/* A number of the score change display (fn_1_19870) (size 0x34) */
typedef struct M699ScoreNum_s {
    s16 sprId[3]; /* 0x00: -1 unused */
    float ofs[3]; /* 0x08 */
    float x; /* 0x14 */
    float y; /* 0x18 */
    float velX; /* 0x1C */
    float velY; /* 0x20 */
    float scaleX; /* 0x24 */
    float scaleY; /* 0x28 */
    float tpLvl; /* 0x2C */
    float rotZ; /* 0x30 */
} M699_SCORENUM;

/* The sprites of a digit, only the first is used (size 0x10) */
typedef struct M699ScoreSpr_s {
    s32 sprId[4]; /* 0x00: -1 none */
} M699_SCORESPR;

/* The score change display (fn_1_1AEDC) (size 0x6A0) */
typedef struct M699ScoreChange_s {
    s32 mode; /* 0x000 */
    u32 time; /* 0x004 */
    u32 flipTime; /* 0x008 */
    u32 oldScore[2]; /* 0x00C */
    u32 score[2]; /* 0x014 */
    u32 team; /* 0x01C: the team that scored */
    M699_SCORENUM num[4]; /* 0x020: both old scores, the dash, the new score */
    M699_SCORESPR digit[3][30]; /* 0x0F0: [number][digit + 10 for the tens, + 20 for the hundreds] */
    M699_SCORESPR dash; /* 0x690 */
} M699_SCORECHANGE;

/* The score object's work (fn_1_191B0) (size 0x6DC) */
typedef struct M699ScoreWork_s {
    s32 mode; /* 0x00: the teams' score boxes (fn_1_19434) */
    float tpLvl; /* 0x04 */
    s32 timerMode; /* 0x08: the time display (fn_1_1B2A0) */
    float timerTpLvl; /* 0x0C */
    s32 timer; /* 0x10: frames left */
    s16 timerBoxId; /* 0x14 */
    s16 timerGrpId; /* 0x16: the marks between the numbers */
    MGSCORE *minScore; /* 0x18 */
    MGSCORE *secScore; /* 0x1C */
    MGSCORE *subSecScore; /* 0x20 */
    M699_SCORETEAM team[2]; /* 0x24 */
    M699_SCORECHANGE change; /* 0x3C */
} M699_SCOREWORK;

/* m699.c */
extern OMOBJMAN *lbl_1_bss_188;
extern s32 lbl_1_bss_184;
extern s32 lbl_1_bss_180;
extern s32 lbl_1_bss_17C;
extern s32 lbl_1_bss_178;
extern s32 lbl_1_bss_174;
extern s32 lbl_1_bss_170;
extern s32 lbl_1_bss_16C;
extern s32 lbl_1_bss_168;
extern s32 lbl_1_bss_164;
extern s16 lbl_1_bss_15C[4];
extern s16 lbl_1_bss_154[4];
extern s16 lbl_1_bss_14C[4];
extern s16 lbl_1_bss_144[4];
extern s32 lbl_1_bss_140;
extern M699_SPHERE lbl_1_bss_0[20];
extern OM_CAMERA_VIEW lbl_1_data_0;
extern HuVecF lbl_1_data_1C;
extern HuVecF lbl_1_data_28;
extern GXColor lbl_1_data_34;
extern M699_FOG lbl_1_data_38[2];
extern M699_SNDPARAM lbl_1_data_68[2];
extern MGSEQ_PARAM lbl_1_data_B0;
extern HuVecF lbl_1_data_D8;

/* lib.c */
extern s32 lbl_1_bss_190[80];
extern s32 lbl_1_bss_2D0[80];
extern OMOBJ *lbl_1_bss_410;
extern OMOBJ *lbl_1_bss_414;
extern OMOBJ *lbl_1_bss_418;
extern OMOBJ *lbl_1_bss_41C;
extern OMOBJ *lbl_1_bss_420;
extern HuVecF lbl_1_data_E8;
extern GXColor lbl_1_data_F4;

/* player.c */
extern s32 lbl_1_bss_428;
extern M699_OBJ *lbl_1_bss_42C[6];
extern s32 lbl_1_bss_444[25];
extern OMOBJ *lbl_1_bss_4A8[4];
extern OMOBJ *lbl_1_bss_4B8;
extern s32 lbl_1_data_F8[16];
extern M699_PLAYERMOT lbl_1_data_138[17];
extern HuVecF lbl_1_data_204[6];
extern float lbl_1_data_24C[6];
extern HuVecF lbl_1_data_264[6];
extern float lbl_1_data_2AC[6];
extern HuVecF lbl_1_data_2C4[6];
extern HuVecF lbl_1_data_30C;
extern HuVecF lbl_1_data_318[2];
extern float lbl_1_data_330[2];
extern HuVecF lbl_1_data_338[4];
extern float lbl_1_data_368[2];
extern M699_PLAYERPARAM lbl_1_data_370;
extern M699_CHARPARAM lbl_1_data_40C[16];
extern s32 lbl_1_data_5CC[2];
extern M699_COMPARAM lbl_1_data_5F4[6];

/* m699.c */
void ObjectSetup(void);
void fn_1_288(s16 mode, s16 frameNo);
void fn_1_2C4(s16 mode, s16 frameNo);
void fn_1_3A4(s16 mode, s16 frameNo);
void fn_1_3F8(s16 mode, s16 frameNo);
void fn_1_430(s16 mode, s16 frameNo);
void fn_1_478(s16 mode, s16 frameNo);
void fn_1_50C(s16 mode, s16 frameNo);
void fn_1_680(s16 mode, s16 frameNo);
void fn_1_6B8(s16 mode, s16 frameNo);
void fn_1_6F0(s16 mode, s16 frameNo);
s32 fn_1_71C(s16 mode, s16 frameNo);
void fn_1_75C(float x, float y, float z, float radius);
void fn_1_7C0(void);
void fn_1_8EC(OMOBJ *obj, s32 bit, u32 no);
void fn_1_EF0(void);
void fn_1_1098(s32 time);
s32 fn_1_10B8(s32 fileNo);
s32 fn_1_10C0(void);
s32 fn_1_10D0(void);
void fn_1_10E0(s32 mode);
s32 fn_1_1100(void);
s32 fn_1_113C(s32 playerNo);
s32 fn_1_1154(u32 no);
void fn_1_1210(u32 playerNo, s32 no, s32 charNo);
void fn_1_1248(u32 playerNo);
s32 fn_1_1268(void);

/* lib.c */
void fn_1_12B8(OMOBJMAN *objman);
void fn_1_1378(void);
void fn_1_137C(OMOBJ *obj);
void fn_1_1380(OMOBJMAN *objman, HuVecF *pos, HuVecF *target, GXColor *color);
void fn_1_1488(OMOBJ *obj);
void fn_1_14E0(void);
void fn_1_15F8(OMOBJ_FUNC hook);
void fn_1_1620(HuVecF *pos);
void fn_1_1688(HuVecF *dir);
HuVecF *fn_1_16F0(void);
void fn_1_1718(s32 r, s32 g, s32 b, s32 a);
void fn_1_179C(OMOBJMAN *objman, M699_FOG *fogTbl);
void fn_1_189C(OMOBJ *obj);
void fn_1_18F4(s16 layerNo);
void fn_1_19E8(OMOBJ_FUNC hook);
void fn_1_1A28(float time);
void fn_1_1A68(OMOBJMAN *objman, u32 bits, float fov, float near, float far, float shadowDist, OM_CAMERA_VIEW *view);
void fn_1_1DD4(OMOBJ *obj);
void fn_1_1FE8(OMOBJ *obj, s32 bit, u32 no);
void fn_1_20E0(OMOBJ *obj, s32 bit, u32 no);
void fn_1_24C4(u32 bits, HuVecF *dir, HuVecF *target, float fov, float dist);
s32 fn_1_2670(u32 bits);
void fn_1_26B4(M699_CAMHOOK hook);
void fn_1_26DC(u32 bits, float aspect);
void fn_1_2750(s32 bit, float x, float y, float w, float h);
void fn_1_2918(u32 bits, float x, float y, float w, float h);
void fn_1_2998(u32 bits, float x, float y, float w, float h);
void fn_1_2A18(float fov);
void fn_1_2A48(HuVecF *dir);
HuVecF *fn_1_2A98(void);
void fn_1_2AC8(u8 r, u8 g, u8 b);
void fn_1_2B00(u32 bits, void *data);
void fn_1_2BB8(u32 bits);
s32 fn_1_3058(u32 bits);
double fn_1_30DC(M699_FIT *fit, M699_SPHERE *sphere, s32 num, HuVecF *out);
void fn_1_3624(OMOBJMAN *objman, M699_SNDPARAM *paramTbl);
void fn_1_36C0(OMOBJ *obj);
void fn_1_3728(OMOBJ *obj);
void fn_1_3780(OMOBJ *obj);
void fn_1_3850(OMOBJ_FUNC hook);
s32 fn_1_3890(float x);
s32 fn_1_38BC(u32 bits, float x);
s32 fn_1_39D8(HuVecF *pos);
s32 fn_1_3A04(u32 bits, HuVecF *pos);
s32 fn_1_3BF8(HuVecF *pos);
s32 fn_1_3C24(u32 bits, HuVecF *pos);
s32 fn_1_3E88(s32 seNo, HuVecF *pos);
s32 fn_1_3EBC(u32 bits, s32 seNo, HuVecF *pos);
s32 fn_1_435C(s32 seNo, HuVecF *pos);
s32 fn_1_4390(u32 bits, s32 seNo, HuVecF *pos);
s32 fn_1_45D0(s32 seNo, HuVecF *pos, s32 panF, s32 volF);
s32 fn_1_4614(u32 bits, s32 seNo, HuVecF *pos, s32 panF, s32 volF);
void fn_1_4B10(s32 seNo, s32 seId, HuVecF *pos, s32 panF, s32 volF);
void fn_1_4B5C(u32 bits, s32 seNo, s32 seId, HuVecF *pos, s32 panF, s32 volF);
void fn_1_4BD4(void);
s32 fn_1_4C2C(s32 dataNum);
s32 fn_1_4CB0(s32 dataNum);
s32 fn_1_4DB8(s32 modelId, s32 dataNum);
float fn_1_4EC8(float start, float end, float t);
float fn_1_4FE4(float start, float end);
float fn_1_5098(HuVecF *a, HuVecF *b);
float fn_1_5134(HuVecF *a, HuVecF *b);
float fn_1_5230(HuVecF *a, HuVecF *b);
void fn_1_539C(HuVecF *a, HuVecF *b, float t, HuVecF *out);
s32 fn_1_53F4(HuVecF *start, HuVecF *end, float gravity, float height, HuVecF *vel);

/* player.c */
void fn_1_5760(OMOBJMAN *objman);
void fn_1_5958(void);
void fn_1_597C(OMOBJ *obj);
void fn_1_59CC(OMOBJ *obj);
void fn_1_5A90(OMOBJ *obj);
void fn_1_5C24(M699_OBJ *work);
void fn_1_5D78(M699_OBJ *work);
void fn_1_5DD0(M699_OBJ *work);
void fn_1_6020(void);
void fn_1_6154(M699_OBJ *work);
void fn_1_62CC(OMOBJ *obj);
void fn_1_67A0(OMOBJ *obj);
s32 fn_1_6990(M699_OBJ *work);
s32 fn_1_6B10(M699_OBJ *work);
s32 fn_1_6C74(M699_OBJ *work);
s32 fn_1_717C(M699_OBJ *work);
s32 fn_1_739C(M699_OBJ *work);
void fn_1_74B4(OMOBJ *obj);
void fn_1_753C(OMOBJ *obj, s32 seNo);
void fn_1_75B0(OMOBJ *obj);
void fn_1_760C(M699_OBJ *work);
void fn_1_7628(M699_OBJ *work, s32 motNo, float speed);
void fn_1_7634(M699_OBJ *work, s32 motNo, float speed);
void fn_1_7680(OMOBJ *obj);
void fn_1_76E8(OMOBJ *obj, s32 motNo);
BOOL fn_1_7864(OMOBJ *obj);
void fn_1_78F0(M699_OBJ *work);
void fn_1_7D04(M699_OBJ *work);
void fn_1_8170(M699_OBJ *work);
void fn_1_83C0(M699_OBJ *work);
M699_OBJ *fn_1_8BB4(M699_OBJ *work, M699_OBJ *owner, HuVecF *pos, HuVecF *vel);
M699_OBJ *fn_1_909C(M699_OBJ *work, M699_OBJ *owner, HuVecF *pos, HuVecF *vel);
M699_OBJ *fn_1_96F4(M699_OBJ *work, M699_OBJ *owner, HuVecF *pos, HuVecF *vel);
s32 fn_1_9B60(M699_OBJ *work, HuVecF *pos, float rotY, float speed);
void fn_1_A160(M699_OBJ *work);
void fn_1_A4F4(M699_OBJ *work);
s32 fn_1_AA54(M699_COL *col, M699_COL *other);
void fn_1_AD3C(M699_OBJ *work);
void fn_1_AEF4(M699_OBJ *work);
void fn_1_B340(M699_OBJ *work);
void fn_1_B518(M699_OBJ *work, M699_COMFUNC func);
s32 fn_1_B558(M699_OBJ *work, HuVecF *pos, float rotY, float speed);
M699_COMFUNC fn_1_B8E8(M699_OBJ *work);
void fn_1_B944(M699_OBJ *work);
void fn_1_BA5C(M699_OBJ *work);
void fn_1_BB64(M699_OBJ *work);
void fn_1_BC70(M699_OBJ *work);
void fn_1_BDE0(M699_OBJ *work);
void fn_1_BFC0(M699_OBJ *work);
void fn_1_C038(M699_OBJ *work);
void fn_1_C188(M699_OBJ *work);
void fn_1_C588(M699_OBJ *work);
void fn_1_CA68(M699_OBJ *work);
void fn_1_D254(M699_OBJ *work);
void fn_1_D720(M699_OBJ *work);
void fn_1_DBA8(M699_OBJ *work);
void fn_1_E300(M699_OBJ *work);
void fn_1_EB74(M699_OBJ *work);
void fn_1_EFDC(M699_OBJ *work);
s32 fn_1_F2D0(HuVecF *pos, float *angle, float *dist, s32 reflectF);
s32 fn_1_F568(M699_OBJ *work);
s32 fn_1_F660(M699_OBJ *work, HuVecF *pos, float range);
void fn_1_F70C(M699_OBJ *work);
void fn_1_F740(M699_OBJ *work, s32 modelId);
M699_OBJ *fn_1_F968(u32 teamNo, M699_OBJ *skipWork, HuVecF *pos, float angle, float range, float maxDist, s32 nearF);
s32 fn_1_FCBC(u32 teamNo);

/* object.c */
extern M699_PLAYERPARAM lbl_1_data_688[2];
extern OMOBJ *lbl_1_bss_9B8;
extern OMOBJ *lbl_1_bss_7B8[128];


void fn_1_FD3C(OMOBJMAN *objman);
void fn_1_FE6C(void);
void fn_1_FE70(OMOBJ *obj);
void fn_1_FEA4(OMOBJ *obj);
void fn_1_FED4(OMOBJMAN *objman, M699_OBJDEF *def);
void fn_1_1013C(OMOBJ *obj);
OMOBJ *fn_1_10190(s32 type, s32 index);
void fn_1_10218(OMOBJ *obj, s32 motNo);
BOOL fn_1_10370(OMOBJ *obj);
void fn_1_10404(OMOBJ *obj);
void fn_1_10540(char *name, HuVecF *pos, float *rotY);
void fn_1_105C8(OMOBJ *obj);
void fn_1_105CC(OMOBJ *obj);
void fn_1_10648(OMOBJ *obj);
void fn_1_10A58(OMOBJ *obj);
void fn_1_10B88(OMOBJ *obj);
void fn_1_10E10(OMOBJ *obj);
void fn_1_10EA4(OMOBJ *obj);
void fn_1_114A0(OMOBJ *obj);
void fn_1_11604(OMOBJ *obj);
s32 fn_1_120C4(M699_COL *col, M699_COL *other);
void fn_1_12194(OMOBJ *obj);
void fn_1_12574(OMOBJ *obj);
void fn_1_126A8(OMOBJ *obj);
void fn_1_1317C(OMOBJ *obj);
void fn_1_13460(OMOBJ *obj);
void fn_1_13628(OMOBJ *obj);
void fn_1_137A4(OMOBJ *obj);
void fn_1_138FC(OMOBJ *obj);
void fn_1_13BB4(OMOBJ *obj);
HuVecF *fn_1_14778(s32 no);
Mtx *fn_1_14790(s32 no);
BOOL fn_1_147A8(HuVecF *pos, float angle, float range, float dist);
M699_OBJ *fn_1_14ACC(HuVecF *pos, HuVecF *vel);
M699_OBJ *fn_1_14B68(HuVecF *pos, float rate, HuVecF *vel, M699_OBJ *owner);
void fn_1_14D50(M699_OBJ *owner, s32 dribbleF);
void fn_1_14DA8(M699_OBJ *owner, s32 no);
void fn_1_14E00(M699_OBJ *owner, s32 dispF);
void fn_1_14E58(M699_OBJ *owner, M699_OBJ *homeWork);
void fn_1_14EB0(s32 point);
s32 fn_1_14EF0(void);
void fn_1_14F38(s32 team);
s32 fn_1_14F80(void);
s32 fn_1_14FC8(void);

/* draw.c */
void fn_1_15010(OMOBJMAN *objman);
void fn_1_150B4(void);
void fn_1_150D4(OMOBJ *obj);
void fn_1_15130(OMOBJ *obj);
void fn_1_15170(OMOBJ *obj);
void fn_1_1527C(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx);
void fn_1_15470(OMOBJ *obj);
void fn_1_1557C(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx);
void fn_1_1568C(OMOBJ *obj);
void fn_1_156E0(OMOBJ *obj);
void fn_1_157C4(HU3D_MODEL *model, Mtx *mtx);
void fn_1_15D08(M699_NETPOINT *point, HuVecF *pos, s32 fixF);
void fn_1_15D70(M699_NETPOINT *point);
void fn_1_15DD0(M699_NETPOINT *point, HuVecF *pos, float radius, HuVecF *push);
void fn_1_15F94(M699_NETPOINT *point);
void fn_1_16008(M699_NETLINK *link, M699_NETPOINT *start, M699_NETPOINT *end);
void fn_1_1606C(M699_NETLINK *link);
void fn_1_1617C(M699_NETLINK *link);
void fn_1_16570(M699_NET *net, s32 no);
void fn_1_166F8(M699_NET *net, s32 no);
void fn_1_16CC4(void);
void fn_1_16CC8(void);
void fn_1_16CCC(OMOBJ *obj);
void fn_1_16D78(OMOBJ *obj);
void fn_1_17308(HU3D_MODEL *model, Mtx *mtx);
void fn_1_174AC(OMOBJ *obj);
void fn_1_175B0(OMOBJ *obj);
void fn_1_17658(HU3D_MODEL *model, Mtx *mtx);
void fn_1_17AE0(OMOBJ *obj);
void fn_1_17B34(OMOBJ *obj);
void fn_1_17B8C(HU3D_MODEL *model, Mtx *mtx);
void fn_1_17EB0(HuVecF *pos, HuVecF *vel);
void fn_1_17F74(HuVecF *pos, HuVecF *vel);
void fn_1_18038(HuVecF *pos);
void fn_1_18300(s32 no);
BOOL fn_1_18378(HuVecF *pos, HuVecF *oldPos, HuVecF *center);
BOOL fn_1_18640(HuVecF *pos, HuVecF *push, s32 no);
void fn_1_18B0C(HuVecF *velocity);
HuVecF *fn_1_19080(HuVecF *pos);
void fn_1_190C8(float alpha, float scale);
void fn_1_1912C(s32 time, HuVecF *pos, HuVecF *vel);

/* score.c */
void fn_1_191B0(OMOBJMAN *objman);
void fn_1_19238(void);
void fn_1_1923C(OMOBJ *obj);
void fn_1_19288(OMOBJ *obj);
void fn_1_192C8(OMOBJ *obj);
void fn_1_19434(OMOBJ *obj);
void fn_1_195BC(OMOBJ *obj);
void fn_1_19870(M699_SCORENUM *num);
void fn_1_199C8(M699_SCORESPR *digit, M699_SCORENUM *num, u32 value);
void fn_1_19B94(OMOBJ *obj);
void fn_1_1AEDC(u32 score0, u32 score1, u32 team);
void fn_1_1AF38(OMOBJ *obj);
void fn_1_1B2A0(OMOBJ *obj);
void fn_1_1B5A0(s32 team, s32 point);
s32 fn_1_1B650(s32 team);
s32 fn_1_1B688(void);
s32 fn_1_1B690(void);

/* hit.c */
void fn_1_1B6E4(OMOBJMAN *objman);
void fn_1_1B76C(void);
void fn_1_1B770(OMOBJ *obj);
void fn_1_1B780(OMOBJ *obj);
s32 fn_1_1BED0(M699_COL *col, M699_COL *other);
s32 fn_1_1C280(M699_COL *col, M699_FIELDCYL *field);
s32 fn_1_1C4D4(M699_COL *col, M699_FIELDWALL *field);
s32 fn_1_1C7C0(M699_COL *col, M699_FIELDBOX *field);
s32 fn_1_1CA4C(M699_COL *col, M699_FIELDBOX *field);
s32 fn_1_1CB70(s32 axis, M699_COL *col, M699_FIELDBOX *field, float t);
s32 fn_1_1CD80(M699_COL *col, M699_FIELDBOX *field);
s32 fn_1_1CE08(M699_COL *col, M699_FIELDRING *field);
s32 fn_1_1CF50(M699_COL *col, M699_FIELDRING *field, HuVecF *push);
s32 fn_1_1D3E4(M699_COL *col, M699_FIELDRING *field);
s32 fn_1_1D6BC(M699_COL *col);
s32 fn_1_1D734(void *field);
void fn_1_1D7AC(s32 no);
void *fn_1_1D810(s32 no);
M699_FIELD *fn_1_1D880(u32 type, s32 no);

#endif
