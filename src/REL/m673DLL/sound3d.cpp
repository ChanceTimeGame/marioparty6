/* sound3d.cpp -- pan and volume of a sound from its world position. The file name is ours: retail has no Id string
 * here. It includes math.h (the two sqrtf statics come first in its .rodata). */
#define M673DLL_MATH_H
extern "C" {
#include <math.h>
}
/* fakematch: retail passes these arguments without the s16/u8 conversions of game/audio.h's prototypes, so this file
 * hides those and declares its own */
#define HuAudFXPlayVolPan HuAudFXPlayVolPan_proto
#define HuAudFXPlayDelayPan HuAudFXPlayDelayPan_proto
#include "REL/m673DLL/sound3d.h"
#undef HuAudFXPlayVolPan
#undef HuAudFXPlayDelayPan

extern "C" {
int HuAudFXPlayVolPan(int seId, int vol, int pan);
void HuAudFXPlayDelayPan(int seId, s16 pan, u16 delay);
}

static CPanParam s_pan[16] = { { 32, 96, 1.2f } };
static CVolParam s_vol = { 32, 110, 20000.0f, 100.0f };

HU3D_CAMERA *GetSndCamera(s16 camBit)
{
    HU3D_CAMERA *camera = Hu3DCamera;
    for (int i = 0; i < 16; i++, camera++) {
        if (camBit & (1u << i)) {
            return camera;
        }
    }
    return Hu3DCamera;
}

CPanParam *GetPanParam(s16 camBit)
{
    CPanParam *pan = s_pan;
    for (int i = 0; i < 16; i++, pan++) {
        if (camBit & (1u << i)) {
            return pan;
        }
    }
    return s_pan;
}

/* out: x and y run from -1 to 1 across the screen, z is the depth. Returns the distance to the camera, but wrongly:
 * the subtraction gets the address of the parameter pos instead of pos (retail bug), so it reads the pointer and
 * the first two words of view as the position. GetSndVolPan and PlaySeVolPan take their volume from it. */
float GetSndScreenPos(const Vec *pos, Vec *out, HU3D_CAMERA *camera, CPanParam *pan)
{
    Mtx lookAt;
    Vec view;

    C_MTXLookAt(lookAt, &camera->pos, &camera->up, &camera->target);
    PSMTXMultVec(lookAt, (Vec *)pos, &view);
    float t = tan(0.017453292f * (camera->fov / 2.0f));
    float h = t * fabs(view.z);
    float w = h * pan->aspect;
    out->x = view.x / w;
    out->y = view.y / h;
    out->z = -view.z;
    PSVECSubtract((Vec *)&pos, &camera->pos, &view);
    return PSVECMag(&view);
}

s16 CalcSndVol(float dist)
{
    CVolParam *param = &s_vol;
    if (dist < param->near) {
        dist = param->near;
    }
    if (dist > param->far) {
        dist = param->far;
    }
    float t = 1.0 - (dist - param->near) / (param->far - param->near);
    t *= t;
    s16 vol = param->min + t * (param->max - param->min);
    return vol;
}

s16 CalcSndPan(const Vec *screenPos, CPanParam *pan)
{
    int center = (pan->max + pan->min) / 2;
    int half = (pan->max - pan->min) / 2;
    int value = center + half * screenPos->x;
    return value < pan->min ? pan->min : (value > pan->max ? pan->max : value);
}

int PlaySe(int seId)
{
    return HuAudFXPlay(seId);
}

void StopSe(int seNo)
{
    HuAudFXStop(seNo);
}

void SetSndVolParam(int min, int max, float far, float near)
{
    CVolParam *param = &s_vol;
    param->min = min;
    param->max = max;
    param->near = near;
    param->far = far;
}

void SetSoundCamera(s16 camBit, int min, int max, float aspect)
{
    CPanParam *pan = s_pan;
    for (int i = 0; i < 16; i++, pan++) {
        if (camBit & (1u << i)) {
            pan->min = min;
            pan->max = max;
            pan->aspect = aspect;
            return;
        }
    }
}

/* the screen layouts: 0 one camera, 1 one very wide camera, 2 left and right halves, 3 left and right halves with
 * two cameras each (only the lowest camera of a mask is set), 4 four strips with a fixed pan each */
void InitSndPan(int type)
{
    switch (type) {
        case 0:
            SetSoundCamera(1, 32, 96, 1.2f);
            break;
        case 1:
            SetSoundCamera(3, 32, 96, 3.2f);
            break;
        case 2:
            SetSoundCamera(1, 32, 64, 0.8f);
            SetSoundCamera(2, 64, 96, 0.8f);
            break;
        case 3:
            SetSoundCamera(5, 32, 64, 1.2f);
            SetSoundCamera(10, 64, 96, 1.2f);
            break;
        case 4:
            SetSoundCamera(1, 48, 48, 0.4f);
            SetSoundCamera(2, 56, 56, 0.4f);
            SetSoundCamera(4, 72, 72, 0.4f);
            SetSoundCamera(8, 80, 80, 0.4f);
            break;
    }
}

s16 GetSndVol(s16 camBit, const Vec *pos)
{
    Vec d;
    HU3D_CAMERA *camera = GetSndCamera(camBit);
    PSVECSubtract(&camera->pos, (Vec *)pos, &d);
    return CalcSndVol(PSVECMag(&d));
}

s16 GetSndPan(s16 camBit, const Vec *pos)
{
    CPanParam *pan = GetPanParam(camBit);
    Vec screenPos;
    GetSndScreenPos(pos, &screenPos, GetSndCamera(camBit), pan);
    return CalcSndPan(&screenPos, pan);
}

void GetSndVolPan(s16 camBit, const Vec *pos, int *vol, int *pan)
{
    CPanParam *param = GetPanParam(camBit);
    Vec screenPos;
    float dist = GetSndScreenPos(pos, &screenPos, GetSndCamera(camBit), param);
    *vol = CalcSndVol(dist);
    *pan = CalcSndPan(&screenPos, param);
}

int PlaySound3D(s16 camBit, int seId, const Vec *pos)
{
    return HuAudFXPlayPan(seId, GetSndPan(camBit, pos));
}

void PlaySeDelayPan(s16 camBit, int seId, const Vec *pos, u16 delay)
{
    HuAudFXPlayDelayPan(seId, GetSndPan(camBit, pos), delay);
}

int PlaySeVolPan(s16 camBit, int seId, const Vec *pos)
{
    int vol, pan;
    GetSndVolPan(camBit, pos, &vol, &pan);
    return HuAudFXPlayVolPan(seId, vol, pan);
}

s16 SetSePan(s16 camBit, int seNo, const Vec *pos)
{
    int pan = GetSndPan(camBit, pos);
    HuAudFXPanning(seNo, pan);
    return pan;
}

void SetVoicePan(s16 camBit, s16 charNo, const Vec *pos)
{
    CharModelVoicePanSet(charNo, GetSndPan(camBit, pos));
}

bool SetSeVol(s16 camBit, int seNo, const Vec *pos)
{
    return HuAudFXVolSet(seNo, (s16)GetSndVol(camBit, pos)) == 0;
}

void SetVoiceVol(s16 camBit, s16 charNo, const Vec *pos)
{
    CharModelVoiceVolSet(charNo, (s16)GetSndVol(camBit, pos));
}

bool SetSePitch(int seNo, s16 pitch)
{
    return HuAudFXPitchSet(seNo, pitch) == 0;
}
