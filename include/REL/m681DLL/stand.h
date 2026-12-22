/* stand.h -- m681::CStand (stand.cpp): the place of one player: the cover that turns to open and the pipe under it, which
 * swallows a player that fails. Size 0x54 */
#ifndef M681DLL_STAND_H
#define M681DLL_STAND_H

#include "REL/m681DLL/event.h"
#include "REL/m681DLL/game_object.h"
#include "REL/m681DLL/hole.h"
#include "REL/m681DLL/lerp.h"
#include "REL/m681DLL/model_motion.h"
#include <memory>

namespace m681 {

class CStand : public CGameObj, public CModelMotion, public CEventListener {
public:
    CStand(int no);
    virtual ~CStand();
    Vec *getPos(Vec *pos);
    virtual void on_update();
    virtual void on_event(const CEvent *event);

private:
    void playRight();
    void playWrong();

    int m_no;                    /* 0x28 */
    char *m_name;                /* 0x2C the object that turns, where the player stands */
    int m_openSeCount;           /* 0x30 */
    int m_closeSeCount;          /* 0x34 */
    std::auto_ptr<CHole> m_hole; /* 0x38 never set */
    CLerp<float> m_rotLerp;      /* 0x3C */
    float *m_rotY;               /* 0x50 */
};

} // namespace m681

#endif
