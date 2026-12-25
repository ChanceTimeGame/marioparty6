/* game_event.cpp */
#include "REL/m677DLL/game_event.h"
#include "REL/m677DLL/camera_obj.h"
#include "REL/m677DLL/rope_select.h"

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
    CRopeSelect *select = CRopeSelect::self;
    if (select) {
        return CRopeSelect::Update();
    }
    CGameEvent *event = CGameEvent::self;
    if (!event) {
        return true;
    }
    return CGameEvent::getInstance()->isEnd();
}

void CGameEvent::Close()
{
    CGameEvent *event = CGameEvent::self;
    if (event) {
        CGameEvent::getInstance()->close();
    }
}

bool CGameEvent::CheckCloseEnd()
{
    CGameEvent *event = CGameEvent::self;
    if (!event) {
        return true;
    }
    return CGameEvent::getInstance()->isCloseEnd();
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
