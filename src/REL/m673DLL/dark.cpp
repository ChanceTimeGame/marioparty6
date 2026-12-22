/* dark.cpp -- the dark and its lamps. The file name is ours: retail has no Id string here. */
#include "REL/m673DLL/dark.h"
#include "REL/m673DLL/event_func.h"
#include "REL/m673DLL/random.h"
#include "REL/m673DLL/world.h"

namespace m673 {

CLampModel::CLampModel(const CModel &model, const Vec &pos, bool centerF)
    : CGameObj(5), m_pos(pos), m_model(new CModel(model)), m_centerF(centerF), m_event(1)
{
    if (centerF) {
        m_sizeMax = 1500.0f;
        m_size = 1500.0f;
    } else {
        m_sizeMax = 1000.0f;
        m_size = 1000.0f;
    }
    AddEventFunc(m_event, std::bind1st(std::mem_fun(&CLampModel::onClose), this), 5);
    AddEventFunc(m_event, std::bind1st(std::mem_fun(&CLampModel::onOpen), this), 6);
    AddEventFunc(m_event, std::bind1st(std::mem_fun(&CLampModel::onHalf), this), 8);
    m_model->setLayer(3);
    m_model->resetAttr(HU3D_ATTR_DISPOFF);
    m_model->setPos(&pos);
    m_model->setHookData(this);
    m_time = 0.0f;
    setProc(&CLampModel::procIdle);
}

CLampModel::~CLampModel()
{
}

void CLampModel::on_update()
{
    if (m_proc) {
        (this->*m_proc)();
    }
    m_model->setMotTime(m_time);
}

void CLampModel::onClose(const CEvent *event)
{
    setProc(&CLampModel::procClose);
}

void CLampModel::onOpen(const CEvent *event)
{
    setProc(&CLampModel::procOpen);
}

void CLampModel::onHalf(const CEvent *event)
{
    if (m_centerF) {
        setProc(&CLampModel::procHalf);
    }
}

void CLampModel::procIdle()
{
}

void CLampModel::procOpen()
{
    if (m_centerF == true) {
        return;
    }
    m_size += 1.0 / 60.0 * m_sizeMax;
    if (m_size > m_sizeMax) {
        m_size = m_sizeMax;
        setProc(&CLampModel::procIdle);
    }
    m_time = 59.0f * (1.0f - m_size / m_sizeMax);
}

void CLampModel::procClose()
{
    m_size -= 1.0 / 30.0 * m_sizeMax;
    if (m_size < 0.0f) {
        m_size = 0.0f;
        setProc(&CLampModel::procIdle);
    }
    m_time = 59.0f * (1.0f - m_size / m_sizeMax);
}

void CLampModel::procHalf()
{
    m_size += 1600.0 / 60.0;
    if (m_size > 800.0f) {
        m_size = 800.0f;
        setProc(&CLampModel::procIdle);
    }
    m_time = 59.0f * (1.0f - m_size / 800.0f);
}

CLampLight::CLampLight(const Vec &pos, bool centerF) : CGameObj(3), m_pos(pos), m_centerF(centerF), m_event(1)
{
    if (centerF) {
        m_sizeMax = 1500.0f;
        m_size = 1500.0f;
    } else {
        m_sizeMax = 1000.0f;
        m_size = 1000.0f;
    }
    int frame = CRandom::irandom() % 120; /* not used */
    CWorld *world = CWorld::getInstance();
    m_light.reset(new CLight(&m_pos, m_size, world->getAnim(CWorld::ANIM_BOSS_LIGHT)));
    m_light->setLevel(1.0f);
    AddEventFunc(m_event, std::bind1st(std::mem_fun(&CLampLight::onClose), this), 5);
    AddEventFunc(m_event, std::bind1st(std::mem_fun(&CLampLight::onOpen), this), 6);
    AddEventFunc(m_event, std::bind1st(std::mem_fun(&CLampLight::onHalf), this), 8);
    setProc(&CLampLight::procIdle);
}

CLampLight::~CLampLight()
{
}

void CLampLight::on_update()
{
    if (m_proc) {
        (this->*m_proc)();
    }
}

void CLampLight::onClose(const CEvent *event)
{
    setProc(&CLampLight::procClose);
}

void CLampLight::onOpen(const CEvent *event)
{
    m_light->setLevel(1.0f);
    setProc(&CLampLight::procOpen);
}

void CLampLight::onHalf(const CEvent *event)
{
    if (m_centerF) {
        m_light->setLevel(1.0f);
        setProc(&CLampLight::procHalf);
    }
}

void CLampLight::procIdle()
{
}

void CLampLight::procOpen()
{
    m_size += 1.0 / 60.0 * m_sizeMax;
    if (m_size > m_sizeMax) {
        m_size = m_sizeMax;
        setProc(&CLampLight::procIdle);
    }
    m_light->setSize(m_size);
}

void CLampLight::procClose()
{
    m_size -= 1.0 / 30.0 * m_sizeMax;
    if (m_size < 0.0f) {
        m_size = 0.0f;
        m_light->setLevel(0.0f);
        setProc(&CLampLight::procIdle);
    }
    m_light->setSize(m_size);
}

void CLampLight::procHalf()
{
    m_size += 1600.0 / 60.0;
    if (m_size > 800.0f) {
        m_size = 800.0f;
        setProc(&CLampLight::procIdle);
    }
    m_light->setSize(m_size);
}

/* the light keeps a pointer to a Vec that is gone when this function returns (retail) */
CStageLight::CStageLight() : CGameObj(3), m_event(1)
{
    Vec pos;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    CWorld *world = CWorld::getInstance();
    m_light.reset(new CLight(&pos, 1200.0f, world->getAnim(CWorld::ANIM_LIGHT)));
    m_light->setLevel(1.0f);
    m_level = 1.0f;
    AddEventFunc(m_event, std::bind1st(std::mem_fun(&CStageLight::onClose), this), 5);
    AddEventFunc(m_event, std::bind1st(std::mem_fun(&CStageLight::onOpen), this), 6);
    setProc(&CStageLight::procIdle);
}

CStageLight::~CStageLight()
{
}

void CStageLight::on_update()
{
    if (m_proc) {
        (this->*m_proc)();
    }
}

void CStageLight::onClose(const CEvent *event)
{
    m_light->setLevel(1.0f);
    setProc(&CStageLight::procClose);
}

void CStageLight::onOpen(const CEvent *event)
{
    m_light->setLevel(1.0f);
    setProc(&CStageLight::procOpen);
}

void CStageLight::procIdle()
{
}

void CStageLight::procOpen()
{
    m_level += 1.0 / 60.0;
    if (m_level > 1.0f) {
        m_level = 1.0f;
        m_light->setLevel(1.0f);
        setProc(&CStageLight::procIdle);
    }
    GXColor color;
    color.r = 255.0f * m_level;
    color.g = color.b = color.r;
    color.a = 255;
    m_light->setColor(color);
}

void CStageLight::procClose()
{
    m_level += -0.05;
    if (m_level < 0.0f) {
        m_level = 0.0f;
        m_light->setLevel(0.0f);
        setProc(&CStageLight::procIdle);
    }
    GXColor color;
    color.r = 255.0f * m_level;
    color.g = color.b = color.r;
    color.a = 255;
    m_light->setColor(color);
}

CSceneCopy::CSceneCopy() : CHookObj(4), m_showF(false), m_event(1)
{
    setLayer(5);
    GXInitTexObj(&m_texObj, m_tex, WIDTH, HEIGHT, GX_TF_RGB565, GX_CLAMP, GX_CLAMP, GX_FALSE);
    GXInitTexObjLOD(&m_texObj, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
    AddEventFunc(m_event, std::bind1st(std::mem_fun(&CSceneCopy::onShow), this), 5);
    AddEventFunc(m_event, std::bind1st(std::mem_fun(&CSceneCopy::onHide), this), 6);
}

CSceneCopy::~CSceneCopy()
{
}

void CSceneCopy::on_update()
{
}

void CSceneCopy::draw(Mtx *mtx)
{
    GXLoadPosMtxImm(*mtx, GX_PNMTX0);
    HU3D_CAMERA *camera = &Hu3DCamera[0];
    GXSetNumTexGens(1);
    Mtx m;
    Mtx proj;
    C_MTXLightPerspective(proj, camera->fov, camera->aspect, 0.5f, -0.5f, 0.5f, 0.5f);
    PSMTXConcat(proj, *mtx, m);
    GXLoadTexMtxImm(m, GX_TEXMTX0, GX_MTX3x4);
    GXSetTexCoordGen(GX_TEXCOORD0, GX_TG_MTX3x4, GX_TG_POS, GX_TEXMTX0);
    GXSetTexCopySrc(0, 0, WIDTH, HEIGHT);
    GXSetTexCopyDst(WIDTH, HEIGHT, GX_TF_RGB565, GX_FALSE);
    GXCopyTex(m_tex, GX_TRUE);
}

void CSceneCopy::onShow(const CEvent *event)
{
    m_showF = true;
}

void CSceneCopy::onHide(const CEvent *event)
{
    m_showF = false;
}

CDark::CDark(const GXColor &color) : CHookObj(4), m_color(color)
{
    setLayer(5);
}

CDark::~CDark()
{
}

void CDark::on_update()
{
}

void CDark::draw(Mtx *mtx)
{
    Mtx m;
    PSMTXIdentity(m);
    GXLoadPosMtxImm(m, GX_PNMTX0);
    GXSetNumTexGens(0);
    GXSetZMode(GX_TRUE, GX_ALWAYS, GX_FALSE);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_DISABLE, GX_SRC_VTX, GX_SRC_VTX, 1, GX_DF_CLAMP, GX_AF_NONE);
    GXSetZCompLoc(GX_FALSE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_OR, GX_ALWAYS, 0);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    GXSetAlphaUpdate(GX_FALSE);
    GXSetCullMode(GX_CULL_BACK);
    GXSetColorUpdate(GX_TRUE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXColor color = m_color;
    GXSetTevColor(GX_TEVREG0, color);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_C0);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_KONST);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(-320.0f, -240.0f, -100.0f);
    GXPosition3f32(-320.0f, 240.0f, -100.0f);
    GXPosition3f32(320.0f, 240.0f, -100.0f);
    GXPosition3f32(320.0f, -240.0f, -100.0f);
}

} // namespace m673
