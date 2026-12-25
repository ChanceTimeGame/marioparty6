/* ev_togezoh.h -- m677::CEvTogezoh (ev_togezoh.cpp): six Spinies fall on the player, one after the other. The names are guesses. Size 0x30. */
#ifndef M677DLL_EV_TOGEZOH_H
#define M677DLL_EV_TOGEZOH_H

#include "REL/m677DLL/count_down.h"
#include "REL/m677DLL/game_event.h"
#include "REL/m677DLL/model.h"
#include <memory>

namespace m677 {
/* one Spiny */
class CTogezoh {
public:
    CTogezoh(const CModel &model, int no);
    ~CTogezoh();
    void start(const Vec &pos);
    void update(int frame);

private:
    enum { STATE_WAIT, STATE_FALL, STATE_BOUND, STATE_END };

    void turn();

    std::auto_ptr<CModel> m_model; /* 0x00 */
    int m_no;                      /* 0x04 */
    Vec m_pos;                     /* 0x08 */
    Vec m_vel;                     /* 0x14 */
    Vec m_rot;                     /* 0x20 */
    Vec m_scale;                   /* 0x2C */
    float m_speedY;                /* 0x38 */
    float m_time;                  /* 0x3C seconds */
    float m_wait;                  /* 0x40 seconds */
    float m_angle;                 /* 0x44 the way that it bounces */
    int m_state;                   /* 0x48 */
};


class CEvTogezoh : public CGameEvent {
public:
    typedef void (CEvTogezoh::*ProcFunc)();

    enum { NUMBER_OF_TOGEZOH = 6 };

    CEvTogezoh();
    virtual ~CEvTogezoh();
    virtual void init();
    virtual bool isEnd();

private:
    void procStart();
    void procFall();
    void setProc(ProcFunc proc) { m_proc = proc; }

    ProcFunc m_proc;               /* 0x04 */
    std::auto_ptr<CModel> m_model; /* 0x10 */
    std::auto_ptr<CTogezoh> m_togezoh[NUMBER_OF_TOGEZOH]; /* 0x14 */
    int m_frame;                   /* 0x2C */
};

} // namespace m677

#endif
