/* hit_obj.h -- m628::CHitObj, CHitSphere and CHitCylinder: what the light and the players touch, on one global list. The
 * names are guesses. */
#ifndef M628DLL_HIT_OBJ_H
#define M628DLL_HIT_OBJ_H
#include "REL/m628DLL/game.h"
#include "REL/m628DLL/util.h"
#include <vector>
namespace m628 {
enum { HIT_NONE = -1 };
class CHitObj {
public:
    enum { SHAPE_CYLINDER = 0, SHAPE_SPHERE = 1 };
    CHitObj(int shape) : m_shape(shape), m_hit(HIT_NONE), m_type(HIT_NONE), m_enable(false) {}
    void setPos(const Vec &pos) { Vec *dst = &m_pos; CopyVec(*dst, pos); }
    static std::vector<CHitObj *> s_list;
    Vec m_pos;
    int m_shape;
    int m_hit;
    Mtx *m_mtx;
    int m_type;
    bool m_enable;
    virtual ~CHitObj() {}
};
class CHitSphere : public CHitObj {
public:
    CHitSphere(float radius) : CHitObj(SHAPE_SPHERE), m_radius(radius) { s_list.push_back(this); }
    virtual ~CHitSphere() {}
    float m_radius;
};
class CHitCylinder : public CHitObj {
public:
    CHitCylinder(float radius, float length) : CHitObj(SHAPE_CYLINDER), m_radius(radius), m_length(length) { s_list.push_back(this); }
    virtual ~CHitCylinder() {}
    float m_radius;
    float m_length;
};
}
#endif
