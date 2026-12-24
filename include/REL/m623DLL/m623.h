/* m623.h -- what the game's files share. The names are guesses. */
#ifndef M623DLL_M623_H
#define M623DLL_M623_H

#include "REL/m623DLL/game.h"

class CTriColli;

namespace m623 {

CTriColli *CreateTriColli();          /* against the course */
float GetGroundY(float x, float z);

/* Size 0x10 */
class CGetEffect {
public:
    CGetEffect(const Vec *pos, int no);

    int m_work[4];
};

} // namespace m623

#endif
