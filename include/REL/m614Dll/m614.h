#ifndef _REL_M614DLL_M614_H
#define _REL_M614DLL_M614_H

#include "game/audio.h"
#include "game/actman.h"
#include "game/charman.h"
#include "game/data.h"
#include "game/flag.h"
#include "game/gamemes.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/init.h"
#include "game/memory.h"
#include "game/mgscore.h"
#include "game/object.h"
#include "game/pad.h"
#include "game/printfunc.h"
#include "game/seqman.h"
#include "game/wipe.h"
#include "string.h"
#include "dolphin.h"

#include "datadir_enum.h"

int rand8(void);

float fn_1_0(float x, float y);
void fn_1_134(float *x, float *y, float max);
void fn_1_2DC(s32 *x, s32 *y, float max);
void fn_1_5CC(void);
void fn_1_E14(MGPLAYER *player);
void fn_1_E7C(MGPLAYER *player);
void fn_1_F08(MGPLAYER *player);
void fn_1_F78(MGPLAYER *player);
float fn_1_FE4(float a, float b, float max, float min);
void fn_1_11AC(OMOBJ *obj);
float fn_1_53DC(float t, float accel, float flat, float decel);
void fn_1_55A0(OMOBJ *obj);
void fn_1_6524(s16 mode, s16 frameNo);
void fn_1_6528(s16 mode, s16 frameNo);
void fn_1_652C(s16 mode, s16 frameNo);
void fn_1_6530(s16 mode, s16 frameNo);
void fn_1_6534(s16 mode, s16 frameNo);
void fn_1_6538(s16 mode, s16 frameNo);
void fn_1_653C(s16 mode, s16 frameNo);
void fn_1_656C(OMOBJ *obj);
void fn_1_8180(OMOBJ *obj);
void fn_1_91E8(OMOBJ *obj);
void fn_1_9D78(OMOBJ *obj);
void ObjectSetup(void);
void fn_1_A38C(s16 mode, s16 frameNo);
void fn_1_A4D8(s16 mode, s16 frameNo);
void fn_1_A574(OMOBJ *obj);
void fn_1_ABF4(OMOBJ *obj);
void fn_1_B78C(void);
void fn_1_B7B0(void);
void fn_1_B87C(void);

#endif
