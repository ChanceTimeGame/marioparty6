/* ev_wanwan.h -- m677::CEvWanwan (ev_wanwan.cpp): a Chain Chomp chases the player round the stage and out of it. The names are guesses. Size 0x80. */
#ifndef M677DLL_EV_WANWAN_H
#define M677DLL_EV_WANWAN_H

#include "REL/m677DLL/cangle.h"
#include "REL/m677DLL/count_down.h"
#include "REL/m677DLL/game_event.h"
#include "REL/m677DLL/model_motion.h"
#include "REL/m677DLL/path.h"
#include <memory>
#include <vector>

namespace m677 {

class CEvWanwan : public CGameEvent {
public:
    typedef void (CEvWanwan::*ProcFunc)();

    CEvWanwan();
    virtual ~CEvWanwan();
    virtual void init();
    virtual bool isEnd();

private:
    enum { STATE_START, STATE_APPEAR, STATE_RUN };

    void procStart();
    void procWait();
    void procRun();
    void procEnd();
    void move();
    void makeRightWay(std::vector<Vec> &way);
    void makeLeftWay(std::vector<Vec> &way);
    bool isNear(const Vec &pos1, const Vec &pos2);
    void updateEffect();
    void setProc(ProcFunc proc) { m_proc = proc; }

    ProcFunc m_proc;               /* 0x04 */
    std::auto_ptr<CModelMotion> m_model; /* 0x10 */
    std::vector<Vec> m_way;        /* 0x14 the Chain Chomp's */
    std::vector<Vec> m_20;         /* 0x20 not used */
    CPath m_path;                  /* 0x2C */
    int m_state;                   /* 0x58 */
    float m_motTime;               /* 0x5C */
    CCountDown m_seTimer;          /* 0x60 */
    CCountDown m_rumbleTimer;      /* 0x64 */
    CAngle<float> m_angle;         /* 0x68 */
    float m_goalAngle;             /* 0x78 */
    CCountDown m_timer;            /* 0x7C */
};

} // namespace m677

#endif
