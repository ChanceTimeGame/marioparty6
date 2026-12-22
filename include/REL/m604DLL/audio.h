/* audio.h -- audio.cpp: a sound or a voice panned from its place on camera 0's screen. */
#ifndef M604DLL_AUDIO_H
#define M604DLL_AUDIO_H

#include "REL/m604DLL/game.h"

namespace m604 {

void GetScreenPos(const Vec &pos, s16 camBit, Vec *out);
int PlaySe(int seId, Vec pos);
void SetVoicePan(s16 charNo, Vec pos);

} // namespace m604

#endif
