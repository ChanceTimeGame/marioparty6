/* p_chara.h -- CPlayerChara (p_chara.cpp): a player and its character. Size 0x1C. The names are guesses. */
#ifndef M677DLL_P_CHARA_H
#define M677DLL_P_CHARA_H

#include "REL/m677DLL/chara.h"
#include "REL/m677DLL/p_info.h"

class CPlayerChara : public CPlayerInfo, public CChara {
public:
    CPlayerChara(int playerNo, int type);
    ~CPlayerChara();
};

#endif
