/* door.h -- m634::CDoor (door.cpp): the model that plays its motion with three sounds at the opening, then goes. Size
 * 0x24. The names are guesses. */
#ifndef M634DLL_DOOR_H
#define M634DLL_DOOR_H

#include "REL/m634DLL/game_object.h"
#include "REL/m634DLL/model.h"

namespace m634 {

class CDoor : public CGameObj, public CModel {
public:
    typedef void (CDoor::*ProcFunc)();

    CDoor(unsigned int dataNum);
    virtual ~CDoor();
    virtual void on_update();
    void procIdle();
    void procOpen();

private:
    void setProc(ProcFunc proc) { m_proc = proc; }

    int m_frame;     /* 0x14 */
    ProcFunc m_proc; /* 0x18 */
};

} // namespace m634

#endif
