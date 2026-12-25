/* ev_coins_get.h -- m677::CEvCoinsGet (ev_coins_get.cpp): coins fall and the player gets them. Size 0x478. */
#ifndef M677DLL_EV_COINS_GET_H
#define M677DLL_EV_COINS_GET_H

#include "REL/m677DLL/count_down.h"
#include "REL/m677DLL/game_event.h"
#include "REL/m677DLL/model.h"
#include <memory>

namespace m677 {

class CEvCoinsGet : public CGameEvent {
public:
    typedef void (CEvCoinsGet::*ProcFunc)();

    CEvCoinsGet();
    virtual ~CEvCoinsGet();
    virtual void init();
    virtual bool isEnd();

private:
    enum { COIN_FALL = 1 };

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
    void procStart();
    void procGlad();
    void procFall();
    void procEnd();
    void setProc(ProcFunc proc) { m_proc = proc; }

    ProcFunc m_proc;    /* 0x004 */
    CCoin m_coin[20];   /* 0x010 */
    int m_frame;        /* 0x470 */
    CCountDown m_timer; /* 0x474 */
};

} // namespace m677

#endif
