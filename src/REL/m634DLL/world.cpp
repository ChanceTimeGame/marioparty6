/* world.cpp -- creates the game's objects. The file name is ours: retail has no Id string here. */
#include "REL/m634DLL/world.h"
#include "REL/m634DLL/act_player.h"
#include "REL/m634DLL/door.h"
#include "REL/m634DLL/dust.h"
#include "REL/m634DLL/furniture.h"
#include "REL/m634DLL/game_object_man.h"
#include "REL/m634DLL/screen.h"
#include "REL/m634DLL/sound3d.h"
#include "REL/m634DLL/util.h"
#include "game/actman.h"
#include <algorithm>

namespace m634 {

static const unsigned int s_anim[] = { 0x5D0007, 0x5D0006, 0x5D0008, 0x5D0009 };
static const unsigned int s_animDay[] = { 0x5D0034 };
static const unsigned int s_animNight[] = { 0x5D005C, 0x5D005D, 0x5D005E };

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
    for (int i = 0; i < 4; i++) {
        m_anim.push_back(LoadAnim(s_anim[i]));
    }
    int num = GWMgTimeGet() == 0 ? 1 : 3;
    for (int i = 0; i < num; i++) {
        unsigned int dataNum = GWMgTimeGet() == 0 ? s_animDay[i] : s_animNight[i];
        m_anim.push_back(LoadAnim(dataNum)); /* never used */
    }
    int modelNum = m_model.size();
    for (int i = 0; i < modelNum; i++) {
        m_model[i]->setAttr(HU3D_ATTR_DISPOFF);
    }
    listen(1);
    listen(2);
}

CWorld::~CWorld()
{
    std::for_each(m_anim.begin(), m_anim.end(), std::ptr_fun(HuSprAnimKill));
    DeleteAll(m_model);
}

static const unsigned int s_wallModel[] = { 0x5D000D, 0x5D0035 };
static const unsigned int s_stageModel[] = { 0x5D0013, 0x5D003B };
static const unsigned int s_doorModel[] = { 0x5D0012, 0x5D003A };

void CWorld::createStage()
{
    int night = GWMgTimeGet();
    Hu3DBGColorSet(0, 0, 0);
    CModel *map = new CModel(0x5D0000U);
    CModel *stage = new CModel(s_stageModel[night]);
    CModel *floor = new CModel(0x5D000CU);
    CModel *wall = new CModel(s_wallModel[night]);
    map->setAttr(HU3D_ATTR_DISPOFF);
    stage->setLayer(0);
    stage->setCamera(HU3D_CAM1);
    floor->setLayer(0);
    floor->setCamera(HU3D_CAM1);
    wall->setLightInfo(false);
    wall->setLayer(0);
    wall->setCamera(HU3D_CAM1);
    m_model.push_back(map);
    m_model.push_back(stage);
    m_model.push_back(floor);
    m_model.push_back(wall);

    Vec pos = { 0.0f, 4500.0f, 4500.0f };
    Vec target = { 0.0f, 0.0f, 0.0f };
    Vec dir;
    PSVECSubtract(&target, &pos, &dir);
    PSVECNormalize(&dir, &dir);
    Hu3DShadowMultiCreate(30.0f, 1000.0f, 8000.0f, HU3D_CAM1);
    Vec eye;
    PSVECScale(&dir, &eye, -4000.0f);
    PSVECAdd(&eye, &target, &eye);
    Vec up;
    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    Hu3DShadowMultiPosSet(&eye, &up, &target, HU3D_CAM1);
    Hu3DShadowMultiColSet(0, 0, 64, HU3D_CAM1);
    Hu3DShadowMultiSizeSet(128, HU3D_CAM1);
    Hu3DShadowMultiTPLvlSet(0.3f, HU3D_CAM1);

    HU3D_MODELID id = GetModelId(map);
    MgActorColMapInit(&id, 1, 40);
    new CMaskModel(0x5D000A, 4, 5);
    new CMaskModel(0x5D000B, 6, 7);
    new CDoor(s_doorModel[night]);
}

static const int s_furnitureId[] = { OBJ_FURNITURE_1, OBJ_FURNITURE_3, OBJ_FURNITURE_3, OBJ_FURNITURE_3,
    OBJ_FURNITURE_3, OBJ_FURNITURE_3, OBJ_FURNITURE_3, OBJ_FURNITURE_1, OBJ_FURNITURE_3, OBJ_FURNITURE_3,
    OBJ_FURNITURE_3, OBJ_FURNITURE_3, OBJ_FURNITURE_3, OBJ_FURNITURE_1, OBJ_FURNITURE_3, OBJ_FURNITURE_1 };

static char *s_furnitureName[] = { "bed", "board", "clock", "flower", "fplace", "kitchen", "lbooks", "mirrer", "piano",
    "shelf", "sideb", "sofa", "table", "toy", "tv", "ward" };

void CWorld::createFurniture()
{
    const struct {
        Vec size;
        float rotY;
    } box[] = {
        { { 200.0f, 200.0f, 200.0f * 1.2f }, 0.0f },
        { { 190.0f, 200.0f, 110.0f }, 45.0f },
        { { 100.0f * 1.2f, 200.0f, 100.0f }, 0.0f },
        { { 100.0f, 200.0f, 130.0f }, 0.0f },
        { { 160.0f, 300.0f, 200.0f * 1.05f }, 0.0f },
        { { 300.0f, 200.0f, 200.0f }, 45.0f },
        { { 100.0f, 200.0f, 100.0f }, 0.0f },
        { { 200.0f, 200.0f, 80.0f }, 0.0f },
        { { 200.0f * 1.2f, 200.0f, 180.0f }, 45.0f },
        { { 100.0f * 1.2f, 200.0f, 110.0f }, 0.0f },
        { { 200.0f, 200.0f, 100.0f }, 0.0f },
        { { 200.0f, 200.0f, 290.0f }, 0.0f },
        { { 200.0f, 200.0f, 250.0f }, 45.0f },
        { { 190.0f, 200.0f, 190.0f }, 0.0f },
        { { 140.0f, 200.0f, 130.0f }, 45.0f },
        { { 150.0f, 200.0f, 150.0f }, 0.0f },
    };

    for (int i = 0; i < 16; i++) {
        unsigned int dirtyNum = GWMgTimeGet() == 0 ? 0x5D0014 + i : 0x5D003C + i;
        unsigned int cleanNum = GWMgTimeGet() == 0 ? 0x5D0024 + i : 0x5D004C + i;
        new CFurniture(dirtyNum, cleanNum, s_furnitureName[i], s_furnitureId[i], box[i].size, box[i].rotY);
    }
}

/* 0 is the single player, 1 to 3 the team */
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
    for (int i = 0; i < GW_PLAYER_MAX; i++) {
        int no = GetTeamNo(i);
        int id = no == 0 ? 0x30 : 0x40;
        new CActPlayer(i, no, id);
    }
}

void CWorld::createEffect()
{
    new CSceneCopy;
    new CDepthClear;
    new CScenePanel;
    m_sparkle1.reset(new CSparkle(m_anim[2], 80, 5));
    m_sparkle3.reset(new CSparkle(m_anim[2], 80, 7));
    new CPicture(m_anim[3]);
}

void CWorld::on_event(const CEvent *event)
{
    switch (event->ch) {
        case 1:
            onGameEvent(event);
            break;
        case 2:
            onEffectEvent(event);
            break;
    }
}

void CWorld::onGameEvent(const CEvent *event)
{
    std::vector<CGameObj *> effect;
    std::vector<CGameObj *> hook;

    CGameObjMan::GetObjs(0x50, effect);
    CGameObjMan::GetObjs(0x60, hook);
    int effectNum = effect.size();
    int hookNum = hook.size();
    for (int i = 0; i < effectNum; i++) {
        CEffectObj *obj = static_cast<CEffectObj *>(effect[i]);
        obj->onGame(event->type);
    }
    for (int i = 0; i < hookNum; i++) {
        CHookEffect *obj = static_cast<CHookEffect *>(hook[i]);
        obj->onGame(event->type);
    }
}

void CWorld::onEffectEvent(const CEvent *event)
{
    switch (event->type) {
        case EFFECT_HIT_1: {
            const Vec *pos = (const Vec *)event->data;
            new CDust(m_anim[0], pos, 24, 5);
            break;
        }
        case EFFECT_HIT_3: {
            const Vec *pos = (const Vec *)event->data;
            new CDust(m_anim[0], pos, 24, 7);
            break;
        }
        case EFFECT_CLEAN_1: {
            const Vec *pos = (const Vec *)event->data;
            m_sparkle1->start(pos);
            for (int i = 0; i < 3; i++) {
                new CRing(m_anim[2], pos, 48, 5, i, 2.0 * (1.0 / 60.0 * i));
            }
            PlaySound3D(HU3D_CAM1, 0x740, pos);
            break;
        }
        case EFFECT_CLEAN_3: {
            const Vec *pos = (const Vec *)event->data;
            m_sparkle3->start(pos);
            for (int i = 0; i < 3; i++) {
                new CRing(m_anim[2], pos, 48, 7, i, 2.0 * (1.0 / 60.0 * i));
            }
            PlaySound3D(HU3D_CAM1, 0x740, pos);
            break;
        }
    }
}

} // namespace m634
