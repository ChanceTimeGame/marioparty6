/* vec.cpp -- IsZero, which the whole game shares */
#include "REL/m673DLL/util.h"

bool IsZero(const Vec &v)
{
    return 0.0f == v.x && 0.0f == v.y && 0.0f == v.z;
}
