/* world.cpp -- creates the game's objects. The file name is ours: retail has no Id string here. */
#include "REL/m628DLL/world.h"
#include "REL/m628DLL/effect.h"
#include "REL/m628DLL/game_object_man.h"
#include "REL/m628DLL/lever.h"
#include "REL/m628DLL/light.h"
#include "REL/m628DLL/light_player.h"
#include "REL/m628DLL/player.h"
#include "REL/m628DLL/random.h"
#include "REL/m628DLL/util.h"
#include "game/actman.h"
#include <algorithm>

namespace m628 {

typedef std::vector<CGameObj *> ObjList;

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
    m_anim.push_back(LoadAnim(0x570009));
    m_anim.push_back(LoadAnim(0x57000A));
    m_anim.push_back(LoadAnim(0x57000B));
    m_anim.push_back(LoadAnim(0x57000C));
    m_anim.push_back(LoadAnim(0x57000E));
    m_anim.push_back(LoadAnim(0x57000F));
    m_anim.push_back(LoadAnim(0x570010));
    m_anim.push_back(LoadAnim(0x570011));
    m_model.push_back(new CModel(0x570008U));
    int num = m_model.size();
    for (int i = 0; i < num; i++) {
        m_model[i]->setAttr(HU3D_ATTR_DISPOFF);
    }
    listen(1);
}

CWorld::~CWorld()
{
    std::for_each(m_anim.begin(), m_anim.end(), std::ptr_fun(HuSprAnimKill));
    DeleteAll(m_model);
}

void CWorld::createStage()
{
    Hu3DBGColorSet(0, 0, 0);
    CModel *map = new CModel(0x570000U);
    CModel *stage = new CModel(0x570001U);
    CModel *front = new CModel(0x570002U);
    CModel *floor = new CModel(0x570003U);
    front->setLayer(7);
    floor->setLayer(2);
    floor->setShadowMap();
    map->setAttr(HU3D_ATTR_DISPOFF);
    stage->setLightInfo(false);
    stage->setLayer(2);
    new CLight(stage);
    m_model.push_back(map);
    m_model.push_back(stage);
    m_model.push_back(front);
    m_model.push_back(floor);
    new CLever(new CModel(0x570005U), true);
    new CLever(new CModel(0x570006U), false);

    Vec pos = { 0.0f, 100.0f, 10.0f };
    Vec target = { 0.0f, 0.0f, 0.0f };
    Vec dir;
    PSVECSubtract(&target, &pos, &dir);
    PSVECNormalize(&dir, &dir);
    Hu3DShadowMultiCreate(80.0f, 100.0f, 8000.0f, HU3D_CAM0);
    Vec eye;
    PSVECScale(&dir, &eye, -1200.0f);
    PSVECAdd(&eye, &target, &eye);
    Vec up;
    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    Hu3DShadowMultiPosSet(&eye, &up, &target, HU3D_CAM0);
    Hu3DShadowMultiColSet(10, 10, 64, HU3D_CAM0);
    Hu3DShadowMultiSizeSet(192, HU3D_CAM0);
    Hu3DShadowMultiTPLvlSet(0.3f, HU3D_CAM0);

    HU3D_MODELID id = GetModelId(map);
    MgActorColMapInit(&id, 1, 40);
}

/* the player's place in its team: 1 to 3, or 0 for the single player */
static int GetTeamNo(int player)
{
    int no = 0;
    if (GwPlayerConf[player].grpNo == 0) {
        no = 0;
    } else {
        for (int i = 0; i <= player; i++) {
            if (GwPlayerConf[i].grpNo != 0) {
                no++;
            }
        }
    }
    return no;
}

void CWorld::createPlayer()
{
    for (int i = 0; i < 4; i++) {
        int no = GetTeamNo(i);
        if (no == 0) {
            HSF_OBJECT *leverL = m_model[3]->getObjPtr("leverl");
            HSF_OBJECT *leverR = m_model[3]->getObjPtr("leverr");
            new CLightPlayer(i, no, &leverL->mesh.base.rot.x, &leverR->mesh.base.rot.x);
        } else {
            new CPlayer(i, no);
        }
    }
}

static const Vec s_sourcePos[] = { { 0.0f, 100.0f * 0.3f, -660.0f }, { 0.0f, 100.0f * 0.3f, 660.0f },
    { -660.0f, 100.0f * 0.3f, 0.0f }, { 660.0f, 100.0f * 0.3f, 0.0f } };
static const GXColor s_sourceColor[] = { { 64, 240, 240, 255 }, { 64, 64, 240, 255 } };
static const GXColor s_boltColor[] = { { 100, 100, 200, 160 }, { 100, 200, 200, 160 } };
static const GXColor s_raysColor[] = { { 140, 140, 200, 160 }, { 140, 200, 200, 160 } };

void CWorld::createObject()
{
    for (int i = 0; i < 10; i++) {
        CBolt *bolt = new CBolt;
        Vec pos;
        pos.x = 0.0f;
        pos.y = 100.0f * 0.3f;
        pos.z = 0.0f;
        Vec rot;
        rot.x = 0.0f;
        rot.y = (double)((i & 1) == 0 ? 0.0f : 270.0f);
        rot.z = 0.0f;
        bolt->setPos(pos);
        bolt->setRot(rot);
        bolt->setRotSpeed(CRandom::frandom(20.0f, 45.0f));
        bolt->setColor(s_boltColor[(i & 1) == 0]);
    }
    for (int i = 0; i < 6; i++) {
        CRays *rays = new CRays(m_anim[i % 3 + 4]);
        Vec pos;
        pos.x = 0.0f;
        pos.y = 100.0f * 0.3f;
        pos.z = 0.0f;
        Vec rot;
        rot.x = 0.0f;
        rot.y = (double)((i & 1) == 0 ? 0.0f : 270.0f);
        rot.z = 0.0f;
        rays->setPos(pos);
        rays->setRot(rot);
        rays->setColor(s_raysColor[(i & 1) == 0]);
    }
    for (int i = 0; i < 2; i++) {
        CGlow *glow = new CGlow(m_anim[3]);
        Vec pos;
        pos.x = 0.0f;
        pos.y = 0.0f;
        pos.z = 0.0f;
        Vec rot;
        rot.x = 0.0f;
        rot.y = (double)((i & 1) == 0 ? 0.0f : 90.0f);
        rot.z = 0.0f;
        glow->setPos(pos);
        glow->setRot(rot);
        GXColor color = s_boltColor[(i & 1) == 0];
        color.a = 80;
        glow->setColor(color);
    }
    for (int i = 0; i < 4; i++) {
        CSource *source = new CSource(m_anim[1], 0.0f == s_sourcePos[i].x ? true : false);
        source->setPos(s_sourcePos[i]);
        source->setColor(s_sourceColor[i < 2 ? 0 : 1]);
    }
    new CSceneCopy;
    CBall *ball = new CBall(*m_model[0], m_anim[0], m_anim[2], m_anim[1]);
    Vec pos;
    pos.x = 0.0f;
    pos.y = 100.0f * 0.3f;
    pos.z = 0.0f;
    ball->setPos(pos);
    new CSpark(m_anim[1], 32);
    new CSpark(m_anim[7], 32);
    new CArcs;
}

void CWorld::on_event(const CEvent *event)
{
    ObjList effectList;
    ObjList hookList;
    CGameObjMan::GetObjs(0x50, effectList);
    CGameObjMan::GetObjs(0x60, hookList);
    int effectNum = effectList.size();
    int hookNum = hookList.size();
    for (int i = 0; i < effectNum; i++) {
        CEffectObj *obj = (CEffectObj *)effectList[i];
        obj->onGame(event->type);
    }
    for (int i = 0; i < hookNum; i++) {
        CHookEffect *obj = (CHookEffect *)hookList[i];
        obj->onGame(event->type);
    }
}

} // namespace m628
