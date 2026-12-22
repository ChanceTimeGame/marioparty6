/* model_motion.h -- CModelMotion (model_motion.cpp): a model and its motions, looked up by data number. */
#ifndef M681DLL_MODEL_MOTION_H
#define M681DLL_MODEL_MOTION_H

#include "REL/m681DLL/model.h"
#include <utility>
#include <vector>

/* size 0x14 */
class CModelMotion : public CModel {
public:
    typedef std::pair<unsigned int, HU3D_MOTIONID> Motion;

    CModelMotion(unsigned int dataNum);
    ~CModelMotion();
    void addMotion(unsigned int dataNum);
    void addMotion(const unsigned int *dataNum, int num);
    void setMotion(unsigned int dataNum);
    /* starts dataNum unless it is still playing */
    void shiftMotion(unsigned int dataNum, float end, float start, u32 attr);
    void setMotionOverlay(unsigned int dataNum);
    void setMotionAttr(unsigned int dataNum, u16 attr);
    bool isShiftEnd();

private:
    HU3D_MOTIONID getMotion(unsigned int dataNum);

    std::vector<Motion> m_motion; /* 0x04 */
    int m_dataNum;                /* 0x10 the motion set last, -1 at first */
};

#endif
