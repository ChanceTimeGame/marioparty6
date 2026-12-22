/* world.cpp -- creates the game's objects */
#include "REL/m653DLL/world.h"
#include "REL/m653DLL/camera_obj.h"
#include "REL/m653DLL/dossun.h"
#include "REL/m653DLL/player.h"
#include "REL/m653DLL/effect.h"
#include "REL/m653DLL/m653.h"
#include "REL/m653DLL/player_table_1vs1.h"
#include "REL/m653DLL/winner.h"
#include <algorithm>

namespace m653 {

class CWorldObj {
public:
    virtual ~CWorldObj() {}
    virtual void on_update() = 0;
};

/* never made; its contents are guesses. Size 0x24 */
struct CWorldWork {
    std::auto_ptr<CWorldObj> m_obj; /* 0x00 */
    int m_unk04[6];
    std::auto_ptr<CModel> m_model; /* 0x1C */
    std::auto_ptr<int> m_buf;      /* 0x20 */
};

/* the player number of each team */
static int s_playerTable[entry_num];

static ANIMDATA *LoadAnim(unsigned int dataNum)
{
    ANIMDATA *anim = HuSprAnimRead(HuDataSelHeapReadNum(dataNum, HU_MEMNUM_OVL, HEAP_MODEL));
    HuSprAnimLock(anim);
    return anim;
}

int GetPlayerNo(int team)
{
    return s_playerTable[team];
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
    GetPlayerTable1vs1(s_playerTable);
    m_anim.push_back(LoadAnim(0x70000B));
    int num = m_model.size();
    for (int i = 0; i < num; i++) {
        m_model[i]->setAttr(HU3D_ATTR_DISPOFF);
    }
    listen(1);
    PlayerInit();
}

CWorld::~CWorld()
{
    std::for_each(m_anim.begin(), m_anim.end(), std::ptr_fun(HuSprAnimKill));
    DeleteAll(m_model);
}

CPlayer *CWorld::createPlayer(int team)
{
    unsigned int dataNum = 0x70000D;
    CModel *body = new CModel(dataNum + team);
    CPlayer *player = new CPlayer(body, new CModel(0x700011), NULL, new CPlayerInfo(s_playerTable[team]), createSmoke());
    g_player[team] = player;
    body->setShadow();
    return player;
}

void CWorld::createWinner(int team)
{
    unsigned int dataNum = 0x70000D;
    CModel *body = new CModel(dataNum + team);
    CWinner *winner = new CWinner(body, new CModel(0x700011), new CPlayerChara(s_playerTable[team], 1));
    body->setShadow();
    Vec pos;
    pos.x = 0.0f;
    pos.y = 100.0f;
    pos.z = 243.14915f;
    winner->setPos(pos);
}

void CWorld::unused() {}

CSmoke *CWorld::createSmoke()
{
    CSmoke *smoke = new CSmoke(m_anim[0]);
    return smoke;
}

void CWorld::createCamera() {}

int CWorld::createStage()
{
    return 0;
}

void CWorld::createDossun()
{
    new CDossun;
}

void CWorld::on_event(const CEvent *event)
{
    switch (event->type) {
        case 0:
            createHitEffect((Vec *)event->data);
            break;
    }
}

} // namespace m653
