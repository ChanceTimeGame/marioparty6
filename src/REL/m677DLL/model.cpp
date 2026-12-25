/* model.cpp -- CModel: a Hu3D model with helpers. The asserts sit on lines 197 and 230. */
#include "REL/m677DLL/model.h"
#include "REL/m677DLL/assert.h"

bool CModel::s_initAttr4000;
bool CModel::s_initAttr4041;

/* the attributes every new model gets */
void CModel::initAttr()
{
    if (s_initAttr4000) {
        setAttr(0x4000);
    }
    if (s_initAttr4041) {
        setAttr(HU3D_MOTATTR_SHAPE_LOOP);
        setAttr(HU3D_MOTATTR_LOOP);
    }
}

CModel::CModel(void *data) : CModelHandle(Hu3DModelCreate(data))
{
    initAttr();
}

CModel::CModel(unsigned int dataNum)
{
    load(dataNum);
}

void CModel::load(unsigned int dataNum)
{
    reset(Hu3DModelCreate(HuDataSelHeapReadNum(dataNum, HU_MEMNUM_OVL, HEAP_MODEL)));
    initAttr();
}

CModel::CModel(HU3D_MODEL_HOOK hook) : CModelHandle(Hu3DHookFuncCreate(hook))
{
    initAttr();
}

int CModel::GetCharModelBit(int type)
{
    int bit = 0;
    switch (type) {
        case 0: bit = 1; break;
        case 1: bit = 2; break;
        case 2: bit = 4; break;
        case 3: bit = 8; break;
    }
    return bit;
}

CModel::CModel(int charNo, int type) : CModelHandle(CharModelCreate(charNo, GetCharModelBit(type)))
{
    initAttr();
}

CModel::CModel(const CModel &src) : CModelHandle(Hu3DModelLink(src))
{
    initAttr();
}

HU3D_MODELID CModelHandle::reset(HU3D_MODELID id)
{
    if (m_id >= 0) {
        Hu3DModelKill(m_id);
    }
    return m_id = id;
}

void CModel::setAttr(unsigned int attr)
{
    Hu3DModelAttrSet(m_id, attr);
}

void CModel::resetAttr(unsigned int attr)
{
    Hu3DModelAttrReset(m_id, attr);
}

void CModel::setObjXform(OMOBJ *obj)
{
    HU3D_MODELID id = m_id;
    Hu3DModelPosSet(id, obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelRotSet(id, obj->rot.x, obj->rot.y, obj->rot.z);
    Hu3DModelScaleSet(id, obj->scale.x, obj->scale.y, obj->scale.z);
}

void CModel::setPos(const Vec *pos)
{
    Hu3DModelPosSet(m_id, pos->x, pos->y, pos->z);
}

Vec *CModel::getPos(Vec *pos) const
{
    Hu3DModelPosGet(m_id, (HuVecF *)pos);
    return pos;
}

void CModel::setRot(const Vec *rot)
{
    Hu3DModelRotSet(m_id, rot->x, rot->y, rot->z);
}

Vec *CModel::getRot(Vec *rot) const
{
    Hu3DModelRotGet(m_id, (HuVecF *)rot);
    return rot;
}

void CModel::setRotY(float y)
{
    Hu3DModelRotSet(m_id, 0.0f, y, 0.0f);
}

float CModel::getRotY() const
{
    Vec rot;
    Hu3DModelRotGet(m_id, (HuVecF *)&rot);
    return rot.y;
}

void CModel::setScale(const Vec *scale)
{
    Hu3DModelScaleSet(m_id, scale->x, scale->y, scale->z);
}

void CModel::setScale(float scale)
{
    Hu3DModelScaleSet(m_id, scale, scale, scale);
}

void CModel::setTPLvl(float tpLvl)
{
    Hu3DModelTPLvlSet(m_id, tpLvl);
}

void CModel::setLayer(s16 layer)
{
    Hu3DModelLayerSet(m_id, layer);
}

void CModel::setCamera(u16 camBit)
{
    Hu3DModelCameraSet(m_id, camBit);
}









































bool CModel::setCameraInfo(u16 camBit)
{
    return Hu3DModelCameraInfoSet(m_id, camBit);
}

void CModel::getLight(char *name, Vec *pos, Vec *dir, GXColor *color) const
{
    HU3D_LIGHTID id = Hu3DModelLightIdGet(m_id, name);

    assert(id >= 0);
    Hu3DGLightParamGet((HU3D_LIGHTID)id, pos, dir, color);
}

int CModel::setLightInfo(bool dynamic)
{
    return Hu3DModelLightInfoSet(m_id, !dynamic);
}

void CModel::setAmbColor(const Vec *color)
{
    HU3D_MODEL *modelP = &Hu3DData[m_id];
    modelP->ambR = color->x;
    modelP->ambG = color->y;
    modelP->ambB = color->z;
}

void CModel::setHookData(void *data) { Hu3DData[m_id].hookData = data; }

Mtx *CModel::getMatrix() { return &Hu3DData[m_id].mtx; }

void CModel::setMatrix(Mtx m) { Mtx *mtx = getMatrix(); MTXCopy(m, *mtx); }








HSF_OBJECT *CModel::getObjPtr(char *name) const
{
    HSF_OBJECT *p = Hu3DModelObjPtrGet(m_id, name);
    assert(p != NULL);
    return p;
}

void CModel::setShadow()
{
    Hu3DModelShadowSet(m_id);
}

void CModel::constAttrOn(char *name)
{
    HSF_OBJECT *obj = getObjPtr(name);
    HSF_CONSTDATA *constData = (HSF_CONSTDATA *)obj->constData;
    constData->attr |= HU3D_CONST_SHADOW;
}

void CModel::constAttrOff(char *name)
{
    HSF_OBJECT *obj = getObjPtr(name);
    HSF_CONSTDATA *constData = (HSF_CONSTDATA *)obj->constData;
    constData->attr &= ~HU3D_CONST_SHADOW;
}

void CModel::resetShadow()
{
    Hu3DModelShadowReset(m_id);
}

void CModel::setShadowMap()
{
    Hu3DModelShadowMapSet(m_id);
}

void CModel::setShadowMapObj(char *name)
{
    Hu3DModelShadowMapObjSet(m_id, name);
}

void CModel::resetShadowMap()
{
    Hu3DModelShadowMapReset(m_id);
}

void CModel::shadowMapOffObj(char *name)
{
    HSF_OBJECT *obj = getObjPtr(name);
    HSF_CONSTDATA *constData = (HSF_CONSTDATA *)obj->constData;
    constData->attr &= ~HU3D_CONST_SHADOW_MAP;
}

void CModel::shadowOnObj(char *name)
{
    HSF_OBJECT *obj = getObjPtr(name);
    obj->flags |= HU3D_CONST_SHADOW;
}

void CModel::shadowOffObj(char *name)
{
    HSF_OBJECT *obj = getObjPtr(name);
    obj->flags &= ~HU3D_CONST_SHADOW;
}

/* the object casts a shadow but is drawn at zero scale */
void CModel::shadowOnlyObjOn(char *name)
{
    HSF_OBJECT *obj = getObjPtr(name);
    obj->flags |= HU3D_CONST_SHADOW;
    HSF_TRANSFORM *base = &obj->mesh.base;
    base->scale.x = 0.0f;
    base->scale.y = 0.0f;
    base->scale.z = 0.0f;
}

void CModel::shadowOnlyObjOff(char *name)
{
    HSF_OBJECT *obj = getObjPtr(name);
    obj->flags &= ~HU3D_CONST_SHADOW;
    HSF_TRANSFORM *base = &obj->mesh.base;
    base->scale.x = 1.0f;
    base->scale.y = 1.0f;
    base->scale.z = 1.0f;
}

Vec *CModel::getObjPos(char *name, Vec *pos) const
{
    Hu3DModelObjPosGet(m_id, name, (HuVecF *)pos);
    return pos;
}

void CModel::setMotTime(float time)
{
    Hu3DMotionTimeSet(m_id, time);
}

void CModel::setMotOverlayTime(float time)
{
    Hu3DMotionOverlayTimeSet(m_id, time);
}

float CModel::getMotTime() const
{
    return Hu3DMotionShiftIDGet(m_id) < 0 ? Hu3DMotionTimeGet(m_id) : Hu3DMotionShiftTimeGet(m_id) - 1.0f;
}

float CModel::getMotOverlayTime() const
{
    return Hu3DMotionOverlayTimeGet(m_id);
}

float CModel::getMotMaxTime() const
{
    return Hu3DMotionMaxTimeGet(m_id);
}

float CModel::getMotOverlayMaxTime() const
{
    return Hu3DMotionOverlayMaxTimeGet(m_id);
}

void CModel::setMotSpeed(float speed)
{
    Hu3DMotionSpeedSet(m_id, speed);
    Hu3DMotionShiftSpeedSet(m_id, speed);
}

bool CModel::isMotEnd() const
{
    return Hu3DMotionShiftIDGet(m_id) < 0 && Hu3DMotionEndCheck(m_id);
}

void CModel::calcMot()
{
    Hu3DMotionCalc(m_id);
}

void CModel::resetMotOverlay()
{
    Hu3DMotionOverlayReset(m_id);
}

void CModel::setNoMot(char *name, unsigned int forceAttr)
{
    Hu3DMotionNoMotSet(m_id, name, forceAttr);
}

void CModel::setHook(char *name, HU3D_MODELID model)
{
    Hu3DModelHookSet(m_id, name, model);
}

/* puts another model on one of the objects of this one */
void CModel::setPosToObj(char *name, HU3D_MODELID model)
{
    Vec pos;
    Hu3DModelObjPosGet(m_id, name, (HuVecF *)&pos);
    Hu3DModelPosSet(model, pos.x, pos.y, pos.z);
}

void CModel::SetInitAttr4000()
{
    s_initAttr4000 = true;
}

void CModel::SetInitAttr4041()
{
    s_initAttr4041 = true;
}
