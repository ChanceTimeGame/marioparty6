/* model.h -- CModel (model.cpp): a Hu3D model with helpers. Size 2, no virtuals. */
#ifndef M622DLL_MODEL_H
#define M622DLL_MODEL_H

#include "REL/m622DLL/game.h"

/* owns a model id: replacing it kills the model it held */
class CModelHandle {
public:
    CModelHandle(HU3D_MODELID id = -1) : m_id(id) {}
    ~CModelHandle() { reset(-1); }
    HU3D_MODELID reset(HU3D_MODELID id);
    HU3D_MODELID id() const { return m_id; }
    operator HU3D_MODELID() const { return m_id; }

    HU3D_MODELID m_id; /* 0x0 */
};

class CModel : public CModelHandle {
public:
    CModel() {}
    void initAttr();
    CModel(void *data);
    CModel(unsigned int dataNum);
    void load(unsigned int dataNum);
    CModel(HU3D_MODEL_HOOK hook);
    static int GetCharModelBit(int type);
    CModel(int charNo, int type);
    CModel(CModel &src);

    void setAttr(unsigned int attr);
    void resetAttr(unsigned int attr);
    void setObjXform(OMOBJ *obj);
    void setPos(const Vec *pos);
    Vec *getPos(Vec *pos);
    void setRot(const Vec *rot);
    Vec *getRot(Vec *rot);
    void setRotY(float y);
    float getRotY();
    void setScale(const Vec *scale);
    void setScale(float scale);
    void setTPLvl(float tpLvl);
    void setLayer(s16 layer);
    void setCamera(u16 camBit);
    bool setCameraInfo(u16 camBit);
    void getLight(char *name, Vec *pos, Vec *dir, GXColor *color);
    void setLightInfo(bool dynamic);
    void setRotXZY(const Vec *rot);
    void setHookData(void *data);
    Mtx *getMatrix();
    void copyMatrix(Mtx m);
    HSF_OBJECT *getObjPtr(char *name);
    void setShadow();
    void constAttrSet(char *name);
    void constAttrReset(char *name);
    void resetShadow();
    void setShadowMap();
    void setShadowMapObj(char *name);
    void resetShadowMap();
    void shadowMapOffObj(char *name);
    void shadowOnObj(char *name);
    void shadowOffObj(char *name);
    void shadowOnlyObjOn(char *name);
    void shadowOnlyObjOff(char *name);
    Vec *getObjPos(char *name, Vec *pos);
    void setMotTime(float time);
    void setMotOverlayTime(float time);
    float getMotTime();
    float getMotOverlayTime();
    float getMotMaxTime();
    float getMotOverlayMaxTime();
    void setMotSpeed(float speed);
    bool isMotEnd();
    void calcMot();
    void resetMotOverlay();
    void setNoMot(char *name, unsigned int forceAttr);
    void setHook(char *name, HU3D_MODELID model);
    void setPosToObj(char *name, HU3D_MODELID model);
    static void SetInitAttr4000();
    static void SetInitAttr4041();

    static bool s_initAttr4000;
    static bool s_initAttr4041;
};

#endif
