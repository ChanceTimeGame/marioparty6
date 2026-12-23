/* screen.h -- screen.cpp: what is drawn over or before the whole scene. The names are guesses. */
#ifndef M634DLL_SCREEN_H
#define M634DLL_SCREEN_H

#include "REL/m634DLL/effect_obj.h"
#include "REL/m634DLL/model.h"
#include "REL/m634DLL/singleton.h"
#include <memory>

namespace m634 {

/* what camera 0 has drawn, as a texture. Size 0x96040 */
class CSceneCopy : public CSingleton<CSceneCopy>, public CHookEffect {
public:
    enum { WIDTH = 640, HEIGHT = 480 };

    CSceneCopy();
    virtual ~CSceneCopy();
    virtual void on_update();
    virtual void draw(Mtx *mtx);
    void loadTex(GXTexMapID id) const
    {
        const GXTexObj &src = m_texObj;
        GXTexObj texObj = src;
        GXLoadTexObj(&texObj, id);
    }

private:
    GXTexObj m_texObj;                                          /* 0x14 */
    u8 m_tex[WIDTH * HEIGHT * 2] __attribute__((aligned(32))); /* 0x40 */
};

/* clears the depth after camera 0's scene. Size 0x14 */
class CDepthClear : public CHookEffect {
public:
    CDepthClear();
    virtual void on_update();
    virtual void draw(Mtx *mtx);
    virtual void onGame(int type);
};

/* the scene of camera 0 on a wall of camera 1's. Size 0x14 */
class CScenePanel : public CHookEffect {
public:
    CScenePanel();
    virtual void on_update();
    virtual void draw(Mtx *mtx);
    virtual void onGame(int type);
};

/* a picture in front of camera 0, that lights up when furniture 1 is broken. Size 0x1C */
class CPicture : public CHookEffect {
public:
    CPicture(ANIMDATA *anim);
    virtual void on_update();
    virtual void draw(Mtx *mtx);

private:
    ANIMDATA *m_anim; /* 0x14 */
    int m_lightF;     /* 0x18 */
};

/* a model that only writes the depth, so that it hides what comes after it. Size 0x18 */
class CMaskModel : public CEffectObj {
public:
    CMaskModel(unsigned int dataNum, int clearLayer, int layer);
    virtual ~CMaskModel();
    virtual void on_update();
    void setMaterial(HU3D_DRAW_OBJ *drawObj, HSF_MATERIAL *material);
    void clearDepth(Mtx *mtx);

private:
    std::auto_ptr<CModel> m_model;      /* 0x10 */
    std::auto_ptr<CModel> m_clearModel; /* 0x14 its hook clears the depth */
};

} // namespace m634

#endif
