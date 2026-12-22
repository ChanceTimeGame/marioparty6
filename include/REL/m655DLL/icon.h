/* icon.h -- m655::CIcon (icon.cpp): the mark over a rope that a player is choosing. Size 0x44. */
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

private:
    ANIMDATA *m_baseAnim; /* 0x14 the plate, by the player's number */
    ANIMDATA *m_charAnim; /* 0x18 the face */
    ANIMDATA *m_maskAnim; /* 0x1C */
    Vec m_pos;            /* 0x20 */
    CLerp<float> m_tpLvl; /* 0x2C */
    int m_40;             /* 0x40 not read or written */
};

} // namespace m655

#endif
