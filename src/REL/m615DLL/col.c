/* Retail keeps include/math.h out of this file: its .rodata has no sqrtf statics, and the
   0.5 and 3.0 of sqrtf are pooled with the file's own constants (.rodata 0x98). */
#define _MATH_H
#include "REL/m615DLL/m615.h"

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

static inline double fabs(double x)
{
    return __fabs(x);
}

static inline float fabsf(float x)
{
    return fabs(x);
}

void fn_1_A0C(M615_BOX *box, M615_CAPSULE *capsule)
{
    HuVecF pts[2];

    pts[0] = capsule->seg.origin;
    fn_1_60C(&pts[1], &capsule->seg.origin, &capsule->seg.dir);
    box->min.x = (pts[0].x < pts[1].x ? pts[0].x : pts[1].x) - capsule->radius;
    box->max.x = capsule->radius + (pts[0].x >= pts[1].x ? pts[0].x : pts[1].x);
    box->min.y = (pts[0].y < pts[1].y ? pts[0].y : pts[1].y) - capsule->radius;
    box->max.y = capsule->radius + (pts[0].y >= pts[1].y ? pts[0].y : pts[1].y);
    box->min.z = (pts[0].z < pts[1].z ? pts[0].z : pts[1].z) - capsule->radius;
    box->max.z = capsule->radius + (pts[0].z >= pts[1].z ? pts[0].z : pts[1].z);
}

void fn_1_BC4(M615_BOX *box, M615_RECT *rect)
{
    HuVecF pts[4];
    s32 i;

    pts[0] = rect->origin;
    fn_1_60C(&pts[1], &rect->origin, &rect->edge0);
    fn_1_60C(&pts[2], &rect->origin, &rect->edge1);
    fn_1_60C(&pts[3], &pts[1], &rect->edge1);
    box->min = pts[0];
    box->max = box->min;
    for (i = 1; i < 4; i++) {
        box->min.x = box->min.x > pts[i].x ? pts[i].x : box->min.x;
        box->max.x = box->max.x <= pts[i].x ? pts[i].x : box->max.x;
        box->min.y = box->min.y > pts[i].y ? pts[i].y : box->min.y;
        box->max.y = box->max.y <= pts[i].y ? pts[i].y : box->max.y;
        box->min.z = box->min.z > pts[i].z ? pts[i].z : box->min.z;
        box->max.z = box->max.z <= pts[i].z ? pts[i].z : box->max.z;
    }
}

void fn_1_E38(M615_BOX *box, M615_TRI *tri)
{
    HuVecF pts[3];
    s32 i;

    pts[0] = tri->origin;
    fn_1_60C(&pts[1], &tri->origin, &tri->edge0);
    fn_1_60C(&pts[2], &tri->origin, &tri->edge1);
    box->min = pts[0];
    box->max = box->min;
    for (i = 1; i < 3; i++) {
        box->min.x = box->min.x > pts[i].x ? pts[i].x : box->min.x;
        box->max.x = box->max.x <= pts[i].x ? pts[i].x : box->max.x;
        box->min.y = box->min.y > pts[i].y ? pts[i].y : box->min.y;
        box->max.y = box->max.y <= pts[i].y ? pts[i].y : box->max.y;
        box->min.z = box->min.z > pts[i].z ? pts[i].z : box->min.z;
        box->max.z = box->max.z <= pts[i].z ? pts[i].z : box->max.z;
    }
}

void fn_1_109C(M615_BOX *box, M615_OBB *obb)
{
    HuVecF pts[8];
    HuVecF axis[3];
    s32 i;

    fn_1_85C(&axis[0], &obb->axis[0], obb->ext[0]);
    fn_1_85C(&axis[1], &obb->axis[1], obb->ext[1]);
    fn_1_85C(&axis[2], &obb->axis[2], obb->ext[2]);
    fn_1_644(&pts[0], &obb->center, &axis[0]);
    fn_1_644(&pts[0], &pts[0], &axis[1]);
    fn_1_644(&pts[0], &pts[0], &axis[2]);
    fn_1_60C(&pts[1], &obb->center, &axis[0]);
    fn_1_644(&pts[1], &pts[1], &axis[1]);
    fn_1_644(&pts[1], &pts[1], &axis[2]);
    fn_1_60C(&pts[2], &obb->center, &axis[0]);
    fn_1_60C(&pts[2], &pts[2], &axis[1]);
    fn_1_644(&pts[2], &pts[2], &axis[2]);
    fn_1_644(&pts[3], &obb->center, &axis[0]);
    fn_1_60C(&pts[3], &pts[3], &axis[1]);
    fn_1_644(&pts[3], &pts[3], &axis[2]);
    fn_1_644(&pts[4], &obb->center, &axis[0]);
    fn_1_644(&pts[4], &pts[4], &axis[1]);
    fn_1_60C(&pts[4], &pts[4], &axis[2]);
    fn_1_60C(&pts[5], &obb->center, &axis[0]);
    fn_1_644(&pts[5], &pts[5], &axis[1]);
    fn_1_60C(&pts[5], &pts[5], &axis[2]);
    fn_1_60C(&pts[6], &obb->center, &axis[0]);
    fn_1_60C(&pts[6], &pts[6], &axis[1]);
    fn_1_60C(&pts[6], &pts[6], &axis[2]);
    fn_1_644(&pts[7], &obb->center, &axis[0]);
    fn_1_60C(&pts[7], &pts[7], &axis[1]);
    fn_1_60C(&pts[7], &pts[7], &axis[2]);
    box->min = pts[0];
    box->max = box->min;
    for (i = 1; i < 8; i++) {
        box->min.x = box->min.x > pts[i].x ? pts[i].x : box->min.x;
        box->max.x = box->max.x <= pts[i].x ? pts[i].x : box->max.x;
        box->min.y = box->min.y > pts[i].y ? pts[i].y : box->min.y;
        box->max.y = box->max.y <= pts[i].y ? pts[i].y : box->max.y;
        box->min.z = box->min.z > pts[i].z ? pts[i].z : box->min.z;
        box->max.z = box->max.z <= pts[i].z ? pts[i].z : box->max.z;
    }
}

BOOL fn_1_1478(M615_BOX *a, M615_BOX *b)
{
    if (a->min.z < b->max.z && a->max.z > b->min.z && a->min.x < b->max.x && a->max.x > b->min.x && a->min.y < b->max.y
        && a->max.y > b->min.y) {
        return TRUE;
    }
    return FALSE;
}

/* Squared distance from a point to a rectangle */
float fn_1_14E8(HuVecF *point, M615_RECT *rect, float *pS, float *pT)
{
    HuVecF diff;
    float a00;
    float a11;
    float b0;
    float b1;
    float s;
    float t;
    float sqrDist;

    fn_1_644(&diff, &rect->origin, point);
    a00 = fn_1_574(&rect->edge0);
    a11 = fn_1_574(&rect->edge1);
    b0 = fn_1_5A4(&diff, &rect->edge0);
    b1 = fn_1_5A4(&diff, &rect->edge1);
    s = -b0;
    t = -b1;
    sqrDist = fn_1_574(&diff);
    if (s < 0.0f) {
        s = 0.0f;
    } else if (s <= a00) {
        s /= a00;
        sqrDist += b0 * s;
    } else {
        s = 1.0f;
        sqrDist += a00 + 2.0f * b0;
    }
    if (t < 0.0f) {
        t = 0.0f;
    } else if (t <= a11) {
        t /= a11;
        sqrDist += b1 * t;
    } else {
        t = 1.0f;
        sqrDist += a11 + 2.0f * b1;
    }
    if (pS) {
        *pS = s;
    }
    if (pT) {
        *pT = t;
    }
    return fabs(sqrDist);
}

float fn_1_16F0(HuVecF *point, M615_RECT *rect, float *pS, float *pT)
{
    return sqrtf(fn_1_14E8(point, rect, pS, pT));
}

/* Squared distance between two segments (Eberly) */
float fn_1_181C(M615_SEG *seg0, M615_SEG *seg1, float *pS, float *pT)
{
    HuVecF diff;
    float a00;
    float a01;
    float a11;
    float b0;
    float c;
    float det;
    float b1;
    float s;
    float t;
    float sqrDist;
    float tmp;
    float invDet;

    fn_1_644(&diff, &seg0->origin, &seg1->origin);
    a00 = fn_1_574(&seg0->dir);
    a01 = -fn_1_5A4(&seg0->dir, &seg1->dir);
    a11 = fn_1_574(&seg1->dir);
    b0 = fn_1_5A4(&diff, &seg0->dir);
    c = fn_1_574(&diff);
    det = fabsf(a00 * a11 - a01 * a01);
    if (det >= 1.1920929e-7f) {
        b1 = -fn_1_5A4(&diff, &seg1->dir);
        s = a01 * b1 - a11 * b0;
        t = a01 * b0 - a00 * b1;
        if (s >= 0.0f) {
            if (s <= det) {
                if (t >= 0.0f) {
                    if (t <= det) {
                        invDet = 1.0f / det;
                        s *= invDet;
                        t *= invDet;
                        sqrDist = s * (a00 * s + a01 * t + 2.0f * b0) + t * (a01 * s + a11 * t + 2.0f * b1) + c;
                    } else {
                        t = 1.0f;
                        tmp = a01 + b0;
                        if (tmp >= 0.0f) {
                            s = 0.0f;
                            sqrDist = a11 + 2.0f * b1 + c;
                        } else if (-tmp >= a00) {
                            s = 1.0f;
                            sqrDist = a00 + a11 + c + 2.0f * (b1 + tmp);
                        } else {
                            s = -tmp / a00;
                            sqrDist = tmp * s + a11 + 2.0f * b1 + c;
                        }
                    }
                } else {
                    t = 0.0f;
                    if (b0 >= 0.0f) {
                        s = 0.0f;
                        sqrDist = c;
                    } else if (-b0 >= a00) {
                        s = 1.0f;
                        sqrDist = a00 + 2.0f * b0 + c;
                    } else {
                        s = -b0 / a00;
                        sqrDist = b0 * s + c;
                    }
                }
            } else {
                if (t >= 0.0f) {
                    if (t <= det) {
                        s = 1.0f;
                        tmp = a01 + b1;
                        if (tmp >= 0.0f) {
                            t = 0.0f;
                            sqrDist = a00 + 2.0f * b0 + c;
                        } else if (-tmp >= a11) {
                            t = 1.0f;
                            sqrDist = a00 + a11 + c + 2.0f * (b0 + tmp);
                        } else {
                            t = -tmp / a11;
                            sqrDist = tmp * t + a00 + 2.0f * b0 + c;
                        }
                    } else {
                        tmp = a01 + b0;
                        if (-tmp <= a00) {
                            t = 1.0f;
                            if (tmp >= 0.0f) {
                                s = 0.0f;
                                sqrDist = a11 + 2.0f * b1 + c;
                            } else {
                                s = -tmp / a00;
                                sqrDist = tmp * s + a11 + 2.0f * b1 + c;
                            }
                        } else {
                            s = 1.0f;
                            tmp = a01 + b1;
                            if (tmp >= 0.0f) {
                                t = 0.0f;
                                sqrDist = a00 + 2.0f * b0 + c;
                            } else if (-tmp >= a11) {
                                t = 1.0f;
                                sqrDist = a00 + a11 + c + 2.0f * (b0 + tmp);
                            } else {
                                t = -tmp / a11;
                                sqrDist = tmp * t + a00 + 2.0f * b0 + c;
                            }
                        }
                    }
                } else {
                    if (-b0 < a00) {
                        t = 0.0f;
                        if (b0 >= 0.0f) {
                            s = 0.0f;
                            sqrDist = c;
                        } else {
                            s = -b0 / a00;
                            sqrDist = b0 * s + c;
                        }
                    } else {
                        s = 1.0f;
                        tmp = a01 + b1;
                        if (tmp >= 0.0f) {
                            t = 0.0f;
                            sqrDist = a00 + 2.0f * b0 + c;
                        } else if (-tmp >= a11) {
                            t = 1.0f;
                            sqrDist = a00 + a11 + c + 2.0f * (b0 + tmp);
                        } else {
                            t = -tmp / a11;
                            sqrDist = tmp * t + a00 + 2.0f * b0 + c;
                        }
                    }
                }
            }
        } else {
            if (t >= 0.0f) {
                if (t <= det) {
                    s = 0.0f;
                    if (b1 >= 0.0f) {
                        t = 0.0f;
                        sqrDist = c;
                    } else if (-b1 >= a11) {
                        t = 1.0f;
                        sqrDist = a11 + 2.0f * b1 + c;
                    } else {
                        t = -b1 / a11;
                        sqrDist = b1 * t + c;
                    }
                } else {
                    tmp = a01 + b0;
                    if (tmp < 0.0f) {
                        t = 1.0f;
                        if (-tmp >= a00) {
                            s = 1.0f;
                            sqrDist = a00 + a11 + c + 2.0f * (b1 + tmp);
                        } else {
                            s = -tmp / a00;
                            sqrDist = tmp * s + a11 + 2.0f * b1 + c;
                        }
                    } else {
                        s = 0.0f;
                        if (b1 >= 0.0f) {
                            t = 0.0f;
                            sqrDist = c;
                        } else if (-b1 >= a11) {
                            t = 1.0f;
                            sqrDist = a11 + 2.0f * b1 + c;
                        } else {
                            t = -b1 / a11;
                            sqrDist = b1 * t + c;
                        }
                    }
                }
            } else {
                if (b0 < 0.0f) {
                    t = 0.0f;
                    if (-b0 >= a00) {
                        s = 1.0f;
                        sqrDist = a00 + 2.0f * b0 + c;
                    } else {
                        s = -b0 / a00;
                        sqrDist = b0 * s + c;
                    }
                } else {
                    s = 0.0f;
                    if (b1 >= 0.0f) {
                        t = 0.0f;
                        sqrDist = c;
                    } else if (-b1 >= a11) {
                        t = 1.0f;
                        sqrDist = a11 + 2.0f * b1 + c;
                    } else {
                        t = -b1 / a11;
                        sqrDist = b1 * t + c;
                    }
                }
            }
        }
    } else {
        if (a01 > 0.0f) {
            if (b0 >= 0.0f) {
                s = 0.0f;
                t = 0.0f;
                sqrDist = c;
            } else if (-b0 <= a00) {
                s = -b0 / a00;
                t = 0.0f;
                sqrDist = b0 * s + c;
            } else {
                b1 = -fn_1_5A4(&diff, &seg1->dir);
                s = 1.0f;
                tmp = a00 + b0;
                if (-tmp >= a01) {
                    t = 1.0f;
                    sqrDist = a00 + a11 + c + 2.0f * (a01 + b0 + b1);
                } else {
                    t = -tmp / a01;
                    sqrDist = a00 + 2.0f * b0 + c + t * (a11 * t + 2.0f * (a01 + b1));
                }
            }
        } else {
            if (-b0 >= a00) {
                s = 1.0f;
                t = 0.0f;
                sqrDist = a00 + 2.0f * b0 + c;
            } else if (b0 <= 0.0f) {
                s = -b0 / a00;
                t = 0.0f;
                sqrDist = b0 * s + c;
            } else {
                b1 = -fn_1_5A4(&diff, &seg1->dir);
                s = 0.0f;
                if (b0 >= -a01) {
                    t = 1.0f;
                    sqrDist = a11 + 2.0f * b1 + c;
                } else {
                    t = -b0 / a01;
                    sqrDist = t * (2.0f * b1 + a11 * t) + c;
                }
            }
        }
    }
    if (pS) {
        *pS = s;
    }
    if (pT) {
        *pT = t;
    }
    return fabs(sqrDist);
}

float fn_1_2418(M615_SEG *seg0, M615_SEG *seg1, float *pS, float *pT)
{
    return sqrtf(fn_1_181C(seg0, seg1, pS, pT));
}

/* Squared distance from a segment to a rectangle (Eberly) */
float fn_1_2544(M615_SEG *seg, M615_RECT *rect, float *pR, float *pS, float *pT)
{
    M615_SEG edge;
    HuVecF diff;
    HuVecF point;
    float a00;
    float a01;
    float a02;
    float a11;
    float a22;
    float b0;
    float b1;
    float b2;
    float cof00;
    float cof01;
    float cof02;
    float det;
    float r;
    float s;
    float t;
    float r0;
    float s0;
    float t0;
    float sqrDist;
    float sqrDist0;

    fn_1_644(&diff, &rect->origin, &seg->origin);
    a00 = fn_1_574(&seg->dir);
    a01 = -fn_1_5A4(&seg->dir, &rect->edge0);
    a02 = -fn_1_5A4(&seg->dir, &rect->edge1);
    a11 = fn_1_574(&rect->edge0);
    a22 = fn_1_574(&rect->edge1);
    b0 = -fn_1_5A4(&diff, &seg->dir);
    b1 = fn_1_5A4(&diff, &rect->edge0);
    b2 = fn_1_5A4(&diff, &rect->edge1);
    cof00 = a11 * a22;
    cof01 = -a01 * a22;
    cof02 = -a02 * a11;
    det = a00 * cof00 + a01 * cof01 + a02 * cof02;
    if (fabsf(det) >= 1.1920929e-7f) {
        float cof11 = a00 * a22 - a02 * a02;
        float cof12 = a02 * a01;
        float cof22 = a00 * a11 - a01 * a01;
        float invDet = 1.0f / det;
        float rhs0 = -b0 * invDet;
        float rhs1 = -b1 * invDet;
        float rhs2 = -b2 * invDet;

        r = cof00 * rhs0 + cof01 * rhs1 + cof02 * rhs2;
        s = cof01 * rhs0 + cof11 * rhs1 + cof12 * rhs2;
        t = cof02 * rhs0 + cof12 * rhs1 + cof22 * rhs2;
        if (r < 0.0f) {
            if (s < 0.0f) {
                if (t < 0.0f) {
                    edge.origin = rect->origin;
                    edge.dir = rect->edge1;
                    sqrDist = fn_1_181C(seg, &edge, &r, &t);
                    s = 0.0f;
                    edge.origin = rect->origin;
                    edge.dir = rect->edge0;
                    sqrDist0 = fn_1_181C(seg, &edge, &r0, &s0);
                    t0 = 0.0f;
                    if (sqrDist0 < sqrDist) {
                        sqrDist = sqrDist0;
                        r = r0;
                        s = s0;
                        t = t0;
                    }
                    sqrDist0 = fn_1_14E8(&seg->origin, rect, &s0, &t0);
                    r0 = 0.0f;
                    if (sqrDist0 < sqrDist) {
                        sqrDist = sqrDist0;
                        r = r0;
                        s = s0;
                        t = t0;
                    }
                } else if (t <= 1.0f) {
                    edge.origin = rect->origin;
                    edge.dir = rect->edge1;
                    sqrDist = fn_1_181C(seg, &edge, &r, &t);
                    s = 0.0f;
                    sqrDist0 = fn_1_14E8(&seg->origin, rect, &s0, &t0);
                    r0 = 0.0f;
                    if (sqrDist0 < sqrDist) {
                        sqrDist = sqrDist0;
                        r = r0;
                        s = s0;
                        t = t0;
                    }
                } else {
                    edge.origin = rect->origin;
                    edge.dir = rect->edge1;
                    sqrDist = fn_1_181C(seg, &edge, &r, &t);
                    s = 0.0f;
                    fn_1_60C(&edge.origin, &rect->origin, &rect->edge1);
                    edge.dir = rect->edge0;
                    sqrDist0 = fn_1_181C(seg, &edge, &r0, &s0);
                    t0 = 1.0f;
                    if (sqrDist0 < sqrDist) {
                        sqrDist = sqrDist0;
                        r = r0;
                        s = s0;
                        t = t0;
                    }
                    sqrDist0 = fn_1_14E8(&seg->origin, rect, &s0, &t0);
                    r0 = 0.0f;
                    if (sqrDist0 < sqrDist) {
                        sqrDist = sqrDist0;
                        r = r0;
                        s = s0;
                        t = t0;
                    }
                }
            } else if (s <= 1.0f) {
                if (t < 0.0f) {
                    edge.origin = rect->origin;
                    edge.dir = rect->edge0;
                    sqrDist = fn_1_181C(seg, &edge, &r, &s);
                    t = 0.0f;
                    sqrDist0 = fn_1_14E8(&seg->origin, rect, &s0, &t0);
                    r0 = 0.0f;
                    if (sqrDist0 < sqrDist) {
                        sqrDist = sqrDist0;
                        r = r0;
                        s = s0;
                        t = t0;
                    }
                } else if (t <= 1.0f) {
                    sqrDist = fn_1_14E8(&seg->origin, rect, &s, &t);
                    r = 0.0f;
                } else {
                    fn_1_60C(&edge.origin, &rect->origin, &rect->edge1);
                    edge.dir = rect->edge0;
                    sqrDist = fn_1_181C(seg, &edge, &r, &s);
                    t = 1.0f;
                    sqrDist0 = fn_1_14E8(&seg->origin, rect, &s0, &t0);
                    r0 = 0.0f;
                    if (sqrDist0 < sqrDist) {
                        sqrDist = sqrDist0;
                        r = r0;
                        s = s0;
                        t = t0;
                    }
                }
            } else {
                if (t < 0.0f) {
                    fn_1_60C(&edge.origin, &rect->origin, &rect->edge0);
                    edge.dir = rect->edge1;
                    sqrDist = fn_1_181C(seg, &edge, &r, &t);
                    s = 1.0f;
                    edge.origin = rect->origin;
                    edge.dir = rect->edge0;
                    sqrDist0 = fn_1_181C(seg, &edge, &r0, &s0);
                    t0 = 0.0f;
                    if (sqrDist0 < sqrDist) {
                        sqrDist = sqrDist0;
                        r = r0;
                        s = s0;
                        t = t0;
                    }
                    sqrDist0 = fn_1_14E8(&seg->origin, rect, &s0, &t0);
                    r0 = 0.0f;
                    if (sqrDist0 < sqrDist) {
                        sqrDist = sqrDist0;
                        r = r0;
                        s = s0;
                        t = t0;
                    }
                } else if (t <= 1.0f) {
                    fn_1_60C(&edge.origin, &rect->origin, &rect->edge0);
                    edge.dir = rect->edge1;
                    sqrDist = fn_1_181C(seg, &edge, &r, &t);
                    s = 1.0f;
                    sqrDist0 = fn_1_14E8(&seg->origin, rect, &s0, &t0);
                    r0 = 0.0f;
                    if (sqrDist0 < sqrDist) {
                        sqrDist = sqrDist0;
                        r = r0;
                        s = s0;
                        t = t0;
                    }
                } else {
                    fn_1_60C(&edge.origin, &rect->origin, &rect->edge0);
                    edge.dir = rect->edge1;
                    sqrDist = fn_1_181C(seg, &edge, &r, &t);
                    s = 1.0f;
                    fn_1_60C(&edge.origin, &rect->origin, &rect->edge1);
                    edge.dir = rect->edge0;
                    sqrDist0 = fn_1_181C(seg, &edge, &r0, &s0);
                    t0 = 1.0f;
                    if (sqrDist0 < sqrDist) {
                        sqrDist = sqrDist0;
                        r = r0;
                        s = s0;
                        t = t0;
                    }
                    sqrDist0 = fn_1_14E8(&seg->origin, rect, &s0, &t0);
                    r0 = 0.0f;
                    if (sqrDist0 < sqrDist) {
                        sqrDist = sqrDist0;
                        r = r0;
                        s = s0;
                        t = t0;
                    }
                }
            }
        } else if (r <= 1.0f) {
            if (s < 0.0f) {
                if (t < 0.0f) {
                    edge.origin = rect->origin;
                    edge.dir = rect->edge1;
                    sqrDist = fn_1_181C(seg, &edge, &r, &t);
                    s = 0.0f;
                    edge.origin = rect->origin;
                    edge.dir = rect->edge0;
                    sqrDist0 = fn_1_181C(seg, &edge, &r0, &s0);
                    t0 = 0.0f;
                    if (sqrDist0 < sqrDist) {
                        sqrDist = sqrDist0;
                        r = r0;
                        s = s0;
                        t = t0;
                    }
                } else if (t <= 1.0f) {
                    edge.origin = rect->origin;
                    edge.dir = rect->edge1;
                    sqrDist = fn_1_181C(seg, &edge, &r, &t);
                    s = 0.0f;
                } else {
                    edge.origin = rect->origin;
                    edge.dir = rect->edge1;
                    sqrDist = fn_1_181C(seg, &edge, &r, &t);
                    s = 0.0f;
                    fn_1_60C(&edge.origin, &rect->origin, &rect->edge1);
                    edge.dir = rect->edge0;
                    sqrDist0 = fn_1_181C(seg, &edge, &r0, &s0);
                    t0 = 1.0f;
                    if (sqrDist0 < sqrDist) {
                        sqrDist = sqrDist0;
                        r = r0;
                        s = s0;
                        t = t0;
                    }
                }
            } else if (s <= 1.0f) {
                if (t < 0.0f) {
                    edge.origin = rect->origin;
                    edge.dir = rect->edge0;
                    sqrDist = fn_1_181C(seg, &edge, &r, &s);
                    t = 0.0f;
                } else if (t <= 1.0f) {
                    sqrDist = r * (a00 * r + a01 * s + a02 * t + 2.0f * b0) + s * (a01 * r + a11 * s + 2.0f * b1)
                        + t * (a02 * r + a22 * t + 2.0f * b2) + fn_1_574(&diff);
                } else {
                    fn_1_60C(&edge.origin, &rect->origin, &rect->edge1);
                    edge.dir = rect->edge0;
                    sqrDist = fn_1_181C(seg, &edge, &r, &s);
                    t = 1.0f;
                }
            } else {
                if (t < 0.0f) {
                    fn_1_60C(&edge.origin, &rect->origin, &rect->edge0);
                    edge.dir = rect->edge1;
                    sqrDist = fn_1_181C(seg, &edge, &r, &t);
                    s = 1.0f;
                    edge.origin = rect->origin;
                    edge.dir = rect->edge0;
                    sqrDist0 = fn_1_181C(seg, &edge, &r0, &s0);
                    t0 = 0.0f;
                    if (sqrDist0 < sqrDist) {
                        sqrDist = sqrDist0;
                        r = r0;
                        s = s0;
                        t = t0;
                    }
                } else if (t <= 1.0f) {
                    fn_1_60C(&edge.origin, &rect->origin, &rect->edge0);
                    edge.dir = rect->edge1;
                    sqrDist = fn_1_181C(seg, &edge, &r, &t);
                    s = 1.0f;
                } else {
                    fn_1_60C(&edge.origin, &rect->origin, &rect->edge0);
                    edge.dir = rect->edge1;
                    sqrDist = fn_1_181C(seg, &edge, &r, &t);
                    s = 1.0f;
                    fn_1_60C(&edge.origin, &rect->origin, &rect->edge1);
                    edge.dir = rect->edge0;
                    sqrDist0 = fn_1_181C(seg, &edge, &r0, &s0);
                    t0 = 1.0f;
                    if (sqrDist0 < sqrDist) {
                        sqrDist = sqrDist0;
                        r = r0;
                        s = s0;
                        t = t0;
                    }
                }
            }
        } else {
            if (s < 0.0f) {
                if (t < 0.0f) {
                    edge.origin = rect->origin;
                    edge.dir = rect->edge1;
                    sqrDist = fn_1_181C(seg, &edge, &r, &t);
                    s = 0.0f;
                    edge.origin = rect->origin;
                    edge.dir = rect->edge0;
                    sqrDist0 = fn_1_181C(seg, &edge, &r0, &s0);
                    t0 = 0.0f;
                    if (sqrDist0 < sqrDist) {
                        sqrDist = sqrDist0;
                        r = r0;
                        s = s0;
                        t = t0;
                    }
                    fn_1_60C(&point, &seg->origin, &seg->dir);
                    sqrDist0 = fn_1_14E8(&point, rect, &s0, &t0);
                    r0 = 1.0f;
                    if (sqrDist0 < sqrDist) {
                        sqrDist = sqrDist0;
                        r = r0;
                        s = s0;
                        t = t0;
                    }
                } else if (t <= 1.0f) {
                    edge.origin = rect->origin;
                    edge.dir = rect->edge1;
                    sqrDist = fn_1_181C(seg, &edge, &r, &t);
                    s = 0.0f;
                    sqrDist0 = fn_1_14E8(&seg->origin, rect, &s0, &t0);
                    fn_1_60C(&point, &seg->origin, &seg->dir);
                    sqrDist0 = fn_1_14E8(&point, rect, &s0, &t0);
                    r0 = 1.0f;
                    if (sqrDist0 < sqrDist) {
                        sqrDist = sqrDist0;
                        r = r0;
                        s = s0;
                        t = t0;
                    }
                } else {
                    edge.origin = rect->origin;
                    edge.dir = rect->edge1;
                    sqrDist = fn_1_181C(seg, &edge, &r, &t);
                    s = 0.0f;
                    fn_1_60C(&edge.origin, &rect->origin, &rect->edge1);
                    edge.dir = rect->edge0;
                    sqrDist0 = fn_1_181C(seg, &edge, &r0, &s0);
                    t0 = 1.0f;
                    if (sqrDist0 < sqrDist) {
                        sqrDist = sqrDist0;
                        r = r0;
                        s = s0;
                        t = t0;
                    }
                    fn_1_60C(&point, &seg->origin, &seg->dir);
                    sqrDist0 = fn_1_14E8(&point, rect, &s0, &t0);
                    r0 = 1.0f;
                    if (sqrDist0 < sqrDist) {
                        sqrDist = sqrDist0;
                        r = r0;
                        s = s0;
                        t = t0;
                    }
                }
            } else if (s <= 1.0f) {
                if (t < 0.0f) {
                    edge.origin = rect->origin;
                    edge.dir = rect->edge0;
                    sqrDist = fn_1_181C(seg, &edge, &r, &s);
                    t = 0.0f;
                    fn_1_60C(&point, &seg->origin, &seg->dir);
                    sqrDist0 = fn_1_14E8(&point, rect, &s0, &t0);
                    r0 = 1.0f;
                    if (sqrDist0 < sqrDist) {
                        sqrDist = sqrDist0;
                        r = r0;
                        s = s0;
                        t = t0;
                    }
                } else if (t <= 1.0f) {
                    fn_1_60C(&point, &seg->origin, &seg->dir);
                    sqrDist = fn_1_14E8(&point, rect, &s, &t);
                    r = 1.0f;
                } else {
                    fn_1_60C(&edge.origin, &rect->origin, &rect->edge1);
                    edge.dir = rect->edge0;
                    sqrDist = fn_1_181C(seg, &edge, &r, &s);
                    t = 1.0f;
                    fn_1_60C(&point, &seg->origin, &seg->dir);
                    sqrDist0 = fn_1_14E8(&point, rect, &s0, &t0);
                    r0 = 1.0f;
                    if (sqrDist0 < sqrDist) {
                        sqrDist = sqrDist0;
                        r = r0;
                        s = s0;
                        t = t0;
                    }
                }
            } else {
                if (t < 0.0f) {
                    fn_1_60C(&edge.origin, &rect->origin, &rect->edge0);
                    edge.dir = rect->edge1;
                    sqrDist = fn_1_181C(seg, &edge, &r, &t);
                    s = 1.0f;
                    edge.origin = rect->origin;
                    edge.dir = rect->edge0;
                    sqrDist0 = fn_1_181C(seg, &edge, &r0, &s0);
                    t0 = 0.0f;
                    if (sqrDist0 < sqrDist) {
                        sqrDist = sqrDist0;
                        r = r0;
                        s = s0;
                        t = t0;
                    }
                    fn_1_60C(&point, &seg->origin, &seg->dir);
                    sqrDist0 = fn_1_14E8(&point, rect, &s0, &t0);
                    r0 = 1.0f;
                    if (sqrDist0 < sqrDist) {
                        sqrDist = sqrDist0;
                        r = r0;
                        s = s0;
                        t = t0;
                    }
                } else if (t <= 1.0f) {
                    fn_1_60C(&edge.origin, &rect->origin, &rect->edge0);
                    edge.dir = rect->edge1;
                    sqrDist = fn_1_181C(seg, &edge, &r, &t);
                    s = 1.0f;
                    fn_1_60C(&point, &seg->origin, &seg->dir);
                    sqrDist0 = fn_1_14E8(&point, rect, &s0, &t0);
                    r0 = 1.0f;
                    if (sqrDist0 < sqrDist) {
                        sqrDist = sqrDist0;
                        r = r0;
                        s = s0;
                        t = t0;
                    }
                } else {
                    fn_1_60C(&edge.origin, &rect->origin, &rect->edge0);
                    edge.dir = rect->edge1;
                    sqrDist = fn_1_181C(seg, &edge, &r, &t);
                    s = 1.0f;
                    fn_1_60C(&edge.origin, &rect->origin, &rect->edge1);
                    edge.dir = rect->edge0;
                    sqrDist0 = fn_1_181C(seg, &edge, &r0, &s0);
                    t0 = 1.0f;
                    if (sqrDist0 < sqrDist) {
                        sqrDist = sqrDist0;
                        r = r0;
                        s = s0;
                        t = t0;
                    }
                    fn_1_60C(&point, &seg->origin, &seg->dir);
                    sqrDist0 = fn_1_14E8(&point, rect, &s0, &t0);
                    r0 = 1.0f;
                    if (sqrDist0 < sqrDist) {
                        sqrDist = sqrDist0;
                        r = r0;
                        s = s0;
                        t = t0;
                    }
                }
            }
        }
    } else {
        edge.origin = rect->origin;
        edge.dir = rect->edge0;
        sqrDist = fn_1_181C(seg, &edge, &r, &s);
        t = 0.0f;
        edge.dir = rect->edge1;
        sqrDist0 = fn_1_181C(seg, &edge, &r0, &t0);
        s0 = 0.0f;
        if (sqrDist0 < sqrDist) {
            sqrDist = sqrDist0;
            r = r0;
            s = s0;
            t = t0;
        }
        fn_1_60C(&edge.origin, &rect->origin, &rect->edge1);
        edge.dir = rect->edge0;
        sqrDist0 = fn_1_181C(seg, &edge, &r0, &s0);
        t0 = 1.0f;
        if (sqrDist0 < sqrDist) {
            sqrDist = sqrDist0;
            r = r0;
            s = s0;
            t = t0;
        }
        fn_1_60C(&edge.origin, &rect->origin, &rect->edge0);
        edge.dir = rect->edge1;
        sqrDist0 = fn_1_181C(seg, &edge, &r0, &t0);
        s0 = 1.0f;
        if (sqrDist0 < sqrDist) {
            sqrDist = sqrDist0;
            r = r0;
            s = s0;
            t = t0;
        }
        sqrDist0 = fn_1_14E8(&seg->origin, rect, &s0, &t0);
        r0 = 0.0f;
        if (sqrDist0 < sqrDist) {
            sqrDist = sqrDist0;
            r = r0;
            s = s0;
            t = t0;
        }
        fn_1_60C(&point, &seg->origin, &seg->dir);
        sqrDist0 = fn_1_14E8(&point, rect, &s0, &t0);
        r0 = 1.0f;
        if (sqrDist0 < sqrDist) {
            sqrDist = sqrDist0;
            r = r0;
            s = s0;
            t = t0;
        }
    }
    if (pR) {
        *pR = r;
    }
    if (pS) {
        *pS = s;
    }
    if (pT) {
        *pT = t;
    }
    return fabsf(sqrDist);
}

float fn_1_4198(M615_SEG *seg, M615_RECT *rect, float *pR, float *pS, float *pT)
{
    return sqrtf(fn_1_2544(seg, rect, pR, pS, pT));
}

/* Squared distance from a point to a triangle (Eberly) */
float fn_1_42CC(HuVecF *point, M615_TRI *tri, float *pS, float *pT)
{
    HuVecF diff;
    float a00;
    float a01;
    float a11;
    float b0;
    float b1;
    float c;
    float det;
    float s;
    float t;
    float sqrDist;
    float tmp0;
    float tmp1;
    float numer;
    float denom;
    float invDet;

    fn_1_644(&diff, &tri->origin, point);
    a00 = fn_1_574(&tri->edge0);
    a01 = fn_1_5A4(&tri->edge0, &tri->edge1);
    a11 = fn_1_574(&tri->edge1);
    b0 = fn_1_5A4(&diff, &tri->edge0);
    b1 = fn_1_5A4(&diff, &tri->edge1);
    c = fn_1_574(&diff);
    det = fabsf(a00 * a11 - a01 * a01);
    s = a01 * b1 - a11 * b0;
    t = a01 * b0 - a00 * b1;
    if (s + t <= det) {
        if (s < 0.0f) {
            if (t < 0.0f) {
                if (b0 < 0.0f) {
                    t = 0.0f;
                    if (-b0 >= a00) {
                        s = 1.0f;
                        sqrDist = a00 + 2.0f * b0 + c;
                    } else {
                        s = -b0 / a00;
                        sqrDist = b0 * s + c;
                    }
                } else {
                    s = 0.0f;
                    if (b1 >= 0.0f) {
                        t = 0.0f;
                        sqrDist = c;
                    } else if (-b1 >= a11) {
                        t = 1.0f;
                        sqrDist = a11 + 2.0f * b1 + c;
                    } else {
                        t = -b1 / a11;
                        sqrDist = b1 * t + c;
                    }
                }
            } else {
                s = 0.0f;
                if (b1 >= 0.0f) {
                    t = 0.0f;
                    sqrDist = c;
                } else if (-b1 >= a11) {
                    t = 1.0f;
                    sqrDist = a11 + 2.0f * b1 + c;
                } else {
                    t = -b1 / a11;
                    sqrDist = b1 * t + c;
                }
            }
        } else if (t < 0.0f) {
            t = 0.0f;
            if (b0 >= 0.0f) {
                s = 0.0f;
                sqrDist = c;
            } else if (-b0 >= a00) {
                s = 1.0f;
                sqrDist = a00 + 2.0f * b0 + c;
            } else {
                s = -b0 / a00;
                sqrDist = b0 * s + c;
            }
        } else {
            invDet = 1.0f / det;
            s *= invDet;
            t *= invDet;
            sqrDist = s * (a00 * s + a01 * t + 2.0f * b0) + t * (a01 * s + a11 * t + 2.0f * b1) + c;
        }
    } else {
        if (s < 0.0f) {
            tmp0 = a01 + b0;
            tmp1 = a11 + b1;
            if (tmp1 > tmp0) {
                numer = tmp1 - tmp0;
                denom = a00 - 2.0f * a01 + a11;
                if (numer >= denom) {
                    s = 1.0f;
                    t = 0.0f;
                    sqrDist = a00 + 2.0f * b0 + c;
                } else {
                    s = numer / denom;
                    t = 1.0f - s;
                    sqrDist = s * (a00 * s + a01 * t + 2.0f * b0) + t * (a01 * s + a11 * t + 2.0f * b1) + c;
                }
            } else {
                s = 0.0f;
                if (tmp1 <= 0.0f) {
                    t = 1.0f;
                    sqrDist = a11 + 2.0f * b1 + c;
                } else if (b1 >= 0.0f) {
                    t = 0.0f;
                    sqrDist = c;
                } else {
                    t = -b1 / a11;
                    sqrDist = b1 * t + c;
                }
            }
        } else if (t < 0.0f) {
            tmp0 = a01 + b1;
            tmp1 = a00 + b0;
            if (tmp1 > tmp0) {
                numer = tmp1 - tmp0;
                denom = a00 - 2.0f * a01 + a11;
                if (numer >= denom) {
                    t = 1.0f;
                    s = 0.0f;
                    sqrDist = a11 + 2.0f * b1 + c;
                } else {
                    t = numer / denom;
                    s = 1.0f - t;
                    sqrDist = s * (a00 * s + a01 * t + 2.0f * b0) + t * (a01 * s + a11 * t + 2.0f * b1) + c;
                }
            } else {
                t = 0.0f;
                if (tmp1 <= 0.0f) {
                    s = 1.0f;
                    sqrDist = a00 + 2.0f * b0 + c;
                } else if (b0 >= 0.0f) {
                    s = 0.0f;
                    sqrDist = c;
                } else {
                    s = -b0 / a00;
                    sqrDist = b0 * s + c;
                }
            }
        } else {
            numer = a11 + b1 - a01 - b0;
            if (numer <= 0.0f) {
                s = 0.0f;
                t = 1.0f;
                sqrDist = a11 + 2.0f * b1 + c;
            } else {
                denom = a00 - 2.0f * a01 + a11;
                if (numer >= denom) {
                    s = 1.0f;
                    t = 0.0f;
                    sqrDist = a00 + 2.0f * b0 + c;
                } else {
                    s = numer / denom;
                    t = 1.0f - s;
                    sqrDist = s * (a00 * s + a01 * t + 2.0f * b0) + t * (a01 * s + a11 * t + 2.0f * b1) + c;
                }
            }
        }
    }
    if (pS) {
        *pS = s;
    }
    if (pT) {
        *pT = t;
    }
    return fabs(sqrDist);
}

float fn_1_4B70(HuVecF *point, M615_TRI *tri, float *pS, float *pT)
{
    return sqrtf(fn_1_42CC(point, tri, pS, pT));
}

/* Squared distance from a segment to a triangle (Eberly) */
float fn_1_4C9C(M615_SEG *seg, M615_TRI *tri, float *pR, float *pS, float *pT)
{
    M615_SEG edge;
    HuVecF diff;
    HuVecF point;
    HuVecF normal;
    float a00;
    float a01;
    float a02;
    float a11;
    float a12;
    float a22;
    float b0;
    float b1;
    float b2;
    float r;
    float s;
    float t;
    float r0;
    float s0;
    float t0;
    float sqrDist;
    float sqrDist0;
    float normalLen;
    float dot;
    BOOL notParallel;

    fn_1_644(&diff, &tri->origin, &seg->origin);
    a00 = fn_1_574(&seg->dir);
    a01 = -fn_1_5A4(&seg->dir, &tri->edge0);
    a02 = -fn_1_5A4(&seg->dir, &tri->edge1);
    a11 = fn_1_574(&tri->edge0);
    a12 = fn_1_5A4(&tri->edge0, &tri->edge1);
    a22 = fn_1_5A4(&tri->edge1, &tri->edge1);
    b0 = -fn_1_5A4(&diff, &seg->dir);
    b1 = fn_1_5A4(&diff, &tri->edge0);
    b2 = fn_1_5A4(&diff, &tri->edge1);
    fn_1_5D4(&normal, &tri->edge0, &tri->edge1);
    normalLen = fn_1_574(&normal);
    dot = fn_1_5A4(&seg->dir, &normal);
    notParallel = dot * dot >= 1.1920929e-7f * a00 * normalLen;
    if (notParallel) {
        float cof00 = a11 * a22 - a12 * a12;
        float cof01 = a02 * a12 - a01 * a22;
        float cof02 = a01 * a12 - a02 * a11;
        float cof11 = a00 * a22 - a02 * a02;
        float cof12 = a02 * a01 - a00 * a12;
        float cof22 = a00 * a11 - a01 * a01;
        float det = a00 * cof00 + a01 * cof01 + a02 * cof02;
        float invDet = 0.0f == det ? 0.0f : 1.0f / det;
        float rhs0 = -b0 * invDet;
        float rhs1 = -b1 * invDet;
        float rhs2 = -b2 * invDet;

        r = cof00 * rhs0 + cof01 * rhs1 + cof02 * rhs2;
        s = cof01 * rhs0 + cof11 * rhs1 + cof12 * rhs2;
        t = cof02 * rhs0 + cof12 * rhs1 + cof22 * rhs2;
        if (r < 0.0f) {
            if (s + t <= 1.0f) {
                if (s < 0.0f) {
                    if (t < 0.0f) {
                        edge.origin = tri->origin;
                        edge.dir = tri->edge1;
                        sqrDist = fn_1_181C(seg, &edge, &r, &t);
                        s = 0.0f;
                        edge.origin = tri->origin;
                        edge.dir = tri->edge0;
                        sqrDist0 = fn_1_181C(seg, &edge, &r0, &s0);
                        t0 = 0.0f;
                        if (sqrDist0 < sqrDist) {
                            sqrDist = sqrDist0;
                            r = r0;
                            s = s0;
                            t = t0;
                        }
                        sqrDist0 = fn_1_42CC(&seg->origin, tri, &s0, &t0);
                        r0 = 0.0f;
                        if (sqrDist0 < sqrDist) {
                            sqrDist = sqrDist0;
                            r = r0;
                            s = s0;
                            t = t0;
                        }
                    } else {
                        edge.origin = tri->origin;
                        edge.dir = tri->edge1;
                        sqrDist = fn_1_181C(seg, &edge, &r, &t);
                        s = 0.0f;
                        sqrDist0 = fn_1_42CC(&seg->origin, tri, &s0, &t0);
                        r0 = 0.0f;
                        if (sqrDist0 < sqrDist) {
                            sqrDist = sqrDist0;
                            r = r0;
                            s = s0;
                            t = t0;
                        }
                    }
                } else if (t < 0.0f) {
                    edge.origin = tri->origin;
                    edge.dir = tri->edge0;
                    sqrDist = fn_1_181C(seg, &edge, &r, &s);
                    t = 0.0f;
                    sqrDist0 = fn_1_42CC(&seg->origin, tri, &s0, &t0);
                    r0 = 0.0f;
                    if (sqrDist0 < sqrDist) {
                        sqrDist = sqrDist0;
                        r = r0;
                        s = s0;
                        t = t0;
                    }
                } else {
                    sqrDist = fn_1_42CC(&seg->origin, tri, &s, &t);
                    r = 0.0f;
                }
            } else if (s < 0.0f) {
                edge.origin = tri->origin;
                edge.dir = tri->edge1;
                sqrDist = fn_1_181C(seg, &edge, &r, &t);
                s = 0.0f;
                fn_1_60C(&edge.origin, &tri->origin, &tri->edge0);
                fn_1_644(&edge.dir, &tri->edge1, &tri->edge0);
                sqrDist0 = fn_1_181C(seg, &edge, &r0, &t0);
                s0 = 1.0f - t0;
                if (sqrDist0 < sqrDist) {
                    sqrDist = sqrDist0;
                    r = r0;
                    s = s0;
                    t = t0;
                }
                sqrDist0 = fn_1_42CC(&seg->origin, tri, &s0, &t0);
                r0 = 0.0f;
                if (sqrDist0 < sqrDist) {
                    sqrDist = sqrDist0;
                    r = r0;
                    s = s0;
                    t = t0;
                }
            } else if (t < 0.0f) {
                edge.origin = tri->origin;
                edge.dir = tri->edge0;
                sqrDist = fn_1_181C(seg, &edge, &r, &s);
                t = 0.0f;
                fn_1_60C(&edge.origin, &tri->origin, &tri->edge0);
                fn_1_644(&edge.dir, &tri->edge1, &tri->edge0);
                sqrDist0 = fn_1_181C(seg, &edge, &r0, &t0);
                s0 = 1.0f - t0;
                if (sqrDist0 < sqrDist) {
                    sqrDist = sqrDist0;
                    r = r0;
                    s = s0;
                    t = t0;
                }
                sqrDist0 = fn_1_42CC(&seg->origin, tri, &s0, &t0);
                r0 = 0.0f;
                if (sqrDist0 < sqrDist) {
                    sqrDist = sqrDist0;
                    r = r0;
                    s = s0;
                    t = t0;
                }
            } else {
                fn_1_60C(&edge.origin, &tri->origin, &tri->edge0);
                fn_1_644(&edge.dir, &tri->edge1, &tri->edge0);
                sqrDist = fn_1_181C(seg, &edge, &r, &t);
                s = 1.0f - t;
                sqrDist0 = fn_1_42CC(&seg->origin, tri, &s0, &t0);
                r0 = 0.0f;
                if (sqrDist0 < sqrDist) {
                    sqrDist = sqrDist0;
                    r = r0;
                    s = s0;
                    t = t0;
                }
            }
        } else if (r <= 1.0f) {
            if (s + t <= 1.0f) {
                if (s < 0.0f) {
                    if (t < 0.0f) {
                        edge.origin = tri->origin;
                        edge.dir = tri->edge1;
                        sqrDist = fn_1_181C(seg, &edge, &r, &t);
                        s = 0.0f;
                        edge.origin = tri->origin;
                        edge.dir = tri->edge0;
                        sqrDist0 = fn_1_181C(seg, &edge, &r0, &s0);
                        t0 = 0.0f;
                        if (sqrDist0 < sqrDist) {
                            sqrDist = sqrDist0;
                            r = r0;
                            s = s0;
                            t = t0;
                        }
                    } else {
                        edge.origin = tri->origin;
                        edge.dir = tri->edge1;
                        sqrDist = fn_1_181C(seg, &edge, &r, &t);
                        s = 0.0f;
                    }
                } else if (t < 0.0f) {
                    edge.origin = tri->origin;
                    edge.dir = tri->edge0;
                    sqrDist = fn_1_181C(seg, &edge, &r, &s);
                    t = 0.0f;
                } else {
                    sqrDist = 0.0f;
                }
            } else if (s < 0.0f) {
                edge.origin = tri->origin;
                edge.dir = tri->edge1;
                sqrDist = fn_1_181C(seg, &edge, &r, &t);
                s = 0.0f;
                fn_1_60C(&edge.origin, &tri->origin, &tri->edge0);
                fn_1_644(&edge.dir, &tri->edge1, &tri->edge0);
                sqrDist0 = fn_1_181C(seg, &edge, &r0, &t0);
                s0 = 1.0f - t0;
                if (sqrDist0 < sqrDist) {
                    sqrDist = sqrDist0;
                    r = r0;
                    s = s0;
                    t = t0;
                }
            } else if (t < 0.0f) {
                edge.origin = tri->origin;
                edge.dir = tri->edge0;
                sqrDist = fn_1_181C(seg, &edge, &r, &s);
                t = 0.0f;
                fn_1_60C(&edge.origin, &tri->origin, &tri->edge0);
                fn_1_644(&edge.dir, &tri->edge1, &tri->edge0);
                sqrDist0 = fn_1_181C(seg, &edge, &r0, &t0);
                s0 = 1.0f - t0;
                if (sqrDist0 < sqrDist) {
                    sqrDist = sqrDist0;
                    r = r0;
                    s = s0;
                    t = t0;
                }
            } else {
                fn_1_60C(&edge.origin, &tri->origin, &tri->edge0);
                fn_1_644(&edge.dir, &tri->edge1, &tri->edge0);
                sqrDist = fn_1_181C(seg, &edge, &r, &t);
                s = 1.0f - t;
            }
        } else {
            if (s + t <= 1.0f) {
                if (s < 0.0f) {
                    if (t < 0.0f) {
                        edge.origin = tri->origin;
                        edge.dir = tri->edge1;
                        sqrDist = fn_1_181C(seg, &edge, &r, &t);
                        s = 0.0f;
                        edge.origin = tri->origin;
                        edge.dir = tri->edge0;
                        sqrDist0 = fn_1_181C(seg, &edge, &r0, &s0);
                        t0 = 0.0f;
                        if (sqrDist0 < sqrDist) {
                            sqrDist = sqrDist0;
                            r = r0;
                            s = s0;
                            t = t0;
                        }
                        fn_1_60C(&point, &seg->origin, &seg->dir);
                        sqrDist0 = fn_1_42CC(&point, tri, &s0, &t0);
                        r0 = 1.0f;
                        if (sqrDist0 < sqrDist) {
                            sqrDist = sqrDist0;
                            r = r0;
                            s = s0;
                            t = t0;
                        }
                    } else {
                        edge.origin = tri->origin;
                        edge.dir = tri->edge1;
                        sqrDist = fn_1_181C(seg, &edge, &r, &t);
                        s = 0.0f;
                        fn_1_60C(&point, &seg->origin, &seg->dir);
                        sqrDist0 = fn_1_42CC(&point, tri, &s0, &t0);
                        r0 = 1.0f;
                        if (sqrDist0 < sqrDist) {
                            sqrDist = sqrDist0;
                            r = r0;
                            s = s0;
                            t = t0;
                        }
                    }
                } else if (t < 0.0f) {
                    edge.origin = tri->origin;
                    edge.dir = tri->edge0;
                    sqrDist = fn_1_181C(seg, &edge, &r, &s);
                    t = 0.0f;
                    fn_1_60C(&point, &seg->origin, &seg->dir);
                    sqrDist0 = fn_1_42CC(&point, tri, &s0, &t0);
                    r0 = 1.0f;
                    if (sqrDist0 < sqrDist) {
                        sqrDist = sqrDist0;
                        r = r0;
                        s = s0;
                        t = t0;
                    }
                } else {
                    fn_1_60C(&point, &seg->origin, &seg->dir);
                    sqrDist = fn_1_42CC(&point, tri, &s, &t);
                    r = 1.0f;
                }
            } else if (s < 0.0f) {
                edge.origin = tri->origin;
                edge.dir = tri->edge1;
                sqrDist = fn_1_181C(seg, &edge, &r, &t);
                s = 0.0f;
                fn_1_60C(&edge.origin, &tri->origin, &tri->edge0);
                fn_1_644(&edge.dir, &tri->edge1, &tri->edge0);
                sqrDist0 = fn_1_181C(seg, &edge, &r0, &t0);
                s0 = 1.0f - t0;
                if (sqrDist0 < sqrDist) {
                    sqrDist = sqrDist0;
                    r = r0;
                    s = s0;
                    t = t0;
                }
                fn_1_60C(&point, &seg->origin, &seg->dir);
                sqrDist0 = fn_1_42CC(&point, tri, &s0, &t0);
                r0 = 1.0f;
                if (sqrDist0 < sqrDist) {
                    sqrDist = sqrDist0;
                    r = r0;
                    s = s0;
                    t = t0;
                }
            } else if (t < 0.0f) {
                edge.origin = tri->origin;
                edge.dir = tri->edge0;
                sqrDist = fn_1_181C(seg, &edge, &r, &s);
                t = 0.0f;
                fn_1_60C(&edge.origin, &tri->origin, &tri->edge0);
                fn_1_644(&edge.dir, &tri->edge1, &tri->edge0);
                sqrDist0 = fn_1_181C(seg, &edge, &r0, &t0);
                s0 = 1.0f - t0;
                if (sqrDist0 < sqrDist) {
                    sqrDist = sqrDist0;
                    r = r0;
                    s = s0;
                    t = t0;
                }
                fn_1_60C(&point, &seg->origin, &seg->dir);
                sqrDist0 = fn_1_42CC(&point, tri, &s0, &t0);
                r0 = 1.0f;
                if (sqrDist0 < sqrDist) {
                    sqrDist = sqrDist0;
                    r = r0;
                    s = s0;
                    t = t0;
                }
            } else {
                fn_1_60C(&edge.origin, &tri->origin, &tri->edge0);
                fn_1_644(&edge.dir, &tri->edge1, &tri->edge0);
                sqrDist = fn_1_181C(seg, &edge, &r, &t);
                s = 1.0f - t;
                fn_1_60C(&point, &seg->origin, &seg->dir);
                sqrDist0 = fn_1_42CC(&point, tri, &s0, &t0);
                r0 = 1.0f;
                if (sqrDist0 < sqrDist) {
                    sqrDist = sqrDist0;
                    r = r0;
                    s = s0;
                    t = t0;
                }
            }
        }
    } else {
        edge.origin = tri->origin;
        edge.dir = tri->edge0;
        sqrDist = fn_1_181C(seg, &edge, &r, &s);
        t = 0.0f;
        edge.dir = tri->edge1;
        sqrDist0 = fn_1_181C(seg, &edge, &r0, &t0);
        s0 = 0.0f;
        if (sqrDist0 < sqrDist) {
            sqrDist = sqrDist0;
            r = r0;
            s = s0;
            t = t0;
        }
        fn_1_60C(&edge.origin, &tri->origin, &tri->edge0);
        fn_1_644(&edge.dir, &tri->edge1, &tri->edge0);
        sqrDist0 = fn_1_181C(seg, &edge, &r0, &t0);
        s0 = 1.0f - t0;
        if (sqrDist0 < sqrDist) {
            sqrDist = sqrDist0;
            r = r0;
            s = s0;
            t = t0;
        }
        sqrDist0 = fn_1_42CC(&seg->origin, tri, &s0, &t0);
        r0 = 0.0f;
        if (sqrDist0 < sqrDist) {
            sqrDist = sqrDist0;
            r = r0;
            s = s0;
            t = t0;
        }
        fn_1_60C(&point, &seg->origin, &seg->dir);
        sqrDist0 = fn_1_42CC(&point, tri, &s0, &t0);
        r0 = 1.0f;
        if (sqrDist0 < sqrDist) {
            sqrDist = sqrDist0;
            r = r0;
            s = s0;
            t = t0;
        }
    }
    if (pR) {
        *pR = r;
    }
    if (pS) {
        *pS = s;
    }
    if (pT) {
        *pT = t;
    }
    return sqrDist;
}

float fn_1_6308(M615_SEG *seg, M615_TRI *tri, float *pR, float *pS, float *pT)
{
    return sqrtf(fn_1_4C9C(seg, tri, pR, pS, pT));
}

/* Squared distance from a point to a segment */
float fn_1_643C(HuVecF *point, M615_SEG *seg)
{
    HuVecF diff;
    HuVecF temp;
    float t;
    float len;

    fn_1_644(&diff, point, &seg->origin);
    t = fn_1_5A4(&diff, &seg->dir);
    if (t <= 0.0f) {
        t = 0.0f;
    } else {
        len = fn_1_574(&seg->dir);
        if (t >= len) {
            t = 1.0f;
            fn_1_644(&diff, &diff, &seg->dir);
        } else {
            t /= len;
            fn_1_85C(&temp, &seg->dir, t);
            fn_1_644(&diff, &diff, &temp);
        }
    }
    return fn_1_574(&diff);
}

float fn_1_6534(HuVecF *point, M615_SEG *seg)
{
    return sqrtf(fn_1_643C(point, seg));
}

/* Squared distance from a point to an oriented box (Eberly) */
float fn_1_6718(HuVecF *point, M615_OBB *box, float *pX, float *pY, float *pZ)
{
    HuVecF diff;
    HuVecF closest;
    float sqrDist = 0.0f;
    float delta;

    fn_1_644(&diff, point, &box->center);
    fn_1_444(&closest, fn_1_5A4(&diff, &box->axis[0]), fn_1_5A4(&diff, &box->axis[1]), fn_1_5A4(&diff, &box->axis[2]));
    if (closest.x < -box->ext[0]) {
        delta = closest.x + box->ext[0];
        sqrDist += delta * delta;
        closest.x = -box->ext[0];
    } else if (closest.x > box->ext[0]) {
        delta = closest.x - box->ext[0];
        sqrDist += delta * delta;
        closest.x = box->ext[0];
    }
    if (closest.y < -box->ext[1]) {
        delta = closest.y + box->ext[1];
        sqrDist += delta * delta;
        closest.y = -box->ext[1];
    } else if (closest.y > box->ext[1]) {
        delta = closest.y - box->ext[1];
        sqrDist += delta * delta;
        closest.y = box->ext[1];
    }
    if (closest.z < -box->ext[2]) {
        delta = closest.z + box->ext[2];
        sqrDist += delta * delta;
        closest.z = -box->ext[2];
    } else if (closest.z > box->ext[2]) {
        delta = closest.z - box->ext[2];
        sqrDist += delta * delta;
        closest.z = box->ext[2];
    }
    if (pX) {
        *pX = closest.x;
    }
    if (pY) {
        *pY = closest.y;
    }
    if (pZ) {
        *pZ = closest.z;
    }
    return sqrDist;
}

float fn_1_6960(HuVecF *point, M615_OBB *box, float *pX, float *pY, float *pZ)
{
    return sqrtf(fn_1_6718(point, box, pX, pY, pZ));
}

/* A line leaving a box through the face pntP[i0] = ext[i0] (Eberly) */
void fn_1_6A94(s32 i0, s32 i1, s32 i2, HuVecF *pnt, HuVecF *dir, M615_OBB *box, HuVecF *pmE, float *pT, float *sqrDist)
{
    HuVecF ppEVec;
    float *ppE = &ppEVec.x;
    float *pntP = &pnt->x;
    float *dirP = &dir->x;
    float *pmEP = &pmE->x;
    float lenSqr;
    float inv;
    float tmp;
    float param;
    float t;
    float delta;

    ppE[i1] = pntP[i1] + box->ext[i1];
    ppE[i2] = pntP[i2] + box->ext[i2];
    if (dirP[i0] * ppE[i1] >= dirP[i1] * pmEP[i0]) {
        if (dirP[i0] * ppE[i2] >= dirP[i2] * pmEP[i0]) {
            if (pT) {
                pntP[i0] = box->ext[i0];
                inv = 1.0f / dirP[i0];
                pntP[i1] -= dirP[i1] * pmEP[i0] * inv;
                pntP[i2] -= dirP[i2] * pmEP[i0] * inv;
                *pT = -pmEP[i0] * inv;
            }
        } else {
            lenSqr = dirP[i0] * dirP[i0] + dirP[i2] * dirP[i2];
            tmp = lenSqr * ppE[i1] - dirP[i1] * (dirP[i0] * pmEP[i0] + dirP[i2] * ppE[i2]);
            if (tmp <= 2.0f * lenSqr * box->ext[i1]) {
                t = tmp / lenSqr;
                lenSqr += dirP[i1] * dirP[i1];
                tmp = ppE[i1] - t;
                delta = dirP[i0] * pmEP[i0] + dirP[i1] * tmp + dirP[i2] * ppE[i2];
                param = -delta / lenSqr;
                *sqrDist += pmEP[i0] * pmEP[i0] + tmp * tmp + ppE[i2] * ppE[i2] + delta * param;
                if (pT) {
                    *pT = param;
                    pntP[i0] = box->ext[i0];
                    pntP[i1] = t - box->ext[i1];
                    pntP[i2] = -box->ext[i2];
                }
            } else {
                lenSqr += dirP[i1] * dirP[i1];
                delta = dirP[i0] * pmEP[i0] + dirP[i1] * pmEP[i1] + dirP[i2] * ppE[i2];
                param = -delta / lenSqr;
                *sqrDist += pmEP[i0] * pmEP[i0] + pmEP[i1] * pmEP[i1] + ppE[i2] * ppE[i2] + delta * param;
                if (pT) {
                    *pT = param;
                    pntP[i0] = box->ext[i0];
                    pntP[i1] = box->ext[i1];
                    pntP[i2] = -box->ext[i2];
                }
            }
        }
    } else {
        if (dirP[i0] * ppE[i2] >= dirP[i2] * pmEP[i0]) {
            lenSqr = dirP[i0] * dirP[i0] + dirP[i1] * dirP[i1];
            tmp = lenSqr * ppE[i2] - dirP[i2] * (dirP[i0] * pmEP[i0] + dirP[i1] * ppE[i1]);
            if (tmp <= 2.0f * lenSqr * box->ext[i2]) {
                t = tmp / lenSqr;
                lenSqr += dirP[i2] * dirP[i2];
                tmp = ppE[i2] - t;
                delta = dirP[i0] * pmEP[i0] + dirP[i1] * ppE[i1] + dirP[i2] * tmp;
                param = -delta / lenSqr;
                *sqrDist += pmEP[i0] * pmEP[i0] + ppE[i1] * ppE[i1] + tmp * tmp + delta * param;
                if (pT) {
                    *pT = param;
                    pntP[i0] = box->ext[i0];
                    pntP[i1] = -box->ext[i1];
                    pntP[i2] = t - box->ext[i2];
                }
            } else {
                lenSqr += dirP[i2] * dirP[i2];
                delta = dirP[i0] * pmEP[i0] + dirP[i1] * ppE[i1] + dirP[i2] * pmEP[i2];
                param = -delta / lenSqr;
                *sqrDist += pmEP[i0] * pmEP[i0] + ppE[i1] * ppE[i1] + pmEP[i2] * pmEP[i2] + delta * param;
                if (pT) {
                    *pT = param;
                    pntP[i0] = box->ext[i0];
                    pntP[i1] = -box->ext[i1];
                    pntP[i2] = box->ext[i2];
                }
            }
        } else {
            lenSqr = dirP[i0] * dirP[i0] + dirP[i2] * dirP[i2];
            tmp = lenSqr * ppE[i1] - dirP[i1] * (dirP[i0] * pmEP[i0] + dirP[i2] * ppE[i2]);
            if (tmp >= 0.0f) {
                if (tmp <= 2.0f * lenSqr * box->ext[i1]) {
                    t = tmp / lenSqr;
                    lenSqr += dirP[i1] * dirP[i1];
                    tmp = ppE[i1] - t;
                    delta = dirP[i0] * pmEP[i0] + dirP[i1] * tmp + dirP[i2] * ppE[i2];
                    param = -delta / lenSqr;
                    *sqrDist += pmEP[i0] * pmEP[i0] + tmp * tmp + ppE[i2] * ppE[i2] + delta * param;
                    if (pT) {
                        *pT = param;
                        pntP[i0] = box->ext[i0];
                        pntP[i1] = t - box->ext[i1];
                        pntP[i2] = -box->ext[i2];
                    }
                } else {
                    lenSqr += dirP[i1] * dirP[i1];
                    delta = dirP[i0] * pmEP[i0] + dirP[i1] * pmEP[i1] + dirP[i2] * ppE[i2];
                    param = -delta / lenSqr;
                    *sqrDist += pmEP[i0] * pmEP[i0] + pmEP[i1] * pmEP[i1] + ppE[i2] * ppE[i2] + delta * param;
                    if (pT) {
                        *pT = param;
                        pntP[i0] = box->ext[i0];
                        pntP[i1] = box->ext[i1];
                        pntP[i2] = -box->ext[i2];
                    }
                }
                return;
            }
            lenSqr = dirP[i0] * dirP[i0] + dirP[i1] * dirP[i1];
            tmp = lenSqr * ppE[i2] - dirP[i2] * (dirP[i0] * pmEP[i0] + dirP[i1] * ppE[i1]);
            if (tmp >= 0.0f) {
                if (tmp <= 2.0f * lenSqr * box->ext[i2]) {
                    t = tmp / lenSqr;
                    lenSqr += dirP[i2] * dirP[i2];
                    tmp = ppE[i2] - t;
                    delta = dirP[i0] * pmEP[i0] + dirP[i1] * ppE[i1] + dirP[i2] * tmp;
                    param = -delta / lenSqr;
                    *sqrDist += pmEP[i0] * pmEP[i0] + ppE[i1] * ppE[i1] + tmp * tmp + delta * param;
                    if (pT) {
                        *pT = param;
                        pntP[i0] = box->ext[i0];
                        pntP[i1] = -box->ext[i1];
                        pntP[i2] = t - box->ext[i2];
                    }
                } else {
                    lenSqr += dirP[i2] * dirP[i2];
                    delta = dirP[i0] * pmEP[i0] + dirP[i1] * ppE[i1] + dirP[i2] * pmEP[i2];
                    param = -delta / lenSqr;
                    *sqrDist += pmEP[i0] * pmEP[i0] + ppE[i1] * ppE[i1] + pmEP[i2] * pmEP[i2] + delta * param;
                    if (pT) {
                        *pT = param;
                        pntP[i0] = box->ext[i0];
                        pntP[i1] = -box->ext[i1];
                        pntP[i2] = box->ext[i2];
                    }
                }
                return;
            }
            lenSqr += dirP[i2] * dirP[i2];
            delta = dirP[i0] * pmEP[i0] + dirP[i1] * ppE[i1] + dirP[i2] * ppE[i2];
            param = -delta / lenSqr;
            *sqrDist += pmEP[i0] * pmEP[i0] + ppE[i1] * ppE[i1] + ppE[i2] * ppE[i2] + delta * param;
            if (pT) {
                *pT = param;
                pntP[i0] = box->ext[i0];
                pntP[i1] = -box->ext[i1];
                pntP[i2] = -box->ext[i2];
            }
        }
    }
}

/* All three direction components positive */
void fn_1_78B8(HuVecF *pnt, HuVecF *dir, M615_OBB *box, float *pT, float *sqrDist)
{
    HuVecF pmE;
    float prod0;
    float prod1;
    float prod2;
    float prod3;
    float prod4;
    float prod5;

    pmE.x = pnt->x - box->ext[0];
    pmE.y = pnt->y - box->ext[1];
    pmE.z = pnt->z - box->ext[2];
    prod0 = dir->x * pmE.y;
    prod1 = dir->y * pmE.x;
    if (prod1 >= prod0) {
        prod2 = dir->z * pmE.x;
        prod3 = dir->x * pmE.z;
        if (prod2 >= prod3) {
            fn_1_6A94(0, 1, 2, pnt, dir, box, &pmE, pT, sqrDist);
        } else {
            fn_1_6A94(2, 0, 1, pnt, dir, box, &pmE, pT, sqrDist);
        }
    } else {
        prod4 = dir->z * pmE.y;
        prod5 = dir->y * pmE.z;
        if (prod4 >= prod5) {
            fn_1_6A94(1, 2, 0, pnt, dir, box, &pmE, pT, sqrDist);
        } else {
            fn_1_6A94(2, 0, 1, pnt, dir, box, &pmE, pT, sqrDist);
        }
    }
}

/* dirP[i2] is zero, the others positive */
void fn_1_7AA0(s32 i0, s32 i1, s32 i2, HuVecF *pnt, HuVecF *dir, M615_OBB *box, float *pT, float *sqrDist)
{
    float *pntP = &pnt->x;
    float *dirP = &dir->x;
    float delta;
    float invLenSqr;
    float inv;
    float pmE0;
    float pmE1;
    float prod0;
    float prod1;
    float ppE1;
    float ppE0;

    pmE0 = pntP[i0] - box->ext[i0];
    pmE1 = pntP[i1] - box->ext[i1];
    prod0 = dirP[i1] * pmE0;
    prod1 = dirP[i0] * pmE1;
    if (prod0 >= prod1) {
        pntP[i0] = box->ext[i0];
        ppE1 = pntP[i1] + box->ext[i1];
        delta = prod0 - dirP[i0] * ppE1;
        if (delta >= 0.0f) {
            invLenSqr = 1.0f / (dirP[i0] * dirP[i0] + dirP[i1] * dirP[i1]);
            *sqrDist += delta * delta * invLenSqr;
            if (pT) {
                pntP[i1] = -box->ext[i1];
                *pT = -(dirP[i0] * pmE0 + dirP[i1] * ppE1) * invLenSqr;
            }
        } else if (pT) {
            inv = 1.0f / dirP[i0];
            pntP[i1] -= prod0 * inv;
            *pT = -pmE0 * inv;
        }
    } else {
        pntP[i1] = box->ext[i1];
        ppE0 = pntP[i0] + box->ext[i0];
        delta = prod1 - dirP[i1] * ppE0;
        if (delta >= 0.0f) {
            invLenSqr = 1.0f / (dirP[i0] * dirP[i0] + dirP[i1] * dirP[i1]);
            *sqrDist += delta * delta * invLenSqr;
            if (pT) {
                pntP[i0] = -box->ext[i0];
                *pT = -(dirP[i0] * ppE0 + dirP[i1] * pmE1) * invLenSqr;
            }
        } else if (pT) {
            inv = 1.0f / dirP[i1];
            pntP[i0] -= prod1 * inv;
            *pT = -pmE1 * inv;
        }
    }
    if (pntP[i2] < -box->ext[i2]) {
        delta = pntP[i2] + box->ext[i2];
        *sqrDist += delta * delta;
        pntP[i2] = -box->ext[i2];
    } else if (pntP[i2] > box->ext[i2]) {
        delta = pntP[i2] - box->ext[i2];
        *sqrDist += delta * delta;
        pntP[i2] = box->ext[i2];
    }
}

/* Only dirP[i0] is positive. Retail stores the lower clamp of pntP[i2] into pntP[i1]. */
void fn_1_7EC8(s32 i0, s32 i1, s32 i2, HuVecF *pnt, HuVecF *dir, M615_OBB *box, float *pT, float *sqrDist)
{
    float *pntP = &pnt->x;
    float *dirP = &dir->x;
    float delta;

    if (pT) {
        *pT = (box->ext[i0] - pntP[i0]) / dirP[i0];
    }
    pntP[i0] = box->ext[i0];
    if (pntP[i1] < -box->ext[i1]) {
        delta = pntP[i1] + box->ext[i1];
        *sqrDist += delta * delta;
        pntP[i1] = -box->ext[i1];
    } else if (pntP[i1] > box->ext[i1]) {
        delta = pntP[i1] - box->ext[i1];
        *sqrDist += delta * delta;
        pntP[i1] = box->ext[i1];
    }
    if (pntP[i2] < -box->ext[i2]) {
        delta = pntP[i2] + box->ext[i2];
        *sqrDist += delta * delta;
        pntP[i1] = -box->ext[i2];
    } else if (pntP[i2] > box->ext[i2]) {
        delta = pntP[i2] - box->ext[i2];
        *sqrDist += delta * delta;
        pntP[i2] = box->ext[i2];
    }
}

/* The direction is zero */
void fn_1_80B8(HuVecF *pnt, M615_OBB *box, float *sqrDist)
{
    float delta;

    if (pnt->x < -box->ext[0]) {
        delta = pnt->x + box->ext[0];
        *sqrDist += delta * delta;
        pnt->x = -box->ext[0];
    } else if (pnt->x > box->ext[0]) {
        delta = pnt->x - box->ext[0];
        *sqrDist += delta * delta;
        pnt->x = box->ext[0];
    }
    if (pnt->y < -box->ext[1]) {
        delta = pnt->y + box->ext[1];
        *sqrDist += delta * delta;
        pnt->y = -box->ext[1];
    } else if (pnt->y > box->ext[1]) {
        delta = pnt->y - box->ext[1];
        *sqrDist += delta * delta;
        pnt->y = box->ext[1];
    }
    if (pnt->z < -box->ext[2]) {
        delta = pnt->z + box->ext[2];
        *sqrDist += delta * delta;
        pnt->z = -box->ext[2];
    } else if (pnt->z > box->ext[2]) {
        delta = pnt->z - box->ext[2];
        *sqrDist += delta * delta;
        pnt->z = box->ext[2];
    }
}

/* Squared distance from a line to an oriented box (Eberly) */
float fn_1_8230(M615_SEG *line, M615_OBB *box, float *pT, float *pX, float *pY, float *pZ)
{
    HuVecF diff;
    HuVecF pnt;
    HuVecF dir;
    s32 reflect[3];
    float *pntP;
    float *dirP;
    float sqrDist;
    s32 i;

    fn_1_644(&diff, &line->origin, &box->center);
    pnt.x = fn_1_5A4(&diff, &box->axis[0]);
    pnt.y = fn_1_5A4(&diff, &box->axis[1]);
    pnt.z = fn_1_5A4(&diff, &box->axis[2]);
    dir.x = fn_1_5A4(&line->dir, &box->axis[0]);
    dir.y = fn_1_5A4(&line->dir, &box->axis[1]);
    dir.z = fn_1_5A4(&line->dir, &box->axis[2]);
    dirP = &dir.x;
    pntP = &pnt.x;
    for (i = 0; i < 3; i++) {
        if (dirP[i] < 0.0f) {
            pntP[i] = -pntP[i];
            dirP[i] = -dirP[i];
            reflect[i] = TRUE;
        } else {
            reflect[i] = FALSE;
        }
    }
    sqrDist = 0.0f;
    if (dir.x > 0.0f) {
        if (dir.y > 0.0f) {
            if (dir.z > 0.0f) {
                fn_1_78B8(&pnt, &dir, box, pT, &sqrDist);
            } else {
                fn_1_7AA0(0, 1, 2, &pnt, &dir, box, pT, &sqrDist);
            }
        } else {
            if (dir.z > 0.0f) {
                fn_1_7AA0(0, 2, 1, &pnt, &dir, box, pT, &sqrDist);
            } else {
                fn_1_7EC8(0, 1, 2, &pnt, &dir, box, pT, &sqrDist);
            }
        }
    } else {
        if (dir.y > 0.0f) {
            if (dir.z > 0.0f) {
                fn_1_7AA0(1, 2, 0, &pnt, &dir, box, pT, &sqrDist);
            } else {
                fn_1_7EC8(1, 0, 2, &pnt, &dir, box, pT, &sqrDist);
            }
        } else {
            if (dir.z > 0.0f) {
                fn_1_7EC8(2, 0, 1, &pnt, &dir, box, pT, &sqrDist);
            } else {
                fn_1_80B8(&pnt, box, &sqrDist);
                if (pT) {
                    *pT = 0.0f;
                }
            }
        }
    }
    for (i = 0; i < 3; i++) {
        if (reflect[i]) {
            pntP[i] = -pntP[i];
        }
    }
    if (pX) {
        *pX = pnt.x;
    }
    if (pY) {
        *pY = pnt.y;
    }
    if (pZ) {
        *pZ = pnt.z;
    }
    return sqrDist;
}

float fn_1_8BCC(M615_SEG *line, M615_OBB *box, float *pT, float *pX, float *pY, float *pZ)
{
    return sqrtf(fn_1_8230(line, box, pT, pX, pY, pZ));
}

/* Squared distance from a segment to an oriented box */
float fn_1_8D08(M615_SEG *seg, M615_OBB *box, float *pT, float *pX, float *pY, float *pZ)
{
    M615_SEG line;
    HuVecF end;
    float t;
    float x;
    float y;
    float z;
    float sqrDist;

    line.origin = seg->origin;
    line.dir = seg->dir;
    sqrDist = fn_1_8230(&line, box, &t, &x, &y, &z);
    if (t >= 0.0f) {
        if (t <= 1.0f) {
            if (pT) {
                *pT = t;
            }
            if (pX) {
                *pX = x;
            }
            if (pY) {
                *pY = y;
            }
            if (pZ) {
                *pZ = z;
            }
            return sqrDist;
        } else {
            fn_1_60C(&end, &seg->origin, &seg->dir);
            sqrDist = fn_1_6718(&end, box, pX, pY, pZ);
            if (pT) {
                *pT = 1.0f;
            }
            return sqrDist;
        }
    } else {
        sqrDist = fn_1_6718(&seg->origin, box, pX, pY, pZ);
        if (pT) {
            *pT = 0.0f;
        }
        return sqrDist;
    }
}

float fn_1_8EB0(M615_SEG *seg, M615_OBB *box, float *pT, float *pX, float *pY, float *pZ)
{
    return sqrtf(fn_1_8D08(seg, box, pT, pX, pY, pZ));
}
