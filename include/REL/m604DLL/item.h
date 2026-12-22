/* item.h -- m604::CPatapata: what the players pick up. */
#ifndef M604DLL_ITEM_H
#define M604DLL_ITEM_H

#include "REL/m604DLL/singleton.h"
#include "REL/m604DLL/a_set.h"

namespace m604 {

class CPatapata : public TLinkItem<CPatapata> {
public:
    typedef void (CPatapata::*ProcFunc)();

    ~CPatapata();
    void fly() { m_proc = &CPatapata::procFly; }
    void leave() { m_proc = &CPatapata::procLeave; }
    void procLeave(); /* fn_1_D698 */
    void procFly();  /* fn_1_D0F0 */

    int m_unk8;
    ProcFunc m_proc;
};

typedef ASet<CPatapata> CPatapataList;

} // namespace m604

#endif
