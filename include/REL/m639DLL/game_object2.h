/* game_object2.h -- CHookObj (game_object2.cpp): a CGameObj with a hook model that calls draw(). */
#ifndef M639DLL_GAME_OBJECT2_H
#define M639DLL_GAME_OBJECT2_H

#include "REL/m639DLL/game_object.h"
#include "REL/m639DLL/model.h"

/* size 0x14 */
class CHookObj : public CGameObj, public CModel {
public:
    CHookObj(int id);
    virtual ~CHookObj();
    virtual void draw(Mtx *mtx) = 0; /* 0x10 */

private:
    static void Hook(HU3D_MODEL *modelP, Mtx *mtx);
};

#endif
