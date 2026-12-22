/* target.h -- m648::CTarget: what one player hits. Size 0x68 */
#ifndef M648DLL_TARGET_H
#define M648DLL_TARGET_H

#include "REL/m648DLL/game.h"
#include "REL/m648DLL/tlink.h"

namespace m648 {

class CTarget : public TLinkItem<CTarget> {
public:
    CTarget(Vec *pos);
    void hit(bool finish);
    void miss();
    bool isReady() { return m_readyF; }

    u8 pad08[0x15]; /* 0x08 */
    bool m_readyF;  /* 0x1D */
    u8 pad20[0x48]; /* 0x20 */
};

} // namespace m648

#endif
