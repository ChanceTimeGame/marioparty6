/* random.cpp -- CRandom: the minigame's random source. */
#include "REL/m681DLL/random.h"

static const char rcsid[] = "$Id: random.cpp,v 1.8.2.1 2004/06/04 03:56:51 shohyama Exp $";

CMT19937 CRandom::randInstance;

void CRandom::setSeed(int seed)
{
    randInstance.setSeed(seed);
}

s32 CRandom::irandom()
{
    return randInstance.irandom();
}

s32 CRandom::irandom(int max)
{
    return max == 0 ? 0 : randInstance.irandom() % max;
}

float CRandom::randomMantissa()
{
    return randInstance.randomMantissa();
}

float CRandom::frandom(float max)
{
    return max * randInstance.frandom();
}

float CRandom::frandom(float min, float max)
{
    return min + (max - min) * randInstance.nrandom();
}
