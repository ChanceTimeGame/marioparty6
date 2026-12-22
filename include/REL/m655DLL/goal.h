/* goal.h -- m655::CGoal (goal.cpp): the stage with the target that the players land on. It is under one of the three ropes,
 * and the first item of the list says which. Size 0x34. */
#ifndef M655DLL_GOAL_H
#define M655DLL_GOAL_H

#include "REL/m655DLL/ctrl_point.h"
#include "REL/m655DLL/event.h"
#include "REL/m655DLL/model.h"
#include "REL/m655DLL/singleton.h"
#include <vector>

/* the shared CCtrlPoint has no function for this */
inline void SetPointRadius(CCtrlPoint &point, float r)
{
    point.w = r;
}

namespace m655 {

class CGoal : public CSingleton<CGoal>, public std::vector<int>, public CEventListener {
public:
    enum { NUMBER_OF_STATE = 3 };

    CGoal();
    virtual ~CGoal();
    void init(); /* chooses the place */
    void setPosX(float x);
    const CCtrlPoint &getPoint();
    virtual void on_event(const CEvent *event);

private:
    CModel m_model;     /* 0x14 */
    CCtrlPoint m_point; /* 0x18 */
};

} // namespace m655

#endif
