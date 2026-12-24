/* p_chara.h -- CPlayerChara (p_chara.cpp): a player and its character. Size 0x1C. The names are guesses. */
#ifndef M610DLL_P_CHARA_H
#define M610DLL_P_CHARA_H

#include "REL/m610DLL/chara.h"
#include "REL/m610DLL/p_info.h"

class CPlayerChara : public CPlayerInfo, public CChara {
public:
    CPlayerChara(int playerNo, int type);
    ~CPlayerChara();
};

#endif
