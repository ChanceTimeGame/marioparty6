#ifndef _REL_M668DLL_M668_H
#define _REL_M668DLL_M668_H

#include "game/actman.h"
#include "game/audio.h"
#include "game/charman.h"
#include "game/data.h"
#include "game/flag.h"
#include "game/frand.h"
#include "game/gamemes.h"
#include "game/gamework.h"
#include "game/hsfex.h"
#include "game/hu3d.h"
#include "game/memory.h"
#include "game/object.h"
#include "game/process.h"
#include "game/seqman.h"
#include "game/sprite.h"
#include "game/wipe.h"
#include "dolphin.h"

/* The game object's work (fn_1_1A48 and on) (size 0x8) */
typedef struct M668Work_s {
    s32 unk0; /* 0x00 */
    s16 streamNo; /* 0x04 */
} M668_WORK;

/* The stage object's models (fn_1_3858) (size 0x26) */
typedef struct M668Stage_s {
    HU3D_MODELID unk0; /* 0x00 */
    HU3D_MODELID unk2; /* 0x02 */
    HU3D_MODELID unk4; /* 0x04 */
    HU3D_MODELID unk6; /* 0x06 */
    HU3D_MODELID unk8; /* 0x08 */
    HU3D_MODELID unkA; /* 0x0A */
    HU3D_MODELID unkC; /* 0x0C */
    HU3D_MODELID unkE; /* 0x0E */
    HU3D_MOTIONID unk10; /* 0x10 */
    HU3D_MOTIONID unk12; /* 0x12 */
    s16 unk14; /* 0x14 */
    s16 unk16; /* 0x16 */
    HU3D_MODELID unk18; /* 0x18 */
    HU3D_MOTIONID unk1A; /* 0x1A */
    HU3D_MODELID unk1C; /* 0x1C */
    HU3D_MOTIONID unk1E; /* 0x1E */
    HU3D_MODELID colMdlId[3]; /* 0x20 */
} M668_STAGE;

/* A player (fn_1_494C, part 2) (size 0x54) */
typedef struct M668Player_s {
    s16 no; /* 0x00 */
    s16 mateNo; /* 0x02 */
    s16 charNo; /* 0x04 */
    s16 team; /* 0x06 */
    s16 unk8; /* 0x08: start position (lbl_1_data_64) */
    MGPLAYER *player; /* 0x0C */
    s16 state; /* 0x10: 0 idle, 1 playing, 2 hit by the bar, 3 fell */
    HuVecF pos; /* 0x14 */
    HuVecF oldPos; /* 0x20 */
    HuVecF vel; /* 0x2C */
    s16 barNo; /* 0x38 */
    s32 jumpFlag; /* 0x3C */
    s32 timer; /* 0x40 */
    HuVecF startPos; /* 0x44 */
    s32 dir; /* 0x50 */
} M668_PLAYER;

/* fn_1_72CC's work (part 2) (size 0x58) */
typedef struct M668Obj72CC_s {
    s16 no; /* 0x00 */
    HU3D_MODELID mdlId; /* 0x02 */
    HU3D_MODELID linkMdlId; /* 0x04 */
    float angle; /* 0x08 */
    float hist[16]; /* 0x0C */
    float speed; /* 0x4C */
    float speedMul; /* 0x50 */
    int seNo; /* 0x54 */
} M668_OBJ72CC;

/* Work of the camera object (fn_1_6EC8, part 2) (size 0x8) */
typedef struct M668Camera_s {
    HU3D_MODELID mdlId; /* 0x00 */
    HU3D_MOTIONID motId; /* 0x02 */
    s32 timer; /* 0x04 */
} M668_CAMERA;

/* A sphere (size 0x10) */
typedef struct M668Sphere_s {
    HuVecF pos; /* 0x00 */
    float radius; /* 0x0C */
} M668_SPHERE;

/* Two planes (normal, distance) and a tolerance (fn_1_16FC) (size 0x1C) */
typedef struct M668Slab_s {
    HuVecF normal; /* 0x00 */
    HuVecF unkC; /* 0x0C */
    float width; /* 0x18 */
} M668_SLAB;

/* setup.c (0x0-0x220) */
void ObjectSetup(void);
void fn_1_F4(void);
void fn_1_118(s16 mode, s16 frameNo);
void fn_1_158(s16 mode, s16 frameNo);
void fn_1_15C(s16 mode, s16 frameNo);
void fn_1_160(s16 mode, s16 frameNo);
void fn_1_164(s16 mode, s16 frameNo);
void fn_1_168(s16 mode, s16 frameNo);
void fn_1_16C(s16 mode, s16 frameNo);
void fn_1_170(s16 mode, s16 frameNo);
void fn_1_174(s16 mode, s16 frameNo);
void *fn_1_178(int prio, u32 size, OMOBJ_FUNC func);
void fn_1_218(OMOBJ *obj, OMOBJ_FUNC func);

/* vecmath.c (0x220-0x16FC) */
float fn_1_220(float x);
void fn_1_2A4(HuVecF *vec, float x, float y, float z);
float fn_1_2B4(HuVecF *vec);
float fn_1_3D4(HuVecF *vec);
float fn_1_404(HuVecF *a, HuVecF *b);
void fn_1_434(HuVecF *out, HuVecF *a, HuVecF *b);
void fn_1_46C(HuVecF *out, HuVecF *a, HuVecF *b);
void fn_1_4A4(HuVecF *out, HuVecF *a, HuVecF *b);
float fn_1_4DC(HuVecF *out, HuVecF *in);
void fn_1_6BC(HuVecF *out, HuVecF *in, float scale);
void fn_1_6F4(HuVecF *out, HuVecF *in, Mtx mtx);
BOOL fn_1_788(Mtx out, HuVecF *from, HuVecF *to, HuVecF *up);
BOOL fn_1_E80(HuVecF *rot, Mtx mtx);
void fn_1_150C(Mtx mtx, float angle);
void fn_1_15E4(Mtx out, Mtx in, float scale);
void fn_1_164C(HuVecF *out, Mtx mtx, HuVecF *in);
void fn_1_1684(Mtx out, Mtx in);
float fn_1_16B4(float min, float max);

/* hit.c (0x16FC-0x18B4) */
BOOL fn_1_16FC(M668_SPHERE *sphere, M668_SLAB *slab);
BOOL fn_1_1844(M668_SPHERE *a, M668_SPHERE *b);

/* m668.c (0x18B4-) */
M668_PLAYER *fn_1_18B4(s32 no);
M668_OBJ72CC *fn_1_18CC(s32 no);
void fn_1_18E4(s32 *team);
void fn_1_1A48(OMOBJ *obj);
void fn_1_1FC4(OMOBJ *obj);
void fn_1_2064(OMOBJ *obj);
void fn_1_216C(OMOBJ *obj);
void fn_1_22D4(OMOBJ *obj);
void fn_1_2340(OMOBJ *obj);
void fn_1_23B4(s16 layerNo);
void fn_1_27D0(s16 layerNo);
void fn_1_2FA0(s16 layerNo);
void fn_1_3858(OMOBJ *obj);
void fn_1_3CB8(OMOBJ *obj);
void fn_1_3CE4(s16 layerNo);
void fn_1_4508(OMOBJ *obj);
void fn_1_468C(M668_PLAYER *work, float angle, float rate, float speed);
void fn_1_494C(OMOBJ *obj);
void fn_1_4BFC(OMOBJ *obj);
void fn_1_4C64(OMOBJ *obj);
void fn_1_4EE8(OMOBJ *obj);
void fn_1_54CC(OMOBJ *obj);
void fn_1_664C(OMOBJ *obj);
void fn_1_6778(OMOBJ *obj);
void fn_1_6924(OMOBJ *obj);
void fn_1_6C24(OMOBJ *obj);
void fn_1_6DF8(OMOBJ *obj);
void fn_1_6E9C(OMOBJ *obj);
void fn_1_6EC8(OMOBJ *obj);
void fn_1_7014(OMOBJ *obj);
void fn_1_70A0(OMOBJ *obj);
void fn_1_7240(OMOBJ *obj);
void fn_1_72CC(OMOBJ *obj);
void fn_1_7508(OMOBJ *obj);
void fn_1_758C(OMOBJ *obj);
void fn_1_7B30(OMOBJ *obj);
void fn_1_7BE8(OMOBJ *obj);

extern void *lbl_1_bss_0;
extern OMOBJMAN *lbl_1_bss_4;

#endif
