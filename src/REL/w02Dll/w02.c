/* @@HEAD@@ */
#include "REL/w02Dll.h"
#include "game/audio.h"
#include "game/charman.h"
#include "game/data.h"
#include "game/gamework.h"
#include "game/memory.h"
#include "game/pad.h"
#include "game/sprite.h"
#include "game/wipe.h"
#include "game/board/audio.h"
#include "game/board/camera.h"
#include "game/board/capsule.h"
#include "game/board/exit.h"
#include "game/board/guide.h"
#include "game/board/math.h"
#include "game/board/opening.h"
#include "game/board/scroll.h"
#include "game/board/shopevent.h"
#include "game/board/star.h"
#include "game/board/telop.h"
#include "game/board/window.h"
#include "game/board/wipe.h"
#include "string.h"
#include "math.h"

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

/* .bss is laid out in reverse definition order */
MBOBJID lbl_1_bss_5C;
s32 lbl_1_bss_4C[4];
s32 lbl_1_bss_3C[4];
s32 lbl_1_bss_2C[4];
void *lbl_1_bss_18[5];
s16 lbl_1_bss_14;
OMOBJ *lbl_1_bss_10;
OMOBJ *lbl_1_bss_C;
W02_WORK *lbl_1_bss_8;
W02_BOARDWORK *lbl_1_bss_4;
OMOBJ *lbl_1_bss_0;

HuVecF lbl_1_data_0[3] = {
    { 1790.0f, 0.0f, -1960.0f },
    { 1455.0f, 0.0f, -2145.0f },
    { 1275.0f, 0.0f, -2480.0f }
};
HuVecF lbl_1_data_24[7] = {
    { 0.0f, -12.0f, 0.0f },
    { 0.0f, -45.0f, 0.0f },
    { 0.0f, -78.0f, 0.0f },
    { -1010.0f, -395.0f, 382.0f },
    { -2825.0f, -395.0f, 285.0f },
    { 0.0f, 60.0f, 0.0f },
    { 0.0f, 160.0f, 0.0f }
};
HuVecF lbl_1_data_78[6] = {
    { -3840.0f, 470.0f, -4105.0f },
    { -3840.0f, 1690.0f, -4535.0f },
    { -3840.0f, 1690.0f, -4535.0f },
    { -2735.0f, 1690.0f, -5795.0f },
    { -2735.0f, 1690.0f, -5795.0f },
    { -1825.0f, 470.0f, -5795.0f }
};
HuVecF lbl_1_data_C0[6] = {
    { 0.0f, 0.0f, 0.0f },
    { 90.0f, 180.0f, 0.0f },
    { 90.0f, 0.0f, 0.0f },
    { 90.0f, -90.0f, 0.0f },
    { 90.0f, 90.0f, 0.0f },
    { 0.0f, 90.0f, 0.0f }
};
char *lbl_1_data_1C0[16] = {
    "arrowhook1", "arrowhook2", "arrowhook3", "arrowhook4", "arrowhook5", "arrowhook6", "arrowhook7", "arrowhook8", "arrowhook9", "arrowhook10", "arrowhook11", "arrowhook12", "arrowhook13", "arrowhook14", "arrowhook15", "arrowhook16"
};
char *lbl_1_data_234[5] = {
    "sakuhook1", "sakuhook2", "sakuhook3", "sakuhook4", "sakuhook5"
};
char *lbl_1_data_284[6] = {
    "belthook1", "belthook2", "belthook3", "belthook4", "belthook5", "belthook6"
};
char *lbl_1_data_2F0[9] = {
    "stfhook1", "stfhook2", "stfhook3", "stfhook4", "stfhook5", "stfhook6", "stfhook7", "stfhook8", "stfhook9"
};
char *lbl_1_data_32C[2] = {
    "planthook1", "planthook2"
};
char *lbl_1_data_348[2] = {
    "tankhook1", "tankhook2"
};
char *lbl_1_data_418[19] = {
    "pipehook1", "pipehook2", "pipehook3", "pipehook4", "pipehook5", "pipehook6", "pipehook7", "pipehook8", "pipehook9", "pipehook10", "pipehook11", "pipehook12", "pipehook13", "pipehook14", "pipehook15", "pipehook16", "pipehook17", "pipehook18", "pipehook19"
};
char *lbl_1_data_490[4] = {
    "steamhook1", "steamhook2", "steamhook3", "steamhook4"
};
char *lbl_1_data_4B8[2] = {
    "flifthook1", "flifthook2"
};
char *lbl_1_data_4D4[2] = {
    "machook1", "machook2"
};

/* Later .data (string literals, local initialisers, tables) is defined with the function that
   uses it first: CodeWarrior emits it in function order. */

/* @@PART1@@ */
int _prolog(void) {
    const VoidFunc* ctors = _ctors;
    while (*ctors != 0) {
        (**ctors)();
        ctors++;
    }
    ObjectSetup();
    return 0;
}

void _epilog(void) {
    const VoidFunc* dtors = _dtors;
    while (*dtors != 0) {
        (**dtors)();
        dtors++;
    }
}

void ObjectSetup(void)
{
    GwSystem.partyF = TRUE;
    mbObjectSetup(1, fn_1_F4, fn_1_1B70);
}

void fn_1_F4(void)
{
}

void fn_1_1B70(void)
{
}

void fn_1_1BD8(OMOBJ *obj)
{
}

void fn_1_30F4(void)
{
}

void fn_1_312C()
{
}

void fn_1_31D8(void)
{
}

/* @@PART2@@ */
/* @@PART3@@ */
/* @@PART4@@ */
/* @@PART5@@ */
/* @@PART6@@ */
/* @@PART7@@ */
/* @@END@@ */
