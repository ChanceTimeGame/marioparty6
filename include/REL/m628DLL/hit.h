/* hit.h -- hit.cpp: which shapes of hit_obj.h touch each other. */
#ifndef M628DLL_HIT_H
#define M628DLL_HIT_H

#include "REL/m628DLL/hit_obj.h"

namespace m628 {

bool HitCheck(const CHitSphere *a, const CHitSphere *b);
bool HitCheck(const CHitSphere *sphere, const CHitCylinder *beam);
void HitCheckAll(); /* once a frame */

} // namespace m628

#endif
