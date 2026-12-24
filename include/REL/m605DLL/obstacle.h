/* obstacle.h -- m605::CObstacle (obstacle.cpp): what stands on the course: rocks, and things that start to move when the
 * ball reaches them. The names are guesses. */
#ifndef M605DLL_OBSTACLE_H
#define M605DLL_OBSTACLE_H

#include "REL/m605DLL/game_object.h"
#include "REL/m605DLL/model.h"
#include "REL/m605DLL/sphere.h"

namespace m605 {

/* Size 0x30 */
class CObstacle : public CGameObj {
public:
    CObstacle(int dataNum, const Vec *pos);
    virtual void on_update();
    virtual ~CObstacle();
    static bool Check(CSphere *sphere); /* true when the sphere touches one */
    float getRadius() const { return m_radius; }

private:
    Vec m_pos;      /* 0x10 with the radius a CSphere */
    float m_radius; /* 0x1C 0: nobody can touch it */
    CModel m_model; /* 0x20 */
    int m_dataNum;  /* 0x24 */
    int m_unk28;
    bool m_startF;  /* 0x2C */
};

} // namespace m605

#endif
