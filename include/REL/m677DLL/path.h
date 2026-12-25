/* path.h -- m677::CPath (path.cpp): a point that moves through a list of places. Size 0x2C. */
#ifndef M677DLL_PATH_H
#define M677DLL_PATH_H

#include "REL/m677DLL/game.h"
#include <list>
#include <vector>

namespace m677 {

class CPath {
public:
    CPath();
    CPath(const Vec *pos, float speed);
    const Vec &getPos() const { return m_pos; }
    void setSpeed(float speed); /* metres per second */
    float getAngle();
    bool isEnd();
    void add(const Vec *pos);
    void add(const std::vector<Vec> &pos);
    static double Approach(Vec *pos, const Vec *goal, double way); /* returns the way that is left over */
    bool update();                                                 /* true at the end */

    Vec m_pos;             /* 0x00 */
    Vec m_0C;              /* 0x0C not written */
    float m_speed;         /* 0x18 cm per frame */
    float m_angle;         /* 0x1C degrees */
    std::list<Vec> m_goal; /* 0x20 */
};

} // namespace m677

#endif
