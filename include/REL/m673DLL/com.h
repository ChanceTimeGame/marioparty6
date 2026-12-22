/* com.h -- com.cpp: m673::CInput, what steers a player; CPadInput, a pad; CComInput, the computer player. The names are
 * guesses. */
#ifndef M673DLL_COM_H
#define M673DLL_COM_H

#include "REL/m673DLL/com_pad.h"
#include "REL/m673DLL/game.h"

namespace m673 {

class CPlayer;

/* a stick and its buttons. Size 0x14 */
struct CInputData {
    float x;     /* 0x00 */
    float y;     /* 0x04 */
    float mag;   /* 0x08 how far the stick is tilted */
    int btnDown; /* 0x0C */
    int btn;     /* 0x10 */
};

/* Size 0x44 */
class CInput {
public:
    CInput(CPlayer *player) : m_player(player), m_pad(1, 0.0f) {}
    virtual ~CInput() {}
    virtual void on_update(CInputData *data) = 0;
    virtual void on_unused() {}
    void update();

protected:
    CInputData m_data; /* 0x04 */
    int m_unk18;       /* 0x18 never used */
    CPlayer *m_player; /* 0x1C */
    CComPad m_pad;     /* 0x20 only a computer player has a use for it */
};

/* Size 0x48 */
class CPadInput : public CInput {
public:
    CPadInput(CPlayer *player);
    virtual void on_update(CInputData *data);

private:
    int m_padNo; /* 0x44 */
};

/* Size 0x88 */
class CComInput : public CInput {
public:
    typedef void (CComInput::*ProcFunc)(CInputData *data);

    CComInput(CPlayer *player, int level);
    virtual ~CComInput();
    virtual void on_update(CInputData *data);

private:
    void procMove(CInputData *data);
    Vec think(); /* the way to go, a zero vector to stay */
    void setProc(ProcFunc proc) { m_proc = proc; }

    int m_level;     /* 0x44 0 to 3 */
    float m_range;   /* 0x48 it runs away when the boss is nearer */
    float m_marginX; /* 0x4C how near to the walls it goes */
    float m_marginZ; /* 0x50 */
    float m_stopTime; /* 0x54 seconds */
    Vec m_move;      /* 0x58 */
    float m_speed;   /* 0x64 */
    u16 m_wallF;     /* 0x68 */
    Vec m_goal;      /* 0x6C where it goes while nothing threatens it */
    bool m_newGoalF; /* 0x78 */
    ProcFunc m_proc; /* 0x7C */
};

} // namespace m673

#endif
