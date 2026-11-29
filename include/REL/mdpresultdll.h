#ifndef _REL_MDPRESULTDLL_H
#define _REL_MDPRESULTDLL_H

#include "game/hu3d.h"
#include "game/window.h"
#include "game/sprite.h"
#include "game/object.h"
#include "game/process.h"
#include "game/animdata.h"

/* @@MDPRESULT@@ mdpresult.c section (pa01) */

/* lbl_1_data_168: sprite creation table (layout as MDSEL_SPRDATA) */
typedef struct MdPResultSprData_s {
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
} MDPRESULT_SPRDATA; //size 0x20

/* lbl_1_bss_1248: player configuration copied from GwPlayerConf, in display order */
typedef struct MdPResultConf_s {
    s16 playerNo; //0x00
    s16 grpNo; //0x02
    s16 comF; //0x04 GwPlayerConf.type
    s16 comDif; //0x06
    s16 charNo; //0x08
    s16 padNo; //0x0A
} MDPRESULT_CONF; //size 0xC

/* lbl_1_bss_1278: game settings */
typedef struct MdPResultRule_s {
    s16 boardNo; //0x00
    s16 turnMax; //0x02
    s16 bonusStarF; //0x04
    s16 tagF; //0x06
    s32 charMes[4]; //0x08 lbl_1_data_5F4[conf[i].charNo]
    u32 pairMes[2]; //0x18 tag pair names (players 0+1, 2+3)
} MDPRESULT_RULE; //size 0x20

/* lbl_1_bss_10D4: per player (per team in tag mode) results */
typedef struct MdPResultScore_s {
    s16 playerNo; //0x00 first player of the team in tag mode
    s16 teamNo; //0x02 0, or the team number in tag mode
    union {
        s16 no; //0x04
        s16 rank; //0x04 (part 5)
    };
    s16 star; //0x06
    s16 coin; //0x08
    union {
        struct {
        s16 coinTotalMg; //0x0A
        s16 capsuleUseNum; //0x0C
        s16 hatenaMasuNum; //0x0E
        s16 star2; //0x10
        s16 coin2; //0x12
        s16 coinTotalMg2; //0x14
        s16 capsuleUseNum2; //0x16
        s16 plusMasuNum; //0x18
        s16 minusMasuNum; //0x1A
        s16 capsuleMasuNum; //0x1C
        s16 hatenaMasuNum2; //0x1E
        s16 kettouMasuNum; //0x20
        s16 miracleMasuNum; //0x22
        s16 koopaMasuNum; //0x24
        s16 donkeyMasuNum; //0x26
        };
        s16 bonus[15]; //0x0A (part 5)
    };
    s16 handicap; //0x28
} MDPRESULT_SCORE; //size 0x2A

typedef struct MdPResultCamera_s MDPRESULT_CAMERA;
typedef void (*MDPRESULT_CAMERA_FUNC)(OMOBJ *obj, MDPRESULT_CAMERA *camera);

/* lbl_1_bss_12BC */
struct MdPResultCamera_s {
    OMOBJ *obj; //0x00
    HuVecF center; //0x04
    HuVecF centerEnd; //0x10
    HuVecF rot; //0x1C
    HuVecF rotEnd; //0x28
    float zoom; //0x34
    float zoomEnd; //0x38
    MDPRESULT_CAMERA_FUNC func; //0x3C
    s16 unk40; //0x40
    s16 unk42; //0x42 MdPResultCameraUnk42Set
    u32 unk44; //0x44
}; //size 0x48

/* lbl_1_bss_D9C[8] (glitter paths, quadratic Bezier), lbl_1_bss_8EC[7] (part 3) and
   lbl_1_bss_F9C[4] (glitter orbits) share one type: fn_1_3894 walks D9C and F9C through the
   same pointer variable. The orbit view of the fields is an anonymous union. */
typedef struct MdPResultPath_s {
    s16 mode; //0x00
    float time; //0x04
    float maxTime; //0x08
    union {
        struct {
            HuVecF pos[3]; //0x0C start, mid, end
            float rotY; //0x30
            float targetX; //0x34
        };
        struct {
            HuVecF orbitPos[2]; //0x0C
            float speed; //0x24
            float scale; //0x28
            float unk2C; //0x2C
            float angle[2]; //0x30
        };
    };
    float wave; //0x38
    u32 unk3C; //0x3C
} MDPRESULT_PATH; //size 0x40
typedef MDPRESULT_PATH MDPRESULT_ORBIT;

/* lbl_1_bss_3D2 (parts 8, 9): records screen */
typedef struct MdPResultRecord_s {
    HUSPR_GROUPID grpA; //0x000
    HUSPRID sprA[30]; //0x002
    HUSPR_GROUPID grpB; //0x03E
    HUSPRID sprB[259]; //0x040
    HUSPR_GROUPID grpC; //0x246
    HUSPRID sprC[37]; //0x248
    s16 cursor; //0x292
    s16 scroll; //0x294
    s16 graphNo; //0x296
    s16 page; //0x298
} MDPRESULT_RECORD; //size 0x29A

/* lbl_1_data_3B4[board][record] (parts 8, 9) */
typedef struct MdPResultRecordMes_s {
    s16 bank; //0x00
    u32 mess; //0x04
} MDPRESULT_RECORDMES; //size 0x8

/* local sprite tables of fn_1_18F08 (part 8) and fn_1_1C0C8/fn_1_1D8EC (part 9) */
typedef struct MdPResultRecordSpr_s {
    s16 animNo; //0x00 index into lbl_1_bss_11AC
    s16 prio; //0x02
    s16 bank; //0x04
    float x; //0x08
    float y; //0x0C
    float scaleX; //0x10
    float scaleY; //0x14
    float zRot; //0x18
} MDPRESULT_RECORDSPR; //size 0x1C
typedef MDPRESULT_RECORDSPR MDPRESULT_PANELSPR;

/* lbl_1_bss_714 (part 7) */
typedef struct MdPResultSprGrp_s {
    HUSPR_GROUPID grpId; //0x00
    HUSPRID sprId[3]; //0x02
} MDPRESULT_SPRGRP; //size 0x8

/* lbl_1_bss_ADC[11] (part 2) */
typedef struct MdPResultBgObj_s {
    s16 dir; //0x00
    float time; //0x04
    float maxTime; //0x08
    HuVecF rotSpeed; //0x0C
    HuVecF vel; //0x18
    float limitX; //0x24
    u8 unk28[0x18]; //0x28
} MDPRESULT_BGOBJ; //size 0x40

/* lbl_1_bss_ABC[4] (part 3) */
typedef struct MdPResultColor_s {
    u8 cur[4]; //0x00
    u8 target[4]; //0x04
} MDPRESULT_COLOR; //size 0x8

/* lbl_1_bss_AAC[4] (part 3) */
typedef struct MdPResultFade_s {
    s16 timer; //0x00
    s16 colorNo; //0x02
} MDPRESULT_FADE; //size 0x4

/* lbl_1_bss_8AC[4] (part 6) */
typedef struct MdPResultGlitter_s {
    s16 active; //0x00
    float time; //0x04
    float maxTime; //0x08
    s16 no; //0x0C (part 4)
    s16 unkE; //0x0E
} MDPRESULT_GLITTER; //size 0x10

/* lbl_1_bss_81C[9] (part 4) */
typedef struct MdPResultVtx_s {
    HuVecF pos; //0x00
    float weight; //0x0C
} MDPRESULT_VTX;

typedef struct MdPResult81C_s {
    s16 mode; //0x00
    float time; //0x04
    float maxTime; //0x08
    MDPRESULT_VTX *vtx; //0x0C
} MDPRESULT_81C; //size 0x10

/* lbl_1_bss_71C[4] (part 4) */
typedef struct MdPResult71C_s {
    s16 mode; //0x00
    float time; //0x04
    float maxTime; //0x08
    HuVecF start; //0x0C (part 4)
    HuVecF end; //0x18 (part 4)
    u8 unk24[0xC]; //0x24
    float unk30; //0x30
    float unk34; //0x34
    float time2; //0x38
    float maxTime2; //0x3C
} MDPRESULT_71C; //size 0x40

/* .bss (defined in reverse order in mdpresult.c HEAD). Arrays typed s16/u32/float
   only by their size and access width: their users report the real layout. */
extern HU3D_LIGHTID lbl_1_bss_130E[2];
extern HUWINID lbl_1_bss_1304[5];
extern MDPRESULT_CAMERA lbl_1_bss_12BC;
extern s32 lbl_1_bss_12B0[3];
extern u32 lbl_1_bss_12A0[4];
extern s32 lbl_1_bss_129C;
extern s32 lbl_1_bss_1298;
extern MDPRESULT_RULE lbl_1_bss_1278;
extern MDPRESULT_CONF lbl_1_bss_1248[4];
extern ANIMDATA *lbl_1_bss_11AC[39];
extern HUSPR_GROUPID lbl_1_bss_11A0[6];
extern HUSPRID lbl_1_bss_117C[18];
extern MDPRESULT_SCORE lbl_1_bss_10D4[4];
extern s16 lbl_1_bss_10CC[4];
extern HuVecF lbl_1_bss_109C[4];
extern MDPRESULT_ORBIT lbl_1_bss_F9C[4];
extern MDPRESULT_PATH lbl_1_bss_D9C[8];
extern MDPRESULT_BGOBJ lbl_1_bss_ADC[11];
extern MDPRESULT_COLOR lbl_1_bss_ABC[4];
extern MDPRESULT_FADE lbl_1_bss_AAC[4];
extern MDPRESULT_PATH lbl_1_bss_8EC[7];
extern MDPRESULT_GLITTER lbl_1_bss_8AC[4];
extern MDPRESULT_81C lbl_1_bss_81C[9];
extern MDPRESULT_71C lbl_1_bss_71C[4];
extern MDPRESULT_SPRGRP lbl_1_bss_714;
extern s16 lbl_1_bss_70C[4];
extern s16 lbl_1_bss_66C[80];
extern MDPRESULT_RECORD lbl_1_bss_3D2;
extern s16 lbl_1_bss_21A[4][55];
extern s16 lbl_1_bss_62[4][55];
extern s16 lbl_1_bss_60;
extern ANIMDATA *lbl_1_bss_5C;
extern s16 lbl_1_bss_5A;
extern s16 lbl_1_bss_58;
extern s16 lbl_1_bss_56;
extern s16 lbl_1_bss_54;
extern float lbl_1_bss_50;
extern float lbl_1_bss_4C;
extern s16 lbl_1_bss_4A;
extern s16 lbl_1_bss_48;
extern float lbl_1_bss_44;

/* part 4: retail inlines a setter for lbl_1_bss_44 (fn_1_DED4 materialises its argument in f29) */
static inline void MdPResultBgSpeedSet(float speed)
{
    lbl_1_bss_44 = speed;
}

extern u32 lbl_1_bss_40; /* unreferenced; retail .bss has 4 bytes here */
extern OMOBJ *lbl_1_bss_3C;
extern OMOBJ *lbl_1_bss_38;
extern OMOBJ *lbl_1_bss_34;
extern OMOBJ *lbl_1_bss_30;
extern OMOBJ *lbl_1_bss_2C;
extern OMOBJ *lbl_1_bss_28;
extern OMOBJ *lbl_1_bss_24;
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
extern HuVecF lbl_1_data_0[16];
extern s32 lbl_1_data_C0[39];
extern s16 lbl_1_data_15C[6];
extern MDPRESULT_SPRDATA lbl_1_data_168[18];
extern s16 lbl_1_data_3A8[6];
extern MDPRESULT_RECORDMES lbl_1_data_3B4[6][12];
extern s32 lbl_1_data_5F4[11];
extern s32 lbl_1_data_620;
/* defined in PART1 after MdPResultWinCallback (after its string) */
extern s16 lbl_1_data_646[2];
extern s32 lbl_1_data_64C[2];

/* mdpresult.c part 1 */
#define fn_1_0 MdPResultCharSePlay
#define fn_1_120 MdPResultWinCallback
#define fn_1_2CC MdPResultPairMesGet
#define fn_1_3CC MdPResultScoreInit
#define fn_1_16C4 MdPResultCameraJump
#define fn_1_1714 MdPResultCameraStop
#define fn_1_1764 MdPResultCameraSmooth
#define fn_1_17D4 MdPResultCameraFuncSet
#define fn_1_17F4 MdPResultCameraFuncCall
#define fn_1_1840 MdPResultCameraUnk42Set
#define fn_1_1860 MdPResultCameraUpdate
#define fn_1_1930 MdPResultCameraInit
#define fn_1_1AA4 MdPResultCameraKill
#define fn_1_1B00 MdPResultLightInit
#define fn_1_1C34 MdPResultLightKill
#define fn_1_1C70 MdPResultWinOpen
#define fn_1_1CE0 MdPResultWinClose
#define fn_1_1D50 MdPResultWinWait
#define fn_1_1D8C MdPResultWinChoiceGet
#define fn_1_1E28 MdPResultWinMesSet
#define fn_1_1EE4 MdPResultWinInsertMesSet
#define fn_1_1F54 MdPResultWinInit
#define fn_1_2208 MdPResultWinKill
#define fn_1_2264 MdPResultMainWinOpen
#define fn_1_23C0 MdPResultMainWinClose
#define fn_1_246C MdPResultMainWinWait
#define fn_1_24CC MdPResultMainWinChoiceGet
#define fn_1_258C MdPResultMainWinMesSet
#define fn_1_27A4 MdPResultMainWinInsertMesSet
#define fn_1_295C MdPResultHelpWinMesSet
#define fn_1_2B44 MdPResultHelpWinClose
#define fn_1_2BF0 MdPResultShadowInit
#define fn_1_2CA4 MdPResultShadowKill
#define fn_1_2CA8 MdPResultSprInit
#define fn_1_2ED0 MdPResultSprKill
#define fn_1_2ED4 MdPResultCursorPosSet
#define fn_1_2F80 MdPResultCursorDispOn
#define fn_1_30C4 MdPResultCursorDispOff
#define fn_1_3104 MdPResultCursorUpdate
#define fn_1_31F8 MdPResultCursorInit
#define fn_1_3304 MdPResultCursorKill
#define fn_1_3364 MdPResultPlayerMotionSet
#define fn_1_3668 MdPResultPlayerMotionEndWait
#define fn_1_378C MdPResultPlayerMotionEndStart
#define fn_1_37EC MdPResultPlayerMotionIdle
#define fn_1_3894 MdPResultGlitterUpdate

void MdPResultCharSePlay(s16 charNo, s16 type);
void MdPResultWinCallback(HUWINID winId, u32 mess, s16 no);
u32 MdPResultPairMesGet(s16 a, s16 b);
void MdPResultScoreInit(void);
void MdPResultCameraJump(MDPRESULT_CAMERA *camera);
void MdPResultCameraStop(MDPRESULT_CAMERA *camera);
void MdPResultCameraSmooth(MDPRESULT_CAMERA *camera, float speed);
void MdPResultCameraFuncSet(MDPRESULT_CAMERA_FUNC func);
void MdPResultCameraFuncCall(OMOBJ *obj, MDPRESULT_CAMERA *camera);
void MdPResultCameraUnk42Set(s16 value);
void MdPResultCameraUpdate(OMOBJ *obj);
void MdPResultCameraInit(MDPRESULT_CAMERA_FUNC func);
void MdPResultCameraKill(void);
void MdPResultLightInit(void);
void MdPResultLightKill(void);
void MdPResultWinOpen(s16 winNo);
void MdPResultWinClose(s16 winNo);
void MdPResultWinWait(s16 winNo);
s16 MdPResultWinChoiceGet(s16 winNo, s16 noCancel);
void MdPResultWinMesSet(s16 winNo, s32 mess, s16 speed);
void MdPResultWinInsertMesSet(s16 winNo, s32 mess, s16 insertNo);
void MdPResultWinInit(void);
void MdPResultWinKill(void);
void MdPResultMainWinOpen(s16 winNo);
void MdPResultMainWinClose(void);
void MdPResultMainWinWait(void);
s16 MdPResultMainWinChoiceGet(s16 noCancel);
void MdPResultMainWinMesSet(s16 winNo, s32 mess, s16 speed);
void MdPResultMainWinInsertMesSet(s16 winNo, s32 mess, s16 insertNo);
void MdPResultHelpWinMesSet(s32 mess, s16 lowF);
void MdPResultHelpWinClose(void);
void MdPResultShadowInit(void);
void MdPResultShadowKill(void);
void MdPResultSprInit(void);
void MdPResultSprKill(void);
void MdPResultCursorPosSet(s16 no);
void MdPResultCursorDispOn(s16 no);
void MdPResultCursorDispOff(void);
void MdPResultCursorUpdate(OMOBJ *obj);
void MdPResultCursorInit(OMOBJ *obj);
void MdPResultCursorKill(OMOBJ *obj);
void MdPResultPlayerMotionSet(s16 playerNo, s16 motNo, float shift, u32 attr);
void MdPResultPlayerMotionEndWait(OMOBJ *obj);
void MdPResultPlayerMotionEndStart(void);
void MdPResultPlayerMotionIdle(void);
void MdPResultGlitterUpdate(OMOBJ *obj);

/* parts 2-9: prototypes, in reference order */
void fn_1_3E98(void);
void fn_1_3F20(OMOBJ *obj);
void fn_1_4124(void);
void fn_1_4694(OMOBJ *obj);
void fn_1_49C8(OMOBJ *obj);
void fn_1_4A9C(OMOBJ *obj);
void fn_1_4B44(void);
void fn_1_4BB8(OMOBJ *obj);
void fn_1_4C60(void);
void fn_1_4CD4(OMOBJ *obj);
void fn_1_4E68(OMOBJ *obj);
void fn_1_4EF0(OMOBJ *obj);
void fn_1_50C0(OMOBJ *obj);
void fn_1_5160(OMOBJ *obj);
void fn_1_52C4(OMOBJ *obj);
void fn_1_5360(OMOBJ *obj);
void fn_1_5484(OMOBJ *obj);
void fn_1_5690(OMOBJ *obj);
void fn_1_5860(OMOBJ *obj);
void fn_1_5A60(float speed);
void fn_1_5A70(OMOBJ *obj, s16 no);
void fn_1_5E18(OMOBJ *obj);
void fn_1_6290(OMOBJ *obj);
void fn_1_6C7C(OMOBJ *obj);
void fn_1_6CB8(OMOBJ *obj);
void fn_1_7518(OMOBJ *obj);
void fn_1_7560(s16 arg0, u8 arg1);
void fn_1_7590(OMOBJ *obj);
void fn_1_8184(OMOBJ *obj);
void fn_1_83E0(OMOBJ *obj);
void fn_1_8470(OMOBJ *obj);
void fn_1_8B70(s16 mode);
void fn_1_8F28(OMOBJ *obj);
void fn_1_95A4(void);
void fn_1_95E8(OMOBJ *obj);
void fn_1_9850(OMOBJ *obj);
void fn_1_98E0(void);
void fn_1_9924(OMOBJ *obj);
void fn_1_9EBC(s16 count, u8 mask);
void fn_1_A2B4(OMOBJ *obj);
void fn_1_A624(s16 no);
void fn_1_A85C(OMOBJ *obj);
void fn_1_A984(void);
void fn_1_AA7C(OMOBJ *obj);
void fn_1_AD04(OMOBJ *obj);
void fn_1_AD94(s16 no, s16 num);
void fn_1_AFF4(void);
void fn_1_B05C(OMOBJ *obj);
void fn_1_B178(OMOBJ *obj);
void fn_1_B220(void);
void fn_1_B454(OMOBJ *obj, s16 no, HuVecF *pos);
void fn_1_B510(OMOBJ *obj);
void fn_1_B8E8(OMOBJ *obj);
void fn_1_BACC(void);
void fn_1_BB60(OMOBJ *obj);
void fn_1_C23C(u8 mask);
void fn_1_C358(void);
void fn_1_C414(void);
s16 fn_1_C9A0(void);
void fn_1_CAEC(OMOBJ *obj);
void fn_1_CD04(OMOBJ *obj);
void fn_1_CE0C(OMOBJ *obj);
void fn_1_CE18(OMOBJ *obj);
void fn_1_CE60(void);
void fn_1_CE9C(void);
void fn_1_D30C(float time);
void fn_1_D40C(void);
void fn_1_D48C(OMOBJ *obj);
void fn_1_DC38(s16 no);
void fn_1_DED4(OMOBJ *obj);
void fn_1_E658(s16 no);
void fn_1_E9E8(void);
void fn_1_F0A4(OMOBJ *obj);
void fn_1_F0E0(OMOBJ *obj);
void fn_1_F138(void);
void fn_1_F1C4(void);
void fn_1_F548(void);
void fn_1_10098(void);
void fn_1_1018C(OMOBJ *obj, MDPRESULT_CAMERA *camera);
void fn_1_10270(OMOBJ *obj, MDPRESULT_CAMERA *camera);
s32 fn_1_102E4(void);
s32 fn_1_105CC(void);
s32 fn_1_10B34(void);
s16 fn_1_1109C(s16 bonusNo, u8 *winMask);
void fn_1_11208(s16 no);
s32 fn_1_1295C(void);
s16 fn_1_12C80(u8 *mask);
s32 fn_1_12D7C(u8 mask);
s32 fn_1_15378(void);
void fn_1_1648C(void);
void fn_1_169A4(void);
s32 fn_1_170DC(void);
s32 fn_1_171EC(void);
void fn_1_17248(void);
void fn_1_17B10(void);
void fn_1_17CF4(void);
void fn_1_17D94(void);
void fn_1_17DCC(OMOBJ *obj);
void fn_1_17F60(void);
void fn_1_17F78(OMOBJ *obj);
void fn_1_181C0(void);
void fn_1_18E14(void);
void fn_1_18F08(OMOBJ *obj);
void fn_1_1922C(OMOBJ *obj);
void fn_1_192BC(OMOBJ *obj);
void fn_1_19504(void);
void fn_1_1A468(void);
void fn_1_1A570(OMOBJ *obj);
void fn_1_1AA10(OMOBJ *obj);
void fn_1_1AAA8(OMOBJ *obj);
void fn_1_1AAF8(void);
void fn_1_1AB5C(void);
void fn_1_1AD68(OMOBJ *obj);
void fn_1_1B064(OMOBJ *obj);
void fn_1_1B194(OMOBJ *obj);
void fn_1_1BAF4(void);
void fn_1_1C050(void);
void fn_1_1C0C8(OMOBJ *obj);
void fn_1_1C9A0(void);
void fn_1_1C9B8(OMOBJ *obj);
void fn_1_1D318(void);
void fn_1_1D874(void);
void fn_1_1D8EC(OMOBJ *obj);
void fn_1_1E19C(void);
void fn_1_1E1B4(OMOBJ *obj);
void fn_1_1E204(void);
void fn_1_1E258(void);
void fn_1_1E358(OMOBJ *obj);
void fn_1_1E47C(void);
s32 fn_1_1E4B8(HuVec2f *posA, HuVec2f *dirA, HuVec2f *posB, HuVec2f *dirB, HuVec2f *out);
void fn_1_1E5E8(HUSPRITE *sp);
void fn_1_1F308(void);
void fn_1_1F3D4(void);
void fn_1_1F7FC(void);
void fn_1_1F834(void);

/* DOL function called with this signature (part 9) */
void HuSprTexLoad(ANIMDATA *anim, s16 bmpNo, s16 texMapId, GXTexWrapMode wrapS, GXTexWrapMode wrapT, GXTexFilter filter);

/* @@MDPRESULT_END@@ */

/* @@EFFECT@@ effect.c section (pb01) */

/* lbl_1_bss_1320: ribbon trail drawn by fn_1_22F80 (hookData of a Hu3DHookFuncCreate model) */
typedef struct MdPResultTrail_s {
    HuVecF *pos; //0x00 num points
    HuVecF ofs; //0x04 added to each point as it shifts down the trail
    HuVecF vel; //0x10 head velocity (type 1)
    s16 mdlNo; //0x1C index into lbl_1_bss_1480
    s16 mode; //0x1E 1: fade in, otherwise fade out
    s16 num; //0x20
    s16 width; //0x22
    GXColor color; //0x24
    s16 type; //0x28
    s16 unk2A; //0x2A
} MDPRESULT_TRAIL; //size 0x2C

extern ANIMDATA *lbl_1_bss_14C8[7];
extern HU3D_MODELID lbl_1_bss_14C6;
extern HU3D_MODELID lbl_1_bss_14C4;
extern HU3D_MODELID lbl_1_bss_14C2;
extern HU3D_MODELID lbl_1_bss_14B0[9];
extern HU3D_MODELID lbl_1_bss_1490[4][4];
extern HU3D_MODELID lbl_1_bss_1480[8];
extern MDPRESULT_TRAIL lbl_1_bss_1320[8];
extern ANIMDATA *lbl_1_bss_131C;
extern HU3D_MODELID lbl_1_bss_131A;
extern HU3D_MODELID lbl_1_bss_1318;
extern s32 lbl_1_data_788[7];

void fn_1_1F868(HuVecF *out, float x, float y, float z);
float fn_1_1F878(float start, float end, float time, float maxTime);
float fn_1_1F8BC(float cur, float target, float speed);
float fn_1_1F8EC(float a, float b, float c, float t);
void fn_1_1F948(HuVecF *out, HuVecF *a, HuVecF *b, HuVecF *c, float t);
void fn_1_1FB50(HuVecF *cur, HuVecF *target, float speed);
float fn_1_1FC94(float start, float end, float time, float maxTime);
float fn_1_1FD7C(float start, float end, float time, float maxTime);
float fn_1_1FE74(float start, float end, float time, float maxTime);
float fn_1_1FF48(float start, float end, float time, float maxTime);
void fn_1_2001C(HU3D_MODELID mdlId, HuVecF *a, HuVecF *b);
void fn_1_20108(HUSPR_GROUPID grpId, u32 attr);
void fn_1_20188(HUSPR_GROUPID grpId, u32 attr);
void fn_1_20208(HUSPR_GROUPID grpId, s16 memberNo, s16 value);
void fn_1_2035C(HUSPR_GROUPID grpId, s16 memberNo, s16 value);
void fn_1_204B0(float speed);
void fn_1_20554(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx);
void fn_1_20BC8(void);
void fn_1_20CE0(void);
void fn_1_20D0C(s16 no, HuVecF *pos, float alpha);
void fn_1_20DAC(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx);
void fn_1_20E9C(void);
void fn_1_20F80(void);
void fn_1_20FAC(void);
void fn_1_2104C(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx);
void fn_1_21604(void);
void fn_1_216E8(void);
void fn_1_21714(s16 no, s16 num, HuVecF *pos, float range, GXColor *color);
void fn_1_217EC(s16 no, s16 num, HuVecF *pos, float range, GXColor *color, float gravity);
void fn_1_21904(s16 no, s16 num, HuVecF *pos, float range, GXColor *color);
void fn_1_21A70(s16 no);
void fn_1_21AD0(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx);
void fn_1_22080(void);
void fn_1_221EC(void);
void fn_1_22244(s16 no, HuVecF *pos);
void fn_1_22348(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx);
void fn_1_22A4C(void);
void fn_1_22C38(void);
void fn_1_22CBC(MDPRESULT_TRAIL *work);
void fn_1_22E48(MDPRESULT_TRAIL *work);
void fn_1_22F80(HU3D_MODEL *modelP, Mtx *mtx);
/* part 2 (pb02) */
void fn_1_23AA8(void);
void fn_1_23C88(void);
void fn_1_23D38(s16 no, HuVecF *pos, float ofsY);
void fn_1_23DA0(s16 no, GXColor *color, HuVecF *pos);
void fn_1_23EF0(HuVecF *pos);
void fn_1_2429C(s16 no);
void fn_1_24308(s16 no, float time);
void fn_1_2436C(s16 no, HuVecF *pos);
void fn_1_243DC(s16 no, HuVecF *pos, GXColor *color, float maxTime, float outTime, float scale, s16 type);
void fn_1_24554(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx);
void fn_1_24AD0(void);
void fn_1_24BB4(void);
void fn_1_24BE0(HuVecF *pos);
void fn_1_24C28(void);
void fn_1_24C58(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx);
void fn_1_251D4(void);
void fn_1_252CC(void);
void fn_1_252F8(void);
void fn_1_25B90(void);
void fn_1_25D0C(float value);
void fn_1_25DB0(s16 no, HuVecF *pos, float alpha);
void fn_1_25E6C(s16 no, s16 num, HuVecF *pos, float range, GXColor *color);
void fn_1_25FF4(s16 no);
void fn_1_26070(s16 no, s16 num, HuVecF *pos, float range, GXColor *color);
void fn_1_26164(s16 no, HuVecF *pos);
void fn_1_26478(s16 no, HuVecF *pos, GXColor *color);
void fn_1_2668C(s16 no, s16 num, HuVecF *pos, float range, GXColor *color);
void fn_1_26BE4(s16 no);
void fn_1_26CF8(s16 no, HuVecF *pos, float ofsY);
void fn_1_26EAC(float speed);
void fn_1_26EB0(HuVecF *pos);
void fn_1_26F74(void);

/* @@EFFECT_END@@ */

#endif
