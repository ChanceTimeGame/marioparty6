/* event_func.h -- CEventFunc: a handler that calls a function object with the event. The names are guesses. */
#ifndef M673DLL_EVENT_FUNC_H
#define M673DLL_EVENT_FUNC_H

#include "REL/m673DLL/event_hm.h"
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
