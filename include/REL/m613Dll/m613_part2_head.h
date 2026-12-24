#include "game/hu3d.h"
#include "game/charman.h"
#include "game/gamework.h"
#include "game/audio.h"
#include "game/pad.h"
#include "game/wipe.h"
#include "game/sprite.h"
#include "game/seqman.h"
#include "game/object.h"
#include "game/data.h"
#include "game/memory.h"
#include "game/objdll.h"
#include "math.h"
#include "humath.h"

#define PLAYER_MAX 4

typedef struct M613Player_s {
    s16 playerNo; //0x00
    s16 charNo; //0x02
    s16 padNo; //0x04
    s32 comF; //0x08
    s16 dif; //0x0C
    s16 state; //0x0E
    s32 unk10; //0x10
    HuVecF vel; //0x14
    HuVecF rotVel; //0x20
    s32 unk2C; //0x2C
    s32 unk30; //0x30
    s32 unk34; //0x34
    s16 mdlId; //0x38
    s16 motId[5]; //0x3A
    s16 motNo; //0x44
    HuVecF unk48; //0x48
    f32 unk54; //0x54
    s32 unk58; //0x58
    s16 unk5C; //0x5C
    s16 unk5E; //0x5E
    s16 unk60; //0x60
    HuVecF pos; //0x64
    HuVecF rot; //0x70
    f32 unk7C; //0x7C
    HuVecF unk80; //0x80
    HuVecF unk8C; //0x8C
    s8 stkX; //0x98
    s8 stkY; //0x99
    u16 btn; //0x9A
    u16 btnDown; //0x9C
    s32 unkA0; //0xA0
    HuVecF unkA4; //0xA4
    s16 unkB0; //0xB0
    s16 unkB2; //0xB2
    s16 unkB4; //0xB4
    s16 unkB6; //0xB6
} M613_PLAYER;

typedef struct M613Motion_s {
    s16 motNo; //0x00
    f32 shift; //0x04
    u32 attr; //0x08
} M613_MOTION;

typedef struct M613Camera_s {
    s32 bit; //0x00
    f32 fov; //0x04
    f32 near; //0x08
    f32 far; //0x0C
    f32 aspect; //0x10
    f32 vpX; //0x14
    f32 vpY; //0x18
    f32 vpW; //0x1C
    f32 vpH; //0x20
    f32 vpNearZ; //0x24
    f32 vpFarZ; //0x28
    HuVecF pos; //0x2C
    HuVecF up; //0x38
    HuVecF target; //0x44
} M613_CAMERA;

typedef struct M613CameraPos_s {
    HuVecF pos; //0x00
    HuVecF up; //0x0C
    HuVecF target; //0x18
} M613_CAMERA_POS;

typedef struct M613Gauge_s {
    s16 mdlId; //0x00
    s16 resultMdlId; //0x02
    s32 value; //0x04
    f32 height; //0x08
    s32 startValue; //0x0C
} M613_GAUGE;

int frandmod();

extern s16 lbl_1_bss_F8;
extern s32 lbl_1_bss_FC[PLAYER_MAX];
extern s32 lbl_1_bss_10C[PLAYER_MAX];
extern M613_PLAYER lbl_1_bss_11C[PLAYER_MAX];
extern HuVecF lbl_1_data_BC[PLAYER_MAX];
extern M613_MOTION lbl_1_data_FC[6];
extern s16 lbl_1_bss_125C;
extern s16 lbl_1_bss_125E;

/* Part 1's functions */
BOOL fn_1_0(HuVecF a, HuVecF b, f32 radiusA, f32 radiusB);
void fn_1_11F8(void);
void fn_1_18FC(void);
void fn_1_1A7C(void);
s16 fn_1_1D7C(void);
s16 fn_1_1D84(void);
s16 fn_1_1EF4(s16 x, s16 z);
void fn_1_1F54(s16 x, s16 z, HuVecF *pos);
s32 fn_1_20D0(HuVecF a, HuVecF b, HuVecF c, HuVecF d);
void fn_1_4208(void);
BOOL fn_1_4D38(s16 time);
void fn_1_5038(void);
void fn_1_5058(void);

/* This part's functions */
void fn_1_B4A8(void);
void fn_1_C2AC(void);
void fn_1_C4E4(s16 winF);
BOOL fn_1_C850(s16 time);
void fn_1_D0C8(void);
void fn_1_DE20(s16 no);
void fn_1_F048(void);
BOOL fn_1_F23C(s16 time);
void fn_1_F2A0(void);
void fn_1_F2A4(void);
void fn_1_F3C4(void);
void fn_1_F568(void);
void fn_1_F620(s16 no, s32 value);
void fn_1_F6E0(s16 no, HuVecF *pos);
void fn_1_F84C(void);
void fn_1_F850(void);
u8 fn_1_FA48(void);
void fn_1_FC40(void);
void fn_1_FE58(void);
void fn_1_10104(HU3D_MODEL *modelP, HU3D_PARTICLE *particleP, Mtx mtx);
void fn_1_1054C(HuVecF from, HuVecF to, s16 no, s32 value);
void fn_1_106C0(void);
void fn_1_10814(void);
void fn_1_10890(s16 mode, s16 frameNo);
void fn_1_109BC(s16 mode, s16 frameNo);
void fn_1_10A40(s16 mode, s16 frameNo);
void fn_1_10AB0(s16 mode, s16 frameNo);
void fn_1_10AF0(s16 mode, s16 frameNo);
void fn_1_10B2C(s16 mode, s16 frameNo);
void fn_1_10B88(s16 mode, s16 frameNo);
void fn_1_10BE0(s16 mode, s16 frameNo);
void fn_1_10C14(s16 mode, s16 frameNo);
void fn_1_10C48(s16 mode, s16 frameNo);
BOOL fn_1_10C5C(HuVecF *src, HuVecF *dst);
BOOL fn_1_10DB4(f32 *dst, f32 a, f32 b);
f64 fn_1_10E3C(f64 x, f64 y);

/* Part 1's bodies that this part inlines */
void fn_1_3C80(s16 no, s16 motNo)
{
    s16 mot;

    if (no < 0 || no >= PLAYER_MAX || motNo < 0 || motNo >= 6) {
        return;
    }
    if (motNo != lbl_1_bss_11C[no].motNo) {
        mot = lbl_1_data_FC[motNo].motNo;
        if (mot != -1) {
            if (lbl_1_data_FC[motNo].shift <= 1.0f) {
                CharMotionSet(lbl_1_bss_11C[no].charNo, lbl_1_bss_11C[no].motId[mot]);
                Hu3DModelAttrReset(lbl_1_bss_11C[no].mdlId, Hu3DModelMotionAttrGet(lbl_1_bss_11C[no].mdlId));
                CharModelAttrSet(lbl_1_bss_11C[no].charNo, lbl_1_data_FC[motNo].attr);
            } else {
                CharMotionShiftSet(lbl_1_bss_11C[no].charNo, lbl_1_bss_11C[no].motId[mot], 0.0f, lbl_1_data_FC[motNo].shift,
                    lbl_1_data_FC[motNo].attr);
            }
        }
        lbl_1_bss_11C[no].motNo = motNo;
    }
}

void fn_1_3EB0(s16 no)
{
    Mtx mtx;
    Mtx rot;
    HuVecF pos;

    PSMTXRotRad(mtx, 'x', MTXDegToRad(lbl_1_bss_11C[no].rot.x));
    PSMTXRotRad(rot, 'y', MTXDegToRad(lbl_1_bss_11C[no].rot.y));
    PSMTXConcat(rot, mtx, mtx);
    PSMTXRotRad(rot, 'z', MTXDegToRad(lbl_1_bss_11C[no].rot.z));
    PSMTXConcat(rot, mtx, mtx);
    PSMTXMultVecSR(mtx, &lbl_1_bss_11C[no].unk48, &pos);
    PSVECAdd(&lbl_1_bss_11C[no].pos, &pos, &pos);
    Hu3DModelPosSetV(lbl_1_bss_11C[no].mdlId, &pos);
}

void fn_1_3FFC(HuVecF src, HuVecF *dst, f32 rotX, f32 rotY, f32 rotZ)
{
    Mtx mtx;
    Mtx rot;

    PSMTXRotRad(mtx, 'x', MTXDegToRad(rotX));
    PSMTXRotRad(rot, 'y', MTXDegToRad(rotY));
    PSMTXConcat(rot, mtx, mtx);
    PSMTXRotRad(rot, 'z', MTXDegToRad(rotZ));
    PSMTXConcat(rot, mtx, mtx);
    PSMTXMultVecSR(mtx, &src, dst);
}

void fn_1_40BC(HuVecF a, HuVecF b, HuVecF c, HuVecF d, HuVecF *dst)
{
    HuVecF ab;
    HuVecF ad;
    f32 u;
    f32 v;

    dst->x = dst->y = dst->z = 0.0f;
    PSVECSubtract(&b, &a, &ab);
    PSVECSubtract(&d, &a, &ad);
    u = frandmod(10) / 10.0f;
    v = frandmod(10) / 10.0f;
    PSVECScale(&ab, &ab, u);
    PSVECScale(&ad, &ad, v);
    PSVECAdd(&a, &ab, &a);
    PSVECAdd(&a, &ad, dst);
}

