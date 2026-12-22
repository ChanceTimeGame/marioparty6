/* shadow.h -- shadow.cpp: the scene's one shadow camera, which sees the players and the fans. */
#ifndef M639DLL_SHADOW_H
#define M639DLL_SHADOW_H

#include "REL/m639DLL/model.h"

namespace m639 {

inline HU3D_MODELID GetId(const CModel *model)
{
    return model->id();
}

/* a sphere that the shadow camera has to see; the first members of a CCtrlPoint. Size 0x10 */
struct CSphere {
    CSphere() {}
    CSphere(const CSphere &s) : pos(s.pos), radius(s.radius) {}
    CSphere &operator=(const CSphere &s)
    {
        pos.x = s.pos.x;
        pos.y = s.pos.y;
        pos.z = s.pos.z;
        radius = s.radius;
        return *this;
    }
    void setRadius(float r) { radius = r; }

    Vec pos;      /* 0x0 */
    float radius; /* 0xC */
};

void CreateShadow(const Vec *dir);

} // namespace m639

#endif
