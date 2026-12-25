/* effect_man.cpp -- creates the particles. The file name is ours: retail has no Id string here. */
#include "REL/m677DLL/effect_man.h"
#include "REL/m677DLL/effect.h"

namespace m677 {

static const unsigned int s_anim[] = { 0x880031, 0x880035, 0x880033, 0x880034, 0x880032 };

ANIMDATA *LoadAnim(unsigned int dataNum)
{
    ANIMDATA *anim = HuSprAnimRead(HuDataSelHeapReadNum(dataNum, HU_MEMNUM_OVL, HEAP_MODEL));
    HuSprAnimLock(anim);
    return anim;
}

CEffectMan::CEffectMan()
{
    for (int i = 0; i < 5; i++) {
        push_back(LoadAnim(s_anim[i]));
    }
}

CEffectMan::~CEffectMan()
{
}

void CEffectMan::createSmoke(const Vec *pos, int num, float size, float speed, int fade)
{
    new CSmoke((*this)[0], pos, num, size, speed, fade);
}

void CEffectMan::createSpark(const Vec *pos, int num, float size, float speed)
{
    new CSpark((*this)[1], pos, num, size, speed);
}

void CEffectMan::createDust(const Vec *pos, int num, float size, float speed, int fade)
{
    new CDust((*this)[0], pos, num, size, speed, fade);
}

void CEffectMan::createTwinkle(const Vec *pos, int num, float size)
{
    new CTwinkle((*this)[4], pos, num, size);
}

} // namespace m677
