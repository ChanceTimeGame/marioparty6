/* com_info.h -- m628::CComInfo: where everyone is, for the computer players. Size 0xA4. The names are guesses. */
#ifndef M628DLL_COM_INFO_H
#define M628DLL_COM_INFO_H
#include "REL/m628DLL/game.h"
#include "REL/m628DLL/game_object.h"
#include "REL/m628DLL/singleton.h"
#include <vector>
namespace m628 {
class CComInfo : public CGameObj, public CSingleton<CComInfo> {
public:
    enum { PLAYER_NUM = 4, AREA_NUM = 4 };
    int calcArea(const Vec &pos);
    const Vec &getPos(int no) const { return m_pos[no]; }
    bool isOut(int no) const { return m_outF[no]; }
    const Vec &getCorner(int no) const { return m_corner[no]; }
    int getNum(int no) const { return m_num[no]; }
    Vec m_pos[PLAYER_NUM];
    Vec m_40;
    bool m_outF[PLAYER_NUM];
    bool m_50;
    int m_54;
    Vec m_corner[AREA_NUM];
    int m_num[AREA_NUM];
};
}
#endif
