#include "game/actman.h"
#include "game/audio.h"
#include "game/charman.h"
#include "game/data.h"
#include "game/frand.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/memory.h"
#include "game/mic.h"
#include "game/object.h"
#include "game/process.h"
#include "game/sprite.h"
#include "game/wipe.h"
#include "datadir_enum.h"
#include "humath.h"
#include "string.h"

/* Provisional: these types, externs and prototypes belong in include/REL/mikeactdll.h. */
typedef struct MikeActPlayer_s {
    /* 0x00 */ MGPLAYER *playerP;
    /* 0x04 */ s16 playerNo;
    /* 0x06 */ s16 charNo;
    /* 0x08 */ s16 attr;
    /* 0x0C */ int unkC;
    /* 0x10 */ int unk10;
    /* 0x14 */ float rotY;
    /* 0x18 */ int unk18[3];
    /* 0x24 */ s16 laneNo;
    /* 0x26 */ s16 laneNext;
    /* 0x28 */ int unk28[13];
} MIKEACT_PLAYER;

typedef struct MikeActObj_s {
    /* 0x00 */ s16 type;
    /* 0x02 */ s16 stat;
    /* 0x04 */ HU3D_MODELID mdlId;
    /* 0x08 */ HuVecF pos;
    /* 0x14 */ MGACTOR *actorP;
    /* 0x18 */ s16 colNo;
    /* 0x1A */ HU3D_MODELID colMdlId;
    /* 0x1C */ u32 colMask;
    /* 0x20 */ int work[4];
} MIKEACT_OBJ;

typedef struct MikeActGate_s {
    /* 0x00 */ s16 mode;
    /* 0x02 */ s16 time;
    /* 0x04 */ int unk4;
    /* 0x08 */ HuVecF pos;
    /* 0x14 */ MIKEACT_OBJ *objP;
    /* 0x18 */ HU3D_MODELID mdlId;
    /* 0x1A */ HU3D_MODELID colMdlId;
    /* 0x1C */ HU3D_MODELID exitMdlId;
} MIKEACT_GATE;

typedef struct MikeActEnemy_s {
    /* 0x00 */ MGACTOR *actorP;
    /* 0x04 */ int unk4;
    /* 0x08 */ HuVecF pos;
    /* 0x14 */ int unk14;
    /* 0x18 */ MIKEACT_OBJ *objP;
    /* 0x1C */ HU3D_MODELID mdlId;
} MIKEACT_ENEMY;

typedef struct MikeActBlock_s {
    /* 0x00 */ MIKEACT_OBJ *objP;
    /* 0x04 */ HU3D_MODELID mdlId;
    /* 0x06 */ HU3D_MODELID colMdlId;
} MIKEACT_BLOCK;

typedef struct MikeActBlockPos_s {
    /* 0x00 */ int area;
    /* 0x04 */ int x;
    /* 0x08 */ int z;
    /* 0x0C */ int rot;
} MIKEACT_BLOCKPOS;

typedef struct MikeActCannon_s {
    /* 0x00 */ s16 objNo;
    /* 0x02 */ s16 bodyNo;
    /* 0x04 */ HU3D_MODELID wheelMdlId[4];
    /* 0x0C */ s16 mode;
    /* 0x0E */ s16 laneNo;
    /* 0x10 */ s16 time;
    /* 0x14 */ float wheelRot;
    /* 0x18 */ float endX;
    /* 0x1C */ float oldX;
    /* 0x20 */ int moveSeNo;
    /* 0x24 */ int seNo;
} MIKEACT_CANNON;

typedef struct MikeActSmoke_s {
    /* 0x00 */ HU3D_MODELID mdlId;
    /* 0x02 */ s16 mode;
    /* 0x04 */ float scale;
    /* 0x08 */ float tpLvl;
} MIKEACT_SMOKE;

typedef struct MikeActShot_s {
    /* 0x000 */ HU3D_MODELID mdlId;
    /* 0x004 */ float dist;
    /* 0x008 */ s16 mode;
    /* 0x00A */ s16 time;
    /* 0x00C */ MIKEACT_SMOKE smoke[32];
} MIKEACT_SHOT;

typedef struct MikeActFire_s {
    /* 0x00 */ HU3D_MODELID mdlId;
    /* 0x04 */ HuVecF pos;
    /* 0x10 */ HuVecF vel;
    /* 0x1C */ float scale;
    /* 0x20 */ float tpLvl;
    /* 0x24 */ u32 time;
    /* 0x28 */ s16 mode;
} MIKEACT_FIRE;

typedef struct MikeActBurner_s {
    /* 0x000 */ s16 mode;
    /* 0x002 */ s16 objNo;
    /* 0x004 */ s16 coreObjNo;
    /* 0x006 */ s16 type;
    /* 0x008 */ int breakF;
    /* 0x00C */ int hitF;
    /* 0x010 */ MIKEACT_FIRE fire[20];
    /* 0x380 */ s16 fireNum;
    /* 0x382 */ s16 time;
    /* 0x384 */ int seNo;
} MIKEACT_BURNER;

typedef struct MikeActView_s {
    /* 0x00 */ int unk0;
    /* 0x04 */ void *moveP;
    /* 0x08 */ HuVecF pos;
} MIKEACT_VIEW;

typedef void (*MIKEACT_TALK_HOOK)(HUMC_RESPONSE *resp);
typedef void (*MIKEACT_STAGE_HOOK)(void);

extern OMOBJMAN *lbl_1_bss_6C;
extern int lbl_1_bss_88;
extern MIKEACT_PLAYER *lbl_1_bss_B8;
extern MIKEACT_PLAYER *lbl_1_bss_C4[5];
extern MIKEACT_VIEW *lbl_1_bss_F0;
extern s16 lbl_1_bss_1AA;
extern MIKEACT_OBJ lbl_1_bss_1B8[256];
extern float lbl_1_data_42C[3];

void fn_1_300(MIKEACT_STAGE_HOOK hook);
void fn_1_310(MIKEACT_STAGE_HOOK hook);
void fn_1_1B40(s16 contextNo, MIKEACT_TALK_HOOK hook);
void fn_1_1BF4(void);
void fn_1_1E1C(u32 mesBase, s16 numItem);
void fn_1_1F5C(void);
BOOL fn_1_1F70(void);
void fn_1_1F94(void);
void fn_1_1FD4(void);
int fn_1_30A0(HuVecF *pos, int seNo);
int fn_1_30E4(int seNo);
void fn_1_3128(int seNo);
void fn_1_35A0(s16 time);
void fn_1_3608(void);
void fn_1_36E4(s16 mode);
void fn_1_4518(COL_NARROW_HOOK hook);
void fn_1_45A0(MGACTOR_CORRECT_HOOK hook);
void fn_1_45B0(MIKEACT_PLAYER *player, s16 attr);
void fn_1_45C4(MIKEACT_PLAYER *player, s16 attr);
void fn_1_49D0(MIKEACT_PLAYER *player);
void fn_1_4A70(MIKEACT_PLAYER *player);
void fn_1_4C84(HuVecF *pos);
void fn_1_665C(MIKEACT_PLAYER *player, s16 motNo);
void fn_1_69EC(MIKEACT_PLAYER *player, s16 motNo);
void fn_1_EA08(int dispF);
void fn_1_EACC(void);
void fn_1_F0B8(void);
s16 fn_1_F138(void);
void fn_1_F148(void);
void fn_1_F188(void);
void fn_1_F370(u32 mesNum, u16 time);
void fn_1_F598(void);
void fn_1_F5BC(void);
s16 fn_1_FC80(u32 mesNum);
void fn_1_FE94(int dispF);
s16 fn_1_107EC(HU3D_MODELID mdlId);
s16 fn_1_1092C(MGACTOR *actorP, HuVecF *pos);
s16 fn_1_10AE0(HU3D_MODELID mdlId, HU3D_MODELID colMdlId, HuVecF *pos);
s16 fn_1_10CFC(HU3D_MODELID mdlId, HuVecF *pos);
void fn_1_10E64(s16 objNo);
void fn_1_10F38(s16 objNo, HuVecF *pos);
void fn_1_10F68(s16 objNo, HuVecF *pos);
void fn_1_10F98(s16 objNo, u32 colMask);
void fn_1_10FB4(s16 objNo);
s16 fn_1_1106C(int actorNo);
void fn_1_111A8(HuVecF *posTbl, int num);
void fn_1_11690(HuVecF *posTbl, int num);
int fn_1_15B9C(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b);
void fn_1_15BA4(MGACTOR *actorP, int param);
int fn_1_16334(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b);
int fn_1_16624(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b);
int fn_1_1662C(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b);

void fn_1_1698C(void);
void fn_1_17B5C(void);
void fn_1_186D0(HU3D_MODEL *modelP, HU3D_PARTICLE *particleP, Mtx mtx);
void fn_1_18880(int stageNo);
void fn_1_18C54(void);
void fn_1_1A230(void);
void fn_1_1A234(void);
void fn_1_1AED4(HUMC_RESPONSE *resp);
void fn_1_1AFB0(void);
void fn_1_1AFD0(void);
BOOL fn_1_1B07C(void);
void fn_1_1B2B8(void);
void fn_1_1C53C(HUMC_RESPONSE *resp);
void fn_1_1C7B4(void);
void fn_1_1C7D4(void);
BOOL fn_1_1C880(void);
void fn_1_1CDEC(void);
void fn_1_1D594(void);
void fn_1_1DB7C(OMOBJ *obj);
HU3D_MODELID fn_1_1DC68(HuVecF *pos);
void fn_1_1DCF4(MGACTOR *actorP, int param);
void fn_1_1DD38(s16 objNo, HuVecF *pos1, HuVecF *pos2);
int fn_1_1DEE0(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b);
void fn_1_1E0C4(OMOBJ *obj);
void fn_1_1E29C(void);
void fn_1_1E2F0(void);
void fn_1_1ED4C(HUMC_RESPONSE *resp);
void fn_1_1F18C(void);
BOOL fn_1_1FB7C(void);
void fn_1_1FFE8(HUMC_RESPONSE *resp);
void fn_1_20188(OMOBJ *obj);
void fn_1_204F0(HuVecF *pos);
void fn_1_205EC(MIKEACT_SHOT *shot);
void fn_1_20808(OMOBJ *obj);
void fn_1_2116C(OMOBJ *obj);
void fn_1_21304(OMOBJ *obj);
void fn_1_21590(MIKEACT_BURNER *burner, s16 downF);
void fn_1_217BC(MIKEACT_BURNER *burner);
void fn_1_21954(MIKEACT_BURNER *burner);

int rand8(void);

/* .text 0x1698C-0x1CDEC, .bss 0x3400-0x37C0, .data 0x1100-0x1A68: the second stage */

/* .bss comes out in reverse definition order */
int lbl_1_bss_375C[25];
MIKEACT_ENEMY lbl_1_bss_36FC[3];
MIKEACT_GATE lbl_1_bss_363C[2][3];
MIKEACT_BLOCK lbl_1_bss_3624[3];
HU3D_MODELID lbl_1_bss_3622;
HU3D_MODELID lbl_1_bss_3618[5];
HU3D_MODELID lbl_1_bss_360C[6];
HU3D_MODELID lbl_1_bss_3606[3];
HU3D_MODELID lbl_1_bss_3600[3];
HU3D_MODELID lbl_1_bss_35FE;
HU3D_MODELID lbl_1_bss_35FC;
HU3D_MODELID lbl_1_bss_35FA;
HU3D_MODELID lbl_1_bss_35F8;
HU3D_MODELID lbl_1_bss_35F6;
HU3D_MODELID lbl_1_bss_35F4;
ANIMDATA *lbl_1_bss_35F0;
s16 lbl_1_bss_35EC;
HU3D_MODELID lbl_1_bss_35EA;
HU3D_MODELID lbl_1_bss_35E4[3];
HU3D_MODELID lbl_1_bss_35C4[16];
s16 lbl_1_bss_35A4[16];
HuVecF lbl_1_bss_34E4[16];
HuVecF lbl_1_bss_3424[16];
s16 lbl_1_bss_3422;
s16 lbl_1_bss_3420;
u32 lbl_1_bss_341C;
s16 lbl_1_bss_3418;
s16 lbl_1_bss_3416;
s16 lbl_1_bss_3414;
float lbl_1_bss_3410;
float lbl_1_bss_340C;
float lbl_1_bss_3408;
int lbl_1_bss_3404;
int lbl_1_bss_3400;

HuVecF lbl_1_data_1100 = { 0.0f, 5000.0f, 50000.0f };

HuVecF lbl_1_data_110C = { 0.1f, -1.0f, -0.8f };

GXColor lbl_1_data_1118 = { 96, 96, 120, 255 };

HuVecF lbl_1_data_111C[13] = {
    { 5300.0f, 0.0f, 0.0f },
    { 7000.0f, 0.0f, 300.0f },
    { 9000.0f, 0.0f, 0.0f },
    { 15900.0f, 0.0f, -300.0f },
    { 36300.0f, 0.0f, 300.0f },
    { 37500.0f, 0.0f, 0.0f },
    { 42200.0f, 0.0f, -300.0f },
    { 42200.0f, 0.0f, 0.0f },
    { 43400.0f, 0.0f, 0.0f },
    { 42200.0f, 0.0f, 300.0f },
    { 44700.0f, 0.0f, -300.0f },
    { 45800.0f, 0.0f, 0.0f },
    { 47300.0f, 0.0f, 300.0f },
};

HuVecF lbl_1_data_11B8[1] = {
    { 24000.0f, 0.0f, 0.0f },
};

HuVecF lbl_1_data_11C4[12] = {
    { 3200.0f, 0.0f, 300.0f },
    { 9900.0f, 0.0f, -300.0f },
    { 14700.0f, 0.0f, 300.0f },
    { 17200.0f, 0.0f, -300.0f },
    { 18200.0f, 0.0f, 300.0f },
    { 30200.0f, 0.0f, -300.0f },
    { 37300.0f, 0.0f, 300.0f },
    { 36300.0f, 0.0f, 0.0f },
    { 43400.0f, 0.0f, -300.0f },
    { 43400.0f, 0.0f, 300.0f },
    { 45800.0f, 0.0f, -300.0f },
    { 48300.0f, 0.0f, 300.0f },
};

HuVecF lbl_1_data_1254[6] = {
    { 9900.0f, 0.0f, 300.0f },
    { 16600.0f, 0.0f, 300.0f },
    { 28400.0f, 0.0f, 0.0f },
    { 31800.0f, 0.0f, 0.0f },
    { 32100.0f, 0.0f, 0.0f },
    { 46100.0f, 0.0f, 300.0f },
};

MGACTOR_PARAM lbl_1_data_129C = { 2000.0f, 149.9f, 12, 5, fn_1_16624, 0x20, 0, NULL };

HuVecF lbl_1_data_12BC[9] = {
    { 3200.0f, 0.0f, -300.0f },
    { 8100.0f, 0.0f, 0.0f },
    { 27600.0f, 0.0f, 0.0f },
    { 27600.0f, 0.0f, 300.0f },
    { 29800.0f, 0.0f, 0.0f },
    { 30700.0f, 0.0f, 0.0f },
    { 31000.0f, 0.0f, 300.0f },
    { 38500.0f, 0.0f, -300.0f },
    { 47000.0f, 0.0f, -300.0f },
};

MGACTOR_PARAM lbl_1_data_1328 = { 100.0f, 149.9f, 13, 5, fn_1_16334, 0x20, 0, NULL };

MIKEACT_BLOCKPOS lbl_1_data_1348[3][25] = {
    {
        { 2, 20, 0, 0 },
        { 2, 30, 1, 0 },
        { 2, 10, 2, 0 },
        { -1, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
    },
    {
        { 5, 33, 0, 0 },
        { 5, 28, 1, 0 },
        { 5, 33, 1, 0 },
        { 5, 38, 1, 0 },
        { 5, 28, 2, 0 },
        { 5, 33, 0, 1 },
        { 5, 36, 0, 1 },
        { 5, 39, 0, 1 },
        { 5, 28, 3, 1 },
        { 5, 31, 3, 1 },
        { 5, 34, 3, 1 },
        { 5, 37, 3, 1 },
        { 6, 13, 1, 0 },
        { 6, 13, 2, 0 },
        { 6, 20, 0, 0 },
        { 6, 20, 1, 0 },
        { 6, 27, 1, 0 },
        { 6, 27, 2, 0 },
        { 7, 3, 1, 0 },
        { 7, 3, 1, 1 },
        { 7, 6, 1, 1 },
        { 7, 3, 2, 1 },
        { 7, 6, 2, 1 },
        { 8, 46, 2, 0 },
        { -1, 0, 0, 0 },
    },
    {
        { 9, 35, 0, 1 },
        { 9, 38, 0, 1 },
        { 9, 41, 0, 1 },
        { 9, 35, 1, 1 },
        { 9, 38, 1, 1 },
        { 9, 41, 1, 1 },
        { 9, 35, 2, 1 },
        { 9, 38, 2, 1 },
        { 9, 41, 2, 1 },
        { 9, 35, 3, 1 },
        { 9, 38, 3, 1 },
        { 9, 41, 3, 1 },
        { 10, 10, 1, 0 },
        { 10, 31, 1, 0 },
        { -1, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
    },
};

MGACTOR_PARAM lbl_1_data_1818 = { 25.0f, 25.0f, 4, 5, fn_1_1662C, 0x22, 0, NULL };

int lbl_1_data_1838[2] = { 1, 1 };

float lbl_1_data_1840[2] = { 19500.0f, 34200.0f };

OM_CAMERA_VIEW lbl_1_data_1848 = { { 11740.0f, 353.5f, 148.0f }, { -30.0f, -3.0f, 0.0f }, 3544.0f };

HuVecF lbl_1_data_1864[4] = {
    { 10900.0f, 0.0f, 0.0f },
    { 10800.0f, 0.0f, -300.0f },
    { 11000.0f, 0.0f, -300.0f },
    { 11200.0f, 0.0f, -300.0f },
};

HuVecF lbl_1_data_1894[4] = {
    { 11200.0f, 0.0f, 0.0f },
    { 11440.0f, 100.0f, -300.0f },
    { 11440.0f, 100.0f, 0.0f },
    { 11440.0f, 100.0f, 300.0f },
};

OM_CAMERA_VIEW lbl_1_data_18C4 = { { 40101.0f, 352.0f, 120.0f }, { -21.0f, 0.0f, 0.0f }, 3670.0f };

HuVecF lbl_1_data_18E0[4] = {
    { 39400.0f, 0.0f, 0.0f },
    { 39260.0f, 0.0f, -254.0f },
    { 39420.0f, 0.0f, -254.0f },
    { 39580.0f, 0.0f, -254.0f },
};

HuVecF lbl_1_data_1910[4] = {
    { 39500.0f, 0.0f, 0.0f },
    { 39560.0f, 0.0f, -254.0f },
    { 39720.0f, 0.0f, -254.0f },
    { 39880.0f, 0.0f, -254.0f },
};

HuVecF lbl_1_data_1940[6] = {
    { 15510.0f, 0.0f, -590.0f },
    { 17410.0f, 0.0f, -590.0f },
    { 20510.0f, 0.0f, -590.0f },
    { 22410.0f, 0.0f, -590.0f },
    { 25510.0f, 0.0f, -590.0f },
    { 27410.0f, 0.0f, -590.0f },
};

GXColor lbl_1_data_1988 = { 255, 255, 255, 255 };

void fn_1_1698C(void)
{
    int i;
    s16 temp;
    s16 temp2;
    int j;
    s16 temp3;
    s16 temp4;
    int temp5;
    s16 temp6;
    s16 temp7;
    int temp8;
    HuVecF blockPos;

    for (i = 0; i < 13; i++) {
        lbl_1_data_111C[i].x += 150.0f;
    }
    for (i = 0; i < 1; i++) {
        lbl_1_data_11B8[i].x += 150.0f;
    }
    for (i = 0; i < 12; i++) {
        lbl_1_data_11C4[i].x += 250.0f;
    }
    for (i = 0; i < 6; i++) {
        lbl_1_data_1254[i].x += 150.0f;
    }
    for (i = 0; i < 9; i++) {
        lbl_1_data_12BC[i].x += 150.0f;
    }
    lbl_1_bss_35F6 = Hu3DGLightCreateV(&lbl_1_data_1100, &lbl_1_data_110C, &lbl_1_data_1118);
    Hu3DGLightStaticSet(lbl_1_bss_35F6, 1);
    Hu3DGLightInfinitytSet(lbl_1_bss_35F6);
    fn_1_111A8(lbl_1_data_111C, 13);
    fn_1_11690(lbl_1_data_11B8, 1);
    for (i = 0; i < 12; i++) {
        if (i == 0) {
            temp2 = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mikeact, 50), HU_MEMNUM_OVL, HEAP_MODEL));
            temp4 = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mikeact, 51), HU_MEMNUM_OVL, HEAP_MODEL));
            temp = temp2;
            temp3 = temp4;
        } else {
            temp = Hu3DModelLink(temp2);
            temp3 = Hu3DModelLink(temp4);
        }
        Hu3DModelShadowMapSet(temp);
        Hu3DModelLayerSet(temp, 6);
        Hu3DModelAttrSet(temp, HU3D_MOTATTR_LOOP);
        fn_1_10AE0(temp, temp3, &lbl_1_data_11C4[i]);
    }
    for (i = 0; i < 9; i++) {
        if (i == 0) {
            temp2 = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mikeact, 7), HU_MEMNUM_OVL, HEAP_MODEL));
            temp = temp2;
        } else {
            temp = Hu3DModelLink(temp2);
        }
        Hu3DModelPosSet(temp, lbl_1_data_12BC[i].x - 240.0f, 0.0f, lbl_1_data_12BC[i].z);
        fn_1_107EC(temp);
    }
    for (i = 0; i < 6; i++) {
        if (i == 0) {
            temp2 = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mikeact, 58), HU_MEMNUM_OVL, HEAP_MODEL));
            temp4 = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mikeact, 60), HU_MEMNUM_OVL, HEAP_MODEL));
            temp = temp2;
            temp3 = temp4;
        } else {
            temp = Hu3DModelLink(temp2);
            temp3 = Hu3DModelLink(temp4);
        }
        Hu3DModelShadowMapSet(temp);
        Hu3DModelLayerSet(temp, 6);
        temp5 = fn_1_10AE0(temp, temp3, &lbl_1_data_1254[i]);
        lbl_1_bss_1B8[temp5].work[0] = 2;
    }
    for (i = 0, j = 0; i < 24; i++) {
        if (i == 0) {
            temp2 = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mikeact, 52), HU_MEMNUM_OVL, HEAP_MODEL));
            temp4 = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mikeact, 54), HU_MEMNUM_OVL, HEAP_MODEL));
            temp = temp2;
            temp3 = temp4;
        } else {
            temp = Hu3DModelLink(temp2);
            temp3 = Hu3DModelLink(temp4);
        }
        Hu3DModelLayerSet(temp, 6);
        if (j > 0 || lbl_1_data_1348[0][i].area == -1) {
            blockPos.x = 59000.0f + (float)((j / 3) * 100);
            blockPos.y = 0.0f;
            blockPos.z = (float)((j % 3) * 300 - 300);
            j++;
        } else {
            blockPos.x = (float)((lbl_1_data_1348[0][i].area - 1) * 0x1388 + lbl_1_data_1348[0][i].x * 100 - 1000);
            blockPos.y = 0.0f;
            blockPos.z = (float)(lbl_1_data_1348[0][i].z * 300 - 450);
            if (lbl_1_data_1348[0][i].rot == 0) {
                blockPos.z += 150.0f;
            } else {
                blockPos.x += 150.0f;
                Hu3DModelRotSet(temp, 0.0f, 90.0f, 0.0f);
                Hu3DModelRotSet(temp3, 0.0f, 90.0f, 0.0f);
            }
        }
        Hu3DModelPosSetV(temp, &blockPos);
        Hu3DModelPosSetV(temp3, &blockPos);
        temp5 = fn_1_10AE0(temp, temp3, &blockPos);
        lbl_1_bss_1B8[temp5].work[0] = 3;
        lbl_1_bss_1B8[temp5].work[1] = lbl_1_data_1348[0][i].rot * 90;
        lbl_1_bss_375C[i] = temp5;
    }
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 3; j++) {
            HuVecF gatePos = { 0.0f, 0.0f, 0.0f };

            if (i == 0 && j == 0) {
                temp2 = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mikeact, 61), HU_MEMNUM_OVL, HEAP_MODEL));
                temp7 = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mikeact, 63), HU_MEMNUM_OVL, HEAP_MODEL));
                temp4 = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mikeact, 62), HU_MEMNUM_OVL, HEAP_MODEL));
                temp = temp2;
                temp6 = temp7;
                temp3 = temp4;
            } else {
                temp = Hu3DModelLink(temp2);
                temp6 = Hu3DModelLink(temp7);
                temp3 = Hu3DModelLink(temp4);
            }
            Hu3DModelLayerSet(temp, 6);
            Hu3DMotionStartEndSet(temp, 0.0f, 60.0f);
            Hu3DModelAttrSet(temp, HU3D_MOTATTR_LOOP);
            Hu3DModelAttrReset(temp, HU3D_MOTATTR_PAUSE);
            gatePos.x = 150.0f + lbl_1_data_1840[i];
            gatePos.y = 0.0f;
            gatePos.z = (float)(j * 300 - 300);
            temp8 = fn_1_10AE0(temp, temp3, &gatePos);
            lbl_1_bss_363C[i][j].mode = 0;
            lbl_1_bss_363C[i][j].time = 0;
            lbl_1_bss_363C[i][j].pos.x = gatePos.x;
            lbl_1_bss_363C[i][j].pos.y = gatePos.y;
            lbl_1_bss_363C[i][j].pos.z = gatePos.z;
            lbl_1_bss_363C[i][j].objP = &lbl_1_bss_1B8[temp8];
            lbl_1_bss_363C[i][j].mdlId = temp;
            lbl_1_bss_363C[i][j].colMdlId = temp3;
            lbl_1_bss_363C[i][j].exitMdlId = temp6;
            gatePos.x += 900.0f;
            fn_1_10CFC(temp6, &gatePos);
            Hu3DMotionStartEndSet(temp6, 0.0f, 60.0f);
            Hu3DModelAttrSet(temp6, HU3D_MOTATTR_LOOP);
            Hu3DModelAttrReset(temp6, HU3D_MOTATTR_PAUSE);
            Hu3DModelLayerSet(temp6, 6);
        }
    }
    for (i = 0; i < 3; i++) {
        HuVecF boxPos = { -2000.0f, -1000.0f, 0.0f };

        if (i == 0) {
            temp2 = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mikeact, 4), HU_MEMNUM_OVL, HEAP_MODEL));
            temp4 = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mikeact, 6), HU_MEMNUM_OVL, HEAP_MODEL));
            temp = temp2;
            temp3 = temp4;
        } else {
            temp = Hu3DModelLink(temp2);
            temp3 = Hu3DModelLink(temp4);
        }
        lbl_1_bss_3624[i].mdlId = temp;
        lbl_1_bss_3624[i].colMdlId = temp3;
        Hu3DModelAttrSet(temp, HU3D_MOTATTR_LOOP);
        Hu3DModelLayerSet(temp, 6);
        temp5 = fn_1_10AE0(temp, temp3, &boxPos);
        lbl_1_bss_3624[i].objP = &lbl_1_bss_1B8[temp5];
    }
    Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mikeact, 71), HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_3622 = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mikeact, 71), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelAttrSet(lbl_1_bss_3622, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrReset(lbl_1_bss_3622, HU3D_MOTATTR_PAUSE);
    Hu3DModelLayerSet(lbl_1_bss_3622, 6);
    lbl_1_bss_35EA = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mikeact, 3), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelAttrSet(lbl_1_bss_35EA, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(lbl_1_bss_35EA, HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrSet(lbl_1_bss_35EA, HU3D_ATTR_ZCMP_OFF);
    for (i = 0; i < 3; i++) {
        u32 dataNum[3] = { DATANUM(DATA_mikeact, 56), DATANUM(DATA_mikeact, 59), DATANUM(DATA_mikeact, 53) };

        lbl_1_bss_35E4[i] = Hu3DModelCreate(HuDataSelHeapReadNum(dataNum[i], HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelAttrSet(lbl_1_bss_35E4[i], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(lbl_1_bss_35E4[i], HU3D_MOTATTR_PAUSE);
        Hu3DModelLayerSet(lbl_1_bss_35E4[i], 7);
    }
    for (i = 0; i < 5; i++) {
        HuVecF posTbl[5] = {
            { 31940.0f, 190.0f, -550.0f },
            { 34020.0f, 190.0f, -550.0f },
            { 36020.0f, 190.0f, -550.0f },
            { 38020.0f, 190.0f, -550.0f },
            { 39055.0f, 190.0f, -550.0f }
        };

        if (i == 0) {
            temp2 = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mikeact, 64), HU_MEMNUM_OVL, HEAP_MODEL));
            temp = temp2;
        } else {
            temp = Hu3DModelLink(temp2);
        }
        Hu3DModelAttrSet(temp, HU3D_MOTATTR_LOOP);
        Hu3DModelLayerSet(temp, 6);
        fn_1_10CFC(temp, &posTbl[i * 3]);
        lbl_1_bss_3618[i] = temp;
    }
    for (i = 0; i < 6; i++) {
        if (i == 0) {
            temp2 = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mikeact, 65), HU_MEMNUM_OVL, HEAP_MODEL));
            temp = temp2;
        } else {
            temp = Hu3DModelLink(temp2);
        }
        Hu3DModelAttrSet(temp, HU3D_MOTATTR_PAUSE);
        Hu3DModelAttrSet(temp, HU3D_MOTATTR_LOOP);
        Hu3DModelLayerSet(temp, 6);
        fn_1_10CFC(temp, &lbl_1_data_1940[i]);
        lbl_1_bss_360C[i] = temp;
    }
    for (i = 0; i < 3; i++) {
        if (i == 0) {
            temp2 = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mikeact, 72), HU_MEMNUM_OVL, HEAP_MODEL));
            temp = temp2;
        } else {
            temp = Hu3DModelLink(temp2);
        }
        Hu3DModelAttrSet(temp, HU3D_ATTR_DISPOFF);
        Hu3DModelLayerSet(temp, 5);
        lbl_1_bss_3606[i] = temp;
    }
    for (i = 0; i < 3; i++) {
        HuVecF pos = lbl_1_data_1910[i + 1];

        if (i == 0) {
            temp2 = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mikeact, 68), HU_MEMNUM_OVL, HEAP_MODEL));
            temp = temp2;
        } else {
            temp = Hu3DModelLink(temp2);
        }
        Hu3DModelAttrSet(temp, HU3D_MOTATTR_PAUSE);
        Hu3DModelLayerSet(temp, 5);
        pos.y += 75.0f;
        pos.z += -75.0f;
        Hu3DModelPosSetV(temp, &pos);
        lbl_1_bss_3600[i] = temp;
    }
    for (i = 0; i < 4; i++) {
        HuVecF posTbl[4] = {
            { 11590.0f, 525.0f, 220.0f },
            { 39000.0f, 0.0f, 0.0f },
            { 40400.0f, 0.0f, 0.0f },
            { 40400.0f, 0.0f, 0.0f }
        };
        u32 dataNum[4] = { DATANUM(DATA_mikeact, 66), DATANUM(DATA_mikeact, 67), DATANUM(DATA_mikeact, 70), DATANUM(DATA_mikeact, 69) };

        temp = Hu3DModelCreate(HuDataSelHeapReadNum(dataNum[i], HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelAttrSet(temp, HU3D_MOTATTR_PAUSE);
        Hu3DModelLayerSet(temp, 6);
        fn_1_10CFC(temp, &posTbl[i]);
        if (i == 0) {
            lbl_1_bss_35FE = temp;
        } else if (i == 1) {
            lbl_1_bss_35FC = temp;
        } else if (i == 2) {
            lbl_1_bss_35FA = temp;
        } else if (i == 3) {
            lbl_1_bss_35F8 = temp;
        }
    }
    fn_1_300(fn_1_18C54);
    fn_1_310(fn_1_1A230);
    lbl_1_bss_3422 = 0;
    lbl_1_bss_3420 = 0;
}

void fn_1_17B5C(void)
{
    int i;
    s16 temp;
    s16 temp2;
    MGACTOR *temp3;
    int temp4;
    int temp5;
    float value;
    float value2;
    float value3;
    COL_ATTRPARAM colAttr;

    for (i = 0; i < 9; i++) {
        if (i == 0) {
            temp2 = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mikeact, 55), HU_MEMNUM_OVL, HEAP_MODEL));
            Hu3DModelAttrSet(temp2, HU3D_MOTATTR_PAUSE);
            temp = temp2;
        } else {
            temp = Hu3DModelLink(temp2);
        }
        temp3 = MgActorCreate(&lbl_1_data_1328, temp);
        Hu3DModelShadowMapSet(temp);
        MgActorColMaskSet(temp3, 4);
        temp4 = fn_1_1092C(temp3, &lbl_1_data_12BC[i]);
        lbl_1_bss_1B8[temp4].work[0] = 1;
    }
    value = -1000.0f;
    for (i = 0; i < 3; i++) {
        HuVecF push = { 0.0f, 0.0f, 6.0f };

        if (i == 0) {
            temp2 = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mikeact, 73), HU_MEMNUM_OVL, HEAP_MODEL));
            Hu3DModelAttrSet(temp2, HU3D_MOTATTR_PAUSE);
            temp = temp2;
        } else {
            temp = Hu3DModelLink(temp2);
        }
        Hu3DMotionSet(temp, Hu3DJointMotion(temp, HuDataSelHeapReadNum(DATANUM(DATA_mikeact, 74), HU_MEMNUM_OVL, HEAP_MODEL)));
        Hu3DModelShadowSet(temp);
        Hu3DModelAttrSet(temp, HU3D_MOTATTR_LOOP);
        Hu3DModelAttrReset(temp, HU3D_MOTATTR_PAUSE);
        Hu3DModelLayerSet(temp, 6);
        temp3 = MgActorCreate(&lbl_1_data_1818, temp);
        MgActorColMaskSet(temp3, 1);
        MgActorGravitySet(temp3, 0.0f);
        MgActorRotYSet(temp3, 270.0f);
        MgActorPushSet(temp3, &push);
        lbl_1_bss_36FC[i].pos.x = -2000.0f;
        lbl_1_bss_36FC[i].pos.y = 35.0f;
        lbl_1_bss_36FC[i].pos.z = (float)(i * 300 - 300);
        temp5 = fn_1_1092C(temp3, &lbl_1_bss_36FC[i].pos);
        lbl_1_bss_36FC[i].objP = &lbl_1_bss_1B8[temp5];
        lbl_1_bss_36FC[i].mdlId = temp;
        lbl_1_bss_36FC[i].actorP = temp3;
        lbl_1_bss_36FC[i].unk4 = 0;
    }
    for (i = 0; i < 16; i++) {
        do {
            value2 = 560.0f * ((float)rand8() / 255.0f) - 280.0f;
        } while (value - 50.0f < value2 && value2 < 50.0f + value);
        if (i == -1) {
            temp2 = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mikeact, 73), HU_MEMNUM_OVL, HEAP_MODEL));
            temp = temp2;
        } else {
            temp = Hu3DModelLink(temp2);
        }
        Hu3DMotionSet(temp, Hu3DJointMotion(temp, HuDataSelHeapReadNum(DATANUM(DATA_mikeact, 74), HU_MEMNUM_OVL, HEAP_MODEL)));
        lbl_1_bss_35C4[i] = temp;
        value = value2;
        lbl_1_bss_34E4[i].x = 40400.0f + 180.0f * ((float)(i % 4) - 1.5f) + 130.0f * ((float)rand8() / 255.0f - 0.5f);
        lbl_1_bss_34E4[i].y = 40.0f;
        lbl_1_bss_34E4[i].z = 200.0f * ((float)(i / 4) - 1.5f) + 150.0f * ((float)rand8() / 255.0f - 0.5f);
        Hu3DModelPosSetV(lbl_1_bss_35C4[i], &lbl_1_bss_34E4[i]);
        Hu3DModelRotSet(lbl_1_bss_35C4[i], 0.0f, 360.0f * ((float)rand8() * 0.00390625f), 0.0f);
        Hu3DModelAttrSet(lbl_1_bss_35C4[i], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(lbl_1_bss_35C4[i], HU3D_MOTATTR_LOOP);
        Hu3DModelAttrReset(lbl_1_bss_35C4[i], HU3D_MOTATTR_PAUSE);
        value3 = Hu3DMotionMaxTimeGet(lbl_1_bss_35C4[i]);
        Hu3DMotionTimeSet(lbl_1_bss_35C4[i], (float)rand8() * 0.00390625f * value3);
        Hu3DModelLayerSet(lbl_1_bss_35C4[i], 6);
        lbl_1_bss_35A4[i] = rand8() % 256 + 10;
        lbl_1_bss_3424[i].x = 40400.0f + 200.0f * ((float)(i % 4) - 1.5f) + 110.0f * ((float)rand8() / 255.0f - 0.5f);
        lbl_1_bss_3424[i].y = 40.0f;
        lbl_1_bss_3424[i].z = 200.0f * ((float)(i / 4) - 1.5f) + 133.0f * ((float)rand8() / 255.0f - 0.5f);
    }
    lbl_1_bss_35F0 = HuSprAnimRead(HuDataRead(0x210007));
    lbl_1_bss_35F4 = Hu3DParticleCreate(lbl_1_bss_35F0, 16);
    Hu3DModelPosSet(lbl_1_bss_35F4, 0.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(lbl_1_bss_35F4, 1.0f, 1.0f, 1.0f);
    Hu3DModelLayerSet(lbl_1_bss_35F4, 6);
    Hu3DParticleColSet(lbl_1_bss_35F4, 255, 255, 255);
    Hu3DParticleScaleSet(lbl_1_bss_35F4, 1.0f);
    Hu3DParticleHookSet(lbl_1_bss_35F4, fn_1_186D0);
    fn_1_4518(fn_1_15B9C);
    fn_1_45A0(fn_1_15BA4);
    lbl_1_bss_3414 = frandmod(3);
    lbl_1_bss_35EC = fn_1_FC80(lbl_1_bss_3414 + 0x25000f);
    MgActorColAttrParamGet(&colAttr, 1);
    colAttr.yDeviate = 0.0f;
    colAttr.speed = 1.0f;
    colAttr.maxDot = 1.0f;
    MgActorColAttrParamSet(&colAttr, 1);
    MgActorColAttrParamGet(&colAttr, 4);
    colAttr.speed = 0.4f;
    MgActorColAttrParamSet(&colAttr, 4);
}

void fn_1_186D0(HU3D_MODEL *modelP, HU3D_PARTICLE *particleP, Mtx mtx)
{
    HU3D_PARTICLE_DATA *dataP;
    s16 i;
    float height;

    dataP = particleP->data;
    for (i = 0; i < 16; i++, dataP++) {
        dataP->scale = 0.0f;
    }
    if (lbl_1_bss_3404 == 1) {
        particleP->count++;
    } else {
        particleP->count = 0;
    }
    dataP = particleP->data;
    if (particleP->count != 0) {
        for (i = 0; i < 16; i++, dataP++) {
            dataP->pos.x = lbl_1_bss_34E4[i].x;
            if (particleP->count <= 7) {
                height = (float)particleP->count / 7.0f;
            } else {
                height = 1.0f;
            }
            dataP->pos.y = 75.0f + 50.0f * height;
            dataP->pos.z = lbl_1_bss_34E4[i].z;
            dataP->vel.x = dataP->vel.y = dataP->vel.z = 0.0f;
            dataP->color.r = dataP->color.g = dataP->color.b = 255;
            dataP->scale = 50.0f;
        }
    }
}

void fn_1_18880(int stageNo)
{
    int temp;
    int temp2;
    int temp3;
    HuVecF pos;

    lbl_1_bss_3400 = 0;
    for (temp = 0; temp < 24; temp++) {
        temp2 = lbl_1_bss_375C[temp];
        if (lbl_1_bss_3400 > 0 || lbl_1_data_1348[stageNo][temp].area == -1) {
            pos.x = (float)((lbl_1_bss_3400 / 3) * 100 - 900);
            pos.y = 0.0f;
            pos.z = (float)((lbl_1_bss_3400 % 3) * 300 - 300);
            temp3 = 0;
            lbl_1_bss_3400++;
        } else {
            pos.x = (float)((lbl_1_data_1348[stageNo][temp].area - 1) * 0x1388 + lbl_1_data_1348[stageNo][temp].x * 100 - 1000);
            pos.y = 0.0f;
            pos.z = (float)(lbl_1_data_1348[stageNo][temp].z * 300 - 450);
            temp3 = lbl_1_data_1348[stageNo][temp].rot;
            fn_1_10F98(temp2, 7);
        }
        if (temp3 == 0) {
            pos.z += 150.0f;
        } else {
            pos.x += 150.0f;
        }
        lbl_1_bss_1B8[temp2].work[1] = temp3 * 90;
        Hu3DModelPosSetV(lbl_1_bss_1B8[temp2].mdlId, &pos);
        Hu3DModelPosSetV(lbl_1_bss_1B8[temp2].colMdlId, &pos);
        fn_1_10F68(temp2, &pos);
        Hu3DModelRotSet(lbl_1_bss_1B8[temp2].mdlId, 0.0f, (float)(temp3 * 90), 0.0f);
        Hu3DModelRotSet(lbl_1_bss_1B8[temp2].colMdlId, 0.0f, (float)(temp3 * 90), 0.0f);
    }
}

void fn_1_18C54(void)
{
    int i;
    int j;
    int temp;
    int temp2;
    int temp3;
    int temp4;
    int temp5;
    int temp6;
    int temp7;
    int temp8;
    float value;
    float value2;
    float value3;
    float value4;
    float value5;
    float value6;
    float value7;
    float value8;
    float value9;
    float value10;
    float value11;
    float value12;
    float value13;
    HuVecF playerPos;
    HuVecF pos;

    MgActorPosGet(lbl_1_bss_C4[0]->playerP->actor, &playerPos);
    if (lbl_1_bss_3422 != 2 && playerPos.x >= 36000.0f) {
        if (lbl_1_bss_3422 != 1 || lbl_1_bss_3420 <= 0) {
            for (i = 0; i < 16; i++) {
                Hu3DModelAttrReset(lbl_1_bss_35C4[i], HU3D_ATTR_DISPOFF);
            }
            Hu3DModelAttrReset(lbl_1_bss_35F8, HU3D_ATTR_DISPOFF);
            Hu3DModelAttrSet(lbl_1_bss_35F8, HU3D_MOTATTR_PAUSE);
            Hu3DMotionTimeSet(lbl_1_bss_35F8, 0.0f);
        }
        for (i = 0; i < 16; i++) {
            if (lbl_1_bss_3404 == 0) {
                if (lbl_1_bss_35A4[i] > 0) {
                    lbl_1_bss_35A4[i]--;
                } else {
                    value7 = 2.0f;
                    value = lbl_1_bss_3424[i].x - lbl_1_bss_34E4[i].x;
                    value2 = lbl_1_bss_3424[i].z - lbl_1_bss_34E4[i].z;
                    value5 = sqrtf(value * value + value2 * value2);
                    if (value5 <= value7) {
                        value6 = 40.0f;
                        lbl_1_bss_34E4[i].x = lbl_1_bss_3424[i].x;
                        lbl_1_bss_34E4[i].z = lbl_1_bss_3424[i].z;
                        lbl_1_bss_35A4[i] = rand8() % 64 + 90;
                        do {
                            lbl_1_bss_3424[i].x = 40400.0f + 180.0f * ((float)(i % 4) - 1.5f) + 130.0f * ((float)rand8() / 255.0f - 0.5f);
                            lbl_1_bss_3424[i].y = 40.0f;
                            lbl_1_bss_3424[i].z = 200.0f * ((float)(i / 4) - 1.5f) + 150.0f * ((float)rand8() / 255.0f - 0.5f);
                            value = lbl_1_bss_3424[i].x - lbl_1_bss_34E4[i].x;
                            value2 = lbl_1_bss_3424[i].z - lbl_1_bss_34E4[i].z;
                            value5 = sqrtf(value * value + value2 * value2);
                            value6 -= (value6 > 1.0f);
                        } while (value5 < value6);
                    } else {
                        lbl_1_bss_34E4[i].x += value7 * (value / value5);
                        lbl_1_bss_34E4[i].z += value7 * (value2 / value5);
                        Hu3DModelRotSet(lbl_1_bss_35C4[i], 0.0f, 180.0 * (atan2(value, value2) / 3.141592653589793), 0.0f);
                    }
                    Hu3DModelPosSetV(lbl_1_bss_35C4[i], &lbl_1_bss_34E4[i]);
                }
            } else if (lbl_1_bss_3404 != 1 && lbl_1_bss_3404 == 2) {
                if (lbl_1_bss_34E4[i].y > 10.0f) {
                    value10 = 0.4f;
                } else {
                    value10 = 0.0f;
                }
                lbl_1_bss_34E4[i].y -= value10;
                Hu3DModelPosSetV(lbl_1_bss_35C4[i], &lbl_1_bss_34E4[i]);
            }
        }
    }
    switch (lbl_1_bss_3422) {
        case 0:
            fn_1_1A234();
            break;
        case 1:
            fn_1_1B2B8();
            break;
    }
    for (i = 0; i < 3; i++) {
        HuVecF pushFront = { 0.0f, 0.0f, 3.0f };
        HuVecF pushUp = { 0.0f, 5.0f, 0.0f };
        int posTbl[3][3] = {
            { 493999, 493999, 493999 },
            { 18300, 33100, 493999 },
            { 16400, 33100, 493999 }
        };

        MgActorPosGet(lbl_1_bss_36FC[i].actorP, &pos);
        if (lbl_1_bss_36FC[i].objP->work[0] == 0 && pos.x > -1000.0f && lbl_1_bss_36FC[i].objP->work[1] == 40) {
            MgActorPushSet(lbl_1_bss_36FC[i].actorP, &pushFront);
        }
        if (lbl_1_bss_36FC[i].objP->work[0] == 0 && lbl_1_bss_36FC[i].objP->work[1] < 10) {
            MgActorPushSet(lbl_1_bss_36FC[i].actorP, &pushUp);
        }
        for (j = 0; j < 3; j++) {
            if (lbl_1_bss_36FC[i].pos.x < (float)posTbl[i][j] && (float)posTbl[i][j] <= 1000.0f + playerPos.x && 800.0f + playerPos.x <= (float)(posTbl[i][j] + 1200)) {
                lbl_1_bss_36FC[i].pos.x = (float)posTbl[i][j];
                value12 = (float)posTbl[i][j];
                lbl_1_bss_36FC[i].pos.x = value12;
                lbl_1_bss_36FC[i].pos.y = 35.0f;
                MgActorPosSetRaw(lbl_1_bss_36FC[i].actorP, &lbl_1_bss_36FC[i].pos);
                lbl_1_bss_36FC[i].objP->work[0] = 0;
                lbl_1_bss_36FC[i].objP->work[1] = 0;
                Hu3DModelTPLvlSet(lbl_1_bss_36FC[i].mdlId, 0.0f);
                HuAudFXPlay(1354);
            }
        }
        temp2 = lbl_1_bss_36FC[i].objP->work[1];
        switch (lbl_1_bss_36FC[i].objP->work[0]) {
            case 0:
                temp2 += (temp2 < 40);
                if (temp2 > 10) {
                    value11 = 1.0f;
                } else {
                    value11 = (float)temp2 / 10.0f;
                }
                Hu3DModelTPLvlSet(lbl_1_bss_36FC[i].mdlId, value11);
                if (((int)pos.z == 0 && lbl_1_data_1838[0] != 0 && lbl_1_data_1254[3].x - 180.0f < pos.x && pos.x < 180.0f + lbl_1_data_1254[3].x) || (int)pos.z == 0 && lbl_1_data_1838[1] != 0 && lbl_1_data_1254[4].x - 180.0f < pos.x && pos.x < 180.0f + lbl_1_data_1254[4].x) {
                    lbl_1_bss_36FC[i].objP->work[0] = 1;
                }
                break;
            case 1:
                temp2 -= (temp2 > 0);
                Hu3DModelTPLvlSet(lbl_1_bss_36FC[i].mdlId, (float)temp2 / 40.0f);
                break;
        }
        lbl_1_bss_36FC[i].objP->work[1] = temp2;
    }
    for (j = 0; j < 2; j++) {
        if (lbl_1_bss_363C[j][0].mode == 1) {
            if (playerPos.z <= -150.0f) {
                temp5 = 0;
            } else {
                if (playerPos.z > 150.0f) {
                    temp6 = 2;
                } else {
                    temp6 = 1;
                }
                temp5 = temp6;
            }
            temp = temp5;
            temp4 = rand8() % 2;
            lbl_1_bss_363C[j][0].mode = 2;
            lbl_1_bss_363C[j][0].time = 0;
            HuAudFXPlay(1355);
            if (temp4 == 0) {
                value13 = 900.0f + lbl_1_bss_363C[j][temp].pos.x;
                lbl_1_bss_36FC[temp].pos.x = value13;
                lbl_1_bss_36FC[temp].pos.y = 35.0f;
                MgActorPosSetRaw(lbl_1_bss_36FC[temp].actorP, &lbl_1_bss_36FC[temp].pos);
                lbl_1_bss_36FC[temp].objP->work[0] = 0;
                lbl_1_bss_36FC[temp].objP->work[1] = 0;
                Hu3DModelTPLvlSet(lbl_1_bss_36FC[temp].mdlId, 0.0f);
                HuAudFXPlay(1354);
            } else {
                lbl_1_bss_3624[j].objP->pos.x = 900.0f + lbl_1_bss_363C[j][temp].pos.x;
                lbl_1_bss_3624[j].objP->pos.y = 0.0f;
                lbl_1_bss_3624[j].objP->pos.z = (float)(temp * 300 - 300);
                Hu3DMotionTimeSet(lbl_1_bss_3622, 0.0f);
                Hu3DModelAttrReset(lbl_1_bss_3622, HU3D_ATTR_DISPOFF);
                Hu3DModelAttrReset(lbl_1_bss_3622, HU3D_MOTATTR_PAUSE);
                Hu3DModelPosSetV(lbl_1_bss_3622, &lbl_1_bss_3624[j].objP->pos);
                Hu3DModelPosSetV(lbl_1_bss_3624[j].mdlId, &lbl_1_bss_3624[j].objP->pos);
                Hu3DModelPosSetV(lbl_1_bss_3624[j].colMdlId, &lbl_1_bss_3624[j].objP->pos);
            }
            for (i = 0; i < 3; i++) {
                if (i != temp) {
                    temp7 = 210;
                } else {
                    if (temp4 != 0) {
                        temp8 = 70;
                    } else {
                        temp8 = 140;
                    }
                    temp7 = temp8;
                }
                temp3 = temp7;
                Hu3DMotionTimeSet(lbl_1_bss_363C[j][i].mdlId, (float)temp3);
                Hu3DMotionStartEndSet(lbl_1_bss_363C[j][i].mdlId, (float)temp3, (float)(temp3 + 59));
                Hu3DModelAttrReset(lbl_1_bss_363C[j][i].mdlId, HU3D_MOTATTR_LOOP);
                Hu3DModelAttrReset(lbl_1_bss_363C[j][i].mdlId, HU3D_MOTATTR_PAUSE);
                if (i != temp) {
                    Hu3DMotionTimeSet(lbl_1_bss_363C[j][i].mdlId, 60.0f);
                    Hu3DMotionStartEndSet(lbl_1_bss_363C[j][i].exitMdlId, 60.0f, 120.0f);
                    Hu3DModelAttrReset(lbl_1_bss_363C[j][i].exitMdlId, HU3D_MOTATTR_LOOP);
                    Hu3DModelAttrReset(lbl_1_bss_363C[j][i].exitMdlId, HU3D_MOTATTR_PAUSE);
                }
            }
        } else if (lbl_1_bss_363C[j][0].mode == 2) {
            lbl_1_bss_363C[j][0].time++;
            if (lbl_1_bss_363C[j][0].time >= 60) {
                lbl_1_bss_363C[j][0].mode = 3;
                lbl_1_bss_363C[j][0].time = 0;
            }
        }
    }
    for (i = 0; i < 6; i++) {
        if (playerPos.x >= lbl_1_data_1940[i].x) {
            Hu3DModelAttrReset(lbl_1_bss_360C[i], HU3D_MOTATTR_PAUSE);
        }
    }
}

void fn_1_1A230(void)
{

}

void fn_1_1A234(void)
{
    int i;
    int temp;
    int temp2;
    int temp3;
    int temp4;
    char* charNo;

    if (lbl_1_bss_B8) {
        switch (lbl_1_bss_3420) {
            case 0:
                if (lbl_1_bss_F0->pos.x > 10750.0f) {
                    fn_1_49D0(lbl_1_bss_B8);
                    if (lbl_1_bss_B8->playerP->actor->colGroundAttr & 0x407f) {
                        fn_1_45B0(lbl_1_bss_B8, 0x2000);
                        MgPlayerComStkOn(lbl_1_bss_B8->playerP);
                        fn_1_EA08(0);
                        fn_1_1BF4();
                        lbl_1_bss_3420 = 1;
                    }
                }
                break;
            case 1:
                fn_1_665C(lbl_1_bss_B8, 1);
                if (MgPlayerVecChase(lbl_1_bss_B8->playerP, lbl_1_data_1864, 5.0f, 5.0f) != 0) {
                    MgPlayerModeSet((MGPLAYER *)lbl_1_bss_B8, 0);
                    lbl_1_bss_B8->rotY = 90.0f;
                    MgActorRotYSet(lbl_1_bss_B8->playerP->actor, lbl_1_bss_B8->rotY);
                    fn_1_F5BC();
                    lbl_1_bss_3420 = 2;
                }
                break;
            case 2:
                if (fn_1_1F70() != 0) {
                    fn_1_4C84(&lbl_1_data_1864[1]);
                    lbl_1_bss_3410 = 0.0f;
                    lbl_1_bss_3408 = 0.0f;
                    lbl_1_bss_341C = 0;
                    lbl_1_bss_3420 = 3;
                    fn_1_1BF4();
                }
                break;
            case 3:
                lbl_1_bss_341C++;
                if (lbl_1_bss_341C == 240) {
                    lbl_1_bss_341C = 0;
                    lbl_1_bss_3420 = 4;
                }
                break;
            case 4:
                for (i = 1; i < 4; i++) {
                    MgPlayerVecChase(lbl_1_bss_C4[i]->playerP, &lbl_1_data_1894[i], 5.0f, 5.0f);
                }
                lbl_1_bss_341C++;
                if (lbl_1_bss_341C == 15) {
                    WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 30);
                    lbl_1_bss_3420 = 5;
                }
                break;
            case 5:
                if (WipeCheck()) {
                    for (i = 1; i < 4; i++) {
                        MgPlayerVecChase(lbl_1_bss_C4[i]->playerP, &lbl_1_data_1894[i], 5.0f, 5.0f);
                    }
                } else {
                    MgPlayerPosSet(lbl_1_bss_C4[0]->playerP, lbl_1_data_1894);
                    for (i = 1; i < 4; i++) {
                        MgPlayerPosSet(lbl_1_bss_C4[i]->playerP, &lbl_1_data_1894[i]);
                        lbl_1_bss_C4[i]->rotY = 90.0f;
                        MgActorRotYSet(lbl_1_bss_C4[i]->playerP->actor, 90.0f);
                        MgPlayerModeSet(lbl_1_bss_C4[i]->playerP, 10);
                        fn_1_665C(lbl_1_bss_C4[i], 19);
                    }
                    lbl_1_bss_1AA = 5;
                    fn_1_36E4(1);
                    omCameraViewSet(&lbl_1_data_1848);
                    fn_1_F370(0x240013, 0);
                    fn_1_1B40(1, fn_1_1AED4);
                    fn_1_1E1C(0x25000d, 1);
                    lbl_1_bss_3418 = 0;
                    for (i = 1; i < 4; i++) {
                        charNo = CharModelItemHookGet(lbl_1_bss_C4[i]->charNo, 4, 0);
                        if (charNo) {
                            Hu3DModelAttrReset(lbl_1_bss_3606[i - 1], HU3D_ATTR_DISPOFF);
                            Hu3DModelHookSet(lbl_1_bss_C4[i]->playerP->actor->mdlId, charNo, lbl_1_bss_3606[i - 1]);
                        }
                    }
                    Hu3DModelPosSet(lbl_1_bss_35FE, 11740.0f, 525.0f, 220.0f);
                    for (i = 0; i < 4; i++) {
                        HuPrcVSleep();
                    }
                    for (i = 1; i < 4; i++) {
                        CharModelAttrSet(lbl_1_bss_C4[i]->charNo, HU3D_MOTATTR_PAUSE);
                        CharMotionTimeSet(lbl_1_bss_C4[i]->charNo, 0.0f);
                    }
                    WipeCreate(WIPE_MODE_IN, WIPE_TYPE_NORMAL, 30);
                    lbl_1_bss_3420 = 6;
                }
                break;
            case 6:
                if (WipeCheck()) {
                    for (i = 1; i < 4; i++) {
                        CharModelAttrSet(lbl_1_bss_C4[i]->charNo, HU3D_MOTATTR_PAUSE);
                        CharMotionTimeSet(lbl_1_bss_C4[i]->charNo, 0.0f);
                    }
                } else {
                    lbl_1_bss_3420 = 10;
                }
                break;
            case 10:
                fn_1_1B07C();
                if (lbl_1_bss_3418 >= 10) {
                    lbl_1_bss_3420 = 50;
                    Hu3DModelAttrReset(lbl_1_bss_35FE, HU3D_MOTATTR_PAUSE);
                    for (i = 1; i < 4; i++) {
                    }
                }
                break;
            case 50:
                lbl_1_bss_341C = 0;
                lbl_1_bss_3420++;
                fn_1_1BF4();
                HuAudFXPlay(1343);
                break;
            case 51:
                lbl_1_bss_341C++;
                if (lbl_1_bss_341C == 120) {
                    WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 30);
                    lbl_1_bss_3420++;
                }
                break;
            case 52:
                if (!WipeCheck()) {
                    for (i = 1; i < 4; i++) {
                        Hu3DModelHookReset(lbl_1_bss_C4[i]->playerP->actor->mdlId);
                    }
                    Hu3DModelScaleSet(lbl_1_bss_35FE, 0.0f, 0.0f, 0.0f);
                    for (i = 1; i < 4; i++) {
                        MgPlayerModeSet(lbl_1_bss_C4[i]->playerP, 0);
                    }
                    fn_1_1AFD0();
                    WipeCreate(WIPE_MODE_IN, WIPE_TYPE_NORMAL, 30);
                    lbl_1_bss_3420++;
                }
                break;
            case 53:
                if (!WipeCheck()) {
                    MgPlayerComStkOff(lbl_1_bss_B8->playerP);
                    lbl_1_bss_3422 = 1;
                    lbl_1_bss_3420 = 0;
                    fn_1_18880(lbl_1_bss_3422);
                }
                break;
        }
    }
}

void fn_1_1AED4(HUMC_RESPONSE *resp)
{
    int i;

    switch (lbl_1_bss_3420) {
        case 10:
            if (*resp->itemP == 0) {
                for (i = 1; i < 4; i++) {
                    if (0.0f == lbl_1_bss_3408 && lbl_1_bss_3418 == 0) {
                    }
                    CharFXPlay(lbl_1_bss_C4[i]->charNo, 593);
                }
                lbl_1_bss_3408 = 1.0f;
            }
            break;
    }
}

void fn_1_1AFB0(void)
{
    fn_1_1F94();
}

void fn_1_1AFD0(void)
{
    int i;

    fn_1_1FD4();
    fn_1_EA08(1);
    for (i = 1; i < 4; i++) {
        MgPlayerDespawn(lbl_1_bss_C4[i]->playerP);
        fn_1_45B0(lbl_1_bss_C4[i], 0x2000);
        Hu3DModelAttrSet(lbl_1_bss_C4[i]->playerP->actor->mdlId, HU3D_ATTR_DISPOFF);
    }
    fn_1_F598();
}

BOOL fn_1_1B07C(void)
{
    int i;

    if (0.0f == lbl_1_bss_3410 && lbl_1_bss_3408 > 0.0f) {
        HuAudFXPlay(1358);
    }
    lbl_1_bss_3410 += lbl_1_bss_3408;
    if (lbl_1_bss_3410 >= 30.0f) {
        lbl_1_bss_3410 = 0.0f;
        lbl_1_bss_3408 = 0.0f;
        lbl_1_bss_3418++;
    }
    if (0.0f != lbl_1_bss_3408 || lbl_1_bss_3418 != 0) {
        for (i = 1; i < 4; i++) {
            CharModelAttrSet(lbl_1_bss_C4[i]->charNo, HU3D_MOTATTR_PAUSE);
            CharMotionTimeSet(lbl_1_bss_C4[i]->charNo, 20.0f * lbl_1_bss_3410 / 30.0f);
        }
    }
    Hu3DMotionTimeSet(lbl_1_bss_35FE, 600.0f * (((float)lbl_1_bss_3418 + lbl_1_bss_3410 / 30.0f) / 10.0f));
    return 0;
}

void fn_1_1B2B8(void)
{
    int i;
    int temp;
    int temp2;
    int temp3;
    int temp4;

    if (lbl_1_bss_B8) {
        switch (lbl_1_bss_3420) {
            case 0:
                if (lbl_1_bss_F0->pos.x > lbl_1_data_18E0[0].x - 150.0f) {
                    fn_1_49D0(lbl_1_bss_B8);
                    if (lbl_1_bss_B8->playerP->actor->colGroundAttr & 0x407f) {
                        fn_1_45B0(lbl_1_bss_B8, 0x2000);
                        MgPlayerComStkOn(lbl_1_bss_B8->playerP);
                        fn_1_EA08(0);
                        fn_1_1BF4();
                        lbl_1_bss_3420 = 1;
                    }
                }
                break;
            case 1:
                fn_1_665C(lbl_1_bss_B8, 1);
                if (MgPlayerVecChase(lbl_1_bss_B8->playerP, lbl_1_data_18E0, 5.0f, 5.0f) != 0) {
                    MgPlayerModeSet((MGPLAYER *)lbl_1_bss_B8, 0);
                    lbl_1_bss_B8->rotY = 90.0f;
                    MgActorRotYSet(lbl_1_bss_B8->playerP->actor, lbl_1_bss_B8->rotY);
                    fn_1_F5BC();
                    lbl_1_bss_3420 = 2;
                }
                break;
            case 2:
                if (fn_1_1F70() != 0) {
                    fn_1_4C84(&lbl_1_data_18E0[1]);
                    for (i = 1; i < 4; i++) {
                        lbl_1_bss_C4[i]->rotY = 0.0f;
                        MgActorRotYSet(lbl_1_bss_C4[i]->playerP->actor, lbl_1_bss_C4[i]->rotY);
                        Hu3DModelRotSet(lbl_1_bss_C4[i]->playerP->actor->mdlId, 0.0f, lbl_1_bss_C4[i]->rotY, 0.0f);
                        fn_1_665C(lbl_1_bss_C4[i], 0);
                    }
                    fn_1_1BF4();
                    lbl_1_bss_3410 = 0.0f;
                    lbl_1_bss_340C = 0.0f;
                    lbl_1_bss_3408 = 0.0f;
                    lbl_1_bss_341C = 0;
                    lbl_1_bss_3416 = 0;
                    lbl_1_bss_3420 = 3;
                }
                break;
            case 3:
                lbl_1_bss_341C++;
                if (lbl_1_bss_341C == 240) {
                    lbl_1_bss_341C = 0;
                    lbl_1_bss_3420 = 4;
                }
                break;
            case 4:
                for (i = 1; i < 4; i++) {
                    MgPlayerVecChase(lbl_1_bss_C4[i]->playerP, &lbl_1_data_1910[i], 5.0f, 5.0f);
                }
                lbl_1_bss_341C++;
                if (lbl_1_bss_341C == 15) {
                    WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 30);
                    lbl_1_bss_3420 = 5;
                }
                break;
            case 5:
                if (WipeCheck()) {
                    for (i = 1; i < 4; i++) {
                        MgPlayerVecChase(lbl_1_bss_C4[i]->playerP, &lbl_1_data_1910[i], 5.0f, 5.0f);
                    }
                } else {
                    for (i = 1; i < 4; i++) {
                        MgPlayerPosSet(lbl_1_bss_C4[i]->playerP, &lbl_1_data_1910[i]);
                        lbl_1_bss_C4[i]->rotY = 180.0f;
                        MgActorRotYSet(lbl_1_bss_C4[i]->playerP->actor, lbl_1_bss_C4[i]->rotY);
                        Hu3DModelRotSet(lbl_1_bss_C4[i]->playerP->actor->mdlId, 0.0f, lbl_1_bss_C4[i]->rotY, 0.0f);
                        MgPlayerModeSet(lbl_1_bss_C4[i]->playerP, 10);
                        fn_1_665C(lbl_1_bss_C4[i], 17);
                        CharModelAttrSet(lbl_1_bss_C4[i]->charNo, HU3D_MOTATTR_PAUSE);
                        CharMotionTimeSet(lbl_1_bss_C4[i]->charNo, 0.0f);
                    }
                    lbl_1_bss_1AA = 5;
                    fn_1_36E4(1);
                    omCameraViewSet(&lbl_1_data_18C4);
                    fn_1_EACC();
                    fn_1_F370(0x240014, 0);
                    fn_1_1B40(1, fn_1_1C53C);
                    fn_1_1E1C(0x25000e, 1);
                    lbl_1_bss_3418 = 0;
                    WipeCreate(WIPE_MODE_IN, WIPE_TYPE_NORMAL, 30);
                    lbl_1_bss_3420 = 6;
                }
                break;
            case 6:
                HuPrcVSleep();
                MgPlayerDespawn(lbl_1_bss_C4[1]->playerP);
                MgPlayerDespawn(lbl_1_bss_C4[2]->playerP);
                MgPlayerDespawn(lbl_1_bss_C4[3]->playerP);
                if (WipeCheck()) {
                    for (i = 1; i < 4; i++) {
                        CharModelAttrSet(lbl_1_bss_C4[i]->charNo, HU3D_MOTATTR_PAUSE);
                        CharMotionTimeSet(lbl_1_bss_C4[i]->charNo, 0.0f);
                    }
                } else {
                    lbl_1_bss_3420 = 110;
                }
                break;
            case 110:
                if (fn_1_1C880() == 0 && lbl_1_bss_3418 == 10) {
                    fn_1_1E1C(lbl_1_bss_3414 + 0x25000f, 1);
                    fn_1_FE94(1);
                    lbl_1_bss_341C = 0;
                    fn_1_F370(0x24000c, 0);
                    lbl_1_bss_3420++;
                }
                break;
            case 111:
                if (fn_1_1C880() == 0) {
                    lbl_1_bss_341C++;
                    if (lbl_1_bss_341C == 20) {
                        fn_1_F148();
                        lbl_1_bss_3420 = 120;
                    }
                }
                break;
            case 120:
                if (fn_1_1C880() == 0) {
                    lbl_1_bss_3418 = fn_1_F138();
                    if (lbl_1_bss_3418 == 0) {
                        fn_1_F188();
                        fn_1_F370(0x24000e, 0);
                        fn_1_FE94(0);
                        lbl_1_bss_341C = 0;
                        lbl_1_bss_3420 = 140;
                        HuAudFXPlay(1342);
                        fn_1_1BF4();
                    }
                }
                break;
            case 130:
                if (fn_1_1C880() == 0) {
                    fn_1_F188();
                    fn_1_FE94(0);
                    fn_1_F370(0x24000d, 0);
                    fn_1_1BF4();
                    for (i = 1; i < 4; i++) {
                        CharFXPlay(lbl_1_bss_C4[i]->charNo, 579);
                    }
                    HuAudFXPlay(1341);
                    lbl_1_bss_3420++;
                }
                break;
            case 131:
                fn_1_1C880();
                break;
            case 140:
                if (fn_1_1C880() == 0) {
                    lbl_1_bss_341C++;
                }
                break;
            case 150:
                fn_1_1BF4();
                fn_1_F188();
                fn_1_FE94(0);
                for (i = 1; i < 4; i++) {
                    MgPlayerModeSet(lbl_1_bss_C4[i]->playerP, 0);
                    fn_1_665C(lbl_1_bss_C4[i], 0);
                    CharModelAttrReset(lbl_1_bss_C4[i]->charNo, HU3D_MOTATTR_PAUSE);
                    CharModelAttrSet(lbl_1_bss_C4[i]->charNo, HU3D_MOTATTR_LOOP);
                    lbl_1_bss_C4[i]->rotY = 90.0f;
                    MgActorRotYSet(lbl_1_bss_C4[i]->playerP->actor, lbl_1_bss_C4[i]->rotY);
                    Hu3DModelRotSet(lbl_1_bss_C4[i]->playerP->actor->mdlId, 0.0f, lbl_1_bss_C4[i]->rotY, 0.0f);
                }
                Hu3DModelAttrReset(lbl_1_bss_35FA, HU3D_MOTATTR_PAUSE);
                Hu3DModelAttrReset(lbl_1_bss_35FA, HU3D_MOTATTR_LOOP);
                Hu3DModelAttrReset(lbl_1_bss_35F8, HU3D_MOTATTR_PAUSE);
                Hu3DModelAttrReset(lbl_1_bss_35F8, HU3D_MOTATTR_LOOP);
                Hu3DMotionTimeSet(lbl_1_bss_35F8, 0.0f);
                Hu3DMotionSpeedSet(lbl_1_bss_35F8, 1.0f);
                HuAudFXPlay(1363);
                lbl_1_bss_341C = 0;
                lbl_1_bss_3420++;
                break;
            case 151:
                if (lbl_1_bss_341C == 75) {
                    HuAudFXPlay(926);
                }
                for (i = 0; i < 16; i++) {
                    if (lbl_1_bss_341C >= 45 && lbl_1_bss_341C < 75) {
                        lbl_1_bss_3404 = 1;
                        Hu3DModelAttrSet(lbl_1_bss_35C4[i], HU3D_MOTATTR_PAUSE);
                    }
                    if (lbl_1_bss_341C >= 75 && lbl_1_bss_341C < 135) {
                        lbl_1_bss_3404 = 2;
                        Hu3DModelTPLvlSet(lbl_1_bss_35C4[i], 1.0f - (float)(u32)(lbl_1_bss_341C - 75) / 60.0f);
                    }
                    if (lbl_1_bss_341C == 135) {
                        Hu3DModelScaleSet(lbl_1_bss_35C4[i], 0.0f, 0.0f, 0.0f);
                    }
                }
                if (lbl_1_bss_341C == 135) {
                    HuAudFXPlay(1343);
                }
                lbl_1_bss_341C++;
                if (lbl_1_bss_341C == 195) {
                    WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 30);
                    lbl_1_bss_3420++;
                }
                break;
            case 152:
                if (!WipeCheck()) {
                    fn_1_1C7D4();
                    WipeCreate(WIPE_MODE_IN, WIPE_TYPE_NORMAL, 30);
                    lbl_1_bss_3420++;
                }
                break;
            case 153:
                if (!WipeCheck()) {
                    MgPlayerComStkOff(lbl_1_bss_B8->playerP);
                    lbl_1_bss_3422 = 2;
                    lbl_1_bss_3420 = 0;
                    fn_1_18880(lbl_1_bss_3422);
                }
                break;
        }
    }
}

void fn_1_1C53C(HUMC_RESPONSE *resp)
{
    int i;
    int temp;
    int temp2;

    if (HuMCMicGet() == 2) {
        temp2 = 0;
    } else {
        temp2 = 1;
    }
    temp = temp2;
    switch (lbl_1_bss_3420) {
        case 110:
            if (*resp->itemP == temp) {
                for (i = 1; i < 4; i++) {
                    lbl_1_bss_C4[i]->rotY = 45.0f;
                    MgActorRotYSet(lbl_1_bss_C4[i]->playerP->actor, lbl_1_bss_C4[i]->rotY);
                    CharFXPlay(lbl_1_bss_C4[i]->charNo, 593);
                }
                if (0.0f == lbl_1_bss_3408) {
                    fn_1_F0B8();
                    lbl_1_bss_3418++;
                }
                lbl_1_bss_3408 = 60.0f;
            }
            break;
        case 140:
            if (*resp->itemP == temp) {
                for (i = 1; i < 4; i++) {
                    CharFXPlay(lbl_1_bss_C4[i]->charNo, 593);
                }
                if (lbl_1_bss_3418 < 10) {
                    lbl_1_bss_3418++;
                }
            }
            break;
        case 120:
            if (HuMCMicGet() == 2) {
                if (*resp->itemP == 0) {
                    lbl_1_bss_3420 = 130;
                }
            } else if (*resp->itemP == lbl_1_bss_3414 + 2) {
                lbl_1_bss_3420 = 130;
            }
            break;
    }
}

void fn_1_1C7B4(void)
{
    fn_1_1F94();
}

void fn_1_1C7D4(void)
{
    int i;

    fn_1_1FD4();
    fn_1_EA08(1);
    for (i = 1; i < 4; i++) {
        MgPlayerDespawn(lbl_1_bss_C4[i]->playerP);
        fn_1_45B0(lbl_1_bss_C4[i], 0x2000);
        Hu3DModelAttrSet(lbl_1_bss_C4[i]->playerP->actor->mdlId, HU3D_ATTR_DISPOFF);
    }
    fn_1_F598();
}

BOOL fn_1_1C880(void)
{
    int i;
    int temp;
    int temp2;
    int temp3;
    float value;
    float value2;

    temp2 = (int)lbl_1_bss_3408;
    temp3 = (int)lbl_1_bss_3410;
    if (0.0f != lbl_1_bss_3408) {
        if (lbl_1_bss_3420 != 130 && lbl_1_bss_3420 != 131) {
            lbl_1_bss_3408 = 60.0f;
        } else {
            lbl_1_bss_3408 = 5.0f;
        }
        lbl_1_bss_340C += 60.0f / lbl_1_bss_3408;
        if (lbl_1_bss_340C > 180.0f) {
            lbl_1_bss_340C -= 180.0f;
        }
        lbl_1_bss_3410 += 60.0f / lbl_1_bss_3408;
        if (temp3 < 30 && lbl_1_bss_3410 >= 30.0f) {
            if (lbl_1_bss_3416 % 2 != 0) {
                temp = 1359;
            } else {
                temp = 1360;
            }
            HuAudFXPlay(temp);
        }
        if (lbl_1_bss_3410 > 60.0f) {
            lbl_1_bss_3410 -= 60.0f;
            lbl_1_bss_3416++;
            if (lbl_1_bss_3420 == 110) {
                lbl_1_bss_3408 = 0.0f;
            }
        }
        value = 6.0f * ((float)lbl_1_bss_3416 + lbl_1_bss_3410 / 60.0f) / 43.0f;
        value -= (float)(int)value;
        if (value < 0.5) {
            value2 = 2.0f * value;
        } else {
            value2 = 1.0 - 2.0 * (value - 0.5);
        }
        value = value2;
        value *= value * (value * (value * (value * (value * (value * value)))));
        Hu3DMotionTimeSet(lbl_1_bss_35F8, 30.0f * value);
        for (i = 1; i < 4; i++) {
            CharModelAttrSet(lbl_1_bss_C4[i]->charNo, HU3D_MOTATTR_PAUSE);
            CharMotionTimeSet(lbl_1_bss_C4[i]->charNo, lbl_1_bss_3410);
            Hu3DMotionTimeSet(lbl_1_bss_3600[i - 1], lbl_1_bss_3410);
        }
        Hu3DMotionTimeSet(lbl_1_bss_35FC, lbl_1_bss_340C);
    } else {
        for (i = 1; i < 4; i++) {
            CharModelAttrSet(lbl_1_bss_C4[i]->charNo, HU3D_MOTATTR_PAUSE);
            CharMotionTimeSet(lbl_1_bss_C4[i]->charNo, 0.0f);
        }
    }
    if (lbl_1_bss_3416 >= 30) {
        lbl_1_bss_3420 = 150;
        Hu3DMotionSpeedSet(lbl_1_bss_35FC, 60.0f / (float)temp2);
        return 1;
    } else {
        return 0;
    }
}

/* .text 0x1CDEC-0x21C54, .bss 0x37C0-0x380C, .data 0x1A68-0x1F72: the third stage, a file of its own in retail */

s16 lbl_1_bss_380A;
s16 lbl_1_bss_3808;
u32 lbl_1_bss_3804;
HU3D_MODELID lbl_1_bss_3802;
HU3D_MODELID lbl_1_bss_3800;
HU3D_MODELID lbl_1_bss_37FE;
HU3D_MODELID lbl_1_bss_37FC;
HU3D_MODELID lbl_1_bss_37FA;
HU3D_MODELID lbl_1_bss_37F8;
HU3D_MODELID lbl_1_bss_37F6;
s16 lbl_1_bss_37F4;
s16 lbl_1_bss_37F2;
s16 lbl_1_bss_37EE[2];
s16 lbl_1_bss_37EC;
OMOBJ *lbl_1_bss_37E0[3];
s16 lbl_1_bss_37DE;
HU3D_MODELID lbl_1_bss_37D8[3];
HU3D_MODELID lbl_1_bss_37D6;
HU3D_MODELID lbl_1_bss_37D4;
HU3D_MODELID lbl_1_bss_37D2;
s16 lbl_1_bss_37D0;
s16 lbl_1_bss_37CE;
s16 lbl_1_bss_37CC;
s16 lbl_1_bss_37CA;
s16 lbl_1_bss_37C8;
int lbl_1_bss_37C4;
s16 lbl_1_bss_37C0;

HuVecF lbl_1_data_1A68 = { 0.0f, 5000.0f, 0.0f };

HuVecF lbl_1_data_1A74 = { 0.1f, -1.0f, -0.4f };

GXColor lbl_1_data_1A80 = { 255, 255, 255, 255 };

HuVecF lbl_1_data_1A84[3] = {
    { 14620.0f, 300.0f, -300.0f },
    { 17165.0f, 300.0f, -300.0f },
    { 43875.0f, 0.0f, 0.0f },
};

HuVecF lbl_1_data_1AA8[1] = {
    { 32875.0f, 300.0f, 0.0f },
};

HuVecF lbl_1_data_1AB4[15] = {
    { 1950.0f, 0.0f, -300.0f },
    { 1150.0f, 0.0f, 300.0f },
    { 5130.0f, 300.0f, 0.0f },
    { 8367.5f, 300.0f, 0.0f },
    { 15630.0f, 0.0f, 0.0f },
    { 30130.0f, 300.0f, 0.0f },
    { 35130.0f, 0.0f, -300.0f },
    { 37125.0f, 0.0f, -300.0f },
    { 37380.0f, 0.0f, -300.0f },
    { 36125.0f, 0.0f, 0.0f },
    { 38625.0f, 0.0f, 0.0f },
    { 34630.0f, 0.0f, 300.0f },
    { 37875.0f, 0.0f, 300.0f },
    { 45135.0f, 300.0f, -300.0f },
    { 45135.0f, 300.0f, 300.0f },
};

MGACTOR_PARAM lbl_1_data_1B68 = { 180.0f, 100.0f, 12, 5, fn_1_1DEE0, 0x0, 0, NULL };

HuVecF lbl_1_data_1B88[2] = {
    { 6750.0f, 300.0f, 0.0f },
    { 31750.0f, 300.0f, 0.0f },
};

HuVecF lbl_1_data_1BA0[2] = {
    { 5627.5f, 300.0f, 0.0f },
    { 30627.5f, 300.0f, 0.0f },
};

HuVecF lbl_1_data_1BB8[6] = {
    { 17000.0f, 0.0f, 150.0f },
    { 18250.0f, 0.0f, 150.0f },
    { 39500.0f, 0.0f, 150.0f },
    { 40500.0f, 0.0f, -150.0f },
    { 41500.0f, 0.0f, 150.0f },
    { 42500.0f, 0.0f, -150.0f },
};

s16 lbl_1_data_1C00[6] = { 3, 3, 1, 1, 2, 2 };

HuVecF lbl_1_data_1C0C[2] = {
    { 9850.0f, 300.0f, 0.0f },
    { 24850.0f, 300.0f, 0.0f },
};

char *lbl_1_data_1C54[4] = {
    "itemhook_w1",
    "itemhook_w2",
    "itemhook_w3",
    "itemhook_w4",
};

HuVecF lbl_1_data_1C64[4] = {
    { 20800.0f, 0.0f, 300.0f },
    { 20000.0f, 0.0f, -300.0f },
    { 20200.0f, 0.0f, -300.0f },
    { 20400.0f, 0.0f, -300.0f },
};

HuVecF lbl_1_data_1C94[4] = {
    { 20500.0f, 0.0f, 0.0f },
    { 20560.0f, 20.0f, -230.0f },
    { 21040.0f, 20.0f, -230.0f },
    { 20800.0f, 20.0f, 10.0f },
};

HuVecF lbl_1_data_1CC4 = { 20800.0f, 0.0f, -220.0f };

HuVecF lbl_1_data_1CD0 = { 21500.0f, 0.0f, 0.0f };

HuVecF lbl_1_data_1CDC[5] = {
    { 21500.0f, 0.0f, 0.0f },
    { 21200.0f, 0.0f, 300.0f },
    { 21900.0f, 0.0f, 270.0f },
    { 21850.0f, 0.0f, -180.0f },
    { 21400.0f, 0.0f, 300.0f },
};

OM_CAMERA_VIEW lbl_1_data_1D18 = { { 21200.0f, 100.0f, -150.0f }, { -30.62f, 0.0f, 0.0f }, 4500.0f };

char *lbl_1_data_1D58[3] = {
    "itemhook_c1",
    "itemhook_c2",
    "itemhook_c3",
};

char *lbl_1_data_1D88[3] = {
    "itemhook_h1",
    "itemhook_h2",
    "itemhook_h3",
};

HuVecF lbl_1_data_1D94[4] = {
    { 46000.0f, 300.0f, 0.0f },
    { 45900.0f, 300.0f, -300.0f },
    { 46100.0f, 300.0f, -300.0f },
    { 46300.0f, 300.0f, -300.0f },
};

HuVecF lbl_1_data_1DC4[4] = {
    { 46150.0f, 300.0f, 0.0f },
    { 46400.0f, 300.0f, -300.0f },
    { 46400.0f, 300.0f, 0.0f },
    { 46400.0f, 300.0f, 300.0f },
};

OM_CAMERA_VIEW lbl_1_data_1DF4 = { { 46591.0f, 578.49f, 53.08f }, { -32.62f, -52.0f, 0.0f }, 3716.0f };

HuVecF lbl_1_data_1E10 = { 46575.0f, 0.0f, 0.0f };

HuVecF lbl_1_data_1E1C = { 46500.0f, 0.0f, 0.0f };

void fn_1_1CDEC(void)
{
    s16 temp;
    int j;
    MIKEACT_CANNON *cannon;
    s16 temp2;
    s16 temp3;
    s16 temp4;
    int k;
    s16 temp5;
    OMOBJ *temp6;
    int i;
    s16 temp7;

    temp7 = Hu3DGLightCreateV(&lbl_1_data_1A68, &lbl_1_data_1A74, &lbl_1_data_1A80);
    Hu3DGLightStaticSet(temp7, 1);
    Hu3DGLightInfinitytSet(temp7);
    fn_1_111A8(lbl_1_data_1A84, 3);
    fn_1_11690(lbl_1_data_1AA8, 1);
    temp = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mikeact, 102), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelLayerSet(temp, 4);
    temp2 = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mikeact, 106), HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_37DE = fn_1_10AE0(temp, temp2, &lbl_1_data_1CC4);
    for (i = 0; i < 3; i++) {
        temp4 = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mikeact, 103), HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelHookSet(temp, lbl_1_data_1D88[i], temp4);
        Hu3DModelAttrSet(temp4, HU3D_MOTATTR_PAUSE);
        Hu3DModelAttrSet(temp4, HU3D_MOTATTR_REV);
        Hu3DMotionStartEndSet(temp4, 70.0f, 100.0f);
        Hu3DMotionTimeSet(temp4, 100.0f);
        lbl_1_bss_37D8[i] = temp4;
    }
    temp = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mikeact, 91), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelLayerSet(temp, 6);
    Hu3DModelAttrSet(temp, HU3D_MOTATTR_LOOP);
    Hu3DMotionStartEndSet(temp, 0.0f, 120.0f);
    fn_1_10CFC(temp, &lbl_1_data_1CD0);
    lbl_1_bss_37D2 = temp;
    lbl_1_bss_37D6 = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mikeact, 104), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelAttrSet(lbl_1_bss_37D6, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(lbl_1_bss_37D6, HU3D_MOTATTR_PAUSE);
    lbl_1_bss_37D4 = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mikeact, 105), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelAttrSet(lbl_1_bss_37D4, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(lbl_1_bss_37D4, HU3D_MOTATTR_PAUSE);
    for (j = 0; j < 2; j++) {
        if (j == 0) {
            temp3 = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mikeact, 89), HU_MEMNUM_OVL, HEAP_MODEL));
            Hu3DModelAttrSet(temp3, HU3D_MOTATTR_LOOP | HU3D_MOTATTR_PAUSE);
            temp5 = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mikeact, 90), HU_MEMNUM_OVL, HEAP_MODEL));
            temp = temp3;
            temp2 = temp5;
        } else {
            temp = Hu3DModelLink(temp3);
            temp2 = Hu3DModelLink(temp5);
        }
        Hu3DModelShadowMapSet(temp);
        lbl_1_bss_37EE[j] = fn_1_10AE0(temp, temp2, &lbl_1_data_1B88[j]);
    }
    for (j = 0; j < 2; j++) {
        temp6 = omAddObjEx(lbl_1_bss_6C, 0x2300, 0, 0, -1, fn_1_20808);
        lbl_1_bss_37E0[j] = temp6;
        temp6->data = HuMemDirectMallocNum(HEAP_HEAP, 40, HU_MEMNUM_OVL);
        cannon = temp6->data;
        memset(cannon, 0, 40);
        if (j == 0) {
            temp5 = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mikeact, 101), HU_MEMNUM_OVL, HEAP_MODEL));
            temp2 = temp5;
        } else {
            temp2 = Hu3DModelLink(temp5);
        }
        temp3 = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mikeact, 98), HU_MEMNUM_OVL, HEAP_MODEL));
        cannon->objNo = fn_1_10AE0(temp3, temp2, &lbl_1_data_1C0C[j]);
        temp = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mikeact, 99), HU_MEMNUM_OVL, HEAP_MODEL));
        cannon->bodyNo = fn_1_10CFC(temp, &lbl_1_data_1C0C[j]);
        Hu3DModelAttrSet(temp, HU3D_MOTATTR_PAUSE);
        Hu3DModelShadowSet(temp);
        for (k = 0; k < 4; k++) {
            temp = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mikeact, 100), HU_MEMNUM_OVL, HEAP_MODEL));
            Hu3DModelHookSet(temp3, lbl_1_data_1C54[k], temp);
            cannon->wheelMdlId[k] = temp;
        }
        cannon->endX = 4000.0f + lbl_1_data_1C0C[j].x;
        cannon->mode = 0;
    }
    lbl_1_bss_3802 = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mikeact, 3), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelAttrSet(lbl_1_bss_3802, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(lbl_1_bss_3802, HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrSet(lbl_1_bss_3802, HU3D_ATTR_ZCMP_OFF);
    lbl_1_bss_3800 = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mikeact, 81), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelAttrSet(lbl_1_bss_3800, HU3D_ATTR_DISPOFF);
    Hu3DModelRotSet(lbl_1_bss_3800, 0.0f, 270.0f, 0.0f);
    lbl_1_bss_37FE = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mikeact, 83), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelAttrSet(lbl_1_bss_37FE, HU3D_ATTR_DISPOFF);
    lbl_1_bss_37FC = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mikeact, 84), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelAttrSet(lbl_1_bss_37FC, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(lbl_1_bss_37FC, HU3D_MOTATTR_PAUSE);
    lbl_1_bss_37FA = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mikeact, 82), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelAttrSet(lbl_1_bss_37FA, HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrSet(lbl_1_bss_37FA, HU3D_ATTR_DISPOFF);
    lbl_1_bss_37F8 = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mikeact, 96), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelAttrSet(lbl_1_bss_37F8, HU3D_ATTR_DISPOFF);
    lbl_1_bss_37F6 = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mikeact, 95), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelAttrSet(lbl_1_bss_37F6, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(lbl_1_bss_37F6, HU3D_MOTATTR_PAUSE);
    lbl_1_bss_37EC = 0;
    lbl_1_bss_380A = 0;
    lbl_1_bss_3808 = 0;
    fn_1_300(fn_1_1E29C);
}

void fn_1_1D594(void)
{
    int i;
    s16 temp;
    OMOBJ *temp2;
    MIKEACT_BURNER *burner;
    s16 temp3;
    int j;
    s16 temp4;
    s16 temp5;
    s16 temp6;
    MGACTOR *temp7;
    MIKEACT_CANNON *cannon;
    COL_ATTRPARAM colAttr;

    lbl_1_bss_37F4 = frandmod(3);
    lbl_1_bss_37F2 = fn_1_FC80(lbl_1_bss_37F4 + 0x250015);
    for (i = 0; i < 15; i++) {
        if (i == 0) {
            temp3 = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mikeact, 85), HU_MEMNUM_OVL, HEAP_MODEL));
            temp = temp3;
            temp4 = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mikeact, 86), HU_MEMNUM_OVL, HEAP_MODEL));
            temp6 = temp4;
        } else {
            temp = Hu3DModelLink(temp3);
            temp6 = Hu3DModelLink(temp4);
        }
        Hu3DModelAttrSet(temp, HU3D_MOTATTR_PAUSE);
        Hu3DModelLayerSet(temp, 4);
        Hu3DModelAttrSet(temp6, HU3D_MOTATTR_LOOP);
        Hu3DModelLayerSet(temp6, 6);
        temp7 = MgActorCreate(&lbl_1_data_1B68, temp);
        MgActorColMaskSet(temp7, 4);
        temp5 = fn_1_1092C(temp7, &lbl_1_data_1AB4[i]);
        lbl_1_bss_1B8[temp5].work[0] = fn_1_10CFC(temp6, &lbl_1_data_1AB4[i]);
        lbl_1_bss_1B8[temp5].work[1] = 0;
        temp2 = omAddObjEx(lbl_1_bss_6C, 0x2300, 0, 0, -1, fn_1_2116C);
        temp2->work[0] = temp5;
        temp2->work[1] = 0;
        temp2->work[2] = 0;
    }
    for (i = 0; i < 6; i++) {
        temp2 = omAddObjEx(lbl_1_bss_6C, 0x2300, 0, 0, -1, fn_1_21304);
        temp2->data = HuMemDirectMallocNum(HEAP_HEAP, 904, HU_MEMNUM_OVL);
        burner = temp2->data;
        memset(burner, 0, 904);
        burner->seNo = -1;
        if (i == 0) {
            temp3 = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mikeact, 93), HU_MEMNUM_OVL, HEAP_MODEL));
            temp = temp3;
        } else {
            temp = Hu3DModelLink(temp3);
        }
        Hu3DModelLayerSet(temp, 4);
        burner->type = lbl_1_data_1C00[i];
        if (burner->type == 3) {
            burner->type = frandmod(2) + 1;
        }
        burner->objNo = fn_1_10CFC(temp, &lbl_1_data_1BB8[i]);
        for (j = 0; j < 20; j++) {
            temp = Hu3DModelLink(lbl_1_bss_37F8);
            Hu3DModelLayerSet(temp, 6);
            burner->fire[j].mdlId = temp;
            burner->fire[j].mode = 0;
        }
        if (i == 0) {
            temp4 = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mikeact, 94), HU_MEMNUM_OVL, HEAP_MODEL));
            temp = temp4;
        } else {
            temp = Hu3DModelLink(temp4);
        }
        Hu3DModelLayerSet(temp, 4);
        burner->coreObjNo = fn_1_10CFC(temp, &lbl_1_data_1BB8[i]);
    }
    for (i = 0; i < 2; i++) {
        if (i == 0) {
            temp3 = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mikeact, 88), HU_MEMNUM_OVL, HEAP_MODEL));
            Hu3DModelAttrSet(temp3, HU3D_MOTATTR_PAUSE);
            temp = temp3;
        } else {
            temp = Hu3DModelLink(temp3);
        }
        Hu3DModelLayerSet(temp, 4);
        Hu3DModelShadowMapSet(temp);
        temp5 = fn_1_10CFC(temp, &lbl_1_data_1BA0[i]);
        temp2 = omAddObjEx(lbl_1_bss_6C, 0x2300, 0, 0, -1, fn_1_1E0C4);
        temp2->work[0] = i;
        temp2->work[1] = temp5;
        temp2->work[2] = 0;
        temp2->work[3] = 0;
    }
    temp = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mikeact, 87), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelAttrSet(temp, HU3D_MOTATTR_PAUSE);
    Hu3DModelLayerSet(temp, 6);
    lbl_1_bss_37C8 = fn_1_10CFC(temp, &lbl_1_data_1E10);
    temp = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mikeact, 92), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelAttrSet(temp, HU3D_MOTATTR_LOOP);
    Hu3DModelPosSetV(temp, &lbl_1_data_1E1C);
    for (i = 0; i < 2; i++) {
        fn_1_10F98(lbl_1_bss_37EE[i], 0);
    }
    for (i = 0; i < 2; i++) {
        cannon = lbl_1_bss_37E0[i]->data;
        fn_1_10F98(cannon->objNo, 0);
    }
    fn_1_45A0(fn_1_1DCF4);
    MgActorColAttrParamGet(&colAttr, 1);
    colAttr.yDeviate = 0.0f;
    colAttr.speed = 1.0f;
    colAttr.maxDot = 1.0f;
    MgActorColAttrParamSet(&colAttr, 1);
    MgActorColAttrParamGet(&colAttr, 4);
    colAttr.speed = 0.4f;
    MgActorColAttrParamSet(&colAttr, 4);
}

void fn_1_1DB7C(OMOBJ *obj)
{
    s16 temp;

    switch (obj->work[1]) {
        case 0:
            obj->work[2]++;
            if (obj->work[2] == 30) {
                obj->work[1] = 1;
                obj->work[2] = 0;
            }
            break;
        case 1:
            obj->work[2]++;
            temp = lbl_1_bss_1B8[obj->work[0]].mdlId;
            if (obj->work[2] & 1) {
                Hu3DModelAttrSet(temp, HU3D_ATTR_DISPOFF);
            } else {
                Hu3DModelAttrReset(temp, HU3D_ATTR_DISPOFF);
            }
            if (obj->work[2] == 30) {
                fn_1_10E64(obj->work[0]);
                omDelObjEx(HuPrcCurrentGet(), obj);
            }
            break;
    }
}

HU3D_MODELID fn_1_1DC68(HuVecF *pos)
{
    s16 temp;

    temp = Hu3DModelLinkDieCreate(lbl_1_bss_3802);
    Hu3DModelAttrReset(temp, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrReset(temp, HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrSet(temp, HU3D_ATTR_DIE);
    Hu3DModelAttrSet(temp, HU3D_ATTR_ZCMP_OFF);
    Hu3DModelLayerSet(temp, 7);
    Hu3DModelPosSetV(temp, pos);
    return temp;
}

void fn_1_1DCF4(MGACTOR *actorP, int param)
{
    if (actorP->param < 10) {
        if (actorP->colGroundAttr & 0x40) {
            actorP->velWorld.x = 10.0f;
        } else {
            actorP->velWorld.x = 0.0f;
        }
    }
}

void fn_1_1DD38(s16 objNo, HuVecF *pos1, HuVecF *pos2)
{
    s16 temp;
    OMOBJ *temp2;
    HuVecF pos;

    fn_1_10FB4(objNo);
    Hu3DModelAttrReset(lbl_1_bss_1B8[objNo].mdlId, HU3D_MOTATTR_PAUSE);
    temp2 = omAddObjEx(lbl_1_bss_6C, 0x2300, 0, 0, -1, fn_1_1DB7C);
    temp2->work[0] = objNo;
    PSVECSubtract(pos1, pos2, &pos);
    pos.y = 0.0f;
    pos.z = 0.0f;
    PSVECScale(&pos, &pos, 0.5f);
    PSVECAdd(pos2, &pos, &pos);
    temp = Hu3DModelLinkDieCreate(lbl_1_bss_3802);
    Hu3DModelAttrReset(temp, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrReset(temp, HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrSet(temp, HU3D_ATTR_DIE);
    Hu3DModelAttrSet(temp, HU3D_ATTR_ZCMP_OFF);
    Hu3DModelLayerSet(temp, 7);
    Hu3DModelPosSetV(temp, &pos);
    fn_1_30A0(&pos, 1350);
    lbl_1_bss_1B8[objNo].work[1] = 1;
    fn_1_10E64(lbl_1_bss_1B8[objNo].work[0]);
}

int fn_1_1DEE0(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b)
{
    s16 temp;
    s16 temp2;
    OMOBJ *temp3;
    HuVecF pos;

    if (b->paramB >= 0 && b->paramB < 4) {
        temp = fn_1_1106C(a->paramA);
        if (temp != -1) {
            fn_1_4A70(lbl_1_bss_C4[b->paramB]);
            fn_1_10FB4(temp);
            Hu3DModelAttrReset(lbl_1_bss_1B8[temp].mdlId, HU3D_MOTATTR_PAUSE);
            temp3 = omAddObjEx(lbl_1_bss_6C, 0x2300, 0, 0, -1, fn_1_1DB7C);
            temp3->work[0] = temp;
            PSVECSubtract(&a->point, &b->point, &pos);
            pos.y = 0.0f;
            pos.z = 0.0f;
            PSVECScale(&pos, &pos, 0.5f);
            PSVECAdd(&b->point, &pos, &pos);
            temp2 = Hu3DModelLinkDieCreate(lbl_1_bss_3802);
            Hu3DModelAttrReset(temp2, HU3D_ATTR_DISPOFF);
            Hu3DModelAttrReset(temp2, HU3D_MOTATTR_PAUSE);
            Hu3DModelAttrSet(temp2, HU3D_ATTR_DIE);
            Hu3DModelAttrSet(temp2, HU3D_ATTR_ZCMP_OFF);
            Hu3DModelLayerSet(temp2, 7);
            Hu3DModelPosSetV(temp2, &pos);
            fn_1_30A0(&pos, 1350);
            lbl_1_bss_1B8[temp].work[1] = 1;
            fn_1_10E64(lbl_1_bss_1B8[temp].work[0]);
        }
    }
    return 0;
}

void fn_1_1E0C4(OMOBJ *obj)
{
    s16 temp;
    HuVecF pos;
    HuVecF pos2D;
    HuVecF playerPos;
    HuVecF objPos;

    temp = lbl_1_bss_37EE[obj->work[0]];
    if (obj->work[2]) {
        pos.x = lbl_1_bss_1B8[temp].pos.x;
        pos.y = lbl_1_bss_1B8[temp].pos.y;
        pos.z = lbl_1_bss_1B8[temp].pos.z;
        pos.x += 750.0f;
        pos.z = -450.0f;
        Hu3D3Dto2D(&pos, 1, &pos2D);
        if (pos2D.x < 0.0f) {
            fn_1_3128(obj->work[3]);
            omDelObjEx(HuPrcCurrentGet(), obj);
        }
    } else if (!obj->work[2] && lbl_1_bss_C4[0]->playerP->actor->colGroundAttr & 0x407f) {
        fn_1_10F38(obj->work[1], &objPos);
        MgActorPosGet(lbl_1_bss_C4[0]->playerP->actor, &playerPos);
        if (PSVECDistance(&objPos, &playerPos) < 100.0f) {
            fn_1_30A0(&objPos, 1365);
            Hu3DModelAttrReset(lbl_1_bss_1B8[obj->work[1]].mdlId, HU3D_MOTATTR_PAUSE);
            Hu3DModelAttrReset(lbl_1_bss_1B8[temp].mdlId, HU3D_MOTATTR_PAUSE);
            fn_1_10F98(temp, 7);
            obj->work[2] = 1;
            obj->work[3] = fn_1_30E4(1366);
        }
    }
}

void fn_1_1E29C(void)
{
    switch (lbl_1_bss_380A) {
        case 0:
            fn_1_1E2F0();
            break;
        case 1:
            fn_1_1F18C();
            break;
    }
}

void fn_1_1E2F0(void)
{
    int i;
    s16 temp;

    if (lbl_1_bss_B8) {
        switch (lbl_1_bss_3808) {
            case 0:
                if (lbl_1_bss_F0->pos.x >= lbl_1_data_1C64[0].x - 150.0f) {
                    fn_1_1BF4();
                    fn_1_49D0(lbl_1_bss_B8);
                    if (lbl_1_bss_B8->playerP->actor->colGroundAttr & 0x407f) {
                        fn_1_45B0(lbl_1_bss_B8, 0x2000);
                        MgPlayerComStkOn(lbl_1_bss_B8->playerP);
                        fn_1_36E4(1);
                        lbl_1_bss_3808 = 1;
                    }
                }
                break;
            case 1:
                fn_1_665C(lbl_1_bss_B8, 1);
                if (MgPlayerVecChase(lbl_1_bss_B8->playerP, lbl_1_data_1C64, 5.0f, 5.0f) != 0) {
                    MgPlayerModeSet((MGPLAYER *)lbl_1_bss_B8, 0);
                    lbl_1_bss_B8->rotY = 180.0f;
                    MgActorRotYSet(lbl_1_bss_B8->playerP->actor, lbl_1_bss_B8->rotY);
                    fn_1_F5BC();
                    lbl_1_bss_3808 = 2;
                }
                break;
            case 2:
                if (fn_1_1F70() != 0) {
                    fn_1_4C84(&lbl_1_data_1C94[1]);
                    for (i = 1; i < 4; i++) {
                        lbl_1_bss_C4[i]->playerP->actor->gravity = 0.0f;
                        MgActorColAttrSet(lbl_1_bss_C4[i]->playerP->actor, 2);
                    }
                    fn_1_1BF4();
                    lbl_1_bss_3804 = 0;
                    lbl_1_bss_3808 = 3;
                }
                break;
            case 3:
                lbl_1_bss_3804++;
                if (lbl_1_bss_3804 == 240) {
                    lbl_1_bss_3804 = 0;
                    omCameraViewMoveSimple(&lbl_1_data_1D18, 30);
                    for (i = 1; i < 4; i++) {
                        lbl_1_bss_C4[i]->rotY = 0.0f;
                        MgActorRotYSet(lbl_1_bss_C4[i]->playerP->actor, lbl_1_bss_C4[i]->rotY);
                        MgPlayerModeSet(lbl_1_bss_C4[i]->playerP, 10);
                    }
                    for (i = 0; i < 3; i++) {
                        Hu3DModelAttrReset(lbl_1_bss_37D8[i], HU3D_MOTATTR_PAUSE);
                    }
                    lbl_1_bss_3808 = 4;
                }
                break;
            case 4:
                if (omCameraViewCheck(1) != 0) {
                    lbl_1_bss_3808 = 5;
                }
                break;
            case 5:
                fn_1_F370(0x240015, 0);
                fn_1_1B40(1, fn_1_1ED4C);
                fn_1_1E1C(0x250012, 2);
                for (i = 1; i < 4; i++) {
                    fn_1_665C(lbl_1_bss_C4[i], 20);
                }
                lbl_1_bss_37D0 = 0;
                lbl_1_bss_3804 = 0;
                lbl_1_bss_3808 = 10;
                break;
            case 10:
                if (lbl_1_bss_3804 == 12) {
                    Hu3DModelAttrReset(lbl_1_bss_37D2, HU3D_MOTATTR_LOOP);
                    Hu3DMotionStartEndSet(lbl_1_bss_37D2, 0.0f, 180.0f);
                    fn_1_1BF4();
                    lbl_1_bss_3804 = 0;
                    lbl_1_bss_3808++;
                }
                if (lbl_1_bss_37D0 != 0) {
                    lbl_1_bss_37D0--;
                    if (lbl_1_bss_37D0 == 0) {
                        fn_1_30E4(1372);
                    }
                }
                break;
            case 11:
                lbl_1_bss_3804++;
                if (lbl_1_bss_3804 == 20) {
                    lbl_1_bss_3804 = 0;
                    lbl_1_bss_3808++;
                }
                break;
            case 12:
                if (lbl_1_bss_3804 % 10 == 0) {
                    fn_1_30E4(1372);
                    temp = Hu3DModelLinkDieCreate(lbl_1_bss_37D4);
                    Hu3DModelAttrReset(temp, HU3D_MOTATTR_PAUSE);
                    Hu3DModelAttrReset(temp, HU3D_ATTR_DISPOFF);
                    Hu3DModelLayerSet(temp, 6);
                    Hu3DModelPosSetV(temp, &lbl_1_data_1CDC[lbl_1_bss_3804 / 10]);
                }
                lbl_1_bss_3804++;
                if (lbl_1_bss_3804 > 40) {
                    for (i = 0; i < 3; i++) {
                        Hu3DMotionTimeSet(lbl_1_bss_37D8[i], 80.0f);
                        Hu3DMotionStartEndSet(lbl_1_bss_37D8[i], 70.0f, 100.0f);
                    }
                    for (i = 1; i < 4; i++) {
                        fn_1_665C(lbl_1_bss_C4[i], 0);
                    }
                    lbl_1_bss_3804 = 0;
                    lbl_1_bss_3808++;
                }
                break;
            case 13:
                lbl_1_bss_3804++;
                if (lbl_1_bss_3804 >= 25) {
                    lbl_1_bss_3804 = 0;
                    lbl_1_bss_3808++;
                }
                break;
            case 14:
                if (Hu3DMotionEndCheck(lbl_1_bss_37D2) != 0) {
                    for (i = 1; i < 4; i++) {
                        fn_1_665C(lbl_1_bss_C4[i], 13);
                    }
                    fn_1_3608();
                    lbl_1_bss_3808++;
                }
                break;
            case 15:
                if (omCameraViewCheck(1) != 0 && CharMotionEndCheck(lbl_1_bss_C4[1]->charNo) != 0) {
                    lbl_1_bss_3808++;
                }
                break;
            case 16:
                fn_1_30E4(1343);
                fn_1_49D0(lbl_1_bss_B8);
                fn_1_45C4(lbl_1_bss_B8, 0x2000);
                fn_1_1F5C();
                fn_1_1B40(0, 0);
                fn_1_1E1C(0x250001, 6);
                fn_1_36E4(0);
                for (i = 1; i < 4; i++) {
                    fn_1_45B0(lbl_1_bss_C4[i], 0x2000);
                }
                fn_1_F598();
                lbl_1_bss_3808++;
                break;
            case 17:
                if (!lbl_1_bss_3804) {
                    MgPlayerComStkOff(lbl_1_bss_B8->playerP);
                }
                lbl_1_bss_3804++;
                if (lbl_1_bss_3804 == 60) {
                    for (i = 1; i < 4; i++) {
                        MgPlayerModeSet(lbl_1_bss_C4[i]->playerP, 0);
                        fn_1_665C(lbl_1_bss_C4[i], 0);
                    }
                    lbl_1_bss_3808++;
                }
                break;
            case 18:
                if (lbl_1_bss_F0->pos.x > 22000.0f) {
                    for (i = 1; i < 4; i++) {
                        MgPlayerDespawn(lbl_1_bss_C4[i]->playerP);
                        fn_1_45B0(lbl_1_bss_C4[i], 0x2000);
                        Hu3DModelAttrSet(lbl_1_bss_C4[i]->playerP->actor->mdlId, HU3D_ATTR_DISPOFF);
                    }
                    lbl_1_bss_380A++;
                    lbl_1_bss_3808 = 0;
                }
                break;
        }
    }
}

void fn_1_1ED4C(HUMC_RESPONSE *resp)
{
    int i;
    s16 temp;

    switch (lbl_1_bss_3808) {
        case 10:
            if (lbl_1_bss_3804 & 1) {
                if (*resp->itemP == 1) {
                    for (i = 1; i < 4; i++) {
                        CharFXPlay(lbl_1_bss_C4[i]->charNo, 593);
                        CharMotionTimeSet(lbl_1_bss_C4[i]->charNo, 30.0f);
                        CharMotionStartEndSet(lbl_1_bss_C4[i]->charNo, 30.0f, 60.0f);
                        CharModelAttrReset(lbl_1_bss_C4[i]->charNo, HU3D_MOTATTR_PAUSE);
                        CharModelAttrReset(lbl_1_bss_C4[i]->charNo, HU3D_MOTATTR_LOOP);
                        Hu3DMotionTimeSet(lbl_1_bss_37D8[i - 1], 30.0f);
                        Hu3DMotionStartEndSet(lbl_1_bss_37D8[i - 1], 30.0f, 60.0f);
                    }
                    fn_1_30E4(1379);
                    fn_1_30E4(1371);
                    lbl_1_bss_37D0 = 35;
                    temp = Hu3DModelLinkDieCreate(lbl_1_bss_37D6);
                    Hu3DModelAttrReset(temp, HU3D_ATTR_DISPOFF);
                    Hu3DModelAttrReset(temp, HU3D_MOTATTR_PAUSE);
                    Hu3DModelAttrSet(temp, HU3D_ATTR_DIE);
                    Hu3DModelLayerSet(temp, 7);
                    Hu3DModelPosSetV(temp, &lbl_1_data_1CC4);
                    fn_1_F370(0x240015, 0);
                    lbl_1_bss_3804++;
                }
            } else if (*resp->itemP == 0) {
                if (!lbl_1_bss_3804) {
                    for (i = 1; i < 4; i++) {
                        Hu3DModelAttrReset(lbl_1_bss_37D8[i - 1], HU3D_MOTATTR_REV);
                        Hu3DModelAttrReset(lbl_1_bss_37D8[i - 1], HU3D_MOTATTR_PAUSE);
                        Hu3DModelAttrReset(lbl_1_bss_37D8[i - 1], HU3D_MOTATTR_LOOP);
                    }
                }
                for (i = 1; i < 4; i++) {
                    CharMotionTimeSet(lbl_1_bss_C4[i]->charNo, 0.0f);
                    CharMotionStartEndSet(lbl_1_bss_C4[i]->charNo, 0.0f, 30.0f);
                    CharModelAttrReset(lbl_1_bss_C4[i]->charNo, HU3D_MOTATTR_PAUSE);
                    CharModelAttrReset(lbl_1_bss_C4[i]->charNo, HU3D_MOTATTR_LOOP);
                    Hu3DMotionTimeSet(lbl_1_bss_37D8[i - 1], 0.0f);
                    Hu3DMotionStartEndSet(lbl_1_bss_37D8[i - 1], 0.0f, 30.0f);
                }
                fn_1_30E4(1370);
                fn_1_F370(0x240016, 0);
                lbl_1_bss_3804++;
            }
            break;
    }
}

void fn_1_1F18C(void)
{
    int i;

    if (lbl_1_bss_B8) {
        switch (lbl_1_bss_3808) {
            case 0:
                if (lbl_1_bss_F0->pos.x >= lbl_1_data_1D94[0].x - 150.0f) {
                    fn_1_49D0(lbl_1_bss_B8);
                    if (lbl_1_bss_B8->playerP->actor->colGroundAttr & 0x407f) {
                        fn_1_1BF4();
                        fn_1_45B0(lbl_1_bss_B8, 0x2000);
                        MgPlayerComStkOn(lbl_1_bss_B8->playerP);
                        fn_1_EA08(0);
                        lbl_1_bss_3808 = 1;
                    }
                }
                break;
            case 1:
                fn_1_665C(lbl_1_bss_B8, 1);
                if (MgPlayerVecChase(lbl_1_bss_B8->playerP, lbl_1_data_1D94, 5.0f, 5.0f) != 0) {
                    MgPlayerModeSet((MGPLAYER *)lbl_1_bss_B8, 0);
                    lbl_1_bss_B8->rotY = 90.0f;
                    MgActorRotYSet(lbl_1_bss_B8->playerP->actor, lbl_1_bss_B8->rotY);
                    fn_1_F5BC();
                    lbl_1_bss_3808 = 2;
                }
                break;
            case 2:
                if (fn_1_1F70() != 0) {
                    fn_1_4C84(&lbl_1_data_1D94[1]);
                    fn_1_1BF4();
                    lbl_1_bss_3804 = 0;
                    lbl_1_bss_3808 = 3;
                }
                break;
            case 3:
                lbl_1_bss_3804++;
                if (lbl_1_bss_3804 == 240) {
                    lbl_1_bss_3804 = 0;
                    lbl_1_bss_3808 = 4;
                    for (i = 1; i < 4; i++) {
                        fn_1_665C(lbl_1_bss_C4[i], 1);
                        MgPlayerModeSet(lbl_1_bss_C4[i]->playerP, 0);
                    }
                }
                break;
            case 4:
                for (i = 1; i < 4; i++) {
                    MgPlayerVecChase(lbl_1_bss_C4[i]->playerP, &lbl_1_data_1DC4[i], 5.0f, 5.0f);
                }
                lbl_1_bss_3804++;
                if (lbl_1_bss_3804 == 15) {
                    WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 30);
                    lbl_1_bss_3808 = 5;
                }
                break;
            case 5:
                if (WipeCheck()) {
                    for (i = 1; i < 4; i++) {
                        MgPlayerVecChase(lbl_1_bss_C4[i]->playerP, &lbl_1_data_1DC4[i], 5.0f, 5.0f);
                    }
                } else {
                    for (i = 1; i < 4; i++) {
                        MgPlayerPosSet(lbl_1_bss_C4[i]->playerP, &lbl_1_data_1DC4[i]);
                        lbl_1_bss_C4[i]->rotY = 90.0f;
                        MgActorRotYSet(lbl_1_bss_C4[i]->playerP->actor, 90.0f);
                    }
                    MgPlayerPosSet(lbl_1_bss_C4[0]->playerP, lbl_1_data_1DC4);
                    lbl_1_bss_1AA = 3;
                    fn_1_36E4(1);
                    omCameraViewSet(&lbl_1_data_1DF4);
                    fn_1_EACC();
                    fn_1_F370(0x240017, 0);
                    fn_1_1B40(1, fn_1_1FFE8);
                    fn_1_1E1C(0x250014, 1);
                    WipeCreate(WIPE_MODE_IN, WIPE_TYPE_NORMAL, 30);
                    lbl_1_bss_37CE = 0;
                    lbl_1_bss_37CC = 0;
                    lbl_1_bss_37CA = 0;
                    lbl_1_bss_3808 = 6;
                }
                break;
            case 6:
                if (!WipeCheck()) {
                    lbl_1_bss_37C4 = 0;
                    lbl_1_bss_37C0 = 0;
                    lbl_1_bss_3804 = 0;
                    lbl_1_bss_3808 = 10;
                }
                break;
            case 10:
                if (fn_1_1FB7C() == 0 && lbl_1_bss_37CE == 10) {
                    fn_1_1E1C(lbl_1_bss_37F4 + 0x250015, 1);
                    fn_1_FE94(1);
                    lbl_1_bss_3804 = 0;
                    fn_1_F370(0x24000c, 0);
                    lbl_1_bss_3808++;
                }
                break;
            case 11:
                if (fn_1_1FB7C() == 0) {
                    lbl_1_bss_3804++;
                    if (lbl_1_bss_3804 >= 20) {
                        fn_1_F148();
                        lbl_1_bss_3808 = 20;
                    }
                }
                break;
            case 20:
                if (fn_1_1FB7C() == 0 && fn_1_F138() == 0) {
                    fn_1_F188();
                    fn_1_F370(0x24000e, 0);
                    fn_1_FE94(0);
                    fn_1_30E4(1342);
                    fn_1_1BF4();
                    lbl_1_bss_3804 = 0;
                    lbl_1_bss_3808 = 40;
                }
                break;
            case 30:
                if (fn_1_1FB7C() == 0) {
                    fn_1_30E4(1341);
                    fn_1_1BF4();
                    fn_1_F188();
                    fn_1_FE94(0);
                    fn_1_F370(0x24000d, 0);
                    lbl_1_bss_3808++;
                }
                break;
            case 31:
                if (fn_1_1FB7C() != 0) {
                    for (i = 1; i < 4; i++) {
                        CharFXPlay(lbl_1_bss_C4[i]->charNo, 579);
                    }
                }
                break;
            case 40:
                fn_1_1FB7C();
                break;
            case 50:
                fn_1_30E4(1374);
                Hu3DModelAttrReset(lbl_1_bss_1B8[lbl_1_bss_37C8].mdlId, HU3D_MOTATTR_PAUSE);
                fn_1_30E4(1343);
                for (i = 1; i < 4; i++) {
                    MgPlayerModeSet(lbl_1_bss_C4[i]->playerP, 0);
                }
                fn_1_1BF4();
                fn_1_F188();
                fn_1_FE94(0);
                lbl_1_bss_3804 = 0;
                lbl_1_bss_3808++;
                break;
            case 51:
                if (lbl_1_bss_3804 == 80) {
                    fn_1_30E4(1381);
                    fn_1_35A0(30);
                }
                lbl_1_bss_3804++;
                if (lbl_1_bss_3804 == 150) {
                    WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 30);
                    lbl_1_bss_3808++;
                }
                break;
            case 52:
                if (!WipeCheck()) {
                    fn_1_1FD4();
                    fn_1_EA08(1);
                    for (i = 1; i < 4; i++) {
                        CharMotionSpeedSet(lbl_1_bss_C4[i]->charNo, 1.0f);
                        fn_1_69EC(lbl_1_bss_C4[i], 0);
                        MgPlayerDespawn(lbl_1_bss_C4[i]->playerP);
                        fn_1_45B0(lbl_1_bss_C4[i], 0x2000);
                        CharModelAttrSet(lbl_1_bss_C4[i]->charNo, HU3D_MOTATTR_LOOP);
                        Hu3DModelAttrSet(lbl_1_bss_C4[i]->playerP->actor->mdlId, HU3D_ATTR_DISPOFF);
                    }
                    fn_1_F598();
                    WipeCreate(WIPE_MODE_IN, WIPE_TYPE_NORMAL, 30);
                    lbl_1_bss_3808++;
                }
                break;
            case 53:
                if (!WipeCheck()) {
                    MgPlayerComStkOff(lbl_1_bss_B8->playerP);
                    lbl_1_bss_380A++;
                    lbl_1_bss_3808 = 0;
                }
                break;
        }
    }
}

BOOL fn_1_1FB7C(void)
{
    int i;
    s16 temp;
    s16 temp2;
    s16 temp3;
    int temp4;
    int temp5;
    HuVecF pos;

    temp2 = lbl_1_bss_37CE;
    if (temp2 == 0 && lbl_1_bss_3808 >= 40) {
        temp2 = 1;
    }
    if (temp2 != 0) {
        if (CharMotionTimeGet(lbl_1_bss_C4[1]->charNo) >= 10.0f && lbl_1_bss_37CA == 0) {
            fn_1_30E4(1373);
            lbl_1_bss_37CC++;
            lbl_1_bss_37C0 = 0;
            lbl_1_bss_37C4 = 1;
            lbl_1_bss_37CA = 1;
        }
        if (lbl_1_bss_37CE == 10 && CharMotionEndCheck(lbl_1_bss_C4[1]->charNo) != 0) {
            lbl_1_bss_37CA = 0;
            for (i = 1; i < 4; i++) {
                if (lbl_1_bss_3808 == 31) {
                    CharMotionSpeedSet(lbl_1_bss_C4[i]->charNo, 4.5f);
                } else {
                    CharMotionSpeedSet(lbl_1_bss_C4[i]->charNo, 1.0f);
                }
                CharFXPlay(lbl_1_bss_C4[i]->charNo, 593);
                fn_1_69EC(lbl_1_bss_C4[i], 21);
                CharModelAttrReset(lbl_1_bss_C4[i]->charNo, HU3D_MOTATTR_LOOP);
            }
        }
        if (lbl_1_bss_37C4 != 0) {
            if (lbl_1_bss_37C0 == 0) {
                for (i = 1; i < 4; i++) {
                    pos.x = lbl_1_data_1DC4[i].x;
                    pos.y = lbl_1_data_1DC4[i].y;
                    pos.z = lbl_1_data_1DC4[i].z;
                    pos.x += 100.0f;
                    pos.y += 50.0f;
                    temp = Hu3DModelLinkDieCreate(lbl_1_bss_3802);
                    Hu3DModelAttrReset(temp, HU3D_ATTR_DISPOFF);
                    Hu3DModelAttrReset(temp, HU3D_MOTATTR_PAUSE);
                    Hu3DModelAttrSet(temp, HU3D_ATTR_DIE);
                    Hu3DModelAttrSet(temp, HU3D_ATTR_ZCMP_OFF);
                    Hu3DModelLayerSet(temp, 7);
                    Hu3DModelPosSetV(temp, &pos);
                    temp4 = temp;
                    temp5 = temp4;
                    temp3 = temp5;
                    Hu3DModelRotSet(temp3, 0.0f, CRot.y, 0.0f);
                }
            }
            fn_1_10F38(lbl_1_bss_37C8, &pos);
            lbl_1_bss_37C0++;
            if (lbl_1_bss_37C0 >= 8) {
                lbl_1_bss_37C0 = 0;
                lbl_1_bss_37C4 = 0;
                Hu3DModelPosSetV(lbl_1_bss_1B8[lbl_1_bss_37C8].mdlId, &pos);
            } else {
                pos.x += (float)frandmod(10) - 5.0f;
                Hu3DModelPosSetV(lbl_1_bss_1B8[lbl_1_bss_37C8].mdlId, &pos);
            }
        }
        if (lbl_1_bss_37CC >= 50) {
            lbl_1_bss_3808 = 50;
            return 1;
        } else {
            return 0;
        }
    }
}

void fn_1_1FFE8(HUMC_RESPONSE *resp)
{
    int i;
    s16 temp;
    s16 temp2;

    if (HuMCMicGet() == 2) {
        temp = 0;
    } else {
        temp = 2;
    }
    temp2 = temp;
    switch (lbl_1_bss_3808) {
        case 10:
            if (*resp->itemP == temp2) {
                fn_1_F0B8();
                lbl_1_bss_37CE++;
                lbl_1_bss_37CA = 0;
                for (i = 1; i < 4; i++) {
                    fn_1_69EC(lbl_1_bss_C4[i], 21);
                    CharFXPlay(lbl_1_bss_C4[i]->charNo, 593);
                    CharModelAttrReset(lbl_1_bss_C4[i]->charNo, HU3D_MOTATTR_LOOP);
                }
            }
            break;
        case 20:
            if (HuMCMicGet() == 2) {
                if (*resp->itemP == 0) {
                    lbl_1_bss_3808 = 30;
                }
            } else if (*resp->itemP == lbl_1_bss_37F4 + 3) {
                lbl_1_bss_3808 = 30;
            }
            break;
    }
}

void fn_1_20188(OMOBJ *obj)
{
    MIKEACT_SHOT *shot;
    int i;
    s16 temp;
    int temp2;
    HuVecF pos;
    HuVecF playerPos;

    shot = obj->data;
    Hu3DModelPosGet(shot->mdlId, &pos);
    for (i = 0; i < 32; i++) {
        if (shot->smoke[i].mode != 0) {
            shot->smoke[i].scale += (0.01 + (float)frandmod(100) / 10000.0f);
            Hu3DModelScaleSet(shot->smoke[i].mdlId, shot->smoke[i].scale, shot->smoke[i].scale, shot->smoke[i].scale);
            shot->smoke[i].tpLvl -= 0.005f;
            if (shot->smoke[i].tpLvl <= 0.0f) {
                shot->smoke[i].mode = 0;
                Hu3DModelKill(shot->smoke[i].mdlId);
            } else {
                Hu3DModelTPLvlSet(shot->smoke[i].mdlId, shot->smoke[i].tpLvl);
            }
        }
    }
    switch (shot->mode) {
        case 0:
            pos.x -= 5.0f;
            Hu3DModelPosSetV(shot->mdlId, &pos);
            shot->dist += 5.0f;
            if (shot->dist >= 2000.0f) {
                shot->mode = 2;
            } else {
                fn_1_205EC(shot);
                pos.x += 75.0f;
                MgActorPosGet(lbl_1_bss_C4[0]->playerP->actor, &playerPos);
                playerPos.y += 75.0f;
                if (PSVECDistance(&pos, &playerPos) < 150.0f) {
                    shot->mode = 1;
                }
            }
            break;
        case 1:
            temp = Hu3DModelLinkDieCreate(lbl_1_bss_37FC);
            Hu3DModelAttrReset(temp, HU3D_ATTR_DISPOFF);
            Hu3DModelAttrReset(temp, HU3D_MOTATTR_PAUSE);
            Hu3DModelAttrSet(temp, HU3D_ATTR_DIE);
            Hu3DModelLayerSet(temp, 7);
            Hu3DModelPosSetV(temp, &pos);
            fn_1_30A0(&pos, 1377);
            fn_1_4A70(lbl_1_bss_C4[0]);
            shot->mode = 2;
            break;
        case 2:
            Hu3DModelKill(shot->mdlId);
            shot->mode = 3;
        case 3:
            temp2 = 1;
            for (i = 0; i < 32; i++) {
                if (shot->smoke[i].mode == 1) {
                    temp2 = 0;
                    break;
                }
            }
            if (temp2 != 0) {
                omDelObjEx(HuPrcCurrentGet(), obj);
            }
            break;
    }
}

void fn_1_204F0(HuVecF *pos)
{
    MIKEACT_SHOT *shot;
    OMOBJ *temp;

    temp = omAddObjEx(lbl_1_bss_6C, 0x1f00, 0, 0, -1, fn_1_20188);
    temp->data = HuMemDirectMallocNum(HEAP_HEAP, 396, HU_MEMNUM_OVL);
    shot = temp->data;
    memset(shot, 0, 396);
    shot->mode = 0;
    shot->dist = 0.0f;
    shot->mdlId = Hu3DModelLink(lbl_1_bss_3800);
    Hu3DModelShadowSet(shot->mdlId);
    Hu3DModelAttrReset(shot->mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelPosSetV(shot->mdlId, pos);
    Hu3DModelRotSet(shot->mdlId, 0.0f, 270.0f, 0.0f);
}

void fn_1_205EC(MIKEACT_SHOT *shot)
{
    int i;
    HuVecF pos;

    if (shot->time > 0) {
        shot->time--;
    } else {
        Hu3DModelPosGet(shot->mdlId, &pos);
        for (i = 0; i < 32; i++) {
            if (shot->smoke[i].mode == 0) {
                shot->smoke[i].mode = 1;
                shot->time = frandmod(5) + 5;
                shot->smoke[i].mdlId = Hu3DModelLink(lbl_1_bss_37FE);
                pos.x += 75.0f;
                Hu3DModelPosSetV(shot->smoke[i].mdlId, &pos);
                shot->smoke[i].scale = 0.4f + (float)frandmod(200) / 1000.0f;
                Hu3DModelScaleSet(shot->smoke[i].mdlId, shot->smoke[i].scale, shot->smoke[i].scale, shot->smoke[i].scale);
                shot->smoke[i].tpLvl = 0.9 + (float)frandmod(10) / 100.0f;
                Hu3DModelTPLvlSet(shot->smoke[i].mdlId, shot->smoke[i].tpLvl);
                Hu3DModelAttrReset(shot->smoke[i].mdlId, HU3D_ATTR_DISPOFF);
                Hu3DModelLayerSet(shot->smoke[i].mdlId, 7);
                break;
            }
        }
    }
}

void fn_1_20808(OMOBJ *obj)
{
    MIKEACT_CANNON *cannon;
    MIKEACT_SHOT *shot;
    s16 temp;
    int i;
    OMOBJ *temp2;
    HuVecF playerPos;
    HuVecF pos;
    HuVecF bodyPos;
    HuVecF shotPos;

    cannon = obj->data;
    MgActorPosGet(lbl_1_bss_C4[0]->playerP->actor, &playerPos);
    fn_1_10F38(cannon->objNo, &pos);
    fn_1_10F38(cannon->bodyNo, &bodyPos);
    cannon->oldX = pos.x;
    if (cannon->mode > 0 && cannon->mode <= 8) {
        if (1000.0f + playerPos.x > pos.x) {
            pos.x = 1000.0f + playerPos.x;
            if (pos.x >= cannon->endX) {
                pos.x = cannon->endX;
            }
            if (cannon->moveSeNo == -1) {
                cannon->moveSeNo = fn_1_30A0(&pos, 1367);
            }
            bodyPos.x = pos.x;
            cannon->wheelRot += 0.9549296585513721 * (pos.x - cannon->oldX);
            for (i = 0; i < 4; i++) {
                Hu3DModelRotSet(cannon->wheelMdlId[i], 0.0f, cannon->wheelRot, 0.0f);
            }
        } else if (cannon->moveSeNo != -1) {
            fn_1_3128(cannon->moveSeNo);
            cannon->moveSeNo = -1;
        }
        if (cannon->mode < 6 && lbl_1_bss_F0->moveP == NULL) {
            cannon->time = 0;
            cannon->mode = 6;
        }
    }
    switch (cannon->mode) {
        case 0:
            if (playerPos.x <= pos.x && playerPos.x > pos.x - 1000.0f) {
                lbl_1_bss_88 = 1;
                Hu3DMotionStartEndSet(lbl_1_bss_1B8[cannon->bodyNo].mdlId, 1.0f, 60.0f);
                Hu3DMotionTimeSet(lbl_1_bss_1B8[cannon->bodyNo].mdlId, 1.0f);
                Hu3DModelAttrReset(lbl_1_bss_1B8[cannon->bodyNo].mdlId, HU3D_MOTATTR_PAUSE);
                cannon->mode = 1;
                cannon->seNo = -1;
                cannon->moveSeNo = -1;
                fn_1_10F98(cannon->objNo, 0);
                fn_1_30A0(&bodyPos, 1375);
            }
            break;
        case 1:
            temp = lbl_1_bss_1B8[cannon->bodyNo].mdlId;
            if (Hu3DMotionEndCheck(lbl_1_bss_1B8[cannon->bodyNo].mdlId) != 0) {
                cannon->mode = 2;
            }
            break;
        case 2:
            cannon->laneNo = lbl_1_bss_C4[0]->laneNo;
            cannon->time = 0;
            cannon->mode = 3;
            cannon->seNo = fn_1_30A0(&bodyPos, 1376);
        case 3:
            if (pos.x == cannon->endX) {
                cannon->mode = 6;
            } else {
                cannon->time++;
                if (bodyPos.z < lbl_1_data_42C[cannon->laneNo]) {
                    bodyPos.z += 15.0f;
                    if (bodyPos.z >= lbl_1_data_42C[cannon->laneNo]) {
                        bodyPos.z = lbl_1_data_42C[cannon->laneNo];
                        cannon->mode = 4;
                    }
                } else {
                    bodyPos.z -= 15.0f;
                    if (bodyPos.z <= lbl_1_data_42C[cannon->laneNo]) {
                        bodyPos.z = lbl_1_data_42C[cannon->laneNo];
                        cannon->mode = 4;
                    }
                }
            }
            break;
        case 4:
            if (cannon->seNo != -1) {
                fn_1_3128(cannon->seNo);
                cannon->seNo = -1;
            }
            if (pos.x == cannon->endX) {
                cannon->mode = 6;
            } else {
                Hu3DMotionTimeSet(lbl_1_bss_1B8[cannon->bodyNo].mdlId, 70.0f);
                Hu3DMotionStartEndSet(lbl_1_bss_1B8[cannon->bodyNo].mdlId, 70.0f, 95.0f);
                Hu3DModelObjPosGet(lbl_1_bss_1B8[cannon->bodyNo].mdlId, "itemhook_cn", &shotPos);
                fn_1_30A0(&shotPos, 1368);
                temp2 = omAddObjEx(lbl_1_bss_6C, 0x1f00, 0, 0, -1, fn_1_20188);
                temp2->data = HuMemDirectMallocNum(HEAP_HEAP, 396, HU_MEMNUM_OVL);
                shot = temp2->data;
                memset(shot, 0, 396);
                shot->mode = 0;
                shot->dist = 0.0f;
                shot->mdlId = Hu3DModelLink(lbl_1_bss_3800);
                Hu3DModelShadowSet(shot->mdlId);
                Hu3DModelAttrReset(shot->mdlId, HU3D_ATTR_DISPOFF);
                Hu3DModelPosSetV(shot->mdlId, &shotPos);
                Hu3DModelRotSet(shot->mdlId, 0.0f, 270.0f, 0.0f);
                temp = Hu3DModelLinkDieCreate(lbl_1_bss_37FA);
                Hu3DModelAttrReset(temp, HU3D_ATTR_DISPOFF);
                Hu3DModelAttrReset(temp, HU3D_MOTATTR_PAUSE);
                Hu3DModelLayerSet(temp, 6);
                Hu3DModelRotSet(temp, 0.0f, 90.0f, 0.0f);
                shotPos.x -= 80.0f;
                Hu3DModelPosSetV(temp, &shotPos);
                cannon->mode = 5;
            }
            break;
        case 5:
            if (Hu3DMotionEndCheck(lbl_1_bss_1B8[cannon->bodyNo].mdlId) != 0 && pos.x == cannon->endX) {
                cannon->mode = 6;
            } else {
                cannon->time++;
                if (cannon->time >= 210) {
                    cannon->mode = 2;
                }
            }
            break;
        case 6:
            fn_1_30A0(&bodyPos, 1383);
            Hu3DMotionStartEndSet(lbl_1_bss_1B8[cannon->bodyNo].mdlId, 100.0f, 125.0f);
            Hu3DMotionTimeSet(lbl_1_bss_1B8[cannon->bodyNo].mdlId, 100.0f);
            if (cannon->seNo == -1) {
                cannon->seNo = fn_1_30A0(&bodyPos, 1376);
            }
            cannon->mode = 7;
            break;
        case 7:
            if (bodyPos.z < 0.0f) {
                bodyPos.z += 15.0f;
                if (bodyPos.z > 0.0f) {
                    bodyPos.z = 0.0f;
                    cannon->mode = 8;
                }
            } else {
                bodyPos.z -= 15.0f;
                if (bodyPos.z < 0.0f) {
                    bodyPos.z = 0.0f;
                    cannon->mode = 8;
                }
            }
            break;
        case 8:
            if (cannon->seNo != -1) {
                fn_1_3128(cannon->seNo);
                cannon->seNo = -1;
            }
            if (cannon->moveSeNo != -1) {
                fn_1_3128(cannon->moveSeNo);
                cannon->moveSeNo = -1;
            }
            if (pos.x == cannon->endX) {
                lbl_1_bss_88 = 0;
                fn_1_10F98(cannon->objNo, 7);
                Hu3DModelPosSetV(lbl_1_bss_1B8[cannon->objNo].colMdlId, &pos);
                cannon->mode++;
            }
            break;
    }
    fn_1_10F68(cannon->objNo, &pos);
    fn_1_10F68(cannon->bodyNo, &bodyPos);
    Hu3DModelPosSetV(lbl_1_bss_1B8[cannon->objNo].mdlId, &pos);
    Hu3DModelPosSetV(lbl_1_bss_1B8[cannon->bodyNo].mdlId, &bodyPos);
}

void fn_1_2116C(OMOBJ *obj)
{
    HuVecF pos;
    HuVecF playerPos;
    HuVecF pos2D;

    if (lbl_1_bss_1B8[obj->work[0]].work[1] != 0) {
        if (obj->work[1] == 1) {
            fn_1_3128(obj->work[2]);
        }
        omDelObjEx(HuPrcCurrentGet(), obj);
    } else {
        pos.x = lbl_1_bss_1B8[obj->work[0]].pos.x;
        pos.y = lbl_1_bss_1B8[obj->work[0]].pos.y;
        pos.z = lbl_1_bss_1B8[obj->work[0]].pos.z;
        MgActorPosGet(lbl_1_bss_C4[0]->playerP->actor, &playerPos);
        if (playerPos.x < pos.x - 1500.0f || 1500.0f + pos.x < playerPos.x) {
        } else {
            Hu3D3Dto2D(&pos, 1, &pos2D);
            if (pos2D.x > -20.0f && pos2D.x < 596.0f) {
                if (!obj->work[1]) {
                    obj->work[1] = 1;
                    obj->work[2] = fn_1_30A0(&lbl_1_bss_1B8[obj->work[0]].pos, 1364);
                }
            } else if (obj->work[1] == 1) {
                obj->work[1] = 0;
                fn_1_3128(obj->work[2]);
                obj->work[2] = 0;
            }
        }
    }
}

void fn_1_21304(OMOBJ *obj)
{
    MIKEACT_BURNER *burner;
    HuVecF playerPos;
    HuVecF pos;
    HuVecF pos2D;

    burner = obj->data;
    MgActorPosGet(lbl_1_bss_C4[0]->playerP->actor, &playerPos);
    fn_1_10F38(burner->objNo, &pos);
    if (playerPos.x < pos.x - 1500.0f || 1500.0f + pos.x < playerPos.x) {
    } else {
        pos2D.x = pos.x;
        pos2D.y = pos.y;
        pos2D.z = pos.z;
        if (burner->type != 2) {
            pos2D.z -= 300.0f;
        }
        Hu3D3Dto2D(&pos2D, 1, &pos2D);
        if (pos2D.x > -20.0f && pos2D.x < 596.0f) {
            if (burner->seNo == -1 && burner->hitF == 0) {
                burner->seNo = fn_1_30A0(&pos, 1378);
            }
        } else if (burner->seNo != -1) {
            fn_1_3128(burner->seNo);
            burner->seNo = -1;
        }
        switch (burner->mode) {
            case 0:
                if (playerPos.x > pos.x - 1500.0f) {
                    burner->mode = 1;
                }
                break;
            case 1:
                if (playerPos.x > 1500.0f + pos.x) {
                    burner->mode = 3;
                } else {
                    fn_1_217BC(burner);
                    burner->time++;
                    if (burner->time >= 6 && burner->hitF == 0) {
                        burner->time = 0;
                        if (burner->type == 0) {
                            fn_1_21590(burner, 0);
                            fn_1_21590(burner, 1);
                        } else if (burner->type == 1) {
                            fn_1_21590(burner, 0);
                        } else {
                            fn_1_21590(burner, 1);
                        }
                    }
                    fn_1_21954(burner);
                }
                break;
            case 2:
                fn_1_217BC(burner);
                break;
            case 3:
                fn_1_217BC(burner);
                break;
        }
    }
}

void fn_1_21590(MIKEACT_BURNER *burner, s16 downF)
{
    MIKEACT_FIRE *fire = NULL;
    int i;
    float velZ;
    HuVecF pos;

    for (i = 0; i < 20; i++) {
        if (burner->fire[i].mode == 0) {
            fire = &burner->fire[i];
            break;
        }
    }
    if (fire != NULL) {
        if (downF != 0) {
            Hu3DModelObjPosGet(lbl_1_bss_1B8[burner->objNo].mdlId, "itemhook_down", &pos);
        } else {
            Hu3DModelObjPosGet(lbl_1_bss_1B8[burner->objNo].mdlId, "itemhook_up", &pos);
        }
        pos.y += 5.0f;
        fire->pos = pos;
        fire->mode = 1;
        fire->time = 0;
        fire->scale = 0.3f;
        fire->vel.x = 0.1f * (frandmod(7) - 4);
        fire->vel.y = 0.0f;
        fire->vel.z = (downF != 0) ? 5.0f : -5.0f;
        fire->tpLvl = 0.9f;
        Hu3DModelPosSetV(fire->mdlId, &fire->pos);
        Hu3DModelScaleSet(fire->mdlId, fire->scale, fire->scale, fire->scale);
        Hu3DModelTPLvlSet(fire->mdlId, fire->tpLvl);
        Hu3DModelLayerSet(fire->mdlId, 6);
        Hu3DModelAttrReset(fire->mdlId, HU3D_ATTR_DISPOFF);
        burner->fireNum++;
    }
}

void fn_1_217BC(MIKEACT_BURNER *burner)
{
    MIKEACT_FIRE *fire;
    int i;
    HuVecF vel;

    for (i = 0; i < 20; i++) {
        fire = &burner->fire[i];
        if (fire->mode != 0) {
            if (fire->time < 10) {
                vel.x = fire->vel.x;
                vel.y = fire->vel.y;
                vel.z = fire->vel.z * 0.5f;
                PSVECAdd(&fire->pos, &vel, &fire->pos);
            } else {
                PSVECAdd(&fire->pos, &fire->vel, &fire->pos);
            }
            Hu3DModelPosSetV(fire->mdlId, &fire->pos);
            if (fire->time < 10) {
                burner->fire[i].scale *= 1.1;
            } else {
                burner->fire[i].scale *= 1.02;
            }
            Hu3DModelScaleSet(fire->mdlId, fire->scale, fire->scale, fire->scale);
            fire->tpLvl -= 0.8 / 55;
            Hu3DModelTPLvlSet(fire->mdlId, fire->tpLvl);
            if (fire->time++ >= 55) {
                fire->time = 0;
                Hu3DModelAttrSet(fire->mdlId, HU3D_ATTR_DISPOFF);
                fire->mode = 0;
                burner->fireNum--;
            }
        }
    }
}

void fn_1_21954(MIKEACT_BURNER *burner)
{
    s16 temp;
    HuVecF playerPos;
    HuVecF pos;

    if (burner->breakF == 0) {
        MgActorPosGet(lbl_1_bss_C4[0]->playerP->actor, &playerPos);
        fn_1_10F38(burner->coreObjNo, &pos);
        if (PSVECDistance(&playerPos, &pos) < 100.0f) {
            if (burner->seNo != -1) {
                fn_1_3128(burner->seNo);
            }
            fn_1_10E64(burner->coreObjNo);
            temp = Hu3DModelLinkDieCreate(lbl_1_bss_37F6);
            Hu3DModelAttrReset(temp, HU3D_ATTR_DISPOFF);
            Hu3DModelAttrReset(temp, HU3D_MOTATTR_PAUSE);
            Hu3DModelAttrSet(temp, HU3D_ATTR_DIE);
            Hu3DModelLayerSet(temp, 7);
            Hu3DModelPosSetV(temp, &pos);
            fn_1_30A0(&pos, 1382);
            burner->breakF = 1;
            burner->hitF = 1;
            burner->mode = 2;
            fn_1_4A70(lbl_1_bss_C4[0]);
        } else if (burner->hitF == 0 && playerPos.y <= 50.0f + pos.y) {
            if (playerPos.x < pos.x - 70.0f || playerPos.x > 70.0f + pos.x) {
            } else {
                switch (burner->type) {
                    case 0:
                        if (playerPos.z > pos.z - 295.0f && playerPos.z < pos.z) {
                            fn_1_4A70(lbl_1_bss_C4[0]);
                            burner->hitF = 1;
                        }
                        if (playerPos.z < 295.0f + pos.z && playerPos.z > pos.z) {
                            fn_1_4A70(lbl_1_bss_C4[0]);
                            burner->hitF = 1;
                        }
                        break;
                    case 1:
                        if (playerPos.z > pos.z - 295.0f && playerPos.z < pos.z) {
                            fn_1_4A70(lbl_1_bss_C4[0]);
                            burner->hitF = 1;
                        }
                        break;
                    case 2:
                        if (playerPos.z < 295.0f + pos.z && playerPos.z > pos.z) {
                            fn_1_4A70(lbl_1_bss_C4[0]);
                            burner->hitF = 1;
                        }
                        break;
                }
                if (burner->hitF != 0) {
                    fn_1_3128(burner->seNo);
                }
            }
        }
    }
}

