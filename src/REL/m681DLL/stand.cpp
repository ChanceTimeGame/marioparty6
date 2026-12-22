/* stand.cpp -- the places of the players */
#include "REL/m681DLL/stand.h"
#include "REL/m681DLL/pan.h"
#include "REL/m681DLL/pose.h"
#include "REL/m681DLL/sound3d.h"
#include "REL/m681DLL/unit.h"

namespace m681 {

static const unsigned int s_modelNum[4] = { 0x8C0002, 0x8C0003, 0x8C0004, 0x8C0005 };
static const int s_motionNum[2] = { 0x8C0006, 0x8C0007 };
static char *s_name[4] = { "st01", "st02", "st03", "st04" };

/* one sound for all four */
static int s_turnSe = -1;
static bool s_rightF;

CStand::CStand(int no)
    : CGameObj(5), CModelMotion(s_modelNum[no]), m_no(no), m_name(s_name[no]), m_openSeCount(0), m_closeSeCount(0), m_hole(0),
      m_rotLerp(-180.0f, 0)
{
    m_rotY = &getObjPtr(m_name)->mesh.base.rot.y;
    setLayer(5);
    resetAttr(HU3D_MOTATTR_LOOP);
    setAttr(HU3D_MOTATTR_PAUSE);
    addMotion(s_motionNum, 2);
    calcMot();
    *m_rotY = m_rotLerp.get();
    Vec pos;
    getPos(&pos);
    pos.y = 0.0f;
    new CHole(pos, 95.0f);
    s_rightF = false;
    s_turnSe = -1;
    listen(no + 2);
    listen(0);
}

CStand::~CStand() {}

Vec *CStand::getPos(Vec *pos)
{
    return getObjPos(m_name, pos);
}

void CStand::on_update()
{
    if (m_rotLerp.isRunning()) {
        *m_rotY = m_rotLerp.update();
        if (!m_rotLerp.isRunning() && s_turnSe != -1) {
            StopSe(s_turnSe);
            s_turnSe = -1;
            PlaySe(0x921);
        }
    }
    if (s_rightF) {
        s_rightF = false;
        PlaySe(0x91F);
    }
    if (CountDown(m_openSeCount)) {
        HuAudFXPlayPan(0x91D, GetPan(m_no));
    }
    if (CountDown(m_closeSeCount)) {
        HuAudFXPlayPan(0x91E, GetPan(m_no));
    }
}

/* channel 0: the game; channel no + 2: the player's result */
void CStand::on_event(const CEvent *event)
{
    if (event->ch == 0) {
        if (event->type == EVENT_INTRO0) {
            m_rotLerp.set(0.0f, SecToFrame(1.2));
            if (s_turnSe == -1) {
                s_turnSe = PlaySe(0x920);
            }
        }
        return;
    }
    switch (event->type) {
        case 0:
            playRight();
            break;
        case 1:
            playWrong();
            break;
    }
}

void CStand::playRight()
{
    setMotion(0x8C0006);
    resetAttr(HU3D_MOTATTR_PAUSE);
    s_rightF = true;
}

void CStand::playWrong()
{
    setMotion(0x8C0007);
    resetAttr(HU3D_MOTATTR_PAUSE);
    m_openSeCount = 50;
    m_closeSeCount = 120;
}

} // namespace m681
