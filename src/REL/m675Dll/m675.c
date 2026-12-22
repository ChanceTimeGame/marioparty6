/* @@HEAD@@ */
#define _MATH_H
#include "REL/m675Dll/m675.h"
#include "string.h"

#include "datadir_enum.h"

#define M_PI 3.141592653589793

double cos(double x);
double sin(double x);
double tan(double x);
double atan2(double y, double x);
double fmod(double x, double y);

#pragma cplusplus on
extern inline float sqrtf(float x)
{
    volatile float y;
    if (x > 0.0f) {
        double guess = __frsqrte((double)x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        y = (float)(x * guess);
        return y;
    }
    return x;
}
#pragma cplusplus reset

extern inline double fabs(double x)
{
    return __fabs(x);
}

static inline float fmodf(float x, float m)
{
    return (float)fmod((double)x, (double)m);
}

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

OMOBJMAN *lbl_1_bss_40;
s32 lbl_1_bss_3C;
s32 lbl_1_bss_38;
s32 lbl_1_bss_34;
s32 lbl_1_bss_30;
s32 lbl_1_bss_2C;
s32 lbl_1_bss_28;
s32 lbl_1_bss_24;
s16 lbl_1_bss_1C[4];
s16 lbl_1_bss_14[4];
s16 lbl_1_bss_C[4];
s16 lbl_1_bss_4[4];
s32 lbl_1_bss_0;

OM_CAMERA_VIEW lbl_1_data_0 = { { 0.0f, 500.0f, 0.0f }, { -5.0f, 0.0f, 0.0f }, 2000.0f };
HuVecF lbl_1_data_1C = { 0.0f, 800.0f, 0.0f };
HuVecF lbl_1_data_28 = { 0.0f, 0.0f, 0.0f };
GXColor lbl_1_data_34 = { 0xFF, 0xFF, 0xFF, 0xFF };
M675_FOG lbl_1_data_38[2] = {
    { 0, 1, 0, 20.0f, 10000.0f, { 0xC0, 0xC0, 0xC0, 0x00 } },
    { -1 },
};
M675_SNDPARAM lbl_1_data_68[2] = {
    { 0xFFFF, 32, 96, 32, 64, 110, 2400.0f, 1900.0f, 1400.0f },
    { 0 },
};
MGSEQ_PARAM lbl_1_data_B0 = {
    15,
    1,
    fn_1_2D4,
    fn_1_310,
    fn_1_4AC,
    fn_1_520,
    fn_1_57C,
    fn_1_610,
    fn_1_6F4,
    fn_1_80C,
    fn_1_890,
};
HuVecF lbl_1_data_D8 = { 0.0f, 200.0f, 500.0f };
HuVecF lbl_1_data_E4 = { 0.1f, -1.0f, -0.35f };

OMOBJ *lbl_1_bss_2D8;
OMOBJ *lbl_1_bss_2D4;
OMOBJ *lbl_1_bss_2D0;
OMOBJ *lbl_1_bss_2CC;
OMOBJ *lbl_1_bss_2C8;
s32 lbl_1_bss_188[80];
s32 lbl_1_bss_48[80];

HuVecF lbl_1_data_F0 = { 0.0f, -1.0f, 0.0f };
GXColor lbl_1_data_FC = { 0, 0, 0, 0 };

/* @@PART1@@ */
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

    lbl_1_bss_34 = -1;
    lbl_1_bss_30 = -1;
    lbl_1_bss_28 = 0;
    lbl_1_bss_2C = 0;
    lbl_1_bss_0 = 0;
    for (i = 0; i < 4; i++) {
        lbl_1_bss_1C[i] = 0;
    }
    lbl_1_bss_40 = omInitObjMan(120, 0x2000);
    omGameSysInit(lbl_1_bss_40);
    MgSeqCreate(&lbl_1_data_B0);
    MgSeqModeHookAdd(4, fn_1_4E4);
    fn_1_BBC(lbl_1_bss_40);
    fn_1_C84(lbl_1_bss_40, &lbl_1_data_1C, &lbl_1_data_28, &lbl_1_data_34);
    Hu3DBGColorSet(0, 0, 0);
    fn_1_136C(lbl_1_bss_40, 1, 45.0f, 20.0f, 4000.0f, 0.0f, &lbl_1_data_0);
    dataNum = fn_1_A38(0);
    fn_1_2414(1, HuDataSelHeapReadNum(dataNum, HU_MEMNUM_OVL, HEAP_MODEL));
    fn_1_1FC8(fn_1_95C);
    fn_1_2F38(lbl_1_bss_40, lbl_1_data_68);
    fn_1_E9A8(lbl_1_bss_40);
    fn_1_F118(lbl_1_bss_40);
    fn_1_4F2C(lbl_1_bss_40);
    fn_1_7554(lbl_1_bss_40);
    fn_1_D638(lbl_1_bss_40);
    for (i = 0; i < 10; i++) {
        HuPrcVSleep();
    }
}

void fn_1_2D4(s16 mode, s16 frameNo)
{
    if (!fn_1_8BC(mode, frameNo)) {
        MgSeqModeNext();
    }
}

void fn_1_310(s16 mode, s16 frameNo)
{
    if (fn_1_8BC(mode, frameNo)) {
        return;
    }
    if (frameNo == 0) {
        lbl_1_bss_3C = 0;
    }
    if (lbl_1_bss_34 == -1 && frameNo >= 18) {
        lbl_1_bss_34 = HuAudBGMPlay(89);
        lbl_1_bss_30 = HuAudFXPlay(2224);
    }
    switch (lbl_1_bss_3C) {
        case 0:
            lbl_1_bss_3C++;
            lbl_1_bss_38 = 0;
            MgSeqModeChangeOff();
            break;
        case 1:
            if (++lbl_1_bss_38 < 30) {
                break;
            }
            if (fn_1_D3BC()) {
                break;
            }
            lbl_1_bss_3C++;
            lbl_1_bss_38 = 0;
            lbl_1_bss_0 = 1;
        case 2:
            if (++lbl_1_bss_38 >= 60) {
                MgSeqModeNext();
            }
            break;
    }
}

void fn_1_4AC(s16 mode, s16 frameNo)
{
    if (fn_1_8BC(mode, frameNo)) {
        return;
    }
}

void fn_1_4E4(s16 mode, s16 frameNo)
{
    if (!fn_1_8BC(mode, frameNo)) {
        fn_1_F004();
    }
}

void fn_1_520(s16 mode, s16 frameNo)
{
    if (!fn_1_8BC(mode, frameNo) && frameNo > 780) {
        lbl_1_bss_24 = 1;
    }
}

void fn_1_57C(s16 mode, s16 frameNo)
{
    if (!fn_1_8BC(mode, frameNo) && frameNo == 0) {
        if (lbl_1_bss_34 != -1) {
            HuAudSStreamFadeOut(lbl_1_bss_34, 100);
            lbl_1_bss_34 = -1;
        }
        lbl_1_bss_24 = 1;
    }
}

void fn_1_610(s16 mode, s16 frameNo)
{
    s32 i;

    if (fn_1_8BC(mode, frameNo)) {
        return;
    }
    if (frameNo == 0) {
        for (i = 0; i < 4; i++) {
            if (fn_1_F058(i)) {
                lbl_1_bss_14[i] = lbl_1_bss_4[i];
            } else {
                lbl_1_bss_14[i] = -1;
            }
        }
    }
    if (lbl_1_bss_28 == 0 && frameNo >= 120) {
        MgSeqModeNext();
        return;
    }
}

void fn_1_6F4(s16 mode, s16 frameNo)
{
    s32 i;
    s32 winF;
    s16 bonus;
    s16 coin;

    if (!fn_1_8BC(mode, frameNo) && frameNo == 0) {
        winF = FALSE;
        for (i = 0; i < 4; i++) {
            if (lbl_1_bss_14[i] >= 0) {
                coin = GwPlayer[i].mgCoinBonus;
                bonus = coin + fn_1_F058(i);
                if (!_CheckFlag(0x1000F)) {
                    GwPlayer[i].mgCoinBonus = bonus;
                }
            }
        }
        for (i = 0; i < 4; i++) {
            if (fn_1_F058(i)) {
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

void fn_1_80C(s16 mode, s16 frameNo)
{
    if (!fn_1_8BC(mode, frameNo) && frameNo == 0) {
        if (lbl_1_bss_30 != -1) {
            HuAudFXFadeOut(lbl_1_bss_30, 1000);
            lbl_1_bss_30 = -1;
        }
    }
}

void fn_1_890(s16 mode, s16 frameNo)
{
    fn_1_766C();
    fn_1_5048();
    fn_1_EA30();
    fn_1_EA30();
}

s32 fn_1_8BC(s16 mode, s16 frameNo)
{
    return 0;
}

void fn_1_8C4(OM_CAMERA_VIEW *a, OM_CAMERA_VIEW *b, OM_CAMERA_VIEW *out, float t)
{
    fn_1_4BB4(&a->center, &b->center, t, &out->center);
    fn_1_4BB4(&a->rot, &b->rot, t, &out->rot);
    out->zoom = a->zoom + t * (b->zoom - a->zoom);
}

void fn_1_95C(OMOBJ *obj, s32 bit, u32 no)
{
    M675_CAMWORK *work;
    M675_CAMERA *cam;
    OM_CAMERA_VIEW *view;
    OM_CAMERA_VIEW *target;

    work = obj->data;
    cam = &work->cam[no];
    view = &cam->view;
    target = &cam->viewTarget;
    if (work->shadowInitF == 0) {
        work->shadowInitF++;
        fn_1_1DD8(work->bits, &lbl_1_data_E4, &lbl_1_data_D8, work->shadowFov, 1000.0f);
        Hu3DShadowColSet(work->shadowCol.r, work->shadowCol.g, work->shadowCol.b);
    }
    switch (cam->state) {
        case 0:
            fn_1_24CC(1);
            cam->state++;
            cam->time = 0;
            break;
    }
}

s32 fn_1_A38(s32 fileNo)
{
    return fileNo + DATA_m675;
}

s32 fn_1_A40(void)
{
    return lbl_1_bss_2C;
}

s32 fn_1_A50(void)
{
    return lbl_1_bss_24;
}

s32 fn_1_A60(void)
{
    return MgSeqTimerValueGet();
}

s32 fn_1_A80(s32 playerNo)
{
    return lbl_1_bss_14[playerNo];
}

/* Retail bug: no return when no player matches (returns no). */
s32 fn_1_A98(u32 no)
{
    s32 i;
    s32 result;

    for (i = 0; i < 4; i++) {
        if (no == lbl_1_bss_C[i]) {
            if (lbl_1_bss_14[i] >= 0) {
                result = 1;
            } else {
                result = -1;
            }
            return result;
        }
    }
}

void fn_1_B14(u32 playerNo, s16 no, s16 charNo)
{
    playerNo &= 3;
    lbl_1_bss_C[playerNo] = no;
    lbl_1_bss_4[playerNo] = charNo;
}

void fn_1_B4C(u32 playerNo)
{
    playerNo &= 3;
    lbl_1_bss_1C[playerNo] = 1;
}

s32 fn_1_B6C(void)
{
    s32 i;

    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_1C[i] == 0) {
            return 0;
        }
    }
    return 1;
}

void fn_1_BBC(OMOBJMAN *objman)
{
    OMOBJ *obj;
    void *work;

    obj = omAddObjEx(objman, 22, 0, 0, -1, fn_1_C80);
    lbl_1_bss_2D8 = obj;
    lbl_1_bss_2D4 = lbl_1_bss_2D0 = lbl_1_bss_2CC = lbl_1_bss_2C8 = NULL;
    work = HuMemDirectMallocNum(HEAP_HEAP, 4, HU_MEMNUM_OVL);
    obj->data = work;
    memset(work, 0, 4);
    fn_1_44E8();
}

void fn_1_C7C(void) { }

void fn_1_C80(OMOBJ *obj) { }

void fn_1_C84(OMOBJMAN *objman, HuVecF *pos, HuVecF *target, GXColor *color)
{
    M675_LIGHT *light;
    OMOBJ *obj;

    obj = omAddObjEx(objman, 24, 0, 0, -1, fn_1_D8C);
    lbl_1_bss_2D4 = obj;
    light = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M675_LIGHT), HU_MEMNUM_OVL);
    obj->data = light;
    memset(light, 0, sizeof(M675_LIGHT));
    light->pos = *pos;
    light->target = *target;
    light->color = *color;
    light->lightId = -1;
    PSVECSubtract(&light->target, &light->pos, &light->dir);
    PSVECNormalize(&light->dir, &light->dir);
}

void fn_1_D8C(OMOBJ *obj)
{
    M675_LIGHT *light = lbl_1_bss_2D4->data;

    if (light->hook != NULL) {
        light->hook(obj);
    }
}

void fn_1_DE4(void)
{
    M675_LIGHT *light = lbl_1_bss_2D4->data;

    light->lightId = Hu3DGLightCreateV(&light->pos, &light->dir, &light->color);
    Hu3DGLightInfinitytSet(light->lightId);
    Hu3DGLightStaticSet(light->lightId, 1);
    fn_1_235C(&light->dir);
}

void fn_1_E48(s32 modelId, char *name)
{
    M675_LIGHT *light = lbl_1_bss_2D4->data;
    HU3D_LIGHT *gLight = Hu3DGlobalLight;

    Hu3DModelLightInfoSet(modelId, 1);
    if (name != NULL) {
        light->lightId = Hu3DModelLightIdGet(modelId, name);
    } else {
        light->lightId = 0;
    }
    if (light->lightId >= 0) {
        Hu3DGLightParamGet(light->lightId, &light->pos, &light->dir, &light->color);
        fn_1_235C(&light->dir);
    }
}

void fn_1_EFC(OMOBJ_FUNC hook)
{
    M675_LIGHT *light = lbl_1_bss_2D4->data;

    light->hook = hook;
}

void fn_1_F24(HuVecF *pos)
{
    M675_LIGHT *light = lbl_1_bss_2D4->data;

    light->pos = *pos;
    Hu3DGLightPosSetV(light->lightId, &light->pos, &light->dir);
}

void fn_1_F8C(HuVecF *dir)
{
    M675_LIGHT *light = lbl_1_bss_2D4->data;

    light->dir = *dir;
    Hu3DGLightPosSetV(light->lightId, &light->pos, &light->dir);
}

HuVecF *fn_1_FF4(void)
{
    M675_LIGHT *light = lbl_1_bss_2D4->data;

    return &light->dir;
}

void fn_1_101C(s32 r, s32 g, s32 b, s32 a)
{
    M675_LIGHT *light = lbl_1_bss_2D4->data;

    light->color.r = r;
    light->color.g = g;
    light->color.b = b;
    light->color.a = a;
    Hu3DGLightColorSet(light->lightId, r, g, b, a);
}

void fn_1_10A0(OMOBJMAN *objman, M675_FOG *fogTbl)
{
    s32 i;
    M675_FOGWORK *work;
    OMOBJ *obj;

    obj = omAddObjEx(objman, 26, 0, 0, -1, fn_1_11A0);
    lbl_1_bss_2D0 = obj;
    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M675_FOGWORK), HU_MEMNUM_OVL);
    obj->data = work;
    memset(work, 0, sizeof(M675_FOGWORK));
    work->fogTbl = fogTbl;
    work->time = 1.0f;
    for (i = 0; fogTbl->layer != -1; i++, fogTbl++) {
        if (i == 0) {
            Hu3DFogSet(fogTbl->start, fogTbl->end, fogTbl->color.r, fogTbl->color.g, fogTbl->color.b);
        }
        Hu3DLayerHookSet(fogTbl->layer, fn_1_11F8);
    }
}

void fn_1_11A0(OMOBJ *obj)
{
    M675_FOGWORK *work = lbl_1_bss_2D0->data;

    if (work->hook != NULL) {
        work->hook(obj);
    }
}

void fn_1_11F8(s16 layerNo)
{
    M675_FOGWORK *work;
    M675_FOG *fog;
    float end;
    float fov;
    float near;
    float far;

    work = lbl_1_bss_2D0->data;
    for (fog = work->fogTbl; fog->layer != -1; fog++) {
        if (fog->layer == layerNo) {
            Hu3DCameraPerspectiveGet(fog->camBit, &fov, &near, &far);
            end = fog->start + work->time * (fog->end - fog->start);
            GXSetFog(fog->type, fog->start, end, near, far, fog->color);
            break;
        }
    }
}

void fn_1_12EC(OMOBJ_FUNC hook)
{
    M675_FOGWORK *work;

    if (lbl_1_bss_2D0 != NULL) {
        work = lbl_1_bss_2D0->data;
        work->hook = hook;
    }
}

void fn_1_132C(float time)
{
    M675_FOGWORK *work;

    if (lbl_1_bss_2D0 != NULL) {
        work = lbl_1_bss_2D0->data;
        work->time = time;
    }
}

void fn_1_136C(OMOBJMAN *objman, u32 bits, float fov, float near, float far, float shadowDist, OM_CAMERA_VIEW *view)
{
    OMOBJ *obj;
    M675_CAMWORK *work;
    M675_CAMERA *cam;
    s32 i;
    u32 bit;
    s32 num;

    num = 0;
    obj = omAddObjEx(objman, 28, 0, 0, -1, fn_1_16D8);
    lbl_1_bss_2CC = obj;
    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M675_CAMWORK), HU_MEMNUM_OVL);
    obj->data = work;
    memset(work, 0, sizeof(M675_CAMWORK));
    work->bits = bits;
    work->shadowDist = shadowDist;
    work->shadowFov = 20.0f;
    work->shadowCol = lbl_1_data_FC;
    if (lbl_1_bss_2D4 == NULL) {
        work->shadowDir = lbl_1_data_F0;
    } else {
        work->shadowDir = *fn_1_FF4();
    }
    for (i = 0, bit = 1; i < 16; i++, bit <<= 1) {
        if (bits & bit) {
            num = i + 1;
            cam = &work->cam[i];
            cam->view = *view;
            cam->viewTarget = *view;
            cam->pos = view->center;
            cam->pos.z -= 1000.0;
            cam->up.x = cam->up.z = 0.0f;
            cam->up.y = 1.0f;
            cam->target = view->center;
            cam->fov = fov;
            cam->near = near;
            cam->far = far;
            cam->aspect = 1.2f;
            cam->vpX = cam->scX = 0.0f;
            cam->vpY = cam->scY = 0.0f;
            cam->vpW = cam->scW = 640.0f;
            cam->vpH = cam->scH = 480.0f;
        }
    }
    Hu3DCameraCreate(bits);
    Hu3DCameraPerspectiveSet(bits, fov, near, far, 1.2f);
    omCameraViewSetMulti(bits, view);
    obj = omAddObjEx(objman, 29, 0, 0, -1, omOutViewMulti);
    omOutViewMultiCntSet(obj, num);
    omOutViewMulti(obj);
}

void fn_1_16D8(OMOBJ *obj)
{
    M675_CAMWORK *work;
    M675_CAMERA *cam;
    s32 shadowF;
    s32 i;
    u32 bit;

    work = obj->data;
    shadowF = FALSE;
    for (i = 0, bit = 1; i < 16; i++, bit <<= 1) {
        if (work->bits & bit) {
            cam = &work->cam[i];
            Hu3DCameraPosGet(bit, &cam->pos, &cam->up, &cam->target);
            Hu3DCameraPerspectiveGet(bit, &cam->fov, &cam->near, &cam->far);
            if (!shadowF) {
                if (work->shadowDist > 0.0) {
                    fn_1_1DD8(work->bits, &work->shadowDir, &cam->target, work->shadowFov, work->shadowDist);
                    Hu3DShadowColSet(work->shadowCol.r, work->shadowCol.g, work->shadowCol.b);
                }
                shadowF = TRUE;
            }
            if (work->cam[i].motF) {
                fn_1_19F4(obj, bit, i);
            } else {
                if (work->hook != NULL) {
                    work->hook(obj, bit, i);
                }
                CenterM[i] = cam->view.center;
                CRotM[i] = cam->view.rot;
                CZoomM[i] = cam->view.zoom;
            }
            Hu3DCameraPerspectiveSet(bit, cam->fov, cam->near, cam->far, cam->aspect);
            Hu3DCameraViewportSet(bit, cam->vpX, cam->vpY, cam->vpW, cam->vpH, 0.0f, 1.0f);
            Hu3DCameraScissorSet(bit, cam->scX, cam->scY, cam->scW, cam->scH);
        }
    }
}

void fn_1_19F4(OMOBJ *obj, s32 bit, u32 no)
{
    M675_CAMWORK *work;
    M675_CAMERA *cam;
    float xz;
    float len;
    HuVecF dir;

    work = obj->data;
    cam = &work->cam[no];
    CenterM[no] = cam->target;
    dir.x = cam->pos.x - cam->target.x;
    dir.y = cam->pos.y - cam->target.y;
    dir.z = cam->pos.z - cam->target.z;
    xz = dir.x * dir.x + dir.z * dir.z;
    CRotM[no].x = 180.0 * (atan2(-dir.y, sqrtf(xz)) / M_PI);
    CRotM[no].y = 180.0 * (atan2(dir.x, dir.z) / M_PI);
    CRotM[no].z = 0.0f;
    len = dir.z * dir.z + (dir.x * dir.x + dir.y * dir.y);
    CZoomM[no] = sqrtf(len);
    cam->view.center = CenterM[no];
    cam->view.rot = CRotM[no];
    cam->view.zoom = CZoomM[no];
    if (Hu3DMotionEndCheck(cam->modelId)) {
        Hu3DModelKill(cam->modelId);
        cam->viewTarget.center = CenterM[no];
        cam->viewTarget.rot = CRotM[no];
        cam->viewTarget.zoom = CZoomM[no];
        cam->motF = FALSE;
    }
}

void fn_1_1DD8(u32 bits, HuVecF *dir, HuVecF *target, float fov, float dist)
{
    static const HuVecF upTbl[2] = { { 0.0f, 1.0f, 0.0f }, { 0.0f, 0.0f, 1.0f } };
    const HuVecF *up = upTbl;
    float angle;
    float tanV;
    float camDist;
    HuVecF pos;
    HuVecF dirN;

    angle = (M_PI * (fov / 2.0f)) / 180.0;
    tanV = tan(angle);
    camDist = dist / tanV;
    PSVECNormalize(dir, &dirN);
    PSVECScale(&dirN, &pos, camDist);
    PSVECSubtract(target, &pos, &pos);
    if (fabs(dirN.y) > 0.5) {
        up++;
    }
    Hu3DShadowMultiCreate(fov, camDist - dist, camDist + dist, bits);
    Hu3DShadowMultiPosSet(&pos, (HuVecF *)up, target, bits);
    Hu3DShadowMultiSizeSet(480, bits);
    Hu3DShadowMultiTPLvlSet(0.4f, bits);
}

s32 fn_1_1F84(u32 bits)
{
    s32 i;

    for (i = 0; i < 16; i++, bits >>= 1) {
        if (bits & 1) {
            return i;
        }
    }
    return 0;
}

void fn_1_1FC8(M675_CAMHOOK hook)
{
    M675_CAMWORK *work = lbl_1_bss_2CC->data;

    work->hook = hook;
}

void fn_1_1FF0(u32 bits, float aspect)
{
    OMOBJ *obj;
    M675_CAMWORK *work;
    M675_CAMERA *cam;
    s32 i;
    u32 bit;

    obj = lbl_1_bss_2CC;
    work = obj->data;
    for (i = 0, bit = 1; i < 16; i++, bit <<= 1) {
        if (bits & bit) {
            cam = &work->cam[i];
            cam->aspect = aspect;
        }
    }
}

void fn_1_2064(s32 bit, float x, float y, float w, float h)
{
    float sizeW;
    float sizeH;
    float ofsX;
    float ofsY;

    ofsX = 0.0f;
    ofsY = 0.0f;
    sizeW = 32.0 * (1.0 - w / 640.0f);
    sizeH = 80.0 * (1.0 - h / 480.0f);
    if (x + 0.5 * w >= 320.0) {
        ofsX = -sizeW;
    }
    if (y + 0.5 * h >= 240.0) {
        ofsY = -sizeH;
    }
    fn_1_222C(bit, x + ofsX, y + ofsY, w + sizeW, h + sizeH);
    fn_1_22AC(bit, x, y, w, h);
}

void fn_1_222C(u32 bits, float x, float y, float w, float h)
{
    OMOBJ *obj;
    M675_CAMWORK *work;
    M675_CAMERA *cam;
    s32 i;
    u32 bit;

    obj = lbl_1_bss_2CC;
    work = obj->data;
    for (i = 0, bit = 1; i < 16; i++, bit <<= 1) {
        if (bits & bit) {
            cam = &work->cam[i];
            cam->vpX = x;
            cam->vpY = y;
            cam->vpW = w;
            cam->vpH = h;
        }
    }
}

void fn_1_22AC(u32 bits, float x, float y, float w, float h)
{
    OMOBJ *obj;
    M675_CAMWORK *work;
    M675_CAMERA *cam;
    s32 i;
    u32 bit;

    obj = lbl_1_bss_2CC;
    work = obj->data;
    for (i = 0, bit = 1; i < 16; i++, bit <<= 1) {
        if (bits & bit) {
            cam = &work->cam[i];
            cam->scX = x;
            cam->scY = y;
            cam->scW = w;
            cam->scH = h;
        }
    }
}

void fn_1_232C(float fov)
{
    OMOBJ *obj;
    M675_CAMWORK *work;

    obj = lbl_1_bss_2CC;
    work = obj->data;
    work->shadowFov = fov;
}

void fn_1_235C(HuVecF *dir)
{
    OMOBJ *obj;
    M675_CAMWORK *work;

    obj = lbl_1_bss_2CC;
    if (obj != NULL) {
        work = obj->data;
        work->shadowDir = *dir;
    }
}

HuVecF *fn_1_23AC(void)
{
    OMOBJ *obj;
    M675_CAMWORK *work;

    obj = lbl_1_bss_2CC;
    work = obj->data;
    return &work->shadowDir;
}

void fn_1_23DC(u8 r, u8 g, u8 b)
{
    OMOBJ *obj;
    M675_CAMWORK *work;

    obj = lbl_1_bss_2CC;
    work = obj->data;
    work->shadowCol.r = r;
    work->shadowCol.g = g;
    work->shadowCol.b = b;
}

void fn_1_2414(u32 bits, void *data)
{
    OMOBJ *obj;
    M675_CAMWORK *work;
    M675_CAMERA *cam;
    s32 motId;
    s32 i;
    u32 bit;

    obj = lbl_1_bss_2CC;
    work = obj->data;
    motId = Hu3DMotionCreate(data);
    for (i = 0, bit = 1; i < 16; i++, bit <<= 1) {
        if (bits & bit) {
            cam = &work->cam[i];
            cam->motId = motId;
            cam->modelId = Hu3DModelCameraCreate(motId, bit);
            Hu3DCameraMotionStart(cam->modelId, bit);
            cam->motF = TRUE;
        }
    }
}

s32 fn_1_296C(u32 bits)
{
    OMOBJ *obj;
    M675_CAMWORK *work;
    s32 i;
    u32 bit;

    obj = lbl_1_bss_2CC;
    work = obj->data;
    for (i = 0, bit = 1; i < 16; i++, bit <<= 1) {
        if ((bits & bit) && work->cam[i].motF) {
            return TRUE;
        }
    }
    return FALSE;
}

double fn_1_29F0(M675_FIT *fit, M675_SPHERE *sphere, s32 num, HuVecF *out)
{
    Mtx view;
    Mtx viewInv;
    HuVecF min;
    HuVecF max;
    HuVecF zero = { 0.0f, 0.0f, 0.0f };
    HuVecF pos;
    HuVecF pos2;
    HuVecF center;
    HuVecF dirN;
    M675_SPHERE *p;
    s32 i;
    double aspect;
    double tanV;
    double scaleX;
    double scaleY;
    double minZ;
    double rX;
    double rY;
    double distX;
    double distY;
    double dist;
    double h;

    C_MTXLookAt(view, &zero, &fit->up, &fit->dir);
    PSMTXInverse(view, viewInv);
    aspect = (double)fit->w / (double)fit->h;
    tanV = tan(fit->fov / 2.0f);
    scaleX = aspect * (tanV * ((double)(fit->w - fit->marginX * 2) / (double)fit->w));
    scaleY = tanV * ((double)(fit->h - fit->marginY * 2) / (double)fit->h);
    p = sphere;
    PSMTXMultVecSR(view, &p->pos, &min);
    max = min;
    minZ = min.z - p->radius;
    p++;
    for (i = 1; i < num; i++, p++) {
        PSMTXMultVecSR(view, &p->pos, &pos);
        minZ = (minZ < pos.z - p->radius) ? minZ : pos.z - p->radius;
    }
    p = sphere;
    for (i = 0; i < num; i++, p++) {
        PSMTXMultVecSR(view, &p->pos, &pos2);
        rX = p->radius + scaleX * (pos2.z - minZ);
        rY = p->radius + scaleY * (pos2.z - minZ);
        min.x = (min.x < pos2.x - rX) ? min.x : pos2.x - rX;
        min.y = (min.y < pos2.y - rY) ? min.y : pos2.y - rY;
        max.x = (max.x > pos2.x + rX) ? max.x : pos2.x + rX;
        max.y = (max.y > pos2.y + rY) ? max.y : pos2.y + rY;
    }
    distX = ((max.x - min.x) / 2.0f) / scaleX;
    distY = ((max.y - min.y) / 2.0f) / scaleY;
    dist = (distX > distY) ? distX : distY;
    if (distX > distY) {
        h = (max.x - min.x) * (scaleY / scaleX);
        max.y = min.y + h;
    }
    center.x = (min.x + max.x) / 2.0f;
    center.y = (min.y + max.y) / 2.0f;
    center.z = minZ;
    PSMTXMultVecSR(viewInv, &center, &center);
    PSVECNormalize(&fit->dir, &dirN);
    PSVECScale(&dirN, &dirN, dist);
    PSVECSubtract(&center, &dirN, out);
    return dist;
}

void fn_1_2F38(OMOBJMAN *objman, M675_SNDPARAM *paramTbl)
{
    OMOBJ *obj;
    M675_SNDWORK *work;

    obj = omAddObjEx(objman, 30, 0, 0, -1, fn_1_2FD4);
    lbl_1_bss_2C8 = obj;
    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M675_SNDWORK), HU_MEMNUM_OVL);
    obj->data = work;
    memset(work, 0, sizeof(M675_SNDWORK));
    work->paramTbl = paramTbl;
    fn_1_303C(obj);
}

void fn_1_2FD4(OMOBJ *obj)
{
    M675_SNDWORK *work = lbl_1_bss_2C8->data;

    fn_1_3094(obj);
    if (work->hook != NULL) {
        work->hook(obj);
    }
}

void fn_1_303C(OMOBJ *obj)
{
    M675_SNDWORK *work;
    M675_SND *snd;
    s32 i;

    work = lbl_1_bss_2C8->data;
    snd = work->snd;
    for (i = 0; i < 64; i++, snd++) {
        snd->seId = -1;
    }
}

void fn_1_3094(OMOBJ *obj)
{
    M675_SNDWORK *work;
    M675_SND *snd;
    s32 i;

    work = lbl_1_bss_2C8->data;
    snd = work->snd;
    for (i = 0; i < 64; i++, snd++) {
        if (snd->seId == -1) {
            continue;
        }
        if (HuAudFXStatusGet(snd->seId) != 2) {
            snd->seId = -1;
            continue;
        }
        if (snd->panF) {
            HuAudFXPanning(snd->seId, fn_1_3318(snd->bits, snd->pos));
        }
        if (snd->volF) {
            HuAudFXVolSet(snd->seId, fn_1_3538(snd->bits, snd->pos));
        }
    }
}

void fn_1_3164(OMOBJ_FUNC hook)
{
    M675_SNDWORK *work;

    if (lbl_1_bss_2C8 != NULL) {
        work = lbl_1_bss_2C8->data;
        work->hook = hook;
    }
}

s32 fn_1_31A4(float x)
{
    return fn_1_31D0(1, x);
}

s32 fn_1_31D0(u32 bits, float x)
{
    M675_SNDWORK *work;
    M675_SNDPARAM *param;
    s32 pan;

    pan = 64;
    if (lbl_1_bss_2C8 != NULL) {
        work = lbl_1_bss_2C8->data;
        for (param = work->paramTbl; param->bits != 0; param++) {
            if (param->bits & bits) {
                x *= (param->panMax - param->panMin) / 576.0f;
                pan = param->panMin + x;
                if (pan < param->panMin) {
                    pan = param->panMin;
                }
                if (pan > param->panMax) {
                    pan = param->panMax;
                }
                break;
            }
        }
    }
    return pan;
}

s32 fn_1_32EC(HuVecF *pos)
{
    return fn_1_3318(1, pos);
}

s32 fn_1_3318(u32 bits, HuVecF *pos)
{
    M675_CAMWORK *work;
    M675_CAMERA *cam;
    float x;
    HuVecF pos2D;

    work = lbl_1_bss_2CC->data;
    cam = &work->cam[fn_1_1F84(bits)];
    Hu3D3Dto2D(pos, bits, &pos2D);
    x = pos2D.x / 576.0f;
    x = 0.9f * cam->vpX + x * (0.9f * cam->vpW);
    return fn_1_31D0(bits, x);
}

s32 fn_1_350C(HuVecF *pos)
{
    return fn_1_3538(1, pos);
}

s32 fn_1_3538(u32 bits, HuVecF *pos)
{
    M675_SNDWORK *work;
    M675_CAMWORK *camWork;
    M675_CAMERA *cam;
    M675_SNDPARAM *param;
    float z;
    float t;
    s32 vol;
    Mtx mtx;
    HuVecF viewPos;

    vol = 127;
    if (lbl_1_bss_2C8 != NULL) {
        work = lbl_1_bss_2C8->data;
        camWork = lbl_1_bss_2CC->data;
        cam = &camWork->cam[fn_1_1F84(bits)];
        for (param = work->paramTbl; param->bits != 0; param++) {
            if (param->bits & bits) {
                C_MTXLookAt(mtx, &cam->pos, &cam->up, &cam->target);
                PSMTXMultVec(mtx, pos, &viewPos);
                z = -viewPos.z;
                if (z < param->mid) {
                    t = (param->mid - z) / (param->mid - param->near);
                    t *= param->volMax - param->volMid;
                    vol = param->volMid + t;
                } else {
                    t = (z - param->mid) / (param->far - param->mid);
                    t *= param->volMid - param->volMin;
                    vol = param->volMid - t;
                }
                if (vol < param->volMin) {
                    vol = param->volMin;
                }
                if (vol > param->volMax) {
                    vol = param->volMax;
                }
                break;
            }
        }
    }
    return vol;
}

s32 fn_1_379C(s32 seNo, HuVecF *pos)
{
    return fn_1_37D0(1, seNo, pos);
}

s32 fn_1_37D0(u32 bits, s32 seNo, HuVecF *pos)
{
    s32 seId;
    s32 i;
    u32 bit;

    seId = -1;
    for (i = 0, bit = 1; i < 16; i++, bit <<= 1) {
        if (bits & bit) {
            seId = HuAudFXPlayVolPan(seNo, fn_1_3538(bit, pos), fn_1_3318(bit, pos));
        }
    }
    return seId;
}

s32 fn_1_3C70(s32 seNo, HuVecF *pos)
{
    return fn_1_3CA4(1, seNo, pos);
}

s32 fn_1_3CA4(u32 bits, s32 seNo, HuVecF *pos)
{
    s32 seId;
    s32 i;
    u32 bit;

    seId = -1;
    for (i = 0, bit = 1; i < 16; i++, bit <<= 1) {
        if (bits & bit) {
            seId = HuAudFXPlayPan(seNo, fn_1_3318(bit, pos));
        }
    }
    return seId;
}

s32 fn_1_3EE4(s32 seNo, HuVecF *pos, s32 panF, s32 volF)
{
    return fn_1_3F28(1, seNo, pos, panF, volF);
}

s32 fn_1_3F28(u32 bits, s32 seNo, HuVecF *pos, s32 panF, s32 volF)
{
    s32 i;
    s32 seId;
    u32 bit;
    s32 pan;
    s32 vol;

    seId = -1;
    for (i = 0, bit = 1; i < 16; i++, bit <<= 1) {
        if (bits & bit) {
            if (panF) {
                pan = fn_1_3318(bit, pos);
            } else {
                pan = 64;
            }
            if (volF) {
                vol = fn_1_3538(bit, pos);
            } else {
                vol = 127;
            }
            seId = HuAudFXPlayVolPan(seNo, vol, pan);
            fn_1_4470(bit, seNo, seId, pos, panF, volF);
        }
    }
    return seId;
}

void fn_1_4424(s32 seNo, s32 seId, HuVecF *pos, s32 panF, s32 volF)
{
    fn_1_4470(1, seNo, seId, pos, panF, volF);
}

void fn_1_4470(u32 bits, s32 seNo, s32 seId, HuVecF *pos, s32 panF, s32 volF)
{
    M675_SNDWORK *work;
    M675_SND *snd;
    s32 i;

    work = lbl_1_bss_2C8->data;
    snd = work->snd;
    for (i = 0; i < 64; i++, snd++) {
        if (snd->seId == -1) {
            snd->seId = seId;
            snd->seNo = seNo;
            snd->bits = bits;
            snd->panF = panF;
            snd->volF = volF;
            snd->pos = pos;
            break;
        }
    }
}

void fn_1_44E8(void)
{
    s32 i;

    for (i = 0; i < 80; i++) {
        lbl_1_bss_188[i] = -1;
        lbl_1_bss_48[i] = -1;
    }
}

s32 fn_1_4540(s32 dataNum)
{
    s32 i;
    s32 cur;

    if (dataNum != -1) {
        for (i = 0; i < 80; i++) {
            cur = lbl_1_bss_188[i];
            if (dataNum == cur) {
                return i;
            }
            if (cur == -1) {
                lbl_1_bss_188[i] = dataNum;
                return i;
            }
        }
    }
    return -1;
}

s32 fn_1_45C4(s32 dataNum)
{
    s32 idx;
    s32 modelId;

    idx = fn_1_4540(dataNum);
    if (idx >= 0) {
        modelId = lbl_1_bss_48[idx];
        if (modelId == -1) {
            modelId = Hu3DModelCreate(HuDataSelHeapReadNum(dataNum, HU_MEMNUM_OVL, HEAP_MODEL));
            lbl_1_bss_48[idx] = modelId;
            return modelId;
        }
        return Hu3DModelLink(modelId);
    }
    return -1;
}

s32 fn_1_46CC(s32 modelId, s32 dataNum)
{
    s32 idx;
    s32 motId;

    idx = fn_1_4540(dataNum);
    if (idx >= 0) {
        motId = lbl_1_bss_48[idx];
        if (motId == -1) {
            motId = Hu3DJointMotion(modelId, HuDataSelHeapReadNum(dataNum, HU_MEMNUM_OVL, HEAP_MODEL));
            lbl_1_bss_48[idx] = motId;
            return motId;
        }
        return motId;
    }
    return -1;
}

float fn_1_47DC(float start, float end, float t)
{
    float result = fmodf(end - start, 360.0);

    if (result < 0.0f) {
        result += 360.0f;
    }
    if (result > 180.0f) {
        result -= 360.0f;
    }
    result = fmodf(start + (t * result), 360.0);
    if (result < 0.0f) {
        result += 360.0f;
    }
    return result;
}

float fn_1_48F8(float start, float end)
{
    float result = fmodf(end - start, 360.0);

    if (result < 0.0f) {
        result += 360.0f;
    }
    if (result > 180.0f) {
        result -= 360.0f;
    }
    return result;
}

float fn_1_49AC(HuVecF *a, HuVecF *b)
{
    float dx = b->x - a->x;
    float dz = b->z - a->z;

    return 180.0 * (atan2(dx, dz) / M_PI);
}

float fn_1_4A48(HuVecF *a, HuVecF *b)
{
    float dx = b->x - a->x;
    float dz = b->z - a->z;

    return sqrtf(dx * dx + dz * dz);
}

void fn_1_4BB4(HuVecF *a, HuVecF *b, float t, HuVecF *out)
{
    out->x = a->x + t * (b->x - a->x);
    out->y = a->y + t * (b->y - a->y);
    out->z = a->z + t * (b->z - a->z);
}


/* @@PART2@@ */
/* @@END@@ */
