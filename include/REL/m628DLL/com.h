/* com.h -- com.cpp: m628::CCom, what moves a player of the team; CComHuman, a pad; CComPlayer, a computer player. The names
 * are guesses. */
#ifndef M628DLL_COM_H
#define M628DLL_COM_H

#include "REL/m628DLL/com_pad.h"
#include "REL/m628DLL/input.h"

namespace m628 {

class CPlayer;

/* moves a player of the team. Size 0x44 */
class CCom {
public:
    CCom(CPlayer *player) : m_player(player), m_comPad(1, 0.0f) {}
    virtual ~CCom() {}
    virtual void on_update(CPadInput *pad) = 0; /* 0x0C */
    virtual void on_start() {}                  /* 0x10 */
    void update();

    CPadInput m_pad;   /* 0x04 */
    int m_18;          /* 0x18 not read or written */
    CPlayer *m_player; /* 0x1C */
    CComPad m_comPad;  /* 0x20 */
};

/* Size 0x48 */
class CComHuman : public CCom {
public:
    CComHuman(CPlayer *player);
    virtual ~CComHuman() {}
    virtual void on_update(CPadInput *pad);

private:
    int m_padNo; /* 0x44 */
};

/* runs to the corner with the fewest players and jumps over the beams. Size 0x70 */
class CComPlayer : public CCom {
public:
    typedef void (CComPlayer::*ProcFunc)(CPadInput *pad);

    CComPlayer(CPlayer *player, int level);
    virtual ~CComPlayer();
    virtual void on_start();
    virtual void on_update(CPadInput *pad);
    void procMove(CPadInput *pad);

private:
    bool isJump();
    Vec findGoal();
    void setProc(ProcFunc proc) { m_proc = proc; }

    Vec m_goal;           /* 0x44 */
    int m_area;           /* 0x50 the quarter of the field it is in */
    int m_goalArea;       /* 0x54 */
    unsigned int m_frame; /* 0x58 */
    float m_time;         /* 0x5C seconds */
    int m_level;          /* 0x60 */
    ProcFunc m_proc;      /* 0x64 */
};

} // namespace m628

#endif
