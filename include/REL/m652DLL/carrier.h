/* carrier.h -- m652::CCarrier (carrier.cpp): carries a player who has fallen back to a start point, in an arc, on its
 * item hook. The name is a guess. Size 0x70. */
#ifndef M652DLL_CARRIER_H
#define M652DLL_CARRIER_H

#include "REL/m652DLL/ctrl_point.h"
#include "REL/m652DLL/event.h"
#include "REL/m652DLL/game_object.h"
#include "REL/m652DLL/model.h"
#include "REL/m652DLL/util.h"

namespace m652 {

class CPlayer;

class CCarrier : public CGameObj, public CModel, public CEventListener {
public:
    typedef void (CCarrier::*ProcFunc)();

    CCarrier(CPlayer *player, int no);
    virtual ~CCarrier();
    virtual void on_update();
    virtual void on_event(const CEvent *event);
    void procIdle();
    void procCarry();
    void procWait();
    void procLeave();
    void carryPlayer(); /* the player to the item hook */
    void setProc(ProcFunc proc) { m_proc = proc; }

    ProcFunc m_proc;    /* 0x18 */
    CPlayer *m_player;  /* 0x24 */
    CModel m_item;      /* 0x28 */
    CCtrlPoint m_point; /* 0x2C for the shadow camera */
    Vec m_pos;          /* 0x48 */
    Vec m_start;        /* 0x54 */
    Vec m_goal;         /* 0x60 */
    CCountDown m_wait;  /* 0x6C */
};

} // namespace m652

#endif
