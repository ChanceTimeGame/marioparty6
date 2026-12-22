#include "REL/m622DLL/effect.h"

namespace m622 {

CEffect::CEffect() {}

CEffect::~CEffect() {}

void CEffect::on_new_mode(int mode)
{
    m_execFlags &= ~(1 << mode);
}

void CEffect::on_update() {}

} // namespace m622
