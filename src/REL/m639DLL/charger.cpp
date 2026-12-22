/* This file uses math.h itself: sqrtf's two static constants open its .rodata (see game.h). They stay apart from
 * sound3d.cpp's in retail, so sqrtf has C++ linkage here. */
#define M639DLL_MATH_H
#include <math.h>
#include "REL/m639DLL/charger.h"
#include "REL/m639DLL/param.h"

namespace m639 {

/* the charge of a full gauge */
#define CHARGE_MAX 800.0f

CCharger::CCharger() : CGameObj(3)
{
    for (int i = 0; i < NUMBEROF_PLAYER; i++) {
        listen(i + 1);
        m_charge[i] = 0.0f;
    }
}

CCharger::~CCharger() {}












float CCharger::getCharge(int id)
{
    assert((id >= 0) && (id < 4));
    return Min(1.0f, m_charge[id] / CHARGE_MAX);
}

float CCharger::getTeamCharge(int team)
{
    assert((team >= 0) && (team < 2));
    const float &charge0 = m_charge[team * 2];
    const float &charge1 = m_charge[team * 2 + 1];
    return Min(1.0f, (charge0 + charge1) / CHARGE_MAX);
}

bool CCharger::isTeamFull(int team)
{
    assert((team >= 0) && (team < 2));
    return getTeamCharge(team) >= 1.0f;
}

void CCharger::on_event(const CEvent *event)
{
    if (event->type != EVENT_CHARGE || event->data == NULL) {
        return;
    }
    int ch = event->ch - 1;
    assert((ch >= 0) && (ch < 4));
    m_charge[ch] += *(float *)event->data;
}

void CCharger::on_update() {}

} // namespace m639
