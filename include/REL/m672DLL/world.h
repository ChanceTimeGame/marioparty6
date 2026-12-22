/* world.h -- m672::CWorld (world.cpp): makes the stage and its objects and owns their models and the textures of the
 * effects. Size 0x20 */
#ifndef M672DLL_WORLD_H
#define M672DLL_WORLD_H

#include "REL/m672DLL/event.h"
#include "REL/m672DLL/model.h"
#include "REL/m672DLL/singleton.h"
#include <vector>

namespace m672 {

class CWorld : public CSingleton<CWorld>, public CEventListener {
public:
    CWorld();
    virtual ~CWorld();
    void create()
    {
        createStage();
        createPlayer();
        createEnemy();
        unused1();
        unused2();
    }
    const s16 getLightId() const { return m_lightId; }
    ANIMDATA *getAnim(int no) { return m_anim.at(no); }

private:
    void createStage();
    void createPlayer();
    void createEnemy();
    void unused1();
    void unused2();
    virtual void on_event(const CEvent *event);
    void onGame(const CEvent *event);
    void onField(const CEvent *event);

    s16 m_lightId;                  /* 0x04 of the stage's light, whose name is "inf_light1" */
    std::vector<ANIMDATA *> m_anim; /* 0x08 */
    std::vector<CModel *> m_model;  /* 0x14 */
};

} // namespace m672

#endif
