/* event_listener.h -- CEvent, CEventReceiver and CEventListener (event.cpp): what a class needs to hear events. */
#ifndef M672DLL_EVENT_LISTENER_H
#define M672DLL_EVENT_LISTENER_H

#include "REL/m672DLL/game.h"

/* size 0xC */
struct CEvent {
    int ch;     /* 0x0 the channel */
    int type;   /* 0x4 */
    void *data; /* 0x8 */
};

class CEventReceiver {
public:
    virtual ~CEventReceiver() {}
    virtual void on_event(const CEvent *event) = 0;
};

class CEventListener : public CEventReceiver {
public:
    CEventListener();
    virtual ~CEventListener(); /* leaves every channel */
    void listen(int ch);
};

#endif
