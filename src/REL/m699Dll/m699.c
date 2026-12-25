#include "REL/m699Dll/m699.h"
#include "math.h"
#include "string.h"

#include "datadir_enum.h"

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

/* CodeWarrior emits .bss in reverse definition order. */
OMOBJMAN *lbl_1_bss_188;
s32 lbl_1_bss_184;
s32 lbl_1_bss_180;
s32 lbl_1_bss_17C;
s32 lbl_1_bss_178;
s32 lbl_1_bss_174;
s32 lbl_1_bss_170;
s32 lbl_1_bss_16C;
s32 lbl_1_bss_168;
s32 lbl_1_bss_164;
s16 lbl_1_bss_15C[4];
s16 lbl_1_bss_154[4];
s16 lbl_1_bss_14C[4];
s16 lbl_1_bss_144[4];
s32 lbl_1_bss_140;
M699_SPHERE lbl_1_bss_0[20];

OM_CAMERA_VIEW lbl_1_data_0 = { { 0.0f, -100.0f, -1400.0f }, { -8.2f, 0.0f, 0.0f }, 2000.0f };
HuVecF lbl_1_data_1C = { 0.0f, 800.0f, 0.0f };
HuVecF lbl_1_data_28 = { 0.0f, 0.0f, 0.0f };
GXColor lbl_1_data_34 = { 0xFF, 0xFF, 0xFF, 0xFF };
M699_FOG lbl_1_data_38[2] = {
    { 0, 1, 0, 20.0f, 10000.0f, { 0xC0, 0xC0, 0xC0, 0x00 } },
    { -1 },
};
M699_SNDPARAM lbl_1_data_68[2] = {
    { 0xFFFF, 32, 96, 32, 64, 110, 3400.0f, 2400.0f, 1700.0f },
    { 0 },
};
MGSEQ_PARAM lbl_1_data_B0 = {
    0,
    1,
    fn_1_288,
    fn_1_2C4,
    fn_1_3A4,
    fn_1_430,
    fn_1_478,
    fn_1_50C,
    fn_1_680,
    fn_1_6B8,
    fn_1_6F0,
};
HuVecF lbl_1_data_D8 = { 0.3f, -1.0f, -0.2f };

int _prolog(void)
{
    const VoidFunc *ctors = _ctors;
    while (*ctors != 0) {
        (**ctors)();
        ctors++;
    }
    ObjectSetup();
    return 0;
}

void _epilog(void)
{
    const VoidFunc *dtors = _dtors;
    while (*dtors != 0) {
        (**dtors)();
        dtors++;
    }
}

void ObjectSetup(void)
{
    s32 i;

    lbl_1_bss_184 = 0;
    lbl_1_bss_17C = 0;
    lbl_1_bss_178 = -1;
    lbl_1_bss_16C = -1;
    lbl_1_bss_140 = 0;
    fn_1_10E0(0);
    for (i = 0; i < 4; i++) {
        lbl_1_bss_15C[i] = 0;
    }
    lbl_1_bss_188 = omInitObjMan(120, 0x2000);
    omGameSysInit(lbl_1_bss_188);
    MgSeqCreate(&lbl_1_data_B0);
    MgSeqModeHookAdd(4, fn_1_3F8);
    fn_1_12B8(lbl_1_bss_188);
    fn_1_1380(lbl_1_bss_188, &lbl_1_data_1C, &lbl_1_data_28, &lbl_1_data_34);
    fn_1_14E0();
    fn_1_1A68(lbl_1_bss_188, 1, 45.0f, 20.0f, 13000.0f, 0.0f, &lbl_1_data_0);
    fn_1_26B4(fn_1_8EC);
    fn_1_3624(lbl_1_bss_188, lbl_1_data_68);
    fn_1_191B0(lbl_1_bss_188);
    fn_1_1B6E4(lbl_1_bss_188);
    fn_1_5760(lbl_1_bss_188);
    fn_1_FD3C(lbl_1_bss_188);
    fn_1_15010(lbl_1_bss_188);
}

void fn_1_288(s16 mode, s16 frameNo)
{
    if (!fn_1_71C(mode, frameNo)) {
        MgSeqModeNext();
    }
}

void fn_1_2C4(s16 mode, s16 frameNo)
{
    if (fn_1_71C(mode, frameNo)) {
        return;
    }
    if (frameNo == 0) {
        lbl_1_bss_180 = 0;
    }
    if (lbl_1_bss_178 == -1 && frameNo >= 18) {
        lbl_1_bss_178 = HuAudBGMPlay(80);
    }
    switch (lbl_1_bss_180) {
        case 0:
            if (fn_1_10C0() == 1) {
                lbl_1_bss_180++;
                MgSeqModeNext();
            }
            break;
        case 1:
            break;
    }
}

void fn_1_3A4(s16 mode, s16 frameNo)
{
    if (!fn_1_71C(mode, frameNo) && frameNo == 0) {
        fn_1_1098(180);
    }
}

void fn_1_3F8(s16 mode, s16 frameNo)
{
    if (fn_1_71C(mode, frameNo)) {
        return;
    }
}

void fn_1_430(s16 mode, s16 frameNo)
{
    if (!fn_1_71C(mode, frameNo) && !fn_1_1B690()) {
        MgSeqModeNext();
    }
}

void fn_1_478(s16 mode, s16 frameNo)
{
    if (!fn_1_71C(mode, frameNo) && frameNo == 0) {
        fn_1_10E0(7);
        if (lbl_1_bss_178 != -1) {
            HuAudSStreamFadeOut(lbl_1_bss_178, 100);
            lbl_1_bss_178 = -1;
        }
        fn_1_1098(180);
    }
}

void fn_1_50C(s16 mode, s16 frameNo)
{
    s32 i;
    s32 score0;
    s32 score1;
    u16 result;

    if (fn_1_71C(mode, frameNo)) {
        return;
    }
    if (frameNo == 0) {
        score0 = fn_1_1B650(0);
        score1 = fn_1_1B650(1);
        for (i = 0; i < 4; i++) {
            lbl_1_bss_154[i] = -1;
            if ((score0 > score1 && lbl_1_bss_14C[i] == 0) || (score0 < score1 && lbl_1_bss_14C[i] == 1)) {
                lbl_1_bss_154[i] = lbl_1_bss_144[i];
            }
        }
        result = MgSeqWinnerSet(lbl_1_bss_154[0], lbl_1_bss_154[1], lbl_1_bss_154[2], lbl_1_bss_154[3]);
    }
    if (lbl_1_bss_17C == 0 && frameNo >= 120) {
        MgSeqModeNext();
    }
}

void fn_1_680(s16 mode, s16 frameNo)
{
    if (fn_1_71C(mode, frameNo)) {
        return;
    }
}

void fn_1_6B8(s16 mode, s16 frameNo)
{
    if (fn_1_71C(mode, frameNo)) {
        return;
    }
}

void fn_1_6F0(s16 mode, s16 frameNo)
{
    fn_1_FE6C();
    fn_1_5958();
    fn_1_1B76C();
    fn_1_19238();
}

s32 fn_1_71C(s16 mode, s16 frameNo)
{
    fn_1_7C0();
    lbl_1_bss_170++;
    return 0;
}

/* Adds a sphere for the camera to keep in view (fn_1_8EC). */
void fn_1_75C(float x, float y, float z, float radius)
{
    M699_SPHERE *sphere;

    if (lbl_1_bss_140 < 20) {
        sphere = &lbl_1_bss_0[lbl_1_bss_140++];
        sphere->pos.x = x;
        sphere->pos.y = y;
        sphere->pos.z = z;
        sphere->radius = radius;
    }
}

void fn_1_7C0(void)
{
    lbl_1_bss_140 = 0;
    fn_1_75C(0.0f, 0.0f, 600.0f, 0.0f);
    fn_1_75C(0.0f, 2000.0f, -6000.0f, 0.0f);
}

void fn_1_8EC(OMOBJ *obj, s32 bit, u32 no)
{
    M699_CAMWORK *work = obj->data;
    M699_CAMERA *cam = &work->cam[no];
    OM_CAMERA_VIEW *view = &cam->view;
    OM_CAMERA_VIEW *target = &cam->viewTarget;
    float dist;
    float t;
    Mtx mtx;
    Mtx rotX;
    Mtx rotY;
    Mtx rotZ;
    M699_FIT fit = { { 0.0f, 0.0f, -1.0f }, { 0.0f, 1.0f, 0.0f }, 45.0f, 576, 480, 16, 40 };
    HuVecF pos;
    HuVecF ofs;

    switch (cam->state) {
        case 0:
            cam->state++;
            cam->time = 0;
            cam->rate = 0.02f;
            fn_1_2A48(&lbl_1_data_D8);
        case 1:
            if (++cam->time < 90) {
                break;
            }
            cam->state++;
            cam->time = 0;
        case 2:
            fit.fov = MTXDegToRad(cam->fov);
            PSMTXRotRad(rotX, 'x', MTXDegToRad(view->rot.x));
            PSMTXRotRad(rotY, 'y', MTXDegToRad(view->rot.y));
            PSMTXRotRad(rotZ, 'z', MTXDegToRad(view->rot.z));
            PSMTXConcat(rotY, rotX, rotX);
            PSMTXConcat(rotX, rotZ, mtx);
            PSMTXMultVecSR(mtx, &fit.dir, &fit.dir);
            PSMTXMultVecSR(mtx, &fit.up, &fit.up);
            dist = fn_1_30DC(&fit, lbl_1_bss_0, lbl_1_bss_140, &pos);
            PSVECScale(&fit.dir, &ofs, dist);
            PSVECAdd(&pos, &ofs, &pos);
            view->center.x += 0.3 * cam->rate * (pos.x - view->center.x);
            view->center.y += 0.3 * cam->rate * (pos.y - view->center.y);
            view->center.z += 0.3 * cam->rate * (pos.z - view->center.z);
            view->zoom += 0.3 * cam->rate * (dist - view->zoom);
            if ((cam->rate += 0.02) > 1.0) {
                cam->rate = 1.0f;
            }
            if (fn_1_10C0() == 5) {
                cam->state++;
                cam->time = 0;
                cam->rate = 0.5f;
                cam->goal = *fn_1_14778(fn_1_14F80() ^ 1);
            }
            break;
        case 3:
            view->center.x += 0.3 * cam->rate * (cam->goal.x - view->center.x);
            view->center.y += 0.3 * cam->rate * (cam->goal.y - view->center.y);
            view->center.z += 0.3 * cam->rate * (cam->goal.z - view->center.z);
            view->zoom += (1200.0 - view->zoom) * (0.3 * cam->rate);
            if (cam->time < 30) {
                t = (float)cam->time / 30.0;
                fn_1_190C8(0.5 - 0.5 * t, 0.7 + 0.3 * (1.0 - t));
            } else {
                fn_1_190C8(0.0f, 0.7f);
            }
            if (++cam->time >= 90) {
                cam->state--;
                cam->time = 0;
                cam->rate = 0.1f;
                fn_1_190C8(0.0f, 1.0f);
            }
            break;
    }
    pos = view->center;
    pos.z = 0.0f;
    fn_1_24C4(work->bits, fn_1_2A98(), &pos, work->shadowFov, 1500.0f);
}

/* Turns the background sound down for a while (fn_1_1098) and up again. */
void fn_1_EF0(void)
{
    s32 vol;

    if (lbl_1_bss_16C == -1) {
        return;
    }
    if (lbl_1_bss_168 > 0) {
        lbl_1_bss_168--;
    }
    if (lbl_1_bss_164 > 0) {
        lbl_1_bss_164--;
    }
    if (lbl_1_bss_168 == 0) {
        HuAudFXVolSet(lbl_1_bss_16C, 84);
        return;
    }
    if (lbl_1_bss_164 != 0) {
        vol = 127 - (s32)((43.0 / 18.0) * lbl_1_bss_164);
    } else {
        vol = (s32)((43.0 / 60.0) * lbl_1_bss_168) + 84;
    }
    if (vol < 84) {
        vol = 84;
    }
    if (vol > 127) {
        vol = 127;
    }
    HuAudFXVolSet(lbl_1_bss_16C, vol);
}

void fn_1_1098(s32 time)
{
    lbl_1_bss_168 = time;
    lbl_1_bss_164 = 18;
}

s32 fn_1_10B8(s32 fileNo)
{
    return fileNo + DATA_m699;
}

s32 fn_1_10C0(void)
{
    return lbl_1_bss_174;
}

s32 fn_1_10D0(void)
{
    return lbl_1_bss_170;
}

void fn_1_10E0(s32 mode)
{
    lbl_1_bss_174 = mode;
    lbl_1_bss_170 = 0;
}

s32 fn_1_1100(void)
{
    return fn_1_1B690() / 60;
}

s32 fn_1_113C(s32 playerNo)
{
    return lbl_1_bss_154[playerNo];
}

/* 1 won, -1 lost, 0 a draw. Retail bug: no return when no player matches (returns no). */
s32 fn_1_1154(u32 no)
{
    s32 i;
    s32 result;

    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_154[i] >= 0) {
            break;
        }
    }
    if (i >= 4) {
        return 0;
    }
    for (i = 0; i < 4; i++) {
        if (no == lbl_1_bss_14C[i]) {
            if (lbl_1_bss_154[i] >= 0) {
                result = 1;
            } else {
                result = -1;
            }
            return result;
        }
    }
}

void fn_1_1210(u32 playerNo, s32 no, s32 charNo)
{
    playerNo &= 3;
    lbl_1_bss_14C[playerNo] = no;
    lbl_1_bss_144[playerNo] = charNo;
}

void fn_1_1248(u32 playerNo)
{
    playerNo &= 3;
    lbl_1_bss_15C[playerNo] = 1;
}

s32 fn_1_1268(void)
{
    s32 i;

    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_15C[i] == 0) {
            return 0;
        }
    }
    return 1;
}
