/* gamemaster.cpp -- the course of the game. The file name is ours: retail has no Id string here. */
#include "REL/m677DLL/minigame.h"
#include "REL/m677DLL/gamemaster.h"
#include "REL/m677DLL/game_event.h"
#include "REL/m677DLL/host.h"
#include "REL/m677DLL/m677.h"
#include "REL/m677DLL/message.h"
#include "REL/m677DLL/random.h"
#include "REL/m677DLL/sound3d.h"
#include "REL/m677DLL/camera_obj.h"
#include "REL/m677DLL/effect_man.h"
#include <vector>

namespace m677 {

CGameMaster::CGameMaster()
    : CSubThread(0x8000), m_work(new CWork)
{
    listen(0);
}

CGameMaster::~CGameMaster()
{
}

void CGameMaster::on_setup(HUPROCESS *om)
{
    HuWinInit(0);
    CRandom::setSeed(OSGetTick());
    CWorld &world = m_work->m_world;
    world.createCamera();
    world.createMap();
    world.createHost();
    world.createPlayer();
    world.createEffect();
    InitSndPan(0);
}

void CGameMaster::on_update()
{
    wakeupThread(0);
    CEventManager::Update();
    CGameObjMan::Update();
}

void CGameMaster::thread_exec(int param)
{
    createEvent();
    StartFadeIn();
    while (WipeCheckIn()) {
        sleepThread(0);
    }
    int bgm = HuAudBGMPlay(0x5A);
    opening();
    CCameraObj::getInstance()->move(1, 3.0f);
    while (!CCameraObj::getInstance()->isMoveEnd()) {
        sleepThread(0);
    }
    StartStartGameMes();
    SendEvent(0, 0, 0.0f);
    play();
    announce();
    while (!CGameEvent::CheckEnd()) {
        sleepThread(0);
    }
    CGameEvent::Close();
    CHost *host = CHost::getInstance();
    host->startEvent();
    SendEvent(0, 5, 0.0f);
    StartFinishGameMes();
    HuAudSStreamFadeOut(bgm, 100);
    while (!CCameraObj::getInstance()->isMoveEnd() || !CheckGameMes()) {
        sleepThread(0);
    }
    bgm = HuAudBGMPlay(0x5A);
    SendEvent(0, 6, 0.0f);
    ending();
    while (!CGameEvent::CheckCloseEnd()) {
        sleepThread(0);
    }
    HuAudSStreamFadeOut(bgm, 1000);
    ExitReq();
    for (;;) {
        sleepThread(-1);
    }
}

void CGameMaster::createEvent()
{
    int no = 0;
    int mess = 0;
    m_work->m_mess = m_work->m_world.createEvent(no - 1, mess);
}

/* the host greets the player */
void CGameMaster::opening()
{
    CHost *host = CHost::getInstance();
    host->startTalk(0x3CF);
    std::vector<unsigned int> list(2U, 0);
    list.clear();
    list.push_back(0x460000);
    list.push_back(0x460001);
    CMessage message(list);
    while (message.update()) {
        sleepThread(0);
    }
    host->startWait();
}

/* the player chooses a rope */
void CGameMaster::play()
{
    CHost *host = CHost::getInstance();
    m_work->m_world.createRope();
    SendEvent(0, 1, 0.5f);
    for (int i = 0; i < SecToFrame(3); i++) {
        sleepThread(0);
    }
    host->startTalk(0x3CF);
    {
        CMessage message(0x460002);
        while (message.update()) {
            sleepThread(0);
        }
    }
    host->startWait();
    SendEvent(0, 2, 0.0f);
    CTimer &timer = m_work->m_timer;
    timer.setParam(s_gameTime, 0, 0);
    timer.setModeOn(1);
    while (!CGameEvent::CheckEnd()) {
        if (m_work->m_timer.checkDone()) {
            SendEvent(0, 4, 0.0f);
        }
        sleepThread(0);
    }
}

void CGameMaster::announce()
{
    CHost *host = CHost::getInstance();
    host->startTalk(0x3D1);
    std::vector<unsigned int> list(2U, 0);
    list.clear();
    list.push_back(0x460003);
    list.push_back(0x460004);
    CMessage message(list);
    int num = list.size();
    while (message.update()) {
        int rest = message.getRest();
        if (num > 1 && rest <= 1) {
            host->startPoint();
        }
        num = rest;
        sleepThread(0);
    }
    for (int i = 0; i < SecToFrame(1); i++) {
        sleepThread(0);
    }
    host->startWait();
}

void CGameMaster::ending()
{
    CHost *host = CHost::getInstance();
    while (!host->isShiftEnd()) {
        sleepThread(0);
    }
    host->startResult();
    {
        CMessage message(m_work->m_mess);
        int count = 0;
        while (message.update()) {
            if (++count > SecToFrame(10)) {
                message.close();
            }
            sleepThread(0);
        }
    }
    host->startEnd();
    while (!host->isMotEnd()) {
        sleepThread(0);
    }
}

void CGameMaster::on_close()
{
}

void CGameMaster::on_event(const CEvent *event)
{
    switch (event->type) {
        case 1:
            PlaySe(0x8BC);
            break;
        case 4:
            m_work->m_timer.stopTimer();
            break;
    }
}

} // namespace m677
