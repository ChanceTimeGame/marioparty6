/* score.h -- score.cpp: m654::CScore, a player's score box with its three marks, and m654::CScoreMan, which owns and draws
 * them. */
#ifndef M654DLL_SCORE_H
#define M654DLL_SCORE_H

#include "REL/m654DLL/game.h"
#include "REL/m654DLL/game_object.h"
#include "REL/m654DLL/gameobject.h"
#include "REL/m654DLL/icon.h"
#include "REL/m654DLL/singleton.h"
#include <memory>
#include <vector>

namespace m654 {

/* Size 0x38 */
class CScore : public CGameObj {
public:
    enum { NUMBEROF_POINT = 3 };

    CScore(int charNo, int x, int y);
    virtual ~CScore();
    int addPoint(); /* returns the new score, NUMBEROF_POINT at most */
    virtual void on_update();
    void draw();
    int getPoint() { return m_point; }

    s16 m_box;                 /* 0x10 MgScoreBox group */
    ANIMDATA *m_backAnim;      /* 0x14 */
    ANIMDATA *m_pointAnim;     /* 0x18 */
    std::vector<CIcon> m_back; /* 0x1C the empty marks */
    std::vector<CIcon> m_mark; /* 0x28 the scored ones: they shrink into place */
    int m_point;               /* 0x34 */
};

/* Size 0x20 */
class CScoreMan : public CGameObject, public CSingleton<CScoreMan> {
public:
    static void Draw();
    CScoreMan();
    virtual ~CScoreMan();
    static CScore *Create(int no, int charNo, int x); /* on the left side when x is negative, else on the right */
    virtual void on_new_mode(int mode);
    virtual void on_update();
    static void DrawHook(HUSPRITE *sp);

    std::auto_ptr<CScore> m_score[4]; /* 0x10 */
};

} // namespace m654

#endif
