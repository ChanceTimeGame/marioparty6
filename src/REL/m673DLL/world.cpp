/* world.cpp -- creates the game's objects */
#include "REL/m673DLL/world.h"
#include "REL/m673DLL/boss.h"
#include "REL/m673DLL/dark.h"
#include "REL/m673DLL/dust.h"
#include "REL/m673DLL/player.h"
#include "REL/m673DLL/util.h"
#include "game/actman.h"
#include <algorithm>
#include <functional>

namespace m673 {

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
    m_anim.push_back(LoadAnim(0x84000B));
    m_anim.push_back(LoadAnim(0x84000C));
    m_anim.push_back(LoadAnim(0x840005));
    m_anim.push_back(LoadAnim(0x840006));
    m_anim.push_back(LoadAnim(0x840007));
    m_model.push_back(new CModel(0x840008));
    m_model.push_back(new CModel(0x840009));
    int num = m_model.size();
    for (int i = 0; i < num; i++) {
        m_model[i]->setAttr(HU3D_ATTR_DISPOFF);
    }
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
    CModel *stage = new CModel(0x840001);
    CModel *col = new CModel(0x840000);
    CModel *floor = new CModel(0x840002);
    CModel *front = new CModel(0x840003);

    stage->setLightInfo(false);
    stage->setLayer(1);
    col->setAttr(HU3D_ATTR_DISPOFF);
    floor->setLayer(1);
    floor->setShadowMap();
    front->setLayer(4);
    m_model.push_back(stage);
    m_model.push_back(col);
    m_model.push_back(floor);
    m_model.push_back(front);
    Hu3DBGColorSet(0, 0, 0);

    Vec pos = { 0.0f, 4500.0f, 2000.0f };
    Vec target = { 0.0f, 0.0f, 0.0f };
    GXColor color = { 255, 255, 255, 255 };
    Vec dir;
    PSVECSubtract(&target, &pos, &dir);
    PSVECNormalize(&dir, &dir);
    Hu3DShadowMultiCreate(20.0f, 1000.0f, 8000.0f, 1);
    Vec shadowPos;
    PSVECScale(&dir, &shadowPos, -3200.0f);
    PSVECAdd(&shadowPos, &target, &shadowPos);
    Vec up;
    SetVec(&up, 0.0f, 1.0f, 0.0f);
    Hu3DShadowMultiPosSet(&shadowPos, &up, &target, 1);
    Hu3DShadowMultiColSet(0, 0, 64, 1);
    Hu3DShadowMultiTPLvlSet(0.4f, 1);

    HU3D_MODELID colModel = col->id();
    MgActorColMapInit(&colModel, 1, 40);

    new CStageLight;
    for (int i = 0; i < 2; i++) {
        Vec lampPos;
        SetVec(&lampPos, 0.0f, 0.0f, 0.0f);
        new CLampModel(*m_model[i], lampPos, i == 0 ? false : true);
    }
    for (int i = 0; i < 8; i++) {
        static const Vec s_lightPos[8] = {
            { 0.0f, 372.0f, -520.0f },
            { 637.0f, 372.0f, 0.0f },
            { 0.0f, 372.0f, 580.0f },
            { -637.0f, 372.0f, 0.0f },
            { 641.0f, 223.0f, 519.0f },
            { 641.0f, 223.0f, -519.0f },
            { -641.0f, 223.0f, 519.0f },
            { -641.0f, 223.0f, -519.0f },
        };
        new CLampLight(s_lightPos[i], i < 4 ? true : false);
    }
    new CSceneCopy;
    GXColor dark = { 20, 10, 20, 255 };
    new CDark(dark);
}

void CWorld::createPlayers()
{
    static const Vec s_pos[4] = {
        { -250.0f, 0.0f, -250.0f },
        { 250.0f, 0.0f, -250.0f },
        { -250.0f, 0.0f, 250.0f },
        { 250.0f, 0.0f, 250.0f },
    };

    for (int i = 0; i < 4; i++) {
        new CPlayer(i, s_pos[i]);
    }
}

void CWorld::createBoss()
{
    float rotY = 0.0f;
    Vec pos;
    SetVec(&pos, 0.0f, 0.0f, 0.0f);
    SetVec(&pos, 0.0f, 300.0f, -250.0f);
    new CBoss(0x84000D, pos, rotY);
}

void CWorld::createUnused0() {}

void CWorld::createUnused1() {}

void CWorld::on_event(const CEvent *event)
{
    switch (event->ch) {
        case 0:
            onGame(event);
            break;
        case 1:
            break;
        case 2:
            onEffect(event);
            break;
    }
}

void CWorld::onGame(const CEvent *event) {}

void CWorld::onEffect(const CEvent *event)
{
    switch (event->type) {
        case 0:
            Vec pos = *(Vec *)event->data;
            new CDust(m_anim[0], &pos);
            break;
    }
}

} // namespace m673
