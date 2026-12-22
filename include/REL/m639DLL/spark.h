/* spark.h -- spark.cpp: m639::CSpark, a burst of electric sparks, and m639::CSparkLine, one of them. */
#ifndef M639DLL_SPARK_H
#define M639DLL_SPARK_H

#include "REL/m639DLL/game_object2.h"
#include <list>

namespace m639 {

/* two points at a fixed distance, moved by their last step. Size 0x44 */
class CSparkLine {
public:
    CSparkLine(const Vec &pos, const Vec &move);
    bool update(); /* false when its life is over */
    void draw();

    Vec m_pos[2];    /* 0x00 */
    Vec m_move[2];   /* 0x18 */
    Vec m_startMove; /* 0x30 */
    float m_length;  /* 0x3C */
    float m_life;    /* 0x40 the way it has left */
};

/* deletes itself with its last line. Size 0x20 */
class CSpark : public CHookObj {
public:
    CSpark(const Vec &pos, const Vec &move);
    virtual ~CSpark();
    virtual void on_update();
    virtual void draw(Mtx *mtx);

    std::list<CSparkLine> m_line; /* 0x14 */
};

} // namespace m639

#endif
