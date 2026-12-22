/* player.h -- m673::CPlayer (player.cpp). Size 0xB4. */
#ifndef M673DLL_PLAYER_H
#define M673DLL_PLAYER_H

#include "REL/m673DLL/com.h"
#include "REL/m673DLL/event_hm.h"
#include "REL/m673DLL/game_object.h"
#include "REL/m673DLL/hit.h"
#include "REL/m673DLL/light.h"
#include <memory>
#include <vector>

namespace m673 {

/* where a player starts, around the middle */
struct CPlayerStart {
    float y;      /* 0x0 */
    float angle;  /* 0x4 */
    float radius; /* 0x8 */
    float height; /* 0xC */
    float time;   /* 0x10 */
};

class CPlayer : public CGameObj {
public:
    typedef void (CPlayer::*ProcFunc)();

    CPlayer(int no, const Vec *pos);
    virtual ~CPlayer();
    virtual void on_update();
    void procIdle();
    void procPunch();
    void procPlay();
    void procFlyAway();
    void procFall();
    void procTurn();
    void procEnd();
    void initMotion();
    void addMotion(int dataNum);
    void setMotion(int no, bool loopF);
    void onStart(const CEvent *event);
    void onPlay(const CEvent *event);
    void onFinish(const CEvent *event);
    void onResult(const CEvent *event);
    void onLight(const CEvent *event);
    void onDark(const CEvent *event);
    void onQuake(const CEvent *event);
    static void OnPunch(MGPLAYER *player, MGPLAYER *other);
    void addPunch();
    void setProc(ProcFunc proc) { m_proc = proc; }
    void getPos(Vec *pos) const
    {
        pos->x = m_hit.m_pos.x;
        pos->y = m_hit.m_pos.y;
        pos->z = m_hit.m_pos.z;
    }
    const bool isAlive() const { return m_aliveF; }

    s16 m_model;                    /* 0x10 */
    s16 m_charNo;                   /* 0x12 */
    int m_no;                       /* 0x14 */
    bool m_endF;                    /* 0x18 the end of what it does last */
    MGPLAYER *m_player;             /* 0x1C */
    std::auto_ptr<CCom> m_com;      /* 0x20 */
    CHitCircle m_hit;               /* 0x24 */
    float m_rotY;                   /* 0x4C */
    bool m_aliveF;                  /* 0x50 */
    std::auto_ptr<CLight> m_light;  /* 0x54 */
    Vec m_lightPos;                 /* 0x58 */
    u16 m_count;                    /* 0x64 frames */
    int m_punchNum;                 /* 0x68 */
    CPlayerStart m_start;           /* 0x6C */
    CEventHM m_event;               /* 0x80 */
    CEventHM m_sceneEvent;          /* 0x88 */
    CEventHM m_quakeEvent;          /* 0x90 */
    ProcFunc m_proc;                /* 0x98 */
    int m_motNo;                    /* 0xA4 */
    std::vector<s16> m_motion;      /* 0xA8 */
};

CCom *CreateCom(CPlayer *player, int no);

} // namespace m673

#endif
