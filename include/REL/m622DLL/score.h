/* score.h -- CScore (score.cpp): the four players' score boxes along the top of the screen. */
#ifndef M622DLL_SCORE_H
#define M622DLL_SCORE_H

#include "REL/m622DLL/gameobject.h"
#include "REL/m622DLL/singleton.h"

struct MgScore_s;

namespace m622 {

class CScore : public CGameObject, public CSingleton<CScore> {
public:
    struct Entry {
        s16 box;          /* 0x00 MgScoreBox group */
        s16 grpId;        /* 0x02 the two icon sprites */
        MgScore_s *score; /* 0x04 */
        float tpLvl;      /* 0x08 counts up to 1, but the fade is not used */
        int charNo;       /* 0x0C */
        int value;        /* 0x10 */
        HuVec2f pos;      /* 0x14 */
    };

    CScore();
    virtual ~CScore();
    void create(int no, int charNo);
    void setScore(int no, int score);
    void dispEntry(Entry *entry);
    virtual void on_new_mode(int mode);
    virtual void on_update();

    bool m_disp;     /* 0x10 set by mode 2 */
    Entry m_entry[4]; /* 0x14 */
};

} // namespace m622

#endif
