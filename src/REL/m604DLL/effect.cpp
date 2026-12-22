/* effect.cpp -- CEffect: loads the textures of the particle effects. The file name is ours. */
#include "REL/m604DLL/effect.h"

namespace m604 {

static const int s_animData[CEffect::ANIM_NUM] = { 0x3F0003 };

CEffect::CEffect()
{
    for (int i = 0; i < ANIM_NUM; i++) {
        m_anim[i] = HuSprAnimRead(HuDataSelHeapReadNum(s_animData[i], HU_MEMNUM_OVL, HEAP_MODEL));
        HuSprAnimLock(m_anim[i]);
    }
}

CEffect::~CEffect()
{
    for (int i = 0; i < ANIM_NUM; i++) {
        HuSprAnimKill(m_anim[i]);
    }
}

void CEffect::on_new_mode(int mode)
{
    m_execFlags &= ~(1 << mode);
}

void CEffect::on_update() {}

} // namespace m604
