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

/* A cylinder in the hit list (fn_1_1B6E4); a player's work starts with one
   (fn_1_1D6BC) (size 0x6C) */
typedef struct M699Col_s M699_COL;
typedef s32 (*M699_COLHOOK)(M699_COL *col, M699_COL *other);
struct M699Col_s {
    u32 flag; /* 0x00: 1 active */
    u32 mask; /* 0x04 */
    u32 type; /* 0x08: 0 player */
    s32 no; /* 0x0C */
    s32 unk10; /* 0x10 */
    OMOBJ *obj; /* 0x14 */
    OMOBJ *skipObj; /* 0x18: hits nothing of this object */
    OMOBJ_FUNC func; /* 0x1C: moves the models after a hit */
    s32 unk20; /* 0x20 */
    M699_COLHOOK hook; /* 0x24 */
    HuVecF *pos; /* 0x28 */
    HuVecF *vel; /* 0x2C */
    HuVecF oldPos; /* 0x30 */
    float radius; /* 0x3C */
    float ofsY; /* 0x40 */
    float height; /* 0x44 */
    float unk48; /* 0x48 */
    u8 unk4C[0x20]; /* 0x4C */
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
    float unk1E0; /* 0x1E0 */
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
void fn_1_F2D0(HuVecF *pos, float *angle, float *dist, s32 reflectF);
s32 fn_1_F568(M699_OBJ *work);
s32 fn_1_F660(M699_OBJ *work, HuVecF *pos, float range);
void fn_1_F70C(M699_OBJ *work);
void fn_1_F740(M699_OBJ *work, s32 modelId);
M699_OBJ *fn_1_F968(u32 teamNo, M699_OBJ *skipWork, HuVecF *pos, float angle, float range, float maxDist, s32 nearF);
s32 fn_1_FCBC(u32 teamNo);

/* object.c */
void fn_1_FD3C(OMOBJMAN *objman);
void fn_1_FE6C(void);
HuVecF *fn_1_14778(u32 no);
s32 fn_1_147A8(HuVecF *pos, float rotY, float angle, float dist);
M699_OBJ *fn_1_14ACC(HuVecF *pos, HuVecF *vel);
M699_OBJ *fn_1_14B68(HuVecF *pos, float t, HuVecF *vel, M699_OBJ *owner);
void fn_1_14D50(M699_OBJ *owner, s32 a);
void fn_1_14DA8(M699_OBJ *owner, s32 a);
void fn_1_14E00(M699_OBJ *owner, s32 a);
void fn_1_14E58(M699_OBJ *owner, M699_OBJ *target);
void fn_1_14EB0(s32 a);
s32 fn_1_14F80(void);

/* draw.c */
void fn_1_15010(OMOBJMAN *objman);
void fn_1_190C8(float a, float b);

/* score.c */
void fn_1_191B0(OMOBJMAN *objman);
void fn_1_19238(void);
s32 fn_1_1B650(s32 no);
s32 fn_1_1B690(void);

/* hit.c */
void fn_1_1B6E4(OMOBJMAN *objman);
void fn_1_1B76C(void);
s32 fn_1_1D6BC(M699_COL *col);

#endif
