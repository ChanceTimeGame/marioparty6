/* world.cpp -- creates the game's objects. The file name is ours: retail has no Id string here. */
#include "REL/m610DLL/world.h"
#include "REL/m610DLL/bar.h"
#include "REL/m610DLL/battan.h"
#include "REL/m610DLL/dossun.h"
#include "REL/m610DLL/m610.h"
#include "REL/m610DLL/player.h"
#include "REL/m610DLL/sea.h"
#include "REL/m610DLL/torch.h"
#include "REL/m610DLL/util.h"
#include "REL/m610DLL/vector3.h"
#include "REL/m610DLL/winner.h"
#include <algorithm>

extern "C" int sprintf(char *str, const char *format, ...);

namespace m610 {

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

/* the flier's model by day and by night */
static const unsigned int s_battanModel[] = { 0x450008, 0x450009 };

CWorld::CWorld() : m_octTree(new COctTreeMan(new CArchive(0x450006)))
{
    m_anim.push_back(LoadAnim(0x45000F));
    m_anim.push_back(LoadAnim(0x450010));
    m_anim.push_back(LoadAnim(0x450011));
    m_anim.push_back(LoadAnim(0x450012));
    m_anim.push_back(LoadAnim(0x450013));
    m_anim.push_back(LoadAnim(0x450014));
    m_anim.push_back(LoadAnim(0x450015));
    m_model.push_back(new CModel(s_battanModel[GWMgTimeGet()]));
    m_model.push_back(new CModel(0x450007U));
    const int num = m_model.size();
    for (int i = 0; i < num; i++) {
        m_model[i]->setAttr(HU3D_ATTR_DISPOFF);
    }
    if (GWMgTimeGet() == 0) {
        Hu3DBGColorSet(210, 200, 220);
    } else {
        Hu3DBGColorSet(100, 90, 160);
    }
    listen(1);
    PlayerInit();
}

CWorld::~CWorld()
{
    std::for_each(m_anim.begin(), m_anim.end(), std::ptr_fun(HuSprAnimKill));
    DeleteAll(m_model);
}

CPlayer *CWorld::createPlayer(int playerNo)
{
    unsigned int dataNum = 0x450016;
    if (GWMgTimeGet() != 0) {
        dataNum += 4;
    }
    CModel *body = new CModel(dataNum + playerNo);
    CPlayer *player = new CPlayer(
        body, new CModel(0x45001EU), new CTriColli(m_octTree.get()), new CPlayerInfo(playerNo), createSmoke());
    g_player[playerNo] = player;
    body->setShadow();
    if (GWMgTimeGet() != 0) {
        body->constAttrOff("corn01");
    }
    player->setPos(CVec3(GetLineupX(playerNo, PLAYER_MAX, 800), 0.0f, 0.0f));
    return player;
}

void CWorld::createWinner(int playerNo)
{
    static const Vec pos = { 0.0f, 0.0f, -4000.0f };
    unsigned int dataNum = 0x450016;
    if (GWMgTimeGet() != 0) {
        dataNum += 4;
    }
    CModel *body = new CModel(dataNum + playerNo);
    CWinner *winner = new CWinner(body, new CModel(0x45001EU), new CPlayerChara(playerNo, 1));
    body->setShadow();
    if (GWMgTimeGet() != 0) {
        body->constAttrOff("corn01");
    }
    winner->setPos(pos);
}

/* only by night */
void CWorld::createTorch()
{
    if (GWMgTimeGet() != 0) {
        CModel hook(0x45000CU);
        for (int i = 0; i < 6; i++) {
            char name[128];
            Vec pos;
            sprintf(name, "torch%02d", i + 1);
            hook.getObjPos(name, &pos);
            CTorch *torch = new CTorch(m_anim[ANIM_TORCH]);
            ((CModel &)(CParticle &)*torch).setPos(&pos);
        }
    }
}

CSmoke *CWorld::createSmoke()
{
    CSmoke *smoke = new CSmoke(m_anim[ANIM_EFFECT]);
    return smoke;
}

void CWorld::createStage()
{
    int dataNum = GWMgTimeGet() == 0 ? 0 : 3;
    CModel *stage = new CModel(0x450000U + dataNum);
    CModel *model1 = new CModel(0x450001U + dataNum);
    CModel *model2 = new CModel(0x450002U + dataNum);
    stage->setLightInfo(false);
    stage->setShadowMap();
    stage->setLayer(2);
    model1->setLayer(2);
    model2->setLayer(0);
    m_model.push_back(stage);
    m_model.push_back(model1);
    m_model.push_back(model2);
}

CSea *CWorld::createSea()
{
    CSea *sea;
    if (GWMgTimeGet() == 0) {
        sea = new CSea(m_anim[ANIM_SEA], m_anim[ANIM_SEA2]);
    } else {
        sea = new CSea(m_anim[ANIM_SEA], m_anim[ANIM_SEA2_NIGHT]);
    }
    return sea;
}

void CWorld::createObstacle()
{
    CModel hook(0x45000BU);
    for (int i = 0; i < 6; i++) {
        char name[128];
        Vec pos;
        sprintf(name, "battan%d", i + 1);
        hook.getObjPos(name, &pos);
        CBattan *battan = new CBattan(*m_model[0]);
        battan->setPos(pos);
    }
    for (int i = 0; i < 4; i++) {
        char name[128];
        Vec pos;
        sprintf(name, "dossun%d", i + 1);
        hook.getObjPos(name, &pos);
        new CDossun(*m_model[1], m_anim[ANIM_SHADOW], &pos);
    }
    int night = GWMgTimeGet() == 0 ? 0 : 1;
    CModel *model = new CModel(0x45000DU + night);
    new CBar(model);
}

void CWorld::on_event(const CEvent *event)
{
    switch (event->type) {
        case 0: {
            Vec *pos = (Vec *)event->data;
            new CHitEffect(m_anim[ANIM_EFFECT], pos);
            break;
        }
        case 1: {
            Vec *pos = (Vec *)event->data;
            new CDustEffect(m_anim[ANIM_EFFECT], pos);
            break;
        }
    }
}

/* the place of one of num things that stand width apart around 0 */
int GetLineupX(int no, int num, int width)
{
    num--;
    return width * no - width * num / 2;
}

} // namespace m610
