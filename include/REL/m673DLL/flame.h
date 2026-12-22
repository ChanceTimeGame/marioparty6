/* flame.h -- m673::CFlame (flame.cpp): the boss's fire. Size 0x50. */
#ifndef M673DLL_FLAME_H
#define M673DLL_FLAME_H

#include "REL/m673DLL/game_object2.h"
#include <vector>

namespace m673 {

class CFlameItem;

/* Size 0x28 */
class CFlameBase : public CHookObj {
public:
    CFlameBase(ANIMDATA *anim, const Vec &pos, int num);

    ANIMDATA *m_anim; /* 0x14 */
    Vec m_pos;        /* 0x18 */
    int m_num;        /* 0x24 */
};

class CFlame : public CFlameBase {
public:
    CFlame(ANIMDATA *anim, int num, int layer, const Vec &pos);
    virtual ~CFlame();
    virtual void on_update();
    virtual void draw(Mtx *mtx);
    void start(float rotY);
    void stop();
    void setPos(const Vec &pos) { PSVECAdd(&m_ofs, &pos, &m_pos); }

    Vec m_ofs;                        /* 0x28 from the boss to the mouth */
    float m_rotY;                     /* 0x34 */
    float m_38;                       /* 0x38 */
    int m_count;                      /* 0x3C */
    bool m_onF;                       /* 0x40 */
    std::vector<CFlameItem *> m_item; /* 0x44 */
};

} // namespace m673

#endif
