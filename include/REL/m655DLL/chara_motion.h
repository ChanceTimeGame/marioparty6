/* chara_motion.h -- CCharaMotion (chara_motion.cpp): a character's motions, created when they are first used and named by
 * their data number. Size 0x14. The names are guesses. */
#ifndef M655DLL_CHARA_MOTION_H
#define M655DLL_CHARA_MOTION_H

#include "REL/m655DLL/game.h"
#include <utility>
#include <vector>

/* a motion that is loaded: its data number and its id; size 8 */
typedef std::pair<unsigned int, HU3D_MOTIONID> CMotionEntry;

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
