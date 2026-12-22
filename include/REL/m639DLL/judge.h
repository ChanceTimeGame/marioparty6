/* judge.h -- m639::CJudge (judge.cpp): the team that has won. Size 0x8 */
#ifndef M639DLL_JUDGE_H
#define M639DLL_JUDGE_H

#include "REL/m639DLL/singleton.h"

namespace m639 {

class CJudge : public CSingleton<CJudge> {
public:
    CJudge();
    ~CJudge();
    int getWinner(); /* -1 for a draw; the first call decides */

    bool m_doneF;  /* 0x0 */
    int m_winner;  /* 0x4 */
};

} // namespace m639

#endif
