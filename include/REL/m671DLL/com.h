/* com.h -- who moves a player (com.cpp): CComHuman reads the pad, CComPlayer is the computer. */
#ifndef M671DLL_COM_H
#define M671DLL_COM_H

#include "REL/m671DLL/com_pad.h"

namespace m671 {

class CPlayer;

/* what a player reads. Size 0x14 */
struct CPadInput {
    float x;     /* 0x00 */
    float y;     /* 0x04 */
    float len;   /* 0x08 of the stick */
    int btnDown; /* 0x0C */
    int btn;     /* 0x10 */
};

/* Size 0x44 */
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

/* walks away from the balls, the other players and the wall. Size 0x78 */
class CComPlayer : public CCom {
public:
    typedef void (CComPlayer::*ProcFunc)(CPadInput *pad);

    CComPlayer(CPlayer *player, int level);
    virtual ~CComPlayer();
    virtual void on_update(CPadInput *pad);
    void procMove(CPadInput *pad);

private:
    Vec calcDir();
    Vec calcAvoidDir(const Vec *pos, const Vec *wallDir, float dist, int ballNo);
    float getBallRange(int level);
    float getAvoidRange(int level);
    float getWallRange(int level);
    float getPlayerRange(int level);
    float getStopTime(int level);

    void setProc(ProcFunc proc) { m_proc = proc; }

    int m_level;         /* 0x44 */
    float m_ballRange;   /* 0x48 a ball within it counts */
    float m_avoidRange;  /* 0x4C from the way of a ball that rolls at full speed */
    float m_wallRange;   /* 0x50 */
    float m_playerRange; /* 0x54 */
    float m_stopTime;    /* 0x58 seconds */
    Vec m_dir;           /* 0x5C */
    float m_speed;       /* 0x68 */
    ProcFunc m_proc;     /* 0x6C */
};

} // namespace m671

#endif
