#ifndef _REL_MICQUIZSEL_H
#define _REL_MICQUIZSEL_H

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
    u8 quizNo; //0x11
    u8 turnPlayer; //0x12
    s8 winPlayer; //0x13
    u8 unk14; //0x14
    u8 unk15; //0x15
    s8 unk16; //0x16
    s8 unk17; //0x17
    s32 unk18; //0x18
    s16 unk1C; //0x1C
    u8 difficulty; //0x1E
    u8 unk1F; //0x1F
    u8 type; //0x20
    s32 unk24[6]; //0x24
    s16 score[4]; //0x3C
    u8 unk44[4]; //0x44
    u8 charNo[4]; //0x48
    u16 unk4C; //0x4C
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
    s32 unk8; //0x08
    s32 unkC; //0x0C
} MICQUIZ_ENTRY;

int _prolog(void);
void _epilog(void);
void ObjectSetup(void);
void fn_1_244(OMOBJ *obj);
void fn_1_680(OMOBJ *obj);
s32 fn_1_6B8(void);
void fn_1_8E8(void);
void fn_1_D00(void);
void fn_1_122C(s32 arg0);
void fn_1_123C(void);
void fn_1_1250(void);
s32 fn_1_1294(void);
void fn_1_12A4(void);
void fn_1_13F8(void);
HUWINID fn_1_1858(s32 no);
void fn_1_18D4(void);
void fn_1_1A40(void);
void fn_1_1BAC(u32 mess, s16 speed, u8 no);
void fn_1_1C80(void);
void fn_1_1CD0(s32 no);
void fn_1_1DF0(void);
void fn_1_1E30(s16 choice);
void fn_1_1E64(s32 no, u32 mess, s16 insertNo);
void fn_1_1F18(void);
void fn_1_1F44(void);
void fn_1_1F70(s32 dispF);
void fn_1_1FC0(s32 no);
void fn_1_20AC(s32 no);
void fn_1_2118(s16 layerNo);
void fn_1_261C(HUPROCESS *process);
void fn_1_2700(void);
void fn_1_2BF4(void);
void fn_1_2CDC(void);
void fn_1_2DA0(void);
void fn_1_48A4(void);
void fn_1_507C(void);
void fn_1_5294(void);
void fn_1_53F0(void);
void fn_1_5600(void);
void fn_1_571C(void);
void fn_1_5BB0(s32 playerNo);
void fn_1_5EF0(void);
void fn_1_6024(void);
void fn_1_627C(void);
void fn_1_638C(void);
void fn_1_6C90(void);
void fn_1_6DE4(void);
void fn_1_6F38(void);
void fn_1_707C(void);
void fn_1_7380(void);
void fn_1_7684(void);
void fn_1_7740(void);
void fn_1_77FC(s32 mode);
void fn_1_7B1C(void);
void fn_1_7B78(void);
void fn_1_7BD0(void);
void fn_1_7C28(void);
void fn_1_7F34(void);
void fn_1_81CC(void);
void fn_1_8464(void);
void fn_1_84A0(void);
void fn_1_868C(s32 correctF);
void fn_1_8728(void);
void fn_1_87B8(void);
void fn_1_888C(s32 result, s32 mode);
void fn_1_899C(void);
void fn_1_8BAC(void);
void fn_1_8E1C(void);
void fn_1_8F74(void);

/* second half */
void fn_1_90CC(void);
void fn_1_90D0(void);
u8 fn_1_90D4(void);
u8 fn_1_90E8(void);
void fn_1_90FC(s8 player, u16 time, s32 result);
s32 fn_1_9134(void);
s32 fn_1_9148(s32 playerNo);
s32 fn_1_931C(void);
s32 fn_1_9330(void);
float fn_1_9160(void);
void fn_1_92D4(void);
void fn_1_92F8(void);
void fn_1_9344(void);
void fn_1_935C(void);
void fn_1_9374(void);
void fn_1_9620(u32 mesNum);
void fn_1_9860(u32 mesNum);
void fn_1_9AA0(void);
void fn_1_9CCC(void);
void fn_1_9EC8(void);
void fn_1_A0C4(s32 playerNo);
void fn_1_A368(void);
void fn_1_A564(u32 mesNum);
void fn_1_A7D8(void);
void fn_1_A9D4(void);
void fn_1_ABD0(void);
void fn_1_ADCC(void);
void fn_1_AFDC(void);
void fn_1_B1D8(s32 playerNo);
void fn_1_B434(char *path, s32 mode);
void fn_1_B4A0(s32 mode);
void fn_1_B60C(void);
void fn_1_B638(void);
void fn_1_B664(s32 mode);
void fn_1_CD50(s32 mode);
s32 fn_1_DF28(s32 playerNo, s32 mode);
s32 fn_1_E370(s32 answer, s32 correct);
void fn_1_E388(void);
void fn_1_E4A8(void);
void fn_1_E8A4(s32 mode);
void fn_1_EAB8(void);
void fn_1_EB18(void);
void fn_1_EB68(void);
void fn_1_EBC8(void);
void fn_1_EC18(s32 mode, s32 playerNo);
void fn_1_ED58(s32 playerNo, s32 mode);
void fn_1_EE48(void);
void fn_1_F40C(void);
void fn_1_F820(s32 mode);
void fn_1_F984(void);
void fn_1_FBFC(void);
void fn_1_FD0C(void);
void fn_1_FE04(void);
void fn_1_100E0(s32 mode, s32 lastF);
void fn_1_10688(u32 mesNum);
void fn_1_108C8(s32 no);
void fn_1_10B40(s32 no);
void fn_1_10DB8(void);
void fn_1_10DBC(void);
void fn_1_10DFC(HUPROCESS *parent);
void fn_1_10E4C(void);
void fn_1_10E84(void);
void fn_1_10FD0(void);
s32 fn_1_11198(void);
void fn_1_11278(s32 time);
s32 fn_1_11308(s32 min, s32 max);
BOOL fn_1_11344(s32 per);
void fn_1_113A4(s32 charNo, s32 itemNo);
void fn_1_117FC(s32 charNo, s32 itemNo);
void fn_1_11C68(s32 charNo, s32 itemNo);
void fn_1_11FB0(s32 itemNo);
void fn_1_12120(void);
s32 fn_1_12238(void);
void fn_1_1224C(s32 correctF, s32 playerNo);
void fn_1_12724(void);
s32 fn_1_12800(s32 itemNo);
BOOL fn_1_12850(s32 itemNo);
void fn_1_128BC(void);
void fn_1_129C8(s32 no, float time, u32 attr);
void fn_1_12A6C(s32 flag);
void fn_1_12A80(s32 playerNo);
void fn_1_12B68(s32 playerNo);
void fn_1_12C7C(void);
void fn_1_12D78(void);
void fn_1_12E48(HUWINID winId, u32 mess, s16 voiceNo);

#endif
