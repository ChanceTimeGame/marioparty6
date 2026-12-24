/* world.h -- m605::CWorld (world.cpp): owns the course's collision map and the textures of the effects, and creates the
 * players and the effects. Size 0x14. The names are guesses. */
#ifndef M605DLL_WORLD_H
#define M605DLL_WORLD_H

#include "REL/m605DLL/game.h"
#include "REL/m605DLL/hu_archive.h"
#include "REL/m605DLL/model.h"
#include "REL/m605DLL/octtree_man.h"
#include "REL/m605DLL/singleton.h"
#include <memory>

namespace m605 {

class CBallDust;
class CPlayer;
class CTorch;

class CWorld : public CSingleton<CWorld> {
public:
    enum { ANIM_DUST, ANIM_BALL_DUST, ANIM_2, ANIM_TORCH, ANIM_MAX };
    CWorld();
    ~CWorld();
    CPlayer *createPlayer(int playerNo);
    CTorch *createTorch();
    static void CreateDust(const Vec *pos);
    static CBallDust *CreateBallDust();
    ANIMDATA *getAnim(int no) { return m_anim[no]; }

private:
    std::auto_ptr<COctTreeMan> m_octTree; /* 0x00 */
    ANIMDATA *m_anim[ANIM_MAX];           /* 0x04 */
};

} // namespace m605

#endif
