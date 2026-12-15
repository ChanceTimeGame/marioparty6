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
#include "game/frand.h"
#include "game/gamemes.h"
#include "game/mgscore.h"
#include "game/pad.h"
#include "game/sprite.h"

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

/* lbl_1_data_E0 (player.c) (size 0xC) */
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

/* player.c, object.c, draw.c, score.c */
void fn_1_5564(OMOBJ *obj);
void fn_1_6068(OMOBJ *obj, s32 motNo);
void fn_1_6990(OMOBJMAN *objman);
void fn_1_6A84(void);
void fn_1_8F58(OMOBJMAN *objman);
void fn_1_A220(OMOBJMAN *objman);
void fn_1_A2A8(void);
void fn_1_A600(void);
s32 fn_1_A644(s32 playerNo);


/* Objects, effects and score (fn_1_5564 on) */

/* The common head of a player's and an object's work (size 0xE4) */
typedef struct M649Obj_s {
    u32 camNo; /* 0x00 */
    s32 unk4; /* 0x04 */
    s32 unk8; /* 0x08 */
    s32 padF; /* 0x0C: reads its pad */
    HuVecF pos; /* 0x10 */
    HuVecF vel; /* 0x1C */
    HuVecF rot; /* 0x28 */
    u32 btnDown; /* 0x34 */
    u32 btn; /* 0x38 */
    float stkAngle; /* 0x3C */
    float stkMag; /* 0x40 */
    s32 motNo; /* 0x44 */
    s32 motTime; /* 0x48 */
    s32 nextMotNo; /* 0x4C */
    float nextMotSpeed; /* 0x50 */
    s32 mode; /* 0x54 */
    s32 time; /* 0x58 */
    u8 unk5C[0x10]; /* 0x5C */
    s32 unk6C; /* 0x6C */
    s32 comF; /* 0x70 */
    s32 comDif; /* 0x74 */
    s32 comMode; /* 0x78 */
    s32 comTime; /* 0x7C */
    float comAngle; /* 0x80 */
    s32 shiftF; /* 0x84 */
    s32 unk88; /* 0x88 */
    u8 unk8C[0xC]; /* 0x8C */
    s32 actTime; /* 0x98 */
    s32 itemMdlId; /* 0x9C */
    s32 side; /* 0xA0 */
    s32 motTbl[16]; /* 0xA4: M649_PLAYERPARAM, motion numbers at 3, 4, 8, 13, 14, 15 */
} M649_OBJ;

/* A COM parameter set (lbl_1_data_1C4) (size 0x14) */
typedef struct M649ComParam_s {
    float waitMin; /* 0x00 */
    float waitMin2; /* 0x04 */
    float waitRange; /* 0x08 */
    float rate; /* 0x0C */
    s32 lead; /* 0x10 */
} M649_COMPARAM;

/* A model motion of an object definition (size 0xC) */
typedef struct M649MotDef_s {
    s32 dataNum; /* 0x00: -1 none, -2 ends */
    float shift; /* 0x04 */
    u32 attr; /* 0x08 */
} M649_MOTDEF;

/* An object definition (lbl_1_data_248), the table ends with num -1 (size 0x2C) */
typedef struct M649ObjDef_s {
    s32 num; /* 0x00 */
    s32 loadF; /* 0x04 */
    s32 type; /* 0x08 */
    s16 index; /* 0x0C */
    s16 layer; /* 0x0E */
    u32 attr; /* 0x10 */
    s32 shadow; /* 0x14 */
    s32 dataNum; /* 0x18 */
    M649_MOTDEF *mot; /* 0x1C */
    HuVecF *pos; /* 0x20 */
    float rotY; /* 0x24 */
    OMOBJ_FUNC func; /* 0x28 */
} M649_OBJDEF;

/* One target on a lane (size 0x10) */
typedef struct M649LaneEntry_s {
    float x; /* 0x00 */
    float y; /* 0x04 */
    float z; /* 0x08 */
    s16 active; /* 0x0C */
    s16 hit; /* 0x0E */
} M649_LANEENTRY;

/* A lane of targets (fn_1_7300) (size 0x424) */
typedef struct M649Lane_s {
    s32 type; /* 0x00 */
    s32 timer; /* 0x04 */
    float pos; /* 0x08 */
    float speed; /* 0x0C */
    float targetSpeed; /* 0x10 */
    s32 animNo; /* 0x14 */
    s32 laneNo; /* 0x18 */
    s32 charNo; /* 0x1C */
    s32 count; /* 0x20 */
    M649_LANEENTRY entry[64]; /* 0x24 */
} M649_LANE;

/* A shadow drawn under a model (fn_1_910C) (size 0x14) */
typedef struct M649Shadow_s {
    s32 dispF; /* 0x00 */
    u32 camNo; /* 0x04 */
    float radius; /* 0x08 */
    HuVecF *pos; /* 0x0C */
    HuVecF *ofs; /* 0x10 */
} M649_SHADOW;

/* A path node list (lbl_1_data_4C4), the table ends with time -1 (size 0x20) */
typedef struct M649Path_s {
    s32 time; /* 0x00 */
    s32 node[7]; /* 0x04: lbl_1_data_47C indices, ends with -1 */
} M649_PATH;

/* An object's work (fn_1_6A9C) (size 0x1D8) */
typedef struct M649Work_s {
    M649_OBJ obj; /* 0x00 */
    M649_OBJDEF *def; /* 0xE4 */
    s32 index; /* 0xE8 */
    s32 motCnt; /* 0xEC */
    HuVecF startPos; /* 0xF0 */
    s32 mode; /* 0xFC */
    s32 time; /* 0x100 */
    u8 unk104[0xB0]; /* 0x104 */
    union {
        M649_LANE *lane;
        s32 *node;
        float *speed;
    }; /* 0x1B4 */
    s32 seNo[2]; /* 0x1B8 */
    s32 itemMdlId; /* 0x1C0 */
    M649_SHADOW shadow; /* 0x1C4 */
} M649_WORK;

/* The object group's work (fn_1_6990) (size 0xC) */
typedef struct M649ObjMan_s {
    s32 unk0; /* 0x00 */
    s32 unk4; /* 0x04 */
    s32 side; /* 0x08 */
} M649_OBJMAN;

/* A hit effect (fn_1_99FC) (size 0x38) */
typedef struct M649Effect_s {
    s32 dispF; /* 0x00 */
    s32 score; /* 0x04 */
    s32 mode; /* 0x08 */
    s32 timer; /* 0x0C */
    s32 unk10; /* 0x10 */
    float scale; /* 0x14 */
    float *speed; /* 0x18 */
    HuVecF pos; /* 0x1C */
    HuVecF drawPos; /* 0x28 */
    GXColor color; /* 0x34 */
} M649_EFFECT;

/* A player's score display (size 0x14) */
typedef struct M649ScoreEntry_s {
    s32 value; /* 0x00 */
    float x; /* 0x04 */
    float y; /* 0x08 */
    s16 boxId; /* 0x0C */
    MGSCORE *score; /* 0x10 */
} M649_SCOREENTRY;

/* The score object's work (fn_1_A220) (size 0x54) */
typedef struct M649ScoreWork_s {
    s32 mode; /* 0x00 */
    M649_SCOREENTRY entry[4]; /* 0x04 */
} M649_SCOREWORK;

extern M649_COMPARAM lbl_1_data_1C4[];
extern s32 lbl_1_data_214[];
extern M649_MOTDEF lbl_1_data_224[];
extern M649_OBJDEF lbl_1_data_248[];
extern char lbl_1_data_458[];
extern HuVecF lbl_1_data_464;
extern char lbl_1_data_470[];
extern HuVecF lbl_1_data_47C[];
extern M649_PATH lbl_1_data_4C4[];
extern s32 lbl_1_data_524[];
extern s32 lbl_1_data_538[];
extern GXColor lbl_1_data_540[];
extern HuVecF lbl_1_data_560[];
extern OMOBJ *lbl_1_bss_338[12];
extern OMOBJ *lbl_1_bss_368[12];
extern s32 lbl_1_bss_398;
extern OMOBJ *lbl_1_bss_39C[128];
extern OMOBJ *lbl_1_bss_59C;
extern OMOBJ *lbl_1_bss_5A0;
extern OMOBJMAN *lbl_1_bss_5A4;
extern OMOBJ *lbl_1_bss_5A8;

s32 fn_1_56A4(M649_OBJ *work);
void fn_1_6858(M649_OBJ *work);
void fn_1_5FD8(M649_OBJ *work);
void fn_1_6000(OMOBJ *obj);
void fn_1_5E04(OMOBJ *obj);
void fn_1_5F7C(OMOBJ *obj);
s32 fn_1_57AC(M649_OBJ *work);
s32 fn_1_5B04(M649_OBJ *work);
s32 fn_1_5CEC(M649_OBJ *work);
void fn_1_5FF4(M649_OBJ *work, s32 motNo, float speed);
BOOL fn_1_6244(OMOBJ *obj);
void fn_1_6310(M649_OBJ *work);
void fn_1_64B4(M649_OBJ *work);
void fn_1_688C(M649_OBJ *work, s32 modelId);
void fn_1_68E4(s32 playerNo);
s32 fn_1_6958(s32 playerNo);
void fn_1_6A88(OMOBJ *obj);
void fn_1_6A98(OMOBJ *obj);
void fn_1_6A9C(OMOBJMAN *objman, M649_OBJDEF *def);
void fn_1_6D5C(OMOBJ *obj);
void fn_1_7120(OMOBJ *obj);
void fn_1_71DC(OMOBJ *obj);
void fn_1_7288(OMOBJ *obj);
void fn_1_728C(OMOBJ *obj);
void fn_1_72FC(OMOBJ *obj);
void fn_1_7300(OMOBJ *obj);
void fn_1_76DC(OMOBJ *obj);
void fn_1_78D0(void);
void fn_1_7C94(OMOBJ *obj);
void fn_1_7CA4(OMOBJ *obj);
void fn_1_7DD8(OMOBJ *obj);
void fn_1_7DE8(OMOBJ *obj);
void fn_1_7FD4(OMOBJ *obj);
void fn_1_80B0(OMOBJ *obj);
void fn_1_80B4(OMOBJ *obj);
void fn_1_8154(OMOBJ *obj);
void fn_1_8278(OMOBJ *obj);
void fn_1_83BC(OMOBJ *obj);
void fn_1_88FC(s32 playerNo, s32 side);
void fn_1_8C2C(s32 hitF, s32 playerNo, HuVecF *pos, float *speed);
s32 fn_1_8D20(u32 playerNo, s32 side, s32 time);
void fn_1_9014(OMOBJ *obj);
void fn_1_9024(OMOBJ *obj);
void fn_1_904C(OMOBJ *obj);
void fn_1_910C(HU3D_MODEL *model, Mtx *mtx);
void fn_1_941C(OMOBJ *obj);
void fn_1_9500(HU3D_MODEL *model, Mtx *mtx);
void fn_1_9934(OMOBJ *obj);
void fn_1_99FC(OMOBJ *obj);
void fn_1_9C14(HU3D_MODEL *model, Mtx *mtx);
void fn_1_A018(M649_SHADOW *shadow);
void fn_1_A0BC(M649_LANE *lane);
void fn_1_A168(s32 playerNo, HuVecF *pos, float *speed, s32 score);
void fn_1_A2AC(OMOBJ *obj);
void fn_1_A2E8(OMOBJ *obj);
void fn_1_A310(OMOBJ *obj);
void fn_1_A434(OMOBJ *obj);
void fn_1_A528(M649_SCOREENTRY *entry);
void fn_1_A5A4(s32 playerNo, s32 value);
void HuSprTexLoad(ANIMDATA *anim, s16 bmpNo, s16 texMapId, GXTexWrapMode wrapS, GXTexWrapMode wrapT, GXTexFilter filter);

#endif
