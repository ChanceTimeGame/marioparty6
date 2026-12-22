/* icon.h -- m639::CIcon (icon.cpp): one textured quad on the screen, with an optional mask. Size 0x24 */
#ifndef M639DLL_ICON_H
#define M639DLL_ICON_H

#include "REL/m639DLL/game.h"

namespace m639 {

class CIcon {
public:
    CIcon(ANIMDATA *anim, bool addF);
    CIcon(ANIMDATA *anim, ANIMDATA *mask, bool addF);
    static void SetupGX();
    void draw();

    float m_w;        /* 0x00 half the width */
    float m_h;        /* 0x04 half the height */
    int m_no;         /* 0x08 the picture of m_anim, none outside its range */
    float m_x;        /* 0x0C the centre */
    float m_y;        /* 0x10 */
    float m_tpLvl;    /* 0x14 */
    ANIMDATA *m_anim; /* 0x18 */
    ANIMDATA *m_mask; /* 0x1C its alpha; NULL for none */
    bool m_addF;      /* 0x20 additive blending */
};

extern float g_iconTPLvl; /* of every icon */

} // namespace m639

#endif
