#include "REL/m668DLL/m668.h"
#include "string.h"
#include "math.h"

float fn_1_220(float x)
{
    if (-1.0f < x) {
        if (x < 1.0f) {
            return acos(x);
        }
        return 0.0f;
    }
    return 3.1415927f;
}

void fn_1_2A4(HuVecF *vec, float x, float y, float z)
{
    vec->x = x;
    vec->y = y;
    vec->z = z;
}

float fn_1_2B4(HuVecF *vec)
{
    return sqrtf(vec->x * vec->x + vec->y * vec->y + vec->z * vec->z);
}

float fn_1_3D4(HuVecF *vec)
{
    return vec->x * vec->x + vec->y * vec->y + vec->z * vec->z;
}

float fn_1_404(HuVecF *a, HuVecF *b)
{
    return VECDotProduct(a, b);
}

void fn_1_434(HuVecF *out, HuVecF *a, HuVecF *b)
{
    VECCrossProduct(a, b, out);
}

void fn_1_46C(HuVecF *out, HuVecF *a, HuVecF *b)
{
    VECAdd(a, b, out);
}

void fn_1_4A4(HuVecF *out, HuVecF *a, HuVecF *b)
{
    VECSubtract(a, b, out);
}

float fn_1_4DC(HuVecF *out, HuVecF *in)
{
    float scale;
    float len = fn_1_2B4(in);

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

void fn_1_6BC(HuVecF *out, HuVecF *in, float scale)
{
    VECScale(in, out, scale);
}

void fn_1_6F4(HuVecF *out, HuVecF *in, Mtx mtx)
{
    out->x = in->x * mtx[0][0] + in->y * mtx[1][0] + in->z * mtx[2][0];
    out->y = in->x * mtx[0][1] + in->y * mtx[1][1] + in->z * mtx[2][1];
    out->z = in->x * mtx[0][2] + in->y * mtx[1][2] + in->z * mtx[2][2];
}

BOOL fn_1_788(Mtx out, HuVecF *from, HuVecF *to, HuVecF *up)
{
    HuVecF dir;
    HuVecF side;
    HuVecF cross;
    s32 i;
    float len;

    fn_1_4A4(&dir, to, from);
    len = fn_1_2B4(&dir);
    if (len < 0.000001f) {
        return FALSE;
    }
    if (0.0f != len) {
        VECScale(&dir, &dir, 1.0f / len);
    }
    fn_1_6BC(&side, &dir, fn_1_404(up, &dir));
    fn_1_4A4(&side, up, &side);
    len = fn_1_2B4(&side);
    if (0.000001f > len) {
        HuVecF axisY = { 0.0f, 1.0f, 0.0f };
        fn_1_6BC(&side, &dir, dir.y);
        fn_1_4A4(&side, &axisY, &side);
        len = fn_1_2B4(&side);
        if (0.000001f > len) {
            HuVecF axisZ = { 0.0f, 0.0f, 1.0f };
            fn_1_6BC(&side, &dir, dir.z);
            fn_1_4A4(&side, &axisZ, &side);
            len = fn_1_2B4(&side);
            if (0.000001f > len) {
                return FALSE;
            }
        }
    }
    if (0.0f != len) {
        VECScale(&side, &side, 1.0f / len);
    }
    VECCrossProduct(&side, &dir, &cross);
    memset(out, 0, sizeof(float) * 9);
    for (i = 0; i < 3; i++) {
        out[i][i] = 1.0f;
    }
    out[0][0] = -cross.x;
    out[0][1] = side.x;
    out[0][2] = dir.x;
    out[1][0] = cross.y;
    out[1][1] = side.y;
    out[1][2] = dir.y;
    out[2][0] = cross.z;
    out[2][1] = side.z;
    out[2][2] = dir.z;
    return TRUE;
}

static inline float SafeAtan2(float y, float x)
{
    if (0.0f == x) {
        if (y >= 0.0f) {
            return 1.5707964f;
        } else {
            return -1.5707964f;
        }
    }
    return atan2f(y, x);
}

BOOL fn_1_E80(HuVecF *rot, Mtx mtx)
{
    float scaleX;
    float scaleY;
    float scaleZ;
    float angle;
    float sinY;
    float cosY;

    scaleX = sqrtf(mtx[0][0] * mtx[0][0] + mtx[1][0] * mtx[1][0] + mtx[2][0] * mtx[2][0]);
    if (!(scaleX < 1e-8f)) {
        scaleY = sqrtf(mtx[0][1] * mtx[0][1] + mtx[1][1] * mtx[1][1] + mtx[2][1] * mtx[2][1]);
        if (!(scaleY < 1e-8f)) {
            scaleZ = sqrtf(mtx[0][2] * mtx[0][2] + mtx[1][2] * mtx[1][2] + mtx[2][2] * mtx[2][2]);
            if (!(scaleZ < 1e-8f)) {
                sinY = -mtx[2][0] / scaleX;
                if (sinY >= 1.0f) {
                    angle = 1.5707964f;
                } else if (sinY <= -1.0f) {
                    angle = -1.5707964f;
                } else {
                    angle = asinf(sinY);
                }
                rot->y = -angle;
                cosY = cos(rot->y);
                if (cosY > 1e-8f) {
                    rot->x = -SafeAtan2(mtx[2][1] / scaleY, mtx[2][2] / scaleZ);
                    rot->z = -SafeAtan2(mtx[1][0], mtx[0][0]);
                } else {
                    rot->x = -SafeAtan2(mtx[0][1], mtx[1][1]);
                    rot->z = 3.1415927f;
                }
                return TRUE;
            }
        }
    }
    rot->x = 0.0f;
    rot->y = 0.0f;
    rot->z = 0.0f;
    return FALSE;
}

void fn_1_150C(Mtx mtx, float angle)
{
    float s = sin(angle);
    float c = cos(angle);

    mtx[0][0] = c;
    mtx[0][1] = 0.0f;
    mtx[0][2] = -s;
    mtx[1][0] = 0.0f;
    mtx[1][1] = 1.0f;
    mtx[1][2] = 0.0f;
    mtx[2][0] = s;
    mtx[2][1] = 0.0f;
    mtx[2][2] = c;
}

void fn_1_15E4(Mtx out, Mtx in, float scale)
{
    s32 j;
    s32 i;

    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            out[i][j] = scale * in[i][j];
        }
    }
}

void fn_1_164C(HuVecF *out, Mtx mtx, HuVecF *in)
{
    MTXMultVec(mtx, in, out);
}

void fn_1_1684(Mtx out, Mtx in)
{
    MTXInverse(in, out);
}

float fn_1_16B4(float min, float max)
{
    return min + (max - min) * frandf();
}
