#ifndef _REL_MDMICDLL_H
#define _REL_MDMICDLL_H

#include "game/hu3d.h"
#include "game/window.h"
#include "game/sprite.h"
#include "game/object.h"
#include "game/process.h"
#include "game/animdata.h"

/* Types follow include/REL/mdminidll.h and mdpartydll.h: this REL shares their mode framework. */

/* lbl_1_data_E90 */
typedef struct MdMicCharSlot_s {
    s16 link[8]; //0x00
    s16 owner; //0x10
} MDMIC_CHARSLOT; //size 0x12

/* lbl_1_data_C8: sprite creation table */
typedef struct MdMicSprData_s {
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
} MDMIC_SPRDATA; //size 0x20

/* lbl_1_bss_9A4: per-player setup */
typedef struct MdMicPlayer_s {
    s16 state; //0x00
    s16 unk2; //0x02
    s16 com; //0x04
    s16 comDif; //0x06
    s16 charNo; //0x08
    s16 padNo; //0x0A
    s16 handicap; //0x0C
} MDMIC_PLAYER; //size 0xE

/* lbl_1_bss_9DC: only 0x0-0x8 are used */
typedef struct MdMicRule_s {
    s16 playerNum; //0x00 human players
    s16 modeNo; //0x02 0 quiz, 1 mikeact, 2 minigame
    s16 itemNo; //0x04 modeNo 1: act, 2: row of the minigame table
    s16 handicapCursor; //0x06
    s16 teamNo; //0x08 row of lbl_1_data_4
    s16 unkA[7]; //0x0A
} MDMIC_RULE; //size 0x18

typedef struct MdMicCamera_s MDMIC_CAMERA;
typedef void (*MDMIC_CAMERA_FUNC)(OMOBJ *obj, MDMIC_CAMERA *camera);

/* lbl_1_bss_9F4 */
struct MdMicCamera_s {
    OMOBJ *obj; //0x00
    HuVecF center; //0x04
    HuVecF centerEnd; //0x10
    HuVecF rot; //0x1C
    HuVecF rotEnd; //0x28
    float zoom; //0x34
    float zoomEnd; //0x38
    MDMIC_CAMERA_FUNC func; //0x3C
    float time; //0x40
    u8 unk44[0xC]; //0x44
}; //size 0x50

/* lbl_1_bss_118, _1D8, _238: quadratic Bezier paths */
typedef struct MdMicPath_s {
    s16 mode; //0x00
    HuVecF pos[3]; //0x04 start, mid, end
    float time; //0x28
    float maxTime; //0x2C
} MDMIC_PATH; //size 0x30

/* lbl_1_bss_29C: models */
typedef struct MdMicModel_s {
    HU3D_MODELID mdlId; //0x00
    HU3D_ANIMID animId[4]; //0x02
    s16 unkA; //0x0A
    HuVecF pos; //0x0C
    HuVecF rot; //0x18
    HuVecF scale; //0x24
    s16 time; //0x30
    s16 unk32[3]; //0x32
} MDMIC_MODEL; //size 0x38

/* .bss (definition order is the reverse of memory order) */
extern s32 lbl_1_bss_A50[4];
extern HU3D_LIGHTID lbl_1_bss_A4C[2];
extern HUWINID lbl_1_bss_A44[4];
extern MDMIC_CAMERA lbl_1_bss_9F4;
extern MDMIC_RULE lbl_1_bss_9DC;
extern MDMIC_PLAYER lbl_1_bss_9A4[4];
extern ANIMDATA *lbl_1_bss_924[32];
extern HUSPR_GROUPID lbl_1_bss_900[18];
extern HUSPRID lbl_1_bss_888[60];
extern ANIMDATA *lbl_1_bss_814[29];
extern MDMIC_MODEL lbl_1_bss_29C[25];
extern s16 lbl_1_bss_298;
extern MDMIC_PATH lbl_1_bss_238[2];
extern MDMIC_PATH lbl_1_bss_1D8[2];
extern MDMIC_PATH lbl_1_bss_118[4];
extern HUWINID lbl_1_bss_114[2];
extern HuVecF lbl_1_bss_E4[4];
extern HuVecF lbl_1_bss_B4[4];
extern HuVecF lbl_1_bss_9C[2];
extern float lbl_1_bss_90[3];
extern HuVecF lbl_1_bss_60[4];
extern float lbl_1_bss_48[6];
extern s16 lbl_1_bss_44;
extern s16 lbl_1_bss_42;
extern s16 lbl_1_bss_40;
extern OMOBJ *lbl_1_bss_3C;
extern OMOBJ *lbl_1_bss_38;
extern OMOBJ *lbl_1_bss_34;
extern s16 lbl_1_bss_30;
extern s16 lbl_1_bss_2E;
extern s16 lbl_1_bss_2C;
extern s16 lbl_1_bss_2A;
extern s16 lbl_1_bss_28;
extern OMOBJ *lbl_1_bss_24;
extern OMOBJ *lbl_1_bss_1C[2];
extern OMOBJ *lbl_1_bss_18;
extern OMOBJ *lbl_1_bss_14;
extern OMOBJ *lbl_1_bss_10;
extern OMOBJ *lbl_1_bss_C;
extern OMOBJ *lbl_1_bss_8;
extern OMOBJ *lbl_1_bss_4;
extern OMOBJMAN *lbl_1_bss_0;

/* .data */
extern s32 lbl_1_data_0;
extern s16 lbl_1_data_4[4][4];
extern s32 lbl_1_data_24[32];
extern s16 lbl_1_data_A4[18];
extern MDMIC_SPRDATA lbl_1_data_C8[60];
extern s32 lbl_1_data_848[29];
extern HuVecF lbl_1_data_8BC[80];
extern s32 lbl_1_data_C7C;
extern s16 lbl_1_data_CA2[3];
extern s16 lbl_1_data_CA8[6];
extern s32 lbl_1_data_CB4[3];
extern s16 lbl_1_data_D36[5];
extern s16 lbl_1_data_E32[3];
extern s32 lbl_1_data_E38[3];
extern s16 lbl_1_data_E64[6];
extern MDMIC_CHARSLOT lbl_1_data_E90[11];

/* functions of mdmic.c in reference order */
void MdMicWinCallback(HUWINID winId, u32 mess, s16 no);
void MdMicUnlockInit(void);
void MdMicCharDataLoad(void);
void MdMicReadProc(void);
void MdMicReadInit(void);
void MdMicGameWorkSet(void);
void MdMicOvlGoto(void);
void MdMicARamDump(void);
void MdMicARamFree(void);
float MdMicBezier(float a, float b, float c, float t);
void MdMicBezierV(HuVecF *out, float t, HuVecF *a, HuVecF *b, HuVecF *c);
float MdMicSmooth(float cur, float target, float speed);
void MdMicSmoothV(HuVecF *cur, HuVecF *target, float speed);
float MdMicSinLerp90(float start, float end, float time, float maxTime);
float MdMicLerp(float start, float end, float time, float maxTime);
void MdMicModelMoveLook(HU3D_MODELID mdlId, HuVecF *start, HuVecF *end, float time, float maxTime);
void MdMicModelRotTurn(HU3D_MODELID mdlId, float rotY);
void MdMicModelMoveTurn(HU3D_MODELID mdlId, HuVecF *start, HuVecF *end, float time, float maxTime, float rotY);
float MdMicSinLerp180(float start, float end, float time, float maxTime);
void MdMicModelBezierMove(HU3D_MODELID mdlId, HuVecF *a, HuVecF *b, HuVecF *c, float time, float maxTime);
void MdMicPlayerInit(void);
void MdMicPlayerComSet(void);
void MdMicCameraJump(MDMIC_CAMERA *camera);
void MdMicCameraStop(MDMIC_CAMERA *camera);
void MdMicCameraSmooth(MDMIC_CAMERA *camera, float speed);
void MdMicCameraFuncSet(MDMIC_CAMERA_FUNC func);
void MdMicCameraDebug(OMOBJ *obj, MDMIC_CAMERA *camera);
void MdMicCameraFuncCall(OMOBJ *obj, MDMIC_CAMERA *camera);
void MdMicCameraUpdate(OMOBJ *obj);
void MdMicCameraInit(MDMIC_CAMERA_FUNC func);
void MdMicCameraKill(void);
void MdMicLightInit(void);
void MdMicLightKill(void);
void MdMicWinOpen(s16 winNo);
void MdMicWinClose(s16 winNo);
void MdMicWinWait(s16 winNo);
s16 MdMicWinChoiceGet(s16 winNo, s16 mode);
void MdMicWinMesSet(s16 winNo, s32 mess, s16 speed);
void MdMicWinInsertMesSet(s16 winNo, s32 mess, s16 insertNo);
void MdMicWinInit(void);
void MdMicWinKill(void);
void MdMicMainWinOpen(s16 winNo);
void MdMicMainWinClose(void);
void MdMicMainWinWait(void);
s16 MdMicMainWinChoiceGet(s16 mode);
void MdMicMainWinMesSet(s16 winNo, s32 mess, s16 speed);
void MdMicMainWinInsertMesSet(s16 winNo, s32 mess, s16 insertNo);
void MdMicHelpWinMesSet(s32 mess);
void MdMicHelpWinClose(void);
void MdMicShadowInit(void);
void MdMicShadowKill(void);
void MdMicSprGrpAttrSet(HUSPR_GROUPID grpId, u32 attr);
void MdMicSprGrpAttrReset(HUSPR_GROUPID grpId, u32 attr);
void MdMicSprInit(void);
void MdMicSprKill(void);
void MdMicDescWinCreate(void);
void MdMicDescWinKill(void);
void MdMicTimeSet(s32 time, s16 mdlId);
void MdMicTimeOff(void);
void MdMicTimeUpdate(OMOBJ *obj);
void MdMicTimeInit(void);
void MdMicTimeKill(void);
void MdMicHostItemThrowUpdate(OMOBJ *obj);
void MdMicHostItemHoldUpdate(OMOBJ *obj);
void MdMicHostItemThrowSet(void);
void MdMicHostReactUpdate(OMOBJ *obj);
void MdMicHostReactSet(void);
void MdMicHostFlyUpdate(OMOBJ *obj);
void MdMicHostFlySet(void);
void MdMicHostWalkUpdate(OMOBJ *obj);
s32 MdMicHostWalkSet(void);
void MdMicHostCreate(OMOBJ *obj);
void MdMicHostKill(OMOBJ *obj);
void MdMicPlayerJumpUpdate(OMOBJ *obj);
void MdMicPlayerJumpStart(void);
void MdMicPlayerScaleUpdate(OMOBJ *obj);
void MdMicPlayerAppear(void);
void MdMicCharMdlCreate(OMOBJ *obj);
void MdMicCharMdlKill(OMOBJ *obj);
void MdMicTitleFadeOut(OMOBJ *obj);
void MdMicTitleShow(void);
void MdMicTitleFadeOutStart(void);
void MdMicStageCreate(OMOBJ *obj);
void MdMicStageKill(OMOBJ *obj);
void MdMicDescFadeIn(s16 memberNo);
void MdMicDescFadeOutStart(void);
void MdMicDescInit(void);
void MdMicDescUpdate(OMOBJ *obj);
void MdMicPicSet(s16 picNo);
void MdMicPicSetNow(s16 picNo);
void MdMicPicFadeOut(void);
void MdMicPicFadeOutStart(void);
void MdMicPicUpdate(OMOBJ *obj);
void MdMicPicCreate(OMOBJ *obj);
void MdMicPicKill(OMOBJ *obj);
u32 MdMicPairMesGet(s16 a, s16 b);
void MdMicInfoWinMesSet(s16 winNo, u32 mess);
void MdMicInfoWinOpen(u32 mess0, u32 mess1);
void MdMicInfoWinClose(void);
void MdMicInfoWinCreate(void);
void MdMicInfoWinKill(void);
void MdMicIconAOnNow(s16 playerNo, s16 bank);
void MdMicIconAOn(s16 playerNo, s16 bank);
void MdMicIconAOff(s16 playerNo);
void MdMicIconABankSet(s16 playerNo, s16 bank);
void MdMicIconBOn(s16 playerNo, s16 bank);
void MdMicIconBOff(s16 playerNo);
void MdMicIconBBankSet(s16 playerNo, s16 bank);
void MdMicIconCOn(s16 teamNo, s16 bank);
void MdMicIconCOff(s16 teamNo);
void MdMicIconCBankSet(s16 teamNo, s16 bank);
void MdMicIconDOn(void);
void MdMicIconDOff(void);
void MdMicIconAllUpdate(OMOBJ *obj);
void MdMicIconInit(OMOBJ *obj);
void MdMicIconKill(void);
void MdMicMarkPosSet(s16 memberNo, HuVecF *pos, float ofsX, float ofsY);
void MdMicIconOpen(s16 no, HuVecF *pos, float ofsX, float ofsY);
void MdMicIconClose(s16 no);
void MdMicIconPush(s16 no);
void MdMicIconUpdate(void);
void MdMicIconCloseAll(void);
void MdMicMarkerPosSet(s16 no, HuVecF *pos);
void MdMicMarkerShow(int no, HuVecF *pos, s16 bank);
void MdMicMarkerHide(int no);
void MdMicMarkerUpdate(OMOBJ *obj);
void MdMicMarkerObjInit(OMOBJ *obj);
void MdMicMarkerObjKill(OMOBJ *obj);
s16 MdMicCursorFind(s16 cur, s16 dir1, s16 dir2, s16 dir3, s16 (*link)[9], s16 num);
s16 MdMicCursorDirFind(s16 cur, s16 (*link)[9], s16 dir, s16 num);
s16 MdMicCursorMove(s16 padNo, s16 *cur, s16 (*link)[9], s16 num);
void MdMicPanelAnimSet(s16 mdlNo, s16 animSlot, s16 animDataNo, s16 bank);
void MdMicPanelAnimSetAll(s16 mdlNo, s16 animDataNo);
void MdMicPanelPosSet(s16 mdlNo, HuVecF *pos, float scale);
void MdMicPanelSpinIn(s16 mdlNo, s16 time, s16 maxTime, HuVecF *pos, float scale);
void MdMicPanelSpinOut(s16 mdlNo, s16 time, s16 maxTime);
void MdMicPanelMove(s16 mdlNo, s16 time, s16 maxTime, HuVecF *end, float scaleEnd);
void MdMicPanelFlip(s16 mdlNo, s16 animBase, s16 animNo, s16 time, s16 maxTime, s16 turnNum);
void MdMicPanelFlipB(s16 mdlNo, s16 animBase, s16 animNo, s16 time, s16 maxTime, s16 turnNum, s16 hideF);
void MdMicPanelRotReset(s16 mdlNo, float rotY, s16 time, s16 maxTime);
void MdMicPanelStatSet(s16 stat);
s16 MdMicPanelStatGet(void);
s16 MdMicPanelTimeCheck(void);
void MdMicPanelFuncStart(OMOBJ_FUNC func);
void MdMicPanelInit(void);
void MdMicPanelKill(void);
void MdMicPlayerNumSelMain(OMOBJ *obj);
void MdMicPlayerNumSelStart(OMOBJ *obj);
void MdMicPlayerNumSelEnd(OMOBJ *obj);
void MdMicPlayerNumSelOpen(OMOBJ *obj);
void MdMicComModelOut(OMOBJ *obj);
void MdMicCharModelSpin(s16 charNo);
void MdMicCharModelRotReset(s16 charNo);
void MdMicCharSelMain(OMOBJ *obj);
void MdMicCharSelInit(OMOBJ *obj);
void MdMicCharSelClose(OMOBJ *obj);
void MdMicCharSelReset(OMOBJ *obj);
void MdMicComSelMain(OMOBJ *obj);
void MdMicComSelInit(OMOBJ *obj);
void MdMicComSelClose(OMOBJ *obj);
void MdMicComCharSelMain(OMOBJ *obj);
void MdMicComCharSelInit(OMOBJ *obj);
void MdMicComCharSelClose(OMOBJ *obj);
void MdMicCharSelOpen(OMOBJ *obj);
void MdMicPlayerMoveIn(OMOBJ *obj);
void MdMicHumanMoveIn(OMOBJ *obj);
void MdMicPlayerMoveInDesc(OMOBJ *obj);
void MdMicPlayerHide(OMOBJ *obj);
void MdMicCharAllHide(OMOBJ *obj);
void MdMicBoardFocus(s16 no);
void MdMicBoardUnfocus(s16 no);
void MdMicBoardSelUpdate(OMOBJ *obj);
void MdMicBoardSelStart(OMOBJ *obj);
void MdMicBoardRotReset(OMOBJ *obj);
void MdMicBoardAppear(OMOBJ *obj);
void MdMicPicClose(OMOBJ *obj);
void MdMicBoardDecide(OMOBJ *obj);
void MdMicMdlSpinHide(OMOBJ *obj);
void MdMicHandicapSelect(OMOBJ *obj);

/* effect.c functions used by mdmic.c */
void fn_1_3A528(s16 no, HuVecF *pos, s16 mode);
void fn_1_3C060(HuVecF *pos);
void fn_1_3C258(s16 no, HuVecF *pos, s16 dif);
void fn_1_3C554(s16 playerNo, HuVecF *pos, s16 dif, s16 mode);
void fn_1_3CAB8(s16 playerNo, HuVecF *pos, s16 mode, s16 dif);

extern s16 lbl_1_data_F56[5];
void MdMicHandicapSelectStart(OMOBJ *obj);
void MdMicHandicapSelectEnd(OMOBJ *obj);
void MdMicHandicapOpen(OMOBJ *obj);
void MdMicHandicapMoveIn(OMOBJ *obj);
void MdMicHandicapMoveOut(OMOBJ *obj);
void MdMicHandicapClose(OMOBJ *obj);
void MdMicItemMoveIn(OMOBJ *obj);
void MdMicPanelOut(OMOBJ *obj);
void MdMicPanelOutAll(OMOBJ *obj);
void MdMicItemMoveOut(OMOBJ *obj);
void MdMicStepEndA(OMOBJ *obj);
void MdMicPlayerOut(OMOBJ *obj);
void MdMicPlayerOutAll(OMOBJ *obj);
void MdMicStepEndB(OMOBJ *obj);
void MdMicStepEndC(OMOBJ *obj);
void MdMicTimePanelOut(OMOBJ *obj);
void MdMicTimePanelOutAll(OMOBJ *obj);
void MdMicStepEndD(OMOBJ *obj);
void MdMicTeamSelect(OMOBJ *obj);
void MdMicTeamSelectStart(OMOBJ *obj);
void MdMicTeamSelectEnd(OMOBJ *obj);
void MdMicTeamOpen(OMOBJ *obj);
void MdMicTeamReset(OMOBJ *obj);
void MdMicTeamDecide(OMOBJ *obj);
void MdMicTeamClose(OMOBJ *obj);
void MdMicItemFocus(s16 no);
void MdMicItemUnfocus(s16 no);
void MdMicItemSelect(OMOBJ *obj);
void MdMicItemSelectStart(OMOBJ *obj);
void MdMicItemRotReset(OMOBJ *obj);
void MdMicItemOpen(OMOBJ *obj);
void MdMicItemSpinOut(OMOBJ *obj);
void MdMicItemDecide(OMOBJ *obj);
void MdMicItemClose(OMOBJ *obj);
void MdMicAllKill(void);
void MdMicExitWait(OMOBJ *obj);
void MdMicExitCheck(OMOBJ *obj);
void MdMicMainProc(void);
void MdMicInit(void);
void fn_1_3B3E4(OMOBJMAN *objman);
void fn_1_3BE34(void);
void fn_1_3C9F8(void);

void fn_1_25550(OMOBJ *obj, MDMIC_CAMERA *camera);
void fn_1_258B4(OMOBJ *obj, MDMIC_CAMERA *camera);
void fn_1_25ADC(OMOBJ *obj, MDMIC_CAMERA *camera);
void fn_1_25B50(void);
s32 fn_1_262E8(void);
s16 fn_1_26364(void);
s16 fn_1_2666C(void);
s32 fn_1_27158(void);
s32 fn_1_272D4(void);
s16 fn_1_276E0(s16 backF);
s16 fn_1_29184(void);
s16 fn_1_29224(s16 resetF);
s16 fn_1_29E70(s16 *comNo, s16 *firstComNo, s16 *lastNo);
s16 fn_1_29FA4();
s16 fn_1_2B590(s16 hideF);
s16 fn_1_2B844(s16 hideF);
s16 fn_1_2BA88(s16 *comNo, s16 *firstComNo, s16 *lastNo);
s16 fn_1_2BBBC();
s16 fn_1_2CD28(s16 hideF);
s16 fn_1_2D06C(s16 backF);
s16 fn_1_2DD78(s16 backF);
s16 fn_1_2EE38(void);
s16 fn_1_2F9A4(void);
s16 fn_1_30510(void);
void fn_1_3107C(void);
s16 fn_1_31770(s16 backF);
s16 fn_1_32934(s16 backF);
s16 fn_1_33AD8(s16 backF);
s16 fn_1_34C78(); /* called with 0, which it never reads */

#endif
