/* @@HEAD@@ */
#include "game/hu3d.h"
#include "game/window.h"
#include "game/sprite.h"
#include "game/object.h"
#include "game/process.h"
#include "game/data.h"
#include "game/gamework.h"
#include "game/memory.h"
#include "math.h"
#include "humath.h"
#include "dolphin.h"

#include "datadir_enum.h"
#include "messdir_enum.h"

/* frandmod and rand8 are called unprototyped: game/frand.h stays out of this unit */
s32 frandmod();
s32 rand8();

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

/* one credits line: type 0/1 shows mess (type 0 in colour 4, 1 in colour 7), type 2 waits mess lines */
typedef struct StaffLine_s {
    s16 type; //0x00
    u32 mess; //0x04
    s16 unk8; //0x08
} STAFF_LINE; //size 0x0C

/* a flying character (two of them, models of lbl_1_bss_8 and lbl_1_bss_C) */
typedef struct StaffFly_s {
    s16 state; //0x00
    float time; //0x04
    float unk8; //0x08
    HuVecF pos; //0x0C
    HuVecF mid; //0x18
    HuVecF end; //0x24
    float speed; //0x30
    u8 unk34[0xC]; //0x34
    HuVecF rot; //0x40
    HuVecF radius; //0x4C
    HuVecF radiusEnd; //0x58
} STAFF_FLY; //size 0x64

/* a background flyer (13 of them, models of the fn_1_43D4 object) */
typedef struct StaffBird_s {
    s16 dir; //0x00
    float time; //0x04
    u8 unk8[4]; //0x08
    HuVecF pos; //0x0C
    float speed; //0x18
    u8 unk1C[0x48]; //0x1C
} STAFF_BIRD; //size 0x64

float fn_1_44(float start, float end, float time, float maxTime);
void fn_1_9E30(s16 no, HuVecF *pos, s16 mode);
void fn_1_9D14();
void fn_1_A1F4(s16 no, HuVecF *pos, s16 mode);
void fn_1_A434(s16 no, HuVecF *pos, s16 mode);

/* .bss is laid out in reverse definition order */
HU3D_LIGHTID lbl_1_bss_82C[2];
HUSPR_GROUPID lbl_1_bss_82A;
HUSPRID lbl_1_bss_828;
s32 lbl_1_bss_824;
STAFF_BIRD lbl_1_bss_310[13];
s16 lbl_1_bss_304[6];
HUWINID lbl_1_bss_2AC[44];
HuVecF lbl_1_bss_12C[32];
s16 lbl_1_bss_12A;
s16 lbl_1_bss_128;
float lbl_1_bss_124;
STAFF_FLY lbl_1_bss_5C[2];
HuVecF lbl_1_bss_50;
ANIMDATA *lbl_1_bss_48[2];
s16 lbl_1_bss_44[2];
s16 lbl_1_bss_40[2];
s16 lbl_1_bss_3E;
s16 lbl_1_bss_3A[2];
s16 lbl_1_bss_36[2];
s16 lbl_1_bss_34;
float lbl_1_bss_30;
float lbl_1_bss_2C;
float lbl_1_bss_28;
s16 lbl_1_bss_24;
ANIMDATA *lbl_1_bss_20;
OMOBJ *lbl_1_bss_1C;
OMOBJ *lbl_1_bss_18;
OMOBJ *lbl_1_bss_10[2];
OMOBJ *lbl_1_bss_C;
OMOBJ *lbl_1_bss_8;
OMOBJ *lbl_1_bss_4;
OMOBJMAN *lbl_1_bss_0;

s32 lbl_1_data_0[13][2] = {
    { DATANUM(DATA_staff, 2), DATANUM(DATA_staff, 13) },
    { DATANUM(DATA_staff, 3), DATANUM(DATA_staff, 14) },
    { DATANUM(DATA_staff, 4), DATANUM(DATA_staff, 15) },
    { DATANUM(DATA_staff, 5), DATANUM(DATA_staff, 16) },
    { DATANUM(DATA_staff, 6), DATANUM(DATA_staff, 17) },
    { DATANUM(DATA_staff, 7), DATANUM(DATA_staff, 18) },
    { DATANUM(DATA_staff, 8), DATANUM(DATA_staff, 19) },
    { DATANUM(DATA_staff, 9), DATANUM(DATA_staff, 20) },
    { DATANUM(DATA_staff, 10), DATANUM(DATA_staff, 21) },
    { DATANUM(DATA_staff, 11), DATANUM(DATA_staff, 22) },
    { DATANUM(DATA_staff, 12), DATANUM(DATA_staff, 23) },
    { DATANUM(DATA_staff, 24), DATANUM(DATA_staff, 25) },
    { DATANUM(DATA_staff, 26), DATANUM(DATA_staff, 27) }
};

STAFF_LINE lbl_1_data_68[196] = {
    { 0, MESSNUM(MESS_STAFF_NAME, 0x90), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x0), 0 },
    { 2, 1, 0 },
    { 0, MESSNUM(MESS_STAFF_NAME, 0x91), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x1), 0 },
    { 2, 1, 0 },
    { 0, MESSNUM(MESS_STAFF_NAME, 0x92), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x2), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x3), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x4), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x5), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x6), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x7), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x8), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x9), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0xA), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0xB), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0xC), 0 },
    { 2, 1, 0 },
    { 0, MESSNUM(MESS_STAFF_NAME, 0x93), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0xD), 0 },
    { 2, 1, 0 },
    { 0, MESSNUM(MESS_STAFF_NAME, 0x94), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0xE), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0xF), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x10), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x11), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x12), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x13), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x14), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x15), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x16), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x17), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x18), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x19), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x1A), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x1B), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x1C), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x1D), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x1E), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x1F), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x20), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x21), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x22), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x23), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x24), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x25), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x26), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x27), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x28), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x29), 0 },
    { 2, 1, 0 },
    { 0, MESSNUM(MESS_STAFF_NAME, 0x95), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x2A), 0 },
    { 2, 1, 0 },
    { 0, MESSNUM(MESS_STAFF_NAME, 0x96), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x2B), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x2C), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x2D), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x2E), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x2F), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x30), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x31), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x32), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x33), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x34), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x35), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x36), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x37), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x38), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x39), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x3A), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x3B), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x3C), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x3D), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x3E), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x3F), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x40), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x41), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x42), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x43), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x44), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x45), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x46), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x47), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x48), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x49), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x4A), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x4B), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x4C), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x4D), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x4E), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x4F), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x50), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x51), 0 },
    { 2, 1, 0 },
    { 0, MESSNUM(MESS_STAFF_NAME, 0x97), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x52), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x53), 0 },
    { 2, 1, 0 },
    { 0, MESSNUM(MESS_STAFF_NAME, 0x98), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x54), 0 },
    { 2, 1, 0 },
    { 0, MESSNUM(MESS_STAFF_NAME, 0x99), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x55), 0 },
    { 2, 1, 0 },
    { 0, MESSNUM(MESS_STAFF_NAME, 0x9A), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x56), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x57), 0 },
    { 2, 1, 0 },
    { 0, MESSNUM(MESS_STAFF_NAME, 0x9B), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x58), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x59), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x5A), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x5B), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x5C), 0 },
    { 2, 1, 0 },
    { 0, MESSNUM(MESS_STAFF_NAME, 0x9C), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x5D), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x5E), 0 },
    { 2, 1, 0 },
    { 0, MESSNUM(MESS_STAFF_NAME, 0x9D), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x5F), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x60), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x61), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x62), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x63), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x64), 0 },
    { 2, 1, 0 },
    { 0, MESSNUM(MESS_STAFF_NAME, 0x9E), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x65), 0 },
    { 2, 1, 0 },
    { 0, MESSNUM(MESS_STAFF_NAME, 0x9F), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x66), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x67), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x68), 0 },
    { 2, 1, 0 },
    { 0, MESSNUM(MESS_STAFF_NAME, 0xA7), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x7C), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x7D), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x7E), 0 },
    { 2, 1, 0 },
    { 0, MESSNUM(MESS_STAFF_NAME, 0xA8), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x7F), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x80), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x81), 0 },
    { 2, 1, 0 },
    { 0, MESSNUM(MESS_STAFF_NAME, 0xA9), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x82), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x83), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x84), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x85), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x86), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x87), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x88), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x89), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x8A), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x8B), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x8C), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x8D), 0 },
    { 2, 1, 0 },
    { 0, MESSNUM(MESS_STAFF_NAME, 0xA0), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x8E), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x8F), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x69), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x6A), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x6B), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x6C), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x6D), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x6E), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x6F), 0 },
    { 2, 1, 0 },
    { 0, MESSNUM(MESS_STAFF_NAME, 0xA1), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x70), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x71), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x72), 0 },
    { 2, 1, 0 },
    { 0, MESSNUM(MESS_STAFF_NAME, 0xA2), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x73), 0 },
    { 2, 1, 0 },
    { 0, MESSNUM(MESS_STAFF_NAME, 0xA3), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x74), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x75), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x76), 0 },
    { 2, 1, 0 },
    { 0, MESSNUM(MESS_STAFF_NAME, 0xA4), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x77), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x78), 0 },
    { 2, 1, 0 },
    { 0, MESSNUM(MESS_STAFF_NAME, 0xA5), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x79), 0 },
    { 2, 1, 0 },
    { 0, MESSNUM(MESS_STAFF_NAME, 0xA6), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x7A), 0 },
    { 1, MESSNUM(MESS_STAFF_NAME, 0x7B), 0 },
    { -1, -1, -1 },
};

/* @@PART1@@ */
float fn_1_0(float start, float end, float time, float maxTime)
{
    if (time <= 0.0f) {
        return start;
    }
    if (time >= maxTime) {
        return end;
    }
    return start + (time / maxTime) * (end - start);
}

float fn_1_44(float start, float end, float time, float maxTime)
{
    if (time <= 0.0f || time >= maxTime) {
        return start;
    }
    return start + (end - start) * HuSin((360.0f / maxTime) * time);
}

float fn_1_118(float start, float end, float time, float maxTime)
{
    if (time <= 0.0f) {
        return start;
    }
    if (time >= maxTime) {
        return end;
    }
    return start + (end - start) * HuSin((90.0f / maxTime) * time);
}

float fn_1_200(float start, float end, float time, float maxTime)
{
    if (time <= 0.0f) {
        return start;
    }
    if (time >= maxTime) {
        return end;
    }
    return start + (end - start) * HuSin((180.0f / maxTime) * time);
}

float fn_1_2E8(float cur, float target, s16 speed)
{
    if (cur == target || speed <= 1) {
        return target;
    }
    return (target + cur * (speed - 1)) / speed;
}

void fn_1_370(HuVecF *cur, HuVecF *target, float speed)
{
    cur->x = fn_1_2E8(cur->x, target->x, speed);
    cur->y = fn_1_2E8(cur->y, target->y, speed);
    cur->z = fn_1_2E8(cur->z, target->z, speed);
}

void fn_1_610(HuVecF *vec, float x, float y, float z)
{
    vec->x = x;
    vec->y = y;
    vec->z = z;
}

float fn_1_620(float a, float b, float c, float t)
{
    float u = 1.0f - t;
    return c * (t * t) + (a * (u * u) + 2.0f * (b * (u * t)));
}

void fn_1_67C(HuVecF *out, float t, HuVecF *a, HuVecF *b, HuVecF *c)
{
    out->x = fn_1_620(a->x, b->x, c->x, t);
    out->y = fn_1_620(a->y, b->y, c->y, t);
    out->z = fn_1_620(a->z, b->z, c->z, t);
}

void fn_1_884(OMOBJ *obj)
{
    HuVecF pos;
    HuVecF target;
    pos.x = fn_1_118(0.0f, -180.0f, lbl_1_bss_28, 120.0f);
    pos.y = fn_1_118(340.0f, 280.0f, lbl_1_bss_28, 120.0f);
    pos.z = fn_1_118(1400.0f, 1300.0f, lbl_1_bss_28, 120.0f);
    target.x = fn_1_118(0.0f, -180.0f, lbl_1_bss_28, 120.0f);
    target.y = fn_1_118(340.0f, 280.0f, lbl_1_bss_28, 120.0f);
    target.z = fn_1_118(-700.0f, -1100.0f, lbl_1_bss_28, 120.0f);
    Hu3DCameraPosSet(HU3D_CAM0, pos.x, pos.y, pos.z, 0.0f, 1.0f, 0.0f, target.x, target.y, target.z);
    lbl_1_bss_28 += 1.0f;
}

void fn_1_E20(void)
{
    Hu3DCameraCreate(HU3D_CAM0);
    Hu3DCameraPerspectiveSet(HU3D_CAM0, 30.0f, 10.0f, 10000.0f, 1.2f);
    Hu3DCameraViewportSet(HU3D_CAM0, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraPosSet(HU3D_CAM0, 0.0f, 340.0f, 1400.0f, 0.0f, 1.0f, 0.0f, 0.0f, 340.0f, -700.0f);
}

void fn_1_F44(void)
{
    Hu3DCameraKill(HU3D_CAM0);
}

void fn_1_F68(void)
{
    HuVecF pos[2] = { { 0.0f, 1.0f, 1.0f }, { -1.0f, 1.0f, -1.0f } };
    HuVecF dir[2] = { { 0.0f, -1.0f, -1.0f }, { 1.0f, -1.0f, -1.0f } };
    GXColor color = { 255, 255, 255, 255 };
    s16 i;
    for (i = 0; i < 2; i++) {
        lbl_1_bss_82C[i] = Hu3DGLightCreateV(&pos[i], &dir[i], &color);
        Hu3DGLightInfinitytSet(lbl_1_bss_82C[i]);
        Hu3DGLightStaticSet(lbl_1_bss_82C[i], TRUE);
    }
}

void fn_1_10B8(void)
{
    s16 i;
    for (i = 0; i < 2; i++) {
        Hu3DGLightKill(lbl_1_bss_82C[i]);
    }
}

void fn_1_1110(OMOBJ *obj)
{
    float speed = 0.5f;
    float wait = 24.0f;
    s16 i;
    if (lbl_1_bss_12A == 0) {
        if (lbl_1_data_68[lbl_1_bss_128].type == -1) {
            lbl_1_bss_12A = 2;
        } else {
            for (i = 0; i < 31; i++) {
                if (lbl_1_bss_2AC[i] == -1) {
                    break;
                }
            }
            if (i != 31) {
                if (lbl_1_data_68[lbl_1_bss_128].type != 2) {
                    lbl_1_bss_12C[i].x = 0.0f;
                    lbl_1_bss_12C[i].y = 480.0f;
                    lbl_1_bss_2AC[i] = HuWinCreate(lbl_1_bss_12C[i].x, lbl_1_bss_12C[i].y, 544, 40, 0);
                    HuWinDispOn(lbl_1_bss_2AC[i]);
                    HuWinBGTPLvlSet(lbl_1_bss_2AC[i], 0.0f);
                    lbl_1_bss_124 = wait;
                    lbl_1_bss_12A = 1;
                    if (lbl_1_data_68[lbl_1_bss_128].type == 0) {
                        HuWinMesColSet(lbl_1_bss_2AC[i], 4);
                    } else {
                        HuWinMesColSet(lbl_1_bss_2AC[i], 7);
                    }
                    HuWinAttrSet(lbl_1_bss_2AC[i], 0x1001);
                    HuWinMesSet(lbl_1_bss_2AC[i], lbl_1_data_68[lbl_1_bss_128].mess);
                    HuWinMesSpeedSet(lbl_1_bss_2AC[i], 0);
                } else {
                    lbl_1_bss_124 = wait * lbl_1_data_68[lbl_1_bss_128].mess;
                    lbl_1_bss_12A = 1;
                }
            }
        }
    } else if (lbl_1_bss_12A == 1) {
        lbl_1_bss_124 -= speed;
        if (lbl_1_bss_124 < 0.0f) {
            lbl_1_bss_12A = 0;
            lbl_1_bss_128++;
        }
    } else if (lbl_1_bss_12A == 2) {
        for (i = 0; i < 31; i++) {
            if (lbl_1_bss_2AC[i] != -1) {
                break;
            }
        }
        if (i == 31) {
            obj->objFunc = NULL;
        }
    }
    for (i = 0; i < 31; i++) {
        if (lbl_1_bss_2AC[i] != -1) {
            lbl_1_bss_12C[i];
            lbl_1_bss_12C[i].y -= speed;
            HuWinPosSet(lbl_1_bss_2AC[i], lbl_1_bss_12C[i].x, lbl_1_bss_12C[i].y);
            if (lbl_1_bss_12C[i].y <= -60.0f) {
                HuWinKill(lbl_1_bss_2AC[i]);
                lbl_1_bss_2AC[i] = -1;
            }
        }
    }
}

void fn_1_1684(OMOBJ *obj)
{
    s16 i;
    for (i = 0; i < 31; i++) {
        lbl_1_bss_2AC[i] = -1;
        lbl_1_bss_12C[i].x = 0.0f;
        lbl_1_bss_12C[i].y = 0.0f;
    }
    lbl_1_bss_12A = 0;
    lbl_1_bss_128 = 0;
    lbl_1_bss_124 = 0.0f;
    obj->objFunc = fn_1_1110;
}

void fn_1_1758(OMOBJ *obj)
{
    OMOBJ *obj1 = lbl_1_bss_8;
    OMOBJ *obj2 = lbl_1_bss_C;
    STAFF_FLY *fly1 = &lbl_1_bss_5C[0];
    STAFF_FLY *fly2 = &lbl_1_bss_5C[1];
    HuVecF pos;
    HuVecF tbl[3] = { { -380.0f, 250.0f, 0.0f }, { 20.0f, 250.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } };

    if (fly1->state == 0) {
        fn_1_370(&fly1->radius, &fly1->radiusEnd, 60.0f);
        pos.x = fly1->radius.x * HuSin(fly1->time - 90.0f) - 180.0;
        pos.y = 350.0 + -(fly1->radius.y * HuCos(fly1->time));
        pos.z = fly1->radius.z * HuSin(fly1->time);
        Hu3DModelPosSetV(obj1->mdlId[0], &pos);
        Hu3DModelRotSet(obj1->mdlId[0], 45.0f + -fly1->time, 0.0f, -45.0f + 10.0f * ((fly1->radius.y - 100.0f) / 200.0f));
        if ((fly1->time += fly1->speed) > 270.0f) {
            fly1->time -= 360.0f;
            fly1->radiusEnd.x = frandmod(100) + 150;
            fly1->radiusEnd.y = frandmod(100) + 150;
            fly1->radiusEnd.z = 200.0f;
        }
        if (obj->work[1] == 1) {
            fly1->state = 1;
            fly1->time = 0.0f;
            Hu3DMotionShiftSet(obj1->mdlId[0], obj1->mtnId[1], 0.0f, 30.0f, HU3D_MOTATTR_LOOP);
            Hu3DModelPosGet(obj1->mdlId[0], &fly1->pos);
            fn_1_610(&fly1->mid, (fly1->pos.x + tbl[0].x) / 2.0f, 2.0f * ((fly1->pos.y + tbl[0].y) / 2.0f), 2.0f * ((fly1->pos.z + tbl[0].z) / 2.0f));
            fn_1_610(&fly1->end, tbl[0].x, tbl[0].y, 200.0f + tbl[0].z);
            Hu3DModelRotGet(obj1->mdlId[0], &fly1->rot);
        }
    } else if (fly1->state == 1) {
        fn_1_67C(&pos, fn_1_118(0.0f, 1.0f, fly1->time, 120.0f), &fly1->pos, &fly1->mid, &fly1->end);
        Hu3DModelPosSetV(obj1->mdlId[0], &pos);
        fn_1_370(&fly1->rot, &tbl[2], 10.0f);
        Hu3DModelRotSetV(obj1->mdlId[0], &fly1->rot);
        if ((fly1->time += 1.0f) > 121.0f) {
            fly1->state = 2;
        }
    }
    if (fly2->state == 0) {
        fn_1_370(&fly2->radius, &fly2->radiusEnd, 60.0f);
        pos.x = fly2->radius.x * HuSin(90.0f + fly2->time) - 180.0;
        pos.y = 350.0 + -(fly2->radius.y * HuCos(fly2->time));
        pos.z = fly2->radius.z * HuSin(fly2->time);
        Hu3DModelPosSetV(obj2->mdlId[0], &pos);
        Hu3DModelRotSet(obj2->mdlId[0], 45.0f + -fly2->time, 0.0f, 45.0f - 10.0f * ((fly2->radius.y - 100.0f) / 200.0f));
        if ((fly2->time += fly2->speed) > 270.0f) {
            fly2->time -= 360.0f;
            fly2->radiusEnd.x = frandmod(100) + 150;
            fly2->radiusEnd.y = frandmod(100) + 150;
            fly2->radiusEnd.z = 200.0f;
        }
        if (obj->work[1] == 1) {
            fly2->state = 1;
            fly2->time = 0.0f;
            Hu3DMotionShiftSet(obj2->mdlId[0], obj2->mtnId[1], 0.0f, 30.0f, HU3D_MOTATTR_LOOP);
            Hu3DModelPosGet(obj2->mdlId[0], &fly2->pos);
            fn_1_610(&fly2->mid, (fly2->pos.x + tbl[1].x) / 2.0f, 2.0f * ((fly2->pos.y + tbl[1].y) / 2.0f), 2.0f * ((fly2->pos.z + tbl[1].z) / 2.0f));
            fn_1_610(&fly2->end, tbl[1].x, tbl[1].y, 200.0f + tbl[1].z);
            Hu3DModelRotGet(obj2->mdlId[0], &fly2->rot);
        }
    } else if (fly2->state == 1) {
        fn_1_67C(&pos, fn_1_118(0.0f, 1.0f, fly2->time, 120.0f), &fly2->pos, &fly2->mid, &fly2->end);
        Hu3DModelPosSetV(obj2->mdlId[0], &pos);
        fn_1_370(&fly2->rot, &tbl[2], 10.0f);
        Hu3DModelRotSetV(obj2->mdlId[0], &fly2->rot);
        if ((fly2->time += 1.0f) > 121.0f) {
            fly2->state = 2;
        }
    }
    Hu3DModelPosGet(obj1->mdlId[0], &pos);
    fn_1_A434(0, &pos, 1);
    Hu3DModelPosGet(obj2->mdlId[0], &pos);
    fn_1_A434(1, &pos, 1);
}

void fn_1_29D4(void)
{
    OMOBJ *obj = lbl_1_bss_8;
    STAFF_FLY *fly1 = &lbl_1_bss_5C[0];
    STAFF_FLY *fly2 = &lbl_1_bss_5C[1];
    fly1->time = 0.0f;
    fly1->speed = 0.5f;
    fly1->state = 0;
    fly1->radiusEnd.x = fly1->radius.x = frandmod(100) + 100;
    fly1->radiusEnd.y = fly1->radius.y = frandmod(200) + 100;
    fly1->radiusEnd.z = fly1->radius.z = 200.0f;
    fly2->time = 270.0f;
    fly2->speed = 0.5f;
    fly2->state = 0;
    fly2->radiusEnd.x = fly2->radius.x = frandmod(100) + 100;
    fly2->radiusEnd.y = fly2->radius.y = frandmod(200) + 100;
    fly2->radiusEnd.z = fly2->radius.z = 200.0f;
    obj->work[1] = 0;
    obj->objFunc = fn_1_1758;
}

void fn_1_2B94(void)
{
    OMOBJ *obj = lbl_1_bss_8;
    obj->work[1] = 1;
    lbl_1_bss_C->objFunc = fn_1_884;
}

void fn_1_2BD4(OMOBJ *obj)
{
    STAFF_FLY *fly1 = &lbl_1_bss_5C[0];
    STAFF_FLY *fly2 = &lbl_1_bss_5C[1];
    HuVecF pos;
    pos.x = 200.0 * HuSin(obj->work[0]) - 180.0;
    pos.y = 50.0f + fly1->pos.y;
    if (pos.y > 600.0f) {
        fn_1_A1F4(0, NULL, 1);
    }
    pos.z = 200.0 * HuCos(obj->work[0]);
    fn_1_370(&fly1->pos, &pos, 10.0f);
    pos.x = 200.0 * HuSin(obj->work[1]) - 180.0;
    pos.y = 50.0f + fly2->pos.y;
    if (pos.y > 600.0f) {
        fn_1_A1F4(1, NULL, 1);
    }
    pos.z = 200.0 * HuCos(obj->work[1]);
    fn_1_370(&fly2->pos, &pos, 10.0f);
    if ((obj->work[0] += 4) > 360) {
        obj->work[0] -= 360;
    }
    if ((obj->work[1] += 4) > 360) {
        obj->work[1] -= 360;
    }
    fn_1_9E30(0, &fly1->pos, 1);
    fn_1_9E30(1, &fly2->pos, 1);
}

void fn_1_3140(OMOBJ *obj)
{
    OMOBJ *obj1 = lbl_1_bss_8;
    OMOBJ *obj2 = lbl_1_bss_C;
    STAFF_FLY *fly1 = &lbl_1_bss_5C[0];
    STAFF_FLY *fly2 = &lbl_1_bss_5C[1];
    if (obj->work[0] < 30) {
        Hu3DModelObjPosGet(obj1->mdlId[0], "gN00m1-itemhook_R", &fly1->pos);
        Hu3DModelObjPosGet(obj2->mdlId[0], "gN00m1-itemhook_R", &fly2->pos);
        fn_1_9E30(0, &fly1->pos, 1);
        fn_1_9E30(1, &fly2->pos, 1);
    }
    if (obj->work[0] == 30) {
        Hu3DModelObjPosGet(obj1->mdlId[0], "gN00m1-itemhook_R", &fly1->pos);
        Hu3DModelObjPosGet(obj2->mdlId[0], "gN00m1-itemhook_R", &fly2->pos);
        lbl_1_bss_C->work[0] = 0;
        lbl_1_bss_C->work[1] = 180;
        lbl_1_bss_C->objFunc = fn_1_2BD4;
    }
    if (obj->work[0] == 60) {
        Hu3DMotionShiftSet(obj1->mdlId[0], obj1->mtnId[3], 0.0f, 30.0f, HU3D_MOTATTR_NONE);
        Hu3DMotionShiftSet(obj2->mdlId[0], obj2->mtnId[3], 0.0f, 30.0f, HU3D_MOTATTR_NONE);
    } else if (obj->work[0] == 180) {
        Hu3DMotionShiftSet(obj1->mdlId[0], obj1->mtnId[4], 0.0f, 30.0f, HU3D_MOTATTR_LOOP);
        Hu3DMotionShiftSet(obj2->mdlId[0], obj2->mtnId[4], 0.0f, 30.0f, HU3D_MOTATTR_LOOP);
        lbl_1_bss_8->objFunc = NULL;
    }
    obj->work[0]++;
}

void fn_1_3378(void)
{
    OMOBJ *obj = lbl_1_bss_8;
    OMOBJ *obj1 = lbl_1_bss_8;
    OMOBJ *obj2 = lbl_1_bss_C;
    STAFF_FLY *fly1 = &lbl_1_bss_5C[0];
    STAFF_FLY *fly2 = &lbl_1_bss_5C[1];
    Hu3DMotionShiftSet(obj1->mdlId[0], obj1->mtnId[2], 0.0f, 30.0f, HU3D_MOTATTR_NONE);
    Hu3DMotionShiftSet(obj2->mdlId[0], obj2->mtnId[2], 0.0f, 30.0f, HU3D_MOTATTR_NONE);
    obj->work[0] = 0;
    obj->objFunc = fn_1_3140;
}

void fn_1_3460(void)
{
    HuSprAttrReset(lbl_1_bss_82A, 0, HUSPR_ATTR_DISPOFF);
    HuSprTPLvlSet(lbl_1_bss_82A, 0, 0.0f);
    lbl_1_bss_30 = 1.0f;
    lbl_1_bss_2C = 0.0f;
}

void fn_1_34E4(void)
{
    HuSprTPLvlSet(lbl_1_bss_82A, 0, 0.0f);
    HuSprAttrSet(lbl_1_bss_82A, 0, HUSPR_ATTR_DISPOFF);
    lbl_1_bss_30 = 0.0f;
    lbl_1_bss_2C = 0.0f;
}

void fn_1_3568(OMOBJ *obj)
{
    HuVecF rot;
    float y = fn_1_44(0.0f, 10.0f, obj->work[1], 360.0f);
    Hu3DModelPosSet(lbl_1_bss_4->mdlId[0], -180.0f, 325.0f + y, 0.0f);
    if (++obj->work[1] > 360) {
        obj->work[1] -= 360;
    }
    Hu3DModelRotGet(lbl_1_bss_4->mdlId[0], &rot);
    rot.x += 0.04f;
    if (rot.x >= 360.0f) {
        rot.x -= 360.0f;
    }
    rot.y += 0.12f;
    if (rot.y >= 360.0f) {
        rot.y -= 360.0f;
    }
    rot.z += 0.08f;
    if (rot.z >= 360.0f) {
        rot.z -= 360.0f;
    }
    Hu3DModelRotSetV(lbl_1_bss_4->mdlId[0], &rot);
    if (lbl_1_bss_30 == 1.0f) {
        lbl_1_bss_2C += 0.02f;
        if (lbl_1_bss_2C > 1.0f) {
            lbl_1_bss_2C = 1.0f;
        }
        HuSprTPLvlSet(lbl_1_bss_82A, 0, lbl_1_bss_2C);
    }
}

void fn_1_389C(OMOBJ *obj)
{
    s16 i;
    omSetStatBit(obj, 0x100);
    for (i = 0; i < 2; i++) {
        obj->mdlId[i] = Hu3DModelCreateData(DATA_staff + i);
        obj->mtnId[i] = Hu3DMotionIDGet(obj->mdlId[i]);
        Hu3DMotionShiftSet(obj->mdlId[i], obj->mtnId[i], 0.0f, 0.0f, HU3D_MOTATTR_LOOP);
    }
    obj->work[0] = Hu3DTexScrollCreate(obj->mdlId[1], "bg03");
    Hu3DTexScrollPosMoveSet(obj->work[0], 0.0f, -0.001f, 0.0f);
    Hu3DModelScaleSet(obj->mdlId[0], 2.0f, 2.0f, 2.0f);
    obj->objFunc = fn_1_3568;
}

void fn_1_3A08(OMOBJ *obj)
{
    s16 i;
    if (obj) {
        for (i = 0; i < 2; i++) {
            Hu3DMotionKill(obj->mtnId[i]);
            Hu3DModelKill(obj->mdlId[i]);
        }
        omDelObjEx(lbl_1_bss_0, obj);
    }
    obj = NULL;
}

void fn_1_3A98(OMOBJ *obj)
{
    s16 i;
    omSetStatBit(obj, 0x100);
    obj->mdlId[0] = Hu3DModelCreateData(DATA_staff + 0x1C);
    for (i = 0; i < 5; i++) {
        obj->mtnId[i] = Hu3DJointMotionData(obj->mdlId[0], DATA_staff + 0x1D + i);
    }
    Hu3DMotionShiftSet(obj->mdlId[0], obj->mtnId[0], 0.0f, 0.0f, HU3D_MOTATTR_LOOP);
    Hu3DModelScaleSet(obj->mdlId[0], 0.85f, 0.85f, 0.85f);
    obj->objFunc = NULL;
}

void fn_1_3BB0(OMOBJ *obj)
{
    s16 i;
    if (obj) {
        for (i = 0; i < 5; i++) {
            Hu3DMotionKill(obj->mtnId[i]);
        }
        Hu3DModelKill(obj->mdlId[0]);
        omDelObjEx(lbl_1_bss_0, obj);
    }
    obj = NULL;
}

void fn_1_3C38(OMOBJ *obj)
{
    s16 i;
    omSetStatBit(obj, 0x100);
    obj->mdlId[0] = Hu3DModelCreateData(DATA_staff + 0x22);
    obj->mdlId[1] = Hu3DModelCreateData(DATA_staff + 0x23);
    for (i = 0; i < 5; i++) {
        obj->mtnId[i] = Hu3DJointMotionData(obj->mdlId[0], DATA_staff + 0x24 + i);
    }
    Hu3DModelHookSet(obj->mdlId[0], "gN01m1-itemhook_R", obj->mdlId[1]);
    Hu3DMotionShiftSet(obj->mdlId[0], obj->mtnId[0], 0.0f, 0.0f, HU3D_MOTATTR_LOOP);
    Hu3DModelScaleSet(obj->mdlId[0], 0.85f, 0.85f, 0.85f);
    obj->objFunc = NULL;
}

void fn_1_3D8C(OMOBJ *obj)
{
    s16 i;
    if (obj) {
        Hu3DModelHookReset(obj->mdlId[0]);
        for (i = 0; i < 5; i++) {
            Hu3DMotionKill(obj->mtnId[i]);
        }
        Hu3DModelKill(obj->mdlId[0]);
        Hu3DModelKill(obj->mdlId[1]);
        omDelObjEx(lbl_1_bss_0, obj);
    }
    obj = NULL;
}

void fn_1_3E2C(OMOBJ *obj)
{
    STAFF_BIRD *bird = lbl_1_bss_310;
    s16 i;
    for (i = 0; i < 13; i++, bird++) {
        if (bird->time > 0.0f) {
            Hu3DModelAttrReset(obj->mdlId[i], HU3D_ATTR_DISPOFF);
            if (bird->dir == 0) {
                bird->pos.x -= bird->speed;
                if (bird->pos.x < -1500.0f) {
                    bird->dir = rand8() % 2;
                    bird->time = -frandmod(600);
                    if (bird->dir == 0) {
                        bird->pos.x = 1500.0f;
                        bird->pos.y = frandmod(800) - 25;
                        bird->pos.z = -200 - i * 100;
                        Hu3DModelRotSet(obj->mdlId[i], 0.0f, -90.0f, 0.0f);
                    } else {
                        bird->pos.x = -1500.0f;
                        bird->pos.y = frandmod(800) - 25;
                        bird->pos.z = -200 - i * 100;
                        Hu3DModelRotSet(obj->mdlId[i], 0.0f, 90.0f, 0.0f);
                    }
                    bird->speed = frandmod(8) + 2;
                    Hu3DModelAttrSet(obj->mdlId[i], HU3D_ATTR_DISPOFF);
                    Hu3DMotionSpeedSet(obj->mdlId[i], 1.0f + bird->speed / 10.0f);
                }
            } else {
                bird->pos.x += bird->speed;
                if (bird->pos.x > 1500.0f) {
                    bird->dir = rand8() % 2;
                    bird->time = -frandmod(600);
                    if (bird->dir == 0) {
                        bird->pos.x = 1500.0f;
                        bird->pos.y = frandmod(800) - 25;
                        bird->pos.z = -200 - i * 100;
                        Hu3DModelRotSet(obj->mdlId[i], 0.0f, -90.0f, 0.0f);
                    } else {
                        bird->pos.x = -1500.0f;
                        bird->pos.y = frandmod(800) - 25;
                        bird->pos.z = -200 - i * 100;
                        Hu3DModelRotSet(obj->mdlId[i], 0.0f, 90.0f, 0.0f);
                    }
                    bird->speed = frandmod(8) + 2;
                    Hu3DModelAttrSet(obj->mdlId[i], HU3D_ATTR_DISPOFF);
                    Hu3DMotionSpeedSet(obj->mdlId[i], 1.0f + bird->speed / 10.0f);
                }
            }
            Hu3DModelPosSetV(obj->mdlId[i], &bird->pos);
        } else {
            bird->time += 1.0f;
        }
    }
}

void fn_1_43D4(OMOBJ *obj)
{
    STAFF_BIRD *bird = lbl_1_bss_310;
    s16 i;
    for (i = 0; i < 13; i++, bird++) {
        bird->dir = rand8() % 2;
        bird->time = -frandmod(600);
        if (bird->dir == 0) {
            bird->pos.x = 1500.0f;
            bird->pos.y = frandmod(800) - 25;
            bird->pos.z = -200 - i * 100;
            Hu3DModelRotSet(obj->mdlId[i], 0.0f, -90.0f, 0.0f);
        } else {
            bird->pos.x = -1500.0f;
            bird->pos.y = frandmod(800) - 25;
            bird->pos.z = -200 - i * 100;
            Hu3DModelRotSet(obj->mdlId[i], 0.0f, 90.0f, 0.0f);
        }
        bird->speed = frandmod(8) + 2;
        Hu3DMotionSpeedSet(obj->mdlId[i], 1.0f + bird->speed / 10.0f);
    }
    obj->objFunc = fn_1_3E2C;
}

void fn_1_4668(OMOBJ *obj)
{
    HuVecF pos;
    float speed = 2.6f;
    s16 no = obj->work[0];
    if (obj->work[1] == 0) {
        obj->work[1] = 1;
        obj->work[2] = rand8() % 2;
        if (rand8() % 2 == 0) {
            Hu3DModelPosSet(obj->mdlId[no], 900.0f, frandmod(200) + 525, -500.0f);
        } else {
            Hu3DModelPosSet(obj->mdlId[no], 900.0f, -frandmod(200) + 125, -500.0f);
        }
        Hu3DModelPosGet(obj->mdlId[no], &pos);
        Hu3DModelRotSet(obj->mdlId[no], 0.0f, -90.0f, 0.0f);
        if (obj->work[2] == 1) {
            pos.x = -900.0f;
            Hu3DModelPosSetV(obj->mdlId[no], &pos);
            Hu3DModelRotSet(obj->mdlId[no], 0.0f, 90.0f, 0.0f);
        }
        Hu3DModelAttrReset(obj->mdlId[no], HU3D_ATTR_DISPOFF);
        lbl_1_bss_50.x = 0.1f * (frandmod(10) - 5);
        lbl_1_bss_50.y = 0.1f * (frandmod(10) - 5);
        lbl_1_bss_50.z = 0.1f * (frandmod(10) - 5);
    }
    if (obj->work[1] == 1) {
        Hu3DModelPosGet(obj->mdlId[no], &pos);
        if (obj->work[2] == 0) {
            pos.x -= speed;
        } else {
            pos.x += speed;
        }
        Hu3DModelPosSetV(obj->mdlId[no], &pos);
        if ((pos.x < -900.0f && obj->work[2] == 0) || (pos.x > 900.0f && obj->work[2] == 1)) {
            obj->work[1] = 0;
            obj->work[0]++;
            if (obj->work[0] >= 13) {
                obj->objFunc = NULL;
                obj->work[0] = 0;
            }
            Hu3DModelAttrSet(obj->mdlId[no], HU3D_ATTR_DISPOFF);
        }
        if (obj->work[0] >= 13) {
            Hu3DModelRotGet(obj->mdlId[no], &pos);
            pos.x += lbl_1_bss_50.x;
            pos.y += lbl_1_bss_50.y;
            pos.z += lbl_1_bss_50.z;
            Hu3DModelRotSetV(obj->mdlId[no], &pos);
        }
    }
}

void fn_1_4AF4(OMOBJ *obj)
{
    s16 i;
    omSetStatBit(obj, 0x100);
    for (i = 0; i < 13; i++) {
        obj->mdlId[i] = Hu3DModelCreateData(lbl_1_data_0[i][0]);
        obj->mtnId[i] = Hu3DJointMotionData(obj->mdlId[i], lbl_1_data_0[i][1]);
        Hu3DModelAttrSet(obj->mdlId[i], HU3D_ATTR_DISPOFF);
        Hu3DMotionShiftSet(obj->mdlId[i], obj->mtnId[i], 0.0f, 0.0f, HU3D_MOTATTR_LOOP);
    }
    obj->work[0] = 0;
    obj->work[1] = 0;
    obj->objFunc = NULL;
}

void fn_1_4C40(OMOBJ *obj)
{
    s16 i;
    if (obj) {
        for (i = 0; i < 13; i++) {
            Hu3DMotionKill(obj->mtnId[i]);
            Hu3DModelKill(obj->mdlId[i]);
        }
        omDelObjEx(lbl_1_bss_0, obj);
    }
    obj = NULL;
}

void fn_1_4CD0(void)
{
    fn_1_3A08(lbl_1_bss_4);
    fn_1_3BB0(lbl_1_bss_8);
    fn_1_3D8C(lbl_1_bss_C);
    fn_1_4C40(lbl_1_bss_10[0]);
    fn_1_9D14();
    fn_1_10B8();
    fn_1_F44();
}

/* @@PART2@@ */
/* stand-ins until the splice (part 2 owns these) */
void fn_1_9D14() { }
void fn_1_9E30(s16 no, HuVecF *pos, s16 mode) { }
void fn_1_A1F4(s16 no, HuVecF *pos, s16 mode) { }
void fn_1_A434(s16 no, HuVecF *pos, s16 mode) { }

/* @@END@@ */
