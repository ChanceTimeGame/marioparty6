/* fan.h -- m639::CFan (fan.cpp): the fan of a player, which its player turns by events on its channel. Size 0x44 */
#ifndef M639DLL_FAN_H
#define M639DLL_FAN_H

#include "REL/m639DLL/event.h"
#include "REL/m639DLL/game_object.h"
#include "REL/m639DLL/model.h"
#include "REL/m639DLL/shadow.h"
#include <vector>

namespace m639 {

class CFan : public CGameObj, public CEventListener, public CModel {
public:
    enum { NUMBEROF_FAN = 4 };
    enum { EVENT_TURN, EVENT_CHARGE, EVENT_STOP };

    static void CreateAll(const CModel &model);
    static void GetShadowPoints(std::vector<CSphere> &points);

    /* pos: of the fan and of its wind */
    CFan(int no, unsigned int dataNum, const Vec *pos);
    virtual ~CFan();
    virtual void on_update();
    virtual void on_event(const CEvent *event);
    void blow();

    int m_ch;           /* 0x18 its channel, no + 1 */
    Vec m_pos;          /* 0x1C */
    float *m_rot;       /* 0x28 the angle of the axis */
    float m_speed;      /* 0x2C degrees per frame */
    float m_wind;       /* 0x30 0 to 1 */
    float m_charge;     /* 0x34 what the event sends */
    u8 m_onF : 1;       /* 0x38 */
    int m_se;           /* 0x3C -1 for none */
    CModel m_windModel; /* 0x40 */
};

} // namespace m639

#endif
