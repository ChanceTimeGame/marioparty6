/* hit_obj.h -- the shapes that hit.cpp tests: a sphere (a player) and the round end of a beam. The names are guesses. */
#ifndef M628DLL_HIT_OBJ_H
#define M628DLL_HIT_OBJ_H
#include "REL/m628DLL/game.h"
#include "REL/m628DLL/util.h"
#include <vector>
namespace m628 {
enum {
    HIT_NONE = -1,
    HIT_BEAM = 0,  /* touches a beam */
    HIT_SPHERE = 1 /* touches a sphere of type 0 */
};
class CHitObj {
public:
    enum { SHAPE_CYLINDER = 0, SHAPE_SPHERE = 1 };
    CHitObj(int shape) : m_shape(shape), m_hit(HIT_NONE), m_type(HIT_NONE), m_enable(false) {}
    Vec &setPos(const Vec &pos) { return CopyVec(getPos(), pos); }
    /* moves it; returns where it is now */
    const Vec &movePos(const Vec &pos)
    {
        setPos(pos);
        return getPos();
    }
    void setEnable(bool enable) { m_enable = enable; }
    Vec &getPos() { return m_pos; }
    int getShape() const { return m_shape; }
    int getHit() const { return m_hit; }
    Mtx *getMtx() const { return m_mtx; }
    int getType() const { return m_type; }
    const bool isEnable() const { return m_enable; }
    static std::vector<CHitObj *> s_list; /* all of them */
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
    float getRadius() const { return m_radius; }
    float m_radius;
};
class CHitCylinder : public CHitObj {
public:
    CHitCylinder(float radius, float length) : CHitObj(SHAPE_CYLINDER), m_radius(radius), m_length(length) { s_list.push_back(this); }
    virtual ~CHitCylinder() {}
    float getRadius() const { return m_radius; }
    float getLength() const { return m_length; }
    float m_radius;
    float m_length;
};
}
#endif
