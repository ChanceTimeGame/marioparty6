#ifndef _REL_MDMINIDLL_H
#define _REL_MDMINIDLL_H

#include "game/hu3d.h"
#include "game/window.h"
#include "game/sprite.h"
#include "game/object.h"
#include "game/process.h"
#include "game/animdata.h"

/* Types follow include/REL/mdpartydll.h: this REL shares the mode framework with mdpartydll. */

/* lbl_1_data_89A (part 3) */
typedef struct MdMiniCharSlot_s {
    s16 link[8]; //0x00
    s16 owner; //0x10
} MDMINI_CHARSLOT; //size 0x12

/* lbl_1_data_114: sprite creation table */
typedef struct MdMiniSprData_s {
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
} MDMINI_SPRDATA; //size 0x20

/* lbl_1_bss_7CC: per-player setup */
typedef struct MdMiniPlayer_s {
    s16 state; //0x00
    s16 unk2; //0x02
    s16 com; //0x04
    s16 comDif; //0x06
    s16 charNo; //0x08
    s16 padNo; //0x0A
    s16 handicap; //0x0C
} MDMINI_PLAYER; //size 0xE

/* lbl_1_bss_804 */
typedef struct MdMiniRule_s {
    s16 playerNum; //0x00 human players
    s16 modeNo; //0x02 0 free play, 1 battle, 2 bingo, 3 tournament, 4 decathlon, 5 rensho
} MDMINI_RULE; //size 0x4

typedef struct MdMiniCamera_s MDMINI_CAMERA;
typedef void (*MDMINI_CAMERA_FUNC)(OMOBJ *obj, MDMINI_CAMERA *camera);

/* lbl_1_bss_808 */
struct MdMiniCamera_s {
    OMOBJ *obj; //0x00
    HuVecF center; //0x04
    HuVecF centerEnd; //0x10
    HuVecF rot; //0x1C
    HuVecF rotEnd; //0x28
    float zoom; //0x34
    float zoomEnd; //0x38
    MDMINI_CAMERA_FUNC func; //0x3C
    float time; //0x40
    u8 unk44[0xC]; //0x44
}; //size 0x50

/* lbl_1_bss_B0, _170, _1D0: quadratic Bezier paths */
typedef struct MdMiniPath_s {
    s16 mode; //0x00
    HuVecF pos[3]; //0x04 start, mid, end
    float time; //0x28
    float maxTime; //0x2C
} MDMINI_PATH; //size 0x30

/* lbl_1_bss_230: models */
typedef struct MdMiniModel_s {
    HU3D_MODELID mdlId; //0x00
    HU3D_ANIMID animId[4]; //0x02
    s16 unkA; //0x0A
    HuVecF pos; //0x0C
    HuVecF rot; //0x18
    HuVecF scale; //0x24
    s16 time; //0x30
    s16 unk32[3]; //0x32
} MDMINI_MODEL; //size 0x38

/* .bss (definition order is the reverse of memory order) */
extern s32 lbl_1_bss_864[5];
extern HU3D_LIGHTID lbl_1_bss_860[2];
extern HUWINID lbl_1_bss_858[4];
extern MDMINI_CAMERA lbl_1_bss_808;
extern MDMINI_RULE lbl_1_bss_804;
extern MDMINI_PLAYER lbl_1_bss_7CC[4];
extern ANIMDATA *lbl_1_bss_764[26];
extern HUSPR_GROUPID lbl_1_bss_752[9];
extern HUSPRID lbl_1_bss_71C[27];
extern ANIMDATA *lbl_1_bss_6C8[21];
extern MDMINI_MODEL lbl_1_bss_230[21];
extern MDMINI_PATH lbl_1_bss_1D0[2];
extern MDMINI_PATH lbl_1_bss_170[2];
extern MDMINI_PATH lbl_1_bss_B0[4];
extern HuVecF lbl_1_bss_80[4];
extern HuVecF lbl_1_bss_50[4];
extern float lbl_1_bss_38[6];
extern s16 lbl_1_bss_34;
extern OMOBJ *lbl_1_bss_30;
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
extern OMOBJMAN *lbl_1_bss_4;
extern s16 lbl_1_bss_0;

/* .data, HEAD (before PART1) */
extern s16 lbl_1_data_0[23];
extern s16 lbl_1_data_2E[11];
extern s16 lbl_1_data_44[12];
extern s16 lbl_1_data_5C[16];
extern s16 lbl_1_data_7C[11];
extern s32 lbl_1_data_94;
extern s32 lbl_1_data_98[26];
extern s16 lbl_1_data_100[10];
extern MDMINI_SPRDATA lbl_1_data_114[27];
extern s32 lbl_1_data_474[21];
extern HuVecF lbl_1_data_4C8[38];
extern s32 lbl_1_data_690;
/* .data, PART1 (after the strings before them) */
extern s16 lbl_1_data_6B6[6];
extern s16 lbl_1_data_82C[2];
extern s32 lbl_1_data_830[3];
extern s16 lbl_1_data_86E[6]; /* defined by part 2 */
extern MDMINI_CHARSLOT lbl_1_data_89A[11]; /* defined by part 2 */
/* .data from 0x83C on (strings, lbl_1_data_86E, _89A) belongs to the part whose function uses it first */

/* Part 1 functions are renamed; old names stay usable */
#define fn_1_0 MdMiniWinCallback
#define fn_1_1A4 MdMiniMgUnlockCheck
#define fn_1_558 MdMiniUnlockInit
#define fn_1_6CC MdMiniCharDataLoad
#define fn_1_81C MdMiniReadProc
#define fn_1_A4C MdMiniReadInit
#define fn_1_B18 MdMiniARamFree
#define fn_1_BD0 MdMiniARamFreeReturn
#define fn_1_C90 MdMiniGameWorkSet
#define fn_1_F10 MdMiniOvlGoto
#define fn_1_10AC MdMiniBezier
#define fn_1_1108 MdMiniBezierV
#define fn_1_1310 MdMiniSmooth
#define fn_1_1340 MdMiniSmoothV
#define fn_1_1484 MdMiniSinLerp90
#define fn_1_156C MdMiniLerp
#define fn_1_15B0 MdMiniModelMoveLook
#define fn_1_1918 MdMiniModelRotTurn
#define fn_1_1A58 MdMiniModelMoveTurn
#define fn_1_1ED8 MdMiniSinLerp180
#define fn_1_1FAC MdMiniModelBezierMove
#define fn_1_2400 MdMiniPlayerInit
#define fn_1_2460 MdMiniPlayerComSet
#define fn_1_2514 MdMiniCameraJump
#define fn_1_2564 MdMiniCameraStop
#define fn_1_25B4 MdMiniCameraSmooth
#define fn_1_2868 MdMiniCameraFuncSet
#define fn_1_2878 MdMiniCameraDebug
#define fn_1_2F88 MdMiniCameraFuncCall
#define fn_1_2FD4 MdMiniCameraUpdate
#define fn_1_30A4 MdMiniCameraInit
#define fn_1_3240 MdMiniCameraKill
#define fn_1_329C MdMiniLightInit
#define fn_1_33C8 MdMiniLightKill
#define fn_1_3404 MdMiniWinOpen
#define fn_1_3474 MdMiniWinClose
#define fn_1_34E4 MdMiniWinWait
#define fn_1_3520 MdMiniWinChoiceGet
#define fn_1_35F4 MdMiniWinMesSet
#define fn_1_36B0 MdMiniWinInsertMesSet
#define fn_1_3720 MdMiniWinInit
#define fn_1_3948 MdMiniWinKill
#define fn_1_39A4 MdMiniMainWinOpen
#define fn_1_3B10 MdMiniMainWinClose
#define fn_1_3BCC MdMiniMainWinWait
#define fn_1_3C2C MdMiniMainWinChoiceGet
#define fn_1_3D24 MdMiniMainWinMesSet
#define fn_1_3F5C MdMiniMainWinInsertMesSet
#define fn_1_4150 MdMiniHelpWinMesSet
#define fn_1_42D4 MdMiniHelpWinClose
#define fn_1_4380 MdMiniShadowInit
#define fn_1_4434 MdMiniShadowKill
#define fn_1_4438 MdMiniSprGrpAttrSet
#define fn_1_44B8 MdMiniSprGrpAttrReset
#define fn_1_4538 MdMiniSprInit
#define fn_1_478C MdMiniSprKill
#define fn_1_4EB4 MdMiniHostBFlyUpdate
#define fn_1_5434 MdMiniHostBFlySet
#define fn_1_4D98 MdMiniHostBReactUpdate
#define fn_1_4E40 MdMiniHostBReactSet
#define fn_1_55B0 MdMiniHostBWalkUpdate
#define fn_1_5B48 MdMiniHostBWalkSet
#define fn_1_6B74 MdMiniCharMdlCreate
#define fn_1_6D14 MdMiniCharMdlKill
#define fn_1_6DC4 MdMiniTitleFadeOut
#define fn_1_6F58 MdMiniTitleShow
#define fn_1_7014 MdMiniTitleFadeOutStart
#define fn_1_7048 MdMiniStageCreate
#define fn_1_7280 MdMiniDescFadeIn
#define fn_1_7384 MdMiniDescFadeOutStart
#define fn_1_73B4 MdMiniDescInit
#define fn_1_7414 MdMiniDescUpdate
#define fn_1_71E8 MdMiniStageKill
#define fn_1_68F0 MdMiniPlayerAppear
#define fn_1_66F4 MdMiniPlayerScaleUpdate
#define fn_1_6520 MdMiniPlayerJumpStart
#define fn_1_5F6C MdMiniPlayerJumpUpdate
#define fn_1_5EC0 MdMiniHostKill
#define fn_1_5BF4 MdMiniHostBCreate
#define fn_1_4CE4 MdMiniHostItemThrowSet
#define fn_1_4BE0 MdMiniHostItemHoldUpdate
#define fn_1_4790 MdMiniHostItemThrowUpdate

/* global functions of mdmini.c in reference order (other parts: signatures from the mdpartydll/mdseldll/mdpresultdll/mdbankdll function each duplicates; new functions are declared by their owner) */
/* part 1 */
void MdMiniWinCallback(HUWINID winId, u32 mess, s16 no);
s16 MdMiniMgUnlockCheck(s16 mode);
void MdMiniUnlockInit(void);
void MdMiniCharDataLoad(void);
void MdMiniReadProc(void);
void MdMiniReadInit(void);
void MdMiniARamFree(void);
void MdMiniARamFreeReturn(void);
void MdMiniGameWorkSet(void);
void MdMiniOvlGoto(void);
float MdMiniBezier(float a, float b, float c, float t);
void MdMiniBezierV(HuVecF *out, float t, HuVecF *a, HuVecF *b, HuVecF *c);
float MdMiniSmooth(float cur, float target, float speed);
void MdMiniSmoothV(HuVecF *cur, HuVecF *target, float speed);
float MdMiniSinLerp90(float start, float end, float time, float maxTime);
float MdMiniLerp(float start, float end, float time, float maxTime);
void MdMiniModelMoveLook(HU3D_MODELID mdlId, HuVecF *start, HuVecF *end, float time, float maxTime);
void MdMiniModelRotTurn(HU3D_MODELID mdlId, float rotY);
void MdMiniModelMoveTurn(HU3D_MODELID mdlId, HuVecF *start, HuVecF *end, float time, float maxTime, float rotY);
float MdMiniSinLerp180(float start, float end, float time, float maxTime);
void MdMiniModelBezierMove(HU3D_MODELID mdlId, HuVecF *a, HuVecF *b, HuVecF *c, float time, float maxTime);
void MdMiniPlayerInit(void);
void MdMiniPlayerComSet(void);
void MdMiniCameraJump(MDMINI_CAMERA *camera);
void MdMiniCameraStop(MDMINI_CAMERA *camera);
void MdMiniCameraSmooth(MDMINI_CAMERA *camera, float speed);
void MdMiniCameraFuncSet(MDMINI_CAMERA_FUNC func);
void MdMiniCameraDebug(OMOBJ *obj, MDMINI_CAMERA *camera);
void MdMiniCameraFuncCall(OMOBJ *obj, MDMINI_CAMERA *camera);
void MdMiniCameraUpdate(OMOBJ *obj);
void MdMiniCameraInit(MDMINI_CAMERA_FUNC func);
void MdMiniCameraKill(void);
void MdMiniLightInit(void);
void MdMiniLightKill(void);
void MdMiniWinOpen(s16 winNo);
void MdMiniWinClose(s16 winNo);
void MdMiniWinWait(s16 winNo);
s16 MdMiniWinChoiceGet(s16 winNo, s16 mode);
void MdMiniWinMesSet(s16 winNo, s32 mess, s16 speed);
void MdMiniWinInsertMesSet(s16 winNo, s32 mess, s16 insertNo);
void MdMiniWinInit(void);
void MdMiniWinKill(void);
void MdMiniMainWinOpen(s16 winNo);
void MdMiniMainWinClose(void);
void MdMiniMainWinWait(void);
s16 MdMiniMainWinChoiceGet(s16 mode);
void MdMiniMainWinMesSet(s16 winNo, s32 mess, s16 speed);
void MdMiniMainWinInsertMesSet(s16 winNo, s32 mess, s16 insertNo);
void MdMiniHelpWinMesSet(s32 mess);
void MdMiniHelpWinClose(void);
void MdMiniShadowInit(void);
void MdMiniShadowKill(void);
void MdMiniSprGrpAttrSet(HUSPR_GROUPID grpId, u32 attr);
void MdMiniSprGrpAttrReset(HUSPR_GROUPID grpId, u32 attr);
void MdMiniSprInit(void);
void MdMiniSprKill(void);
void fn_1_4D98(OMOBJ *obj);
void fn_1_4E40(void);
void MdMiniHostBFlyUpdate(OMOBJ *obj);
void MdMiniHostBFlySet(void);
void MdMiniHostBWalkUpdate(OMOBJ *obj);
s32 MdMiniHostBWalkSet(void);
void MdMiniCharMdlCreate(OMOBJ *obj);
void MdMiniCharMdlKill(OMOBJ *obj);
void MdMiniTitleFadeOut(OMOBJ *obj);
void MdMiniTitleShow(void);
void MdMiniTitleFadeOutStart(void);
void MdMiniStageCreate(OMOBJ *obj);
void MdMiniDescFadeIn(s16 memberNo);
void MdMiniDescFadeOutStart(void);
void MdMiniDescInit(void);
void MdMiniDescUpdate(OMOBJ *obj);
/* part 2 (from wt-ma02) */
/* part 2 functions are renamed; old names stay usable (for the unit header) */
#define fn_1_765C MdMiniPicSet
#define fn_1_7700 MdMiniPicFadeOut
#define fn_1_7754 MdMiniPicUpdate
#define fn_1_7C4C MdMiniPicCreate
#define fn_1_7E90 MdMiniPicKill
#define fn_1_809C MdMiniIconAOn
#define fn_1_8188 MdMiniIconAOff
#define fn_1_81B0 MdMiniIconABankSet
#define fn_1_84D8 MdMiniMarkPosSet
#define fn_1_8570 MdMiniIconOpen
#define fn_1_8694 MdMiniIconClose
#define fn_1_86F0 MdMiniIconPush
#define fn_1_8764 MdMiniIconUpdate
#define fn_1_8888 MdMiniIconCloseAll
#define fn_1_8914 MdMiniMarkerPosSet
#define fn_1_899C MdMiniMarkerShow
#define fn_1_8B70 MdMiniMarkerHide
#define fn_1_8C08 MdMiniMarkerUpdate
#define fn_1_90C8 MdMiniMarkerObjInit
#define fn_1_92C0 MdMiniMarkerObjKill
#define fn_1_9348 MdMiniCursorFind
#define fn_1_9730 MdMiniCursorDirFind
#define fn_1_97D8 MdMiniCursorMove
#define fn_1_9D58 MdMiniPanelAnimSet
#define fn_1_9E00 MdMiniPanelAnimSetAll
#define fn_1_9F24 MdMiniPanelSpinIn
#define fn_1_A330 MdMiniPanelSpinOut
#define fn_1_A700 MdMiniPanelMove
#define fn_1_ACF0 MdMiniPanelFlip
#define fn_1_B078 MdMiniPanelRotReset
#define fn_1_B2E0 MdMiniPanelStatSet
#define fn_1_B2F8 MdMiniPanelStatGet
#define fn_1_B310 MdMiniPanelTimeCheck
#define fn_1_B348 MdMiniPanelFuncStart
#define fn_1_B3E0 MdMiniPanelInit
#define fn_1_B610 MdMiniPanelKill
#define fn_1_B6EC MdMiniPlayerNumSelExec
#define fn_1_C6A8 MdMiniPlayerNumSelStart
#define fn_1_C6D8 MdMiniPlayerNumSelEnd
#define fn_1_C770 MdMiniPlayerNumOpenExec
#define fn_1_D09C MdMiniComModelOut
#define fn_1_D450 MdMiniCharModelSpin
#define fn_1_D4EC MdMiniCharModelRotReset
#define fn_1_D554 MdMiniCharSelMain
#define fn_1_DD00 MdMiniCharSelInit
#define fn_1_DF64 MdMiniCharSelClose
#define fn_1_E0B0 MdMiniCharSelReset
#define fn_1_E1C0 MdMiniComSelMain
#define fn_1_F0A8 MdMiniComSelInit

/* part 2 prototypes (for the unit header) */
void MdMiniPicSet(s16 picNo);
void MdMiniPicFadeOut(void);
void MdMiniPicUpdate(OMOBJ *obj);
void MdMiniPicCreate(OMOBJ *obj);
void MdMiniPicKill(OMOBJ *obj);
void fn_1_7F8C(s16 playerNo, s16 bank);
void MdMiniIconAOn(s16 playerNo, s16 bank);
void MdMiniIconAOff(s16 playerNo);
void MdMiniIconABankSet(s16 playerNo, s16 bank);
void fn_1_81FC(OMOBJ *obj);
void fn_1_8430(OMOBJ *obj);
void fn_1_84D4(void);
void MdMiniMarkPosSet(s16 memberNo, HuVecF *pos, float ofsX, float ofsY);
void MdMiniIconOpen(s16 no, HuVecF *pos, float ofsX, float ofsY);
void MdMiniIconClose(s16 no);
void MdMiniIconPush(s16 no);
void MdMiniIconUpdate(void);
void MdMiniIconCloseAll(void);
void MdMiniMarkerPosSet(s16 no, HuVecF *pos);
void MdMiniMarkerShow(int no, HuVecF *pos, s16 bank);
void MdMiniMarkerHide(int no);
void MdMiniMarkerUpdate(OMOBJ *obj);
void MdMiniMarkerObjInit(OMOBJ *obj);
void MdMiniMarkerObjKill(OMOBJ *obj);
s16 MdMiniCursorFind(s16 cur, s16 dir1, s16 dir2, s16 dir3, s16 (*link)[9], s16 num);
s16 MdMiniCursorDirFind(s16 cur, s16 (*link)[9], s16 dir, s16 num);
s16 MdMiniCursorMove(s16 padNo, s16 *cur, s16 (*link)[9], s16 num);
void MdMiniPanelAnimSet(s16 mdlNo, s16 animSlot, s16 animDataNo, s16 bank);
void MdMiniPanelAnimSetAll(s16 mdlNo, s16 animDataNo);
void fn_1_9E8C(s16 mdlNo, HuVecF *pos, float scale);
void MdMiniPanelSpinIn(s16 mdlNo, s16 time, s16 maxTime, HuVecF *pos, float scale);
void MdMiniPanelSpinOut(s16 mdlNo, s16 time, s16 maxTime);
void MdMiniPanelMove(s16 mdlNo, s16 time, s16 maxTime, HuVecF *end, float scaleEnd);
void MdMiniPanelFlip(s16 mdlNo, s16 animBase, s16 animNo, s16 time, s16 maxTime, s16 turnNum);
void MdMiniPanelRotReset(s16 mdlNo, float rotY, s16 time, s16 maxTime);
void MdMiniPanelStatSet(s16 stat);
s16 MdMiniPanelStatGet(void);
s16 MdMiniPanelTimeCheck(void);
void MdMiniPanelFuncStart(OMOBJ_FUNC func);
void MdMiniPanelInit(void);
void MdMiniPanelKill(void);
void MdMiniPlayerNumSelExec(OMOBJ *obj);
void MdMiniPlayerNumSelStart(OMOBJ *obj);
void MdMiniPlayerNumSelEnd(OMOBJ *obj);
void MdMiniPlayerNumOpenExec(OMOBJ *obj);
void MdMiniComModelOut(OMOBJ *obj);
void MdMiniCharModelSpin(s16 charNo);
void MdMiniCharModelRotReset(s16 charNo);
void MdMiniCharSelMain(OMOBJ *obj);
void MdMiniCharSelInit(OMOBJ *obj);
void MdMiniCharSelClose(OMOBJ *obj);
void MdMiniCharSelReset(OMOBJ *obj);
void MdMiniComSelMain(OMOBJ *obj);
void MdMiniComSelInit(OMOBJ *obj);
/* part 3 */
void fn_1_F52C(OMOBJ *obj);
void fn_1_105DC(OMOBJ *obj);
void fn_1_10DCC(s16 no);
void fn_1_110EC(s16 no);
void fn_1_111C0(OMOBJ *obj);
void fn_1_118A0(OMOBJ *obj);
void fn_1_11B0C(OMOBJ *obj);
void fn_1_1240C(OMOBJ *obj);
void fn_1_124A0(OMOBJ *obj);
void fn_1_12E88(OMOBJ *obj);
/* part 4 */
void fn_1_15CD8(OMOBJ *obj);
void fn_1_17294(OMOBJ *obj, MDMINI_CAMERA *camera);
void fn_1_175F8(OMOBJ *obj, MDMINI_CAMERA *camera);
void fn_1_17820(OMOBJ *obj, MDMINI_CAMERA *camera);
s16 fn_1_181CC(void);
s16 fn_1_18A5C(s16 flag);
/* part 5 */
s16 fn_1_198A0(void);
s16 fn_1_19940(s16 resetF);
s16 fn_1_1A58C(s16 *comNo, s16 *firstComNo, s16 *lastNo);
s16 fn_1_1A6C0();
s16 fn_1_1BCAC(s16 hideF);

/* new functions (declared for callers in other parts) */
void MdMiniHostItemThrowUpdate(OMOBJ *obj);
void MdMiniHostItemHoldUpdate(OMOBJ *obj);
void MdMiniHostItemThrowSet(void);
void MdMiniHostBCreate(OMOBJ *obj);
void MdMiniHostKill(OMOBJ *obj);
void MdMiniPlayerJumpUpdate(OMOBJ *obj);
void MdMiniPlayerJumpStart(void);
void MdMiniPlayerScaleUpdate(OMOBJ *obj);
void MdMiniPlayerAppear(void);
void MdMiniStageKill(OMOBJ *obj);
void fn_1_F6F8(OMOBJ *obj);
void fn_1_FCC0(OMOBJ *obj);
void fn_1_109D4(OMOBJ *obj);
void fn_1_11E14(OMOBJ *obj);
void fn_1_1325C(OMOBJ *obj);
void fn_1_1406C(OMOBJ *obj);
void fn_1_14484(OMOBJ *obj);
void fn_1_148B4(OMOBJ *obj);
s32 fn_1_17E78(void);
s32 fn_1_17EF4(void);
s32 fn_1_18650(void);
s16 fn_1_1BF60(s16 flag);
s16 fn_1_1D640(void);
void fn_1_1E1AC(void);
s16 fn_1_1E86C(); /* part 5: old-style, called with 0 */

/* @@EFFECT@@ effect.c section (mb01) */

/* lbl_1_bss_8E8: wave (screen ripple) work */
typedef struct MdMiniWave_s {
    float indMtx[2][3]; //0x00
    GXColor color; //0x18
    float scroll; //0x1C
    float scrollSpeed; //0x20
    float time; //0x24
} MDMINI_WAVE; //size 0x28

/* lbl_1_bss_88E: particle model ids of one effect group */
typedef struct MdMiniWork88E_s {
    s16 unk0[5]; //0x00
} MDMINI_WORK88E; //size 0xA

extern ANIMDATA *lbl_1_bss_938[9];
extern MDMINI_WAVE lbl_1_bss_8E8[2];
extern s16 lbl_1_bss_8E4;
extern s16 lbl_1_bss_8DC[4];
extern s16 lbl_1_bss_8DA;
extern s16 lbl_1_bss_8D2[4];
extern s16 lbl_1_bss_8CE[2];
extern s16 lbl_1_bss_8CA[2];
extern MDMINI_WORK88E lbl_1_bss_88E[6];
extern s16 lbl_1_bss_88C;
extern void *lbl_1_bss_888;
extern ANIMDATA *lbl_1_bss_884;
extern ANIMDATA *lbl_1_bss_880;
extern OMOBJ *lbl_1_bss_87C;
extern OMOBJMAN *lbl_1_bss_878;
extern s32 lbl_1_data_998[9];

float fn_1_1F3AC(float start, float end, float time, float maxTime);
float fn_1_1F494(float start, float end, float time, float maxTime);
float fn_1_1F4D8(float cur, float target, float speed);
void fn_1_1F508(s16 layerNo);
void fn_1_1F574(HU3D_DRAW_OBJ *drawObj, HSF_MATERIAL *material);
void fn_1_1F9F4(OMOBJ *obj);
void fn_1_1FAF4(s16 no, HuVecF *pos);
void fn_1_1FBE8(OMOBJ *obj);
void fn_1_1FDCC(OMOBJ *obj);
void fn_1_1FE7C(void);
void fn_1_1FECC(void);
void fn_1_1FFA8(HuVecF *pos);
void fn_1_20068(s16 layerNo);
void fn_1_20A24(void);
void fn_1_20A50(void);
void fn_1_20A74(s16 no, HuVecF *pos, GXColor color, float maxTime, float scale);
void fn_1_20B74(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx);
void fn_1_20E34(void);
void fn_1_20F48(void);
void fn_1_20F74(s16 no, float maxTime, HuVecF *pos, GXColor color);
void fn_1_2105C(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx);
void fn_1_215A4(void);
void fn_1_21764(void);
void fn_1_217BC(void);
void fn_1_2185C(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx);
void fn_1_21FE8(void);
void fn_1_220E8(void);
void fn_1_22114(s16 no, float maxTime, HuVecF *pos);
void fn_1_221E0(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx);
void fn_1_22AC8(void);
void fn_1_22C5C(void);
void fn_1_22CB4(s16 no, s16 dispF);
void fn_1_22D30(s16 no, HuVecF *pos, GXColor *color);
void fn_1_22E34(s16 no);
void fn_1_22EBC(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx);
void fn_1_23334(void);
void fn_1_234A0(void);
void fn_1_234F8(s16 no, s16 dispF);
void fn_1_23574(s16 no, HuVecF *pos, GXColor *color);
void fn_1_236AC(s16 no);
void fn_1_23700(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx);
void fn_1_23D00(void);
void fn_1_23E6C(void);
void fn_1_23EC4(s16 no, HuVecF *pos, s16 mode);
void fn_1_24288(s16 grpNo, s16 dispF);
void fn_1_2433C(s16 grpNo, HuVecF *pos, GXColor *color);
void fn_1_244A4(s16 grpNo);
void fn_1_24524(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx);
void fn_1_24AD0(void);
void fn_1_24CFC(void);
void fn_1_24D80(OMOBJMAN *objman);
void fn_1_257D0(void);
void fn_1_259FC(HuVecF *pos);
void fn_1_25BF4(s16 no, HuVecF *pos, s16 dif);
void fn_1_25EF0(s16 playerNo, HuVecF *pos, s16 dif, s16 mode);
void fn_1_26394(void);
void fn_1_26454(s16 playerNo, HuVecF *pos, s16 mode, s16 dif);

/* @@END@@ */

#endif
