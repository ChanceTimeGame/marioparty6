/* statue.h -- m672::CStatue (statue.cpp): one of the five statues, which turns and breathes fire. Size 0x78. The names are
 * guesses. */
#ifndef M672DLL_STATUE_H
#define M672DLL_STATUE_H

#include "REL/m672DLL/event_hm.h"
#include "REL/m672DLL/fire.h"
#include "REL/m672DLL/game_object.h"
#include "REL/m672DLL/hit.h"
#include "REL/m672DLL/model.h"
#include <memory>

namespace m672 {

class CStatue : public CModel, public CGameObj {
private:
    CHitSphere m_hit;            /* 0x14 */
    float m_rotY;                /* 0x3C */
    float m_speed;               /* 0x40 */
    bool m_unk44;                /* 0x44 not used */
    float m_shakeAngle;          /* 0x48 */
    float m_shakeX;              /* 0x4C */
    float m_shakePower;          /* 0x50 */
    bool m_startF;               /* 0x54 */
    unsigned int m_wait;         /* 0x58 */
    unsigned int m_shakeTime;    /* 0x5C */
    std::auto_ptr<CFire> m_fire; /* 0x60 */

public:
    /* the last four are the fire's; the others before them are not used */
    CStatue(unsigned int dataNum, Vec pos, ANIMDATA *anim2, int num2, int type2, ANIMDATA *anim3, int type3, ANIMDATA *anim,
        int num, int type, int no);
    virtual void on_update();
    virtual ~CStatue();
    void onStart(const CEvent *event);
    void onStop(const CEvent *event);

private:
    Vec getHeadPos(const Vec *pos);
    Vec getFirePos(int no);

    CEventHM m_event;      /* 0x68 of channel 0 */
    CEventHM m_fieldEvent; /* 0x70 of channel 1 */
};

} // namespace m672

#endif
