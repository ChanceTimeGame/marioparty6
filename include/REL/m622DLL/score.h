#ifndef M622DLL_SCORE_H
#define M622DLL_SCORE_H

#include "REL/m622DLL/gameobject.h"
#include "REL/m622DLL/singleton.h"

namespace m622 {

class CScore : public CGameObject, public CSingleton<CScore> {
public:
    CScore();
    virtual ~CScore();
    virtual void on_new_mode(int mode);
    virtual void on_update();
    void create(int playerNo, int charNo);
    void setScore(int playerNo, int score);

    u8 m_data[0x74]; /* 0x10 */
};

} // namespace m622

#endif
