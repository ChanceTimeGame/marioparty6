#ifndef _REL_M643DLL_M643_H
#define _REL_M643DLL_M643_H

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

#define M643_BLOCK_MAX 39

/* The game object's work (fn_1_17A0 and on) (size 0xC) */
typedef struct M643Work_s {
    s32 timer; /* 0x00 */
    s16 streamNo; /* 0x04 */
    s32 seNo; /* 0x08 */
} M643_WORK;

/* The stage object's work (fn_1_23C4) (size 0x5C) */
typedef struct M643Stage_s {
    OMOBJ *obj; /* 0x00 */
    HU3D_MODELID colMdlId[M643_BLOCK_MAX]; /* 0x04 */
    s32 unk54; /* 0x54 */
    s32 unk58; /* 0x58 */
} M643_STAGE;

/* One team's blocks (fn_1_2838) (size 0x9E) */
typedef struct M643Block_s {
    s16 no; /* 0x00 */
    HU3D_MODELID mdlId[M643_BLOCK_MAX]; /* 0x02 */
    HU3D_MODELID mdlId2[M643_BLOCK_MAX]; /* 0x50 */
} M643_BLOCK;

/* The camera manager's work (fn_1_2D90) (size 0x8) */
typedef struct M643CameraMan_s {
    s32 unk0; /* 0x00 */
    s32 timer; /* 0x04 */
} M643_CAMERAMAN;

/* One team's camera (fn_1_3374) (size 0x10) */
typedef struct M643Camera_s {
    s16 no; /* 0x00 */
    float dist; /* 0x04 */
    s32 timer; /* 0x08 */
    s32 shake; /* 0x0C */
} M643_CAMERA;

/* The object that brings a fallen runner back (fn_1_B130, part 2) (size 0x68) */
typedef struct M643Carrier_s {
    s16 team; /* 0x00 */
    u8 pad2[0x4];
    s16 active; /* 0x06 */
    u8 pad8[0xC];
    struct M643Player_s *player; /* 0x14 */
    u8 pad18[0x50];
} M643_CARRIER;

/* The runner of a team (fn_1_4AEC) (size 0x3C) */
typedef struct M643Player_s {
    s16 no; /* 0x00 */
    s16 charNo; /* 0x02 */
    s16 team; /* 0x04 */
    MGPLAYER *player; /* 0x08 */
    u16 fallF; /* 0x0C: fell, waiting for the carrier */
    s16 blockNo; /* 0x0E: last block stood on */
    float rotY; /* 0x10 */
    HuVecF pos; /* 0x14 */
    s32 timer; /* 0x20 */
    M643_CARRIER *carrier; /* 0x24 */
    HU3D_MODELID shadowMdlId; /* 0x28 */
    s32 fallSeF; /* 0x2C */
    s32 goalF; /* 0x30 */
    s16 unk34; /* 0x34 */
    s16 unk36; /* 0x36 */
    s16 unk38; /* 0x38 */
} M643_PLAYER;

/* The gunner of a team (fn_1_83C8, part 2) (size 0xAC) */
typedef struct M643Gunner_s {
    s16 no; /* 0x00 */
    s16 charNo; /* 0x02 */
    s16 team; /* 0x04 */
    u8 pad6[0x16];
    OMOBJ *obj; /* 0x1C: the character */
    u8 pad20[0x20];
    HuVecF pos; /* 0x40 */
    u8 pad4C[0x48];
    s16 motNo; /* 0x94 */
    u8 pad96[0x16];
} M643_GUNNER;

/* setup.c (0x0-0x214) */
void ObjectSetup(void);
void fn_1_F4(void);
void fn_1_118(s16 mode, s16 frameNo);
void fn_1_14C(s16 mode, s16 frameNo);
void fn_1_150(s16 mode, s16 frameNo);
void fn_1_154(s16 mode, s16 frameNo);
void fn_1_158(s16 mode, s16 frameNo);
void fn_1_15C(s16 mode, s16 frameNo);
void fn_1_160(s16 mode, s16 frameNo);
void fn_1_164(s16 mode, s16 frameNo);
void fn_1_168(s16 mode, s16 frameNo);
void *fn_1_16C(int prio, u32 size, OMOBJ_FUNC func);
void fn_1_20C(OMOBJ *obj, OMOBJ_FUNC func);

/* vecmath.c (0x214-0x1640) */
float fn_1_214(float x);
void fn_1_298(HuVecF *vec, float x, float y, float z);
float fn_1_2A8(HuVecF *vec);
float fn_1_3C8(HuVecF *vec);
float fn_1_3F8(HuVecF *a, HuVecF *b);
void fn_1_428(HuVecF *out, HuVecF *a, HuVecF *b);
void fn_1_460(HuVecF *out, HuVecF *a, HuVecF *b);
void fn_1_498(HuVecF *out, HuVecF *a, HuVecF *b);
float fn_1_4D0(HuVecF *out, HuVecF *in);
void fn_1_6B0(HuVecF *out, HuVecF *in, float scale);
void fn_1_6E8(HuVecF *out, HuVecF *in, Mtx mtx);
BOOL fn_1_77C(Mtx out, HuVecF *from, HuVecF *to, HuVecF *up);
BOOL fn_1_E74(HuVecF *rot, Mtx mtx);
void fn_1_1500(Mtx mtx, float angle);
void fn_1_15D8(Mtx out, Mtx in, float scale);

/* m643.c (0x1640-) */
M643_PLAYER *fn_1_1640(s16 no);
M643_GUNNER *fn_1_165C(s16 no);
M643_BLOCK *fn_1_1678(s16 no);
M643_CAMERA *fn_1_1694(s16 no);
void fn_1_16B0(s32 *team);
void fn_1_17A0(OMOBJ *obj);
void fn_1_1EB0(OMOBJ *obj);
void fn_1_1F10(OMOBJ *obj);
void fn_1_1F98(OMOBJ *obj);
void fn_1_2058(OMOBJ *obj);
void fn_1_2168(OMOBJ *obj);
void fn_1_21AC(OMOBJ *obj);
void fn_1_2300(OMOBJ *obj);
void fn_1_2354(OMOBJ *obj);
void fn_1_23C4(OMOBJ *obj);
void fn_1_26F4(OMOBJ *obj);
s32 fn_1_2708(M643_BLOCK *work, s16 blockNo);
void fn_1_2838(OMOBJ *obj);
void fn_1_2A98(OMOBJ *obj);
void fn_1_2D90(OMOBJ *obj);
void fn_1_2E38(OMOBJ *obj);
void fn_1_2EF4(OMOBJ *obj);
void fn_1_2F5C(OMOBJ *obj);
void fn_1_2FBC(OMOBJ *obj);
void fn_1_3300(OMOBJ *obj);
void fn_1_3374(OMOBJ *obj);
void fn_1_3680(OMOBJ *obj);
void fn_1_36DC(OMOBJ *obj);
void fn_1_3A98(OMOBJ *obj);
void fn_1_40FC(OMOBJ *obj);
void fn_1_44B0(OMOBJ *obj);
s32 fn_1_44C4(M643_PLAYER *work, float radius);
s32 fn_1_4664(M643_PLAYER *work);
void fn_1_4880(M643_PLAYER *work);
s32 fn_1_49B8(M643_PLAYER *work);
void fn_1_4AEC(OMOBJ *obj);
void fn_1_4D8C(OMOBJ *obj);
void fn_1_4EF8(OMOBJ *obj);
void fn_1_5298(OMOBJ *obj);
void fn_1_5438(OMOBJ *obj);
void fn_1_58DC(OMOBJ *obj);
void fn_1_5D94(OMOBJ *obj);
void fn_1_6450(OMOBJ *obj);
void fn_1_64B4(OMOBJ *obj);
void fn_1_6674(OMOBJ *obj);
void fn_1_6750(OMOBJ *obj);
void fn_1_696C(OMOBJ *obj);
void fn_1_6B98(OMOBJ *obj);
void fn_1_6CA0(M643_GUNNER *work, s16 *last, s16 *first);
s32 fn_1_6DE0(M643_GUNNER *work, float radius);
void fn_1_6FA8(M643_GUNNER *work, s16 motNo, float shift, u32 attr);
void fn_1_83C8(OMOBJ *obj);
void fn_1_B130(OMOBJ *obj);
BOOL fn_1_BCB0(M643_PLAYER *work);

/* Data */
extern OMOBJMAN *lbl_1_bss_0;
extern s32 lbl_1_bss_8; /* block layout, 0-3 */
extern s32 lbl_1_bss_C[2][M643_BLOCK_MAX]; /* [team][block]: block shown */
extern s32 lbl_1_bss_144;
extern s16 lbl_1_bss_148; /* winning team, -1 before the end */
extern M643_BLOCK *lbl_1_bss_14C[2];
extern M643_CAMERA *lbl_1_bss_154[2];
extern void *lbl_1_bss_15C[4]; /* by player: M643_PLAYER or M643_GUNNER */
extern M643_GUNNER *lbl_1_bss_16C[2];
extern M643_PLAYER *lbl_1_bss_174[2];

extern unsigned int lbl_1_data_28[2][5];
extern unsigned int lbl_1_data_50[2][2];
extern unsigned int lbl_1_data_60[10];
extern unsigned int lbl_1_data_88[3];
extern unsigned int lbl_1_data_94[2];
extern unsigned int lbl_1_data_9C[2];
extern unsigned int lbl_1_data_A4[2];
extern HuVecF lbl_1_data_AC;
extern HuVecF lbl_1_data_B8;
extern HuVecF lbl_1_data_C4[4][M643_BLOCK_MAX];

#endif
