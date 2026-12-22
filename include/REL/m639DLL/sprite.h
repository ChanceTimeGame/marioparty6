/* sprite.h -- m639::CSprite (sprite.cpp): a picture drawn straight to the frame. Size 0x24. */
#ifndef M639DLL_SPRITE_H
#define M639DLL_SPRITE_H

#include "REL/m639DLL/game.h"

namespace m639 {

class CSprite {
public:
    CSprite(ANIMDATA *anim, bool addF);
    CSprite(ANIMDATA *anim, ANIMDATA *mask, bool addF);
    void draw();
    static void Begin();

    float m_centerX;  /* 0x00 half the size of the picture */
    float m_centerY;  /* 0x04 */
    int m_no;         /* 0x08 the picture of the animation */
    float m_x;        /* 0x0C */
    float m_y;        /* 0x10 */
    float m_tpLvl;    /* 0x14 */
    ANIMDATA *m_anim; /* 0x18 */
    ANIMDATA *m_mask; /* 0x1C */
    u8 m_addF;        /* 0x20 */

    static float s_tpLvl; /* of all pictures */
};

} // namespace m639

#endif
