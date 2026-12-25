/* bubble.h -- m677::CBubble (bubble.cpp): a drop of lava with a light, which jumps out of the ground round the player.
 * The names are guesses. Size 0x5C. */
#ifndef M677DLL_BUBBLE_H
#define M677DLL_BUBBLE_H

#include "REL/m677DLL/count_down.h"
#include "REL/m677DLL/game_object2.h"
#include "REL/m677DLL/lerp.h"

namespace m677 {

class CBubble : public CHookObj {
public:
    enum { ID = 0xB };

    typedef void (CBubble::*ProcFunc)();

    CBubble(const CModel &model, const Vec &pos, float rotY, bool lightF);
    virtual ~CBubble();
    virtual void on_update();
    virtual void draw(Mtx *mtx);
    static int GetNum();

private:
    ProcFunc m_proc;         /* 0x14 */
    bool m_lightF;           /* 0x20 */
    s16 m_light;             /* 0x22 */
    CModel m_model;          /* 0x24 */
    Vec m_pos;               /* 0x28 */
    Vec m_vel;               /* 0x34 */
    CLerp<float> m_rate;     /* 0x40 */
    float m_phase;           /* 0x54 */
    CCountDown m_timer;      /* 0x58 */
};

} // namespace m677

#endif
