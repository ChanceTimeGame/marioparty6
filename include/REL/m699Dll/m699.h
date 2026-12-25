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

/* A sphere in the hit list (fn_1_F118); a player's and an object's work start
   with one (fn_1_10170) (size 0x44) */
typedef struct M699Col_s M699_COL;
typedef s32 (*M699_COLHOOK)(M699_COL *col, M699_COL *other);
struct M699Col_s {
    u32 flag; /* 0x00: 1 active */
    u32 mask; /* 0x04 */
    u32 type; /* 0x08: 0 player, 5 stuns a player (fn_1_66EC) */
    s32 no; /* 0x0C */
    s32 unk10; /* 0x10 */
    OMOBJ *obj; /* 0x14 */
    OMOBJ *skipObj; /* 0x18: hits nothing of this object */
    OMOBJ_FUNC func; /* 0x1C: moves the models after a hit */
    M699_COLHOOK hook; /* 0x20 */
    HuVecF *pos; /* 0x24 */
    HuVecF *vel; /* 0x28 */
    HuVecF oldPos; /* 0x2C */
    float radius; /* 0x38 */
    float unk3C; /* 0x3C */
    s32 hitF; /* 0x40 */
};

/* A shadow drawn under a model (fn_1_E918) (size 0xC) */
typedef struct M699Shadow_s {
    s32 dispF; /* 0x00 */
    float radius; /* 0x04 */
    HuVecF *pos; /* 0x08 */
} M699_SHADOW;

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

/* object.c */
void fn_1_FD3C(OMOBJMAN *objman);
void fn_1_FE6C(void);
HuVecF *fn_1_14778(u32 no);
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

#endif
