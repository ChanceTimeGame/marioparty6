/* item.h -- m604::CItem: what the players pick up. */
#ifndef M604DLL_ITEM_H
#define M604DLL_ITEM_H

#include "REL/m604DLL/a_set.h"

namespace m604 {

class CItem : public TLinkItem<CItem> {
public:
    typedef void (CItem::*ProcFunc)();

    ~CItem();
    void start() { m_proc = &CItem::procMove; }
    void hit() { m_proc = &CItem::procHit; }
    void procMove(); /* fn_1_D698 */
    void procHit();  /* fn_1_D0F0 */

    int m_unk8;
    ProcFunc m_proc;
};

} // namespace m604

#endif
