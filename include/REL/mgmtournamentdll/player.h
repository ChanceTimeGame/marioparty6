#ifndef _REL_MGMTOURNAMENTDLL_PLAYER_H
#define _REL_MGMTOURNAMENTDLL_PLAYER_H

#include "game/object.h"
#include "game/hu3d.h"

/* The tournament's player models (player.c) */

enum {
    TOUR_MODE_STAND = 0,
    TOUR_MODE_WALK = 1,
    TOUR_MODE_JUMP = 4,
    TOUR_MODE_FALL = 7,
    TOUR_MODE_OUT = 9,
    TOUR_MODE_WIN_LOOP = 10,
    TOUR_MODE_WIN_END = 12,
    TOUR_MODE_LOSE_LOOP = 13,
    TOUR_MODE_LOSE_END = 15,
    TOUR_MODE_MGWIN = 16,
    TOUR_MODE_MGWIN_END = 18,
    TOUR_MODE_MGLOSE = 19,
    TOUR_MODE_MGLOSE_END = 21,
    TOUR_MODE_CHAMPION = 22,
    TOUR_MODE_CHAMPION_LOOP = 24,
    TOUR_MODE_LOOK = 25,
    TOUR_MODE_LOOK_END = 27
};

typedef struct TourPlayer_s {
    s16 no; //0x00
    s16 charNo; //0x02
    s16 padNo; //0x04
    s16 grpNo; //0x06
    s32 type; //0x08
    s16 comDif; //0x0C
    s16 mode; //0x0E
    s16 motNo; //0x10
    HuVecF pos; //0x14
    HuVecF rot; //0x20
    float height; //0x2C
    HuVecF target; //0x30
    HuVecF vel; //0x3C
    HuVecF startPos; //0x48
} TOURPLAYER; //size 0x54

/* lbl_1_data_578: motion table */
typedef struct TourMotData_s {
    s16 motId; //0x00
    float shiftTime; //0x04
    u32 attr; //0x08
    BOOL voiceF; //0x0C
    BOOL loopF; //0x10
} TOURMOTDATA; //size 0x14

/* player.c */
extern OMOBJ *lbl_1_bss_114[4];
extern HU3D_PARMANID lbl_1_bss_10C[4];
extern HU3D_MODELID lbl_1_bss_10A;
extern s16 lbl_1_bss_108;

/* main.c */
extern OMOBJMAN *lbl_1_bss_12C;
extern s16 lbl_1_bss_128;
extern int lbl_1_data_848; /* BGM */
extern int lbl_1_data_84C; /* result BGM */
extern int lbl_1_data_850;
extern int lbl_1_data_854;
extern int lbl_1_data_858; /* jingle */

/* part 1's files */
extern s16 lbl_1_bss_D8;
HU3D_MODELID fn_1_0(u8 no, s16 mode, HuVecF *pos);
void fn_1_2A4(s16 num, u8 *list);
void fn_1_43C(void);
void fn_1_4F8(void);
void fn_1_5E0(u8 mgNo, s16 timeNo);
void fn_1_6F4(void);
void fn_1_7F0(void);
void fn_1_824(void);
void fn_1_E9C(void);
void fn_1_FE8(void);
void fn_1_1134(void);
void fn_1_1138(void);
void fn_1_13A4(s16 time);
void fn_1_143C(s16 no, s16 time);
void fn_1_1A8C(void);
void fn_1_1BA0(void);
void fn_1_1D74(void);
void fn_1_1E80(void);
void fn_1_1F90(void);
s16 fn_1_2128(void);
void fn_1_2728(s16 no);
void fn_1_2948(void);
s16 fn_1_2BA0(void);
void fn_1_2E28(void);
void fn_1_3394(s16 no, s16 mode);
void fn_1_34B0(s16 no);
void fn_1_34F0(void);
void fn_1_3E04(void);
HU3D_MODELID fn_1_3F00(void);
void fn_1_3F18(s16 no);
void fn_1_3F8C(void);
void fn_1_43BC(void);
void fn_1_4A1C(void);
void fn_1_4A94(s16 no, s16 charNo, s16 rank, HuVecF pos);
void fn_1_5154(void);
void fn_1_5590(void);
void fn_1_56B4(s16 mode);
void fn_1_5740(s16 no, s16 time);
void fn_1_57E0(s16 time);
void fn_1_5A44(s16 time);

/* player.c functions */
void fn_1_6278(OMOBJ *obj, s16 motNo);
void fn_1_64A8(void);
void fn_1_6D78(void);
void fn_1_71E8(s16 *playerNo1, s16 *playerNo2);
void fn_1_74BC(void);
void fn_1_7924(void);
s16 fn_1_7BC0(s16 no);
s16 fn_1_7C00(s16 no);
s16 fn_1_7C44(s16 no);
void fn_1_7C78(HuVecF *pos);
void fn_1_7D58(s16 no, s16 winF);
void fn_1_7DA8(s16 no, s16 winF);
void fn_1_7DF8(s16 no);
void fn_1_7E50(s16 no);
void fn_1_7EA8(s16 no);
void fn_1_7F78(s16 no, HuVecF pos);
void fn_1_7FC8(s16 no, HuVecF pos);
void fn_1_8018(s16 no);
void fn_1_8094(s16 no);
s16 fn_1_80CC(s16 no);
void fn_1_812C(s16 no, HuVecF pos);
void fn_1_818C(void);
void fn_1_8238(OMOBJ *obj);
void fn_1_A1F4(void);
void fn_1_A35C(s16 no, HuVecF *pos);
void fn_1_A3B0(s16 no, BOOL dispF);
s16 fn_1_A42C(void);
void fn_1_A6B4(void);
void fn_1_AA04(void);
void fn_1_AB48(void);
void fn_1_AD50(void);
void fn_1_B014(void);
void fn_1_B2E0(void);
void fn_1_B57C(void);
void fn_1_B628(void);
void fn_1_B80C(void);
void fn_1_B850(void);
s16 fn_1_BAD4(void);
void fn_1_CF6C(void);

/* main.c functions */
void ObjectSetup(void);
void fn_1_D69C(void);
void fn_1_DBB0(void);
void fn_1_DC28(void);

/* vec.c functions */
BOOL fn_1_E378(HuVecF *src, HuVecF *dst);
void fn_1_E4D0(float rotX, float rotY, float rotZ, HuVecF src, HuVecF *dst);

#endif
