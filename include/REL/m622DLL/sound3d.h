#ifndef M622DLL_SOUND3D_H
#define M622DLL_SOUND3D_H

#include "REL/m622DLL/game.h"

void SetSoundCamera(s16 camBit, int left, int right, float aspect);
int PlaySound3D(s16 camBit, int seNo, const Vec *pos);

#endif
