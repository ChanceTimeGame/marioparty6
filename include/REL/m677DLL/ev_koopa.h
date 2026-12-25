/* ev_koopa.h -- m677::CEvKoopa (ev_koopa.cpp): the host falls into the hole. Size 0x1C. */
#ifndef M677DLL_EV_KOOPA_H
#define M677DLL_EV_KOOPA_H

#include "REL/m677DLL/count_down.h"
#include "REL/m677DLL/game_event.h"
#include "REL/m677DLL/spot.h"
#include <memory>

namespace m677 {

class CEvKoopa : public CGameEvent {
public:
    typedef void (CEvKoopa::*ProcFunc)();

    CEvKoopa();
    virtual ~CEvKoopa();
    virtual void init();
    virtual bool isEnd();
    virtual void close();
    virtual bool isCloseEnd();

private:
    /* size 0x14 */
    struct CFall {
        CFall();
        bool update();

        Vec pos;    /* 0x00 */
        float vel;  /* 0x0C */
        float goal; /* 0x10 the height at which the fall ends */
    };

    void procCamera();
    void procSpot();
    void procSurprise();
    void procFall();
    void procCloseStart();
    void procCloseSpot();
    void procCloseWait();
    void setProc(ProcFunc proc) { m_proc = proc; }

    ProcFunc m_proc;              /* 0x04 */
    CCountDown m_timer;           /* 0x10 */
    std::auto_ptr<CFall> m_fall;  /* 0x14 */
    std::auto_ptr<CSpot> m_spot;  /* 0x18 */
};

} // namespace m677

#endif
