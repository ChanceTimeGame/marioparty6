/* button.h -- m648::CButton: the button shown to one player. Size 0x44 */
#ifndef M648DLL_BUTTON_H
#define M648DLL_BUTTON_H

#include "REL/m648DLL/game.h"
#include "REL/m648DLL/tlink.h"

namespace m648 {

class CButton : public TLinkItem<CButton> {
public:
    CButton(int no, int dif);
    bool isRight(int button);
    void hit();
    void finish();
    bool isReady() { return m_readyF; }
    void next() { m_nextF = true; }
    int getButton() { return m_button; }

    u8 pad08[0x1C]; /* 0x08 */
    bool m_readyF;  /* 0x24 */
    bool m_nextF;   /* 0x25 */
    u8 pad28[0x18]; /* 0x28 */
    int m_button;   /* 0x40 */
};

} // namespace m648

#endif
