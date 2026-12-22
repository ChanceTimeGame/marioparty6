/* event_hm.h -- CEventHM (event_hm.cpp): a listener that hands each event to the handlers registered for its type. */
#ifndef M672DLL_EVENT_HM_H
#define M672DLL_EVENT_HM_H

#include "REL/m672DLL/event_listener.h"
#include <map>
#include <memory>

class CEventHandler {
public:
    virtual ~CEventHandler() {}
    virtual void exec(const CEvent *event) = 0;
};

/* size 8; owns its handlers */
class CEventHM : public CEventListener {
public:
    CEventHM(int ch);
    virtual ~CEventHM();
    void add(CEventHandler *handler, int type);
    virtual void on_event(const CEvent *event);

private:
    /* by event type */
    class HandlerMap : public std::multimap<int, CEventHandler *> {};

    std::auto_ptr<HandlerMap> m_handler; /* 0x4 */
};

#endif
