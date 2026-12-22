/* @@HEAD@@ */
/* Provisional HEAD (part 1 owns it) */
#define _MATH_H
#include "game/actman.h"
#include "game/audio.h"
#include "game/charman.h"
#include "game/data.h"
#include "game/flag.h"
#include "game/frand.h"
#include "game/gamework.h"
#include "game/hsfex.h"
#include "game/hu3d.h"
#include "game/memory.h"
#include "game/object.h"
#include "game/pad.h"
#include "game/process.h"
#include "game/seqman.h"
#include "game/sprite.h"
#include "dolphin.h"
#include "datadir_enum.h"

#define M_PI 3.141592653589793

double cos(double x);
double sin(double x);
double atan2(double y, double x);

#pragma cplusplus on
extern inline float sqrtf(float x)
{
    volatile float y;
    if (x > 0.0f) {
        double guess = __frsqrte((double)x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        y = (float)(x * guess);
        return y;
    }
    return x;
}
#pragma cplusplus reset

static inline double fabs(double x)
{
    return __fabs(x);
}

static inline float fabsf(float x)
{
    return fabs(x);
}

static inline float atan2f(float y, float x)
{
    return (float)atan2((double)y, (double)x);
}

/* An auto-repeating stick direction (size 0x14) */
typedef struct M643Key_s {
    s32 on; /* 0x00 */
    s32 trig; /* 0x04 */
    s32 release; /* 0x08 */
    s32 out; /* 0x0C */
    u8 repeatTimer; /* 0x10 */
    u8 lockTimer; /* 0x11 */
} M643_KEY;

typedef struct M643Shot_s M643_SHOT;

/* The player who runs on the blocks (fn_1_4AEC) (size 0x3C) */
typedef struct M643Runner_s {
    s16 playerNo; /* 0x00 */
    s16 charNo; /* 0x02 */
    s16 side; /* 0x04 */
    MGPLAYER *player; /* 0x08 */
    s16 state; /* 0x0C */
    s16 blockNo; /* 0x0E */
    s32 unk10; /* 0x10 */
    HuVecF pos; /* 0x14 */
    s32 comTimer; /* 0x20 */
    HuVecF unk24; /* 0x24 */
    s32 unk30; /* 0x30 */
    s16 comBlockNo; /* 0x34 */
    s16 comWait; /* 0x36 */
    s16 comOldBlockNo; /* 0x38 */
} M643_RUNNER;

/* The player at the cannon (fn_1_83C8) (size 0xAC) */
typedef struct M643Cannon_s {
    s16 playerNo; /* 0x00 */
    s16 charNo; /* 0x02 */
    s16 side; /* 0x04 */
    HU3D_MODELID mdlId; /* 0x06: barrel */
    HU3D_MODELID baseMdlId; /* 0x08 */
    HU3D_MOTIONID motId[3]; /* 0x0A */
    HU3D_MODELID killerMdlId; /* 0x10 */
    HU3D_MOTIONID chairMotId; /* 0x12 */
    HU3D_MODELID fireMdlId; /* 0x14 */
    HU3D_MOTIONID fireMotId; /* 0x16 */
    HU3D_MODELID loadMdlId; /* 0x18 */
    HU3D_MOTIONID loadMotId; /* 0x1A */
    OMOBJ *obj; /* 0x1C */
    HuVecF pos; /* 0x20 */
    HuVecF muzzlePos; /* 0x2C */
    float motMaxTime; /* 0x38 */
    HU3D_MODELID cursorMdlId; /* 0x3C */
    HU3D_MOTIONID cursorMotId; /* 0x3E */
    HuVecF targetPos; /* 0x40 */
    s16 targetNo; /* 0x4C */
    s16 oldTargetNo; /* 0x4E */
    float rotY; /* 0x50 */
    float rotX; /* 0x54 */
    s32 shotNum; /* 0x58 */
    M643_SHOT **shot; /* 0x5C */
    s32 unk60; /* 0x60 */
    s32 timer; /* 0x64 */
    M643_KEY key[2]; /* 0x68 */
    s32 fireWait; /* 0x90 */
    s16 motNo; /* 0x94 */
    float floatAngle; /* 0x98 */
    HU3D_MODELID cloudMdlId; /* 0x9C */
    s16 unk9E; /* 0x9E */
    s16 unkA0; /* 0xA0 */
    s16 unkA2; /* 0xA2 */
    s16 comTargetNo; /* 0xA4 */
    s16 comRunnerBlockNo; /* 0xA6 */
    s16 comWait; /* 0xA8 */
} M643_CANNON;

/* A cannonball (fn_1_A138) (size 0x94) */
struct M643Shot_s {
    M643_CANNON *cannon; /* 0x00 */
    s16 no; /* 0x04 */
    s16 side; /* 0x06 */
    HU3D_MODELID hitMdlId; /* 0x08 */
    HU3D_MOTIONID hitMotId; /* 0x0A */
    HU3D_MODELID mdlId; /* 0x0C */
    HU3D_MODELID smokeMdlId; /* 0x0E */
    HU3D_MODELID sparkMdlId; /* 0x10 */
    u16 state; /* 0x12 */
    HuVecF dir; /* 0x14 */
    float speed; /* 0x20 */
    float dist; /* 0x24 */
    HuVecF pos; /* 0x28 */
    float time; /* 0x34 */
    float maxTime; /* 0x38 */
    s32 targetNo; /* 0x3C */
    HuVecF from; /* 0x40 */
    HuVecF to; /* 0x4C */
    HuVecF fromVel; /* 0x58 */
    HuVecF toVel; /* 0x64 */
    HuVecF vel; /* 0x70 */
    HuVecF rotVel; /* 0x7C */
    HuVecF rot; /* 0x88 */
};

/* The carrier that brings a fallen runner back (fn_1_B130) (size 0x68) */
typedef struct M643Carrier_s {
    s16 side; /* 0x00 */
    HU3D_MODELID mdlId; /* 0x02 */
    HU3D_MOTIONID motId; /* 0x04 */
    s16 state; /* 0x06 */
    HuVecF pos; /* 0x08 */
    M643_RUNNER *runner; /* 0x14 */
    s32 carryF; /* 0x18 */
    HuVecF from; /* 0x1C */
    HuVecF to; /* 0x28 */
    HuVecF fromVel; /* 0x34 */
    HuVecF toVel; /* 0x40 */
    float time; /* 0x4C */
    float maxTime; /* 0x50 */
    s32 unk54; /* 0x54 */
    s32 unk58; /* 0x58 */
    HuVecF rot; /* 0x5C */
} M643_CARRIER;

/* The blocks of a side */
typedef struct M643Stage_s {
    s16 side; /* 0x00 */
    HU3D_MODELID blockMdlId[40]; /* 0x02 */
} M643_STAGE;

/* The camera of a side (fn_1_2D90's group) */
typedef struct M643Camera_s {
    s16 side; /* 0x00 */
    float z; /* 0x04 */
    s32 timer; /* 0x08 */
    s32 shakeTimer; /* 0x0C */
} M643_CAMERA;

/* .bss comes out in reverse definition order */
M643_RUNNER *lbl_1_bss_174[2];
void *lbl_1_bss_16C[2];
void *lbl_1_bss_15C[4];
M643_CAMERA *lbl_1_bss_154[2];
M643_STAGE *lbl_1_bss_14C[2];
s16 lbl_1_bss_148;
s32 lbl_1_bss_144;
s32 lbl_1_bss_C[2][39];
s32 lbl_1_bss_8;
OMOBJMAN *lbl_1_bss_0;

unsigned int lbl_1_data_60[10] = {
    DATANUM(DATA_mariomot, 0x00),
    DATANUM(DATA_mariomot, 0x01),
    DATANUM(DATA_mariomot, 0x02),
    DATANUM(DATA_mariomot, 0x03),
    DATANUM(DATA_mariomot, 0x04),
    DATANUM(DATA_mariomot, 0x06),
    DATANUM(DATA_mariomot, 0x28),
    DATANUM(DATA_mariomot, 0x3F),
    DATANUM(DATA_mariomot, 0x05),
    0,
};

unsigned int lbl_1_data_88[3] = {
    DATANUM(DATA_m643, 0x20),
    DATANUM(DATA_m643, 0x21),
    DATANUM(DATA_m643, 0x22),
};

unsigned int lbl_1_data_94[2] = {
    DATANUM(DATA_m643, 0x1A),
    DATANUM(DATA_m643, 0x1B),
};

unsigned int lbl_1_data_9C[2] = {
    DATANUM(DATA_m643, 0x1C),
    DATANUM(DATA_m643, 0x1D),
};

unsigned int lbl_1_data_A4[2] = {
    DATANUM(DATA_m643, 0x09),
    DATANUM(DATA_m643, 0x0A),
};

HuVecF lbl_1_data_AC = { -2060.0f, 200.9037f, 0.0f };
HuVecF lbl_1_data_B8 = { 2160.0f, 200.9037f, 100.0f };

/* The four block layouts: 39 block positions each */
HuVecF lbl_1_data_C4[4][39] = {
    {
        { -1900.0f, 300.0f, -28.0f },
        { -1800.0f, 400.0f, -28.0f },
        { -1700.0f, 500.0f, -28.0f },
        { -1600.0f, 600.0f, -28.0f },
        { -1500.0f, 500.0f, -28.0f },
        { -1400.0f, 400.0f, -28.0f },
        { -1300.0f, 300.0f, -28.0f },
        { -1200.0f, 400.0f, -28.0f },
        { -1100.0f, 500.0f, -28.0f },
        { -1000.0f, 400.0f, -28.0f },
        { -900.0f, 300.0f, -28.0f },
        { -800.0f, 400.0f, -28.0f },
        { -700.0f, 300.0f, -28.0f },
        { -600.0f, 200.0f, -28.0f },
        { -500.0f, 300.0f, -28.0f },
        { -400.0f, 200.0f, -28.0f },
        { -300.0f, 300.0f, -28.0f },
        { -200.0f, 200.0f, -28.0f },
        { -100.0f, 300.0f, -28.0f },
        { 0.0f, 400.0f, -28.0f },
        { 100.0f, 500.0f, -28.0f },
        { 200.0f, 600.0f, -28.0f },
        { 300.0f, 500.0f, -28.0f },
        { 400.0f, 400.0f, -28.0f },
        { 500.0f, 500.0f, -28.0f },
        { 600.0f, 400.0f, -28.0f },
        { 700.0f, 500.0f, -28.0f },
        { 800.0f, 400.0f, -28.0f },
        { 900.0f, 300.0f, -28.0f },
        { 1000.0f, 400.0f, -28.0f },
        { 1100.0f, 300.0f, -28.0f },
        { 1200.0f, 400.0f, -28.0f },
        { 1300.0f, 300.0f, -28.0f },
        { 1400.0f, 200.0f, -28.0f },
        { 1500.0f, 300.0f, -28.0f },
        { 1600.0f, 400.0f, -28.0f },
        { 1700.0f, 500.0f, -28.0f },
        { 1800.0f, 400.0f, -28.0f },
        { 1900.0f, 300.0f, -28.0f },
    },
    {
        { -1900.0f, 300.0f, -28.0f },
        { -1800.0f, 400.0f, -28.0f },
        { -1700.0f, 500.0f, -28.0f },
        { -1600.0f, 400.0f, -28.0f },
        { -1500.0f, 300.0f, -28.0f },
        { -1400.0f, 200.0f, -28.0f },
        { -1300.0f, 300.0f, -28.0f },
        { -1200.0f, 400.0f, -28.0f },
        { -1100.0f, 300.0f, -28.0f },
        { -1000.0f, 200.0f, -28.0f },
        { -900.0f, 300.0f, -28.0f },
        { -800.0f, 400.0f, -28.0f },
        { -700.0f, 500.0f, -28.0f },
        { -600.0f, 400.0f, -28.0f },
        { -500.0f, 300.0f, -28.0f },
        { -400.0f, 400.0f, -28.0f },
        { -300.0f, 300.0f, -28.0f },
        { -200.0f, 200.0f, -28.0f },
        { -100.0f, 300.0f, -28.0f },
        { 0.0f, 400.0f, -28.0f },
        { 100.0f, 300.0f, -28.0f },
        { 200.0f, 400.0f, -28.0f },
        { 300.0f, 500.0f, -28.0f },
        { 400.0f, 600.0f, -28.0f },
        { 500.0f, 500.0f, -28.0f },
        { 600.0f, 400.0f, -28.0f },
        { 700.0f, 500.0f, -28.0f },
        { 800.0f, 400.0f, -28.0f },
        { 900.0f, 300.0f, -28.0f },
        { 1000.0f, 200.0f, -28.0f },
        { 1100.0f, 300.0f, -28.0f },
        { 1200.0f, 400.0f, -28.0f },
        { 1300.0f, 500.0f, -28.0f },
        { 1400.0f, 600.0f, -28.0f },
        { 1500.0f, 500.0f, -28.0f },
        { 1600.0f, 400.0f, -28.0f },
        { 1700.0f, 500.0f, -28.0f },
        { 1800.0f, 400.0f, -28.0f },
        { 1900.0f, 300.0f, -28.0f },
    },
    {
        { -1900.0f, 300.0f, -28.0f },
        { -1800.0f, 400.0f, -28.0f },
        { -1700.0f, 300.0f, -28.0f },
        { -1600.0f, 200.0f, -28.0f },
        { -1500.0f, 300.0f, -28.0f },
        { -1400.0f, 400.0f, -28.0f },
        { -1300.0f, 300.0f, -28.0f },
        { -1200.0f, 400.0f, -28.0f },
        { -1100.0f, 300.0f, -28.0f },
        { -1000.0f, 200.0f, -28.0f },
        { -900.0f, 300.0f, -28.0f },
        { -800.0f, 400.0f, -28.0f },
        { -700.0f, 500.0f, -28.0f },
        { -600.0f, 600.0f, -28.0f },
        { -500.0f, 500.0f, -28.0f },
        { -400.0f, 400.0f, -28.0f },
        { -300.0f, 300.0f, -28.0f },
        { -200.0f, 200.0f, -28.0f },
        { -100.0f, 300.0f, -28.0f },
        { 0.0f, 400.0f, -28.0f },
        { 100.0f, 300.0f, -28.0f },
        { 200.0f, 400.0f, -28.0f },
        { 300.0f, 500.0f, -28.0f },
        { 400.0f, 400.0f, -28.0f },
        { 500.0f, 500.0f, -28.0f },
        { 600.0f, 600.0f, -28.0f },
        { 700.0f, 500.0f, -28.0f },
        { 800.0f, 400.0f, -28.0f },
        { 900.0f, 300.0f, -28.0f },
        { 1000.0f, 200.0f, -28.0f },
        { 1100.0f, 300.0f, -28.0f },
        { 1200.0f, 400.0f, -28.0f },
        { 1300.0f, 500.0f, -28.0f },
        { 1400.0f, 400.0f, -28.0f },
        { 1500.0f, 500.0f, -28.0f },
        { 1600.0f, 600.0f, -28.0f },
        { 1700.0f, 500.0f, -28.0f },
        { 1800.0f, 400.0f, -28.0f },
        { 1900.0f, 300.0f, -28.0f },
    },
    {
        { -1900.0f, 300.0f, -28.0f },
        { -1800.0f, 400.0f, -28.0f },
        { -1700.0f, 300.0f, -28.0f },
        { -1600.0f, 200.0f, -28.0f },
        { -1500.0f, 300.0f, -28.0f },
        { -1400.0f, 400.0f, -28.0f },
        { -1300.0f, 500.0f, -28.0f },
        { -1200.0f, 600.0f, -28.0f },
        { -1100.0f, 500.0f, -28.0f },
        { -1000.0f, 400.0f, -28.0f },
        { -900.0f, 300.0f, -28.0f },
        { -800.0f, 200.0f, -28.0f },
        { -700.0f, 300.0f, -28.0f },
        { -600.0f, 400.0f, -28.0f },
        { -500.0f, 500.0f, -28.0f },
        { -400.0f, 400.0f, -28.0f },
        { -300.0f, 300.0f, -28.0f },
        { -200.0f, 400.0f, -28.0f },
        { -100.0f, 500.0f, -28.0f },
        { 0.0f, 600.0f, -28.0f },
        { 100.0f, 500.0f, -28.0f },
        { 200.0f, 400.0f, -28.0f },
        { 300.0f, 300.0f, -28.0f },
        { 400.0f, 400.0f, -28.0f },
        { 500.0f, 500.0f, -28.0f },
        { 600.0f, 600.0f, -28.0f },
        { 700.0f, 500.0f, -28.0f },
        { 800.0f, 400.0f, -28.0f },
        { 900.0f, 300.0f, -28.0f },
        { 1000.0f, 200.0f, -28.0f },
        { 1100.0f, 300.0f, -28.0f },
        { 1200.0f, 400.0f, -28.0f },
        { 1300.0f, 300.0f, -28.0f },
        { 1400.0f, 200.0f, -28.0f },
        { 1500.0f, 300.0f, -28.0f },
        { 1600.0f, 400.0f, -28.0f },
        { 1700.0f, 300.0f, -28.0f },
        { 1800.0f, 400.0f, -28.0f },
        { 1900.0f, 300.0f, -28.0f },
    },
};

const s32 lbl_1_rodata_60[2] = { 1, 2 };
const u32 lbl_1_rodata_108[2] = { DATANUM(DATA_m643, 0x29), DATANUM(DATA_m643, 0x2A) };
const u32 lbl_1_rodata_110[2] = { 2, 4 };
const float lbl_1_rodata_118[4] = { 20.0f, 50.0f, 70.0f, 85.0f };
const float lbl_1_rodata_128[4] = { 40.0f, 60.0f, 75.0f, 90.0f };
const s32 lbl_1_rodata_138[4] = { 60, 50, 40, 30 };
const float lbl_1_rodata_148[4] = { 100.0f, 50.0f, 30.0f, 0.0f };
const float lbl_1_rodata_158[4] = { 0.0f, 10.0f, 20.0f, 40.0f };
const float lbl_1_rodata_168[4] = { 1.0f, 0.5f, 0.2f, 0.0f };
const s16 lbl_1_rodata_178[4] = { 60, 40, 2, 2 };

void *fn_1_16C(int prio, u32 size, OMOBJ_FUNC func);
void fn_1_20C(OMOBJ *obj, OMOBJ_FUNC func);
float fn_1_214(float x);
void fn_1_298(HuVecF *vec, float x, float y, float z);
float fn_1_2A8(HuVecF *vec);
float fn_1_3F8(HuVecF *a, HuVecF *b);
void fn_1_460(HuVecF *out, HuVecF *a, HuVecF *b);
void fn_1_498(HuVecF *out, HuVecF *a, HuVecF *b);
float fn_1_4D0(HuVecF *out, HuVecF *in);
void fn_1_6B0(HuVecF *out, HuVecF *in, float scale);
BOOL fn_1_77C(Mtx out, HuVecF *from, HuVecF *to, HuVecF *up);
BOOL fn_1_E74(HuVecF *rot, Mtx mtx);

static inline M643_STAGE *StageGet(s16 side)
{
    return lbl_1_bss_14C[side];
}

static inline M643_CAMERA *CameraGet(s16 side)
{
    return lbl_1_bss_154[side];
}

static inline M643_RUNNER *RunnerGet(s16 side)
{
    return lbl_1_bss_174[side];
}

/* @@PART1@@ */
/* @@PART2@@ */
void fn_1_7028(M643_CANNON *work);
void fn_1_7554(M643_CANNON *work);
void fn_1_8C70(OMOBJ *obj);
void fn_1_8CD4(OMOBJ *obj);
void fn_1_8F94(OMOBJ *obj);
void fn_1_90A8(OMOBJ *obj);
void fn_1_96A4(OMOBJ *obj);
void fn_1_98E4(OMOBJ *obj);
void fn_1_9A48(OMOBJ *obj);
void fn_1_9AF4(OMOBJ *obj);
void fn_1_9C74(OMOBJ *obj);
void fn_1_A138(OMOBJ *obj);
void fn_1_A444(OMOBJ *obj);
void fn_1_A6F0(OMOBJ *obj);
void fn_1_AFF8(OMOBJ *obj);
void fn_1_B21C(OMOBJ *obj);
void fn_1_B408(OMOBJ *obj);
void fn_1_B7F0(OMOBJ *obj);
void fn_1_B95C(OMOBJ *obj);
void fn_1_BC10(OMOBJ *obj);
s32 fn_1_C5B0(M643_CANNON *work);

/* Plays seNo0 (side 0) or seNo1 (side 1) panned to pos on the side's screen */
static inline void SidePanPlay(s16 side, HuVecF *pos, int seNo0, int seNo1)
{
    HuVecF pos2D;
    float pan;

    Hu3D3Dto2D(pos, lbl_1_rodata_60[side], &pos2D);
    pan = pos2D.x / 576.0f;
    pan *= 127.0f;
    pan = (pan < 0.0f) ? 0.0f : ((pan > 127.0f) ? 127.0f : pan);
    HuAudFXPlayPan((side == 0) ? seNo0 : seNo1, pan);
}

static inline void CannonMotSet(M643_CANNON *work, s16 motNo, float shift, u32 attr)
{
    if (work->motNo != motNo) {
        work->motNo = motNo;
        CharMotionShiftSet(work->charNo, work->obj->mtnId[work->motNo], 0.0f, shift, attr);
    }
}

void fn_1_7028(M643_CANNON *work)
{
    HuVecF stk;
    s32 i;

    for (i = 0; i < 2; i++) {
        M643_KEY *key = &work->key[i];
        if (key->trig) {
            if (key->lockTimer != 0) {
                key->out = 0;
            } else {
                key->out = key->trig;
                key->lockTimer = 3;
                key->repeatTimer = 20;
            }
        } else if (key->on == 0) {
            key->out = 0;
        } else if (--key->repeatTimer != 0) {
            key->out = 0;
        } else {
            key->out = key->on;
            key->repeatTimer = 3;
        }
        if (key->lockTimer != 0) {
            key->lockTimer--;
        }
        if (key->release) {
            key->release = 0;
        }
        key->trig = 0;
    }
    fn_1_298(&stk, HuPadStkX[GwPlayerConf[work->playerNo].padNo] / 56.0f, 0.0f, -HuPadStkY[GwPlayerConf[work->playerNo].padNo] / 56.0f);
    if (stk.x <= -0.5f) {
        if (work->key[0].trig == 0 && work->key[0].on == 0) {
            work->key[0].trig = 1;
        }
        work->key[0].on = 1;
    } else if (work->key[0].on) {
        work->key[0].release = 1;
        work->key[0].on = 0;
    }
    if (stk.x >= 0.5f) {
        if (work->key[1].trig == 0 && work->key[1].on == 0) {
            work->key[1].trig = 1;
        }
        work->key[1].on = 1;
    } else if (work->key[1].on) {
        work->key[1].release = 1;
        work->key[1].on = 0;
    }
}

void fn_1_72E0(M643_CANNON *work)
{
    s32 i;

    for (i = 0; i < work->shotNum; i++) {
        if (work->shot[i]->state == 0) {
            HuVecF pos;
            work->shot[i]->state = 1;
            work->shot[i]->targetNo = work->targetNo;
            work->fireWait = 90;
            Hu3DMotionSet(work->mdlId, work->motId[2]);
            work->motMaxTime = Hu3DMotionMaxTimeGet(work->mdlId);
            Hu3DModelAttrSet(work->mdlId, HU3D_ATTR_NONE);
            Hu3DMotionSpeedSet(work->mdlId, 1.0f);
            Hu3DModelAttrSet(work->killerMdlId, HU3D_ATTR_DISPOFF);
            CannonMotSet(work, 8, 4.0f, 0);
            Hu3DMotionSet(work->fireMdlId, work->fireMotId);
            Hu3DModelAttrReset(work->fireMdlId, HU3D_ATTR_DISPOFF);
            Hu3DModelObjPosGet(work->mdlId, "643houdaiEFFnull", &pos);
            Hu3DModelPosSetV(work->fireMdlId, &pos);
            omVibrate(work->playerNo, 20, 7, 3);
            SidePanPlay(work->side, &pos, 0x79F, 0x7A0);
            break;
        }
    }
}

void fn_1_7554(M643_CANNON *work)
{
    HuVecF camPos;
    HuVecF camTarget;
    HuVecF camUp;
    HuVecF pos;
    HuVecF dir;
    HuVecF to;
    HuVecF from;
    HuVecF charPos;
    HuVecF chairPos;
    HuVecF loadPos;
    float angle;
    float diff;
    float cross;
    float rot;

    Hu3DCameraPosGet(lbl_1_rodata_60[work->side], &camPos, &camUp, &camTarget);
    work->pos.x = 600.0f + camPos.x;
    work->pos.y = camPos.y - 100.0f + 30.0 * sin(0.017453292519943295 * work->floatAngle);
    work->pos.z = 550.0f;
    work->floatAngle += 1.0f;
    if (work->floatAngle >= 360.0f) {
        work->floatAngle = 0.0f;
    }
    Hu3DModelObjPosGet(work->mdlId, "643houdaiEFFnull", &work->muzzlePos);
    pos = work->pos;
    Hu3DModelPosSetV(work->mdlId, &pos);
    Hu3DModelPosSetV(work->baseMdlId, &pos);
    fn_1_498(&dir, &work->targetPos, &work->muzzlePos);
    angle = atan2f(dir.x, dir.z);
    fn_1_298(&to, sin(angle), 0.0f, cos(angle));
    fn_1_298(&from, sin(work->rotY), 0.0f, cos(work->rotY));
    diff = fn_1_214(fn_1_3F8(&to, &from));
    cross = to.x * from.z - to.z * from.x;
    rot = work->rotY;
    if (cross >= 0.0f) {
        rot += 0.1f * diff;
    } else if (cross < 0.0f) {
        rot -= 0.1f * diff;
    }
    while (rot > 2 * M_PI) {
        rot -= 2 * M_PI;
    }
    while (rot < -2 * M_PI) {
        rot += 2 * M_PI;
    }
    work->rotY = rot;
    angle = atan2f(dir.z, dir.y);
    fn_1_298(&to, sin(angle), 0.0f, cos(angle));
    fn_1_298(&from, sin(work->rotX), 0.0f, cos(work->rotX));
    diff = fn_1_3F8(&to, &from);
    cross = to.y * from.z - to.z * from.y;
    rot = work->rotX;
    if (cross >= 0.0f) {
        rot += 0.1f * diff;
    } else if (cross < 0.0f) {
        rot -= 0.1f * diff;
    }
    while (rot > 2 * M_PI) {
        rot -= 2 * M_PI;
    }
    while (rot < -2 * M_PI) {
        rot += 2 * M_PI;
    }
    work->rotX = rot;
    Hu3DModelRotSet(work->mdlId, 180.0f * work->rotX / M_PI, 180.0 + 180.0f * work->rotY / M_PI, 0.0f);
    Hu3DModelRotSet(work->baseMdlId, 0.0f, 180.0 + 180.0f * work->rotY / M_PI, 0.0f);
    fn_1_298(&charPos, work->pos.x, work->pos.y - 100.0f, work->pos.z);
    charPos.x += 200.0 * -cos(M_PI + work->rotY);
    charPos.z += 200.0 * sin(M_PI + work->rotY);
    Hu3DModelPosSetV(work->obj->mdlId[0], &charPos);
    Hu3DModelPosSetV(work->cloudMdlId, &charPos);
    fn_1_298(&chairPos, work->pos.x, work->pos.y - 120.0f, work->pos.z - 100.0f);
    Hu3DModelPosSetV(work->obj->mdlId[1], &chairPos);
    Hu3DModelRotSet(work->obj->mdlId[1], 0.0f, 135.0 + 180.0f * work->rotY / M_PI, 0.0f);
    Hu3DModelObjPosGet(work->baseMdlId, "643houdaibace-643EFF3Null", &loadPos);
    Hu3DModelPosSetV(work->loadMdlId, &loadPos);
    if (work->motNo == 8 && Hu3DMotionTimeGet(work->obj->mdlId[0]) == Hu3DMotionMaxTimeGet(work->obj->mdlId[0])) {
        CannonMotSet(work, 0, 4.0f, HU3D_MOTATTR_LOOP | HU3D_ATTR_DISPOFF);
    }
}

static const GXVtxDescList lbl_1_rodata_378[] = {
    { GX_VA_POS, GX_DIRECT },
    { GX_VA_CLR0, GX_DIRECT },
    { GX_VA_NULL, GX_NONE },
};

static const GXVtxAttrFmtList lbl_1_rodata_390[] = {
    { GX_VA_POS, GX_POS_XYZ, GX_F32, 0 },
    { GX_VA_CLR0, GX_CLR_RGB, GX_RGB565, 0 },
    { GX_VA_NULL, 0, 0, 0 },
};

/* Unreferenced debug draw: the grid of blocks and the shot's path */
void fn_1_7D1C(HU3D_MODEL *modelP, Mtx *mtx)
{
    M643_CANNON *work = modelP->hookData;
    HuVecF down;
    HuVecF cannonPos;
    HuVecF targetPos;
    HuVecF from;
    HuVecF to;
    HuVecF fromVel;
    HuVecF toVel;
    HuVecF pos;
    HuVecF oldPos;
    HuVecF blockPos;
    HuVecF blockPos2;
    HuVecF temp;
    float dist;
    float dot;
    float t;
    float t2;
    float t3;
    s32 i;

    GXLoadPosMtxImm(*mtx, GX_PNMTX0);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0, GX_FALSE, GX_SRC_REG, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetNumTexGens(0);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_RASC);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_KONST);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetCullMode(GX_CULL_NONE);
    GXSetColorUpdate(GX_TRUE);
    GXSetAlphaUpdate(GX_FALSE);
    GXSetZCompLoc(GX_TRUE);
    GXSetZMode(GX_TRUE, GX_LESS, GX_TRUE);
    GXSetAlphaCompare(GX_ALWAYS, 255, GX_AOP_OR, GX_ALWAYS, 255);
    GXSetBlendMode(GX_BM_NONE, GX_BL_ONE, GX_BL_ZERO, GX_LO_NOOP);
    GXClearVtxDesc();
    GXSetVtxDescv((GXVtxDescList *)lbl_1_rodata_378);
    GXSetVtxAttrFmtv(GX_VTXFMT0, (GXVtxAttrFmtList *)lbl_1_rodata_390);
    {
        HuVecF downInit = { 0.0f, 0.0f, -1.0f };
        down = downInit;
    }
    cannonPos = work->pos;
    targetPos = work->targetPos;
    from = cannonPos;
    to = targetPos;
    fn_1_498(&fromVel, &to, &from);
    dist = fn_1_4D0(&fromVel, &fromVel);
    dot = fn_1_3F8(&fromVel, &down);
    fn_1_6B0(&fromVel, &fromVel, 3.0f * dist * dot);
    fn_1_298(&toVel, 0.0f, 0.0f, 3.0f * -dist * (1.0f - dot));
    GXBegin(GX_LINES, GX_VTXFMT0, 280);
    GXPosition3f32(cannonPos.x, cannonPos.y, cannonPos.z);
    GXColor1u16(0xDEFB);
    GXPosition3f32(targetPos.x, targetPos.y, targetPos.z);
    GXColor1u16(0xDEFB);
    for (i = 0; i < 39; i++) {
        blockPos = lbl_1_data_C4[lbl_1_bss_8][i];
        blockPos2 = blockPos;
        blockPos2.z += 300.0f;
        GXPosition3f32(blockPos.x, blockPos.y, blockPos.z);
        GXColor1u16(0xD800);
        GXPosition3f32(blockPos2.x, blockPos2.y, blockPos2.z);
        GXColor1u16(0xD800);
    }
    pos = from;
    for (i = 0; i < 100; i++) {
        t = i / 100.0f;
        t2 = t * t;
        t3 = t * (t * t);
        oldPos = pos;
        fn_1_6B0(&pos, &from, 1.0f + (2.0f * t3 - 3.0f * t2));
        fn_1_6B0(&temp, &to, -2.0f * t3 + 3.0f * t2);
        fn_1_460(&pos, &pos, &temp);
        fn_1_6B0(&temp, &fromVel, t + (t3 - 2.0f * t2));
        fn_1_460(&pos, &pos, &temp);
        fn_1_6B0(&temp, &toVel, t3 - t2);
        fn_1_460(&pos, &pos, &temp);
        GXPosition3f32(oldPos.x, oldPos.y, oldPos.z);
        GXColor1u16(0x7E0);
        GXPosition3f32(pos.x, pos.y, pos.z);
        GXColor1u16(0x7E0);
    }
    GXEnd();
}

void fn_1_83C8(OMOBJ *obj)
{
    M643_CANNON *work = obj->data;
    s16 night = (GwMgTimeGet() == 0) ? 0 : 1;
    HuVecF camPos;
    HuVecF camTarget;
    HuVecF camUp;
    HuVecF pos;
    HuVecF charPos;
    HuVecF chairPos;
    HU3D_MODELID mdlId;
    s32 i;

    work->charNo = GwPlayerConf[work->playerNo].charNo;
    work->targetNo = 0;
    work->oldTargetNo = work->targetNo;
    work->shotNum = 2;
    work->timer = 0;
    work->motNo = -1;
    work->floatAngle = 0.0f;
    work->comTargetNo = 0;
    work->comRunnerBlockNo = 0;
    work->comWait = 60;
    work->unkA2 = 1;
    Hu3DCameraPosGet(lbl_1_rodata_60[work->side], &camPos, &camUp, &camTarget);
    work->pos.x = 500.0f + camPos.x;
    work->pos.y = camPos.y - 200.0f;
    work->pos.z = 500.0f;
    work->cursorMdlId = Hu3DModelCreateData(lbl_1_data_94[work->side]);
    work->cursorMotId = Hu3DJointMotionData(work->cursorMdlId, lbl_1_data_9C[work->side]);
    Hu3DMotionSet(work->cursorMdlId, work->cursorMotId);
    Hu3DModelAttrSet(work->cursorMdlId, HU3D_MOTATTR_LOOP | HU3D_ATTR_DISPOFF);
    work->targetPos = lbl_1_data_C4[0][work->targetNo];
    work->targetPos.z = 0.0f;
    Hu3DModelPosSetV(work->cursorMdlId, &work->targetPos);
    Hu3DModelCameraSet(work->cursorMdlId, lbl_1_rodata_60[work->side]);
    Hu3DModelLayerSet(work->cursorMdlId, 5);
    Hu3DModelAttrSet(work->cursorMdlId, 0x400000);
    work->rotY = 3.1415927f;
    work->rotX = 0.0f;
    work->mdlId = Hu3DModelCreateData(DATANUM(DATA_m643, 0x1E));
    pos = work->pos;
    Hu3DModelPosSetV(work->mdlId, &pos);
    Hu3DModelCameraSet(work->mdlId, lbl_1_rodata_60[work->side]);
    Hu3DModelLayerSet(work->mdlId, 7);
    for (i = 0; i < 3; i++) {
        work->motId[i] = Hu3DJointMotionData(work->mdlId, lbl_1_data_88[i]);
    }
    Hu3DMotionSet(work->mdlId, work->motId[0]);
    Hu3DModelAttrSet(work->mdlId, HU3D_ATTR_NONE);
    work->baseMdlId = Hu3DModelCreateData(DATANUM(DATA_m643, 0x1F));
    Hu3DModelPosSetV(work->baseMdlId, &work->pos);
    Hu3DModelCameraSet(work->baseMdlId, lbl_1_rodata_60[work->side]);
    Hu3DModelLayerSet(work->baseMdlId, 7);
    work->fireMdlId = Hu3DModelCreateData(DATANUM(DATA_m643, 0x25));
    Hu3DModelCameraSet(work->fireMdlId, lbl_1_rodata_60[work->side]);
    Hu3DModelLayerSet(work->fireMdlId, 7);
    Hu3DModelAttrSet(work->fireMdlId, HU3D_ATTR_DISPOFF);
    work->fireMotId = Hu3DJointMotionData(work->fireMdlId, DATANUM(DATA_m643, 0x26));
    Hu3DMotionSet(work->fireMdlId, work->fireMotId);
    work->killerMdlId = Hu3DModelCreateData(DATANUM(DATA_m643, 0x07));
    Hu3DModelCameraSet(work->killerMdlId, lbl_1_rodata_60[work->side]);
    Hu3DModelLayerSet(work->killerMdlId, 7);
    Hu3DModelAttrSet(work->killerMdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelHookSet(work->mdlId, "643houdaibace-643killerNull1", work->killerMdlId);
    work->obj = omAddObjEx(lbl_1_bss_0, 101, 2, 10, 0, NULL);
    omSetStatBit(work->obj, OM_STAT_MODELPAUSE);
    mdlId = work->obj->mdlId[0] = CharModelCreate(work->charNo, 4);
    Hu3DModelCameraSet(mdlId, lbl_1_rodata_60[work->side]);
    Hu3DModelLayerSet(mdlId, 7);
    for (i = 0; i < 10; i++) {
        work->obj->mtnId[i] = CharMotionCreate(work->charNo, lbl_1_data_60[i]);
    }
    CharMotionDataClose(work->charNo);
    CannonMotSet(work, 0, 0.0f, HU3D_MOTATTR_LOOP | HU3D_ATTR_DISPOFF);
    fn_1_298(&charPos, work->pos.x, work->pos.y - 100.0f, 400.0f + work->pos.z);
    Hu3DModelPosSetV(mdlId, &charPos);
    Hu3DModelRotSet(mdlId, 0.0f, 180.0f, 0.0f);
    work->obj->mdlId[1] = Hu3DModelCreateData(lbl_1_data_A4[night]);
    Hu3DModelCameraSet(work->obj->mdlId[1], lbl_1_rodata_60[work->side]);
    Hu3DModelLayerSet(work->obj->mdlId[1], 6);
    work->chairMotId = Hu3DJointMotionData(work->obj->mdlId[1], DATANUM(DATA_m643, 0x0B));
    Hu3DMotionSet(work->obj->mdlId[1], work->chairMotId);
    Hu3DModelAttrSet(work->obj->mdlId[1], HU3D_MOTATTR_LOOP | HU3D_ATTR_DISPOFF);
    fn_1_298(&chairPos, work->pos.x, work->pos.y - 120.0f, work->pos.z);
    Hu3DModelPosSetV(work->obj->mdlId[1], &chairPos);
    work->loadMdlId = Hu3DModelCreateData(lbl_1_rodata_108[night]);
    Hu3DModelCameraSet(work->loadMdlId, lbl_1_rodata_60[work->side]);
    Hu3DModelLayerSet(work->loadMdlId, 7);
    work->loadMotId = Hu3DJointMotionData(work->loadMdlId, DATANUM(DATA_m643, 0x2B));
    Hu3DMotionSet(work->loadMdlId, work->loadMotId);
    Hu3DModelAttrSet(work->loadMdlId, HU3D_ATTR_DISPOFF);
    Hu3DMotionSpeedSet(work->loadMdlId, 1.3333334f);
    work->cloudMdlId = Hu3DModelCreateData(DATANUM(DATA_m643, 0x10));
    Hu3DModelLayerSet(work->cloudMdlId, 7);
    Hu3DModelAttrSet(work->cloudMdlId, 0x400000);
    Hu3DModelCameraSet(work->cloudMdlId, lbl_1_rodata_60[work->side]);
    Hu3DModelAttrReset(work->cloudMdlId, HU3D_ATTR_DISPOFF);
    work->shot = HuMemDirectMallocNum(HEAP_HEAP, work->shotNum * sizeof(M643_SHOT *), HU_MEMNUM_OVL);
    for (i = 0; i < work->shotNum; i++) {
        work->shot[i] = fn_1_16C(40, sizeof(M643_SHOT), fn_1_A138);
        work->shot[i]->no = i;
        work->shot[i]->side = work->side;
        work->shot[i]->cannon = work;
    }
    fn_1_20C(obj, fn_1_8C70);
}

void fn_1_8C70(OMOBJ *obj)
{
    M643_CANNON *work = obj->data;

    fn_1_7554(work);
    if (MgSeqModeGet() == 2) {
        work->timer = 0;
        fn_1_20C(obj, fn_1_8CD4);
        return;
    }
}

void fn_1_8CD4(OMOBJ *obj)
{
    M643_CANNON *work = obj->data;

    fn_1_7554(work);
    if (work->timer++ == 90) {
        fn_1_72E0(work);
        work->fireWait = 0;
        work->timer = 0;
        fn_1_20C(obj, fn_1_8F94);
        return;
    }
}

void fn_1_8F94(OMOBJ *obj)
{
    M643_CANNON *work = obj->data;

    fn_1_7554(work);
    if (work->timer++ == (s32)work->motMaxTime) {
        Hu3DMotionSet(work->mdlId, work->motId[1]);
        Hu3DMotionSpeedSet(work->mdlId, 1.8666667f);
        Hu3DModelAttrReset(work->killerMdlId, HU3D_ATTR_DISPOFF);
        Hu3DMotionSet(work->loadMdlId, work->loadMotId);
        Hu3DMotionSpeedSet(work->loadMdlId, 5.3333335f);
        Hu3DModelAttrReset(work->loadMdlId, HU3D_ATTR_DISPOFF);
    }
    if (MgSeqModeGet() == 5) {
        work->timer = 0;
        if (GwPlayerConf[work->playerNo].type != 0) {
            fn_1_20C(obj, fn_1_96A4);
            return;
        } else {
            fn_1_20C(obj, fn_1_90A8);
            return;
        }
    }
}

void fn_1_90A8(OMOBJ *obj)
{
    M643_CANNON *work = obj->data;
    s16 padNo = GwPlayerConf[work->playerNo].padNo;
    HuVecF cursorPos;
    HuVecF camUp;
    HuVecF camTarget;
    HuVecF camPos;
    s16 max;
    s16 min;

    if (MgSeqModeGet() == 6) {
        fn_1_20C(obj, fn_1_9A48);
        return;
    }
    fn_1_7028(work);
    work->oldTargetNo = work->targetNo;
    if (work->key[0].out) {
        work->targetNo--;
    } else if (work->key[1].out) {
        work->targetNo++;
    }
    Hu3DCameraPosGet(lbl_1_rodata_60[work->side], &camPos, &camUp, &camTarget);
    for (max = 0; max < 38; max++) {
        if (lbl_1_data_C4[lbl_1_bss_8][max].x > 300.0f + camPos.x) {
            break;
        }
    }
    for (min = 38; min > 0; min--) {
        if (lbl_1_data_C4[lbl_1_bss_8][min].x < camPos.x - 1000.0f) {
            break;
        }
    }
    if (work->targetNo < min) {
        work->targetNo = min;
    }
    if (work->targetNo > max) {
        work->targetNo = max;
    }
    work->targetPos = lbl_1_data_C4[lbl_1_bss_8][work->targetNo];
    cursorPos = work->targetPos;
    cursorPos.z = 0.0f;
    Hu3DModelPosSetV(work->cursorMdlId, &cursorPos);
    if (work->oldTargetNo != work->targetNo) {
        SidePanPlay(work->side, &cursorPos, 0x7A3, 0x7A4);
    }
    fn_1_7554(work);
    work->fireWait--;
    if (work->fireWait < 0) {
        work->fireWait = 0;
    }
    if (work->fireWait == 0 && (HuPadBtnDown[padNo] & PAD_BUTTON_A)) {
        fn_1_72E0(work);
        work->timer = 0;
        fn_1_20C(obj, fn_1_98E4);
        return;
    }
}

void fn_1_96A4(OMOBJ *obj)
{
    M643_CANNON *work = obj->data;
    HuVecF cursorPos;
    s32 fireF;

    if (MgSeqModeGet() == 6) {
        fn_1_20C(obj, fn_1_9A48);
        return;
    }
    work->oldTargetNo = work->targetNo;
    fireF = fn_1_C5B0(work);
    work->targetPos = lbl_1_data_C4[lbl_1_bss_8][work->targetNo];
    cursorPos = work->targetPos;
    cursorPos.z = 0.0f;
    Hu3DModelPosSetV(work->cursorMdlId, &cursorPos);
    if (work->oldTargetNo != work->targetNo) {
        SidePanPlay(work->side, &cursorPos, 0x7A3, 0x7A4);
    }
    work->fireWait--;
    if (work->fireWait < 0) {
        work->fireWait = 0;
    }
    if (fireF) {
        work->timer = 0;
        fn_1_20C(obj, fn_1_98E4);
        return;
    }
}

void fn_1_98E4(OMOBJ *obj)
{
    M643_CANNON *work = obj->data;

    if (MgSeqModeGet() == 6) {
        fn_1_20C(obj, fn_1_9A48);
        return;
    }
    fn_1_7554(work);
    work->fireWait--;
    if (work->fireWait < 0) {
        work->fireWait = 0;
    }
    if (work->timer++ >= work->motMaxTime) {
        work->timer = 0;
        Hu3DMotionSet(work->mdlId, work->motId[1]);
        Hu3DMotionSpeedSet(work->mdlId, 1.8666667f);
        Hu3DModelAttrReset(work->killerMdlId, HU3D_ATTR_DISPOFF);
        Hu3DMotionSet(work->loadMdlId, work->loadMotId);
        Hu3DMotionSpeedSet(work->loadMdlId, 2.6666667f);
        Hu3DModelAttrReset(work->loadMdlId, HU3D_ATTR_DISPOFF);
        if (GwPlayerConf[work->playerNo].type != 0) {
            fn_1_20C(obj, fn_1_96A4);
            return;
        } else {
            fn_1_20C(obj, fn_1_90A8);
            return;
        }
    }
}

void fn_1_9A48(OMOBJ *obj)
{
    M643_CANNON *work = obj->data;

    if (MgSeqModeGet() == 7) {
        work->timer = 0;
        CannonMotSet(work, 0, 4.0f, HU3D_MOTATTR_LOOP | HU3D_ATTR_DISPOFF);
        fn_1_20C(obj, fn_1_9AF4);
        return;
    }
}

void fn_1_9AF4(OMOBJ *obj)
{
    M643_CANNON *work = obj->data;

    if (work->timer++ >= 60 || MgSeqModeGet() == 8) {
        if (lbl_1_bss_148 == work->side) {
            HuVecF pos = lbl_1_data_B8;
            pos.x += 100.0f;
            pos.z = 0.0f;
            Hu3DModelPosSetV(work->obj->mdlId[0], &pos);
            Hu3DModelRotSet(work->obj->mdlId[0], 0.0f, 0.0f, 0.0f);
            Hu3DModelPosSetV(work->cloudMdlId, &pos);
            Hu3DModelAttrSet(work->cloudMdlId, HU3D_ATTR_DISPOFF);
            Hu3DModelAttrSet(work->mdlId, HU3D_ATTR_DISPOFF);
            Hu3DModelAttrSet(work->baseMdlId, HU3D_ATTR_DISPOFF);
            Hu3DModelAttrSet(work->killerMdlId, HU3D_ATTR_DISPOFF);
            Hu3DModelAttrSet(work->obj->mdlId[1], HU3D_ATTR_DISPOFF);
            Hu3DModelShadowSet(work->obj->mdlId[0]);
        }
        Hu3DModelAttrSet(work->cursorMdlId, HU3D_ATTR_DISPOFF);
        fn_1_20C(obj, fn_1_9C74);
        return;
    }
}

void fn_1_9C74(OMOBJ *obj)
{
    M643_CANNON *work = obj->data;

    if (MgSeqModeGet() == 8) {
        if (lbl_1_bss_148 == work->side) {
            CannonMotSet(work, 5, 0.0f, 0);
        } else {
            CannonMotSet(work, 6, 0.0f, 0);
        }
        fn_1_20C(obj, NULL);
        return;
    }
}

void fn_1_9D7C(HU3D_MODEL *modelP, HU3D_PARTICLE *particleP, Mtx mtx)
{
    HU3D_PARTICLE_DATA *data = particleP->data;
    s32 i;
    s32 alpha;

    for (i = 0; i < particleP->maxCnt; i++, data++) {
        if (data->time == 0) {
            data->time++;
            data->vel.x = 10.0 * sin(M_PI / 4 * i);
            data->vel.y = 10.0 * -cos(M_PI / 4 * i);
            data->vel.z = 0.0f;
            data->accel.y = 0.0f;
            data->color.r = 255;
            data->color.g = 255;
            data->color.b = 0;
            data->color.a = 255;
            data->scale = 16.0f;
        }
        if (data->time == 1) {
            data->vel.y += data->accel.y;
            data->accel.y -= 0.05f;
            fn_1_460(&data->pos, &data->pos, &data->vel);
            alpha = data->color.a - 10;
            if (alpha < 0) {
                alpha = 0;
                data->scale = 0.0f;
                data->time = -1;
            }
            data->color.a = alpha;
        }
    }
}

void fn_1_9F60(HU3D_MODEL *modelP, HU3D_PARTICLE *particleP, Mtx mtx)
{
    HU3D_PARTICLE_DATA *data = particleP->data;
    s32 i;
    s32 alpha;

    for (i = 0; i < particleP->maxCnt; i++, data++) {
        if (data->time == 0) {
            data->time++;
            data->vel.x = 2.0f * frandf() - 1.0f;
            data->vel.y = 2.0f * frandf();
            data->vel.z = 2.0f * frandf() - 1.0f;
            data->color.r = 192;
            data->color.g = 128;
            data->color.b = 128;
            data->color.a = 127;
            data->scale = 128.0f;
        }
        if (data->time == 1) {
            data->color.r -= 15;
            if (data->color.r < 64) {
                data->color.r = 64;
            }
            data->color.g -= 10;
            if (data->color.g < 64) {
                data->color.g = 64;
            }
            data->color.b -= 10;
            if (data->color.b < 64) {
                data->color.b = 64;
            }
            fn_1_460(&data->pos, &data->pos, &data->vel);
            data->scale *= 1.01f;
            alpha = data->color.a - 2;
            if (alpha < 0) {
                alpha = 0;
                data->scale = 0.0f;
                data->time = -1;
            }
            data->color.a = alpha;
        }
    }
}

void fn_1_A138(OMOBJ *obj)
{
    M643_SHOT *work = obj->data;
    HU3D_PARTICLE *smokeP;
    HU3D_PARTICLE *sparkP;
    HU3D_PARTICLE_DATA *smokeData;
    HU3D_PARTICLE_DATA *sparkData;
    s32 i;
    s32 j;

    work->state = 0;
    work->mdlId = Hu3DModelCreateData(DATANUM(DATA_m643, 0x07));
    Hu3DModelCameraSet(work->mdlId, lbl_1_rodata_60[work->side]);
    Hu3DModelLayerSet(work->mdlId, 6);
    Hu3DModelAttrSet(work->mdlId, HU3D_ATTR_DISPOFF);
    work->smokeMdlId = Hu3DParticleCreate(HuSprAnimRead(HuDataReadNum(DATANUM(DATA_effect, 0x02), HU_MEMNUM_OVL)), 96);
    Hu3DModelCameraSet(work->smokeMdlId, lbl_1_rodata_60[work->side]);
    Hu3DModelLayerSet(work->smokeMdlId, 7);
    smokeP = Hu3DData[work->smokeMdlId].hookData;
    Hu3DParticleBlendModeSet(work->smokeMdlId, 0);
    Hu3DParticleHookSet(work->smokeMdlId, fn_1_9F60);
    Hu3DModelPosSet(work->smokeMdlId, 0.0f, 0.0f, 0.0f);
    smokeData = smokeP->data;
    for (i = 0; i < smokeP->maxCnt; i++, smokeData++) {
        smokeData->time = -1;
        smokeData->scale = 0.0f;
    }
    work->sparkMdlId = Hu3DParticleCreate(HuSprAnimRead(HuDataReadNum(DATANUM(DATA_effect, 0x00), HU_MEMNUM_OVL)), 8);
    sparkP = Hu3DData[work->sparkMdlId].hookData;
    Hu3DParticleBlendModeSet(work->sparkMdlId, 1);
    Hu3DParticleHookSet(work->sparkMdlId, fn_1_9D7C);
    Hu3DModelPosSet(work->sparkMdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(work->sparkMdlId, lbl_1_rodata_60[work->side]);
    Hu3DModelLayerSet(work->sparkMdlId, 7);
    Hu3DModelAttrSet(work->sparkMdlId, 0x400000);
    sparkData = sparkP->data;
    for (j = 0; j < sparkP->maxCnt; j++, sparkData++) {
        sparkData->time = -1;
        sparkData->scale = 0.0f;
    }
    work->hitMdlId = Hu3DModelCreateData(DATANUM(DATA_m643, 0x27));
    Hu3DModelCameraSet(work->hitMdlId, lbl_1_rodata_60[work->side]);
    Hu3DModelLayerSet(work->hitMdlId, 7);
    Hu3DModelAttrSet(work->hitMdlId, HU3D_ATTR_DISPOFF);
    work->hitMotId = Hu3DJointMotionData(work->hitMdlId, DATANUM(DATA_m643, 0x28));
    Hu3DMotionSet(work->hitMdlId, work->hitMotId);
    fn_1_20C(obj, fn_1_A444);
}

void fn_1_A444(OMOBJ *obj)
{
    M643_SHOT *work = obj->data;
    HuVecF down = { 0.0f, 0.0f, -1.0f };
    HuVecF up = { 0.0f, 1.0f, 0.0f };
    HuVecF from;
    HuVecF to;
    float dist;
    float dot;

    if (work->state == 1) {
        from = work->cannon->muzzlePos;
        to = work->cannon->targetPos;
        fn_1_498(&work->dir, &to, &from);
        dist = fn_1_4D0(&work->dir, &work->dir);
        work->speed = 25.0f;
        work->time = 0.0f;
        work->from = from;
        work->pos = from;
        work->to = to;
        fn_1_498(&work->fromVel, &work->to, &work->from);
        fn_1_4D0(&work->fromVel, &work->fromVel);
        dot = fn_1_3F8(&work->fromVel, &down);
        fn_1_6B0(&work->fromVel, &work->fromVel, 3.0f * dist * dot);
        fn_1_298(&work->toVel, 0.0f, 0.0f, 3.0f * -dist * (1.0f - dot));
        Hu3DModelPosSetV(work->mdlId, &work->pos);
        Hu3DModelAttrReset(work->mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelRotSet(work->mdlId, 180.0f * work->cannon->rotX / M_PI, 180.0f * work->cannon->rotY / M_PI, 0.0f);
        work->maxTime = dist / work->speed / 60.0f;
        work->dist = dist;
        fn_1_20C(obj, fn_1_A6F0);
        return;
    }
}

/* Breaks a block for a side; returns nonzero when it was already broken */
static inline u32 BlockBreak(s16 side, s16 blockNo)
{
    M643_STAGE *stage = StageGet(side);
    u32 mask;
    u32 brokenF = 0;

    Hu3DModelAttrReset(stage->blockMdlId[blockNo], HU3D_ATTR_DISPOFF);
    mask = MgActorColMapMaskGet(blockNo + 1);
    brokenF = mask & lbl_1_rodata_110[stage->side];
    mask |= lbl_1_rodata_110[stage->side];
    MgActorColMapMaskSet(blockNo + 1, mask);
    lbl_1_bss_C[stage->side][blockNo] = 1;
    CameraGet(stage->side)->shakeTimer = 5;
    omVibrate(RunnerGet(stage->side)->playerNo, 20, 7, 3);
    return brokenF;
}

static inline void ParticleEmit(HU3D_MODELID mdlId, HuVecF pos, s32 num)
{
    s32 cnt = 0;
    HU3D_PARTICLE *particleP = Hu3DData[mdlId].hookData;
    HU3D_PARTICLE_DATA *data = particleP->data;
    s32 i;

    for (i = 0; i < particleP->maxCnt; i++, data++) {
        if (data->time < 0) {
            data->time = 0;
            data->pos = pos;
            cnt++;
            if (cnt >= num) {
                break;
            }
        }
    }
}

void fn_1_A6F0(OMOBJ *obj)
{
    M643_SHOT *work = obj->data;
    Mtx mtx;
    HuVecF temp;
    HuVecF oldPos = work->pos;
    HuVecF newPos;
    float t;

    work->time += 1.0f / 60.0f;
    t = work->time / work->maxTime;
    if (t > 1.0f) {
        t = 1.0f;
    }
    fn_1_6B0(&newPos, &work->from, 1.0f + (t * (2.0f * t * t) - 3.0f * t * t));
    fn_1_6B0(&temp, &work->to, t * (-2.0f * t * t) + 3.0f * t * t);
    fn_1_460(&newPos, &newPos, &temp);
    fn_1_6B0(&temp, &work->fromVel, t + (t * (t * t) - 2.0f * t * t));
    fn_1_460(&newPos, &newPos, &temp);
    fn_1_6B0(&temp, &work->toVel, t * (t * t) - t * t);
    fn_1_460(&newPos, &newPos, &temp);
    work->pos = newPos;
    Hu3DModelPosSetV(work->mdlId, &work->pos);
    {
        HuVecF up = { 0.0f, -1.0f, 0.0f };
        fn_1_77C(mtx, &oldPos, &newPos, &up);
        fn_1_E74(&work->rot, mtx);
        Hu3DModelRotSet(work->mdlId, 180.0f * work->rot.x / M_PI, 180.0f * work->rot.y / M_PI, 180.0f * work->rot.z / M_PI);
    }
    {
        s32 cnt = 0;
        HU3D_PARTICLE *particleP = Hu3DData[work->smokeMdlId].hookData;
        HU3D_PARTICLE_DATA *data = particleP->data;
        HuVecF pos = work->pos;
        HuVecF ofs;
        s32 i;

        fn_1_498(&ofs, &oldPos, &newPos);
        fn_1_4D0(&ofs, &ofs);
        fn_1_6B0(&ofs, &ofs, 150.0f);
        fn_1_460(&pos, &pos, &ofs);
        for (i = 0; i < particleP->maxCnt; i++, data++) {
            if (data->time < 0) {
                data->time = 0;
                data->pos = pos;
                cnt++;
                if (cnt >= 2) {
                    break;
                }
            }
        }
    }
    if (work->time > work->maxTime - 4.0f / 60.0f && (MgActorColMapMaskGet(work->targetNo + 1) & lbl_1_rodata_110[work->side])) {
        work->vel.x = 10.0f * frandf() - 5.0f;
        work->vel.y = 10.0f * frandf();
        work->vel.z = 10.0f;
        work->rotVel.x = M_PI / 360 * (10.0f * frandf() - 5.0f);
        work->rotVel.y = M_PI / 360 * (10.0f * frandf() - 5.0f);
        work->rotVel.z = M_PI / 360 * (10.0f * frandf() - 5.0f);
        {
            s32 cnt = 0;
            HU3D_PARTICLE *particleP = Hu3DData[work->sparkMdlId].hookData;
            HU3D_PARTICLE_DATA *data = particleP->data;
            HuVecF pos = work->pos;
            s32 i;

            for (i = 0; i < particleP->maxCnt; i++, data++) {
                if (data->time < 0) {
                    data->time = 0;
                    data->pos = pos;
                    cnt++;
                    if (cnt >= 8) {
                        break;
                    }
                }
            }
        }
        SidePanPlay(work->side, &work->pos, 0x7A8, 0x7A9);
        fn_1_20C(obj, fn_1_AFF8);
        return;
    }
    if (work->time > work->maxTime) {
        if (BlockBreak(work->side, work->targetNo) == 0) {
            Hu3DMotionSet(work->hitMdlId, work->hitMotId);
            Hu3DModelAttrReset(work->hitMdlId, HU3D_ATTR_DISPOFF);
            Hu3DModelPosSetV(work->hitMdlId, &work->pos);
            SidePanPlay(work->side, &work->pos, 0x7A1, 0x7A2);
        }
        Hu3DModelAttrSet(work->mdlId, HU3D_ATTR_DISPOFF);
        work->state = 0;
        fn_1_20C(obj, fn_1_A444);
        return;
    }
}

void fn_1_AFF8(OMOBJ *obj)
{
    M643_SHOT *work = obj->data;

    fn_1_460(&work->pos, &work->pos, &work->vel);
    work->vel.y -= 0.5f;
    fn_1_460(&work->rot, &work->rot, &work->rotVel);
    Hu3DModelPosSetV(work->mdlId, &work->pos);
    Hu3DModelRotSet(work->mdlId, 180.0f * work->rot.x / M_PI, 180.0f * work->rot.y / M_PI, 180.0f * work->rot.z / M_PI);
    if (work->pos.y < -1000.0f) {
        Hu3DModelAttrSet(work->mdlId, HU3D_ATTR_DISPOFF);
        work->state = 0;
        fn_1_20C(obj, fn_1_A444);
        return;
    }
}

void fn_1_B130(OMOBJ *obj)
{
    M643_CARRIER *work = obj->data;

    work->state = 0;
    work->mdlId = Hu3DModelCreateData(DATANUM(DATA_m643, 0x23));
    work->motId = Hu3DJointMotionData(work->mdlId, DATANUM(DATA_m643, 0x24));
    Hu3DModelCameraSet(work->mdlId, lbl_1_rodata_60[work->side]);
    Hu3DModelLayerSet(work->mdlId, 6);
    Hu3DModelAttrSet(work->mdlId, HU3D_ATTR_DISPOFF);
    Hu3DMotionSet(work->mdlId, work->motId);
    Hu3DModelAttrSet(work->mdlId, HU3D_MOTATTR_LOOP | HU3D_ATTR_DISPOFF);
    work->carryF = 0;
    fn_1_20C(obj, fn_1_B21C);
}

void fn_1_B21C(OMOBJ *obj)
{
    M643_CARRIER *work = obj->data;
    HuVecF camPos;
    HuVecF camTarget;
    HuVecF camUp;
    HuVecF runnerPos;
    HuVecF dir;
    float dist;

    Hu3DCameraPosGet(lbl_1_rodata_60[work->side], &camPos, &camUp, &camTarget);
    work->carryF = 0;
    if (MgSeqModeGet() == 6) {
        fn_1_20C(obj, NULL);
        return;
    }
    if (work->state == 1) {
        MgActorPosGet(work->runner->player->actor, &runnerPos);
        work->from.x = 300.0f + camPos.x;
        work->from.y = 100.0f + camPos.y;
        work->from.z = camPos.z;
        work->pos = work->from;
        work->to.x = runnerPos.x;
        work->to.y = -500.0f;
        work->to.z = 100.0f;
        fn_1_498(&dir, &work->to, &work->from);
        work->time = 0.0f;
        dist = fn_1_4D0(&dir, &dir);
        work->maxTime = dist / 20.0f / 60.0f;
        fn_1_6B0(&work->fromVel, &dir, 3.5f * dist);
        fn_1_298(&work->toVel, 0.0f, 3.5f * -dist, 0.0f);
        Hu3DModelAttrReset(work->mdlId, HU3D_ATTR_DISPOFF);
        fn_1_20C(obj, fn_1_B408);
        return;
    }
}

void fn_1_B408(OMOBJ *obj)
{
    M643_CARRIER *work = obj->data;
    Mtx mtx;
    HuVecF temp;
    HuVecF oldPos = work->pos;
    HuVecF newPos;
    float t;

    work->carryF = 0;
    work->time += 1.0f / 60.0f;
    t = work->time / work->maxTime;
    if (t > 1.0f) {
        t = 1.0f;
    }
    fn_1_6B0(&newPos, &work->from, 1.0f + (t * (2.0f * t * t) - 3.0f * t * t));
    fn_1_6B0(&temp, &work->to, t * (-2.0f * t * t) + 3.0f * t * t);
    fn_1_460(&newPos, &newPos, &temp);
    fn_1_6B0(&temp, &work->fromVel, t + (t * (t * t) - 2.0f * t * t));
    fn_1_460(&newPos, &newPos, &temp);
    fn_1_6B0(&temp, &work->toVel, t * (t * t) - t * t);
    fn_1_460(&newPos, &newPos, &temp);
    work->pos = newPos;
    Hu3DModelPosSetV(work->mdlId, &work->pos);
    if (work->time < 0.5f * work->maxTime) {
        HuVecF up = { 0.0f, -1.0f, 0.0f };
        fn_1_77C(mtx, &oldPos, &newPos, &up);
        fn_1_E74(&work->rot, mtx);
        Hu3DModelRotSet(work->mdlId, 180.0f * work->rot.x / M_PI, 180.0f * work->rot.y / M_PI, 180.0f * work->rot.z / M_PI);
    } else {
        work->rot.x += -work->rot.x / 10.0f;
        work->rot.y += -work->rot.y / 10.0f;
        work->rot.z += -work->rot.z / 10.0f;
        Hu3DModelRotSet(work->mdlId, 180.0f * work->rot.x / M_PI, 180.0f * work->rot.y / M_PI, 180.0f * work->rot.z / M_PI);
    }
    if (work->time >= work->maxTime) {
        HuVecF rot = { 0.0f, 0.0f, 0.0f };
        fn_1_20C(obj, fn_1_B7F0);
        return;
    }
}

void fn_1_B7F0(OMOBJ *obj)
{
    M643_CARRIER *work = obj->data;
    HuVecF hookPos;

    work->carryF = 1;
    if (MgSeqModeGet() == 6) {
        fn_1_20C(obj, NULL);
        return;
    }
    Hu3DModelObjPosGet(work->mdlId, "g008m5_000-itemhook_S", &hookPos);
    work->pos.y += 20.0f;
    Hu3DModelPosSetV(work->mdlId, &work->pos);
    hookPos.y += 20.0f;
    hookPos.y -= 300.0f;
    work->runner->pos = hookPos;
    Hu3DModelPosSetV(work->runner->player->actor->mdlId, &hookPos);
    MgActorPosSetRaw(work->runner->player->actor, &hookPos);
    if (work->pos.y > 200.0f + lbl_1_data_C4[lbl_1_bss_8][work->runner->blockNo].y) {
        fn_1_20C(obj, fn_1_B95C);
        return;
    }
}

void fn_1_B95C(OMOBJ *obj)
{
    M643_CARRIER *work = obj->data;
    HuVecF targetPos = lbl_1_data_C4[lbl_1_bss_8][work->runner->blockNo];
    HuVecF vel;
    HuVecF hookPos;

    targetPos.z = -20.0f;
    work->carryF = 1;
    Hu3DModelObjPosGet(work->mdlId, "g008m5_000-itemhook_S", &hookPos);
    if (MgSeqModeGet() == 6) {
        fn_1_20C(obj, NULL);
        return;
    }
    vel.x = (targetPos.x - work->pos.x) / 20.0f;
    vel.y = 0.0f;
    vel.z = (targetPos.z - work->pos.z) / 20.0f;
    fn_1_460(&work->pos, &work->pos, &vel);
    fn_1_460(&hookPos, &hookPos, &vel);
    Hu3DModelPosSetV(work->mdlId, &work->pos);
    hookPos.y -= 300.0f;
    work->runner->pos = hookPos;
    Hu3DModelPosSetV(work->runner->player->actor->mdlId, &hookPos);
    MgActorPosSetRaw(work->runner->player->actor, &hookPos);
    if (fabsf(work->pos.x - targetPos.x) < 10.0f && fabsf(work->pos.z - targetPos.z) < 10.0f) {
        work->runner->state = 0;
        work->runner->player->actor->velY = 0.0f;
        fn_1_20C(obj, fn_1_BC10);
        return;
    }
}

void fn_1_BC10(OMOBJ *obj)
{
    M643_CARRIER *work = obj->data;

    work->pos.y += 20.0f;
    Hu3DModelPosSetV(work->mdlId, &work->pos);
    if (work->pos.y > 1000.0f) {
        Hu3DModelAttrReset(work->mdlId, HU3D_ATTR_DISPOFF);
        work->state = 0;
        work->carryF = 0;
        fn_1_20C(obj, fn_1_B21C);
        return;
    }
}

static inline float JumpVelGet(MGPLAYER *playerP)
{
    if (playerP->actor->gravity != 0.0f) {
        return playerP->actor->gravity + playerP->actor->gravity * ((-1.0f + sqrtf(1.0f + 8.0f * (30000.0f / playerP->actor->gravity))) * 0.5f);
    } else {
        return 0.0f;
    }
}

/* The farthest unbroken block a computer runner can jump to (0: none) */
static inline s32 RunnerComBlockGet(M643_RUNNER *work, s16 comDif)
{
    HuVecF from;
    HuVecF to;
    HuVecF dir;
    s32 i;
    float max = 380.0f + lbl_1_rodata_148[comDif] * frandf();

    for (i = 38; i >= work->blockNo + 1; i--) {
        if (lbl_1_bss_C[work->side][i] != 0) {
            from = lbl_1_data_C4[lbl_1_bss_8][work->blockNo];
            to = lbl_1_data_C4[lbl_1_bss_8][i];
            fn_1_498(&dir, &to, &from);
            if (dir.y < 0.0f) {
                dir.x *= 0.8f;
                dir.y *= 0.6f;
            }
            if (dir.y > 0.0f) {
                dir.y *= 1.25f;
            }
            if (fn_1_2A8(&dir) <= max) {
                return i;
            }
        }
    }
    return 0;
}

s32 fn_1_BCB0(M643_RUNNER *work)
{
    s16 comDif = GwPlayerConf[work->playerNo].comDif;
    s32 airF = MgPlayerModeAttrCheck(work->player, MGPLAYER_MODEATTR_AIR) ? 1 : 0;
    u32 colMesh;
    s32 blockNo;

    work->comTimer++;
    if (MgActorColMeshGet(work->player->actor, &colMesh) && !airF
        && (work->blockNo == 38 || work->blockNo == 37 || work->blockNo == 36 || work->blockNo == 35)) {
        MgPlayerComStkOn(work->player);
        MgActorVelYSet(work->player->actor, JumpVelGet(work->player));
        return 1;
    }
    if (work->comWait != 0) {
        work->comWait--;
    }
    if (MgActorColMeshGet(work->player->actor, &colMesh) && !airF) {
        blockNo = 0;
        if (work->comTimer % 10 == 0) {
            blockNo = RunnerComBlockGet(work, comDif);
        }
        if (blockNo != 0) {
            work->comBlockNo = blockNo;
            if (work->comOldBlockNo != work->comBlockNo) {
                work->comOldBlockNo = work->comBlockNo;
                if (work->comWait == 0) {
                    work->comWait = lbl_1_rodata_178[comDif];
                }
            }
            if (work->comWait == 0) {
                MgPlayerComStkOn(work->player);
                MgActorVelYSet(work->player->actor, JumpVelGet(work->player));
            }
        } else {
            HuVecF blockPos;
            HuVecF pos;
            blockPos = lbl_1_data_C4[lbl_1_bss_8][work->blockNo];
            blockPos.x += lbl_1_rodata_158[comDif];
            MgActorPosGet(work->player->actor, &pos);
            if (blockPos.x > pos.x) {
                HuVecF dir;
                HuVecF vel;
                float dist;
                float speed;
                fn_1_498(&dir, &blockPos, &pos);
                dist = fn_1_2A8(&dir);
                speed = (dist < 3.0f) ? dist : 3.0f;
                fn_1_298(&vel, 0.0f, 0.0f, speed);
                MgActorRotYSet(work->player->actor, 90.0f);
                MgActorPushSet(work->player->actor, &vel);
            }
        }
    }
    if (airF && work->comBlockNo != 0 && work->comBlockNo != work->blockNo) {
        HuVecF pos;
        float speed;
        pos = lbl_1_data_C4[lbl_1_bss_8][work->comBlockNo];
        pos.z = 100.0f;
        speed = 7.5f - lbl_1_rodata_168[comDif] * (1.5f * frandf());
        if (MgPlayerVecChase(work->player, &pos, speed, 5.0f)) {
            work->comBlockNo = 0;
        }
    }
    return 0;
}

/* The farthest broken block the runner could jump to (0: none) */
static inline s32 CannonComBlockGet(M643_CANNON *work)
{
    M643_RUNNER *runner = RunnerGet(work->side);
    s16 blockNo = runner->blockNo;
    HuVecF dir;
    HuVecF to;
    HuVecF from;
    s32 i;

    for (i = 38; i >= blockNo + 1; i--) {
        if (lbl_1_bss_C[work->side][i] == 0) {
            from = lbl_1_data_C4[lbl_1_bss_8][blockNo];
            to = lbl_1_data_C4[lbl_1_bss_8][i];
            fn_1_498(&dir, &to, &from);
            if (dir.y < 0.0f) {
                dir.x *= 0.8f;
                dir.y *= 0.6f;
            }
            if (dir.y > 0.0f) {
                dir.y *= 1.25f;
            }
            if (fn_1_2A8(&dir) <= 380.0f) {
                return i;
            }
        }
    }
    return 0;
}

s32 fn_1_C5B0(M643_CANNON *work)
{
    M643_RUNNER *runner = RunnerGet(work->side);
    s16 comDif = GwPlayerConf[work->playerNo].comDif;
    s32 fireF = 0;
    HuVecF camUp;
    HuVecF camTarget;
    HuVecF camPos;
    s16 max;
    s16 min;
    float rate;

    Hu3DCameraPosGet(lbl_1_rodata_60[work->side], &camPos, &camUp, &camTarget);
    for (max = 0; max < 38; max++) {
        if (lbl_1_data_C4[lbl_1_bss_8][max].x > 300.0f + camPos.x) {
            break;
        }
    }
    for (min = 38; min > 0; min--) {
        if (lbl_1_data_C4[lbl_1_bss_8][min].x < camPos.x - 1000.0f) {
            break;
        }
    }
    if (work->comTargetNo == 0 || work->comRunnerBlockNo != runner->blockNo) {
        work->comRunnerBlockNo = runner->blockNo;
        work->comTargetNo = CannonComBlockGet(work);
        if (100.0f * frandf() > lbl_1_rodata_118[comDif]) {
            work->comTargetNo = work->comTargetNo + rand8() % 3 - 1;
        }
        if (work->comTargetNo < 0) {
            work->comTargetNo = 0;
        }
        if (work->comTargetNo > 38) {
            work->comTargetNo = 38;
        }
    }
    work->timer++;
    if (work->timer % 10 == 0) {
        rate = 100.0f * frandf();
        if (rate < lbl_1_rodata_128[comDif]) {
            if (work->targetNo < work->comTargetNo) {
                work->targetNo++;
            }
            if (work->targetNo > work->comTargetNo) {
                work->targetNo--;
            }
        } else {
            work->targetNo = work->targetNo + rand8() % 3 - 1;
        }
    }
    if (work->targetNo < min) {
        work->targetNo = min;
    }
    if (work->targetNo > max) {
        work->targetNo = max;
    }
    if (work->fireWait == 0 && work->comWait != 0) {
        work->comWait--;
    }
    if (work->fireWait == 0 && work->comWait == 0 && work->comTargetNo != 0
        && (work->targetNo == work->comTargetNo || 100.0f * frandf() > lbl_1_rodata_128[comDif])) {
        work->comTargetNo = 0;
        fn_1_72E0(work);
        fireF = 1;
        if (lbl_1_rodata_138[comDif] == 0) {
            work->comWait = 0;
        } else {
            work->comWait = rand8() % lbl_1_rodata_138[comDif];
        }
    }
    fn_1_7554(work);
    return fireF;
}
/* @@END@@ */
/* Stubs of the vector and object helpers (part 1), for scoring only */
void *fn_1_16C(int prio, u32 size, OMOBJ_FUNC func) { return NULL; }
void fn_1_20C(OMOBJ *obj, OMOBJ_FUNC func) { }
float fn_1_214(float x) { return x; }
void fn_1_298(HuVecF *vec, float x, float y, float z) { }
float fn_1_2A8(HuVecF *vec) { return 0.0f; }
float fn_1_3F8(HuVecF *a, HuVecF *b) { return 0.0f; }
void fn_1_460(HuVecF *out, HuVecF *a, HuVecF *b) { }
void fn_1_498(HuVecF *out, HuVecF *a, HuVecF *b) { }
float fn_1_4D0(HuVecF *out, HuVecF *in) { return 0.0f; }
void fn_1_6B0(HuVecF *out, HuVecF *in, float scale) { }
BOOL fn_1_77C(Mtx out, HuVecF *from, HuVecF *to, HuVecF *up) { return 0; }
BOOL fn_1_E74(HuVecF *rot, Mtx mtx) { return 0; }
