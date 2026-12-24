/* game.h -- the one place the C game and SDK headers enter the C++ framework and m628's C++ files.
 * Everything declared here has C linkage. */
#ifndef M628DLL_GAME_H
#define M628DLL_GAME_H

#include <stddef.h>

/* math.h's sqrtf puts two static doubles (0.5 and 3.0) first in the .rodata of every C++ file that includes it.
 * Only act_player.cpp and sound3d.cpp have them in retail: they define M628DLL_MATH_H before including this header.
 * The other files see these declarations instead. */
#ifndef M628DLL_MATH_H
#define _MATH_H
#define M_PI 3.141592653589793

extern "C" {
extern int __float_nan[];
extern int __float_huge[];
double acos(double x);
double asin(double x);
double atan(double x);
double atan2(double y, double x);
double cos(double x);
double fmod(double x, double y);
double pow(double x, double y);
double sin(double x);
double tan(double x);
}

#define INFINITY (*(float *)__float_huge)
#define NAN (*(float *)__float_nan)

extern inline double fabs(double x) { return __fabs(x); }

extern inline double sqrt(double x)
{
    if (x > 0.0) {
        double guess = __frsqrte(x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        return x * guess;
    } else if (x == 0) {
        return 0;
    } else if (x) {
        return NAN;
    }
    return INFINITY;
}
#endif

extern "C" {
#include "dolphin.h"
#include "humath.h"
#include "game/actman.h"
#include "game/audio.h"
#include "game/charman.h"
#include "game/data.h"
#include "game/flag.h"
#include "game/gamemes.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/memory.h"
#include "game/mgdata.h"
#include "game/mgscore.h"
#include "game/mgtimer.h"
#include "game/object.h"
#include "game/pad.h"
#include "game/process.h"
#include "game/sprite.h"
#include "game/wipe.h"

typedef struct OSSemaphore {
    s32 count;
    OSThreadQueue queue;
} OSSemaphore;

void OSInitSemaphore(OSSemaphore *sem, s32 count);
s32 OSWaitSemaphore(OSSemaphore *sem);
s32 OSSignalSemaphore(OSSemaphore *sem);

int printf(const char *format, ...);
}

#endif
