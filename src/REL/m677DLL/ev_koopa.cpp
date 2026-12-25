/* ev_koopa.cpp -- event 16. The file name is ours: retail has no Id string here. */
#include "REL/m677DLL/ev_koopa.h"
#include "REL/m677DLL/camera_obj.h"
#include "REL/m677DLL/host.h"
#include "REL/m677DLL/m677.h"
#include "REL/m677DLL/player.h"
#include "REL/m677DLL/sound3d.h"

namespace m677 {

static const CCameraView s_view = { 271.93527f, 493.52408f, 177.50407f, -0.28636655f, 0.31021193f, 0.098580435f, 0.90113527f };

inline CEvKoopa::CFall::CFall() : vel(0.0f), goal(MeterToCm(-10.0f))
{
    CHost &host = *CHost::getInstance();

    host.getPos(&pos);
}

CEvKoopa::CEvKoopa() : m_proc(&CEvKoopa::procCamera), m_timer(0), m_fall(new CFall), m_spot(0)
{
}

CEvKoopa::~CEvKoopa()
{
}

void CEvKoopa::init()
{
}

bool CEvKoopa::isEnd()
{
    if (m_proc) {
        (this->*m_proc)();
    }
    if (!m_proc) {
        setProc(&CEvKoopa::procCloseStart);
        return true;
    }
    return false;
}

bool CEvKoopa::isCloseEnd()
{
    if (m_proc) {
        (this->*m_proc)();
    }
    return bool(!m_proc);
}

void CEvKoopa::procCamera()
{
    CCameraObj::getInstance()->move(s_view, 1.5f);
    setProc(&CEvKoopa::procSpot);
}

void CEvKoopa::procSpot()
{
    if (CCameraObj::getInstance()->isMoveEnd()) {
        CHost &host = *CHost::getInstance();
        Vec pos;

        host.getPos(&pos);
        m_spot.reset(new CSpot(&pos, 160.0f, 0.8f));
        m_timer.set(SecToFrame(1.8));
        CPlayer::getInstance()->rumble(CPlayerInfo::RUMBLE_HEAVY, 24);
        setProc(&CEvKoopa::procSurprise);
    }
}

void CEvKoopa::procSurprise()
{
    if (m_timer.update()) {
        CHost &host = *CHost::getInstance();

        host.shiftMotion(0x88000A, SecToFrame(0.14), 0.0f, 0);
        PlaySe(0x8D0);
        PlaySe(0x3CF);
        setProc(&CEvKoopa::procFall);
    }
}

void CEvKoopa::procFall()
{
    CFall *fall = m_fall.get();
    CHost &host = *CHost::getInstance();
    bool endF;

    if (fall->pos.y > fall->goal) {
        fall->pos.y += fall->vel;
        fall->vel -= s_gravity;
        host.setPos(&fall->pos);
        if (fall->pos.y < -100.0f) {
            host.resetShadow();
        }
        endF = false;
    } else {
        fall->pos.y = fall->goal;
        fall->vel = 0.0f;
        endF = host.isMotEnd();
    }
    if (endF) {
        setProc(0);
    }
}

void CEvKoopa::procCloseStart()
{
    PlaySe(0x8D0);
    setProc(&CEvKoopa::procCloseSpot);
}

void CEvKoopa::procCloseSpot()
{
    PlaySe(0x3CC);
    m_spot->setRadius(0.0f, 2.0f);
    m_timer.set(SecToFrame(2));
    setProc(&CEvKoopa::procCloseWait);
}

void CEvKoopa::procCloseWait()
{
    if (m_timer.update()) {
        setProc(0);
    }
}

void CEvKoopa::close()
{
}

} // namespace m677
