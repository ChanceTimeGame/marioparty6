/* m653.h -- the state that gamemaster.cpp shares with the other files */
#ifndef M653DLL_M653_H
#define M653DLL_M653_H

namespace m653 {

class CPlayer;

extern CPlayer *g_player[2]; /* each team's */
extern bool g_playF;         /* between the start and the finish */
extern bool g_endF;          /* after the finish */

} // namespace m653

#endif
