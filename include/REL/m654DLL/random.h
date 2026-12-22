/* random.h -- CRandom (random.cpp): the file-wide random source, one static CMT19937. */
#ifndef M654DLL_RANDOM_H
#define M654DLL_RANDOM_H

#include "REL/m654DLL/mt19937.h"

class CRandom {
public:
    static void setSeed(int seed);
    static s32 irandom();
    static s32 irandom(int max);
    static float randomMantissa();
    static float frandom(float max);
    static float frandom(float min, float max);

    static CMT19937 randInstance;
};

#endif
