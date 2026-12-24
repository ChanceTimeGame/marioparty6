/* lever.h -- m628::CLever (lever.cpp): a model that follows one axis of the light. Size 0x30 */
#ifndef M628DLL_LEVER_H
#define M628DLL_LEVER_H

#include "REL/m628DLL/event_hm.h"
#include "REL/m628DLL/game_object.h"
#include "REL/m628DLL/model.h"
#include <memory>

namespace m628 {

class CLever : public CGameObj {
public:
    CLever(CModel *model, bool xF);
    virtual ~CLever() {}
    virtual void on_update();
    void onMove(const CEvent *event);

private:
    void updateMotion();

    std::auto_ptr<CModel> m_model; /* 0x10 */
    Vec m_pos;                     /* 0x14 */
    bool m_xF;                     /* 0x20 it follows x, not z */
    float m_time;                  /* 0x24 of the motion, 0 to 60 */
    CEventHM m_event;              /* 0x28 of channel 0 */
};

} // namespace m628

#endif
