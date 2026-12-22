/* game_object.h -- the updated objects' base class (game_object.cpp). Size 0x10 */
#ifndef M648DLL_GAME_OBJECT_H
#define M648DLL_GAME_OBJECT_H

#include "REL/m648DLL/link.h"

class CSceneObject : public CLinkNode {
public:
    CSceneObject(int no);
    virtual ~CSceneObject();
    virtual void update() = 0;

    int m_no; /* 0x0C */
};

#endif
