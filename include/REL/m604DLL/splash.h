/* splash.h -- m604::CSplash: a player's dust particles. */
#ifndef M604DLL_SPLASH_H
#define M604DLL_SPLASH_H

#include "REL/m604DLL/game.h"

namespace m604 {

class CSplash {
public:
    CSplash(int player);
    ~CSplash();

    int m_unk0[4];
};

} // namespace m604

#endif
