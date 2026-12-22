/* event.h -- CEventListener, CEventBroadcaster and CEventManager (event.cpp): events sent to the listeners of a
 * channel, at once or after a delay. */
#ifndef M648DLL_EVENT_H
#define M648DLL_EVENT_H

#include "REL/m648DLL/game.h"
#include "REL/m648DLL/singleton.h"
#include <map>
#include <queue>
#include <set>

/* size 0xC */
struct CEvent {
    int ch;     /* 0x0 the channel */
    int type;   /* 0x4 */
    void *data; /* 0x8 */
};

/* an event waiting for its time; size 0x10 */
struct CTimedEvent : public CEvent {
    CTimedEvent(const CEvent &event, float t) : CEvent(event), time(t) {}

    bool operator>(const CTimedEvent &event) const { return time > event.time; }

    float time; /* 0xC in seconds of the broadcaster's clock */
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

float FrameToSec(float frame);

/* the one object behind the static functions; size 0x28 */
class CEventBroadcaster {
public:
    CEventBroadcaster();
    ~CEventBroadcaster();

    void addListener(int ch, CEventListener *listener);
    void removeListener(CEventListener *listener);
    void dispatch(const CEvent *event);
    void update()
    {
        float time = FrameToSec(++m_frame);
        m_time = time;
        EventQueue &queue = m_queue;
        while (!queue.empty()) {
            const CTimedEvent &event = queue.top();
            if (event.time > time) {
                break;
            }
            dispatch(&event);
            queue.pop();
        }
    }
    void send(const CEvent *event, float delay)
    {
        if (delay > 0.0f) {
            float t = m_time + delay;
            m_queue.push(CTimedEvent(*event, t));
        } else {
            dispatch(event);
        }
    }

    static CEventBroadcaster *getInstance() { return s_self; }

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

void SendEvent(const CEvent *event, float delay);
void SendEvent(int ch, int type, void *data, float delay);
void SendEvent(int ch, int type, float delay);

#endif
