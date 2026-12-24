#define _MATH_H
#include "REL/m660dll/m660.h"

#define M_PI 3.141592653589793

double cos(double x);
double sin(double x);
double atan2(double y, double x);

extern int __float_nan[];
extern int __float_huge[];

#define INFINITY (*(float *)__float_huge)
#define NAN (*(float *)__float_nan)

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
M660_DETOURWALL lbl_1_bss_36B8[M660_WALL_MAX];
M660_GRID lbl_1_bss_3688;
M660_NODE lbl_1_bss_2688[M660_NODE_MAX];

/* The angle between two directions that lie on either side of 180 degrees. */
#define ANGLE_REV(x) ((0.0f > (x)) ? (180.0f + (x)) : (180.0f - (x)))
#define ABS_F(x) (((x) > 0.0f) ? (x) : (-1.0f * (x)))

void fn_1_E6F4(void)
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
    M660_DETOUR detour;
    HuVecF pos;
    HuVecF dir;
    s16 nodeRateTbl[4] = { 1, 1, 1, 1 };
    s16 randRateTbl[4] = { 100, 100, 100, 100 };
    s16 timeTbl[4][2] = { { 4, 3 }, { 8, 5 }, { 13, 7 }, { 28, 1 } };
    s16 i;
    s16 j;
    s16 k;
    s16 no;
    s16 dif;
    float angle;
    float dist;

    for (i = 0; i < 2; i++) {
        if (lbl_1_bss_2DC[i].comF != 0) {
            dif = lbl_1_bss_2DC[i].comDif;
        }
        lbl_1_bss_2DC[i].comNodeRate = nodeRateTbl[dif];
        lbl_1_bss_2DC[i].comRandRate = randRateTbl[dif];
        lbl_1_bss_2DC[i].comTimer = timeTbl[dif][0] + frandmod(timeTbl[dif][1]);
        lbl_1_bss_2DC[i].comTimer *= 60;
    }
    memset(&lbl_1_bss_3688, 0, sizeof(M660_GRID));
    lbl_1_bss_3688.min.x = -750.0f;
    lbl_1_bss_3688.min.y = 0.0f;
    lbl_1_bss_3688.min.z = -750.0f;
    lbl_1_bss_3688.max.x = 750.0f;
    lbl_1_bss_3688.max.y = 0.0f;
    lbl_1_bss_3688.max.z = 750.0f;
    lbl_1_bss_3688.size.x = 100.0f;
    lbl_1_bss_3688.size.y = 0.0f;
    lbl_1_bss_3688.size.z = 100.0f;
    lbl_1_bss_3688.numX = (int)((lbl_1_bss_3688.max.x - lbl_1_bss_3688.min.x) / lbl_1_bss_3688.size.x) + 1;
    lbl_1_bss_3688.numZ = (int)((lbl_1_bss_3688.max.z - lbl_1_bss_3688.min.z) / lbl_1_bss_3688.size.z) + 1;
    lbl_1_bss_3688.num = lbl_1_bss_3688.numX * lbl_1_bss_3688.numZ;
    lbl_1_bss_3688.radius = lbl_1_bss_3688.size.x / 2.0f;
    memset(lbl_1_bss_2688, 0, lbl_1_bss_3688.num * sizeof(M660_NODE));
    for (i = 0, k = 0; i < lbl_1_bss_3688.numZ; i++) {
        for (j = 0; j < lbl_1_bss_3688.numX; j++, k++) {
            lbl_1_bss_2688[k].flag = 0;
            lbl_1_bss_2688[k].pos.x = lbl_1_bss_3688.min.x + lbl_1_bss_3688.size.x * j;
            lbl_1_bss_2688[k].pos.y = 0.0f;
            lbl_1_bss_2688[k].pos.z = lbl_1_bss_3688.min.z + lbl_1_bss_3688.size.z * i;
            if (k == 0 || k == 1 || k == 14 || k == 15 || k == 16 || k == 31 || k == 224 || k == 239 || k == 240 || k == 241 || k == 254 || k == 255) {
                lbl_1_bss_2688[k].flag = 1;
            }
        }
    }
    fn_1_142F8(3);
    memset(lbl_1_bss_36B8, 0, sizeof(lbl_1_bss_36B8));
    for (i = 0; i < M660_WALL_MAX; i++) {
        for (j = 0; j < 4; j++) {
            lbl_1_bss_36B8[i].detour[j].side = -1;
            lbl_1_bss_36B8[i].detour[j].num = 1;
        }
    }
    lbl_1_bss_36B8[0].detour[1].side = 1;
    lbl_1_bss_36B8[0].detour[1].num = 2;
    lbl_1_bss_36B8[0].detour[1].dir[0].x = 1.0f;
    lbl_1_bss_36B8[0].detour[1].dir[0].y = 0.0f;
    lbl_1_bss_36B8[0].detour[1].dir[0].z = 1.0f;
    lbl_1_bss_36B8[0].detour[1].pos[0].x = -495.0f;
    lbl_1_bss_36B8[0].detour[1].pos[0].y = 0.0f;
    lbl_1_bss_36B8[0].detour[1].pos[0].z = -386.0f;
    lbl_1_bss_36B8[0].detour[1].dir[1].x = -1.0f;
    lbl_1_bss_36B8[0].detour[1].dir[1].y = 0.0f;
    lbl_1_bss_36B8[0].detour[1].dir[1].z = 1.0f;
    lbl_1_bss_36B8[0].detour[1].pos[1].x = -748.0f;
    lbl_1_bss_36B8[0].detour[1].pos[1].y = 0.0f;
    lbl_1_bss_36B8[0].detour[1].pos[1].z = -415.0f;
    lbl_1_bss_36B8[0].detour[2].side = 2;
    lbl_1_bss_36B8[0].detour[2].num = 2;
    lbl_1_bss_36B8[0].detour[2].dir[0].x = -1.0f;
    lbl_1_bss_36B8[0].detour[2].dir[0].y = 0.0f;
    lbl_1_bss_36B8[0].detour[2].dir[0].z = 1.0f;
    lbl_1_bss_36B8[0].detour[2].pos[0].x = -665.0f;
    lbl_1_bss_36B8[0].detour[2].pos[0].y = 0.0f;
    lbl_1_bss_36B8[0].detour[2].pos[0].z = 74.0f;
    lbl_1_bss_36B8[0].detour[2].dir[1].x = -1.0f;
    lbl_1_bss_36B8[0].detour[2].dir[1].y = 0.0f;
    lbl_1_bss_36B8[0].detour[2].dir[1].z = -1.0f;
    lbl_1_bss_36B8[0].detour[2].pos[1].x = -665.0f;
    lbl_1_bss_36B8[0].detour[2].pos[1].y = 0.0f;
    lbl_1_bss_36B8[0].detour[2].pos[1].z = -574.0f;
    lbl_1_bss_36B8[0].detour[3].side = 3;
    lbl_1_bss_36B8[0].detour[3].num = 2;
    lbl_1_bss_36B8[0].detour[3].dir[0].x = 1.0f;
    lbl_1_bss_36B8[0].detour[3].dir[0].y = 0.0f;
    lbl_1_bss_36B8[0].detour[3].dir[0].z = 1.0f;
    lbl_1_bss_36B8[0].detour[3].pos[0].x = -611.0f;
    lbl_1_bss_36B8[0].detour[3].pos[0].y = 0.0f;
    lbl_1_bss_36B8[0].detour[3].pos[0].z = 74.0f;
    lbl_1_bss_36B8[0].detour[3].dir[1].x = 1.0f;
    lbl_1_bss_36B8[0].detour[3].dir[1].y = 0.0f;
    lbl_1_bss_36B8[0].detour[3].dir[1].z = -1.0f;
    lbl_1_bss_36B8[0].detour[3].pos[1].x = -611.0f;
    lbl_1_bss_36B8[0].detour[3].pos[1].y = 0.0f;
    lbl_1_bss_36B8[0].detour[3].pos[1].z = -574.0f;
    lbl_1_bss_36B8[1].detour[0].side = 0;
    lbl_1_bss_36B8[1].detour[0].num = 2;
    lbl_1_bss_36B8[1].detour[0].dir[0].x = 1.0f;
    lbl_1_bss_36B8[1].detour[0].dir[0].y = 0.0f;
    lbl_1_bss_36B8[1].detour[0].dir[0].z = -1.0f;
    lbl_1_bss_36B8[1].detour[0].pos[0].x = -485.0f;
    lbl_1_bss_36B8[1].detour[0].pos[0].y = 0.0f;
    lbl_1_bss_36B8[1].detour[0].pos[0].z = -80.0f;
    lbl_1_bss_36B8[1].detour[0].dir[1].x = -1.0f;
    lbl_1_bss_36B8[1].detour[0].dir[1].y = 0.0f;
    lbl_1_bss_36B8[1].detour[0].dir[1].z = -1.0f;
    lbl_1_bss_36B8[1].detour[0].pos[1].x = -753.0f;
    lbl_1_bss_36B8[1].detour[0].pos[1].y = 0.0f;
    lbl_1_bss_36B8[1].detour[0].pos[1].z = -80.0f;
    lbl_1_bss_36B8[1].detour[2].side = 2;
    lbl_1_bss_36B8[1].detour[2].num = 2;
    lbl_1_bss_36B8[1].detour[2].dir[0].x = -1.0f;
    lbl_1_bss_36B8[1].detour[2].dir[0].y = 0.0f;
    lbl_1_bss_36B8[1].detour[2].dir[0].z = 1.0f;
    lbl_1_bss_36B8[1].detour[2].pos[0].x = -665.0f;
    lbl_1_bss_36B8[1].detour[2].pos[0].y = 0.0f;
    lbl_1_bss_36B8[1].detour[2].pos[0].z = 74.0f;
    lbl_1_bss_36B8[1].detour[2].dir[1].x = -1.0f;
    lbl_1_bss_36B8[1].detour[2].dir[1].y = 0.0f;
    lbl_1_bss_36B8[1].detour[2].dir[1].z = -1.0f;
    lbl_1_bss_36B8[1].detour[2].pos[1].x = -665.0f;
    lbl_1_bss_36B8[1].detour[2].pos[1].y = 0.0f;
    lbl_1_bss_36B8[1].detour[2].pos[1].z = -574.0f;
    lbl_1_bss_36B8[1].detour[3].side = 3;
    lbl_1_bss_36B8[1].detour[3].num = 2;
    lbl_1_bss_36B8[1].detour[3].dir[0].x = 1.0f;
    lbl_1_bss_36B8[1].detour[3].dir[0].y = 0.0f;
    lbl_1_bss_36B8[1].detour[3].dir[0].z = 1.0f;
    lbl_1_bss_36B8[1].detour[3].pos[0].x = -611.0f;
    lbl_1_bss_36B8[1].detour[3].pos[0].y = 0.0f;
    lbl_1_bss_36B8[1].detour[3].pos[0].z = 74.0f;
    lbl_1_bss_36B8[1].detour[3].dir[1].x = 1.0f;
    lbl_1_bss_36B8[1].detour[3].dir[1].y = 0.0f;
    lbl_1_bss_36B8[1].detour[3].dir[1].z = -1.0f;
    lbl_1_bss_36B8[1].detour[3].pos[1].x = -611.0f;
    lbl_1_bss_36B8[1].detour[3].pos[1].y = 0.0f;
    lbl_1_bss_36B8[1].detour[3].pos[1].z = -574.0f;
    lbl_1_bss_36B8[2].detour[2].side = 2;
    lbl_1_bss_36B8[2].detour[2].dir[0].x = -1.0f;
    lbl_1_bss_36B8[2].detour[2].dir[0].y = 0.0f;
    lbl_1_bss_36B8[2].detour[2].dir[0].z = 0.0f;
    lbl_1_bss_36B8[2].detour[2].pos[0].x = 153.0f;
    lbl_1_bss_36B8[2].detour[2].pos[0].y = 0.0f;
    lbl_1_bss_36B8[2].detour[2].pos[0].z = -514.0f;
    lbl_1_bss_36B8[2].detour[3].side = 3;
    lbl_1_bss_36B8[2].detour[3].dir[0].x = 1.0f;
    lbl_1_bss_36B8[2].detour[3].dir[0].y = 0.0f;
    lbl_1_bss_36B8[2].detour[3].dir[0].z = 0.0f;
    lbl_1_bss_36B8[2].detour[3].pos[0].x = -80.0f;
    lbl_1_bss_36B8[2].detour[3].pos[0].y = 0.0f;
    lbl_1_bss_36B8[2].detour[3].pos[0].z = -465.0f;
    lbl_1_bss_36B8[3].detour[0].side = 0;
    lbl_1_bss_36B8[3].detour[0].num = 2;
    lbl_1_bss_36B8[3].detour[0].dir[0].x = 1.0f;
    lbl_1_bss_36B8[3].detour[0].dir[0].y = 0.0f;
    lbl_1_bss_36B8[3].detour[0].dir[0].z = -1.0f;
    lbl_1_bss_36B8[3].detour[0].pos[0].x = 174.0f;
    lbl_1_bss_36B8[3].detour[0].pos[0].y = 0.0f;
    lbl_1_bss_36B8[3].detour[0].pos[0].z = -643.0f;
    lbl_1_bss_36B8[3].detour[0].dir[1].x = -1.0f;
    lbl_1_bss_36B8[3].detour[0].dir[1].y = 0.0f;
    lbl_1_bss_36B8[3].detour[0].dir[1].z = -1.0f;
    lbl_1_bss_36B8[3].detour[0].pos[1].x = -268.0f;
    lbl_1_bss_36B8[3].detour[0].pos[1].y = 0.0f;
    lbl_1_bss_36B8[3].detour[0].pos[1].z = -614.0f;
    lbl_1_bss_36B8[3].detour[1].side = 1;
    lbl_1_bss_36B8[3].detour[1].dir[0].x = 0.0f;
    lbl_1_bss_36B8[3].detour[1].dir[0].y = 0.0f;
    lbl_1_bss_36B8[3].detour[1].dir[0].z = 1.0f;
    lbl_1_bss_36B8[3].detour[1].pos[0].x = 153.0f;
    lbl_1_bss_36B8[3].detour[1].pos[0].y = 0.0f;
    lbl_1_bss_36B8[3].detour[1].pos[0].z = -514.0f;
    lbl_1_bss_36B8[3].detour[2].side = 2;
    lbl_1_bss_36B8[3].detour[2].num = 2;
    lbl_1_bss_36B8[3].detour[2].dir[0].x = -1.0f;
    lbl_1_bss_36B8[3].detour[2].dir[0].y = 0.0f;
    lbl_1_bss_36B8[3].detour[2].dir[0].z = 1.0f;
    lbl_1_bss_36B8[3].detour[2].pos[0].x = 17.0f;
    lbl_1_bss_36B8[3].detour[2].pos[0].y = 0.0f;
    lbl_1_bss_36B8[3].detour[2].pos[0].z = -500.0f;
    lbl_1_bss_36B8[3].detour[2].dir[1].x = -1.0f;
    lbl_1_bss_36B8[3].detour[2].dir[1].y = 0.0f;
    lbl_1_bss_36B8[3].detour[2].dir[1].z = -1.0f;
    lbl_1_bss_36B8[3].detour[2].pos[1].x = 40.0f;
    lbl_1_bss_36B8[3].detour[2].pos[1].y = 0.0f;
    lbl_1_bss_36B8[3].detour[2].pos[1].z = -741.0f;
    lbl_1_bss_36B8[3].detour[3].side = 3;
    lbl_1_bss_36B8[3].detour[3].dir[0].x = 1.0f;
    lbl_1_bss_36B8[3].detour[3].dir[0].y = 0.0f;
    lbl_1_bss_36B8[3].detour[3].dir[0].z = 0.0f;
    lbl_1_bss_36B8[3].detour[3].pos[0].x = -80.0f;
    lbl_1_bss_36B8[3].detour[3].pos[0].y = 0.0f;
    lbl_1_bss_36B8[3].detour[3].pos[0].z = -465.0f;
    lbl_1_bss_36B8[4].detour[0].side = 0;
    lbl_1_bss_36B8[4].detour[0].dir[0].x = 0.0f;
    lbl_1_bss_36B8[4].detour[0].dir[0].y = 0.0f;
    lbl_1_bss_36B8[4].detour[0].dir[0].z = -1.0f;
    lbl_1_bss_36B8[4].detour[0].pos[0].x = 17.0f;
    lbl_1_bss_36B8[4].detour[0].pos[0].y = 0.0f;
    lbl_1_bss_36B8[4].detour[0].pos[0].z = -362.0f;
    lbl_1_bss_36B8[4].detour[1].side = 1;
    lbl_1_bss_36B8[4].detour[1].num = 2;
    lbl_1_bss_36B8[4].detour[1].dir[0].x = 1.0f;
    lbl_1_bss_36B8[4].detour[1].dir[0].y = 0.0f;
    lbl_1_bss_36B8[4].detour[1].dir[0].z = 1.0f;
    lbl_1_bss_36B8[4].detour[1].pos[0].x = 446.0f;
    lbl_1_bss_36B8[4].detour[1].pos[0].y = 0.0f;
    lbl_1_bss_36B8[4].detour[1].pos[0].z = -318.0f;
    lbl_1_bss_36B8[4].detour[1].dir[1].x = -1.0f;
    lbl_1_bss_36B8[4].detour[1].dir[1].y = 0.0f;
    lbl_1_bss_36B8[4].detour[1].dir[1].z = 1.0f;
    lbl_1_bss_36B8[4].detour[1].pos[1].x = 2.0f;
    lbl_1_bss_36B8[4].detour[1].pos[1].y = 0.0f;
    lbl_1_bss_36B8[4].detour[1].pos[1].z = -316.0f;
    lbl_1_bss_36B8[4].detour[3].side = 3;
    lbl_1_bss_36B8[4].detour[3].num = 2;
    lbl_1_bss_36B8[4].detour[3].dir[0].x = 1.0f;
    lbl_1_bss_36B8[4].detour[3].dir[0].y = 0.0f;
    lbl_1_bss_36B8[4].detour[3].dir[0].z = 1.0f;
    lbl_1_bss_36B8[4].detour[3].pos[0].x = 160.0f;
    lbl_1_bss_36B8[4].detour[3].pos[0].y = 0.0f;
    lbl_1_bss_36B8[4].detour[3].pos[0].z = -193.0f;
    lbl_1_bss_36B8[4].detour[3].dir[1].x = 1.0f;
    lbl_1_bss_36B8[4].detour[3].dir[1].y = 0.0f;
    lbl_1_bss_36B8[4].detour[3].dir[1].z = -1.0f;
    lbl_1_bss_36B8[4].detour[3].pos[1].x = 121.0f;
    lbl_1_bss_36B8[4].detour[3].pos[1].y = 0.0f;
    lbl_1_bss_36B8[4].detour[3].pos[1].z = -444.0f;
    lbl_1_bss_36B8[5].detour[0].side = 0;
    lbl_1_bss_36B8[5].detour[0].num = 2;
    lbl_1_bss_36B8[5].detour[0].dir[0].x = 1.0f;
    lbl_1_bss_36B8[5].detour[0].dir[0].y = 0.0f;
    lbl_1_bss_36B8[5].detour[0].dir[0].z = -1.0f;
    lbl_1_bss_36B8[5].detour[0].pos[0].x = 442.0f;
    lbl_1_bss_36B8[5].detour[0].pos[0].y = 0.0f;
    lbl_1_bss_36B8[5].detour[0].pos[0].z = -153.0f;
    lbl_1_bss_36B8[5].detour[0].dir[1].x = -1.0f;
    lbl_1_bss_36B8[5].detour[0].dir[1].y = 0.0f;
    lbl_1_bss_36B8[5].detour[0].dir[1].z = -1.0f;
    lbl_1_bss_36B8[5].detour[0].pos[1].x = 217.0f;
    lbl_1_bss_36B8[5].detour[0].pos[1].y = 0.0f;
    lbl_1_bss_36B8[5].detour[0].pos[1].z = -141.0f;
    lbl_1_bss_36B8[5].detour[1].side = 1;
    lbl_1_bss_36B8[5].detour[1].num = 2;
    lbl_1_bss_36B8[5].detour[1].dir[0].x = 1.0f;
    lbl_1_bss_36B8[5].detour[1].dir[0].y = 0.0f;
    lbl_1_bss_36B8[5].detour[1].dir[0].z = 1.0f;
    lbl_1_bss_36B8[5].detour[1].pos[0].x = 446.0f;
    lbl_1_bss_36B8[5].detour[1].pos[0].y = 0.0f;
    lbl_1_bss_36B8[5].detour[1].pos[0].z = -318.0f;
    lbl_1_bss_36B8[5].detour[1].dir[1].x = -1.0f;
    lbl_1_bss_36B8[5].detour[1].dir[1].y = 0.0f;
    lbl_1_bss_36B8[5].detour[1].dir[1].z = 1.0f;
    lbl_1_bss_36B8[5].detour[1].pos[1].x = 2.0f;
    lbl_1_bss_36B8[5].detour[1].pos[1].y = 0.0f;
    lbl_1_bss_36B8[5].detour[1].pos[1].z = -316.0f;
    lbl_1_bss_36B8[5].detour[2].side = 2;
    lbl_1_bss_36B8[5].detour[2].num = 2;
    lbl_1_bss_36B8[5].detour[2].dir[0].x = -1.0f;
    lbl_1_bss_36B8[5].detour[2].dir[0].y = 0.0f;
    lbl_1_bss_36B8[5].detour[2].dir[0].z = 1.0f;
    lbl_1_bss_36B8[5].detour[2].pos[0].x = 316.0f;
    lbl_1_bss_36B8[5].detour[2].pos[0].y = 0.0f;
    lbl_1_bss_36B8[5].detour[2].pos[0].z = -46.0f;
    lbl_1_bss_36B8[5].detour[2].dir[1].x = -1.0f;
    lbl_1_bss_36B8[5].detour[2].dir[1].y = 0.0f;
    lbl_1_bss_36B8[5].detour[2].dir[1].z = -1.0f;
    lbl_1_bss_36B8[5].detour[2].pos[1].x = 324.0f;
    lbl_1_bss_36B8[5].detour[2].pos[1].y = 0.0f;
    lbl_1_bss_36B8[5].detour[2].pos[1].z = -442.0f;
    lbl_1_bss_36B8[5].detour[3].side = 3;
    lbl_1_bss_36B8[5].detour[3].dir[0].x = 1.0f;
    lbl_1_bss_36B8[5].detour[3].dir[0].y = 0.0f;
    lbl_1_bss_36B8[5].detour[3].dir[0].z = 0.0f;
    lbl_1_bss_36B8[5].detour[3].pos[0].x = 365.0f;
    lbl_1_bss_36B8[5].detour[3].pos[0].y = 0.0f;
    lbl_1_bss_36B8[5].detour[3].pos[0].z = -46.0f;
    lbl_1_bss_36B8[6].detour[0].side = 0;
    lbl_1_bss_36B8[6].detour[0].dir[0].x = 0.0f;
    lbl_1_bss_36B8[6].detour[0].dir[0].y = 0.0f;
    lbl_1_bss_36B8[6].detour[0].dir[0].z = -1.0f;
    lbl_1_bss_36B8[6].detour[0].pos[0].x = 432.0f;
    lbl_1_bss_36B8[6].detour[0].pos[0].y = 0.0f;
    lbl_1_bss_36B8[6].detour[0].pos[0].z = 410.0f;
    lbl_1_bss_36B8[6].detour[1].side = 1;
    lbl_1_bss_36B8[6].detour[1].dir[0].x = 0.0f;
    lbl_1_bss_36B8[6].detour[1].dir[0].y = 0.0f;
    lbl_1_bss_36B8[6].detour[1].dir[0].z = 1.0f;
    lbl_1_bss_36B8[6].detour[1].pos[0].x = 519.0f;
    lbl_1_bss_36B8[6].detour[1].pos[0].y = 0.0f;
    lbl_1_bss_36B8[6].detour[1].pos[0].z = -17.0f;
    lbl_1_bss_36B8[7].detour[1].side = 1;
    lbl_1_bss_36B8[7].detour[1].dir[0].x = 0.0f;
    lbl_1_bss_36B8[7].detour[1].dir[0].y = 0.0f;
    lbl_1_bss_36B8[7].detour[1].dir[0].z = 1.0f;
    lbl_1_bss_36B8[7].detour[1].pos[0].x = 519.0f;
    lbl_1_bss_36B8[7].detour[1].pos[0].y = 0.0f;
    lbl_1_bss_36B8[7].detour[1].pos[0].z = -17.0f;
    lbl_1_bss_36B8[7].detour[2].side = 2;
    lbl_1_bss_36B8[7].detour[2].dir[0].x = -1.0f;
    lbl_1_bss_36B8[7].detour[2].dir[0].y = 0.0f;
    lbl_1_bss_36B8[7].detour[2].dir[0].z = 0.0f;
    lbl_1_bss_36B8[7].detour[2].pos[0].x = 576.0f;
    lbl_1_bss_36B8[7].detour[2].pos[0].y = 0.0f;
    lbl_1_bss_36B8[7].detour[2].pos[0].z = 446.0f;
    lbl_1_bss_36B8[7].detour[3].side = 3;
    lbl_1_bss_36B8[7].detour[3].num = 2;
    lbl_1_bss_36B8[7].detour[3].dir[0].x = 1.0f;
    lbl_1_bss_36B8[7].detour[3].dir[0].y = 0.0f;
    lbl_1_bss_36B8[7].detour[3].dir[0].z = 1.0f;
    lbl_1_bss_36B8[7].detour[3].pos[0].x = 624.0f;
    lbl_1_bss_36B8[7].detour[3].pos[0].y = 0.0f;
    lbl_1_bss_36B8[7].detour[3].pos[0].z = 458.0f;
    lbl_1_bss_36B8[7].detour[3].dir[1].x = 1.0f;
    lbl_1_bss_36B8[7].detour[3].dir[1].y = 0.0f;
    lbl_1_bss_36B8[7].detour[3].dir[1].z = -1.0f;
    lbl_1_bss_36B8[7].detour[3].pos[1].x = 615.0f;
    lbl_1_bss_36B8[7].detour[3].pos[1].y = 0.0f;
    lbl_1_bss_36B8[7].detour[3].pos[1].z = -184.0f;
    lbl_1_bss_36B8[8].detour[0].side = 0;
    lbl_1_bss_36B8[8].detour[0].num = 2;
    lbl_1_bss_36B8[8].detour[0].dir[0].x = 1.0f;
    lbl_1_bss_36B8[8].detour[0].dir[0].y = 0.0f;
    lbl_1_bss_36B8[8].detour[0].dir[0].z = -1.0f;
    lbl_1_bss_36B8[8].detour[0].pos[0].x = 746.0f;
    lbl_1_bss_36B8[8].detour[0].pos[0].y = 0.0f;
    lbl_1_bss_36B8[8].detour[0].pos[0].z = 317.0f;
    lbl_1_bss_36B8[8].detour[0].dir[1].x = -1.0f;
    lbl_1_bss_36B8[8].detour[0].dir[1].y = 0.0f;
    lbl_1_bss_36B8[8].detour[0].dir[1].z = -1.0f;
    lbl_1_bss_36B8[8].detour[0].pos[1].x = 486.0f;
    lbl_1_bss_36B8[8].detour[0].pos[1].y = 0.0f;
    lbl_1_bss_36B8[8].detour[0].pos[1].z = 314.0f;
    lbl_1_bss_36B8[8].detour[2].side = 2;
    lbl_1_bss_36B8[8].detour[2].dir[0].x = -1.0f;
    lbl_1_bss_36B8[8].detour[2].dir[0].y = 0.0f;
    lbl_1_bss_36B8[8].detour[2].dir[0].z = 0.0f;
    lbl_1_bss_36B8[8].detour[2].pos[0].x = 576.0f;
    lbl_1_bss_36B8[8].detour[2].pos[0].y = 0.0f;
    lbl_1_bss_36B8[8].detour[2].pos[0].z = 446.0f;
    lbl_1_bss_36B8[8].detour[3].side = 3;
    lbl_1_bss_36B8[8].detour[3].num = 2;
    lbl_1_bss_36B8[8].detour[3].dir[0].x = 1.0f;
    lbl_1_bss_36B8[8].detour[3].dir[0].y = 0.0f;
    lbl_1_bss_36B8[8].detour[3].dir[0].z = 1.0f;
    lbl_1_bss_36B8[8].detour[3].pos[0].x = 624.0f;
    lbl_1_bss_36B8[8].detour[3].pos[0].y = 0.0f;
    lbl_1_bss_36B8[8].detour[3].pos[0].z = 458.0f;
    lbl_1_bss_36B8[8].detour[3].dir[1].x = 1.0f;
    lbl_1_bss_36B8[8].detour[3].dir[1].y = 0.0f;
    lbl_1_bss_36B8[8].detour[3].dir[1].z = -1.0f;
    lbl_1_bss_36B8[8].detour[3].pos[1].x = 615.0f;
    lbl_1_bss_36B8[8].detour[3].pos[1].y = 0.0f;
    lbl_1_bss_36B8[8].detour[3].pos[1].z = -184.0f;
    lbl_1_bss_36B8[9].detour[0].side = 0;
    lbl_1_bss_36B8[9].detour[0].num = 2;
    lbl_1_bss_36B8[9].detour[0].dir[0].x = 1.0f;
    lbl_1_bss_36B8[9].detour[0].dir[0].y = 0.0f;
    lbl_1_bss_36B8[9].detour[0].dir[0].z = -1.0f;
    lbl_1_bss_36B8[9].detour[0].pos[0].x = -210.0f;
    lbl_1_bss_36B8[9].detour[0].pos[0].y = 0.0f;
    lbl_1_bss_36B8[9].detour[0].pos[0].z = 320.0f;
    lbl_1_bss_36B8[9].detour[0].dir[1].x = -1.0f;
    lbl_1_bss_36B8[9].detour[0].dir[1].y = 0.0f;
    lbl_1_bss_36B8[9].detour[0].dir[1].z = -1.0f;
    lbl_1_bss_36B8[9].detour[0].pos[1].x = -645.0f;
    lbl_1_bss_36B8[9].detour[0].pos[1].y = 0.0f;
    lbl_1_bss_36B8[9].detour[0].pos[1].z = 320.0f;
    lbl_1_bss_36B8[9].detour[1].side = 1;
    lbl_1_bss_36B8[9].detour[1].dir[0].x = 0.0f;
    lbl_1_bss_36B8[9].detour[1].dir[0].y = 0.0f;
    lbl_1_bss_36B8[9].detour[1].dir[0].z = 1.0f;
    lbl_1_bss_36B8[9].detour[1].pos[0].x = -659.0f;
    lbl_1_bss_36B8[9].detour[1].pos[0].y = 0.0f;
    lbl_1_bss_36B8[9].detour[1].pos[0].z = 355.0f;
    lbl_1_bss_36B8[9].detour[3].side = 3;
    lbl_1_bss_36B8[9].detour[3].num = 2;
    lbl_1_bss_36B8[9].detour[3].dir[0].x = 1.0f;
    lbl_1_bss_36B8[9].detour[3].dir[0].y = 0.0f;
    lbl_1_bss_36B8[9].detour[3].dir[0].z = 1.0f;
    lbl_1_bss_36B8[9].detour[3].pos[0].x = -519.0f;
    lbl_1_bss_36B8[9].detour[3].pos[0].y = 0.0f;
    lbl_1_bss_36B8[9].detour[3].pos[0].z = 415.0f;
    lbl_1_bss_36B8[9].detour[3].dir[1].x = 1.0f;
    lbl_1_bss_36B8[9].detour[3].dir[1].y = 0.0f;
    lbl_1_bss_36B8[9].detour[3].dir[1].z = -1.0f;
    lbl_1_bss_36B8[9].detour[3].pos[1].x = -543.0f;
    lbl_1_bss_36B8[9].detour[3].pos[1].y = 0.0f;
    lbl_1_bss_36B8[9].detour[3].pos[1].z = 218.0f;
    lbl_1_bss_36B8[10].detour[0].side = 0;
    lbl_1_bss_36B8[10].detour[0].num = 2;
    lbl_1_bss_36B8[10].detour[0].dir[0].x = 1.0f;
    lbl_1_bss_36B8[10].detour[0].dir[0].y = 0.0f;
    lbl_1_bss_36B8[10].detour[0].dir[0].z = -1.0f;
    lbl_1_bss_36B8[10].detour[0].pos[0].x = -210.0f;
    lbl_1_bss_36B8[10].detour[0].pos[0].y = 0.0f;
    lbl_1_bss_36B8[10].detour[0].pos[0].z = 320.0f;
    lbl_1_bss_36B8[10].detour[0].dir[1].x = -1.0f;
    lbl_1_bss_36B8[10].detour[0].dir[1].y = 0.0f;
    lbl_1_bss_36B8[10].detour[0].dir[1].z = -1.0f;
    lbl_1_bss_36B8[10].detour[0].pos[1].x = -645.0f;
    lbl_1_bss_36B8[10].detour[0].pos[1].y = 0.0f;
    lbl_1_bss_36B8[10].detour[0].pos[1].z = 320.0f;
    lbl_1_bss_36B8[10].detour[1].side = 1;
    lbl_1_bss_36B8[10].detour[1].num = 2;
    lbl_1_bss_36B8[10].detour[1].dir[0].x = 1.0f;
    lbl_1_bss_36B8[10].detour[1].dir[0].y = 0.0f;
    lbl_1_bss_36B8[10].detour[1].dir[0].z = 1.0f;
    lbl_1_bss_36B8[10].detour[1].pos[0].x = -215.0f;
    lbl_1_bss_36B8[10].detour[1].pos[0].y = 0.0f;
    lbl_1_bss_36B8[10].detour[1].pos[0].z = 162.0f;
    lbl_1_bss_36B8[10].detour[1].dir[1].x = -1.0f;
    lbl_1_bss_36B8[10].detour[1].dir[1].y = 0.0f;
    lbl_1_bss_36B8[10].detour[1].dir[1].z = 1.0f;
    lbl_1_bss_36B8[10].detour[1].pos[1].x = -415.0f;
    lbl_1_bss_36B8[10].detour[1].pos[1].y = 0.0f;
    lbl_1_bss_36B8[10].detour[1].pos[1].z = 160.0f;
    lbl_1_bss_36B8[10].detour[2].side = 2;
    lbl_1_bss_36B8[10].detour[2].num = 2;
    lbl_1_bss_36B8[10].detour[2].dir[0].x = -1.0f;
    lbl_1_bss_36B8[10].detour[2].dir[0].y = 0.0f;
    lbl_1_bss_36B8[10].detour[2].dir[0].z = 1.0f;
    lbl_1_bss_36B8[10].detour[2].pos[0].x = -313.0f;
    lbl_1_bss_36B8[10].detour[2].pos[0].y = 0.0f;
    lbl_1_bss_36B8[10].detour[2].pos[0].z = 430.0f;
    lbl_1_bss_36B8[10].detour[2].dir[1].x = -1.0f;
    lbl_1_bss_36B8[10].detour[2].dir[1].y = 0.0f;
    lbl_1_bss_36B8[10].detour[2].dir[1].z = -1.0f;
    lbl_1_bss_36B8[10].detour[2].pos[1].x = -337.0f;
    lbl_1_bss_36B8[10].detour[2].pos[1].y = 0.0f;
    lbl_1_bss_36B8[10].detour[2].pos[1].z = 56.0f;
    lbl_1_bss_36B8[10].detour[3].side = 3;
    lbl_1_bss_36B8[10].detour[3].num = 2;
    lbl_1_bss_36B8[10].detour[3].dir[0].x = 1.0f;
    lbl_1_bss_36B8[10].detour[3].dir[0].y = 0.0f;
    lbl_1_bss_36B8[10].detour[3].dir[0].z = 0.0f;
    lbl_1_bss_36B8[10].detour[3].pos[0].x = -265.0f;
    lbl_1_bss_36B8[10].detour[3].pos[0].y = 0.0f;
    lbl_1_bss_36B8[10].detour[3].pos[0].z = 17.0f;
    lbl_1_bss_36B8[11].detour[1].side = 1;
    lbl_1_bss_36B8[11].detour[1].num = 2;
    lbl_1_bss_36B8[11].detour[1].dir[0].x = 1.0f;
    lbl_1_bss_36B8[11].detour[1].dir[0].y = 0.0f;
    lbl_1_bss_36B8[11].detour[1].dir[0].z = 1.0f;
    lbl_1_bss_36B8[11].detour[1].pos[0].x = -289.0f;
    lbl_1_bss_36B8[11].detour[1].pos[0].y = 0.0f;
    lbl_1_bss_36B8[11].detour[1].pos[0].z = 674.0f;
    lbl_1_bss_36B8[11].detour[1].dir[1].x = -1.0f;
    lbl_1_bss_36B8[11].detour[1].dir[1].y = 0.0f;
    lbl_1_bss_36B8[11].detour[1].dir[1].z = 1.0f;
    lbl_1_bss_36B8[11].detour[1].pos[1].x = -524.0f;
    lbl_1_bss_36B8[11].detour[1].pos[1].y = 0.0f;
    lbl_1_bss_36B8[11].detour[1].pos[1].z = 668.0f;
    lbl_1_bss_36B8[11].detour[2].side = 2;
    lbl_1_bss_36B8[11].detour[2].dir[0].x = -1.0f;
    lbl_1_bss_36B8[11].detour[2].dir[0].y = 0.0f;
    lbl_1_bss_36B8[11].detour[2].dir[0].z = 0.0f;
    lbl_1_bss_36B8[11].detour[2].pos[0].x = -403.0f;
    lbl_1_bss_36B8[11].detour[2].pos[0].y = 0.0f;
    lbl_1_bss_36B8[11].detour[2].pos[0].z = 556.0f;
    lbl_1_bss_36B8[11].detour[3].side = 3;
    lbl_1_bss_36B8[11].detour[3].dir[0].x = 1.0f;
    lbl_1_bss_36B8[11].detour[3].dir[0].y = 0.0f;
    lbl_1_bss_36B8[11].detour[3].dir[0].z = 0.0f;
    lbl_1_bss_36B8[11].detour[3].pos[0].x = -414.0f;
    lbl_1_bss_36B8[11].detour[3].pos[0].y = 0.0f;
    lbl_1_bss_36B8[11].detour[3].pos[0].z = 530.0f;
    lbl_1_bss_36B8[12].detour[2].side = 2;
    lbl_1_bss_36B8[12].detour[2].dir[0].x = -1.0f;
    lbl_1_bss_36B8[12].detour[2].dir[0].y = 0.0f;
    lbl_1_bss_36B8[12].detour[2].dir[0].z = 0.0f;
    lbl_1_bss_36B8[12].detour[2].pos[0].x = 378.0f;
    lbl_1_bss_36B8[12].detour[2].pos[0].y = 0.0f;
    lbl_1_bss_36B8[12].detour[2].pos[0].z = 490.0f;
    lbl_1_bss_36B8[12].detour[3].side = 3;
    lbl_1_bss_36B8[12].detour[3].dir[0].x = 1.0f;
    lbl_1_bss_36B8[12].detour[3].dir[0].y = 0.0f;
    lbl_1_bss_36B8[12].detour[3].dir[0].z = 0.0f;
    lbl_1_bss_36B8[12].detour[3].pos[0].x = 42.0f;
    lbl_1_bss_36B8[12].detour[3].pos[0].y = 0.0f;
    lbl_1_bss_36B8[12].detour[3].pos[0].z = 412.0f;
    lbl_1_bss_36B8[13].detour[0].side = 0;
    lbl_1_bss_36B8[13].detour[0].dir[0].x = 0.0f;
    lbl_1_bss_36B8[13].detour[0].dir[0].y = 0.0f;
    lbl_1_bss_36B8[13].detour[0].dir[0].z = -1.0f;
    lbl_1_bss_36B8[13].detour[0].pos[0].x = 81.0f;
    lbl_1_bss_36B8[13].detour[0].pos[0].y = 0.0f;
    lbl_1_bss_36B8[13].detour[0].pos[0].z = 587.0f;
    lbl_1_bss_36B8[13].detour[1].side = 1;
    lbl_1_bss_36B8[13].detour[1].num = 2;
    lbl_1_bss_36B8[13].detour[1].dir[0].x = 1.0f;
    lbl_1_bss_36B8[13].detour[1].dir[0].y = 0.0f;
    lbl_1_bss_36B8[13].detour[1].dir[0].z = 1.0f;
    lbl_1_bss_36B8[13].detour[1].pos[0].x = 497.0f;
    lbl_1_bss_36B8[13].detour[1].pos[0].y = 0.0f;
    lbl_1_bss_36B8[13].detour[1].pos[0].z = 612.0f;
    lbl_1_bss_36B8[13].detour[1].dir[1].x = -1.0f;
    lbl_1_bss_36B8[13].detour[1].dir[1].y = 0.0f;
    lbl_1_bss_36B8[13].detour[1].dir[1].z = 1.0f;
    lbl_1_bss_36B8[13].detour[1].pos[1].x = 117.0f;
    lbl_1_bss_36B8[13].detour[1].pos[1].y = 0.0f;
    lbl_1_bss_36B8[13].detour[1].pos[1].z = 598.0f;
    lbl_1_bss_36B8[13].detour[2].side = 2;
    lbl_1_bss_36B8[13].detour[2].dir[0].x = -1.0f;
    lbl_1_bss_36B8[13].detour[2].dir[0].y = 0.0f;
    lbl_1_bss_36B8[13].detour[2].dir[0].z = 0.0f;
    lbl_1_bss_36B8[13].detour[2].pos[0].x = 378.0f;
    lbl_1_bss_36B8[13].detour[2].pos[0].y = 0.0f;
    lbl_1_bss_36B8[13].detour[2].pos[0].z = 490.0f;
    lbl_1_bss_36B8[13].detour[3].side = 3;
    lbl_1_bss_36B8[13].detour[3].num = 2;
    lbl_1_bss_36B8[13].detour[3].dir[0].x = 1.0f;
    lbl_1_bss_36B8[13].detour[3].dir[0].y = 0.0f;
    lbl_1_bss_36B8[13].detour[3].dir[0].z = 1.0f;
    lbl_1_bss_36B8[13].detour[3].pos[0].x = 204.0f;
    lbl_1_bss_36B8[13].detour[3].pos[0].y = 0.0f;
    lbl_1_bss_36B8[13].detour[3].pos[0].z = 734.0f;
    lbl_1_bss_36B8[13].detour[3].dir[1].x = 1.0f;
    lbl_1_bss_36B8[13].detour[3].dir[1].y = 0.0f;
    lbl_1_bss_36B8[13].detour[3].dir[1].z = -1.0f;
    lbl_1_bss_36B8[13].detour[3].pos[1].x = 248.0f;
    lbl_1_bss_36B8[13].detour[3].pos[1].y = 0.0f;
    lbl_1_bss_36B8[13].detour[3].pos[1].z = 508.0f;
    for (i = 0; i < M660_WALL_MAX; i++) {
        for (j = 0; j < 4; j++) {
            if (lbl_1_bss_36B8[i].detour[j].side != -1) {
                for (k = 0; k < lbl_1_bss_36B8[i].detour[j].num; k++) {
                    pos = lbl_1_bss_36B8[i].detour[j].pos[k];
                    angle = lbl_1_bss_1F4.unk78 + (180.0 * (atan2(pos.x, pos.z) / M_PI));
                    dist = sqrt((pos.x * pos.x) + (pos.z * pos.z));
                    pos.x = dist * sin((M_PI * angle) / 180.0);
                    pos.z = dist * cos((M_PI * angle) / 180.0);
                    lbl_1_bss_36B8[i].detour[j].pos[k] = pos;
                    dir = lbl_1_bss_36B8[i].detour[j].dir[k];
                    for (no = 0; no < 8; no++) {
                        if (dir.x == dirTbl[no][1] && dir.z == dirTbl[no][2]) {
                            angle = dirTbl[no][0];
                            break;
                        }
                    }
                    angle += lbl_1_bss_1F4.unk78;
                    if (angle >= 360.0f) {
                        angle -= 360.0f;
                    }
                    no = angle / 45.0f;
                    dir.x = dirTbl[no][1];
                    dir.z = dirTbl[no][2];
                    lbl_1_bss_36B8[i].detour[j].dir[k] = dir;
                }
            }
        }
    }
    no = lbl_1_bss_1F4.unk78 / 90.0f;
    for (i = 0; i < no; i++) {
        for (j = 0; j < M660_WALL_MAX; j++) {
            detour = lbl_1_bss_36B8[j].detour[2];
            lbl_1_bss_36B8[j].detour[2] = lbl_1_bss_36B8[j].detour[0];
            lbl_1_bss_36B8[j].detour[0] = lbl_1_bss_36B8[j].detour[3];
            lbl_1_bss_36B8[j].detour[3] = lbl_1_bss_36B8[j].detour[1];
            lbl_1_bss_36B8[j].detour[1] = detour;
        }
    }
}

void fn_1_11F50(void)
{
    s16 i;
    s16 done = 0;
    M660_PLAYER *player;

    for (i = 0; i < 2; i++) {
        player = &lbl_1_bss_2DC[i];
        if (player->comF != 0 && (player->unk1B == 0 || player->unk1B == 2)) {
            player->comBtn = 0;
            player->comBtnDown = 0;
            player->comStkX = 0;
            player->comStkY = 0;
            switch (player->comStat) {
                case 0:
                    player->comStat++;
                case 1:
                    fn_1_13C6C(player);
                    break;
            }
        }
    }
}

s16 fn_1_12030(M660_PLAYER *player, s16 stopF)
{
    s16 result = 0;
    s16 done = 0;
    HuVecF pos;
    HuVecF dir;
    float angle;
    float rot;
    float ofs;
    float time;

    switch (player->comMoveMode) {
        case 0:
            MgPlayerComStkOn(lbl_1_bss_1E8.player[player->no]);
            player->comChasePos = player->comPos;
            dir.x = player->comPos.x - player->pos.x;
            dir.z = player->comPos.z - player->pos.z;
            angle = 180.0 * (atan2(dir.x, dir.z) / M_PI);
            player->comAngle = angle;
            player->comDist = sqrt((dir.x * dir.x) + (dir.z * dir.z));
            rot = player->rot.y;
            if ((angle > 90.0f && rot < -90.0f) || (angle < -90.0f && rot > 90.0f)) {
                angle = ANGLE_REV(angle);
                rot = ANGLE_REV(rot);
                ofs = ABS_F(angle + rot);
                if (player->rot.y > 0.0f) {
                    ofs *= -1.0f;
                }
            } else {
                ofs = rot - angle;
            }
            player->comAngleOfs = player->comAngleStart = ofs;
            player->comStart = player->pos;
            player->comMoveMode = 2;
            break;
        case 1:
            if (player->comDist > 5.0f) {
                time = 10.0f;
                done = fn_1_2E80(&player->comAngleOfs, time, player->comAngleStart, 0.0f);
                pos.x = player->comStart.x + (player->comDist * sin((M_PI * (player->comAngle + player->comAngleOfs)) / 180.0));
                pos.z = player->comStart.z + (player->comDist * cos((M_PI * (player->comAngle + player->comAngleOfs)) / 180.0));
                MgPlayerVecChase(lbl_1_bss_1E8.player[player->no], &pos, player->comSpeed, player->comRadius);
                if (done == 0) {
                    player->comMoveMode++;
                }
            } else {
                player->comMoveMode++;
            }
            break;
        case 2:
            player->comChasePos = player->comPos;
            pos = player->comChasePos;
            done = MgPlayerVecChase(lbl_1_bss_1E8.player[player->no], &pos, player->comSpeed, player->comRadius);
            if (done != 0) {
                if (stopF != 0) {
                    player->comMoveMode++;
                } else {
                    result = 1;
                }
            }
            break;
        case 3:
            MgPlayerComStkOff(lbl_1_bss_1E8.player[player->no]);
            player->comMoveMode = 0;
            result = 1;
            break;
    }
    return result;
}

s16 fn_1_1265C(M660_PLAYER *player)
{
    s16 result = 0;
    s16 node[2];
    HuVecF dir;
    s16 no;
    s16 other;
    float dist;
    float rate;

    switch (player->comSwapMode) {
        case 0:
            if (player->unk62 > 10 && lbl_1_bss_2DC[player->no ^ 1].comF != 0) {
                node[0] = lbl_1_bss_2DC[0].comNode;
                node[1] = lbl_1_bss_2DC[1].comNode;
                if (player->comDif != lbl_1_bss_2DC[player->no ^ 1].comDif && ((lbl_1_bss_2688[node[0]].flag & 0xFF) || (lbl_1_bss_2688[node[1]].flag & 0xFF))) {
                    no = (lbl_1_bss_2DC[0].comDif < lbl_1_bss_2DC[1].comDif) ? 0 : 1;
                    other = no ^ 1;
                    node[0] = lbl_1_bss_2DC[no].comNode;
                    node[1] = lbl_1_bss_2DC[other].comNode;
                    dir.x = lbl_1_bss_2688[node[1]].pos.x - lbl_1_bss_2DC[other].pos.x;
                    dir.z = lbl_1_bss_2688[node[1]].pos.z - lbl_1_bss_2DC[other].pos.z;
                    dist = sqrt((dir.x * dir.x) + (dir.z * dir.z));
                    dist = (dist == 0.0f) ? 1.0f : dist;
                    rate = (dist) ? (200.0f / dist) : 0.0f;
                    dir.x *= rate;
                    dir.z *= rate;
                    lbl_1_bss_2DC[no].comPos.x = dir.x + lbl_1_bss_2DC[other].pos.x;
                    lbl_1_bss_2DC[no].comPos.z = dir.z + lbl_1_bss_2DC[other].pos.z;
                    lbl_1_bss_2DC[no].comGoal = lbl_1_bss_2DC[no].comPos;
                } else {
                    node[0] = player->comNode;
                    player->comNode = lbl_1_bss_2DC[player->no ^ 1].comNode;
                    lbl_1_bss_2DC[player->no ^ 1].comNode = node[0];
                    player->comGoal = lbl_1_bss_2688[player->comNode].pos;
                    player->comPos = player->comGoal;
                    lbl_1_bss_2DC[player->no ^ 1].comPos = lbl_1_bss_2DC[player->no ^ 1].comGoal = lbl_1_bss_2688[lbl_1_bss_2DC[player->no ^ 1].comNode].pos;
                }
                player->unk62 = 0;
                lbl_1_bss_2DC[player->no ^ 1].unk62 = 0;
                result = 2;
            }
            break;
        case 1:
            break;
    }
    return result;
}

s16 fn_1_12CA8(M660_PLAYER *player)
{
    s16 result = 0;
    s16 done = 0;
    s16 swap;
    HuVecF dir;
    M660_MODEL *modelOld;
    M660_MODEL *model;
    s16 wall;
    s16 side;
    s16 i;
    s16 num;

    dir.x = (player->comGoal.x - player->pos.x > 0.0f) ? 1.0f : -1.0f;
    dir.y = 0.0f;
    dir.z = (player->comGoal.z - player->pos.z > 0.0f) ? 1.0f : -1.0f;
    player->comDetourTimer++;
    switch (player->comDetourMode) {
        case 0:
            player->comPos = player->comGoal;
            swap = fn_1_1265C(player);
            if (player->unkE0 == 0 && player->unkE2 != 0) {
                player->comDetourTimer = 0;
                result = 1;
                break;
            }
            done = fn_1_12030(player, 0);
            if (swap != 0) {
                break;
            }
            if (done != 0 || player->comDetourTimer > 300) {
                player->comDetourTimer = 0;
                result = 1;
                break;
            }
            if (player->hitNo[0] == -1) {
                break;
            }
            player->comDetourMode++;
        case 1:
            model = &lbl_1_bss_60C[player->hitNo[0]];
            modelOld = &lbl_1_bss_60C[player->hitNo[1]];
            wall = player->hitNo[0] - 31;
            side = player->hitSide[0];
            if (lbl_1_bss_36B8[wall].detour[side].side != -1) {
                for (i = 0; i < lbl_1_bss_36B8[wall].detour[side].num; i++) {
                    num = 0;
                    if (lbl_1_bss_36B8[wall].detour[side].dir[i].x) {
                        if (!dir.x || dir.x == lbl_1_bss_36B8[wall].detour[side].dir[i].x) {
                            num++;
                        }
                    } else {
                        num++;
                    }
                    if (lbl_1_bss_36B8[wall].detour[side].dir[i].z) {
                        if (!dir.z || dir.z == lbl_1_bss_36B8[wall].detour[side].dir[i].z) {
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
            player->comPos = lbl_1_bss_36B8[player->comDetourWall].detour[player->comDetourSide].pos[player->comDetourNo];
            done = fn_1_1265C(player);
            if (done == 2) {
                player->comDetourMode = 0;
                break;
            }
            (player->hitNo[0] != -1 && player->hitNo[0] == player->hitNoPrev[0] && player->hitSide[0] == player->hitSidePrev[0]) ? player->comDetourStop++ : (player->comDetourStop = 0);
            if (player->comDetourStop > 60) {
                player->comDetourMode = 0;
                break;
            }
            player->comRadius = 10.1f;
            done = fn_1_12030(player, 0);
            if (done != 0) {
                player->comDetourMode = 0;
            }
            break;
    }
    return result;
}

s16 fn_1_131C8(M660_PLAYER *player, s16 farF, s16 centerF)
{
    s16 result = 0;
    s16 modelTbl[3] = { 45, 50, 53 };
    float best = (farF != 0) ? -1.0f : 99999.0f;
    float distMin = 100.0f;
    float distMax = lbl_1_bss_60C[modelTbl[lbl_1_bss_1F4.unk9E]].size.x;
    s16 num;
    s16 flag;
    s16 i;
    s16 no;
    M660_NODE *node;
    HuVecF dir;
    HuVecF pos;
    float dist;
    float distOther;

    if (centerF != 0) {
        flag = 16;
        farF = 0;
        best = 99999.0f;
    } else {
        flag = 0;
    }
    for (i = 0, num = 0; i < lbl_1_bss_3688.num; i++) {
        node = &lbl_1_bss_2688[i];
        if (node->flag == flag) {
            num++;
            dir.x = player->pos.x - node->pos.x;
            dir.z = player->pos.z - node->pos.z;
            dist = sqrt((dir.x * dir.x) + (dir.z * dir.z));
            if (lbl_1_bss_2DC[player->no ^ 1].comF != 0 && player->no == 1) {
                dir.x = lbl_1_bss_2DC[player->no ^ 1].comGoal.x - node->pos.x;
                dir.z = lbl_1_bss_2DC[player->no ^ 1].comGoal.z - node->pos.z;
                distOther = sqrt((dir.x * dir.x) + (dir.z * dir.z));
            } else {
                distOther = 9999.0f;
            }
            if (farF == 0) {
                if (best > dist && distOther > 150.0f && (int)frandmod(player->comNodeRate) == 0) {
                    result = 1;
                    best = dist;
                    pos = node->pos;
                    no = i;
                }
            } else {
                if (best < dist && distOther > 100.0f && distMin < dist && distMax > dist) {
                    result = 1;
                    best = dist;
                    pos = node->pos;
                    no = i;
                }
            }
        }
    }
    if (result != 0) {
        player->comGoal = pos;
        player->comNode = no;
        lbl_1_bss_2688[no].flag |= 0x100;
    }
    return result;
}

s16 fn_1_13810(M660_PLAYER *player, s16 centerF)
{
    s16 result = 0;
    s16 num = 0;
    float angle;
    float dist;
    HuVecF dir;

    if (centerF == 0) {
        while (1) {
            angle = fn_1_3C54(360.0f);
            dist = fn_1_3C54(300.0f);
            dir.x = player->pos.x - (dist * sin((M_PI * angle) / 180.0));
            dir.z = player->pos.z - (dist * cos((M_PI * angle) / 180.0));
            dist = sqrt((dir.x * dir.x) + (dir.z * dir.z));
            if (dist > 200.0f) {
                player->comGoal.x = dist * sin((M_PI * angle) / 180.0);
                player->comGoal.y = 0.0f;
                player->comGoal.x = dist * cos((M_PI * angle) / 180.0);
                result = 1;
                break;
            }
            if (++num > 100) {
                break;
            }
        }
    } else {
        player->comGoal.x = 0.0f;
        player->comGoal.y = 0.0f;
        player->comGoal.z = 0.0f;
        result = 1;
    }
    return result;
}

s16 fn_1_13B64(void)
{
    M660_BOMB *bomb;
    s16 result = 0;
    s16 i;
    M660_MODEL *model;

    for (i = 0; i < 9; i++) {
        bomb = &lbl_1_bss_80[i];
        model = &lbl_1_bss_60C[i + 45];
        if (bomb->mode != 0 && model->pos.x < 500.0f + model->size.x && model->pos.x > -500.0f - model->size.x && model->pos.z < 500.0f + model->size.x && model->pos.z > -500.0f - model->size.x) {
            result = 1;
        }
    }
    return result;
}

void fn_1_13C6C(M660_PLAYER *player)
{
    s16 result = 0;
    s16 centerF;
    s16 farF;
    s16 rnd;

    if (player->unkE4 != 0) {
        player->unkE2 = 1;
    }
    player->comTimer--;
    switch (player->comMode) {
        case 0:
            if (lbl_1_bss_1F4.unk84 < 100 && player->comTimer > 0) {
                rnd = frandmod(100);
                result = (rnd > player->comRandRate) ? 0 : fn_1_13B64();
                result = (result == 0) ? fn_1_13810(player, player->comCenterF) : 0;
                if (result != 0 && player->comCenterF != 0) {
                    player->comCenterF = 0;
                }
                player->unkE0 = 0;
            } else {
                centerF = (player->comTimer < 0) ? 1 : 0;
                farF = (player->unkE4 != 0) ? 0 : 1;
                player->unkE0 = (player->unkE4 != 0) ? 1 : 0;
                result = fn_1_131C8(player, farF, centerF);
                if (centerF != 0) {
                    player->unkE0 = 1;
                }
                if (player->unkE4 != 0) {
                    player->comCenterF = 1;
                    player->unkE4 = 0;
                }
            }
            if (result != 0) {
                player->unkE2 = 0;
                player->comMode++;
            }
            break;
        case 1:
            player->comSpeed = 10.0f;
            player->comRadius = (player->unkE0 != 0) ? 10.1f : 200.0f;
            result = fn_1_12CA8(player);
            if (result != 0) {
                player->comMode = (player->unkE2 != 0) ? 0 : 2;
            }
            break;
        case 2:
            if (player->comWait++ > 30 || player->unkE2 != 0) {
                player->comWait = 0;
                player->comMode = 0;
            }
            break;
    }
}

void fn_1_142F8(s16 type)
{
    HuVecF corner[4];
    HuVecF normal[4];
    HuVecF edge[4];
    HuVecF min;
    HuVecF max;
    HuVecF foot;
    HuVecF pos;
    HuVecF dir;
    float angle[4];
    s16 edgeTbl[4][2] = { { 0, 3 }, { 1, 2 }, { 0, 1 }, { 2, 3 } };
    s16 pointTbl[4] = { 1, 3, 2, 0 };
    s16 modelTbl[4][2] = { { 45, 49 }, { 50, 52 }, { 53, 53 }, { 31, 44 } };
    s16 no;
    s16 i;
    s16 j;
    s16 hitF;
    M660_MODEL *model;
    M660_BOMB *bomb;
    M660_NODE *node;
    float nodeAngle;
    float dist;
    float len;
    float dot;
    float rate;
    float radius;
    float rot;
    float diff;
    float b;

    for (no = modelTbl[type][0]; no <= modelTbl[type][1]; no++) {
        model = &lbl_1_bss_60C[no];
        if (type == 3) {
            corner[0].x = 50.0f + (model->pos.x + model->size.x);
            corner[0].z = 50.0f + (model->pos.z + model->size.z);
            corner[1].x = 50.0f + (model->pos.x + model->size.x);
            corner[1].z = (model->pos.z - model->size.z) - 50.0f;
            corner[2].x = (model->pos.x - model->size.x) - 50.0f;
            corner[2].z = (model->pos.z - model->size.z) - 50.0f;
            corner[3].x = (model->pos.x - model->size.x) - 50.0f;
            corner[3].z = 50.0f + (model->pos.z + model->size.z);
        } else {
            bomb = &lbl_1_bss_80[no - 45];
            rot = lbl_1_data_100[bomb->route].angle[0];
            radius = 50.0f + model->size.x;
            corner[0].x = lbl_1_data_100[bomb->route].pos[0].x + (radius * sin((M_PI * (90.0f + rot)) / 180.0));
            corner[0].z = lbl_1_data_100[bomb->route].pos[0].z + (radius * cos((M_PI * (90.0f + rot)) / 180.0));
            corner[1].x = lbl_1_data_100[bomb->route].pos[1].x + (radius * sin((M_PI * (90.0f + rot)) / 180.0));
            corner[1].z = lbl_1_data_100[bomb->route].pos[1].z + (radius * cos((M_PI * (90.0f + rot)) / 180.0));
            corner[2].x = lbl_1_data_100[bomb->route].pos[1].x + (radius * sin((M_PI * (rot - 90.0f)) / 180.0));
            corner[2].z = lbl_1_data_100[bomb->route].pos[1].z + (radius * cos((M_PI * (rot - 90.0f)) / 180.0));
            corner[3].x = lbl_1_data_100[bomb->route].pos[0].x + (radius * sin((M_PI * (rot - 90.0f)) / 180.0));
            corner[3].z = lbl_1_data_100[bomb->route].pos[0].z + (radius * cos((M_PI * (rot - 90.0f)) / 180.0));
        }
        for (i = 0; i < 4; i++) {
            edge[i].x = corner[edgeTbl[i][0]].x - corner[edgeTbl[i][1]].x;
            edge[i].y = 0.0f;
            edge[i].z = corner[edgeTbl[i][0]].z - corner[edgeTbl[i][1]].z;
            len = (edge[i].x * edge[i].x) + (edge[i].z * edge[i].z);
            dot = -1.0f * ((edge[i].x * (corner[edgeTbl[i][0]].x - corner[pointTbl[i]].x)) + (edge[i].z * (corner[edgeTbl[i][0]].z - corner[pointTbl[i]].z)));
            rate = (len) ? (dot / len) : 0.0f;
            foot.x = (rate * edge[i].x) + corner[edgeTbl[i][0]].x;
            foot.z = (rate * edge[i].z) + corner[edgeTbl[i][0]].z;
            normal[i].x = corner[pointTbl[i]].x - foot.x;
            normal[i].y = 0.0f;
            normal[i].z = corner[pointTbl[i]].z - foot.z;
            VECNormalize(&normal[i], &normal[i]);
            angle[i] = 180.0 * (atan2(normal[i].x, normal[i].z) / M_PI);
        }
        max = corner[0];
        min = corner[0];
        for (j = 1; j < 4; j++) {
            if (max.x < corner[j].x) {
                max.x = corner[j].x;
            }
            if (max.z < corner[j].z) {
                max.z = corner[j].z;
            }
            if (min.x > corner[j].x) {
                min.x = corner[j].x;
            }
            if (min.z > corner[j].z) {
                min.z = corner[j].z;
            }
        }
        max.x += lbl_1_bss_3688.radius;
        max.z += lbl_1_bss_3688.radius;
        min.x -= lbl_1_bss_3688.radius;
        min.z -= lbl_1_bss_3688.radius;
        for (j = 0; j < lbl_1_bss_3688.num; j++) {
            node = &lbl_1_bss_2688[j];
            pos = node->pos;
            if (max.x > node->pos.x && min.x < node->pos.x && max.z > node->pos.z && min.z < node->pos.z) {
                for (i = 0, hitF = 1; i < 4; i++) {
                    len = (edge[i].x * edge[i].x) + (edge[i].z * edge[i].z);
                    dot = -1.0f * ((edge[i].x * (corner[edgeTbl[i][0]].x - pos.x)) + (edge[i].z * (corner[edgeTbl[i][0]].z - pos.z)));
                    rate = (len) ? (dot / len) : 0.0f;
                    foot.x = (rate * edge[i].x) + corner[edgeTbl[i][0]].x;
                    foot.z = (rate * edge[i].z) + corner[edgeTbl[i][0]].z;
                    dir.x = pos.x - foot.x;
                    dir.y = 0.0f;
                    dir.z = pos.z - foot.z;
                    dist = sqrt((dir.x * dir.x) + (dir.z * dir.z));
                    if (dist < lbl_1_bss_3688.radius) {
                        break;
                    }
                    VECNormalize(&dir, &dir);
                    nodeAngle = 180.0 * (atan2(dir.x, dir.z) / M_PI);
                    if ((angle[i] > 90.0f && nodeAngle < -90.0f) || (angle[i] < -90.0f && nodeAngle > 90.0f)) {
                        rot = ANGLE_REV(angle[i]);
                        b = ANGLE_REV(nodeAngle);
                        diff = ABS_F(rot + b);
                    } else {
                        diff = ABS_F(angle[i] - nodeAngle);
                    }
                    if (diff > 1.0f) {
                        hitF = 0;
                        break;
                    }
                }
                if (hitF == 1) {
                    node->flag |= (type == 3) ? 1 : 16;
                }
            }
        }
    }
}

void fn_1_15484(s16 type)
{
    s16 i;
    s16 mask;
    M660_NODE *node;

    switch (type) {
        case 0:
        case 1:
        case 2:
            mask = 0x101;
            break;
        case 3:
            mask = 0x110;
            printf("!!!!!kiteru\n");
            break;
        case 4:
            mask = 0x11;
            break;
    }
    for (i = 0; i < lbl_1_bss_3688.num; i++) {
        node = &lbl_1_bss_2688[i];
        node->flag &= mask;
    }
}

void fn_1_15548(void)
{
    M660_PLAYER *player = &lbl_1_bss_2DC[0];
    s16 i;
    s16 hitF;
    M660_NODE *node;
    HuVecF dir;
    float dist;

    for (i = 0, hitF = 0; i < lbl_1_bss_3688.num; i++) {
        node = &lbl_1_bss_2688[i];
        dir.x = player->pos.x - node->pos.x;
        dir.z = player->pos.z - node->pos.z;
        dist = sqrt((dir.x * dir.x) + (dir.z * dir.z));
        if (dist <= 50.0f + lbl_1_bss_3688.radius && (node->flag & 0x10)) {
            hitF = 1;
            printf("%d %d\n", (s16)node->pos.x, (s16)node->pos.z);
        }
    }
    if (hitF == 0) {
        printf("nonhit\n");
    }
}
