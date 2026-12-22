/* sound3d.h -- helpers (sound3d.cpp): pan and volume of a sound effect or a voice from its world position.
 * camBit is a bit mask of cameras; the lowest camera in it is used (camera 0 when it is empty). */
#ifndef M671DLL_SOUND3D_H
#define M671DLL_SOUND3D_H

#include "REL/m671DLL/game.h"

/* the pans of one camera: a sound at the screen's left edge gets min, at the right edge max */
struct CPanParam {
    int min;      /* 0x0 */
    int max;      /* 0x4 */
    float aspect; /* 0x8 */
};

/* the volume falls from max to min as the square of the distance, between near and far */
struct CVolParam {
    int min;    /* 0x0 */
    int max;    /* 0x4 */
    float far;  /* 0x8 */
    float near; /* 0xC */
};

HU3D_CAMERA *GetSndCamera(s16 camBit);
CPanParam *GetPanParam(s16 camBit);
float GetSndScreenPos(const Vec *pos, Vec *out, HU3D_CAMERA *camera, CPanParam *pan);
s16 CalcSndVol(float dist);
s16 CalcSndPan(const Vec *screenPos, CPanParam *pan);
int PlaySe(int seId);
void StopSe(int seNo);
void SetSndVolParam(int min, int max, float far, float near);
void SetSoundCamera(s16 camBit, int min, int max, float aspect);
void InitSndPan(int type);
s16 GetSndVol(s16 camBit, const Vec *pos);
s16 GetSndPan(s16 camBit, const Vec *pos);
void GetSndVolPan(s16 camBit, const Vec *pos, int *vol, int *pan);
int PlaySound3D(s16 camBit, int seId, const Vec *pos);
void PlaySeDelayPan(s16 camBit, int seId, const Vec *pos, u16 delay);
int PlaySeVolPan(s16 camBit, int seId, const Vec *pos);
s16 SetSePan(s16 camBit, int seNo, const Vec *pos);
void SetVoicePan(s16 camBit, s16 charNo, const Vec *pos);
bool SetSeVol(s16 camBit, int seNo, const Vec *pos);
void SetVoiceVol(s16 camBit, s16 charNo, const Vec *pos);
bool SetSePitch(int seNo, s16 pitch);

#endif
