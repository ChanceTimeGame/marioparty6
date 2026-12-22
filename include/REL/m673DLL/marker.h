/* marker.h -- m673::CMarker (marker.cpp): a square picture on the floor. Size 0x2C. */
#ifndef M673DLL_MARKER_H
#define M673DLL_MARKER_H

#include "REL/m673DLL/game_object2.h"

namespace m673 {

class CMarker : public CGameObj, public CModel {
public:
    CMarker(ANIMDATA *anim, const Vec &pos);
    virtual ~CMarker();
    virtual void on_update();
    void setShow(bool showF);
    static void Hook(HU3D_MODEL *modelP, Mtx *mtx);
    void draw(Mtx *mtx);

private:
    ANIMDATA *m_anim; /* 0x14 */
    Vec m_pos;        /* 0x18 */
    float m_scale;    /* 0x24 */
    float m_level;    /* 0x28 */
};

} // namespace m673

#endif
