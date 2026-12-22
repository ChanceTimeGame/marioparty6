/* Retail keeps include/math.h out of this file: its .rodata has no sqrtf statics */
#define _MATH_H
#include "REL/m615DLL/m615.h"

double acos(double x);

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

float fn_1_398(float x)
{
    return acos(x > 1.0f ? 1.0f : (x < -1.0f ? -1.0f : x));
}

void fn_1_444(HuVecF *vec, float x, float y, float z)
{
    vec->x = x;
    vec->y = y;
    vec->z = z;
}

float fn_1_454(HuVecF *vec)
{
    return sqrtf(vec->x * vec->x + vec->y * vec->y + vec->z * vec->z);
}

float fn_1_574(HuVecF *vec)
{
    return vec->x * vec->x + vec->y * vec->y + vec->z * vec->z;
}

float fn_1_5A4(HuVecF *a, HuVecF *b)
{
    return VECDotProduct(a, b);
}

void fn_1_5D4(HuVecF *out, HuVecF *a, HuVecF *b)
{
    VECCrossProduct(a, b, out);
}

void fn_1_60C(HuVecF *out, HuVecF *a, HuVecF *b)
{
    VECAdd(a, b, out);
}

void fn_1_644(HuVecF *out, HuVecF *a, HuVecF *b)
{
    VECSubtract(a, b, out);
}

float fn_1_67C(HuVecF *out, HuVecF *in)
{
    float scale;
    float len = fn_1_454(in);

    if (len > 1.1920929e-7f) {
        scale = 1.0f / len;
        out->x = in->x * scale;
        out->y = in->y * scale;
        out->z = in->z * scale;
    } else {
        len = 0.0f;
        out->x = 0.0f;
        out->y = 0.0f;
        out->z = 0.0f;
    }
    return len;
}

void fn_1_85C(HuVecF *out, HuVecF *in, float scale)
{
    VECScale(in, out, scale);
}

/* Squared distance from a point to the segment start-end */
float fn_1_894(HuVecF *point, HuVecF *start, HuVecF *end)
{
    HuVecF diff;
    HuVecF dir;
    HuVecF temp;
    float t;
    float len;

    fn_1_644(&dir, end, start);
    fn_1_644(&diff, point, start);
    t = fn_1_5A4(&diff, &dir);
    if (t <= 0.0f) {
        t = 0.0f;
    } else {
        len = fn_1_574(&dir);
        if (t >= len) {
            t = 1.0f;
            fn_1_644(&diff, &diff, &dir);
        } else {
            t /= len;
            fn_1_85C(&temp, &dir, t);
            fn_1_644(&diff, &diff, &temp);
        }
    }
    return fn_1_574(&diff);
}
