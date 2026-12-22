#ifndef M655DLL_ICON_H
#define M655DLL_ICON_H

#include "REL/m655DLL/game_object2.h"
#include "REL/m655DLL/lerp.h"

namespace m655 {

class CIcon : public CHookObj {
public:
    CIcon(int no, int charNo);
    virtual ~CIcon();
    virtual void on_update();
    virtual void draw(Mtx *mtx);
    void setPos(int pos);
    void show();
    void hide();

    int m_14[3];
    Vec m_pos;            /* 0x20 */
    CLerp<float> m_scale; /* 0x2C */
    int m_40;
};

} // namespace m655

#endif
