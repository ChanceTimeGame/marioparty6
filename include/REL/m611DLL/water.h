#ifndef M611DLL_WATER_H
#define M611DLL_WATER_H

#include "REL/m611DLL/gameobject.h"
#include "REL/m611DLL/model.h"
#include "REL/m611DLL/singleton.h"
#include "REL/m611DLL/tlink.h"

namespace m611 {

/* Size 0x28 */
class CRipple : public TLinkItem<CRipple>, public CModel {
public:
    CRipple(Vec *pos, float maxRadius);
    ~CRipple();

    Vec m_pos;         /* 0x0C */
    float m_radius;    /* 0x18 */
    float m_maxRadius; /* 0x1C */
    u8 m_alpha;        /* 0x20 */
    int m_unk24;       /* 0x24 */
};

} // namespace m611

#endif
