/* colli_draw.cpp -- CColliDraw: a model whose hook draws the queued lines, triangles, spheres and cylinders. */
#include "REL/m623DLL/colli_draw.h"
#include "REL/m623DLL/gxdl.h"
#include "REL/m623DLL/model.h"
#include "REL/m623DLL/rotarc.h"
#include <algorithm>
#include <functional>
#include <vector>

extern "C" void GXDrawCylinder(u8 numEdges);

/* the shapes hold indices into the model's points and colours */
struct ColliLine {
    u32 vtx0;  /* 0x0 */
    u32 vtx1;  /* 0x4 */
    u32 color; /* 0x8 */
};

struct ColliTriangle {
    u32 vtx0;  /* 0x0 */
    u32 vtx1;  /* 0x4 */
    u32 vtx2;  /* 0x8 */
    u32 color; /* 0xC */
};

struct ColliSphere {
    u32 vtx;      /* 0x0 */
    u32 color;    /* 0x4 */
    float radius; /* 0x8 */
};

struct ColliCylinder {
    u32 vtx0;     /* 0x0 */
    u32 vtx1;     /* 0x4 */
    u32 color;    /* 0x8 */
    float radius; /* 0xC */
};

class CColliDrawModel : public CModel {
public:
    enum { DL_SPHERE = 1, DL_CYLINDER };

    CColliDrawModel(HU3D_MODEL_HOOK hook);
    void addLine(const Vec &a, const Vec &b, u32 color);
    void drawLine(const ColliLine &line);
    void addTriangle(const Vec &a, const Vec &b, const Vec &c, u32 color);
    void drawTriangle(const ColliTriangle &tri);
    void addSphere(const Vec &pos, float radius, u32 color);
    void drawSphere(const ColliSphere &sphere);
    void addCylinder(const Vec &a, const Vec &b, float radius, u32 color);
    void drawCylinder(const ColliCylinder &cylinder);
    void clear();
    static void DrawHook(HU3D_MODEL *model, Mtx *mtx);

private:
    u32 addVtx(const Vec &pos)
    {
        m_vtx.push_back(pos);
        return m_vtx.size() - 1;
    }
    u32 addColor(u32 color)
    {
        m_color.push_back(*(GXColor *)&color);
        return m_color.size() - 1;
    }

    Mtx m_mtx;                             /* 0x4 */
    std::vector<Vec> m_vtx;                /* 0x34 */
    std::vector<GXColor> m_color;          /* 0x40 */
    std::vector<ColliLine> m_line;         /* 0x4C */
    std::vector<ColliTriangle> m_triangle; /* 0x58 */
    std::vector<ColliSphere> m_sphere;     /* 0x64 */
    std::vector<ColliCylinder> m_cylinder; /* 0x70 */
    std::auto_ptr<CDisplayListMan> m_dl;   /* 0x7C */
};

static const Vec s_axisZ = { 0.0f, 0.0f, 1.0f };

inline float Length(const Vec *v)
{
    return PSVECMag(v);
}

inline void ScaleMtx(Mtx mtx, float scale)
{
    MTXScale(mtx, scale, scale, scale);
}

inline void ScaleMtx(Mtx mtx, float x, float y, float z)
{
    MTXScaleApply(mtx, mtx, x, y, z);
}

inline void TransMtx(Mtx mtx, float x, float y, float z)
{
    MTXTransApply(mtx, mtx, x, y, z);
}

CColliDrawModel::CColliDrawModel(HU3D_MODEL_HOOK hook)
    : CModel(hook), m_dl(new CDisplayListMan(0x3000))
{
    m_vtx.reserve(128);
    m_color.reserve(128);
    setLayer(7);
}

void CColliDrawModel::addLine(const Vec &a, const Vec &b, u32 color)
{
    ColliLine line;

    line.vtx0 = addVtx(a);
    line.vtx1 = addVtx(b);
    line.color = addColor(color);
    m_line.push_back(line);
}

void CColliDrawModel::drawLine(const ColliLine &line)
{
    GXPosition1x16(line.vtx0);
    GXColor1x16(line.color);
    GXPosition1x16(line.vtx1);
    GXColor1x16(line.color);
}

void CColliDrawModel::addTriangle(const Vec &a, const Vec &b, const Vec &c, u32 color)
{
    ColliTriangle tri;

    tri.vtx0 = addVtx(a);
    tri.vtx1 = addVtx(b);
    tri.vtx2 = addVtx(c);
    tri.color = addColor(color);
    m_triangle.push_back(tri);
}

void CColliDrawModel::drawTriangle(const ColliTriangle &tri)
{
    GXPosition1x16(tri.vtx0);
    GXColor1x16(tri.color);
    GXPosition1x16(tri.vtx1);
    GXColor1x16(tri.color);
    GXPosition1x16(tri.vtx2);
    GXColor1x16(tri.color);
}

void CColliDrawModel::addSphere(const Vec &pos, float radius, u32 color)
{
    ColliSphere sphere;

    sphere.vtx = addVtx(pos);
    sphere.color = addColor(color);
    sphere.radius = radius;
    m_sphere.push_back(sphere);
}

void CColliDrawModel::drawSphere(const ColliSphere &sphere)
{
    Mtx mtx;
    const Vec &pos = m_vtx[sphere.vtx];

    ScaleMtx(mtx, sphere.radius);
    TransMtx(mtx, pos.x, pos.y, pos.z);
    MTXConcat(m_mtx, mtx, mtx);
    GXSetChanMatColor(GX_COLOR0A0, m_color[sphere.color]);
    GXLoadPosMtxImm(mtx, GX_PNMTX0);
    if (m_dl->begin(DL_SPHERE)) {
        GXDrawSphere(8, 16);
        m_dl->end();
    }
}

void CColliDrawModel::addCylinder(const Vec &a, const Vec &b, float radius, u32 color)
{
    ColliCylinder cylinder;

    cylinder.vtx0 = addVtx(a);
    cylinder.vtx1 = addVtx(b);
    cylinder.color = addColor(color);
    cylinder.radius = radius;
    m_cylinder.push_back(cylinder);
}

bool IsNear(float a, float b, float range)
{
    a -= b;
    return a > -range && a < range;
}

/* the turn of the z axis onto the way between two points; returns its length */
float SetDirMtx(Mtx mtx, const Vec &from, const Vec &to)
{
    Vec dir;
    Quaternion q;

    VECSubtract(&to, &from, &dir);
    float len = Length(&dir);
    if (len < 0.00001f) {
        return len;
    }
    if (IsNear(dir.z / len, -1.0f, 0.00001f)) {
        q.x = 0.0f;
        q.y = 1.0f;
        q.z = 0.0f;
        q.w = 0.0f;
    } else {
        QuatRotArc(&q, &s_axisZ, &dir);
    }
    MTXQuat(mtx, &q);
    return len;
}

void CColliDrawModel::drawCylinder(const ColliCylinder &cylinder)
{
    Mtx rot;
    Mtx mtx;
    const Vec &from = m_vtx[cylinder.vtx0];
    const Vec &to = m_vtx[cylinder.vtx1];
    float len = SetDirMtx(rot, from, to);

    if (len < 0.00001f) {
        return;
    }
    MTXTrans(mtx, 0.0f, 0.0f, 1.0f);
    ScaleMtx(mtx, cylinder.radius, cylinder.radius, len / 2.0f);
    MTXConcat(rot, mtx, mtx);
    TransMtx(mtx, from.x, from.y, from.z);
    MTXConcat(m_mtx, mtx, mtx);
    GXSetChanMatColor(GX_COLOR0A0, m_color[cylinder.color]);
    GXLoadPosMtxImm(mtx, GX_PNMTX0);
    if (m_dl->begin(DL_CYLINDER)) {
        GXDrawCylinder(8);
        m_dl->end();
    }
}

void CColliDrawModel::clear()
{
    m_vtx.clear();
    m_color.clear();
    m_line.clear();
    m_triangle.clear();
    m_sphere.clear();
    m_cylinder.clear();
}

static const GXColor s_ambColor = { 0xC0, 0xC0, 0xC0, 0xFF };

void CColliDrawModel::DrawHook(HU3D_MODEL *model, Mtx *mtx)
{
    CColliDrawModel *self = CColliDraw::getInstance()->m_model.get();

    MTXCopy(*mtx, self->m_mtx);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_TRUE);
    GXSetNumChans(1);
    GXSetChanAmbColor(GX_COLOR0A0, s_ambColor);
    GXSetChanCtrl(GX_COLOR0A0, GX_TRUE, GX_SRC_REG, GX_SRC_REG, GX_LIGHT0, GX_DF_CLAMP, GX_AF_NONE);
    GXSetNumTevStages(1);
    GXSetNumTexGens(0);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_RASC);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_RASA);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetCullMode(GX_CULL_NONE);
    std::for_each(self->m_cylinder.begin(), self->m_cylinder.end(),
        std::bind1st(std::mem_fun(&CColliDrawModel::drawCylinder), self));
    std::for_each(self->m_sphere.begin(), self->m_sphere.end(),
        std::bind1st(std::mem_fun(&CColliDrawModel::drawSphere), self));

    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_INDEX16);
    GXSetVtxDesc(GX_VA_CLR0, GX_INDEX16);
    GXSetArray(GX_VA_POS, self->m_vtx.begin(), sizeof(Vec));
    GXSetArray(GX_VA_CLR0, self->m_color.begin(), sizeof(GXColor));
    DCStoreRangeNoSync(self->m_vtx.begin(), self->m_vtx.size() * sizeof(Vec));
    GXSetChanCtrl(GX_COLOR0A0, GX_TRUE, GX_SRC_REG, GX_SRC_VTX, GX_LIGHT0, GX_DF_CLAMP, GX_AF_NONE);
    GXLoadPosMtxImm(*mtx, GX_PNMTX0);
    if (self->m_triangle.size() != 0) {
        GXBegin(GX_TRIANGLES, GX_VTXFMT0, self->m_triangle.size() * 3);
        std::for_each(self->m_triangle.begin(), self->m_triangle.end(),
            std::bind1st(std::mem_fun(&CColliDrawModel::drawTriangle), self));
    }
    if (self->m_line.size() != 0) {
        GXBegin(GX_LINES, GX_VTXFMT0, self->m_line.size() * 2);
        std::for_each(self->m_line.begin(), self->m_line.end(),
            std::bind1st(std::mem_fun(&CColliDrawModel::drawLine), self));
    }
    self->clear();
}

CColliDraw::CColliDraw()
    : m_model(new CColliDrawModel(CColliDrawModel::DrawHook))
{
}

CColliDraw::~CColliDraw()
{
}

void CColliDraw::Init()
{
}

void CColliDraw::Clear()
{
}

void CColliDraw::Line(const Vec *a, const Vec *b, u32 color)
{
}

void CColliDraw::Triangle(const Vec *a, const Vec *b, const Vec *c, u32 color)
{
}

void CColliDraw::Sphere(const Vec *pos, float radius, u32 color)
{
}

void CColliDraw::Cylinder(const Vec *a, const Vec *b, float radius, u32 color)
{
}
