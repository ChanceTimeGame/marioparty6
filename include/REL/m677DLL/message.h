/* message.h -- m677::CMessage (message.cpp): the window of the host's messages, shown one after the other. Size 0x34. */
#ifndef M677DLL_MESSAGE_H
#define M677DLL_MESSAGE_H

#include "REL/m677DLL/game.h"
#include "REL/m677DLL/lerp.h"
#include <vector>

extern "C" {
#include "game/window.h"
}

namespace m677 {

class CMessage {
public:
    typedef void (CMessage::*ProcFunc)();

    static void SetPlayer(int no); /* the player whose pad closes the messages */

    CMessage(int mess);
    CMessage(const std::vector<int> &mess);
    ~CMessage();
    int getRest();
    bool update(); /* false when the window has gone */
    void close();

private:
    void create();
    void setMess(int mess);
    void procStart();
    void procTurnIn();
    void procSpeakerIn();
    void procMess();
    void procClose();
    void procSpeakerOut();
    void procTurnOut();

    bool isMessBusy() { return HuWinStatGet(m_winNo) != 0; }
    void setProc(ProcFunc proc) { m_proc = proc; }

    ProcFunc m_proc;         /* 0x00 */
    HUWINID m_winNo;         /* 0x0C */
    std::vector<int> m_mess; /* 0x10 the first one is showing */
    bool m_closeF;           /* 0x1C */
    CLerp<float> m_rot;      /* 0x20 */
};

} // namespace m677

#endif
