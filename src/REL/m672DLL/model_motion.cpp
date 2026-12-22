/* model_motion.cpp -- CModelMotion: the motions of a model by data number. The assert sits on line 94. */
#include "REL/m672DLL/model_motion.h"
#include "REL/m672DLL/assert.h"
#include <algorithm>
#include <functional>

CModelMotion::CModelMotion(unsigned int dataNum)
    : CModel(dataNum),
      m_dataNum(-1)
{
}

CModelMotion::~CModelMotion()
{
}

void CModelMotion::addMotion(int dataNum)
{
    void *data = HuDataSelHeapReadNum(dataNum, HU_MEMNUM_OVL, HEAP_MODEL);
    HU3D_MOTIONID motion = Hu3DJointMotion(id(), data);

    m_motion.push_back(std::make_pair(dataNum, static_cast<HU3D_MOTIONID>(motion)));
}

void CModelMotion::addMotion(const int *dataNum, int num)
{
    const int *end = dataNum + num;

    for (const int *p = dataNum; p != end; ++p) {
        addMotion(*p);
    }
}

void CModelMotion::setMotion(int dataNum)
{
    Hu3DMotionSet(id(), getMotion(dataNum));
    m_dataNum = dataNum;
}

void CModelMotion::shiftMotion(int dataNum, float end, float start, u32 attr)
{
    if (dataNum != m_dataNum || Hu3DMotionEndCheck(id())) {
        setAttr(HU3D_MOTATTR_PAUSE);
        Hu3DMotionShiftSet(id(), getMotion(dataNum), start, end, attr);
        m_dataNum = dataNum;
    }
}

void CModelMotion::setMotionOverlay(int dataNum)
{
    Hu3DMotionOverlaySet(*this, getMotion(dataNum));
}

void CModelMotion::setMotionAttr(int dataNum, u16 attr)
{
    Hu3DMotionAttrSet(getMotion(dataNum), attr);
}

bool CModelMotion::isShiftEnd() const
{
    return Hu3DMotionShiftIDGet(*this) < 0;
}

static bool IsMotion(const CModelMotion::Motion &motion, int dataNum)
{
    return motion.first == dataNum;
}

HU3D_MOTIONID CModelMotion::getMotion(int dataNum)
{
    std::vector<Motion>::iterator it = m_motion.begin();
    std::vector<Motion>::iterator end = m_motion.end();

    it = std::find_if(it, end, std::bind2nd(std::ptr_fun(IsMotion), dataNum));
#line 94
    assert(it != end &&"Requested motion is not registered.");
    if (it == end) {
        addMotion(dataNum);
        return m_motion.back().second;
    }
    return static_cast<HU3D_MOTIONID>(it->second);
}
