/* ctrl_point.h -- CCtrlPoint (ctrl_point.cpp): a weighted control point of a curve. Every point is on one global
 * singly linked list; collect() gathers those of a curve number. Size 0x1C. */
#ifndef M652DLL_CTRL_POINT_H
#define M652DLL_CTRL_POINT_H

#include "REL/m652DLL/game.h"
#include <vector>

class CCtrlPoint {
public:
    CCtrlPoint(int id);
    CCtrlPoint(const CCtrlPoint &p);
    CCtrlPoint(const Quaternion &pos, int id);
    CCtrlPoint(const Vec &pos, int id);
    CCtrlPoint &operator=(const CCtrlPoint &p);
    void setPos(const Quaternion &pos);
    void setPos(const Vec &pos);
    ~CCtrlPoint();

    static void Collect(std::vector<CCtrlPoint *> &list, int id);
    static void CollectActive(std::vector<CCtrlPoint *> &list, int id);

    void link();
    void unlink();
    void setId(int id);
    void disable();
    void enable();
    void deactivate();
    void activate();
    void setW(float weight) { w = weight; }
    float getW() const { return w; }

    float x;            /* 0x00 */
    float y;            /* 0x04 */
    float z;            /* 0x08 */
    float w;            /* 0x0C the weight, 1.0 by default */
    int m_id : 30;      /* 0x10 the curve number */
    u8 m_enable : 1;    /* 0x14 */
    u8 m_active : 1;
    CCtrlPoint *m_next; /* 0x18 */
};

#endif
