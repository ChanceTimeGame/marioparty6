/* input.h -- input.cpp's classes: m681::CInput, what sets a player's pose; CInputPad, from the controller, and CInputCom,
 * for a computer player. */
#ifndef M681DLL_INPUT_H
#define M681DLL_INPUT_H

#include "REL/m681DLL/event.h"

namespace m681 {

class CPlayer;

/* Size 0x10 */
class CInput : public CEventListener {
public:
    CInput();
    virtual ~CInput();
    virtual void on_event(const CEvent *event);
    virtual void get(CPlayer *player) = 0;

protected:
    int m_round;  /* 0x4 rounds judged so far */
    int m_random; /* 0x8 0 to 99, new in each round */
    float m_unk0C; /* 0xC */
};

/* Size 0x14 */
class CInputPad : public CInput {
public:
    CInputPad();
    virtual ~CInputPad();
    virtual void get(CPlayer *player);

private:
    bool m_comF; /* 0x10 */
};

/* Size 0x1C */
class CInputCom : public CInput {
public:
    CInputCom(int dif);
    virtual ~CInputCom();
    virtual void get(CPlayer *player);

private:
    bool m_comF;     /* 0x10 */
    int m_missRound; /* 0x14 no mistakes before this round */
    int m_dif;       /* 0x18 */
};

} // namespace m681

#endif
