/* m623.h -- what the game's files share. The names are guesses. */
#ifndef M623DLL_M623_H
#define M623DLL_M623_H

#include "REL/m623DLL/game.h"

class COctTreeMan;
class CTriColli;

namespace m623 {

COctTreeMan *GetOctTree();            /* the course */
CTriColli *CreateTriColli();          /* against the course */
float GetGroundY(float x, float z);

float GetMaxX(); /* the front of the picture; the course moves on along x */
float GetMinX();

extern int g_frame;  /* since the start of the game */
extern float g_soloY; /* the player who is alone */
extern float g_soloZ;

} // namespace m623

#endif
