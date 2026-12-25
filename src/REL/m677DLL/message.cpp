/* message.cpp */
#include "REL/m677DLL/message.h"
#include "REL/m677DLL/m677.h"

namespace m677 {

static u8 s_disable; /* the players whose pads are not read */

void CMessage::SetPlayer(int no)
{
    s_disable = 0;
    if (GwPlayerConf[no].type == 0) {
        s8 padNo = GwPlayerConf[no].padNo;
        if (padNo >= 0 && padNo < 4) {
            s_disable = ~(1 << padNo) & 0xF;
        }
    }
}

CMessage::CMessage(unsigned int mess)
    : m_mess(1U, mess), m_rot(0.0f, 0)
{
    create();
}

CMessage::CMessage(const std::vector<unsigned int> &mess)
    : m_mess(mess), m_rot(0.0f, 0)
{
    create();
}

CMessage::~CMessage()
{
    HuWinExKill(m_winNo);
}

void CMessage::create()
{
    m_closeF = false;
    HuVec2f size;
    HuWinMesMaxSizeBetGet(&size, 0x460000, 0x460023);
    size.y = Max(88.0f, size.y);
    int y = 480.0f - size.y - 48.0f;
    m_winNo = HuWinExCreateFrame(-10000.0f, y, size.x, size.y, 13, 1);
    HuWinDisablePlayerSet(m_winNo, s_disable);
    setProc(&CMessage::procStart);
}

void CMessage::setMess(int mess)
{
    HuWinMesSet(m_winNo, mess);
}

int CMessage::getRest()
{
    return m_mess.size();
}

bool CMessage::update()
{
    if (m_proc) {
        (this->*m_proc)();
    }
    return m_proc != 0;
}

void CMessage::close()
{
    if (!m_closeF) {
        m_closeF = true;
        m_mess.clear();
        HuWinHomeClear(m_winNo);
        setProc(&CMessage::procClose);
    }
}

void CMessage::procStart()
{
    HUWIN *win = &winData[m_winNo];
    const HUSPRID &speaker = win->sprId[3];
    const HUSPRID &frame = win->sprId[0];
    const HUSPRID &frame2 = win->sprId[1];
    HuWinHomeClear(m_winNo);
    SetLerp(m_rot, 90.0f, 0.0f, 10);
    HuSpr3DRotSet(frame, 90.0f, 0.0f, 0.0f);
    if (win->animFrame[1]) {
        HuSpr3DRotSet(frame2, 90.0f, 0.0f, 0.0f);
    }
    if (speaker != -1) {
        HuSpr3DRotSet(speaker, 90.0f, 0.0f, 0.0f);
    }
    HuWinDispOn(m_winNo);
    setProc(&CMessage::procTurnIn);
}

/* the frame turns up */
void CMessage::procTurnIn()
{
    HUWIN *win = &winData[m_winNo];
    const HUSPRID &frame = win->sprId[0];
    const HUSPRID &frame2 = win->sprId[1];
    float rot = UpdateLerp(m_rot);
    HuSpr3DRotSet(frame, rot, 0.0f, 0.0f);
    if (win->animFrame[1]) {
        HuSpr3DRotSet(frame2, rot, 0.0f, 0.0f);
    }
    if (m_rot.isEnd()) {
        SetLerp(m_rot, 90.0f, 0.0f, 10);
        setProc(&CMessage::procSpeakerIn);
    }
}

/* then the picture of the speaker */
void CMessage::procSpeakerIn()
{
    HUWIN *win = &winData[m_winNo];
    const HUSPRID &speaker = win->sprId[3];
    if (speaker != -1) {
        float rot = UpdateLerp(m_rot);
        HuSpr3DRotSet(speaker, -3.0f * rot, 0.0f, 0.0f);
        float scale = 0.5 + 0.5 * (1.0 - sin(M_PI * rot / 180.0));
        HuSprScaleSet(win->grpId, 3, scale, scale);
        if (!m_rot.isEnd()) {
            return;
        }
    }
    setMess(m_mess.front());
    setProc(&CMessage::procMess);
}

void CMessage::procMess()
{
    bool busyF = HuWinStatGet(m_winNo) != 0;
    if (!busyF) {
        m_mess.erase(m_mess.begin());
        if (!m_mess.empty()) {
            setMess(m_mess.front());
        } else {
            close();
        }
    }
}

void CMessage::procClose()
{
    HUWIN *win = &winData[m_winNo];
    const HUSPRID &speaker = win->sprId[3];
    if (speaker != -1) {
        SetLerp(m_rot, 0.0f, 90.0f, 5);
        setProc(&CMessage::procSpeakerOut);
    } else {
        SetLerp(m_rot, 0.0f, 90.0f, 10);
        setProc(&CMessage::procTurnOut);
    }
}

void CMessage::procSpeakerOut()
{
    float rot = UpdateLerp(m_rot);
    float scale = 1.0 - sin(M_PI * rot / 180.0);
    HUWIN *win = &winData[m_winNo];
    HuSprScaleSet(win->grpId, 3, scale, scale);
    if (m_rot.isEnd()) {
        SetLerp(m_rot, 0.0f, 90.0f, 10);
        setProc(&CMessage::procTurnOut);
    }
}

void CMessage::procTurnOut()
{
    HUWIN *win = &winData[m_winNo];
    const HUSPRID &frame = win->sprId[0];
    const HUSPRID &frame2 = win->sprId[1];
    float rot = UpdateLerp(m_rot);
    HuSpr3DRotSet(frame, rot, 0.0f, 0.0f);
    if (win->animFrame[1]) {
        HuSpr3DRotSet(frame2, rot, 0.0f, 0.0f);
    }
    if (m_rot.isEnd()) {
        HuWinDispOff(m_winNo);
        setProc(0);
    }
}

} // namespace m677
