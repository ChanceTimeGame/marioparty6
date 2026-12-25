/* game_event.cpp */
#include "REL/m677DLL/game_event.h"
#include "REL/m677DLL/part1.h"

namespace m677 {

CGameEvent::CGameEvent()
{
    init();
}

CGameEvent::~CGameEvent()
{
}

bool CGameEvent::CheckEnd()
{
    if (CGoldTitle::getInstancePtr()) {
        return CGoldTitle::Update();
    }
    if (!CGameEvent::getInstancePtr()) {
        return true;
    }
    CGameEvent *event = CGameEvent::getInstance();
    return event->isEnd();
}

void CGameEvent::Close()
{
    if (CGameEvent::getInstancePtr()) {
        CGameEvent *event = CGameEvent::getInstance();
        event->close();
    }
}

bool CGameEvent::CheckCloseEnd()
{
    if (!CGameEvent::getInstancePtr()) {
        return true;
    }
    CGameEvent *event = CGameEvent::getInstance();
    return event->isCloseEnd();
}

/* the camera goes back to the host */
void CGameEvent::close()
{
    CCameraObj::getInstance()->move(2, 3.0f);
}

bool CGameEvent::isCloseEnd()
{
    return true;
}

} // namespace m677
