/* icon.h -- m677::CIcon (icon.cpp): the arrow at the rope that the player is choosing. Size 0x34. */
#ifndef M677DLL_ICON_H
#define M677DLL_ICON_H

#include "REL/m677DLL/game_object.h"
#include "REL/m677DLL/lerp.h"
#include "REL/m677DLL/model.h"

namespace m677 {

class CIcon : public CGameObj {
public:
    CIcon();
    virtual ~CIcon();
    void setPos(int pos);
    void show();
    void hide();
    virtual void on_update();

private:
    void updatePos(Mtx camera);
    void updateRot(Mtx camera);

    CModel m_model;       /* 0x10 */
    Vec m_pos;            /* 0x14 */
    CLerp<float> m_scale; /* 0x20 */
};

} // namespace m677

#endif
