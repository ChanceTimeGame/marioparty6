/* battan.h -- m610::CBattan (obstacle.cpp): a flier over the course. The names are guesses. */
#ifndef M610DLL_BATTAN_H
#define M610DLL_BATTAN_H

#include "REL/m610DLL/game_object.h"
#include "REL/m610DLL/model.h"
#include <memory>

namespace m610 {

/* Size 0x24 */
class CBattan : public CGameObj {
public:
    CBattan(const CModel &model);
    virtual ~CBattan();
    virtual void on_update();
    void setPos(const Vec &pos)
    {
        m_pos.x = pos.x;
        m_pos.y = pos.y;
        m_pos.z = pos.z;
    }

private:
    Vec m_pos;                     /* 0x10 */
    std::auto_ptr<CModel> m_model; /* 0x1C */
    HU3D_MOTIONID m_motion;        /* 0x20 */
};

} // namespace m610

#endif
