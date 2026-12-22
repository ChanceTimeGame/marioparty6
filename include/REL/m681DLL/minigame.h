/* minigame.h -- CMinigameCore (minigame_core.cpp): the minigame's root object, created by ObjectSetup. It owns the
 * omObj that drives everything, the winner list, the start/finish/winner messages and the exit. Size 0x1C. */
#ifndef M681DLL_MINIGAME_H
#define M681DLL_MINIGAME_H

#include "REL/m681DLL/game.h"
#include "REL/m681DLL/singleton.h"

template <class T>
T SecToFrame(T sec)
{
    return 60 * sec;
}

/* every file that includes this header has its own copy */
static int s_startWait = SecToFrame(2);
static int s_winnerWait = SecToFrame(3.5);
static int s_finishWait = SecToFrame(3.5);

class CMinigameCore : public CSingleton<CMinigameCore> {
public:
    CMinigameCore();
    virtual ~CMinigameCore();             /* 0x08 */
    virtual void on_setup(HUPROCESS *om) = 0; /* 0x0C */
    virtual void on_update();             /* 0x10 */
    virtual void on_close() = 0;          /* 0x14 */

    void setup(int objMax, int prio);
    void actorSetup(int objMax, int prio);
    static void ObjUpdate(OMOBJ *obj);
    void update();
    static void MgExit(OMOBJ *obj);
    static void AddWinner(int player);
    static bool CheckWinner(int player);
    static void StartStartGameMes();
    static void StartFinishGameMes();
    static bool CheckGameMes();
    static void StartWinnerGameMes();
    static void StartRecordGameMes(unsigned int value);
    static void StartFadeIn();
    static void StartFadeOut();
    static void ExitReq();

    bool isWaitEnd() { return m_wait <= 0; }

    int m_winner[4]; /* 0x04 player number, -1 when empty */
    int m_gameMesId; /* 0x14 */
    int m_wait;      /* 0x18 frames */
};

#endif
