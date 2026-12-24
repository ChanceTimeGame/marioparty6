/* p_chara.h -- CPlayerChara (p_chara.cpp): a player and its character. Size 0x1C. The names are guesses. */
#ifndef M628DLL_P_CHARA_H
#define M628DLL_P_CHARA_H

#include "REL/m628DLL/chara.h"
#include "REL/m628DLL/p_info.h"

class CPlayerChara : public CPlayerInfo, public CChara {
public:
    CPlayerChara(int playerNo, int type);
    ~CPlayerChara();
};

#endif
