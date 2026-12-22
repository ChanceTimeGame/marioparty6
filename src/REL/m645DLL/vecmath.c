/* Retail keeps include/math.h out of this file: the 0.5 and 3.0 of sqrtf are pooled with the
   file's own constants (.rodata 0x20). */
#define _MATH_H
#include "REL/m645DLL/m645.h"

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

float fn_1_20C(float x)
{
    return acos(x > 1.0f ? 1.0f : (x < -1.0f ? -1.0f : x));
}

void fn_1_2B8(HuVecF *vec, float x, float y, float z)
{
    vec->x = x;
    vec->y = y;
    vec->z = z;
}

float fn_1_2C8(HuVecF *vec)
{
    return sqrtf(vec->x * vec->x + vec->y * vec->y + vec->z * vec->z);
}

float fn_1_3E8(HuVecF *vec)
{
    return vec->x * vec->x + vec->y * vec->y + vec->z * vec->z;
}

float fn_1_418(HuVecF *a, HuVecF *b)
{
    return VECDotProduct(a, b);
}

void fn_1_448(HuVecF *out, HuVecF *a, HuVecF *b)
{
    VECCrossProduct(a, b, out);
}

void fn_1_480(HuVecF *out, HuVecF *a, HuVecF *b)
{
    VECAdd(a, b, out);
}

void fn_1_4B8(HuVecF *out, HuVecF *a, HuVecF *b)
{
    VECSubtract(a, b, out);
}

float fn_1_4F0(HuVecF *out, HuVecF *in)
{
    float len = fn_1_2C8(in);
    float scale;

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

void fn_1_6D0(HuVecF *out, HuVecF *in, float scale)
{
    VECScale(in, out, scale);
}
