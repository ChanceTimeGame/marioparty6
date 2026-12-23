/* hit.h -- m634::CHitObj, CHitSphere and CHitBox (hit.cpp): what the players and the furniture show to each other for the
 * touch test, on one global list. */
#ifndef M634DLL_HIT_H
#define M634DLL_HIT_H

#include "REL/m634DLL/game_object2.h"
#include "REL/m634DLL/util.h"
#include <vector>

namespace m634 {

/* what a CHitObj belongs to */
enum {
    HIT_NONE = -1,
    HIT_PLAYER_1 = 0,      /* the single player */
    HIT_PLAYER_3 = 1,      /* 1 to 3: the players of the other team */
    HIT_FURNITURE_1 = 4, /* what the single player can hit */
    HIT_FURNITURE_3 = 5  /* what the other team can hit */
};

/* Size 0x24 */
class CHitObj {
public:
    enum { SHAPE_SPHERE = 0, SHAPE_BOX = 1 };

    CHitObj(int shape) : m_shape(shape), m_hit(HIT_NONE), m_type(HIT_NONE), m_enable(false) {}

    int getShape() const { return m_shape; }
    int getHit() const { return m_hit; }
    void setType(int type) { m_type = type; }
    int getType() const { return m_type; }
    const bool isEnable() const { return m_enable; }

    static std::vector<CHitObj *> s_list; /* all of them */

    Vec m_pos;     /* 0x00 */
    int m_shape;   /* 0x0C */
    int m_hit;     /* 0x10 the type of what it touches, HIT_NONE for nothing */
    Mtx *m_mtx;    /* 0x14 a box's rotation, its owner's; only draw() reads it */
    int m_type;    /* 0x18 */
    bool m_enable; /* 0x1C */

    virtual ~CHitObj() {} /* declared here: the virtual table's pointer comes after the data, at 0x20 */
};

/* its hook model draws the shape, but is never shown. Size 0x3C */
class CHitSphere : public CHitObj, public CHookObj {
public:
    CHitSphere(float radius);
    virtual ~CHitSphere() {}
    virtual void on_update();
    virtual void draw(Mtx *mtx);
    float getRadius() const { return m_radius; }

    float m_radius; /* 0x38 */
};

/* Size 0x44 */
class CHitBox : public CHitObj, public CHookObj {
public:
    CHitBox(float x, float y, float z);
    virtual ~CHitBox() {}
    virtual void on_update();
    virtual void draw(Mtx *mtx);
    float getSizeX() const { return m_sizeX; }
    float getSizeY() const { return m_sizeY; }
    float getSizeZ() const { return m_sizeZ; }

    float m_sizeX; /* 0x38 */
    float m_sizeY; /* 0x3C */
    float m_sizeZ; /* 0x40 */
};

bool HitCheck(const CHitSphere *a, const CHitSphere *b);
bool HitCheck(const CHitBox *box, const CHitSphere *sphere);
void HitCheckAll(); /* once a frame */

} // namespace m634

#endif
