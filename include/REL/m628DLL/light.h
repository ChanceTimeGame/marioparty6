/* light.h -- m628::CLight (light.cpp): the light of the stage and its shadow, which the single player moves. Size 0x4C */
#ifndef M628DLL_LIGHT_H
#define M628DLL_LIGHT_H

#include "REL/m628DLL/event_hm.h"
#include "REL/m628DLL/game_object.h"
#include "REL/m628DLL/model.h"

namespace m628 {

class CLight : public CGameObj {
public:
    typedef void (CLight::*ProcFunc)();

    CLight(CModel *model); /* the model has the light "achichi03-light1" */
    virtual ~CLight();
    virtual void on_update();
    void onIntro(const CEvent *event);
    void onFinish(const CEvent *event);
    void onMove(const CEvent *event);
    void procIdle();
    void procOpen();
    void procFinish();

private:
    void setProc(ProcFunc proc) { m_proc = proc; }

    HU3D_LIGHTID m_lightId; /* 0x10 */
    Vec m_pos;              /* 0x14 */
    float m_time;           /* 0x20 since the start of procOpen() */
    int m_24;               /* 0x24 never read */
    int m_frame;            /* 0x28 */
    float m_level;          /* 0x2C only set */
    ProcFunc m_proc;        /* 0x30 */
    CEventHM m_event;       /* 0x3C of channel 1 */
    CEventHM m_moveEvent;   /* 0x44 of channel 0 */
};

} // namespace m628

#endif
