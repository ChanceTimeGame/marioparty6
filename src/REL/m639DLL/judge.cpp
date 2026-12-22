/* judge.cpp -- the file name is ours: retail has no Id string here. */
#include "REL/m639DLL/judge.h"
#include "REL/m639DLL/charger.h"
#include "REL/m639DLL/random.h"

namespace m639 {

CJudge::CJudge() : m_doneF(false), m_winner(-1) {}

CJudge::~CJudge() {}

int CJudge::getWinner()
{
    if (m_doneF) {
        return m_winner;
    }
    bool full0 = CCharger::getInstance()->isTeamFull(0);
    bool full1 = CCharger::getInstance()->isTeamFull(1);
    u8 full = (full0 ? 1 : 0) | (full1 ? 2 : 0);
    switch (full) {
        case 0:
            m_winner = -1;
            break;
        case 1:
            m_winner = 0;
            break;
        case 2:
            m_winner = 1;
            break;
        case 3:
            m_winner = CRandom::irandom() & 1 ? 0 : 1;
            break;
    }
    m_doneF = true;
    return m_winner;
}

} // namespace m639
