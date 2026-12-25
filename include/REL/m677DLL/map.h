/* map.h -- m677::CMap (map.cpp): the stage. Size 0x2C. */
#ifndef M677DLL_MAP_H
#define M677DLL_MAP_H

#include "REL/m677DLL/game_object.h"
#include "REL/m677DLL/model_motion.h"
#include "REL/m677DLL/singleton.h"
#include <memory>

namespace m677 {

class CPart3D4C;

class CMap : public CSingleton<CMap>, public CGameObj {
public:
    CMap();
    virtual ~CMap();
    virtual void on_update();
    CModelMotion &getMotion() { return m_motion; }
    CModelMotion &getModel() { return getMotion(); }

private:
    void setLight();

    CModel m_model;                  /* 0x10 */
    CModel m_backModel;              /* 0x12 */
    CModelMotion m_motion;           /* 0x14 */
    std::auto_ptr<CPart3D4C> m_28;   /* 0x28 */
};

} // namespace m677

#endif
