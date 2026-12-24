#ifndef _REL_M665DLL_M665_H
#define _REL_M665DLL_M665_H

#include "game/actman.h"
#include "game/audio.h"
#include "game/charman.h"
#include "game/data.h"
#include "game/flag.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/hsfex.h"
#include "game/memory.h"
#include "game/mic.h"
#include "game/object.h"
#include "game/pad.h"
#include "game/printfunc.h"
#include "game/process.h"
#include "game/seqman.h"
#include "game/sprite.h"
#include "game/wipe.h"
#include "dolphin.h"
#include "string.h"

#include "datadir_enum.h"

/* no header declares these */
void HuMCListenerCreate(HUMC_CONTEXTID ctxId, HUMC_CONTEXT_CALLBACK cb, u8 flag);
void HuMCListenerKill(void);

/* What the solo player says (lbl_1_bss_0) */
#define M665_WORD_KILLER 0x1
#define M665_WORD_LOW 0x2 /* heard with little confidence */
#define M665_WORD_SHOT 0x100
#define M665_WORD_MISSILE 0x200
#define M665_WORD_LASER 0x400
#define M665_WORD_GUN 0x800
#define M665_WORD_BOMB 0x4000

/* A motion file and its attributes */
typedef struct M665File_s {
    s32 dataNum; /* 0x00 */
    u32 attr; /* 0x04 */
} M665_FILE;

/* The solo player's machine (M665_PLAYER.solo; offsets are the player's) */
typedef struct M665Solo_s {
    float unk14[3]; /* 0x14 */
    s16 motId[7]; /* 0x20: the machine's motions */
    s16 propMdlId[2]; /* 0x2E */
    s16 fireMdlId[2]; /* 0x32 */
    s16 lifeMdlId[6]; /* 0x36 */
    s16 breakMdlId[6]; /* 0x42 */
    s16 damage; /* 0x4E: down at 300 */
    s16 breakNum; /* 0x50 */
    s16 waitTime; /* 0x52 */
    s16 mode; /* 0x54 */
    s16 timer; /* 0x56 */
    s16 attack; /* 0x58: the attack under way, 0 when none */
    s16 comTime; /* 0x5A */
    s32 fxNo; /* 0x5C */
    u8 moveF : 1; /* 0x60 */
    u8 dirF : 1; /* 0x60: 1 = right */
    float speed; /* 0x64 */
    u8 unk68[0x18]; /* 0x68 */
} M665_SOLO;

/* A propeller of a machine, which comes off when it is hit */
typedef struct M665Prop_s {
    s16 mdlId; /* 0x00 */
    s16 mode; /* 0x02: 1 = hit, 2 = falling, 3 = gone */
    s16 time; /* 0x04 */
    HuVecF vel; /* 0x08 */
} M665_PROP;

/* A computer player's way of flying: writes the stick */
typedef void (*M665_COMFUNC)(s16 no, s16 *stkX, s16 *stkY);

/* One of the three in the group (M665_PLAYER.group; offsets are the player's) */
typedef struct M665Group_s {
    HuVecF pos; /* 0x14 */
    s16 unk20[2]; /* 0x20 */
    M665_PROP prop[2]; /* 0x24 */
    s16 objMotId[2]; /* 0x4C */
    s16 hitNum; /* 0x50 */
    s16 time; /* 0x52 */
    s16 shotTime; /* 0x54 */
    s16 unk56; /* 0x56 */
    s16 boxId; /* 0x58: score box */
    s16 lifeGrpId; /* 0x5A: sprites */
    s16 unk5C; /* 0x5C */
    s16 unk5E; /* 0x5E */
    s16 mode; /* 0x60: 1 = flying, 5 = out */
    float velY; /* 0x64 */
    M665_COMFUNC comFunc; /* 0x68 */
    s16 comNo; /* 0x6C */
    s16 comTime; /* 0x6E */
    float comAngle; /* 0x70 */
    s16 unk74; /* 0x74 */
    s16 unk76; /* 0x76 */
    float unk78; /* 0x78 */
    float motSpeed; /* 0x7C */
} M665_GROUP;

/* A player (lbl_1_bss_10) */
typedef struct M665Player_s {
    s16 mdlId; /* 0x00 */
    s16 motId[7]; /* 0x02 */
    s16 objMdlId; /* 0x10: the machine ridden */
    union {
        M665_SOLO solo;
        M665_GROUP group;
    }; /* 0x14 */
    s16 unk80; /* 0x80 */
    s16 playerNo; /* 0x82 */
    s16 groupIdx; /* 0x84 */
    s16 charNo; /* 0x86 */
    s16 grpNo; /* 0x88: 0 = the solo player */
    s16 padNo; /* 0x8A */
    s16 comDif; /* 0x8C: -1 for a human */
} M665_PLAYER;

/* lbl_1_bss_250 */
typedef struct M665Work_s {
    s16 soloNo; /* 0x00 */
    s16 groupNo[3]; /* 0x02 */
    s16 timeNo; /* 0x08: GwMgTime, 0 = day, 1 = night */
    s16 result; /* 0x0A: -1 = draw, 0 = the solo player wins, 1 = the group wins */
    s16 timer; /* 0x0C */
    s16 mode; /* 0x0E */
    s16 baseMoveF; /* 0x10 */
    s16 stageMdlId[4]; /* 0x12 */
    s16 backMdlId; /* 0x1A */
    s32 bgmNo; /* 0x1C */
    float scrollSpeed; /* 0x20 */
} M665_WORK;

/* A pair of shots (lbl_1_bss_2E8.shot) */
typedef struct M665Shot_s {
    s16 mdlId; /* 0x00: right */
    s16 mdlId2; /* 0x02: left */
    s16 dispF; /* 0x04 */
    s16 time; /* 0x06 */
    float scale; /* 0x08 */
    float tpLvl; /* 0x0C */
    HuVecF ofs; /* 0x10 */
    HuVecF vel; /* 0x1C */
} M665_SHOT;

/* A missile */
typedef struct M665Missile_s {
    s16 mdlId; /* 0x00 */
    s16 blastMdlId; /* 0x02 */
    s16 mode; /* 0x04 */
    s16 time; /* 0x06 */
    float speed; /* 0x08 */
    float rotY; /* 0x0C */
} M665_MISSILE;

typedef struct M665Smoke_s {
    s16 mdlId; /* 0x00 */
    s16 dispF; /* 0x02 */
    float scale; /* 0x04 */
    float tpLvl; /* 0x08 */
} M665_SMOKE;

/* A killer, which follows one of the group */
typedef struct M665Killer_s {
    s16 mdlId; /* 0x000 */
    s16 blastMdlId; /* 0x002 */
    M665_SMOKE smoke[32]; /* 0x004 */
    s16 mode; /* 0x184 */
    s16 targetNo; /* 0x186: -1 when none */
    s16 timer; /* 0x188 */
    s16 time; /* 0x18A */
    s16 smokeTime; /* 0x18C */
    s32 fxNo; /* 0x190 */
    float speedX; /* 0x194 */
    float unk198; /* 0x198 */
    float speedY; /* 0x19C */
    float rotY; /* 0x1A0 */
} M665_KILLER;

/* The laser */
typedef struct M665Laser_s {
    s16 mdlId[2]; /* 0x00 */
    float scale; /* 0x04 */
    s16 time; /* 0x08 */
} M665_LASER;

/* A bullet of the gun: flies up, falls and burns */
typedef struct M665Gun_s {
    s16 mdlId; /* 0x00 */
    s16 fireMdlId; /* 0x02 */
    s16 blastMdlId; /* 0x04 */
    s16 mode; /* 0x06 */
    s16 time; /* 0x08 */
    float velY; /* 0x0C */
    float velX; /* 0x10 */
    float scaleY; /* 0x14 */
} M665_GUN;

/* The way from a fire to the next (lbl_1_bss_280) */
typedef struct M665GunLink_s {
    HuVecF dir; /* 0x00 */
    float dist; /* 0x0C */
} M665_GUNLINK;

/* A shot of the group (lbl_1_bss_CA8) */
typedef struct M665GroupShot_s {
    s16 mdlId; /* 0x00 */
    s16 blastMdlId; /* 0x02 */
    s16 no; /* 0x04: the player */
    s16 mode; /* 0x06 */
} M665_GROUPSHOT;

/* A bomb, dropped in the machine's path */
typedef struct M665Bomb_s {
    s16 mdlId; /* 0x00 */
    s16 mode; /* 0x02 */
    HuVecF vel; /* 0x04 */
} M665_BOMB;

/* One of the six objects of the last attack ("itemhook_bane1" to 6) */
typedef struct M665Bane_s {
    s16 mdlId; /* 0x00 */
    s16 mode; /* 0x02: 1 = start */
    s16 time; /* 0x04 */
    HuVecF vel; /* 0x08 */
} M665_BANE;

/* The solo player's attacks (lbl_1_bss_2E8) */
typedef struct M665Attack_s {
    M665_SHOT shot[16]; /* 0x000 */
    s16 shotF; /* 0x280 */
    s16 shotTime; /* 0x282 */
    s32 shotFxNo; /* 0x284 */
    HuVecF shotPos[2]; /* 0x288 */
    M665_MISSILE missile[6]; /* 0x2A0 */
    M665_KILLER killer[3]; /* 0x300 */
    s16 killerNo; /* 0x7EC */
    M665_LASER laser; /* 0x7F0 */
    M665_GUN gun[7]; /* 0x7FC */
    M665_BOMB bomb[10]; /* 0x8A4 */
    s16 bombNum; /* 0x944: bombs to drop */
    s16 bombTimer; /* 0x946 */
    M665_BANE bane[6]; /* 0x948 */
} M665_ATTACK;

/* m665.c */
extern u16 lbl_1_bss_0;
extern s16 lbl_1_bss_2;
extern s16 lbl_1_bss_4;
extern OMOBJMAN *lbl_1_bss_8;

/* stage.c */
extern M665_PLAYER lbl_1_bss_10[4];
extern M665_WORK lbl_1_bss_250;
extern OMOBJ *lbl_1_bss_274;
extern OMOBJ *lbl_1_bss_278;
extern M665_FILE lbl_1_data_68[7];
extern HuVecF lbl_1_data_A0;
extern HuVecF lbl_1_data_AC;
extern GXColor lbl_1_data_B8[2];
extern s32 lbl_1_data_C0[2];
extern s32 lbl_1_data_C8[2];

/* machine.c */
extern M665_GUNLINK lbl_1_bss_280[6];
extern s16 lbl_1_bss_2E4;
extern M665_ATTACK lbl_1_bss_2E8;
extern s32 lbl_1_data_100[7];

/* protos */
/* m665.c */
void ObjectSetup(void);
void fn_1_F0(s16 mode, s16 frameNo);
void fn_1_1A4(s16 mode, s16 frameNo);
void fn_1_200(HUMC_RESPONSE *resp);
void fn_1_33C(s16 mode, s16 frameNo);
void fn_1_37C(s16 mode, s16 frameNo);
void fn_1_400(s16 mode, s16 frameNo);
void fn_1_464(s16 mode, s16 frameNo);
void fn_1_484(s16 mode, s16 frameNo);
void fn_1_488(s16 mode, s16 frameNo);
void fn_1_48C(s16 mode, s16 frameNo);
void fn_1_4D4(void);
void fn_1_778(void);
s16 fn_1_C64(void);

/* stage.c */
void fn_1_E3C(void);
void fn_1_EA8(void);
void fn_1_1028(void);
void fn_1_13B4(OMOBJ *obj);
void fn_1_1470(void);
void fn_1_170C(s16 no, s16 motNo, float shift);
void fn_1_17E0(OMOBJ *obj);
void fn_1_1804(void);

/* machine.c */
void fn_1_1C60(void);
void fn_1_1FFC(void);
void fn_1_2058(s16 motNo, float shift);
void fn_1_20A0(s16 mode);
void fn_1_2158(void);
void fn_1_41C8(void);
void fn_1_4200(void);
u16 fn_1_4538(M665_PLAYER *player);
void fn_1_4768(void);
s16 fn_1_4FA4(HuVecF *pos);
s32 fn_1_50D4(s32 no);
void fn_1_50DC(void);
void fn_1_51F8(void);
void fn_1_53C0(void);
void fn_1_5470(void);
void fn_1_5614(void);
void fn_1_5820(void);
void fn_1_60CC(u16 word);
void fn_1_6188(void);
void fn_1_633C(s16 no);
void fn_1_648C(void);
void fn_1_6DE0(u16 word);
void fn_1_6E8C(void);
s16 fn_1_700C(s16 no);
void fn_1_7214(s16 no);
void fn_1_78AC(s16 no);
void fn_1_7AF4(s16 no);
void fn_1_7BA0(s16 no);
void fn_1_80FC(s16 no);
void fn_1_8378(void);
s16 fn_1_8D54(void);
void fn_1_8DA4(u16 word);
void fn_1_8E90(void);
void fn_1_8FC8(void);

/* machine.c: gun, laser and blades */
void fn_1_9740(u16 word);
void fn_1_98AC(void);
void fn_1_9AE8(void);
s32 fn_1_9BAC(s16 arg0);
void fn_1_9CF0(void);
void fn_1_AC94(u16 word);
void fn_1_AD40(void);
void fn_1_AE24(void);
void fn_1_AFF0(u16 word);
void fn_1_B09C(void);
void fn_1_B1E8(void);
void fn_1_B5C4(u16 word);
s32 fn_1_B66C(HuVecF *arg0);
void fn_1_BFD8(void);
void fn_1_C004(void);
void fn_1_C090(void);
void fn_1_C0E0(void);

/* raider.c */
void fn_1_C40C(void);
void fn_1_C6B8(void);
void fn_1_C778(void);
void fn_1_C838(void);
float fn_1_CA20(HuVecF *arg0, s16 arg1, s16 arg2, s16 arg3);
void fn_1_D25C(void);
s32 fn_1_D32C(M665_PLAYER *arg0);
void fn_1_D3B4(s16 no, s16 *stkX, s16 *stkY);
void fn_1_D3C8(s16 no, s16 *stkX, s16 *stkY);
void fn_1_D620(s16 no, s16 *stkX, s16 *stkY);
void fn_1_DA0C(s16 no, s16 *stkX, s16 *stkY);
void fn_1_DEAC(s16 no, s16 *stkX, s16 *stkY);
void fn_1_E57C(s16 no, s16 *stkX);
void fn_1_E728(s16 no, s16 *stkX, s16 *stkY);
void fn_1_F610(s16 no, s16 *stkX);
void fn_1_F7BC(s16 no, s16 *stkX, s16 *stkY);
void fn_1_1005C(s16 no, s16 *stkX, s16 *stkY);
void fn_1_10394(s16 no, s16 *stkX, s16 *stkY);
void fn_1_109AC(s16 no, s16 *stkX, s16 *stkY);
void fn_1_10CE8(s16 arg0);
void fn_1_10F18(s16 no, s16 *stkX, s16 *stkY);
void fn_1_112C0(s16 arg0);
void fn_1_11920(s16 arg0);
void fn_1_11C04(void);
void fn_1_11D98(s16 arg0, s16 arg1, float farg1);
void fn_1_11DE4(void);
void fn_1_11E4C(void);
s16 fn_1_11E50(void);
void fn_1_11FD0(M665_PLAYER *arg0);
void fn_1_12228(void);
void fn_1_1247C(void);
void fn_1_12720(void);
void fn_1_12948(void);
s16 fn_1_12AD4(HuVecF *arg0);
s16 fn_1_12BF8(HuVecF *arg0);
void fn_1_12E4C(s16 arg0);
void fn_1_12FA0(s16 arg0);
void fn_1_13024(void);
void fn_1_13A44(s16 arg0);

#endif
