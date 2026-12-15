#ifndef _REL_M649DLL_M649_H
#define _REL_M649DLL_M649_H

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

/* One camera of the camera object (fn_1_1B88), one per camera bit (size 0xB8) */
typedef struct M649Camera_s {
    s32 motF; /* 0x00: a camera motion runs (fn_1_2BCC) */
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
} M649_CAMERA;

typedef void (*M649_CAMHOOK)(OMOBJ *obj, s32 bit, u32 no);

/* The camera object's work (fn_1_1B88) (size 0xBA8) */
typedef struct M649CamWork_s {
    u32 bits; /* 0x00 */
    float shadowDist; /* 0x04: > 0 recreates the shadow every frame */
    float shadowFov; /* 0x08 */
    HuVecF shadowDir; /* 0x0C */
    GXColor shadowCol; /* 0x18 */
    M649_CAMHOOK hook; /* 0x1C */
    M649_CAMERA cam[16]; /* 0x20 */
    s32 shadowInitF; /* 0xBA0 */
    s32 unkBA4; /* 0xBA4 */
} M649_CAMWORK;

/* The global light object's work (fn_1_14A0) (size 0x30) */
typedef struct M649Light_s {
    s16 lightId; /* 0x00 */
    OMOBJ_FUNC hook; /* 0x04 */
    HuVecF pos; /* 0x08 */
    HuVecF target; /* 0x14 */
    HuVecF dir; /* 0x20 */
    GXColor color; /* 0x2C */
} M649_LIGHT;

/* A fog table entry (fn_1_18BC), the table ends with layer -1 (size 0x18) */
typedef struct M649Fog_s {
    s32 layer; /* 0x00 */
    s32 camBit; /* 0x04 */
    s32 type; /* 0x08 */
    float start; /* 0x0C */
    float end; /* 0x10 */
    GXColor color; /* 0x14 */
} M649_FOG;

/* The fog object's work (fn_1_18BC) (size 0xC) */
typedef struct M649FogWork_s {
    M649_FOG *fogTbl; /* 0x00 */
    OMOBJ_FUNC hook; /* 0x04 */
    float time; /* 0x08 */
} M649_FOGWORK;

/* A sound area entry (lbl_1_data_38), the table ends with bits 0 (size 0x24) */
typedef struct M649SndParam_s {
    u32 bits; /* 0x00: camera bits */
    s32 panMin; /* 0x04 */
    s32 panMax; /* 0x08 */
    s32 volMin; /* 0x0C */
    s32 volMid; /* 0x10 */
    s32 volMax; /* 0x14 */
    float far; /* 0x18 */
    float mid; /* 0x1C */
    float near; /* 0x20 */
} M649_SNDPARAM;

/* A followed sound effect (fn_1_4788) (size 0x18) */
typedef struct M649Snd_s {
    s32 seId; /* 0x00 */
    s32 seNo; /* 0x04 */
    u32 bits; /* 0x08 */
    s32 panF; /* 0x0C */
    s32 volF; /* 0x10 */
    HuVecF *pos; /* 0x14 */
} M649_SND;

/* The sound object's work (fn_1_3250) (size 0x608) */
typedef struct M649SndWork_s {
    M649_SNDPARAM *paramTbl; /* 0x00 */
    OMOBJ_FUNC hook; /* 0x04 */
    M649_SND snd[64]; /* 0x08 */
} M649_SNDWORK;

/* The camera fit parameters (fn_1_2D08) */
typedef struct M649Fit_s {
    HuVecF dir; /* 0x00 */
    HuVecF up; /* 0x0C */
    float fov; /* 0x18 */
    s32 w; /* 0x1C */
    s32 h; /* 0x20 */
    s32 marginX; /* 0x24 */
    s32 marginY; /* 0x28 */
} M649_FIT;

/* A sphere to keep in view (fn_1_2D08) (size 0x10) */
typedef struct M649Sphere_s {
    HuVecF pos; /* 0x00 */
    float radius; /* 0x0C */
} M649_SPHERE;

/* The player parameters (lbl_1_data_174) (size 0x40) */
typedef struct M649PlayerParam_s {
    float radius; /* 0x00 */
    float height; /* 0x04 */
    float speed; /* 0x08 */
    float unkC; /* 0x0C */
    s32 unk10; /* 0x10 */
    float unk14; /* 0x14 */
    s32 unk18; /* 0x18 */
    float unk1C; /* 0x1C */
    s32 unk20; /* 0x20 */
    s32 unk24; /* 0x24 */
    float unk28; /* 0x28 */
    s32 unk2C; /* 0x2C */
    float unk30; /* 0x30 */
    s32 unk34; /* 0x34 */
    s32 unk38; /* 0x38 */
    s32 unk3C; /* 0x3C */
} M649_PLAYERPARAM;

/* A player's work (fn_1_51FC) (size 0xFC) */
typedef struct M649Player_s {
    s32 no; /* 0x00: obj->work[1] */
    s32 unk4; /* 0x04 */
    s32 unk8; /* 0x08: obj->work[2] */
    s32 unkC; /* 0x0C */
    HuVecF pos; /* 0x10 */
    HuVecF vel; /* 0x1C */
    u8 unk28[4]; /* 0x28 */
    float rotY; /* 0x2C */
    u8 unk30[0x14]; /* 0x30 */
    s32 motNo; /* 0x44 */
    u8 unk48[0x24]; /* 0x48 */
    s32 time; /* 0x6C */
    s32 type; /* 0x70: GwPlayerConf type */
    s32 comDif; /* 0x74 */
    s32 unk78; /* 0x78 */
    u8 unk7C[0x20]; /* 0x7C */
    s32 itemMdlId; /* 0x9C */
    u8 unkA0[4]; /* 0xA0 */
    M649_PLAYERPARAM param; /* 0xA4 */
    s32 playerNo; /* 0xE4 */
    s32 charNo; /* 0xE8 */
    s32 unkEC; /* 0xEC */
    s32 unkF0; /* 0xF0 */
    s32 unkF4; /* 0xF4: frame counter (fn_1_5E04) */
    s32 unkF8; /* 0xF8 */
} M649_PLAYER;

/* lbl_1_data_E0 (part 2) (size 0xC) */
typedef struct M649DataE0_s {
    u16 no; /* 0x00: lhz in fn_1_6068 */
    s16 unk2; /* 0x02 */
    float unk4; /* 0x04 */
    u32 unk8; /* 0x08 */
} M649_DATAE0;

extern float lbl_1_bss_0;
extern float lbl_1_bss_4;
extern s32 lbl_1_bss_8;
extern s32 lbl_1_bss_C[4];
extern u32 lbl_1_bss_1C[4];
extern s32 lbl_1_bss_2C[4];
extern s32 lbl_1_bss_3C[4];
extern s32 lbl_1_bss_4C[4];
extern s32 lbl_1_bss_5C;
extern s32 lbl_1_bss_60;
extern s32 lbl_1_bss_64;
extern s32 lbl_1_bss_68;
extern s32 lbl_1_bss_6C;
extern s32 lbl_1_bss_70;
extern OMOBJMAN *lbl_1_bss_74;
extern s32 lbl_1_bss_78[80];
extern s32 lbl_1_bss_1B8[80];
extern OMOBJ *lbl_1_bss_2F8;
extern OMOBJ *lbl_1_bss_2FC;
extern OMOBJ *lbl_1_bss_300;
extern OMOBJ *lbl_1_bss_304;
extern OMOBJ *lbl_1_bss_308;
extern s32 lbl_1_bss_310;
extern M649_PLAYER *lbl_1_bss_314[4];
extern OMOBJ *lbl_1_bss_324[4];
extern OMOBJ *lbl_1_bss_334;

extern OM_CAMERA_VIEW lbl_1_data_0;
extern HuVecF lbl_1_data_1C;
extern HuVecF lbl_1_data_28;
extern GXColor lbl_1_data_34;
extern M649_SNDPARAM lbl_1_data_38[2];
extern MGSEQ_PARAM lbl_1_data_80;
extern u32 lbl_1_data_A8[4];
extern HuVecF lbl_1_data_B8;
extern GXColor lbl_1_data_C4;
extern s32 lbl_1_data_C8[6];
extern M649_DATAE0 lbl_1_data_E0[6];
extern HuVecF lbl_1_data_128[4];
extern float lbl_1_data_158[7];
extern M649_PLAYERPARAM lbl_1_data_174;
extern s32 lbl_1_data_1B4[4];

void ObjectSetup(void);
void fn_1_330(s16 mode, s16 frameNo);
void fn_1_36C(s16 mode, s16 frameNo);
void fn_1_620(s16 mode, s16 frameNo);
void fn_1_680(s16 mode, s16 frameNo);
void fn_1_6BC(s16 mode, s16 frameNo);
void fn_1_718(s16 mode, s16 frameNo);
void fn_1_7AC(s16 mode, s16 frameNo);
void fn_1_AD4(s16 mode, s16 frameNo);
void fn_1_B78(s16 mode, s16 frameNo);
void fn_1_BB0(s16 mode, s16 frameNo);
s32 fn_1_BD8(s16 mode, s16 frameNo);
void fn_1_BE0(OM_CAMERA_VIEW *a, OM_CAMERA_VIEW *b, OM_CAMERA_VIEW *out, float t);
void fn_1_C78(OMOBJ *obj, s32 bit, u32 no);
s32 fn_1_1210(s32 fileNo);
u32 fn_1_1218(u32 playerNo);
s32 fn_1_1234(void);
s32 fn_1_1244(void);
s32 fn_1_1264(s32 playerNo);
s32 fn_1_127C(u32 no);
void fn_1_1338(u32 playerNo, u32 no, s32 charNo);
void fn_1_1368(u32 playerNo);
s32 fn_1_1388(void);
void fn_1_13D8(OMOBJMAN *objman);
void fn_1_1498(void);
void fn_1_149C(OMOBJ *obj);
void fn_1_14A0(OMOBJMAN *objman, HuVecF *pos, HuVecF *target, GXColor *color);
void fn_1_15A8(OMOBJ *obj);
void fn_1_1600(void);
void fn_1_1664(s32 modelId, char *name);
void fn_1_1718(OMOBJ_FUNC hook);
void fn_1_1740(HuVecF *pos);
void fn_1_17A8(HuVecF *dir);
HuVecF *fn_1_1810(void);
void fn_1_1838(s32 r, s32 g, s32 b, s32 a);
void fn_1_18BC(OMOBJMAN *objman, M649_FOG *fogTbl);
void fn_1_19BC(OMOBJ *obj);
void fn_1_1A14(s16 layerNo);
void fn_1_1B08(OMOBJ_FUNC hook);
void fn_1_1B48(float time);
void fn_1_1B88(OMOBJMAN *objman, u32 bits, float fov, float near, float far, float shadowDist, OM_CAMERA_VIEW *view);
void fn_1_1EF4(OMOBJ *obj);
void fn_1_211C(OMOBJ *obj, s32 bit, u32 no);
void fn_1_2590(u32 bits, HuVecF *dir, HuVecF *target, float fov, float dist);
s32 fn_1_273C(u32 bits);
void fn_1_2780(M649_CAMHOOK hook);
void fn_1_27A8(u32 bits, float aspect);
void fn_1_281C(s32 bit, float x, float y, float w, float h);
void fn_1_29E4(u32 bits, float x, float y, float w, float h);
void fn_1_2A64(u32 bits, float x, float y, float w, float h);
void fn_1_2AE4(float fov);
void fn_1_2B14(HuVecF *dir);
HuVecF *fn_1_2B64(void);
void fn_1_2B94(u8 r, u8 g, u8 b);
void fn_1_2BCC(u32 bits, void *data);
s32 fn_1_2C84(u32 bits);
double fn_1_2D08(M649_FIT *fit, M649_SPHERE *sphere, s32 num, HuVecF *out);
void fn_1_3250(OMOBJMAN *objman, M649_SNDPARAM *paramTbl);
void fn_1_32EC(OMOBJ *obj);
void fn_1_3354(OMOBJ *obj);
void fn_1_33AC(OMOBJ *obj);
void fn_1_347C(OMOBJ_FUNC hook);
s32 fn_1_34BC(float x);
s32 fn_1_34E8(u32 bits, float x);
s32 fn_1_3604(HuVecF *pos);
s32 fn_1_3630(u32 bits, HuVecF *pos);
s32 fn_1_3824(HuVecF *pos);
s32 fn_1_3850(u32 bits, HuVecF *pos);
s32 fn_1_3AB4(s32 seNo, HuVecF *pos);
s32 fn_1_3AE8(u32 bits, s32 seNo, HuVecF *pos);
s32 fn_1_3F88(s32 seNo, HuVecF *pos);
s32 fn_1_3FBC(u32 bits, s32 seNo, HuVecF *pos);
s32 fn_1_41FC(s32 seNo, HuVecF *pos, s32 panF, s32 volF);
s32 fn_1_4240(u32 bits, s32 seNo, HuVecF *pos, s32 panF, s32 volF);
void fn_1_473C(s32 seNo, s32 seId, HuVecF *pos, s32 panF, s32 volF);
void fn_1_4788(u32 bits, s32 seNo, s32 seId, HuVecF *pos, s32 panF, s32 volF);
void fn_1_4800(void);
s32 fn_1_4858(s32 dataNum);
s32 fn_1_48DC(s32 dataNum);
s32 fn_1_49E4(s32 modelId, s32 dataNum);
float fn_1_4AF4(float start, float end, float t);
float fn_1_4C10(float start, float end);
float fn_1_4CC4(HuVecF *a, HuVecF *b);
float fn_1_4D60(HuVecF *a, HuVecF *b);
void fn_1_4ECC(HuVecF *a, HuVecF *b, float t, HuVecF *out);
void fn_1_4F24(OMOBJMAN *objman);
void fn_1_5020(void);
void fn_1_5044(OMOBJ *obj);
void fn_1_5094(OMOBJ *obj);
void fn_1_512C(M649_PLAYER *player);
void fn_1_5130(M649_PLAYER *player);
void fn_1_51FC(OMOBJ *obj);

/* part 2 */
void fn_1_5564(OMOBJ *obj);
void fn_1_6068(OMOBJ *obj, s32 motNo);
void fn_1_6990(OMOBJMAN *objman);
void fn_1_6A84(void);
void fn_1_8F58(OMOBJMAN *objman);
void fn_1_A220(OMOBJMAN *objman);
void fn_1_A2A8(void);
void fn_1_A600(void);
s32 fn_1_A644(s32 playerNo);

#endif
