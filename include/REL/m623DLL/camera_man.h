/* camera_man.h -- m623::CCameraMan (camera_obj.cpp): the split of the screen between the two views. gamemaster.cpp must not
 * see this class: its instance pointer is not among that file's .bss. */
#ifndef M623DLL_CAMERA_MAN_H
#define M623DLL_CAMERA_MAN_H

#include "REL/m623DLL/game_object.h"
#include "REL/m623DLL/singleton.h"
#include <vector>

namespace m623 {

#define NUMBEROF_CAMERA 2

/* Size 0x24 */
class CCameraMan : public CGameObj, public CSingleton<CCameraMan> {
public:
    CCameraMan();
    virtual ~CCameraMan();
    void setRight(unsigned int no, int right);
    void setSpace(int space);
    virtual void on_update();

    bool m_changeF : 1;       /* 0x10 */
    std::vector<int> m_right; /* 0x14 the right edge of each view; the first starts at 0 */
    int m_space;              /* 0x20 half of the bar between the views */
};

} // namespace m623

#endif
