/* ev_coins_stolen.h -- m677::CEvCoinsStolen (ev_coins_stolen.cpp): coins fall, and six thieves take most of them away. Size 0x76C. */
#ifndef M677DLL_EV_COINS_STOLEN_H
#define M677DLL_EV_COINS_STOLEN_H

#include "REL/m677DLL/count_down.h"
#include "REL/m677DLL/game_event.h"
#include "REL/m677DLL/model.h"
#include "REL/m677DLL/bombhey.h"
#include <memory>

namespace m677 {

class CEvCoinsStolen : public CGameEvent {
public:
    typedef void (CEvCoinsStolen::*ProcFunc)();

    CEvCoinsStolen();
    virtual ~CEvCoinsStolen();
    virtual void init();
    virtual bool isEnd();

private:
    enum { COIN_FALL = 1, COIN_JUMP, COIN_CARRY };
    enum { BOMBHEY_INIT, BOMBHEY_COME, BOMBHEY_WAIT, BOMBHEY_TAKE, BOMBHEY_LEAVE };

    /* size 0x38 */
    struct CCoin {
        std::auto_ptr<CModel> model; /* 0x00 */
        Vec pos;                     /* 0x04 */
        Vec rot;                     /* 0x10 */
        Vec vel;                     /* 0x1C */
        int mode;                    /* 0x28 */
        float time;                  /* 0x2C seconds of the fall */
        float delay;                 /* 0x30 */
        bool moveF;                  /* 0x34 */
    };

    void updateCoin();
    void updateDust();
    void procStart();
    void procFall();
    void procLand();
    void procShock();
    void procCome();
    void procGather();
    void procFight();
    void procTake();
    void procLeave();
    void procEnd();
    void moveBombhey(int mode);
    void jumpCoin(int no);
    void comeBombhey(CBombhey &bombhey, int no);
    void leaveBombhey(CBombhey &bombhey, int no);
    void setProc(ProcFunc proc) { m_proc = proc; }

    ProcFunc m_proc;     /* 0x004 */
    CCoin m_coin[20];    /* 0x010 */
    CBombhey m_bombhey[6];   /* 0x470 */
    int m_frame;         /* 0x758 */
    bool m_dustF;        /* 0x75C */
    int m_coinNo;        /* 0x760 */
    CCountDown m_timer;  /* 0x764 */
    CCountDown m_dust;   /* 0x768 */
};

} // namespace m677

#endif
