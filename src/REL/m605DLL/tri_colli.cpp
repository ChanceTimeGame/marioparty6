/* tri_colli.cpp -- collision with the triangles of an octree's leaf. The assert sits on line 421. */
#include "REL/m605DLL/tri_colli.h"
#include "REL/m605DLL/assert.h"
#include <set>
#include <algorithm>

static const char rcsid[] = "$Id: tri_colli.cpp,v 1.22 2004/09/09 12:24:38 saf Exp $";

typedef std::set<const Vec *> VtxSet;

static bool CompareHit(const CTriHit &a, const CTriHit &b);
static bool CheckFace(const CTriIterator &tri, const CPlane &plane, float radius, const Vec *from, const Vec *dir,
    std::vector<CTriHit> *hit);
static void CheckVtx(const CTriIterator &tri, float radius, const Vec *pos, std::vector<CTriHit> *hit, VtxSet *done);
static void CheckEdge(const CTriIterator &tri, float radius, const Vec *pos, std::vector<CTriHit> *hit);
static bool NearestOnEdge(const Vec *a, const Vec *b, const Vec *pos, Vec *out);
static double NearestOnLine(const Vec *a, const Vec *b, const Vec *pos, Vec *out);

static CVec s_sortPos;

inline float Length(const Vec *v)
{
    return PSVECMag(v);
}

inline float Dot(const Vec *a, const Vec *b)
{
    return PSVECDotProduct(a, b);
}

inline double DotD(const Vec *a, const Vec *b)
{
    return (double)a->x * b->x + (double)a->y * b->y + (double)a->z * b->z;
}

inline Vec *Scale(const Vec *v, Vec *out, float scale)
{
    PSVECScale(v, out, scale);
    return out;
}

inline Vec *Add(const Vec *a, const Vec *b, Vec *out)
{
    PSVECAdd(a, b, out);
    return out;
}

inline Vec *Sub(const Vec *a, const Vec *b, Vec *out)
{
    PSVECSubtract(a, b, out);
    return out;
}

inline float PlaneDist(const CPlane &plane, const Vec *pos)
{
    return Dot(&plane.m_normal, pos) + plane.m_d;
}

/* when a ray meets a plane, -1 if never */
inline float PlaneTime(const CPlane &plane, const Vec *from, const Vec *dir)
{
    float d = Dot(&plane.m_normal, dir);
    if (0.0f == d) {
        return -1.0f;
    }
    return -(PlaneDist(plane, from) / d);
}

/* the point of a plane nearest to pos */
inline void Project(const CPlane &plane, const Vec *pos, Vec *out)
{
    Vec ofs;
    float dist = PlaneDist(plane, pos);
    PSVECScale(&plane.m_normal, &ofs, -dist);
    PSVECAdd(pos, &ofs, out);
}

void CTriColli::setMan(COctTreeMan *man)
{
    m_man = man;
}

inline float EdgeSide(const Vec *a, const Vec *b, const Vec *normal, Vec *cross)
{
    PSVECCrossProduct(a, b, cross);
    return PSVECDotProduct(cross, normal);
}

bool InTriangle(const Vec *a, const Vec *b, const Vec *c, const Vec *pos, const Vec *normal)
{
    Vec da;
    Vec db;
    Vec dc;
    Vec cross;
    PSVECSubtract(a, pos, &da);
    PSVECSubtract(b, pos, &db);
    PSVECSubtract(c, pos, &dc);
    return EdgeSide(&da, &db, normal, &cross) >= 0.0f && EdgeSide(&db, &dc, normal, &cross) >= 0.0f
        && EdgeSide(&dc, &da, normal, &cross) >= 0.0f;
}

/* the triangle moved out along its normal */
bool InTriangle(const CTriIterator &tri, const Vec *pos, const Vec *normal, float radius)
{
    Vec a;
    Vec b;
    Vec c;
    Vec ofs;
    PSVECScale(normal, &ofs, radius);
    Add(tri.vtx(0), &ofs, &a);
    Add(tri.vtx(1), &ofs, &b);
    Add(tri.vtx(2), &ofs, &c);
    return InTriangle(&a, &b, &c, pos, normal);
}

/* the first triangle on the way from one point to the other, and beyond */
bool CTriColli::check(const Vec *from, const Vec *to)
{
    PSVECSubtract(to, from, &m_dir);
    m_from = *from;
    OctNode *node = FindLeaf(m_man->node(), *from);
    if (!node) {
        return false;
    }
    m_man->addDebug(node);
    return checkNode(node);
}

bool CTriColli::checkNode(OctNode *node)
{
    bool hit = false;
    CTriIterator tri(m_man, node);
    while (tri.next()) {
        CPlane plane;
        plane.set(tri.vtx(0), tri.vtx(1), tri.vtx(2));
        float time = PlaneTime(plane, &m_from, &m_dir);
        if (time < 0.0f) {
            continue;
        }
        if (hit && time >= m_time) {
            continue;
        }
        Vec pos;
        Add(&m_from, Scale(&m_dir, &pos, time), &pos);
        if (InTriangle(tri.vtx(0), tri.vtx(1), tri.vtx(2), &pos, &plane.m_normal)) {
            hit = true;
            m_time = time;
            m_plane = plane;
            m_attr = tri.m_attr;
        }
    }
    return hit;
}

bool CTriColli::check(Vec *out, const Vec *from, const Vec *to)
{
    if (!check(from, to)) {
        return false;
    }
    Add(&m_from, Scale(&m_dir, out, m_time), out);
    return m_time <= 1.0f;
}

/* lists the planes a sphere touches on its way, the deepest first */
void CTriColli::checkSphere(const Vec *from, const Vec *to, float radius, std::vector<CTriHit> *hit)
{
    PSVECSubtract(to, from, &m_dir);
    m_from = *from;
    OctNode *node = FindLeaf(m_man->node(), *from);
    if (node) {
        m_man->addDebug(node);
        VtxSet done;
        CTriIterator tri(m_man, node);
        while (tri.next()) {
            CPlane plane;
            plane.set(tri.vtx(0), tri.vtx(1), tri.vtx(2));
            float dist = Dot(&plane.m_normal, to) + plane.m_d;
            if ((dist < 0.0f ? -dist : dist) > radius) {
                continue;
            }
            plane.m_d -= radius;
            if (!CheckFace(tri, plane, radius, &m_from, &m_dir, hit)) {
                CheckVtx(tri, radius, to, hit, &done);
                CheckEdge(tri, radius, to, hit);
            }
        }
        s_sortPos = *to;
        std::sort(hit->begin(), hit->end(), CompareHit);
    }
}

static bool CompareHit(const CTriHit &a, const CTriHit &b)
{
    return PlaneDist(a.m_plane, &s_sortPos) < PlaneDist(b.m_plane, &s_sortPos);
}

static bool CheckFace(const CTriIterator &tri, const CPlane &plane, float radius, const Vec *from, const Vec *dir,
    std::vector<CTriHit> *hit)
{
    Vec pos;
    float time = PlaneTime(plane, from, dir);
    if (!(time >= 0.0f && time <= 1.0f
            && (Add(from, Scale(dir, &pos, time), &pos), InTriangle(tri, &pos, &plane.m_normal, radius)))) {
        Project(plane, from, &pos);
        if (!InTriangle(tri, &pos, &plane.m_normal, radius)) {
            return false;
        }
    }
    hit->push_back(CTriHit(plane, tri.m_attr));
    return true;
}

static void CheckVtx(const CTriIterator &tri, float radius, const Vec *pos, std::vector<CTriHit> *hit, VtxSet *done)
{
    for (int i = 0; i < 3; i++) {
        const Vec *vtx = tri.m_vtx[i];
        if (done->find(vtx) == done->end()) {
            done->insert(vtx);
            Vec dir;
            Sub(pos, vtx, &dir);
            float len = Length(&dir);
            if (0.0f == len) {
                continue;
            }
            if (len > radius) {
                continue;
            }
            Vec touch;
            PSVECScale(&dir, &dir, radius / len);
            Add(vtx, &dir, &touch);
            CPlane plane;
            plane.set(&dir, &touch);
            hit->push_back(CTriHit(plane, tri.m_attr));
        }
    }
}

static void CheckEdge(const CTriIterator &tri, float radius, const Vec *pos, std::vector<CTriHit> *hit)
{
    for (int i = 0; i < 3; i++) {
        int next = i == 2 ? 0 : i + 1;
        Vec touch;
        const Vec *a = tri.m_vtx[i];
        const Vec *b = tri.m_vtx[next];
        if (NearestOnEdge(a, b, pos, &touch)) {
            Vec dir;
            Sub(pos, &touch, &dir);
            float len = Length(&dir);
            if (0.0f == len) {
                continue;
            }
            if (len > radius) {
                continue;
            }
            PSVECScale(&dir, &dir, radius / len);
            Add(&touch, &dir, &touch);
            CPlane plane;
            plane.set(&dir, &touch);
            hit->push_back(CTriHit(plane, tri.m_attr));
        }
    }
}

static bool NearestOnEdge(const Vec *a, const Vec *b, const Vec *pos, Vec *out)
{
    double time = NearestOnLine(a, b, pos, out);
    return time >= 0.0 && time <= 1.0;
}

static double NearestOnLine(const Vec *a, const Vec *b, const Vec *pos, Vec *out)
{
    Vec dir;
    PSVECSubtract(b, a, &dir);
    double denom = DotD(&dir, &dir);
#line 421
    assert(denom != 0);
    double time = (DotD(pos, &dir) - DotD(a, &dir)) / denom;
    PSVECScale(&dir, &dir, time);
    Add(a, &dir, out);
    return time;
}
