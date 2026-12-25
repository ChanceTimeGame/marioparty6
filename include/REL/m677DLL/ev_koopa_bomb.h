/* ev_koopa_bomb.h -- m677::CEvKoopaBomb (ev_koopa_bomb.cpp): a bomb falls between the player and the host. Size 0x4C. */
#ifndef M677DLL_EV_KOOPA_BOMB_H
#define M677DLL_EV_KOOPA_BOMB_H

#include "REL/m677DLL/count_down.h"
#include "REL/m677DLL/game_event.h"
#include "REL/m677DLL/model.h"
#include <memory>
#include <vector>

namespace m677 {

class CEvKoopaBomb : public CGameEvent {
public:
    typedef void (CEvKoopaBomb::*ProcFunc)();

    CEvKoopaBomb();
    virtual ~CEvKoopaBomb();
    virtual void init();
    virtual bool isEnd();
    virtual void close();

private:
    void playBombSe();
    void procStart();
    void procFall();
    void procLand();
    void procLook();
    void procExplode();
    void procBurn();
    void procBlack();
    void procEnd();
    void setProc(ProcFunc proc) { m_proc = proc; }

    ProcFunc m_proc;                   /* 0x04 */
    std::auto_ptr<CModel> m_bomb;      /* 0x10 */
    std::auto_ptr<CModel> m_explosion; /* 0x14 */
    Vec m_pos;                         /* 0x18 */
    Vec m_scale;                       /* 0x24 */
    int m_30;                          /* 0x30 only written */
    int m_frame;                       /* 0x34 */
    float m_gravity;                   /* 0x38 */
    CCountDown m_timer;                /* 0x3C */
    std::vector<int> m_seFrame;        /* 0x40 */
};

} // namespace m677

#endif
