/* geom.cpp -- collision tests of flat shapes. The file name is ours: retail has no Id string here. */
#include "REL/m610DLL/geom.h"

static bool IsInQuad(const CQuad &quad, const CVector2 &p);
static bool IsInTriangle(const CVector2 &a, const CVector2 &b, const CVector2 &c, const CVector2 &p);
static bool IsCross(const CVector2 &a, const CVector2 &b, const CVector2 &c, const CVector2 &d);
static bool IsInSegment(const CVector2 &a, const CVector2 &b, const CVector2 &p);
static int GetCrossPoint(const CVector2 &a, const CVector2 &b, const CVector2 &c, const CVector2 &d, CVector2 &out);
static void GetLine(const CVector2 &p, const CVector2 &q, float &a, float &b, float &c);

bool HitCheckQuad(const CQuad &a, const CQuad &b)
{
    for (int i = 0; i < 4; i++) {
        if (IsInQuad(a, b[i])) {
            return true;
        }
        if (IsInQuad(b, a[i])) {
            return true;
        }
    }
    for (int i = 0; i < 4; i++) {
        const CVector2 &a0 = a[i];
        const CVector2 &a1 = a[(i + 1) % 4u];
        for (int j = 0; j < 4; j++) {
            const CVector2 &b0 = b[j];
            const CVector2 &b1 = b[(j + 1) % 4u];
            if (IsCross(a0, a1, b0, b1)) {
                return true;
            }
        }
    }
    return false;
}

static bool IsInQuad(const CQuad &quad, const CVector2 &p)
{
    if (IsInTriangle(quad[0], quad[1], quad[2], p)) {
        return true;
    }
    if (IsInTriangle(quad[0], quad[2], quad[3], p)) {
        return true;
    }
    return false;
}

static inline float Cross(const CVector2 &a, const CVector2 &b)
{
    return a.y * b.x - a.x * b.y;
}

static bool IsInTriangle(const CVector2 &a, const CVector2 &b, const CVector2 &c, const CVector2 &p)
{
    CVector2 ab, bc, ca;
    CVector2 ap, bp, cp;

    ab.x = b.x - a.x;
    ab.y = b.y - a.y;
    bc.x = c.x - b.x;
    bc.y = c.y - b.y;
    ca.x = a.x - c.x;
    ca.y = a.y - c.y;
    ap.x = p.x - a.x;
    ap.y = p.y - a.y;
    bp.x = p.x - b.x;
    bp.y = p.y - b.y;
    cp.x = p.x - c.x;
    cp.y = p.y - c.y;
    float abp = Cross(ab, bp);
    float bcp = Cross(bc, cp);
    float cap = Cross(ca, ap);
    return abp * bcp >= 0.0f && bcp * cap >= 0.0f && cap * abp >= 0.0f;
}

/* whether a line from a to b and one from c to d meet */
static bool IsCross(const CVector2 &a, const CVector2 &b, const CVector2 &c, const CVector2 &d)
{
    CVector2 p;
    if (GetCrossPoint(a, b, c, d, p) != 0) {
        return false;
    }
    return IsInSegment(a, b, p) && IsInSegment(c, d, p);
}

/* p is on the line through a and b */
static bool IsInSegment(const CVector2 &a, const CVector2 &b, const CVector2 &p)
{
    float px;
    float py;
    float dot;
    float dx = b.x - a.x;
    float dy = b.y - a.y;

    px = p.x - a.x;
    py = p.y - a.y;
    dot = dx * px + dy * py;
    if (dot < 0.0f) {
        return false;
    }
    px = p.x - b.x;
    py = p.y - b.y;
    dot = dx * px + dy * py;
    if (dot > 0.0f) {
        return false;
    }
    return true;
}

/* returns -1 when the lines are parallel */
static int GetCrossPoint(const CVector2 &a, const CVector2 &b, const CVector2 &c, const CVector2 &d, CVector2 &out)
{
    float a1, b1, c1;
    float a2, b2, c2;

    GetLine(a, b, a1, b1, c1);
    GetLine(c, d, a2, b2, c2);
    float det = a1 * b2 - b1 * a2;
    if (0.0f == det) {
        return -1;
    }
    float inv = 1.0f / det;
    a1 *= inv;
    b1 *= inv;
    a2 *= inv;
    b2 *= inv;
    out.x = b2 * c1 + -b1 * c2;
    out.y = -a2 * c1 + a1 * c2;
    return 0;
}

/* the line through p and q: a * x + b * y = c, where a or b is -1 */
static void GetLine(const CVector2 &p, const CVector2 &q, float &a, float &b, float &c)
{
    float dx = q.x - p.x;
    if (0.0f == dx) {
        a = -1.0f;
        b = 0.0f;
        c = -p.x;
        return;
    }
    float dy = q.y - p.y;
    if (0.0f == dy) {
        a = 0.0f;
        b = -1.0f;
        c = -p.y;
        return;
    }
    float absX;
    float absY;
    if (dx < 0.0f) {
        absX = -dx;
    } else {
        absX = dx;
    }
    if (dy < 0.0f) {
        absY = -dy;
    } else {
        absY = dy;
    }
    if (absX > absY) {
        a = -1.0f;
        b = dx / dy;
        c = b * p.y - p.x;
    } else {
        a = dy / dx;
        b = -1.0f;
        c = a * p.x - p.y;
    }
}
