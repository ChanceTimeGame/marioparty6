/* ev_stage_rotation.cpp -- event 2. The file name is ours: retail has no Id string here. */
#include "REL/m677DLL/ev_stage_rotation.h"
#include "REL/m677DLL/map.h"
#include "REL/m677DLL/player.h"
#include "REL/m677DLL/sound3d.h"
#include "REL/m677DLL/util.h"

namespace m677 {

/* the lids of the four places */
static char *s_lidName[4] = { "futa_a", "futa_b", "futa_c", "futa_d" };

inline float Fabsf(float x)
{
    return fabs(x);
}

CEvStageRotation::CEvStageRotation() : m_proc(&CEvStageRotation::procStart), m_rot(0.0f)
{
}

CEvStageRotation::~CEvStageRotation()
{
}

void CEvStageRotation::init()
{
    static const unsigned int s_motion[] = { 0x930019, 0x93001F, 0x930015 };

    CModelMotion &model = CMap::getInstance()->getModel();
    model.addMotion(0x880015);
    CPlayer &player = *CPlayer::getInstance();
    player.add(s_motion, 3);
}

bool CEvStageRotation::isEnd()
{
    if (m_proc) {
        (this->*m_proc)();
    }
    return bool(!m_proc);
}

void CEvStageRotation::procStart()
{
    CPlayer &player = *CPlayer::getInstance();

    player.shift(0x930019, 16.0f, 0.0f, 0);
    setProc(&CEvStageRotation::procLid);
}

/* the player's lid opens */
void CEvStageRotation::procLid()
{
    CPlayer &player = *CPlayer::getInstance();

    if (player.isEnd()) {
        player.shift(0x93001F, 8.0f, 0.0f, HU3D_MOTATTR_LOOP);
        int no = player.getRope();
        CModelMotion &model = CMap::getInstance()->getModel();
        model.setMotion(0x880015);
        for (int i = 0; i < 4; i++) {
            if (i != no) {
                model.setNoMot(s_lidName[i], HU3D_ATTR_MOT_SLOW);
            }
        }
        m_seNo = PlaySe(0x8C1);
        setProc(&CEvStageRotation::procTurn);
    }
}

void CEvStageRotation::procTurn()
{
    CPlayer &player = *CPlayer::getInstance();
    int no = player.getRope();
    CModelMotion &model = CMap::getInstance()->getModel();
    const float &rot = model.getObjPtr(s_lidName[no])->mesh.curr.rot.y;

    player.setAngle(180.0f + rot, true);
    float speed = Fabsf(rot - m_rot);
    float rate = Min(speed / 44.0f, 1.0f);
    s16 pitch = Lerp(0, 8191, rate);
    SetSePitch(m_seNo, pitch);
    m_rot = rot;
    if (model.isMotEnd()) {
        StopSe(m_seNo);
        player.shift(0x930015, 16.0f, 0.0f, HU3D_MOTATTR_LOOP);
        setProc(0);
    }
}

} // namespace m677
