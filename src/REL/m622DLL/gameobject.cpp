/* gameobject.cpp -- the object list and its per-mode update. */
#include "REL/m622DLL/gameobject.h"

CLinkList CGameObject::ObjectList;
static int s_updateMode;

void CGameObject::SetObjExecMode(int mode)
{
    CLinkNode *p = ObjectList.begin<CGameObject>();
    CLinkNode *end = ObjectList.end();

    s_updateMode = mode;
    for (; p != end; p = p->next()) {
        static_cast<CGameObject *>(p)->m_execFlags |= 1 << mode;
        static_cast<CGameObject *>(p)->on_new_mode(mode);
    }
}

/* true when no object still runs the current mode */
bool CGameObject::CheckObjExec()
{
    CLinkNode *p = ObjectList.begin<CGameObject>();
    CLinkNode *end = ObjectList.end();

    for (; p != end; p = p->next()) {
        int mode = s_updateMode;
        if (static_cast<CGameObject *>(p)->m_execFlags & (1 << mode)) {
            return false;
        }
    }
    return true;
}

void CGameObject::UpdateAll()
{
    CLinkNode *p = ObjectList.begin<CGameObject>();
    CLinkNode *end = ObjectList.end();

    for (; p != end; p = p->next()) {
        static_cast<CGameObject *>(p)->on_update();
    }
}

/* deletes every object, last first */
void CGameObject::Close()
{
    while (!ObjectList.isEmpty()) {
        delete ObjectList.last<CGameObject>();
    }
}

int CGameObject::GetUpdateMode()
{
    return s_updateMode;
}
