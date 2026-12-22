/* event_func.h -- AddEventFunc: registers a member function as the handler of one event type. */
#ifndef M672DLL_EVENT_FUNC_H
#define M672DLL_EVENT_FUNC_H

#include "REL/m672DLL/event_hm.h"
#include <functional>

/* a handler that calls F with the event */
template <class F>
class CEventFunc : public CEventHandler {
public:
    CEventFunc(const F &func) : m_func(func) {}
    virtual ~CEventFunc() {}
    virtual void exec(const CEvent *event) { m_func(event); }

private:
    F m_func; /* 0x4 */
};

template <class F>
void AddEventFunc(CEventHM &hm, const F &func, int type)
{
    hm.add(new CEventFunc<F>(func), type);
}

#endif
