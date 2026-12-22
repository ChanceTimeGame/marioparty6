/* model_motion.h -- CModelMotion (model_motion.cpp): a model and its motions, looked up by data number. */
#ifndef M671DLL_MODEL_MOTION_H
#define M671DLL_MODEL_MOTION_H

#include "REL/m671DLL/model.h"
#include <utility>
#include <vector>

/* size 0x14 */
class CModelMotion : public CModel {
public:
    typedef std::pair<int, HU3D_MOTIONID> Motion;

    CModelMotion(unsigned int dataNum);
    ~CModelMotion();
    void addMotion(int dataNum);
    void addMotion(const int *dataNum, int num);
    void setMotion(int dataNum);
    /* starts dataNum unless it is still playing */
    void shiftMotion(int dataNum, float end, float start, u32 attr);
    void setMotionOverlay(int dataNum);
    void setMotionAttr(int dataNum, u16 attr);
    bool isShiftEnd() const;

private:
    HU3D_MOTIONID getMotion(int dataNum);

    std::vector<Motion> m_motion; /* 0x04 */
    int m_dataNum;                /* 0x10 the motion set last, -1 at first */
};

#endif
