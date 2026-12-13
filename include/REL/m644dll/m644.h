#ifndef _REL_M644DLL_M644_H
#define _REL_M644DLL_M644_H

#include "game/actman.h"
#include "game/audio.h"
#include "game/data.h"
#include "game/flag.h"
#include "game/frand.h"
#include "game/gamemes.h"
#include "game/gamework.h"
#include "game/hsfex.h"
#include "game/hu3d.h"
#include "game/object.h"
#include "game/process.h"
#include "game/seqman.h"
#include "dolphin.h"
#include "string.h"

#include "datadir_enum.h"

/* The camera object (fn_1_848): one camera per side, seven motion models each. */
typedef struct M644Camera_s {
    s16 motNo[2]; /* 0x00 */
    HU3D_MODELID model[2][7]; /* 0x04 */
    s32 playF[2]; /* 0x20 */
    float speed[2]; /* 0x28 */
    float split; /* 0x30: 0 one screen, 1 split in two */
} M644_CAMERA; /* size 0x34 */

/* The stage object (fn_1_1690). */
typedef struct M644Stage_s {
    HU3D_MODELID mapMdl; /* 0x00 */
    HU3D_MODELID colMdl[2]; /* 0x02 */
    HU3D_MODELID lightMdl; /* 0x06 */
    HU3D_MODELID mdl8; /* 0x08 */
    HU3D_MODELID mdlA; /* 0x0A */
    HU3D_MODELID mdlC; /* 0x0C */
    HU3D_MODELID mdlE; /* 0x0E */
    HU3D_MOTIONID mot8; /* 0x10 */
    HU3D_MOTIONID motA; /* 0x12 */
    s16 unk14; /* 0x14 */
    HU3D_MODELID rockMdl; /* 0x16 */
    HU3D_MODELID mdl18; /* 0x18 */
    HU3D_MOTIONID mot18; /* 0x1A */
    HU3D_MODELID camMdl[2]; /* 0x1C */
    HU3D_MODELID sideMdl[2][3]; /* 0x20 */
    HU3D_MOTIONID sideMot[2][3]; /* 0x2C */
} M644_STAGE; /* size 0x38 */

/* A player (fn_1_4E84 creates four). */
typedef struct M644Player_s M644_PLAYER;
struct M644Player_s {
    s16 no; /* 0x00 */
    s16 grpNo; /* 0x02 */
    s16 grpIdx; /* 0x04 */
    s32 type; /* 0x08: GwPlayerConf type, nonzero for a com */
    s16 comDif; /* 0x0C */
    s16 padNo; /* 0x0E */
    MGPLAYER *player; /* 0x10 */
    s16 unk14; /* 0x14 */
    s16 unk16; /* 0x16 */
    s32 unk18; /* 0x18 */
    s32 unk1C; /* 0x1C */
    s16 unk20; /* 0x20 */
    HuVecF unk24; /* 0x24 */
    M644_PLAYER *partner; /* 0x30: the other player of the same group */
    s16 comMode; /* 0x34 */
    s16 comTimer; /* 0x36 */
    s16 comTarget; /* 0x38: rock slot the com walks to, -1 none */
    s32 unk3C; /* 0x3C */
    float comSpeed; /* 0x40 */
    float comDist[3]; /* 0x44 */
    HuVecF comGoal; /* 0x50 */
    HuVecF comPosB[3]; /* 0x5C */
    HuVecF comPosA[3]; /* 0x80 */
    float comLen; /* 0xA4 */
    Mtx comMtx; /* 0xA8 */
}; /* size 0xD8 */

int _prolog(void);
void _epilog(void);
OMOBJMAN *fn_1_A0(void);
void fn_1_B0(s16 grpNo);
s32 fn_1_224(void);
void fn_1_234(s16 mode, s16 frameNo);
void fn_1_254(s16 mode, s16 frameNo);
void fn_1_2D4(s16 mode, s16 frameNo);
void fn_1_330(s16 mode, s16 frameNo);
void fn_1_334(s16 mode, s16 frameNo);
void fn_1_490(s16 mode, s16 frameNo);
void fn_1_4BC(s16 mode, s16 frameNo);
void fn_1_528(s16 mode, s16 frameNo);
void fn_1_52C(s16 mode, s16 frameNo);
void ObjectSetup(void);
void fn_1_590(void);

void fn_1_5A8(void);
void fn_1_690(s32 side, s32 motNo);
BOOL fn_1_6F8(s32 side);
float fn_1_760(s32 side);
s32 fn_1_7C8(s32 no);
void fn_1_848(void);
void fn_1_C0C(OMOBJ *obj);
void fn_1_C44(OMOBJ *obj);
void fn_1_EE0(OMOBJ *obj);
void fn_1_1060(OMOBJ *obj);
void fn_1_1124(s32 side);
void fn_1_1180(s32 side);
void fn_1_11F0(void);
void fn_1_134C(void);
void fn_1_1510(void);

void fn_1_1690(void);
void fn_1_16F4(OMOBJ *obj);
void fn_1_1EA4(void);
void fn_1_1EA8(s32 no, HuVecF *pos, Mtx mtx);
void fn_1_1F38(s32 no, Mtx mtx);
void fn_1_1FB4(s32 side, s32 seqNo);
void fn_1_205C(s32 side);
void fn_1_20A0(s32 side);
void fn_1_20E4(MGPLAYER *player);
void fn_1_2110(MGPLAYER *player);

int fn_1_213C(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b);
void fn_1_215C(M644_PLAYER *work);
void fn_1_21B8(M644_PLAYER *work);
void fn_1_2288(M644_PLAYER *work);
void fn_1_24D4(M644_PLAYER *work);
void fn_1_28CC(M644_PLAYER *work);
BOOL fn_1_2B44(M644_PLAYER *work);
s32 fn_1_2FE0(M644_PLAYER *work);
s32 fn_1_32D0(M644_PLAYER *work);
void fn_1_3338(OMOBJ *obj);
void fn_1_3BBC(OMOBJ *obj);
void fn_1_4440(OMOBJ *obj);
void fn_1_46C0(OMOBJ *obj);
void fn_1_4940(OMOBJ *obj);

/* part 2 */
s32 fn_1_4E84(void);
void fn_1_559C(s32 grpNo);
void fn_1_56D4(s32 grpNo);
void fn_1_58A8(OMOBJ *obj);
s32 fn_1_6588(s32 rockNo);
float fn_1_65A4(s32 grpNo, s32 rockNo, s32 no);
void fn_1_6684(s32 rockNo, s32 no, HuVecF *pos);
void fn_1_671C(s32 rockNo, s32 no, HuVecF *pos);
float fn_1_6768(s32 rockNo, s32 no);
s32 fn_1_67CC(s32 rockNo, s32 no);
s32 fn_1_6838(void);
void fn_1_7D98(void);
void fn_1_7FF4(s32 grpNo, s32 no, HuVecF *pos);
void fn_1_80D4(s32 grpNo, Mtx mtx);
s16 fn_1_9114(void);
s32 fn_1_9124(s32 grpNo);
void fn_1_913C(s32 grpNo);
float fn_1_9178(s32 grpNo);
void fn_1_9190(void);
void fn_1_94A4(s32 side);
void fn_1_9614(void);
void fn_1_9664(void);

#endif
