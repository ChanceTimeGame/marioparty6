/* score.h -- m604::CScore: the players' score boxes. */
#ifndef M604DLL_SCORE_H
#define M604DLL_SCORE_H

#include "REL/m604DLL/gameobject.h"
#include "REL/m604DLL/singleton.h"

namespace m604 {

class CScore : public CGameObject, public CSingleton<CScore> {
public:
    CScore();
    virtual ~CScore();
    virtual void on_new_mode(int mode);
    virtual void on_update();
    void dispOn();

    int m_unk10[8];
};

} // namespace m604

#endif
