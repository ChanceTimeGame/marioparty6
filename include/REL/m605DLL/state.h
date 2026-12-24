/* state.h -- m605::CState (state.cpp): what a player does, one object for each action. The names of the states are retail's.
 */
#ifndef M605DLL_STATE_H
#define M605DLL_STATE_H

#include "REL/m605DLL/game.h"

namespace m605 {

class CPlayer;

enum {
    STATE_IDLE,
    STATE_KYORO,
    STATE_BIKKURI,
    STATE_JUMP,
    STATE_FALL,
    STATE_RUN,
    STATE_HIT,
    STATE_DIE,
    STATE_STUMBLE,
    STATE_STANDUP,
    STATE_WALK,
    STATE_VICTORY
};

/* Size 8 */
class CState {
public:
    CState(int no) : m_no(no) {}
    virtual ~CState() {}
    virtual void start(CPlayer *player) {}
    virtual void update(CPlayer *player) {}
    virtual void end(CPlayer *player) {}
    const char *getName();
    void begin(CPlayer *player) { start(player); }
    void run(CPlayer *player) { update(player); }
    void finish(CPlayer *player) { end(player); }
    int getNo() const { return m_no; }

    int m_no; /* 0x4 */
};

class CStateIdle : public CState {
public:
    CStateIdle(int no = STATE_IDLE) : CState(no) {}
    virtual void start(CPlayer *player);
    virtual void update(CPlayer *player);
};

/* looks around */
class CStateKyoro : public CStateIdle {
public:
    CStateKyoro() {} /* its number stays STATE_IDLE */
    virtual void start(CPlayer *player);
};

/* the ball has come down */
class CStateBikkuri : public CStateIdle {
public:
    CStateBikkuri() {} /* the same */
    virtual void start(CPlayer *player);
};

class CStateJump : public CState {
public:
    CStateJump() : CState(STATE_JUMP) {}
    virtual void start(CPlayer *player);
    virtual void update(CPlayer *player);
};

/* Size 0xC */
class CStateFall : public CState {
public:
    CStateFall() : CState(STATE_FALL) {}
    virtual void start(CPlayer *player);
    virtual void update(CPlayer *player);

    int m_time; /* 0x8 frames on the ground */
};

/* Size 0xC */
class CStateRun : public CState {
public:
    CStateRun() : CState(STATE_RUN) {}
    virtual void start(CPlayer *player);
    virtual void update(CPlayer *player);

    float m_groundTime; /* 0x8 when it was last on the ground */
};

/* Size 0xC */
class CStateStumble : public CState {
public:
    CStateStumble() : CState(STATE_STUMBLE) {}
    virtual void start(CPlayer *player);
    virtual void update(CPlayer *player);

    int m_time; /* 0x8 */
};

/* Size 0xC */
class CStateStandup : public CState {
public:
    CStateStandup() : CState(STATE_STANDUP) {}
    virtual void start(CPlayer *player);
    virtual void update(CPlayer *player);

    int m_time; /* 0x8 */
};

class CStateHit : public CState {
public:
    CStateHit() : CState(STATE_HIT) {}
    virtual void start(CPlayer *player);
    virtual void update(CPlayer *player);
};

/* Size 0xC */
class CStateDie : public CState {
public:
    CStateDie() : CState(STATE_DIE) {}
    virtual void start(CPlayer *player);
    virtual void update(CPlayer *player);

    float m_scale; /* 0x8 it is flattened */
};

/* to its place in the goal */
class CStateWalk : public CState {
public:
    CStateWalk() : CState(STATE_WALK) {}
    virtual void start(CPlayer *player);
    virtual void update(CPlayer *player);
};

} // namespace m605

#endif
