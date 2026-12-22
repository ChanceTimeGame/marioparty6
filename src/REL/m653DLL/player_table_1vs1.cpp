/* player_table_1vs1.cpp -- the players of a one-against-one game by team. */
#include "REL/m653DLL/player_table_1vs1.h"
#include "REL/m653DLL/assert.h"
#include "REL/m653DLL/game.h"

void GetPlayerTable1vs1(int *table)
{
    for (int i = 0; i < entry_num; i++) {
        table[i] = -1;
    }



    int entries = 0;
    for (int i = 0; i < 4; i++) {
        int grp = GwPlayerConf[i].grpNo;
        if (grp < entry_num && table[grp] == -1) {
            table[grp] = i;
            entries++;
        }
    }










    assert(entries == entry_num);
}
