/* chara_motion.h -- provisional */
#ifndef M681DLL_CHARA_MOTION_H
#define M681DLL_CHARA_MOTION_H

#include "REL/m681DLL/game.h"
#include <vector>

struct CMotionEntry {
    CMotionEntry(int num, int id) : dataNum(num), motId(id) {}
    operator unsigned int() const { return motId; }

    unsigned int dataNum; /* 0x0 */
    HU3D_MOTIONID motId;  /* 0x4 */
};

class CCharaMotion {
public:
    CCharaMotion(int charNo);
    ~CCharaMotion(); /* kills the motions */
    void add(unsigned int dataNum);
    void add(const unsigned int *dataNum, int num);
    void set(unsigned int dataNum); /* does nothing while that motion is playing */
    void setAttr(unsigned int dataNum, u16 attr);
    void setTime(float time);
    float getTime();
    float getMaxTime();
    bool isEnd();
    bool isShiftEnd();
    void shift(unsigned int dataNum, float frame, float start, u32 attr);
    void setOverlay(HU3D_MODELID model, unsigned int dataNum);
    HU3D_MOTIONID getMotion(unsigned int dataNum);

    int m_charNo;                       /* 0x00 */
    std::vector<CMotionEntry> m_motion; /* 0x04 */
    unsigned int m_dataNum;             /* 0x10 the motion set last, -1 for none */
};

#endif
