/* score.h -- m623::CScore (score.cpp): the two sides' scores. The names are guesses. */
#ifndef M623DLL_SCORE_H
#define M623DLL_SCORE_H

#include "REL/m623DLL/game.h"
#include "REL/m623DLL/gameobject.h"
#include "REL/m623DLL/singleton.h"

namespace m623 {

/* Size 0x3C */
class CScore : public CGameObject, public CSingleton<CScore> {
public:
    enum { SCORE_MAX = 2 };

    /* Size 0x14 */
    struct Score {
        HUSPR_GROUPID box; /* 0x00 */
        HUSPR_GROUPID grp; /* 0x02 the coin and the cross */
        MGSCORE *score;    /* 0x04 */
        int value;         /* 0x08 */
        float x;           /* 0x0C */
        float y;           /* 0x10 */
    };

    CScore();
    virtual ~CScore() {}
    virtual void on_new_mode(int mode);
    virtual void on_update();
    static void Add(int no, int value);
    static int Get(int no);

private:
    void disp(Score *score);

    bool m_startF;            /* 0x10 */
    Score m_score[SCORE_MAX]; /* 0x14 */
};

} // namespace m623

#endif
