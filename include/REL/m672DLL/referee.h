/* referee.h -- m672::CReferee (referee.cpp): an object that does nothing. The name is a guess. Size 0x10. */
#ifndef M672DLL_REFEREE_H
#define M672DLL_REFEREE_H

#include "REL/m672DLL/game_object.h"
#include "REL/m672DLL/singleton.h"

namespace m672 {

class CReferee : public CGameObj, public CSingleton<CReferee> {
public:
    CReferee();
    virtual ~CReferee();
    virtual void on_update();
};

} // namespace m672

#endif
