/* p_chara.h -- CPlayerChara (tu_1BC74.cpp): a player and its character. Size 0x1C. The names are guesses. */
#ifndef M681DLL_P_CHARA_H
#define M681DLL_P_CHARA_H

#include "REL/m681DLL/chara.h"
#include "REL/m681DLL/p_info.h"

class CPlayerChara : public CPlayerInfo, public CChara {
public:
    CPlayerChara(int playerNo, int type);
    ~CPlayerChara();
};

#endif
