/* sea.h -- m639::CSea (sea.cpp): moves the waves in the material of the sea's model. Size 0x18 */
#ifndef M639DLL_SEA_H
#define M639DLL_SEA_H

#include "REL/m639DLL/game_object.h"
#include "REL/m639DLL/model.h"
#include "REL/m639DLL/singleton.h"

namespace m639 {

class CSea : public CSingleton<CSea>, public CGameObj {
public:
    CSea(const CModel &model);
    virtual ~CSea();
    virtual void on_update();
    static void MatHook(HU3D_DRAW_OBJ *drawObj, HSF_MATERIAL *material);

    ANIMDATA *m_anim; /* 0x10 the waves */
    float m_time;     /* 0x14 */
};

} // namespace m639

#endif
