/* game_event.h -- m677::CGameEvent (game_event.cpp): the base of the 17 events. Only one is alive. Size 4. */
#ifndef M677DLL_GAME_EVENT_H
#define M677DLL_GAME_EVENT_H

#include "REL/m677DLL/singleton.h"

namespace m677 {

class CGameEvent : public CSingleton<CGameEvent> {
public:
    CGameEvent();
    virtual ~CGameEvent();     /* 0x08 */
    virtual void init() {}     /* 0x0C */
    virtual bool isEnd() = 0;  /* 0x10 */
    virtual void close();      /* 0x14 */
    virtual bool isCloseEnd(); /* 0x18 */

    /* of the one that is alive */
    static bool CheckEnd();
    static void Close();
    static bool CheckCloseEnd();
};

} // namespace m677

#endif
