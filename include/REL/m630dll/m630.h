#ifndef _REL_M630DLL_M630_H
#define _REL_M630DLL_M630_H

#include "game/audio.h"
#include "game/charman.h"
#include "game/data.h"
#include "game/flag.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/memory.h"
#include "game/object.h"
#include "game/pad.h"
#include "game/process.h"
#include "game/seqman.h"
#include "string.h"
#include "dolphin.h"

#include "datadir_enum.h"

typedef struct M630Player_s {
    s16 charNo; /* 0x00 */
    HU3D_MODELID model; /* 0x02 */
    HU3D_MOTIONID motId[9]; /* 0x04 */
    HU3D_MOTIONID curMotId; /* 0x16 */
    HuVecF pos; /* 0x18 */
    float rotY; /* 0x24 */
    s32 padNo; /* 0x28 */
    s32 unk2C; /* 0x2C */
    s32 unk30; /* 0x30 */
} M630_PLAYER; /* size 0x34 */

typedef struct M630Com_s {
    s32 comDif; /* 0x00 */
    s32 type; /* 0x04 */
    s32 unk08; /* 0x08 */
    s32 unk0C; /* 0x0C */
    s32 unk10; /* 0x10 */
    s32 unk14; /* 0x14 */
} M630_COM; /* size 0x18 */

typedef struct M630Trail_s {
    HU3D_MODELID model[15]; /* 0x000 */
    HuVecF pos[15]; /* 0x020 */
    float tpLvl[15]; /* 0x0D4 */
    s32 state[15]; /* 0x110 */
    s32 unk14C; /* 0x14C */
    s32 unk150; /* 0x150 */
    HU3D_MODELID effModel[15]; /* 0x154 */
    s32 playerNo[15]; /* 0x174 */
} M630_TRAIL; /* size 0x1B0 */

typedef struct M630Cart_s {
    HU3D_MODELID model; /* 0x00 */
    s16 unk02; /* 0x02 */
    HU3D_MODELID shadowModel; /* 0x04 */
    s16 unk06; /* 0x06 */
    HuVecF pos; /* 0x08 */
    s32 dir; /* 0x14 */
} M630_CART; /* size 0x18 */

typedef struct M630Wheel_s {
    HU3D_MODELID model; /* 0x00 */
    float rotX; /* 0x04 */
} M630_WHEEL; /* size 0x08 */

typedef struct M630Npc_s {
    HU3D_MODELID model; /* 0x00 */
    HU3D_MOTIONID motId[2]; /* 0x02 */
    s32 unk08[4]; /* 0x08 */
    s32 unk18; /* 0x18 */
    s32 unk1C; /* 0x1C */
} M630_NPC; /* size 0x20 */

typedef struct M630Work_s {
    s32 timer; /* 0x00 */
    s32 count; /* 0x04 */
    s32 endTime; /* 0x08 */
} M630_WORK; /* size 0x0C */

void ObjectSetup(void);
void fn_1_F0(s16 mode, s16 frameNo);
void fn_1_3BC(s16 mode, s16 frameNo);
void fn_1_3DC(s16 mode, s16 frameNo);
void fn_1_3FC(s16 mode, s16 frameNo);
void fn_1_428(s16 mode, s16 frameNo);
void fn_1_448(s16 mode, s16 frameNo);
void fn_1_474(s16 mode, s16 frameNo);
void fn_1_494(s16 mode, s16 frameNo);
void fn_1_4B4(s16 mode, s16 frameNo);
void fn_1_4E8(void);
s32 fn_1_594(void);
void fn_1_5D0(void);
void fn_1_AF0(void);
void fn_1_B50(void);
s32 fn_1_1670(void);
void fn_1_1E70(void);
void fn_1_1E90(void);
void fn_1_1EB0(void);
s32 fn_1_24F0(void);
void fn_1_25E0(void);
void fn_1_3464(s32 playerNo);
s32 fn_1_3B2C(s32 playerNo, float target);
void fn_1_4010(void);
void fn_1_43E8(s32 playerNo);
s32 fn_1_4CD4(s32 playerNo);
void fn_1_4F10(void);
void fn_1_52F4(s32 playerNo);
void fn_1_75C8(void);
void fn_1_6360(s32 playerNo);
void fn_1_6D70(s32 playerNo);
void fn_1_7204(s32 playerNo);
s16 fn_1_7724(s16 seNo, s16 mdlId, s16 camBit);
void fn_1_78A4(M630_PLAYER *player);
void fn_1_7C34(Mtx mtx, s32 camBit);
s32 fn_1_7EF4(HuVecF *in, HuVecF *out);

extern OMOBJMAN *lbl_1_bss_0;
extern s32 lbl_1_bss_8;
extern s32 lbl_1_bss_C[3];
extern s32 lbl_1_bss_18[4];
extern M630_NPC lbl_1_bss_28[10];
extern float lbl_1_bss_168;
extern s32 lbl_1_bss_16C;
extern s32 lbl_1_bss_170;
extern M630_COM lbl_1_bss_174[4];
extern M630_TRAIL lbl_1_bss_1D4[3];
extern M630_WHEEL lbl_1_bss_6E4[3];
extern M630_CART lbl_1_bss_6FC[3];
extern HuVecF lbl_1_bss_744;
extern s32 lbl_1_bss_750;
extern M630_PLAYER lbl_1_bss_754[4];
extern s32 lbl_1_bss_824;
extern M630_WORK lbl_1_bss_828;
extern HUPROCESS *lbl_1_bss_834;
extern MGSEQ_PARAM lbl_1_data_0;
extern s32 lbl_1_data_28[9];
extern HuVecF lbl_1_data_4C[4];
extern float lbl_1_data_7C[4][2];

#endif
