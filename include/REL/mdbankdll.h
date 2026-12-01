#ifndef _REL_MDBANKDLL_H
#define _REL_MDBANKDLL_H

#include "game/hu3d.h"
#include "game/window.h"
#include "game/sprite.h"
#include "game/object.h"
#include "game/process.h"
#include "game/animdata.h"

/* @@MDBANK@@ mdbank.c section (ba01) */

/* lbl_1_data_3C: sprite creation table */
typedef struct MdBankSprData_s {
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
} MDBANK_SPRDATA; //size 0x20

/* lbl_1_data_22C[55]: bank items (prizes) */
typedef struct MdBankItem_s {
    s16 type; //0x00
    s16 unk2; //0x02
    s16 flagNo; //0x04 GW_BANK_FLAG
    s16 price; //0x06 stars
    s16 unk8; //0x08
    s16 unkA[5]; //0x0A
    s16 ownF; //0x14
    s16 unk16; //0x16
    u32 nameMes; //0x18
    u32 descMes; //0x1C
} MDBANK_ITEM; //size 0x20

/* lbl_1_bss_1930 */
typedef struct MdBankState_s {
    s16 star; //0x00 bank star count (GWBankStarGet)
    s16 unk2; //0x02
    s16 unk4; //0x04
    s16 unk6; //0x06
} MDBANK_STATE; //size 0x8

typedef struct MdBankCamera_s MDBANK_CAMERA;
typedef void (*MDBANK_CAMERA_FUNC)(OMOBJ *obj, MDBANK_CAMERA *camera);

/* lbl_1_bss_1998 */
struct MdBankCamera_s {
    OMOBJ *obj; //0x00
    HuVecF center; //0x04
    HuVecF centerEnd; //0x10
    HuVecF rot; //0x1C
    HuVecF rotEnd; //0x28
    float zoom; //0x34
    float zoomEnd; //0x38
    MDBANK_CAMERA_FUNC func; //0x3C
    u8 unk40[0x10]; //0x40
}; //size 0x50

/* lbl_1_bss_171C, _175C (guide paths), lbl_1_bss_300[80] (falling stars) */
typedef struct MdBankPath_s {
    s16 mode; //0x00
    float time; //0x04
    float maxTime; //0x08
    HuVecF pos[3]; //0x0C start, mid, end (quadratic Bezier)
    float rotY; //0x30
    u8 unk34[0xC]; //0x34
} MDBANK_PATH; //size 0x40

/* lbl_1_bss_40[6] (part 3: fading glow models) */
typedef struct MdBankGlow_s {
    s32 unk0; //0x00
    float time; //0x04
    float maxTime; //0x08
    u8 unkC[0x34]; //0x0C
} MDBANK_GLOW; //size 0x40

/* lbl_1_bss_179C[10] (parts 2, 3; layout from part 5) */
typedef struct MdBank179C_s {
    s16 modelId; //0x00
    s16 unk2; //0x02
    s16 animModelId[6]; //0x04
    s16 grpId; //0x10 price digits
    s16 sprId[3]; //0x12
    s16 numHideF; //0x18 price hidden (box shrunk away)
} MDBANK_179C; //size 0x1A

/* .bss (definition order is the reverse of memory order). Types of the items only parts
   2-5 use are placeholders sized from the asm: refine them there and report. */
extern MDBANK_CAMERA lbl_1_bss_1998;
extern HU3D_LIGHTID lbl_1_bss_1994[2];
extern HUWINID lbl_1_bss_198C[4];
extern s32 lbl_1_bss_1988;
extern ANIMDATA *lbl_1_bss_1958[12];
extern HUSPR_GROUPID lbl_1_bss_194E[4];
extern HUSPRID lbl_1_bss_1938[11];
extern MDBANK_STATE lbl_1_bss_1930;
extern ANIMDATA *lbl_1_bss_18A0[36];
extern MDBANK_179C lbl_1_bss_179C[10];
extern MDBANK_PATH lbl_1_bss_175C;
extern MDBANK_PATH lbl_1_bss_171C;
extern HuVecF lbl_1_bss_1710;
extern float lbl_1_bss_1700[4];
extern MDBANK_PATH lbl_1_bss_300[80];
extern HuVecF lbl_1_bss_210[20];
extern HuVecF lbl_1_bss_204;
extern s16 lbl_1_bss_200;
extern MDBANK_PATH lbl_1_bss_1C0;
extern MDBANK_GLOW lbl_1_bss_40[6];
extern s16 lbl_1_bss_34[6];
extern u32 lbl_1_bss_30;
extern s32 lbl_1_bss_2C;
extern OMOBJ *lbl_1_bss_24[2];
extern OMOBJ *lbl_1_bss_20;
extern OMOBJ *lbl_1_bss_1C;
extern OMOBJ *lbl_1_bss_18;
extern OMOBJ *lbl_1_bss_14;
extern OMOBJ *lbl_1_bss_10;
extern OMOBJ *lbl_1_bss_C;
extern OMOBJ *lbl_1_bss_8;
extern OMOBJ *lbl_1_bss_4;
extern OMOBJMAN *lbl_1_bss_0;

/* .data */
extern s32 lbl_1_data_0;
extern s32 lbl_1_data_4[12];
extern s16 lbl_1_data_34[4];
extern MDBANK_SPRDATA lbl_1_data_3C[11];
extern s32 lbl_1_data_19C[36];
extern MDBANK_ITEM lbl_1_data_22C[55];
extern s32 lbl_1_data_90C;
extern s16 lbl_1_data_932[2]; /* PART1, after fn_1_0 */
extern s32 lbl_1_data_938[3]; /* PART1, after fn_1_0 */
extern s16 lbl_1_data_964[6]; /* PART1, before fn_1_2D98 */
extern s16 lbl_1_data_970; /* PART1, before fn_1_3788 */
extern s16 lbl_1_data_972;
extern s16 lbl_1_data_974;

/* part 1 */
void fn_1_0(HUWINID winId, u32 mess, s16 no);
void fn_1_1AC(void);
void fn_1_308(void);
void fn_1_3FC(MDBANK_CAMERA *camera, float speed);
void fn_1_46C(OMOBJ *obj, MDBANK_CAMERA *camera);
void fn_1_4B8(OMOBJ *obj);
void fn_1_588(MDBANK_CAMERA_FUNC func);
void fn_1_724(void);
void fn_1_780(void);
void fn_1_8B4(void);
void fn_1_8F0(void);
void fn_1_9A4(void);
void fn_1_9A8(s16 winNo);
void fn_1_A18(s16 winNo);
void fn_1_A88(s16 winNo);
s16 fn_1_AC4(s16 winNo, s16 mode);
void fn_1_B98(s16 winNo, u32 mess, s16 speed);
void fn_1_C54(s16 winNo, u32 mess, s16 insertNo);
void fn_1_CE4(void);
void fn_1_F0C(void);
void fn_1_F68(s16 winNo);
void fn_1_10E4(void);
void fn_1_11A0(void);
s16 fn_1_1200(s16 mode);
void fn_1_12F8(s16 winNo, s32 mess, s16 speed);
void fn_1_1540(s16 winNo, s32 mess, s16 insertNo);
void fn_1_1764(s32 mess);
void fn_1_18E8(void);
void fn_1_1994(void);
void fn_1_1BD0(void);
void fn_1_1BD4(OMOBJ *obj);
void fn_1_1C64(void);
void fn_1_1CD8(OMOBJ *obj);
void fn_1_1D68(void);
void fn_1_1DDC(OMOBJ *obj);
void fn_1_1EE8(void);
void fn_1_1FD8(OMOBJ *obj);
void fn_1_21E4(OMOBJ *obj);
void fn_1_226C(OMOBJ *obj);
void fn_1_2378(void);
void fn_1_2468(OMOBJ *obj);
void fn_1_26B0(OMOBJ *obj);
void fn_1_2750(OMOBJ *obj);
void fn_1_281C(void);
void fn_1_2888(void);
void fn_1_28B4(OMOBJ *obj);
void fn_1_2A50(OMOBJ *obj);
void fn_1_2AA4(OMOBJ *obj);
void fn_1_2B34(OMOBJ *obj);
void fn_1_2C54(OMOBJ *obj);
void fn_1_2CD8(s16 memberNo, HuVecF *pos, float ofsX, float ofsY);
void fn_1_2D70(s16 no);
void fn_1_2D98(s16 no, HuVecF *pos, float ofsX, float ofsY);
void fn_1_2EFC(s16 no);
void fn_1_2F80(void);
void fn_1_304C(void);
void fn_1_3100(HuVecF *pos);
void fn_1_3164(HuVecF *pos);
void fn_1_3280(void);
void fn_1_32C0(OMOBJ *obj);
void fn_1_3468(OMOBJ *obj);
void fn_1_35E0(OMOBJ *obj);
void fn_1_3640(void);
void fn_1_3788(OMOBJ *obj);
void fn_1_3DBC(s16 itemNo, s16 num);
void fn_1_3E30(OMOBJ *obj);
void fn_1_4184(OMOBJ *obj);
/* part 2 */
void fn_1_420C(HUSPR_GROUPID grpId, s32 memberNo, s16 value);
void fn_1_4360(MDBANK_179C *bankObj, MDBANK_ITEM *num);
void fn_1_4730(void);
void fn_1_47AC(s16 no);
void fn_1_48CC(s16 no);
void fn_1_4C64(s16 no);
void fn_1_4C9C(void);
void fn_1_4DFC(s16 no);
void fn_1_520C(s16 no);
void fn_1_53AC(s16 no);
void fn_1_5550(void);
void fn_1_5834(void);
void fn_1_58B8(OMOBJ *obj);
void fn_1_5988(OMOBJ *obj);
void fn_1_5C1C(s16 fast);
void fn_1_5D64(OMOBJ *obj);
void fn_1_61A8(OMOBJ *obj);
void fn_1_6290(HUSPR_GROUPID grpId, s32 memberNo, s16 value);
void fn_1_6600(void);
void fn_1_6668(void);
void fn_1_6684(void);
void fn_1_6810(OMOBJ *obj);
void fn_1_6B0C(void);
void fn_1_6B34(void);
void fn_1_6B64(void);
void fn_1_6BDC(void);
void fn_1_6C6C(void);
void fn_1_6F00(void);
void fn_1_70E4(OMOBJ *obj);
/* part 3 */
void fn_1_7594(OMOBJ *obj);
void fn_1_7990(OMOBJ *obj);
void fn_1_7A20(s16 flag);
void fn_1_7A84(OMOBJ *obj);
void fn_1_7F2C(OMOBJ *obj);
void fn_1_8280(void);
void fn_1_8284(void);
void fn_1_8340(void);
void fn_1_83CC(void);
void fn_1_86C0(void);
void fn_1_92A4(void);
void fn_1_9380(OMOBJ *obj, MDBANK_CAMERA *camera);
s32 fn_1_9464(void);
s32 fn_1_981C(void);
s32 fn_1_9DE8(void);
s16 fn_1_A438(void);
void fn_1_A750(s16 no);
/* part 4 */
s16 fn_1_AA08(void);
/* part 5 */
s16 fn_1_EA98(); /* retail calls it unprototyped; defined (void) */
s32 fn_1_EEB8(s16 no);
s32 fn_1_F7C0(s16 no);
void fn_1_1050C(s16 no);

/* @@EFFECT@@ effect.c section (bb01) */

extern ANIMDATA *lbl_1_bss_19F0[2];
extern HU3D_MODELID lbl_1_bss_19EC;
extern HU3D_MODELID lbl_1_bss_19EA;
extern HU3D_MODELID lbl_1_bss_19E8;
extern s32 lbl_1_data_A20[2];

float fn_1_11064(float start, float end, float time, float maxTime);
void fn_1_1115C(HuVecF *out, float x, float y, float z);
float fn_1_1116C(float start, float end, float time, float maxTime);
float fn_1_111B0(float cur, float target, float speed);
void fn_1_111F8(HuVecF *cur, HuVecF *target, float speed);
float fn_1_11384(float start, float end, float time, float maxTime);
float fn_1_11458(float start, float end, float time, float maxTime);
float fn_1_11540(float start, float end, float time, float maxTime);
float fn_1_1161C(float a, float b, float c, float t);
void fn_1_11678(HuVecF *out, float t, HuVecF *a, HuVecF *b, HuVecF *c);
void fn_1_11880(HUSPR_GROUPID grpId, u32 attr);
void fn_1_11900(HUSPR_GROUPID grpId, u32 attr);
void fn_1_11980(float x, float y, float z);
void fn_1_119C4(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx);
void fn_1_12120(void);
void fn_1_12204(void);
void fn_1_12230(HuVecF *pos, GXColor *color, float maxTime, float scale);
void fn_1_12354(float maxTime, float speed, HuVecF *pos, GXColor *color);
void fn_1_124F4(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx);
void fn_1_12984(void);
void fn_1_12A68(void);
void fn_1_12A94(float x, float y, float z);
void fn_1_12AE8(s16 time);
void fn_1_12B60(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx);
void fn_1_12D98(void);
void fn_1_12E7C(void);
void fn_1_12EA8(void);
void fn_1_1317C(void);
void fn_1_131C8(HuVecF *pos);
void fn_1_13598(HuVecF *pos);
void fn_1_13764(s16 time);


/* @@END@@ */

#endif
