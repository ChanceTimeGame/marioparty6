/* player.h -- m604::CPlayer (player.cpp): what the flying and the other players share. */
#ifndef M604DLL_PLAYER_H
#define M604DLL_PLAYER_H

#include "REL/m604DLL/a_set.h"
#include "REL/m604DLL/game.h"
#include "REL/m604DLL/model.h"
#include "REL/m604DLL/tlink.h"
#include <memory>
#include <vector>

namespace m604 {

class CConfetti;
class CInput;
class CSplash;
class CTrail;

/* Size 0xC4 */
class CPlayer : public TLinkItem<CPlayer> {
public:
    typedef void (CPlayer::*ProcFunc)();
    enum { NUMBEROF_MOTION = 11 };

    CPlayer(int no);
    void procIdle();
    void addMotion(unsigned int dataNum);
    void setMotion(int no, bool force, bool once, float shift);
    int getMotion() const;
    bool isCom() const;
    void showItem();
    void createItem();
    void deleteItem();
    void procTurn();
    void procFaceCamera();
    void procIntro() {}
    void procPlay() {}
    void setProc(ProcFunc proc) { m_proc = proc; }
    int getNo() { return m_no; }
    int getCharNo() { return m_charNo; }
    int getScore() { return m_score; }
    bool isClimb() { return (0.0f == m_groundTime) ? false : true; } /* on the ground or on a row */

    ProcFunc m_proc;   /* 0x08 */
    int m_no;          /* 0x14 */
    Vec m_pos;         /* 0x18 */
    int m_row;         /* 0x24 the row stood on, -1 = the ground */
    int m_motion;      /* 0x28 */
    int m_turning;     /* 0x2C 0 once the player faces the camera */
    Vec m_rot;         /* 0x30 */
    Vec m_vel;         /* 0x3C */
    int m_charNo;      /* 0x48 */
    int m_turnState;   /* 0x4C */
    float m_unk50;     /* 0x50 */
    int m_unk54;       /* 0x54 */
    float m_jumpTime;  /* 0x58 seconds since the jump */
    bool m_finish;     /* 0x5C */
    float m_groundTime; /* 0x60 seconds on the ground, 0 in the air */
    int m_frame;       /* 0x64 frames of the intro */
    s16 m_night;       /* 0x68 */
    int m_unk6C;       /* 0x6C */
    int m_seNo;        /* 0x70 the wing sound, silent but for motion 5 */

    virtual void update() {}
    virtual ~CPlayer();
    virtual void setResult(bool win) {}
    virtual void finish() {}
    virtual void startIntro() { setProc(&CPlayer::procIntro); }
    virtual void startPlay() { setProc(&CPlayer::procPlay); }

    std::vector<int> m_mot_id;         /* 0x78 */
    std::auto_ptr<CModel> m_model;     /* 0x84 */
    std::auto_ptr<CModel> m_itemModel; /* 0x88 */
    int m_score;                       /* 0x8C height in metres */
    float m_climb;                     /* 0x90 the finish: height per frame to the final one */
    float m_itemScale;                 /* 0x94 */
    float m_angle;                     /* 0x98 */
    bool m_unk9C;                      /* 0x9C */
    Vec m_itemPos;                     /* 0xA0 */
    float m_airTime;                   /* 0xAC seconds of falling */
    bool m_shadow;                     /* 0xB0 */
    Vec m_itemOfs;                     /* 0xB4 */
    float m_finishTime;                /* 0xC0 seconds */
};

/* by day: a race up the course. Size 0xDC */
class CPlayerDay : public CPlayer {
public:
    typedef void (CPlayerDay::*ProcFunc)();

    static CInput *CreateInput(CPlayer *player, int no);
    CPlayerDay(int no);
    virtual ~CPlayerDay();
    virtual void update();
    void procIntro();
    void procStart();
    void procPlay();
    void procFinish();
    void procLose();
    virtual void setResult(bool win);
    virtual void finish();
    virtual void startIntro() { setProc(&CPlayerDay::procIntro); }
    virtual void startPlay() { setProc(&CPlayerDay::procStart); }
    void setProc(ProcFunc proc) { m_proc = proc; }

    ProcFunc m_proc;                 /* 0xC4 */
    std::auto_ptr<CInput> m_input;   /* 0xD0 */
    std::auto_ptr<CTrail> m_trail;   /* 0xD4 */
    std::auto_ptr<CSplash> m_splash; /* 0xD8 player 1 only: the splash of the intro */
};

/* by night: the way down. Size 0xD8 */
class CPlayerNight : public CPlayer {
public:
    typedef void (CPlayerNight::*ProcFunc)();

    static CInput *CreateInput(CPlayer *player, int no);
    CPlayerNight(int no);
    virtual ~CPlayerNight();
    virtual void update();
    void procIntro();
    void procStart();
    void procPlay();
    void procFinish();
    void procLose();
    virtual void setResult(bool win);
    virtual void finish();
    virtual void startIntro() { setProc(&CPlayerNight::procIntro); }
    virtual void startPlay() { setProc(&CPlayerNight::procStart); }
    void setProc(ProcFunc proc) { m_proc = proc; }

    ProcFunc m_proc;                     /* 0xC4 */
    std::auto_ptr<CInput> m_input;       /* 0xD0 */
    std::auto_ptr<CConfetti> m_confetti; /* 0xD4 */
};

} // namespace m604

#endif
