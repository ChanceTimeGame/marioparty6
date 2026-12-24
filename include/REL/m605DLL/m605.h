/* m605.h -- the variables that the game's files share (gamemaster.cpp). The names are guesses. */
#ifndef M605DLL_M605_H
#define M605DLL_M605_H

#include "REL/m605DLL/game.h"

class COctTreeMan;

namespace m605 {

class CBall;

extern COctTreeMan *g_octTree;
extern CBall *g_ball;
extern float g_ballZ;   /* how far the ball has come */
extern float g_cameraZ;
extern float g_time;    /* seconds */
extern u32 g_frame;

} // namespace m605

#endif
