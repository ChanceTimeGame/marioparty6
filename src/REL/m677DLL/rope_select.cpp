/* rope_select.cpp -- the course of the choice. The file name is ours: retail has no Id string here. */
#include "REL/m677DLL/rope_select.h"
#include "REL/m677DLL/player.h"
#include "REL/m677DLL/rope.h"
#include "REL/m677DLL/sound3d.h"
#include "REL/m677DLL/util.h"

namespace m677 {

CRopeSelect::CRopeSelect() : m_proc(&CRopeSelect::procStart), m_timer(0)
{
    init();
}

CRopeSelect::~CRopeSelect()
{
}

void CRopeSelect::init()
{
}

bool CRopeSelect::Update()
{
    return getInstancePtr()->updateSelf();
}

bool CRopeSelect::update()
{
    if (!m_proc) {
        return true;
    }
    (this->*m_proc)();
    return false;
}

void CRopeSelect::procStart()
{
    CPlayer &player = *CPlayer::getInstance();

    player.startSelect();
    setProc(&CRopeSelect::procSelect);
}

/* the player walks to the rope */
void CRopeSelect::procSelect()
{
    CPlayer &player = *CPlayer::getInstance();

    if (player.isIdle()) {
        player.setAngle(180.0f, false);
        player.shift(0x8E004B, 16.0f, 0.0f, HU3D_MOTATTR_LOOP);
        player.startPull();
        m_timer.set(SecToFrame(0.5));
        setProc(&CRopeSelect::procPull);
    }
}

/* the other ropes go up */
void CRopeSelect::procPull()
{
    if (m_timer.update()) {
        CPlayer &player = *CPlayer::getInstance();
        int no = player.getRope();

        for (int i = 0; i < CRope::NUMBEROF_ROPE; i++) {
            if (i != no) {
                CRope::Get(i)->rise();
            }
        }
        player.shift(0x8E004C, 16.0f, 0.0f, 0);
        PlaySe(0x8BF);
        m_timer.set(SecToFrame(1));
        setProc(&CRopeSelect::procRise);
    }
}

void CRopeSelect::procRise()
{
    CPlayer &player = *CPlayer::getInstance();

    if (!m_timer.update() || !player.isEnd()) {
        return;
    }
    player.m_pullF = false;
    CRope::Get(player.getRope())->rise();
    player.shift(0x930000, 16.0f, 0.0f, HU3D_MOTATTR_LOOP);
    m_timer.set(SecToFrame(0.8));
    setProc(&CRopeSelect::procClear);
}

void CRopeSelect::procClear()
{
    if (m_timer.update()) {
        CRope::Clear();
        setProc(0);
    }
}

} // namespace m677
