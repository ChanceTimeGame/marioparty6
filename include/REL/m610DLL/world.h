/* world.h -- m610::CWorld (world.cpp): creates the game's objects, owns the stage and the textures of the effects, and
 * starts the effects. The names are guesses. */
#ifndef M610DLL_WORLD_H
#define M610DLL_WORLD_H

#include "REL/m610DLL/event.h"
#include "REL/m610DLL/hu_archive.h"
#include "REL/m610DLL/model.h"
#include "REL/m610DLL/octtree_man.h"
#include "REL/m610DLL/singleton.h"
#include <memory>
#include <vector>

namespace m610 {

class CPlayer;
class CSea;
class CSmoke;

/* Size 0x20 */
class CWorld : public CSingleton<CWorld>, public CEventListener {
public:
    enum { PLAYER_MAX = 4 };

    CWorld();
    virtual ~CWorld();
    void create()
    {
        createStage();
        createSea();
        createObstacle();
        createTorch();
        for (int i = 0; i < PLAYER_MAX; i++) {
            createPlayer(i);
        }
    }
    CPlayer *createPlayer(int playerNo);
    void createWinner(int playerNo);

private:
    enum { ANIM_TORCH, ANIM_EFFECT, ANIM_SEA, ANIM_SEA2, ANIM_4, ANIM_SHADOW, ANIM_SEA2_NIGHT };

    void createTorch();
    CSmoke *createSmoke();
    void createStage();
    CSea *createSea();
    void createObstacle();
    virtual void on_event(const CEvent *event);

    std::auto_ptr<COctTreeMan> m_octTree; /* 0x04 */
    std::vector<ANIMDATA *> m_anim;       /* 0x08 */
    std::vector<CModel *> m_model;        /* 0x14 the flier, the Whomp, then the stage */
};

int GetLineupX(int no, int num, int width);

} // namespace m610

#endif
