/* thief.h -- m677::CThief: one of the six who take the coins away. The class is the first file's; this is what the
 * event of the stolen coins needs of it. The names are guesses. Size 0x7C. */
#ifndef M677DLL_THIEF_H
#define M677DLL_THIEF_H

#include "REL/m677DLL/cangle.h"
#include "REL/m677DLL/count_down.h"
#include "REL/m677DLL/game.h"
#include "REL/m677DLL/game_object.h"
#include "REL/m677DLL/model_motion.h"
#include <list>
#include <memory>

namespace m677 {

class CThief : public CGameObj {
public:
    typedef void (CThief::*ProcFunc)();

    CThief();
    virtual ~CThief();
    virtual void on_update();

    void add(const Vec &goal, float speed);
    void procWalk();
    void procCarry();
    void setProc(ProcFunc proc) { m_proc = proc; }
    Vec getPos() const { return m_pos; }
    bool isArrived() const { return m_goal.empty(); }

    ProcFunc m_proc;                     /* 0x10 */
    std::auto_ptr<CModelMotion> m_model; /* 0x1C */
    Vec m_pos;                           /* 0x20 */
    Vec m_next;                          /* 0x2C */
    Vec m_vel;                           /* 0x38 */
    std::list<Vec> m_goal;               /* 0x44 */
    CAngle<float> m_angle;               /* 0x50 */
    float m_goalAngle;                   /* 0x60 */
    float m_turn;                        /* 0x64 */
    float m_speed;                       /* 0x68 */
    float m_walkSpeed;                   /* 0x6C */
    float m_place;                       /* 0x70 degrees, its place in the circle */
    bool m_arriveF;                      /* 0x74 */
    bool m_turnF;                        /* 0x75 */
    CCountDown m_dust;                   /* 0x78 */
};

} // namespace m677

#endif
