/* shadow.cpp -- the shadows of the three. The file name is ours: retail has no Id string here. */
#include "REL/m623DLL/shadow.h"
#include <functional>

namespace m623 {

#define CIRCLE_NUM 32

void CShadow::setPos(const Vec &pos)
{
    m_pos.x = pos.x;
    m_pos.y = pos.y;
    m_pos.z = pos.z;
}

void CShadow::setTPLvl(float tpLvl)
{
    m_tpLvl = tpLvl;
}

void CShadow::setRadius(float radius)
{
    m_radius = radius;
}

static const Vec s_pos = { 0.0f, 0.0f, 0.0f };

static struct {
    float x;
    float z;
} s_circle[CIRCLE_NUM + 1];

CShadowMan::CShadowMan() : m_model0(DrawHook0), m_model1(DrawHook1)
{
    for (int i = 0; i < CIRCLE_NUM + 1; i++) {
        float angle = 2.0 * M_PI * i / CIRCLE_NUM - M_PI;
        s_circle[i].x = cos(angle);
        s_circle[i].z = sin(angle);
    }
    m_model0.setHookData(this);
    m_model1.setHookData(this);
    m_model0.setLayer(4);
    m_model1.setLayer(4);
    m_model0.setCamera(HU3D_CAM0);
    m_model1.setCamera(HU3D_CAM1);
    m_model0.setPos(&s_pos);
    m_model1.setPos(&s_pos);
}

CShadow *CShadowMan::Create(int no)
{
    CShadowMan *man = getInstance();
    List &list = no == 0 ? man->m_list0 : man->m_list1;
    CShadow *shadow = new CShadow;
    shadow->setRadius(120.0f);
    shadow->setTPLvl(1.0f);
    list.push_back(shadow);
    return shadow;
}

/* takes it off the lists; it is not freed */
void CShadowMan::Kill(CShadow *shadow)
{
    if (shadow != NULL) {
        CShadowMan *man = getInstance();
        man->m_list0.remove_if(std::bind2nd(std::equal_to<CShadow *>(), shadow));
        man->m_list1.remove_if(std::bind2nd(std::equal_to<CShadow *>(), shadow));
    }
}

CShadowMan::~CShadowMan() {}

static void Draw(Mtx *mtx, CShadowMan::List::const_iterator it, CShadowMan::List::const_iterator end);

void CShadowMan::DrawHook0(HU3D_MODEL *model, Mtx *mtx)
{
    CShadowMan *man = (CShadowMan *)model->hookData;
    Draw(mtx, man->m_list0.begin(), man->m_list0.end());
}

void CShadowMan::DrawHook1(HU3D_MODEL *model, Mtx *mtx)
{
    CShadowMan *man = (CShadowMan *)model->hookData;
    Draw(mtx, man->m_list1.begin(), man->m_list1.end());
}

static void Draw(Mtx *mtx, CShadowMan::List::const_iterator it, CShadowMan::List::const_iterator end)
{
    if (it != end) {
        Hu3DModelObjDrawInit();
        GXLoadPosMtxImm(*mtx, GX_PNMTX0);
        GXSetNumTevStages(1);
        GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
        GXSetNumChans(1);
        GXSetNumTexGens(0);
        GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
        GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
        GXSetCullMode(GX_CULL_NONE);
        GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
        GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
        GXClearVtxDesc();
        GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
        GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
        while (it != end) {
            GXBegin(GX_TRIANGLEFAN, GX_VTXFMT0, CIRCLE_NUM + 2);
            CShadow *shadow = *it;
            GXPosition3f32(shadow->m_pos.x, shadow->m_pos.y, shadow->m_pos.z);
            GXColor4u8(32, 32, 64, 128.0f * shadow->m_tpLvl);
            float radius = shadow->m_radius;
            for (int i = 0; i < CIRCLE_NUM + 1; i++) {
                GXPosition3f32(shadow->m_pos.x + radius * s_circle[i].x, shadow->m_pos.y,
                    shadow->m_pos.z + radius * s_circle[i].z);
                GXColor4u8(32, 32, 64, 0);
            }
            GXEnd();
            ++it;
        }
    }
}

} // namespace m623
