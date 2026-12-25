#define _MATH_H
#include "REL/m617dll/m617.h"

#define M_PI 3.141592653589793

double cos(double x);
double sin(double x);
double atan2(double y, double x);

extern int __float_nan[];
extern int __float_huge[];

#define INFINITY (*(float *)__float_huge)
#define NAN (*(float *)__float_nan)

/* fn_1_E1F0 calls an out-of-line copy of this. Retail has the copy after fn_1_1817C, at the end of the file;
   the compiler puts it right after fn_1_E1F0, so the file does not match although every function does. */
#pragma cplusplus on
extern inline double sqrt(double x)
{
    if (x > 0.0) {
        double guess = __frsqrte(x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        return x * guess;
    } else if (x == 0) {
        return 0;
    } else if (x) {
        return NAN;
    }
    return INFINITY;
}
#pragma cplusplus reset

/* .bss */
M617_DETOURWALL lbl_1_bss_38F0[M617_DETOURWALL_MAX];

/* The angle between two directions that lie on either side of 180 degrees. */
#define ANGLE_REV(x) (((x) < 0.0f) ? (180.0f + (x)) : (180.0f - (x)))
#define ANGLE_POS(x) (((x) < 0.0f) ? (360.0f + (x)) : (x))
#define ABS_F(x) (((x) > 0.0f) ? (x) : (-1.0f * (x)))

void fn_1_E1F0(void)
{
    float dirTbl[8][3] = {
        { 0.0f, 0.0f, 1.0f },
        { 45.0f, 1.0f, 1.0f },
        { 90.0f, 1.0f, 0.0f },
        { 135.0f, 1.0f, -1.0f },
        { 180.0f, 0.0f, -1.0f },
        { 225.0f, -1.0f, -1.0f },
        { 270.0f, -1.0f, 0.0f },
        { 315.0f, -1.0f, 1.0f }
    };
    M617_DETOUR detour;
    HuVecF pos;
    HuVecF dir;
    s16 waitRateTbl[4] = { 70, 60, 50, 20 };
    s16 waitTimeTbl[4] = { 30, 25, 20, 10 };
    s16 retryTbl[4] = { 10, 10, 10, 10 };
    s16 stealRateTbl[4] = { 70, 65, 60, 50 };
    s16 fastRateTbl[4] = { 45, 50, 55, 70 };
    float rangeTbl[4][3] = { { 150.0f, 100.0f, 50.0f }, { 210.0f, 140.0f, 70.0f }, { 240.0f, 160.0f, 80.0f }, { 300.0f, 200.0f, 100.0f } };
    s16 timeTbl[4][2] = { { 45, 5 }, { 35, 5 }, { 1, 1 }, { 1, 1 } };
    s16 i;
    s16 j;
    s16 k;
    s16 no;
    s16 dif;
    float angle;
    float dist;

    for (i = 0; i < 2; i++) {
        if (lbl_1_bss_AB0[i].comF != 0) {
            dif = lbl_1_bss_AB0[i].comDif;
            lbl_1_bss_AB0[i].comWaitRate = waitRateTbl[dif];
            lbl_1_bss_AB0[i].comWaitTime = waitTimeTbl[dif];
            lbl_1_bss_AB0[i].comRetryMax = retryTbl[dif];
            lbl_1_bss_AB0[i].comStealRate = stealRateTbl[dif];
            lbl_1_bss_AB0[i].comFastRate = fastRateTbl[dif];
            lbl_1_bss_AB0[i].comRange[0] = rangeTbl[dif][0];
            lbl_1_bss_AB0[i].comRange[1] = rangeTbl[dif][1];
            lbl_1_bss_AB0[i].comRange[2] = rangeTbl[dif][2];
            lbl_1_bss_AB0[i].comTimeMax = (timeTbl[dif][0] + frandmod(timeTbl[dif][1])) * 60;
        }
    }
    memset(lbl_1_bss_38F0, 0, sizeof(lbl_1_bss_38F0));
    for (i = 0; i < M617_DETOURWALL_MAX; i++) {
        for (j = 0; j < 4; j++) {
            lbl_1_bss_38F0[i].detour[j].side = -1;
            lbl_1_bss_38F0[i].detour[j].num = 1;
        }
    }
    if (lbl_1_bss_9C8.unk78 == 0) {
        lbl_1_bss_38F0[0].detour[1].side = 1;
        lbl_1_bss_38F0[0].detour[1].num = 2;
        lbl_1_bss_38F0[0].detour[1].dir[0].x = 1.0f;
        lbl_1_bss_38F0[0].detour[1].dir[0].y = 0.0f;
        lbl_1_bss_38F0[0].detour[1].dir[0].z = 1.0f;
        lbl_1_bss_38F0[0].detour[1].pos[0].x = -300.0f;
        lbl_1_bss_38F0[0].detour[1].pos[0].y = 0.0f;
        lbl_1_bss_38F0[0].detour[1].pos[0].z = -620.0f;
        lbl_1_bss_38F0[0].detour[1].dir[1].x = -1.0f;
        lbl_1_bss_38F0[0].detour[1].dir[1].y = 0.0f;
        lbl_1_bss_38F0[0].detour[1].dir[1].z = 1.0f;
        lbl_1_bss_38F0[0].detour[1].pos[1].x = -557.0f;
        lbl_1_bss_38F0[0].detour[1].pos[1].y = 0.0f;
        lbl_1_bss_38F0[0].detour[1].pos[1].z = -620.0f;
        lbl_1_bss_38F0[0].detour[2].side = 2;
        lbl_1_bss_38F0[0].detour[2].dir[0].x = -1.0f;
        lbl_1_bss_38F0[0].detour[2].dir[0].y = 0.0f;
        lbl_1_bss_38F0[0].detour[2].dir[0].z = 0.0f;
        lbl_1_bss_38F0[0].detour[2].pos[0].x = -370.0f;
        lbl_1_bss_38F0[0].detour[2].pos[0].y = 0.0f;
        lbl_1_bss_38F0[0].detour[2].pos[0].z = -44.0f;
        lbl_1_bss_38F0[0].detour[3].side = 3;
        lbl_1_bss_38F0[0].detour[3].dir[0].x = 1.0f;
        lbl_1_bss_38F0[0].detour[3].dir[0].y = 0.0f;
        lbl_1_bss_38F0[0].detour[3].dir[0].z = 0.0f;
        lbl_1_bss_38F0[0].detour[3].pos[0].x = -470.0f;
        lbl_1_bss_38F0[0].detour[3].pos[0].y = 0.0f;
        lbl_1_bss_38F0[0].detour[3].pos[0].z = -745.0f;
        lbl_1_bss_38F0[1].detour[0].side = 0;
        lbl_1_bss_38F0[1].detour[0].num = 2;
        lbl_1_bss_38F0[1].detour[0].dir[0].x = 1.0f;
        lbl_1_bss_38F0[1].detour[0].dir[0].y = 0.0f;
        lbl_1_bss_38F0[1].detour[0].dir[0].z = -1.0f;
        lbl_1_bss_38F0[1].detour[0].pos[0].x = -317.0f;
        lbl_1_bss_38F0[1].detour[0].pos[0].y = 0.0f;
        lbl_1_bss_38F0[1].detour[0].pos[0].z = -170.0f;
        lbl_1_bss_38F0[1].detour[0].dir[1].x = -1.0f;
        lbl_1_bss_38F0[1].detour[0].dir[1].y = 0.0f;
        lbl_1_bss_38F0[1].detour[0].dir[1].z = -1.0f;
        lbl_1_bss_38F0[1].detour[0].pos[1].x = -560.0f;
        lbl_1_bss_38F0[1].detour[0].pos[1].y = 0.0f;
        lbl_1_bss_38F0[1].detour[0].pos[1].z = -170.0f;
        lbl_1_bss_38F0[1].detour[2].side = 2;
        lbl_1_bss_38F0[1].detour[2].dir[0].x = -1.0f;
        lbl_1_bss_38F0[1].detour[2].dir[0].y = 0.0f;
        lbl_1_bss_38F0[1].detour[2].dir[0].z = 0.0f;
        lbl_1_bss_38F0[1].detour[2].pos[0].x = -420.0f;
        lbl_1_bss_38F0[1].detour[2].pos[0].y = 0.0f;
        lbl_1_bss_38F0[1].detour[2].pos[0].z = -44.0f;
        lbl_1_bss_38F0[1].detour[3].side = 3;
        lbl_1_bss_38F0[1].detour[3].dir[0].x = 1.0f;
        lbl_1_bss_38F0[1].detour[3].dir[0].y = 0.0f;
        lbl_1_bss_38F0[1].detour[3].dir[0].z = 0.0f;
        lbl_1_bss_38F0[1].detour[3].pos[0].x = -450.0f;
        lbl_1_bss_38F0[1].detour[3].pos[0].y = 0.0f;
        lbl_1_bss_38F0[1].detour[3].pos[0].z = -42.0f;
        lbl_1_bss_38F0[2].detour[0].side = 0;
        lbl_1_bss_38F0[2].detour[0].dir[0].x = 0.0f;
        lbl_1_bss_38F0[2].detour[0].dir[0].y = 0.0f;
        lbl_1_bss_38F0[2].detour[0].dir[0].z = -1.0f;
        lbl_1_bss_38F0[2].detour[0].pos[0].x = -700.0f;
        lbl_1_bss_38F0[2].detour[0].pos[0].y = 0.0f;
        lbl_1_bss_38F0[2].detour[0].pos[0].z = -370.0f;
        lbl_1_bss_38F0[2].detour[1].side = 1;
        lbl_1_bss_38F0[2].detour[1].dir[0].x = 0.0f;
        lbl_1_bss_38F0[2].detour[1].dir[0].y = 0.0f;
        lbl_1_bss_38F0[2].detour[1].dir[0].z = 1.0f;
        lbl_1_bss_38F0[2].detour[1].pos[0].x = -700.0f;
        lbl_1_bss_38F0[2].detour[1].pos[0].y = 0.0f;
        lbl_1_bss_38F0[2].detour[1].pos[0].z = -420.0f;
        lbl_1_bss_38F0[2].detour[2].side = 2;
        lbl_1_bss_38F0[2].detour[2].dir[0].x = -1.0f;
        lbl_1_bss_38F0[2].detour[2].dir[0].y = 0.0f;
        lbl_1_bss_38F0[2].detour[2].dir[0].z = 0.0f;
        lbl_1_bss_38F0[2].detour[2].pos[0].x = -370.0f;
        lbl_1_bss_38F0[2].detour[2].pos[0].y = 0.0f;
        lbl_1_bss_38F0[2].detour[2].pos[0].z = -44.0f;
        lbl_1_bss_38F0[2].detour[3].side = 3;
        lbl_1_bss_38F0[2].detour[3].num = 2;
        lbl_1_bss_38F0[2].detour[3].dir[0].x = 1.0f;
        lbl_1_bss_38F0[2].detour[3].dir[0].y = 0.0f;
        lbl_1_bss_38F0[2].detour[3].dir[0].z = -1.0f;
        lbl_1_bss_38F0[2].detour[3].pos[0].x = -610.0f;
        lbl_1_bss_38F0[2].detour[3].pos[0].y = 0.0f;
        lbl_1_bss_38F0[2].detour[3].pos[0].z = -550.0f;
        lbl_1_bss_38F0[2].detour[3].dir[1].x = 1.0f;
        lbl_1_bss_38F0[2].detour[3].dir[1].y = 0.0f;
        lbl_1_bss_38F0[2].detour[3].dir[1].z = 1.0f;
        lbl_1_bss_38F0[2].detour[3].pos[1].x = -610.0f;
        lbl_1_bss_38F0[2].detour[3].pos[1].y = 0.0f;
        lbl_1_bss_38F0[2].detour[3].pos[1].z = -256.0f;
        lbl_1_bss_38F0[3].detour[0].side = 0;
        lbl_1_bss_38F0[3].detour[0].num = 2;
        lbl_1_bss_38F0[3].detour[0].dir[0].x = 1.0f;
        lbl_1_bss_38F0[3].detour[0].dir[0].y = 0.0f;
        lbl_1_bss_38F0[3].detour[0].dir[0].z = -1.0f;
        lbl_1_bss_38F0[3].detour[0].pos[0].x = -15.0f;
        lbl_1_bss_38F0[3].detour[0].pos[0].y = 0.0f;
        lbl_1_bss_38F0[3].detour[0].pos[0].z = -650.0f;
        lbl_1_bss_38F0[3].detour[0].dir[1].x = -1.0f;
        lbl_1_bss_38F0[3].detour[0].dir[1].y = 0.0f;
        lbl_1_bss_38F0[3].detour[0].dir[1].z = -1.0f;
        lbl_1_bss_38F0[3].detour[0].pos[1].x = -267.0f;
        lbl_1_bss_38F0[3].detour[0].pos[1].y = 0.0f;
        lbl_1_bss_38F0[3].detour[0].pos[1].z = -650.0f;
        lbl_1_bss_38F0[3].detour[2].side = 2;
        lbl_1_bss_38F0[3].detour[2].dir[0].x = -1.0f;
        lbl_1_bss_38F0[3].detour[2].dir[0].y = 0.0f;
        lbl_1_bss_38F0[3].detour[2].dir[0].z = 1.0f;
        lbl_1_bss_38F0[3].detour[2].pos[0].x = -120.0f;
        lbl_1_bss_38F0[3].detour[2].pos[0].y = 0.0f;
        lbl_1_bss_38F0[3].detour[2].pos[0].z = -550.0f;
        lbl_1_bss_38F0[3].detour[3].side = 3;
        lbl_1_bss_38F0[3].detour[3].dir[0].x = 1.0f;
        lbl_1_bss_38F0[3].detour[3].dir[0].y = 0.0f;
        lbl_1_bss_38F0[3].detour[3].dir[0].z = 0.0f;
        lbl_1_bss_38F0[3].detour[3].pos[0].x = -180.0f;
        lbl_1_bss_38F0[3].detour[3].pos[0].y = 0.0f;
        lbl_1_bss_38F0[3].detour[3].pos[0].z = -550.0f;
        lbl_1_bss_38F0[4].detour[0].side = 0;
        lbl_1_bss_38F0[4].detour[0].num = 2;
        lbl_1_bss_38F0[4].detour[0].dir[0].x = 1.0f;
        lbl_1_bss_38F0[4].detour[0].dir[0].y = 0.0f;
        lbl_1_bss_38F0[4].detour[0].dir[0].z = -1.0f;
        lbl_1_bss_38F0[4].detour[0].pos[0].x = 635.0f;
        lbl_1_bss_38F0[4].detour[0].pos[0].y = 0.0f;
        lbl_1_bss_38F0[4].detour[0].pos[0].z = -430.0f;
        lbl_1_bss_38F0[4].detour[0].dir[1].x = -1.0f;
        lbl_1_bss_38F0[4].detour[0].dir[1].y = 0.0f;
        lbl_1_bss_38F0[4].detour[0].dir[1].z = -1.0f;
        lbl_1_bss_38F0[4].detour[0].pos[1].x = 162.0f;
        lbl_1_bss_38F0[4].detour[0].pos[1].y = 0.0f;
        lbl_1_bss_38F0[4].detour[0].pos[1].z = -430.0f;
        lbl_1_bss_38F0[4].detour[1].side = 1;
        lbl_1_bss_38F0[4].detour[1].dir[0].x = 0.0f;
        lbl_1_bss_38F0[4].detour[1].dir[0].y = 0.0f;
        lbl_1_bss_38F0[4].detour[1].dir[0].z = 1.0f;
        lbl_1_bss_38F0[4].detour[1].pos[0].x = 156.0f;
        lbl_1_bss_38F0[4].detour[1].pos[0].y = 0.0f;
        lbl_1_bss_38F0[4].detour[1].pos[0].z = -480.0f;
        lbl_1_bss_38F0[4].detour[3].side = 3;
        lbl_1_bss_38F0[4].detour[3].num = 2;
        lbl_1_bss_38F0[4].detour[3].dir[0].x = 1.0f;
        lbl_1_bss_38F0[4].detour[3].dir[0].y = 0.0f;
        lbl_1_bss_38F0[4].detour[3].dir[0].z = -1.0f;
        lbl_1_bss_38F0[4].detour[3].pos[0].x = 260.0f;
        lbl_1_bss_38F0[4].detour[3].pos[0].y = 0.0f;
        lbl_1_bss_38F0[4].detour[3].pos[0].z = -600.0f;
        lbl_1_bss_38F0[4].detour[3].dir[1].x = 1.0f;
        lbl_1_bss_38F0[4].detour[3].dir[1].y = 0.0f;
        lbl_1_bss_38F0[4].detour[3].dir[1].z = 1.0f;
        lbl_1_bss_38F0[4].detour[3].pos[1].x = 260.0f;
        lbl_1_bss_38F0[4].detour[3].pos[1].y = 0.0f;
        lbl_1_bss_38F0[4].detour[3].pos[1].z = -303.0f;
        lbl_1_bss_38F0[5].detour[0].side = 0;
        lbl_1_bss_38F0[5].detour[0].num = 2;
        lbl_1_bss_38F0[5].detour[0].dir[0].x = 1.0f;
        lbl_1_bss_38F0[5].detour[0].dir[0].y = 0.0f;
        lbl_1_bss_38F0[5].detour[0].dir[0].z = -1.0f;
        lbl_1_bss_38F0[5].detour[0].pos[0].x = 635.0f;
        lbl_1_bss_38F0[5].detour[0].pos[0].y = 0.0f;
        lbl_1_bss_38F0[5].detour[0].pos[0].z = -430.0f;
        lbl_1_bss_38F0[5].detour[0].dir[1].x = -1.0f;
        lbl_1_bss_38F0[5].detour[0].dir[1].y = 0.0f;
        lbl_1_bss_38F0[5].detour[0].dir[1].z = -1.0f;
        lbl_1_bss_38F0[5].detour[0].pos[1].x = 162.0f;
        lbl_1_bss_38F0[5].detour[0].pos[1].y = 0.0f;
        lbl_1_bss_38F0[5].detour[0].pos[1].z = -430.0f;
        lbl_1_bss_38F0[5].detour[1].side = 1;
        lbl_1_bss_38F0[5].detour[1].num = 2;
        lbl_1_bss_38F0[5].detour[1].dir[0].x = 1.0f;
        lbl_1_bss_38F0[5].detour[1].dir[0].y = 0.0f;
        lbl_1_bss_38F0[5].detour[1].dir[0].z = 1.0f;
        lbl_1_bss_38F0[5].detour[1].pos[0].x = 624.0f;
        lbl_1_bss_38F0[5].detour[1].pos[0].y = 0.0f;
        lbl_1_bss_38F0[5].detour[1].pos[0].z = -635.0f;
        lbl_1_bss_38F0[5].detour[1].dir[1].x = -1.0f;
        lbl_1_bss_38F0[5].detour[1].dir[1].y = 0.0f;
        lbl_1_bss_38F0[5].detour[1].dir[1].z = 1.0f;
        lbl_1_bss_38F0[5].detour[1].pos[1].x = 400.0f;
        lbl_1_bss_38F0[5].detour[1].pos[1].y = 0.0f;
        lbl_1_bss_38F0[5].detour[1].pos[1].z = -635.0f;
        lbl_1_bss_38F0[5].detour[2].side = 2;
        lbl_1_bss_38F0[5].detour[2].num = 2;
        lbl_1_bss_38F0[5].detour[2].dir[0].x = -1.0f;
        lbl_1_bss_38F0[5].detour[2].dir[0].y = 0.0f;
        lbl_1_bss_38F0[5].detour[2].dir[0].z = 1.0f;
        lbl_1_bss_38F0[5].detour[2].pos[0].x = 500.0f;
        lbl_1_bss_38F0[5].detour[2].pos[0].y = 0.0f;
        lbl_1_bss_38F0[5].detour[2].pos[0].z = -338.0f;
        lbl_1_bss_38F0[5].detour[2].dir[1].x = -1.0f;
        lbl_1_bss_38F0[5].detour[2].dir[1].y = 0.0f;
        lbl_1_bss_38F0[5].detour[2].dir[1].z = -1.0f;
        lbl_1_bss_38F0[5].detour[2].pos[1].x = 500.0f;
        lbl_1_bss_38F0[5].detour[2].pos[1].y = 0.0f;
        lbl_1_bss_38F0[5].detour[2].pos[1].z = -770.0f;
        lbl_1_bss_38F0[5].detour[3].side = 3;
        lbl_1_bss_38F0[5].detour[3].dir[0].x = 1.0f;
        lbl_1_bss_38F0[5].detour[3].dir[0].y = 0.0f;
        lbl_1_bss_38F0[5].detour[3].dir[0].z = 0.0f;
        lbl_1_bss_38F0[5].detour[3].pos[0].x = 489.0f;
        lbl_1_bss_38F0[5].detour[3].pos[0].y = 0.0f;
        lbl_1_bss_38F0[5].detour[3].pos[0].z = -770.0f;
        lbl_1_bss_38F0[6].detour[0].side = 0;
        lbl_1_bss_38F0[6].detour[0].dir[0].x = 0.0f;
        lbl_1_bss_38F0[6].detour[0].dir[0].y = 0.0f;
        lbl_1_bss_38F0[6].detour[0].dir[0].z = -1.0f;
        lbl_1_bss_38F0[6].detour[0].pos[0].x = -222.0f;
        lbl_1_bss_38F0[6].detour[0].pos[0].y = 0.0f;
        lbl_1_bss_38F0[6].detour[0].pos[0].z = 320.0f;
        lbl_1_bss_38F0[6].detour[1].side = 1;
        lbl_1_bss_38F0[6].detour[1].dir[0].x = 0.0f;
        lbl_1_bss_38F0[6].detour[1].dir[0].y = 0.0f;
        lbl_1_bss_38F0[6].detour[1].dir[0].z = 1.0f;
        lbl_1_bss_38F0[6].detour[1].pos[0].x = -412.0f;
        lbl_1_bss_38F0[6].detour[1].pos[0].y = 0.0f;
        lbl_1_bss_38F0[6].detour[1].pos[0].z = -47.0f;
        lbl_1_bss_38F0[7].detour[0].side = 0;
        lbl_1_bss_38F0[7].detour[0].dir[0].x = 0.0f;
        lbl_1_bss_38F0[7].detour[0].dir[0].y = 0.0f;
        lbl_1_bss_38F0[7].detour[0].dir[0].z = -1.0f;
        lbl_1_bss_38F0[7].detour[0].pos[0].x = -255.0f;
        lbl_1_bss_38F0[7].detour[0].pos[0].y = 0.0f;
        lbl_1_bss_38F0[7].detour[0].pos[0].z = 320.0f;
        lbl_1_bss_38F0[7].detour[1].side = 1;
        lbl_1_bss_38F0[7].detour[1].dir[0].x = 0.0f;
        lbl_1_bss_38F0[7].detour[1].dir[0].y = 0.0f;
        lbl_1_bss_38F0[7].detour[1].dir[0].z = 1.0f;
        lbl_1_bss_38F0[7].detour[1].pos[0].x = -412.0f;
        lbl_1_bss_38F0[7].detour[1].pos[0].y = 0.0f;
        lbl_1_bss_38F0[7].detour[1].pos[0].z = -47.0f;
        lbl_1_bss_38F0[8].detour[0].side = 0;
        lbl_1_bss_38F0[8].detour[0].dir[0].x = 0.0f;
        lbl_1_bss_38F0[8].detour[0].dir[0].y = 0.0f;
        lbl_1_bss_38F0[8].detour[0].dir[0].z = -1.0f;
        lbl_1_bss_38F0[8].detour[0].pos[0].x = -270.0f;
        lbl_1_bss_38F0[8].detour[0].pos[0].y = 0.0f;
        lbl_1_bss_38F0[8].detour[0].pos[0].z = 280.0f;
        lbl_1_bss_38F0[8].detour[1].side = 1;
        lbl_1_bss_38F0[8].detour[1].num = 2;
        lbl_1_bss_38F0[8].detour[1].dir[0].x = 1.0f;
        lbl_1_bss_38F0[8].detour[1].dir[0].y = 0.0f;
        lbl_1_bss_38F0[8].detour[1].dir[0].z = 1.0f;
        lbl_1_bss_38F0[8].detour[1].pos[0].x = -292.0f;
        lbl_1_bss_38F0[8].detour[1].pos[0].y = 0.0f;
        lbl_1_bss_38F0[8].detour[1].pos[0].z = 120.0f;
        lbl_1_bss_38F0[8].detour[1].dir[1].x = -1.0f;
        lbl_1_bss_38F0[8].detour[1].dir[1].y = 0.0f;
        lbl_1_bss_38F0[8].detour[1].dir[1].z = 1.0f;
        lbl_1_bss_38F0[8].detour[1].pos[1].x = -560.0f;
        lbl_1_bss_38F0[8].detour[1].pos[1].y = 0.0f;
        lbl_1_bss_38F0[8].detour[1].pos[1].z = 120.0f;
        lbl_1_bss_38F0[8].detour[2].side = 2;
        lbl_1_bss_38F0[8].detour[2].num = 2;
        lbl_1_bss_38F0[8].detour[2].dir[0].x = -1.0f;
        lbl_1_bss_38F0[8].detour[2].dir[0].y = 0.0f;
        lbl_1_bss_38F0[8].detour[2].dir[0].z = -1.0f;
        lbl_1_bss_38F0[8].detour[2].pos[0].x = -400.0f;
        lbl_1_bss_38F0[8].detour[2].pos[0].y = 0.0f;
        lbl_1_bss_38F0[8].detour[2].pos[0].z = 5.0f;
        lbl_1_bss_38F0[8].detour[2].dir[1].x = -1.0f;
        lbl_1_bss_38F0[8].detour[2].dir[1].y = 0.0f;
        lbl_1_bss_38F0[8].detour[2].dir[1].z = 1.0f;
        lbl_1_bss_38F0[8].detour[2].pos[1].x = -400.0f;
        lbl_1_bss_38F0[8].detour[2].pos[1].y = 0.0f;
        lbl_1_bss_38F0[8].detour[2].pos[1].z = 419.0f;
        lbl_1_bss_38F0[8].detour[3].side = 3;
        lbl_1_bss_38F0[8].detour[3].dir[0].x = 1.0f;
        lbl_1_bss_38F0[8].detour[3].dir[0].y = 0.0f;
        lbl_1_bss_38F0[8].detour[3].dir[0].z = 0.0f;
        lbl_1_bss_38F0[8].detour[3].pos[0].x = -437.0f;
        lbl_1_bss_38F0[8].detour[3].pos[0].y = 0.0f;
        lbl_1_bss_38F0[8].detour[3].pos[0].z = -66.0f;
        lbl_1_bss_38F0[9].detour[0].side = 0;
        lbl_1_bss_38F0[9].detour[0].dir[0].x = 0.0f;
        lbl_1_bss_38F0[9].detour[0].dir[0].y = 0.0f;
        lbl_1_bss_38F0[9].detour[0].dir[0].z = -1.0f;
        lbl_1_bss_38F0[9].detour[0].pos[0].x = -315.0f;
        lbl_1_bss_38F0[9].detour[0].pos[0].y = 0.0f;
        lbl_1_bss_38F0[9].detour[0].pos[0].z = -90.0f;
        lbl_1_bss_38F0[9].detour[1].side = 1;
        lbl_1_bss_38F0[9].detour[1].dir[0].x = 0.0f;
        lbl_1_bss_38F0[9].detour[1].dir[0].y = 0.0f;
        lbl_1_bss_38F0[9].detour[1].dir[0].z = 1.0f;
        lbl_1_bss_38F0[9].detour[1].pos[0].x = -303.0f;
        lbl_1_bss_38F0[9].detour[1].pos[0].y = 0.0f;
        lbl_1_bss_38F0[9].detour[1].pos[0].z = -140.0f;
        lbl_1_bss_38F0[9].detour[3].side = 3;
        lbl_1_bss_38F0[9].detour[3].num = 2;
        lbl_1_bss_38F0[9].detour[3].dir[0].x = 1.0f;
        lbl_1_bss_38F0[9].detour[3].dir[0].y = 0.0f;
        lbl_1_bss_38F0[9].detour[3].dir[0].z = 1.0f;
        lbl_1_bss_38F0[9].detour[3].pos[0].x = -170.0f;
        lbl_1_bss_38F0[9].detour[3].pos[0].y = 0.0f;
        lbl_1_bss_38F0[9].detour[3].pos[0].z = -32.0f;
        lbl_1_bss_38F0[9].detour[3].dir[1].x = 1.0f;
        lbl_1_bss_38F0[9].detour[3].dir[1].y = 0.0f;
        lbl_1_bss_38F0[9].detour[3].dir[1].z = -1.0f;
        lbl_1_bss_38F0[9].detour[3].pos[1].x = -170.0f;
        lbl_1_bss_38F0[9].detour[3].pos[1].y = 0.0f;
        lbl_1_bss_38F0[9].detour[3].pos[1].z = -225.0f;
        lbl_1_bss_38F0[10].detour[0].side = 0;
        lbl_1_bss_38F0[10].detour[0].num = 2;
        lbl_1_bss_38F0[10].detour[0].dir[0].x = 1.0f;
        lbl_1_bss_38F0[10].detour[0].dir[0].y = 0.0f;
        lbl_1_bss_38F0[10].detour[0].dir[0].z = -1.0f;
        lbl_1_bss_38F0[10].detour[0].pos[0].x = 413.0f;
        lbl_1_bss_38F0[10].detour[0].pos[0].y = 0.0f;
        lbl_1_bss_38F0[10].detour[0].pos[0].z = -90.0f;
        lbl_1_bss_38F0[10].detour[0].dir[1].x = -1.0f;
        lbl_1_bss_38F0[10].detour[0].dir[1].y = 0.0f;
        lbl_1_bss_38F0[10].detour[0].dir[1].z = -1.0f;
        lbl_1_bss_38F0[10].detour[0].pos[1].x = -274.0f;
        lbl_1_bss_38F0[10].detour[0].pos[1].y = 0.0f;
        lbl_1_bss_38F0[10].detour[0].pos[1].z = -90.0f;
        lbl_1_bss_38F0[10].detour[1].side = 1;
        lbl_1_bss_38F0[10].detour[1].dir[0].x = 0.0f;
        lbl_1_bss_38F0[10].detour[1].dir[0].y = 0.0f;
        lbl_1_bss_38F0[10].detour[1].dir[0].z = 1.0f;
        lbl_1_bss_38F0[10].detour[1].pos[0].x = 410.0f;
        lbl_1_bss_38F0[10].detour[1].pos[0].y = 0.0f;
        lbl_1_bss_38F0[10].detour[1].pos[0].z = -140.0f;
        lbl_1_bss_38F0[10].detour[2].side = 2;
        lbl_1_bss_38F0[10].detour[2].num = 2;
        lbl_1_bss_38F0[10].detour[2].dir[0].x = -1.0f;
        lbl_1_bss_38F0[10].detour[2].dir[0].y = 0.0f;
        lbl_1_bss_38F0[10].detour[2].dir[0].z = 1.0f;
        lbl_1_bss_38F0[10].detour[2].pos[0].x = 280.0f;
        lbl_1_bss_38F0[10].detour[2].pos[0].y = 0.0f;
        lbl_1_bss_38F0[10].detour[2].pos[0].z = 1.0f;
        lbl_1_bss_38F0[10].detour[2].dir[1].x = -1.0f;
        lbl_1_bss_38F0[10].detour[2].dir[1].y = 0.0f;
        lbl_1_bss_38F0[10].detour[2].dir[1].z = -1.0f;
        lbl_1_bss_38F0[10].detour[2].pos[1].x = 280.0f;
        lbl_1_bss_38F0[10].detour[2].pos[1].y = 0.0f;
        lbl_1_bss_38F0[10].detour[2].pos[1].z = -246.0f;
        lbl_1_bss_38F0[11].detour[0].side = 0;
        lbl_1_bss_38F0[11].detour[0].num = 2;
        lbl_1_bss_38F0[11].detour[0].dir[0].x = 1.0f;
        lbl_1_bss_38F0[11].detour[0].dir[0].y = 0.0f;
        lbl_1_bss_38F0[11].detour[0].dir[0].z = -1.0f;
        lbl_1_bss_38F0[11].detour[0].pos[0].x = 413.0f;
        lbl_1_bss_38F0[11].detour[0].pos[0].y = 0.0f;
        lbl_1_bss_38F0[11].detour[0].pos[0].z = -90.0f;
        lbl_1_bss_38F0[11].detour[0].dir[1].x = -1.0f;
        lbl_1_bss_38F0[11].detour[0].dir[1].y = 0.0f;
        lbl_1_bss_38F0[11].detour[0].dir[1].z = -1.0f;
        lbl_1_bss_38F0[11].detour[0].pos[1].x = -274.0f;
        lbl_1_bss_38F0[11].detour[0].pos[1].y = 0.0f;
        lbl_1_bss_38F0[11].detour[0].pos[1].z = -90.0f;
        lbl_1_bss_38F0[11].detour[1].side = 1;
        lbl_1_bss_38F0[11].detour[1].num = 2;
        lbl_1_bss_38F0[11].detour[1].dir[0].x = 1.0f;
        lbl_1_bss_38F0[11].detour[1].dir[0].y = 0.0f;
        lbl_1_bss_38F0[11].detour[1].dir[0].z = 1.0f;
        lbl_1_bss_38F0[11].detour[1].pos[0].x = 195.0f;
        lbl_1_bss_38F0[11].detour[1].pos[0].y = 0.0f;
        lbl_1_bss_38F0[11].detour[1].pos[0].z = -300.0f;
        lbl_1_bss_38F0[11].detour[1].dir[1].x = -1.0f;
        lbl_1_bss_38F0[11].detour[1].dir[1].y = 0.0f;
        lbl_1_bss_38F0[11].detour[1].dir[1].z = 1.0f;
        lbl_1_bss_38F0[11].detour[1].pos[1].x = -44.0f;
        lbl_1_bss_38F0[11].detour[1].pos[1].y = 0.0f;
        lbl_1_bss_38F0[11].detour[1].pos[1].z = -300.0f;
        lbl_1_bss_38F0[11].detour[2].side = 2;
        lbl_1_bss_38F0[11].detour[2].dir[0].x = -1.0f;
        lbl_1_bss_38F0[11].detour[2].dir[0].y = 0.0f;
        lbl_1_bss_38F0[11].detour[2].dir[0].z = 0.0f;
        lbl_1_bss_38F0[11].detour[2].pos[0].x = 80.0f;
        lbl_1_bss_38F0[11].detour[2].pos[0].y = 0.0f;
        lbl_1_bss_38F0[11].detour[2].pos[0].z = -444.0f;
        lbl_1_bss_38F0[11].detour[3].side = 3;
        lbl_1_bss_38F0[11].detour[3].dir[0].x = 1.0f;
        lbl_1_bss_38F0[11].detour[3].dir[0].y = 0.0f;
        lbl_1_bss_38F0[11].detour[3].dir[0].z = 0.0f;
        lbl_1_bss_38F0[11].detour[3].pos[0].x = 37.0f;
        lbl_1_bss_38F0[11].detour[3].pos[0].y = 0.0f;
        lbl_1_bss_38F0[11].detour[3].pos[0].z = -459.0f;
        lbl_1_bss_38F0[12].detour[0].side = 0;
        lbl_1_bss_38F0[12].detour[0].num = 2;
        lbl_1_bss_38F0[12].detour[0].dir[0].x = 1.0f;
        lbl_1_bss_38F0[12].detour[0].dir[0].y = 0.0f;
        lbl_1_bss_38F0[12].detour[0].dir[0].z = -1.0f;
        lbl_1_bss_38F0[12].detour[0].pos[0].x = 267.0f;
        lbl_1_bss_38F0[12].detour[0].pos[0].y = 0.0f;
        lbl_1_bss_38F0[12].detour[0].pos[0].z = 350.0f;
        lbl_1_bss_38F0[12].detour[0].dir[1].x = -1.0f;
        lbl_1_bss_38F0[12].detour[0].dir[1].y = 0.0f;
        lbl_1_bss_38F0[12].detour[0].dir[1].z = -1.0f;
        lbl_1_bss_38F0[12].detour[0].pos[1].x = -215.0f;
        lbl_1_bss_38F0[12].detour[0].pos[1].y = 0.0f;
        lbl_1_bss_38F0[12].detour[0].pos[1].z = 390.0f;
        lbl_1_bss_38F0[12].detour[1].side = 1;
        lbl_1_bss_38F0[12].detour[1].dir[0].x = 0.0f;
        lbl_1_bss_38F0[12].detour[1].dir[0].y = 0.0f;
        lbl_1_bss_38F0[12].detour[1].dir[0].z = 1.0f;
        lbl_1_bss_38F0[12].detour[1].pos[0].x = 274.0f;
        lbl_1_bss_38F0[12].detour[1].pos[0].y = 0.0f;
        lbl_1_bss_38F0[12].detour[1].pos[0].z = 370.0f;
        lbl_1_bss_38F0[12].detour[2].side = 2;
        lbl_1_bss_38F0[12].detour[2].num = 2;
        lbl_1_bss_38F0[12].detour[2].dir[0].x = -1.0f;
        lbl_1_bss_38F0[12].detour[2].dir[0].y = 0.0f;
        lbl_1_bss_38F0[12].detour[2].dir[0].z = 1.0f;
        lbl_1_bss_38F0[12].detour[2].pos[0].x = 140.0f;
        lbl_1_bss_38F0[12].detour[2].pos[0].y = 0.0f;
        lbl_1_bss_38F0[12].detour[2].pos[0].z = 466.0f;
        lbl_1_bss_38F0[12].detour[2].dir[1].x = -1.0f;
        lbl_1_bss_38F0[12].detour[2].dir[1].y = 0.0f;
        lbl_1_bss_38F0[12].detour[2].dir[1].z = -1.0f;
        lbl_1_bss_38F0[12].detour[2].pos[1].x = 140.0f;
        lbl_1_bss_38F0[12].detour[2].pos[1].y = 0.0f;
        lbl_1_bss_38F0[12].detour[2].pos[1].z = 195.0f;
        lbl_1_bss_38F0[13].detour[0].side = 0;
        lbl_1_bss_38F0[13].detour[0].num = 2;
        lbl_1_bss_38F0[13].detour[0].dir[0].x = 1.0f;
        lbl_1_bss_38F0[13].detour[0].dir[0].y = 0.0f;
        lbl_1_bss_38F0[13].detour[0].dir[0].z = -1.0f;
        lbl_1_bss_38F0[13].detour[0].pos[0].x = 267.0f;
        lbl_1_bss_38F0[13].detour[0].pos[0].y = 0.0f;
        lbl_1_bss_38F0[13].detour[0].pos[0].z = 350.0f;
        lbl_1_bss_38F0[13].detour[0].dir[1].x = -1.0f;
        lbl_1_bss_38F0[13].detour[0].dir[1].y = 0.0f;
        lbl_1_bss_38F0[13].detour[0].dir[1].z = -1.0f;
        lbl_1_bss_38F0[13].detour[0].pos[1].x = -215.0f;
        lbl_1_bss_38F0[13].detour[0].pos[1].y = 0.0f;
        lbl_1_bss_38F0[13].detour[0].pos[1].z = 390.0f;
        lbl_1_bss_38F0[13].detour[1].side = 1;
        lbl_1_bss_38F0[13].detour[1].num = 2;
        lbl_1_bss_38F0[13].detour[1].dir[0].x = 1.0f;
        lbl_1_bss_38F0[13].detour[1].dir[0].y = 0.0f;
        lbl_1_bss_38F0[13].detour[1].dir[0].z = 1.0f;
        lbl_1_bss_38F0[13].detour[1].pos[0].x = 32.0f;
        lbl_1_bss_38F0[13].detour[1].pos[0].y = 0.0f;
        lbl_1_bss_38F0[13].detour[1].pos[0].z = 130.0f;
        lbl_1_bss_38F0[13].detour[1].dir[1].x = -1.0f;
        lbl_1_bss_38F0[13].detour[1].dir[1].y = 0.0f;
        lbl_1_bss_38F0[13].detour[1].dir[1].z = 1.0f;
        lbl_1_bss_38F0[13].detour[1].pos[1].x = -168.0f;
        lbl_1_bss_38F0[13].detour[1].pos[1].y = 0.0f;
        lbl_1_bss_38F0[13].detour[1].pos[1].z = 130.0f;
        lbl_1_bss_38F0[13].detour[2].side = 2;
        lbl_1_bss_38F0[13].detour[2].dir[0].x = -1.0f;
        lbl_1_bss_38F0[13].detour[2].dir[0].y = 0.0f;
        lbl_1_bss_38F0[13].detour[2].dir[0].z = 0.0f;
        lbl_1_bss_38F0[13].detour[2].pos[0].x = -60.0f;
        lbl_1_bss_38F0[13].detour[2].pos[0].y = 0.0f;
        lbl_1_bss_38F0[13].detour[2].pos[0].z = -20.0f;
        lbl_1_bss_38F0[13].detour[3].side = 3;
        lbl_1_bss_38F0[13].detour[3].dir[0].x = 1.0f;
        lbl_1_bss_38F0[13].detour[3].dir[0].y = 0.0f;
        lbl_1_bss_38F0[13].detour[3].dir[0].z = 0.0f;
        lbl_1_bss_38F0[13].detour[3].pos[0].x = -110.0f;
        lbl_1_bss_38F0[13].detour[3].pos[0].y = 0.0f;
        lbl_1_bss_38F0[13].detour[3].pos[0].z = -10.0f;
        lbl_1_bss_38F0[14].detour[0].side = 0;
        lbl_1_bss_38F0[14].detour[0].dir[0].x = 0.0f;
        lbl_1_bss_38F0[14].detour[0].dir[0].y = 0.0f;
        lbl_1_bss_38F0[14].detour[0].dir[0].z = -1.0f;
        lbl_1_bss_38F0[14].detour[0].pos[0].x = 220.0f;
        lbl_1_bss_38F0[14].detour[0].pos[0].y = 0.0f;
        lbl_1_bss_38F0[14].detour[0].pos[0].z = 365.0f;
        lbl_1_bss_38F0[14].detour[1].side = 1;
        lbl_1_bss_38F0[14].detour[1].dir[0].x = 0.0f;
        lbl_1_bss_38F0[14].detour[1].dir[0].y = 0.0f;
        lbl_1_bss_38F0[14].detour[1].dir[0].z = 1.0f;
        lbl_1_bss_38F0[14].detour[1].pos[0].x = 468.0f;
        lbl_1_bss_38F0[14].detour[1].pos[0].y = 0.0f;
        lbl_1_bss_38F0[14].detour[1].pos[0].z = 40.0f;
        lbl_1_bss_38F0[15].detour[1].side = 1;
        lbl_1_bss_38F0[15].detour[1].dir[0].x = 0.0f;
        lbl_1_bss_38F0[15].detour[1].dir[0].y = 0.0f;
        lbl_1_bss_38F0[15].detour[1].dir[0].z = 1.0f;
        lbl_1_bss_38F0[15].detour[1].pos[0].x = 468.0f;
        lbl_1_bss_38F0[15].detour[1].pos[0].y = 0.0f;
        lbl_1_bss_38F0[15].detour[1].pos[0].z = 40.0f;
        lbl_1_bss_38F0[15].detour[2].side = 2;
        lbl_1_bss_38F0[15].detour[2].dir[0].x = -1.0f;
        lbl_1_bss_38F0[15].detour[2].dir[0].y = 0.0f;
        lbl_1_bss_38F0[15].detour[2].dir[0].z = 0.0f;
        lbl_1_bss_38F0[15].detour[2].pos[0].x = 600.0f;
        lbl_1_bss_38F0[15].detour[2].pos[0].y = 0.0f;
        lbl_1_bss_38F0[15].detour[2].pos[0].z = 417.0f;
        lbl_1_bss_38F0[15].detour[3].side = 3;
        lbl_1_bss_38F0[15].detour[3].num = 2;
        lbl_1_bss_38F0[15].detour[3].dir[0].x = 1.0f;
        lbl_1_bss_38F0[15].detour[3].dir[0].y = 0.0f;
        lbl_1_bss_38F0[15].detour[3].dir[0].z = 1.0f;
        lbl_1_bss_38F0[15].detour[3].pos[0].x = 283.0f;
        lbl_1_bss_38F0[15].detour[3].pos[0].y = 0.0f;
        lbl_1_bss_38F0[15].detour[3].pos[0].z = 480.0f;
        lbl_1_bss_38F0[15].detour[3].dir[1].x = 1.0f;
        lbl_1_bss_38F0[15].detour[3].dir[1].y = 0.0f;
        lbl_1_bss_38F0[15].detour[3].dir[1].z = -1.0f;
        lbl_1_bss_38F0[15].detour[3].pos[1].x = 560.0f;
        lbl_1_bss_38F0[15].detour[3].pos[1].y = 0.0f;
        lbl_1_bss_38F0[15].detour[3].pos[1].z = -150.0f;
        lbl_1_bss_38F0[16].detour[0].side = 0;
        lbl_1_bss_38F0[16].detour[0].num = 2;
        lbl_1_bss_38F0[16].detour[0].dir[0].x = 1.0f;
        lbl_1_bss_38F0[16].detour[0].dir[0].y = 0.0f;
        lbl_1_bss_38F0[16].detour[0].dir[0].z = -1.0f;
        lbl_1_bss_38F0[16].detour[0].pos[0].x = 710.0f;
        lbl_1_bss_38F0[16].detour[0].pos[0].y = 0.0f;
        lbl_1_bss_38F0[16].detour[0].pos[0].z = 290.0f;
        lbl_1_bss_38F0[16].detour[0].dir[1].x = -1.0f;
        lbl_1_bss_38F0[16].detour[0].dir[1].y = 0.0f;
        lbl_1_bss_38F0[16].detour[0].dir[1].z = -1.0f;
        lbl_1_bss_38F0[16].detour[0].pos[1].x = 305.0f;
        lbl_1_bss_38F0[16].detour[0].pos[1].y = 0.0f;
        lbl_1_bss_38F0[16].detour[0].pos[1].z = 290.0f;
        lbl_1_bss_38F0[16].detour[1].side = 1;
        lbl_1_bss_38F0[16].detour[1].dir[0].x = 0.0f;
        lbl_1_bss_38F0[16].detour[1].dir[0].y = 0.0f;
        lbl_1_bss_38F0[16].detour[1].dir[0].z = 1.0f;
        lbl_1_bss_38F0[16].detour[1].pos[0].x = 291.0f;
        lbl_1_bss_38F0[16].detour[1].pos[0].y = 0.0f;
        lbl_1_bss_38F0[16].detour[1].pos[0].z = 240.0f;
        lbl_1_bss_38F0[16].detour[2].side = 2;
        lbl_1_bss_38F0[16].detour[2].dir[0].x = -1.0f;
        lbl_1_bss_38F0[16].detour[2].dir[0].y = 0.0f;
        lbl_1_bss_38F0[16].detour[2].dir[0].z = 0.0f;
        lbl_1_bss_38F0[16].detour[2].pos[0].x = 600.0f;
        lbl_1_bss_38F0[16].detour[2].pos[0].y = 0.0f;
        lbl_1_bss_38F0[16].detour[2].pos[0].z = 417.0f;
        lbl_1_bss_38F0[16].detour[3].side = 3;
        lbl_1_bss_38F0[16].detour[3].num = 2;
        lbl_1_bss_38F0[16].detour[3].dir[0].x = 1.0f;
        lbl_1_bss_38F0[16].detour[3].dir[0].y = 0.0f;
        lbl_1_bss_38F0[16].detour[3].dir[0].z = 1.0f;
        lbl_1_bss_38F0[16].detour[3].pos[0].x = 410.0f;
        lbl_1_bss_38F0[16].detour[3].pos[0].y = 0.0f;
        lbl_1_bss_38F0[16].detour[3].pos[0].z = 473.0f;
        lbl_1_bss_38F0[16].detour[3].dir[1].x = 1.0f;
        lbl_1_bss_38F0[16].detour[3].dir[1].y = 0.0f;
        lbl_1_bss_38F0[16].detour[3].dir[1].z = -1.0f;
        lbl_1_bss_38F0[16].detour[3].pos[1].x = 410.0f;
        lbl_1_bss_38F0[16].detour[3].pos[1].y = 0.0f;
        lbl_1_bss_38F0[16].detour[3].pos[1].z = 113.0f;
        lbl_1_bss_38F0[17].detour[1].side = 1;
        lbl_1_bss_38F0[17].detour[1].num = 2;
        lbl_1_bss_38F0[17].detour[1].dir[0].x = 1.0f;
        lbl_1_bss_38F0[17].detour[1].dir[0].y = 0.0f;
        lbl_1_bss_38F0[17].detour[1].dir[0].z = 1.0f;
        lbl_1_bss_38F0[17].detour[1].pos[0].x = 392.0f;
        lbl_1_bss_38F0[17].detour[1].pos[0].y = 0.0f;
        lbl_1_bss_38F0[17].detour[1].pos[0].z = 650.0f;
        lbl_1_bss_38F0[17].detour[1].dir[1].x = -1.0f;
        lbl_1_bss_38F0[17].detour[1].dir[1].y = 0.0f;
        lbl_1_bss_38F0[17].detour[1].dir[1].z = 1.0f;
        lbl_1_bss_38F0[17].detour[1].pos[1].x = 176.0f;
        lbl_1_bss_38F0[17].detour[1].pos[1].y = 0.0f;
        lbl_1_bss_38F0[17].detour[1].pos[1].z = 650.0f;
        lbl_1_bss_38F0[17].detour[2].side = 2;
        lbl_1_bss_38F0[17].detour[2].dir[0].x = -1.0f;
        lbl_1_bss_38F0[17].detour[2].dir[0].y = 0.0f;
        lbl_1_bss_38F0[17].detour[2].dir[0].z = 0.0f;
        lbl_1_bss_38F0[17].detour[2].pos[0].x = 300.0f;
        lbl_1_bss_38F0[17].detour[2].pos[0].y = 0.0f;
        lbl_1_bss_38F0[17].detour[2].pos[0].z = 530.0f;
        lbl_1_bss_38F0[17].detour[3].side = 3;
        lbl_1_bss_38F0[17].detour[3].dir[0].x = 1.0f;
        lbl_1_bss_38F0[17].detour[3].dir[0].y = 0.0f;
        lbl_1_bss_38F0[17].detour[3].dir[0].z = 0.0f;
        lbl_1_bss_38F0[17].detour[3].pos[0].x = 260.0f;
        lbl_1_bss_38F0[17].detour[3].pos[0].y = 0.0f;
        lbl_1_bss_38F0[17].detour[3].pos[0].z = 530.0f;
        lbl_1_bss_38F0[18].detour[2].side = 2;
        lbl_1_bss_38F0[18].detour[2].dir[0].x = -1.0f;
        lbl_1_bss_38F0[18].detour[2].dir[0].y = 0.0f;
        lbl_1_bss_38F0[18].detour[2].dir[0].z = 0.0f;
        lbl_1_bss_38F0[18].detour[2].pos[0].x = 126.0f;
        lbl_1_bss_38F0[18].detour[2].pos[0].y = 0.0f;
        lbl_1_bss_38F0[18].detour[2].pos[0].z = 581.0f;
        lbl_1_bss_38F0[18].detour[3].side = 3;
        lbl_1_bss_38F0[18].detour[3].dir[0].x = 1.0f;
        lbl_1_bss_38F0[18].detour[3].dir[0].y = 0.0f;
        lbl_1_bss_38F0[18].detour[3].dir[0].z = 0.0f;
        lbl_1_bss_38F0[18].detour[3].pos[0].x = -445.0f;
        lbl_1_bss_38F0[18].detour[3].pos[0].y = 0.0f;
        lbl_1_bss_38F0[18].detour[3].pos[0].z = 414.0f;
        lbl_1_bss_38F0[19].detour[0].side = 0;
        lbl_1_bss_38F0[19].detour[0].dir[0].x = 0.0f;
        lbl_1_bss_38F0[19].detour[0].dir[0].y = 0.0f;
        lbl_1_bss_38F0[19].detour[0].dir[0].z = -1.0f;
        lbl_1_bss_38F0[19].detour[0].pos[0].x = 126.0f;
        lbl_1_bss_38F0[19].detour[0].pos[0].y = 0.0f;
        lbl_1_bss_38F0[19].detour[0].pos[0].z = 581.0f;
        lbl_1_bss_38F0[19].detour[1].side = 1;
        lbl_1_bss_38F0[19].detour[1].dir[0].x = 0.0f;
        lbl_1_bss_38F0[19].detour[1].dir[0].y = 0.0f;
        lbl_1_bss_38F0[19].detour[1].dir[0].z = 1.0f;
        lbl_1_bss_38F0[19].detour[1].pos[0].x = 126.0f;
        lbl_1_bss_38F0[19].detour[1].pos[0].y = 0.0f;
        lbl_1_bss_38F0[19].detour[1].pos[0].z = 600.0f;
        lbl_1_bss_38F0[19].detour[3].side = 3;
        lbl_1_bss_38F0[19].detour[3].dir[0].x = -1.0f;
        lbl_1_bss_38F0[19].detour[3].dir[0].y = 0.0f;
        lbl_1_bss_38F0[19].detour[3].dir[0].z = 0.0f;
        lbl_1_bss_38F0[19].detour[3].pos[0].x = -495.0f;
        lbl_1_bss_38F0[19].detour[3].pos[0].y = 0.0f;
        lbl_1_bss_38F0[19].detour[3].pos[0].z = 414.0f;
        lbl_1_bss_38F0[20].detour[0].side = 0;
        lbl_1_bss_38F0[20].detour[0].dir[0].x = 0.0f;
        lbl_1_bss_38F0[20].detour[0].dir[0].y = 0.0f;
        lbl_1_bss_38F0[20].detour[0].dir[0].z = -1.0f;
        lbl_1_bss_38F0[20].detour[0].pos[0].x = 126.0f;
        lbl_1_bss_38F0[20].detour[0].pos[0].y = 0.0f;
        lbl_1_bss_38F0[20].detour[0].pos[0].z = 581.0f;
        lbl_1_bss_38F0[20].detour[1].side = 1;
        lbl_1_bss_38F0[20].detour[1].dir[0].x = 0.0f;
        lbl_1_bss_38F0[20].detour[1].dir[0].y = 0.0f;
        lbl_1_bss_38F0[20].detour[1].dir[0].z = 1.0f;
        lbl_1_bss_38F0[20].detour[1].pos[0].x = 126.0f;
        lbl_1_bss_38F0[20].detour[1].pos[0].y = 0.0f;
        lbl_1_bss_38F0[20].detour[1].pos[0].z = 600.0f;
        lbl_1_bss_38F0[20].detour[2].side = 2;
        lbl_1_bss_38F0[20].detour[2].num = 2;
        lbl_1_bss_38F0[20].detour[2].dir[0].x = -1.0f;
        lbl_1_bss_38F0[20].detour[2].dir[0].y = 0.0f;
        lbl_1_bss_38F0[20].detour[2].dir[0].z = 1.0f;
        lbl_1_bss_38F0[20].detour[2].pos[0].x = -50.0f;
        lbl_1_bss_38F0[20].detour[2].pos[0].y = 0.0f;
        lbl_1_bss_38F0[20].detour[2].pos[0].z = 734.0f;
        lbl_1_bss_38F0[20].detour[2].dir[1].x = -1.0f;
        lbl_1_bss_38F0[20].detour[2].dir[1].y = 0.0f;
        lbl_1_bss_38F0[20].detour[2].dir[1].z = -1.0f;
        lbl_1_bss_38F0[20].detour[2].pos[1].x = -50.0f;
        lbl_1_bss_38F0[20].detour[2].pos[1].y = 0.0f;
        lbl_1_bss_38F0[20].detour[2].pos[1].z = 457.0f;
    } else {
        lbl_1_bss_38F0[0].detour[1].side = 1;
        lbl_1_bss_38F0[0].detour[1].num = 2;
        lbl_1_bss_38F0[0].detour[1].dir[0].x = 1.0f;
        lbl_1_bss_38F0[0].detour[1].dir[0].y = 0.0f;
        lbl_1_bss_38F0[0].detour[1].dir[0].z = 1.0f;
        lbl_1_bss_38F0[0].detour[1].pos[0].x = -315.0f;
        lbl_1_bss_38F0[0].detour[1].pos[0].y = 0.0f;
        lbl_1_bss_38F0[0].detour[1].pos[0].z = -634.0f;
        lbl_1_bss_38F0[0].detour[1].dir[1].x = -1.0f;
        lbl_1_bss_38F0[0].detour[1].dir[1].y = 0.0f;
        lbl_1_bss_38F0[0].detour[1].dir[1].z = 1.0f;
        lbl_1_bss_38F0[0].detour[1].pos[1].x = -580.0f;
        lbl_1_bss_38F0[0].detour[1].pos[1].y = 0.0f;
        lbl_1_bss_38F0[0].detour[1].pos[1].z = -634.0f;
        lbl_1_bss_38F0[0].detour[2].side = 2;
        lbl_1_bss_38F0[0].detour[2].num = 2;
        lbl_1_bss_38F0[0].detour[2].dir[0].x = -1.0f;
        lbl_1_bss_38F0[0].detour[2].dir[0].y = 0.0f;
        lbl_1_bss_38F0[0].detour[2].dir[0].z = 1.0f;
        lbl_1_bss_38F0[0].detour[2].pos[0].x = -400.0f;
        lbl_1_bss_38F0[0].detour[2].pos[0].y = 0.0f;
        lbl_1_bss_38F0[0].detour[2].pos[0].z = -288.0f;
        lbl_1_bss_38F0[0].detour[2].dir[1].x = -1.0f;
        lbl_1_bss_38F0[0].detour[2].dir[1].y = 0.0f;
        lbl_1_bss_38F0[0].detour[2].dir[1].z = -1.0f;
        lbl_1_bss_38F0[0].detour[2].pos[1].x = -400.0f;
        lbl_1_bss_38F0[0].detour[2].pos[1].y = 0.0f;
        lbl_1_bss_38F0[0].detour[2].pos[1].z = -739.0f;
        lbl_1_bss_38F0[0].detour[3].side = 3;
        lbl_1_bss_38F0[0].detour[3].dir[0].x = 1.0f;
        lbl_1_bss_38F0[0].detour[3].dir[0].y = 0.0f;
        lbl_1_bss_38F0[0].detour[3].dir[0].z = 0.0f;
        lbl_1_bss_38F0[0].detour[3].pos[0].x = -470.0f;
        lbl_1_bss_38F0[0].detour[3].pos[0].y = 0.0f;
        lbl_1_bss_38F0[0].detour[3].pos[0].z = -748.0f;
        lbl_1_bss_38F0[1].detour[0].side = 0;
        lbl_1_bss_38F0[1].detour[0].num = 2;
        lbl_1_bss_38F0[1].detour[0].dir[0].x = 1.0f;
        lbl_1_bss_38F0[1].detour[0].dir[0].y = 0.0f;
        lbl_1_bss_38F0[1].detour[0].dir[0].z = -1.0f;
        lbl_1_bss_38F0[1].detour[0].pos[0].x = -482.0f;
        lbl_1_bss_38F0[1].detour[0].pos[0].y = 0.0f;
        lbl_1_bss_38F0[1].detour[0].pos[0].z = -170.0f;
        lbl_1_bss_38F0[1].detour[0].dir[1].x = -1.0f;
        lbl_1_bss_38F0[1].detour[0].dir[1].y = 0.0f;
        lbl_1_bss_38F0[1].detour[0].dir[1].z = -1.0f;
        lbl_1_bss_38F0[1].detour[0].pos[1].x = -708.0f;
        lbl_1_bss_38F0[1].detour[0].pos[1].y = 0.0f;
        lbl_1_bss_38F0[1].detour[0].pos[1].z = -170.0f;
        lbl_1_bss_38F0[1].detour[2].side = 2;
        lbl_1_bss_38F0[1].detour[2].dir[0].x = -1.0f;
        lbl_1_bss_38F0[1].detour[2].dir[0].y = 0.0f;
        lbl_1_bss_38F0[1].detour[2].dir[0].z = 0.0f;
        lbl_1_bss_38F0[1].detour[2].pos[0].x = -619.0f;
        lbl_1_bss_38F0[1].detour[2].pos[0].y = 0.0f;
        lbl_1_bss_38F0[1].detour[2].pos[0].z = -101.0f;
        lbl_1_bss_38F0[1].detour[3].side = 3;
        lbl_1_bss_38F0[1].detour[3].num = 2;
        lbl_1_bss_38F0[1].detour[3].dir[0].x = 1.0f;
        lbl_1_bss_38F0[1].detour[3].dir[0].y = 0.0f;
        lbl_1_bss_38F0[1].detour[3].dir[0].z = 1.0f;
        lbl_1_bss_38F0[1].detour[3].pos[0].x = -601.0f;
        lbl_1_bss_38F0[1].detour[3].pos[0].y = 0.0f;
        lbl_1_bss_38F0[1].detour[3].pos[0].z = -53.0f;
        lbl_1_bss_38F0[1].detour[3].dir[1].x = 1.0f;
        lbl_1_bss_38F0[1].detour[3].dir[1].y = 0.0f;
        lbl_1_bss_38F0[1].detour[3].dir[1].z = -1.0f;
        lbl_1_bss_38F0[1].detour[3].pos[1].x = -601.0f;
        lbl_1_bss_38F0[1].detour[3].pos[1].y = 0.0f;
        lbl_1_bss_38F0[1].detour[3].pos[1].z = -572.0f;
        lbl_1_bss_38F0[2].detour[0].side = 0;
        lbl_1_bss_38F0[2].detour[0].dir[0].x = 0.0f;
        lbl_1_bss_38F0[2].detour[0].dir[0].y = 0.0f;
        lbl_1_bss_38F0[2].detour[0].dir[0].z = -1.0f;
        lbl_1_bss_38F0[2].detour[0].pos[0].x = -286.0f;
        lbl_1_bss_38F0[2].detour[0].pos[0].y = 0.0f;
        lbl_1_bss_38F0[2].detour[0].pos[0].z = -414.0f;
        lbl_1_bss_38F0[2].detour[1].side = 1;
        lbl_1_bss_38F0[2].detour[1].dir[0].x = 0.0f;
        lbl_1_bss_38F0[2].detour[1].dir[0].y = 0.0f;
        lbl_1_bss_38F0[2].detour[1].dir[0].z = 1.0f;
        lbl_1_bss_38F0[2].detour[1].pos[0].x = -718.0f;
        lbl_1_bss_38F0[2].detour[1].pos[0].y = 0.0f;
        lbl_1_bss_38F0[2].detour[1].pos[0].z = -425.0f;
        lbl_1_bss_38F0[2].detour[2].side = 2;
        lbl_1_bss_38F0[2].detour[2].num = 2;
        lbl_1_bss_38F0[2].detour[2].dir[0].x = -1.0f;
        lbl_1_bss_38F0[2].detour[2].dir[0].y = 0.0f;
        lbl_1_bss_38F0[2].detour[2].dir[0].z = 1.0f;
        lbl_1_bss_38F0[2].detour[2].pos[0].x = -400.0f;
        lbl_1_bss_38F0[2].detour[2].pos[0].y = 0.0f;
        lbl_1_bss_38F0[2].detour[2].pos[0].z = -288.0f;
        lbl_1_bss_38F0[2].detour[2].dir[1].x = -1.0f;
        lbl_1_bss_38F0[2].detour[2].dir[1].y = 0.0f;
        lbl_1_bss_38F0[2].detour[2].dir[1].z = -1.0f;
        lbl_1_bss_38F0[2].detour[2].pos[1].x = -400.0f;
        lbl_1_bss_38F0[2].detour[2].pos[1].y = 0.0f;
        lbl_1_bss_38F0[2].detour[2].pos[1].z = -739.0f;
        lbl_1_bss_38F0[2].detour[3].side = 3;
        lbl_1_bss_38F0[2].detour[3].num = 2;
        lbl_1_bss_38F0[2].detour[3].dir[0].x = 1.0f;
        lbl_1_bss_38F0[2].detour[3].dir[0].y = 0.0f;
        lbl_1_bss_38F0[2].detour[3].dir[0].z = 1.0f;
        lbl_1_bss_38F0[2].detour[3].pos[0].x = -601.0f;
        lbl_1_bss_38F0[2].detour[3].pos[0].y = 0.0f;
        lbl_1_bss_38F0[2].detour[3].pos[0].z = -53.0f;
        lbl_1_bss_38F0[2].detour[3].dir[1].x = 1.0f;
        lbl_1_bss_38F0[2].detour[3].dir[1].y = 0.0f;
        lbl_1_bss_38F0[2].detour[3].dir[1].z = -1.0f;
        lbl_1_bss_38F0[2].detour[3].pos[1].x = -601.0f;
        lbl_1_bss_38F0[2].detour[3].pos[1].y = 0.0f;
        lbl_1_bss_38F0[2].detour[3].pos[1].z = -572.0f;
        lbl_1_bss_38F0[3].detour[2].side = 2;
        lbl_1_bss_38F0[3].detour[2].dir[0].x = -1.0f;
        lbl_1_bss_38F0[3].detour[2].dir[0].y = 0.0f;
        lbl_1_bss_38F0[3].detour[2].dir[0].z = 0.0f;
        lbl_1_bss_38F0[3].detour[2].pos[0].x = 367.0f;
        lbl_1_bss_38F0[3].detour[2].pos[0].y = 0.0f;
        lbl_1_bss_38F0[3].detour[2].pos[0].z = -496.0f;
        lbl_1_bss_38F0[3].detour[3].side = 3;
        lbl_1_bss_38F0[3].detour[3].dir[0].x = 1.0f;
        lbl_1_bss_38F0[3].detour[3].dir[0].y = 0.0f;
        lbl_1_bss_38F0[3].detour[3].dir[0].z = 0.0f;
        lbl_1_bss_38F0[3].detour[3].pos[0].x = -163.0f;
        lbl_1_bss_38F0[3].detour[3].pos[0].y = 0.0f;
        lbl_1_bss_38F0[3].detour[3].pos[0].z = -343.0f;
        lbl_1_bss_38F0[4].detour[0].side = 0;
        lbl_1_bss_38F0[4].detour[0].num = 2;
        lbl_1_bss_38F0[4].detour[0].dir[0].x = 1.0f;
        lbl_1_bss_38F0[4].detour[0].dir[0].y = 0.0f;
        lbl_1_bss_38F0[4].detour[0].dir[0].z = -1.0f;
        lbl_1_bss_38F0[4].detour[0].pos[0].x = -77.0f;
        lbl_1_bss_38F0[4].detour[0].pos[0].y = 0.0f;
        lbl_1_bss_38F0[4].detour[0].pos[0].z = -420.0f;
        lbl_1_bss_38F0[4].detour[0].dir[1].x = -1.0f;
        lbl_1_bss_38F0[4].detour[0].dir[1].y = 0.0f;
        lbl_1_bss_38F0[4].detour[0].dir[1].z = -1.0f;
        lbl_1_bss_38F0[4].detour[0].pos[1].x = -282.0f;
        lbl_1_bss_38F0[4].detour[0].pos[1].y = 0.0f;
        lbl_1_bss_38F0[4].detour[0].pos[1].z = -420.0f;
        lbl_1_bss_38F0[4].detour[2].side = 2;
        lbl_1_bss_38F0[4].detour[2].dir[0].x = -1.0f;
        lbl_1_bss_38F0[4].detour[2].dir[0].y = 0.0f;
        lbl_1_bss_38F0[4].detour[2].dir[0].z = 0.0f;
        lbl_1_bss_38F0[4].detour[2].pos[0].x = -184.0f;
        lbl_1_bss_38F0[4].detour[2].pos[0].y = 0.0f;
        lbl_1_bss_38F0[4].detour[2].pos[0].z = -328.0f;
        lbl_1_bss_38F0[4].detour[3].side = 3;
        lbl_1_bss_38F0[4].detour[3].dir[0].x = 1.0f;
        lbl_1_bss_38F0[4].detour[3].dir[0].y = 0.0f;
        lbl_1_bss_38F0[4].detour[3].dir[0].z = 0.0f;
        lbl_1_bss_38F0[4].detour[3].pos[0].x = -163.0f;
        lbl_1_bss_38F0[4].detour[3].pos[0].y = 0.0f;
        lbl_1_bss_38F0[4].detour[3].pos[0].z = -343.0f;
        lbl_1_bss_38F0[5].detour[0].side = 0;
        lbl_1_bss_38F0[5].detour[0].dir[0].x = 0.0f;
        lbl_1_bss_38F0[5].detour[0].dir[0].y = 0.0f;
        lbl_1_bss_38F0[5].detour[0].dir[0].z = -1.0f;
        lbl_1_bss_38F0[5].detour[0].pos[0].x = 345.0f;
        lbl_1_bss_38F0[5].detour[0].pos[0].y = 0.0f;
        lbl_1_bss_38F0[5].detour[0].pos[0].z = -564.0f;
        lbl_1_bss_38F0[5].detour[1].side = 1;
        lbl_1_bss_38F0[5].detour[1].dir[0].x = 0.0f;
        lbl_1_bss_38F0[5].detour[1].dir[0].y = 0.0f;
        lbl_1_bss_38F0[5].detour[1].dir[0].z = 1.0f;
        lbl_1_bss_38F0[5].detour[1].pos[0].x = 367.0f;
        lbl_1_bss_38F0[5].detour[1].pos[0].y = 0.0f;
        lbl_1_bss_38F0[5].detour[1].pos[0].z = -496.0f;
        lbl_1_bss_38F0[6].detour[0].side = 0;
        lbl_1_bss_38F0[6].detour[0].dir[0].x = 0.0f;
        lbl_1_bss_38F0[6].detour[0].dir[0].y = 0.0f;
        lbl_1_bss_38F0[6].detour[0].dir[0].z = -1.0f;
        lbl_1_bss_38F0[6].detour[0].pos[0].x = 345.0f;
        lbl_1_bss_38F0[6].detour[0].pos[0].y = 0.0f;
        lbl_1_bss_38F0[6].detour[0].pos[0].z = -564.0f;
        lbl_1_bss_38F0[6].detour[1].side = 1;
        lbl_1_bss_38F0[6].detour[1].dir[0].x = 0.0f;
        lbl_1_bss_38F0[6].detour[1].dir[0].y = 0.0f;
        lbl_1_bss_38F0[6].detour[1].dir[0].z = 1.0f;
        lbl_1_bss_38F0[6].detour[1].pos[0].x = 367.0f;
        lbl_1_bss_38F0[6].detour[1].pos[0].y = 0.0f;
        lbl_1_bss_38F0[6].detour[1].pos[0].z = -496.0f;
        lbl_1_bss_38F0[6].detour[2].side = 2;
        lbl_1_bss_38F0[6].detour[2].num = 2;
        lbl_1_bss_38F0[6].detour[2].dir[0].x = -1.0f;
        lbl_1_bss_38F0[6].detour[2].dir[0].y = 0.0f;
        lbl_1_bss_38F0[6].detour[2].dir[0].z = 1.0f;
        lbl_1_bss_38F0[6].detour[2].pos[0].x = 220.0f;
        lbl_1_bss_38F0[6].detour[2].pos[0].y = 0.0f;
        lbl_1_bss_38F0[6].detour[2].pos[0].z = -404.0f;
        lbl_1_bss_38F0[6].detour[2].dir[1].x = -1.0f;
        lbl_1_bss_38F0[6].detour[2].dir[1].y = 0.0f;
        lbl_1_bss_38F0[6].detour[2].dir[1].z = -1.0f;
        lbl_1_bss_38F0[6].detour[2].pos[1].x = 220.0f;
        lbl_1_bss_38F0[6].detour[2].pos[1].y = 0.0f;
        lbl_1_bss_38F0[6].detour[2].pos[1].z = -712.0f;
        lbl_1_bss_38F0[7].detour[0].side = 0;
        lbl_1_bss_38F0[7].detour[0].num = 2;
        lbl_1_bss_38F0[7].detour[0].dir[0].x = 1.0f;
        lbl_1_bss_38F0[7].detour[0].dir[0].y = 0.0f;
        lbl_1_bss_38F0[7].detour[0].dir[0].z = -1.0f;
        lbl_1_bss_38F0[7].detour[0].pos[0].x = 604.0f;
        lbl_1_bss_38F0[7].detour[0].pos[0].y = 0.0f;
        lbl_1_bss_38F0[7].detour[0].pos[0].z = -343.0f;
        lbl_1_bss_38F0[7].detour[0].dir[1].x = -1.0f;
        lbl_1_bss_38F0[7].detour[0].dir[1].y = 0.0f;
        lbl_1_bss_38F0[7].detour[0].dir[1].z = -1.0f;
        lbl_1_bss_38F0[7].detour[0].pos[1].x = 400.0f;
        lbl_1_bss_38F0[7].detour[0].pos[1].y = 0.0f;
        lbl_1_bss_38F0[7].detour[0].pos[1].z = -343.0f;
        lbl_1_bss_38F0[7].detour[1].side = 1;
        lbl_1_bss_38F0[7].detour[1].num = 2;
        lbl_1_bss_38F0[7].detour[1].dir[0].x = 1.0f;
        lbl_1_bss_38F0[7].detour[1].dir[0].y = 0.0f;
        lbl_1_bss_38F0[7].detour[1].dir[0].z = 1.0f;
        lbl_1_bss_38F0[7].detour[1].pos[0].x = 602.0f;
        lbl_1_bss_38F0[7].detour[1].pos[0].y = 0.0f;
        lbl_1_bss_38F0[7].detour[1].pos[0].z = -532.0f;
        lbl_1_bss_38F0[7].detour[1].dir[1].x = -1.0f;
        lbl_1_bss_38F0[7].detour[1].dir[1].y = 0.0f;
        lbl_1_bss_38F0[7].detour[1].dir[1].z = 1.0f;
        lbl_1_bss_38F0[7].detour[1].pos[1].x = 412.0f;
        lbl_1_bss_38F0[7].detour[1].pos[1].y = 0.0f;
        lbl_1_bss_38F0[7].detour[1].pos[1].z = -532.0f;
        lbl_1_bss_38F0[7].detour[2].side = 2;
        lbl_1_bss_38F0[7].detour[2].num = 2;
        lbl_1_bss_38F0[7].detour[2].dir[0].x = -1.0f;
        lbl_1_bss_38F0[7].detour[2].dir[0].y = 0.0f;
        lbl_1_bss_38F0[7].detour[2].dir[0].z = 1.0f;
        lbl_1_bss_38F0[7].detour[2].pos[0].x = 517.0f;
        lbl_1_bss_38F0[7].detour[2].pos[0].y = 0.0f;
        lbl_1_bss_38F0[7].detour[2].pos[0].z = -229.0f;
        lbl_1_bss_38F0[7].detour[2].dir[1].x = -1.0f;
        lbl_1_bss_38F0[7].detour[2].dir[1].y = 0.0f;
        lbl_1_bss_38F0[7].detour[2].dir[1].z = -1.0f;
        lbl_1_bss_38F0[7].detour[2].pos[1].x = 517.0f;
        lbl_1_bss_38F0[7].detour[2].pos[1].y = 0.0f;
        lbl_1_bss_38F0[7].detour[2].pos[1].z = -675.0f;
        lbl_1_bss_38F0[7].detour[3].side = 3;
        lbl_1_bss_38F0[7].detour[3].num = 2;
        lbl_1_bss_38F0[7].detour[3].dir[0].x = 1.0f;
        lbl_1_bss_38F0[7].detour[3].dir[0].y = 0.0f;
        lbl_1_bss_38F0[7].detour[3].dir[0].z = 1.0f;
        lbl_1_bss_38F0[7].detour[3].pos[0].x = 478.0f;
        lbl_1_bss_38F0[7].detour[3].pos[0].y = 0.0f;
        lbl_1_bss_38F0[7].detour[3].pos[0].z = -226.0f;
        lbl_1_bss_38F0[7].detour[3].dir[1].x = 1.0f;
        lbl_1_bss_38F0[7].detour[3].dir[1].y = 0.0f;
        lbl_1_bss_38F0[7].detour[3].dir[1].z = -1.0f;
        lbl_1_bss_38F0[7].detour[3].pos[1].x = 478.0f;
        lbl_1_bss_38F0[7].detour[3].pos[1].y = 0.0f;
        lbl_1_bss_38F0[7].detour[3].pos[1].z = -675.0f;
        lbl_1_bss_38F0[8].detour[0].side = 0;
        lbl_1_bss_38F0[8].detour[0].dir[0].x = 0.0f;
        lbl_1_bss_38F0[8].detour[0].dir[0].y = 0.0f;
        lbl_1_bss_38F0[8].detour[0].dir[0].z = -1.0f;
        lbl_1_bss_38F0[8].detour[0].pos[0].x = -371.0f;
        lbl_1_bss_38F0[8].detour[0].pos[0].y = 0.0f;
        lbl_1_bss_38F0[8].detour[0].pos[0].z = -191.0f;
        lbl_1_bss_38F0[8].detour[1].side = 1;
        lbl_1_bss_38F0[8].detour[1].num = 2;
        lbl_1_bss_38F0[8].detour[1].dir[0].x = 1.0f;
        lbl_1_bss_38F0[8].detour[1].dir[0].y = 0.0f;
        lbl_1_bss_38F0[8].detour[1].dir[0].z = 1.0f;
        lbl_1_bss_38F0[8].detour[1].pos[0].x = 274.0f;
        lbl_1_bss_38F0[8].detour[1].pos[0].y = 0.0f;
        lbl_1_bss_38F0[8].detour[1].pos[0].z = -186.0f;
        lbl_1_bss_38F0[8].detour[1].dir[1].x = -1.0f;
        lbl_1_bss_38F0[8].detour[1].dir[1].y = 0.0f;
        lbl_1_bss_38F0[8].detour[1].dir[1].z = 1.0f;
        lbl_1_bss_38F0[8].detour[1].pos[1].x = -400.0f;
        lbl_1_bss_38F0[8].detour[1].pos[1].y = 0.0f;
        lbl_1_bss_38F0[8].detour[1].pos[1].z = -186.0f;
        lbl_1_bss_38F0[8].detour[3].side = 1;
        lbl_1_bss_38F0[8].detour[3].num = 2;
        lbl_1_bss_38F0[8].detour[3].dir[0].x = 1.0f;
        lbl_1_bss_38F0[8].detour[3].dir[0].y = 0.0f;
        lbl_1_bss_38F0[8].detour[3].dir[0].z = 1.0f;
        lbl_1_bss_38F0[8].detour[3].pos[0].x = -295.0f;
        lbl_1_bss_38F0[8].detour[3].pos[0].y = 0.0f;
        lbl_1_bss_38F0[8].detour[3].pos[0].z = -65.0f;
        lbl_1_bss_38F0[8].detour[3].dir[1].x = 1.0f;
        lbl_1_bss_38F0[8].detour[3].dir[1].y = 0.0f;
        lbl_1_bss_38F0[8].detour[3].dir[1].z = -1.0f;
        lbl_1_bss_38F0[8].detour[3].pos[1].x = -295.0f;
        lbl_1_bss_38F0[8].detour[3].pos[1].y = 0.0f;
        lbl_1_bss_38F0[8].detour[3].pos[1].z = -313.0f;
        lbl_1_bss_38F0[9].detour[0].side = 0;
        lbl_1_bss_38F0[9].detour[0].dir[0].x = 0.0f;
        lbl_1_bss_38F0[9].detour[0].dir[0].y = 0.0f;
        lbl_1_bss_38F0[9].detour[0].dir[0].z = -1.0f;
        lbl_1_bss_38F0[9].detour[0].pos[0].x = 243.0f;
        lbl_1_bss_38F0[9].detour[0].pos[0].y = 0.0f;
        lbl_1_bss_38F0[9].detour[0].pos[0].z = -162.0f;
        lbl_1_bss_38F0[9].detour[1].side = 1;
        lbl_1_bss_38F0[9].detour[1].num = 2;
        lbl_1_bss_38F0[9].detour[1].dir[0].x = 1.0f;
        lbl_1_bss_38F0[9].detour[1].dir[0].y = 0.0f;
        lbl_1_bss_38F0[9].detour[1].dir[0].z = 1.0f;
        lbl_1_bss_38F0[9].detour[1].pos[0].x = 274.0f;
        lbl_1_bss_38F0[9].detour[1].pos[0].y = 0.0f;
        lbl_1_bss_38F0[9].detour[1].pos[0].z = -186.0f;
        lbl_1_bss_38F0[9].detour[1].dir[1].x = -1.0f;
        lbl_1_bss_38F0[9].detour[1].dir[1].y = 0.0f;
        lbl_1_bss_38F0[9].detour[1].dir[1].z = 1.0f;
        lbl_1_bss_38F0[9].detour[1].pos[1].x = -400.0f;
        lbl_1_bss_38F0[9].detour[1].pos[1].y = 0.0f;
        lbl_1_bss_38F0[9].detour[1].pos[1].z = -186.0f;
        lbl_1_bss_38F0[9].detour[2].side = 2;
        lbl_1_bss_38F0[9].detour[2].num = 2;
        lbl_1_bss_38F0[9].detour[2].dir[0].x = -1.0f;
        lbl_1_bss_38F0[9].detour[2].dir[0].y = 0.0f;
        lbl_1_bss_38F0[9].detour[2].dir[0].z = 1.0f;
        lbl_1_bss_38F0[9].detour[2].pos[0].x = 147.0f;
        lbl_1_bss_38F0[9].detour[2].pos[0].y = 0.0f;
        lbl_1_bss_38F0[9].detour[2].pos[0].z = -26.0f;
        lbl_1_bss_38F0[9].detour[2].dir[1].x = -1.0f;
        lbl_1_bss_38F0[9].detour[2].dir[1].y = 0.0f;
        lbl_1_bss_38F0[9].detour[2].dir[1].z = -1.0f;
        lbl_1_bss_38F0[9].detour[2].pos[1].x = 147.0f;
        lbl_1_bss_38F0[9].detour[2].pos[1].y = 0.0f;
        lbl_1_bss_38F0[9].detour[2].pos[1].z = -285.0f;
        lbl_1_bss_38F0[10].detour[0].side = 0;
        lbl_1_bss_38F0[10].detour[0].num = 2;
        lbl_1_bss_38F0[10].detour[0].dir[0].x = 1.0f;
        lbl_1_bss_38F0[10].detour[0].dir[0].y = 0.0f;
        lbl_1_bss_38F0[10].detour[0].dir[0].z = -1.0f;
        lbl_1_bss_38F0[10].detour[0].pos[0].x = 14.0f;
        lbl_1_bss_38F0[10].detour[0].pos[0].y = 0.0f;
        lbl_1_bss_38F0[10].detour[0].pos[0].z = 3.0f;
        lbl_1_bss_38F0[10].detour[0].dir[1].x = -1.0f;
        lbl_1_bss_38F0[10].detour[0].dir[1].y = 0.0f;
        lbl_1_bss_38F0[10].detour[0].dir[1].z = -1.0f;
        lbl_1_bss_38F0[10].detour[0].pos[1].x = -179.0f;
        lbl_1_bss_38F0[10].detour[0].pos[1].y = 0.0f;
        lbl_1_bss_38F0[10].detour[0].pos[1].z = 3.0f;
        lbl_1_bss_38F0[10].detour[1].side = 1;
        lbl_1_bss_38F0[10].detour[1].num = 2;
        lbl_1_bss_38F0[10].detour[1].dir[0].x = 1.0f;
        lbl_1_bss_38F0[10].detour[1].dir[0].y = 0.0f;
        lbl_1_bss_38F0[10].detour[1].dir[0].z = 1.0f;
        lbl_1_bss_38F0[10].detour[1].pos[0].x = 274.0f;
        lbl_1_bss_38F0[10].detour[1].pos[0].y = 0.0f;
        lbl_1_bss_38F0[10].detour[1].pos[0].z = -186.0f;
        lbl_1_bss_38F0[10].detour[1].dir[1].x = -1.0f;
        lbl_1_bss_38F0[10].detour[1].dir[1].y = 0.0f;
        lbl_1_bss_38F0[10].detour[1].dir[1].z = 1.0f;
        lbl_1_bss_38F0[10].detour[1].pos[1].x = -400.0f;
        lbl_1_bss_38F0[10].detour[1].pos[1].y = 0.0f;
        lbl_1_bss_38F0[10].detour[1].pos[1].z = -186.0f;
        lbl_1_bss_38F0[10].detour[2].side = 2;
        lbl_1_bss_38F0[10].detour[2].dir[0].x = -1.0f;
        lbl_1_bss_38F0[10].detour[2].dir[0].y = 0.0f;
        lbl_1_bss_38F0[10].detour[2].dir[0].z = 0.0f;
        lbl_1_bss_38F0[10].detour[2].pos[0].x = -83.0f;
        lbl_1_bss_38F0[10].detour[2].pos[0].y = 0.0f;
        lbl_1_bss_38F0[10].detour[2].pos[0].z = 177.0f;
        lbl_1_bss_38F0[10].detour[3].side = 3;
        lbl_1_bss_38F0[10].detour[3].dir[0].x = 1.0f;
        lbl_1_bss_38F0[10].detour[3].dir[0].y = 0.0f;
        lbl_1_bss_38F0[10].detour[3].dir[0].z = 0.0f;
        lbl_1_bss_38F0[10].detour[3].pos[0].x = -100.0f;
        lbl_1_bss_38F0[10].detour[3].pos[0].y = 0.0f;
        lbl_1_bss_38F0[10].detour[3].pos[0].z = 145.0f;
        lbl_1_bss_38F0[11].detour[0].side = 0;
        lbl_1_bss_38F0[11].detour[0].dir[0].x = 0.0f;
        lbl_1_bss_38F0[11].detour[0].dir[0].y = 0.0f;
        lbl_1_bss_38F0[11].detour[0].dir[0].z = -1.0f;
        lbl_1_bss_38F0[11].detour[0].pos[0].x = -257.0f;
        lbl_1_bss_38F0[11].detour[0].pos[0].y = 0.0f;
        lbl_1_bss_38F0[11].detour[0].pos[0].z = 217.0f;
        lbl_1_bss_38F0[11].detour[1].side = 1;
        lbl_1_bss_38F0[11].detour[1].dir[0].x = 0.0f;
        lbl_1_bss_38F0[11].detour[1].dir[0].y = 0.0f;
        lbl_1_bss_38F0[11].detour[1].dir[0].z = 1.0f;
        lbl_1_bss_38F0[11].detour[1].pos[0].x = -526.0f;
        lbl_1_bss_38F0[11].detour[1].pos[0].y = 0.0f;
        lbl_1_bss_38F0[11].detour[1].pos[0].z = -85.0f;
        lbl_1_bss_38F0[12].detour[0].side = 0;
        lbl_1_bss_38F0[12].detour[0].dir[0].x = 0.0f;
        lbl_1_bss_38F0[12].detour[0].dir[0].y = 0.0f;
        lbl_1_bss_38F0[12].detour[0].dir[0].z = -1.0f;
        lbl_1_bss_38F0[12].detour[0].pos[0].x = -257.0f;
        lbl_1_bss_38F0[12].detour[0].pos[0].y = 0.0f;
        lbl_1_bss_38F0[12].detour[0].pos[0].z = 217.0f;
        lbl_1_bss_38F0[12].detour[1].side = 1;
        lbl_1_bss_38F0[12].detour[1].dir[0].x = 0.0f;
        lbl_1_bss_38F0[12].detour[1].dir[0].y = 0.0f;
        lbl_1_bss_38F0[12].detour[1].dir[0].z = 1.0f;
        lbl_1_bss_38F0[12].detour[1].pos[0].x = -267.0f;
        lbl_1_bss_38F0[12].detour[1].pos[0].y = 0.0f;
        lbl_1_bss_38F0[12].detour[1].pos[0].z = 209.0f;
        lbl_1_bss_38F0[12].detour[2].side = 2;
        lbl_1_bss_38F0[12].detour[2].num = 2;
        lbl_1_bss_38F0[12].detour[2].dir[0].x = -1.0f;
        lbl_1_bss_38F0[12].detour[2].dir[0].y = 0.0f;
        lbl_1_bss_38F0[12].detour[2].dir[0].z = 1.0f;
        lbl_1_bss_38F0[12].detour[2].pos[0].x = -362.0f;
        lbl_1_bss_38F0[12].detour[2].pos[0].y = 0.0f;
        lbl_1_bss_38F0[12].detour[2].pos[0].z = 323.0f;
        lbl_1_bss_38F0[12].detour[2].dir[1].x = -1.0f;
        lbl_1_bss_38F0[12].detour[2].dir[1].y = 0.0f;
        lbl_1_bss_38F0[12].detour[2].dir[1].z = -1.0f;
        lbl_1_bss_38F0[12].detour[2].pos[1].x = -362.0f;
        lbl_1_bss_38F0[12].detour[2].pos[1].y = 0.0f;
        lbl_1_bss_38F0[12].detour[2].pos[1].z = 76.0f;
        lbl_1_bss_38F0[13].detour[0].side = 0;
        lbl_1_bss_38F0[13].detour[0].dir[0].x = 0.0f;
        lbl_1_bss_38F0[13].detour[0].dir[0].y = 0.0f;
        lbl_1_bss_38F0[13].detour[0].dir[0].z = -1.0f;
        lbl_1_bss_38F0[13].detour[0].pos[0].x = -257.0f;
        lbl_1_bss_38F0[13].detour[0].pos[0].y = 0.0f;
        lbl_1_bss_38F0[13].detour[0].pos[0].z = 217.0f;
        lbl_1_bss_38F0[13].detour[1].side = 1;
        lbl_1_bss_38F0[13].detour[1].num = 2;
        lbl_1_bss_38F0[13].detour[1].dir[0].x = 1.0f;
        lbl_1_bss_38F0[13].detour[1].dir[0].y = 0.0f;
        lbl_1_bss_38F0[13].detour[1].dir[0].z = 1.0f;
        lbl_1_bss_38F0[13].detour[1].pos[0].x = -493.0f;
        lbl_1_bss_38F0[13].detour[1].pos[0].y = 0.0f;
        lbl_1_bss_38F0[13].detour[1].pos[0].z = 30.0f;
        lbl_1_bss_38F0[13].detour[1].dir[1].x = -1.0f;
        lbl_1_bss_38F0[13].detour[1].dir[1].y = 0.0f;
        lbl_1_bss_38F0[13].detour[1].dir[1].z = 1.0f;
        lbl_1_bss_38F0[13].detour[1].pos[1].x = -670.0f;
        lbl_1_bss_38F0[13].detour[1].pos[1].y = 0.0f;
        lbl_1_bss_38F0[13].detour[1].pos[1].z = 30.0f;
        lbl_1_bss_38F0[13].detour[2].side = 2;
        lbl_1_bss_38F0[13].detour[2].dir[0].x = -1.0f;
        lbl_1_bss_38F0[13].detour[2].dir[0].y = 0.0f;
        lbl_1_bss_38F0[13].detour[2].dir[0].z = 0.0f;
        lbl_1_bss_38F0[13].detour[2].pos[0].x = -598.0f;
        lbl_1_bss_38F0[13].detour[2].pos[0].y = 0.0f;
        lbl_1_bss_38F0[13].detour[2].pos[0].z = -80.0f;
        lbl_1_bss_38F0[13].detour[3].side = 3;
        lbl_1_bss_38F0[13].detour[3].dir[0].x = 1.0f;
        lbl_1_bss_38F0[13].detour[3].dir[0].y = 0.0f;
        lbl_1_bss_38F0[13].detour[3].dir[0].z = 0.0f;
        lbl_1_bss_38F0[13].detour[3].pos[0].x = -618.0f;
        lbl_1_bss_38F0[13].detour[3].pos[0].y = 0.0f;
        lbl_1_bss_38F0[13].detour[3].pos[0].z = -80.0f;
        lbl_1_bss_38F0[14].detour[0].side = 0;
        lbl_1_bss_38F0[14].detour[0].dir[0].x = 0.0f;
        lbl_1_bss_38F0[14].detour[0].dir[0].y = 0.0f;
        lbl_1_bss_38F0[14].detour[0].dir[0].z = -1.0f;
        lbl_1_bss_38F0[14].detour[0].pos[0].x = 360.0f;
        lbl_1_bss_38F0[14].detour[0].pos[0].y = 0.0f;
        lbl_1_bss_38F0[14].detour[0].pos[0].z = 532.0f;
        lbl_1_bss_38F0[14].detour[1].side = 1;
        lbl_1_bss_38F0[14].detour[1].dir[0].x = 0.0f;
        lbl_1_bss_38F0[14].detour[1].dir[0].y = 0.0f;
        lbl_1_bss_38F0[14].detour[1].dir[0].z = 1.0f;
        lbl_1_bss_38F0[14].detour[1].pos[0].x = 309.0f;
        lbl_1_bss_38F0[14].detour[1].pos[0].y = 0.0f;
        lbl_1_bss_38F0[14].detour[1].pos[0].z = -81.0f;
        lbl_1_bss_38F0[15].detour[2].side = 2;
        lbl_1_bss_38F0[15].detour[2].dir[0].x = -1.0f;
        lbl_1_bss_38F0[15].detour[2].dir[0].y = 0.0f;
        lbl_1_bss_38F0[15].detour[2].dir[0].z = 0.0f;
        lbl_1_bss_38F0[15].detour[2].pos[0].x = 543.0f;
        lbl_1_bss_38F0[15].detour[2].pos[0].y = 0.0f;
        lbl_1_bss_38F0[15].detour[2].pos[0].z = 529.0f;
        lbl_1_bss_38F0[15].detour[3].side = 3;
        lbl_1_bss_38F0[15].detour[3].num = 2;
        lbl_1_bss_38F0[15].detour[3].dir[0].x = 1.0f;
        lbl_1_bss_38F0[15].detour[3].dir[0].y = 0.0f;
        lbl_1_bss_38F0[15].detour[3].dir[0].z = 1.0f;
        lbl_1_bss_38F0[15].detour[3].pos[0].x = -588.0f;
        lbl_1_bss_38F0[15].detour[3].pos[0].y = 0.0f;
        lbl_1_bss_38F0[15].detour[3].pos[0].z = 515.0f;
        lbl_1_bss_38F0[15].detour[3].dir[1].x = 1.0f;
        lbl_1_bss_38F0[15].detour[3].dir[1].y = 0.0f;
        lbl_1_bss_38F0[15].detour[3].dir[1].z = -1.0f;
        lbl_1_bss_38F0[15].detour[3].pos[1].x = 305.0f;
        lbl_1_bss_38F0[15].detour[3].pos[1].y = 0.0f;
        lbl_1_bss_38F0[15].detour[3].pos[1].z = -195.0f;
        lbl_1_bss_38F0[16].detour[0].side = 0;
        lbl_1_bss_38F0[16].detour[0].dir[0].x = 0.0f;
        lbl_1_bss_38F0[16].detour[0].dir[0].y = 0.0f;
        lbl_1_bss_38F0[16].detour[0].dir[0].z = -1.0f;
        lbl_1_bss_38F0[16].detour[0].pos[0].x = 236.0f;
        lbl_1_bss_38F0[16].detour[0].pos[0].y = 0.0f;
        lbl_1_bss_38F0[16].detour[0].pos[0].z = -150.0f;
        lbl_1_bss_38F0[16].detour[1].side = 1;
        lbl_1_bss_38F0[16].detour[1].dir[0].x = 0.0f;
        lbl_1_bss_38F0[16].detour[1].dir[0].y = 0.0f;
        lbl_1_bss_38F0[16].detour[1].dir[0].z = 1.0f;
        lbl_1_bss_38F0[16].detour[1].pos[0].x = 309.0f;
        lbl_1_bss_38F0[16].detour[1].pos[0].y = 0.0f;
        lbl_1_bss_38F0[16].detour[1].pos[0].z = -81.0f;
        lbl_1_bss_38F0[16].detour[3].side = 3;
        lbl_1_bss_38F0[16].detour[3].num = 2;
        lbl_1_bss_38F0[16].detour[3].dir[0].x = 1.0f;
        lbl_1_bss_38F0[16].detour[3].dir[0].y = 0.0f;
        lbl_1_bss_38F0[16].detour[3].dir[0].z = 1.0f;
        lbl_1_bss_38F0[16].detour[3].pos[0].x = 395.0f;
        lbl_1_bss_38F0[16].detour[3].pos[0].y = 0.0f;
        lbl_1_bss_38F0[16].detour[3].pos[0].z = 12.0f;
        lbl_1_bss_38F0[16].detour[3].dir[1].x = 1.0f;
        lbl_1_bss_38F0[16].detour[3].dir[1].y = 0.0f;
        lbl_1_bss_38F0[16].detour[3].dir[1].z = -1.0f;
        lbl_1_bss_38F0[16].detour[3].pos[1].x = 417.0f;
        lbl_1_bss_38F0[16].detour[3].pos[1].y = 0.0f;
        lbl_1_bss_38F0[16].detour[3].pos[1].z = -206.0f;
        lbl_1_bss_38F0[17].detour[0].side = 0;
        lbl_1_bss_38F0[17].detour[0].num = 2;
        lbl_1_bss_38F0[17].detour[0].dir[0].x = 1.0f;
        lbl_1_bss_38F0[17].detour[0].dir[0].y = 0.0f;
        lbl_1_bss_38F0[17].detour[0].dir[0].z = -1.0f;
        lbl_1_bss_38F0[17].detour[0].pos[0].x = 685.0f;
        lbl_1_bss_38F0[17].detour[0].pos[0].y = 0.0f;
        lbl_1_bss_38F0[17].detour[0].pos[0].z = 333.0f;
        lbl_1_bss_38F0[17].detour[0].dir[1].x = -1.0f;
        lbl_1_bss_38F0[17].detour[0].dir[1].y = 0.0f;
        lbl_1_bss_38F0[17].detour[0].dir[1].z = -1.0f;
        lbl_1_bss_38F0[17].detour[0].pos[1].x = 471.0f;
        lbl_1_bss_38F0[17].detour[0].pos[1].y = 0.0f;
        lbl_1_bss_38F0[17].detour[0].pos[1].z = 333.0f;
        lbl_1_bss_38F0[17].detour[2].side = 2;
        lbl_1_bss_38F0[17].detour[2].dir[0].x = -1.0f;
        lbl_1_bss_38F0[17].detour[2].dir[0].y = 0.0f;
        lbl_1_bss_38F0[17].detour[2].dir[0].z = 0.0f;
        lbl_1_bss_38F0[17].detour[2].pos[0].x = 543.0f;
        lbl_1_bss_38F0[17].detour[2].pos[0].y = 0.0f;
        lbl_1_bss_38F0[17].detour[2].pos[0].z = 529.0f;
        lbl_1_bss_38F0[17].detour[3].side = 3;
        lbl_1_bss_38F0[17].detour[3].num = 2;
        lbl_1_bss_38F0[17].detour[3].dir[0].x = 1.0f;
        lbl_1_bss_38F0[17].detour[3].dir[0].y = 0.0f;
        lbl_1_bss_38F0[17].detour[3].dir[0].z = 1.0f;
        lbl_1_bss_38F0[17].detour[3].pos[0].x = 588.0f;
        lbl_1_bss_38F0[17].detour[3].pos[0].y = 0.0f;
        lbl_1_bss_38F0[17].detour[3].pos[0].z = 515.0f;
        lbl_1_bss_38F0[17].detour[3].dir[1].x = 1.0f;
        lbl_1_bss_38F0[17].detour[3].dir[1].y = 0.0f;
        lbl_1_bss_38F0[17].detour[3].dir[1].z = -1.0f;
        lbl_1_bss_38F0[17].detour[3].pos[1].x = 305.0f;
        lbl_1_bss_38F0[17].detour[3].pos[1].y = 0.0f;
        lbl_1_bss_38F0[17].detour[3].pos[1].z = -195.0f;
        lbl_1_bss_38F0[18].detour[0].side = 0;
        lbl_1_bss_38F0[18].detour[0].dir[0].x = 0.0f;
        lbl_1_bss_38F0[18].detour[0].dir[0].y = 0.0f;
        lbl_1_bss_38F0[18].detour[0].dir[0].z = -1.0f;
        lbl_1_bss_38F0[18].detour[0].pos[0].x = -269.0f;
        lbl_1_bss_38F0[18].detour[0].pos[0].y = 0.0f;
        lbl_1_bss_38F0[18].detour[0].pos[0].z = 325.0f;
        lbl_1_bss_38F0[18].detour[1].side = 1;
        lbl_1_bss_38F0[18].detour[1].num = 2;
        lbl_1_bss_38F0[18].detour[1].dir[0].x = 1.0f;
        lbl_1_bss_38F0[18].detour[1].dir[0].y = 0.0f;
        lbl_1_bss_38F0[18].detour[1].dir[0].z = 1.0f;
        lbl_1_bss_38F0[18].detour[1].pos[0].x = 408.0f;
        lbl_1_bss_38F0[18].detour[1].pos[0].y = 0.0f;
        lbl_1_bss_38F0[18].detour[1].pos[0].z = 318.0f;
        lbl_1_bss_38F0[18].detour[1].dir[1].x = -1.0f;
        lbl_1_bss_38F0[18].detour[1].dir[1].y = 0.0f;
        lbl_1_bss_38F0[18].detour[1].dir[1].z = 1.0f;
        lbl_1_bss_38F0[18].detour[1].pos[1].x = -242.0f;
        lbl_1_bss_38F0[18].detour[1].pos[1].y = 0.0f;
        lbl_1_bss_38F0[18].detour[1].pos[1].z = 311.0f;
        lbl_1_bss_38F0[18].detour[3].side = 3;
        lbl_1_bss_38F0[18].detour[3].num = 2;
        lbl_1_bss_38F0[18].detour[3].dir[0].x = 1.0f;
        lbl_1_bss_38F0[18].detour[3].dir[0].y = 0.0f;
        lbl_1_bss_38F0[18].detour[3].dir[0].z = 1.0f;
        lbl_1_bss_38F0[18].detour[3].pos[0].x = -139.0f;
        lbl_1_bss_38F0[18].detour[3].pos[0].y = 0.0f;
        lbl_1_bss_38F0[18].detour[3].pos[0].z = 444.0f;
        lbl_1_bss_38F0[18].detour[3].dir[1].x = 1.0f;
        lbl_1_bss_38F0[18].detour[3].dir[1].y = 0.0f;
        lbl_1_bss_38F0[18].detour[3].dir[1].z = -1.0f;
        lbl_1_bss_38F0[18].detour[3].pos[1].x = -139.0f;
        lbl_1_bss_38F0[18].detour[3].pos[1].y = 0.0f;
        lbl_1_bss_38F0[18].detour[3].pos[1].z = 164.0f;
        lbl_1_bss_38F0[19].detour[0].side = 0;
        lbl_1_bss_38F0[19].detour[0].dir[0].x = 0.0f;
        lbl_1_bss_38F0[19].detour[0].dir[0].y = 0.0f;
        lbl_1_bss_38F0[19].detour[0].dir[0].z = -1.0f;
        lbl_1_bss_38F0[19].detour[0].pos[0].x = -269.0f;
        lbl_1_bss_38F0[19].detour[0].pos[0].y = 0.0f;
        lbl_1_bss_38F0[19].detour[0].pos[0].z = 325.0f;
        lbl_1_bss_38F0[19].detour[1].side = 1;
        lbl_1_bss_38F0[19].detour[1].num = 2;
        lbl_1_bss_38F0[19].detour[1].dir[0].x = 1.0f;
        lbl_1_bss_38F0[19].detour[1].dir[0].y = 0.0f;
        lbl_1_bss_38F0[19].detour[1].dir[0].z = 1.0f;
        lbl_1_bss_38F0[19].detour[1].pos[0].x = 408.0f;
        lbl_1_bss_38F0[19].detour[1].pos[0].y = 0.0f;
        lbl_1_bss_38F0[19].detour[1].pos[0].z = 318.0f;
        lbl_1_bss_38F0[19].detour[1].dir[1].x = -1.0f;
        lbl_1_bss_38F0[19].detour[1].dir[1].y = 0.0f;
        lbl_1_bss_38F0[19].detour[1].dir[1].z = 1.0f;
        lbl_1_bss_38F0[19].detour[1].pos[1].x = -242.0f;
        lbl_1_bss_38F0[19].detour[1].pos[1].y = 0.0f;
        lbl_1_bss_38F0[19].detour[1].pos[1].z = 311.0f;
        lbl_1_bss_38F0[20].detour[0].side = 0;
        lbl_1_bss_38F0[20].detour[0].num = 2;
        lbl_1_bss_38F0[20].detour[0].dir[0].x = 1.0f;
        lbl_1_bss_38F0[20].detour[0].dir[0].y = 0.0f;
        lbl_1_bss_38F0[20].detour[0].dir[0].z = -1.0f;
        lbl_1_bss_38F0[20].detour[0].pos[0].x = 377.0f;
        lbl_1_bss_38F0[20].detour[0].pos[0].y = 0.0f;
        lbl_1_bss_38F0[20].detour[0].pos[0].z = 474.0f;
        lbl_1_bss_38F0[20].detour[0].dir[1].x = -1.0f;
        lbl_1_bss_38F0[20].detour[0].dir[1].y = 0.0f;
        lbl_1_bss_38F0[20].detour[0].dir[1].z = -1.0f;
        lbl_1_bss_38F0[20].detour[0].pos[1].x = 187.0f;
        lbl_1_bss_38F0[20].detour[0].pos[1].y = 0.0f;
        lbl_1_bss_38F0[20].detour[0].pos[1].z = 498.0f;
        lbl_1_bss_38F0[20].detour[1].side = 1;
        lbl_1_bss_38F0[20].detour[1].num = 2;
        lbl_1_bss_38F0[20].detour[1].dir[0].x = 1.0f;
        lbl_1_bss_38F0[20].detour[1].dir[0].y = 0.0f;
        lbl_1_bss_38F0[20].detour[1].dir[0].z = 1.0f;
        lbl_1_bss_38F0[20].detour[1].pos[0].x = 408.0f;
        lbl_1_bss_38F0[20].detour[1].pos[0].y = 0.0f;
        lbl_1_bss_38F0[20].detour[1].pos[0].z = 318.0f;
        lbl_1_bss_38F0[20].detour[1].dir[1].x = -1.0f;
        lbl_1_bss_38F0[20].detour[1].dir[1].y = 0.0f;
        lbl_1_bss_38F0[20].detour[1].dir[1].z = 1.0f;
        lbl_1_bss_38F0[20].detour[1].pos[1].x = -242.0f;
        lbl_1_bss_38F0[20].detour[1].pos[1].y = 0.0f;
        lbl_1_bss_38F0[20].detour[1].pos[1].z = 311.0f;
        lbl_1_bss_38F0[20].detour[2].side = 2;
        lbl_1_bss_38F0[20].detour[2].num = 2;
        lbl_1_bss_38F0[20].detour[2].dir[0].x = -1.0f;
        lbl_1_bss_38F0[20].detour[2].dir[0].y = 0.0f;
        lbl_1_bss_38F0[20].detour[2].dir[0].z = 1.0f;
        lbl_1_bss_38F0[20].detour[2].pos[0].x = 281.0f;
        lbl_1_bss_38F0[20].detour[2].pos[0].y = 0.0f;
        lbl_1_bss_38F0[20].detour[2].pos[0].z = 632.0f;
        lbl_1_bss_38F0[20].detour[2].dir[1].x = -1.0f;
        lbl_1_bss_38F0[20].detour[2].dir[1].y = 0.0f;
        lbl_1_bss_38F0[20].detour[2].dir[1].z = -1.0f;
        lbl_1_bss_38F0[20].detour[2].pos[1].x = 289.0f;
        lbl_1_bss_38F0[20].detour[2].pos[1].y = 0.0f;
        lbl_1_bss_38F0[20].detour[2].pos[1].z = 187.0f;
        lbl_1_bss_38F0[20].detour[3].side = 3;
        lbl_1_bss_38F0[20].detour[3].dir[0].x = 1.0f;
        lbl_1_bss_38F0[20].detour[3].dir[0].y = 0.0f;
        lbl_1_bss_38F0[20].detour[3].dir[0].z = 0.0f;
        lbl_1_bss_38F0[20].detour[3].pos[0].x = 262.0f;
        lbl_1_bss_38F0[20].detour[3].pos[0].y = 0.0f;
        lbl_1_bss_38F0[20].detour[3].pos[0].z = 631.0f;
        lbl_1_bss_38F0[21].detour[0].side = 0;
        lbl_1_bss_38F0[21].detour[0].num = 2;
        lbl_1_bss_38F0[21].detour[0].dir[0].x = 1.0f;
        lbl_1_bss_38F0[21].detour[0].dir[0].y = 0.0f;
        lbl_1_bss_38F0[21].detour[0].dir[0].z = -1.0f;
        lbl_1_bss_38F0[21].detour[0].pos[0].x = -218.0f;
        lbl_1_bss_38F0[21].detour[0].pos[0].y = 0.0f;
        lbl_1_bss_38F0[21].detour[0].pos[0].z = 625.0f;
        lbl_1_bss_38F0[21].detour[0].dir[1].x = -1.0f;
        lbl_1_bss_38F0[21].detour[0].dir[1].y = 0.0f;
        lbl_1_bss_38F0[21].detour[0].dir[1].z = -1.0f;
        lbl_1_bss_38F0[21].detour[0].pos[1].x = -620.0f;
        lbl_1_bss_38F0[21].detour[0].pos[1].y = 0.0f;
        lbl_1_bss_38F0[21].detour[0].pos[1].z = 605.0f;
        lbl_1_bss_38F0[21].detour[1].side = 1;
        lbl_1_bss_38F0[21].detour[1].dir[0].x = 0.0f;
        lbl_1_bss_38F0[21].detour[1].dir[0].y = 0.0f;
        lbl_1_bss_38F0[21].detour[1].dir[0].z = 1.0f;
        lbl_1_bss_38F0[21].detour[1].pos[0].x = -167.0f;
        lbl_1_bss_38F0[21].detour[1].pos[0].y = 0.0f;
        lbl_1_bss_38F0[21].detour[1].pos[0].z = 591.0f;
        lbl_1_bss_38F0[21].detour[2].side = 2;
        lbl_1_bss_38F0[21].detour[2].num = 2;
        lbl_1_bss_38F0[21].detour[2].dir[0].x = -1.0f;
        lbl_1_bss_38F0[21].detour[2].dir[0].y = 0.0f;
        lbl_1_bss_38F0[21].detour[2].dir[0].z = 1.0f;
        lbl_1_bss_38F0[21].detour[2].pos[0].x = -283.0f;
        lbl_1_bss_38F0[21].detour[2].pos[0].y = 0.0f;
        lbl_1_bss_38F0[21].detour[2].pos[0].z = 727.0f;
        lbl_1_bss_38F0[21].detour[2].dir[1].x = -1.0f;
        lbl_1_bss_38F0[21].detour[2].dir[1].y = 0.0f;
        lbl_1_bss_38F0[21].detour[2].dir[1].z = -1.0f;
        lbl_1_bss_38F0[21].detour[2].pos[1].x = -291.0f;
        lbl_1_bss_38F0[21].detour[2].pos[1].y = 0.0f;
        lbl_1_bss_38F0[21].detour[2].pos[1].z = 505.0f;
        lbl_1_bss_38F0[22].detour[0].side = 0;
        lbl_1_bss_38F0[22].detour[0].num = 2;
        lbl_1_bss_38F0[22].detour[0].dir[0].x = 1.0f;
        lbl_1_bss_38F0[22].detour[0].dir[0].y = 0.0f;
        lbl_1_bss_38F0[22].detour[0].dir[0].z = -1.0f;
        lbl_1_bss_38F0[22].detour[0].pos[0].x = -218.0f;
        lbl_1_bss_38F0[22].detour[0].pos[0].y = 0.0f;
        lbl_1_bss_38F0[22].detour[0].pos[0].z = 625.0f;
        lbl_1_bss_38F0[22].detour[0].dir[1].x = -1.0f;
        lbl_1_bss_38F0[22].detour[0].dir[1].y = 0.0f;
        lbl_1_bss_38F0[22].detour[0].dir[1].z = -1.0f;
        lbl_1_bss_38F0[22].detour[0].pos[1].x = -620.0f;
        lbl_1_bss_38F0[22].detour[0].pos[1].y = 0.0f;
        lbl_1_bss_38F0[22].detour[0].pos[1].z = 605.0f;
        lbl_1_bss_38F0[22].detour[1].side = 1;
        lbl_1_bss_38F0[22].detour[1].num = 2;
        lbl_1_bss_38F0[22].detour[1].dir[0].x = 1.0f;
        lbl_1_bss_38F0[22].detour[1].dir[0].y = 0.0f;
        lbl_1_bss_38F0[22].detour[1].dir[0].z = 1.0f;
        lbl_1_bss_38F0[22].detour[1].pos[0].x = -437.0f;
        lbl_1_bss_38F0[22].detour[1].pos[0].y = 0.0f;
        lbl_1_bss_38F0[22].detour[1].pos[0].z = 404.0f;
        lbl_1_bss_38F0[22].detour[1].dir[1].x = -1.0f;
        lbl_1_bss_38F0[22].detour[1].dir[1].y = 0.0f;
        lbl_1_bss_38F0[22].detour[1].dir[1].z = 1.0f;
        lbl_1_bss_38F0[22].detour[1].pos[1].x = -605.0f;
        lbl_1_bss_38F0[22].detour[1].pos[1].y = 0.0f;
        lbl_1_bss_38F0[22].detour[1].pos[1].z = 436.0f;
        lbl_1_bss_38F0[22].detour[2].side = 2;
        lbl_1_bss_38F0[22].detour[2].dir[0].x = -1.0f;
        lbl_1_bss_38F0[22].detour[2].dir[0].y = 0.0f;
        lbl_1_bss_38F0[22].detour[2].dir[0].z = 0.0f;
        lbl_1_bss_38F0[22].detour[2].pos[0].x = -537.0f;
        lbl_1_bss_38F0[22].detour[2].pos[0].y = 0.0f;
        lbl_1_bss_38F0[22].detour[2].pos[0].z = 311.0f;
        lbl_1_bss_38F0[22].detour[3].side = 3;
        lbl_1_bss_38F0[22].detour[3].num = 2;
        lbl_1_bss_38F0[22].detour[3].dir[0].x = 1.0f;
        lbl_1_bss_38F0[22].detour[3].dir[0].y = 0.0f;
        lbl_1_bss_38F0[22].detour[3].dir[0].z = 1.0f;
        lbl_1_bss_38F0[22].detour[3].pos[0].x = -501.0f;
        lbl_1_bss_38F0[22].detour[3].pos[0].y = 0.0f;
        lbl_1_bss_38F0[22].detour[3].pos[0].z = 333.0f;
        lbl_1_bss_38F0[22].detour[3].dir[1].x = 1.0f;
        lbl_1_bss_38F0[22].detour[3].dir[1].y = 0.0f;
        lbl_1_bss_38F0[22].detour[3].dir[1].z = -1.0f;
        lbl_1_bss_38F0[22].detour[3].pos[1].x = -525.0f;
        lbl_1_bss_38F0[22].detour[3].pos[1].y = 0.0f;
        lbl_1_bss_38F0[22].detour[3].pos[1].z = 742.0f;
        lbl_1_bss_38F0[23].detour[1].side = 1;
        lbl_1_bss_38F0[23].detour[1].num = 2;
        lbl_1_bss_38F0[23].detour[1].dir[0].x = 1.0f;
        lbl_1_bss_38F0[23].detour[1].dir[0].y = 0.0f;
        lbl_1_bss_38F0[23].detour[1].dir[0].z = 1.0f;
        lbl_1_bss_38F0[23].detour[1].pos[0].x = 546.0f;
        lbl_1_bss_38F0[23].detour[1].pos[0].y = 0.0f;
        lbl_1_bss_38F0[23].detour[1].pos[0].z = 642.0f;
        lbl_1_bss_38F0[23].detour[1].dir[1].x = -1.0f;
        lbl_1_bss_38F0[23].detour[1].dir[1].y = 0.0f;
        lbl_1_bss_38F0[23].detour[1].dir[1].z = 1.0f;
        lbl_1_bss_38F0[23].detour[1].pos[1].x = 375.0f;
        lbl_1_bss_38F0[23].detour[1].pos[1].y = 0.0f;
        lbl_1_bss_38F0[23].detour[1].pos[1].z = 625.0f;
        lbl_1_bss_38F0[23].detour[2].side = 2;
        lbl_1_bss_38F0[23].detour[2].dir[0].x = -1.0f;
        lbl_1_bss_38F0[23].detour[2].dir[0].y = 0.0f;
        lbl_1_bss_38F0[23].detour[2].dir[0].z = 0.0f;
        lbl_1_bss_38F0[23].detour[2].pos[0].x = 466.0f;
        lbl_1_bss_38F0[23].detour[2].pos[0].y = 0.0f;
        lbl_1_bss_38F0[23].detour[2].pos[0].z = 525.0f;
        lbl_1_bss_38F0[23].detour[3].side = 3;
        lbl_1_bss_38F0[23].detour[3].dir[0].x = 1.0f;
        lbl_1_bss_38F0[23].detour[3].dir[0].y = 0.0f;
        lbl_1_bss_38F0[23].detour[3].dir[0].z = 0.0f;
        lbl_1_bss_38F0[23].detour[3].pos[0].x = 465.0f;
        lbl_1_bss_38F0[23].detour[3].pos[0].y = 0.0f;
        lbl_1_bss_38F0[23].detour[3].pos[0].z = 518.0f;
    }
    for (i = 0; i < M617_DETOURWALL_MAX; i++) {
        for (j = 0; j < 4; j++) {
            if (lbl_1_bss_38F0[i].detour[j].side != -1) {
                for (k = 0; k < lbl_1_bss_38F0[i].detour[j].num; k++) {
                    pos = lbl_1_bss_38F0[i].detour[j].pos[k];
                    angle = lbl_1_bss_9C8.unk7C + (180.0 * (atan2(pos.x, pos.z) / M_PI));
                    dist = sqrt((pos.x * pos.x) + (pos.z * pos.z));
                    pos.x = dist * sin((M_PI * angle) / 180.0);
                    pos.z = dist * cos((M_PI * angle) / 180.0);
                    lbl_1_bss_38F0[i].detour[j].pos[k] = pos;
                    dir = lbl_1_bss_38F0[i].detour[j].dir[k];
                    for (no = 0; no < 8; no++) {
                        if (dir.x == dirTbl[no][1] && dir.z == dirTbl[no][2]) {
                            angle = dirTbl[no][0];
                            break;
                        }
                    }
                    angle += lbl_1_bss_9C8.unk7C;
                    if (angle >= 360.0f) {
                        angle -= 360.0f;
                    }
                    no = angle / 45.0f;
                    dir.x = dirTbl[no][1];
                    dir.z = dirTbl[no][2];
                    lbl_1_bss_38F0[i].detour[j].dir[k] = dir;
                }
            }
        }
    }
    no = lbl_1_bss_9C8.unk7C / 90.0f;
    for (i = 0; i < no; i++) {
        for (j = 0; j < M617_DETOURWALL_MAX; j++) {
            detour = lbl_1_bss_38F0[j].detour[2];
            lbl_1_bss_38F0[j].detour[2] = lbl_1_bss_38F0[j].detour[0];
            lbl_1_bss_38F0[j].detour[0] = lbl_1_bss_38F0[j].detour[3];
            lbl_1_bss_38F0[j].detour[3] = lbl_1_bss_38F0[j].detour[1];
            lbl_1_bss_38F0[j].detour[1] = detour;
        }
    }
}

void fn_1_16898(void)
{
    s16 i;
    M617_PLAYER *player;

    for (i = 0; i < 2; i++) {
        player = &lbl_1_bss_AB0[i];
        if (player->comF != 0 && (player->unk1B == 0 || player->unk1B == 2)) {
            player->comBtn = 0;
            player->comBtnDown = 0;
            player->comStkX = 0;
            player->comStkY = 0;
            switch (player->comStat) {
                case 0:
                    player->comRadius = 10.1f;
                    player->comStat++;
                    break;
                case 1:
                    player->comTime++;
                    fn_1_1817C(player);
                    break;
            }
        }
    }
}

s16 fn_1_16990(M617_PLAYER *player, s16 stopF)
{
    s16 result = 0;
    s16 done = 0;
    HuVecF pos;

    switch (player->comMoveMode) {
        case 0:
            MgPlayerComStkOn(lbl_1_bss_9BC.player[player->no]);
            player->comMoveMode++;
            break;
        case 1:
            pos = player->comPos;
            done = MgPlayerVecChase(lbl_1_bss_9BC.player[player->no], &pos, player->comSpeed, player->comRadius);
            if (done != 0) {
                if (stopF != 0) {
                    player->comMoveMode++;
                } else {
                    result = 1;
                }
            }
            break;
        case 2:
            MgPlayerComStkOff(lbl_1_bss_9BC.player[player->no]);
            player->comMoveMode = 0;
            result = 1;
            break;
    }
    return result;
}

s16 fn_1_16AD0(M617_PLAYER *player)
{
    M617_TORCH *torch;
    s16 result = 0;
    s16 retry = 0;
    s16 noTbl[9];
    s16 no;
    s16 i;
    s16 num;

    player->comForceF = 0;
    for (i = 0, num = 0; i < 9; i++) {
        torch = &lbl_1_bss_458[i + 2];
        if (torch->onF != 0) {
            noTbl[num] = i;
            num++;
        }
    }
    no = (num != 0) ? (frandmod(100) + 1) : 101;
    if (player->score >= 4 && player->comTimeMax > player->comTime) {
        no = 0;
    }
    if (no <= player->comStealRate) {
        no = frandmod(num);
        player->comForceF = 1;
        player->comGoalNo = noTbl[no] + 46;
        result = 1;
    } else {
        while (TRUE) {
            no = frandmod(9);
            torch = &lbl_1_bss_458[no + 2];
            if (torch->onF == 0) {
                player->comGoalNo = no + 46;
                result = 1;
                break;
            }
            if (retry++ > player->comRetryMax) {
                player->comForceF = 1;
                player->comGoalNo = no + 46;
                result = 1;
                break;
            }
        }
    }
    if (lbl_1_bss_AB0[0].comGoalNo == lbl_1_bss_AB0[1].comGoalNo && lbl_1_bss_AB0[0].comF != 0 && lbl_1_bss_AB0[1].comF != 0) {
        result = 0;
    }
    return result;
}

s16 fn_1_16CC0(M617_PLAYER *player)
{
    M617_MODEL *model;
    M617_TORCH *torch;
    float distMin = 10000.0f;
    s16 result = 0;
    s16 i;
    s16 no;
    HuVecF dir;
    float dist;

    if (player->score < 4 || player->comTimeMax <= player->comTime) {
        for (i = 46, no = 2; i <= 54; i++, no++) {
            model = &lbl_1_bss_E88[i];
            torch = &lbl_1_bss_458[no];
            if (torch->onF == 0) {
                dir.x = lbl_1_bss_458[player->no].pos.x - model->pos.x;
                dir.z = lbl_1_bss_458[player->no].pos.z - model->pos.z;
                dist = sqrt((dir.x * dir.x) + (dir.z * dir.z));
                if (dist <= player->comRange[player->moveMode] && distMin > dist) {
                    distMin = dist;
                    player->comGoalNo = i;
                    result = 1;
                }
            }
        }
    }
    return result;
}

s16 fn_1_16F88(M617_PLAYER *player)
{
    s16 result = 0;
    HuVecF dir;
    float angle;
    float rot;
    float dist;

    angle = ANGLE_POS(lbl_1_bss_AB0[0].rot.y);
    rot = ANGLE_POS(lbl_1_bss_AB0[1].rot.y);
    angle = ABS_F(angle - rot);
    angle -= 180.0f;
    if ((player->unk62 > 60 && angle < 30.0f && player->comTurnF == 0) || (player->unk62 > 300 && player->comTurnF == 0)) {
        player->comTurnAngle = 0.0f;
        player->comTurnStop = 0;
        player->comTurnTimer = 0;
        player->comTurnF = 1;
        player->comTurnPos = player->pos;
    }
    if (player->comTurnF != 0) {
        dir.x = player->comPos.x - player->comTurnPos.x;
        dir.z = player->comPos.z - player->comTurnPos.z;
        angle = 180.0 * (atan2(dir.x, dir.z) / M_PI);
        dist = sqrt((dir.x * dir.x) + (dir.z * dir.z));
        angle += player->comTurnAngle;
        player->comPos.x = player->comTurnPos.x + (dist * sin((M_PI * angle) / 180.0));
        player->comPos.z = player->comTurnPos.z + (dist * cos((M_PI * angle) / 180.0));
        result = 1;
        if (player->unk62 >= 1) {
            player->comTurnStop = 0;
            player->comTurnAngle += 4.0f;
        } else if (player->unk62 == 0) {
            player->comTurnStop++;
        }
        if (player->comTurnStop > (player->no * 90) + 30) {
            result = 2;
            player->comTurnF = 0;
        } else if (player->comTurnTimer++ > 300 && player->no == 1) {
            player->comPos.x = player->pos.x;
            player->comPos.z = player->pos.z;
        }
    } else {
        player->comOfs.x = (player->comOfsF != 0) ? (player->comOfs.x += 1.0f) : 0.0f;
        player->comOfs.z = (player->comOfsF != 0) ? (player->comOfs.z += 1.0f) : 0.0f;
        player->comPos.x += player->comOfs.x;
        player->comPos.z += player->comOfs.z;
    }
    return result;
}

s16 fn_1_17538(M617_PLAYER *player)
{
    s16 result = 0;
    s16 done = 0;
    s16 rnd;
    s16 turn;
    HuVecF dir;
    HuVecF ofs;
    M617_MODEL *goal;
    M617_MODEL *modelOld;
    M617_MODEL *model;
    s16 wall;
    s16 side;
    s16 i;
    s16 num;
    s16 no;
    float angle;
    float rot;
    float dist;

    if (player->standTimer > 60) {
        player->comForceF = 1;
        player->comDetourMode = 0;
        if (player->comGoalNo++ > 54) {
            player->comGoalNo = 46;
        }
        player->standTimer = 0;
    }
    goal = &lbl_1_bss_E88[player->comGoalNo];
    dir.x = (goal->pos.x - player->pos.x > 0.0f) ? 1.0f : -1.0f;
    dir.y = 0.0f;
    dir.z = (goal->pos.z - player->pos.z > 0.0f) ? 1.0f : -1.0f;
    switch (player->comDetourMode) {
        case 0:
            no = player->comGoalNo - 44;
            if (lbl_1_bss_458[no].onF != 0 && player->comForceF == 0) {
                result = 2;
                break;
            }
            player->comPos = goal->pos;
            ofs.x = player->comPos.x - player->pos.x;
            ofs.z = player->comPos.z - player->pos.z;
            dist = sqrt((ofs.x * ofs.x) + (ofs.z * ofs.z));
            angle = 180.0 * (atan2(ofs.x, ofs.z) / M_PI);
            rot = player->rot.y;
            if ((angle > 90.0f && rot < -90.0f) || (angle < -90.0f && rot > 90.0f)) {
                angle = ANGLE_REV(angle);
                rot = ANGLE_REV(rot);
                angle = ABS_F(angle + rot);
            } else {
                angle = ABS_F(angle - rot);
            }
            if (dist < 5.0f + (50.0f + lbl_1_bss_9C8.unk74) && angle < 40.0f) {
                player->comPos = player->pos;
            }
            turn = fn_1_16F88(player);
            done = fn_1_16990(player, 0);
            if (turn != 0) {
                break;
            }
            if (done != 0) {
                result = (lbl_1_bss_458[no].onF == 0) ? 1 : 2;
                break;
            }
            if (player->hitNo[0] == -1) {
                break;
            }
            player->comDetourMode++;
        case 1:
            model = &lbl_1_bss_E88[player->hitNo[0]];
            modelOld = &lbl_1_bss_E88[player->hitNo[1]];
            wall = player->hitNo[0] - 55;
            side = player->hitSide[0];
            if (lbl_1_bss_38F0[wall].detour[side].side != -1) {
                for (i = 0; i < lbl_1_bss_38F0[wall].detour[side].num; i++) {
                    num = 0;
                    if (lbl_1_bss_38F0[wall].detour[side].dir[i].x) {
                        if (!dir.x || dir.x == lbl_1_bss_38F0[wall].detour[side].dir[i].x) {
                            num++;
                        }
                    } else {
                        num++;
                    }
                    if (lbl_1_bss_38F0[wall].detour[side].dir[i].z) {
                        if (!dir.z || dir.z == lbl_1_bss_38F0[wall].detour[side].dir[i].z) {
                            num++;
                        }
                    } else {
                        num++;
                    }
                    if (num >= 2) {
                        player->comDetourWall = wall;
                        player->comDetourSide = side;
                        player->comDetourNo = i;
                        player->comDetourStop = 0;
                        player->comDetourMode = 2;
                        break;
                    }
                }
            }
            if (player->comDetourMode != 2) {
                player->comDetourMode = 0;
            }
            break;
        case 2:
            player->comPos = lbl_1_bss_38F0[player->comDetourWall].detour[player->comDetourSide].pos[player->comDetourNo];
            done = fn_1_16F88(player);
            if (done == 2) {
                player->comDetourMode = 0;
                break;
            }
            (player->hitNo[0] != -1 && player->hitNo[0] == player->hitNoPrev[0] && player->hitSide[0] == player->hitSidePrev[0]) ? player->comDetourStop++ : (player->comDetourStop = 0);
            if (player->comDetourStop > 240) {
                player->comDetourMode = 0;
                break;
            }
            done = fn_1_16990(player, 0);
            if (done == 0 && player->cornerTimer > 60) {
                done = 1;
            }
            if (done != 0) {
                rnd = frandmod(100) + 1;
                if (rnd > player->comWaitRate) {
                    player->comDetourMode = 0;
                    break;
                }
                player->comDetourWait = 0;
                player->comDetourMode++;
            }
            break;
        case 3:
            if (player->comDetourWait++ >= player->comWaitTime) {
                player->comDetourMode = 0;
            }
            break;
    }
    return result;
}

s16 fn_1_180E8(M617_PLAYER *player)
{
    s16 result = 0;

    switch (player->comPickMode) {
        case 0:
            if (player->unk20 == 0) {
                player->comBtnDown |= PAD_BUTTON_A;
                player->pad.btnDown |= PAD_BUTTON_A;
            } else if (player->unk20 == 1) {
                player->comPickMode++;
            }
            break;
        case 1:
            if (player->unk20 == 4) {
                player->comPickMode = 0;
                result = 1;
            }
            break;
    }
    return result;
}

void fn_1_1817C(M617_PLAYER *player)
{
    s16 done = 0;
    s16 rnd;

    if (player->comModeTimer++ > 180) {
        player->comStealRate = (player->comStealRate > 0) ? (player->comStealRate - 1) : 0;
        player->comModeTimer = 0;
    }
    switch (player->comMode) {
        case 0:
            player->comMode++;
            break;
        case 1:
            done = fn_1_16AD0(player);
            if (done != 0) {
                rnd = frandmod(100) + 1;
                player->comSpeed = (rnd < player->comFastRate) ? 9.1f : 5.0f;
                player->comDetourMode = 0;
                player->comMode++;
            }
            break;
        case 2:
            done = fn_1_17538(player);
            if (done == 1) {
                player->comMode = 4;
            } else if (done == 2) {
                player->comMode = 0;
            } else {
                done = fn_1_16CC0(player);
                if (done != 0) {
                    player->comMode = 3;
                }
            }
            break;
        case 3:
            player->comSpeed = 9.1f;
            done = fn_1_17538(player);
            if (done == 1) {
                player->comMode = 4;
            } else if (done == 2) {
                player->comMode = 0;
            }
            break;
        case 4:
            done = fn_1_180E8(player);
            if (done != 0) {
                player->comMode = 0;
            }
            break;
    }
}
