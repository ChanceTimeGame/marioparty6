/* player.h -- m603::CPlayer (player.cpp): a player with a camera on a tripod. Size 0x70 */
#ifndef M603DLL_PLAYER_H
#define M603DLL_PLAYER_H

#include "REL/m603DLL/game.h"
#include "REL/m603DLL/model.h"
#include "REL/m603DLL/tlink.h"
#include <vector>

namespace m603 {

class CPlayer : public TLinkItem<CPlayer> {
public:
    typedef void (CPlayer::*ProcFunc)();
    enum { NUMBEROF_MOTION = 4 };

    static void GetStartPos(Vec *pos);
    static void Close();
    CPlayer(int no, bool day);
    ~CPlayer();
    s16 addMotion(unsigned int dataNum);
    static void UpdateAll();
    static bool SetWinner();
    static bool IsLoaded(); /* not used */
    static bool IsAllShot();
    static void ResultDraw();
    static void StartAll();
    static void CreateScore();
    static void ShowAll();
    static void ResultAll();
    static void GetCameraPos(int no, Vec *target, Vec *pos);
    static void GetFrontCameraPos(int no, Vec *target, Vec *pos);
    static void Update(CPlayer *player);
    void setMotion(int no, bool once);
    void procIntro();
    void procReady(); /* not used */
    void setResultPos();
    void procShow();
    void procResult();
    void procPlay();
    float getStickCom(bool *shot);
    float getStick(bool *shot);
    void setShot();
    void play();
    static void CreateNamePlate();
    s16 &getMotionID(int no) { return m_mot_id.at(no); }
    void setProc(ProcFunc proc) { m_proc = proc; }

    static TLinkList<CPlayer> list;

    Vec m_pos;                 /* 0x08 */
    ProcFunc m_proc;           /* 0x14 */
    bool m_stopF;              /* 0x20 */
    int m_playerNo;            /* 0x24 */
    int m_charNo;              /* 0x28 */
    int m_padNo;               /* 0x2C -1 for a computer player */
    int m_motion;              /* 0x30 */
    int m_comDif;              /* 0x34 */
    float m_rotY;              /* 0x38 the camera's turn, -23 to 23 */
    int m_unk3C;               /* 0x3C not used */
    int m_unk40;               /* 0x40 not used */
    int m_frame;               /* 0x44 */
    CModel m_model;            /* 0x48 */
    CModel m_itemModel;        /* 0x4A the camera */
    bool m_unk4C;              /* 0x4C not used */
    bool m_winF;               /* 0x4D */
    bool m_shotF;              /* 0x4E the photo is taken */
    int m_score;               /* 0x50 */
    int m_unk54;               /* 0x54 not used */
    int m_comWait;             /* 0x58 */
    float m_comStick;          /* 0x5C */
    bool m_day;                /* 0x60 */
    std::vector<s16> m_mot_id; /* 0x64 */
};

} // namespace m603

#endif
