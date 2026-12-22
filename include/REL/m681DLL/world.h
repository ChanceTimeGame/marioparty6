/* world.h -- m681::CWorld (world.cpp): creates the game's objects and owns the stage. Size 0x4 */
#ifndef M681DLL_WORLD_H
#define M681DLL_WORLD_H

#include "REL/m681DLL/singleton.h"
#include <memory>

namespace m681 {

class CStage;

class CWorld : public CSingleton<CWorld> {
public:
    CWorld();
    ~CWorld();
    void create()
    {
        createCamera();
        createStage();
        createPlayer();
        createMonitor();
    }

private:
    void createCamera();
    void createStage();
    void createPlayer();
    void createMonitor();

    std::auto_ptr<CStage> m_stage; /* 0x0 */
};

} // namespace m681

#endif
