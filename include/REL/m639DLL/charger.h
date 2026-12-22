/* charger.h -- m639::CCharger (charger.cpp): the electric charge of each player. A player sends its charge as an
 * event of type EVENT_CHARGE on its own channel (1 to 4). Size 0x24. */
#ifndef M639DLL_CHARGER_H
#define M639DLL_CHARGER_H

#include "REL/m639DLL/event.h"
#include "REL/m639DLL/game_object.h"
#include "REL/m639DLL/singleton.h"

namespace m639 {

class CCharger : public CSingleton<CCharger>, public CEventListener, public CGameObj {
public:
    enum { NUMBEROF_PLAYER = 4, NUMBEROF_TEAM = 2, EVENT_CHARGE = 1 };

    CCharger();
    virtual ~CCharger();
    float getCharge(int id);       /* 0 to 1 */
    float getTeamCharge(int team); /* the sum of its two players, 0 to 1 */
    bool isTeamFull(int team);
    virtual void on_event(const CEvent *event);
    virtual void on_update();

    float m_charge[NUMBEROF_PLAYER]; /* 0x14 */
};

} // namespace m639

#endif
