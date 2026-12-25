/* ev_bubble.cpp -- event 10. The file name is ours: retail has no Id string here. */
#include "REL/m677DLL/bubble.h"
#include "REL/m677DLL/ev_bubble.h"
#include "REL/m677DLL/player.h"
#include "REL/m677DLL/util.h"

namespace m677 {

#define RAD_TO_DEG(rad) (180.0 * ((rad) / M_PI))

static const int s_bubbleNum = 6;

static const unsigned int s_motion[] = { 0x930018, 0x930040, 0x930050, 0x93007D };

CEvBubble::CEvBubble() : m_proc(&CEvBubble::procStart), m_model(0), m_timer(0)
{
}

CEvBubble::~CEvBubble()
{
}

void CEvBubble::init()
{
    CPlayer &player = *CPlayer::getInstance();

    player.add(s_motion, 4);
    m_model.reset(new CModel(0x88001Eu));
    m_model->setAttr(HU3D_ATTR_DISPOFF);
}

bool CEvBubble::isEnd()
{
    if (m_proc) {
        (this->*m_proc)();
    }
    return bool(!m_proc);
}

/* the drops in a circle round the player, each higher than the last; only the first burns the player */
void CEvBubble::procStart()
{
    CPlayer &player = *CPlayer::getInstance();
    const Vec &playerPos = player.getPos();

    for (int i = 0; i < s_bubbleNum; i++) {
        float angle = M_PI * (2.0f * ((float)i / s_bubbleNum));
        Vec pos;
        SetVec(&pos, MeterToCm(sin(angle)), MeterToCm(i * 4 + 7), MeterToCm(cos(angle)));
        PSVECAdd(&playerPos, &pos, &pos);
        new CBubble(*m_model, pos, RAD_TO_DEG(angle), i == 0);
    }
    Vec camera;
    Vec dummy;
    Hu3DCameraPosGet(1, &camera, &dummy, &dummy);
    player.setAngle(RAD_TO_DEG(atan2(camera.x - playerPos.x, camera.z - playerPos.z)), false);
    player.shift(0x930018, 8.0f, 0.0f, 0);
    setProc(&CEvBubble::procRun);
}

void CEvBubble::procRun()
{
    CPlayer &player = *CPlayer::getInstance();

    if (player.isEnd()) {
        player.setVoice(false);
        player.shift(0x930040, 16.0f, 0.0f, HU3D_MOTATTR_LOOP);
        player.setMotSpeed(2.5f);
        setProc(&CEvBubble::procBurn);
    }
}

/* the first drop is gone: it hit the player */
void CEvBubble::procBurn()
{
    if (CBubble::GetNum() < s_bubbleNum) {
        CPlayer &player = *CPlayer::getInstance();

        player.shift(0x930000, 16.0f, 0.0f, 0x40000201);
        player.setOverlay(static_cast<CModel *>(&player)->id(), 0x93007D);
        m_timer.set(SecToFrame(2));
        setProc(&CEvBubble::procWait);
    }
}

void CEvBubble::procWait()
{
    if (CBubble::GetNum() <= 0 && m_timer.update()) {
        setProc(0);
    }
}

} // namespace m677
