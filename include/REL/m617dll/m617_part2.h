#ifndef _REL_M617DLL_M617_PART2_H
#define _REL_M617DLL_M617_PART2_H

#include "game/data.h"
#include "game/frand.h"
#include "game/gamemes.h"
#include "game/hu3d.h"
#include "game/memory.h"
#include "game/actman.h"
#include "game/mgscore.h"
#include "game/sprite.h"
#include "string.h"
#include "dolphin.h"

#include "datadir_enum.h"

/* One pad's state, copied each frame. */
typedef struct M617Pad_s {
    s32 btn; /* 0x00 */
    s32 btnDown; /* 0x04 */
    u8 unk08[0xC]; /* 0x08 */
} M617_PAD; /* size 0x14 */

typedef struct M617Player_s {
    M617_PAD pad; /* 0x00 */
    s8 playerNo; /* 0x14 */
    s8 no; /* 0x15 */
    s8 charNo; /* 0x16 */
    s8 padNo; /* 0x17 */
    s8 grpNo; /* 0x18 */
    s8 comF; /* 0x19 */
    s8 comDif; /* 0x1A */
    s8 unk1B; /* 0x1B */
    s8 unk1C; /* 0x1C */
    s32 unk20; /* 0x20 */
    u8 unk24[0x10]; /* 0x24 */
    HuVecF pos; /* 0x34 */
    HuVecF unk40; /* 0x40 */
    HuVecF rot; /* 0x4C */
    u8 unk58[0xA]; /* 0x58 */
    s16 unk62; /* 0x62 */
    u8 unk64[0x2C]; /* 0x64 */
    s16 moveMode; /* 0x90 */
    u8 unk92[0x36]; /* 0x92 */
    s16 score; /* 0xC8 */
    u8 unkCA[0xE]; /* 0xCA */
    int comBtn; /* 0xD8 */
    int comBtnDown; /* 0xDC */
    int comStkX; /* 0xE0 */
    int comStkY; /* 0xE4 */
    s16 comStat; /* 0xE8 */
    s16 comMode; /* 0xEA */
    s16 comPickMode; /* 0xEC */
    s16 comDetourMode; /* 0xEE */
    s16 comTurnF; /* 0xF0 */
    s16 comDetourWait; /* 0xF2 */
    s16 comTurnStop; /* 0xF4 */
    s16 comModeTimer; /* 0xF6 */
    s16 comTurnTimer; /* 0xF8 */
    s16 comMoveMode; /* 0xFA */
    HuVecF comPos; /* 0xFC */
    HuVecF comOfs; /* 0x108 */
    float comSpeed; /* 0x114 */
    float comRadius; /* 0x118 */
    s16 comOfsF; /* 0x11C */
    s16 comGoalNo; /* 0x11E */
    s16 hitNo[2]; /* 0x120 */
    s16 hitNoPrev[2]; /* 0x124 */
    s16 hitSide[2]; /* 0x128 */
    s16 hitSidePrev[2]; /* 0x12C */
    HuVecF hitNormal[2]; /* 0x130 */
    s16 comDetourWall; /* 0x148 */
    s16 comDetourSide; /* 0x14A */
    s16 comDetourNo; /* 0x14C */
    float comTurnAngle; /* 0x150 */
    HuVecF comTurnPos; /* 0x154 */
    s16 cornerTimer; /* 0x160 */
    s16 comDetourStop; /* 0x162 */
    s16 unk164; /* 0x164 */
    s16 unk166; /* 0x166 */
    s16 standTimer; /* 0x168 */
    s16 comWaitRate; /* 0x16A */
    s16 comWaitTime; /* 0x16C */
    s16 comRetryMax; /* 0x16E */
    s16 comForceF; /* 0x170 */
    s16 comStealRate; /* 0x172 */
    s16 comFastRate; /* 0x174 */
    float comRange[3]; /* 0x178 */
    s16 comTimeMax; /* 0x184 */
    s16 comTime; /* 0x186 */
} M617_PLAYER; /* size 0x188 */

typedef struct M617Model_s {
    HU3D_MODELID mdlId; /* 0x00 */
    s16 unk02; /* 0x02 */
    s16 unk04; /* 0x04 */
    s16 unk06; /* 0x06 */
    HuVecF pos; /* 0x08 */
    u8 unk14[0x58]; /* 0x14 */
} M617_MODEL; /* size 0x6C */

typedef struct M617Torch_s {
    u8 unk00[0xC]; /* 0x00 */
    HuVecF pos; /* 0x0C */
    u8 unk18[0x34]; /* 0x18 */
    s16 onF; /* 0x4C */
    u8 unk4E[0xE]; /* 0x4E */
} M617_TORCH; /* size 0x5C */

typedef struct M617Game_s {
    u8 unk00[0x74]; /* 0x00 */
    float unk74; /* 0x74 */
    s16 unk78; /* 0x78 */
    float unk7C; /* 0x7C */
    u8 unk80[0x68]; /* 0x80 */
} M617_GAME; /* size 0xE8 */

typedef struct M617Actor_s {
    HU3D_MODELID colMdlId; /* 0x00 */
    MGPLAYER *player[2]; /* 0x04 */
} M617_ACTOR; /* size 0x0C */

/* A sprite of the score display (lbl_1_bss_0). */
typedef struct M617Unk0_s {
    s16 unk00; /* 0x00 */
    s16 unk02; /* 0x02 */
    s16 unk04; /* 0x04 */
    u8 unk06[6]; /* 0x06 */
    HuVec2f pos; /* 0x0C */
    s16 unk14; /* 0x14 */
    s16 unk16; /* 0x16 */
    float unk18; /* 0x18 */
    GXColor color; /* 0x1C */
    float tpLvl; /* 0x20 */
    s16 unk24; /* 0x24 */
    s16 unk26; /* 0x26 */
} M617_UNK0; /* size 0x28 */

typedef struct M617Unk370_s {
    s16 grpId; /* 0x00 */
    HuVec2f pos; /* 0x04 */
    HuVec2f scale; /* 0x0C */
} M617_UNK370; /* size 0x14 */

/* The ways around the walls (lbl_1_bss_38F0): models 55-78, four sides each. */
typedef struct M617Detour_s {
    s16 side; /* 0x00 */
    s16 num; /* 0x02 */
    HuVecF dir[2]; /* 0x04 */
    HuVecF pos[2]; /* 0x1C */
} M617_DETOUR; /* size 0x34 */

typedef struct M617DetourWall_s {
    s16 unk00; /* 0x00 */
    M617_DETOUR detour[4]; /* 0x04 */
} M617_DETOURWALL; /* size 0xD4 */

#define M617_DETOURWALL_MAX 24
#define M617_TORCH_MAX 15

/* com.c (0xE1F0-) */
void fn_1_E1F0(void);
void fn_1_16898(void);
s16 fn_1_16990(M617_PLAYER *player, s16 stopF);
s16 fn_1_16AD0(M617_PLAYER *player);
s16 fn_1_16CC0(M617_PLAYER *player);
s16 fn_1_16F88(M617_PLAYER *player);
s16 fn_1_17538(M617_PLAYER *player);
s16 fn_1_180E8(M617_PLAYER *player);
void fn_1_1817C(M617_PLAYER *player);

/* score.c (0x187C8-) */
void fn_1_187C8(void);
void fn_1_18BD4(void);

extern M617_DETOURWALL lbl_1_bss_38F0[M617_DETOURWALL_MAX];
extern M617_MODEL lbl_1_bss_E88[96];
extern M617_PLAYER lbl_1_bss_AB0[2];
extern M617_GAME lbl_1_bss_9C8;
extern M617_ACTOR lbl_1_bss_9BC;
extern M617_TORCH lbl_1_bss_458[M617_TORCH_MAX];
extern M617_UNK370 lbl_1_bss_370[2];
extern M617_UNK0 lbl_1_bss_0[22];

#endif
