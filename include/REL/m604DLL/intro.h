/* intro.h -- m604::CIntro (fn_1_8): the day opening's flying model. Size 0x34 */
#ifndef M604DLL_INTRO_H
#define M604DLL_INTRO_H

#include "REL/m604DLL/gameobject.h"
#include "REL/m604DLL/splash.h"
#include "REL/m604DLL/model.h"
#include "REL/m604DLL/singleton.h"
#include <memory>

namespace m604 {

class CIntro : public CGameObject, public CSingleton<CIntro> {
public:
    CIntro();
    virtual ~CIntro();
    virtual void on_new_mode(int mode);
    virtual void on_update();

    std::auto_ptr<CModel> m_model; /* 0x10 */
    std::auto_ptr<CSplash> m_eff;  /* 0x14 */
    Vec m_pos;                     /* 0x18 */
    Vec m_rot;                     /* 0x24 */
    float m_time;                  /* 0x30 */
};

} // namespace m604

#endif
