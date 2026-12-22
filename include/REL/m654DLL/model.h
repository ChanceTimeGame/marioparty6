/* model.h -- CModel (model.cpp): a Hu3D model with helpers. Size 2, no virtuals. */
#ifndef M654DLL_MODEL_H
#define M654DLL_MODEL_H

#include "REL/m654DLL/game.h"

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
    CModel(const CModel &src);

    void setAttr(unsigned int attr);
    void resetAttr(unsigned int attr);
    void setObjXform(OMOBJ *obj);
    void setPos(const Vec *pos);
    Vec *getPos(Vec *pos) const;
    void setRot(const Vec *rot);
    Vec *getRot(Vec *rot) const;
    void setRotY(float y);
    float getRotY() const;
    void setScale(const Vec *scale);
    void setScale(float scale);
    void setTPLvl(float tpLvl);
    void setLayer(s16 layer);
    void setCamera(u16 camBit);
    bool setCameraInfo(u16 camBit);
    void getLight(char *name, Vec *pos, Vec *dir, GXColor *color) const;
    int setLightInfo(bool dynamic); /* returns the number of lights */
    void setAmbColor(const Vec *color);
    void setHookData(void *data);
    Mtx *getMatrix();
    void setMatrix(Mtx m);
    HSF_OBJECT *getObjPtr(char *name) const;
    void setShadow();
    void constAttrOn(char *name);
    void constAttrOff(char *name);
    void resetShadow();
    void setShadowMap();
    void setShadowMapObj(char *name);
    void resetShadowMap();
    void shadowMapOffObj(char *name);
    void shadowOnObj(char *name);
    void shadowOffObj(char *name);
    void shadowOnlyObjOn(char *name);
    void shadowOnlyObjOff(char *name);
    Vec *getObjPos(char *name, Vec *pos) const;
    void setMotTime(float time);
    void setMotOverlayTime(float time);
    float getMotTime() const;
    float getMotOverlayTime() const;
    float getMotMaxTime() const;
    float getMotOverlayMaxTime() const;
    void setMotSpeed(float speed);
    bool isMotEnd() const;
    void calcMot();
    void resetMotOverlay();
    void setNoMot(char *name, unsigned int forceAttr);
    void setHook(char *name, HU3D_MODELID model);
    void setPosToObj(char *name, HU3D_MODELID model);
    static void SetInitAttr4000();
    static void SetInitAttr4041();

    static bool s_initAttr4000; /* new models get attribute 0x4000 */
    static bool s_initAttr4041; /* new models get 0x40000040 and 0x40000001 */
};

#endif
