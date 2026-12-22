/* dust.h -- m604::CDust: a player's dust particles. */
#ifndef M604DLL_DUST_H
#define M604DLL_DUST_H

#include "REL/m604DLL/game.h"

namespace m604 {

class CDust {
public:
    CDust(int player);
    ~CDust();

    int m_unk0[4];
};

} // namespace m604

#endif
