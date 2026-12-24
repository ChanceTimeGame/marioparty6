/* bar.h -- m610::CBar (obstacle.cpp): the turning bars and what they touch. The names are guesses. */
#ifndef M610DLL_BAR_H
#define M610DLL_BAR_H

#include "REL/m610DLL/game_object.h"
#include "REL/m610DLL/hit.h"
#include "REL/m610DLL/model.h"
#include <memory>

namespace m610 {

/* a bar that a cart can touch. Size 0x38 */
class CBarHit {
public:
    CBarHit() : m_hit(HIT_BAR, this) {}

    CHitObj m_hit; /* 0x00 */
    Vec m_start;   /* 0x20 */
    Vec m_end;     /* 0x2C */
};

/* Size 0x28 */
class CBar : public CGameObj {
public:
    CBar(CModel *model);
    virtual ~CBar();
    virtual void on_update();

private:
    enum { BAR_MAX = 5 };

    std::auto_ptr<CModel> m_model;         /* 0x10 */
    std::auto_ptr<CBarHit> m_hit[BAR_MAX]; /* 0x14 */
};

} // namespace m610

#endif
