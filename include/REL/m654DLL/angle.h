/* angle.h -- angle helpers (angle.cpp): 65536 units to the turn, degrees outside. */
#ifndef M654DLL_ANGLE_H
#define M654DLL_ANGLE_H

inline int DegToAngle(float deg)
{
    return (65536.0 / 360.0) * deg;
}

inline float AngleToDeg(int angle)
{
    return (360.0 / 65536.0) * angle;
}

inline int AngleSub(int a, int b)
{
    return ((a - b - 0x8000) & 0xFFFF) - 0x8000;
}

inline float SecToFrameF(float sec)
{
    return 60.0f * sec;
}

inline double SecToFrameD(double sec)
{
    return 60.0 * sec;
}

float SubAngle(float a, float b);               /* wrapped a - b in degrees */
float SubAngleMax(float a, float b, float max); /* the same, clamped to +-max */

#define DEG_TO_RAD(deg) (M_PI * (deg) / 180.0)
#define RAD_TO_DEG(rad) (180.0 * ((rad) / M_PI))

inline Vec &SetVec(Vec *v, double x, double y, double z)
{
    v->x = x;
    v->y = y;
    v->z = z;
    return *v;
}

#endif
