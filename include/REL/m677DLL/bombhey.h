/* bombhey.h -- m677::CBombhey (bombhey.cpp): a Bob-omb that walks to a list of places. The event of the stolen
 * coins makes six; the Bob-omb of ev_bombhey.cpp has its own code. The names are guesses. Size 0x7C. */
#ifndef M677DLL_BOMBHEY_H
#define M677DLL_BOMBHEY_H

#include "REL/m677DLL/cangle.h"
#include "REL/m677DLL/count_down.h"
#include "REL/m677DLL/game_object.h"
#include "REL/m677DLL/model_motion.h"
#include "REL/m677DLL/util.h"
#include <list>
#include <memory>

namespace m677 {

class CBombhey : public CGameObj {
public:
    enum { ID = 0xC };

    typedef void (CBombhey::*ProcFunc)();

    CBombhey();
    virtual ~CBombhey();
    virtual void on_update();

    void procIdle();
    void procTurn();
    void procCharge();
    void addPath(Vec pos, float speed);
    void setProc(ProcFunc proc) { m_proc = proc; }

    Vec getPos() const { return m_pos; }
    void setPos(Vec pos) { CopyVec(m_pos, pos); }
    bool isArrived() const { return m_path.empty(); }

private:
    bool walk();
    bool turn();
    void setAngle(float angle, float speed);
    double getDistance(Vec pos1, Vec pos2);
    void updateDir();
    void updateTarget();

public:
    ProcFunc m_proc;                       /* 0x10 */
    std::auto_ptr<CModelMotion> m_model;   /* 0x1C */
    Vec m_pos;                             /* 0x20 */
    Vec m_target;                          /* 0x2C */
    Vec m_dir;                             /* 0x38 */
    std::list<Vec> m_path;                 /* 0x44 */
    CAngle<float> m_angle;                 /* 0x50 */
    float m_goalAngle;                     /* 0x60 */
    float m_turnSpeed;                     /* 0x64 not used */
    float m_speed;                         /* 0x68 */
    float m_chargeSpeed;                   /* 0x6C */
    float m_side;                          /* 0x70 the side of the player that it goes to */
    bool m_arrivedF;                       /* 0x74 */
    bool m_turnedF;                        /* 0x75 */
    CCountDown m_dustTimer;                /* 0x78 */
};

} // namespace m677

#endif
