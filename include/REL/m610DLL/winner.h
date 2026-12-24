/* winner.h -- m610::CWinner (winner.cpp): the winner on its cart, shown after the end of the game. The names
 * are guesses. */
#ifndef M610DLL_WINNER_H
#define M610DLL_WINNER_H

#include "REL/m610DLL/ctrl_point.h"
#include "REL/m610DLL/game_object.h"
#include "REL/m610DLL/model.h"
#include "REL/m610DLL/p_chara.h"
#include <memory>

namespace m610 {

/* Size 0x7C */
class CWinner : public CGameObj {
public:
    CWinner(CModel *body, CModel *wheel, CPlayerChara *chara);
    virtual ~CWinner();
    virtual void on_update();
    void setPos(const Vec &pos);

private:
    enum { NUMBEROF_WHEEL = 6 };

    Mtx m_mtx;                                     /* 0x10 */
    CCtrlPoint m_point;                            /* 0x40 what the camera looks at */
    std::auto_ptr<CModel> m_body;                  /* 0x5C */
    std::auto_ptr<CModel> m_wheel[NUMBEROF_WHEEL]; /* 0x60 the last three are on the right */
    std::auto_ptr<CPlayerChara> m_chara;           /* 0x78 */
};

} // namespace m610

#endif
