/* world.h -- m653::CWorld (world.cpp): creates the game's objects and owns the textures of the effects. Size 0x20 */
#ifndef M653DLL_WORLD_H
#define M653DLL_WORLD_H

#include "REL/m653DLL/effect.h"
#include "REL/m653DLL/event.h"
#include "REL/m653DLL/model.h"
#include "REL/m653DLL/singleton.h"
#include <memory>
#include <vector>

namespace m653 {

class CPlayer;
class CDossun;
struct CWorldWork;

int GetPlayerNo(int team);

class CWorld : public CSingleton<CWorld>, public CEventListener {
public:
    CWorld();
    virtual ~CWorld();
    void create()
    {
        createCamera();
        createStage();
        createDossun();
        createPlayer(0);
        createPlayer(1);
    }
    void createWinner(int team);

private:
    CPlayer *createPlayer(int team);
    void unused();
    CSmoke *createSmoke();
    void createCamera();
    int createStage();
    void createDossun();
    void createHitEffect(const Vec *pos) { new CHitEffect(m_anim[0], pos); }
    virtual void on_event(const CEvent *event);

    std::auto_ptr<CWorldWork> m_work; /* 0x04 never set */
    std::vector<ANIMDATA *> m_anim;   /* 0x08 */
    std::vector<CModel *> m_model;    /* 0x14 always empty */
};

} // namespace m653

#endif
