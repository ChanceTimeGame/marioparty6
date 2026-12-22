/* com_pad.h -- CComPad (com_pad.cpp): the pad of a computer player: a stick steered toward a direction of the scene, and
 * the button words for MgPlayerPadSet. Size 0x24. The names are guesses. */
#ifndef M654DLL_COM_PAD_H
#define M654DLL_COM_PAD_H

#include "REL/m654DLL/game.h"
#include "REL/m654DLL/cangle.h"

class CComPad {
public:
    CComPad(u16 camBit, float yaw);
    ~CComPad();
    void reset(float yaw);
    void press(unsigned int btn);
    void pressDown(unsigned int btn);
    void pressDownB();
    void pressDownA();
    void pressA();
    void steer(const Vec *dir, float rate); /* turns the stick toward dir (x and z) as the camera sees it */
    void apply(MGPLAYER *player);
    void clear(); /* the stick eases back, the buttons are up */

    u16 m_camBit;              /* 0x00 */
    CAngle<float> m_angle; /* 0x04 the stick's direction */
    float m_x;                 /* 0x14 */
    float m_y;                 /* 0x18 */
    int m_btnDown;             /* 0x1C */
    int m_btn;                 /* 0x20 */
};

#endif
