/* game.h -- the one place the C game and SDK headers enter the C++ framework and m622's C++ files.
 * Everything declared here has C linkage. */
#ifndef M622DLL_GAME_H
#define M622DLL_GAME_H

#include <stddef.h>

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
