/* light_player.h -- m628::CLightPlayer (light_player.cpp): the single player, who moves the light with two levers.
 * Size 0xA8 */
#ifndef M628DLL_LIGHT_PLAYER_H
#define M628DLL_LIGHT_PLAYER_H

#include "REL/m628DLL/event_hm.h"
#include "REL/m628DLL/game_object.h"
#include "REL/m628DLL/light_com.h"
#include "REL/m628DLL/p_chara.h"
#include <memory>

namespace m628 {

class CLightPlayer : public CGameObj, public CPlayerChara {
public:
    typedef void (CLightPlayer::*ProcFunc)();

    /* the two floats are the motion times of the lever models */
    CLightPlayer(int playerNo, int grpNo, float *leverL, float *leverR);
    virtual ~CLightPlayer();
    virtual void on_update();

    const Vec &getLightPos() const { return m_lightPos; }
    const Vec &getMove() const { return m_move; }

private:
    void setMotion(unsigned int dataNum, bool restartF, bool onceF, float shift);
    void playIntro();
    void startLever();
    void updateLever();
    void setResult(bool winF);
    void procIdle();
    void procPlay();
    void procIntro();
    void procTurn();
    void onIntro(const CEvent *event);
    void onStart(const CEvent *event);
    void onFinish(const CEvent *event);
    void onResult(const CEvent *event);

    void setProc(ProcFunc proc) { m_proc = proc; }

    float *m_leverL;             /* 0x2C */
    float *m_leverR;             /* 0x30 */
    std::auto_ptr<CLightCom> m_com; /* 0x34 */
    int m_playerNo;              /* 0x38 */
    bool m_singleF;              /* 0x3C never read */
    int m_grpNo;                 /* 0x40 */
    Vec m_pos;                   /* 0x44 */
    Vec m_lightPos;              /* 0x50 */
    Vec m_rot;                   /* 0x5C */
    Vec m_move;                  /* 0x68 of the light, in a frame */
    unsigned int m_motDataNum;   /* 0x74 */
    int m_leverMotion;           /* 0x78 the overlay motion of the left arm */
    float m_timeR;               /* 0x7C -7 to 7 */
    float m_timeL;               /* 0x80 */
    float m_introTime;           /* 0x84 */
    bool m_introF;               /* 0x88 */
    int m_frame;                 /* 0x8C since the finish */
    int m_se;                    /* 0x90 */
    CEventHM m_event;            /* 0x94 of channel 1 */
    ProcFunc m_proc;             /* 0x9C */
};

} // namespace m628

#endif
