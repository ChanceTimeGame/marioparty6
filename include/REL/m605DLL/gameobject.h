/* gameobject.h -- CGameObject (gameobject.cpp): a polymorphic object on the global ObjectList.
 * SetObjExecMode(m) sets bit (1 << m) in every object and calls on_new_mode(m); an object clears its bit when it
 * has finished that mode; CheckObjExec() is true when no bit is left. Size 0x10. */
#ifndef M605DLL_GAMEOBJECT_H
#define M605DLL_GAMEOBJECT_H

#include "REL/m605DLL/link.h"

class CGameObject : public CLinkItem {
public:
    CGameObject()
    {
        m_execFlags = 0;
        insertBack(&ObjectList);
    }
    virtual ~CGameObject() {}               /* 0x08 */
    virtual void on_new_mode(int mode) = 0; /* 0x0C */
    virtual void on_update() {}             /* 0x10 */

    static void SetObjExecMode(int mode);
    static bool CheckObjExec();
    static void UpdateAll();
    static void Close();
    static int GetUpdateMode();

    static CLinkList ObjectList;

    int m_execFlags; /* 0x0C */
};

#endif
