/* com.h -- who moves the players (com.cpp): the team's players and the light of the single player each have a class that
 * reads the pad and one for the computer. The names are guesses. */
#ifndef M628DLL_COM_H
#define M628DLL_COM_H

#include "REL/m628DLL/com_pad.h"

namespace m628 {

class CPlayer;
class CLight;

/* what a player reads. Size 0x14 */
struct CPadInput {
    float x;     /* 0x00 */
    float y;     /* 0x04 */
    float len;   /* 0x08 of the stick */
    int btnDown; /* 0x0C */
    int btn;     /* 0x10 */
};

/* moves a player of the team. Size 0x44 */
class CCom {
public:
    CCom(CPlayer *player) : m_player(player), m_comPad(1, 0.0f) {}
    virtual ~CCom() {}
    virtual void on_update(CPadInput *pad) = 0; /* 0x0C */
    virtual void on_start() {}                  /* 0x10 */
    void update();

    CPadInput m_pad;   /* 0x04 */
    int m_18;          /* 0x18 not read or written */
    CPlayer *m_player; /* 0x1C */
    CComPad m_comPad;  /* 0x20 */
};

/* Size 0x48 */
class CComHuman : public CCom {
public:
    CComHuman(CPlayer *player);
    virtual ~CComHuman() {}
    virtual void on_update(CPadInput *pad);

private:
    int m_padNo; /* 0x44 */
};

/* runs to the corner with the fewest players and jumps over the beams. Size 0x70 */
class CComPlayer : public CCom {
public:
    typedef void (CComPlayer::*ProcFunc)(CPadInput *pad);

    CComPlayer(CPlayer *player, int level);
    virtual ~CComPlayer();
    virtual void on_start();
    virtual void on_update(CPadInput *pad);
    void procMove(CPadInput *pad);

private:
    bool isJump();
    Vec findGoal();
    void setProc(ProcFunc proc) { m_proc = proc; }

    Vec m_goal;           /* 0x44 */
    int m_area;           /* 0x50 the quarter of the field it is in */
    int m_goalArea;       /* 0x54 */
    unsigned int m_frame; /* 0x58 */
    float m_time;         /* 0x5C seconds */
    int m_level;          /* 0x60 */
    ProcFunc m_proc;      /* 0x64 */
};

/* moves the light. Size 0x20 */
class CLightCom {
public:
    CLightCom(CLight *light) : m_light(light) {}
    virtual ~CLightCom();
    virtual void on_update(CPadInput *pad) = 0; /* 0x0C */
    void update();

    CPadInput m_pad; /* 0x04 */
    int m_18;        /* 0x18 not read or written */
    CLight *m_light; /* 0x1C */
};

/* the left stick moves it in x, the right one in y. Size 0x20 */
class CLightHuman : public CLightCom {
public:
    CLightHuman(CLight *light);
    virtual ~CLightHuman() {}
    virtual void on_update(CPadInput *pad);
};

/* follows one player after another. Size 0x50 */
class CLightPlayer : public CLightCom {
public:
    typedef void (CLightPlayer::*ProcFunc)(CPadInput *pad);

    CLightPlayer(CLight *light, int level);
    virtual ~CLightPlayer();
    virtual void on_update(CPadInput *pad);
    void procSelect(CPadInput *pad);
    void procFollow(CPadInput *pad);

private:
    void selectTarget();
    Vec getTargetPos();
    void setProc(ProcFunc proc) { m_proc = proc; }

    float m_time;    /* 0x20 seconds on this target */
    float m_wait;    /* 0x24 until the next one */
    int m_target;    /* 0x28 */
    int m_level;     /* 0x2C */
    int m_count;     /* 0x30 of targets so far */
    float m_speed;   /* 0x34 */
    Vec m_stick;     /* 0x38 x, y and length */
    ProcFunc m_proc; /* 0x44 */
};

} // namespace m628

#endif
