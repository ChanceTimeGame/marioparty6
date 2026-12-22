/* wind.h -- m639::CWind: a gust from a fan. */
#ifndef M639DLL_WIND_H
#define M639DLL_WIND_H

#include "REL/m639DLL/game_object2.h"

namespace m639 {

/* Size 0x20 */
class CWind : public CHookObj {
public:
    CWind(const Vec *pos, const Vec *vel);

    int m_unk14[3];
};

} // namespace m639

#endif
