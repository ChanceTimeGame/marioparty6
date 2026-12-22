/* kuribo.h -- m681::CKuribo (kuribo.cpp): one of the two Goombas that watch, on the stage. Size 0x30 */
#ifndef M681DLL_KURIBO_H
#define M681DLL_KURIBO_H

#include "REL/m681DLL/event.h"
#include "REL/m681DLL/game_object.h"
#include "REL/m681DLL/model_motion.h"

namespace m681 {

class CKuribo : public CGameObj, public CModelMotion, public CEventListener {
public:
    CKuribo(const Vec *pos, int no);
    virtual ~CKuribo();
    virtual void on_update();
    virtual void on_event(const CEvent *event);

private:
    const unsigned int *m_motionNo; /* 0x28 the idle motion and the cheer */
    bool m_idleF;                   /* 0x2C back to the idle motion once this one has ended */
};

} // namespace m681

#endif
