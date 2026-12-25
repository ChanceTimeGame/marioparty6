/* ev_bombhey.h -- m677::CEvBombhey (ev_bombhey.cpp): a Bob-omb falls beside the player and blows up. The names are guesses. Size 0x48. */
#ifndef M677DLL_EV_BOMBHEY_H
#define M677DLL_EV_BOMBHEY_H

#include "REL/m677DLL/count_down.h"
#include "REL/m677DLL/game_event.h"
#include "REL/m677DLL/model.h"
#include "REL/m677DLL/model_motion.h"
#include <memory>

namespace m677 {

class CEvBombhey : public CGameEvent {
public:
    typedef void (CEvBombhey::*ProcFunc)();

    CEvBombhey();
    virtual ~CEvBombhey();
    virtual void init();
    virtual bool isEnd();

private:
    enum { NUMBER_OF_BOMBHEY = 1 };
    enum { STATE_NONE, STATE_START, STATE_FALL, STATE_LAND, STATE_BLAST, STATE_END };

    struct BOMBHEY {
        std::auto_ptr<CModelMotion> model; /* 0x00 */
        std::auto_ptr<CModel> blast;       /* 0x04 */
        Vec pos;                           /* 0x08 */
        Vec rot;                           /* 0x14 y: the side of the player that it is on */
        float weight;                      /* 0x20 */
        float wait;                        /* 0x24 not used */
        float time;                        /* 0x28 seconds */
        int state;                         /* 0x2C */
    };

    void procStart();
    void procFall();
    void procBlast();
    void procWait();
    void updateBombhey();
    void setProc(ProcFunc proc) { m_proc = proc; }

    ProcFunc m_proc;               /* 0x04 */
    BOMBHEY m_bombhey[NUMBER_OF_BOMBHEY]; /* 0x10 */
    CCountDown m_timer;            /* 0x40 */
    CCountDown m_bombheyTimer;     /* 0x44 */
};

} // namespace m677

#endif
