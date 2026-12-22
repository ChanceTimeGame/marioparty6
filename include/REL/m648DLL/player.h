/* player.h -- m648::CPlayer (player.cpp). Size 0x84 */
#ifndef M648DLL_PLAYER_H
#define M648DLL_PLAYER_H

#include "REL/m648DLL/game.h"
#include "REL/m648DLL/model.h"
#include "REL/m648DLL/tlink.h"
#include <vector>

namespace m648 {

class CButton;
class CTarget;

class CPlayer : public TLinkItem<CPlayer> {
public:
    typedef void (CPlayer::*ProcFunc)();
    enum { NUMBEROF_MOTION = 6, MAX_TIME = 18000, MAX_SCORE = 10 };

    static void GetStartPos(Vec *pos, int no);
    static void Close();
    static void InitModel(HU3D_MODELID id, bool disp);
    CPlayer(int no, int type, bool day); /* only no is used */
    ~CPlayer();
    static int GetBestTime();
    static void GetAllPos(Vec *pos);
    s16 addMotion(unsigned int dataNum);
    static void UpdateAll();
    static bool IsClear();
    static void SetAllScore();
    static void SetWinner();
    static void FinishAll();
    void startIdle();
    static void StartAll();
    void procIntro();
    void procIntroHit();
    static bool ResultAll();
    void startWin();
    void procWin();
    void startLose();
    void procLose();
    void procFinish();
    static void Update(CPlayer *player);
    void updateModel();
    void updateVibrate();
    void setMotion(int no, bool once);
    void procReady();
    void procHit();
    int getButton();
    void procPlay();
    int getInput();
    bool isComOnly();
    void initCom();
    int getButtonCom();
    void setProc(ProcFunc proc) { m_proc = proc; }

    static TLinkList<CPlayer> list;

    Vec m_pos;                 /* 0x08 */
    ProcFunc m_proc;           /* 0x14 */
    bool m_finishF;            /* 0x20 the game is over */
    int m_playerNo;            /* 0x24 */
    int m_charNo;              /* 0x28 */
    int m_padNo;               /* 0x2C -1 for a computer player */
    int m_motion;              /* 0x30 */
    int m_comDif;              /* 0x34 */
    CModel m_model;            /* 0x38 */
    CModel m_itemModel;        /* 0x3A the hammer */
    float m_itemScale;         /* 0x3C */
    bool m_clearF;             /* 0x40 all MAX_SCORE hits done */
    bool m_winF;               /* 0x41 */
    int m_clearTime;           /* 0x44 */
    int m_vibrate;             /* 0x48 */
    int m_vibrateMiss;         /* 0x4C */
    int m_time;                /* 0x50 frames played */
    int m_score;               /* 0x54 */
    float m_rotY;              /* 0x58 */
    int m_timer;               /* 0x5C */
    int m_button;              /* 0x60 the button pushed, 0 to 5, or -1 */
    int m_comWait;             /* 0x64 */
    bool m_startF;             /* 0x68 */
    int m_startWait;           /* 0x6C */
    CButton *m_buttonObj;      /* 0x70 */
    CTarget *m_target;         /* 0x74 */
    std::vector<s16> m_mot_id; /* 0x78 */
};

} // namespace m648

#endif
