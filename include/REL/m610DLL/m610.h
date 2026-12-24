/* m610.h -- the state that the game's files share */
#ifndef M610DLL_M610_H
#define M610DLL_M610_H

namespace m610 {

class CPlayer;

extern CPlayer *g_player[4];
extern bool g_finishF; /* the race is over */
extern int g_view; /* 0: the camera follows the players, 1: it stays at the goal */

} // namespace m610

#endif
