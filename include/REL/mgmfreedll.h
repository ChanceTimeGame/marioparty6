#ifndef _REL_MGMFREEDLL_H
#define _REL_MGMFREEDLL_H

#include "game/hu3d.h"
#include "game/window.h"
#include "game/sprite.h"
#include "game/object.h"
#include "game/process.h"
#include "game/animdata.h"

/* Minigame Mode's Free Play. Types follow include/REL/mdminidll.h. */

/* lbl_1_data_50: sprite creation table */
typedef struct MgmFreeSprData_s {
    s16 grpNo; //0x00
    s16 memberNo; //0x02
    s16 animNo; //0x04
    s16 prio; //0x06
    s16 bank; //0x08
    float posX; //0x0C
    float posY; //0x10
    float scaleX; //0x14
    float scaleY; //0x18
    float zRot; //0x1C
} MGMFREE_SPRDATA; //size 0x20

/* lbl_1_bss_580: minigame list, [group][slot] */
typedef struct MgmFreeMgSlot_s {
    s16 mgNo; //0x00 MgDataTbl index, -1 empty
    s16 unlock; //0x02
} MGMFREE_MGSLOT; //size 0x4

/* lbl_1_bss_9A0: per-player setup */
typedef struct MgmFreePlayer_s {
    s16 no; //0x00
    s16 unk2; //0x02
    s16 type; //0x04 GwPlayerConf.type
    s16 comDif; //0x06
    s16 charNo; //0x08
    s16 padNo; //0x0A
} MGMFREE_PLAYER; //size 0xC

/* lbl_1_bss_A8: timed animation slots */
typedef struct MgmFreeAnim_s {
    s16 mode; //0x00
    HuVecF pos[3]; //0x04
    float time; //0x28
    float maxTime; //0x2C
    float start; //0x30
    float end; //0x34
    float active; //0x38
    float unk3C; //0x3C
} MGMFREE_ANIM; //size 0x40

/* .bss (definition order is the reverse of memory order) */
extern HU3D_LIGHTID lbl_1_bss_9E0[2];
extern HUWINID lbl_1_bss_9DC[2];
extern s32 lbl_1_bss_9D8;
extern s16 lbl_1_bss_9D0[4]; /* group, page, cursor x, cursor y */
extern MGMFREE_PLAYER lbl_1_bss_9A0[4];
extern s16 lbl_1_bss_990[8]; /* minigames per group */
extern s16 lbl_1_bss_980[8]; /* unlocked minigames per group */
extern MGMFREE_MGSLOT lbl_1_bss_580[8][32];
extern ANIMDATA *lbl_1_bss_554[11];
extern HUSPR_GROUPID lbl_1_bss_53E[11];
extern HUSPRID lbl_1_bss_518[19];
extern float lbl_1_bss_508[4];
extern float lbl_1_bss_4F8[4];
extern ANIMDATA *lbl_1_bss_4DC[7];
extern u32 lbl_1_bss_4C0[7];
extern HU3D_ANIMID lbl_1_bss_4B0[8];
extern HUSPR_GROUPID lbl_1_bss_4AE;
extern HUSPRID lbl_1_bss_4AA[2];
extern s16 lbl_1_bss_4A8;
extern MGMFREE_ANIM lbl_1_bss_A8[16];
extern float lbl_1_bss_98[4];
extern float lbl_1_bss_94;
extern HUWINID lbl_1_bss_84[8];
extern HUWINID lbl_1_bss_80[2];
extern HUWINID lbl_1_bss_7A[3];
extern HUWINID lbl_1_bss_78;
extern char lbl_1_bss_6E[10];
extern char lbl_1_bss_64[10];
extern s16 lbl_1_bss_4C[12];
extern float lbl_1_bss_48;
extern OMOBJ *lbl_1_bss_44;
extern ANIMDATA *lbl_1_bss_40;
extern s16 lbl_1_bss_3A[3];
extern s16 lbl_1_bss_38;
extern OMOBJ *lbl_1_bss_34;
extern OMOBJ *lbl_1_bss_30;
extern OMOBJ *lbl_1_bss_28[2];
extern OMOBJ *lbl_1_bss_24;
extern OMOBJ *lbl_1_bss_20;
extern OMOBJ *lbl_1_bss_1C;
extern OMOBJ *lbl_1_bss_C[4];
extern OMOBJMAN *lbl_1_bss_8;
extern u32 lbl_1_bss_4;
extern s32 lbl_1_bss_0;

/* .data, HEAD (before PART1) */
extern s16 lbl_1_data_0[8];
extern s32 lbl_1_data_10[11];
extern s16 lbl_1_data_3C[10];
extern MGMFREE_SPRDATA lbl_1_data_50[19];
extern s16 lbl_1_data_2B0[4];
extern s16 lbl_1_data_2B8[4][6][4];
extern s16 lbl_1_data_378[4];
extern s16 lbl_1_data_380[4];
extern s32 lbl_1_data_388;
/* .data, PART1 */
extern s16 lbl_1_data_3AE;
extern s16 lbl_1_data_3CC;
extern s16 lbl_1_data_3CE;
/* lbl_1_data_4DC, _4DE: function-local statics of fn_1_8B78 (part 3) */

/* mgmfree.c functions */
void fn_1_0(HUWINID winId, u32 mess, s16 no);
void fn_1_1A4(void);
void fn_1_624(void);
void fn_1_758(void);
void fn_1_780(void);
void fn_1_8D0(void);
void fn_1_928(s16 winNo);
void fn_1_998(s16 winNo);
void fn_1_A08(s16 winNo, u32 mess, s16 speed);
void fn_1_AC4(s16 winNo);
s16 fn_1_B00(s16 winNo, s16 mode);
void fn_1_BD4(void);
void fn_1_D48(void);
void fn_1_DA4(void);
void fn_1_FB8(void);
void fn_1_FBC(void);
void fn_1_11C0(void);
void fn_1_1218(OMOBJ *obj);
void fn_1_1400(s16 mode);
void fn_1_16B4(s16 layerNo);
void fn_1_171C(void);
void fn_1_1790(void);
void fn_1_1A98(s16 mode);
void fn_1_1C74(OMOBJ *obj);
void fn_1_2590(OMOBJ *obj);
void fn_1_2BF8(void);
void fn_1_2BFC(OMOBJ *obj);
void fn_1_3004(void);
void fn_1_3124(OMOBJ *obj);
void fn_1_32D0(OMOBJ *obj);
void fn_1_3330(OMOBJ *obj);
void fn_1_361C(OMOBJ *obj);
void fn_1_3904(OMOBJ *obj);
void fn_1_39A0(void);
void fn_1_39BC(OMOBJ *obj);
/* part 2 */
void fn_1_3AE8(void);
void fn_1_3BE4(void);
void fn_1_3C14(s16 no);
void fn_1_3C3C(void);
void fn_1_3D08(s16 no);
void fn_1_3EA0(s16 no);
void fn_1_3F20(s16 mode);
void fn_1_41D8(void);
void fn_1_4238(OMOBJ *obj);
void fn_1_4414(OMOBJ *obj);
void fn_1_44D4(OMOBJ *obj);
void fn_1_451C(void);
void fn_1_4860(OMOBJ *obj);
void fn_1_4B58(void);
void fn_1_4ECC(OMOBJ *obj);
void fn_1_514C(void);
void fn_1_51BC(s16 dispOn);
void fn_1_56E4(void);
void fn_1_5750(void);
void fn_1_57BC(void);
void fn_1_5828(void);
void fn_1_5894(OMOBJ *obj);
void fn_1_5E4C(OMOBJ *obj);
void fn_1_5F48(OMOBJ *obj);
void fn_1_65E0(s16 mode);
void fn_1_6848(s16 mode);
void fn_1_6A84(OMOBJ *obj);
void fn_1_6CB0(OMOBJ *obj);
void fn_1_6F48(void);

/* util.c (wt-fa04): retail names in comments */
#define fn_1_E264 MgmFreeCosLerp90
#define fn_1_E35C MgmFreeLerp
#define fn_1_E3A0 MgmFreeSmooth
#define fn_1_E3E8 MgmFreeSinLerp90
#define fn_1_E4D0 MgmFreeSinLerp360
#define fn_1_E5AC MgmFreeSprGrpAttrSet
#define fn_1_E62C MgmFreeSprGrpAttrReset
float MgmFreeCosLerp90(float start, float end, float time, float maxTime);
float MgmFreeLerp(float start, float end, float time, float maxTime);
float MgmFreeSmooth(float cur, float target, float speed);
float MgmFreeSinLerp90(float start, float end, float time, float maxTime);
float MgmFreeSinLerp360(float start, float end, float time, float maxTime);
void MgmFreeSprGrpAttrSet(HUSPR_GROUPID grpId, u32 attr);
void MgmFreeSprGrpAttrReset(HUSPR_GROUPID grpId, u32 attr);

/* mgmfree.c part 3 (wt-fa03) */
void fn_1_717C(void);
void fn_1_7AE8(void);
void ObjectSetup(void);
void fn_1_8658(void);
void fn_1_8ADC(void);
s16 fn_1_8B78(void);
s32 fn_1_A3FC(void);

/* mgmfree.c part 4 (wt-fa04) */
s32 fn_1_AB00(void);
s16 fn_1_B160(void);
s16 fn_1_B278(void);
s16 fn_1_B4E8(void);
s16 fn_1_B75C(void);
void fn_1_C870(s16 flag);
void fn_1_CAD4(s16 *order, s16 flag);
s16 fn_1_D324(void);
s16 fn_1_E0C0(s16 evtNo);

#endif
