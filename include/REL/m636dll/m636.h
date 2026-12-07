#ifndef _REL_M636DLL_M636_H
#define _REL_M636DLL_M636_H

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
#include "string.h"
#include "dolphin.h"

#include "datadir_enum.h"

typedef struct M636Work_s {
    OMOBJMAN *objman; /* 0x000 */
    s16 mode; /* 0x004 */
    u32 time; /* 0x008 */
    OMOBJ *camObj; /* 0x00C */
    HU3D_MOTIONID camMot[2]; /* 0x010 */
    HU3D_MODELID camModel; /* 0x014 */
    float camTime; /* 0x018 */
    float camMaxTime; /* 0x01C */
    u8 unk20[0x24]; /* 0x020 */
    MGTIMER *timer; /* 0x044 */
    s32 charNo[4]; /* 0x048 */
    s32 padNo[4]; /* 0x058 */
    s32 grpNo[4]; /* 0x068 */
    MGPLAYER *player[4]; /* 0x078 */
    s32 unk88[4]; /* 0x088: count-down per player */
    s32 unk98; /* 0x098 */
    s32 unk9C[4]; /* 0x09C */
    s32 unkAC[4]; /* 0x0AC */
    s32 unkBC[4]; /* 0x0BC */
    HuVecF unkCC[4]; /* 0x0CC */
    s32 winCnt[2]; /* 0x0FC: rounds won per group */
    s32 round; /* 0x104 */
    s32 result; /* 0x108: 1 group 0 wins, 2 group 1 wins, 3 time over */
    s16 unk10C; /* 0x10C */
    HU3D_MODELID unk10E; /* 0x10E */
    s16 unk110; /* 0x110 */
    HU3D_MODELID unk112[3]; /* 0x112: per picture */
    HU3D_MODELID unk118[3]; /* 0x118 */
    HU3D_MODELID unk11E[3][16]; /* 0x11E */
    HU3D_MODELID unk17E[3]; /* 0x17E */
    HU3D_MODELID unk184; /* 0x184 */
    HU3D_MOTIONID unk186[4]; /* 0x186 */
    HU3D_MODELID panelModel; /* 0x18E */
    HU3D_MOTIONID panelMot[4]; /* 0x190 */
    HU3D_MODELID panelLink[2][16]; /* 0x198: [group][z * 4 + x] */
    s32 unk1D8; /* 0x1D8 */
    HU3D_MODELID unk1DC; /* 0x1DC */
    HU3D_MOTIONID unk1DE[3]; /* 0x1DE */
    HU3D_MODELID unk1E4; /* 0x1E4 */
    HU3D_MOTIONID unk1E6[2]; /* 0x1E6 */
    u8 unk1EA[0xE]; /* 0x1EA */
    s32 pic; /* 0x1F8: picture 0..2 */
    s32 order[5]; /* 0x1FC: piece per round */
    HU3D_MODELID hookModel; /* 0x210 */
    u8 panel[2][16]; /* 0x212: [group][z * 4 + x] */
    u8 unk232[16]; /* 0x232 */
    HU3D_MODELID unk242[16]; /* 0x242 */
    s16 unk262[2]; /* 0x262 */
    s16 unk266[2]; /* 0x266 */
    ANIMDATA *unk26C; /* 0x26C */
    ANIMDATA *unk270; /* 0x270 */
    s32 streamNo; /* 0x274 */
    HU3D_MODELID unk278; /* 0x278 */
    HU3D_MOTIONID unk27A; /* 0x27A */
} M636_WORK; /* size 0x27C */

extern M636_WORK lbl_1_bss_0;

extern MGSEQ_PARAM lbl_1_data_0;
extern unsigned int lbl_1_data_E0[11];
extern u8 lbl_1_data_140[16];
/* defined after fn_1_582C (their .data follows part 2's strings) */
extern float lbl_1_data_230[4];
extern HuVecF lbl_1_data_240[4];
extern float lbl_1_data_270[2][2];
extern u32 lbl_1_data_280[2];
extern u32 lbl_1_data_288[3];
extern u32 lbl_1_data_294[3];
extern u32 lbl_1_data_2A0[3];
extern u32 lbl_1_data_2AC[3][16];
extern u32 lbl_1_data_36C[3];
extern u8 lbl_1_data_378[3][16][16];

s32 fn_1_A0(s32 streamNo, s32 bgmNo);
void fn_1_104(s32 streamNo);
void fn_1_140(s32 seNo, HuVecF *pos);
void fn_1_1EC(void);
void fn_1_2D0(s16 mode, s16 frameNo);
void fn_1_2F4(s16 mode, s16 frameNo);
void fn_1_494(s16 mode, s16 frameNo);
void fn_1_5F0(s16 mode, s16 frameNo);
void fn_1_12E0(s16 mode, s16 frameNo);
void fn_1_151C(s16 mode, s16 frameNo);
void fn_1_1C74(s16 mode, s16 frameNo);
void fn_1_1F58(s16 mode, s16 frameNo);
void fn_1_1F78(s16 mode, s16 frameNo);
void ObjectSetup(void);
void fn_1_21E4(OMOBJ *obj);
void fn_1_2F10(MGACTOR *actor, int playerNo);
void fn_1_31BC(void);

/* part 2 */
void fn_1_3460(s32 pic, s32 piece);
s32 fn_1_35E0(s32 pic, s32 piece);
void fn_1_364C(s32 pic, s32 piece);
s32 fn_1_37A8(s32 pic, s32 piece);
void fn_1_3834(s32 pic, s32 piece);
s32 fn_1_3984(s32 grpNo);
s32 fn_1_3AE0(s32 grpNo, s32 x, s32 z);
void fn_1_3BA0(void);
void fn_1_3C94(HU3D_MODEL *modelP, Mtx *mtx);
void fn_1_3C98(s32 playerNo);
void fn_1_5F54(s32 playerNo, HuVecF *pos, HuVecF *target, HuVecF *dir, s32 flag);
void fn_1_6360(OMOBJ *obj);
void fn_1_6398(s32 no);
void fn_1_6478(void);
void fn_1_6790(s32 flag);
void fn_1_67F4(void);

#endif
