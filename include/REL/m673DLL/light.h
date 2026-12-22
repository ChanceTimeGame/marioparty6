/* light.h -- m673::CLight (light.cpp): a square on the floor that shows the lit scene of CSceneCopy through a mask. Size
 * 0x2C. */
#ifndef M673DLL_LIGHT_H
#define M673DLL_LIGHT_H

#include "REL/m673DLL/game_object2.h"

namespace m673 {

class CLight : public CHookObj {
public:
    CLight(const Vec *pos, float size, ANIMDATA *maskAnim);
    virtual ~CLight();
    virtual void on_update();
    virtual void draw(Mtx *mtx);
    void setShow(bool showF);
    void setSize(float size) { m_size = size; }
    void setLevel(float level) { m_level = level; }
    void setColor(const GXColor &color) { m_color = color; }

private:
    const Vec *m_pos;     /* 0x14 the owner's */
    float m_size;         /* 0x18 */
    ANIMDATA *m_maskAnim; /* 0x1C */
    float m_level;        /* 0x20 */
    GXColor m_color;      /* 0x24 */
    bool m_showF;         /* 0x28 */
};

} // namespace m673

#endif
