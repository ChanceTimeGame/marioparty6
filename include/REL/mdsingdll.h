#ifndef _REL_MDSINGDLL_H
#define _REL_MDSINGDLL_H

#include "game/hu3d.h"
#include "game/window.h"
#include "game/sprite.h"
#include "game/object.h"
#include "game/process.h"
#include "game/animdata.h"

/* Types follow include/REL/mdminidll.h and mdpartydll.h: this REL shares their mode framework. */

/* lbl_1_data_AF4 */
typedef struct MdSingCharSlot_s {
    s16 link[8]; //0x00
    s16 owner; //0x10
} MDSING_CHARSLOT; //size 0x12

/* lbl_1_data_3A4: sprite creation table */
typedef struct MdSingSprData_s {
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
} MDSING_SPRDATA; //size 0x20

/* lbl_1_bss_1308: per-player setup */
typedef struct MdSingPlayer_s {
    s16 state; //0x00
    s16 unk2; //0x02
    s16 com; //0x04
    s16 comDif; //0x06
    s16 charNo; //0x08
    s16 padNo; //0x0A
    s16 handicap; //0x0C
} MDSING_PLAYER; //size 0xE

/* lbl_1_bss_1340 */
typedef struct MdSingRule_s {
    s16 ruleNo; //0x00
    s16 boardNo; //0x02 0-2: the three boards, 3: demo
    s16 comDif; //0x04
    s16 mgPack; //0x06
} MDSING_RULE; //size 0x8

typedef struct MdSingCamera_s MDSING_CAMERA;
typedef void (*MDSING_CAMERA_FUNC)(OMOBJ *obj, MDSING_CAMERA *camera);

/* lbl_1_bss_1348 */
struct MdSingCamera_s {
    OMOBJ *obj; //0x00
    HuVecF center; //0x04
    HuVecF centerEnd; //0x10
    HuVecF rot; //0x1C
    HuVecF rotEnd; //0x28
    float zoom; //0x34
    float zoomEnd; //0x38
    MDSING_CAMERA_FUNC func; //0x3C
    float time; //0x40
    u8 unk44[0xC]; //0x44
}; //size 0x50

/* lbl_1_bss_CF4, _DB4, _E14: quadratic Bezier paths */
typedef struct MdSingPath_s {
    s16 mode; //0x00
    HuVecF pos[3]; //0x04 start, mid, end
    float time; //0x28
    float maxTime; //0x2C
} MDSING_PATH; //size 0x30

/* lbl_1_bss_E74: models */
typedef struct MdSingModel_s {
    HU3D_MODELID mdlId; //0x00
    HU3D_ANIMID animId[4]; //0x02
    s16 unkA; //0x0A
    HuVecF pos; //0x0C
    HuVecF rot; //0x18
    HuVecF scale; //0x24
    s16 time; //0x30
    s16 unk32[3]; //0x32
} MDSING_MODEL; //size 0x38

/* lbl_1_data_0: the prizes listed on the results of a solo game, in list order */
typedef struct MdSingPrize_s {
    s16 flagNo; //0x00 GW_SINGLE_PRIZE_FLAG, -1 for lines without one
    s16 type; //0x02 -1 end, 0 prize, 1 heading, 10-19 lines computed from the game
    s32 mess; //0x04
    s32 helpMess; //0x08
    s16 num; //0x0C stars
} MDSING_PRIZE; //size 0x10

/* lbl_1_bss_880 (prizes), lbl_1_bss_480 (minigames): lines of the result lists */
typedef struct MdSingListLine_s {
    s32 mess; //0x00 -1 for an empty line
    s16 num; //0x04
    s16 colF; //0x06
} MDSING_LISTLINE; //size 0x8

/* lbl_1_bss_3E4: star model and number of a list line, [8] is the total */
typedef struct MdSingNum_s {
    HU3D_MODELID mdlId; //0x00
    HUSPR_GROUPID grpId; //0x02
    HUSPRID sprId[6]; //0x04
} MDSING_NUM; //size 0x10

/* .bss (definition order is the reverse of memory order) */
extern s32 lbl_1_bss_13A4[5];
extern HU3D_LIGHTID lbl_1_bss_13A0[1];
extern HUWINID lbl_1_bss_1398[4];
extern MDSING_CAMERA lbl_1_bss_1348;
extern MDSING_RULE lbl_1_bss_1340;
extern MDSING_PLAYER lbl_1_bss_1308[4];
extern ANIMDATA *lbl_1_bss_12A4[25];
extern HUSPR_GROUPID lbl_1_bss_1292[9];
extern HUSPRID lbl_1_bss_1258[29];
extern ANIMDATA *lbl_1_bss_11F4[25];
extern MDSING_MODEL lbl_1_bss_E74[16];
extern MDSING_PATH lbl_1_bss_E14[2];
extern MDSING_PATH lbl_1_bss_DB4[2];
extern MDSING_PATH lbl_1_bss_CF4[4];
extern HuVecF lbl_1_bss_CDC[2];
extern HuVecF lbl_1_bss_CAC[4];
extern float lbl_1_bss_C94[6];
extern HUWINID lbl_1_bss_C80[10];
extern MDSING_LISTLINE lbl_1_bss_880[128];
extern MDSING_LISTLINE lbl_1_bss_480[128];
extern s16 lbl_1_bss_47C[2];
extern ANIMDATA *lbl_1_bss_478;
extern HUSPR_GROUPID lbl_1_bss_474;
extern MDSING_NUM lbl_1_bss_3E4[9];
extern ANIMDATA *lbl_1_bss_3E0;
extern OMOBJ *lbl_1_bss_3DC;
extern s16 lbl_1_bss_3D8;
extern s16 lbl_1_bss_358[64];
extern HuVecF lbl_1_bss_58[64];
extern ANIMDATA *lbl_1_bss_54;
extern OMOBJ *lbl_1_bss_50;
extern s16 lbl_1_bss_4C;
extern s16 lbl_1_bss_4A;
extern s16 lbl_1_bss_48;
extern OMOBJ *lbl_1_bss_44;
extern s16 lbl_1_bss_40;
extern s16 lbl_1_bss_3E;
extern s16 lbl_1_bss_3C;
extern OMOBJ *lbl_1_bss_38;
extern s16 lbl_1_bss_34;
extern s16 lbl_1_bss_32;
extern s16 lbl_1_bss_30;
extern s32 lbl_1_bss_2C;
extern s32 lbl_1_bss_28;
extern OMOBJ *lbl_1_bss_24;
extern s16 lbl_1_bss_22;
extern s16 lbl_1_bss_20;
extern OMOBJ *lbl_1_bss_18[2];
extern OMOBJ *lbl_1_bss_14;
extern OMOBJ *lbl_1_bss_10;
extern OMOBJ *lbl_1_bss_C;
extern OMOBJ *lbl_1_bss_8;
extern OMOBJ *lbl_1_bss_4;
extern OMOBJMAN *lbl_1_bss_0;

/* .data */
extern MDSING_PRIZE lbl_1_data_0[50];
extern s32 lbl_1_data_320[3];
extern s32 lbl_1_data_32C[25];
extern s16 lbl_1_data_390[10];
extern MDSING_SPRDATA lbl_1_data_3A4[29];
extern s32 lbl_1_data_744[25];
extern HuVecF lbl_1_data_7A8[27];
extern s32 lbl_1_data_8EC;
extern s16 lbl_1_data_912[3];
extern s32 lbl_1_data_918[4];
extern s16 lbl_1_data_A98[2];
extern s32 lbl_1_data_A9C[3];
extern s16 lbl_1_data_AC8[6];
extern MDSING_CHARSLOT lbl_1_data_AF4[11];

/* part 1 functions are renamed; the old names stay usable */
#define fn_1_0 MdSingWinCallback
#define fn_1_1A4 MdSingUnlockInit
#define fn_1_250 MdSingCharDataLoad
#define fn_1_3A0 MdSingReadProc
#define fn_1_5E8 MdSingReadInit
#define fn_1_6B4 MdSingGameWorkSet
#define fn_1_B34 MdSingGameWorkSet2
#define fn_1_EA0 MdSingOvlGoto
#define fn_1_FEC MdSingARamDump
#define fn_1_10D0 MdSingARamFree
#define fn_1_1180 MdSingARamFreeReturn
#define fn_1_1230 MdSingBezier
#define fn_1_128C MdSingBezierV
#define fn_1_1494 MdSingSmooth
#define fn_1_14C4 MdSingSmoothV
#define fn_1_1608 MdSingSinLerp90
#define fn_1_16F0 MdSingLerp
#define fn_1_1734 MdSingModelMoveLook
#define fn_1_1A9C MdSingModelRotTurn
#define fn_1_1BDC MdSingModelMoveTurn
#define fn_1_205C MdSingCosLerp90
#define fn_1_2154 MdSingSinLerp180
#define fn_1_2228 MdSingModelBezierMove
#define fn_1_267C MdSingPlayerInit
#define fn_1_26FC MdSingCameraJump
#define fn_1_274C MdSingCameraStop
#define fn_1_279C MdSingCameraSmooth
#define fn_1_2A50 MdSingCameraFuncSet
#define fn_1_2A60 MdSingCameraDebug
#define fn_1_3170 MdSingCameraFuncCall
#define fn_1_31BC MdSingCameraUpdate
#define fn_1_328C MdSingCameraInit
#define fn_1_3428 MdSingCameraKill
#define fn_1_3484 MdSingLightInit
#define fn_1_35B0 MdSingLightKill
#define fn_1_35EC MdSingWinOpen
#define fn_1_365C MdSingWinClose
#define fn_1_36CC MdSingWinWait
#define fn_1_3708 MdSingWinChoiceGet
#define fn_1_37DC MdSingWinMesSet
#define fn_1_3898 MdSingWinInsertMesSet
#define fn_1_3908 MdSingWinInit
#define fn_1_3B30 MdSingWinKill
#define fn_1_3B8C MdSingMainWinOpen
#define fn_1_3CF8 MdSingMainWinClose
#define fn_1_3DB4 MdSingMainWinWait
#define fn_1_3E14 MdSingMainWinChoiceGet
#define fn_1_3F0C MdSingMainWinMesSet
#define fn_1_4144 MdSingMainWinInsertMesSet
#define fn_1_4338 MdSingHelpWinMesSet
#define fn_1_44E4 MdSingSubWinMesSet
#define fn_1_4690 MdSingHelpWinClose
#define fn_1_473C MdSingShadowInit
#define fn_1_47F0 MdSingShadowKill
#define fn_1_47F4 MdSingSprGrpAttrSet
#define fn_1_4874 MdSingSprGrpAttrReset
#define fn_1_48F4 MdSingSprInit
#define fn_1_4B40 MdSingSprKill
#define fn_1_4B44 MdSingHostItemThrowUpdate
#define fn_1_4F94 MdSingHostItemHoldUpdate
#define fn_1_5098 MdSingHostItemThrowSet
#define fn_1_514C MdSingHostAReactUpdate
#define fn_1_51F4 MdSingHostAReactSet
#define fn_1_5268 MdSingHostAFlyUpdate
#define fn_1_57E4 MdSingHostAFlySet
#define fn_1_595C MdSingHostAWalkUpdate
#define fn_1_5EF4 MdSingHostAWalkSet
#define fn_1_5FA0 MdSingHostACreate
#define fn_1_62B4 MdSingHostKill
#define fn_1_633C MdSingPlayerJumpUpdate
#define fn_1_68C0 MdSingPlayerJumpStart
#define fn_1_6A7C MdSingPlayerScaleUpdate
#define fn_1_6C48 MdSingPlayerAppear
#define fn_1_6E94 MdSingCharFootStep
#define fn_1_7134 MdSingCharMdlCreate
#define fn_1_73D4 MdSingCharMdlKill
#define fn_1_7484 MdSingTitleFadeOut
#define fn_1_7668 MdSingTitleShow
#define fn_1_778C MdSingTitleFadeOutStart
#define fn_1_77C0 MdSingStageCreate
#define fn_1_79D0 MdSingStageKill
#define fn_1_7A60 MdSingDescFadeIn
#define fn_1_7B64 MdSingDescFadeOutStart
#define fn_1_7B94 MdSingDescInit
#define fn_1_7BF4 MdSingDescUpdate
#define fn_1_7E3C MdSingPicSet
#define fn_1_7EE0 MdSingPicFadeOut
#define fn_1_7F34 MdSingPicUpdate
#define fn_1_842C MdSingPicCreate
#define fn_1_8670 MdSingPicKill
#define fn_1_876C MdSingIconAOn
#define fn_1_8858 MdSingIconAOff
#define fn_1_8880 MdSingMarkCreate
#define fn_1_8A80 MdSingMarkUpdate
#define fn_1_8B24 MdSingMarkKill
#define fn_1_8B28 MdSingMarkPosSet
#define fn_1_8BC0 MdSingIconOpen
#define fn_1_8CE4 MdSingIconClose
#define fn_1_8D40 MdSingIconPush
#define fn_1_8DB4 MdSingIconUpdate
#define fn_1_8ED8 MdSingIconCloseAll
#define fn_1_8F64 MdSingMarkerPosSet
#define fn_1_8FEC MdSingMarkerShow
#define fn_1_91C0 MdSingMarkerHide
#define fn_1_9258 MdSingMarkerUpdate
#define fn_1_9718 MdSingMarkerObjInit
#define fn_1_9910 MdSingMarkerObjKill
#define fn_1_9998 MdSingCursorFind
#define fn_1_9D80 MdSingCursorDirFind
#define fn_1_9E28 MdSingCursorMove
#define fn_1_A3A8 MdSingPanelAnimSet
#define fn_1_A450 MdSingPanelAnimSetAll
#define fn_1_A4DC MdSingPanelSpinIn
#define fn_1_A8E8 MdSingPanelSpinOut
#define fn_1_ACB8 MdSingPanelMove
#define fn_1_B2A8 MdSingPanelFlip
#define fn_1_B630 MdSingPanelRotReset
#define fn_1_B898 MdSingPanelStatSet
#define fn_1_B8B0 MdSingPanelStatGet
#define fn_1_B8C8 MdSingPanelTimeCheck
#define fn_1_B900 MdSingPanelFuncStart
#define fn_1_B998 MdSingPanelInit
#define fn_1_BBC8 MdSingPanelKill
#define fn_1_BCA4 MdSingCharModelSpin
#define fn_1_BD40 MdSingCharModelRotReset
#define fn_1_BDA8 MdSingCharSelMain
#define fn_1_C264 MdSingCharSelInit
#define fn_1_C4C8 MdSingCharSelClose
#define fn_1_C614 MdSingCharSelReset
#define fn_1_C724 MdSingComCharSelMain
#define fn_1_CB8C MdSingComCharSelInit
#define fn_1_CE2C MdSingComCharSelClose
#define fn_1_CF94 MdSingCharSelOpen
#define fn_1_D57C MdSingCharSelOutB
#define fn_1_DE98 MdSingPlayerHide
#define fn_1_E290 MdSingComModelOut
#define fn_1_E688 MdSingBoardFocus
#define fn_1_E9A8 MdSingBoardUnfocus
#define fn_1_EA7C MdSingBoardSelUpdate
#define fn_1_F15C MdSingBoardSelStart
#define fn_1_F3C8 MdSingBoardRotReset
#define fn_1_F6D0 MdSingBoardAppear
#define fn_1_FCC8 MdSingBoardSelWait
#define fn_1_FD5C MdSingBoardDecide
#define fn_1_10744 MdSingMdlSpinHide
#define fn_1_14DA8 MdSingRuleSelectStart
#define fn_1_15198 MdSingRuleSelectEnd
#define fn_1_15280 MdSingRuleOpen
#define fn_1_1750C MdSingAllKill
#define fn_1_1791C MdSingExitWait
#define fn_1_17958 MdSingExitCheck
#define fn_1_179B0 MdSingExitExec
#define fn_1_16E70 MdSingRuleClose
#define fn_1_10B18 MdSingRulePlayerMoveIn
#define fn_1_119E8 MdSingRuleDecide
#define fn_1_1241C MdSingRulePlayerClose
#define fn_1_12E68 MdSingRulePlayerMoveOut
#define fn_1_13D38 MdSingRuleSelectMain
#define fn_1_15AC4 MdSingRuleMoveIn
#define fn_1_164A8 MdSingRuleMoveOut
#define fn_1_17D38 MdSingInit
#define fn_1_188C0 MdSingRetryProc
#define fn_1_18A18 MdSingRetryInit
#define fn_1_18A98 MdSingDataClose

/* functions of mdsing.c in reference order */
/* part 1 */
void MdSingWinCallback(HUWINID winId, u32 mess, s16 no);
void MdSingUnlockInit(void);
void MdSingCharDataLoad(void);
void MdSingReadProc(void);
void MdSingReadInit(void);
void MdSingGameWorkSet(void);
void MdSingGameWorkSet2(void);
void MdSingOvlGoto(void);
void MdSingARamDump(void);
void MdSingARamFree(void);
void MdSingARamFreeReturn(void);
float MdSingBezier(float a, float b, float c, float t);
void MdSingBezierV(HuVecF *out, float t, HuVecF *a, HuVecF *b, HuVecF *c);
float MdSingSmooth(float cur, float target, float speed);
void MdSingSmoothV(HuVecF *cur, HuVecF *target, float speed);
float MdSingSinLerp90(float start, float end, float time, float maxTime);
float MdSingLerp(float start, float end, float time, float maxTime);
void MdSingModelMoveLook(HU3D_MODELID mdlId, HuVecF *start, HuVecF *end, float time, float maxTime);
void MdSingModelRotTurn(HU3D_MODELID mdlId, float rotY);
void MdSingModelMoveTurn(HU3D_MODELID mdlId, HuVecF *start, HuVecF *end, float time, float maxTime, float rotY);
float MdSingCosLerp90(float start, float end, float time, float maxTime);
float MdSingSinLerp180(float start, float end, float time, float maxTime);
void MdSingModelBezierMove(HU3D_MODELID mdlId, HuVecF *a, HuVecF *b, HuVecF *c, float time, float maxTime);
void MdSingPlayerInit(void);
void MdSingCameraJump(MDSING_CAMERA *camera);
void MdSingCameraStop(MDSING_CAMERA *camera);
void MdSingCameraSmooth(MDSING_CAMERA *camera, float speed);
void MdSingCameraFuncSet(MDSING_CAMERA_FUNC func);
void MdSingCameraDebug(OMOBJ *obj, MDSING_CAMERA *camera);
void MdSingCameraFuncCall(OMOBJ *obj, MDSING_CAMERA *camera);
void MdSingCameraUpdate(OMOBJ *obj);
void MdSingCameraInit(MDSING_CAMERA_FUNC func);
void MdSingCameraKill(void);
void MdSingLightInit(void);
void MdSingLightKill(void);
void MdSingWinOpen(s16 winNo);
void MdSingWinClose(s16 winNo);
void MdSingWinWait(s16 winNo);
s16 MdSingWinChoiceGet(s16 winNo, s16 mode);
void MdSingWinMesSet(s16 winNo, s32 mess, s16 speed);
void MdSingWinInsertMesSet(s16 winNo, s32 mess, s16 insertNo);
void MdSingWinInit(void);
void MdSingWinKill(void);
void MdSingMainWinOpen(s16 winNo);
void MdSingMainWinClose(void);
void MdSingMainWinWait(void);
s16 MdSingMainWinChoiceGet(s16 mode);
void MdSingMainWinMesSet(s16 winNo, s32 mess, s16 speed);
void MdSingMainWinInsertMesSet(s16 winNo, s32 mess, s16 insertNo);
void MdSingHelpWinMesSet(s32 mess);
void MdSingSubWinMesSet(s32 mess);
void MdSingHelpWinClose(void);
void MdSingShadowInit(void);
void MdSingShadowKill(void);
void MdSingSprGrpAttrSet(HUSPR_GROUPID grpId, u32 attr);
void MdSingSprGrpAttrReset(HUSPR_GROUPID grpId, u32 attr);
void MdSingSprInit(void);
void MdSingSprKill(void);
void MdSingHostItemThrowUpdate(OMOBJ *obj);
void MdSingHostItemHoldUpdate(OMOBJ *obj);
void MdSingHostItemThrowSet(void);
void MdSingHostAReactUpdate(OMOBJ *obj);
void MdSingHostAReactSet(void);
void MdSingHostAFlyUpdate(OMOBJ *obj);
void MdSingHostAFlySet(void);
void MdSingHostAWalkUpdate(OMOBJ *obj);
s32 MdSingHostAWalkSet(void);
void MdSingHostACreate(OMOBJ *obj);
void MdSingHostKill(OMOBJ *obj);
void MdSingPlayerJumpUpdate(OMOBJ *obj);
void MdSingPlayerJumpStart(void);
void MdSingPlayerScaleUpdate(OMOBJ *obj);
void MdSingPlayerAppear(void);
void MdSingCharFootStep(OMOBJ *obj);
void MdSingCharMdlCreate(OMOBJ *obj);
void MdSingCharMdlKill(OMOBJ *obj);
void MdSingTitleFadeOut(OMOBJ *obj);
void MdSingTitleShow(void);
void MdSingTitleFadeOutStart(void);
void MdSingStageCreate(OMOBJ *obj);
void MdSingStageKill(OMOBJ *obj);
void MdSingDescFadeIn(s16 memberNo);
void MdSingDescFadeOutStart(void);
void MdSingDescInit(void);
void MdSingDescUpdate(OMOBJ *obj);
void MdSingPicSet(s16 picNo);
void MdSingPicFadeOut(void);
void MdSingPicUpdate(OMOBJ *obj);
void MdSingPicCreate(OMOBJ *obj);
void MdSingPicKill(OMOBJ *obj);
void MdSingIconAOn(s16 playerNo, s16 bank);
void MdSingIconAOff(s16 playerNo);
void MdSingMarkCreate(OMOBJ *obj);
void MdSingMarkUpdate(OMOBJ *obj);
void MdSingMarkKill(void);
void MdSingMarkPosSet(s16 memberNo, HuVecF *pos, float ofsX, float ofsY);
void MdSingIconOpen(s16 no, HuVecF *pos, float ofsX, float ofsY);
void MdSingIconClose(s16 no);
void MdSingIconPush(s16 no);
void MdSingIconUpdate(void);
void MdSingIconCloseAll(void);
void MdSingMarkerPosSet(s16 no, HuVecF *pos);
void MdSingMarkerShow(int no, HuVecF *pos, s16 bank);
void MdSingMarkerHide(int no);
void MdSingMarkerUpdate(OMOBJ *obj);
void MdSingMarkerObjInit(OMOBJ *obj);
void MdSingMarkerObjKill(OMOBJ *obj);
s16 MdSingCursorFind(s16 cur, s16 dir1, s16 dir2, s16 dir3, s16 (*link)[9], s16 num);
s16 MdSingCursorDirFind(s16 cur, s16 (*link)[9], s16 dir, s16 num);
s16 MdSingCursorMove(s16 padNo, s16 *cur, s16 (*link)[9], s16 num);
void MdSingPanelAnimSet(s16 mdlNo, s16 animSlot, s16 animDataNo, s16 bank);
void MdSingPanelAnimSetAll(s16 mdlNo, s16 animDataNo);
void MdSingPanelSpinIn(s16 mdlNo, s16 time, s16 maxTime, HuVecF *pos, float scale);
void MdSingPanelSpinOut(s16 mdlNo, s16 time, s16 maxTime);
void MdSingPanelMove(s16 mdlNo, s16 time, s16 maxTime, HuVecF *end, float scaleEnd);
void MdSingPanelFlip(s16 mdlNo, s16 animBase, s16 animNo, s16 time, s16 maxTime, s16 turnNum);
void MdSingPanelRotReset(s16 mdlNo, float rotY, s16 time, s16 maxTime);
void MdSingPanelStatSet(s16 stat);
s16 MdSingPanelStatGet(void);
s16 MdSingPanelTimeCheck(void);
void MdSingPanelFuncStart(OMOBJ_FUNC func);
void MdSingPanelInit(void);
void MdSingPanelKill(void);
void MdSingCharModelSpin(s16 charNo);
void MdSingCharModelRotReset(s16 charNo);
void MdSingCharSelMain(OMOBJ *obj);
void MdSingCharSelInit(OMOBJ *obj);
void MdSingCharSelClose(OMOBJ *obj);
void MdSingCharSelReset(OMOBJ *obj);
void MdSingComCharSelMain(OMOBJ *obj);
void MdSingComCharSelInit(OMOBJ *obj);
void MdSingComCharSelClose(OMOBJ *obj);
void MdSingCharSelOpen(OMOBJ *obj);
void MdSingCharSelOutB(OMOBJ *obj);
void MdSingPlayerHide(OMOBJ *obj);
void MdSingComModelOut(OMOBJ *obj);
void MdSingBoardFocus(s16 no);
void MdSingBoardUnfocus(s16 no);
void MdSingBoardSelUpdate(OMOBJ *obj);
void MdSingBoardSelStart(OMOBJ *obj);
void MdSingBoardRotReset(OMOBJ *obj);
void MdSingBoardAppear(OMOBJ *obj);
void MdSingBoardSelWait(OMOBJ *obj);
void MdSingBoardDecide(OMOBJ *obj);
void MdSingMdlSpinHide(OMOBJ *obj);
void MdSingRulePlayerMoveIn(OMOBJ *obj);
void MdSingRuleDecide(OMOBJ *obj);
void MdSingRulePlayerClose(OMOBJ *obj);
void MdSingRulePlayerMoveOut(OMOBJ *obj);
void MdSingRuleSelectMain(OMOBJ *obj);
void MdSingRuleSelectStart(OMOBJ *obj);
void MdSingRuleSelectEnd(OMOBJ *obj);
void MdSingRuleOpen(OMOBJ *obj);
void MdSingRuleMoveIn(OMOBJ *obj);
void MdSingRuleMoveOut(OMOBJ *obj);
void MdSingAllKill(void);
void MdSingExitWait(OMOBJ *obj);
void MdSingExitCheck(OMOBJ *obj);
void MdSingExitExec(void);
void MdSingInit(void);
void MdSingRetryProc(void);
void MdSingRetryInit(void);
void MdSingDataClose(void);
void MdSingRuleClose(OMOBJ *obj);
/* part 2 */
void fn_1_18DB0(OMOBJ *obj, MDSING_CAMERA *camera);
void fn_1_19114(OMOBJ *obj, MDSING_CAMERA *camera);
void fn_1_1933C(OMOBJ *obj, MDSING_CAMERA *camera);
void fn_1_193B0(void);
s32 fn_1_19570(void);
s32 fn_1_19748(void);
s16 fn_1_19A20(void);
s16 fn_1_19D28(void);
s32 fn_1_1A494(void);
s32 fn_1_1A610(void);
s16 fn_1_1AA1C(s16 backF);
s16 fn_1_1B5EC(s16 flag);
s16 fn_1_1C138(s16 backF);
s16 fn_1_1C3A8(s16 backF);
s16 fn_1_1D174(void);
void fn_1_1DCE0(void);
s16 fn_1_1E104(s16 backF);
void fn_1_1F30C(void);
s16 fn_1_20624(s16 flag);
void fn_1_21940(void);
void fn_1_229D8(void);
void fn_1_22C9C(void);
void fn_1_22CF4(HU3D_MODELID mdlId, HuVecF *base, float x, float y);
void fn_1_22DF4(HUSPR_GROUPID grpId, s32 memberNo, s16 value);
void fn_1_22F48(HUSPR_GROUPID grpId, s32 memberNo, s16 value);
void fn_1_23164(s16 no, s16 value);
void fn_1_23498(s16 value);
void fn_1_23874(OMOBJ *obj);
void fn_1_23924(float ofsY);
void fn_1_23C24(OMOBJ *obj);
void fn_1_24674(OMOBJ *obj);
void fn_1_246F8(OMOBJ *obj);
/* part 3 */
void fn_1_24B1C(s16 num);
void fn_1_24BC8(OMOBJ *obj);
void fn_1_24CC8(OMOBJ *obj);
void fn_1_24D44(OMOBJ *obj);
void fn_1_24FA8(void);
void fn_1_24FDC(OMOBJ *obj);
void fn_1_251D8(void);
void fn_1_2542C(OMOBJ *obj);
void fn_1_25648(OMOBJ *obj);
s16 fn_1_256A8(void);
void fn_1_256C8(void);
void fn_1_25BF4(void);
void fn_1_25D48(void);
void fn_1_25FD4(void);
void fn_1_26DFC(void);
void fn_1_282C0(void);
void fn_1_28568(void);
s16 fn_1_28828(void);
s16 fn_1_28B78(void);
s16 fn_1_2987C(void);
void fn_1_2A4F4(void);
s16 fn_1_2A81C(void);
s16 fn_1_2AD60(void);
s16 fn_1_2C158(void);

/* @@EFFECT@@ effect.c functions used by mdsing.c */
void fn_1_34958(void);
void fn_1_34A18(HuVecF *pos);
void fn_1_323A8(s16 no, HuVecF *pos, s16 mode);
void fn_1_33264(OMOBJMAN *objman);
void fn_1_33FC0(HuVecF *pos);
void fn_1_341B8(s16 no, HuVecF *pos, s16 dif);
void fn_1_33D84(void);
void fn_1_344B4(s16 playerNo, HuVecF *pos, s16 dif, s16 mode);
void fn_1_34FA4(s16 playerNo, HuVecF *pos, s16 mode, s16 dif);
/* @@END@@ */

#endif
