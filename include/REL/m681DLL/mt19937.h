/* mt19937.h -- CMT19937 (mt19937.cpp): the Mersenne Twister MT19937. Size 0x9C4. */
#ifndef M681DLL_MT19937_H
#define M681DLL_MT19937_H

#include "REL/m681DLL/game.h"

class CMT19937 {
public:
    enum { N = 624 };

    CMT19937() { setSeed(5489); }
    void setSeed(int seed);
    void setSeedArray(u32 *key, u32 len);
    u32 random();
    s32 irandom();     /* random() >> 1 */
    float nrandom();   /* [0,1) */
    float nrandom2();
    float nrandomMid();
    double frandom();  /* [0,1), 53 bits */
    float randomMantissa();

    u32 mt[N]; /* 0x000 */
    u32 mti;   /* 0x9C0 */
};

#endif
