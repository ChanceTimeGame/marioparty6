/* game_object.h -- CGameObj (game_object.cpp): an object that registers with CGameObjMan under an id at
 * construction. Not CGameObject of gameobject.cpp. */
#ifndef M648DLL_GAME_OBJECT_H
#define M648DLL_GAME_OBJECT_H

#include "REL/m654DLL/link.h"

/* a list item that knows the type of its neighbours */
template <class T>
class CLinkItemT : public CLinkNode {
public:
    CLinkItemT() {}
    T *next() { return static_cast<T *>(m_next); }
};

/* a list whose items are T */
template <class T>
class CLinkListT : public CLinkNode {
public:
    CLinkNode *begin() { return m_next; }
    CLinkNode *last() { return m_prev; }
    template <class U> U *begin() { return static_cast<U *>(begin()); }
    template <class U> U *last() { return static_cast<U *>(last()); }
    CLinkNode *end() { return this; }
};

/* size 0x10 */
class CGameObj : public CLinkItemT<CGameObj> {
public:
    CGameObj(int id);
    virtual ~CGameObj();          /* 0x08 */
    virtual void on_update() = 0; /* 0x0C */

    int getId() { return m_id; }

private:
    int m_id; /* 0x0C */
};

#endif
