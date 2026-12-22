#include "REL/m624DLL/param.h"
#include "REL/m624DLL/frame.h"
#include "REL/m624DLL/map.h"
#include "REL/m624DLL/angle.h"
#include "REL/m624DLL/camera_obj.h"
#include "REL/m624DLL/player.h"
#include "REL/m624DLL/scene_shadow.h"
#include "REL/m624DLL/sound3d.h"

namespace m624 {

static char *s_gearObj[] = {
    "gearA01", "gearA03", "gearA04", "gearC01", "gearC02", "gearC02a", "gearD6", "gearE05", "gearF04", "gearF9",
    "shaft01", "shaft02", "shaft05", "shaft09", "shaft10", "shaft11", "star01", "star01a", "star02", "star02a",
    "star7", "star9", "star13", "star14", "star15", "starshadow04", "starshadow5", "starshadow6", "starshadow7",
    "mesh", NULL,
};
static char *s_shadowObj[] = { "shadow01", "shadow02", "shadow04", "shadow05", NULL };
static char *s_edgeObj[] = { "gearA04a", "gearD01", "gearD03", "gearD6a", "gearD8", NULL };
static char *s_noShadowObj[] = {
    "gearD6a", "shaft01", "shaft02", "shaft05", "shaft09", "shaft10", "shaft11", "star01a", "star02a",
};

static void SetShadowObj(CModel *model, char **name);
static void ShadowMatHook(HU3D_DRAW_OBJ *drawObj, HSF_MATERIAL *material);

CMapMan::CMapMan()
    : m_model(0x530000U), m_colModel(0x530001U), m_doorModel(0x530004U), m_floorModel(0x530005U),
      m_gearModel(0x530002U), m_shadowModel(0x530002U), m_starModel(m_gearModel), m_gearColModel(0x530003U),
      m_speed(1.0f, 0), m_posY(0.0f, 0), m_speedUpF(true)
{
    m_model.setLayer(1);
    m_model.setShadowMapObj("1pdodai");
    m_doorModel.setLayer(1);
    m_doorModel.setAttr(HU3D_MOTATTR_PAUSE);
    m_doorModel.setShadowMapObj("start");
    m_floorModel.setLayer(1);
    m_floorModel.setShadowMap();
    initGear();
    int lights = Hu3DModelLightInfoSet(m_model.id(), TRUE);
#line 79
    assert(lights > 0);
    HU3D_LIGHTID light_id = Hu3DModelLightIdGet(m_model.id(), "inf_light1");
    assert(light_id >= 0);
    Vec dir;
    Vec pos;
    GXColor color;
    Hu3DGLightParamGet((int)light_id, &pos, &dir, &color);
    Vec target = { 0.0f, 655.0f, -150.0f };
    SetShadowDir(1, &dir, &target, 2000.0f, 1200.0f, 5.0f);
    Hu3DShadowTPLvlSet(0.3f);
    PlaySe(0x6FF);
}

CMapMan::~CMapMan() {}

void CMapMan::initGear()
{
    m_gearModel.setLayer(1);
    m_gearModel.setAttr(HU3D_MOTATTR_LOOP);
    m_gearModel.setShadowMap();
    SetShadowObj(&m_gearModel, s_shadowObj);
    SetShadowObj(&m_gearModel, s_edgeObj);
    for (int i = 0; i < 9; i++) {
        m_gearModel.shadowMapOffObj(s_noShadowObj[i]);
    }
    m_shadowModel.setLayer(2);
    m_shadowModel.setAttr(HU3D_MOTATTR_LOOP);
    SetShadowObj(&m_shadowModel, s_gearObj);
    SetShadowObj(&m_shadowModel, s_edgeObj);
    Hu3DModelClusterAttrSet(m_shadowModel.id(), 0, 0xC0000001);
    Hu3DModelMatHookSet(m_shadowModel.id(), ShadowMatHook);
    m_starModel.setLayer(3);
    m_starModel.setAttr(HU3D_MOTATTR_LOOP);
    m_starModel.setShadowMap();
    SetShadowObj(&m_starModel, s_gearObj);
    SetShadowObj(&m_starModel, s_shadowObj);
    for (int i = 0; i < 9; i++) {
        m_starModel.shadowMapOffObj(s_noShadowObj[i]);
    }
    m_gearColModel.setAttr(HU3D_MOTATTR_LOOP);
    initCol();
    setSpeed(m_speed.get());
}

void CMapMan::initCol()
{
    HU3D_MODELID model[] = { m_colModel, m_gearColModel };
    MgActorColMapInit(model, 2, 16);
    for (int i = 0; i < 2; i++) {
        MgActorColMapMaskSet(i, 1 << i);
        Hu3DModelAttrSet((int)model[i], HU3D_ATTR_DISPOFF);
    }
}

bool CMapMan::openDoor()
{
    if (0.0f != Hu3DMotionTimeGet(m_doorModel.id()) && !Hu3DMotionEndCheck(m_doorModel.id())) {
        return false;
    }
    Hu3DMotionTimeSet(m_doorModel.id(), 0.0f);
    m_doorModel.resetAttr(HU3D_MOTATTR_PAUSE);
    Vec pos;
    m_doorModel.getObjPos("door", &pos);
    PlaySound3D(1, 0x703, &pos);
    return true;
}

void CMapMan::setSpeed(float speed)
{
    Hu3DMotionSpeedSet(m_gearModel.id(), speed);
    Hu3DMotionSpeedSet(m_shadowModel.id(), speed);
    Hu3DMotionClusterSpeedSet(m_shadowModel.id(), 0, speed);
    Hu3DMotionSpeedSet(m_starModel.id(), speed);
    Hu3DMotionSpeedSet(m_gearColModel.id(), speed);
}

template <class T>
static inline T Clamp(T x, T min, T max)
{
    if (x < min) {
        return min;
    } else if (x > max) {
        return max;
    } else {
        return x;
    }
}

void CMapMan::speedUp()
{
    if (m_speedUpF) {
        float sign = m_speed.get() < 0.0 ? -1.0 : 1.0;
        float speed = (1.0 + 0.03f) * m_speed.get();
        m_speed.set(Clamp(speed, -3.0f, 3.0f), sign, SecToFrame(2));
    }
}

float CMapMan::getSpeed()
{
    return m_speed.m_value;
}

void CMapMan::reverse()
{
    float speed = m_speed.get() < 0.0 ? 1.0 : -1.0;
    m_speed.set(speed, SecToFrame(1));
    m_speedUpF = false;
    PlaySe(0x700);
}

void CMapMan::quake()
{
    if (CGameObject::GetUpdateMode() == 2) {
        m_posY.set(-20.0f, 0.0f, SecToFrame(2));
    }
    CPlayerBase::ShockAll();
    CCameraObj::getInstance()->startQuake(1.0f);
    PlaySe(0x701);
}

void CMapMan::setGearPos(const Vec *pos)
{
    m_gearModel.setPos(pos);
    m_shadowModel.setPos(pos);
    m_starModel.setPos(pos);
    m_gearColModel.setPos(pos);
}

void CMapMan::on_new_mode(int mode)
{
    m_execFlags &= ~(1 << mode);
    if (mode == 1) {
        m_obstacle.start();
    }
}

void CMapMan::on_update()
{
    Vec pos;
    SetVec(&pos, 0.0, m_posY.update(), 0.0);
    setGearPos(&pos);
    m_speed.update();
    if (!m_speedUpF && m_speed.isDone()) {
        m_speedUpF = true;
    }
    setSpeed(m_speed.get());
    /* the collision's motion is stepped by hand: an undisplayed model does not move */
    m_gearColModel.resetAttr(HU3D_ATTR_DISPOFF);
    m_gearColModel.calcMot();
    m_gearColModel.setAttr(HU3D_ATTR_DISPOFF);
}

static void SetShadowObj(CModel *model, char **name)
{
    char **p = name;
    while (*p) {
        model->shadowOnObj(*p++);
    }
}

/* the shadow model writes only the depth and the shadow map's texture */
static void ShadowMatHook(HU3D_DRAW_OBJ *drawObj, HSF_MATERIAL *material)
{
    GXSetNumChans(0);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_TEXC);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_TEXA);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetZMode(GX_TRUE, GX_GREATER, GX_FALSE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
}

} // namespace m624
