/* @@HEAD@@ */
/* Retail keeps include/math.h out of this file: its .rodata has no sqrtf statics, and the
   0.5 and 3.0 of sqrtf are pooled with the file's own constants (.rodata 0x2F0). */
#define _MATH_H
#include "REL/m643DLL/m643.h"
#include "string.h"

#define M_PI 3.141592653589793

double cos(double x);
double sin(double x);
double tan(double x);
double acos(double x);
double atan2(double y, double x);
double fmod(double x, double y);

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

static inline float tanf(float x)
{
    return (float)tan((double)x);
}

static inline float fmodf(float x, float m)
{
    return (float)fmod((double)x, (double)m);
}

#include "datadir_enum.h"

/* .bss comes out in reverse definition order */
M643_PLAYER *lbl_1_bss_174[2];
M643_GUNNER *lbl_1_bss_16C[2];
void *lbl_1_bss_15C[4];
M643_CAMERA *lbl_1_bss_154[2];
M643_BLOCK *lbl_1_bss_14C[2];
s16 lbl_1_bss_148;
s32 lbl_1_bss_144;
s32 lbl_1_bss_C[2][M643_BLOCK_MAX];
s32 lbl_1_bss_8;

unsigned int lbl_1_data_28[2][5] = {
    { DATANUM(DATA_m643, 0x0D), DATANUM(DATA_m643, 0x00), DATANUM(DATA_m643, 0x02), DATANUM(DATA_m643, 0x15), DATANUM(DATA_m643, 0x04) },
    { DATANUM(DATA_m643, 0x0E), DATANUM(DATA_m643, 0x01), DATANUM(DATA_m643, 0x03), DATANUM(DATA_m643, 0x16), DATANUM(DATA_m643, 0x04) },
};

unsigned int lbl_1_data_50[2][2] = {
    { DATANUM(DATA_m643, 0x11), DATANUM(DATA_m643, 0x12) },
    { DATANUM(DATA_m643, 0x13), DATANUM(DATA_m643, 0x14) },
};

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

unsigned int lbl_1_data_94[2] = { DATANUM(DATA_m643, 0x1A), DATANUM(DATA_m643, 0x1B) };
unsigned int lbl_1_data_9C[2] = { DATANUM(DATA_m643, 0x1C), DATANUM(DATA_m643, 0x1D) };
unsigned int lbl_1_data_A4[2] = { DATANUM(DATA_m643, 0x09), DATANUM(DATA_m643, 0x0A) };

/* Start and goal of the runners */
HuVecF lbl_1_data_AC = { -2060.0f, 200.9037f, 0.0f };
HuVecF lbl_1_data_B8 = { 2160.0f, 200.9037f, 100.0f };

/* The four block layouts */
HuVecF lbl_1_data_C4[4][M643_BLOCK_MAX] = {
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

/* m643.c (.rodata 0x60-) */
const s32 lbl_1_rodata_60[2] = { 1, 2 };

/* Camera viewports and scissors: [team][start, play] */
const float lbl_1_rodata_68[2][2][4] = {
    { { 0.0f, 0.0f, 640.0f, 480.0f }, { 0.0f, -20.0f, 640.0f, 280.0f } },
    { { 0.0f, 440.0f, 640.0f, 80.0f }, { 0.0f, 170.0f, 640.0f, 310.0f } },
};
const float lbl_1_rodata_A8[2][2][4] = {
    { { 0.0f, 0.0f, 640.0f, 478.0f }, { 0.0f, 0.0f, 640.0f, 238.0f } },
    { { 0.0f, 482.0f, 640.0f, 238.0f }, { 0.0f, 242.0f, 640.0f, 238.0f } },
};
const float lbl_1_rodata_E8[2][2] = {
    { 1.3333334f, 2.6666667f },
    { 2.6666667f, 2.6666667f },
};
const float lbl_1_rodata_F8[2][2] = {
    { 900.0f, 530.0f },
    { 530.0f, 570.0f },
};
const s32 lbl_1_rodata_108[2] = { DATANUM(DATA_m643, 0x29), DATANUM(DATA_m643, 0x2A) };
const s32 lbl_1_rodata_110[2] = { 2, 4 };
/* By computer player level */
const float lbl_1_rodata_118[4] = { 20.0f, 50.0f, 70.0f, 85.0f };
const float lbl_1_rodata_128[4] = { 40.0f, 60.0f, 75.0f, 90.0f };
const s32 lbl_1_rodata_138[4] = { 60, 50, 40, 30 };
const float lbl_1_rodata_148[4] = { 100.0f, 50.0f, 30.0f, 0.0f };
const float lbl_1_rodata_158[4] = { 0.0f, 10.0f, 20.0f, 40.0f };
const float lbl_1_rodata_168[4] = { 1.0f, 0.5f, 0.2f, 0.0f };
const s16 lbl_1_rodata_178[4] = { 60, 40, 2, 2 };

/* @@PART1@@ */
/* m643.c (0x1640-) */
M643_PLAYER *fn_1_1640(s16 no)
{
    return lbl_1_bss_174[no];
}

M643_GUNNER *fn_1_165C(s16 no)
{
    return lbl_1_bss_16C[no];
}

M643_BLOCK *fn_1_1678(s16 no)
{
    return lbl_1_bss_14C[no];
}

M643_CAMERA *fn_1_1694(s16 no)
{
    return lbl_1_bss_154[no];
}

void fn_1_16B0(s32 *team)
{
    s32 grpPlayer[4] = { -1, -1, -1, -1 };
    s32 i;

    for (i = 0; i < 4; i++) {
        grpPlayer[GwPlayerConf[i].grpNo] = i;
    }
    if (grpPlayer[0] == -1 || grpPlayer[1] == -1 || grpPlayer[2] == -1 || grpPlayer[3] == -1) {
        for (i = 0; i < 4; i++) {
            team[i] = i;
        }
    } else {
        for (i = 0; i < 4; i++) {
            team[i] = GwPlayerConf[i].grpNo;
        }
    }
}

void fn_1_17A0(OMOBJ *obj)
{
    M643_WORK *work;
    s32 i;
    s16 no;
    s16 lightNo;
    s16 night;
    s32 team[4];

    work = obj->data;
    night = (GWMgTimeGet() == 0) ? 0 : 1;
    work->streamNo = -1;
    work->seNo = -1;
    lbl_1_bss_8 = rand8() % 4;
    lbl_1_bss_148 = -1;
    lbl_1_bss_144 = 0;
    fn_1_16B0(team);
    for (i = 0; i < M643_BLOCK_MAX; i++) {
        lbl_1_bss_C[0][i] = lbl_1_bss_C[1][i] = 0;
    }
    if (night == 0) {
        HuVecF dir = { -2000.0f, -500.0f, -3000.0f };
        fn_1_4D0(&dir, &dir);
        lightNo = Hu3DGLightCreate(2000.0f, 500.0f, 3000.0f, dir.x, dir.y, dir.z, 192, 192, 192);
        Hu3DGLightStaticSet(lightNo, TRUE);
        Hu3DGLightInfinitytSet(lightNo);
    } else {
        HuVecF dir;
        fn_1_298(&dir, 0.0f, -1000.0f, -3000.0f);
        fn_1_4D0(&dir, &dir);
        lightNo = Hu3DGLightCreate(0.0f, 1000.0f, 3000.0f, dir.x, dir.y, dir.z, 64, 64, 255);
        Hu3DGLightStaticSet(lightNo, TRUE);
        Hu3DGLightInfinitytSet(lightNo);
        fn_1_298(&dir, 0.0f, -3000.0f, 2000.0f);
        fn_1_4D0(&dir, &dir);
        lightNo = Hu3DGLightCreate(0.0f, 3000.0f, -2000.0f, dir.x, dir.y, dir.z, 255, 255, 255);
        Hu3DGLightStaticSet(lightNo, TRUE);
        Hu3DGLightInfinitytSet(lightNo);
    }
    if (night == 0) {
        HuVecF pos = { 1.0f, 3000.0f, 1.0f };
        HuVecF up = { 0.0f, 1.0f, 0.0f };
        HuVecF target = { 0.0f, 0.0f, 0.0f };
        fn_1_4D0(&up, &up);
        Hu3DShadowMultiCreate(60.0f, 1.0f, 60000.0f, 3);
        Hu3DShadowMultiColSet(0, 0, 0, 3);
        Hu3DShadowMultiPosSet(&pos, &up, &target, 3);
        Hu3DShadowMultiTPLvlSet(0.45f, 3);
    } else {
        HuVecF pos = { 1.0f, 1000.0f, -500.0f };
        HuVecF up = { 0.0f, 1000.0f, 0.0f };
        HuVecF target = { 0.0f, 0.0f, 0.0f };
        fn_1_4D0(&up, &up);
        Hu3DShadowMultiCreate(60.0f, 1.0f, 60000.0f, 3);
        Hu3DShadowMultiColSet(0, 0, 0, 3);
        Hu3DShadowMultiPosSet(&pos, &up, &target, 3);
        Hu3DShadowMultiTPLvlSet(0.45f, 3);
        Hu3DShadowSizeSet(64);
    }
    fn_1_16C(10, sizeof(M643_CAMERAMAN), fn_1_2D90);
    fn_1_16C(10, sizeof(M643_STAGE), fn_1_23C4);
    for (i = 0; i < 4; i++) {
        no = (team[i] < 2) ? 0 : 1;
        if (team[i] % 2 == 0) {
            lbl_1_bss_174[no] = fn_1_16C(30, sizeof(M643_PLAYER), fn_1_4AEC);
            lbl_1_bss_174[no]->no = (s16)i;
            lbl_1_bss_174[no]->team = no;
            lbl_1_bss_15C[i] = lbl_1_bss_174[no];
        } else {
            lbl_1_bss_16C[no] = fn_1_16C(30, sizeof(M643_GUNNER), fn_1_83C8);
            lbl_1_bss_16C[no]->no = (s16)i;
            lbl_1_bss_16C[no]->team = no;
            lbl_1_bss_15C[i] = lbl_1_bss_16C[no];
        }
    }
    CharEffectLayerSet(7);
    fn_1_20C(obj, fn_1_1EB0);
}

void fn_1_1EB0(OMOBJ *obj)
{
    M643_WORK *work = obj->data;

    if (MgSeqModeGet() == 2) {
        MgSeqModeChangeOff();
        work->timer = 0;
        fn_1_20C(obj, fn_1_1F10);
        return;
    }
}

void fn_1_1F10(OMOBJ *obj)
{
    M643_WORK *work = obj->data;

    if (work->seNo == -1 && MgSeqModeGet() == 2) {
        work->seNo = HuAudFXPlay(1959);
    }
    work->timer++;
    if (work->timer >= 290) {
        MgSeqModeNext();
        fn_1_20C(obj, fn_1_1F98);
        return;
    }
}

void fn_1_1F98(OMOBJ *obj)
{
    M643_WORK *work = obj->data;

    if (work->seNo != -1 && (GameMesStatGet(MgSeqGameMesIdGet()) & 1)) {
        HuAudFXFadeOut(work->seNo, 500);
        work->seNo = -1;
    }
    if (work->streamNo == -1 && (GameMesStatGet(MgSeqGameMesIdGet()) & 0x10)) {
        work->streamNo = HuAudSStreamPlay(82);
    }
    if (MgSeqModeGet() == 5) {
        fn_1_20C(obj, fn_1_2058);
        return;
    }
}

void fn_1_2058(OMOBJ *obj)
{
    M643_WORK *work = obj->data;

    if (lbl_1_bss_174[0]->goalF != 0 || lbl_1_bss_174[1]->goalF != 0) {
        if (lbl_1_bss_174[0]->goalF != 0 && lbl_1_bss_174[1]->goalF != 0) {
            lbl_1_bss_148 = rand8() % 2;
        } else {
            lbl_1_bss_148 = (lbl_1_bss_174[0]->goalF != 0) ? 0 : 1;
        }
        MgSeqModeSet(6);
        fn_1_20C(obj, fn_1_2168);
        return;
    }
}

void fn_1_2168(OMOBJ *obj)
{
    M643_WORK *work = obj->data;

    MgSeqModeChangeOn();
    fn_1_20C(obj, fn_1_21AC);
}

void fn_1_21AC(OMOBJ *obj)
{
    M643_WORK *work = obj->data;
    s32 winner[4] = { -1, -1, -1, -1 };
    s32 num = 0;
    s32 i;

    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_148 == ((M643_PLAYER *)lbl_1_bss_15C[i])->team) {
            winner[num] = ((M643_PLAYER *)lbl_1_bss_15C[i])->charNo;
            if (!_CheckFlag(FLAG_MG_PRACTICE)) {
                GwPlayer[i].mgCoinBonus = 10;
            }
            num++;
        }
    }
    MgSeqWinnerSet(winner[0], winner[1], winner[2], winner[3]);
    if (work->streamNo != -1) {
        HuAudSStreamFadeOut(work->streamNo, 100);
    }
    fn_1_20C(obj, fn_1_2300);
}

void fn_1_2300(OMOBJ *obj)
{
    M643_WORK *work = obj->data;

    if (MgSeqModeGet() == 7) {
        MgSeqModeChangeOff();
        fn_1_20C(obj, fn_1_2354);
        return;
    }
}

void fn_1_2354(OMOBJ *obj)
{
    M643_WORK *work = obj->data;

    if (lbl_1_bss_144 == 1 || lbl_1_bss_148 == -1) {
        MgSeqModeNext();
        MgSeqModeChangeOn();
        fn_1_20C(obj, NULL);
        return;
    }
}

void fn_1_23C4(OMOBJ *obj)
{
    M643_STAGE *work = obj->data;
    s16 night = (GWMgTimeGet() == 0) ? 0 : 1;
    HU3D_MODELID colMdlId[M643_BLOCK_MAX + 1];
    s32 i;

    work->obj = omAddObjEx(lbl_1_bss_0, 0x7FDA, 5, 0, -1, NULL);
    for (i = 0; i < 5; i++) {
        work->obj->mdlId[i] = Hu3DModelCreateData(lbl_1_data_28[night][i]);
    }
    Hu3DModelLayerSet(work->obj->mdlId[1], 1);
    Hu3DModelLayerSet(work->obj->mdlId[2], 1);
    Hu3DModelCameraSet(work->obj->mdlId[1], lbl_1_rodata_60[0]);
    Hu3DModelCameraSet(work->obj->mdlId[2], lbl_1_rodata_60[1]);
    if (night == 0) {
        Hu3DReflectMapSet(HuDataSelHeapReadNum(DATANUM(DATA_m643, 0x2C), HU_MEMNUM_OVL, HEAP_MODEL));
    } else {
        Hu3DReflectMapSet(HuDataSelHeapReadNum(DATANUM(DATA_m643, 0x2D), HU_MEMNUM_OVL, HEAP_MODEL));
    }
    Hu3DModelLightInfoSet(work->obj->mdlId[0], 1);
    Hu3DModelShadowMapSet(work->obj->mdlId[3]);
    for (i = 0; i < M643_BLOCK_MAX; i++) {
        HuVecF pos = lbl_1_data_C4[lbl_1_bss_8][i];
        work->colMdlId[i] = Hu3DModelCreateData(DATANUM(DATA_m643, 0x08));
        Hu3DModelPosSetV(work->colMdlId[i], &pos);
    }
    colMdlId[0] = work->obj->mdlId[4];
    for (i = 0; i < M643_BLOCK_MAX; i++) {
        colMdlId[i + 1] = work->colMdlId[i];
    }
    for (i = 0; i < M643_BLOCK_MAX + 1; i++) {
        Hu3DModelAttrSet(colMdlId[i], HU3D_ATTR_DISPOFF);
    }
    MgActorColMapInit(colMdlId, M643_BLOCK_MAX + 1, 128);
    MgActorColCylReset();
    for (i = 1; i < M643_BLOCK_MAX + 1; i++) {
        MgActorColMapMaskSet(i, 0);
    }
    for (i = 0; i < 2; i++) {
        lbl_1_bss_14C[i] = fn_1_16C(10, sizeof(M643_BLOCK), fn_1_2838);
        lbl_1_bss_14C[i]->no = i;
    }
    fn_1_20C(obj, fn_1_26F4);
}

void fn_1_26F4(OMOBJ *obj)
{
    M643_STAGE *work = obj->data;
}

s32 fn_1_2708(M643_BLOCK *work, s16 blockNo)
{
    u32 mask;
    s32 isSet = 0;

    Hu3DModelAttrReset(work->mdlId[blockNo], HU3D_ATTR_DISPOFF);
    mask = MgActorColMapMaskGet(blockNo + 1);
    isSet = mask & lbl_1_rodata_110[work->no];
    mask |= lbl_1_rodata_110[work->no];
    MgActorColMapMaskSet(blockNo + 1, mask);
    lbl_1_bss_C[work->no][blockNo] = 1;
    fn_1_1694(work->no)->shake = 5;
    omVibrate(fn_1_1640(work->no)->no, 20, 7, 3);
    return isSet;
}

void fn_1_2838(OMOBJ *obj)
{
    M643_BLOCK *work = obj->data;
    s16 night = (GWMgTimeGet() == 0) ? 0 : 1;
    s32 i;

    for (i = 0; i < M643_BLOCK_MAX; i++) {
        HuVecF pos = lbl_1_data_C4[lbl_1_bss_8][i];
        work->mdlId[i] = Hu3DModelCreateData(DATANUM(DATA_m643, 0x0C));
        Hu3DModelPosSetV(work->mdlId[i], &pos);
        Hu3DModelCameraSet(work->mdlId[i], lbl_1_rodata_60[work->no]);
        Hu3DModelLayerSet(work->mdlId[i], 6);
        Hu3DModelAttrSet(work->mdlId[i], HU3D_ATTR_DISPOFF);
        Hu3DModelRotSet(work->mdlId[i], 0.0f, 180.0f, 0.0f);
    }
    for (i = 0; i < M643_BLOCK_MAX; i++) {
        HuVecF pos = lbl_1_data_C4[lbl_1_bss_8][i];
        work->mdlId2[i] = Hu3DModelCreateData(lbl_1_data_50[night][work->no]);
        Hu3DModelPosSetV(work->mdlId2[i], &pos);
        Hu3DModelCameraSet(work->mdlId2[i], lbl_1_rodata_60[work->no]);
        Hu3DModelLayerSet(work->mdlId2[i], 2);
    }
    fn_1_20C(obj, fn_1_2A98);
}

void fn_1_2A98(OMOBJ *obj)
{
    M643_BLOCK *work = obj->data;
    s16 night = (GWMgTimeGet() == 0) ? 0 : 1;
    HuVecF camPos;
    HuVecF camTarget;
    HuVecF camUp;
    float min;
    float max;
    s32 i;

    Hu3DCameraPosGet(lbl_1_rodata_60[work->no], &camPos, &camUp, &camTarget);
    min = camTarget.x - 1300.0f;
    max = 1300.0f + camTarget.x;
    for (i = 0; i < M643_BLOCK_MAX; i++) {
        float x = lbl_1_data_C4[lbl_1_bss_8][i].x;
        if (x > min && x < max) {
            Hu3DModelAttrReset(work->mdlId2[i], HU3D_ATTR_DISPOFF);
        } else {
            Hu3DModelAttrSet(work->mdlId2[i], HU3D_ATTR_DISPOFF);
        }
        if (lbl_1_bss_C[work->no][i] != 0) {
            if (x > min && x < max) {
                Hu3DModelAttrReset(work->mdlId[i], HU3D_ATTR_DISPOFF);
            } else {
                Hu3DModelAttrSet(work->mdlId[i], HU3D_ATTR_DISPOFF);
            }
        }
    }
    if (night == 0) {
        HuVecF pos;
        HuVecF up;
        HuVecF target;
        fn_1_298(&pos, 200.0f + camPos.x, 1500.0f, -200.0f);
        fn_1_298(&up, 0.0f, 1.0f, 0.0f);
        fn_1_298(&target, camTarget.x, camTarget.y, camTarget.z);
        Hu3DShadowMultiPosSet(&pos, &up, &target, lbl_1_rodata_60[work->no]);
    } else {
        HuVecF pos;
        HuVecF up;
        HuVecF target;
        fn_1_298(&pos, camPos.x, 1000.0f, -500.0f);
        fn_1_298(&up, 0.0f, 1.0f, 0.0f);
        fn_1_298(&target, camTarget.x, camTarget.y, camTarget.z);
        Hu3DShadowMultiPosSet(&pos, &up, &target, lbl_1_rodata_60[work->no]);
    }
}

void fn_1_2D90(OMOBJ *obj)
{
    M643_CAMERAMAN *work = obj->data;
    s32 i;

    Hu3DCameraCreate(3);
    for (i = 0; i < 2; i++) {
        lbl_1_bss_154[i] = fn_1_16C(10, sizeof(M643_CAMERA), fn_1_3374);
        lbl_1_bss_154[i]->no = i;
    }
    fn_1_20C(obj, fn_1_2E38);
}

void fn_1_2E38(OMOBJ *obj)
{
    M643_CAMERAMAN *work = obj->data;

    if (lbl_1_bss_148 != -1 && MgSeqModeGet() == 7) {
        WipeCreate(WIPE_MODE_OUT, 0, 60);
        work->timer = 0;
        if (lbl_1_bss_148 == 0) {
            fn_1_20C(obj, fn_1_2EF4);
            return;
        } else if (lbl_1_bss_148 == 1) {
            fn_1_20C(obj, fn_1_2F5C);
            return;
        }
    }
}

void fn_1_2EF4(OMOBJ *obj)
{
    M643_CAMERAMAN *work = obj->data;

    work->timer++;
    if (work->timer >= 60) {
        work->timer = 0;
        fn_1_20C(obj, fn_1_2FBC);
        return;
    }
}

void fn_1_2F5C(OMOBJ *obj)
{
    M643_CAMERAMAN *work = obj->data;

    work->timer++;
    if (work->timer >= 60) {
        fn_1_20C(obj, fn_1_2FBC);
        return;
    }
}

void fn_1_2FBC(OMOBJ *obj)
{
    M643_CAMERAMAN *work = obj->data;
    float height;
    float fov;
    float dist;

    Hu3DCameraPerspectiveSet(lbl_1_rodata_60[lbl_1_bss_148], 30.0f, 100.0f, 15000.0f, 1.2f);
    Hu3DCameraViewportSet(lbl_1_rodata_60[lbl_1_bss_148], 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(lbl_1_rodata_60[lbl_1_bss_148], 0, 0, 640, 480);
    Hu3DCameraViewportSet(lbl_1_rodata_60[(lbl_1_bss_148 + 1) % 2], 640.0f, 480.0f, 576.0f, 480.0f, 0.1f, 1.0f);
    Hu3DCameraScissorSet(lbl_1_rodata_60[(lbl_1_bss_148 + 1) % 2], 640, 480, 640, 480);
    height = 450.0f;
    fov = 0.5235988f;
    dist = height / tanf(fov / 2.0f);
    Hu3DCameraPosSet(lbl_1_rodata_60[lbl_1_bss_148], lbl_1_data_B8.x, 300.0f + lbl_1_data_B8.y, lbl_1_data_B8.z + dist,
        0.0f, 1.0f, 0.0f,
        lbl_1_data_B8.x, 150.0f + lbl_1_data_B8.y, lbl_1_data_B8.z);
    WipeCreate(WIPE_MODE_IN, 5, 60);
    work->timer = 0;
    fn_1_20C(obj, fn_1_3300);
}

void fn_1_3300(OMOBJ *obj)
{
    M643_CAMERAMAN *work = obj->data;

    if (work->timer++ >= 60) {
        lbl_1_bss_144++;
        fn_1_20C(obj, NULL);
        return;
    }
}

void fn_1_3374(OMOBJ *obj)
{
    M643_CAMERA *work = obj->data;
    HuVecF pos;
    HuVecF target;
    HuVecF up;
    float height;
    float fov;

    Hu3DCameraPerspectiveSet(lbl_1_rodata_60[work->no], 30.0f, 100.0f, 20000.0f, lbl_1_rodata_E8[work->no][0]);
    Hu3DCameraViewportSet(lbl_1_rodata_60[work->no], lbl_1_rodata_68[work->no][0][0], lbl_1_rodata_68[work->no][0][1], lbl_1_rodata_68[work->no][0][2], lbl_1_rodata_68[work->no][0][3], 0.0f, 1.0f);
    Hu3DCameraScissorSet(lbl_1_rodata_60[work->no], lbl_1_rodata_A8[work->no][0][0], lbl_1_rodata_A8[work->no][0][1], lbl_1_rodata_A8[work->no][0][2], lbl_1_rodata_A8[work->no][0][3]);
    height = lbl_1_rodata_F8[work->no][0];
    fov = 0.5235988f;
    work->dist = height / tanf(0.5f * fov);
    fn_1_298(&target, lbl_1_data_AC.x, 550.0f, lbl_1_data_AC.z);
    target.x += 500.0f;
    pos = target;
    pos.z = work->dist;
    fn_1_298(&up, 0.0f, 1.0f, 0.0f);
    Hu3DCameraPosSetV(lbl_1_rodata_60[work->no], &pos, &up, &target);
    work->shake = 0;
    fn_1_20C(obj, fn_1_3680);
}

void fn_1_3680(OMOBJ *obj)
{
    M643_CAMERA *work = obj->data;

    if (MgSeqModeGet() == 2) {
        work->timer = 0;
        fn_1_20C(obj, fn_1_36DC);
        return;
    }
}

void fn_1_36DC(OMOBJ *obj)
{
    M643_CAMERA *work = obj->data;
    HuVecF pos;
    HuVecF target;
    HuVecF up;
    HuVecF playerPos;
    float height;
    float fov;

    height = lbl_1_rodata_F8[work->no][0];
    fov = 0.5235988f;
    work->dist = height / tanf(0.5f * fov);
    MgActorPosGet(fn_1_1640(work->no)->player->actor, &playerPos);
    fn_1_298(&target, playerPos.x, 550.0f, playerPos.z);
    target.x += 500.0f;
    pos = target;
    if (target.x > 2060.0f) {
        target.x = 2060.0f;
    }
    if (pos.x > 2060.0f) {
        pos.x = 2060.0f;
    }
    pos.z = work->dist;
    fn_1_298(&up, 0.0f, 1.0f, 0.0f);
    Hu3DCameraPosSetV(lbl_1_rodata_60[work->no], &pos, &up, &target);
    if (work->shake > 0) {
        float ofsX = 4.0f * frandf() - 2.0f;
        float ofsY = 4.0f * frandf() - 2.0f;
        Hu3DCameraViewportSet(lbl_1_rodata_60[work->no], ofsX + lbl_1_rodata_68[work->no][0][0], ofsY + lbl_1_rodata_68[work->no][0][1], lbl_1_rodata_68[work->no][0][2], lbl_1_rodata_68[work->no][0][3], 0.0f, 1.0f);
        work->shake--;
        if (work->shake == 0) {
            Hu3DCameraViewportSet(lbl_1_rodata_60[work->no], lbl_1_rodata_68[work->no][0][0], lbl_1_rodata_68[work->no][0][1], lbl_1_rodata_68[work->no][0][2], lbl_1_rodata_68[work->no][0][3], 0.0f, 1.0f);
        }
    }
    if (work->timer++ >= 230) {
        work->timer = 0;
        fn_1_20C(obj, fn_1_3A98);
        return;
    }
}

void fn_1_3A98(OMOBJ *obj)
{
    M643_CAMERA *work = obj->data;
    float viewport[4];
    float scissor[4];
    HuVecF pos;
    HuVecF target;
    HuVecF up;
    HuVecF playerPos;
    float rate;
    float height;
    float fov;

    work->timer++;
    rate = work->timer / 60.0f;
    viewport[0] = (1.0f - rate) * lbl_1_rodata_68[work->no][0][0] + rate * lbl_1_rodata_68[work->no][1][0];
    viewport[1] = (1.0f - rate) * lbl_1_rodata_68[work->no][0][1] + rate * lbl_1_rodata_68[work->no][1][1];
    viewport[2] = (1.0f - rate) * lbl_1_rodata_68[work->no][0][2] + rate * lbl_1_rodata_68[work->no][1][2];
    viewport[3] = (1.0f - rate) * lbl_1_rodata_68[work->no][0][3] + rate * lbl_1_rodata_68[work->no][1][3];
    Hu3DCameraViewportSet(lbl_1_rodata_60[work->no], viewport[0], viewport[1], viewport[2], viewport[3], 0.0f, 1.0f);
    if (work->no == 0) {
        Hu3DCameraPerspectiveSet(lbl_1_rodata_60[work->no], 30.0f, 100.0f, 20000.0f, viewport[2] / viewport[3]);
    } else {
        Hu3DCameraPerspectiveSet(lbl_1_rodata_60[work->no], 30.0f, 100.0f, 20000.0f, lbl_1_rodata_68[work->no][1][2] / lbl_1_rodata_68[work->no][1][3]);
    }
    scissor[0] = (1.0f - rate) * lbl_1_rodata_A8[work->no][0][0] + rate * lbl_1_rodata_A8[work->no][1][0];
    scissor[1] = (1.0f - rate) * lbl_1_rodata_A8[work->no][0][1] + rate * lbl_1_rodata_A8[work->no][1][1];
    scissor[2] = (1.0f - rate) * lbl_1_rodata_A8[work->no][0][2] + rate * lbl_1_rodata_A8[work->no][1][2];
    scissor[3] = (1.0f - rate) * lbl_1_rodata_A8[work->no][0][3] + rate * lbl_1_rodata_A8[work->no][1][3];
    Hu3DCameraScissorSet(lbl_1_rodata_60[work->no], scissor[0], scissor[1], scissor[2], scissor[3]);
    height = (1.0f - rate) * lbl_1_rodata_F8[work->no][0] + rate * lbl_1_rodata_F8[work->no][1];
    fov = 0.5235988f;
    work->dist = height / tanf(0.5f * fov);
    MgActorPosGet(fn_1_1640(work->no)->player->actor, &playerPos);
    fn_1_298(&target, playerPos.x, 550.0f, playerPos.z);
    target.x += 500.0f;
    pos = target;
    if (target.x > 2060.0f) {
        target.x = 2060.0f;
    }
    if (pos.x > 2060.0f) {
        pos.x = 2060.0f;
    }
    pos.z = work->dist;
    fn_1_298(&up, 0.0f, 1.0f, 0.0f);
    Hu3DCameraPosSetV(lbl_1_rodata_60[work->no], &pos, &up, &target);
    if (work->timer >= 60) {
        fn_1_20C(obj, fn_1_40FC);
        return;
    }
}

void fn_1_40FC(OMOBJ *obj)
{
    M643_CAMERA *work = obj->data;
    HuVecF playerPos;
    HuVecF gunnerPos;
    HuVecF mid = { 0.0f, 0.0f, 0.0f };
    HuVecF pos;
    HuVecF target;
    HuVecF up;

    fn_1_298(&up, 0.0f, 1.0f, 0.0f);
    MgActorPosGet(fn_1_1640(work->no)->player->actor, &playerPos);
    gunnerPos = fn_1_165C(work->no)->pos;
    fn_1_460(&mid, &playerPos, &gunnerPos);
    fn_1_6B0(&mid, &mid, 0.5f);
    fn_1_298(&target, playerPos.x, 550.0f, playerPos.z);
    target.x += 500.0f;
    pos = target;
    if (target.x > 2060.0f) {
        target.x = 2060.0f;
    }
    if (pos.x > 2060.0f) {
        pos.x = 2060.0f;
    }
    pos.z = work->dist;
    Hu3DCameraPosSetV(lbl_1_rodata_60[work->no], &pos, &up, &target);
    if (work->shake > 0) {
        float ofsX = 4.0f * frandf() - 2.0f;
        float ofsY = 4.0f * frandf() - 2.0f;
        Hu3DCameraViewportSet(lbl_1_rodata_60[work->no], ofsX + lbl_1_rodata_68[work->no][1][0], ofsY + lbl_1_rodata_68[work->no][1][1], lbl_1_rodata_68[work->no][1][2], lbl_1_rodata_68[work->no][1][3], 0.0f, 1.0f);
        work->shake--;
        if (work->shake == 0) {
            Hu3DCameraViewportSet(lbl_1_rodata_60[work->no], lbl_1_rodata_68[work->no][1][0], lbl_1_rodata_68[work->no][1][1], lbl_1_rodata_68[work->no][1][2], lbl_1_rodata_68[work->no][1][3], 0.0f, 1.0f);
        }
    }
    if (MgSeqModeGet() == 7) {
        fn_1_20C(obj, NULL);
        return;
    }
}

void fn_1_44B0(OMOBJ *obj)
{
    M643_CAMERA *work = obj->data;
}

s32 fn_1_44C4(M643_PLAYER *work, float radius)
{
    s32 i;

    for (i = M643_BLOCK_MAX - 1; i >= work->blockNo + 1; i--) {
        if (lbl_1_bss_C[work->team][i] != 0) {
            HuVecF from = lbl_1_data_C4[lbl_1_bss_8][work->blockNo];
            HuVecF to = lbl_1_data_C4[lbl_1_bss_8][i];
            HuVecF dir;
            fn_1_498(&dir, &to, &from);
            if (dir.y < 0.0f) {
                dir.x *= 0.8f;
                dir.y *= 0.6f;
            }
            if (dir.y > 0.0f) {
                dir.y *= 1.25f;
            }
            if (fn_1_2A8(&dir) <= radius) {
                return i;
            }
        }
    }
    return 0;
}

s32 fn_1_4664(M643_PLAYER *work)
{
    if (work->pos.y < -100.0f && work->fallSeF == 0 && work->fallF == 0) {
        HuVecF screen;
        float pan;
        Hu3D3Dto2D(&work->pos, lbl_1_rodata_60[work->team], &screen);
        pan = screen.x / 576.0f;
        pan *= 127.0f;
        pan = (pan < 0.0f) ? 0.0f : ((pan > 127.0f) ? 127.0f : pan);
        HuAudFXPlayPan((work->team == 0) ? 1957 : 1958, pan);
        work->fallSeF = 1;
    }
    if (work->pos.y < -1000.0f) {
        work->fallF = 1;
        MgPlayerDespawn(work->player);
        work->rotY = 0.0f;
        Hu3DMotionSet(work->player->actor->mdlId, work->player->omObj->mtnId[7]);
        CharMotionShiftSet(work->charNo, work->player->omObj->mtnId[7], 0.0f, 4.0f, HU3D_MOTATTR_LOOP);
        work->unk38 = 0;
        work->unk34 = 0;
        work->fallSeF = 0;
        return 1;
    }
    return 0;
}

void fn_1_4880(M643_PLAYER *work)
{
    HuVecF pos;
    float scale;

    MgActorPosGet(work->player->actor, &work->pos);
    work->pos.z = 100.0f;
    MgActorPosSetRaw(work->player->actor, &work->pos);
    scale = 1.0f - (work->pos.y - 200.0f) / 800.0f;
    pos = work->pos;
    pos.y = 200.0f;
    Hu3DModelPosSetV(work->shadowMdlId, &pos);
    Hu3DModelScaleSet(work->shadowMdlId, scale, 1.0f, scale);
    if (pos.x < -1910.0f || pos.x > 1900.0f) {
        Hu3DModelAttrReset(work->shadowMdlId, HU3D_ATTR_DISPOFF);
    } else {
        Hu3DModelAttrSet(work->shadowMdlId, HU3D_ATTR_DISPOFF);
    }
}

s32 fn_1_49B8(M643_PLAYER *work)
{
    HuVecF pos;
    HuVecF dir;
    s32 colMesh;

    MgActorPosGet(work->player->actor, &pos);
    if (MgActorColMeshGet(work->player->actor, (u32 *)&colMesh)) {
        fn_1_498(&dir, &lbl_1_data_B8, &pos);
        if (colMesh == 0 && fn_1_3C8(&dir) < 62500.0f) {
            work->goalF = 1;
            return 1;
        }
        if (MgPlayerModeAttrCheck(work->player, MGPLAYER_MODEATTR_AIR) == 0 && work->player->actor->velY <= 0.0f
            && pos.y > lbl_1_data_C4[lbl_1_bss_8][colMesh - 1].y && colMesh > 0) {
            work->blockNo = colMesh - 1;
        }
    }
    return 0;
}

void fn_1_4AEC(OMOBJ *obj)
{
    M643_PLAYER *work = obj->data;

    work->charNo = GwPlayerConf[work->no].charNo;
    work->fallF = 0;
    work->blockNo = 0;
    work->unk34 = 0;
    work->unk38 = 0;
    work->unk36 = 0;
    work->fallSeF = 0;
    work->goalF = 0;
    work->shadowMdlId = Hu3DModelCreateData(DATANUM(DATA_m643, 0x0F));
    Hu3DModelCameraSet(work->shadowMdlId, lbl_1_rodata_60[work->team]);
    Hu3DModelLayerSet(work->shadowMdlId, 4);
    Hu3DModelAttrSet(work->shadowMdlId, 0x400000);
    Hu3DModelAttrReset(work->shadowMdlId, HU3D_ATTR_DISPOFF);
    {
        MGACTOR_PARAM param = { 0 };
        param.height = 150.0f;
        param.radius = 40.0f;
        param.param = work->no;
        param.type = 0;
        param.attr = 0;
        param.correctHookParam = 0;
        param.narrowHook = NULL;
        param.correctHook = NULL;
        work->player = MgPlayerCreate(work->no, &param, 4, lbl_1_rodata_60[work->team], MGPLAYER_ACTFLAG_WALK | MGPLAYER_ACTFLAG_JUMP, lbl_1_data_60);
    }
    MgPlayerComStkOn(work->player);
    Hu3DModelCameraSet(work->player->actor->mdlId, lbl_1_rodata_60[work->team]);
    Hu3DModelLayerSet(work->player->actor->mdlId, 6);
    MgActorColMaskSet(work->player->actor, lbl_1_rodata_110[work->team]);
    work->pos = lbl_1_data_AC;
    MgActorPosSet(work->player->actor, &work->pos);
    work->carrier = fn_1_16C(40, sizeof(M643_CARRIER), fn_1_B130);
    work->carrier->team = work->team;
    work->carrier->player = work;
    fn_1_20C(obj, fn_1_4D8C);
}

void fn_1_4D8C(OMOBJ *obj)
{
    M643_PLAYER *work = obj->data;

    fn_1_4880(work);
    if (MgSeqModeGet() == 2) {
        work->timer = 0;
        fn_1_20C(obj, fn_1_4EF8);
        return;
    }
}

void fn_1_4EF8(OMOBJ *obj)
{
    M643_PLAYER *work = obj->data;

    fn_1_4880(work);
    work->timer++;
    if (work->timer == 180) {
        MgActorVelYSet(work->player->actor, (work->player->actor->gravity)
            ? work->player->actor->gravity
                + work->player->actor->gravity * ((-1.0f + sqrtf(1.0f + 8.0f * (30000.0f / work->player->actor->gravity))) / 2.0f)
            : 0.0f);
    } else if (work->timer >= 180) {
        HuVecF pos = lbl_1_data_C4[lbl_1_bss_8][0];
        pos.z = 100.0f;
        if (MgPlayerVecChase(work->player, &pos, 5.0f, 10.0f)) {
            fn_1_20C(obj, fn_1_5298);
            return;
        }
    }
}

void fn_1_5298(OMOBJ *obj)
{
    M643_PLAYER *work = obj->data;

    fn_1_4880(work);
    if (MgSeqModeGet() == 5) {
        if (GwPlayerConf[work->no].type != 0) {
            fn_1_20C(obj, fn_1_58DC);
            return;
        } else {
            MgPlayerComStkOff(work->player);
            fn_1_20C(obj, fn_1_5438);
            return;
        }
    }
}

void fn_1_5438(OMOBJ *obj)
{
    M643_PLAYER *work = obj->data;

    if (MgSeqModeGet() == 6) {
        MgPlayerComStkOn(work->player);
        fn_1_20C(obj, fn_1_6750);
        return;
    }
    fn_1_4880(work);
    if (fn_1_4664(work)) {
        fn_1_20C(obj, fn_1_6450);
        return;
    }
    if (fn_1_49B8(work)) {
        MgPlayerComStkOn(work->player);
        fn_1_20C(obj, fn_1_6750);
        return;
    }
}

void fn_1_58DC(OMOBJ *obj)
{
    M643_PLAYER *work = obj->data;

    if (MgSeqModeGet() == 6) {
        fn_1_20C(obj, fn_1_6750);
        return;
    }
    fn_1_4880(work);
    if (fn_1_4664(work)) {
        fn_1_20C(obj, fn_1_6450);
        return;
    }
    if (fn_1_49B8(work)) {
        fn_1_20C(obj, fn_1_6750);
        return;
    }
    if (fn_1_BCB0(work)) {
        fn_1_20C(obj, fn_1_5D94);
        return;
    }
}

void fn_1_5D94(OMOBJ *obj)
{
    M643_PLAYER *work = obj->data;
    s32 colMesh;

    if (MgSeqModeGet() == 6) {
        fn_1_20C(obj, fn_1_6750);
        return;
    }
    fn_1_4880(work);
    if (fn_1_4664(work)) {
        fn_1_20C(obj, fn_1_6450);
        return;
    }
    if (fn_1_49B8(work)) {
        fn_1_20C(obj, fn_1_6750);
        return;
    }
    if (!MgPlayerVecChase(work->player, &lbl_1_data_B8, 7.0f, 10.0f)) {
        if (MgActorColMeshGet(work->player->actor, (u32 *)&colMesh)) {
            s32 airF = MgPlayerModeAttrCheck(work->player, MGPLAYER_MODEATTR_AIR) ? 1 : 0;
            if (airF == 0) {
                MgActorVelYSet(work->player->actor, (work->player->actor->gravity)
                    ? work->player->actor->gravity
                        + work->player->actor->gravity * ((-1.0f + sqrtf(1.0f + 8.0f * (30000.0f / work->player->actor->gravity))) / 2.0f)
                    : 0.0f);
            }
        }
    }
}

void fn_1_6450(OMOBJ *obj)
{
    M643_PLAYER *work = obj->data;

    if (work->carrier->active == 0) {
        work->carrier->active = 1;
        fn_1_20C(obj, fn_1_64B4);
        return;
    }
}

void fn_1_64B4(OMOBJ *obj)
{
    M643_PLAYER *work = obj->data;

    work->rotY += 0.08726646259971647;
    Hu3DModelPosSetV(work->player->actor->mdlId, &work->pos);
    Hu3DModelRotSet(work->player->actor->mdlId, 0.0f, 180.0f * work->rotY / M_PI, 0.0f);
    if (work->fallF == 0) {
        if (MgSeqModeGet() == 6) {
            MgPlayerComStkOn(work->player);
            fn_1_20C(obj, fn_1_6750);
            return;
        }
        if (MgSeqModeGet() == 7) {
            MgPlayerComStkOn(work->player);
            work->timer = 0;
            fn_1_20C(obj, fn_1_696C);
            return;
        }
        if (MgSeqModeGet() == 8) {
            MgPlayerComStkOn(work->player);
            fn_1_20C(obj, fn_1_6B98);
            return;
        }
        MgPlayerSpawn(work->player, &work->pos);
        MgPlayerComStkOn(work->player);
        work->player->actor->rotY = 90.0f;
        Hu3DModelRotSet(work->player->actor->mdlId, 0.0f, 90.0f, 0.0f);
        fn_1_20C(obj, fn_1_6674);
        return;
    }
}

void fn_1_6674(OMOBJ *obj)
{
    M643_PLAYER *work = obj->data;
    s32 colMesh;

    if (MgActorColMeshGet(work->player->actor, (u32 *)&colMesh)) {
        if (GwPlayerConf[work->no].type != 0) {
            s16 comDif = GwPlayerConf[work->no].comDif;
            work->unk36 = lbl_1_rodata_178[comDif];
            fn_1_20C(obj, fn_1_58DC);
            return;
        } else {
            MgPlayerComStkOff(work->player);
            fn_1_20C(obj, fn_1_5438);
            return;
        }
    }
}

void fn_1_6750(OMOBJ *obj)
{
    M643_PLAYER *work = obj->data;
    HuVecF goal = lbl_1_data_B8;

    goal.z = 100.0f;
    if (lbl_1_bss_148 != -1 && lbl_1_bss_148 != work->team) {
        fn_1_20C(obj, NULL);
        return;
    }
    fn_1_4880(work);
    if (lbl_1_bss_148 == work->team) {
        MgPlayerVecChase(work->player, &goal, 7.0f, 10.0f);
    }
    if (MgSeqModeGet() == 7) {
        work->timer = 0;
        fn_1_20C(obj, fn_1_696C);
        return;
    }
}

void fn_1_696C(OMOBJ *obj)
{
    M643_PLAYER *work = obj->data;

    fn_1_4880(work);
    if (work->timer++ >= 60 || MgSeqModeGet() == 8) {
        if (lbl_1_bss_148 == work->team) {
            work->pos = lbl_1_data_B8;
            work->pos.x -= 100.0f;
            Hu3DModelPosSetV(work->player->actor->mdlId, &work->pos);
            MgActorPosSetRaw(work->player->actor, &work->pos);
            MgActorRotYSet(work->player->actor, 0.0f);
            Hu3DModelShadowSet(work->player->actor->mdlId);
            Hu3DModelAttrSet(work->shadowMdlId, HU3D_ATTR_DISPOFF);
        }
        fn_1_20C(obj, fn_1_6B98);
        return;
    }
}

void fn_1_6B98(OMOBJ *obj)
{
    M643_PLAYER *work = obj->data;

    MgActorPosGet(work->player->actor, &work->pos);
    work->pos.z = 100.0f;
    MgActorPosSetRaw(work->player->actor, &work->pos);
    if (MgSeqModeGet() == 8) {
        if (lbl_1_bss_148 == work->team) {
            CharMotionShiftSet(work->charNo, work->player->omObj->mtnId[5], 0.0f, 4.0f, 0);
        } else {
            CharMotionShiftSet(work->charNo, work->player->omObj->mtnId[6], 0.0f, 4.0f, 0);
        }
        fn_1_20C(obj, NULL);
        return;
    }
}

void fn_1_6CA0(M643_GUNNER *work, s16 *last, s16 *first)
{
    HuVecF pos;
    HuVecF target;
    HuVecF up;

    Hu3DCameraPosGet(lbl_1_rodata_60[work->team], &pos, &up, &target);
    for (*first = 0; *first < M643_BLOCK_MAX - 1; (*first)++) {
        if (lbl_1_data_C4[lbl_1_bss_8][*first].x > 300.0f + pos.x) {
            break;
        }
    }
    for (*last = M643_BLOCK_MAX - 1; *last > 0; (*last)--) {
        if (lbl_1_data_C4[lbl_1_bss_8][*last].x < pos.x - 1000.0f) {
            break;
        }
    }
}

s32 fn_1_6DE0(M643_GUNNER *work, float radius)
{
    M643_PLAYER *player = fn_1_1640(work->team);
    s16 blockNo = player->blockNo;
    s32 i;

    for (i = M643_BLOCK_MAX - 1; i >= blockNo + 1; i--) {
        if (lbl_1_bss_C[work->team][i] == 0) {
            HuVecF from = lbl_1_data_C4[lbl_1_bss_8][blockNo];
            HuVecF to = lbl_1_data_C4[lbl_1_bss_8][i];
            HuVecF dir;
            fn_1_498(&dir, &to, &from);
            if (dir.y < 0.0f) {
                dir.x *= 0.8f;
                dir.y *= 0.6f;
            }
            if (dir.y > 0.0f) {
                dir.y *= 1.25f;
            }
            if (fn_1_2A8(&dir) <= radius) {
                return i;
            }
        }
    }
    return 0;
}

void fn_1_6FA8(M643_GUNNER *work, s16 motNo, float shift, u32 attr)
{
    if (motNo != work->motNo) {
        work->motNo = motNo;
        CharMotionShiftSet(work->charNo, work->obj->mtnId[work->motNo], 0.0f, shift, attr);
    }
}

/* @@PART2@@ */
/* @@END@@ */
