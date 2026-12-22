/* hole.h -- m681::CHole (hole.cpp): a round hole in the floor. It clears the Z buffer inside a circle, then draws a
 * dark rim around it. Size 0x54 */
#ifndef M681DLL_HOLE_H
#define M681DLL_HOLE_H

#include "REL/m681DLL/game_object2.h"
#include <vector>

namespace m681 {

class CHole : public CHookObj {
public:
    CHole(const Vec &pos, float radius);
    virtual ~CHole();
    virtual void on_update();
    virtual void draw(Mtx *mtx);
    void drawHole();
    void drawRim();

private:
    Vec m_pos;             /* 0x14 */
    float m_radius;        /* 0x20 */
    int m_div;             /* 0x24 */
    std::vector<s8> m_buf; /* 0x28 4x4 Z24X8, all at the far plane */
    GXTexObj m_tex;        /* 0x34 */
};

} // namespace m681

#endif
