#ifndef _REL_MICQUIZSELDLL_MICQUIZSEL_PART2_H
#define _REL_MICQUIZSELDLL_MICQUIZSEL_PART2_H
#include "dolphin.h"
#include "math.h"
#include "game/object.h"
#include "game/audio.h"
#include "game/frand.h"
#include "game/hu3d.h"
#include "game/memory.h"
#include "game/mgdata.h"
#include "game/mic.h"
#include "game/pad.h"
#include "game/process.h"
#include "game/sprite.h"
#include "game/window.h"

typedef struct MicQuizWork_s {
    s32 playerF[4]; //0x00
    u8 unk10; //0x10
    u8 unk11; //0x11
    u8 turnPlayer; //0x12
    s8 winPlayer; //0x13
    u8 unk14; //0x14
    u8 unk15; //0x15
    s8 unk16; //0x16
    s8 unk17; //0x17
    s32 unk18; //0x18
    s16 unk1C; //0x1C
    u8 unk1E; //0x1E
    u8 unk1F; //0x1F
    u8 unk20; //0x20
    u8 pad21[0x27];
    u8 charNo[4]; //0x48
    u16 unk4C; //0x4C
    s32 unk50; //0x50
    s32 unk54; //0x54
    s32 unk58; //0x58
    s32 unk5C; //0x5C
    s32 unk60; //0x60
} MICQUIZ_WORK;

typedef struct MicQuizEntry_s {
    s32 unk0; //0x00
    s32 unk4; //0x04
    s32 unk8; //0x08
    s32 unkC; //0x0C
} MICQUIZ_ENTRY;

extern HUSPR_GROUPID lbl_1_bss_2D8[6];
extern MICQUIZ_ENTRY lbl_1_bss_258[8];
extern HUPROCESS *lbl_1_bss_254;
extern s32 lbl_1_bss_250;
extern s32 lbl_1_bss_24C;
extern s32 lbl_1_bss_248;
extern s32 lbl_1_bss_244;
extern s32 lbl_1_bss_240;
extern s32 lbl_1_bss_23C;
extern s32 lbl_1_bss_238;
extern s32 lbl_1_bss_234;
extern s32 lbl_1_bss_230;
extern s32 lbl_1_bss_22C;
extern s32 lbl_1_bss_228;
extern s32 lbl_1_bss_224;
extern s32 lbl_1_bss_220;
extern s32 lbl_1_bss_21C;
extern HUMC_CONTEXTID lbl_1_bss_218;
extern s32 lbl_1_bss_214;
extern HUWINID lbl_1_bss_210;
extern s32 lbl_1_bss_20C;
extern s32 lbl_1_bss_208;
extern s32 lbl_1_bss_204;
extern float lbl_1_bss_1F0;
extern float lbl_1_bss_1EC;
extern s32 lbl_1_bss_1E8;
extern MICQUIZ_WORK *lbl_1_bss_1E4;
extern HUSPR_GROUPID lbl_1_bss_18A;
extern HUSPR_GROUPID lbl_1_bss_17E;
extern HUSPR_GROUPID lbl_1_bss_178;
extern HUSPR_GROUPID lbl_1_bss_176;
extern HUSPR_GROUPID lbl_1_bss_174;
extern HUSPR_GROUPID lbl_1_bss_172;
extern HUSPR_GROUPID lbl_1_bss_16C[3];
extern HUMC_RESPONSE *lbl_1_bss_B8;
extern HUSPR_GROUPID lbl_1_bss_9C;
extern HUSPR_GROUPID lbl_1_bss_9A;
extern HUWINID lbl_1_bss_92[4];
extern HUWINID lbl_1_bss_90;
extern HUWINID lbl_1_bss_8E;
extern HUWINID lbl_1_bss_8C;
extern HUWINID lbl_1_bss_8A;
extern HUWINID lbl_1_bss_88;
extern HUWINID lbl_1_bss_86;
extern HUSPR_GROUPID lbl_1_bss_84;
extern HU3D_MODELID lbl_1_bss_82;
extern HU3D_MOTIONID lbl_1_bss_74[7];
extern HUPROCESS *lbl_1_bss_10;
extern HUPROCESS *lbl_1_bss_C;
extern s32 lbl_1_bss_4;
extern HUPROCESS *lbl_1_bss_0;
extern u32 lbl_1_data_0[7];
extern s32 lbl_1_data_48[5];
extern u32 lbl_1_data_5C[17];
extern u32 lbl_1_data_A0[18];
extern u32 lbl_1_data_E8[17];
extern u32 lbl_1_data_12C[20];
extern u32 lbl_1_data_17C[20];
extern u32 lbl_1_data_1CC[2];
extern u32 lbl_1_data_1D4[8];
extern s32 lbl_1_data_1F4;
extern s32 lbl_1_data_1F8;
extern s32 lbl_1_data_1FC;
extern HUWINID lbl_1_data_208;

/* defined in the first half */
HUWINID fn_1_1858(s32 winNo);
void fn_1_18D4(void);
void fn_1_1A40(void);
void fn_1_1BAC(u32 mesNum, s16 speed, u8 winNo);
void fn_1_1C80(void);
void fn_1_1CD0(s32 winNo);
void fn_1_1DF0(void);
void fn_1_1E64(s32 winNo, u32 mesNum, s16 insertMesNo);
void fn_1_1F44(void);
void fn_1_1FC0(s32 no);
void fn_1_868C(s32 result);
void fn_1_53F0(void);
void fn_1_77FC(s32 mode);
void fn_1_7B1C(void);
void fn_1_7B78(void);
void fn_1_8464(void);
void fn_1_8728(void);
void fn_1_87B8(void);
void fn_1_888C(s32 result, s32 mode);
void fn_1_899C(void);
void fn_1_8E1C(void);
void fn_1_8F74(void);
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

#endif
