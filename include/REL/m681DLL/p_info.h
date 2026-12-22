/* p_info.h -- provisional */
#ifndef M681DLL_P_INFO_H
#define M681DLL_P_INFO_H

#include "REL/m681DLL/chara.h"

class CPlayerInfo {
public:
    CPlayerInfo(int no);
    int getPadNo() const;
    int getCharNo() const;
    int getGrpNo() const;
    bool isCom() const;
    int getComDif() const;
    void vibrate(int type, int time) const;
    int getNo() const { return m_no; }
    int getButton() const;
    int getStick() const;
    int getSubStick() const;

    int m_no; /* 0x0 */
};

class CPlayerChara : public CPlayerInfo, public CChara {
public:
    CPlayerChara(int no, int type);
    ~CPlayerChara();
};

#endif
