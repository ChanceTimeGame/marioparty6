/* shadow.h -- shadow.cpp: the scene's one shadow camera, which sees the players and the fans. */
#ifndef M639DLL_SHADOW_H
#define M639DLL_SHADOW_H

#include "REL/m639DLL/game.h"

namespace m639 {

/* a sphere that the shadow camera has to see; the first members of a CCtrlPoint. Size 0x10 */
struct CSphere {
    void setRadius(float r) { radius = r; }

    Vec pos;      /* 0x0 */
    float radius; /* 0xC */
};

void CreateShadow(const Vec *dir);

} // namespace m639

#endif
