/* Retail keeps include/math.h out of this file: its .rodata has no sqrtf statics, and the
   0.5 and 3.0 of sqrtf are pooled with the file's own constants (.rodata 0x48). */
#define _MATH_H
#include "REL/m645DLL/m645.h"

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

void fn_1_708(M645_BOX *box, M645_CAPSULE *capsule)
{
    HuVecF pts[2];

    pts[0] = capsule->seg.origin;
    fn_1_480(&pts[1], &capsule->seg.origin, &capsule->seg.dir);
    box->min.x = (pts[0].x < pts[1].x ? pts[0].x : pts[1].x) - capsule->radius;
    box->max.x = capsule->radius + (pts[0].x >= pts[1].x ? pts[0].x : pts[1].x);
    box->min.y = (pts[0].y < pts[1].y ? pts[0].y : pts[1].y) - capsule->radius;
    box->max.y = capsule->radius + (pts[0].y >= pts[1].y ? pts[0].y : pts[1].y);
    box->min.z = (pts[0].z < pts[1].z ? pts[0].z : pts[1].z) - capsule->radius;
    box->max.z = capsule->radius + (pts[0].z >= pts[1].z ? pts[0].z : pts[1].z);
}

void fn_1_8C0(M645_BOX *box, M645_RECT *rect)
{
    HuVecF pts[4];
    s32 i;

    pts[0] = rect->origin;
    fn_1_480(&pts[1], &rect->origin, &rect->edge0);
    fn_1_480(&pts[2], &rect->origin, &rect->edge1);
    fn_1_480(&pts[3], &pts[1], &rect->edge1);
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

void fn_1_B34(M645_BOX *box, M645_SPHERE *sphere)
{
    box->min = sphere->pos;
    box->min.x -= sphere->radius;
    box->min.y -= sphere->radius;
    box->min.z -= sphere->radius;
    box->max = sphere->pos;
    box->max.x += sphere->radius;
    box->max.y += sphere->radius;
    box->max.z += sphere->radius;
}

BOOL fn_1_BC8(M645_BOX *a, M645_BOX *b)
{
    if (a->min.z < b->max.z && a->max.z > b->min.z && a->min.x < b->max.x && a->max.x > b->min.x && a->min.y < b->max.y
        && a->max.y > b->min.y) {
        return TRUE;
    }
    return FALSE;
}

/* Squared distance from a point to a rectangle (Eberly) */
float fn_1_C38(HuVecF *point, M645_RECT *rect, float *pS, float *pT)
{
    HuVecF diff;
    float a00;
    float a11;
    float b0;
    float b1;
    float s;
    float t;
    float sqrDist;

    fn_1_4B8(&diff, &rect->origin, point);
    a00 = fn_1_3E8(&rect->edge0);
    a11 = fn_1_3E8(&rect->edge1);
    b0 = fn_1_418(&diff, &rect->edge0);
    b1 = fn_1_418(&diff, &rect->edge1);
    s = -b0;
    t = -b1;
    sqrDist = fn_1_3E8(&diff);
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

float fn_1_E40(HuVecF *point, M645_RECT *rect, float *pS, float *pT)
{
    return sqrtf(fn_1_C38(point, rect, pS, pT));
}

float fn_1_F6C(M645_SPHERE *sphere, M645_RECT *rect, float *pS, float *pT)
{
    float dist = fn_1_C38(&sphere->pos, rect, pS, pT);

    dist -= sphere->radius * sphere->radius;
    if (dist < 0.0f) {
        dist = 0.0f;
    }
    return dist;
}

float fn_1_FFC(M645_SPHERE *sphere, M645_RECT *rect, float *pS, float *pT)
{
    return sqrtf(fn_1_F6C(sphere, rect, pS, pT));
}

/* Squared distance between two segments (Eberly) */
float fn_1_1174(M645_SEG *seg0, M645_SEG *seg1, float *pS, float *pT)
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

    fn_1_4B8(&diff, &seg0->origin, &seg1->origin);
    a00 = fn_1_3E8(&seg0->dir);
    a01 = -fn_1_418(&seg0->dir, &seg1->dir);
    a11 = fn_1_3E8(&seg1->dir);
    b0 = fn_1_418(&diff, &seg0->dir);
    c = fn_1_3E8(&diff);
    det = fabsf(a00 * a11 - a01 * a01);
    if (det >= 1.1920929e-7f) {
        b1 = -fn_1_418(&diff, &seg1->dir);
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
                b1 = -fn_1_418(&diff, &seg1->dir);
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
                b1 = -fn_1_418(&diff, &seg1->dir);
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

float fn_1_1D70(M645_SEG *seg0, M645_SEG *seg1, float *pS, float *pT)
{
    return sqrtf(fn_1_1174(seg0, seg1, pS, pT));
}

/* Squared distance from a point to a segment */
float fn_1_1E9C(HuVecF *point, M645_SEG *seg)
{
    HuVecF diff;
    HuVecF temp;
    float t;
    float len;

    fn_1_4B8(&diff, point, &seg->origin);
    t = fn_1_418(&diff, &seg->dir);
    if (t <= 0.0f) {
        t = 0.0f;
    } else {
        len = fn_1_3E8(&seg->dir);
        if (t >= len) {
            t = 1.0f;
            fn_1_4B8(&diff, &diff, &seg->dir);
        } else {
            t /= len;
            fn_1_6D0(&temp, &seg->dir, t);
            fn_1_4B8(&diff, &diff, &temp);
        }
    }
    return fn_1_3E8(&diff);
}

float fn_1_1F94(HuVecF *point, M645_SEG *seg)
{
    return sqrtf(fn_1_1E9C(point, seg));
}

float fn_1_2178(M645_SPHERE *sphere, const M645_SEG *seg)
{
    float dist = fn_1_1E9C(&sphere->pos, (M645_SEG *)seg);

    dist -= sphere->radius * sphere->radius;
    if (dist < 0.0f) {
        dist = 0.0f;
    }
    return dist;
}

float fn_1_22D4(M645_SPHERE *sphere, M645_SEG *seg)
{
    return sqrtf(fn_1_2178(sphere, seg));
}

float fn_1_2518(M645_SPHERE *a, M645_SPHERE *b)
{
    HuVecF diff;
    float dist;

    fn_1_4B8(&diff, &a->pos, &b->pos);
    dist = fn_1_3E8(&diff);
    dist -= a->radius * a->radius + b->radius * b->radius;
    if (dist < 0.0f) {
        dist = 0.0f;
    }
    return dist;
}

float fn_1_25BC(M645_SPHERE *a, M645_SPHERE *b)
{
    return sqrtf(fn_1_2518(a, b));
}

float fn_1_2748(M645_CAPSULE *a, M645_CAPSULE *b)
{
    float dist = fn_1_1174(&a->seg, &b->seg, NULL, NULL);

    dist -= a->radius * a->radius + b->radius * b->radius;
    if (dist < 0.0f) {
        dist = 0.0f;
    }
    return dist;
}

float fn_1_27E8(M645_CAPSULE *a, M645_CAPSULE *b)
{
    return sqrtf(fn_1_2748(a, b));
}
