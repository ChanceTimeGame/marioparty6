#include "REL/m604DLL/gamemaster.h"
#include "REL/m604DLL/score.h"
#include "REL/m604DLL/stage.h"
#include "REL/m604DLL/efftex.h"
#include "REL/m604DLL/course.h"
#include "REL/m604DLL/camera_obj.h"
#include "REL/m604DLL/effect.h"
#include "REL/m604DLL/player.h"
#include "REL/m604DLL/random.h"

namespace m604 {

/* the lists of live players and items */
struct CObjSet {
    ASet<CPlayer> m_player; /* 0x0 */
    ASet<CItem> m_item;     /* 0x8 */
};

CGameMaster::CGameMaster() : CSubThread(0x8000), m_set(new CObjSet), m_timer(new CTimer(0)), m_best(0)
{
    m_mgTime = GWMgTimeGet();
    m_decaF = 0;
    m_frame = 0;
    m_timerF = false;
}

CGameMaster::~CGameMaster() {}

void CGameMaster::on_setup(HUPROCESS *om)
{
    CRandom::setSeed(OSGetTick());
    if (m_mgTime == 0) {
        m_decaF = _CheckFlag(FLAG_INST_DECA);
    }
    new CEffTex;
    new CCameraObj;
    for (int i = 0; i < 4; i++) {
        new CSky(i);
    }
    new CStage;
    new CScore;
    new CCourse;
    for (int i = 0; i < 4; i++) {
        if (m_mgTime == 0) {
            new CPlayerDay(i);
        } else {
            new CPlayerNight(i);
        }
    }
    m_winner = -1;
}

void CGameMaster::on_update()
{
    wakeupThread(0);
    CGameObject::UpdateAll();
    ASet<CPlayer> *players = ASet<CPlayer>::instance();
    players->exec(&CPlayer::update);
}

void CGameMaster::thread_exec(int param)
{
    CGameObject::SetObjExecMode(0);
    CMinigameCore::StartFadeIn();
    stopAll();
    while (!CGameObject::CheckObjExec()) {
        sleepThread(0);
    }
    for (int i = 0; i < 60.0f; i++) {
        sleepThread(0);
    }
    int bgm;
    if (m_mgTime == 0) {
        bgm = HuAudBGMPlay(0x49);
    } else {
        bgm = HuAudBGMPlay(0x48);
    }
    CGameObject::SetObjExecMode(1);
    CMinigameCore::StartStartGameMes();
    while (!CMinigameCore::CheckGameMes()) {
        sleepThread(0);
    }
    startAll();
    CGameObject::SetObjExecMode(2);
    m_timer->setParam(1800, 0, 0);
    if (m_mgTime == 0) {
        m_timer->setModeOn(1);
        m_timerF = true;
    }
    CScore *score = CScore::getInstance();
    score->dispOn();
    while (!checkEnd()) {
        sleepThread(0);
    }
    finishAll();
    HuAudSStreamFadeOut(bgm, 100);
    CGameObject::SetObjExecMode(3);
    if (m_timerF == true) {
        m_timer->stopTimer();
    }
    CMinigameCore::StartFinishGameMes();
    for (int i = 0; i < 120; i++) {
        sleepThread(0);
    }
    while (!isAllIdle()) {
        sleepThread(0);
    }
    if (m_decaF == 0) {
        CGameObject::SetObjExecMode(4);
        checkWinner();
        setResult();
        int jingle;
        if (m_winner != -1) {
            jingle = 0x43;
        } else {
            jingle = 0x45;
        }
        HuAudJinglePlay(jingle);
        CMinigameCore::StartWinnerGameMes();
        while (!CMinigameCore::CheckGameMes()) {
            sleepThread(0);
        }
    } else {
        setScore();
    }
    CMinigameCore::ExitReq();
    for (;;) {
        sleepThread(0);
    }
}

/* never called */
void CGameMaster::playLoseVoice()
{
    s16 charNo[4];
    ASet<CPlayer> *players = ASet<CPlayer>::instance();
    CPlayer *player = players->begin();
    CLinkNode *end = players->end();
    int i = 0;
    for (; player != end; player = player->next(), i++) {
        charNo[i] = player->getCharNo();
    }
    CharLoseVoicePlay(charNo[0], charNo[1], charNo[2], charNo[3]);
}

void CGameMaster::on_close()
{
    closeAll();
    CGameObject::Close();
}

/* day: the timer; night: the first player without points. The timer shows after 4:30 at night */
bool CGameMaster::checkEnd()
{
    if (m_timerF == true && m_timer->checkDone()) {
        return true;
    }
    if (m_mgTime == 1) {
        if (m_frame == 270 * 60) {
            m_timer->setModeOn(1);
            m_timerF = true;
        }
        m_frame++;
        ASet<CPlayer> *players = ASet<CPlayer>::instance();
        CPlayer *player = players->begin();
        CLinkNode *end = players->end();
        for (; player != end; player = player->next()) {
            if (player->getScore() == 0) {
                return true;
            }
        }
    }
    return false;
}

bool CGameMaster::isAllIdle()
{
    ASet<CPlayer> *players = ASet<CPlayer>::instance();
    CPlayer *player = players->begin();
    CLinkNode *end = players->end();
    for (; player != end; player = player->next()) {
        if (player->m_turn > 0) {
            return false;
        }
    }
    return true;
}

void CGameMaster::finishAll()
{
    ASet<CPlayer> *players = ASet<CPlayer>::instance();
    CPlayer *player = players->begin();
    CLinkNode *end = players->end();
    for (; player != end; player = player->next()) {
        player->finish();
    }
}

void CGameMaster::stopAll()
{
    ASet<CPlayer> *players = ASet<CPlayer>::instance();
    CPlayer *player = players->begin();
    CLinkNode *end = players->end();
    for (; player != end; player = player->next()) {
        player->stop();
    }
}

void CGameMaster::startAll()
{
    ASet<CPlayer> *players = ASet<CPlayer>::instance();
    CPlayer *player = players->begin();
    CLinkNode *end = players->end();
    for (; player != end; player = player->next()) {
        player->start();
    }
}

/* retail reads the link of a player it has just deleted */
void CGameMaster::closeAll()
{
    ASet<CPlayer> *players = ASet<CPlayer>::instance();
    CPlayer *player = players->begin();
    CLinkNode *end = players->end();
    while (player != end) {
        delete player;
        player = player->next();
    }
}

/* day: the most points win; night: the first to reach 0 */
void CGameMaster::checkWinner()
{
    ASet<CPlayer> *players = ASet<CPlayer>::instance();
    CPlayer *top = players->begin();
    CPlayer *player = players->begin();
    CLinkNode *end = players->end();
    int best = 0;
    if (m_mgTime == 1) {
        best = 200;
    }
    for (; player != end; player = player->next()) {
        int score = player->getScore();
        if (m_mgTime == 0) {
            if (score > best) {
                best = score;
            }
        } else if (score < best) {
            best = score;
        }
    }
    m_best = best;
    if (m_mgTime == 0) {
        if (m_best != 0) {
            m_winner = 255;
        }
    } else {
        bool draw = true;
        for (player = top; player != end; player = player->next()) {
            if (m_best != player->getScore()) {
                draw = false;
            }
        }
        if (draw == true) {
            m_winner = -1;
        } else if (m_best != 0) {
            m_winner = -1;
        } else {
            m_winner = 255;
        }
    }
}

/* the Decathlon's score */
void CGameMaster::setScore()
{
    ASet<CPlayer> *players = ASet<CPlayer>::instance();
    CPlayer *top = players->begin(); /* unused */
    CPlayer *player = players->begin();
    CLinkNode *end = players->end();
    int i = 0;
    for (; player != end; player = player->next(), i++) {
        int score = player->getScore(); /* unused */
        GWMgScoreSet(i, player->getScore());
    }
    m_winner = -1;
}

void CGameMaster::setResult()
{
    ASet<CPlayer> *players = ASet<CPlayer>::instance();
    CPlayer *player = players->begin();
    CLinkNode *end = players->end();
    for (; player != end; player = player->next()) {
        if (m_winner != -1) {
            int score = player->getScore();
            if (m_best == score) {
                player->setResult(true);
            } else {
                player->setResult(false);
            }
        } else {
            player->setResult(false);
        }
    }
}

} // namespace m604
