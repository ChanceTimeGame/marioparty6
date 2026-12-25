#define _MATH_H
#include "REL/m661dll/m661.h"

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
M661_ROUTE lbl_1_bss_31D0[M661_ROUTE_MAX][2];

/* The angle between two directions that lie on either side of 180 degrees. */
#define ANGLE_REV(x) (((x) < 0.0f) ? (180.0f + (x)) : (180.0f - (x)))
#define ABS_F(x) (((x) > 0.0f) ? (x) : (-1.0f * (x)))

void fn_1_C8D4(void)
{
    s16 maxTbl[4][2] = { { 1, 5 }, { 6, 4 }, { 10, 3 }, { 64, 1 } };
    s16 rateTbl[4] = { 30, 20, 0, 0 };
    s16 routeNo;
    s16 no;
    s16 pointNo;
    s16 i;
    s16 j;
    s16 areaNo;
    s16 dif;

    for (i = 0; i < 2; i++) {
        if (lbl_1_bss_1C04[i].comF != 0) {
            dif = lbl_1_bss_1C04[i].comDif;
            lbl_1_bss_1C04[i].comScoreMax = maxTbl[dif][0] + frandmod(maxTbl[dif][1]);
            lbl_1_bss_1C04[i].comAwayRate = rateTbl[dif];
        }
    }
    lbl_1_bss_196C.areaSize.x = 387.5f;
    lbl_1_bss_196C.areaSize.z = 387.5f;
    for (i = 0, areaNo = 0; i < 4; i++) {
        for (j = 0; j < 4; j++, areaNo++) {
            lbl_1_bss_196C.areaPos[areaNo].x = (i * lbl_1_bss_196C.areaSize.x) - 775.0f;
            lbl_1_bss_196C.areaPos[areaNo].z = (j * lbl_1_bss_196C.areaSize.z) - 775.0f;
        }
    }
    lbl_1_bss_196C.sideSize.x = 775.0f;
    lbl_1_bss_196C.sideSize.z = 775.0f;
    for (i = 0, areaNo = 0; i < 2; i++) {
        for (j = 0; j < 2; j++, areaNo++) {
            lbl_1_bss_196C.sidePos[areaNo].x = (i * lbl_1_bss_196C.sideSize.x) - 775.0f;
            lbl_1_bss_196C.sidePos[areaNo].z = (j * lbl_1_bss_196C.sideSize.z) - 775.0f;
        }
    }
    lbl_1_bss_196C.goalSize.x = 400.0f;
    lbl_1_bss_196C.goalSize.z = 400.0f;
    lbl_1_bss_196C.goalPos[0].x = -775.0f;
    lbl_1_bss_196C.goalPos[0].z = -200.0f;
    lbl_1_bss_196C.goalPos[1].x = 775.0f - lbl_1_bss_196C.goalSize.x;
    lbl_1_bss_196C.goalPos[1].z = -200.0f;
    memset(lbl_1_bss_31D0, 0, sizeof(lbl_1_bss_31D0));
    no = 0;
    pointNo = 0;
    routeNo = 0;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = -721.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 0.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = -60.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 0.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = -200.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 200.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = -200.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 200.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = -400.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 350.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = -400.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 350.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = -750.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = -620.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = -750.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = -750.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = -620.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = -700.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = -350.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = -350.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = -350.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = -350.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 0.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = -721.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 0.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 0.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 0.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = -1;
    pointNo++;
    no = 0;
    pointNo = 0;
    routeNo = 1;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = -721.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 0.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = -60.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 0.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 200.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 200.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 200.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 200.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 400.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 350.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 400.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 350.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 750.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = -650.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 750.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = -750.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 560.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = -700.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 350.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = -350.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 350.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = -350.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 0.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = -721.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 0.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 0.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 0.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = -1;
    pointNo++;
    no = 0;
    pointNo = 0;
    routeNo = 2;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = -721.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 0.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = -60.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 0.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = -60.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = -750.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = -620.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = -750.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = -750.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = -620.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = -700.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = -350.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = -350.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = -350.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = -350.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 0.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = -721.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 0.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 0.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 0.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = -1;
    pointNo++;
    pointNo = 0;
    routeNo = 3;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = -721.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 0.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = -60.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 0.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = -60.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 750.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = -650.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 750.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = -750.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 560.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = -700.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 350.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = -350.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 350.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = -350.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 0.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = -721.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 0.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 0.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 0.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = -1;
    pointNo++;
    pointNo = 0;
    routeNo = 4;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = -721.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 0.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = -300.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 0.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = -300.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = -750.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = -620.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = -750.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = -750.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = -620.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = -700.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = -350.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = -400.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = -350.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = -400.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 0.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = -721.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 0.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 0.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 0.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = -1;
    pointNo++;
    pointNo = 0;
    routeNo = 5;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = -721.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 0.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = -300.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 0.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = -300.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 750.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = -650.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 750.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = -750.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 560.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = -700.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 350.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = -400.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 350.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = -400.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 0.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = -721.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 0.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 0.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 0.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = -1;
    pointNo++;
    pointNo = 0;
    routeNo = 6;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 720.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = -658.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 600.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = -750.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = -620.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = -750.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = -750.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = -620.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = -700.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = -350.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = -350.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = -350.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = -350.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 0.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = -721.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 0.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 0.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 0.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = -1;
    pointNo++;
    pointNo = 0;
    routeNo = 7;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 700.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 650.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 600.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 750.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = -650.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 750.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = -750.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 560.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = -700.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 350.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = -350.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 350.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = -350.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 0.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = -721.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 0.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 0.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 0.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = -1;
    pointNo++;
    pointNo = 0;
    routeNo = 8;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = -100.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = -750.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = -620.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = -750.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = -750.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = -620.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = -700.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = -350.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = -350.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = -350.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = -350.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 0.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = -721.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 0.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 0.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 0.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = -1;
    pointNo++;
    pointNo = 0;
    routeNo = 9;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = -100.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 750.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = -650.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 750.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = -750.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 560.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = -700.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 350.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = -350.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 350.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = -350.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 0.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = -721.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 0.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 0.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 0.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = -1;
    pointNo++;
    pointNo = 0;
    routeNo = 10;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = -420.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = -750.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = -620.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = -750.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = -750.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = -620.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = -700.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = -350.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 7.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = -350.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = -350.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = -350.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 0.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = -721.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 0.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 0.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 0.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = -1;
    pointNo++;
    pointNo = 0;
    routeNo = 11;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = -420.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 750.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = -650.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 750.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = -750.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 560.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = -700.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 350.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 7.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = -350.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 350.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = -350.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 0.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = -721.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 0.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 0.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 0.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = -1;
    pointNo++;
    pointNo = 0;
    routeNo = 12;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = -721.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 0.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = -721.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = -400.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = -100.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = -400.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = -100.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 0.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = -721.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 0.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 0.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 0.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = -1;
    pointNo++;
    pointNo = 0;
    routeNo = 13;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = -721.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 0.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = -721.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 400.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = -100.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 400.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = -100.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 0.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = -721.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 0.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 0.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 0.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = -1;
    pointNo++;
    pointNo = 0;
    routeNo = 14;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = -100.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = -400.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = -100.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 0.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = -721.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 0.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 0.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 0.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = -1;
    pointNo++;
    pointNo = 0;
    routeNo = 15;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = -100.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 400.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = -100.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 0.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = -721.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 0.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 0.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 0.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = -1;
    pointNo++;
    no = 1;
    pointNo = 0;
    routeNo = 0;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 721.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 0.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 60.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 0.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = -200.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = -200.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = -200.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = -200.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = -400.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = -350.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = -400.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = -350.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = -750.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 620.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = -750.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 750.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = -620.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 700.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = -350.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 350.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = -350.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 350.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 0.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 721.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 0.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 0.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 0.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = -1;
    pointNo++;
    no = 1;
    pointNo = 0;
    routeNo = 1;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 721.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 0.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 60.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 0.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 200.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = -200.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 200.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = -200.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 400.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = -350.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 400.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = -350.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 750.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 650.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 750.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 750.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 560.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 700.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 350.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 350.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 350.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 350.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 0.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 721.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 0.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 0.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 0.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = -1;
    pointNo++;
    no = 1;
    pointNo = 0;
    routeNo = 2;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 721.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 0.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 60.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 0.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 60.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = -750.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 620.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = -750.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 750.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = -620.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 700.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = -350.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 300.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = -350.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 300.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 0.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 721.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 0.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 0.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 0.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = -1;
    pointNo++;
    pointNo = 0;
    routeNo = 3;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 721.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 0.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 60.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 0.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 60.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 750.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 650.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 750.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 750.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 560.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 700.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 350.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 300.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 350.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 300.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 0.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 721.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 0.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 0.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 0.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = -1;
    pointNo++;
    pointNo = 0;
    routeNo = 4;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 721.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 0.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 300.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 0.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 300.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = -750.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 620.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = -750.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 750.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = -620.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 700.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = -350.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 400.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = -350.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 400.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 0.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 721.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 0.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 0.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 0.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = -1;
    pointNo++;
    pointNo = 0;
    routeNo = 5;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 721.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 0.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 300.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 0.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 300.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 750.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 650.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 750.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 750.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 560.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 700.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 350.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 400.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 350.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 400.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 0.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 721.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 0.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 0.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 0.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = -1;
    pointNo++;
    pointNo = 0;
    routeNo = 6;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = -720.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = -658.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = -600.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = -750.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 620.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = -750.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 750.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = -620.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 700.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = -350.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 350.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = -350.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 350.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 0.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 721.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 0.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 0.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 0.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = -1;
    pointNo++;
    pointNo = 0;
    routeNo = 7;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = -700.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 650.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = -600.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 750.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 650.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 750.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 750.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 560.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 700.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 350.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 350.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 350.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 350.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 0.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 721.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 0.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 0.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 0.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = -1;
    pointNo++;
    pointNo = 0;
    routeNo = 8;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 100.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = -750.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 620.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = -750.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 750.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = -620.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 700.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = -350.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 7.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 350.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = -350.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 350.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 0.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 721.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 0.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 0.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 0.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = -1;
    pointNo++;
    pointNo = 0;
    routeNo = 9;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 100.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 750.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 650.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 750.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 750.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 560.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 700.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 350.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 7.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 350.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 350.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 350.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 0.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 721.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 0.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 0.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 0.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = -1;
    pointNo++;
    pointNo = 0;
    routeNo = 10;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 420.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = -750.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 620.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = -750.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 750.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = -620.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 700.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = -350.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 7.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 350.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = -350.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 350.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 0.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 721.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 0.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 0.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 0.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = -1;
    pointNo++;
    pointNo = 0;
    routeNo = 11;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 420.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 750.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 650.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 750.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 750.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 560.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 700.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 350.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 7.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 350.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 350.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 350.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 0.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 721.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 0.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 0.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 0.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = -1;
    pointNo++;
    pointNo = 0;
    routeNo = 12;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 721.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 0.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 721.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = -400.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 100.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = -400.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 100.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 0.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 721.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 0.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 0.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 0.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = -1;
    pointNo++;
    pointNo = 0;
    routeNo = 13;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 721.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 0.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 721.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 400.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 100.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 400.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 100.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 0.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 721.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 0.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 0.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 0.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = -1;
    pointNo++;
    pointNo = 0;
    routeNo = 14;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 100.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = -400.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 100.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 0.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 721.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 0.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 0.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 0.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = -1;
    pointNo++;
    pointNo = 0;
    routeNo = 15;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 100.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 400.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 100.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 0.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 721.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 0.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 10.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = 0;
    pointNo++;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].x = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].y = 0.0f;
    lbl_1_bss_31D0[routeNo][no].pos[pointNo].z = 0.0f;
    lbl_1_bss_31D0[routeNo][no].speed[pointNo] = 0.0f;
    lbl_1_bss_31D0[routeNo][no].wait[pointNo] = -1;
    pointNo++;
}

void fn_1_20D74(void)
{
    s16 i;
    M661_PLAYER *player;

    fn_1_23248();
    for (i = 0; i < 2; i++) {
        player = &lbl_1_bss_1C04[i];
        if (player->comF != 0 && (player->unk1B == 0 || player->unk1B == 2)) {
            player->comBtn = 0;
            player->comBtnDown = 0;
            player->comStkX = 0;
            player->comStkY = 0;
            switch (player->comStat) {
                case 0:
                    player->comStat++;
                case 1:
                    fn_1_243E8(player);
                    break;
            }
        }
    }
}

s16 fn_1_20E50(M661_PLAYER *player, s16 stopF)
{
    s16 result = 0;
    s16 done = 0;
    HuVecF pos;

    switch (player->comMoveMode) {
        case 0:
            MgPlayerComStkOn(lbl_1_bss_1960.player[player->no]);
            player->comMoveMode++;
            break;
        case 1:
            pos = player->comPos;
            done = MgPlayerVecChase(lbl_1_bss_1960.player[player->no], &pos, player->comSpeed, player->comRadius);
            if (done != 0) {
                if (stopF != 0) {
                    player->comMoveMode++;
                } else {
                    result = 1;
                }
            }
            break;
        case 2:
            MgPlayerComStkOff(lbl_1_bss_1960.player[player->no]);
            player->comMoveMode = 0;
            result = 1;
            break;
    }
    return result;
}

s16 fn_1_20F90(M661_PLAYER *player)
{
    s16 result = 0;
    s16 done = 0;
    HuVecF homeTbl[2] = { { 700.0f, 0.0f, 0.0f }, { -700.0f, 0.0f, 0.0f } };
    HuVecF goalTbl[2] = { { -800.0f, 0.0f, 0.0f }, { 800.0f, 0.0f, 0.0f } };
    HuVecF dir;
    M661_MODEL *model;
    s16 i;
    s16 no;
    float angle;
    float rot;
    float min;
    float max;

    if (lbl_1_bss_1C04[0].comF != 0 && lbl_1_bss_1C04[1].comF != 0 && player->unk62 > 60) {
        player->comActMode = 5;
    }
    switch (player->comActMode) {
        case 0:
            player->comPos = homeTbl[player->no];
            player->comPos.z = player->pos.z;
            player->comSpeed = 10.0f;
            player->comRadius = 10.1f;
            done = fn_1_20E50(player, 1);
            player->comBallNo = -1;
            for (i = 35, no = 0; i <= 97; i++, no++) {
                model = &lbl_1_bss_1E3C[i];
                if (player->no == 0) {
                    min = 50.0f + (300.0f + model->pos.x);
                    max = player->pos.x;
                } else {
                    min = player->pos.x;
                    max = (model->pos.x - 300.0f) - 50.0f;
                }
                if (min < max && lbl_1_bss_10[no].mode == 0) {
                    goalTbl[player->no].z = model->pos.z;
                    if (goalTbl[player->no].z > 200.0f) {
                        goalTbl[player->no].z = 200.0f;
                    }
                    if (goalTbl[player->no].z < -200.0f) {
                        goalTbl[player->no].z = -200.0f;
                    }
                    dir.x = model->pos.x - goalTbl[player->no].x;
                    dir.z = model->pos.z - goalTbl[player->no].z;
                    angle = 180.0 * (atan2(dir.x, dir.z) / M_PI);
                    dir.x = model->pos.x + (320.0 * sin((M_PI * angle) / 180.0));
                    dir.z = model->pos.z + (320.0 * cos((M_PI * angle) / 180.0));
                    if (fn_1_24470(dir) == 0) {
                        player->comBallNo = i;
                        break;
                    }
                }
            }
            if (player->comBallNo != -1) {
                player->comActMode = 2;
            }
            break;
        case 2:
            model = &lbl_1_bss_1E3C[player->comBallNo];
            goalTbl[player->no].z = model->pos.z;
            if (goalTbl[player->no].z > 200.0f) {
                goalTbl[player->no].z = 200.0f;
            }
            if (goalTbl[player->no].z < -200.0f) {
                goalTbl[player->no].z = -200.0f;
            }
            dir.x = model->pos.x - goalTbl[player->no].x;
            dir.z = model->pos.z - goalTbl[player->no].z;
            angle = 180.0 * (atan2(dir.x, dir.z) / M_PI);
            min = (player->no == 0) ? 350.0f : -350.0f;
            dir.x = model->pos.x + min;
            dir.z = model->pos.z + (300.0 * cos((M_PI * angle) / 180.0));
            if (fn_1_24470(dir) == 0) {
                player->comPos = dir;
                player->comSpeed = 10.0f;
                player->comRadius = 10.1f;
                done = fn_1_20E50(player, 1);
                if (done != 0) {
                    player->comActMode++;
                }
            } else {
                result = 1;
            }
            break;
        case 3:
            model = &lbl_1_bss_1E3C[player->comBallNo];
            goalTbl[player->no].z = model->pos.z;
            if (goalTbl[player->no].z > 200.0f) {
                goalTbl[player->no].z = 200.0f;
            }
            if (goalTbl[player->no].z < -200.0f) {
                goalTbl[player->no].z = -200.0f;
            }
            dir.x = model->pos.x - goalTbl[player->no].x;
            dir.z = model->pos.z - goalTbl[player->no].z;
            dir.z = (dir.z == 0.0f) ? 1.0f : dir.z;
            angle = 180.0 * (atan2(dir.x, dir.z) / M_PI);
            dir.x = model->pos.x + (10.0 * sin((M_PI * angle) / 180.0));
            dir.z = model->pos.z + (10.0 * cos((M_PI * angle) / 180.0));
            player->comPos = dir;
            player->comSpeed = 10.0f;
            player->comRadius = 10.1f;
            dir.x = player->pos.x - model->pos.x;
            dir.z = player->pos.z - model->pos.z;
            rot = 180.0 * (atan2(dir.x, dir.z) / M_PI);
            if ((angle > 90.0f && rot < -90.0f) || (angle < -90.0f && rot > 90.0f)) {
                angle = ANGLE_REV(angle);
                rot = ANGLE_REV(rot);
                angle = ABS_F(angle + rot);
            } else {
                angle = ABS_F(angle - rot);
            }
            if (lbl_1_bss_10[player->comBallNo - 35].mode != 0 || angle > 100.0f) {
                player->comPos = player->pos;
            }
            done = fn_1_20E50(player, 1);
            if (done != 0) {
                player->comActMode++;
            }
            break;
        case 4:
            result = 1;
            break;
        case 5:
            player->comPos = player->pos;
            player->comSpeed = 10.0f;
            player->comRadius = 10.1f;
            done = fn_1_20E50(player, 1);
            if (done != 0) {
                player->comActMode = 4;
            }
            break;
    }
    return result;
}

s16 fn_1_21F24(M661_PLAYER *player, s16 nearF)
{
    s16 result = 0;
    s16 done = 0;
    s16 retry = 0;
    s16 timeTbl[2] = { 60, 30 };
    HuVecF dir;
    s16 ngF;
    float dist;

    switch (player->comActMode) {
        case 0:
            player->comSpeed = 10.0f;
            player->comRadius = 10.1f;
            player->comActMode++;
            while (TRUE) {
                ngF = 0;
                player->comPos.x = fn_1_3D04(1000.0f) - 500.0f;
                player->comPos.y = 0.0f;
                player->comPos.z = fn_1_3D04(1500.0f) - 750.0f;
                dir.x = player->comPos.x - player->pos.x;
                dir.z = player->comPos.z - player->pos.z;
                dist = sqrt((dir.x * dir.x) + (dir.z * dir.z));
                if (dist < 150.0f) {
                    ngF = 1;
                }
                if (nearF != 0 && ngF == 0) {
                    dir.x = player->comPos.x - player->pos.x;
                    dir.z = player->comPos.z - player->pos.z;
                    dist = sqrt((dir.x * dir.x) + (dir.z * dir.z));
                    if (dist > 300.0f) {
                        ngF = 1;
                    }
                }
                /* The four corners of the goals: retail sets dir.x twice and leaves dir.z. */
                if (ngF == 0) {
                    dir.x = player->comPos.x - 775.0f;
                    dir.x = player->comPos.z - 200.0f;
                    dist = sqrt((dir.x * dir.x) + (dir.z * dir.z));
                    if (dist < 300.0f) {
                        ngF = 1;
                    }
                }
                if (ngF == 0) {
                    dir.x = player->comPos.x - 775.0f;
                    dir.x = 200.0f + player->comPos.z;
                    dist = sqrt((dir.x * dir.x) + (dir.z * dir.z));
                    if (dist < 300.0f) {
                        ngF = 1;
                    }
                }
                if (ngF == 0) {
                    dir.x = 775.0f + player->comPos.x;
                    dir.x = player->comPos.z - 200.0f;
                    dist = sqrt((dir.x * dir.x) + (dir.z * dir.z));
                    if (dist < 300.0f) {
                        ngF = 1;
                    }
                }
                if (ngF == 0) {
                    dir.x = 775.0f + player->comPos.x;
                    dir.x = 200.0f + player->comPos.z;
                    dist = sqrt((dir.x * dir.x) + (dir.z * dir.z));
                    if (dist < 300.0f) {
                        ngF = 1;
                    }
                }
                if (ngF == 0) {
                    break;
                }
                if (retry++ > 500) {
                    player->comPos = player->pos;
                    player->comActMode = 2;
                    break;
                }
            }
            break;
        case 1:
            if (player->unk62 > timeTbl[nearF]) {
                player->comPos = player->pos;
            }
            done = fn_1_20E50(player, 1);
            if (done != 0) {
                player->comActMode++;
            }
            break;
        case 2:
            result = 1;
            break;
    }
    return result;
}

s16 fn_1_22C70(M661_PLAYER *player)
{
    s16 result = 0;
    s16 done = 0;
    s16 loopTbl[4][3] = { { 10, 13, 2 }, { 6, 9, 2 }, { 5, 8, 2 }, { 4, 7, 2 } };
    HuVecF dir;
    M661_ROUTE *route;
    s16 no;
    s16 type;

    if (player->comRouteNo < M661_ROUTE_MAX) {
        route = &lbl_1_bss_31D0[player->comRouteNo][player->no];
        no = player->comPointNo;
        if (route->wait[no] != -1) {
            switch (player->comActMode) {
                case 0:
                    player->comPos = route->pos[no];
                    player->comSpeed = route->speed[no];
                    player->comRadius = player->comSpeed += 0.1f;
                    player->comWaitTimer = 0;
                    player->comStopTimer = 0;
                    player->comActMode++;
                case 1:
                    done = fn_1_20E50(player, 1);
                    if (done == 0) {
                        dir.x = ABS_F(player->pos.x - player->unk40.x);
                        dir.z = ABS_F(player->pos.z - player->unk40.z);
                        if (dir.x < 0.5f && dir.z < 0.5f) {
                            player->comStopTimer++;
                        } else {
                            player->comStopTimer = 0;
                        }
                        if (player->comStopTimer > 5) {
                            player->comPos = player->pos;
                        }
                    } else {
                        player->comActMode = 0;
                        player->comPointNo++;
                        switch (player->comRouteNo) {
                            case 0:
                            case 1:
                                type = 0;
                                break;
                            case 2:
                            case 3:
                            case 4:
                            case 5:
                                type = 1;
                                break;
                            case 6:
                            case 7:
                                type = 2;
                                break;
                            case 8:
                            case 9:
                            case 10:
                            case 11:
                                type = 3;
                                break;
                            default:
                                type = -1;
                                break;
                        }
                        if (type != -1 && player->comPointNo >= loopTbl[type][0] && lbl_1_bss_196C.goalNum[player->no] < loopTbl[type][2]) {
                            player->comPointNo = loopTbl[type][1];
                        }
                        if (player->score >= player->comScoreMax) {
                            player->comPointNo = loopTbl[type][1];
                        }
                    }
                    break;
                case 2:
                    if (++player->comWaitTimer > route->wait[no]) {
                        player->comActMode = 0;
                        player->comPointNo++;
                    }
                    break;
            }
            if (lbl_1_bss_1C04[0].comF != 0 && lbl_1_bss_1C04[1].comF != 0 && player->unk62 > 30) {
                player->comStuckF = 1;
                result = 1;
            }
        } else {
            result = 1;
        }
    } else {
        switch (player->comRouteNo) {
            case 16:
                done = fn_1_20F90(player);
                break;
            case 17:
                done = fn_1_21F24(player, 0);
                break;
            case 18:
                done = fn_1_21F24(player, 1);
                break;
            default:
                done = 1;
                break;
        }
        if (done != 0) {
            result = 1;
        }
    }
    return result;
}

void fn_1_23248(void)
{
    HuVecF min;
    HuVecF max;
    s16 i;
    s16 j;
    s16 total;
    s16 no;
    M661_MODEL *model;
    M661_OBJ *ball;

    for (i = 0; i < 16; i++) {
        lbl_1_bss_196C.areaNum[i] = 0;
    }
    for (i = 0; i < 4; i++) {
        lbl_1_bss_196C.sideNum[i] = 0;
    }
    for (i = 0; i < 2; i++) {
        lbl_1_bss_196C.goalNum[i] = 0;
    }
    total = 64 - lbl_1_bss_1C04[0].score + lbl_1_bss_1C04[1].score;
    for (j = 35, no = 0; j <= 98; j++, no++) {
        model = &lbl_1_bss_1E3C[j];
        ball = &lbl_1_bss_10[no];
        if (ball->mode == 0) {
            for (i = 0; i < 16; i++) {
                min.x = lbl_1_bss_196C.areaPos[i].x;
                min.z = lbl_1_bss_196C.areaPos[i].z;
                max.x = lbl_1_bss_196C.areaPos[i].x + lbl_1_bss_196C.areaSize.x;
                max.z = lbl_1_bss_196C.areaPos[i].z + lbl_1_bss_196C.areaSize.z;
                if (min.x <= model->pos.x && min.z <= model->pos.z && max.x >= model->pos.x && max.z >= model->pos.z) {
                    lbl_1_bss_196C.areaNum[i]++;
                }
            }
            for (i = 0; i < 2; i++) {
                min.x = lbl_1_bss_196C.goalPos[i].x;
                min.z = lbl_1_bss_196C.goalPos[i].z;
                max.x = lbl_1_bss_196C.goalPos[i].x + lbl_1_bss_196C.goalSize.x;
                max.z = lbl_1_bss_196C.goalPos[i].z + lbl_1_bss_196C.goalSize.z;
                if (min.x <= model->pos.x && min.z <= model->pos.z && max.x >= model->pos.x && max.z >= model->pos.z) {
                    lbl_1_bss_196C.goalNum[i]++;
                }
            }
        }
    }
    lbl_1_bss_196C.sideNum[0] = lbl_1_bss_196C.areaNum[0] + lbl_1_bss_196C.areaNum[1] + lbl_1_bss_196C.areaNum[4] + lbl_1_bss_196C.areaNum[5];
    lbl_1_bss_196C.sideNum[1] = lbl_1_bss_196C.areaNum[2] + lbl_1_bss_196C.areaNum[3] + lbl_1_bss_196C.areaNum[6] + lbl_1_bss_196C.areaNum[7];
    lbl_1_bss_196C.sideNum[2] = lbl_1_bss_196C.areaNum[8] + lbl_1_bss_196C.areaNum[9] + lbl_1_bss_196C.areaNum[12] + lbl_1_bss_196C.areaNum[13];
    lbl_1_bss_196C.sideNum[3] = lbl_1_bss_196C.areaNum[10] + lbl_1_bss_196C.areaNum[11] + lbl_1_bss_196C.areaNum[14] + lbl_1_bss_196C.areaNum[15];
    for (i = 0; i < 16; i++) {
        lbl_1_bss_196C.areaRate[i] = 100.0f * ((float)lbl_1_bss_196C.areaNum[i] / (float)total);
    }
    for (i = 0; i < 4; i++) {
        lbl_1_bss_196C.sideRate[i] = 100.0f * ((float)lbl_1_bss_196C.sideNum[i] / (float)total);
    }
    for (i = 0; i < 2; i++) {
        lbl_1_bss_196C.goalRate[i] = 100.0f * ((float)lbl_1_bss_196C.goalNum[i] / (float)total);
    }
}

void fn_1_238E0(M661_PLAYER *player)
{
    s16 allTbl[12] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11 };
    s16 easyTbl[8] = { 2, 3, 4, 5, 8, 9, 10, 11 };
    s16 hardTbl[6] = { 0, 1, 2, 3, 6, 7 };
    s16 leftTbl[6] = { 0, 2, 4, 6, 8, 10 };
    s16 rightTbl[6] = { 1, 3, 5, 7, 9, 11 };
    s16 num[4];
    s16 typeNum[2];
    s16 leftHardTbl[3] = { 0, 2, 6 };
    s16 rightHardTbl[3] = { 1, 3, 7 };
    s16 leftNearTbl[2] = { 2, 8 };
    s16 rightNearTbl[2] = { 3, 9 };
    s16 leftFarTbl[3] = { 4, 8, 10 };
    s16 rightFarTbl[3] = { 5, 9, 11 };
    s16 type;
    s16 no;

    player->comRouteNo = -1;
    if (player->comDif == 0) {
        player->comRouteNo = 16;
    } else if (player->comDif == 1) {
        if (player->comRouteCnt == 0) {
            player->comRouteNo = easyTbl[frandmod(8)];
        } else {
            no = frandmod(100);
            if (no < 50 && player->comScoreMax - player->score >= 5) {
                player->comRouteNo = easyTbl[frandmod(8)];
            } else {
                player->comRouteNo = 16;
            }
        }
    } else if (player->comRouteCnt == 0) {
        if (player->comDif == 2) {
            if (lbl_1_bss_1C04[player->no ^ 1].comRouteSide == 2) {
                player->comRouteNo = allTbl[frandmod(12)];
            } else if (lbl_1_bss_1C04[player->no ^ 1].comRouteSide == 0) {
                player->comRouteNo = rightTbl[frandmod(6)];
            } else {
                player->comRouteNo = leftTbl[frandmod(6)];
            }
        } else if (lbl_1_bss_1C04[player->no ^ 1].comRouteSide == 2) {
            player->comRouteNo = hardTbl[frandmod(6)];
        } else if (lbl_1_bss_1C04[player->no ^ 1].comRouteSide == 0) {
            player->comRouteNo = rightHardTbl[frandmod(3)];
        } else {
            player->comRouteNo = leftHardTbl[frandmod(3)];
        }
    } else {
        if (lbl_1_bss_196C.playFrame <= 870) {
            if (player->no == 0) {
                num[0] = lbl_1_bss_196C.sideNum[0] + lbl_1_bss_196C.areaNum[8] + lbl_1_bss_196C.areaNum[9];
                num[1] = lbl_1_bss_196C.sideNum[1] + lbl_1_bss_196C.areaNum[11] + lbl_1_bss_196C.areaNum[10];
            } else {
                num[0] = lbl_1_bss_196C.sideNum[2] + lbl_1_bss_196C.areaNum[4] + lbl_1_bss_196C.areaNum[5];
                num[1] = lbl_1_bss_196C.sideNum[3] + lbl_1_bss_196C.areaNum[6] + lbl_1_bss_196C.areaNum[7];
            }
            type = 0;
            typeNum[0] = num[0];
            typeNum[1] = num[1];
            if (num[0] > num[1]) {
                player->comRouteNo = leftHardTbl[frandmod(3)];
            } else {
                player->comRouteNo = rightHardTbl[frandmod(3)];
            }
        }
        if (player->no == 0) {
            num[0] = lbl_1_bss_196C.areaNum[0] + lbl_1_bss_196C.areaNum[1];
            num[1] = lbl_1_bss_196C.areaNum[2] + lbl_1_bss_196C.areaNum[3];
        } else {
            num[0] = lbl_1_bss_196C.areaNum[12] + lbl_1_bss_196C.areaNum[13];
            num[1] = lbl_1_bss_196C.areaNum[14] + lbl_1_bss_196C.areaNum[15];
        }
        if (num[0] > 6 || num[1] > 6) {
            type = 1;
            typeNum[0] = num[0];
            typeNum[1] = num[1];
            if (num[0] > num[1]) {
                player->comRouteNo = leftFarTbl[frandmod(3)];
            } else {
                player->comRouteNo = rightFarTbl[frandmod(3)];
            }
        }
        if (player->no == 0) {
            num[0] = lbl_1_bss_196C.sideNum[0];
            num[1] = lbl_1_bss_196C.sideNum[1];
        } else {
            num[0] = lbl_1_bss_196C.sideNum[2];
            num[1] = lbl_1_bss_196C.sideNum[3];
        }
        if (num[0] > 8 || num[1] > 8) {
            type = 2;
            typeNum[0] = num[0];
            typeNum[1] = num[1];
            if (num[0] > num[1]) {
                player->comRouteNo = leftNearTbl[frandmod(2)];
            } else {
                player->comRouteNo = rightNearTbl[frandmod(2)];
            }
        }
        if (lbl_1_bss_196C.playFrame >= 1020 && (num[0] > 3 || num[1] > 3)) {
            type = 3;
            typeNum[0] = num[0];
            typeNum[1] = num[1];
            if (num[0] > num[1]) {
                player->comRouteNo = 10;
            } else {
                player->comRouteNo = 11;
            }
        }
        if (lbl_1_bss_196C.playFrame <= 870) {
            if (player->no == 0) {
                num[0] = lbl_1_bss_196C.areaNum[0] + lbl_1_bss_196C.areaNum[1] + lbl_1_bss_196C.areaNum[2] + lbl_1_bss_196C.areaNum[3];
            } else {
                num[0] = lbl_1_bss_196C.areaNum[12] + lbl_1_bss_196C.areaNum[13] + lbl_1_bss_196C.areaNum[14] + lbl_1_bss_196C.areaNum[15];
            }
            if (num[0] < 5) {
                type = 4;
                typeNum[0] = num[0];
                typeNum[1] = num[1];
                if (player->no == 0) {
                    num[0] = lbl_1_bss_196C.sideNum[0] + lbl_1_bss_196C.areaNum[8] + lbl_1_bss_196C.areaNum[9];
                    num[1] = lbl_1_bss_196C.sideNum[1] + lbl_1_bss_196C.areaNum[10] + lbl_1_bss_196C.areaNum[11];
                } else {
                    num[0] = lbl_1_bss_196C.sideNum[2] + lbl_1_bss_196C.areaNum[4] + lbl_1_bss_196C.areaNum[5];
                    num[1] = lbl_1_bss_196C.sideNum[3] + lbl_1_bss_196C.areaNum[6] + lbl_1_bss_196C.areaNum[7];
                }
                if (num[0] > num[1]) {
                    player->comRouteNo = 0;
                } else {
                    player->comRouteNo = 1;
                }
            }
        }
        if (player->comDif == 2 && player->comScoreMax - player->score <= 3) {
            player->comRouteNo = 16;
        }
        if (lbl_1_bss_196C.goalNum[player->no] > 3 || lbl_1_bss_196C.playFrame > 1080 || player->comRouteNo == -1) {
            player->comRouteNo = 16;
        }
    }
    if (player->comStuckF != 0) {
        player->comStuckF = 0;
        player->comRouteNo = 18;
    }
    no = frandmod(100);
    if (player->score >= player->comScoreMax || no < player->comAwayRate) {
        player->comRouteNo = 17;
    }
    switch (player->comRouteNo) {
        case 0:
        case 2:
        case 4:
        case 6:
        case 8:
        case 10:
        case 12:
        case 14:
            player->comRouteSide = 0;
            break;
        case 1:
        case 3:
        case 5:
        case 7:
        case 9:
        case 11:
        case 13:
        case 15:
            player->comRouteSide = 1;
            break;
        default:
            player->comRouteSide = 2;
            break;
    }
    player->comPointNo = 0;
    player->comActMode = 0;
    player->comWaitTimer = 0;
    player->unk62 = 0;
    player->comRouteCnt++;
}

void fn_1_243E8(M661_PLAYER *player)
{
    s16 done = 0;

    switch (player->comMode) {
        case 0:
            fn_1_238E0(player);
            player->comMode++;
            break;
        case 1:
            done = fn_1_22C70(player);
            if (done != 0) {
                player->comMode = 0;
            }
            break;
    }
}

s16 fn_1_24470(HuVecF pos)
{
    s16 result = 0;
    float lineTbl[4][4];
    HuVecF sideTbl[2] = { { 1.0f, 0.0f, 1.0f }, { -1.0f, 0.0f, 1.0f } };
    HuVecF dir;
    HuVecF hit;
    HuVecF side;
    s16 i;
    float radius;
    float len;
    float t;
    float dist;
    float dot;

    lineTbl[0][0] = -600.0f;
    lineTbl[0][1] = -800.0f;
    lineTbl[0][2] = -800.0f;
    lineTbl[0][3] = -600.0f;
    lineTbl[1][0] = 600.0f;
    lineTbl[1][1] = 800.0f;
    lineTbl[1][2] = -800.0f;
    lineTbl[1][3] = -600.0f;
    lineTbl[2][0] = -1160.0f;
    lineTbl[2][1] = 860.0f;
    lineTbl[3][0] = 1160.0f;
    lineTbl[3][1] = 860.0f;
    radius = 500.0f;
    radius = radius * radius;
    for (i = 0; i < 2; i++) {
        dir.x = lineTbl[i][0] - lineTbl[i][1];
        dir.z = lineTbl[i][2] - lineTbl[i][3];
        len = (dir.x * dir.x) + (dir.z * dir.z);
        dot = -1.0f * ((dir.x * (lineTbl[i][0] - pos.x)) + (dir.z * (lineTbl[i][2] - pos.z)));
        t = len ? (dot / len) : 0.0f;
        hit.x = (dir.x * t) + lineTbl[i][0];
        hit.z = (dir.z * t) + lineTbl[i][2];
        dir.x = pos.x - hit.x;
        dir.z = pos.z - hit.z;
        side.x = (dir.x != 0.0f) ? ((dir.x > 0.0f) ? 1.0f : -1.0f) : sideTbl[i].x;
        side.z = (dir.z != 0.0f) ? ((dir.z > 0.0f) ? 1.0f : -1.0f) : sideTbl[i].z;
        if (side.x != sideTbl[i].x || side.z != sideTbl[i].z) {
            result = 1;
        }
    }
    for (i = 2; i < 4; i++) {
        dir.x = pos.x - lineTbl[i][0];
        dir.z = pos.z - lineTbl[i][1];
        dist = (dir.x * dir.x) + (dir.z * dir.z);
        if (dist < radius) {
            result = 1;
        }
    }
    if (pos.x > 780.0f || pos.x < -780.0f || pos.z > 780.0f || pos.z < -780.0f) {
        result = 1;
    }
    return result;
}
