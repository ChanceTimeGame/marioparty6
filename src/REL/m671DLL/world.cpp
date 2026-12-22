/* world.cpp -- creates the game's objects */
#include "REL/m671DLL/world.h"
#include "REL/m671DLL/boss.h"
#include "REL/m671DLL/effect.h"
#include "REL/m671DLL/player.h"
#include "REL/m671DLL/util.h"
#include <algorithm>

namespace m671 {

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
    m_anim.push_back(LoadAnim(0x820009));
    m_anim.push_back(LoadAnim(0x82000A));
    listen(0);
    listen(2);
}

CWorld::~CWorld()
{
    std::for_each(m_anim.begin(), m_anim.end(), std::ptr_fun(HuSprAnimKill));
    DeleteAll(m_model);
}

void CWorld::createStage()
{
    new CLightDown;
    new CLightUp;
    CModel *stage = new CModel(0x820001U);
    CModel *map = new CModel(0x820000U);
    CModel *floor = new CModel(0x820002U);
    stage->setLightInfo(false);
    stage->setLayer(1);
    map->setAttr(HU3D_ATTR_DISPOFF);
    floor->setLayer(1);
    stage->setShadowMap();
    floor->setShadowMap();
    m_light = Hu3DModelLightIdGet(GetModelId(stage), "tekkyu01-light1");
    m_model.push_back(stage);
    m_model.push_back(map);
    m_model.push_back(floor);
    Hu3DBGColorSet(0, 0, 0);

    Vec pos = { 0.0f, 100.0f, 10.0f };
    Vec target = { 0.0f, 0.0f, 0.0f };
    Vec dir;
    PSVECSubtract(&target, &pos, &dir);
    PSVECNormalize(&dir, &dir);
    Hu3DShadowMultiCreate(80.0f, 100.0f, 2000.0f, 1);
    Vec eye;
    PSVECScale(&dir, &eye, -1100.0f);
    PSVECAdd(&eye, &target, &eye);
    Vec up;
    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    Hu3DShadowMultiPosSet(&eye, &up, &target, 1);
    Hu3DShadowMultiColSet(10, 10, 64, 1);
    Hu3DShadowMultiTPLvlSet(0.29f, 1);

    HU3D_MODELID id = GetModelId(map);
    MgActorColMapInit(&id, 1, 40);
}

void CWorld::createPlayer()
{
    for (int i = 0; i < GW_PLAYER_MAX; i++) {
        new CPlayer(i);
    }
}

void CWorld::createBoss()
{
    static const Vec pos = { 0.0f, 400.0f, 0.0f };
    Vec rot;
    rot.x = 0.0f;
    rot.y = 0.0f;
    rot.z = 0.0f;
    new CBoss(0x82000B, &pos, &rot);
}

void CWorld::createSteam()
{
    static Vec pos[] = { { -530.0f, 250.0f, 230.0f }, { -530.0f, 250.0f, -230.0f }, { 530.0f, 250.0f, -230.0f },
        { 530.0f, 250.0f, 230.0f } };
    static Vec rot[] = { { 0.0f, -67.5f, 0.0f }, { 0.0f, -112.5f, 0.0f }, { 0.0f, 112.5f, 0.0f }, { 0.0f, 67.5f, 0.0f } };

    for (int i = 0; i < 4; i++) {
        new CSteam(m_anim[0], &pos[i], &rot[i]);
    }
}

void CWorld::createOther() {}

void CWorld::on_event(const CEvent *event)
{
    switch (event->ch) {
        case 0:
            onGameEvent(event);
            break;
        case 2:
            onEffectEvent(event);
            break;
    }
}

void CWorld::onGameEvent(const CEvent *event) {}

void CWorld::onEffectEvent(const CEvent *event)
{
    switch (event->type) {
        case 0: {
            Vec *pos = (Vec *)event->data;
            new CHitEffect(m_anim[0], pos);
            break;
        }
    }
}

} // namespace m671
