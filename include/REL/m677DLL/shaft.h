/* shaft.h -- m677::CShaft (shaft.cpp): the shaft of light at the way out, whose two planes turn round their axis; the
 * second model is its flash. The names are guesses. Size 0x1C. */
#ifndef M677DLL_SHAFT_H
#define M677DLL_SHAFT_H

#include "REL/m677DLL/event.h"
#include "REL/m677DLL/model.h"

namespace m677 {

class CShaft : public CModel, public CEventListener {
public:
    CShaft();
    virtual ~CShaft();
    void update();
    virtual void on_event(const CEvent *event);

private:
    CModel m_flash;            /* 0x0C */
    HSF_TRANSFORM *m_plane[2]; /* 0x10 */
    float m_angle;             /* 0x18 degrees */
};

} // namespace m677

#endif
