/* event_hm.cpp -- CEventHM: the handlers of a channel's events by event type. */
#include "REL/m655DLL/event_hm.h"

static const char rcsid[] = "$Id: event_hm.cpp,v 1.21 2004/09/09 12:24:38 saf Exp $";

CEventHM::CEventHM(int ch) : m_handler(new HandlerMap)
{
    listen(ch);
}

CEventHM::~CEventHM()
{
    HandlerMap &map = *m_handler;

    for (HandlerMap::iterator it = map.begin(), end = map.end(); it != end; ++it) {
        delete it->second;
    }
}

void CEventHM::add(CEventHandler *handler, int type)
{
    m_handler->insert(HandlerMap::value_type(type, handler));
}

void CEventHM::on_event(const CEvent *event)
{
    HandlerMap &map = *m_handler;

    for (HandlerMap::iterator it = map.lower_bound(event->type), end = map.upper_bound(event->type); it != end; ++it) {
        it->second->exec(event);
    }
}
