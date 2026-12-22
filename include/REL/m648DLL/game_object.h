/* game_object.h -- CGameObj (game_object.cpp): an object that registers with CGameObjMan under an id at
 * construction. Not CGameObject of gameobject.cpp. */
#ifndef M648DLL_GAME_OBJECT_H
#define M648DLL_GAME_OBJECT_H

#include "REL/m648DLL/link.h"

/* size 0x10 */
class CGameObj : public CLinkItem {
public:
    CGameObj(int id);
    virtual ~CGameObj();           /* 0x08 */
    virtual void on_update() = 0; /* 0x0C */

    int getId() { return m_id; }
    CGameObj *next() { return static_cast<CGameObj *>(CLinkNode::next()); }

private:
    int m_id; /* 0x0C */
};

#endif
