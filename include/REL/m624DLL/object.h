/* object.h -- man_object.cpp's classes: m624::CObjectMan, and m624::CObject, a drawn object with a handle. */
#ifndef M624DLL_OBJECT_H
#define M624DLL_OBJECT_H

#include "REL/m624DLL/game.h"
#include "REL/m624DLL/gameobject.h"
#include "REL/m624DLL/handle.h"
#include "REL/m624DLL/model.h"
#include "REL/m624DLL/singleton.h"
#include "REL/m624DLL/tlink.h"

namespace m624 {

/* Size 0x14 */
class CObjectMan : public CGameObject, public CSingleton<CObjectMan> {
public:
    CObjectMan(CHandleMan *handleMan);
    virtual ~CObjectMan();
    virtual void on_new_mode(int mode);
    virtual void on_update();

    CHandleMan *m_handleMan; /* 0x10 */
};

/* Size 0x14 */
class CObject : public TLinkItem<CObject>, public CModel {
public:
    virtual ~CObject();        /* 0x08 */
    static void UpdateAll();
    static void Update(CObject *object);
    virtual void update();     /* 0x0C */
    static void Hook(HU3D_MODEL *modelP, Mtx *mtx);
    static void StartAll();
    static void FinishAll();
    static void Start(CObject *object);
    static void Finish(CObject *object);
    static void Close();
    CObject();
    virtual void draw(Mtx *mtx) {} /* 0x10 */
    virtual void onStart() {}      /* 0x14 */
    virtual void onFinish() {}     /* 0x18 */
    int getHandle();
    static CObject *GetHandlePtr(int handle);

    static TLinkList<CObject> list;
    static CHandleMan *handleMan;

    int m_handle; /* 0x10 */
};

} // namespace m624

#endif
