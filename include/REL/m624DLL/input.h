/* input.h -- m624::CInput (input.cpp): what drives a runner: nothing for a player with a pad, or the computer player. */
#ifndef M624DLL_INPUT_H
#define M624DLL_INPUT_H

#include "REL/m624DLL/game.h"

namespace m624 {

class CPlayerRunner;

class CInput {
public:
    CInput(CPlayerRunner *player) : m_player(player) {}
    virtual ~CInput() {}         /* 0x08 */
    virtual void reset() {}      /* 0x0C */
    virtual void update() = 0;   /* 0x10 */

    CPlayerRunner *m_player; /* 0x04 */
};

class CInputPad : public CInput {
public:
    CInputPad(CPlayerRunner *player) : CInput(player) {}
    virtual ~CInputPad() {}
    virtual void update() {}
};

/* Size 0x3C */
class CInputCom : public CInput {
public:
    CInputCom(CPlayerRunner *player);
    virtual ~CInputCom();
    virtual void reset();
    virtual void update();

    u8 m_unk08[0x34]; /* 0x08 */
};

} // namespace m624

#endif
