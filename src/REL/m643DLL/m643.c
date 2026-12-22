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
    dist = height / tanf(0.5f * fov);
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
    gunnerPos = fn_1_165C(work->no)->targetPos;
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
        work->comOldBlockNo = 0;
        work->comBlockNo = 0;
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
    u32 colMesh;

    MgActorPosGet(work->player->actor, &pos);
    if (MgActorColMeshGet(work->player->actor, &colMesh)) {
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
    MGACTOR_PARAM param = { 0 };

    work->charNo = GwPlayerConf[work->no].charNo;
    work->fallF = 0;
    work->blockNo = 0;
    work->comBlockNo = 0;
    work->comOldBlockNo = 0;
    work->comWait = 0;
    work->fallSeF = 0;
    work->goalF = 0;
    work->shadowMdlId = Hu3DModelCreateData(DATANUM(DATA_m643, 0x0F));
    Hu3DModelCameraSet(work->shadowMdlId, lbl_1_rodata_60[work->team]);
    Hu3DModelLayerSet(work->shadowMdlId, 4);
    Hu3DModelAttrSet(work->shadowMdlId, 0x400000);
    Hu3DModelAttrReset(work->shadowMdlId, HU3D_ATTR_DISPOFF);
    param.height = 150.0f;
    param.radius = 40.0f;
    param.param = work->no;
    param.type = 0;
    param.attr = 0;
    param.correctHookParam = 0;
    param.narrowHook = NULL;
    param.correctHook = NULL;
    work->player = MgPlayerCreate(work->no, &param, 4, lbl_1_rodata_60[work->team], MGPLAYER_ACTFLAG_WALK | MGPLAYER_ACTFLAG_JUMP, lbl_1_data_60);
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

/* Upward speed of a jump that rises by height */
static inline float JumpVelYGet(MGPLAYER *player, float height)
{
    if (player->actor->gravity != 0.0f) {
        return player->actor->gravity
            + player->actor->gravity * ((-1.0f + sqrtf(1.0f + 8.0f * (height / player->actor->gravity))) / 2.0f);
    }
    return 0.0f;
}

void fn_1_4EF8(OMOBJ *obj)
{
    M643_PLAYER *work = obj->data;

    fn_1_4880(work);
    work->timer++;
    if (work->timer == 180) {
        MgActorVelYSet(work->player->actor, JumpVelYGet(work->player, 30000.0f));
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

static inline BOOL PlayerAirCheck(MGPLAYER *player)
{
    return (MgPlayerModeAttrCheck(player, MGPLAYER_MODEATTR_AIR) != 0) ? TRUE : FALSE;
}

void fn_1_5D94(OMOBJ *obj)
{
    M643_PLAYER *work = obj->data;
    u32 colMesh;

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
        if (MgActorColMeshGet(work->player->actor, &colMesh) && !PlayerAirCheck(work->player)) {
            MgActorVelYSet(work->player->actor, JumpVelYGet(work->player, 30000.0f));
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
    u32 colMesh;

    if (MgActorColMeshGet(work->player->actor, &colMesh)) {
        if (GwPlayerConf[work->no].type != 0) {
            work->comWait = lbl_1_rodata_178[GwPlayerConf[work->no].comDif];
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
    s16 blockNo = fn_1_1640(work->team)->blockNo;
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
/* Plays seNo0 (team 0) or seNo1 (team 1), panned to pos on the team's screen */
#define TEAM_PAN_PLAY(teamNo, pos, screen, pan, seNo0, seNo1) \
    Hu3D3Dto2D(pos, lbl_1_rodata_60[teamNo], &screen); \
    pan = screen.x / 576.0f; \
    pan *= 127.0f; \
    pan = (pan < 0.0f) ? 0.0f : ((pan > 127.0f) ? 127.0f : pan); \
    HuAudFXPlayPan((teamNo == 0) ? seNo0 : seNo1, pan)

void fn_1_7028(M643_GUNNER *work)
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
    fn_1_298(&stk, HuPadStkX[GwPlayerConf[work->no].padNo] / 56.0f, 0.0f, -HuPadStkY[GwPlayerConf[work->no].padNo] / 56.0f);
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

void fn_1_72E0(M643_GUNNER *work)
{
    s32 i;

    for (i = 0; i < work->shotNum; i++) {
        if (work->shot[i]->state == 0) {
            HuVecF pos;
            HuVecF screen;
            float pan;
            work->shot[i]->state = 1;
            work->shot[i]->targetNo = work->targetNo;
            work->fireWait = 90;
            Hu3DMotionSet(work->mdlId, work->motId[2]);
            work->motMaxTime = Hu3DMotionMaxTimeGet(work->mdlId);
            Hu3DModelAttrSet(work->mdlId, HU3D_ATTR_NONE);
            Hu3DMotionSpeedSet(work->mdlId, 1.0f);
            Hu3DModelAttrSet(work->killerMdlId, HU3D_ATTR_DISPOFF);
            fn_1_6FA8(work, 8, 4.0f, 0);
            Hu3DMotionSet(work->fireMdlId, work->fireMotId);
            Hu3DModelAttrReset(work->fireMdlId, HU3D_ATTR_DISPOFF);
            Hu3DModelObjPosGet(work->mdlId, "643houdaiEFFnull", &pos);
            Hu3DModelPosSetV(work->fireMdlId, &pos);
            omVibrate(work->no, 20, 7, 3);
            TEAM_PAN_PLAY(work->team, &pos, screen, pan, 0x79F, 0x7A0);
            break;
        }
    }
}

void fn_1_7554(M643_GUNNER *work)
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

    Hu3DCameraPosGet(lbl_1_rodata_60[work->team], &camPos, &camUp, &camTarget);
    work->basePos.x = 600.0f + camPos.x;
    work->basePos.y = camPos.y - 100.0f + 30.0 * sin(0.017453292519943295 * work->floatAngle);
    work->basePos.z = 550.0f;
    work->floatAngle += 1.0f;
    if (work->floatAngle >= 360.0f) {
        work->floatAngle = 0.0f;
    }
    Hu3DModelObjPosGet(work->mdlId, "643houdaiEFFnull", &work->muzzlePos);
    pos = work->basePos;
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
    fn_1_298(&charPos, work->basePos.x, work->basePos.y - 100.0f, work->basePos.z);
    charPos.x += 200.0 * -cos(M_PI + work->rotY);
    charPos.z += 200.0 * sin(M_PI + work->rotY);
    Hu3DModelPosSetV(work->obj->mdlId[0], &charPos);
    Hu3DModelPosSetV(work->cloudMdlId, &charPos);
    fn_1_298(&chairPos, work->basePos.x, work->basePos.y - 120.0f, work->basePos.z - 100.0f);
    Hu3DModelPosSetV(work->obj->mdlId[1], &chairPos);
    Hu3DModelRotSet(work->obj->mdlId[1], 0.0f, 135.0 + 180.0f * work->rotY / M_PI, 0.0f);
    Hu3DModelObjPosGet(work->baseMdlId, "643houdaibace-643EFF3Null", &loadPos);
    Hu3DModelPosSetV(work->loadMdlId, &loadPos);
    if (work->motNo == 8 && Hu3DMotionTimeGet(work->obj->mdlId[0]) == Hu3DMotionMaxTimeGet(work->obj->mdlId[0])) {
        fn_1_6FA8(work, 0, 4.0f, HU3D_MOTATTR_LOOP | HU3D_ATTR_DISPOFF);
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
    M643_GUNNER *work = modelP->hookData;
    HuVecF down = { 0.0f, 0.0f, -1.0f };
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
    cannonPos = work->basePos;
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
    GXColor1x16(0xDEFB);
    GXPosition3f32(targetPos.x, targetPos.y, targetPos.z);
    GXColor1x16(0xDEFB);
    for (i = 0; i < 39; i++) {
        blockPos = lbl_1_data_C4[lbl_1_bss_8][i];
        blockPos2 = blockPos;
        blockPos2.z += 300.0f;
        GXPosition3f32(blockPos.x, blockPos.y, blockPos.z);
        GXColor1x16(0xD800);
        GXPosition3f32(blockPos2.x, blockPos2.y, blockPos2.z);
        GXColor1x16(0xD800);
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
        GXColor1x16(0x7E0);
        GXPosition3f32(pos.x, pos.y, pos.z);
        GXColor1x16(0x7E0);
    }
    GXEnd();
}

void fn_1_83C8(OMOBJ *obj)
{
    M643_GUNNER *work = obj->data;
    s16 night = (GWMgTimeGet() == 0) ? 0 : 1;
    HuVecF camPos;
    HuVecF camTarget;
    HuVecF camUp;
    HuVecF pos;
    HuVecF charPos;
    HuVecF chairPos;
    HU3D_MODELID mdlId;
    s32 i;

    work->charNo = GwPlayerConf[work->no].charNo;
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
    Hu3DCameraPosGet(lbl_1_rodata_60[work->team], &camPos, &camUp, &camTarget);
    work->basePos.x = 500.0f + camPos.x;
    work->basePos.y = camPos.y - 200.0f;
    work->basePos.z = 500.0f;
    work->cursorMdlId = Hu3DModelCreateData(lbl_1_data_94[work->team]);
    work->cursorMotId = Hu3DJointMotionData(work->cursorMdlId, lbl_1_data_9C[work->team]);
    Hu3DMotionSet(work->cursorMdlId, work->cursorMotId);
    Hu3DModelAttrSet(work->cursorMdlId, HU3D_MOTATTR_LOOP | HU3D_ATTR_DISPOFF);
    work->targetPos = lbl_1_data_C4[0][work->targetNo];
    work->targetPos.z = 0.0f;
    Hu3DModelPosSetV(work->cursorMdlId, &work->targetPos);
    Hu3DModelCameraSet(work->cursorMdlId, lbl_1_rodata_60[work->team]);
    Hu3DModelLayerSet(work->cursorMdlId, 5);
    Hu3DModelAttrSet(work->cursorMdlId, 0x400000);
    work->rotY = 3.1415927f;
    work->rotX = 0.0f;
    work->mdlId = Hu3DModelCreateData(DATANUM(DATA_m643, 0x1E));
    pos = work->basePos;
    Hu3DModelPosSetV(work->mdlId, &pos);
    Hu3DModelCameraSet(work->mdlId, lbl_1_rodata_60[work->team]);
    Hu3DModelLayerSet(work->mdlId, 7);
    for (i = 0; i < 3; i++) {
        work->motId[i] = Hu3DJointMotionData(work->mdlId, lbl_1_data_88[i]);
    }
    Hu3DMotionSet(work->mdlId, work->motId[0]);
    Hu3DModelAttrSet(work->mdlId, HU3D_ATTR_NONE);
    work->baseMdlId = Hu3DModelCreateData(DATANUM(DATA_m643, 0x1F));
    Hu3DModelPosSetV(work->baseMdlId, &work->basePos);
    Hu3DModelCameraSet(work->baseMdlId, lbl_1_rodata_60[work->team]);
    Hu3DModelLayerSet(work->baseMdlId, 7);
    work->fireMdlId = Hu3DModelCreateData(DATANUM(DATA_m643, 0x25));
    Hu3DModelCameraSet(work->fireMdlId, lbl_1_rodata_60[work->team]);
    Hu3DModelLayerSet(work->fireMdlId, 7);
    Hu3DModelAttrSet(work->fireMdlId, HU3D_ATTR_DISPOFF);
    work->fireMotId = Hu3DJointMotionData(work->fireMdlId, DATANUM(DATA_m643, 0x26));
    Hu3DMotionSet(work->fireMdlId, work->fireMotId);
    work->killerMdlId = Hu3DModelCreateData(DATANUM(DATA_m643, 0x07));
    Hu3DModelCameraSet(work->killerMdlId, lbl_1_rodata_60[work->team]);
    Hu3DModelLayerSet(work->killerMdlId, 7);
    Hu3DModelAttrSet(work->killerMdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelHookSet(work->mdlId, "643houdaibace-643killerNull1", work->killerMdlId);
    work->obj = omAddObjEx(lbl_1_bss_0, 101, 2, 10, 0, NULL);
    omSetStatBit(work->obj, OM_STAT_MODELPAUSE);
    mdlId = work->obj->mdlId[0] = CharModelCreate(work->charNo, 4);
    Hu3DModelCameraSet(mdlId, lbl_1_rodata_60[work->team]);
    Hu3DModelLayerSet(mdlId, 7);
    for (i = 0; i < 10; i++) {
        work->obj->mtnId[i] = CharMotionCreate(work->charNo, lbl_1_data_60[i]);
    }
    CharMotionDataClose(work->charNo);
    fn_1_6FA8(work, 0, 0.0f, HU3D_MOTATTR_LOOP | HU3D_ATTR_DISPOFF);
    fn_1_298(&charPos, work->basePos.x, work->basePos.y - 100.0f, 400.0f + work->basePos.z);
    Hu3DModelPosSetV(mdlId, &charPos);
    Hu3DModelRotSet(mdlId, 0.0f, 180.0f, 0.0f);
    work->obj->mdlId[1] = Hu3DModelCreateData(lbl_1_data_A4[night]);
    Hu3DModelCameraSet(work->obj->mdlId[1], lbl_1_rodata_60[work->team]);
    Hu3DModelLayerSet(work->obj->mdlId[1], 6);
    work->chairMotId = Hu3DJointMotionData(work->obj->mdlId[1], DATANUM(DATA_m643, 0x0B));
    Hu3DMotionSet(work->obj->mdlId[1], work->chairMotId);
    Hu3DModelAttrSet(work->obj->mdlId[1], HU3D_MOTATTR_LOOP | HU3D_ATTR_DISPOFF);
    fn_1_298(&chairPos, work->basePos.x, work->basePos.y - 120.0f, work->basePos.z);
    Hu3DModelPosSetV(work->obj->mdlId[1], &chairPos);
    work->loadMdlId = Hu3DModelCreateData(lbl_1_rodata_108[night]);
    Hu3DModelCameraSet(work->loadMdlId, lbl_1_rodata_60[work->team]);
    Hu3DModelLayerSet(work->loadMdlId, 7);
    work->loadMotId = Hu3DJointMotionData(work->loadMdlId, DATANUM(DATA_m643, 0x2B));
    Hu3DMotionSet(work->loadMdlId, work->loadMotId);
    Hu3DModelAttrSet(work->loadMdlId, HU3D_ATTR_DISPOFF);
    Hu3DMotionSpeedSet(work->loadMdlId, 1.3333334f);
    work->cloudMdlId = Hu3DModelCreateData(DATANUM(DATA_m643, 0x10));
    Hu3DModelLayerSet(work->cloudMdlId, 7);
    Hu3DModelAttrSet(work->cloudMdlId, 0x400000);
    Hu3DModelCameraSet(work->cloudMdlId, lbl_1_rodata_60[work->team]);
    Hu3DModelAttrReset(work->cloudMdlId, HU3D_ATTR_DISPOFF);
    work->shot = HuMemDirectMallocNum(HEAP_HEAP, work->shotNum * sizeof(M643_SHOT *), HU_MEMNUM_OVL);
    for (i = 0; i < work->shotNum; i++) {
        work->shot[i] = fn_1_16C(40, sizeof(M643_SHOT), fn_1_A138);
        work->shot[i]->no = i;
        work->shot[i]->team = work->team;
        work->shot[i]->gunner = work;
    }
    fn_1_20C(obj, fn_1_8C70);
}

void fn_1_8C70(OMOBJ *obj)
{
    M643_GUNNER *work = obj->data;

    fn_1_7554(work);
    if (MgSeqModeGet() == 2) {
        work->timer = 0;
        fn_1_20C(obj, fn_1_8CD4);
        return;
    }
}

void fn_1_8CD4(OMOBJ *obj)
{
    M643_GUNNER *work = obj->data;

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
    M643_GUNNER *work = obj->data;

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
        if (GwPlayerConf[work->no].type != 0) {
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
    M643_GUNNER *work = obj->data;
    s16 padNo = GwPlayerConf[work->no].padNo;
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
    Hu3DCameraPosGet(lbl_1_rodata_60[work->team], &camPos, &camUp, &camTarget);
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
        HuVecF screen;
        float pan;
        TEAM_PAN_PLAY(work->team, &cursorPos, screen, pan, 0x7A3, 0x7A4);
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
    M643_GUNNER *work = obj->data;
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
        HuVecF screen;
        float pan;
        TEAM_PAN_PLAY(work->team, &cursorPos, screen, pan, 0x7A3, 0x7A4);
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
    M643_GUNNER *work = obj->data;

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
        if (GwPlayerConf[work->no].type != 0) {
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
    M643_GUNNER *work = obj->data;

    if (MgSeqModeGet() == 7) {
        work->timer = 0;
        fn_1_6FA8(work, 0, 4.0f, HU3D_MOTATTR_LOOP | HU3D_ATTR_DISPOFF);
        fn_1_20C(obj, fn_1_9AF4);
        return;
    }
}

void fn_1_9AF4(OMOBJ *obj)
{
    M643_GUNNER *work = obj->data;

    if (work->timer++ >= 60 || MgSeqModeGet() == 8) {
        if (lbl_1_bss_148 == work->team) {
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
    M643_GUNNER *work = obj->data;

    if (MgSeqModeGet() == 8) {
        if (lbl_1_bss_148 == work->team) {
            fn_1_6FA8(work, 5, 0.0f, 0);
        } else {
            fn_1_6FA8(work, 6, 0.0f, 0);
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
    Hu3DModelCameraSet(work->mdlId, lbl_1_rodata_60[work->team]);
    Hu3DModelLayerSet(work->mdlId, 6);
    Hu3DModelAttrSet(work->mdlId, HU3D_ATTR_DISPOFF);
    work->smokeMdlId = Hu3DParticleCreate(HuSprAnimRead(HuDataReadNum(DATANUM(DATA_effect, 0x02), HU_MEMNUM_OVL)), 96);
    Hu3DModelCameraSet(work->smokeMdlId, lbl_1_rodata_60[work->team]);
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
    Hu3DModelCameraSet(work->sparkMdlId, lbl_1_rodata_60[work->team]);
    Hu3DModelLayerSet(work->sparkMdlId, 7);
    Hu3DModelAttrSet(work->sparkMdlId, 0x400000);
    sparkData = sparkP->data;
    for (j = 0; j < sparkP->maxCnt; j++, sparkData++) {
        sparkData->time = -1;
        sparkData->scale = 0.0f;
    }
    work->hitMdlId = Hu3DModelCreateData(DATANUM(DATA_m643, 0x27));
    Hu3DModelCameraSet(work->hitMdlId, lbl_1_rodata_60[work->team]);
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
        from = work->gunner->muzzlePos;
        to = work->gunner->targetPos;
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
        Hu3DModelRotSet(work->mdlId, 180.0f * work->gunner->rotX / M_PI, 180.0f * work->gunner->rotY / M_PI, 0.0f);
        work->maxTime = dist / work->speed / 60.0f;
        work->dist = dist;
        fn_1_20C(obj, fn_1_A6F0);
        return;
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
    if (work->time > work->maxTime - 4.0f / 60.0f && (MgActorColMapMaskGet(work->targetNo + 1) & lbl_1_rodata_110[work->team])) {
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
        {
            HuVecF screen;
            float pan;
            TEAM_PAN_PLAY(work->team, &work->pos, screen, pan, 0x7A8, 0x7A9);
        }
        fn_1_20C(obj, fn_1_AFF8);
        return;
    }
    if (work->time > work->maxTime) {
        if (fn_1_2708(fn_1_1678(work->team), work->targetNo) == 0) {
            HuVecF screen;
            float pan;
            Hu3DMotionSet(work->hitMdlId, work->hitMotId);
            Hu3DModelAttrReset(work->hitMdlId, HU3D_ATTR_DISPOFF);
            Hu3DModelPosSetV(work->hitMdlId, &work->pos);
            TEAM_PAN_PLAY(work->team, &work->pos, screen, pan, 0x7A1, 0x7A2);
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

    work->active = 0;
    work->mdlId = Hu3DModelCreateData(DATANUM(DATA_m643, 0x23));
    work->motId = Hu3DJointMotionData(work->mdlId, DATANUM(DATA_m643, 0x24));
    Hu3DModelCameraSet(work->mdlId, lbl_1_rodata_60[work->team]);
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

    Hu3DCameraPosGet(lbl_1_rodata_60[work->team], &camPos, &camUp, &camTarget);
    work->carryF = 0;
    if (MgSeqModeGet() == 6) {
        fn_1_20C(obj, NULL);
        return;
    }
    if (work->active == 1) {
        MgActorPosGet(work->player->player->actor, &runnerPos);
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
    work->player->pos = hookPos;
    Hu3DModelPosSetV(work->player->player->actor->mdlId, &hookPos);
    MgActorPosSetRaw(work->player->player->actor, &hookPos);
    if (work->pos.y > 200.0f + lbl_1_data_C4[lbl_1_bss_8][work->player->blockNo].y) {
        fn_1_20C(obj, fn_1_B95C);
        return;
    }
}

void fn_1_B95C(OMOBJ *obj)
{
    M643_CARRIER *work = obj->data;
    HuVecF targetPos = lbl_1_data_C4[lbl_1_bss_8][work->player->blockNo];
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
    work->player->pos = hookPos;
    Hu3DModelPosSetV(work->player->player->actor->mdlId, &hookPos);
    MgActorPosSetRaw(work->player->player->actor, &hookPos);
    if (fabsf(work->pos.x - targetPos.x) < 10.0f && fabsf(work->pos.z - targetPos.z) < 10.0f) {
        work->player->fallF = 0;
        work->player->player->actor->velY = 0.0f;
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
        work->active = 0;
        work->carryF = 0;
        fn_1_20C(obj, fn_1_B21C);
        return;
    }
}

BOOL fn_1_BCB0(M643_PLAYER *work)
{
    s16 comDif = GwPlayerConf[work->no].comDif;
    s32 airF = MgPlayerModeAttrCheck(work->player, MGPLAYER_MODEATTR_AIR) ? 1 : 0;
    u32 colMesh;
    s32 blockNo;

    work->timer++;
    if (MgActorColMeshGet(work->player->actor, &colMesh) && !airF
        && (work->blockNo == 38 || work->blockNo == 37 || work->blockNo == 36 || work->blockNo == 35)) {
        MgPlayerComStkOn(work->player);
        MgActorVelYSet(work->player->actor, JumpVelYGet(work->player, 30000.0f));
        return 1;
    }
    if (work->comWait != 0) {
        work->comWait--;
    }
    if (MgActorColMeshGet(work->player->actor, &colMesh) && !airF) {
        blockNo = 0;
        if (work->timer % 10 == 0) {
            blockNo = fn_1_44C4(work, 380.0f + lbl_1_rodata_148[comDif] * frandf());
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
                MgActorVelYSet(work->player->actor, JumpVelYGet(work->player, 30000.0f));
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

s32 fn_1_C5B0(M643_GUNNER *work)
{
    M643_PLAYER *player = fn_1_1640(work->team);
    s16 comDif = GwPlayerConf[work->no].comDif;
    s32 fireF = 0;
    HuVecF camUp;
    HuVecF camTarget;
    HuVecF camPos;
    s16 max;
    s16 min;
    float rate;

    Hu3DCameraPosGet(lbl_1_rodata_60[work->team], &camPos, &camUp, &camTarget);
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
    if (work->comTargetNo == 0 || work->comRunnerBlockNo != player->blockNo) {
        work->comRunnerBlockNo = player->blockNo;
        work->comTargetNo = fn_1_6DE0(work, 380.0f);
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
