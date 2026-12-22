/* winner.h -- m653::CWinner (winner.cpp): the winner on its cart, shown after the end of the game. The names are guesses.
 * Size 0x7C */
#ifndef M653DLL_WINNER_H
#define M653DLL_WINNER_H

#include "REL/m653DLL/ctrl_point.h"
#include "REL/m653DLL/game_object.h"
#include "REL/m653DLL/model.h"
#include "REL/m653DLL/p_chara.h"
#include <memory>

namespace m653 {

class CWinner : public CGameObj {
public:
    CWinner(CModel *body, CModel *wheel, CPlayerChara *chara);
    void setPos(const Vec &pos);
    virtual void on_update();
    virtual ~CWinner();

private:
    enum { NUMBEROF_WHEEL = 6 };

    Mtx m_mtx;                                     /* 0x10 */
    std::auto_ptr<CModel> m_body;                  /* 0x40 */
    std::auto_ptr<CModel> m_wheel[NUMBEROF_WHEEL]; /* 0x44 */
    std::auto_ptr<CPlayerChara> m_chara;           /* 0x5C */
    CCtrlPoint m_point;                            /* 0x60 */
};

} // namespace m653

#endif
