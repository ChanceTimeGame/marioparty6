/* gate.h -- m672::CGate and m672::CTorch (gate.cpp): the gate that comes down at the end and the torches that hang on
 * chains. The names are guesses. */
#ifndef M672DLL_GATE_H
#define M672DLL_GATE_H

#include "REL/m672DLL/effect.h"
#include "REL/m672DLL/event_hm.h"
#include "REL/m672DLL/game_object.h"
#include "REL/m672DLL/model.h"
#include <memory>

namespace m672 {

/* Size 0x38 */
class CGate : public CGameObj, public CModel {
public:
    typedef void (CGate::*ProcFunc)();

    CGate(unsigned int dataNum, const Vec *pos);
    virtual ~CGate();
    virtual void on_update();
    void onStart(const CEvent *event);
    void onEnd(const CEvent *event);
    void procIdle();
    void procOpen();
    void procClose();

private:
    void setProc(ProcFunc proc) { m_proc = proc; }

    int m_frame;      /* 0x14 since the gate comes down */
    int m_hitNo;      /* 0x18 times it has hit the ground */
    float m_time;     /* 0x1C seconds until it opens */
    bool m_seF;       /* 0x20 */
    CEventHM m_event; /* 0x24 of channel 0 */
    ProcFunc m_proc;  /* 0x2C */
};

/* Size 0x38 */
class CTorch : public CGameObj {
public:
    CTorch(unsigned int dataNum, const Vec *pos);
    virtual ~CTorch();
    virtual void on_update();

private:
    Vec m_pos;                       /* 0x10 */
    std::auto_ptr<CModel> m_model;   /* 0x1C */
    std::auto_ptr<CModel> m_unk20;   /* 0x20 never set */
    std::auto_ptr<CSmoke> m_smoke;   /* 0x24 */
    float m_chainAngle;              /* 0x28 degrees */
    float m_topAngle;                /* 0x2C degrees */
    unsigned int m_frame;            /* 0x30 */
    float m_power;                   /* 0x34 how much it still swings */
};

} // namespace m672

#endif
