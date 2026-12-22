/* Retail keeps include/math.h out of this file: its .rodata has no sqrtf statics. */
#define _MATH_H
#include "REL/m669DLL/m669.h"
#include "string.h"

#include "datadir_enum.h"

/* @@HEAD@@ */

#ifndef M_PI
#define M_PI 3.141592653589793
#endif

double cos(double x);
double sin(double x);
double atan2(double y, double x);
int rand8(void);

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

extern inline double fabs(double x)
{
    return __fabs(x);
}

extern inline float fabsf(float x)
{
    return (float)fabs((double)x);
}

static inline float atan2f(float y, float x)
{
    return (float)atan2((double)y, (double)x);
}

/* .bss comes out in reverse definition order */
M669_BALLMAN *lbl_1_bss_CC;
M669_BALL *lbl_1_bss_3C[M669_BALL_MAX];
M669_GROUPMAN *lbl_1_bss_38;
M669_PLAYER *lbl_1_bss_2C[M669_GROUP_MAX];
M669_SOLO *lbl_1_bss_28;
M669_MARK *lbl_1_bss_1C[M669_GROUP_MAX];
M669_PLAYER *lbl_1_bss_C[4]; /* by player number; the single player's entry is an M669_SOLO */
s16 lbl_1_bss_A; /* group players done turning */
HUMC_CONTEXTID lbl_1_bss_8;

/* Zone centres */
const HuVecF lbl_1_rodata_90[M669_ZONE_MAX] = {
    { -600.0f, 0.0f, -600.0f },
    { -200.0f, 0.0f, -600.0f },
    { 200.0f, 0.0f, -600.0f },
    { 600.0f, 0.0f, -600.0f },
    { -600.0f, 0.0f, -200.0f },
    { -200.0f, 0.0f, -200.0f },
    { 200.0f, 0.0f, -200.0f },
    { 600.0f, 0.0f, -200.0f },
    { -600.0f, 0.0f, 200.0f },
    { -200.0f, 0.0f, 200.0f },
    { 200.0f, 0.0f, 200.0f },
    { 600.0f, 0.0f, 200.0f },
    { -600.0f, 0.0f, 600.0f },
    { -200.0f, 0.0f, 600.0f },
    { 200.0f, 0.0f, 600.0f },
    { 600.0f, 0.0f, 600.0f },
};

/* The balls' places at the start */
const HuVecF lbl_1_rodata_150[M669_BALL_MAX] = {
    { -375.0f, 0.0f, -600.0f },
    { -225.0f, 0.0f, -600.0f },
    { -75.0f, 0.0f, -600.0f },
    { 75.0f, 0.0f, -600.0f },
    { 225.0f, 0.0f, -600.0f },
    { 375.0f, 0.0f, -600.0f },
    { -375.0f, 0.0f, -450.0f },
    { -225.0f, 0.0f, -450.0f },
    { -75.0f, 0.0f, -450.0f },
    { 75.0f, 0.0f, -450.0f },
    { 225.0f, 0.0f, -450.0f },
    { 375.0f, 0.0f, -450.0f },
    { -375.0f, 0.0f, -300.0f },
    { -225.0f, 0.0f, -300.0f },
    { -75.0f, 0.0f, -300.0f },
    { 75.0f, 0.0f, -300.0f },
    { 225.0f, 0.0f, -300.0f },
    { 375.0f, 0.0f, -300.0f },
    { -375.0f, 0.0f, -150.0f },
    { -225.0f, 0.0f, -150.0f },
    { -75.0f, 0.0f, -150.0f },
    { 75.0f, 0.0f, -150.0f },
    { 225.0f, 0.0f, -150.0f },
    { 375.0f, 0.0f, -150.0f },
    { -375.0f, 0.0f, 0.0f },
    { -225.0f, 0.0f, 0.0f },
    { -75.0f, 0.0f, 0.0f },
    { 75.0f, 0.0f, 0.0f },
    { 225.0f, 0.0f, 0.0f },
    { 375.0f, 0.0f, 0.0f },
    { -375.0f, 0.0f, 150.0f },
    { -225.0f, 0.0f, 150.0f },
    { -75.0f, 0.0f, 150.0f },
    { 75.0f, 0.0f, 150.0f },
    { 225.0f, 0.0f, 150.0f },
    { 375.0f, 0.0f, 150.0f },
};

/* Day and night */
unsigned int lbl_1_data_28[2][6] = {
    {
        DATANUM(DATA_m669, 0x10),
        DATANUM(DATA_m669, 0x12),
        DATANUM(DATA_m669, 0x16),
        DATANUM(DATA_m669, 0x18),
        DATANUM(DATA_m669, 0x1A),
        DATANUM(DATA_m669, 0x14),
    },
    {
        DATANUM(DATA_m669, 0x11),
        DATANUM(DATA_m669, 0x13),
        DATANUM(DATA_m669, 0x17),
        DATANUM(DATA_m669, 0x19),
        DATANUM(DATA_m669, 0x1B),
        DATANUM(DATA_m669, 0x14),
    },
};

unsigned int lbl_1_data_58[4] = {
    DATANUM(DATA_m669, 0x08),
    DATANUM(DATA_m669, 0x09),
    DATANUM(DATA_m669, 0x0A),
    DATANUM(DATA_m669, 0x0B),
};

unsigned int lbl_1_data_68[6] = {
    DATANUM(DATA_m669, 0x01),
    DATANUM(DATA_m669, 0x02),
    DATANUM(DATA_m669, 0x03),
    DATANUM(DATA_m669, 0x04),
    DATANUM(DATA_m669, 0x05),
    DATANUM(DATA_m669, 0x06),
};

unsigned int lbl_1_data_80[19] = {
    DATANUM(DATA_mariomot, 0x00),
    DATANUM(DATA_mariomot, 0x01),
    DATANUM(DATA_mariomot, 0x02),
    DATANUM(DATA_mariomot, 0x03),
    DATANUM(DATA_mario, 0x88),
    DATANUM(DATA_mariomot, 0x05),
    DATANUM(DATA_mario, 0x59),
    DATANUM(DATA_mario, 0x81),
    DATANUM(DATA_mario, 0x81),
    DATANUM(DATA_mario, 0xB0),
    DATANUM(DATA_mariomot, 0x0F),
    DATANUM(DATA_mariomot, 0x10),
    DATANUM(DATA_mario, 0x1E),
    DATANUM(DATA_mario, 0x90),
    DATANUM(DATA_mariomot, 0x26),
    DATANUM(DATA_mariomot, 0x28),
    DATANUM(DATA_mariomot, 0x15),
    DATANUM(DATA_mariomot, 0x17),
    0,
};

HuVecF lbl_1_data_CC[M669_GROUP_MAX] = {
    { -630.0f, 135.0f, -910.0f },
    { 820.0f, 380.0f, -435.0f },
    { -550.0f, 380.0f, 1110.0f },
};

HuVecF lbl_1_data_F0[M669_GROUP_MAX] = {
    { -550.0f, 0.0f, 0.0f },
    { 516.83f, 0.0f, 188.11f },
    { 0.0f, 0.0f, 550.0f },
};

HuVecF lbl_1_data_114[M669_GROUP_MAX] = {
    { -1200.0f, 0.0f, 0.0f },
    { 1127.63f, 0.0f, 410.42f },
    { 0.0f, 0.0f, 1200.0f },
};

/* Camera positions and targets: start and game */
HuVecF lbl_1_data_138 = { 0.0f, 709.6183f, 1777.934f };
HuVecF lbl_1_data_144 = { 0.0f, 324.954f, 58.183f };
HuVecF lbl_1_data_150 = { 0.0f, 1579.4247f, 2891.4707f };
HuVecF lbl_1_data_15C = { 0.0f, 264.77008f, 121.68128f };

s16 lbl_1_data_168 = -1; /* winning group */

/* @@PART1@@ */
/* @@PART2@@ */
/* lbl_1_data_17E (s16, -1) follows fn_1_50D8's string in .data: define it here, with its first user */
/* @@END@@ */
