/* hit.cpp -- finds the players that touch the furniture. The file name is ours: retail has no Id string here. */
#include "REL/m634DLL/hit.h"
#include <vector>

#define ABS(x) ((x) < 0.0f ? -(x) : (x))

namespace m634 {

std::vector<CHitObj *> CHitObj::s_list;

bool HitCheck(const CHitSphere *a, const CHitSphere *b)
{
    Vec posA = a->m_pos;
    Vec posB = b->m_pos;
    float radiusA = a->getRadius();
    float radiusB = b->getRadius();
    Vec d;

    PSVECSubtract(&posA, &posB, &d);
    if (Length(d) > radiusA + radiusB) {
        return false;
    }
    return true;
}

/* only on the ground: the height is not looked at */
bool HitCheck(const CHitBox *box, const CHitSphere *sphere)
{
    Vec boxPos = box->m_pos;
    Vec pos = sphere->m_pos;
    float radius = sphere->getRadius();
    float x = box->getSizeX() / 2;
    float y = box->getSizeY() / 2;
    float z = box->getSizeZ() / 2;
    Mtx *boxMtx = static_cast<CModel *>((CHitBox *)box)->getMatrix();
    Vec d;
    Mtx m;

    PSVECSubtract(&pos, &boxPos, &d);
    PSMTXTranspose(*boxMtx, m);
    PSMTXMultVec(m, &d, &d);
    if (d.z > 0.0f) {
        if (ABS(d.z - radius) < z && x > ABS(d.x)) {
            return true;
        }
    } else {
        if (ABS(d.z + radius) < z && x > ABS(d.x)) {
            return true;
        }
    }
    if (d.x < 0.0f) {
        if (ABS(d.x + radius) < x && z > ABS(d.z)) {
            return true;
        }
        if (ABS(d.x - radius) < x && z > ABS(d.z)) {
            return true;
        }
    }
    return false;
}

void HitCheckAll()
{
    int num = CHitObj::s_list.size();

    for (int i = 0; i < num; i++) {
        CHitObj *player = CHitObj::s_list.at(i);
        int playerType = player->getType();
        if (player->getShape() != CHitObj::SHAPE_SPHERE) {
            continue;
        }
        if (player->isEnable() == false) {
            continue;
        }
        if (player->getHit() != HIT_NONE) {
            continue;
        }
        for (int j = 0; j < num; j++) {
            CHitObj *obj = CHitObj::s_list.at(j);
            int type = obj->getType();
            if (playerType == HIT_PLAYER_1) {
                if (type != HIT_FURNITURE_1) {
                    continue;
                }
            } else {
                if (type != HIT_FURNITURE_3) {
                    continue;
                }
            }
            if (obj->isEnable() == false) {
                continue;
            }
            if (HitCheck((CHitBox *)obj, (CHitSphere *)player)) {
                player->m_hit = type;
                obj->m_hit = playerType;
                break;
            }
        }
    }
}

CHitSphere::CHitSphere(float radius) : CHitObj(SHAPE_SPHERE), CHookObj(0x90), m_radius(radius)
{
    CHitObj::s_list.push_back(this);
    setCamera(HU3D_CAM1);
    setLayer(1);
    setAttr(HU3D_ATTR_DISPOFF);
}

void CHitSphere::on_update() {}

void CHitSphere::draw(Mtx *mtx)
{
    Vec pos = m_pos;
    Mtx m;
    PSMTXTrans(m, pos.x, pos.y, pos.z);
    PSMTXConcat(*mtx, m, m);
    GXLoadPosMtxImm(m, GX_PNMTX0);
    GXSetCullMode(GX_CULL_NONE);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_TRUE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0, GX_DISABLE, GX_SRC_VTX, GX_SRC_VTX, 0, GX_DF_NONE, GX_AF_NONE);
    GXSetNumTexGens(0);
    static const GXColor color = { 255, 0, 255, 0 };
    GXSetTevColor(GX_TEVREG0, color);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_C0);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_KONST);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetLineWidth(12, GX_TO_ZERO);
    float r = m_radius;
    GXBegin(GX_LINES, GX_VTXFMT0, 4);
    GXPosition3f32(0.0f, 0.0f, -r);
    GXPosition3f32(0.0f, 0.0f, r);
    GXPosition3f32(-r, 0.0f, 0.0f);
    GXPosition3f32(r, 0.0f, 0.0f);
}

CHitBox::CHitBox(float x, float y, float z)
    : CHitObj(SHAPE_BOX), CHookObj(0x90), m_sizeX(x), m_sizeY(y), m_sizeZ(z)
{
    CHitObj::s_list.push_back(this);
    setCamera(HU3D_CAM1);
    setLayer(1);
    setAttr(HU3D_ATTR_DISPOFF);
}

void CHitBox::on_update() {}

void CHitBox::draw(Mtx *mtx)
{
    Vec pos = m_pos;
    Mtx *boxMtx = m_mtx;
    Mtx m;
    Mtx rot;
    PSMTXCopy(*boxMtx, rot);
    PSMTXTrans(m, pos.x, pos.y, pos.z);
    PSMTXConcat(*mtx, m, m);
    PSMTXConcat(m, rot, rot);
    GXLoadPosMtxImm(rot, GX_PNMTX0);
    GXSetCullMode(GX_CULL_NONE);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_TRUE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0, GX_DISABLE, GX_SRC_VTX, GX_SRC_VTX, 0, GX_DF_NONE, GX_AF_NONE);
    GXSetNumTexGens(0);
    static const GXColor color = { 255, 0, 0, 0 };
    GXSetTevColor(GX_TEVREG0, color);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_C0);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_KONST);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    float x = m_sizeX / 2;
    float y = m_sizeY / 2;
    float z = m_sizeZ / 2;
    GXBegin(GX_QUADS, GX_VTXFMT0, 16);
    GXPosition3f32(-x, -y, z);
    GXPosition3f32(x, -y, z);
    GXPosition3f32(x, y, z);
    GXPosition3f32(-x, y, z);
    GXPosition3f32(-x, -y, -z);
    GXPosition3f32(x, -y, -z);
    GXPosition3f32(x, y, -z);
    GXPosition3f32(-x, y, -z);
    GXPosition3f32(x, -y, -z);
    GXPosition3f32(x, -y, z);
    GXPosition3f32(x, y, z);
    GXPosition3f32(x, y, -z);
    GXPosition3f32(-x, -y, -z);
    GXPosition3f32(-x, -y, z);
    GXPosition3f32(-x, y, z);
    GXPosition3f32(-x, y, -z);
}

} // namespace m634
