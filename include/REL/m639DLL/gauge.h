/* gauge.h -- gauge.cpp: m639::CGauge, the two teams' gauges at the top of the screen, and m639::CTeamGauge, one of
 * them. */
#ifndef M639DLL_GAUGE_H
#define M639DLL_GAUGE_H

#include "REL/m639DLL/gameobject.h"
#include "REL/m639DLL/lerp.h"
#include "REL/m639DLL/singleton.h"
#include "REL/m639DLL/sprite.h"
#include <memory>
#include <vector>

namespace m639 {

/* Size 0xF8 */
class CTeamGauge {
public:
    enum { NUMBEROF_CELL = 15, NUMBEROF_PLAYER = 2 };

    CTeamGauge(int team);
    void update();
    void updateSpark();
    void draw();

    int m_team;                                                     /* 0x00 */
    int m_player0;                                                  /* 0x04 */
    int m_player1;                                                  /* 0x08 */
    CSprite m_frame;                                                /* 0x0C */
    CSprite m_face0;                                                /* 0x30 */
    CSprite m_face1;                                                /* 0x54 */
    std::auto_ptr<CSprite> m_cell[NUMBEROF_PLAYER][NUMBEROF_CELL]; /* 0x78 from the two ends to the middle */
    std::auto_ptr<CSprite> m_spark[NUMBEROF_PLAYER];                /* 0xF0 on the cell that has just changed */
};

/* Size 0x3C */
class CGauge : public CGameObject, public CSingleton<CGauge> {
public:
    enum { NUMBEROF_TEAM = 2, NUMBEROF_ANIM = 22 };

    CGauge();
    virtual ~CGauge();
    virtual void on_new_mode(int mode);
    virtual void on_update();
    static void Draw(HUSPRITE *sprite);
    void draw();
    ANIMDATA *getAnim(int no) { return m_anim[no]; }

    bool m_playF;                                    /* 0x10 */
    CLerp<float> m_tpLvl;                            /* 0x14 */
    std::vector<ANIMDATA *> m_anim;                  /* 0x28 */
    std::auto_ptr<CTeamGauge> m_team[NUMBEROF_TEAM]; /* 0x34 */
};

} // namespace m639

#endif
