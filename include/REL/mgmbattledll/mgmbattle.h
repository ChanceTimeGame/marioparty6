#ifndef _REL_MGMBATTLEDLL_H
#define _REL_MGMBATTLEDLL_H

#include "game/hu3d.h"
#include "game/window.h"
#include "game/sprite.h"
#include "game/object.h"
#include "game/process.h"
#include "game/animdata.h"
#include "game/mgdata.h"

/* Minigame Mode's team battle ("katinuki", first to win 3, 5 or 7):
   retail files movie.c, window.c, stage.c, player.c and main.c */

#define BATTLE_ITEM_MAX 10

/* window.c: lbl_1_bss_A8 and lbl_1_bss_D8 */
typedef struct BattleWin_s {
    HUWINID winId; //0x00
    float w; //0x04
    float h; //0x08
} BATTLE_WIN; //size 0xC

/* The voice of a line in a message */
typedef struct BattleWinSe_s {
    u32 mess; //0x00
    s16 c; //0x04
    s32 seId; //0x08
} BATTLE_WINSE; //size 0xC

/* stage.c: lbl_1_bss_3D4->data, the host */
typedef struct BattleHost_s {
    HuVecF pos; //0x00
    HuVecF targetPos; //0x0C
} BATTLE_HOST; //size 0x18

/* stage.c: a vertex of an item's model */
typedef struct BattleVtx_s {
    HuVecF pos; //0x00
    float weight; //0x0C its height, 0 to 1
} BATTLE_VTX; //size 0x10

/* stage.c: lbl_1_bss_2AC, the twist of an item's model */
typedef struct BattleItemTwist_s {
    s16 onF; //0x00
    float time; //0x04
    float maxTime; //0x08
    BATTLE_VTX *vtx; //0x0C
} BATTLE_ITEM_TWIST; //size 0x10

/* stage.c: lbl_1_bss_290->data, the confetti */
typedef struct BattleConfetti_s {
    s16 time; //0x00
    HuVecF vel; //0x04
    float rot; //0x10
} BATTLE_CONFETTI; //size 0x14

/* player.c: lbl_1_bss_4D4 */
typedef struct BattlePlayer_s {
    s16 unk0; //0x00
    s16 charNo; //0x02
    s16 padNo; //0x04
    s16 grpNo; //0x06
    s32 type; //0x08
    s16 comDif; //0x0C
    s16 mode; //0x0E
    HU3D_MODELID modelId; //0x10
    HU3D_MOTIONID motId[12]; //0x12
    s16 motNo; //0x2A index into lbl_1_data_4F8, -1 none
    HuVecF pos; //0x2C
    HuVecF rot; //0x38
    float height; //0x44
    HuVecF targetPos; //0x48
    HuVecF vel; //0x54
    s16 time; //0x60
} BATTLE_PLAYER; //size 0x64

/* player.c: lbl_1_data_4F8 */
typedef struct BattleMotion_s {
    s16 motNo; //0x00
    float shiftTime; //0x04
    u32 attr; //0x08
    BOOL voiceF; //0x0C
} BATTLE_MOTION; //size 0x10

/* movie.c: the monitor showing a minigame's picture or movie */
extern s16 lbl_1_bss_0;
extern u8 lbl_1_bss_2[128];
extern ANIMDATA *lbl_1_bss_84;
extern s16 lbl_1_bss_88;
extern ANIMDATA **lbl_1_bss_8C;
extern MG_DATA *lbl_1_bss_90;
extern void *lbl_1_bss_94;
extern ANIMDATA *lbl_1_bss_98;
extern ANIMDATA *lbl_1_bss_9C;
extern s16 lbl_1_bss_A0;
extern HUSPR_GROUPID lbl_1_bss_A2;
extern HU3D_MODELID lbl_1_bss_A4;
HU3D_MODELID fn_1_0(s16 mgNo, s16 time, HuVecF *pos);
void fn_1_2A4(s16 num, u8 *mgList);
void fn_1_43C(void);
void fn_1_4F8(void);
void fn_1_5E0(s16 mgNo, s16 time);
void fn_1_6F4(void);
void fn_1_7F0(void);
void fn_1_824(void);
void fn_1_854(s16 layerNo);
void fn_1_898(HU3D_MODEL *model, Mtx *mtx);

/* window.c */
extern BATTLE_WIN lbl_1_bss_A8[4]; /* the players' names */
extern BATTLE_WIN lbl_1_bss_D8[3]; /* message, key help above it, key help */
extern s32 lbl_1_data_0[14]; /* the characters' names */
extern BATTLE_WINSE lbl_1_data_38[38];
extern s16 lbl_1_data_200;
void fn_1_E9C(void);
void fn_1_12A8(void);
void fn_1_1334(void);
void fn_1_13E8(void);
void fn_1_1408(s16 no); /* opens message no's windows */
void fn_1_1528(s16 no); /* closes them */
s16 fn_1_1648(s16 no); /* shows message no; the choice, else 0 */
void fn_1_2F10(s16 no, s16 playerNo);
void fn_1_2FA0(s16 no, HuVecF pos);
void fn_1_3018(void);
void fn_1_3070(HUWINID winId, u32 mess, s16 c);
void fn_1_314C(s16 pan);

/* stage.c: the stage, the host, the hooks that lift the players, the
   items, the plane, the airship and the confetti */
extern HuVecF lbl_1_bss_100[20];
extern float lbl_1_bss_1F0[20];
extern HU3D_MODELID lbl_1_bss_240[20];
extern s16 lbl_1_bss_268[20];
extern OMOBJ *lbl_1_bss_290;
extern HuVecF lbl_1_bss_294;
extern OMOBJ *lbl_1_bss_2A0;
extern HU3D_PARMANID lbl_1_bss_2A4;
extern OMOBJ *lbl_1_bss_2A8;
extern BATTLE_ITEM_TWIST lbl_1_bss_2AC[BATTLE_ITEM_MAX];
extern s16 lbl_1_bss_34C[4];
extern OMOBJ *lbl_1_bss_354[4];
extern OMOBJ *lbl_1_bss_364[4];
extern HuVecF lbl_1_bss_374[4];
extern HuVecF lbl_1_bss_3A4[4];
extern OMOBJ *lbl_1_bss_3D4;
extern s16 lbl_1_bss_3D8;
extern OMOBJ *lbl_1_bss_3DC;
extern HU3D_MODELID lbl_1_bss_3E0;
void fn_1_317C(void);
void fn_1_35A0(void);
void fn_1_35CC(void);
void fn_1_35EC(void);
void fn_1_3840(void);
s32 fn_1_394C(void);
void fn_1_3974(void);
BOOL fn_1_3A80(void);
void fn_1_3B78(HuVecF *pos);
void fn_1_3BB4(void);
void fn_1_3C34(OMOBJ *obj);
void fn_1_409C(void);
void fn_1_40A0(void);
void fn_1_44E0(void);
void fn_1_4548(u16 onF);
void fn_1_45BC(void);
s16 fn_1_45D4(void);
void fn_1_45E4(OMOBJ *obj);
void fn_1_5510(void);
void fn_1_578C(void);
void fn_1_5808(s16 playerNo, HU3D_MODELID modelId);
s16 fn_1_5DA8(s16 playerNo);
s16 fn_1_5E24(void);
void fn_1_5EAC(OMOBJ *obj);
float fn_1_6380(float start, float end, float time, float maxTime);
float fn_1_6468(float start, float end, float time, float maxTime);
void fn_1_653C(OMOBJ *obj);
void fn_1_6718(OMOBJ *obj);
void fn_1_6C48(void);
void fn_1_71AC(s16 no, HuVecF pos);
void fn_1_72E4(s16 no, HuVecF *pos, float *radius);
void fn_1_734C(s16 no);
void fn_1_7370(s16 no);
s16 fn_1_7394(s16 no);
void fn_1_73B8(OMOBJ *obj);
void fn_1_7870(void);
void fn_1_7AF0(void);
void fn_1_7C38(OMOBJ *obj);
void fn_1_7F94(void);
void fn_1_8244(void);
void fn_1_8428(void);
void fn_1_8558(OMOBJ *obj);
void fn_1_88D8(OMOBJ *obj);
void fn_1_9808(void);
void fn_1_9E10(HuVecF pos);
void fn_1_A0C0(HuVecF pos);
void fn_1_A0E4(OMOBJ *obj);

/* player.c */
extern HU3D_MODELID lbl_1_bss_3E8;
extern HUSPR_GROUPID lbl_1_bss_42A;
extern HUSPR_GROUPID lbl_1_bss_43A;
extern HU3D_MODELID lbl_1_bss_43C[4];
extern HUSPR_GROUPID lbl_1_bss_446;
extern HU3D_MODELID lbl_1_bss_468[4];
extern HUSPR_GROUPID lbl_1_bss_476;
extern HUSPR_GROUPID lbl_1_bss_484;
extern HUSPR_GROUPID lbl_1_bss_492;
extern BATTLE_PLAYER lbl_1_bss_4D4[4];
extern HuVecF lbl_1_data_428[3][4];
extern HuVecF lbl_1_data_4B8[4];
extern s16 lbl_1_data_4F0[4];
extern BATTLE_MOTION lbl_1_data_4F8[14];
extern HuVecF lbl_1_data_6A8;
extern HuVecF lbl_1_data_6B4;
extern HuVecF lbl_1_data_6D8;
extern HuVecF lbl_1_data_6E4[3][4];
extern HuVecF lbl_1_data_774[2][4];
extern HuVecF lbl_1_data_7D4[2][4];
extern HuVecF lbl_1_data_834[2];
extern HuVecF lbl_1_data_84C[2][4];
void fn_1_AB04(s16 playerNo, s16 motNo);
float fn_1_AD8C(s16 playerNo); /* its height */
void fn_1_ADA8(void);
void fn_1_B414(void);
float fn_1_B85C(void);
float fn_1_B8E0(void);
s16 fn_1_B964(void);
s16 fn_1_B9E8(void);
s16 fn_1_BA94(s16 playerNo);
s16 fn_1_BAEC(s16 playerNo);
s16 fn_1_BB40(s16 playerNo); /* its COM flag */
s16 fn_1_BB60(s16 playerNo); /* its pad */
void fn_1_BB7C(void);
s16 fn_1_BC74(s16 playerNo);
s16 fn_1_CA1C(s16 playerNo, s16 state);
s16 fn_1_E770(s16 playerNo, s16 state);
s16 fn_1_EE48(s16 playerNo);
void fn_1_F464(void);
s16 fn_1_FA3C(s16 playerNo);
s16 fn_1_107F0(void);
s16 fn_1_11020(s16 playerNo);
s16 fn_1_11898(s16 playerNo);
void fn_1_124FC(void);
void fn_1_12544(s16 grpId, s16 no, float *x, float *y);
void fn_1_125A0(void);
void fn_1_139BC(void);
void fn_1_13AAC(void);
void fn_1_148BC(void);
s16 fn_1_156CC(void);
void fn_1_169FC(void);
void fn_1_174FC(void);
void fn_1_175A0(void);
void fn_1_17740(void);
s16 fn_1_17A74(void);
void fn_1_17E40(void);
s16 fn_1_18434(void);
void fn_1_18508(void);
void fn_1_1899C(void);
void fn_1_19080(void);

/* main.c */
extern s16 lbl_1_bss_668;
extern s16 lbl_1_bss_66A;
extern float lbl_1_bss_66C;
extern s16 lbl_1_bss_670;
extern s16 lbl_1_bss_672; /* the main state */
extern OMOBJMAN *lbl_1_bss_674;
extern OMOBJ *lbl_1_bss_678;
/* sound numbers */
extern s32 lbl_1_data_8D8;
extern s32 lbl_1_data_8DC;
extern s32 lbl_1_data_8E0;
extern s32 lbl_1_data_8E4;
extern s32 lbl_1_data_8E8;
extern s32 lbl_1_data_8EC[4];
extern s32 lbl_1_data_8FC[4];
extern HuVecF lbl_1_data_938;
extern HuVecF lbl_1_data_944;
void ObjectSetup(void);
void fn_1_1A498(void);
void fn_1_1A738(void);
s32 fn_1_1AF5C(HuVecF *src, HuVecF *dst);
void fn_1_1B0AC(float rotX, float rotY, float rotZ, HuVecF src, HuVecF *dst);
double fn_1_1B16C(HuVecF a, HuVecF b);
s16 fn_1_1B324(void);
void fn_1_1B358(void);
void fn_1_1B380(void);
void fn_1_1B394(s16 jumpF);
void fn_1_1B3A4(OMOBJ *obj);
void fn_1_1B470(void);
void fn_1_1B51C(void);
void fn_1_1B95C(void);
void fn_1_1BE28(void);
void fn_1_1C2B8(OMOBJ *obj);

#endif
