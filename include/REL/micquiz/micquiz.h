#ifndef _REL_MICQUIZ_H
#define _REL_MICQUIZ_H

#include "dolphin.h"
#include "game/audio.h"
#include "game/data.h"
#include "game/disp.h"
#include "game/flag.h"
#include "game/frand.h"
#include "game/gamemes.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/init.h"
#include "game/main.h"
#include "game/memory.h"
#include "game/mgdata.h"
#include "game/mgscore.h"
#include "game/mic.h"
#include "game/object.h"
#include "game/pad.h"
#include "game/printfunc.h"
#include "game/process.h"
#include "game/sprite.h"
#include "game/window.h"
#include "game/wipe.h"

/* The quizzes, in the order of the select menu */
enum {
    MICQUIZ_TYPE_PICTURE,
    MICQUIZ_TYPE_COUNT,
    MICQUIZ_TYPE_MEMORY,
    MICQUIZ_TYPE_COMPARE,
    MICQUIZ_TYPE_VARIETY,
    MICQUIZ_TYPE_UNREASONABLE,
    MICQUIZ_TYPE_TUTORIAL,
    MICQUIZ_TYPE_INTRO,
    MICQUIZ_TYPE_MAX
};

/* What the select menu and the quiz overlays share, at the start of MgModeWork */
typedef struct MicQuizWork_s {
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
    s32 selType; //0x68
    s32 selDifficulty; //0x6C
    s32 selCount; //0x70
    s32 selMemory; //0x74
    s32 selCompare; //0x78
    s32 selVariety; //0x7C
    s32 selPicture; //0x80
} MICQUIZ_WORK;

/* The answer times and results of the players */
typedef struct MicQuizEntry_s {
    s32 unk0; //0x00
    s32 unk4; //0x04
    HU3D_MODELID unk8; //0x08
    s32 unkC; //0x0C
} MICQUIZ_ENTRY;

void mqFn_122C(s32 arg0);
void mqFn_123C(void);
void mqFn_1250(void);
s32 mqFn_1294(void);
void mqFn_12A4(void);
void mqFn_13F8(void);
HUWINID mqFn_1858(s32 no);
void mqFn_18D4(void);
void mqFn_1A40(void);
void mqFn_1BAC(u32 mess, s16 speed, u8 no);
void mqFn_1C80(void);
void mqFn_1CD0(s32 no);
void mqFn_1DF0(void);
s16 mqFn_1E30(s16 choice);
void mqFn_1E64(s32 no, u32 mess, s16 insertNo);
void mqFn_1F18(void);
void mqFn_1F44(void);
void mqFn_1F70(s32 dispF);
void mqFn_1FC0(s32 no);
void mqFn_20AC(s32 no);
void mqFn_2118(s16 layerNo);
void mqFn_261C(HUPROCESS *process);
void mqFn_2700(void);
void mqFn_2BF4(void);
void mqFn_2CDC(void);
void mqFn_2DA0(void);
void mqFn_48A4(void);
void mqFn_507C(void);
void mqFn_5294(void);
void mqFn_53F0(void);
void mqFn_5600(void);
void mqFn_571C(void);
void mqFn_5BB0(s32 playerNo);
void mqFn_5EF0(void);
void mqFn_6024(void);
void mqFn_627C(void);
void mqFn_638C(void);
void mqFn_6C90(void);
void mqFn_6DE4(void);
void mqFn_6F38(void);
void mqFn_707C(void);
void mqFn_7380(void);
void mqFn_7684(void);
void mqFn_7740(void);
void mqFn_77FC(s32 mode);
void mqFn_7B1C(void);
void mqFn_7B78(void);
void mqFn_7BD0(void);
void mqFn_7C28(void);
void mqFn_7F34(void);
void mqFn_81CC(void);
void mqFn_8464(void);
void mqFn_84A0(void);
void mqFn_868C(s32 correctF);
void mqFn_8728(void);
void mqFn_87B8(void);
void mqFn_888C(s32 result, s32 mode);
void mqFn_899C(void);
void mqFn_8BAC(void);
void mqFn_8E1C(void);
void mqFn_8F74(void);

void mqFn_90CC(void);
void mqFn_90D0(void);
u8 mqFn_90D4(void);
u8 mqFn_90E8(void);
void mqFn_90FC(s8 player, u16 time, s32 result);
s32 mqFn_9134(void);
s32 mqFn_9148(s32 playerNo);
s32 mqFn_931C(void);
s32 mqFn_9330(void);
float mqFn_9160(void);
void mqFn_92D4(void);
void mqFn_92F8(void);
void mqFn_9344(void);
void mqFn_935C(void);
void mqFn_9374(void);
void mqFn_9620(u32 mesNum);
void mqFn_9860(u32 mesNum);
void mqFn_9AA0(void);
void mqFn_9CCC(void);
void mqFn_9EC8(void);
void mqFn_A0C4(s32 playerNo);
void mqFn_A368(void);
void mqFn_A564(u32 mesNum);
void mqFn_A7D8(void);
void mqFn_A9D4(void);
void mqFn_ABD0(void);
void mqFn_ADCC(void);
void mqFn_AFDC(void);
void mqFn_B1D8(s32 playerNo);
void mqFn_B434(char *path, s32 mode);
void mqFn_B4A0(s32 mode);
void mqFn_B60C(void);
void mqFn_B638(void);
void mqFn_B664(s32 mode);
void mqFn_CD50(s32 mode);
s32 mqFn_DF28(s32 playerNo, s32 mode);
s32 mqFn_E370(s32 answer, s32 correct);
void mqFn_E388(void);
void mqFn_E4A8(void);
void mqFn_E8A4(s32 mode);
void mqFn_EAB8(void);
void mqFn_EB18(void);
void mqFn_EB68(void);
void mqFn_EBC8(void);
void mqFn_EC18(s32 mode, s32 playerNo);
void mqFn_ED58(s32 playerNo, s32 mode);
void mqFn_EE48(void);
void mqFn_F40C(void);
void mqFn_F820(s32 mode);
void mqFn_F984(void);
void mqFn_FBFC(void);
void mqFn_FD0C(void);
void mqFn_FE04(void);
void mqFn_100E0(s32 mode, s32 lastF);
void mqFn_10688(u32 mesNum);
void mqFn_108C8(s32 no);
void mqFn_10B40(s32 no);
void mqFn_10DB8(void);
void mqFn_10DBC(void);
void mqFn_10DFC(HUPROCESS *parent);
void mqFn_10E4C(void);
void mqFn_10E84(void);
void mqFn_10FD0(void);
s32 mqFn_11198(void);
void mqFn_11278(s32 time);
s32 mqFn_11308(s32 min, s32 max);
BOOL mqFn_11344(s32 per);
void mqFn_113A4(s32 charNo, s32 itemNo);
void mqFn_117FC(s32 charNo, s32 itemNo);
void mqFn_11C68(s32 charNo, s32 itemNo);
void mqFn_11FB0(s32 itemNo);
void mqFn_12120(void);
s32 mqFn_12238(void);
void mqFn_1224C(s32 correctF, s32 playerNo);
void mqFn_12724(void);
s32 mqFn_12800(s32 itemNo);
BOOL mqFn_12850(s32 itemNo);
void mqFn_128BC(void);
void mqFn_129C8(s32 no, float time, u32 attr);
void mqFn_12A6C(s32 flag);
void mqFn_12A80(s32 playerNo);
void mqFn_12B68(s32 playerNo);
void mqFn_12C7C(void);
void mqFn_12D78(void);
void mqFn_12E48(HUWINID winId, u32 mess, s16 voiceNo);

/* The variables that the code defines itself */
extern float mqBss_18; /* scroll of the pause screen's background */
extern ANIMDATA *mqBss_14;
extern HUPROCESS *mqBss_10;
extern HUPROCESS *mqBss_C;
extern HUMC_RESPONSE *mqBss_8;
extern s32 mqBss_4;
extern HUPROCESS *mqBss_0;

#endif
