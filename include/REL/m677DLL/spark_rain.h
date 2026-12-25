/* spark_rain.h -- m677::CSparkRain (spark_rain.cpp): sparks that fly down from a place and leave a trail. It deletes itself after the
 * last one. The names are guesses. Size 0x20. */
#ifndef M677DLL_SPARK_RAIN_H
#define M677DLL_SPARK_RAIN_H

#include "REL/m677DLL/game.h"
#include "REL/m677DLL/game_object2.h"
#include <list>
#include <vector>

namespace m677 {

class CSparkRain : public CHookObj {
public:
    /* num sparks fly len cm in sec seconds */
    CSparkRain(const Vec *pos, float len, float sec, int num);
    virtual ~CSparkRain();
    virtual void on_update();
    virtual void draw(Mtx *mtx);

private:
    /* size 0x24 */
    class CPart {
    public:
        CPart(const Vec &pos, const Vec &vel, float len);
        bool update(); /* false at the end of its way */
        void draw();

    private:
        std::vector<Vec> m_trail; /* 0x00 the last places, a ring */
        Vec m_vel;                /* 0x0C */
        float m_len;              /* 0x18 */
        float m_rest;             /* 0x1C */
        u32 m_no;                 /* 0x20 the newest place */
    };

    std::list<CPart> m_part; /* 0x14 */
};

} // namespace m677

#endif
