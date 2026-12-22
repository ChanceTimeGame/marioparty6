#include "REL/m654DLL/player_table_1vs1.h"
#include "REL/m654DLL/assert.h"
#include "REL/m654DLL/game.h"

namespace m654 {

void CPlayerTable::init()
{
    for (int i = 0; i < entry_num; i++) {
        m_no[i] = -1;
    }

    int entries = 0;
    for (int i = 0; i < GW_PLAYER_MAX; i++) {
        int grpNo = GwPlayerConf[i].grpNo;

        if (grpNo < entry_num && m_no[grpNo] == -1) {
            m_no[grpNo] = i;
            entries++;
        }
    }
#line 32
    assert(entries == entry_num);
}

} // namespace m654
