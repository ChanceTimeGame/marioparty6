/* view.h -- the test of a stage position against a player's quarter of the screen (fn_1_3340). */
#ifndef M603DLL_VIEW_H
#define M603DLL_VIEW_H

#include "REL/m603DLL/game.h"

namespace m603 {

bool CheckView(Vec *pos, int player, bool wideF);

} // namespace m603

#endif
