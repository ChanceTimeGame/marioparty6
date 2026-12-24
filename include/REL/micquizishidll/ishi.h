#ifndef _REL_ISHI_H
#define _REL_ISHI_H

#include "REL/micquiz/micquiz.h"
#include "game/charman.h"

#define ISHI_CHAR_MAX 10
#define ISHI_NPC_MAX 6
#define ISHI_PANEL_MAX 20

/* A ball of the comparison quiz (OMOBJ data) */
typedef struct IshiBall_s {
    HuVecF pos; //0x00
    HuVecF posStart; //0x0C
    HuVecF target; //0x18
    HuVecF vel; //0x24
    float speed; //0x30
    float angle; //0x34
    s32 timer; //0x38
    HuVecF rot; //0x3C
    HuVecF scale; //0x48
    s32 side; //0x54
    s32 type; //0x58
    s32 no; //0x5C
    s32 mode; //0x60
    HU3D_MODELID modelId; //0x64
    s32 moveF; //0x68
} ISHI_BALL;

/* The character behind the panels (OMOBJ data) */
typedef struct IshiChar_s {
    s32 unk0; //0x00
    s32 charNo; //0x04
    s32 unk8; //0x08
    s32 unkC; //0x0C
    HU3D_MODELID modelId; //0x10
    HU3D_MOTIONID motId[3]; //0x12
    HuVecF pos; //0x18
} ISHI_CHAR;

/* A strip of the picture that the panel quiz mixes up */
typedef struct IshiPanel_s {
    s32 no; //0x00
    s32 pairNo; //0x04 the panel it changed places with, -1: none
    s32 usedF; //0x08
} ISHI_PANEL;

void fn_1_239D4(OMOBJ *obj);
void fn_1_23E44(OMOBJ *obj);
void fn_1_24248(HuVecF *pos, HuVecF *vel, s32 side, float radius, float bounce);
void fn_1_245FC(OMOBJ *obj, HuVecF *pos, HuVecF *vel, s32 side, float radius, float speed);
void fn_1_24A68(OMOBJ *obj, HuVecF *pos, s32 side, s32 no);
void fn_1_24F40(u8 left, u8 right);
s32 fn_1_259E8(HuVecF *posA, HuVecF *posB, float radiusA, float radiusB);
HU3D_MODELID fn_1_26168(ANIMDATA *anim, s32 type, s32 no);
void fn_1_262D4(s32 no, s32 type);
void fn_1_26438(float x, float y, float z, s32 no, float rotZ);
void fn_1_26558(HU3D_MODEL *modelP, HU3D_PARTICLE *particleP, Mtx mtx);
void fn_1_27740(OMOBJ *obj);
void fn_1_278F4(OMOBJ *obj);
void fn_1_27AA8(OMOBJ *obj);
void fn_1_27C08(OMOBJ *obj);
void fn_1_28364(s16 x, s16 y, s32 w, s32 h, s32 format, void *buf);
void fn_1_283E4(s32 *no1, s32 *no2);
void fn_1_291E4(s32 *no1, s32 *no2);
s32 fn_1_29294(void);
void fn_1_29300(HU3D_MODELID modelId);
void fn_1_2AF08(s16 x, s16 y, s32 w, s32 h, s32 format, void *buf);
void fn_1_2BD60(HU3D_MODELID modelId);
void fn_1_2BDE0(HU3D_MODELID modelId, float r, float g, float b);
s32 fn_1_2E240(s32 itemNo);
s32 fn_1_2E29C(s32 itemNo);
void fn_1_2EC80(HU3D_MODELID modelId);
void fn_1_2F7F8(s32 no);
void fn_1_3066C(s32 dispF, s32 dir);
void fn_1_30FD8(s32 dir);
void fn_1_31548(s32 no);
void fn_1_31C50(s32 no, s32 motNo, float time, u32 attr);
void fn_1_31D20(s32 no, s32 motNo, float time, u32 attr);
void fn_1_31FA0(s32 no);
s32 fn_1_3232C(void);
void fn_1_2D18(HU3D_MODELID modelId, char *name, HuVecF *pos);
void fn_1_2D70(HU3D_MODELID modelId, char *name, Mtx mtx);
void fn_1_229E0(void);
void fn_1_23878(void);
void fn_1_24B40(void);
void fn_1_24FA4(void);
void fn_1_252CC(void);
void fn_1_25368(void);
void fn_1_25404(void);
s32 fn_1_2548C(void);
void fn_1_25524(void);
void fn_1_255E8(void);
void fn_1_2560C(void);
void fn_1_25A90(void);
void fn_1_25DF4(void);
void fn_1_26810(void);
void fn_1_27C7C(void);
void fn_1_27CA0(void);
void fn_1_280E8(void);
void fn_1_281AC(s16 layerNo);
void fn_1_28288(s16 layerNo);
void fn_1_284F0(void);
void fn_1_28C98(void);
void fn_1_29380(void);
void fn_1_294F4(void);
void fn_1_29A0C(void);
void fn_1_29B20(void);
void fn_1_2A164(void);
void fn_1_2ADF8(void);
void fn_1_2AEBC(s16 layerNo);
void fn_1_2AF88(void);
void fn_1_2B26C(void);
void fn_1_2B290(void);
void fn_1_2BEF8(void);
void fn_1_2C624(void);
void fn_1_2CE80(void);
void fn_1_2CEA4(void);
void fn_1_2DA80(void);
void fn_1_2E074(void);
void fn_1_2E138(void);
void fn_1_2E2EC(void);
void fn_1_2E85C(void);
void fn_1_2E89C(void);
void fn_1_2EDB4(void);
void fn_1_2F2B8(void);
void fn_1_2F368(void);
void fn_1_2F3E4(void);
void fn_1_2F57C(void);
void fn_1_2F83C(void);
void fn_1_2F890(void);
void fn_1_2FFA4(void);
void fn_1_301DC(void);
void fn_1_302A0(void);
void fn_1_31430(void);
void fn_1_31904(void);
void fn_1_31AA0(void);
void fn_1_31DF0(void);
void fn_1_31F4C(void);
void fn_1_32470(void);
void fn_1_3250C(void);
void fn_1_325D8(void);
void fn_1_32664(void);
void fn_1_326F0(void);
void fn_1_32724(void);
void fn_1_3275C(void);
void fn_1_32798(void);
void fn_1_327D4(void);
void fn_1_235C(void);
void fn_1_1B28(void);
void fn_1_1730(void);
void fn_1_2558(void);
void fn_1_2670(void);

int _prolog(void);
void _epilog(void);
void ObjectSetup(void);

#endif
