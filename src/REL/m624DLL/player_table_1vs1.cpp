#include "REL/m624DLL/player.h"
#include "REL/m624DLL/assert.h"

namespace m624 {

void GetPlayerTable(int *table)
{
    const int entry_num = 2;
    for (int i = 0; i < entry_num; i++) {
        table[i] = -1;
    }
    int entries = 0;
    for (int i = 0; i < 4; i++) {
        int group = GwPlayerConf[i].grpNo;
        if (group < entry_num && table[group] == -1) {
            table[group] = i;
            entries++;
        }
    }
#line 32
    assert(entries == entry_num);
}

} // namespace m624
