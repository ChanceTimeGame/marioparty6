/* rope_select.h -- m677::CRopeSelect (rope_select.cpp): the player chooses a rope and pulls it, and the ropes go away.
 * The names are guesses. Size 0x10. */
#ifndef M677DLL_ROPE_SELECT_H
#define M677DLL_ROPE_SELECT_H

#include "REL/m677DLL/count_down.h"
#include "REL/m677DLL/singleton.h"

namespace m677 {

class CRopeSelect : public CSingleton<CRopeSelect> {
public:
    typedef void (CRopeSelect::*ProcFunc)();

    CRopeSelect();
    ~CRopeSelect();
    static bool Update(); /* true at the end; the object is gone then */

private:
    void init();
    bool update();
    bool updateSelf()
    {
        const bool end = update();
        if (end) {
            delete this;
        }
        return end;
    }
    void procStart();
    void procSelect();
    void procPull();
    void procRise();
    void procClear();
    void setProc(ProcFunc proc) { m_proc = proc; }

    ProcFunc m_proc;    /* 0x0 */
    CCountDown m_timer; /* 0xC */
};

} // namespace m677

#endif
