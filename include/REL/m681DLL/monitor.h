/* monitor.h -- m681::CMonitor (monitor.cpp): the screen that shows the pose and the time left. Size 0x64 */
#ifndef M681DLL_MONITOR_H
#define M681DLL_MONITOR_H

#include "REL/m681DLL/event.h"
#include "REL/m681DLL/game_object.h"
#include "REL/m681DLL/model_motion.h"
#include "REL/m681DLL/pose.h"
#include "REL/m681DLL/singleton.h"
#include <vector>

namespace m681 {

class CMonitor : public CSingleton<CMonitor>, public CGameObj, public CModelMotion, public CEventListener {
public:
    typedef void (CMonitor::*ProcFunc)();
    enum { NUMBEROF_ANIM = 3 };

    CMonitor();
    virtual ~CMonitor();
    void setPose(const CPose &pose, float sec);
    virtual void on_update();
    virtual void on_event(const CEvent *event);
    bool isTimeUp();
    void procIdle();
    void procCount();
    static void MatHook(HU3D_DRAW_OBJ *drawObj, HSF_MATERIAL *material);
    void setMaterial();
    void setPoseMaterial();
    void setCopyMaterial();
    void setProc(ProcFunc proc) { m_proc = proc; }

private:
    bool isPose() const { return m_pose.left != DIR_NONE && m_pose.right != DIR_NONE; }
    bool isCountEnd() const { return m_count == 0; }
    bool isPoseEnd() const { return isPose() && isCountEnd(); }
    /* the part of the time that has passed, 0 to 1 */
    double getClock() const { return m_maxCount <= 0 ? 0.0 : 1.0 - (float)m_count / m_maxCount; }
    /* the number on the screen, 4 to 1 */
    int getClockNo() const
    {
        float rate = (float)m_count / m_maxCount;
        return (1.0 - rate) * 1.0 + rate * 4.0;
    }

    ProcFunc m_proc;                  /* 0x28 */
    float max_frames;                 /* 0x34 the end of the overlay motion; the name is retail's */
    int m_width;                      /* 0x38 */
    int m_height;                     /* 0x3C */
    std::vector<ANIMDATA *> m_anim;   /* 0x40 */
    int m_count;                      /* 0x4C frames left */
    int m_maxCount;                   /* 0x50 */
    CPose m_pose;                     /* 0x54 */
    int m_frame;                      /* 0x5C */
    bool m_copyF;                     /* 0x60 shows the copy of the frame */
};

} // namespace m681

#endif
