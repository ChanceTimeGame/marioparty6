/* world.h -- m677::CWorld (world.cpp): creates the game's objects. */
#ifndef M677DLL_WORLD_H
#define M677DLL_WORLD_H

#include "REL/m677DLL/singleton.h"

namespace m677 {

class CWorld : public CSingleton<CWorld> {
public:
    CWorld();
    ~CWorld();
    void createCamera();
    void createMap();
    void createHost();
    void createPlayer();
    void createRope();
    /* draws an event when no is negative, and one of its announcements when mess is; returns the announcement */
    int createEvent(int no, int mess);
    void createEffect();
};

} // namespace m677

#endif
