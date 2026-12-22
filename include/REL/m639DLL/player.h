/* player.h -- m639::CPlayer (player.cpp): a player at the handle of a fan, and the calls to all players. Size 0x98 */
#ifndef M639DLL_PLAYER_H
#define M639DLL_PLAYER_H

#include "REL/m639DLL/com.h"
#include "REL/m639DLL/game_object.h"
#include "REL/m639DLL/p_chara.h"
#include "REL/m639DLL/shadow.h"
#include "REL/m639DLL/util.h"
#include <memory>
#include <vector>
#include <queue>

namespace m639 {

/* how many of the last 60 frames had a turn of the handle. Size 0x20 */
class CTurnCount {
public:
    CTurnCount();
    int get();
    void update(bool turnF);

private:
    int m_count;              /* 0x0 */
    std::queue<bool> m_frame; /* 0x4 the oldest one first */
};

class CPlayer : public CPlayerChara, public CGameObj {
public:
    typedef void (CPlayer::*ProcFunc)();

    static void CreateAll();
    static void StartAll();
    static void FinishAll();
    static void ResultAll();
    static void GetAll(std::vector<CPlayer *> &players);
    static int GetCharNo(int no);
    static void GetShadowPoints(std::vector<CSphere> &points);

    CPlayer(int playerNo, int team, int no);
    virtual ~CPlayer();
    virtual void on_update();
    void procIdle();
    void procPlay();
    void procFinish();
    void setStick(float x);
    void finish();
    void result();
    void addMotions();

    void start()
    {
        m_startF = true;
        m_com->on_start();
        setProc(&CPlayer::procPlay);
    }
    void setProc(ProcFunc proc) { m_proc = proc; }

    ProcFunc m_proc;           /* 0x30 */
    char *m_hook;              /* 0x3C the object that holds the handle */
    int m_team;                /* 0x40 */
    int m_ch;                  /* 0x44 the event channel of its fan, m_no + 1 */
    int m_no;                  /* 0x48 its place */
    CModel m_item;             /* 0x4C */
    bool m_startF;             /* 0x4E */
    bool m_winF;               /* 0x4F */
    Vec m_rot;                 /* 0x50 */
    float m_stick;             /* 0x5C -1 to 1 */
    float m_preStick;          /* 0x60 */
    float m_speed;             /* 0x64 */
    float m_dir;               /* 0x68 the direction that the next turn needs */
    float m_motTime;           /* 0x6C */
    CCountDown m_wait;         /* 0x70 */
    CTurnCount m_turn;         /* 0x74 */
    std::auto_ptr<CCom> m_com; /* 0x94 */
};

} // namespace m639

#endif
