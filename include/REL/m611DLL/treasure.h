/* treasure.h -- m611::CTreasure (treasure.cpp): the 20 things on the sea bed that the players' cranes can catch.
 * Size 0x154. The name is a guess: the file prints "Takara". */
#ifndef M611DLL_TREASURE_H
#define M611DLL_TREASURE_H

#include "REL/m611DLL/gameobject.h"
#include "REL/m611DLL/model.h"
#include "REL/m611DLL/singleton.h"

namespace m611 {

class CTreasure : public CGameObject, public CSingleton<CTreasure>, public CModel {
public:
    enum { NUMBEROF_TREASURE = 20 };
    enum { TYPE_NONE = -1, TYPE_0, TYPE_1, TYPE_BOMB };

    static void GetStartPos(Vec *pos);
    CTreasure();
    void calcPush(Vec *a, Vec *b, Vec *pushA, Vec *pushB);
    void scatter(); /* moves them apart, and away from where the players start */
    int getNearestPos(Vec *out, Vec *pos, int skip); /* the number of the nearest one but skip, or -1 */
    int getNearest(Vec *pos);
    int take(Vec *pos);  /* the type of the one under pos, which is then gone, or -1 */
    int check(Vec *pos); /* the same, but leaves it there */
    int getType(int no); /* returns no (retail bug); not used */
    int getRandomPos(Vec *out);
    virtual void on_update();
    virtual void on_new_mode(int mode);
    static void Hook(HU3D_MODEL *modelP, Mtx *mtx);
    void draw(Mtx *mtx); /* not used */
    virtual ~CTreasure();

    /* 0x10 CModel: the hook model */
    int m_type[NUMBEROF_TREASURE]; /* 0x14 -1 when taken */
    Vec m_pos[NUMBEROF_TREASURE];  /* 0x64 */
};

} // namespace m611

#endif
