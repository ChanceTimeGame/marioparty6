/* model_obj.h -- model_obj.cpp: m624::CModelObj, an object with a handle, updated from a list and drawn by a model hook,
 * and m624::CModelObjMan, their manager. The names are ours. */
#ifndef M624DLL_MODEL_OBJ_H
#define M624DLL_MODEL_OBJ_H

#include "REL/m624DLL/gameobject.h"
#include "REL/m624DLL/handle.h"
#include "REL/m624DLL/model.h"
#include "REL/m624DLL/singleton.h"

namespace m624 {

/* Size 0x14 */
class CModelObjMan : public CGameObject, public CSingleton<CModelObjMan> {
public:
    CModelObjMan(CHandleMan *handleMan);
    virtual ~CModelObjMan();
    virtual void on_new_mode(int mode);
    virtual void on_update();

    CHandleMan *m_handleMan; /* 0x10 */
};

/* Size 0x14 */
class CModelObj : public CLinkNode {
public:
    CModelObj();
    u32 getHandle();
    static CModelObj *GetHandlePtr(u32 handle); /* NULL when the object is gone */

    CModel m_hookModel;               /* 0x08 */
    virtual ~CModelObj();             /* 0x08 */
    virtual void on_update();         /* 0x0C */
    virtual void on_draw(Mtx *mtx) {} /* 0x10 */
    virtual void on_start() {}        /* 0x14 mode 1 */
    virtual void on_finish() {}       /* 0x18 mode 3 */
    u32 m_handle;                     /* 0x10 */
};

} // namespace m624

#endif
