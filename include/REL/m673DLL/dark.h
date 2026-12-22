/* dark.h -- dark.cpp: the dark. The scene is drawn lit, CSceneCopy keeps its picture, CDark paints over it, and the
 * CLights show the picture again. */
#ifndef M673DLL_DARK_H
#define M673DLL_DARK_H

#include "REL/m673DLL/event_hm.h"
#include "REL/m673DLL/game_object2.h"
#include "REL/m673DLL/light.h"
#include "REL/m673DLL/singleton.h"
#include <memory>

namespace m673 {

/* the model of a lamp's cone. Size 0x44 */
class CLampModel : public CGameObj {
public:
    typedef void (CLampModel::*ProcFunc)();

    CLampModel(const CModel &model, const Vec &pos, bool centerF);
    virtual ~CLampModel();
    virtual void on_update();
    void onOpen(const CEvent *event);
    void onClose(const CEvent *event);
    void onHalf(const CEvent *event);
    void procIdle();
    void procOpen();
    void procClose();
    void procHalf();
    void setProc(ProcFunc proc) { m_proc = proc; }

public:
    Vec m_pos;                     /* 0x10 */
    std::auto_ptr<CModel> m_model; /* 0x1C */
    bool m_centerF;                /* 0x20 */
    float m_size;                  /* 0x24 */
    float m_sizeMax;               /* 0x28 */
    float m_time;                  /* 0x2C the motion's */
    CEventHM m_event;              /* 0x30 */
    ProcFunc m_proc;               /* 0x38 */
};

/* the light of a lamp on the floor. Size 0x40 */
class CLampLight : public CGameObj {
public:
    typedef void (CLampLight::*ProcFunc)();

    CLampLight(const Vec &pos, bool centerF);
    virtual ~CLampLight();
    virtual void on_update();
    void onClose(const CEvent *event);
    void onOpen(const CEvent *event);
    void onHalf(const CEvent *event);
    void procIdle();
    void procOpen();
    void procClose();
    void procHalf();
    void setProc(ProcFunc proc) { m_proc = proc; }

    Vec m_pos;                     /* 0x10 */
    std::auto_ptr<CLight> m_light; /* 0x1C */
    bool m_centerF;                /* 0x20 */
    float m_size;                  /* 0x24 */
    float m_sizeMax;               /* 0x28 */
    CEventHM m_event;              /* 0x2C */
    ProcFunc m_proc;               /* 0x34 */
};

/* the light of the whole stage. Size 0x38 */
class CStageLight : public CGameObj {
public:
    typedef void (CStageLight::*ProcFunc)();

    CStageLight();
    virtual ~CStageLight();
    virtual void on_update();
    void onClose(const CEvent *event);
    void onOpen(const CEvent *event);
    void procIdle();
    void procOpen();
    void procClose();
    void setProc(ProcFunc proc) { m_proc = proc; }

public:
    int m_unused[3];               /* 0x10 not read or written */
    std::auto_ptr<CLight> m_light; /* 0x1C */
    float m_level;                 /* 0x20 */
    CEventHM m_event;              /* 0x24 */
    ProcFunc m_proc;               /* 0x2C */
};

/* Size 0x96060 */
class CSceneCopy : public CSingleton<CSceneCopy>, public CHookObj {
public:
    enum { WIDTH = 640, HEIGHT = 480 };

    CSceneCopy();
    virtual ~CSceneCopy();
    virtual void on_update();
    virtual void draw(Mtx *mtx);
    void onShow(const CEvent *event);
    void onHide(const CEvent *event);
    void loadTex(GXTexMapID id) const
    {
        const GXTexObj &src = m_texObj;
        GXTexObj texObj = src;
        GXLoadTexObj(&texObj, id);
    }

private:
    GXTexObj m_texObj;                                            /* 0x14 */
    u8 m_tex[WIDTH * HEIGHT * 2] __attribute__((aligned(32))); /* 0x40 */
    bool m_showF;                                                 /* 0x96040 written, never read */
    CEventHM m_event;                                             /* 0x96044 */
};

/* a colour over the whole screen. Size 0x18 */
class CDark : public CHookObj {
public:
    CDark(const GXColor &color);
    virtual ~CDark();
    virtual void on_update();
    virtual void draw(Mtx *mtx);

public:
    GXColor m_color; /* 0x14 */
};

} // namespace m673

#endif
