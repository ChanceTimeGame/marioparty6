#ifndef _REL_M633DLL_M633_H
#define _REL_M633DLL_M633_H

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
#include "game/mgtimer.h"
#include "game/object.h"
#include "game/process.h"
#include "game/seqman.h"
#include "game/sprite.h"
#include "game/wipe.h"
#include "string.h"
#include "dolphin.h"

#include "datadir_enum.h"

typedef struct M633Shot_s {
    s32 no; /* 0x00 */
    s16 state; /* 0x04: 0 flying, 1 reflected */
    HuVecF start; /* 0x08 */
    HuVecF dir; /* 0x14 */
    HuVecF pos; /* 0x20 */
} M633_SHOT; /* size 0x2C */

typedef struct M633Com_s {
    s32 timer; /* 0x00 */
    s32 unk4; /* 0x04 */
    s32 mode; /* 0x08: 0 aim at a player, 1 aim at a random point */
    float angle; /* 0x0C */
    float unk10; /* 0x10 */
    s32 target; /* 0x14 */
    HuVecF targetPos; /* 0x18 */
} M633_COM; /* size 0x24 */

typedef struct M633Work_s {
    OMOBJMAN *objman; /* 0x000 */
    u8 unk4[0xC]; /* 0x004 */
    HU3D_MOTIONID camMot[4]; /* 0x010 */
    s16 camId[4]; /* 0x018 */
    s16 camMotNo; /* 0x020 */
    float camTime; /* 0x024 */
    float camSpeed; /* 0x028 */
    MGTIMER *timer; /* 0x02C */
    OMOBJ *stageObj; /* 0x030 */
    HU3D_MODELID unk34[4]; /* 0x034 */
    HU3D_MODELID unk3C; /* 0x03C */
    HU3D_MODELID stageModel; /* 0x03E */
    MGPLAYER *player[4]; /* 0x040 */
    s32 charNo[4]; /* 0x050 */
    s32 padNo[4]; /* 0x060 */
    s32 runner[4]; /* 0x070: 0 = the cannon player (GwPlayerConf grpNo 0), 1 = a runner */
    s32 unk80[4]; /* 0x080: out (hit) */
    HuVecF unk90[4]; /* 0x090 */
    s32 unkC0[4]; /* 0x0C0 */
    float unkD0[4]; /* 0x0D0 */
    s32 unkE0; /* 0x0E0 */
    OMOBJ *playerObj[4]; /* 0x0E4 */
    u16 unkF4; /* 0x0F4 */
    s32 winFlag[4]; /* 0x0F8 */
    s32 unk108; /* 0x108 */
    s32 unk10C; /* 0x10C */
    HU3D_MODELID cannonModel; /* 0x110 */
    HU3D_MODELID unk112; /* 0x112 */
    HU3D_MOTIONID cannonMot[2]; /* 0x114 */
    HU3D_MODELID unk118; /* 0x118 */
    HU3D_MODELID unk11A; /* 0x11A */
    HU3D_MODELID shotModel[50]; /* 0x11C */
    HU3D_MODELID unk180[2]; /* 0x180 */
    HU3D_MOTIONID unk184[4]; /* 0x184 */
    HU3D_MOTIONID unk18C[4]; /* 0x18C */
    float unk194; /* 0x194 */
    s32 unk198; /* 0x198 */
    M633_SHOT shot[50]; /* 0x19C */
    float unkA34; /* 0xA34 */
    HU3D_MODELID unkA38[4]; /* 0xA38 */
    M633_COM comWork[4]; /* 0xA40 */
    u16 unkAD0; /* 0xAD0 */
    u16 unkAD2; /* 0xAD2 */
    s32 unkAD4; /* 0xAD4 */
    s32 unkAD8; /* 0xAD8 */
    s32 unkADC; /* 0xADC */
    s32 streamNo; /* 0xAE0 */
    s32 seNo; /* 0xAE4 */
} M633_WORK; /* size 0xAE8 */

int abs(int n);

extern M633_WORK lbl_1_bss_0;

extern MGSEQ_PARAM lbl_1_data_0;
extern char *lbl_1_data_F4[4];
/* camera.c (retail keeps these tables in the last file's .data) */
extern u32 lbl_1_data_1B8[6];
extern u32 lbl_1_data_1D0[4];
extern unsigned int lbl_1_data_1E0[16];
extern unsigned int lbl_1_data_220[16];
extern s32 lbl_1_data_260[4];
extern s32 lbl_1_data_270[4];
extern s32 lbl_1_data_280[4];

int _prolog(void);
void _epilog(void);
s32 fn_1_A0(s32 streamNo, s32 bgmNo);
void fn_1_104(s32 streamNo);
void fn_1_140(void);
void fn_1_224(s16 mode, s16 frameNo);
void fn_1_310(s16 mode, s16 frameNo);
void fn_1_55C(s16 mode, s16 frameNo);
void fn_1_690(s16 mode, s16 frameNo);
void fn_1_AB0(s16 mode, s16 frameNo);
void fn_1_C78(s16 mode, s16 frameNo);
void fn_1_118C(s16 mode, s16 frameNo);
void fn_1_1284(s16 mode, s16 frameNo);
void fn_1_1288(s16 mode, s16 frameNo);
void ObjectSetup(void);
void fn_1_1598(OMOBJ *obj);
void fn_1_24EC(s32 seId, HuVecF *pos);
void fn_1_258C(void);
void fn_1_26B4(OMOBJ *obj);
void fn_1_26B8(OMOBJ *obj);
void fn_1_28A4(OMOBJ *obj);
void fn_1_32C0(OMOBJ *obj);
void fn_1_34A8(OMOBJ *obj);
void fn_1_34AC(OMOBJ *obj);
void fn_1_34B0(OMOBJ *obj);
void fn_1_36BC(OMOBJ *obj);
void fn_1_3828(OMOBJ *obj);
void fn_1_382C(OMOBJ *obj);
void fn_1_3830(s32 playerNo);
void fn_1_38C0(s32 playerNo);

/* part 2 */
void fn_1_3FFC(s32 playerNo);
BOOL fn_1_4260(HuVecF *start, HuVecF *end, HuVecF *pos, HuVecF *out, float *dist);
BOOL fn_1_43D4(M633_SHOT *shot, HuVecF *pos, HuVecF *out, float *dist);
void fn_1_4598(M633_SHOT *shot, HuVecF *out);
void fn_1_45EC(MGPLAYER *player, M633_COM *com, M633_SHOT *shot);
void fn_1_4A00(MGPLAYER *player, M633_COM *com, M633_SHOT *shot0, M633_SHOT *shot1);
void fn_1_51D4(MGPLAYER *player, M633_COM *com);
void fn_1_55D0(MGPLAYER *player, M633_COM *com);
void fn_1_5B20(MGPLAYER *player, HuVecF *pos, HuVecF *target, HuVecF *out);
s32 fn_1_5ED0(HuVecF *pos, HuVecF *dir); /* no return statement: retail's implicit int */
void fn_1_60F4(OMOBJ *obj);
void fn_1_73D8(OMOBJ *obj);
void fn_1_6DE8(void);
void fn_1_70A8(s32 no);
void fn_1_7E70(s32 no);
s32 fn_1_7F40(void);

#endif
