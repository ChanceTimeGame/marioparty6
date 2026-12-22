#include "REL/m652DLL/carrier.h"
#include "REL/m652DLL/m652.h"
#include "REL/m652DLL/player.h"

namespace m652 {

static Vec s_goal[2] = {
    { MeterToCm(0.0), MeterToCm(10.05), MeterToCm(-0.4) },
    { MeterToCm(0.0), MeterToCm(9.62), MeterToCm(-28.4) },
};

CCarrier::CCarrier(CPlayer *player, int no)
    : CGameObj(2), CModel(0x6F000AU), m_proc(&CCarrier::procIdle), m_player(player), m_item(0x6F000BU), m_point(no + 2),
      m_wait(0)
{
    setCamera(1 << no);
    setLayer(2);
    setShadow();
    setAttr(HU3D_MOTATTR_LOOP);
    setAttr(HU3D_ATTR_DISPOFF);
    setRotY(0.0f);
    setHook("itemhook_I", m_item.id());
    SetVec(&m_pos, 0.0f, 0.0f, 0.0f);
    m_point.setPos(m_pos);
    m_point.setW(MeterToCm(0.75f));
    m_point.disable();
    listen(no + 2);
}

CCarrier::~CCarrier() {}

void CCarrier::on_update()
{
    (this->*m_proc)();
    setPos(&m_pos);
    m_point.setPos(m_pos);
    m_point.y += m_point.getW();
}

void CCarrier::on_event(const CEvent *event)
{
    if (event->type == 0 && !m_player->m_finishF) {
        const Vec &pos = m_player->m_pos;
        float z = s_goal[1].z + MeterToCm(3.0f); /* not used */
        m_pos = m_start = pos;
        m_goal = s_goal[m_player->m_laneF ? 1 : 0];
        resetAttr(HU3D_ATTR_DISPOFF);
        m_player->startCarry();
        carryPlayer();
        m_point.enable();
        setProc(&CCarrier::procCarry);
    }
}

void CCarrier::procIdle() {}

void CCarrier::procCarry()
{
    Vec top = { 0.0f, 0.0f, 0.0f };
    top.x = MeterToCm(m_start.x < 0.0f ? -8 : 8);
    top.z = (m_start.z + m_goal.z) / 2.0f;
    float speed = SpeedToFrame(800);
    float oldY = m_pos.y; /* not used */
    float y = m_pos.y + speed;
    const float t = y < top.y ? (y - m_start.y) / (top.y - m_start.y) : (y - top.y) / (m_goal.y - top.y);
    float rate = y < top.y ? sqrt(t) : Square(Square(Square(t)));
    Vec next;
    if (y < top.y) {
        SetVec(&next, Lerp(m_start.x, top.x, rate), y, Lerp(m_start.z, top.z, rate));
    } else {
        SetVec(&next, Lerp(top.x, m_goal.x, rate), y, Lerp(top.z, m_goal.z, rate));
    }
    PSVECSubtract(&next, &m_pos, &next);
    Scale(Normalize(next), speed);
    PSVECAdd(&next, &m_pos, &m_pos);
    if (m_pos.y > 0.0f) {
        setShadow();
        m_point.enable();
    } else {
        resetShadow();
        m_point.disable();
    }
    bool end = m_pos.y >= m_goal.y;
    if (end) {
        m_pos = m_goal;
        m_wait.set(SecToFrame(1.5));
    }
    carryPlayer();
    if (end) {
        m_player->endCarry();
        setProc(&CCarrier::procWait);
    }
}

void CCarrier::procWait()
{
    if (m_wait.update()) {
        setProc(&CCarrier::procLeave);
    }
}

void CCarrier::procLeave()
{
    if ((m_pos.y += SpeedToFrame(600)) > 2000.0f) {
        m_point.disable();
        setAttr(HU3D_ATTR_DISPOFF);
        setProc(&CCarrier::procIdle);
    }
}

void CCarrier::carryPlayer()
{
    Vec pos;

    setPos(&m_pos);
    getObjPos("itemhook_I", &pos);
    m_player->setHookPos(&pos);
}

} // namespace m652
