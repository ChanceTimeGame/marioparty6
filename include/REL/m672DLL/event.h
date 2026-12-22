/* event.h -- CEventBroadcaster and CEventManager (event.cpp): events sent to the listeners of a
 * channel, at once or after a delay. */
#ifndef M672DLL_EVENT_H
#define M672DLL_EVENT_H

#include "REL/m672DLL/event_listener.h"
#include "REL/m672DLL/game.h"
#include "REL/m672DLL/singleton.h"
#include <map>
#include <queue>
#include <set>

/* an event waiting for its time; size 0x10 */
struct CTimedEvent : public CEvent {
    CTimedEvent(const CEvent &event, float t) : CEvent(event), time(t) {}

    bool operator>(const CTimedEvent &event) const { return time > event.time; }

    float time; /* 0xC in seconds of the broadcaster's clock */
};

float FrameToSec(float frame);

/* the one object behind the static functions; size 0x28 */
class CEventBroadcaster {
public:
    CEventBroadcaster();
    ~CEventBroadcaster();

    void addListener(int ch, CEventListener *listener);
    void removeListener(CEventListener *listener);
    void dispatch(const CEvent &event);
    void update();

    static CEventBroadcaster *getInstance() { return s_self; }

    friend void SendEvent(const CEvent &event, float delay);

private:
    typedef std::set<CEventListener *> ListenerSet;
    typedef std::map<int, ListenerSet> ListenerMap;
    /* the earliest event is at the top */
    typedef std::priority_queue<CTimedEvent, std::vector<CTimedEvent>, std::greater<CTimedEvent> > EventQueue;

    static CEventBroadcaster *s_self;

    ListenerMap m_listener; /* 0x00 */
    EventQueue m_queue;     /* 0x10 */
    int m_frame;            /* 0x20 */
    float m_time;           /* 0x24 */
};

/* owns the broadcaster */
class CEventManager : public CSingleton<CEventManager> {
public:
    CEventManager();
    ~CEventManager();

    static void Update();
};

void SendEvent(const CEvent &event, float delay);
void SendEvent(int ch, int type, void *data, float delay);
void SendEvent(int ch, int type, float delay);

#endif
