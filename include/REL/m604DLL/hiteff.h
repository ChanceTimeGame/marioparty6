/* hiteff.h -- m604::CHitEff (fn_1_1516C): one player's burst of particles. Size 0x10 */
#ifndef M604DLL_HITEFF_H
#define M604DLL_HITEFF_H

#include "REL/m604DLL/game.h"

namespace m604 {

class CHitEff {
public:
    CHitEff(int playerNo);
    ~CHitEff();
    void start(const Vec *pos);

    HU3D_MODELID m_model;    /* 0x0 */
    HU3D_PARTICLE *m_particle; /* 0x8 */
    bool m_stop;             /* 0xC */
};

} // namespace m604

#endif
