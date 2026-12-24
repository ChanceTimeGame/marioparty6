/* effect_obj.h -- the bases of everything CWorld tells about the game's steps (events of channel 1). The names are
 * guesses. */
#ifndef M628DLL_EFFECT_OBJ_H
#define M628DLL_EFFECT_OBJ_H

#include "REL/m628DLL/game_object2.h"

namespace m628 {

/* the types of the events of channel 1, and what onGame() gets */
enum {
    GAME_FADEIN = 0,
    GAME_READY = 1,
    GAME_START = 2,
    GAME_FINISH = 3,
    GAME_WINNER = 4, /* data: the team, -1 for a draw */
    GAME_RESULT = 5  /* data: the team, -1 for a draw */
};

/* object list 0x50. Size 0x10 */
class CEffectObj : public CGameObj {
public:
    CEffectObj() : CGameObj(0x50) {}
    virtual ~CEffectObj() {}
    virtual void onGame(int type) {}
};

/* object list 0x60. Size 0x14 */
class CHookEffect : public CHookObj {
public:
    CHookEffect() : CHookObj(0x60) {}
    virtual ~CHookEffect() {}
    virtual void onGame(int type) {}
};

} // namespace m628

#endif
