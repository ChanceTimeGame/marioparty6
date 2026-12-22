/* player.h -- m671::CPlayer (player.cpp): a player on the round stage; one that a ball hits flies off and lands head
 * first in a stand of its own. Size 0xC0 */
#ifndef M671DLL_PLAYER_H
#define M671DLL_PLAYER_H

#include "REL/m671DLL/event_hm.h"
#include "REL/m671DLL/game_object.h"
#include "REL/m671DLL/hit_obj.h"
#include "REL/m671DLL/com.h"
#include "REL/m671DLL/model_motion.h"
#include <memory>
#include <vector>

namespace m671 {

/* where the stand of a player is. Size 0x14 */
struct CStandParam {
    float height;    /* 0x00 */
    float angle;     /* 0x04 degrees, around the stage's centre */
    float radius;    /* 0x08 from it */
    float m_0C;      /* 0x0C not read */
    float m_10;      /* 0x10 not read */
};

class CPlayer : public CGameObj {
public:
    typedef void (CPlayer::*ProcFunc)();

    CPlayer(int no);
    virtual ~CPlayer();
    virtual void on_update();
    void procNone();
    void procIntro();
    void procIntroEnd();
    void procMove();
    void procFly();
    void procStand();
    void procTurn();
    void procResult();
    void createMotion();
    void addMotion(unsigned int dataNum);
    void changeMotion(unsigned int no, bool loopF);
    void changeStandMotion(unsigned int dataNum, bool loopF);
    void onIntro(const CEvent *event);
    void onReady(const CEvent *event);
    void onStart(const CEvent *event);
    void onFinish(const CEvent *event);
    void onTurn(const CEvent *event);
    void onResult(const CEvent *event);
    void onShake(const CEvent *event);

    void getPos(Vec *pos) const
    {
        pos->x = m_hit.m_pos.x;
        pos->y = m_hit.m_pos.y;
        pos->z = m_hit.m_pos.z;
    }
    int getNo() const { return m_no; }
    MGPLAYER *getPlayer() const { return m_player; }
    bool isEnd() const { return m_endF; }
    void getAlive(bool *f) const { *f = m_aliveF; }

    HU3D_MODELID m_model;               /* 0x10 */
    s16 m_charNo;                       /* 0x12 */
    int m_no;                           /* 0x14 */
    bool m_endF;                        /* 0x18 */
    MGPLAYER *m_player;                 /* 0x1C */
    std::auto_ptr<CCom> m_com;      /* 0x20 */
    CHitSphere m_hit;                   /* 0x24 */
    float m_rotY;                       /* 0x4C at the start */
    bool m_aliveF;                      /* 0x50 */
    Vec m_vel;                          /* 0x54 of the flight */
    Vec m_vec60;                        /* 0x60 not read */
    bool m_6C;                          /* 0x6C not read */
    CModelMotion *m_stand;              /* 0x70 */
    int m_standCount;                   /* 0x74 frames */
    CStandParam m_standParam;           /* 0x78 */
    int m_seNo;                         /* 0x8C */
    CEventHM m_event;                   /* 0x90 of channel 0 */
    CEventHM m_shakeEvent;              /* 0x98 of channel 1 */
    ProcFunc m_proc;                    /* 0xA0 */
    unsigned int m_motionNo;            /* 0xAC -1 at first */
    std::vector<HU3D_MOTIONID> m_motion; /* 0xB0 */
    unsigned int m_standMotionNo;       /* 0xBC -1 at first */

private:
    void setProc(ProcFunc proc) { m_proc = proc; }
};

CCom *CreateCom(CPlayer *player, int no);

} // namespace m671

#endif
