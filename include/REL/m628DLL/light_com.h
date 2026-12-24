/* light_com.h -- com.cpp: m628::CLightCom, what steers the light; CLightHuman, a pad; CLightComPlayer, a computer player.
 * The names are guesses. */
#ifndef M628DLL_LIGHT_COM_H
#define M628DLL_LIGHT_COM_H

#include "REL/m628DLL/com_pad.h"
#include "REL/m628DLL/input.h"

namespace m628 {

class CLightPlayer;

/* moves the light. Size 0x20 */
class CLightCom {
public:
    CLightCom(CLightPlayer *player) : m_player(player) {}
    virtual ~CLightCom();
    virtual void on_update(CPadInput *pad) = 0; /* 0x0C */
    void update();

    CPadInput m_pad; /* 0x04 */
    int m_18;        /* 0x18 not read or written */
    CLightPlayer *m_player; /* 0x1C */
};

/* the left stick moves it in x, the right one in y. Size 0x24 */
class CLightHuman : public CLightCom {
public:
    CLightHuman(CLightPlayer *player);
    virtual ~CLightHuman() {}
    virtual void on_update(CPadInput *pad);

private:
    int m_20; /* 0x20 never used */
};

/* follows one player after another. Size 0x50 */
class CLightComPlayer : public CLightCom {
public:
    typedef void (CLightComPlayer::*ProcFunc)(CPadInput *pad);

    CLightComPlayer(CLightPlayer *player, int level);
    virtual ~CLightComPlayer();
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
