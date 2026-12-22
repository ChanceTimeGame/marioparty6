/* lighthouse.h -- m639::CLighthouse (lighthouse.cpp): a team's lighthouse, which opens with the charge of its team.
 * Size 0x58 */
#ifndef M639DLL_LIGHTHOUSE_H
#define M639DLL_LIGHTHOUSE_H

#include "REL/m639DLL/game_object.h"
#include "REL/m639DLL/lerp.h"
#include "REL/m639DLL/model.h"
#include <vector>

namespace m639 {

class CLighthouse : public CGameObj, public CModel {
public:
    typedef void (CLighthouse::*ProcFunc)();

    enum { NUMBEROF_LAMP = 5 };

    static void StartAll();
    static bool IsReadyAll(); /* true when all are shut */

    CLighthouse(unsigned int dataNum, int team);
    virtual ~CLighthouse();
    virtual void on_update();
    void procIdle();
    void procStart();
    void procPlay();
    void procFinish();
    void updateLight();
    bool isReady();
    void start();
    void setProc(ProcFunc proc) { m_proc = proc; }

    ProcFunc m_proc;                     /* 0x14 */
    int m_team;                          /* 0x20 */
    float m_maxTime;                     /* 0x24 of the model's motion */
    CLerp<float> m_rate;                 /* 0x28 of the motion's time, 0 to 1 */
    float m_angle;                       /* 0x3C of the light, in degrees */
    float *m_scale;                      /* 0x40 the width of the lens */
    HSF_TRANSFORM *m_light;              /* 0x44 */
    std::vector<HSF_TRANSFORM *> m_lamp; /* 0x48 the lamps on the way to it */
    float m_time;                        /* 0x54 of the lamps' flicker */
};

} // namespace m639

#endif
