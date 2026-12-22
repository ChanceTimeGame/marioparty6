/* stage.h -- provisional */
#ifndef M624DLL_STAGE_H
#define M624DLL_STAGE_H

#include "REL/m624DLL/enemy.h"
#include "REL/m624DLL/gameobject.h"
#include "REL/m624DLL/lerp.h"
#include "REL/m624DLL/model.h"
#include "REL/m624DLL/singleton.h"

namespace m624 {

class CStage : public CGameObject, public CSingleton<CStage> {
public:
    CStage();
    virtual ~CStage();
    virtual void on_new_mode(int mode);
    virtual void on_update();
    void lean();
    void shake();

    CModel m_model[8];     /* 0x10 */
    CLerp<float> m_lean;   /* 0x20 */
    CLerp<float> m_shake;  /* 0x34 */
    bool m_leanF;          /* 0x48 */
    CEnemyMan m_enemyMan;  /* 0x4C */
};

} // namespace m624

#endif
