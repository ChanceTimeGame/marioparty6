/* player.h -- m622::CPlayer (player.cpp). Size 0x74 */
#ifndef M622DLL_PLAYER_H
#define M622DLL_PLAYER_H

#include "REL/m622DLL/game.h"
#include "REL/m622DLL/model.h"
#include "REL/m622DLL/tlink.h"
#include <vector>

namespace m622 {

class CChest;

inline Vec &SetVec(Vec *v, double x, double y, double z)
{
    v->x = x;
    v->y = y;
    v->z = z;
    return *v;
}

class CPlayer : public TLinkItem<CPlayer> {
public:
    typedef void (CPlayer::*ProcFunc)();
    enum { NUMBEROF_MOTION = 8 };

    static void GetStartPos(Vec *pos, int no);
    static void Close();
    CPlayer(int no);
    ~CPlayer();
    s16 addMotion(unsigned int dataNum);
    static void UpdateAll();
    static void FinishAll();
    void startIdle();
    void procIntro();
    static bool ResultAll();
    void startWin();
    void procWin();
    void startLose();
    void procLose();
    static void Update(CPlayer *player);
    void updateModel();
    void updateVibrate();
    void setMotion(int no, bool once);
    void procTurn();
    bool isPush();
    void updateStunMotion();
    void procPunch();
    void procBomb();
    void procHit();
    void procHitEnd();
    void procPlay();
    bool getInput();  /* the computer or the pad */
    void startHit();  /* jump at the chest */
    void initCom();
    bool isPushCom();
    void setProc(ProcFunc proc) { m_proc = proc; }

    static TLinkList<CPlayer> list;

    Vec m_pos;                   /* 0x08 */
    ProcFunc m_proc;             /* 0x14 */
    int m_frame;                 /* 0x20 */
    int m_timer;                 /* 0x24 */
    int m_unk28;                 /* 0x28 */
    int m_playerNo;              /* 0x2C */
    int m_charNo;                /* 0x30 */
    int m_padNo;                 /* 0x34 -1 for a computer player */
    int m_motion;                /* 0x38 */
    int m_comDif;                /* 0x3C */
    float m_rotY;                /* 0x40 */
    CModel m_model;              /* 0x44 */
    int m_unk48;                 /* 0x48 */
    int m_comWait;               /* 0x4C the computer player has already decided about this chest */
    int m_vibrateBomb;           /* 0x50 */
    int m_vibratePunch;          /* 0x54 */
    int m_score;                 /* 0x58 */
    int m_stunTimer;             /* 0x5C */
    bool m_motionEnd;            /* 0x60 */
    bool m_blast;                /* 0x61 */
    CChest *m_chest;             /* 0x64 */
    std::vector<s16> m_mot_id;   /* 0x68 */
};

} // namespace m622

#endif
