/* event.cpp -- the event broadcaster: listeners register for a channel; an event goes to all listeners of its
 * channel at once, or waits in a queue ordered by time. The assert sits on line 234. */
#include "REL/m648DLL/event.h"

static const char rcsid[] = "$Id: event.cpp,v 1.22 2004/09/09 12:24:38 saf Exp $";

CEventBroadcaster *CEventBroadcaster::s_self;

CEventBroadcaster::CEventBroadcaster()
{
    s_self = this;
    m_frame = 0;
    m_time = 0.0f;
}

CEventBroadcaster::~CEventBroadcaster()
{
    s_self = 0;
}

void CEventBroadcaster::addListener(int ch, CEventListener *listener)
{
    ListenerMap::iterator it = m_listener.find(ch);

    if (it == m_listener.end()) {
        it = m_listener.insert(std::make_pair(ch, ListenerSet())).first;
    }
    it->second.insert(listener);
}

void CEventBroadcaster::removeListener(CEventListener *listener)
{
    for (ListenerMap::iterator it = m_listener.begin(), end = m_listener.end(); it != end; ++it) {
        it->second.erase(listener);
    }
}

CEventManager::CEventManager()
{
    new CEventBroadcaster;
}

CEventManager::~CEventManager()
{
    delete CEventBroadcaster::getInstance();
}

inline void CEventBroadcaster::update()
{
    float time = FrameToSec(++m_frame);

    m_time = time;
    while (!m_queue.empty()) {
        const CTimedEvent &event = m_queue.top();
        if (event.time > time) {
            break;
        }
        dispatch(event);
        m_queue.pop();
    }
}

/* once a frame: advances the clock and sends the events that are due */
void CEventManager::Update()
{
    CEventBroadcaster *broadcaster = CEventBroadcaster::getInstance();

    if (broadcaster) {
        broadcaster->update();
    }
}

static int CallListener(CEventListener *listener, const CEvent &event);

void CEventBroadcaster::dispatch(const CEvent &event)
{
    ListenerMap::iterator it = m_listener.find(event.ch);

    if (it != m_listener.end()) {
        ListenerSet &listener = it->second;
        if (!listener.empty()) {
            std::for_each(listener.begin(), listener.end(), std::bind2nd(std::ptr_fun(CallListener), event));
            return;
        }
    }
    printf("CEventBroadcaster::WARNING\nlistener not found in ch.%d\n", event.ch);
}

static int CallListener(CEventListener *listener, const CEvent &event)
{
    listener->on_event(&event);
    return 0;
}

/* sends event after delay seconds, or now when delay is not positive */
void SendEvent(const CEvent &event, float delay)
{
    CEventBroadcaster *broadcaster = CEventBroadcaster::getInstance();

    if (broadcaster) {
        if (delay > 0.0f) {
            broadcaster->m_queue.push(CTimedEvent(event, broadcaster->m_time + delay));
        } else {
            broadcaster->dispatch(event);
        }
    }
}

CEventListener::CEventListener()
{
}

CEventListener::~CEventListener()
{
    CEventBroadcaster *broadcaster = CEventBroadcaster::getInstance();

    if (broadcaster) {
        broadcaster->removeListener(this);
    }
}

void CEventListener::listen(int ch)
{
    CEventBroadcaster *broadcaster = CEventBroadcaster::getInstance();

#line 234
    assert(broadcaster != NULL);
    broadcaster->addListener(ch, this);
}

void SendEvent(int ch, int type, void *data, float delay)
{
    CEvent event = { ch, type, data };

    SendEvent(event, delay);
}

void SendEvent(int ch, int type, float delay)
{
    CEvent event = { ch, type };

    SendEvent(event, delay);
}

float FrameToSec(float frame)
{
    return frame * (1.0 / 60.0);
}
