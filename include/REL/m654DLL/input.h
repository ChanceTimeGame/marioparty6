/* input.h -- m654::CInput (input.cpp): what drives a player during the game: the pad (nothing to do: the player's MGPLAYER
 * reads it) or the computer player. The names are guesses. */
#ifndef M654DLL_INPUT_H
#define M654DLL_INPUT_H

#include "REL/m654DLL/com_pad.h"
#include "REL/m654DLL/game.h"

namespace m654 {

class CPlayer;

/* Size 8 */
class CInput {
public:
    CInput(CPlayer *player) : m_player(player) {}
    virtual ~CInput() {}       /* 0x08 */
    virtual void start() {}    /* 0x0C the player gets the control (back) */
    virtual void update() = 0; /* 0x10 */

    CPlayer *m_player; /* 0x04 */
};

class CInputPad : public CInput {
public:
    CInputPad(CPlayer *player) : CInput(player) {}
    virtual ~CInputPad();
    virtual void update() {}
};

/* runs to one of the closed panels and jumps on it. Size 0x48 */
class CInputCom : public CInput {
public:
    typedef void (CInputCom::*ProcFunc)();

    CInputCom(CPlayer *player);
    void procNone();
    virtual ~CInputCom();
    virtual void start();
    virtual void update();
    void nextTarget();
    void procRun();
    void procJump();
    void procAir();
    void setProc(ProcFunc proc) { m_proc = proc; }

    ProcFunc m_proc; /* 0x08 */
    int m_dif;       /* 0x14 */
    Vec m_target;    /* 0x18 */
    CComPad m_pad;   /* 0x24 */
};

} // namespace m654

#endif
