/* com.h -- com.cpp: m672::CCom, what steers a player; CComHuman, a pad; CComPlayer, the computer player. The names are
 * guesses. */
#ifndef M672DLL_COM_H
#define M672DLL_COM_H

#include "REL/m672DLL/com_pad.h"
#include "REL/m672DLL/util.h"

namespace m672 {

class CPlayer;

/* what a player does this frame. Size 0x1C */
struct CInput {
    float m_x;     /* 0x00 the stick, normalized */
    float m_y;     /* 0x04 */
    float m_power; /* 0x08 its length */
    int m_btnDown; /* 0x0C */
    int m_btn;     /* 0x10 */
    int m_turn;    /* 0x14 which way the stick is turned while the player is dizzy, -1 when it is not */
    int m_18;      /* 0x18 not read or written here */
};

/* Size 0x48 */
class CCom {
public:
    CCom(CPlayer *player) : m_player(player), m_pad(1, 0.0f) {}
    virtual ~CCom() {}
    virtual void on_update(CInput *input) = 0;
    virtual void on_start() {}
    void update();

    CInput m_input;    /* 0x04 */
    CPlayer *m_player; /* 0x20 */
    CComPad m_pad;     /* 0x24 */
};

/* Size 0x54 */
class CComHuman : public CCom {
public:
    CComHuman(CPlayer *player);
    virtual void on_update(CInput *input);

    float m_wave;      /* 0x48 degrees; a dizzy player's stick swings */
    float m_waveSpeed; /* 0x4C */
    int m_padNo;       /* 0x50 */
};

/* Size 0x70 */
class CComPlayer : public CCom {
public:
    typedef void (CComPlayer::*ProcFunc)(CInput *input);

    CComPlayer(CPlayer *player, int level);
    virtual ~CComPlayer();
    virtual void on_update(CInput *input);
    virtual void on_start();
    void procIdle(CInput *input);
    void procRun(CInput *input);
    void setProc(ProcFunc proc) { m_proc = proc; }
    void setGoal(); /* chooses the next place to run to */

    float m_wave;      /* 0x48 degrees; it does not run straight */
    float m_waveSpeed; /* 0x4C */
    int m_level;       /* 0x50 */
    Vec m_goal;        /* 0x54 */
    float m_time;      /* 0x60 seconds since the last goal */
    ProcFunc m_proc;   /* 0x64 */
};

} // namespace m672

#endif
