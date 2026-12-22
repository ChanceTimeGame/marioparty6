#ifndef M655DLL_STAGE_H
#define M655DLL_STAGE_H

#include "REL/m655DLL/ctrl_point.h"
#include "REL/m655DLL/event.h"
#include "REL/m655DLL/model.h"
#include "REL/m655DLL/singleton.h"
#include <vector>

namespace m655 {

class CPlaceList {
public:
    const int &getPlace() const { return m_place[0]; }

    std::vector<int> m_place; /* 0x00 */
};

class CStage : public CSingleton<CStage>, public CPlaceList, public CEventListener {
public:
    CStage();
    virtual ~CStage();
    virtual void on_event(const CEvent *event);
    void setPosX(float x);
    const CCtrlPoint &getPoint();

    CModel m_model;           /* 0x14 */
    CCtrlPoint m_point;       /* 0x18 */
};

} // namespace m655

#endif
