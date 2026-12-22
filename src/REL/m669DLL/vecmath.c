#include "REL/m669DLL/m669.h"
#include "string.h"
#include "math.h"

float fn_1_250(float min, float max)
{
    return min + (max - min) * frandf();
}

float fn_1_298(float x)
{
    if (-1.0f < x) {
        if (x < 1.0f) {
            return acos(x);
        }
        return 0.0f;
    }
    return 3.1415927f;
}

void fn_1_31C(HuVecF *vec, float x, float y, float z)
{
    vec->x = x;
    vec->y = y;
    vec->z = z;
}

float fn_1_32C(HuVecF *vec)
{
    return sqrtf(vec->x * vec->x + vec->y * vec->y + vec->z * vec->z);
}

float fn_1_44C(HuVecF *vec)
{
    return vec->x * vec->x + vec->y * vec->y + vec->z * vec->z;
}

float fn_1_47C(HuVecF *a, HuVecF *b)
{
    return VECDotProduct(a, b);
}

void fn_1_4AC(HuVecF *out, HuVecF *a, HuVecF *b)
{
    VECCrossProduct(a, b, out);
}

void fn_1_4E4(HuVecF *out, HuVecF *a, HuVecF *b)
{
    VECAdd(a, b, out);
}

void fn_1_51C(HuVecF *out, const HuVecF *a, const HuVecF *b)
{
    VECSubtract(a, b, out);
}

float fn_1_554(HuVecF *out, HuVecF *in)
{
    float len = fn_1_32C(in);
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

void fn_1_734(HuVecF *out, HuVecF *in, float scale)
{
    VECScale(in, out, scale);
}

void fn_1_76C(HuVecF *out, HuVecF *in, Mtx mtx)
{
    out->x = in->x * mtx[0][0] + in->y * mtx[1][0] + in->z * mtx[2][0];
    out->y = in->x * mtx[0][1] + in->y * mtx[1][1] + in->z * mtx[2][1];
    out->z = in->x * mtx[0][2] + in->y * mtx[1][2] + in->z * mtx[2][2];
}

BOOL fn_1_800(Mtx out, HuVecF *from, HuVecF *to, HuVecF *up)
{
    HuVecF dir;
    HuVecF side;
    HuVecF cross;
    s32 i;
    float len;

    fn_1_51C(&dir, to, from);
    len = fn_1_32C(&dir);
    if (len < 0.000001f) {
        return FALSE;
    }
    if (0.0f != len) {
        VECScale(&dir, &dir, 1.0f / len);
    }
    fn_1_734(&side, &dir, fn_1_47C(up, &dir));
    fn_1_51C(&side, up, &side);
    len = fn_1_32C(&side);
    if (0.000001f > len) {
        HuVecF axisY = { 0.0f, 1.0f, 0.0f };
        fn_1_734(&side, &dir, dir.y);
        fn_1_51C(&side, &axisY, &side);
        len = fn_1_32C(&side);
        if (0.000001f > len) {
            HuVecF axisZ = { 0.0f, 0.0f, 1.0f };
            fn_1_734(&side, &dir, dir.z);
            fn_1_51C(&side, &axisZ, &side);
            len = fn_1_32C(&side);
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

BOOL fn_1_EF8(HuVecF *rot, Mtx mtx)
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

void fn_1_1584(Mtx mtx, float angle)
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

void fn_1_165C(Mtx out, Mtx in, float scale)
{
    s32 j;
    s32 i;

    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            out[i][j] = scale * in[i][j];
        }
    }
}

void fn_1_16C4(HuVecF *out, Mtx mtx, HuVecF *in)
{
    MTXMultVec(mtx, in, out);
}

void fn_1_16FC(Mtx out, Mtx in)
{
    MTXInverse(in, out);
}

void fn_1_172C(M669_VEC4 *out, M669_MTX44 *mtx, HuVecF *in)
{
    M669_VEC4 temp;

    temp.x = mtx->m[0][0] * in->x + mtx->m[1][0] * in->y + mtx->m[2][0] * in->z + mtx->m[3][0];
    temp.y = mtx->m[0][1] * in->x + mtx->m[1][1] * in->y + mtx->m[2][1] * in->z + mtx->m[3][1];
    temp.z = mtx->m[0][2] * in->x + mtx->m[1][2] * in->y + mtx->m[2][2] * in->z + mtx->m[3][2];
    temp.w = 1.0f;
    *out = temp;
}

BOOL fn_1_1810(M669_MTX44 *out, HuVecF *eye, HuVecF *target, HuVecF *up)
{
    HuVecF dir;
    HuVecF side;
    HuVecF cross;
    float dot;

    fn_1_51C(&dir, target, eye);
    fn_1_554(&dir, &dir);
    dot = fn_1_47C(up, &dir);
    side.x = up->x - dot * dir.x;
    side.y = up->y - dot * dir.y;
    side.z = up->z - dot * dir.z;
    fn_1_554(&side, &side);
    fn_1_4AC(&cross, &side, &dir);
    fn_1_734(&cross, &cross, -1.0f);
    out->m[0][0] = cross.x;
    out->m[0][1] = side.x;
    out->m[0][2] = dir.x;
    out->m[0][3] = 0.0f;
    out->m[1][0] = cross.y;
    out->m[1][1] = side.y;
    out->m[1][2] = dir.y;
    out->m[1][3] = 0.0f;
    out->m[2][0] = cross.z;
    out->m[2][1] = -side.z;
    out->m[2][2] = -dir.z;
    out->m[2][3] = 0.0f;
    out->m[3][0] = -fn_1_47C(eye, &cross);
    out->m[3][1] = -fn_1_47C(eye, &side);
    out->m[3][2] = -fn_1_47C(eye, &dir);
    out->m[3][3] = 1.0f;
    return TRUE;
}

BOOL fn_1_1D84(M669_MTX44 *out, float fovy, float aspect)
{
    float angle = 0.5f * fovy;
    float scaleX = aspect * cos(angle) / sin(angle);
    float scaleY = cos(angle) / sin(angle);

    memset(out, 0, sizeof(M669_MTX44));
    out->m[0][0] = scaleX;
    out->m[1][1] = scaleY;
    out->m[2][2] = 1.0f;
    out->m[2][3] = 1.0f;
    out->m[3][2] = 0.0f;
    return TRUE;
}

void fn_1_1E94(M669_MTX44 *out, M669_MTX44 *a, M669_MTX44 *b)
{
    M669_MTX44 temp;
    M669_MTX44 *pa = a;
    M669_MTX44 *pb = b;

    temp.m[0][0] = pa->m[0][0] * pb->m[0][0] + pa->m[0][1] * pb->m[1][0] + pa->m[0][2] * pb->m[2][0] + pa->m[0][3] * pb->m[3][0];
    temp.m[0][1] = pa->m[0][0] * pb->m[0][1] + pa->m[0][1] * pb->m[1][1] + pa->m[0][2] * pb->m[2][1] + pa->m[0][3] * pb->m[3][1];
    temp.m[0][2] = pa->m[0][0] * pb->m[0][2] + pa->m[0][1] * pb->m[1][2] + pa->m[0][2] * pb->m[2][2] + pa->m[0][3] * pb->m[3][2];
    temp.m[0][3] = pa->m[0][0] * pb->m[0][3] + pa->m[0][1] * pb->m[1][3] + pa->m[0][2] * pb->m[2][3] + pa->m[0][3] * pb->m[3][3];
    temp.m[1][0] = pa->m[1][0] * pb->m[0][0] + pa->m[1][1] * pb->m[1][0] + pa->m[1][2] * pb->m[2][0] + pa->m[1][3] * pb->m[3][0];
    temp.m[1][1] = pa->m[1][0] * pb->m[0][1] + pa->m[1][1] * pb->m[1][1] + pa->m[1][2] * pb->m[2][1] + pa->m[1][3] * pb->m[3][1];
    temp.m[1][2] = pa->m[1][0] * pb->m[0][2] + pa->m[1][1] * pb->m[1][2] + pa->m[1][2] * pb->m[2][2] + pa->m[1][3] * pb->m[3][2];
    temp.m[1][3] = pa->m[1][0] * pb->m[0][3] + pa->m[1][1] * pb->m[1][3] + pa->m[1][2] * pb->m[2][3] + pa->m[1][3] * pb->m[3][3];
    temp.m[2][0] = pa->m[2][0] * pb->m[0][0] + pa->m[2][1] * pb->m[1][0] + pa->m[2][2] * pb->m[2][0] + pa->m[2][3] * pb->m[3][0];
    temp.m[2][1] = pa->m[2][0] * pb->m[0][1] + pa->m[2][1] * pb->m[1][1] + pa->m[2][2] * pb->m[2][1] + pa->m[2][3] * pb->m[3][1];
    temp.m[2][2] = pa->m[2][0] * pb->m[0][2] + pa->m[2][1] * pb->m[1][2] + pa->m[2][2] * pb->m[2][2] + pa->m[2][3] * pb->m[3][2];
    temp.m[2][3] = pa->m[2][0] * pb->m[0][3] + pa->m[2][1] * pb->m[1][3] + pa->m[2][2] * pb->m[2][3] + pa->m[2][3] * pb->m[3][3];
    temp.m[3][0] = pa->m[3][0] * pb->m[0][0] + pa->m[3][1] * pb->m[1][0] + pa->m[3][2] * pb->m[2][0] + pa->m[3][3] * pb->m[3][0];
    temp.m[3][1] = pa->m[3][0] * pb->m[0][1] + pa->m[3][1] * pb->m[1][1] + pa->m[3][2] * pb->m[2][1] + pa->m[3][3] * pb->m[3][1];
    temp.m[3][2] = pa->m[3][0] * pb->m[0][2] + pa->m[3][1] * pb->m[1][2] + pa->m[3][2] * pb->m[2][2] + pa->m[3][3] * pb->m[3][2];
    temp.m[3][3] = pa->m[3][0] * pb->m[0][3] + pa->m[3][1] * pb->m[1][3] + pa->m[3][2] * pb->m[2][3] + pa->m[3][3] * pb->m[3][3];
    *out = temp;
}

void fn_1_2338(M669_VEC4 *vec, float x, float y, float z, float w)
{
    vec->x = x;
    vec->y = y;
    vec->z = z;
    vec->w = w;
}
