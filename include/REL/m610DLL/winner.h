/* winner.h -- m610::CWinner (winner.cpp): the winner's ride at the end. The names are guesses. */
#ifndef M610DLL_WINNER_H
#define M610DLL_WINNER_H

#include "REL/m610DLL/game_object.h"
#include "REL/m610DLL/model.h"
#include "REL/m610DLL/p_chara.h"

namespace m610 {

/* Size 0x7C */
class CWinner : public CGameObj {
public:
    CWinner(CModel *body, CModel *wheel, CPlayerChara *chara);
    virtual ~CWinner();
    virtual void on_update();
    void setPos(const Vec &pos);

private:
    u8 m_unk10[0x6C]; /* 0x10 */
};

} // namespace m610

#endif
