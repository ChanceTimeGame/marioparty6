/* world.cpp -- creates the players and the effects. The file name is ours: retail has no Id string here. */
#include "REL/m605DLL/world.h"
#include "REL/m605DLL/effect.h"
#include "REL/m605DLL/m605.h"
#include "REL/m605DLL/p_chara.h"
#include "REL/m605DLL/player.h"
#include "REL/m605DLL/torch.h"
#include <algorithm>

namespace m605 {

static ANIMDATA *LoadAnim(unsigned int dataNum)
{
    ANIMDATA *anim = HuSprAnimRead(HuDataSelHeapReadNum(dataNum, HU_MEMNUM_OVL, HEAP_MODEL));
    HuSprAnimLock(anim);
    return anim;
}

CWorld::CWorld() : m_octTree(new COctTreeMan(new CArchive(0x400017)))
{
    g_octTree = m_octTree.get();
    m_anim[ANIM_DUST] = LoadAnim(0x400018);
    m_anim[ANIM_BALL_DUST] = LoadAnim(0x400019);
    m_anim[ANIM_2] = LoadAnim(0x40001A);
    m_anim[ANIM_TORCH] = LoadAnim(0x40001B);
}

CWorld::~CWorld()
{
    std::for_each(m_anim, m_anim + ANIM_MAX, std::ptr_fun(HuSprAnimKill));
}

CPlayer *CWorld::createPlayer(int playerNo)
{
    CTriColli *colli = new CTriColli(m_octTree.get());
    CPlayerChara *chara = new CPlayerChara(playerNo, 2);
    return new CPlayer(chara, colli, playerNo);
}

CTorch *CWorld::createTorch()
{
    CTorch *torch = new CTorch(m_anim[ANIM_TORCH]);
    return torch;
}

void CWorld::CreateDust(const Vec *pos)
{
    new CDust(getInstance()->m_anim[ANIM_DUST], pos);
}

CBallDust *CWorld::CreateBallDust()
{
    CWorld *world = getInstance();
    CBallDust *dust = new CBallDust(world->m_anim[ANIM_BALL_DUST], world->m_anim[ANIM_DUST]);
    return dust;
}

} // namespace m605
