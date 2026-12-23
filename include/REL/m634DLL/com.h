/* com.h -- com.cpp: m634::CInput, what steers a player; CPadInput, a pad; CComInput1, a computer player that is alone, and
 * CComInput3, one of the team of three. The names are guesses. */
#ifndef M634DLL_COM_H
#define M634DLL_COM_H

#include "REL/m634DLL/com_pad.h"
#include "REL/m634DLL/game.h"

namespace m634 {

class CActPlayer;

/* a stick and its buttons. Size 0x14 */
struct CInputData {
    float x;     /* 0x00 */
    float y;     /* 0x04 */
    float mag;   /* 0x08 how far the stick is tilted */
    int btnDown; /* 0x0C */
    int btn;     /* 0x10 */
};

/* Size 0x20 */
class CInput {
public:
    CInput(CActPlayer *player) : m_player(player) {}
    virtual ~CInput() {}
    virtual void on_update(CInputData *data) = 0;
    virtual void on_start() {}
    void update();

    CInputData m_data;    /* 0x04 */
    int m_unk18;          /* 0x18 never used */
    CActPlayer *m_player; /* 0x1C */
};

/* Size 0x24 */
class CPadInput : public CInput {
public:
    CPadInput(CActPlayer *player);
    virtual void on_update(CInputData *data);

    int m_padNo; /* 0x20 */
};

/* Size 0x70 */
class CComInput1 : public CInput {
public:
    typedef void (CComInput1::*ProcFunc)(CInputData *data);

    CComInput1(CActPlayer *player, int level);
    virtual ~CComInput1();
    virtual void on_start();
    virtual void on_update(CInputData *data);

    void unused();

private:
    void procIdle(CInputData *data);
    void procMove(CInputData *data);
    void procSelect(CInputData *data);
    void procAttack(CInputData *data);
    void turn();
    void setProc(ProcFunc proc) { m_proc = proc; }

    CComPad m_pad;    /* 0x20 */
    Vec m_goal;       /* 0x44 */
    int m_target;     /* 0x50 the furniture that it goes for */
    int m_unk54;      /* 0x54 only set */
    unsigned int m_frame; /* 0x58 */
    int m_wait;       /* 0x5C what it adds to the frames between two hits */
    int m_level;      /* 0x60 0 to 3 */
    ProcFunc m_proc;  /* 0x64 */
};

/* Size 0x74 */
class CComInput3 : public CInput {
public:
    typedef void (CComInput3::*ProcFunc)(CInputData *data);

    CComInput3(CActPlayer *player, int level);
    virtual ~CComInput3();
    virtual void on_start();
    virtual void on_update(CInputData *data);

    void unused();

private:
    void procIdle(CInputData *data);
    void procMove(CInputData *data);
    void procRoute(CInputData *data);
    void procSelect(CInputData *data);
    void procAttack(CInputData *data);
    void turn();
    void setProc(ProcFunc proc) { m_proc = proc; }

    CComPad m_pad;   /* 0x20 */
    Vec m_goal;      /* 0x44 */
    int m_target;    /* 0x50 the furniture that it goes for */
    int m_route;     /* 0x54 */
    int m_index;     /* 0x58 its place on the route */
    int m_unk5C;     /* 0x5C only set */
    int m_turnNum;   /* 0x60 how often it had to turn back */
    int m_level;     /* 0x64 0 to 3 */
    ProcFunc m_proc; /* 0x68 */
};

} // namespace m634

#endif
