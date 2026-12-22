/* obstacle.h -- m624::CObstacleMan, as CMapMan uses it (provisional). Size 0x1C */
#ifndef M624DLL_OBSTACLE_H
#define M624DLL_OBSTACLE_H

#include "REL/m624DLL/object.h"
#include <vector>

namespace m624 {

class CObstacleMan : public CSingleton<CObstacleMan> {
public:
    CObstacleMan();
    ~CObstacleMan();
    void start();

    int m_num;                 /* 0x00 */
    std::vector<Vec> m_pos;    /* 0x04 */
    std::vector<u32> m_handle; /* 0x10 */
};

} // namespace m624

#endif
