/* charger.h -- m639::CCharger (charger.cpp): the power that each team has made. */
#ifndef M639DLL_CHARGER_H
#define M639DLL_CHARGER_H

#include "REL/m639DLL/event.h"
#include "REL/m639DLL/game_object.h"
#include "REL/m639DLL/singleton.h"

namespace m639 {

class CCharger : public CSingleton<CCharger>, public CGameObj, public CEventListener {
public:
    CCharger();
    virtual ~CCharger();
    float getRate(int team); /* 0 to 1 */
    virtual void on_update();
    virtual void on_event(const CEvent *event);
};

} // namespace m639

#endif
