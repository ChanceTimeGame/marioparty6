/* world.cpp -- creates the game's objects */
#include "REL/m681DLL/world.h"
#include "REL/m681DLL/camera_obj.h"
#include "REL/m681DLL/event.h"
#include "REL/m681DLL/player.h"
#include "REL/m681DLL/stand.h"
#include "REL/m681DLL/referee.h"
#include "REL/m681DLL/monitor.h"
#include "REL/m681DLL/stage.h"
#include "REL/m681DLL/scene_shadow.h"
#include "REL/m681DLL/unit.h"

namespace m681 {

CWorld::CWorld() {}

CWorld::~CWorld() {}

void CWorld::createCamera()
{
    new CCameraObj;
}

void CWorld::createStage()
{
    m_stage.reset(new CStage);
    CStage *stage = m_stage.get();
    Vec dir;
    stage->getLightDir(&dir);
    Vec target = { -16.0f, 176.0f, -80.0f };
    SetShadowDir(1, &dir, &target, 800.0f, 600.0f, 5.0f);
}

void CWorld::createPlayer()
{
    new CReferee;
    for (int i = 0; i < 4; i++) {
        CStand *stand = new CStand(i);
        Vec pos;
        new CPlayer(i, stand->getPos(&pos));
    }
    CharEffectLayerSet(4);
}

void CWorld::createMonitor()
{
    new CMonitor;
}

} // namespace m681
