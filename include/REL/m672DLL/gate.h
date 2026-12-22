/* gate.h -- m672::CGate and m672::CTorch (gate.cpp): the gate of the stage and the torches beside it. Only what the
 * other files need; the names are guesses. */
#ifndef M672DLL_GATE_H
#define M672DLL_GATE_H

#include "REL/m672DLL/game_object.h"

namespace m672 {

/* Size 0x38 */
class CGate : public CGameObj {
public:
    CGate(unsigned int dataNum, const Vec *pos);
    virtual ~CGate();
    virtual void on_update();

    u8 m_unk10[0x28];
};

/* Size 0x38 */
class CTorch : public CGameObj {
public:
    CTorch(unsigned int dataNum, const Vec *pos);
    virtual ~CTorch();
    virtual void on_update();

    u8 m_unk10[0x28];
};

} // namespace m672

#endif
