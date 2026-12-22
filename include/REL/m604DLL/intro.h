/* intro.h -- m604::CIntro (intro.cpp): the model that crosses the start line before the game and leaves to the
 * left. The name is ours. Size 0x34 */
#ifndef M604DLL_INTRO_H
#define M604DLL_INTRO_H

#include "REL/m604DLL/gameobject.h"
#include "REL/m604DLL/model.h"
#include "REL/m604DLL/singleton.h"
#include <memory>

namespace m604 {

class CSplash;

class CIntro : public CGameObject, public CSingleton<CIntro> {
public:
    CIntro();
    virtual ~CIntro();
    Vec getPos();
    virtual void on_new_mode(int mode);
    virtual void on_update();

    std::auto_ptr<CModel> m_model; /* 0x10 */
    std::auto_ptr<CSplash> m_dust;   /* 0x14 */
    Vec m_pos;                     /* 0x18 */
    Vec m_rot;                     /* 0x24 */
    float m_time;                  /* 0x30 seconds */
};

} // namespace m604

#endif
