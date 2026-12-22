#include "REL/m624DLL/param.h"
#include "REL/m624DLL/frame.h"
#include "REL/m624DLL/player.h"
#include "REL/m624DLL/angle.h"
#include "REL/m624DLL/assert.h"
#include "REL/m624DLL/sound3d.h"

namespace m624 {

TLinkList<CPlayerBase> CPlayerBase::list;
int CPlayerBase::s_winnerNum;

static inline Vec MakeVec(float x, float y, float z)
{
    Vec v = { x, y, z };
    return v;
}

void CPlayerBase::CreateAll()
{
    static Vec s_pos[] = { { METER(-8.6), METER(5.25), METER(-12.5) }, { METER(-7.2), METER(5.25), METER(-12.5) } };
    int table[2];
    const Vec *pos = s_pos;
    GetPlayerTable(table);
    for (int i = 0; i < 2; i++) {
        new CPlayerRunner(table[i], pos++);
    }
    CharEffectLayerSet(4);
    s_winnerNum = 0;
}

void CPlayerBase::UpdateAll()
{
    TLinkList<CPlayerBase>::exec(&list, Update);
    CPlayerBase *player = list.begin();
    if (player != list.end()) {
        player->unlink();
        player->insertBack(&list);
    }
}

void CPlayerBase::ShockAll()
{
    TLinkList<CPlayerBase>::exec(&list, Shock);
}

void CPlayerBase::ReadyAll()
{
    CPlayerBase *player = list.begin();
    CLinkNode *end = list.end();
    while (player != end) {
        player->setProc(&CPlayerBase::ready);
        player = player->next();
    }
}

void CPlayerBase::GoAll()
{
    CPlayerBase *player = list.begin();
    CLinkNode *end = list.end();
    while (player != end) {
        player->setProc(&CPlayerBase::go);
        player = player->next();
    }
    PlaySe(13);
}

void CPlayerBase::FinishAll()
{
    CPlayerBase *player = list.begin();
    CLinkNode *end = list.end();
    while (player != end) {
        player->finish();
        player = player->next();
    }
}

void CPlayerBase::ResultAll()
{
    CPlayerBase *player = list.begin();
    CLinkNode *end = list.end();
    while (player != end) {
        player->result();
        player = player->next();
    }
}

void CPlayerBase::Close()
{
    while (!list.isEmpty()) {
        delete list.last();
    }
}

int CPlayerBase::GetWinnerNum()
{
    return s_winnerNum;
}

CPlayerBase *CPlayerBase::Find(int no)
{
    CPlayerBase *player = list.begin();
    CLinkNode *end = list.end();
    while (player != end) {
        if (player->m_playerNo == no) {
            return player;
        }
        player = player->next();
    }
    return NULL;
}

CPlayerBase *CPlayerBase::FindOther()
{
    CPlayerBase *player = list.begin();
    CLinkNode *end = list.end();
    while (player != end) {
        if (player->getGroup() >= 2) {
            return player;
        }
        player = player->next();
    }
    return NULL;
}

CPlayerBase::CPlayerBase(int no)
    : m_proc(&CPlayerBase::main), m_playerNo(no), m_charNo(GwPlayerConf[no].charNo), m_group(GwPlayerConf[no].grpNo),
      m_padNo((GwPlayerConf[no].type != 0) ? -1 : GwPlayerConf[no].padNo), m_comDif(GwPlayerConf[no].comDif),
      m_vibrateWait(0), m_frame(0), m_motion(-1)
{
    insertBack(&list);
}

CPlayerBase::~CPlayerBase() {}

void CPlayerBase::Update(CPlayerBase *player)
{
    player->updateInput();
    (player->*player->m_proc)();
    player->draw();
    bool done = false; /* not used */
    if (player->m_vibrateWait > 0 && --player->m_vibrateWait == 0) {
        done = true;
    }
    player->m_frame++;
}

void CPlayerBase::updateInput() {}

void CPlayerBase::Shock(CPlayerBase *player)
{
    player->shock();
}

void CPlayerBase::shock() {}

void CPlayerBase::addMotion(unsigned int dataNum)
{
    m_motion_id.push_back(CharMotionCreate(m_charNo, dataNum));
}

void CPlayerBase::setMotion(unsigned int motion, float start, float end, bool loop)
{
#line 224
    assert(motion < m_motion_id.size());
    if (m_motion != (int)motion || isMotionEnd()) {
        CharModelAttrSet(m_charNo, HU3D_MOTATTR_PAUSE);
        CharMotionShiftSet(m_charNo, m_motion_id.at(motion), start, end, loop ? HU3D_MOTATTR_LOOP : 0);
        m_motion = motion;
    }
}

void CPlayerBase::setMotion(unsigned int motion, bool loop)
{
    setMotion(motion, 0.0f, 16.0f, loop);
}

bool CPlayerBase::isShiftEnd()
{
    return CharMotionShiftIDGet(m_charNo) < 0;
}

bool CPlayerBase::isMotionEnd()
{
    return CharMotionEndCheck(m_charNo);
}

void CPlayerBase::setMotionSpeed(float speed)
{
    CharMotionSpeedSet(m_charNo, speed);
}

float CPlayerBase::getMotionTime()
{
    if (CharMotionShiftIDGet(m_charNo) >= 0) {
        return CharMotionShiftTimeGet(m_charNo) - 1.0f;
    }
    return CharMotionTimeGet(m_charNo);
}

void CPlayerBase::setVisible(bool visible)
{
    if (visible) {
        CharModelAttrReset(m_charNo, HU3D_ATTR_DISPOFF);
    } else {
        CharModelAttrSet(m_charNo, HU3D_ATTR_DISPOFF);
    }
    CharModelVoiceFlagSet(m_charNo, visible);
}

void CPlayerBase::vibrate(int type)
{
    switch (type) {
        case 0:
            if (m_vibrateWait <= 0) {
                omVibrate(m_playerNo, SecToFrame(1), 20, 0);
                int wait = SecToFrame(0.6);
                m_vibrateWait = wait;
            }
            break;
        case 1:
            omVibrate(m_playerNo, SecToFrame(0.4), 20, 0);
            break;
        case 2:
            omVibrate(m_playerNo, 20, 7, 3);
            break;
    }
}

} // namespace m624
