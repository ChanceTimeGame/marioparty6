/* referee.h -- m639::CReferee: decides the winning team. */
#ifndef M639DLL_REFEREE_H
#define M639DLL_REFEREE_H

#include "REL/m639DLL/singleton.h"

namespace m639 {

class CReferee : public CSingleton<CReferee> {
public:
    int getWinner(); /* the team, -1 for none */
};

} // namespace m639

#endif
