/* player_table_1vs1.h -- player_table_1vs1.cpp: m654::CPlayerTable, the player number of each side. */
#ifndef M654DLL_PLAYER_TABLE_1VS1_H
#define M654DLL_PLAYER_TABLE_1VS1_H

namespace m654 {

class CPlayerTable {
public:
    enum { entry_num = 2 };

    void init();

    int m_no[entry_num]; /* 0x00 */
};

} // namespace m654

#endif
