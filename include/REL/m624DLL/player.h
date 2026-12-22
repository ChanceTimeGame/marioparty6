/* player.h -- m624::CPlayerBase (player.cpp), one of the four players on a list; m624::CPlayerRunner
 * (player_runner.cpp), a runner of the 1-vs-1 game; m624::CAngle, a number that wraps in a range. */
#ifndef M624DLL_PLAYER_H
#define M624DLL_PLAYER_H

#include "REL/m624DLL/game.h"
#include "REL/m624DLL/input.h"
#include "REL/m624DLL/tlink.h"
#include <memory>
#include <vector>

namespace m624 {

/* Size 0x44 */
class CPlayerBase : public TLinkItem<CPlayerBase> {
public:
    typedef void (CPlayerBase::*ProcFunc)();

    virtual ~CPlayerBase();       /* 0x08 */
    virtual void updateInput();   /* 0x0C */
    virtual void main() {}        /* 0x10 */
    virtual void ready() {}       /* 0x14 */
    virtual void go() = 0;        /* 0x18 */
    virtual void result() = 0;    /* 0x1C */
    virtual void finish() = 0;    /* 0x20 */
    virtual void draw() = 0;      /* 0x24 */
    virtual void shock();         /* 0x28 the map shakes */

    static void CreateAll();
    static void UpdateAll();
    static void ShockAll();
    static void ReadyAll();
    static void GoAll();
    static void FinishAll();
    static void ResultAll();
    static void Close();
    static int GetWinnerNum();
    static CPlayerBase *Find(int no);
    static CPlayerBase *FindOther(); /* a player of neither runner's group */
    CPlayerBase(int no);
    static void Update(CPlayerBase *player);
    static void Shock(CPlayerBase *player);
    void addMotion(unsigned int dataNum);
    void setMotion(unsigned int motion, float start, float end, bool loop);
    void setMotion(unsigned int motion, bool loop);
    bool isShiftEnd();
    bool isMotionEnd();
    void setMotionSpeed(float speed);
    float getMotionTime();
    void setVisible(bool visible);
    void vibrate(int type);
    int getGroup() { return m_group; }
    void setProc(ProcFunc proc) { m_proc = proc; }

    static TLinkList<CPlayerBase> list;
    static int s_winnerNum;

    ProcFunc m_proc;              /* 0x0C */
    int m_playerNo;               /* 0x18 */
    int m_charNo;                 /* 0x1C */
    int m_group;                  /* 0x20 */
    int m_padNo;                  /* 0x24 -1 for a computer player */
    int m_comDif;                 /* 0x28 */
    int m_vibrateWait;            /* 0x2C */
    int m_frame;                  /* 0x30 */
    std::vector<s16> m_motion_id; /* 0x34 */
    s16 m_motion;                 /* 0x40 */
};

/* Size 0xAC */
class CPlayerRunner : public CPlayerBase {
public:
    typedef void (CPlayerRunner::*RunnerFunc)();
    enum { NUMBEROF_MOTION = 3 };

    CPlayerRunner(int no, const Vec *pos);
    virtual ~CPlayerRunner();
    static int CountGrounded();
    virtual void updateInput();
    virtual void ready();
    void procEnter();
    virtual void go();
    void procRun();
    void limitPos();
    void updateColMask();
    bool checkFall();
    bool checkGoal();
    void knock();
    void startFall();
    void procFall();
    void procRespawn();
    void procReturn();
    virtual void finish();
    void startGoal();
    void procGoal();
    void startWait();
    void procWait();
    virtual void result();
    virtual void draw();
    void setVisible(bool visible);
    virtual void shock();
    bool isGrounded();
    void shadowOn();
    void shadowOff();
    void updateShadow();
    static int NarrowHook(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b);
    void updateColRot();
    void createMotion();
    HU3D_MODELID getModel() { return m_mgPlayer->actor->mdlId; }
    void setProc(RunnerFunc proc) { CPlayerBase::setProc(static_cast<ProcFunc>(proc)); }

    bool m_fallF;                   /* 0x44 moved here, not by the MgPlayer */
    bool m_finishF;                 /* 0x45 */
    bool m_winF;                    /* 0x46 */
    Vec m_startPos;                 /* 0x48 */
    Vec m_pos;                      /* 0x54 */
    Vec m_fallPos;                  /* 0x60 where the fall started */
    Vec m_vel;                      /* 0x6C */
    Vec m_rot;                      /* 0x78 */
    float m_scale;                  /* 0x84 less than 0: not set */
    MGPLAYER *m_mgPlayer;           /* 0x88 */
    HSF_OBJECT *m_colObj;           /* 0x8C the object the player stands on */
    float m_colRot;                 /* 0x90 its angle, less than 0 when it is not known */
    int m_wait;                     /* 0x94 */
    std::auto_ptr<CInput> m_input;  /* 0x98 */
    bool m_touchF;                  /* 0x9C touched the other runner */
    Vec m_touchPos;                 /* 0xA0 */
};

/* a number that wraps in the range from m_min to m_max */
class CAngle {
public:
    float diff(float a, float b); /* the shortest way from a to b */
    float approach(float value, double rate);
    float wrap(float value);
    CAngle(float a, float b, float value);
    float diff(float value);

    float m_min;   /* 0x0 */
    float m_max;   /* 0x4 */
    float m_range; /* 0x8 */
    float m_value; /* 0xC */
};

/* player_table_1vs1.cpp: the player number of each group */
void GetPlayerTable(int *table);

} // namespace m624

#endif
