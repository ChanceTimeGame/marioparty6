/* input.h -- m624::CInput (input.cpp): what drives a runner: nothing for a player with a pad, or the computer player.
 * The names are ours: retail has no Id string here. */
#ifndef M624DLL_INPUT_H
#define M624DLL_INPUT_H

#include "REL/m624DLL/com_pad.h"
#include "REL/m624DLL/game.h"

namespace m624 {

class CPlayerRunner;

class CInput {
public:
    CInput(CPlayerRunner *player) : m_player(player) {}
    virtual ~CInput() {}       /* 0x08 */
    virtual void reset() {}    /* 0x0C */
    virtual void update() = 0; /* 0x10 */

    CPlayerRunner *m_player; /* 0x04 */
};

/* the MgPlayer reads the pad itself */
class CInputPad : public CInput {
public:
    CInputPad(CPlayerRunner *player) : CInput(player) {}
    virtual ~CInputPad();
    virtual void update();
};

/* Size 0x3C */
class CInputCom : public CInput {
public:
    CInputCom(CPlayerRunner *player);
    virtual ~CInputCom();
    virtual void reset();
    virtual void update();
    void updateCourse(const Vec *pos, Vec *dir); /* dir: the way to the next point of the course, length 1 or 0 */
    bool getObstaclePos(Vec *pos, float radius); /* the middle of the obstacles that are near */
    bool moveTo(const Vec *pos, float speed);

    void setTimer(int timer) { m_timer = timer; }

    const int &m_comDif; /* 0x08 */
    int m_point;         /* 0x0C the point of the course that it runs to */
    u8 m_groundF : 1;    /* 0x10 */
    CComPad m_pad;       /* 0x14 */
    int m_timer;         /* 0x38 frames that it stands after it landed */
};

} // namespace m624

#endif
