/* p_chara.cpp -- CPlayerChara: a player's setup with its character. */
#include "REL/m610DLL/p_chara.h"

CPlayerChara::CPlayerChara(int playerNo, int type) : CPlayerInfo(playerNo), CChara(GwPlayerConf[playerNo].charNo, type) {}

CPlayerChara::~CPlayerChara() {}
