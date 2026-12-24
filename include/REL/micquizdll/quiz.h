#ifndef _REL_QUIZ_H
#define _REL_QUIZ_H

#include "REL/micquiz/micquiz.h"
#include "game/charman.h"
#include "stdio.h"
#include "string.h"

/* MICQUIZ_WORK as this overlay uses it: the panel board, and signed player numbers */
typedef struct QuizWork_s {
    s32 playerF[4]; //0x00
    u8 playerNum; //0x10
    u8 quizNo; //0x11 the turn, from 1
    u8 turnPlayer; //0x12
    s8 winPlayer; //0x13
    s8 unk14[2]; //0x14
    s8 unk16[2]; //0x16 players, -1: none
    s32 unk18; //0x18
    s16 unk1C; //0x1C
    u8 difficulty; //0x1E
    u8 prevDifficulty; //0x1F
    u8 type; //0x20
    u8 prevType; //0x21
    u8 panelF[5][5]; //0x22
    s16 score[4]; //0x3C
    u8 rank[4]; //0x44 from 1
    u8 charNo[4]; //0x48
    u16 event; //0x4C the event of the panel, 8: none
    s32 unk50; //0x50
    s32 unk54; //0x54
    s32 unk58; //0x58
    s32 pauseEnableF; //0x5C
    s32 pauseF; //0x60
    s32 randF; //0x64
} QUIZ_WORK;

#define quizWork ((QUIZ_WORK *)mqBss_1E4)

/* The flash sprite's picture, behind the four groups of mqBss_1F8 */
#define mqBss_200 (*(ANIMDATA **)&mqBss_1F8[4])

typedef struct QuizFade_s {
    u8 killF : 1; //0x00
    u8 stopF : 1;
    u8 alphaMax; //0x01
    s16 time; //0x02
    s16 timeMax; //0x04
    HU3D_MODELID mdlId; //0x06
    GXColor color; //0x08
    float speed; //0x0C
} QUIZ_FADE;

typedef struct QuizConfetti_s {
    s32 dispF; //0x00
    s32 landF; //0x04
    HuVecF pos; //0x08
    HuVecF vel; //0x14
    HuVecF rot; //0x20
    HuVecF rotVel; //0x2C
    GXColor color; //0x38
    s32 time; //0x3C
} QUIZ_CONFETTI;

typedef struct QuizConfettiSys_s {
    HU3D_MODELID mdlId; //0x00
    HU3D_MODELID hookMdlId; //0x02
    float floorY; //0x04
    s32 num; //0x08
} QUIZ_CONFETTI_SYS;

int _prolog(void);
void _epilog(void);
void ObjectSetup(void);

/* Part 1 */
void fn_1_38B0(void);
void fn_1_3A8C(s32 playerNo, s32 mode);
void fn_1_3BFC(void);
void fn_1_3E7C(void);
void fn_1_3FE4(s16 layerNo);
void fn_1_4030(s16 layerNo);
void fn_1_407C(s16 x, s16 y, s32 w, s32 h, s32 format, void *buf);
void fn_1_40FC(void);
void fn_1_4808(void);
void fn_1_4868(void);
void fn_1_48D8(void);
float fn_1_4A68(float angle);
void fn_1_4B00(void);
void fn_1_4CB8(void);
s32 fn_1_4E70(void);
void fn_1_5B74(void);
void fn_1_5EDC(void);
void fn_1_5FA0(void);
void fn_1_62C8(void);
s32 fn_1_632C(void);
s32 fn_1_639C(void);
s32 fn_1_640C(void);
s32 fn_1_6478(void);
void fn_1_6514(void);
void fn_1_6628(void);
void fn_1_69D0(s32 no);
void fn_1_74C0(void);
void fn_1_75A4(void);
void fn_1_7688(void);
void fn_1_8234(void);
void fn_1_83F0(void);
void fn_1_8488(void);
void fn_1_8520(void);
s32 fn_1_8590(void);
void fn_1_9284(s32 no);
void fn_1_9860(void);
void fn_1_9934(s32 mode, s32 playerNo);
void fn_1_9DB8(s32 playerNo, s32 score);
void fn_1_9E28(void);
void fn_1_9F38(s32 playerNo, s32 score);
void fn_1_9FA8(void);
void fn_1_A088(s32 playerNo, s32 score);
void fn_1_A18C(s32 playerNo, s32 score);
void fn_1_A290(OMOBJ *obj);
void fn_1_A308(void);
void fn_1_A348(OMOBJ *obj);
void fn_1_A3B4(s32 no, s32 motNo, float time, u32 attr);
void fn_1_A484(s32 no);
void fn_1_A4CC(s32 motNo, float time, u32 attr);

/* Part 2 */
void fn_1_A570(void);
void fn_1_A678(s32 playerNo, s32 motNo, float time, u32 attr);
void fn_1_A748(s32 playerNo);
void fn_1_A790(s32 type, s32 time);
void fn_1_A7E4(s32 type, s32 time);
void fn_1_A838(OM_CAMERA_VIEW view, s32 time, s32 cameraBit);
void fn_1_A898(void);
void fn_1_A97C(s32 *value, s32 num);
void fn_1_AA1C(s32 *value, s32 *value2, s32 *value3, s32 num);
void fn_1_AAFC(void);
void fn_1_ABF4(void);
s32 fn_1_BD9C(s32 charNo);
s32 fn_1_BE04(s32 charNo);
s32 fn_1_BE70(void);
HU3D_PARMANID fn_1_C1DC(ANIMDATA *anim, s32 no, HuVecF *pos);
void fn_1_C320(s32 dstPlayer, s32 srcPlayer, s32 num);
s32 fn_1_C458(void);
void fn_1_C9B4(void);
s32 fn_1_CBAC(s32 x, s32 y);
void fn_1_CE28(s32 x, s32 y, s32 event, s32 mode);
void fn_1_D6EC(HU3D_MODELID modelId, float x, float y, float z);
void fn_1_D870(s32 x, s32 y);
void fn_1_D8C4(s32 x, s32 y);
s32 fn_1_D94C(s32 x, s32 y);
s32 fn_1_D9AC(s32 value, s32 rank);
s32 fn_1_DA48(void);
void fn_1_DD10(s32 x, s32 y, s32 bank);
void fn_1_DD68(s32 x, s32 y, s32 event);
void fn_1_DDC4(void);
void fn_1_DF9C(s32 correctF);
void fn_1_E474(void);
void fn_1_E634(HuVecF *vec, float x, float y, float z);
void fn_1_E644(s32 x, s32 y, s32 flag);
void fn_1_E670(s32 x, s32 y, s32 flag);
u32 fn_1_E69C(s32 x, s32 y, s32 flag);
void fn_1_E6C0(s32 x, s32 y, s32 playerNo, s32 correctF);
void fn_1_E7F4(s32 event);
void fn_1_E80C(void);
void fn_1_E824(OMOBJ *obj);
void fn_1_E91C(void);
s16 fn_1_EF58(void);
s16 fn_1_F084(void);
void fn_1_F1B0(void);
void fn_1_F3CC(s32 playerNo);
void fn_1_F568(void);
void fn_1_F6B4(void);
void fn_1_F824(void);
void fn_1_FAF4(void);
void fn_1_FE40(void);
void fn_1_100BC(void);
void fn_1_1042C(void);
void fn_1_1065C(s32 playerNo);
void fn_1_10934(s32 playerNo);
void fn_1_10AE4(void);
void fn_1_10C58(void);
void fn_1_10E28(void);
void fn_1_112B0(void);
void fn_1_11424(void);
void fn_1_1153C(void);
void fn_1_1170C(void);
void fn_1_119FC(void);
void fn_1_11BB0(void);
void fn_1_11DAC(void);
void fn_1_11FA8(void);
void fn_1_121A4(void);
void fn_1_123A0(void);
void fn_1_1264C(s32 num1, s32 num2);
void fn_1_12810(s32 num1, s32 num2);
void fn_1_129D4(void);
void fn_1_13740(s32 player1, s32 player2, s32 player3, s32 player4, s32 motNo);
void fn_1_13878(void);
void fn_1_13B54(void);
void fn_1_13D70(s32 rank, s32 playerNo);
void fn_1_142F4(s32 rank, s32 playerNo);
void fn_1_148E4(s32 playerNo);
void fn_1_14E48(s32 player1, s32 player2);
void fn_1_15424(s32 player1, s32 player2, s32 player3);

/* Part 3 */
void fn_1_15AB0(s32 playerNo);
void fn_1_15EF8(void);
void fn_1_1614C(void);
void fn_1_16620(void);
void fn_1_16A24(void);
s16 fn_1_16E30(void);
void fn_1_16ECC(s32 playerNo);
void fn_1_171CC(s32 playerNo);
void fn_1_1745C(s32 playerNo1, s32 playerNo2);
void fn_1_1778C(s32 playerNo1, s32 playerNo2, s32 playerNo3);
void fn_1_17B6C(void);
void fn_1_17D68(void);
void fn_1_17F64(void);
void fn_1_18168(void);
void fn_1_186E8(void);
void fn_1_18800(void);
void fn_1_18B50(void);
void fn_1_18C68(void);
void fn_1_18D80(void);
void fn_1_18E98(s32 charNo);
void fn_1_18FEC(s32 charNo);
void fn_1_19140(s32 charNo);
void fn_1_19294(s32 playerNo);
void fn_1_1959C(void);
s16 fn_1_196BC(s32 playerNo);
void fn_1_19C84(s32 playerNo);
void fn_1_19D5C(void);
void fn_1_19DD4(s32 no, s32 firstF, s32 flashF);
void fn_1_1A210(void);
void fn_1_1A270(void);
s32 fn_1_1A2D0(s16 cameraBit, s32 backF);
s32 fn_1_1A524(s16 cameraBit, s32 backF, s32 no);
void fn_1_1A6E8(void);
void fn_1_1A724(float x, float y, float z, s32 no, float rotY);
void fn_1_1A854(float x, float y, float z, float rotY);
void fn_1_1A968(HU3D_MODEL *modelP, HU3D_PARTICLE *particleP, Mtx mtx);
void fn_1_1AC20(HU3D_MODEL *modelP, HU3D_PARTICLE *particleP, Mtx mtx);
void fn_1_1AED8(s16 time);
void fn_1_1AFC4(s16 time, u8 alpha);
s32 fn_1_1B18C(void);
void fn_1_1B1F8(u16 cameraBit);
s32 fn_1_1B250(void);
void fn_1_1B28C(OMOBJ *obj);
void fn_1_1B3EC(HU3D_MODEL *modelP, Mtx *mtx);
void fn_1_1B7B4(void);
void fn_1_1B94C(void);
void fn_1_1B9D4(void);
void fn_1_1BB18(void);
void fn_1_1BBD8(void);
void fn_1_1BC74(s32 row, s32 col, s32 bank);
void fn_1_1BE00(void);
void fn_1_1C300(s32 row, s32 col);
void fn_1_1CAE4(void);
void fn_1_1CD58(void);
void fn_1_1D580(void);
void fn_1_1D994(void);
void fn_1_1DFDC(void);
void fn_1_1E3F8(u16 time, float power, float decay, float speed);
void fn_1_1E448(void);
s32 fn_1_1E56C(void);
s32 fn_1_1E944(void);
s32 fn_1_1EA90(void);
s32 fn_1_1EAFC(void);
s32 fn_1_1EB70(void);
void fn_1_1EC38(void);
void fn_1_1EE70(void);
void fn_1_1F0A8(s32 charNo);
void fn_1_1F318(s32 charNo);
void fn_1_1F4A0(s32 charNo);
void fn_1_1F628(s32 charNo);
void fn_1_1F7B0(s32 num);
void fn_1_1F938(s32 playerNo1, s32 playerNo2);
void fn_1_1FC10(s32 playerNo);
void fn_1_1FE98(void);

/* confetti.c */
void fn_1_31E74(HU3D_MODEL *modelP, Mtx *mtx);
void fn_1_31FCC(void);
void fn_1_320F8(void);
void fn_1_32214(void);
void fn_1_32250(HuVecF *pos, s32 count);

int rand8(void);

#endif
