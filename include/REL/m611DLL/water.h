#ifndef M611DLL_WATER_H
#define M611DLL_WATER_H

#include "REL/m611DLL/gameobject.h"
#include "REL/m611DLL/model.h"
#include "REL/m611DLL/singleton.h"
#include "REL/m611DLL/tlink.h"

namespace m611 {

/* Size 0x10 */
class CWaterSpray : public TLinkItem<CWaterSpray> {
public:
    CWaterSpray(Vec *pos);

    int m_unk08[2];
};

/* Size 0x10 */
class CWaterDrop : public TLinkItem<CWaterDrop> {
public:
    CWaterDrop(Vec *pos);

    int m_unk08[2];
};

/* Size 0x28 */
class CRipple : public TLinkItem<CRipple> {
public:
    CRipple(Vec *pos, float maxRadius);

    int m_unk08[8];
};

/* Size 0x28 */
class CRing : public TLinkItem<CRing> {
public:
    CRing(Vec *pos, float maxRadius);

    int m_unk08[8];
};

/* Size 0x2C */
class CWake : public TLinkItem<CWake> {
public:
    CWake(Vec *pos, float rotY);

    int m_unk08[9];
};

/* Size 0x28 */
class CSink : public TLinkItem<CSink> {
public:
    CSink(Vec *pos);

    int m_unk08[8];
};

/* Size 0x24 */
class CRope : public TLinkItem<CRope> {
public:
    CRope();
    ~CRope();
    void setPos(Vec *top, Vec *end)
    {
        m_top.x = top->x;
        m_top.y = top->y;
        m_top.z = top->z;
        m_end.x = end->x;
        m_end.y = end->y;
        m_end.z = end->z;
    }

    int m_unk08;
    Vec m_top; /* 0x0C */
    Vec m_end; /* 0x18 */
};

/* Size 0x24 */
class CNotice : public TLinkItem<CNotice> {
public:
    CNotice();
    ~CNotice();
    void show();
    void setPos(Vec *pos)
    {
        m_pos.x = pos->x;
        m_pos.y = pos->y;
        m_pos.z = pos->z;
    }

    int m_unk08[4];
    Vec m_pos; /* 0x18 */
};

} // namespace m611

#endif
