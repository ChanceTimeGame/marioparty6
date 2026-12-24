#ifndef M628DLL_PLAYER_H
#define M628DLL_PLAYER_H
#include "REL/m628DLL/game.h"
#include "REL/m628DLL/p_info.h"
namespace m628 {
class CPlayer {
public:
    Vec getPos() const { return m_pos; }
    int getNo() const { return m_no; }
    int getOrder() const { return m_order; }
    MGPLAYER *getPlayer() const { return m_player; }
    float get98() const { return m_98; }
    const bool isMove() const { return m_9C; }
    const bool isAC() const { return m_AC; }
    char m_0[0x38];
    Vec m_pos;
    char m_44[0x14];
    int m_no;
    char m_5C[0xC];
    MGPLAYER *m_player;
    char m_6C[8];
    int m_order;
    char m_78[0x20];
    float m_98;
    bool m_9C;
    char m_9D[0xF];
    bool m_AC;
};
class CLight {
public:
    const Vec &getPos() const { return m_pos; }
    char m_0[0x10];
    CPlayerInfo m_info;
    char m_14[0x3C];
    Vec m_pos;
};
}
#endif
