/* player_table_1vs3.cpp -- the players of a one-against-three game by team. */
#include "REL/m623DLL/player_table_1vs3.h"
#include "REL/m623DLL/assert.h"
#include "REL/m623DLL/game.h"

/* the player who is alone first, then the three */
void GetPlayerTable1vs3(int *table)
{
    int *end = table + 1;
    for (int i = 0; i < 4; i++) {
        if (GwPlayerConf[i].grpNo == 0) {
#line 23
            assert(table < end);
            *table++ = i;
        }
    }
    assert(table == end);
    end = table + 3;
    for (int i = 0; i < 4; i++) {
        if (GwPlayerConf[i].grpNo != 0) {
#line 33
            assert(table < end);
            *table++ = i;
        }
    }
    assert(table == end);
}
