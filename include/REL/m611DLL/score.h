/* score.h -- m611::CScore (score.cpp): the four players' score boxes. Size 0x84 */
#ifndef M611DLL_SCORE_H
#define M611DLL_SCORE_H

#include "REL/m611DLL/gameobject.h"
#include "REL/m611DLL/singleton.h"

struct MgScore_s;

namespace m611 {

class CScore : public CGameObject, public CSingleton<CScore> {
public:
    struct Entry {
        s16 box;          /* 0x00 MgScoreBox group */
        s16 grpId;        /* 0x02 not used */
        MgScore_s *score; /* 0x04 */
        float tpLvl;      /* 0x08 not used */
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

    bool m_disp;      /* 0x10 set by mode 2 */
    Entry m_entry[4]; /* 0x14 */
};

} // namespace m611

#endif
