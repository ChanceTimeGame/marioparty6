#define _MATH_H
#include "REL/m676Dll/m676.h"
#include "string.h"

#define M_PI 3.141592653589793

double cos(double x);
double sin(double x);
double fmod(double x, double y);

static inline float fmodf(float x, float m)
{
    return (float)fmod((double)x, (double)m);
}

#include "datadir_enum.h"

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

/* CodeWarrior emits .bss in reverse definition order. */
OMOBJMAN *lbl_1_bss_19C;
s32 lbl_1_bss_198;
s32 lbl_1_bss_194;
s32 lbl_1_bss_190;
s32 lbl_1_bss_18C;
s32 lbl_1_bss_188;
s32 lbl_1_bss_184;
s32 lbl_1_bss_180;
s32 lbl_1_bss_17C;
s32 lbl_1_bss_178;
s16 lbl_1_bss_170[4];
s16 lbl_1_bss_168[4];
s16 lbl_1_bss_160[4];
s16 lbl_1_bss_158[4];
s16 lbl_1_bss_150[4];
s32 lbl_1_bss_14C;
s32 lbl_1_bss_148;
s32 lbl_1_bss_144;
M676_SPHERE lbl_1_bss_4[20];
MGTIMER *lbl_1_bss_0;

OM_CAMERA_VIEW lbl_1_data_0[2] = {
    { { -175.0f, 4800.0f, -43.0f }, { 0.0f, 0.0f, 0.0f }, 2345.0f },
    { { 0.0f, -500.0f, 4800.0f }, { -43.0f, 0.0f, 0.0f }, 2500.0f },
};
HuVecF lbl_1_data_38 = { 0.0f, 800.0f, 0.0f };
HuVecF lbl_1_data_44 = { 0.0f, 0.0f, 0.0f };
GXColor lbl_1_data_50 = { 0xFF, 0xFF, 0xFF, 0xFF };
M676_FOG lbl_1_data_54[2] = {
    { 0, 1, 0, 20.0f, 10000.0f, { 0xC0, 0xC0, 0xC0, 0x00 } },
    { -1 },
};
M676_SNDPARAM lbl_1_data_84[2] = {
    { 0xFFFF, 32, 96, 32, 64, 110, 2400.0f, 1900.0f, 1400.0f },
    { 0 },
};
MGSEQ_PARAM lbl_1_data_CC = {
    0,
    0,
    fn_1_348,
    fn_1_384,
    fn_1_5B0,
    fn_1_648,
    fn_1_748,
    fn_1_7DC,
    fn_1_8D0,
    fn_1_9E8,
    fn_1_A20,
};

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
    s32 dataNum;

    lbl_1_bss_190 = -1;
    lbl_1_bss_18C = -1;
    lbl_1_bss_188 = 0;
    lbl_1_bss_180 = 0;
    lbl_1_bss_184 = 0;
    lbl_1_bss_14C = 0;
    lbl_1_bss_148 = 0;
    lbl_1_bss_178 = 0;
    lbl_1_bss_144 = 0;
    for (i = 0; i < 4; i++) {
        lbl_1_bss_170[i] = 0;
        lbl_1_bss_150[i] = 0;
    }
    lbl_1_bss_19C = omInitObjMan(120, 0x2000);
    omGameSysInit(lbl_1_bss_19C);
    MgSeqCreate(&lbl_1_data_CC);
    MgSeqModeHookAdd(4, fn_1_5E8);
    lbl_1_bss_0 = MgTimerCreate(MGTIMER_TYPE_NORMAL);
    MgTimerParamSet(lbl_1_bss_0, 600, 0, 0);
    fn_1_16A0(lbl_1_bss_19C);
    fn_1_1768(lbl_1_bss_19C, &lbl_1_data_38, &lbl_1_data_44, &lbl_1_data_50);
    fn_1_18C8();
    Hu3DBGColorSet(0, 0, 0);
    fn_1_1E50(lbl_1_bss_19C, 1, 45.0f, 20.0f, 4000.0f, 2000.0f, lbl_1_data_0);
    dataNum = fn_1_1480(0);
    fn_1_2EF8(1, HuDataSelHeapReadNum(dataNum, HU_MEMNUM_OVL, HEAP_MODEL));
    fn_1_2AAC(fn_1_BA8);
    fn_1_3A1C(lbl_1_bss_19C, lbl_1_data_84);
    fn_1_11F34(lbl_1_bss_19C);
    fn_1_126A4(lbl_1_bss_19C);
    fn_1_5A10(lbl_1_bss_19C);
    fn_1_88C0(lbl_1_bss_19C);
    fn_1_1033C(lbl_1_bss_19C);
}

void fn_1_348(s16 mode, s16 frameNo)
{
    if (!fn_1_A4C(mode, frameNo)) {
        MgSeqModeNext();
    }
}

void fn_1_384(s16 mode, s16 frameNo)
{
    if (fn_1_A4C(mode, frameNo)) {
        return;
    }
    if (frameNo == 0) {
        lbl_1_bss_198 = 0;
    }
    if (lbl_1_bss_190 == -1 && frameNo >= 18) {
        lbl_1_bss_190 = HuAudBGMPlay(89);
        lbl_1_bss_18C = HuAudFXPlay(2230);
    }
    switch (lbl_1_bss_198) {
        case 0:
            lbl_1_bss_198++;
            lbl_1_bss_194 = 0;
            MgSeqModeChangeOff();
            break;
        case 1:
            if (++lbl_1_bss_194 < 60) {
                break;
            }
            if (fn_1_F7BC()) {
                break;
            }
            lbl_1_bss_198++;
            lbl_1_bss_194 = 0;
            lbl_1_bss_14C = 1;
        case 2:
            if (lbl_1_bss_188 && lbl_1_bss_18C != -1) {
                HuAudFXFadeOut(lbl_1_bss_18C, 1000);
                lbl_1_bss_18C = -1;
            }
            if (!lbl_1_bss_148) {
                break;
            }
            lbl_1_bss_198++;
            lbl_1_bss_194 = 0;
        case 3:
            if (++lbl_1_bss_194 >= 30) {
                MgSeqModeNext();
            }
            break;
    }
}

void fn_1_5B0(s16 mode, s16 frameNo)
{
    if (fn_1_A4C(mode, frameNo)) {
        return;
    }
}

void fn_1_5E8(s16 mode, s16 frameNo)
{
    if (!fn_1_A4C(mode, frameNo)) {
        fn_1_12590();
        MgTimerModeOnSet(lbl_1_bss_0, 1);
        lbl_1_bss_178 = 1;
    }
}

void fn_1_648(s16 mode, s16 frameNo)
{
    if (fn_1_A4C(mode, frameNo)) {
        return;
    }
    if (lbl_1_bss_0 != NULL) {
        if (MgTimerDoneCheck(lbl_1_bss_0)) {
            fn_1_871C();
            lbl_1_bss_178 = 0;
        }
        if (fn_1_F828()) {
            if (lbl_1_bss_0 != NULL) {
                MgTimerKill(lbl_1_bss_0);
                lbl_1_bss_0 = NULL;
            }
            lbl_1_bss_178 = 0;
        }
    }
    if (fn_1_F8B4()) {
        MgSeqModeNext();
        return;
    }
    if (frameNo > 3600) {
        MgSeqModeNext();
        return;
    }
}

void fn_1_748(s16 mode, s16 frameNo)
{
    if (!fn_1_A4C(mode, frameNo) && frameNo == 0) {
        if (lbl_1_bss_190 != -1) {
            HuAudSStreamFadeOut(lbl_1_bss_190, 100);
            lbl_1_bss_190 = -1;
        }
        lbl_1_bss_17C = 1;
    }
}

void fn_1_7DC(s16 mode, s16 frameNo)
{
    s32 i;

    if (fn_1_A4C(mode, frameNo)) {
        return;
    }
    if (frameNo == 0) {
        lbl_1_bss_198 = 0;
        for (i = 0; i < 4; i++) {
            if (fn_1_125E4(i)) {
                lbl_1_bss_168[i] = lbl_1_bss_158[i];
            } else {
                lbl_1_bss_168[i] = -1;
            }
        }
    }
    if (lbl_1_bss_180 == 0 && frameNo >= 120) {
        MgSeqModeNext();
        return;
    }
}

void fn_1_8D0(s16 mode, s16 frameNo)
{
    s32 i;
    s32 winF;
    s16 bonus;
    s32 coin;

    if (!fn_1_A4C(mode, frameNo) && frameNo == 0) {
        winF = FALSE;
        for (i = 0; i < 4; i++) {
            if (lbl_1_bss_168[i] >= 0) {
                coin = GwPlayer[i].mgCoinBonus;
                bonus = coin + fn_1_125E4(i);
                if (!_CheckFlag(0x1000F)) {
                    GwPlayer[i].mgCoinBonus = bonus;
                }
            }
        }
        for (i = 0; i < 4; i++) {
            if (fn_1_125E4(i)) {
                winF = TRUE;
            }
        }
        if (winF) {
            HuAudJinglePlay(67);
        } else {
            HuAudJinglePlay(69);
        }
    }
}

void fn_1_9E8(s16 mode, s16 frameNo)
{
    if (fn_1_A4C(mode, frameNo)) {
        return;
    }
}

void fn_1_A20(s16 mode, s16 frameNo)
{
    fn_1_89F0();
    fn_1_5B2C();
    fn_1_11FBC();
    fn_1_11FBC();
}

s32 fn_1_A4C(s16 mode, s16 frameNo)
{
    fn_1_AD4();
    return 0;
}

/* Adds a sphere for the camera to keep in view (fn_1_BA8). */
void fn_1_A70(float x, float y, float z, float radius)
{
    M676_SPHERE *sphere;

    if (lbl_1_bss_144 < 20) {
        sphere = &lbl_1_bss_4[lbl_1_bss_144++];
        sphere->pos.x = x;
        sphere->pos.y = y;
        sphere->pos.z = z;
        sphere->radius = radius;
    }
}

void fn_1_AD4(void)
{
    lbl_1_bss_144 = 0;
}

void fn_1_AE8(OM_CAMERA_VIEW *a, OM_CAMERA_VIEW *b, OM_CAMERA_VIEW *out, float t)
{
    fn_1_5698(&a->center, &b->center, t, &out->center);
    out->rot.x = fn_1_52C0(a->rot.x, b->rot.x, t);
    out->rot.y = fn_1_52C0(a->rot.y, b->rot.y, t);
    out->rot.z = fn_1_52C0(a->rot.z, b->rot.z, t);
    out->zoom = a->zoom + t * (b->zoom - a->zoom);
}

void fn_1_BA8(OMOBJ *obj, s32 bit, u32 no)
{
    M676_CAMWORK *work;
    M676_CAMERA *cam;
    OM_CAMERA_VIEW *view;
    OM_CAMERA_VIEW *target;
    float t;
    float dist;
    Mtx mtx;
    Mtx rotX;
    Mtx rotY;
    Mtx rotZ;
    M676_FIT fit = { { 0.0f, 0.0f, -1.0f }, { 0.0f, 1.0f, 0.0f }, 45.0f, 576, 480, 16, 40 };
    HuVecF pos;
    HuVecF ofs;

    work = obj->data;
    cam = &work->cam[no];
    view = &cam->view;
    target = &cam->viewTarget;
    switch (cam->state) {
        case 0:
            cam->state++;
            cam->time = 0;
            cam->rate = 0.05f;
            fn_1_2FB0(1);
            *view = lbl_1_data_0[1];
        case 1:
            if (!lbl_1_bss_14C) {
                break;
            }
            cam->state++;
            cam->time = 0;
        case 2:
            t = (1.0 / 240.0) * (float)cam->time;
            t = 0.5 + -0.5 * cos(M_PI * (180.0 * t) / 180.0);
            fn_1_AE8(&lbl_1_data_0[1], target, view, t);
            if (cam->time == 210) {
                lbl_1_bss_188 = 1;
            }
            if (++cam->time < 240) {
                break;
            }
            cam->state++;
            cam->time = 0;
            lbl_1_bss_148 = 1;
            *view = *target;
        case 3:
            if (!fn_1_15E0()) {
                break;
            }
            cam->state++;
            cam->time = 0;
        case 4:
            if (++cam->time < 90) {
                break;
            }
            cam->state++;
            cam->time = 0;
            cam->swayAngle = 0.0f;
            cam->sway = 0.0f;
            cam->rate = 0.05f;
        case 5:
            if (MgSeqModeGet() == 7) {
                cam->state++;
                cam->time = 0;
                *target = *view;
                break;
            }
            if (fn_1_FD64() < 4800.0) {
                cam->sway += 0.01 * (1.0 - cam->sway);
                view->rot.x = fn_1_52C0(view->rot.x, -60.0f, 0.1 * cam->rate);
            } else {
                cam->sway += 0.02 * -cam->sway;
                view->rot.x = fn_1_52C0(view->rot.x, -43.0f, 0.1 * cam->rate);
            }
            cam->swayAngle = fmodf(0.5f + cam->swayAngle, 360.0);
            view->rot.y = cam->sway * (45.0 * sin(M_PI * cam->swayAngle / 180.0));
            fit.fov = MTXDegToRad(cam->fov);
            PSMTXRotRad(rotX, 'x', MTXDegToRad(view->rot.x));
            PSMTXRotRad(rotY, 'y', MTXDegToRad(view->rot.y));
            PSMTXRotRad(rotZ, 'z', MTXDegToRad(view->rot.z));
            PSMTXConcat(rotY, rotX, rotX);
            PSMTXConcat(rotX, rotZ, mtx);
            PSMTXMultVecSR(mtx, &fit.dir, &fit.dir);
            PSMTXMultVecSR(mtx, &fit.up, &fit.up);
            dist = fn_1_34D4(&fit, lbl_1_bss_4, lbl_1_bss_144, &pos);
            PSVECScale(&fit.dir, &ofs, dist);
            PSVECAdd(&pos, &ofs, &pos);
            view->center.x += cam->rate * (pos.x - view->center.x);
            view->center.y += cam->rate * (pos.y - view->center.y);
            view->center.z += cam->rate * (pos.z - view->center.z);
            view->zoom += cam->rate * (dist - view->zoom);
            break;
        case 6:
            t = (1.0 / 60.0) * (float)cam->time;
            t = sin(M_PI * (90.0 * t) / 180.0);
            fn_1_AE8(target, &lbl_1_data_0[1], view, t);
            if (++cam->time < 60) {
                break;
            }
            cam->state++;
            cam->time = 0;
            *view = lbl_1_data_0[1];
            break;
    }
    fn_1_28BC(work->bits, fn_1_2E90(), &view->center, work->shadowFov, 1200.0f);
    Hu3DShadowColSet(0, 0, 64);
    Hu3DShadowMultiTPLvlSet(0.6f, bit);
}

s32 fn_1_1480(s32 fileNo)
{
    return fileNo + DATA_m676;
}

s32 fn_1_1488(void)
{
    return lbl_1_bss_184;
}

s32 fn_1_1498(void)
{
    return lbl_1_bss_178;
}

s32 fn_1_14A8(void)
{
    if (lbl_1_bss_0 != NULL) {
        return MgTimerValueGet(lbl_1_bss_0);
    }
    return 0;
}

s32 fn_1_14F4(s32 playerNo)
{
    return lbl_1_bss_168[playerNo];
}

/* Retail bug: no return when no player matches (returns no). */
s32 fn_1_150C(u32 no)
{
    s32 i;
    s32 result;

    for (i = 0; i < 4; i++) {
        if (no == lbl_1_bss_160[i]) {
            if (lbl_1_bss_168[i] >= 0) {
                result = 1;
            } else {
                result = -1;
            }
            return result;
        }
    }
}

void fn_1_1588(u32 playerNo, s32 no, s32 charNo)
{
    playerNo &= 3;
    lbl_1_bss_160[playerNo] = no;
    lbl_1_bss_158[playerNo] = charNo;
}

void fn_1_15C0(u32 playerNo)
{
    playerNo &= 3;
    lbl_1_bss_150[playerNo] = 1;
}

s32 fn_1_15E0(void)
{
    s32 i;

    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_150[i] == 0) {
            return 0;
        }
    }
    return 1;
}

void fn_1_1630(u32 playerNo)
{
    playerNo &= 3;
    lbl_1_bss_170[playerNo] = 1;
}

s32 fn_1_1650(void)
{
    s32 i;

    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_170[i] == 0) {
            return 0;
        }
    }
    return 1;
}
