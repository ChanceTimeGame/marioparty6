#include "REL/m643DLL/m643.h"
#include "string.h"
#include "math.h"

float fn_1_214(float x)
{
    if (-1.0f < x) {
        if (x < 1.0f) {
            return acos(x);
        }
        return 0.0f;
    }
    return 3.1415927f;
}

void fn_1_298(HuVecF *vec, float x, float y, float z)
{
    vec->x = x;
    vec->y = y;
    vec->z = z;
}

float fn_1_2A8(HuVecF *vec)
{
    return sqrtf(vec->x * vec->x + vec->y * vec->y + vec->z * vec->z);
}

float fn_1_3C8(HuVecF *vec)
{
    return vec->x * vec->x + vec->y * vec->y + vec->z * vec->z;
}

float fn_1_3F8(HuVecF *a, HuVecF *b)
{
    return VECDotProduct(a, b);
}

void fn_1_428(HuVecF *out, HuVecF *a, HuVecF *b)
{
    VECCrossProduct(a, b, out);
}

void fn_1_460(HuVecF *out, HuVecF *a, HuVecF *b)
{
    VECAdd(a, b, out);
}

void fn_1_498(HuVecF *out, HuVecF *a, HuVecF *b)
{
    VECSubtract(a, b, out);
}

float fn_1_4D0(HuVecF *out, HuVecF *in)
{
    float scale;
    float len = fn_1_2A8(in);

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

void fn_1_6B0(HuVecF *out, HuVecF *in, float scale)
{
    VECScale(in, out, scale);
}

void fn_1_6E8(HuVecF *out, HuVecF *in, Mtx mtx)
{
    out->x = in->x * mtx[0][0] + in->y * mtx[1][0] + in->z * mtx[2][0];
    out->y = in->x * mtx[0][1] + in->y * mtx[1][1] + in->z * mtx[2][1];
    out->z = in->x * mtx[0][2] + in->y * mtx[1][2] + in->z * mtx[2][2];
}

BOOL fn_1_77C(Mtx out, HuVecF *from, HuVecF *to, HuVecF *up)
{
    HuVecF dir;
    HuVecF side;
    HuVecF cross;
    s32 i;
    float len;

    fn_1_498(&dir, to, from);
    len = fn_1_2A8(&dir);
    if (len < 0.000001f) {
        return FALSE;
    }
    if (0.0f != len) {
        VECScale(&dir, &dir, 1.0f / len);
    }
    fn_1_6B0(&side, &dir, fn_1_3F8(up, &dir));
    fn_1_498(&side, up, &side);
    len = fn_1_2A8(&side);
    if (0.000001f > len) {
        HuVecF axisY = { 0.0f, 1.0f, 0.0f };
        fn_1_6B0(&side, &dir, dir.y);
        fn_1_498(&side, &axisY, &side);
        len = fn_1_2A8(&side);
        if (0.000001f > len) {
            HuVecF axisZ = { 0.0f, 0.0f, 1.0f };
            fn_1_6B0(&side, &dir, dir.z);
            fn_1_498(&side, &axisZ, &side);
            len = fn_1_2A8(&side);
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

BOOL fn_1_E74(HuVecF *rot, Mtx mtx)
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

void fn_1_1500(Mtx mtx, float angle)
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

void fn_1_15D8(Mtx out, Mtx in, float scale)
{
    s32 j;
    s32 i;

    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            out[i][j] = scale * in[i][j];
        }
    }
}
