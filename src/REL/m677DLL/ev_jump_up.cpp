/* ev_jump_up.cpp -- event 5. The file name is ours: retail has no Id string here. */
#include "REL/m677DLL/camera_obj.h"
#include "REL/m677DLL/ev_jump_up.h"
#include "REL/m677DLL/m677.h"
#include "REL/m677DLL/map.h"
#include "REL/m677DLL/player.h"
#include "REL/m677DLL/sound3d.h"

namespace m677 {

static const unsigned int s_motion[] = { 0x930019, 0x93001F, 0x930015 };

/* the springs of the four places */
static char *s_springName[4] = { "spling_a", "spling_b", "spling_c", "spling_d" };

CEvJumpUp::CEvJumpUp() : m_proc(&CEvJumpUp::procStart), m_timer(0), m_model(new CModel(0x880019u)), m_seNo(-1)
{
    m_model->setLayer(4);
    m_model->setAttr(HU3D_ATTR_DISPOFF);
    m_model->setAttr(HU3D_MOTATTR_PAUSE);
}

CEvJumpUp::~CEvJumpUp()
{
}

void CEvJumpUp::init()
{
    CModelMotion &model = CMap::getInstance()->getModel();
    model.addMotion(0x880018);
    CPlayer &player = *CPlayer::getInstance();
    player.add(s_motion, 3);
}

bool CEvJumpUp::isEnd()
{
    if (m_proc) {
        (this->*m_proc)();
    }
    return bool(!m_proc);
}

void CEvJumpUp::procStart()
{
    CPlayer &player = *CPlayer::getInstance();
    int no = player.getRope();
    CModelMotion &model = CMap::getInstance()->getModel();

    model.setMotion(0x880018);
    for (int i = 0; i < 4; i++) {
        if (i != no) {
            model.setNoMot(s_springName[i], 0x200020);
        }
    }
    PlaySe(0x8C4);
    m_seNo = CharFXPlay(player.getCharNo(), 0x240);
    Vec vel = { 0.0f, 0.0f, 0.0f };
    vel.y = SpeedToFrame(2000);
    player.setVel(vel);
    player.rumble(1, 24);
    setProc(&CEvJumpUp::procFly);
}

void CEvJumpUp::procFly()
{
    CPlayer &player = *CPlayer::getInstance();
    Vec pos = player.getPos();

    if (!(pos.y < 1000.0f)) {
        player.setVisible(false);
        player.rumble(CPlayerInfo::RUMBLE_HEAVY, 24);
        CCameraObj::getInstance()->quake(0.1f, 0.5f);
        PlaySe(0x8D5);
        StopSe(m_seNo);
        pos.y = 0.0f;
        m_model->setPos(&pos);
        m_timer.set(SecToFrame(0.6));
        setProc(&CEvJumpUp::procWait);
    }
}

void CEvJumpUp::procWait()
{
    if (m_timer.update()) {
        m_model->resetAttr(HU3D_ATTR_DISPOFF);
        m_model->resetAttr(HU3D_MOTATTR_PAUSE);
        setProc(&CEvJumpUp::procEnd);
    }
}

void CEvJumpUp::procEnd()
{
    if (m_model->isMotEnd()) {
        setProc(0);
    }
}

} // namespace m677
