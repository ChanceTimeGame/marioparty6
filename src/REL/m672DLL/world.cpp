/* world.cpp -- creates the stage, the players and the statues.
 * The singletons' pointers lie in .bss in the reverse of the order in which the compiler meets CSingleton<T>: here
 * CWorld, CEnemy, CEventManager, CReferee. event.h, which the first two need, has CEventManager too, so they are named
 * ahead of it; retail probably declares CEventManager in a header of its own. */
#include "REL/m672DLL/singleton.h"

namespace m672 {
class CWorld;
class CEnemy;
typedef char WorldSingleton[sizeof(CSingleton<CWorld>)];
typedef char EnemySingleton[sizeof(CSingleton<CEnemy>)];
} // namespace m672

#include "REL/m672DLL/world.h"
#include "REL/m672DLL/enemy.h"
#include "REL/m672DLL/referee.h"
#include "REL/m672DLL/gate.h"
#include "REL/m672DLL/player.h"
#include "REL/m672DLL/statue.h"
#include "REL/m672DLL/util.h"
#include <algorithm>
#include <functional>

namespace m672 {

static ANIMDATA *LoadAnim(unsigned int dataNum)
{
    ANIMDATA *anim = HuSprAnimRead(HuDataSelHeapReadNum(dataNum, HU_MEMNUM_OVL, HEAP_MODEL));
    HuSprAnimLock(anim);
    return anim;
}

template <class T>
void DeleteAll(std::vector<T *> &list)
{
    std::vector<T *>::iterator it = list.begin();
    std::vector<T *>::iterator end = list.end();
    while (it != end) {
        delete *it++;
    }
    list.clear();
}

CWorld::CWorld()
{
    m_anim.push_back(LoadAnim(0x83000E));
    m_anim.push_back(LoadAnim(0x83000F));
    m_anim.push_back(LoadAnim(0x830010));
    m_anim.push_back(LoadAnim(0x830011));
    listen(0);
    listen(2);
}

CWorld::~CWorld()
{
    std::for_each(m_anim.begin(), m_anim.end(), std::ptr_fun(HuSprAnimKill));
    DeleteAll(m_model);
}

/* the stage, its collision model, the model that takes the shadows, the gate and the torches */
void CWorld::createStage()
{
    CModel *stage = new CModel(0x830001);
    CModel *col = new CModel(0x830000);
    CModel *shadow = new CModel(0x830002);
    stage->setLightInfo(false);
    stage->setLayer(1);
    col->setAttr(HU3D_ATTR_DISPOFF);
    shadow->setLayer(1);
    shadow->setShadowMap();
    m_lightId = Hu3DModelLightIdGet(ModelId(stage), "inf_light1");
    m_model.push_back(stage);
    m_model.push_back(col);
    m_model.push_back(shadow);
    Hu3DBGColorSet(0, 0, 0);

    Vec lightPos = { 0.0f, 4500.0f, 2000.0f };
    Vec lightTarget = { 0.0f, 0.0f, -1400.0f };
    GXColor color = { 255, 255, 255, 255 }; /* not used */
    static const Vec s_torchPos[4] = {
        { -700.0f, 2400.0f, -2600.0f },
        { 700.0f, 2400.0f, -2600.0f },
        { -800.0f, 2450.0f, -500.0f },
        { 800.0f, 2450.0f, -500.0f },
    };
    Vec dir;
    PSVECSubtract(&lightTarget, &lightPos, &dir);
    PSVECNormalize(&dir, &dir);
    Hu3DShadowMultiCreate(20.0f, 1000.0f, 10000.0f, HU3D_CAM0);
    Vec pos;
    PSVECScale(&dir, &pos, -9000.0f);
    PSVECAdd(&pos, &lightTarget, &pos);
    Vec up;
    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    Hu3DShadowMultiPosSet(&pos, &up, &lightTarget, HU3D_CAM0);
    Hu3DShadowMultiColSet(0, 0, 64, HU3D_CAM0);
    Hu3DShadowMultiTPLvlSet(0.3f, HU3D_CAM0);

    HU3D_MODELID colId[1];
    colId[0] = ModelId(col);
    MgActorColMapInit(colId, 1, 40);

    Vec gatePos;
    gatePos.x = 0.0f;
    gatePos.y = 0.0f;
    gatePos.z = 0.0f;
    new CGate(0x83000C, &gatePos);
    for (int i = 0; i < 4; i++) {
        new CTorch(0x83000A, &s_torchPos[i]);
    }
}

void CWorld::createPlayer()
{
    static const Vec s_pos[4] = {
        { -450.0f, 0.0f, -300.0f },
        { -150.0f, 0.0f, -300.0f },
        { 150.0f, 0.0f, -300.0f },
        { 450.0f, 0.0f, -300.0f },
    };
    for (int i = 0; i < 4; i++) {
        new CPlayer(i, &s_pos[i]);
    }
}

/* and the five statues, each with a fire */
void CWorld::createEnemy()
{
    Vec enemyPos = { 850.0f, 558.0f, -1540.0f };
    new CEnemy(0x830012, &enemyPos, -45.0f);
    Vec statuePos[5] = {
        { -400.0f, 0.0f, -2000.0f },
        { 400.0f, 0.0f, -2000.0f },
        { 0.0f, 0.0f, -1350.0f },
        { -400.0f, 0.0f, -700.0f },
        { 400.0f, 0.0f, -700.0f },
    };
    static const unsigned int s_statueData[5] = { 0x830004, 0x830005, 0x830006, 0x830007, 0x830008 };
    for (int i = 0; i < 5; i++) {
        new CStatue(s_statueData[i], statuePos[i], m_anim[0], 15, 4, m_anim[1], 4, m_anim[0], 80, 4, i);
    }
}

void CWorld::unused1() {}

void CWorld::unused2() {}

void CWorld::on_event(const CEvent *event)
{
    switch (event->ch) {
        case 0:
            onGame(event);
            break;
        case 2:
            onField(event);
            break;
    }
}

void CWorld::onGame(const CEvent *event) {}

void CWorld::onField(const CEvent *event)
{
    switch (event->type) {
        case 0:
            break;
    }
}

} // namespace m672
