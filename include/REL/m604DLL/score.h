/* score.h -- m604::CScore (score.cpp): the four players' boxes with their icon and their count. Size 0x30 */
#ifndef M604DLL_SCORE_H
#define M604DLL_SCORE_H

#include "REL/m604DLL/gameobject.h"
#include "REL/m604DLL/singleton.h"

namespace m604 {

class CScore : public CGameObject, public CSingleton<CScore> {
public:
    enum { PLAYER_NUM = 4 };

    CScore();
    virtual ~CScore();
    void createIcon(int no, int charNo, int x, int y);
    void create(int no, int x, int y);
    void dispOn();
    void dispOff();
    void setScore(int no, int score);
    virtual void on_new_mode(int mode);

    s16 m_icon[PLAYER_NUM];      /* 0x10 esp ids */
    s16 m_box[PLAYER_NUM];       /* 0x18 MgScoreBox groups */
    MGSCORE *m_score[PLAYER_NUM]; /* 0x20 */
};

} // namespace m604

#endif
