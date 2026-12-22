#ifndef _REL_M679DLL_M679_H
#define _REL_M679DLL_M679_H

#include "game/actman.h"
#include "game/audio.h"
#include "game/charman.h"
#include "game/data.h"
#include "game/esprite.h"
#include "game/frand.h"
#include "game/gamemes.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/memory.h"
#include "game/mgscore.h"
#include "game/mgtimer.h"
#include "game/object.h"
#include "game/pad.h"
#include "game/seqman.h"
#include "game/sprite.h"
#include "game/window.h"
#include "game/wipe.h"
#include "string.h"
#include "stdio.h"
#include "dolphin.h"

#include "datadir_enum.h"
#include "messdir_enum.h"

#define M679_STAGE_MAX 5
#define M679_BLOCK_SIZE 300.0f /* one maze block, in world units */
#define M679_BLOCK(pos) ((s32)((pos) / M679_BLOCK_SIZE))
#define M679_BLOCKPOS(no) (150.0f + M679_BLOCK_SIZE * (no))
#define M679_GRID_W 16 /* blocks per row of M679_STAGE.cell */
#define M679_MAP_PITCH 0x20 /* bytes per row of the digging map */
#define M679_WALL_MAX 100
#define M679_POSBUF_MAX 200
#define M679_CANDBUF_MAX 512
#define M679_HISTORY_MAX 128

/* A wall's kind in M679_CELL */
#define M679_WALL_NONE 0
#define M679_WALL_NORMAL 1
#define M679_WALL_OUTER 2
#define M679_WALL_ALT 3

/* A block (or digging map) coordinate */
typedef struct M679Point_s {
    s16 x;
    s16 z;
} M679_POINT;

/* The four walls of a block: -Z, +Z, -X, +X */
typedef struct M679Cell_s {
    u8 wall[4];
} M679_CELL;

/* One floor of the maze (lbl_1_bss_68B4) */
typedef struct M679Stage_s {
    s16 unk0; /* 0x00 */
    s16 mdlId; /* 0x02 */
    s16 colMdlId; /* 0x04 */
    u8 size; /* 0x06: blocks per side */
    M679_CELL cell[M679_GRID_W * M679_GRID_W]; /* 0x07 */
    M679_POINT view; /* 0x408: block the walls are drawn around */
    M679_POINT goal; /* 0x40C */
    M679_POINT start; /* 0x410 */
    M679_POINT npc; /* 0x414 */
} M679_STAGE; /* 0x418 */

/* Pool of linked wall models */
typedef struct M679WallPool_s {
    s32 num; /* 0x00 */
    s16 stack[M679_WALL_MAX]; /* 0x04 */
    s16 mdlId[120]; /* 0xCC: the first M679_WALL_MAX are used */
} M679_WALLPOOL; /* 0x1BC */

/* The two shapes of a wall set */
typedef struct M679WallMdl_s {
    s16 sideMdlId; /* 0x00: along Z */
    s16 frontMdlId; /* 0x02: along X */
} M679_WALLMDL;

/* The walls around a player (indices as M679_CELL) */
typedef struct M679NearWall_s {
    s16 mdlId[4];
} M679_NEARWALL;

typedef struct M679Model_s {
    s16 mdlId;
    s16 motId;
} M679_MODEL;

/* Opening and result demo (lbl_1_bss_686C) */
typedef struct M679Demo_s {
    s16 step; /* 0x00 */
    s16 mdlId; /* 0x02 */
    s16 motId[2]; /* 0x04 */
    s16 mdlId2; /* 0x08 */
    s16 mdlId3; /* 0x0A */
    s16 motId2; /* 0x0C */
    s16 winId; /* 0x0E */
    s32 wipeF; /* 0x10 */
    s32 seNo; /* 0x14 */
    s32 seId[10]; /* 0x18 */
    s16 seIdx; /* 0x40 */
    s16 winStat; /* 0x42 */
    s32 startF; /* 0x44 */
} M679_DEMO; /* 0x48 */

/* The player's state (lbl_1_bss_7E6C) */
typedef struct M679Game_s {
    s16 playerNo; /* 0x00 */
    s16 mdlId; /* 0x02 */
    s16 charNo; /* 0x04 */
    s16 padNo; /* 0x06 */
    s16 motId[16]; /* 0x08 */
    MGPLAYER *player; /* 0x28 */
    s16 timer; /* 0x2C */
    f32 shiftTime; /* 0x30 */
    f32 shadowTPLvl; /* 0x34 */
    s32 clearF; /* 0x38 */
    s32 moveF; /* 0x3C */
    s32 unk40; /* 0x40 */
    s32 unk44; /* 0x44 */
    s16 stageNo; /* 0x48 */
    s16 npcNum; /* 0x4A */
    s32 getF[M679_STAGE_MAX]; /* 0x4C */
    s16 result; /* 0x60 */
    s16 unk62; /* 0x62 */
    s16 unk64; /* 0x64 */
} M679_GAME; /* 0x68 */

/* One floor's NPC (lbl_1_bss_7D2C, obj->data) */
typedef struct M679Npc_s {
    s16 no; /* 0x00 */
    s16 mdlId; /* 0x02 */
    s16 motId[4]; /* 0x04 */
    s16 espId; /* 0x0C */
    s16 stageNo; /* 0x0E */
    s16 orderNo; /* 0x10 */
    s32 state; /* 0x14 */
    s16 timer; /* 0x18 */
    s16 unk1A; /* 0x1A */
    M679_GAME *target; /* 0x1C */
    s16 targetNo; /* 0x20 */
    s16 targetMdlId; /* 0x22 */
    s16 unk24; /* 0x24 */
    s32 avoidF; /* 0x28 */
    s16 cellX; /* 0x2C */
    s16 cellZ; /* 0x2E */
    HuVecF avoidPos; /* 0x30 */
    s16 historyNo; /* 0x3C */
} M679_NPC; /* 0x40 */

/* Timer display (lbl_1_bss_6160) */
typedef struct M679Timer_s {
    s16 boxId; /* 0x00 */
    s16 time; /* 0x02 */
    s32 onF; /* 0x04 */
    s16 blinkMax; /* 0x08 */
    s16 blinkTime; /* 0x0A */
    s16 blinkSpeed; /* 0x0C */
    s16 blinkCol; /* 0x0E */
    s32 blinkDir; /* 0x10 */
    MGSCORE *score[2]; /* 0x14: minutes, seconds */
} M679_TIMER; /* 0x1C */

/* One frame of a character's trail (lbl_1_bss_E4) */
typedef struct M679History_s {
    HuVecF pos; /* 0x00 */
    HuVecF rot; /* 0x0C */
    M679_POINT cell; /* 0x18 */
    s32 unk1C; /* 0x1C */
} M679_HISTORY; /* 0x20 */

extern OMOBJMAN *lbl_1_bss_0;
extern M679_POINT *lbl_1_bss_8;
extern M679_POINT *lbl_1_bss_C;
extern s32 lbl_1_bss_10;
extern s32 lbl_1_bss_14;
extern float lbl_1_bss_18;
extern s16 lbl_1_bss_1C;
extern char lbl_1_bss_5E[0x40];
extern char lbl_1_bss_9E[0x40];
extern s16 lbl_1_bss_DE;
extern s16 lbl_1_bss_E0;
extern s16 lbl_1_bss_E2;
extern M679_HISTORY lbl_1_bss_E4[6][M679_HISTORY_MAX];
extern s32 lbl_1_bss_60E4;
extern s32 lbl_1_bss_60E8;
extern M679_MODEL lbl_1_bss_60EC[5];
extern M679_MODEL lbl_1_bss_6100[5];
extern M679_NEARWALL lbl_1_bss_6114[6];
extern M679_WALLMDL lbl_1_bss_6148[6];
extern M679_TIMER lbl_1_bss_6160;
extern M679_WALLPOOL lbl_1_bss_617C;
extern M679_WALLPOOL lbl_1_bss_6338;
extern M679_WALLPOOL lbl_1_bss_64F4;
extern M679_WALLPOOL lbl_1_bss_66B0;
extern M679_DEMO lbl_1_bss_686C;
extern M679_STAGE lbl_1_bss_68B4[M679_STAGE_MAX];
extern M679_NPC lbl_1_bss_7D2C[M679_STAGE_MAX];
extern M679_GAME lbl_1_bss_7E6C;

extern MGSEQ_PARAM lbl_1_data_4;
extern unsigned int lbl_1_data_30[17];
extern unsigned int lbl_1_data_74[M679_STAGE_MAX][4];
extern s32 lbl_1_data_C4;
extern s32 lbl_1_data_C8;
extern s32 lbl_1_data_CC;
extern s32 lbl_1_data_D0;
extern u32 lbl_1_data_D4[14];
extern u32 lbl_1_data_10C[16];

int rand8(void);
int abs(int x);

void ObjectSetup(void);

OMOBJMAN *fn_1_A0(void);
void fn_1_B0(s16 mode, s16 frameNo);
void fn_1_D0(s16 mode, s16 frameNo);
void fn_1_F4(s16 mode, s16 frameNo);
void fn_1_F8(s16 mode, s16 frameNo);
void fn_1_134(s16 mode, s16 frameNo);
void fn_1_154(s16 mode, s16 frameNo);
void fn_1_158(s16 mode, s16 frameNo);
void fn_1_15C(s16 mode, s16 frameNo);
void fn_1_160(s16 mode, s16 frameNo);
void fn_1_1A0(HuVecF *pos, M679_CELL *cell);
void fn_1_250(s32 x, s32 z, M679_CELL *cell);
s16 fn_1_2A0(s16 stageNo);
s16 fn_1_2EC(M679_WALLPOOL *pool);
void fn_1_354(M679_WALLPOOL *pool, s16 mdlId);
s16 fn_1_374(void);
s16 fn_1_3FC(void);
void fn_1_484(s16 mdlId);
void fn_1_4C4(s16 mdlId);
s16 fn_1_504(void);
s16 fn_1_58C(void);
void fn_1_614(s16 mdlId);
void fn_1_654(s16 mdlId);
void fn_1_694(M679_WALLPOOL *pool);
void fn_1_6E4(void);
void fn_1_77C(void);
void fn_1_7B8(void);
void fn_1_7FC(M679_POINT *pos);
void fn_1_860(M679_POINT *pos);
void fn_1_8C4(void);
void fn_1_95C(void);
void fn_1_998(void);
void fn_1_9DC(M679_POINT *pos);
void fn_1_AD4(M679_POINT *pos);
void fn_1_B38(void);
void fn_1_B78(OMOBJ *obj);
void fn_1_E1C(OMOBJ *obj);
void fn_1_11FC(OMOBJ *obj);
void fn_1_1220(OMOBJ *obj);
void fn_1_1434(void);
void fn_1_17E0(OMOBJ *obj);
s32 fn_1_1AE0(void);
s32 fn_1_1AE8(u8 *map, s16 x, s16 z, s16 w, s16 h, s32 dir);
s32 fn_1_1BF0(u8 *map, s32 dir, s16 x, s16 z, s16 stageNo);
void fn_1_2D7C(void);
void fn_1_3B38(void);
void fn_1_3B78(void);
void fn_1_3DD8(s16 layerNo);
void fn_1_3FA4(OMOBJ *obj);
void fn_1_4AA4(OMOBJ *obj);
void fn_1_4AC8(OMOBJ *obj);
void fn_1_50D4(s32 stageNo);
void fn_1_5930(s32 no, HuVecF *pos);
s32 fn_1_5DF0(MGACTOR *actor, HuVecF *pos);
void fn_1_61E8(void);
void fn_1_64DC(HuVecF *pos);
void fn_1_6568(void);
void fn_1_65D4(void);
void fn_1_6640(void);
void fn_1_6680(OMOBJ *obj);
void fn_1_67BC(OMOBJ *obj);
void fn_1_67E0(OMOBJ *obj);

void fn_1_6BD0(MGACTOR *actor);
s32 fn_1_6E48(void);
void fn_1_6E50(OMOBJ *obj);
void fn_1_6EB4(OMOBJ *obj);
void fn_1_70EC(OMOBJ *obj);
void fn_1_7270(OMOBJ *obj);
void fn_1_732C(OMOBJ *obj);
void fn_1_742C(OMOBJ *obj);
void fn_1_74EC(OMOBJ *obj);
s32 fn_1_7798(void);
s32 fn_1_7AF4(s32 no, HuVecF *pos, HuVecF *rot);
void fn_1_7D94(void);
void fn_1_7E38(OMOBJ *obj);
void fn_1_8DC8(OMOBJ *obj);
void fn_1_9430(OMOBJ *obj);
void fn_1_95A4(void);
void fn_1_96F4(s32 no, HuVecF *pos);
s32 fn_1_97CC(s32 no, M679_POINT *cell, HuVecF *pos);
void fn_1_9AA0(M679_NPC *npc, s16 motNo, u32 attr);
float fn_1_9B04(M679_NPC *npc);
s32 fn_1_9C18(HuVecF *in, HuVecF *out);
s32 fn_1_9D70(M679_NPC *npc, HuVecF *target, float speed, float radius);
void fn_1_A09C(OMOBJ *obj);
void fn_1_AB08(OMOBJ *obj);
s32 fn_1_AB9C(s32 x, s32 z);
s32 fn_1_AD40(s32 no);
void fn_1_B1F8(M679_NPC *npc);
void fn_1_C100(M679_NPC *npc);
void fn_1_C7C4(OMOBJ *obj);
void fn_1_C89C(OMOBJ *obj);
void fn_1_C8C0(OMOBJ *obj);
void fn_1_CDD0(void);
void fn_1_D0B0(void);
void fn_1_D144(void);
void fn_1_D37C(OMOBJ *obj);
void fn_1_D6A0(void);
void fn_1_D6B4(void);
s32 fn_1_D6C8(void);
void fn_1_D700(void);
void fn_1_D750(void);
void fn_1_D7A0(void);
void fn_1_D7E0(void);
s32 fn_1_D820(void);
s32 fn_1_D830(void);

#endif
