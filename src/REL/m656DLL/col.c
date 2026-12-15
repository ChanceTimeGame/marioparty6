/* Retail keeps include/math.h out of this file: its .rodata has no sqrtf statics, and the
   0.5 and 3.0 of sqrtf are pooled with the file's own constants (.rodata 0x70). */
#define _MATH_H
#include "REL/m656DLL/m656.h"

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

void fn_1_2310(M656_BOX *box, M656_CAPSULE *capsule)
{
    HuVecF pts[2];

    pts[0] = capsule->seg.origin;
    fn_1_4A8(&pts[1], &capsule->seg.origin, &capsule->seg.dir);
    box->min.x = (pts[0].x < pts[1].x ? pts[0].x : pts[1].x) - capsule->radius;
    box->max.x = capsule->radius + (pts[0].x >= pts[1].x ? pts[0].x : pts[1].x);
    box->min.y = (pts[0].y < pts[1].y ? pts[0].y : pts[1].y) - capsule->radius;
    box->max.y = capsule->radius + (pts[0].y >= pts[1].y ? pts[0].y : pts[1].y);
    box->min.z = (pts[0].z < pts[1].z ? pts[0].z : pts[1].z) - capsule->radius;
    box->max.z = capsule->radius + (pts[0].z >= pts[1].z ? pts[0].z : pts[1].z);
}

void fn_1_24C8(M656_BOX *box, M656_SPHERE *sphere)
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

void fn_1_255C(M656_BOX *box, M656_TRI *tri)
{
    HuVecF pts[3];
    s32 i;

    pts[0] = tri->origin;
    fn_1_4A8(&pts[1], &tri->origin, &tri->edge0);
    fn_1_4A8(&pts[2], &tri->origin, &tri->edge1);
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

BOOL fn_1_27C0(M656_BOX *a, M656_BOX *b)
{
    if (a->min.z < b->max.z && a->max.z > b->min.z && a->min.x < b->max.x && a->max.x > b->min.x && a->min.y < b->max.y
        && a->max.y > b->min.y) {
        return TRUE;
    }
    return FALSE;
}

/* Retail passes the addresses of velA and velB (the pointer variables), not the vectors:
   relVel is computed from the stack. Nothing in the REL calls this function. */
BOOL fn_1_2830(M656_SPHERE *a, HuVecF *velA, M656_SPHERE *b, HuVecF *velB, float maxT, float *t, HuVecF *hitPos)
{
    HuVecF relVel;
    HuVecF relPos;
    HuVecF temp;
    float pv;
    float vv;
    float pp;
    float rsum;
    float rr;
    float dd;
    float disc;

    fn_1_4E0(&relVel, (HuVecF *)&velB, (HuVecF *)&velA);
    vv = fn_1_410(&relVel);
    fn_1_4E0(&relPos, &b->pos, &a->pos);
    pp = fn_1_410(&relPos);
    rsum = a->radius + b->radius;
    rr = rsum * rsum;
    if (vv > 0.0f && (pv = fn_1_440(&relPos, &relVel)) <= 0.0f) {
        if (-maxT * vv <= pv || pp + maxT * (2.0f * pv + maxT * vv) <= rr) {
            dd = pp - rr;
            disc = pv * pv - vv * dd;
            if (disc >= 0.0f) {
                if (dd <= 0.0f) {
                    *t = 0.0f;
                    fn_1_4A8(hitPos, &a->pos, &b->pos);
                    fn_1_6F8(hitPos, hitPos, 0.5f);
                } else {
                    *t = -(pv + sqrtf(disc)) / vv;
                    if (*t < 0.0f) {
                        *t = 0.0f;
                    } else if (*t > maxT) {
                        *t = maxT;
                    }
                    fn_1_6F8(&temp, &relVel, *t);
                    fn_1_4A8(&temp, &temp, &relPos);
                }
                return TRUE;
            }
        }
        return FALSE;
    }
    if (pp <= rr) {
        *t = 0.0f;
        fn_1_4A8(hitPos, &a->pos, &b->pos);
        fn_1_6F8(hitPos, hitPos, 0.5f);
        return TRUE;
    }
    return FALSE;
}

float fn_1_2BE8(M656_SPHERE *a, M656_SPHERE *b)
{
    HuVecF diff;
    float dist;

    fn_1_4E0(&diff, &a->pos, &b->pos);
    dist = fn_1_410(&diff);
    dist -= a->radius * a->radius + b->radius * b->radius;
    if (dist < 0.0f) {
        dist = 0.0f;
    }
    return dist;
}

float fn_1_2C8C(M656_SPHERE *a, M656_SPHERE *b)
{
    return sqrtf(fn_1_2BE8(a, b));
}

/* Squared distance from a point to a triangle (Eberly) */
float fn_1_2E18(HuVecF *point, M656_TRI *tri, float *pS, float *pT)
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

    fn_1_4E0(&diff, &tri->origin, point);
    a00 = fn_1_410(&tri->edge0);
    a01 = fn_1_440(&tri->edge0, &tri->edge1);
    a11 = fn_1_410(&tri->edge1);
    b0 = fn_1_440(&diff, &tri->edge0);
    b1 = fn_1_440(&diff, &tri->edge1);
    c = fn_1_410(&diff);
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

float fn_1_36BC(HuVecF *point, M656_TRI *tri, float *pS, float *pT)
{
    return sqrtf(fn_1_2E18(point, tri, pS, pT));
}

/* Squared distance between two segments (Eberly) */
float fn_1_37E8(M656_SEG *seg0, M656_SEG *seg1, float *pS, float *pT)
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

    fn_1_4E0(&diff, &seg0->origin, &seg1->origin);
    a00 = fn_1_410(&seg0->dir);
    a01 = -fn_1_440(&seg0->dir, &seg1->dir);
    a11 = fn_1_410(&seg1->dir);
    b0 = fn_1_440(&diff, &seg0->dir);
    c = fn_1_410(&diff);
    det = fabsf(a00 * a11 - a01 * a01);
    if (det >= 1.1920929e-7f) {
        b1 = -fn_1_440(&diff, &seg1->dir);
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
                b1 = -fn_1_440(&diff, &seg1->dir);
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
                b1 = -fn_1_440(&diff, &seg1->dir);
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

float fn_1_43E4(M656_SEG *seg0, M656_SEG *seg1, float *pS, float *pT)
{
    return sqrtf(fn_1_37E8(seg0, seg1, pS, pT));
}

/* Squared distance from a point to a segment */
float fn_1_4510(HuVecF *point, M656_SEG *seg)
{
    HuVecF diff;
    HuVecF temp;
    float t;
    float len;

    fn_1_4E0(&diff, point, &seg->origin);
    t = fn_1_440(&diff, &seg->dir);
    if (t <= 0.0f) {
        t = 0.0f;
    } else {
        len = fn_1_410(&seg->dir);
        if (t >= len) {
            t = 1.0f;
            fn_1_4E0(&diff, &diff, &seg->dir);
        } else {
            t /= len;
            fn_1_6F8(&temp, &seg->dir, t);
            fn_1_4E0(&diff, &diff, &temp);
        }
    }
    return fn_1_410(&diff);
}

float fn_1_4608(HuVecF *point, M656_SEG *seg)
{
    return sqrtf(fn_1_4510(point, seg));
}

float fn_1_47EC(M656_SPHERE *sphere, M656_SEG *seg)
{
    float dist = fn_1_4510(&sphere->pos, seg);

    dist -= sphere->radius * sphere->radius;
    if (dist < 0.0f) {
        dist = 0.0f;
    }
    return dist;
}

float fn_1_4948(M656_SPHERE *sphere, M656_SEG *seg)
{
    return sqrtf(fn_1_47EC(sphere, seg));
}

float fn_1_4B8C(M656_SPHERE *sphere, M656_CAPSULE *capsule)
{
    float dist = fn_1_4510(&sphere->pos, &capsule->seg);

    dist -= sphere->radius * sphere->radius + capsule->radius * capsule->radius;
    if (dist < 0.0f) {
        dist = 0.0f;
    }
    return dist;
}

float fn_1_4CF8(M656_SPHERE *sphere, M656_CAPSULE *capsule)
{
    return sqrtf(fn_1_4B8C(sphere, capsule));
}
