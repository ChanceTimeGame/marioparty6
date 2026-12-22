/* param.h -- the values several of the game's files share. Every file that includes this header has its own copy,
 * set up by its static initialiser. */
#ifndef M624DLL_PARAM_H
#define M624DLL_PARAM_H

#include "REL/m624DLL/util.h"

static int s_timeLimit = SecToFrame(30);
static float s_gravity = AccelToFrame(980.665); /* cm/s^2 */

#endif
