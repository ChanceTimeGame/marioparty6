/* player.h -- m672::CPlayer (player.cpp): runs from the gas, away from the statues and through the gate. The names are
 * guesses. Size 0xB0. */
#ifndef M672DLL_PLAYER_H
#define M672DLL_PLAYER_H

#include "REL/m672DLL/com.h"
#include "REL/m672DLL/effect.h"
#include "REL/m672DLL/event_hm.h"
#include "REL/m672DLL/game_object.h"
#include "REL/m672DLL/model_motion.h"
#include "REL/m672DLL/shadow.h"
#include <memory>
#include <vector>

namespace m672 {

class CPlayer : public CGameObj {
public:
    typedef void (CPlayer::*ProcFunc)();

    CPlayer(int no, const Vec *pos);
    virtual ~CPlayer();
    virtual void on_update();

    int getNo() const { return m_no; }
    MGPLAYER *getPlayer() { return m_player; }
    Vec getPos() const { return m_pos; }

private:
    /* what setMotion() takes */
    enum {
        MOTION_IDLE,
        MOTION_WALK,
        MOTION_RUN,
        MOTION_FALL,
        MOTION_LAND,
        MOTION_5,
        MOTION_BLOWN,
        MOTION_WIN,
        MOTION_8
    };

    void limitPos();
    void hitStatue();
    void checkOut();
    void procOut();
    void saveColor();
    void resetColor();
    void setColor(float r, float g, float b);
    void procEnd();
    void procIdle();
    void procIntro();
    void procPlay();
    void procBlown();
    void procGas();
    void procWin();
    void initMotion();
    void addMotion(unsigned int dataNum);
    void setMotion(unsigned int no, bool loopF);
    void onIntro(const CEvent *event);
    void onStart(const CEvent *event);
    void onEnd(const CEvent *event);
    void onResult(const CEvent *event);
    s16 &getMotion(unsigned int no) { return m_motion.at(no); }
    void setProc(ProcFunc proc) { m_proc = proc; }

    HU3D_MODELID m_model; /* 0x10 */
    s16 m_charNo;         /* 0x12 */
    int m_no;             /* 0x14 */
    MGPLAYER *m_player;   /* 0x18 */
    std::auto_ptr<CCom> m_com; /* 0x1C */
    Vec m_pos;            /* 0x20 */
    Vec m_vel;            /* 0x2C */
    float m_rotY;         /* 0x38 degrees */
    int m_state;          /* 0x3C of procIntro */
    float m_time;         /* 0x40 seconds in this state */
    float m_wait;         /* 0x44 seconds until the player appears */

public:
    bool m_deadF; /* 0x48 it is out: it got through the gate or the gas hit it */

private:
    float m_outTime; /* 0x4C not used */
    int m_outState;  /* 0x50 of procOut */

public:
    bool m_endF; /* 0x54 it is done with what it does when it is out */

private:
    float m_blownTime;                     /* 0x58 */
    int m_seFrame;                         /* 0x5C */
    int m_seNo;                            /* 0x60 */
    std::auto_ptr<CWarp> m_warp;           /* 0x64 */
    std::auto_ptr<CShadow> m_shadow;       /* 0x68 */
    std::auto_ptr<CModelMotion> m_warpObj; /* 0x6C what carries the player in */
    Vec m_startPos;                        /* 0x70 */
    float m_warpRotY;                      /* 0x7C */
    CEventHM m_event;                      /* 0x80 of channel 0 */
    ProcFunc m_proc;                       /* 0x88 */
    unsigned int m_motionNo;               /* 0x94 */
    std::vector<s16> m_motion;             /* 0x98 */
    std::vector<GXColor> m_color;          /* 0xA4 the colors of the model's materials */
};

} // namespace m672

#endif
