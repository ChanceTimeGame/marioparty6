#ifndef _REL_MGMTOURNAMENT_H
#define _REL_MGMTOURNAMENT_H

#include "dolphin.h"
#include "datadir_enum.h"
#include "game/animdata.h"
#include "game/data.h"
#include "game/flag.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/hsfex.h"
#include "game/memory.h"
#include "game/mgdata.h"
#include "game/object.h"
#include "game/process.h"
#include "game/sprite.h"
#include "game/window.h"

/* Files of the REL, in link order: movie, camera, window, stage, host, player,
 * main (_prolog, ObjectSetup, main process), util. */

#define MGT_MOTATTR_PAUSE_ALL \
    (HU3D_MOTATTR_PAUSE | HU3D_MOTATTR_SHIFT_PAUSE | HU3D_MOTATTR_SHAPE_PAUSE | HU3D_MOTATTR_OVL_PAUSE)
#define MGT_MOTATTR_LOOP_ALL (HU3D_MOTATTR_LOOP | HU3D_MOTATTR_SHAPE_LOOP)

#define MGT_MES(no) (0x140000 + (no))

/* MgModeWorkInt: [0..3] each player's bracket slot, [4..7] each player's round
 * reached/lost state, [12] and [13] stage state. MgModeWorkFloat: [0..3] x,
 * [4..7] y, [8..11] z of each player. */

/* MGT_PLAYER.mode */
enum {
    MGT_MODE_STAND = 0,
    MGT_MODE_WALK = 1,
    MGT_MODE_JUMP = 4,
    MGT_MODE_FALL = 7,
    MGT_MODE_OUT = 9,
    MGT_MODE_WIN_LOOP = 10,
    MGT_MODE_WIN_END = 12,
    MGT_MODE_LOSE_LOOP = 13,
    MGT_MODE_LOSE_END = 15,
    MGT_MODE_MGWIN = 16,
    MGT_MODE_MGWIN_END = 18,
    MGT_MODE_MGLOSE = 19,
    MGT_MODE_MGLOSE_END = 21,
    MGT_MODE_CHAMPION = 22,
    MGT_MODE_CHAMPION_LOOP = 24,
    MGT_MODE_LOOK = 25,
    MGT_MODE_LOOK_END = 27
};

/* player.c: OMOBJ.data of each player object */
typedef struct MgtPlayer_s {
    s16 playerNo; //0x00
    s16 charNo; //0x02
    s16 padNo; //0x04
    s16 grpNo; //0x06
    s32 comF; //0x08
    s16 comDif; //0x0C
    s16 mode; //0x0E
    s16 motNo; //0x10
    HuVecF pos; //0x14
    HuVecF rot; //0x20
    float height; //0x2C
    HuVecF targetPos; //0x30
    HuVecF vel; //0x3C
    HuVecF startPos; //0x48
} MGT_PLAYER; //size=0x54

typedef struct MgtMotion_s {
    s16 motId; //0x00
    float shiftTime; //0x04
    u32 attr; //0x08
    BOOL voiceF; //0x0C
    BOOL loopF; //0x10
} MGT_MOTION; //size=0x14

/* movie.c */
HU3D_MODELID fn_1_0(s16 mgNo, s16 timeNo, HuVecF *pos);
void fn_1_2A4(s16 num, u8 *mgList);
void fn_1_43C(void);
void fn_1_4F8(void);
void fn_1_5E0(s16 mgNo, s16 timeNo);
void fn_1_6F4(void);
void fn_1_7F0(void);
void fn_1_824(void);

/* camera.c */
void fn_1_E9C(void);
void fn_1_FE8(void);
void fn_1_1134(void);
void fn_1_1138(void);
void fn_1_13A4(s32 time);
void fn_1_143C(s16 viewNo, s32 time);

/* window.c */
void fn_1_199C(HUWINID winId, s16 insertNo);
void fn_1_19F4(HUWINID winId);
void fn_1_1A8C(void);
void fn_1_1BA0(void);
void fn_1_1BD0(void);
void fn_1_1C84(void);
void fn_1_1D54(void);
void fn_1_1D74(void);
void fn_1_1E80(void);
void fn_1_1F90(void);
s16 fn_1_2128(void);
void fn_1_2728(s16 playerNo);
void fn_1_2948(void);
s16 fn_1_2BA0(void);
void fn_1_2D1C(HUWINID winId, u32 mess, s16 speed);
void fn_1_2DF8(s16 pan);

/* stage.c */
void fn_1_2E28(void);
void fn_1_31B8(void);
void fn_1_3394(s16 no, s16 onF);
void fn_1_34B0(s16 no);
void fn_1_34F0(void);
void fn_1_3E04(void);
HU3D_MODELID fn_1_3F00(void);
void fn_1_3F18(s16 sideNo);
void fn_1_3F8C(void);
void fn_1_43BC(void);
void fn_1_4850(void);
void fn_1_4A1C(void);
void fn_1_4A94(s16 playerNo, s16 sprNo, s16 no, HuVecF pos);

/* host.c */
void fn_1_5154(void);
void fn_1_5590(void);
void fn_1_56B4(u16 onF);
void fn_1_5728(void);
void fn_1_5740(s16 posNo, s16 time);
void fn_1_57E0(s16 time);
void fn_1_5A44(s16 time);

/* player.c, part 1 */
void fn_1_6278(OMOBJ *obj, s16 motNo);
void fn_1_64A8(void);
void fn_1_68A4(HuVecF *dst, HuVecF *start, HuVecF *end, float maxTime, float time);
BOOL fn_1_6A24(void);
void fn_1_6D78(void);

/* player.c, part 2 */
void fn_1_71E8(s16 *playerNo1, s16 *playerNo2);
void fn_1_74BC(void);
void fn_1_7924(void);
s16 fn_1_7BC0(s16 no); /* charNo */
s16 fn_1_7C00(s16 no); /* comF */
s16 fn_1_7C44(s16 no); /* padNo */
void fn_1_7C78(HuVecF *pos); /* centre of the four players */
void fn_1_7D58(s16 no, s16 winF);
void fn_1_7DA8(s16 no, s16 winF);
void fn_1_7DF8(s16 no);
void fn_1_7E50(s16 no);
void fn_1_7EA8(s16 no);
void fn_1_7F78(s16 no, HuVecF pos);
void fn_1_7FC8(s16 no, HuVecF pos);
void fn_1_8018(s16 no);
void fn_1_8094(s16 no);
s16 fn_1_80CC(s16 no); /* finished moving */
void fn_1_812C(s16 no, HuVecF pos);
void fn_1_818C(void);
void fn_1_8238(OMOBJ *obj);
void fn_1_A1F4(void);
void fn_1_A35C(s16 no, HuVecF *pos);
void fn_1_A3B0(s16 no, BOOL dispF);
s16 fn_1_A42C(void); /* round: 0, 1 semi-finals; 2 final; 3 third place */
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

/* main.c */
void ObjectSetup(void);
void fn_1_D69C(void);
void fn_1_DBB0(void);
void fn_1_DC28(void);

/* util.c */
BOOL fn_1_E378(HuVecF *src, HuVecF *dst);
void fn_1_E4D0(float rotX, float rotY, float rotZ, HuVecF src, HuVecF *dst);

extern s16 lbl_1_bss_D8; /* stage.c */

/* main.c */
extern OMOBJMAN *lbl_1_bss_12C;
extern s16 lbl_1_bss_128; /* the next minigame at night */
extern s32 lbl_1_data_848; /* BGM */
extern s32 lbl_1_data_84C; /* result BGM */
extern s32 lbl_1_data_850; /* roulette sound */
extern s32 lbl_1_data_854; /* cheering */
extern s32 lbl_1_data_858; /* jingle */

#endif
